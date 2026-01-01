#ifndef QT_MDPTREEVIEW_H
#define QT_MDPTREEVIEW_H

#include <QtWidgets/QWidget>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTreeView>
#include <QtGui/QStandardItemModel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QShortcut>
#include <QtWidgets/QHeaderView>
#include <QtGui/QKeyEvent>

#include <vector>
#include <string>

#include "mdp_actions.h"

class MyQLineEdit : public QLineEdit {
	Q_OBJECT
public:
	using QLineEdit::QLineEdit;
signals:
	void escapePressed();
protected:
	void keyPressEvent(QKeyEvent* event) override {
		if (event->key() == Qt::Key_Escape) emit escapePressed();
		QLineEdit::keyPressEvent(event);
	}
};

class QT_mdpTreeView : public QObject {
	Q_OBJECT
public:
	QT_mdpTreeView(QWidget* parent, AppData& var, const QList<QStringList>& data);
	void tree2list(std::vector<std::string>& dl);
	bool isModified() const { return m_modif; }
	
	QTreeView* mdpTV;

private slots:
	void cherche();
	void moveUp();
	void moveDown();
	void deleteSelected();
	void editRecord();
	void insertRecord();
	void replaceRecord();
	void pass2clip();
	void tree2clip();
	void genPass();
	void setCherche(const QString& text = "");

private:
	struct Selection {
		int row; QString desc; QString pwd;
		bool operator<(const Selection& other) const { return row < other.row; }
	};
	QList<Selection> prepSelections();
	void addRecord(const QString& desc, const QString& pwd, int position = -1);

	AppData& m_var;
	bool m_modif = false;
	QStandardItemModel* model;
	MyQLineEdit* findEntry;
	QLineEdit *descEntry, *passEntry;
	QCheckBox* cb;

	QStringList m_labels;
};

enum class GuiLabel {
	Pattern = 0,
	EscClear,
	CaseInsensitive,
	ToClipboard,
	Edit,
	Insert,
	Replace,
	Description,
	Password
};

bool fc_qt_gui(AppData& var);

#endif
