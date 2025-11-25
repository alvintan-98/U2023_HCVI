include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := RackInfrastruc

# Library section
CPPDEFS:= -DC_PLUSPLUS

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
    -isystem $(BOOST_DIR)/include \

LIBS:= -lInstrGeneric -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lInfrastrucSupport -lRssgs -lExternalBus

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

