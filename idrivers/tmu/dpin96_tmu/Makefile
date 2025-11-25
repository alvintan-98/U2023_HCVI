include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/tmu/dpin96_tmu/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DDIAMOND_LINUX \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/common \
	-I/vobs/idrivers \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS := -lUTLSupport -ld96_digital_support

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
