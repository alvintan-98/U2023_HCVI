include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
TARGET := UsbSerial

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

LIBS := \
	-lExternalBus \

WOPTIONS := -Wno-unused-variable

INFRASTRUCTURE_TYPE:= EBUS
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/usbSerial/$(EXTERNAL_BUS_REVISION)
LIBPATHS += -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
