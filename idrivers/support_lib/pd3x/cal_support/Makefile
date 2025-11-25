include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION)

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/idrivers/config \
	-isystem $(BOOST_DIR)/include \

CPPSOURCES:= $(wildcard *.cpp)

TARGET:= PD3xCalSupport

LIBPATHS := -L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:= -lPhxInfrastruc -lCoreLib -lTesterBus -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
