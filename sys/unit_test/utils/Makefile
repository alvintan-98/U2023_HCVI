include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := \
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	-DLINUX \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/idrivers \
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
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/plugins/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/source/include/user \
	-I/vobs/source/plugins/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/source/plugins/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

CPPSOURCES := \
	EnvSetup.cpp \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

