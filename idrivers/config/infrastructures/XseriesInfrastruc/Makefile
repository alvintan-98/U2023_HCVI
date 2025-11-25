include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := XseriesInfrastruc

CPPDEFS:= -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

CPPSOURCES := $(wildcard */*.cpp)

LIBS := -lInstrGeneric -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lInfrastrucSupport

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
