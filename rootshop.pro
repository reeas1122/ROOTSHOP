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
    QMAKE_LFLAGS += -Wl,-rpath,@executable_path/../Frameworks
    LIBS += -framework OpenGL
    LIBS += -framework AppKit
    LIBS += -framework Metal
    LIBS += -framework DiskArbitration
    LIBS += -framework IOKit
}
