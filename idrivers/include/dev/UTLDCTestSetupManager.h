/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief DCTEST setup cache management
    @ingroup Drivers */
#include <vector>
#include "dev/PinSupport.h"

/// DCTEST setup type
/** This enum defines the types of setup DCTEST supports. We ultimately want the
    pin-based setup which has the fastest performance if the user does not use
    the pins redundantly in the setup and they measure on the exact same pin
    groups they have defined setups for. Otherwise the pin-based setup will be
    converted to a channel based setup and the performance will suffer from
    having to put the setup of multiple channels together. */

class UTL_PROPERTY_MANAGER;
enum UTL_DCTEST_SETUP_TYPE
{
    /// Pin-based setup. The information is stored in SVs aligned with the pin group.
	UTL_DCTEST_SETUP_PIN_BASED,
    
    /// Channel-based setup. The information is stored in fundamental variables.
	UTL_DCTEST_SETUP_CHANNEL_BASED
};

/// DCTEST setup per channel. 
/** This structure is used for storage of the setup per channel in the DCTest 
    setup manager. */
struct UTL_DCTEST_CHANNEL_SETUP
{
    /// Indicates if there is no DCTEST setup for the given channel
	bool				Clear;
    
    /// Indicates that no clamps have been specified
	bool				ClampsVoid;
    
    /// The force type (V or V)
	UTL::VI_FORCE_TYPE 		ForceType;
    
    /// The force value
    double 				ForceValue;
    
    /// The force range
    double 				ForceRange;

    /// The measure type (V or I)
    UTL::VI_MEASURE_TYPE 	MeasureType;
    
    /// The measure range
    double 				MeasureRange;

    /// The max clamp value
    double 				ClampMaxValue;

    /// The min clamp value
    double 				ClampMinValue;

    /// The high test limit
    double 				HighLimit;

    /// The low test limit
    double 				LowLimit;
    
    /// Constructor
	UTL_DCTEST_CHANNEL_SETUP ()
    {}

    /// Saves the parameters in the structure and sets the Clear flag to false.
	void Set (UTL::VI_FORCE_TYPE 	force_type, 
    		  double         	force_value, 
    		  double         	force_range, 
              UTL::VI_MEASURE_TYPE 	measure_type, 
              double         	measure_range,
              double         	clamp_max_value, 
              double         	clamp_min_value,
              double         	high_limit, 
              double         	low_limit)
	{ForceType = force_type; ForceValue = force_value; ForceRange = force_range;
     MeasureType = measure_type; MeasureRange = measure_range;
     ClampMaxValue = clamp_max_value; ClampMinValue = clamp_min_value;
     HighLimit = high_limit; LowLimit = low_limit; Clear = false;
     ClampsVoid = (clamp_max_value == UTL::UTL_VOID_VALUE) ? true: false;}           

    /// Prints the structure for debug purposes
	void Print()
    {
    	printf ("DCTEST mode:               F%cM%c\n",
        	(ForceType   == UTL::VI_FORCE_V)   ? 'V': 'I',  
        	(MeasureType == UTL::VI_MEASURE_V) ? 'V': 'I');        	
    	printf ("DCTEST force value:        %f\n", ForceValue);
    	printf ("DCTEST force range:        %f\n", ForceRange);
    	printf ("DCTEST measure range:      %f\n", MeasureRange);
    	printf ("DCTEST clamp max:          %f\n", ClampMaxValue);
    	printf ("DCTEST clamp min:          %f\n", ClampMinValue);
    	printf ("DCTEST high limit:         %f\n", HighLimit);
    	printf ("DCTEST low limit:          %f\n\n", LowLimit);
    }
};

/// DCTEST setup per pin group. 
/** This structure is used for two purposes - store
    pin group based setups and return a setup regardless of whether it was stored
    as a collection of channel based setups or one pin group based setup. 
    It also provides storage for execution parameters such as settling time,
    measure delays, connect sequence and measure method. */
struct UTL_DCTEST_PIN_GROUP_SETUP
{
    // The data in the following members comes from DCTEST.Setup or a levels object
    
    /// The setup pins
    UTL::PinML 				Pins;

    /// The force type (V or I)
	UTL::VI_FORCE_TYPE 		ForceType;

    /// The force values
    UTL::FloatM1D 			ForceValues;

    /// The force ranges
    UTL::FloatM1D 			ForceRanges;

    /// The measure type (V or I)
    UTL::VI_MEASURE_TYPE 	MeasureType;

    /// The measure ranges
    UTL::FloatM1D 			MeasureRanges;
    
    /// The clamp max values. Can be UTL_VOID.
    UTL::FloatM1D 			ClampMaxValues;

    /// The clamp min values. Can be UTL_VOID.
    UTL::FloatM1D 			ClampMinValues;

    /// The high test limits
    UTL::FloatM1D 			HighLimits;

    /// The low test limits
    UTL::FloatM1D 			LowLimits;

    /// The resource types (PPMU or CPMU)
    UTL::VIResourceTypeS1D 	ResourceTypes;

    /// Indicates if the clamps are not specified
	bool				ClampsVoid;

	// The data in the following members comes from DCTEST.Measure
    /// The settling delay specified at measure time
    double 				SettlingDelay;

    /// The intersample delay specified at measure time
    UTL::FloatM1D 			MeasureDelays;

    /// The connect sequence (make before break, etc.) specified at measure time
    UTL::VI_CONNECT_SEQUENCE Sequence;

    /// The measure method (parallel or serial by pin) specified at measure time
    UTL::MEASURE_METHOD 		MeasureMethod;

    /// Constructor
	UTL_DCTEST_PIN_GROUP_SETUP ()
    {}

    /// Copy constructor
	UTL_DCTEST_PIN_GROUP_SETUP (const UTL_DCTEST_PIN_GROUP_SETUP& other)
    {*this = other;}
    
    /// Operator equal
	UTL_DCTEST_PIN_GROUP_SETUP& operator=(const UTL_DCTEST_PIN_GROUP_SETUP& other)
	{
    	Pins = other.Pins;
    	ForceType = other.ForceType;
    	ForceValues = other.ForceValues;
    	ForceRanges = other.ForceRanges;
    	MeasureType = other.MeasureType;
    	MeasureRanges = other.MeasureRanges;
    	ClampMaxValues = other.ClampMaxValues;
    	ClampMinValues = other.ClampMinValues;
    	HighLimits = other.HighLimits;
    	LowLimits = other.LowLimits;
    	SettlingDelay = other.SettlingDelay;
    	MeasureDelays = other.MeasureDelays;
    	ResourceTypes = other.ResourceTypes;
    	Sequence = other.Sequence;
        MeasureMethod = other.MeasureMethod;
		ClampsVoid = other.ClampsVoid;
    	return *this;
    }
    
    /// Resizes the arrays to match the size of the pin group. 
    /** Needs to be done once the pin count is known.
        The data in the arays will not be preserved. */
    void Resize (unsigned pin_count)
    {
      if (pin_count != ((unsigned int)ForceValues.GetSize()))
        {
        	ForceValues.Resize 		(pin_count, UTL::SV_CONTENT_LOSE); 
            ForceRanges.Resize 		(pin_count, UTL::SV_CONTENT_LOSE);
            MeasureRanges.Resize 	(pin_count, UTL::SV_CONTENT_LOSE);
            ClampMaxValues.Resize 	(pin_count, UTL::SV_CONTENT_LOSE);
            ClampMinValues.Resize 	(pin_count, UTL::SV_CONTENT_LOSE);
            HighLimits.Resize 		(pin_count, UTL::SV_CONTENT_LOSE);
            LowLimits.Resize 		(pin_count, UTL::SV_CONTENT_LOSE);
            MeasureDelays.Resize 	(pin_count, UTL::SV_CONTENT_LOSE);
            ResourceTypes.Resize 	(pin_count, UTL::SV_CONTENT_LOSE);
        }
    }    
    
    /// Sets the units (if undefined) based on the force and measure types.
    void SetUnitsIfUndefined ()
    {
		if (ForceType == UTL::VI_FORCE_V)
        {
        	ForceValues.SetUnitsIfUndefined("V"); 
        	ForceRanges.SetUnitsIfUndefined("V"); 
        	ClampMinValues.SetUnitsIfUndefined("A"); 
        	ClampMaxValues.SetUnitsIfUndefined("A"); 
        }
        else
        {
        	ForceValues.SetUnitsIfUndefined("A"); 
        	ForceRanges.SetUnitsIfUndefined("A"); 
        	ClampMinValues.SetUnitsIfUndefined("V"); 
        	ClampMaxValues.SetUnitsIfUndefined("V"); 
        }

        if (MeasureType == UTL::VI_MEASURE_V)
        {
        	MeasureRanges.SetUnitsIfUndefined("V"); 
        	LowLimits.SetUnitsIfUndefined("V"); 
        	HighLimits.SetUnitsIfUndefined("V"); 
        }    
        else
        {
        	MeasureRanges.SetUnitsIfUndefined("A"); 
        	LowLimits.SetUnitsIfUndefined("A"); 
        	HighLimits.SetUnitsIfUndefined("A"); 
        }    
    }

    /// Forces the units based on the force and measure types.
    void SetUnits ()
    {
		if (ForceType == UTL::VI_FORCE_V)
        {
        	ForceValues.SetUnits("V"); 
        	ForceRanges.SetUnits("V"); 
        	ClampMinValues.SetUnits("A"); 
        	ClampMaxValues.SetUnits("A"); 
        }
        else
        {
        	ForceValues.SetUnits("A"); 
        	ForceRanges.SetUnits("A"); 
        	ClampMinValues.SetUnits("V"); 
        	ClampMaxValues.SetUnits("V"); 
        }

        if (MeasureType == UTL::VI_MEASURE_V)
        {
        	MeasureRanges.SetUnits("V"); 
        	LowLimits.SetUnits("V"); 
        	HighLimits.SetUnits("V"); 
        }    
        else
        {
        	MeasureRanges.SetUnits("A"); 
        	LowLimits.SetUnits("A"); 
        	HighLimits.SetUnits("A"); 
        }    
    }

    /// Resizes the structure members and saves the parameters. 
    /** This method takes M1D parametes as needed by the DCTEST.Setup statement. */
	void Set (const UTL::PinML& 	pins,
    		  UTL::VI_FORCE_TYPE   force_type, 
    		  const UTL::FloatM1D& force_values, 
    		  const UTL::FloatM1D& force_ranges, 
              UTL::VI_MEASURE_TYPE measure_type, 
              const UTL::FloatM1D& measure_ranges,
              const UTL::FloatM1D& clamp_max_values, 
              const UTL::FloatM1D& clamp_min_values,
              const UTL::FloatM1D& high_limits, 
              const UTL::FloatM1D& low_limits,
              bool clamps_void)
    {          
        Resize (pins.GetNumPins());
    	Pins			= pins;
		ForceType  		= force_type;
        ForceValues		= force_values;
        ForceRanges		= force_ranges;
        MeasureType  	= measure_type;
        MeasureRanges	= measure_ranges;
        ClampMaxValues	= clamp_max_values;
        ClampMinValues	= clamp_min_values;
        HighLimits		= high_limits;
        LowLimits		= low_limits;
        MeasureDelays   = 0;
        ResourceTypes   = UTL::VI_RESOURCE_LOCAL;
		ClampsVoid 		= clamps_void;
    }    

    /// Resizes the structure members and saves the parameters. 
    /** This method takes M parametes as needed by the Levels object DCTEST column. */
	void Set (const UTL::PinML& 	pins,
    		  UTL::VI_FORCE_TYPE   force_type, 
    		  const UTL::FloatM&   force_value, 
    		  const UTL::FloatM&   force_range, 
              UTL::VI_MEASURE_TYPE measure_type, 
              const UTL::FloatM&   measure_range,
              const UTL::FloatM&   clamp_max_value, 
              const UTL::FloatM&   clamp_min_value,
              const UTL::FloatM&   high_limit, 
              const UTL::FloatM&   low_limit,
              bool clamps_void)
	{
        Resize (pins.GetNumPins());
    	Pins			= pins;
        ForceType  		= force_type;
        ForceValues		= force_value;
        ForceRanges		= force_range;
        MeasureType  	= measure_type;
        MeasureRanges	= measure_range;
        ClampMaxValues	= clamp_max_value;
        ClampMinValues	= clamp_min_value;
        HighLimits		= high_limit;
        LowLimits		= low_limit;
        MeasureDelays   = 0;
        ResourceTypes   = UTL::VI_RESOURCE_LOCAL;
		ClampsVoid 		= clamps_void;
    }

    /// Prints the structure for debug purposes.
	void Print()
    {
    	printf ("DCTEST pins:                   %s\n", (const char*)Pins.GetText());
    	printf ("DCTEST mode:                   F%cM%c\n",
        	(ForceType   == UTL::VI_FORCE_V)   ? 'V': 'I',  
        	(MeasureType == UTL::VI_MEASURE_V) ? 'V': 'I');        	
    	printf ("DCTEST force value:            %s\n", (const char*)ForceValues.GetText());
    	printf ("DCTEST force range:            %s\n", (const char*)ForceRanges.GetText());
    	printf ("DCTEST measure range:          %s\n", (const char*)MeasureRanges.GetText());
    	printf ("DCTEST clamp max:              %s\n", (const char*)ClampMaxValues.GetText());
    	printf ("DCTEST clamp min:              %s\n", (const char*)ClampMinValues.GetText());
    	printf ("DCTEST high limit:             %s\n", (const char*)HighLimits.GetText());
    	printf ("DCTEST low limit:              %s\n", (const char*)LowLimits.GetText());
    	printf ("DCTEST resource types:         %s\n", (const char*)ResourceTypes.GetText());
    	printf ("DCTEST measure delays:         %s\n", (const char*)MeasureDelays.GetText());
    	printf ("DCTEST settling delay:         %f\n", SettlingDelay);
    	printf ("DCTEST measure method:         %d\n", MeasureMethod);
    	printf ("DCTEST connect sequence:       %d\n\n", Sequence);
    }    
};

/// DCTest setup manager singleton
/** The DCTEST setup manager takes care of the storage and access to setup
    information needed by the DCTEST drivers. There are two ways setups can be
    added - by executing a Levels object DCTEST column or through the DCTEST.Setup
    statement. The setups are global in nature, i.e. they can be posted by one
    test and used by another. All setups are deleted at the end of test. 
    The setups can be pushed in with pins or pin groups 
    that may differ from the pin or the pin group a setup is extracted with.
    In other words, bits and pieces come in and the output at any given time may
    be any subset of the input. Not matching the setup pin group at the time of the
    measurement has the performance penalty of having to decompose the setup
    from pin-based to channel-based.
    The setup manager can also break up setups based on PPMU and CPMU capability 
    by comparing the setup values with the PPMU constraints. */
class UTL_DCTEST_SETUP_MANAGER
{
	// Static instance of the manager
	static UTL_DCTEST_SETUP_MANAGER* Instance;

	// The type of setup - pin or channel based.
	UTL_DCTEST_SETUP_TYPE SetupType;

	// Storage for a DC setup per channel.
    // Note that there can be only one such setup per channel in a given program context.
    // The vector is indexed with the resource ID and will be a sparse array.
    // We will be adding elements to this vector as needed, but we are not
    // going to be deleting them until the destruction of the manager. We are
    // expecting a big number of such elements if we think big digital pin groups
    // and many sites so it makes sense to do as little as possible malloc 
    // operations.
	std::vector<UTL_DCTEST_CHANNEL_SETUP*> ChannelSetups;

	// This array will keep the indices of ChannelSetups that are used at a time.
    // That will allow us to quickly clear the used channel setups.
	std::vector<unsigned> ChannelSetupsUsage;

	// Storage for a pin group based DC setup.
    // This vector contains setups for the pin groups in a given program context.
    // It's not a sparse array, because we are not expecting a big number of
    // pin groups in a setup, plus it's faster to recreate such a setup structure
    // instead of resizing it given the fact that the SVs inside will just
    // get the ownership of the values upon initialization.
	std::vector<UTL_DCTEST_PIN_GROUP_SETUP*> PinGroupSetups;

	// Last setup cache
    UTL::PinML 					LastPins, LastCPMUPins, LastPPMUPins;
    UTL_DCTEST_PIN_GROUP_SETUP *LastSetupPtr;
    UTL_DCTEST_PIN_GROUP_SETUP 	LastSetupFromChannels;
	UTL::OPTIMIZATION_METHOD 		LastOptimizationMethod;
    
	// VI Property Manager
	UTL_PROPERTY_MANAGER* VIPropMan;

	// We will read the constraints here:
    UTL::FloatM1D ForceRangeMinConstraint;    
    UTL::FloatM1D ForceRangeMaxConstraint;
    UTL::FloatM1D MeasureRangeMinConstraint;  
    UTL::FloatM1D MeasureRangeMaxConstraint;  
    UTL::FloatM1D ClampMinMinConstraint;  
    UTL::FloatM1D ClampMinMaxConstraint;  
    UTL::FloatM1D ClampMaxMinConstraint;  
    UTL::FloatM1D ClampMaxMaxConstraint;  
    
    bool	 PrintDebugInfo;
    
	// Check if a setup is valid
	bool IsSetupValid(UTL_DCTEST_CHANNEL_SETUP* setup)
    {return (!setup) ? false: !(setup->Clear);}

	// Get all constraints in the above variables
    void GetAllVIConstraints (const UTL::PinML& pins, const utl_IPinML& filtered_pins, 
                              const std::vector<UTL_DRIVER*>& drivers,
    						  UTL::VI_FORCE_TYPE force_type,
    						  UTL::VI_MEASURE_TYPE measure_type);

	// The following methods add the setup info after breaking it down on a
    // per channel basis.
	void AddChannelBasedSetup (const UTL::PinML& pins,
    				UTL::VI_FORCE_TYPE 			force_type, 
    				const UTL::FloatM1D& 		force_value, 
    				const UTL::FloatM1D&         force_range, 
                    UTL::VI_MEASURE_TYPE 		measure_type, 
                    const UTL::FloatM1D&         measure_range,
                    const UTL::FloatM1D&         clamp_max_value, 
                    const UTL::FloatM1D&         clamp_min_value,
                    const UTL::FloatM1D&         high_limit, 
                    const UTL::FloatM1D&         low_limit);
	
	void AddChannelBasedSetup (const UTL::PinML& pins,
    				UTL::VI_FORCE_TYPE 			force_type, 
    				const UTL::FloatM& 			force_value, 
    				const UTL::FloatM& 	        force_range, 
                    UTL::VI_MEASURE_TYPE 		measure_type, 
                    const UTL::FloatM& 	        measure_range,
                    const UTL::FloatM&	        clamp_max_value, 
                    const UTL::FloatM&         	clamp_min_value,
                    const UTL::FloatM&  		    high_limit, 
                    const UTL::FloatM&         	low_limit);
	
	// The following methods add the setup info without breaking it down on a
    // per channel basis. We get a better performance this way, but the pin
    // groups should not be overlapping.    
	void AddPinBasedSetup (
    				UTL_DCTEST_PIN_GROUP_SETUP* existing_setup,
                    const UTL::PinML& 	pins,
    				UTL::VI_FORCE_TYPE 			force_type, 
    				const UTL::FloatM1D& 		force_value, 
    				const UTL::FloatM1D&         force_range, 
                    UTL::VI_MEASURE_TYPE 		measure_type, 
                    const UTL::FloatM1D&         measure_range,
                    const UTL::FloatM1D&         clamp_max_value, 
                    const UTL::FloatM1D&         clamp_min_value,
                    const UTL::FloatM1D&         high_limit, 
                    const UTL::FloatM1D&         low_limit);
	
	void AddPinBasedSetup (
    				UTL_DCTEST_PIN_GROUP_SETUP* existing_setup,
    				const UTL::PinML& 	pins,
    				UTL::VI_FORCE_TYPE 			force_type, 
    				const UTL::FloatM& 			force_value, 
    				const UTL::FloatM& 	        force_range, 
                    UTL::VI_MEASURE_TYPE 		measure_type, 
                    const UTL::FloatM& 	        measure_range,
                    const UTL::FloatM&	        clamp_max_value, 
                    const UTL::FloatM&         	clamp_min_value,
                    const UTL::FloatM&  		    high_limit, 
                    const UTL::FloatM&         	low_limit);	

	// Converts the existing pin-based setups to channels-based. That is
    // used when overlapping PGIDs are detected and acording to the requirements
    // that is legal and the last setup for a given pin should prevail.
	void SwitchToChannelBasedSetup ();

public:
	
	/// Constructor
    UTL_DCTEST_SETUP_MANAGER();

	/// Returns the singleton instance
	static UTL_DCTEST_SETUP_MANAGER* GetInstance()
    {return (Instance) ? Instance: Instance = new UTL_DCTEST_SETUP_MANAGER();}

	/// Destructor. It delets the setups.
    ~UTL_DCTEST_SETUP_MANAGER()
    {
        std::vector<unsigned>::iterator iter;
        for (iter = ChannelSetupsUsage.begin(); iter != ChannelSetupsUsage.end(); iter++)
            delete ChannelSetups[*iter];
        ChannelSetups.clear();
        ChannelSetupsUsage.clear();
  
        std::vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator siter;
        for (siter = PinGroupSetups.begin(); siter != PinGroupSetups.end(); siter++)
            delete *siter;
        PinGroupSetups.clear();
        LastSetupPtr = NULL;   // LastSetupPtr is already deleted from PinGroupSetups iter
        Instance = NULL;
    }
	
	/// Clears all setups.
    /** This is called by the generic DCTEST driver at the end of test. */
    void ClearSetups()
    {
        LastPins = UTL::UTL_VOID;
        
        if (SetupType == UTL_DCTEST_SETUP_CHANNEL_BASED)
        {
            // Clear channel based setup:
            std::vector<unsigned>::iterator iter;
            for (iter = ChannelSetupsUsage.begin(); iter != ChannelSetupsUsage.end(); iter++)
                ChannelSetups[*iter]->Clear = true;
            // Hope for the best next time:        
            SetupType = UTL_DCTEST_SETUP_PIN_BASED;
        }    
	else
        {
            // Clear pin based setup:
	    std::vector<UTL_DCTEST_PIN_GROUP_SETUP*>::iterator iter;
            for (iter = PinGroupSetups.begin(); iter != PinGroupSetups.end(); iter++)
            	delete *iter;                
            PinGroupSetups.clear();
            LastSetupPtr = NULL; // LastSetupPtr is already deleted from PinGroupSetups iter                   
        }    
    }
	
	/// Adds a setup for a given pin group. Uses M arguments.
	void AddSetup (const UTL::PinML& 	pins,
    			   UTL::VI_FORCE_TYPE 	force_type, 
    			   const UTL::FloatM& 	force_value, 
    			   const UTL::FloatM&    force_range, 
                   UTL::VI_MEASURE_TYPE 	measure_type, 
                   const UTL::FloatM&    measure_range,
                   const UTL::FloatM&    clamp_max_value, 
                   const UTL::FloatM&    clamp_min_value,
                   const UTL::FloatM&    high_limit, 
                   const UTL::FloatM&    low_limit);

	/// Adds a setup for a given pin group. Uses M1D arguments.
	void AddSetup (const UTL::PinML& 	pins,
    			   UTL::VI_FORCE_TYPE 	force_type, 
    			   const UTL::FloatM1D& 	force_value, 
    			   const UTL::FloatM1D&  force_range, 
                   UTL::VI_MEASURE_TYPE 	measure_type, 
                   const UTL::FloatM1D&  measure_range,
                   const UTL::FloatM1D&  clamp_max_value, 
                   const UTL::FloatM1D&  clamp_min_value,
                   const UTL::FloatM1D&  high_limit, 
                   const UTL::FloatM1D&  low_limit);
	
	/// Obtains the setup for a given pin group. 
    /** It returns true if no errors have been detected.
        A pointer to the setup data is returned into the "setup" argument. 
        This method is for use in the dctest_vi and dctest_cpmu drivers. */
	bool GetSetup (const UTL::PinML& pins, 
    			   UTL_DCTEST_PIN_GROUP_SETUP*& setup);

	/// Obtains the setup for a given mixed pin group. 
    /** A pin group is mixed if some pins need to be measured with their
        PPMU and others with the CPMU. The separation is done based on the PPMU
        constraints assuming the CPMU constraints are higher by absolute value.
        That may not always be true (e.g. FXHV instrument). This method is for 
        use with instruments that support both PPMU and CPMU (dctest_mix driver).
        It returns two PinMLs for use in conjuction with utl_IPinML::SetPinFilter 
        to filter the CPMU and PPMU pins. Either can be empty.
        It uses the force&measure range and clamp constraints for the PPMU to 
        make that decision in conjunction with the optimization method. 
        It obtains the constraints through the VI drivers. The optimization for
        accuracy always uses the CPMU. 
        A pointer to the setup data is returned into the "setup" argument. 
        The filtered_pins argument represents the pins passed to the physical DCTEST
        drivers. The pins argument represents the overall pins of which the pins
        of the given DCTEST driver can be a subset. The passed list of drivers is used for
        obtaining the PPMU constraints through the VI property manager.
        The method returns true if no errors have been detected. */
	bool GetMixedSetup (const UTL::PinML& pins, 
    					const utl_IPinML& filtered_pins,
                        const std::vector<UTL_DRIVER*>& drivers,
 					    UTL::OPTIMIZATION_METHOD opt_method,
                        UTL::PinML*& cpmu_pins,
                        UTL::PinML*& ppmu_pins,
                        UTL_DCTEST_PIN_GROUP_SETUP*& setup);

	/// Returns the last measured setup except for the test limits.
	void GetInfo (const UTL::PinML& pins, UTL::DCTESTInfoStruct& info);                        

	/// Returns the low limits of the last measured setup.
	void GetLowLimits  (const UTL::PinML& pins, UTL::FloatM1D& limits);                        

	/// Returns the high limits of the last measured setup.
	void GetHighLimits (const UTL::PinML& pins, UTL::FloatM1D& limits);                        
    
    // Returns the last measure type. 
    /** Can be used to determine the result units if the last setup is valid. */
	UTL::VI_MEASURE_TYPE GetLastMeasureType()
    {return (LastSetupPtr) ? LastSetupPtr->MeasureType: UTL::VI_MEASURE_V;}                        
};

