include  /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ltx_mtp_exec

CXXSOURCES := \
	tc_wrappers.cxx \
	queues.cxx \

CPPDEFS := \
	-DENVISION \
	-DLINUX \
	-DLINUX_TARGET \
	-DPHASE_EXEC_LIB \
	-DENVISION_TC \

CPPINCS := \
	-I.. \
	-I/vobs/idrivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/user \
	-I/vobs/source/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \
	-isystem $(BOOST_DIR)/include \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

