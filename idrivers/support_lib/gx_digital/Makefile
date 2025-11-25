include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS_COMMON:= -DC_PLUSPLUS -DSTAGE=3 -DVX6 -DENABLE_DEBUG -DGX_LINUX
CPPDEFS_EXEC:= -DPHASE_EXEC_LIB -DEXEC_LIB
CPPDEFS:= $(CPPDEFS_COMMON) -DPHASE_TPA -DTPA

CPPINCS := \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/gx \
	-I/vobs/idrivers/support_lib/gx_digital \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers/support_lib/gx_digital/cal_support \
	-I/vobs/idrivers/support_lib/phx_digital \
	-I/vobs/vars/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \
	-I$(VALGRIND_DIR)/include \

CPPSOURCES:= $(wildcard */*.cpp)

LIBS := \
	-lTesterBus -lutl_digital -lphx_digital_support -lCosmLib -lCoreLib -lgx_config_support \

TARGET:= gx_digital_support

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

