include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

DRIVER:= dmm/3458a
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dmm/3458a/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(GPIB_DIR) \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \

LIBS := \
	-lTesterBus \
	-lRackInfrastruc \
	-lusb-1.0 \
	-lExternalBus \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
