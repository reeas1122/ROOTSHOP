QT += core widgets sql network
TARGET = ROOTSHOP_ULTIMATE
TEMPLATE = app
CONFIG += c++11 release
CONFIG += sdk_no_version_check
LIBS += -lcurl
SOURCES += rootshop.cpp

# Pour Linux
unix:!macx {
    LIBS += -lGL
}

# Pour Mac - désactiver AGL et utiliser les frameworks nécessaires
macx {
    CONFIG += no_framework
    QMAKE_LFLAGS += -Wl,-framework,OpenGL
    QMAKE_LFLAGS += -Wl,-framework,AppKit
    QMAKE_LFLAGS += -Wl,-framework,Metal
    QMAKE_LFLAGS += -Wl,-framework,DiskArbitration
    QMAKE_LFLAGS += -Wl,-framework,IOKit
    # Supprimer AGL des flags
    QMAKE_LFLAGS -= -framework AGL
}
