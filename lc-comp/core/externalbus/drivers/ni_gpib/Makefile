include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := NiGpib

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(GPIB_DIR) \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I$(VALGRIND_DIR)/include \

LIBS := -lExternalBus \
	-lGpibWrapper \
	-lusb-1.0 \

WOPTIONS := -Wno-unused-variable

INFRASTRUCTURE_TYPE:= EBUS
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/ni_gpib/$(EXTERNAL_BUS_REVISION)
LIBPATHS += \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
