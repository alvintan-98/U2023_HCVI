include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := diags

CPPSOURCES := \
	$(wildcard *.cpp) \
	$(wildcard */*.cpp) \

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DUNISON \
	-DEXCLUDE_DATACORE \

CPPINCS := \
	-I$(GPIB_DIR) \
	-I/vobs/idrivers \
	-I/vobs/sys/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/vars \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/diags/libdiags \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
    -I/vobs/ltx_libs/include \
	-I/vobs/dmd/system/include \
    -I/vobs/diags/common/support\
    -I/vobs/ltx_sys/fftw \
	-I/vobs/idrivers/system/diag \
	-I/vobs/lc-comp/core \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \
	-I/user/tools/linux/Development/gsl/v1.9/2.6.32/i686/include \

LIBS:= \
	-lDMDDmm \
	-lDCVDatalog \
	-lTesterBus \
	-lgsl \
	-lgslcblas \
	-lPhxInfrastruc \
	-lGpibWrapper \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

