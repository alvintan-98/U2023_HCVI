include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := vt1

LIB_DEST := /vobs/idrivers/common/unit_test/$(ARCH_NAME)/idrivers/required/g1/vt1/1.0

CPPDEFS := \
	-DC_PLUSPLUS \

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
    -isystem $(BOOST_DIR)/include \

WOPTIONS := -Wno-switch -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

