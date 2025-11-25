include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := evxaStressTest
BIN_DEST := $(INHOUSE)/bin

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src/include \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/lc-comp/cosmos \

WOPTIONS := -Wno-unused-variable

LIBS    := -levxa -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Override the default

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB)/vendor \

