include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION)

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

CPPSOURCES:= $(wildcard */*.cpp)

TARGET:= AT1xConfigSupport

LIBS:= -lPhxInfrastruc -lCoreLib -lTesterBus -lCosmLib

LIBPATHS := -L/vobs/release/$(ARCH_NAME)/plugins/support/at1x/$(AT1X_REVISION) \
			-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

WOPTIONS := -Wno-parentheses -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
