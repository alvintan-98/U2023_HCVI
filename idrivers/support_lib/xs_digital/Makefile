include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS_COMMON:= -DC_PLUSPLUS -DENABLE_DEBUG
CPPDEFS_EXEC:= -DPHASE_EXEC_LIB -DEXEC_LIB
CPPDEFS:= $(CPPDEFS_COMMON) -DPHASE_TPA -DTPA
$(LOCAL_DEST)/burst_support/XS_ExecSupportEXEC.o: CPPDEFS:= $(CPPDEFS_COMMON) $(CPPDEFS_EXEC) -DENVISION_TC

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/xs_digital/waveform_compiler \
	-I/vobs/idrivers/support_lib/xs_pattern_translator \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/objects \
	-I/vobs/source \
	-I/vobs/src \
	-I/vobs/vars/ \
	-isystem $(BOOST_DIR)/include/

CPPSOURCES:= $(wildcard */*.cpp)

TARGET:= xs_digital_support

LIBS += -lutl_digital -lutlResource -lTesterBus -lstgcore_lcsrv

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch  -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
