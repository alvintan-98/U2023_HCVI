include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/source/include \
	-I/vobs/cx_test_programs/Maintenance/DctmChecker \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard \
	-I/vobs/testscape/AppsLib/MathUtilLib \
	-I/vobs/testscape/Source/Core/fftlib/include \
	-I/vobs/testscape/Source \
	-I/vobs/src/diags/x_series/dctm/test_methods \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/release/$(ARCH_NAME)/idrivers \
	-I/vobs/release/3pdi/include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/cx_test_programs \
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
	-I/vobs/ltx_sys \
	-I/vobs/diags/include \
	-I/vobs/diags \
	-I/vobs/testscape/Source/Envision/WinInclude/rdbu \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/src \

LIBS := \
    -lDCVDatalog

WOPTIONS := -Wno-switch

include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk

