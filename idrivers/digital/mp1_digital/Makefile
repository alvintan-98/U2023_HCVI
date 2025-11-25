include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/mp1/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/support_lib \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/idrivers \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/mp_digital/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \

LIBS:= \
	-lLTXC_PHX_MP1 \
	-lMP1DiagPatternLoader \
	-lmp_digital_support \
	-lTesterBus \
	-lLTXC_PHX_MAINSTREET  \

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

