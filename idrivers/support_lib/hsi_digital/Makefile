include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS_COMMON:= -DC_PLUSPLUS -DSTAGE=3 -DVX6 -DENABLE_DEBUG 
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
	-I/vobs/idrivers/support_lib/helios_sv3 \
	-I/vobs/idrivers/support_lib/hsi_digital \
	-I/vobs/idrivers/support_lib/hsi_digital/pattern \
	-I/vobs/idrivers/support_lib/hsi_digital/burst \
	-I/vobs/idrivers/support_lib/hsi_digital/waveform_compile \
	-I/vobs/idrivers/support_lib/phx_digital \
	-I/vobs/vars/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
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
	-lTesterBus -lutl_digital -lphx_digital_support -lCosmLib -lCoreLib  \

TARGET:= hsi_digital_support

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

