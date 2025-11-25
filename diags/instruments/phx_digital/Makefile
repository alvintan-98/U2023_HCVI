include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := Phx_Digital.so

CPPSOURCES := \
	$(wildcard *.cpp ) \

CPPINCS := \
	-I/vobs/dmd/system/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/systems/phx_system/configurator \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \


LIBS := \
	-lglobal_phx_digital \
	-lDiagCommonSupport \
	-lpthread \
	-ldiags \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \
	-lLTXC_PHX_MAINSTREET \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

