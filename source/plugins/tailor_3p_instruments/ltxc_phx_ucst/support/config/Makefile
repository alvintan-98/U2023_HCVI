include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS :=
CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
    -I/vobs/source \

CPPSOURCES := \
    $(wildcard *.cpp) \

TARGET := UcstConfigSupport
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/ucst/$(UCST_REVISION)

LIBS := \
    -lCosmLib \
    -lCoreLib \
    -lTesterBus \
    -lInstrGeneric \

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LDFLAGS += \
	-Wl,--no-undefined \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
