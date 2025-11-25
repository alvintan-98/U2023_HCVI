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
	-I/vobs/idrivers \
	-I/vobs/diags \
	-I/vobs/src \

#    -I/vobs/ltx_libs/include \ ... fftw.h
#    -I/vobs/cx_test_programs/Maintenance/DctmChecker\.......................diagHelper.h, diagUtil.h
#    -I/vobs/testscape/Source/IDrivers/Sba\ .................................SbaIDriver.h, Dtt.h
#    -I/vobs/testscape/AppsLib/MathUtilLib\ .................................mathConstants.h
#    -I/vobs/testscape/Source/Core/fftlib/include\ ..........................fftw.h
#    -I/vobs/src/diags/reporting\............................................?
#    -I/vobs/testscape/Source\ ..............................................IDrivers/IDrivers.h
#    -I/vobs/source/include\ ................................................dev/UTLResource...
#    -I/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard\.......Chicklet.cpp LbSupport.cpp Pca9501.cpp etc...
#    -I/vobs/4gl/base/array\ .................................................?
#    -I/vobs/src/diags/x_series/dctm/test_methods\............................DCTM_ds1621.h
#    -I/vobs/vars/include/user................................................UnisonVars.h

TARGET := DctmCalibration

NO_RUNTEST := yes

WOPTIONS := -Wno-switch

include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk

MY_EXTRA_TARGETS:= DctmVerify
MY_EXTRA_LIBRARIES:= $(patsubst %,$(LIB_DEST)/%,$(MY_EXTRA_TARGETS))

# this rule must be after the one in library.mk
library:: $(MY_EXTRA_LIBRARIES)

$(MY_EXTRA_LIBRARIES): $(LIB_DEST)/$(TARGET)
	$(RM) -f $@
	(cd $(LIB_DEST); $(LN) -s $(notdir $<) $(notdir $@) )

clean::
	$(RM) -f $(MY_EXTRA_LIBRARIES)

