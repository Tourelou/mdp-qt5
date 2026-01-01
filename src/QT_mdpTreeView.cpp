#include "QT_mdpTreeView.h"
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtGui/QClipboard>
#include <QtCore/QtGlobal>
#include <QtCore/QLoggingCategory>
#include <QtCore/QFile>
#include <QtCore/QDataStream>
#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <algorithm>

#include <unistd.h>
#include <fcntl.h>
#include <cstdio>

#include "mdp_actions.h"
#include "mdp_utils.h"

QT_mdpTreeView::QT_mdpTreeView(QWidget* parent, AppData& var, const QList<QStringList>& data) 
	: QObject(parent), m_var(var) {

	// On récupère la ligne : "Motif|ESC pour vider|..."
	QString rawLabels = QString::fromStdString(var.locale.gui_packed_labels);
	
	// On split avec le séparateur '|'
	m_labels = rawLabels.split('|');

	// Sécurité : on vérifie qu'on a bien nos 7 éléments
	if (m_labels.size() != 9) {
		// Si la traduction est cassée, on met des valeurs par défaut pour éviter le crash
		while(m_labels.size() < 9) m_labels << "Error"; 
	}
	auto* masterLayout = new QVBoxLayout(parent);

	// --- Barre de recherche ---
	auto* searchFrame = new QHBoxLayout();
	findEntry = new MyQLineEdit();
//	cb = new QCheckBox("Insensible à la case");
	cb = new QCheckBox(m_labels[(int)GuiLabel::CaseInsensitive]);
	cb->setChecked(true);
	auto *btx = new QPushButton("⬆"), *bty = new QPushButton("⬇"), *btz = new QPushButton("⌫");

//	searchFrame->addWidget(new QLabel("Motif:"));
	searchFrame->addWidget(new QLabel(m_labels[(int)GuiLabel::Pattern]));
	searchFrame->addWidget(findEntry);
//	searchFrame->addWidget(new QLabel("ESC pour vider"));
	searchFrame->addWidget(new QLabel(m_labels[(int)GuiLabel::EscClear]));
	searchFrame->addWidget(cb);
	searchFrame->addWidget(btx); searchFrame->addWidget(bty); searchFrame->addWidget(btz);
	masterLayout->addLayout(searchFrame);

	// --- TreeView ---
	mdpTV = new QTreeView();
	model = new QStandardItemModel(this);
//	model->setHorizontalHeaderLabels({"Description", "Mot de passe"});
	model->setHorizontalHeaderLabels({m_labels[(int)GuiLabel::Description],
										m_labels[(int)GuiLabel::Password]});
	mdpTV->setModel(model);
	mdpTV->setRootIsDecorated(false);
	mdpTV->setAlternatingRowColors(true);
	mdpTV->setSelectionMode(QAbstractItemView::ExtendedSelection);
	mdpTV->setEditTriggers(QAbstractItemView::NoEditTriggers);
	masterLayout->addWidget(mdpTV);

	// --- Edition ---
	auto* entryFrame = new QHBoxLayout();
	descEntry = new QLineEdit();
	passEntry = new QLineEdit();
	passEntry->setFixedWidth(250);
//	auto *clp = new QPushButton("==> Clipboard"),
	auto *clp = new QPushButton(m_labels[(int)GuiLabel::ToClipboard]),
	*gen = new QPushButton(QString("G%1").arg(var.pw_len));
	entryFrame->addWidget(descEntry); entryFrame->addWidget(passEntry);
	entryFrame->addWidget(clp); entryFrame->addWidget(gen);
	masterLayout->addLayout(entryFrame);

	auto* buttFrame = new QHBoxLayout();
//	auto *bte = new QPushButton("Edit"),
//			*bti = new QPushButton("Insert"),
//			*btr = new QPushButton("Replace");
	auto *bte = new QPushButton(m_labels[(int)GuiLabel::Edit]),
			*bti = new QPushButton(m_labels[(int)GuiLabel::Insert]),
			*btr = new QPushButton(m_labels[(int)GuiLabel::Replace]);
	buttFrame->addWidget(bte); buttFrame->addWidget(bti); buttFrame->addWidget(btr);
	masterLayout->addLayout(buttFrame);

	// --- Connections & Shortcuts ---
	connect(findEntry, &MyQLineEdit::escapePressed, [this]{ setCherche(""); });
	connect(findEntry, &QLineEdit::returnPressed, this, &QT_mdpTreeView::cherche);
	connect(btx, &QPushButton::clicked, this, &QT_mdpTreeView::moveUp);
	connect(bty, &QPushButton::clicked, this, &QT_mdpTreeView::moveDown);
	connect(btz, &QPushButton::clicked, this, &QT_mdpTreeView::deleteSelected);
	connect(clp, &QPushButton::clicked, this, &QT_mdpTreeView::pass2clip);
	connect(gen, &QPushButton::clicked, this, &QT_mdpTreeView::genPass);
	connect(bte, &QPushButton::clicked, this, &QT_mdpTreeView::editRecord);
	connect(bti, &QPushButton::clicked, this, &QT_mdpTreeView::insertRecord);
	connect(btr, &QPushButton::clicked, this, &QT_mdpTreeView::replaceRecord);
	connect(mdpTV, &QTreeView::clicked, this, [this]{ prepSelections(); });

new QShortcut(QKeySequence("Ctrl+U"), mdpTV, [this]{ moveUp(); });
new QShortcut(QKeySequence("Ctrl+D"), mdpTV, [this]{ moveDown(); });
new QShortcut(QKeySequence("Del"),    mdpTV, [this]{ deleteSelected(); });
new QShortcut(QKeySequence("Backspace"), mdpTV, [this]{ deleteSelected(); });
new QShortcut(QKeySequence("Ctrl+Enter"),    mdpTV, [this]{ editRecord(); });
new QShortcut(QKeySequence("Ctrl+Return"),    mdpTV, [this]{ editRecord(); });
new QShortcut(QKeySequence("Ctrl+C"), mdpTV, [this]{ tree2clip(); });

for (const auto& item : data) addRecord(item[0], item[1]);
	m_modif = false;
}

void QT_mdpTreeView::addRecord(const QString& desc, const QString& pwd, int pos) {
	QList<QStandardItem*> row = {new QStandardItem(desc), new QStandardItem(pwd)};
	row[1]->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
	if (pos == -1) model->appendRow(row); else model->insertRow(pos, row);
	m_modif = true;
}

QList<QT_mdpTreeView::Selection> QT_mdpTreeView::prepSelections() {
	QList<Selection> sels;
	auto idxs = mdpTV->selectionModel()->selectedRows();
	for (const auto& i : idxs) 
		sels.append({i.row(), model->item(i.row(), 0)->text(), model->item(i.row(), 1)->text()});
	std::sort(sels.begin(), sels.end());
	return sels;
}

void QT_mdpTreeView::cherche() {
	QString m = findEntry->text();
	auto cs = cb->isChecked() ? Qt::CaseInsensitive : Qt::CaseSensitive;
	for (int i = 0; i < model->rowCount(); ++i) {
		QString s = model->index(i,0).data().toString() + " " + model->index(i,1).data().toString();
		mdpTV->setRowHidden(i, QModelIndex(), !s.contains(m, cs));
	}
}

void QT_mdpTreeView::moveUp() {
	auto sels = prepSelections();
	if (sels.isEmpty() || sels.first().row == 0) return;
	for (auto& s : sels) {
		auto r = model->takeRow(s.row);
		model->insertRow(s.row - 1, r);
		mdpTV->selectionModel()->select(model->index(s.row - 1, 0),
								QItemSelectionModel::Select | QItemSelectionModel::Rows);
	}
	m_modif = true;
}

void QT_mdpTreeView::moveDown() {
	auto sels = prepSelections();
	if (sels.isEmpty() || sels.last().row == model->rowCount() - 1) return;
	std::reverse(sels.begin(), sels.end());
	for (auto& s : sels) {
		auto r = model->takeRow(s.row);
		model->insertRow(s.row + 1, r);
		mdpTV->selectionModel()->select(model->index(s.row + 1, 0),
								QItemSelectionModel::Select | QItemSelectionModel::Rows);
	}
	m_modif = true;
}

void QT_mdpTreeView::deleteSelected() {
	auto sels = prepSelections();
	for (int i = sels.size()-1; i >= 0; --i) model->removeRow(sels[i].row);
	m_modif = true;
}

void QT_mdpTreeView::editRecord() {
	auto sels = prepSelections();
	if (!sels.isEmpty()) {
		descEntry->setText(sels[0].desc); passEntry->setText(sels[0].pwd);
		descEntry->setFocus();
	}
}

void QT_mdpTreeView::insertRecord() {
	if (descEntry->text().isEmpty() || passEntry->text().isEmpty()) return;
	auto sels = prepSelections();
	addRecord(descEntry->text(), passEntry->text(), sels.isEmpty() ? -1 : sels[0].row);
}

void QT_mdpTreeView::replaceRecord() {
	auto sels = prepSelections();
	if (sels.isEmpty()) return;
	int row = sels[0].row;
	model->removeRow(row);
	addRecord(descEntry->text(), passEntry->text(), row);
}

void QT_mdpTreeView::pass2clip() { QApplication::clipboard()->setText(passEntry->text()); }

void QT_mdpTreeView::tree2clip() {
	auto sels = prepSelections();
	if (!sels.isEmpty()) QApplication::clipboard()->setText(sels[0].pwd);
}

void QT_mdpTreeView::genPass() {
	auto new_pass = gen_pass(m_var.pw_len);
	passEntry->setText(QString::fromStdString(new_pass));
	pass2clip();
}

void QT_mdpTreeView::setCherche(const QString& t) { findEntry->setText(t); cherche(); }

void QT_mdpTreeView::tree2list(std::vector<std::string>& dl) {
	dl.clear(); // On vide le vecteur pour le rafraîchir avec la vue actuelle
	
	// On prépare le séparateur (QString) pour la concaténation
	QString qSep = QString::fromUtf8(m_var.separator.c_str());

	for (int i = 0; i < model->rowCount(); ++i) {
		// On récupère les colonnes 0 et 1 (Description et Mot de passe)
		QString desc = model->index(i, 0).data().toString();
		QString pass = model->index(i, 1).data().toString();
		
		// On recrée la ligne formatée : "password∫∆∫description"
		QString fullLine = pass + qSep + desc;
		
		// On convertit en std::string pour le vecteur
		dl.push_back(fullLine.toStdString());
	}
}

// --- FONCTION PRINCIPALE ---
bool fc_qt_gui(AppData& var) {
// On empêche Qt de charger l'intégration KDE/Plasma qui génère le bug
	setenv("QT_QPA_PLATFORMTHEME", "", 1); 
	setenv("QT_LOGGING_RULES", "*.warning=false", 1);

	int argc = 0; char* argv[] = {(char*)"app"};
	QApplication app(argc, argv);

	QWidget win;
	win.setWindowTitle(var.fichier_mdp.c_str());

	QList<QStringList> data;
	// On prépare le séparateur en QString pour le split
	QString qSep = QString::fromUtf8(var.separator.c_str());

	for (const auto& s : var.line_vec) {
		// 1. Conversion de std::string vers QString
		QString qs = QString::fromUtf8(s.c_str());

		// 2. Le split fonctionne maintenant (méthode de QString)
		QStringList p = qs.split(qSep);

		if (p.size() >= 2) {
			// 3. On ajoute une QStringList (Qt permet l'initialisation par accolades)
			data.append({p[1], p[0]});
		}
	}

	auto* ui = new QT_mdpTreeView(&win, var, data);

	// --- CHARGEMENT des données de géométrie ---
	QFile file(QString::fromStdString(var.fichier_mdp) + ".conf");
	if (file.open(QIODevice::ReadOnly)) {
		QDataStream in(&file);
		QByteArray geoData, hdrData;
		
		in >> geoData; // Lit la géo
		in >> hdrData; // Lit le header
		
		if (!geoData.isEmpty()) win.restoreGeometry(geoData);
		if (!hdrData.isEmpty()) ui->mdpTV->header()->restoreState(hdrData);
		
		file.close();
	}
	// Taille par défaut si le fichier n'existe pas
	else { win.resize(1024, 500); }

	win.show();
	app.exec();

	// --- SAUVEGARDE des données de géométrie ---
	if (file.open(QIODevice::WriteOnly)) {
		QDataStream out(&file);
		out << win.saveGeometry();
		out << ui->mdpTV->header()->saveState();
		file.close();
	}

	// --- Logique de retour ---
	bool modif = ui->isModified();
	
	if (modif) {
		var.line_vec.clear();
		ui->tree2list(var.line_vec); // Remplit var.line_vec avec les nouvelles données
	}
	return modif; 
}
