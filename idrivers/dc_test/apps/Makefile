include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := dc_test
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dc_test/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

WOPTIONS := -Wno-sign-compare -Wno-switch

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/dc_test/apps/DCTEST.h

$(ARCH_DEST)/unison/ltx/include/dc_test/apps/DCTEST.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/dc_test/apps/DCTEST.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/dc_test/apps/DCTEST.h: DCTEST.h
	$(copy-file-without-doxygen)

