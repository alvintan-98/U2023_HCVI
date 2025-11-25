include ../../../build/make/base.mk
ifeq "$(OSTYPE)" "linux"
include /vobs/build/PluginRevs/tools.mk
endif

TARGET := plugin_example
ifeq "$(OSTYPE)" "linux"
LIB_DEST := $(ARCH_DEST)/plugins/tools/$(TARGET)/$(REVISION)
else
LIB_DEST := $(VOBS)\release\$(ARCH_NAME)\bin\plugins
endif

MOCFILES := $(wildcard src/*.h)

MOCINCS := \
	 -I$(VOBS)/ui/common/qt \

UIFILES  := $(wildcard forms/*.ui)

QRCFILES := resources/icons.qrc

CPPSOURCES := $(wildcard src/*.cpp)

CPPINCS := \
	-I. \
	-I$(QT_DIR)/include/QtWidgets \
	-I$(QT_DIR)/include/QtCore \
	-I$(QT_DIR)/include/QtGui \
	-I$(VOBS)/ui/common/qt/ \
	-I$(VOBS)/lc-comp/cosmos \
	-I$(VOBS)/ui \

WIN_LIBS := \
    qt_common.lib \
    uipc.lib \
    uxi.lib \
    ubi.lib \

WIN_LIBPATHS := $(VOBS)\release\$(ARCH_NAME)\bin

COPY_SOURCES := config.xml
COPY_DEST :=$(LIB_DEST)

# If we're compiling for release, don't output qDebug()'s
ifeq "$(BUILD_TYPE)" "opt"
	OPTIMIZATION_OPTIONS += -DQT_NO_DEBUG_OUTPUT
endif

include $(VOBS)/build/make/qt.mk
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/library.mk
include $(VOBS)/build/make/copy.mk
