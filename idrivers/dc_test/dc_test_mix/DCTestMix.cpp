////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// DCTEST Physical Driver for a VI and CPMU mix.
// This is a high-level driver that calls the VI or CPMU physical drivers based
// on the specified force and measure ranges.
////////////////////////////////////////////////////////////////////////////////
#include "UnisonDriver.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "target_name.h"

using namespace std;

////////////////////////////////////////////////////////////////////////////////
// Driver class

class DCTEST_MIX_DRIVER : public UTL_DRIVER
{
public:
	vector<UTL_DRIVER*> SupportedVIDrivers;
	vector<UTL_DRIVER*> SupportedCPMUDrivers;
	vector<UTL_DRIVER*> SupportedDigitalDrivers;
    
    // Constructor - register hardware types
    DCTEST_MIX_DRIVER();

    // Create and register properties
    void Initialize (UTL_DRIVER_MODE driver_mode );

	// See if this driver can be unloaded
    void SetBoardIDs (vector<UTL_BOARD_ENTRY>&crate_board_info, 
    				  bool &OkayToUnload);
};

DCTEST_MIX_DRIVER::DCTEST_MIX_DRIVER() 
    : UTL_DRIVER("dc_test_mix", DCTEST_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
	RegisterHardwareType("FX1");
	RegisterHardwareType("FX2");
	RegisterHardwareType("FXHV");
	RegisterHardwareType("FXHS");
}

void DCTEST_MIX_DRIVER::SetBoardIDs (vector<UTL_BOARD_ENTRY>&crate_board_info, 
									 bool &OkayToUnload)
{
	// Make sure the driver stays loaded if proper boards can be found:
    OkayToUnload = true;
	for (int board = 0; board < crate_board_info.size(); board++)
		if (strstr((const char *)(crate_board_info[ board ].brd_name), "TMBDFX"))
		{
			OkayToUnload = false;
			break;
		}
}			      

static DCTEST_MIX_DRIVER *DCTestMixDriver = NULL;

////////////////////////////////////////////////////////////////////////////////
// Execute property

class DCTEST_MIX_PR_EXECUTE: public DCTEST_EXECUTIVE
// This property implements the Measure statement
{
public:    
	DCTEST_MIX_PR_EXECUTE(const vector<UTL_DRIVER*>& supported_vi_drivers,
    					  const vector<UTL_DRIVER*>& supported_cpmu_drivers,
                          const vector<UTL_DRIVER*>& supported_digital_drivers) : 
		DCTEST_EXECUTIVE (supported_vi_drivers,
        				  supported_cpmu_drivers,
                          supported_digital_drivers) {}
	bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    static OPTIMIZATION_METHOD LastOptimizationMethod;
};

OPTIMIZATION_METHOD DCTEST_MIX_PR_EXECUTE::LastOptimizationMethod;

bool DCTEST_MIX_PR_EXECUTE::Validate (const utl_IPinML& pins, 
									 const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (UTL_DCTEST_EXECUTE_STRUCT&)value;

    // Get the setup for the given pins:
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    PinML						*cpmu_pins, *ppmu_pins;
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetMixedSetup (
    	*(DCTestPropMan->GetCurrentPins()), pins, SupportedVIDrivers,
        st.OptimizationMethod,
        cpmu_pins, ppmu_pins, setup))
        return false;

	bool ret = true;
    
    if (ppmu_pins->GetNumPins())
    {
    	if (cpmu_pins->GetNumPins())
        {
    		utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*ppmu_pins));
    		ret = ValidateVI (pins, st, setup);
        	utl_IPinML::UnsetFilter();
        }
        else    
    		ret = ValidateVI (pins, st, setup);
    }

    if (cpmu_pins->GetNumPins())
    {
    	if (ppmu_pins->GetNumPins())
        {
    		utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*cpmu_pins));
    		ret = ret && ValidateCPMU (pins, st, setup);
        	utl_IPinML::UnsetFilter();
        }
        else    
    		ret = ret && ValidateCPMU (pins, st, setup);
    }    

    return ret;
}

bool DCTEST_MIX_PR_EXECUTE::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (UTL_DCTEST_EXECUTE_STRUCT&)value;

    // Get the setup for the given pins:
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    PinML						*cpmu_pins, *ppmu_pins;
    const PinML* current_pins = DCTestPropMan->GetCurrentPins();
    if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetMixedSetup (
    	*current_pins, UTL_GetInternalPinML(*current_pins), 
        SupportedVIDrivers,
        st.OptimizationMethod, cpmu_pins, ppmu_pins, setup))
        return false;

	// Check if atleast the CPMU can do it.
	return ValidateCPMU (hw_type, pin_index, st, setup);
}
  
void DCTEST_MIX_PR_EXECUTE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	const UTL_DCTEST_EXECUTE_STRUCT& st = (UTL_DCTEST_EXECUTE_STRUCT&)value;
    // We are not checking the task in the struct, because the Validate does 
    // that upfront.
    
     // Get the setup for the given pins:
    UTL_DCTEST_PIN_GROUP_SETUP* setup;
    PinML						*cpmu_pins, *ppmu_pins;
    UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetMixedSetup (
    	*(DCTestPropMan->GetCurrentPins()), pins, 
        SupportedVIDrivers, st.OptimizationMethod,
        cpmu_pins, ppmu_pins, setup);

    // Save the measure parameters in the setup so that the user can get them 
    // with GetInfo:
    setup->SettlingDelay = st.SettlingDelay;
    setup->Sequence = st.Sequence;
    setup->MeasureMethod = st.MeasureMethod;
    LastOptimizationMethod = st.OptimizationMethod;
    
    // Save the measure delay if not UTL_VOID:
    if (st.MeasureDelay.Valid())
    	setup->MeasureDelays = st.MeasureDelay;

	// Turns off the property validation, because we just did it in the Validate 
    // method:
    UTL_PROPERTY_MANAGER::SetPropertyValidation (false);

	// For performance reasons do the pin filtering only if both the CPMU 
    // and PPMU are required:            
	// Handle the PPMU measurements:
    if (ppmu_pins->GetNumPins())
    {
    	if (cpmu_pins->GetNumPins())
    		utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*ppmu_pins));

    	// Use the minimum delay constraint if UTL_VOID is passed:
        if (!st.MeasureDelay.Valid())
        {
    		FloatM1D dummy (pins.GetNumPins());
        	// Accumulate the delays for the given HW types in the setup object:
        	GetConstraints (VIPropMan, SupportedVIDrivers,
            				VI_PR_MEASURE_DELAY, pins, setup->MeasureDelays, dummy);
        }

		// Do the measure:
		if (st.MeasureMethod == MEASURE_PARALLEL)
    		MeasureVIParallel (pins, st, setup);
    	else     
    		MeasureVISerial (pins, st, setup);
        
	    if (cpmu_pins->GetNumPins())
        	utl_IPinML::UnsetFilter();
    }

	// Handle the CPMU measurements:
    if (cpmu_pins->GetNumPins())
    {
    	if (ppmu_pins->GetNumPins())
    		utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*cpmu_pins));

    	// Use the minimum delay constraint if UTL_VOID is passed:
        if (!st.MeasureDelay.Valid())
        {
    		FloatM1D dummy (pins.GetNumPins());
        	// Accumulate the delays for the given HW types in the setup object:
        	GetConstraints (CPMUPropMan, SupportedCPMUDrivers,
            				CPMU_PR_MEASURE_DELAY_PM1D, pins, setup->MeasureDelays, dummy);
        }

		// Do the measure:
    	MeasureCPMU (pins, st, setup);
        
    	if (ppmu_pins->GetNumPins())
	        utl_IPinML::UnsetFilter();
    }

	// Turns the property validation back on:
    UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
}

////////////////////////////////////////////////////////////////////////////////
// Read results property

class DCTEST_MIX_PR_READ_MEASURE: public DCTEST_READ_MEASURE
{
public:
    DCTEST_MIX_PR_READ_MEASURE(const vector<UTL_DRIVER*>& supported_vi_drivers,
    	const vector<UTL_DRIVER*>& supported_cpmu_drivers) : 
		DCTEST_READ_MEASURE (supported_vi_drivers, supported_cpmu_drivers) {}

	void Read (const utl_IPinML& pins, FloatM1D& value) 
	{
    	// Get the setup for the given pins:
    	UTL_DCTEST_PIN_GROUP_SETUP* setup;
    	PinML						*cpmu_pins, *ppmu_pins;
    	if (!UTL_DCTEST_SETUP_MANAGER::GetInstance()->GetMixedSetup (
    		*(DCTestPropMan->GetCurrentPins()), pins, 
            SupportedVIDrivers,
            DCTEST_MIX_PR_EXECUTE::LastOptimizationMethod,
        	cpmu_pins, ppmu_pins, setup))
			return;

		// For performance reasons do the pin filtering only if both the CPMU 
        // and PPMU are required:            
    	if (ppmu_pins->GetNumPins())
    	{
    		if (cpmu_pins->GetNumPins())
    			utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*ppmu_pins));

        	if (setup->MeasureMethod == MEASURE_PARALLEL)
    			ReadVIParallel (pins, value);
            else    
    			ReadSerial (pins, value);

	  		if (cpmu_pins->GetNumPins())
        		utl_IPinML::UnsetFilter();
		}
        
		if (cpmu_pins->GetNumPins())
    	{
        	if (ppmu_pins->GetNumPins())
    			utl_IPinML::SetPinFilter (UTL_GetInternalPinML(*cpmu_pins));
                
    		ReadCPMU (pins, value);
        	
            if (ppmu_pins->GetNumPins())
        		utl_IPinML::UnsetFilter();
    	}    
    }
};
            
////////////////////////////////////////////////////////////////////////////////
// End of the driver class

void DCTEST_MIX_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
    // Create the arrays of supported drivers:
    UTL_DRIVER* driver;
    UTL_DRIVER_MANAGER* DriverMan = UTL_DRIVER_MANAGER::GetDriverManager();

    driver = DriverMan->GetDriver("fx1_ppmu");
    if (driver) SupportedVIDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fx2_ppmu");
    if (driver) SupportedVIDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fxhs_ppmu");
    if (driver) SupportedVIDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fxhv_ppmu");
    if (driver) SupportedVIDrivers.push_back(driver);
    driver = DriverMan->GetDriver("global_vi");
    if (driver) SupportedVIDrivers.push_back(driver);

    driver = DriverMan->GetDriver("fx1_digital");
    if (driver) SupportedDigitalDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fx2_digital");
    if (driver) SupportedDigitalDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fxhs_digital");
    if (driver) SupportedDigitalDrivers.push_back(driver);
    driver = DriverMan->GetDriver("fxhv_digital");
    if (driver) SupportedDigitalDrivers.push_back(driver);


    driver = DriverMan->GetDriver("cpmu_x");
    if (driver) SupportedCPMUDrivers.push_back(driver);

	// Register poperties:
    RegisterProperty (new DCTEST_MIX_PR_EXECUTE(SupportedVIDrivers, 
    	SupportedCPMUDrivers, SupportedDigitalDrivers));
    RegisterProperty (new DCTEST_MIX_PR_READ_MEASURE(SupportedVIDrivers,
    	SupportedCPMUDrivers));
}

extern "C" UTL_DRIVER* get_dc_test_mix_driver_instance()
{
    if (!DCTestMixDriver)
        DCTestMixDriver = new DCTEST_MIX_DRIVER();
    return DCTestMixDriver;
}
