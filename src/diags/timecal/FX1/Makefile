include /vobs/lc-comp/cosmos/environment/make/base.mk  
ifeq "$(BUILD_TYPE)" "opt"
    OPTIMIZATION_OPTIONS :=
endif

CXXSOURCES := \

CPPFLAGS += \
	-pthread \
	-fnon-call-exceptions

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DEXCLUDE_DATACORE \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-D_POSIX_C_SOURCE=199506L \
	-D__EXTENSIONS__ \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS

CPPINCS := \
	-I. \
	-I/vobs/diags/include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/testscape/Source/IDrivers/MeterMan \
	-I/vobs/testscape/Source/Core \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/cx_test_programs/Maintenance/DutSiteCommon \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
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
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/usr/X11R6/include \

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CXXOBJECTS)

