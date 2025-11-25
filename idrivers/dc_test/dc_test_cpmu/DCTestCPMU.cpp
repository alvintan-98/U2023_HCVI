////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// DCTEST Physical Driver for instruments with CPMU support.
////////////////////////////////////////////////////////////////////////////////
#include "UnisonDriver.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"

using namespace std;

////////////////////////////////////////////////////////////////////////////////
// Driver class

class DCTEST_CPMU_DRIVER : public UTL_DRIVER
{
public:
	vector<UTL_DRIVER*> SupportedVIDrivers;
	vector<UTL_DRIVER*> SupportedCPMUDrivers;
	vector<UTL_DRIVER*> SupportedDigitalDrivers;
    
    // Constructor - register hardware types
    DCTEST_CPMU_DRIVER();

    // Create and register properties
    void Initialize (UTL_DRIVER_MODE driver_mode );

	// See if this driver can be unloaded
    void SetBoardIDs (vector<UTL_BOARD_ENTRY>&crate_board_info, 
    				  bool &OkayToUnload);
};

DCTEST_CPMU_DRIVER::DCTEST_CPMU_DRIVER() 
    : UTL_DRIVER("dc_test_cpmu", DCTEST_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    RegisterHardwareType("AWGHSB");
    RegisterHardwareType("AWGHSB_BASELINE_2");
    RegisterHardwareType("AWGHSB_BASELINE_3");
    RegisterHardwareType("SWGHSB");
    RegisterHardwareType("DIGHSB");
    RegisterHardwareType("DIGHSB_BASELINE_3");
}

void DCTEST_CPMU_DRIVER::SetBoardIDs (vector<UTL_BOARD_ENTRY>&crate_board_info, 
									 bool &OkayToUnload)
{
	// Make sure the driver stays loaded if proper boards can be found:
    OkayToUnload = true;
	for (int board = 0; board < crate_board_info.size(); board++)
		if (strstr((const char *)(crate_board_info[ board ].brd_name), "AWGHSB") ||
         	strstr((const char *)(crate_board_info[ board ].brd_name), "SWGHSB") ||
            strstr((const char *)(crate_board_info[ board ].brd_name), "DIGHSB"))
		{
			OkayToUnload = false;
			break;
		}
}			      

static DCTEST_CPMU_DRIVER  	*DCTestCPMUDriver = NULL;

////////////////////////////////////////////////////////////////////////////////
// Execute property

class DCTEST_CPMU_PR_EXECUTE: public DCTEST_EXECUTIVE
// This property implements the Measure statement
{
public:    
	DCTEST_CPMU_PR_EXECUTE(const vector<UTL_DRIVER*>& supported_vi_drivers,
    					   const vector<UTL_DRIVER*>& supported_cpmu_drivers,
                           const vector<UTL_DRIVER*>& supported_digital_drivers) : 
		DCTEST_EXECUTIVE (supported_vi_drivers,
        				  supported_cpmu_drivers,
                          supported_digital_drivers) {}
	bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool DCTEST_CPMU_PR_EXECUTE::Validate (const utl_IPinML& pins, 
									 const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (const UTL_DCTEST_EXECUTE_STRUCT&)value;
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
    	*(DCTestPropMan->GetCurrentPins()), setup))
        return false;    

   	return ValidateCPMU (pins, st, setup);
}

bool DCTEST_CPMU_PR_EXECUTE::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (const UTL_DCTEST_EXECUTE_STRUCT&)value;
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
    	*(DCTestPropMan->GetCurrentPins()), setup))
        return false;    

	return ValidateCPMU (hw_type, pin_index, st, setup);
}
  
void DCTEST_CPMU_PR_EXECUTE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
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
        GetConstraints (CPMUPropMan, SupportedCPMUDrivers,
        				CPMU_PR_MEASURE_DELAY_PM1D, pins, setup->MeasureDelays, dummy);
    }    

	// Turns off the property validation, because we just did it in the Validate 
    // method:
    UTL_PROPERTY_MANAGER::SetPropertyValidation (false);

	// Do the measure:
    MeasureCPMU (pins, st, setup);

	// Turns the property validation back on:
    UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
}

////////////////////////////////////////////////////////////////////////////////
// Read results property

class DCTEST_CPMU_PR_READ_MEASURE: public DCTEST_READ_MEASURE
{
public:
    DCTEST_CPMU_PR_READ_MEASURE(const vector<UTL_DRIVER*>& supported_vi_drivers,
    	const vector<UTL_DRIVER*>& supported_cpmu_drivers) : 
		DCTEST_READ_MEASURE (supported_vi_drivers, supported_cpmu_drivers) {}

	void Read (const utl_IPinML& pins, FloatM1D& value) 
	{
    	// Get the setup for the given pins:
    	UTL_DCTEST_PIN_GROUP_SETUP* setup;
    	if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetSetup (
        	*(DCTestPropMan->GetCurrentPins()), setup))
            return;

    	ReadCPMU (pins, value);
    }
};
            
////////////////////////////////////////////////////////////////////////////////
// End of the properties

void DCTEST_CPMU_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
    // Create the arrays of supported drivers:
    UTL_DRIVER* driver;
    UTL_DRIVER_MANAGER* DriverMan = UTL_DRIVER_MANAGER::GetDriverManager();

    driver = DriverMan->GetDriver("cpmu_x");
    if (driver) SupportedCPMUDrivers.push_back(driver);

	// Register poperties:
    RegisterProperty (new DCTEST_CPMU_PR_EXECUTE(SupportedVIDrivers, 
    	SupportedCPMUDrivers, SupportedDigitalDrivers));
    RegisterProperty (new DCTEST_CPMU_PR_READ_MEASURE(SupportedVIDrivers,
    	SupportedCPMUDrivers));
}

extern "C" UTL_DRIVER* get_dc_test_cpmu_driver_instance()
{
    if (!DCTestCPMUDriver)
        DCTestCPMUDriver = new DCTEST_CPMU_DRIVER();
    return DCTestCPMUDriver;
}
