include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/vi/gx1_ppmu/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS \
	-DSTAGE=3 \

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/sys/include \
	-I/vobs/source/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/config/infrastructures \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/object_access \
	-I/vobs/src/ev_com/include \
	-I/vobs/src/include \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/support_lib/include/ \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/gx1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/gx1/$(IDRIVERS_REVISION) \

LIBS := \
	-lUTLSupport \
	-lTesterBus \
	-lport_support \
	-lgx_digital_support \
	-lLTXC_PHX_GX1

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

