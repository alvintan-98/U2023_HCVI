include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dc_test/vi/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_ui \
	-I/vobs/dmd/system/include \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

WOPTIONS := -Wno-sign-compare -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
