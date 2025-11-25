////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// The DCTest setup manager takes care of the storage and access to setup
// information needed by the DCTest drivers. 
// What is specific is that the setups can be pushed in with pins or pin groups
// that may differ from the pin or the pin group a setup is extracted with.
// In other words, bits and pieces come in and the output at any given time may
// be a subset of the input. In the legacy this is implemented by storing the
// setup on a per channel basis, i.e. there is allocated space for one setup for
// every possible tester resource. In the Unison implementation here we are
// storing the setups on a per device pin basis and using the PGID to find it.
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "utl_PinML.h"
#include "dev/UTLDCTestSetupManager.h"

using namespace std;

UTL_DCTEST_SETUP_MANAGER* UTL_DCTEST_SETUP_MANAGER::Instance = NULL;

UTL_DCTEST_SETUP_MANAGER::UTL_DCTEST_SETUP_MANAGER():
	LastSetupPtr (NULL), LastPins (UTL_VOID), 
    SetupType (UTL_DCTEST_SETUP_PIN_BASED),
	ChannelSetups(UTL_RESOURCE_MANAGER::instance()->GetMaxResource(), 
    			  (UTL_DCTEST_CHANNEL_SETUP*)NULL),
    LastOptimizationMethod ((OPTIMIZATION_METHOD)-1)              
{
    // Get the property managers we need to work with:
    VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	PrintDebugInfo = (getenv("DCTEST_DEBUG") == NULL) ? false: true;    
}

// Add a setup for a given pin group.
void UTL_DCTEST_SETUP_MANAGER::AddSetup  (const PinML& 		  pins,
				                          VI_FORCE_TYPE  	  force_type, 
				                          const FloatM&       force_value, 
				                          const FloatM&       force_range, 
                                          VI_MEASURE_TYPE 	  measure_type, 
                                          const FloatM&       measure_range,
                                          const FloatM&       clamp_max_value, 
                                          const FloatM&       clamp_min_value,
                                          const FloatM&       high_limit, 
                                          const FloatM&       low_limit)
{
	// Check if the input arguments are valid:
    if (!pins.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Pins argument.", 
						pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
    if (!force_value.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Force Value argument.", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
    if (!measure_range.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Measure Range argument.", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
	// Make sure the measure range is not void, because that means auto-ranging
    // in the legacy that we are deprecating in Unison:
    if (measure_range == UTL_VOID)
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"The measure range is required for the DCTEST setup.", 
						NO_SITES, UTL_VOID,
	   					__FILE__, __LINE__);
		return;                        
    }                    

	// We will store here the pointer of an existing pin-based setup
    // if we find one:
    UTL_DCTEST_PIN_GROUP_SETUP* existing_pin_based_setup = NULL;
    
	// If the setup is still pin based, check if the pin group is unique 
    // and if so, add a pin-based setup. Otherwise switch to channel based,
    // convert the existing pin based setups and add this new one.
    if (SetupType == UTL_DCTEST_SETUP_PIN_BASED)
    {
    	// Check if the new pin group is not overlaping with the others in
        // the setup:
    	vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator iter;
        for (iter = PinGroupSetups.begin(); iter != PinGroupSetups.end(); iter++)
        	if (UTL_ComparePgid((*iter)->Pins, pins))
            {
            	existing_pin_based_setup = *iter;
                break;
            }    
            else if	((*iter)->Pins.HasIntersection(pins))
            {
            	SwitchToChannelBasedSetup();
                break;
            }
    }

    if (SetupType == UTL_DCTEST_SETUP_PIN_BASED)
        AddPinBasedSetup   (existing_pin_based_setup,
        					pins, 
        					force_type, 
                            force_value, 
                            (force_range == UTL_VOID) ? force_value: force_range,
                            measure_type, 
                            measure_range, 
                            clamp_max_value, 
                            clamp_min_value, 
                            high_limit, 
                            low_limit);
    else                        
    {
        AddChannelBasedSetup (pins, 
        					force_type, 
                            force_value, 
                            (force_range == UTL_VOID) ? force_value: force_range,
                            measure_type, 
                            measure_range, 
                            clamp_max_value, 
                            clamp_min_value, 
                            high_limit, 
                            low_limit);

		// Clear the indication of the last retrieved setup:
    	LastPins = UTL_VOID;
	}
}        

void UTL_DCTEST_SETUP_MANAGER::AddSetup  (const PinML& 			pins,
				                          VI_FORCE_TYPE  		force_type, 
				                          const FloatM1D&       force_value, 
				                          const FloatM1D&       force_range, 
                                          VI_MEASURE_TYPE 		measure_type, 
                                          const FloatM1D&       measure_range,
                                          const FloatM1D&       clamp_max_value, 
                                          const FloatM1D&       clamp_min_value,
                                          const FloatM1D&       high_limit, 
                                          const FloatM1D&       low_limit)
{
	// Check if the input arguments are valid:
    if (!pins.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Pins argument.", 
						pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
    if (!force_value.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Force Value argument.", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
    if (!measure_range.Valid())
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid Measure Range argument.", 
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;                        
    }                    
	// Make sure the measure range is not void, because that means auto-ranging
    // in the legacy that we are deprecating in Unison:
    if (measure_range == UTL_VOID)
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"The measure range is required for the DCTEST setup.", 
						NO_SITES, UTL_VOID,
	   					__FILE__, __LINE__);
		return;                        
    }                    

	// We will store here the pointer of an existing pin-based setup
    // if we find one:
    UTL_DCTEST_PIN_GROUP_SETUP* existing_pin_based_setup = NULL;
    
	// If the setup is still pin based, check if the pin group is unique 
    // and if so, add a pin-based setup. Otherwise switch to channel based,
    // convert the existing pin based setups and add this new one.
    if (SetupType == UTL_DCTEST_SETUP_PIN_BASED)
    {
    	// Check if the new pin group is not overlaping with the others in
        // the setup:
    	vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator iter;
        for (iter = PinGroupSetups.begin(); iter != PinGroupSetups.end(); iter++)
        	if (UTL_ComparePgid((*iter)->Pins, pins))
            {
            	existing_pin_based_setup = *iter;
                break;
            }    
            else if	((*iter)->Pins.HasIntersection(pins))
            {
            	SwitchToChannelBasedSetup();
                break;
            }
    }

    // The setup type will have changed if SwitchToChannelBasedSetup has been 
    // called in the above loop, so check again:
    if (SetupType == UTL_DCTEST_SETUP_PIN_BASED)
        AddPinBasedSetup   (existing_pin_based_setup,
        					pins, 
        					force_type, 
                            force_value, 
                            (force_range == UTL_VOID) ? force_value: force_range,
                            measure_type, 
                            measure_range, 
                            clamp_max_value, 
                            clamp_min_value, 
                            high_limit, 
                            low_limit);
    else                        
    {
        AddChannelBasedSetup (pins, 
        					force_type, 
                            force_value, 
                            (force_range == UTL_VOID) ? force_value: force_range,
                            measure_type, 
                            measure_range, 
                            clamp_max_value, 
                            clamp_min_value, 
                            high_limit, 
                            low_limit);

		// Clear the indication of the last retrieved setup:
    	LastPins = UTL_VOID;
	}
}        

// Add channel-based setup for FloatM1Ds:     
void UTL_DCTEST_SETUP_MANAGER::AddChannelBasedSetup (
					const PinML& 			pins,
    				VI_FORCE_TYPE 			force_type, 
    				const FloatM1D& 		force_value, 
    				const FloatM1D&         force_range, 
                    VI_MEASURE_TYPE 		measure_type, 
                    const FloatM1D&         measure_range,
                    const FloatM1D&         clamp_max_value, 
                    const FloatM1D&         clamp_min_value,
                    const FloatM1D&         high_limit, 
                    const FloatM1D&         low_limit)
{                    
	// Capture the void parameters:
    bool hlvoid = (high_limit == UTL_VOID) ? true: false;
    bool llvoid = (low_limit  == UTL_VOID) ? true: false;

	// Detect void clamps:    
    FloatM1D cmn, cmx;
    bool clamps_void;
    if (clamp_min_value == UTL_VOID)
    {
    	if (clamp_max_value == UTL_VOID)
        	clamps_void = true;
        else
        {
        	cmn = -clamp_max_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
    }
    else
    	if (clamp_max_value != UTL_VOID)
        {
        	cmn = clamp_min_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
        else
        {
        	cmn = clamp_min_value;
            cmx = -clamp_min_value;
        	clamps_void = false;
        }    
    
	utl_IPinMLIter 			piter;
    utl_IRFloatM1DIter		fviter 	(force_value, piter);
    utl_IRFloatM1DIter		friter 	(force_range, piter);
    utl_IRFloatM1DIter		mriter 	(measure_range, piter);
    utl_IRFloatM1DIter		cmxiter (cmx, piter);
    utl_IRFloatM1DIter		cmniter (cmn, piter);
    utl_IRFloatM1DIter		hliter 	(high_limit, piter);
    utl_IRFloatM1DIter		lliter 	(low_limit, piter);

	utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    // Iterate through the pins and sites and capture the setup for each channel:
    for (piter = ipins.Begin(); !piter.End(); piter++)
    {
    	int res = (*piter).GetResource();

        // If there is no setup for the current channel, create one.
        // Otherwise reuse the previous, because by definition there can be
        // only one setup per channel stored.
        if (!ChannelSetups[res])
        {
        	ChannelSetups[res] = new UTL_DCTEST_CHANNEL_SETUP();

			// Save the resource ID so that we know which channels setups are
        	// used and we can clear them quickly:                                
        	ChannelSetupsUsage.push_back(res);                        
		}
        
        ChannelSetups[res]->Set(force_type, 
                                *fviter, 
                                *friter, 
                                measure_type, 
                                *mriter, 
                                (clamps_void) ? UTL_VOID_VALUE: *cmxiter, 
                                (clamps_void) ? UTL_VOID_VALUE: *cmniter, 
                                (hlvoid) ? UTL_VOID_VALUE: *hliter, 
                                (llvoid) ? UTL_VOID_VALUE: *lliter);
    	if (PrintDebugInfo)
    	{
    		printf ("DCTEST adding channel-based setup:\n");
    		printf ("DCTEST pins: %s, site %d, pin index %d\n",
            	(const char*)pins.GetText(), (*piter).GetSite(), 
                (*piter).GetPinIndex());
            ChannelSetups[res]->Print();
        }    
    }
}

// Add channel-based setup for FloatMs:     
void UTL_DCTEST_SETUP_MANAGER::AddChannelBasedSetup (
					const PinML& 			pins,
    				VI_FORCE_TYPE 			force_type, 
    				const FloatM& 			force_value, 
    				const FloatM&         	force_range, 
                    VI_MEASURE_TYPE 		measure_type, 
                    const FloatM&         	measure_range,
                    const FloatM&         	clamp_max_value, 
                    const FloatM&         	clamp_min_value,
                    const FloatM&         	high_limit, 
                    const FloatM&         	low_limit)
{                    
	// Capture the void parameters:
    bool hlvoid = (high_limit == UTL_VOID) ? true: false;
    bool llvoid = (low_limit  == UTL_VOID) ? true: false;
    
	// Detect void clamps:    
    FloatM cmn, cmx;
    bool clamps_void;
    if (clamp_min_value == UTL_VOID)
    {
    	if (clamp_max_value == UTL_VOID)
        	clamps_void = true;
        else
        {
        	cmn = -clamp_max_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
    }
    else
    	if (clamp_max_value != UTL_VOID)
        {
        	cmn = clamp_min_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
        else
        {
        	cmn = clamp_min_value;
            cmx = -clamp_min_value;
        	clamps_void = false;
        }    
    
    // Iterate through the pins and sites and capture the setup for each channel:
	utl_IPinMLIter piter;
	utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    for (piter = ipins.Begin(); !piter.End(); piter++)
    {
    	int  res = (*piter).GetResource();
        SITE s   = (*piter).GetSite();

        // If there is no setup for the current channel, create one.
        // Otherwise reuse the previous, because by definition there can be
        // only one setup per channel stored.
        if (!ChannelSetups[res])
        {
        	ChannelSetups[res] = new UTL_DCTEST_CHANNEL_SETUP();

			// Save the resource ID so that we know which channels setups are
        	// used and we can clear them quickly:                                
        	ChannelSetupsUsage.push_back(res);                        
		}
        
        ChannelSetups[res]->Set(force_type, 
                                force_value[s], 
                                force_range[s], 
                                measure_type, 
                                measure_range[s], 
                                (clamps_void) ? UTL_VOID_VALUE: (double)cmx[s], 
                                (clamps_void) ? UTL_VOID_VALUE: (double)cmn[s], 
                                (hlvoid) ? UTL_VOID_VALUE: (double)high_limit[s], 
                                (llvoid) ? UTL_VOID_VALUE: (double)low_limit[s]);
    	if (PrintDebugInfo)
    	{
    		printf ("DCTEST adding channel-based setup:\n");
    		printf ("DCTEST pins: %s, site %d, pin index %d\n",
            	(const char*)pins.GetText(), s, (*piter).GetPinIndex());
            ChannelSetups[res]->Print();
        }    
    }
}

// Add pin-based setup for FloatM1Ds:     
void UTL_DCTEST_SETUP_MANAGER::AddPinBasedSetup (
					UTL_DCTEST_PIN_GROUP_SETUP* existing_setup,
					const PinML& 			pins,
    				VI_FORCE_TYPE 			force_type, 
    				const FloatM1D& 		force_value, 
    				const FloatM1D&         force_range, 
                    VI_MEASURE_TYPE 		measure_type, 
                    const FloatM1D&         measure_range,
                    const FloatM1D&         clamp_max_value, 
                    const FloatM1D&         clamp_min_value,
                    const FloatM1D&         high_limit, 
                    const FloatM1D&         low_limit)
{                    
	FloatM1D void_limit (pins.GetNumPins(), UTL_VOID_VALUE);

	// Create a new setup if one does not exist:
	UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (existing_setup)
    	setup = existing_setup;
    else
    {    
    	setup = new UTL_DCTEST_PIN_GROUP_SETUP();
		PinGroupSetups.push_back (setup);
    }    

	// Detect void clamps:    
    FloatM1D cmn, cmx;
    bool clamps_void;
    if (clamp_min_value == UTL_VOID)
    {
    	if (clamp_max_value == UTL_VOID)
        	clamps_void = true;
        else
        {
        	cmn = -clamp_max_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
    }
    else
    	if (clamp_max_value != UTL_VOID)
        {
        	cmn = clamp_min_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
        else
        {
        	cmn = clamp_min_value;
            cmx = -clamp_min_value;
        	clamps_void = false;
        }    
    
	// Populate the setup:
   	setup->Set(pins,
        	   force_type, 
               force_value, 
               force_range, 
               measure_type, 
               measure_range,
               (clamps_void) ? void_limit: cmx,
               (clamps_void) ? void_limit: cmn,
               (high_limit == UTL_VOID) ? void_limit: high_limit, 
               (low_limit  == UTL_VOID) ? void_limit: low_limit,
               clamps_void);
    setup->SetUnitsIfUndefined();

	// Save the short cuts to it:
	LastSetupPtr = setup;
    LastPins = setup->Pins;

	// Clear the LastOptimizationMethod to force GetMixedSetup (if called 
    // later on the same pin group) to force the regeneration of the CPMU and
    // PPMU pin lists.
    LastOptimizationMethod = (OPTIMIZATION_METHOD)-1;

    if (PrintDebugInfo)
    {
    	printf ("DCTEST adding pin-based setup:\n");
        setup->Print();
    }    
}

// Add pin-based setup for FloatMs:     
void UTL_DCTEST_SETUP_MANAGER::AddPinBasedSetup (
					UTL_DCTEST_PIN_GROUP_SETUP* existing_setup,
					const PinML& 			pins,
    				VI_FORCE_TYPE 			force_type, 
    				const FloatM& 			force_value, 
    				const FloatM&         	force_range, 
                    VI_MEASURE_TYPE 		measure_type, 
                    const FloatM&         	measure_range,
                    const FloatM&         	clamp_max_value, 
                    const FloatM&         	clamp_min_value,
                    const FloatM&         	high_limit, 
                    const FloatM&         	low_limit)
{                    
	// Create a new setup if one does not exist:
	UTL_DCTEST_PIN_GROUP_SETUP* setup;
    if (existing_setup)
    	setup = existing_setup;
    else
    {    
    	setup = new UTL_DCTEST_PIN_GROUP_SETUP();
		PinGroupSetups.push_back (setup);
    }    

	// Detect void clamps:    
    FloatM cmn, cmx;
    bool clamps_void;
    if (clamp_min_value == UTL_VOID)
    {
    	if (clamp_max_value == UTL_VOID)
        	clamps_void = true;
        else
        {
        	cmn = -clamp_max_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
    }
    else
    	if (clamp_max_value != UTL_VOID)
        {
        	cmn = clamp_min_value;
            cmx = clamp_max_value;
        	clamps_void = false;
        }    
        else
        {
        	cmn = clamp_min_value;
            cmx = -clamp_min_value;
        	clamps_void = false;
        }    
    
	// Populate the setup:
	setup->Set(pins,
    		   force_type, 
               force_value, 
               force_range, 
               measure_type, 
               measure_range,
               (clamps_void) ? (double)UTL_VOID_VALUE: cmx,
               (clamps_void) ? (double)UTL_VOID_VALUE: cmn,
               (high_limit == UTL_VOID) ? (double)UTL_VOID_VALUE: high_limit, 
               (low_limit  == UTL_VOID) ? (double)UTL_VOID_VALUE: low_limit,
               clamps_void); // Due to the way the conditional operator works, the UTL_VOID_VALUE needs an explicit cast
    setup->SetUnitsIfUndefined();

	// Save the short cuts to it:
	LastSetupPtr = setup;
    LastPins = setup->Pins;

	// Clear the LastOptimizationMethod to force GetMixedSetup (if called 
    // later on the same pin group) to force the regeneration of the CPMU and
    // PPMU pin lists.
    LastOptimizationMethod = (OPTIMIZATION_METHOD)-1;

    if (PrintDebugInfo)
    {
    	printf ("DCTEST adding pin-based setup:\n");
        setup->Print();
    }    
}

// This method converts the pin-based setups to channel based.
void UTL_DCTEST_SETUP_MANAGER::SwitchToChannelBasedSetup ()
{
	// Add the pin-based setups as channel-based and delete them after that:
    SetupType = UTL_DCTEST_SETUP_CHANNEL_BASED;    
    vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator iter;
    for (iter = PinGroupSetups.begin(); iter != PinGroupSetups.end(); iter++)
    {
        AddChannelBasedSetup ((*iter)->Pins, 
        					  (*iter)->ForceType, 
        					  (*iter)->ForceValues, 
        					  (*iter)->ForceRanges, 
        					  (*iter)->MeasureType, 
        					  (*iter)->MeasureRanges, 
        					  (*iter)->ClampMaxValues, 
        					  (*iter)->ClampMinValues, 
        					  (*iter)->HighLimits, 
        					  (*iter)->LowLimits); 
        delete *iter;
	}

	// Clear the pin-based setup array:
    PinGroupSetups.clear();                              
    LastSetupPtr = NULL; // LastSetupPtr is already deleted as part of PinGroupSetups iter
}

// Get the setup for a given pin group. 
// Return true on success.
bool UTL_DCTEST_SETUP_MANAGER::GetSetup (const PinML& pins, 
			   						     UTL_DCTEST_PIN_GROUP_SETUP*& setup)
{
	// Optimize for multiple calls of the same setup. There will be two calls
    // at least - one for validation and another for execution.
    // Comparing two pin groups by PGID may be a problem if the user changes the
    // PGID after it has been saved. I'm not aware how that can happen at this 
    // point, because the TestTool is not editable at a breakpoint and the user
    // can't modify the value of a temp pin group from the IDE. Also the Package 
    // Tool would require the adapterboard to be resolved so I don't think that
    // is supported at a breakpoint either. In case any of that becomes possible
    // later, the equal operator should be used instead.
	if (UTL_ComparePgid (pins, LastPins))
    {
    	setup = LastSetupPtr; 
    	if (PrintDebugInfo)
    	{
    		printf ("DCTEST obtaining the previous setup:\n");
        	setup->Print();
    	}
        return true;
    }

	// Clear the LastOptimizationMethod to force GetMixedSetup (if called 
    // later on the same pin group) to force the regeneration of the CPMU and
    // PPMU pin lists.
    LastOptimizationMethod = (OPTIMIZATION_METHOD)-1;

	// If the setups are pin-based, see if we have an exact match for the pins:
    if (SetupType == UTL_DCTEST_SETUP_PIN_BASED)
    {
    	vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator iter;
        for (iter = PinGroupSetups.begin(); iter != PinGroupSetups.end(); iter++)
			if (UTL_ComparePgid (pins, (*iter)->Pins))
    		{
    			// Save the pins so that we can act quickly in GetInfo and 
                // GetHigh/LowLimit and at recalls of the same setup:
				LastPins = pins;
    			setup = LastSetupPtr = *iter; 
    			if (PrintDebugInfo)
    			{
    				printf ("DCTEST obtaining a pin-based setup:\n");
        			setup->Print();
    			}
        		return true;
            }    

        // We did not find a match which means that the user is asking for a
        // sub/superset. We need to switch to a channel-based setup then:
        SwitchToChannelBasedSetup();    
	}
            
	LastSetupFromChannels.Resize (pins.GetNumPins());
    LastSetupFromChannels.Pins = pins;
    utl_IPinMLIter 			piter;
    utl_IRWFloatM1DIter		fviter 	(LastSetupFromChannels.ForceValues, piter);
    utl_IRWFloatM1DIter		friter 	(LastSetupFromChannels.ForceRanges, piter);
    utl_IRWFloatM1DIter		mriter 	(LastSetupFromChannels.MeasureRanges, piter);
    utl_IRWFloatM1DIter		cmxiter (LastSetupFromChannels.ClampMaxValues, piter);
    utl_IRWFloatM1DIter		cmniter (LastSetupFromChannels.ClampMinValues, piter);
    utl_IRWFloatM1DIter		hliter 	(LastSetupFromChannels.HighLimits, piter);
    utl_IRWFloatM1DIter		lliter 	(LastSetupFromChannels.LowLimits, piter);

    bool					first_pin = true;
    VI_FORCE_TYPE			ftype;
    VI_MEASURE_TYPE			mtype;
	double					first_fv, first_fr, first_mr, first_cmn, first_cmx;
    bool					scalar_fv = true;                        
    bool					scalar_fr = true;                        
    bool					scalar_mr = true;                        
    bool					scalar_cmn = true;                        
    bool					scalar_cmx = true;                        

    // Get a pointer to the resource type array:
    int					   *prtype;	
    int					   *prtdummy;	
    UTL_SV_Helpers::GetPointers(LastSetupFromChannels.ResourceTypes, prtype, prtdummy);                    
	bool					clamps_void;
    // Iterate through the pins and sites and populate the setup.
    // We don't see much of a need to try if we can return scalars into the SVs, 
    // because if we have ended up doing channel-based setups, that means most 
    // likely the user has defined multiple DCTEST colums and he is measuring
    // all at once, which means some of the values are not scalars. They may be
    // doing a subset, but if they match the setup to execution pin groups,
    // they can get the scalars and the corresponding performance.
	utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    for (piter = ipins.Begin(); !piter.End(); piter++)
    {
		// Check if the setup exists:
    	UTL_DCTEST_CHANNEL_SETUP* pchan_setup = 
        	ChannelSetups[(*piter).GetResource()];
        if (!IsSetupValid(pchan_setup))
        {
			UTL_ErrorValueList empty_list;
			UTL_ReportError(UTL_ERR_INVALID_SETUP,
				"There is no valid DCTEST setup for the following pin.", 
				*piter, empty_list,
	   			__FILE__, __LINE__);
        	return false;
        }
		else 
        {
			// Ensure the force and measure types are the same for all 
            // channels. These are S types for the driver APIs.
            if (first_pin)
            {
            	ftype = pchan_setup->ForceType;
            	mtype = pchan_setup->MeasureType;
                clamps_void = pchan_setup->ClampsVoid;
            	first_pin = false;
                first_fv = pchan_setup->ForceValue;
                first_fr = pchan_setup->ForceRange;
                first_mr = pchan_setup->MeasureRange;
                first_cmn = pchan_setup->ClampMinValue;
                first_cmx = pchan_setup->ClampMaxValue;
            }
            else
            {
            	if (ftype != pchan_setup->ForceType ||
            		mtype != pchan_setup->MeasureType)
                {
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"The force and measure types must be the same for all pins and sites for a DCTEST setup to be executable.", 
						NO_SITES, UTL_VOID,
	   					__FILE__, __LINE__);
        			return false;
            	}
            	if (clamps_void != pchan_setup->ClampsVoid)
                {
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"The clamps must be void or not for all pins and sites for a DCTEST setup to be executable.", 
						NO_SITES, UTL_VOID,
	   					__FILE__, __LINE__);
        			return false;
            	}
                
                if (pchan_setup->ForceValue != first_fv) scalar_fv = false;
                if (pchan_setup->ForceRange != first_fr) scalar_fr = false;
                if (pchan_setup->MeasureRange != first_mr) scalar_mr = false;
                if (pchan_setup->ClampMinValue != first_cmn) scalar_cmn = false;
                if (pchan_setup->ClampMaxValue != first_cmx) scalar_cmx = false;
            }    
                
            // The setup is good and we can put it into the destination place:
        	LastSetupFromChannels.ForceType = ftype;
        	LastSetupFromChannels.MeasureType = mtype;
        	*fviter = pchan_setup->ForceValue;
        	*friter = pchan_setup->ForceRange;
        	*mriter = pchan_setup->MeasureRange;
        	*cmxiter = pchan_setup->ClampMaxValue;
        	*cmniter = pchan_setup->ClampMinValue;
        	*hliter = pchan_setup->HighLimit;
        	*lliter = pchan_setup->LowLimit;
            
            // We need to set the resource type to local, because we may have
            // used LastSetupFromChannels with other pins.
            prtype[(*piter).GetPinIndex()] = VI_RESOURCE_LOCAL;
        }    
    }

	// Reassign the scalar values to keep the notion of it for performance reasons.
    // We care about this for the driver Validate methods and the broadcasting to
    // HW to be optimized. The datalog will serialize the limits anyway.
    if (scalar_fv) LastSetupFromChannels.ForceValues = first_fv;
    if (scalar_fr) LastSetupFromChannels.ForceRanges = first_fr;
    if (scalar_mr) LastSetupFromChannels.MeasureRanges = first_mr;
    if (scalar_cmx) LastSetupFromChannels.ClampMaxValues = first_cmx;
    if (scalar_cmn) LastSetupFromChannels.ClampMinValues = first_cmn;
    
	// Clear the measure delays which can be optional. We will accumulate the
    // minimum delay constraint here if the user has passed UTL_VOID to the
    // Measure statement. If a driver has no such property, the setup readback
    // should return 0 instead of garbage.
    LastSetupFromChannels.MeasureDelays = 0;
    
    // Carry the clamps flag over:
    LastSetupFromChannels.ClampsVoid = clamps_void;
    
    // Save the pins so that we can act quickly in GetInfo and GetHigh/LowLimit
    // and to recalls of the same setup:
	LastPins = pins;
    setup = LastSetupPtr = &LastSetupFromChannels; 
    
    // Force set the units, because they are set according to the old contents:
    LastSetupPtr->SetUnits();

    if (PrintDebugInfo)
    {
    	printf ("DCTEST obtaining a channel-based setup:\n");
        setup->Print();
    }
    return true;
}


void UTL_DCTEST_SETUP_MANAGER::GetAllVIConstraints (
							  const PinML& pins, const utl_IPinML& filtered_pins, 
                              const std::vector<UTL_DRIVER*>& drivers,
                              VI_FORCE_TYPE force_type, 
                              VI_MEASURE_TYPE measure_type)
{
	static const utl_HWAttr	EmptyHWAttr;
    // Allocate space for the constraints:
    int npins = pins.GetNumPins();
    if (ForceRangeMinConstraint.GetSize() < npins)
    {
    	ForceRangeMinConstraint.Resize (npins, SV_CONTENT_LOSE);
    	ForceRangeMaxConstraint.Resize (npins, SV_CONTENT_LOSE);
    	MeasureRangeMinConstraint.Resize (npins, SV_CONTENT_LOSE);
    	MeasureRangeMaxConstraint.Resize (npins, SV_CONTENT_LOSE); 
    	ClampMinMinConstraint.Resize (npins, SV_CONTENT_LOSE);
    	ClampMinMaxConstraint.Resize (npins, SV_CONTENT_LOSE);
    	ClampMaxMinConstraint.Resize (npins, SV_CONTENT_LOSE);
    	ClampMaxMaxConstraint.Resize (npins, SV_CONTENT_LOSE);
    }
    
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_IPinML 							ipins(filtered_pins);
    utl_HWAttr							pins_attr = filtered_pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	UTL_PROPERTY_FLOAT_PM1D 			*property;
    double 								fmin, fmax;
    utl_IPinMLIter 						piter;

	// Set the current prop man pins - the lower level drivers need that:
	UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, pins);

	// Loop through the HW types:
    for (drv_iter = drivers.begin(); drv_iter != drivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
    	{
    		if (force_type == VI_FORCE_V)
    		{
            	// Get the Vforce range constraints:
				UTL_PROPERTY_FLOAT_PM1D *property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_VFORCE_RANGE);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ForceRangeMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ForceRangeMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ForceRangeMinConstraint, ForceRangeMaxConstraint);
            	}

            	// Get the Iclampmax constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_ICLAMP_MAX);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ClampMaxMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ClampMaxMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ClampMaxMinConstraint, ClampMaxMaxConstraint);
            	}

            	// Get the Iclampmin constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_ICLAMP_MIN);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ClampMinMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ClampMinMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ClampMinMinConstraint, ClampMinMaxConstraint);
            	}
        	}
            else
    		{
            	// Get the Iforce range constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_IFORCE_RANGE);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ForceRangeMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ForceRangeMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ForceRangeMinConstraint, ForceRangeMaxConstraint);
            	}

            	// Get the Vclampmax constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_VCLAMP_MAX);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ClampMaxMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ClampMaxMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ClampMaxMinConstraint, ClampMaxMaxConstraint);
            	}

            	// Get the Vclampmin constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_VCLAMP_MIN);
            
            	if (property)
            	{
        			ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
    					utl_IRWFloatM1DIter mniter(ClampMinMinConstraint, piter);
    					utl_IRWFloatM1DIter mxiter(ClampMinMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		ClampMinMinConstraint, ClampMinMaxConstraint);
            	}
        	}       

    if (measure_type == VI_MEASURE_V)
            {
                // Get the Vmeasure range constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_MEASURE_VRANGE);
                
                if (property)
                {
                	ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
            			utl_IRWFloatM1DIter mniter(MeasureRangeMinConstraint, piter);
            			utl_IRWFloatM1DIter mxiter(MeasureRangeMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		MeasureRangeMinConstraint, MeasureRangeMaxConstraint);
                }
            }
            else
            {
                // Get the Imeasure range constraints:
				property = (UTL_PROPERTY_FLOAT_PM1D*)
                	(*drv_iter)->GetProperty(VI_PR_MEASURE_IRANGE);
                
                if (property)
                {
                	ipins.SetFilter(intersect_attr);
                	if (property->HasConstantConstraints())
                	{
            			utl_IRWFloatM1DIter mniter(MeasureRangeMinConstraint, piter);
            			utl_IRWFloatM1DIter mxiter(MeasureRangeMaxConstraint, piter);
                    	property->GetConstraints (fmin, fmax);
                    	for (piter = ipins.Begin(); !piter.End(); piter++)
                    	{
                    		*mniter = fmin;
                    		*mxiter = fmax;
                    	}
                	}
                	else
                    	property->GetConstraints (ipins, 
                    		MeasureRangeMinConstraint, MeasureRangeMaxConstraint);
                }
            }        
    	}    
	}
}    


bool UTL_DCTEST_SETUP_MANAGER::GetMixedSetup (const PinML& pins, 
									const utl_IPinML& filtered_pins, 
                                    const std::vector<UTL_DRIVER*>& drivers,
											  OPTIMIZATION_METHOD opt_method,
			   								  PinML*& cpmu_pins,
                        			PinML*& ppmu_pins,
                    						  UTL_DCTEST_PIN_GROUP_SETUP*& setup)
{
	cpmu_pins = &LastCPMUPins;
	ppmu_pins = &LastPPMUPins;

	// Optimize for multiple calls of the same setup. There will be two calls
    // at least - one for validation and another for execution.
	if (UTL_ComparePgid (pins, LastPins) && LastOptimizationMethod == opt_method)
    {
        setup = LastSetupPtr;
    	if (PrintDebugInfo)
        {
    		printf ("DCTEST obtaining the previous setup:\n");
        	setup->Print();
        }    
        return true;
    }

	// We will separate the pins in these lists:
	LastPPMUPins.Erase();
    LastCPMUPins.Erase();

	// Find the input setup. It will update LastPins and LastSetupPtr.
	if (!GetSetup (pins, setup))
    	return false;

    // Save the optimization method to be able to identify the same setup
    // the next time this method is called:
    LastOptimizationMethod = opt_method;
    
	// Will need these to iterate the pins:
    utl_IPinMLIter 	piter;
    int				pindex;
    
	// Do it with entirely with the CPMU if the caller wants higher accuracy:
    if (opt_method == OPTIMIZE_FOR_ACCURACY)
    {
    	// Compose the CPMU pin list:
		for (piter = filtered_pins.Begin(NO_SITES); !piter.End(); ++piter) 
            LastCPMUPins += pins[(*piter).GetPinIndex()];
        setup->ResourceTypes = VI_RESOURCE_CENTRAL;
	    if (PrintDebugInfo)
    	{
    		printf ("DCTEST obtaining a CPMU setup:\n");
        	setup->Print();
    	}
        return true;
    }

	// Get the VI constraints. Need to filter the pins in case the user has
    // passed CPMU-only capable pins which have no VI driver.
    GetAllVIConstraints (pins, filtered_pins, drivers,
    	setup->ForceType, setup->MeasureType);

    // Start with all resources local (PPMU):
	setup->ResourceTypes = VI_RESOURCE_LOCAL;   

    // Get a pointer to the resource type array:
    int *prtype; 
    int *prtdummy;   
    UTL_SV_Helpers::GetPointers(setup->ResourceTypes, prtype, prtdummy);                    

    utl_IRFloatM1DIter friter    (setup->ForceRanges, piter);
    utl_IRFloatM1DIter mriter    (setup->MeasureRanges, piter);
    utl_IRFloatM1DIter cmxiter   (setup->ClampMaxValues, piter);
    utl_IRFloatM1DIter cmniter 	 (setup->ClampMinValues, piter);
    utl_IRFloatM1DIter frmniter  (ForceRangeMinConstraint, piter);
    utl_IRFloatM1DIter frmxiter  (ForceRangeMaxConstraint, piter);
    utl_IRFloatM1DIter mrmniter  (MeasureRangeMinConstraint, piter);
    utl_IRFloatM1DIter mrmxiter  (MeasureRangeMaxConstraint, piter);
    utl_IRFloatM1DIter cmnmniter (ClampMinMinConstraint, piter);
    utl_IRFloatM1DIter cmnmxiter (ClampMinMaxConstraint, piter);
    utl_IRFloatM1DIter cmxmniter (ClampMaxMinConstraint, piter);
    utl_IRFloatM1DIter cmxmxiter (ClampMaxMaxConstraint, piter);
    
    // Iterate through the setup and populate the resource type:
	for (piter = filtered_pins.Begin(); !piter.End(); ++piter) 
    {
        pindex = (*piter).GetPinIndex();
        if (*friter < *frmniter   || *friter > *frmxiter   ||
            *mriter < *mrmniter   || *mriter > *mrmxiter   ||
            (!setup->ClampsVoid &&
            (*cmxiter < *cmxmniter || *cmxiter > *cmxmxiter ||
            *cmniter < *cmnmniter || *cmniter > *cmnmxiter)))
            	prtype[pindex] = VI_RESOURCE_CENTRAL;
        }    
    
    // Go over the resource type array and create the pin groups. Use a different
    // in iterator in order to not advance all the variables we attached to the 
    // other iterator.
    utl_IPinMLIter 	opiter;
	for (opiter = filtered_pins.Begin(NO_SITES); !opiter.End(); ++opiter) 
    {
        pindex = (*opiter).GetPinIndex();
        if (prtype[pindex] == VI_RESOURCE_CENTRAL)
	        LastCPMUPins += pins[pindex];
        else    
	        LastPPMUPins += pins[pindex];
    }        

	if (PrintDebugInfo)
    {
    	printf ("DCTEST obtaining a mixed setup:\n");
    	setup->Print();
    }
    return true;
}


// Return the last measured setup except for the limits.
// It's also possible to return the relevant part of the setup before a 
// measurement is done.
void UTL_DCTEST_SETUP_MANAGER::GetInfo (const PinML& pins, DCTESTInfoStruct& info)
{
	if (UTL_ComparePgid (pins, LastPins))
    {
    	// Get the info quickly from the last setup:
        info.ResourceTypes = LastSetupPtr->ResourceTypes;
        info.ForceTypes = VIForceTypeM1D(pins.GetNumPins(), LastSetupPtr->ForceType);
        info.ForceValues = LastSetupPtr->ForceValues;
        info.ForceRanges = LastSetupPtr->ForceRanges;
        info.MeasureTypes = VIMeasureTypeM1D(pins.GetNumPins(), LastSetupPtr->MeasureType);
        info.MeasureRanges = LastSetupPtr->MeasureRanges;
        info.ClampMinValues = LastSetupPtr->ClampMinValues;
        info.ClampMaxValues = LastSetupPtr->ClampMaxValues;
        info.SettlingDelay = LastSetupPtr->SettlingDelay;
        info.MeasureDelays = LastSetupPtr->MeasureDelays;
        info.Sequence = LastSetupPtr->Sequence;

        info.SettlingDelay.SetUnits("s"); 
    }
    else
    {
    	// They are calling this without having done a measurement. That's
        // not anticipated, but let's allow them to read without killing 
        // ourselves to support this in pin-based setups. So convert to
        // channel-based first:
        SwitchToChannelBasedSetup ();
        
		info.Resize (pins.GetNumPins());
		// The following fields are only relevant after a measure, but let's
        // put some deterministic values in them:
    	info.ResourceTypes = VI_RESOURCE_LOCAL;
        info.Sequence = VI_NO_BREAK;
        info.SettlingDelay = 0;
        info.MeasureDelays = 0;
        
        // Iterate through the stored setups and gather the data:
		utl_IPinMLIter 			piter;
        utl_IRWFloatM1DIter		fviter 	(info.ForceValues, piter);
        utl_IRWFloatM1DIter		friter 	(info.ForceRanges, piter);
        utl_IRWFloatM1DIter		mriter 	(info.MeasureRanges, piter);
        utl_IRWFloatM1DIter		cmxiter (info.ClampMaxValues, piter);
        utl_IRWFloatM1DIter		cmniter (info.ClampMinValues, piter);
        utl_IRWEnumM1DIter		ftiter 	(info.ForceTypes, piter);
        utl_IRWEnumM1DIter		mtiter 	(info.MeasureTypes, piter);

		utl_IPinML ipins = UTL_GetInternalPinML(pins);
    	ipins.DisableInvalidPins();
	    for (piter = ipins.Begin(); !piter.End(); piter++)
        {
			// Check if the setup exists:
        	UTL_DCTEST_CHANNEL_SETUP* pchan_setup = 
            	ChannelSetups[(*piter).GetResource()];
            if (!IsSetupValid(pchan_setup))
            {
				UTL_ErrorValueList empty_list;
				UTL_ReportError(UTL_ERR_INVALID_SETUP,
					"There is no valid DCTEST setup for the following pin.", 
					*piter, empty_list,
		   			__FILE__, __LINE__);
            	return;
            }    
			else 
            {
            	*fviter  = pchan_setup->ForceValue;
            	*friter  = pchan_setup->ForceRange;
            	*mriter  = pchan_setup->MeasureRange;
            	*cmxiter = pchan_setup->ClampMaxValue;
            	*cmniter = pchan_setup->ClampMinValue;
            	*ftiter  = pchan_setup->ForceType;
            	*mtiter  = pchan_setup->MeasureType;
            }    
        }
    }
}


// Return the low limits of the setup.
void UTL_DCTEST_SETUP_MANAGER::GetLowLimits (const PinML& pins, FloatM1D& limits)
{
	// If the pins match the last measured setup take the limits from there
	if (UTL_ComparePgid (pins, LastPins))
        limits = LastSetupPtr->LowLimits;
    else
    {
    	// They are calling this without having done a measurement. That's
        // not anticipated, but let's allow them to read without killing 
        // ourselves to support this in pin-based setups. So convert to
        // channel-based first:
        SwitchToChannelBasedSetup ();
        
        // Iterate through the stored setups and gather the data:
		limits.Resize (pins.GetNumPins());
		utl_IPinMLIter 			piter;
        utl_IRWFloatM1DIter		liter 	(limits, piter);

		utl_IPinML ipins = UTL_GetInternalPinML(pins);
    	ipins.DisableInvalidPins();
	    for (piter = ipins.Begin(); !piter.End(); piter++)
        {
			// Check if the setup exists:
        	UTL_DCTEST_CHANNEL_SETUP* pchan_setup = 
            	ChannelSetups[(*piter).GetResource()];
            if (!IsSetupValid(pchan_setup))
            {
				UTL_ErrorValueList empty_list;
				UTL_ReportError(UTL_ERR_INVALID_SETUP,
					"There is no valid DCTEST setup for the following pin.", 
					*piter, empty_list,
		   			__FILE__, __LINE__);
            	return;
            }    
			else 
            	*liter = pchan_setup->LowLimit;
        }
    }
}

                        
// Return the high limits of the setup.
void UTL_DCTEST_SETUP_MANAGER::GetHighLimits (const PinML& pins, FloatM1D& limits)
{
	// If the pins match the last measured setup take the limits from there
	if (UTL_ComparePgid (pins, LastPins))
        limits = LastSetupPtr->HighLimits;
    else
    {
    	// They are calling this without having done a measurement. That's
        // not anticipated, but let's allow them to read without killing 
        // ourselves to support this in pin-based setups. So convert to
        // channel-based first:
        SwitchToChannelBasedSetup ();
        
        // Iterate through the stored setups and gather the data:
		limits.Resize (pins.GetNumPins());
		utl_IPinMLIter 			piter;
        utl_IRWFloatM1DIter		liter 	(limits, piter);

		utl_IPinML ipins = UTL_GetInternalPinML(pins);
    	ipins.DisableInvalidPins();
	    for (piter = ipins.Begin(); !piter.End(); piter++)
        {
			// Check if the setup exists:
        	UTL_DCTEST_CHANNEL_SETUP* pchan_setup = 
            	ChannelSetups[(*piter).GetResource()];
            if (!IsSetupValid(pchan_setup))
            {
				UTL_ErrorValueList empty_list;
				UTL_ReportError(UTL_ERR_INVALID_SETUP,
					"There is no valid DCTEST setup for the following pin.", 
					*piter, empty_list,
		   			__FILE__, __LINE__);
            	return;
            }    
			else 
            	*liter = pchan_setup->HighLimit;
        }
    }
}
