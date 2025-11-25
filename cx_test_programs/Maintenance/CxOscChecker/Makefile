include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(GPIB_DIR) \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/release/$(ARCH_NAME)/idrivers/system \
	-I/vobs/release/3pdi/$(ARCH_NAME)/include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/cx_test_programs/Maintenance/DutSiteCommon \
	-I/vobs/cx_test_programs/Maintenance/Rf16Lib \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/objects/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/diags/include \
	-I/vobs/testscape/Source/Envision/WinInclude/rdbu \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

LIBS +=  \
	-ldiags \
	-lsystem \
	-lusb-1.0 \
	-lGpibWrapper \

LIBPATHS += \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../idrivers/required/system/apps/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk


