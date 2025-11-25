include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS:=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

TARGET:= padps1Support
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/padps1/$(PADPS1_REVISION)

LDFLAGS += -Wl,--no-undefined
LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
