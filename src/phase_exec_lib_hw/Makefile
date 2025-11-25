include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	identifyLibExecHw.cxx \
	GetLibraryRevision.cxx \
	primitives/FX1/FX1_BuildId.cxx \
	rtm/FX1/FX1_globals.cxx \
	rtus/FX1/FX1_RegSupport.cxx \
	4gl/class/levels/FX1/FX1_Levels_Stage3.cxx \
	4gl/class/GDT/FX1/FX1_GDT_USER.cxx \
	4gl/class/TIPattern/FX1/FX1_PatternLV_TS.cxx \
	4gl/class/pat_support/FX1/FX1_Segments_Stage3.cxx \
	4gl/class/pat_support/FX1/FX1_MemoryPageDescriptor.cxx \
	4gl/class/calibration/FX1/FX1_Calibration.cxx \
	tpa_lib/common/FX1/FX1_ev_TM_vi.cxx \
	tpa_lib/common/FX1/FX1_ev_TM_cbit.cxx \
	tpa_lib/common/FX1/evHsioIterators.cxx \

CPPFLAGS += \
	-pthread \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DLINUX_TARGET \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	-DC_PLUSPLUS \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/Hsio \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/ltx_ui \
	-I/vobs/src/diags/x_series/fx_digital/test_methods \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \

TARGET := exec_hw

LDFLAGS +=
LIBPATHS :=
LIBS += -loem_g -lutlResource

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

