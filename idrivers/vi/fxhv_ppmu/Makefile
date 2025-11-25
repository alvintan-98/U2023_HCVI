include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/vi/fxhv_ppmu/$(IDRIVERS_REVISION)

CPPDEFS := -DPHASE_EXEC_LIB

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/src/include \
	-I/vobs/bifs/include/user \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS := -lxs_digital_support -lxs_pattern_translator -lutl_digital

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

