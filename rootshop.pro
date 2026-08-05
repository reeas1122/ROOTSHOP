QT += core widgets sql network
TARGET = ROOTSHOP_ULTIMATE
TEMPLATE = app
CONFIG += c++11 release
CONFIG += sdk_no_version_check
LIBS += -lcurl
SOURCES += rootshop.cpp

unix:!macx {
    LIBS += -lGL
}

macx {
    CONFIG += no_framework
    QMAKE_LFLAGS += -Wl,-framework,OpenGL
    QMAKE_LFLAGS += -Wl,-framework,AppKit
    QMAKE_LFLAGS += -Wl,-framework,Metal
    QMAKE_LFLAGS += -Wl,-framework,DiskArbitration
    QMAKE_LFLAGS += -Wl,-framework,IOKit
    QMAKE_LFLAGS -= -framework AGL
}
