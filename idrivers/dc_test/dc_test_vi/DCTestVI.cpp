/*************************************************************************\
* (c) Copyright 2009-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009-2017, Todor Petrov
// DCTEST Physical Driver for VI instruments
// This is a high-level driver that calls the VI drivers.
////////////////////////////////////////////////////////////////////////////////
#include "UnisonDriver.h"
#include "config/phx_dps1/DPS1Globals.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "config/phx_gx1/GX1Globals.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "config/phx_mp1/MP1Globals.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "config/phx_vi100/VI100Globals.h"
#include "config/phx_vi1/VI1Globals.h"
#include "config/phx_vis72/VIS72Globals.h"
#include "config/xseries_hsio/HSIOGlobals.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"
#include "utl_support/UTLDMDGlobals.h"

using namespace LTXC;

////////////////////////////////////////////////////////////////////////////////
// Driver class

class DCTEST_VI_DRIVER : public UTL_DRIVER
{
public:
    std::vector<UTL_DRIVER*> SupportedVIDrivers;
    std::vector<UTL_DRIVER*> SupportedCPMUDrivers;
    std::vector<UTL_DRIVER*> SupportedDigitalDrivers;
    
    // Constructor - register hardware types
    DCTEST_VI_DRIVER();

    // Create and register properties
    void Initialize (UTL_DRIVER_MODE driver_mode );

    // See if this driver can be unloaded
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &okayToUnload);
};

DCTEST_VI_DRIVER::DCTEST_VI_DRIVER() :
    UTL_DRIVER("dc_test_vi", DCTEST_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    RegisterHardwareType("VI16");
    RegisterHardwareType("VI16B");
    RegisterHardwareType("OVI");
    RegisterHardwareType("HCOVI");
    RegisterHardwareType("PPVI");
    RegisterHardwareType("HVVI");
    RegisterHardwareType("QFVI");
    RegisterHardwareType("PADPS1");
    RegisterHardwareType(UTL_HWTYPE_HSIO_TX);
    RegisterHardwareType(UTL_HWTYPE_HSIO_RX);

    RegisterHardwareType(UTL_DMD_HWTYPE_DPS16);
    RegisterHardwareType(UTL_DMD_HWTYPE_VIS16);
    RegisterHardwareType(UTL_DMD_HWTYPE_HDVI);
    RegisterHardwareType(UTL_DMD_HWTYPE_AWGMW);
    RegisterHardwareType(UTL_DMD_HWTYPE_DIGMW);
    RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_16, UTL_DMD_DIGITAL_TYPE_DD1096);
    RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
    RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);

    RegisterHardwareType(UTL_PHX_HWTYPE_MP1, UTL_PHX_DIGITAL_TYPE_MP1);
    RegisterHardwareType(UTL_PHX_HWTYPE_GX1, UTL_PHX_DIGITAL_TYPE_GX1);
    RegisterHardwareType(UTL_PHX_HWTYPE_GX1_256, UTL_PHX_DIGITAL_TYPE_GX1);
    RegisterHardwareType(PHX_VIS72::UTL_PHX_HWTYPE_PMVIx.c_str());
    RegisterHardwareType(UTL_PHX_HWTYPE_DPS1);
    RegisterHardwareType(UTL_PHX_HWTYPE_DPS1_AS_DPS16);
    RegisterHardwareType(UTL_PHX_HWTYPE_VI1);
    RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_TX, UTL_PHX_DIGITAL_TYPE_HSI);
    RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_RX);
    RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_TX);
    RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_RX);
    RegisterHardwareType(PHX_PD3x::UTL_PHX_HWTYPE_PD3x, PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD);
    RegisterHardwareType(PHX_FPVI::UTL_HWTYPE_FPVI);
    RegisterHardwareType(LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_16, LTXC::PHX_VI100::UTL_PHX_FAMILY_NAME_VI100);
    RegisterHardwareType(LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_32, LTXC::PHX_VI100::UTL_PHX_FAMILY_NAME_VI100);
}

void DCTEST_VI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &okayToUnload)
{
    // Make sure the driver stays always loaded, because all configs have VIs:
    okayToUnload = false;
}			      

static DCTEST_VI_DRIVER *DCTestVIDriver = NULL;

////////////////////////////////////////////////////////////////////////////////
// Execute property

class DCTEST_VI_PR_EXECUTE: public DCTEST_EXECUTIVE
// This property implements the Measure statement
{
public:    
	DCTEST_VI_PR_EXECUTE(const std::vector<UTL_DRIVER*>& supported_vi_drivers,
	                     const std::vector<UTL_DRIVER*>& supported_cpmu_drivers,
	                     const std::vector<UTL_DRIVER*>& supported_digital_drivers) :
		DCTEST_EXECUTIVE (supported_vi_drivers,
		                  supported_cpmu_drivers,
		                  supported_digital_drivers) {}
	bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool DCTEST_VI_PR_EXECUTE::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (const UTL_DCTEST_EXECUTE_STRUCT&)value;
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
    	*(DCTestPropMan->GetCurrentPins()), setup))
        return false;    

   	return ValidateVI (pins, st, setup);
}

bool DCTEST_VI_PR_EXECUTE::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (const UTL_DCTEST_EXECUTE_STRUCT&)value;
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
    	*(DCTestPropMan->GetCurrentPins()), setup))
        return false;    

	return ValidateVI (hw_type, pin_index, st, setup);
}

void DCTEST_VI_PR_EXECUTE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (UTL_DCTEST_EXECUTE_STRUCT&)value;
    // We are not checking the task in the struct, because the Validate does 
    // that upfront.
    
    // Get the setup for the given pins:
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
    	*(DCTestPropMan->GetCurrentPins()), setup);

    // Save the measure parameters in the setup so that the user can get them 
    // with GetInfo:
    setup->SettlingDelay = st.SettlingDelay;
    setup->Sequence = st.Sequence;
    setup->MeasureMethod = st.MeasureMethod;
    
    // Get the minimum measure delay constraints if UTL_VOID is passed:
    if (st.MeasureDelay.Valid())
    	setup->MeasureDelays = st.MeasureDelay;
    else 
    {
    	FloatM1D dummy (pins.GetNumPins());
        // Accumulate the delays for the given HW types in the setup object:
        GetConstraints (VIPropMan, SupportedVIDrivers, 
        				VI_PR_MEASURE_DELAY, pins, setup->MeasureDelays, dummy);
    }    

	// Turns off the property validation, because we just did it in the Validate 
    // method. Then turn on the property validation after the write is done.
    // RAII is a good practice to make sure the turn-on action will be executed
    // even though an exception is thrown.
    struct ValidateFlagPusher {
        ValidateFlagPusher() { UTL_PROPERTY_MANAGER::SetPropertyValidation (false); }
        ~ValidateFlagPusher() { UTL_PROPERTY_MANAGER::SetPropertyValidation (true); }
    } localPusher;

	// Do the measure:
	if (st.MeasureMethod == MEASURE_PARALLEL)
    	MeasureVIParallel (pins, st, setup);
    else     
    	MeasureVISerial (pins, st, setup);
}
  

////////////////////////////////////////////////////////////////////////////////
// Read results property

class DCTEST_VI_PR_READ_MEASURE: public DCTEST_READ_MEASURE
{
public:
	DCTEST_VI_PR_READ_MEASURE(const std::vector<UTL_DRIVER*>& supported_vi_drivers,
	                          const std::vector<UTL_DRIVER*>& supported_cpmu_drivers) :
		DCTEST_READ_MEASURE (supported_vi_drivers, supported_cpmu_drivers) {}

	void Read (const utl_IPinML& pins, FloatM1D& value) 
	{
    	// Get the setup for the given pins:
    	UTL_DCTEST_PIN_GROUP_SETUP* setup;
    	if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
        	*(DCTestPropMan->GetCurrentPins()), setup))
            return;

        if (setup->MeasureMethod == MEASURE_PARALLEL)
    		ReadVIParallel (pins, value);
        else
    		ReadSerial (pins, value);
    }
};
            
////////////////////////////////////////////////////////////////////////////////
// End of the properties

void DCTEST_VI_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
    // Create the arrays of supported drivers:
    UTL_DRIVER* driver;
    UTL_DRIVER_MANAGER* DriverMan = UTL_DRIVER_MANAGER::GetDriverManager();

    char const *const driverNamesVi[] = {
        "vi16",
        "ovi",
        "hcovi",
        "hvvi",
        "qfvi",
        "padps1",
        "awgmw_ppmu",
        "digmw_ppmu",
        "dpin96_ppmu",
        "dps16",
        "hdvi",
        "vis16",
        "hsio_ppmu",
        "hsi2x_ppmu",
        "mp1_ppmu",
        "gx1_ppmu",
        "pmvix_vi",
        "dps1",
        "vi1",
        "pd3x",
        PHX_FPVI::UTL_DRIVER_NAME_FPVI,
        LTXC::VI100_VI::DRIVER_NAME,
    };
    for (auto const &driverName : driverNamesVi) {
        driver = DriverMan->GetDriver(driverName);
        if (driver)
            SupportedVIDrivers.push_back(driver);
    }

    char const *const driverNamesDigital[] = {
        "dpin96_digital",
        "mp1_digital",
        "gx1_digital",
        "pd3x_digital",
    };
    for (auto const &driverName : driverNamesDigital) {
        driver = DriverMan->GetDriver(driverName);
        if (driver)
            SupportedDigitalDrivers.push_back(driver);
    }

    // Register properties:
    RegisterProperty (new DCTEST_VI_PR_EXECUTE (SupportedVIDrivers, 
    	SupportedCPMUDrivers, SupportedDigitalDrivers));
    RegisterProperty (new DCTEST_VI_PR_READ_MEASURE (SupportedVIDrivers,
    	SupportedCPMUDrivers));
}

extern "C" UTL_DRIVER* get_dc_test_vi_driver_instance()
{
    if (!DCTestVIDriver)
        DCTestVIDriver = new DCTEST_VI_DRIVER();
    return DCTestVIDriver;
}
