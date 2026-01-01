# Nom de l'exécutable
TARGET = mdp
TEMPLATE = app

# Configuration C++11 minimum (requis pour les lambdas et auto)
CONFIG += c++11 qt

# Modules Qt requis
QT += core gui widgets

# 1. Où se trouve l'exécutable final (équivalent de target/)
DESTDIR = target

# 2. Où se trouvent les fichiers de compilation (équivalent de target/debug/build)
# On les cache dans un dossier build pour ne pas polluer la racine
OBJECTS_DIR = build/obj
MOC_DIR     = build/moc
UI_DIR      = build/ui
RCC_DIR     = build/rcc

# 3. Indiquer où chercher les sources si elles sont dans src/
# Cela permet d'écrire SOURCES += main.cpp au lieu de src/main.cpp
VPATH += src
INCLUDEPATH += src

# Les fichiers d'en-tête (Headers)
HEADERS += \
    mdp_parse.h \
    mdp_locale.h \
    mdp_utils.h \
    mdp_actions.h \
    mdp_openssl_cli.h \
    QT_mdpTreeView.h

# Les fichiers sources (ce que le linker ne trouvait pas)
SOURCES += \
    main.cpp \
    mdp_parse.cpp \
    mdp_utils.cpp \
    mdp_actions.cpp \
    mdp_openssl_cli.cpp \
    QT_mdpTreeView.cpp

# Pour éviter les problèmes d'encodage avec vos caractères spéciaux (∫∆∫)
CODECFORSRC = UTF-8

# Options de déploiement (optionnel)
# CONFIG += release

CONFIG += sdk_no_version_check
CONFIG -= app_bundle

# Force le chemin des bibliothèques et des headers ARM
contains(QMAKE_APPLE_DEVICE_ARCHS, arm64) {
    message("Configuration Cross-Compilation ARM64 active")
    
    # On vide les chemins par défaut pour éviter les conflits
    QMAKE_LIBDIR = /opt/homebrew/opt/qt@5/lib
    QMAKE_INCDIR = /opt/homebrew/opt/qt@5/include
    
    # On force le linker à regarder dans ton nouveau dossier /opt
    LIBS += -L/opt/homebrew/opt/qt@5/lib
    INCLUDEPATH += /opt/homebrew/opt/qt@5/include
    
    # Désactive les frameworks Intel par défaut
    QMAKE_FRAMEWORKPATH = /opt/homebrew/opt/qt@5/lib
}
