include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := InfrastrucSupport

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source/include/user \

CPPSOURCES := $(wildcard */*.cpp)

LIBS := -lInstrGeneric -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lsys

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	configuration/PluginFinder.h \
	loadboard/FingerChickletModule.h \
	loadboard/LoadBoard.h \

COPY_DEST    := $(TARGET_DEST)/3pdi/include/config/infrastructures/InfrastrucSupport

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
