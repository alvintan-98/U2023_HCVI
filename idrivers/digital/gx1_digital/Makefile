include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/digital/gx1/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/support_lib/gx_digital \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/diags/instruments/gx1 \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/gx1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/gx1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../required/digital/global_phx/$(IDRIVERS_REVISION) \

LIBS:= \
	-lGX1DiagPatternLoader \
	-lglobal_phx_digital \
	-lTesterBus \
	-lgx_digital_support \
	-lLTXC_PHX_GX1 \
	-lLTXC_PHX_MAINSTREET \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

 
