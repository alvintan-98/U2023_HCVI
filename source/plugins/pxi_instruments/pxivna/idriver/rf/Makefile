include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := pxivnaRf
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/rf/pxivna/$(PXIVNA_REVISION)

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/3pdi/include \
	-I/vobs/release/3pdi/include/dev \
	-I/vobs/release/$(ARCH_NAME)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I../../support/ \

LIBPATHS := \

LIBS:= \
	-lTesterBus

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
