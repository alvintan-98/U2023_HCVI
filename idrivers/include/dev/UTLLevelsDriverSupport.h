#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Generic properties in support of the Levels object and DCTEST 
    @ingroup Drivers */

#include "dev/UTL_LevelsSupport.h"
#include "dev/UTLSysSupport.h"
#include "dev/UTLDCTestSupport.h"
#include "dev/UTLDCTestSetupManager.h"
#include "dev/UTLPropertyPM1D.h"
#include "dev/UTLViSupport.h"

/// Levels object model interface interpreter property.
/** It interprets the VI levels column. The DCTEST and Power Sequence columns 
    are handled at a higher level in the infrastructure. 
    It requires the registration of the VI_MCL_EXECUTIVE property object for
    the actual execution. 
    It's intended for registration from physical VI drivers to obtain that capability.*/
class VI_LEVELS_INTERPRETER : public UTL_PROPERTY_STRUCT_PINML
{
	UTL_DRIVER*				ParentDriver;
	UTL_PROPERTY_MANAGER* 	PropertyManager;
    int						HWType;
    
protected:
	/// The ID of the driver to call for the HW cells.
    /** A derived class can alter this, which is the parent driver by default. */
    intptr_t				HwCellDriverID;
    
public:
    /// Constructor
    /** Should be used in physical VI drivers to register a VI_PR_LVL_INTR property
        for the interpretation of the VI column of the Levels object. A pointer to the
        driver and a valid hardware type for that driver should be passed. */
    VI_LEVELS_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type):
    	UTL_PROPERTY_STRUCT_PINML(UTL::VI_PR_LVL_INTR,
        						 (UTL_PROPERTY_DESCRIPTION)
                    			 (UTL_PROPERTY_WITHOUT_CACHE | 
                    			  UTL_PROPERTY_WITHOUT_VALIDATE | 
                    			  UTL_PROPERTY_WITHOUT_GLOBAL_SS)) 
                                  {PropertyManager = parent_driver->GetPropertyManager();
                                   ParentDriver = parent_driver; 
                                   HWType = hw_type;
                                   HwCellDriverID = parent_driver->GetDriverID();}

    /// Interprets the Levels object VI column.                               
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);

	/// Returns the ID of the driver to use when adding HW cells. It's the parent driver by default.
    intptr_t GetHwCellDriverID () const {return HwCellDriverID;}
};

/// VI pin type model interface interpreter property. 
/** It interprets the ReloadAtStart and ReloadAtTest events of the VI pin 
    type. It's intended for physical VI drivers to register or derive from to
    implement ganging. 
    It requires the registration of the VI_MCL_EXECUTIVE property object for
    the actual execution. */
class VI_PIN_TYPE_INTERPRETER : public UTL_PROPERTY_STRUCT_PINML
{
	UTL_DRIVER*				ParentDriver;
	UTL_PROPERTY_MANAGER* 	PropertyManager;
    int						HWType;
    
    ///////////////////////////////////////////////////////////////////////////
    // Constraints tracking attributes.
    
    // This enables/disables the constraints tracking:
    bool HWConstraintsTracking;
    
    // Will store the pin type info here:
    struct PIN_TYPE_INFO
    {
    	// This holds the number of resources for a given pin type and HW type.
        unsigned ResourceCount;
        
        // This holds the constraints value multiplier for each constraint type.
        // This is necessary for current and voltage ganging.
        // The array is indexed by the values of PINTYPE_CONSTRAINT_TYPE. 
        // It can be a sparse array.
        std::vector<unsigned> HWConstraintMultiplier;
        
        PIN_TYPE_INFO (unsigned max_constraint_type):
        	HWConstraintMultiplier (max_constraint_type, 1),
            ResourceCount(0) {}	
    };

    // This 2D array holds the pin type info per HW type and pin type.
    // The first index is the HW type and the second is the pin type ID. Both
    // are sparse. 
    std::vector< std::vector<PIN_TYPE_INFO*> > PinTypeData;
    
    // Will store the HW constraints in this type:
    struct CONSTRAINT
    {
        bool	Valid;
    	double  Min, Max;
    };
    
    // Will bundle the HW constraints and the tracking counts in this type:
    struct CONSTRAINTS_TRACKING_INFO
    {
    	// This stores the current resource count, indexed by the pin type ID.
        // It's a sparse array.
        std::vector<unsigned> ResourceCount;
        
        // This holds the HW constraints. Will be indexed by the values of
        // PINTYPE_CONSTRAINT_TYPE. It can be a sparse array.
        std::vector<CONSTRAINT> HWConstraints;
    };

	// We will figure out the max ID of a constraint used.
    int MaxConstraintType;

	// This 3D array holds the HW constraints and the current counts.
    // It's indexed by the parameter (0, 1, ..., non-sparse), 
    // the HW type (sparse), and the mode (sparse). 
    std::vector< std::vector< std::vector<CONSTRAINTS_TRACKING_INFO*> > > ModeData;
    ///////////////////////////////////////////////////////////////////////////

	// We need this handle for a dummy expression to be able to pass an MCL
    // without a value.
	static int DummyExpressionHandle;
    
protected:
// @cond INTERNAL
    // Reset the tracking mechanism. It's called upon the 
    // UTLPinType::ResetID event by the Write method.
    void ResetHWConstraintsTracking ();                         

	// This counts and stores per HW type the resources in the passed pins.
    // and initializes resource counters.
    // It's called by the Write method. That needs to happen before the 
    // Update* methods are called.
    void FindHWCounterLimits (const utl_IPinML &pins, unsigned pin_type_id);
	
// @endcond

	/// The ID of the driver to call for the HW cells.
    /** A derived class can alter this, which is the parent driver by default. */
    intptr_t	HwCellDriverID;
    
public:
    /// Constructor
    /** Should be used in physical VI drivers to register a VI_PR_PT_INTR property
        for the interpretation of the VI pin type events. A pointer to the
        driver and a valid hardware type for that driver should be passed. 
        The constraints_tracking argument is obsolete. */
    VI_PIN_TYPE_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type, 
    						 bool constraints_tracking = false):
    	UTL_PROPERTY_STRUCT_PINML(UTL::VI_PR_PT_INTR,
        						 (UTL_PROPERTY_DESCRIPTION)
                    			 (UTL_PROPERTY_WITHOUT_CACHE | 
                    			  UTL_PROPERTY_WITHOUT_VALIDATE | 
                    			  UTL_PROPERTY_WITHOUT_GLOBAL_SS)) 
                                  {PropertyManager = parent_driver->GetPropertyManager();
                                   ParentDriver = parent_driver; 
                                   HWType = hw_type; MaxConstraintType = 0;
                                   HWConstraintsTracking = constraints_tracking;
                                   HwCellDriverID = parent_driver->GetDriverID();}

// @cond INTERNAL
    VI_PIN_TYPE_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type, int propID,
                              bool constraints_tracking = false):
               UTL_PROPERTY_STRUCT_PINML(propID,
                                        (UTL_PROPERTY_DESCRIPTION)
                                        (UTL_PROPERTY_WITHOUT_CACHE |
                                        UTL_PROPERTY_WITHOUT_VALIDATE |
                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS))
                                  {PropertyManager = parent_driver->GetPropertyManager();
                                   ParentDriver = parent_driver;
                                   HWType = hw_type; MaxConstraintType = 0;
                                   HWConstraintsTracking = constraints_tracking;
                                   HwCellDriverID = parent_driver->GetDriverID();}
    ~VI_PIN_TYPE_INTERPRETER();                               
// @endcond
                                   
    /// Interprets the VI pin type events ReloadAtStart and ReloadAtTest..                               
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);

    /// Returns the hardware type passed at construction.
    int GetHWType() const	{ return HWType; }
    
	/// Returns the ID of the driver to use when adding HW cells. It's the parent driver by default.
    intptr_t GetHwCellDriverID () const {return HwCellDriverID;}

// @cond INTERNAL
    // The following services are in support of changing the pin type constraints
    // when the instrument resources' modes change. This is required for a small
    // number of instruments such as HDVI (VIS vs. PAS output voltage), VIS16 (
    // output current at the 60V range vs. lower ranges), VI16B (extended mode
    // voltage and current), FX digital (high voltage vs. normal voltage).
    // We will call the setting that causes the constraints to change a 
    // "parameter". This can be optional since for most instruments there will
    // be only one such parameter, but the concept allows many.
    // If a driver supports multiple HW types, a parameter may not be applicable 
    // to all of them, which requires the HW type to be involved.
    // The parameter can be set to different values ("modes") for a given
    // HW type and each mode may affect one or more types of constraints. 
    // The modes will typically be enumerated values coming from the user domain.
	//
    // This infrastructure works by finding and storing the max number of
    // resources per HW type and pin type in the Write method and then keeping
    // track of the number of resources of each pin type in each mode. When 
    // resources switch from one mode to another and the outgoing mode bucket
    // becomes empty or the incoming mode bucket was just empty, the constraints
    // are evaluated and a call to the pin type is made to update its constraint
    // expressions.
   
    
    // Define new HW constraints. This should be done at driver initialization 
    // time and may be reapplied if constraints change by some other factor.
    void RegisterHWConstraints (int hw_type, int mode, 
    					 	  PINTYPE_CONSTRAINT_TYPE constraint_type, 
                         	  double min, double max,
                         	  unsigned parameter = 0);




// @endcond
};

/// VI Levels object and VI pin type model interface executive property.
/** It requires the registration of VI_PIN_TYPE_INTERPRETER and VI_LEVELS_INTERPRETER 
    properties for the interpretation of the Levels and pin type objects. 
    Should be used in physical VI drivers to obtain that capability. */
class VI_MCL_EXECUTIVE : public UTL_PROPERTY_STRUCT_PINML
{
    UTL_DRIVER*				ParentDriver;
    UTL_PROPERTY_MANAGER* 	PropertyManager;
    int						HWType;

public:
    /// Constructor
    /** Should be used in physical VI drivers to register a VI_PR_MCL_EXEC property
        for the execution of VI Levels columns and VI pin type ReloadAtTest and
        ReloadAtStart events. A pointer to the driver and a valid hardware type
        for that driver should be passed. */
    VI_MCL_EXECUTIVE (UTL_DRIVER* parent_driver, int hw_type):
        UTL_PROPERTY_STRUCT_PINML(UTL::VI_PR_MCL_EXEC, (UTL_PROPERTY_DESCRIPTION)
            (UTL_PROPERTY_WITHOUT_CACHE | 
            UTL_PROPERTY_WITHOUT_VALIDATE | 
            UTL_PROPERTY_WITHOUT_GLOBAL_SS)) 
    {
        PropertyManager = parent_driver->GetPropertyManager();
        ParentDriver = parent_driver; 
        HWType = hw_type;
    }

    /// Executes VI Levels columns and pin type events.
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

/// System model interface executive property.
/** It executes Levels object Power Sequence columns. It's intended for physical
    system drivers to register in order to obtain this capability. */
class SYSTEM_MCL_EXECUTIVE : public UTL_PROPERTY_STRUCT_PINML
{
    UTL_DRIVER*				ParentDriver;
    UTL_PROPERTY_MANAGER* 	VIPropertyManager;

	// Will store the Power Column information here:
	struct POWER_COLUMN_INFO
    {	
    	PinML 		Pins;
        FloatM1D	Vforce;
        FloatM1D	Vstop;
        FloatM1D	Vrange;
        FloatM1D	Vstep;
        double		VforceScalar;	// Vforce if scalar
        double		VstopScalar;	// Vstop if scalar
        double		VstepScalar;	// Vstep is scalar
        double		StepDelay;
        bool		IsScalar;		// True if Vforce, Vstop, and Vstep are the same for all pins
        bool		IsDone;			// True if all pins are at the target level
    };
    
   	// This will hold enough elements to accomodate the Levels object with 
    // the most power columns.
    std::vector<POWER_COLUMN_INFO*> PowerColumns;
    
	// This is the number of power columns stored in the PowerColumns array.
    // Note that the array may be bigger if the previously handled levels 
    // object has had more columns.
    int	PowerColumnNum;

	// This indicates if have a sequence in progress. We need that to be able
    // to start clean after an error.
	bool SequenceInProgress;
    
	// Add power column info:
	void AddPowerColumn (const PinML& pins,  const FloatM& vcc,
    					 const FloatM& step, const FloatM& step_delay);    

	// This obtains the Vstart and Vrange for all columns and finds the step
    // delays.
	void PreparePowerSequence ();  
    
	// Steps up the force value and determines if the end has been reached.
    // It returns false if done, true otherwise. 
	bool PowerColumnValueStep (double& vforce, double vstop, double vstep)
    {
        if (vforce < vstop)
        {
             vforce += vstep;
             if (vforce >= vstop)
             {
             	vforce = vstop;
                return false;
             }
    	}
        else
        {
             vforce -= vstep;
             if (vforce <= vstop)
             {
             	vforce = vstop;
                return false;
             }
    	}
        return true;
    }                            

    // Clean up after the last power sequence:
    void PowerSequenceCleanup()
    {
		PowerColumnNum = 0;
        SequenceInProgress = false;
    } 

public:
    /// Constructor
    /** Should be used in physical system drivers to register a SYSTEM_PR_MCL_EXEC property
        for the execution of Power Sequence columns. A pointer to the driver 
        should be passed. */
    SYSTEM_MCL_EXECUTIVE (UTL_DRIVER* parent_driver):
        UTL_PROPERTY_STRUCT_PINML(UTL::SYSTEM_PR_MCL_EXEC, (UTL_PROPERTY_DESCRIPTION)
            (UTL_PROPERTY_WITHOUT_CACHE | 
            UTL_PROPERTY_WITHOUT_VALIDATE | 
            UTL_PROPERTY_WITHOUT_GLOBAL_SS)) 
    {
        VIPropertyManager  = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
        ParentDriver = parent_driver; 
        PowerSequenceCleanup();
    }

    /// Destructor - deletes the power sequence cache.
    ~SYSTEM_MCL_EXECUTIVE ()
    {
    	// Delete the Power Columns info:
    	std::vector<POWER_COLUMN_INFO*>::iterator pciter;
        for (pciter = PowerColumns.begin(); pciter != PowerColumns.end(); pciter++)
			delete *pciter;        
    }

    /// Executes Power Sequence columns.
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


/// DCTest Execute Property
/** This is a collection of methods shared between the 3 physical DCTest drivers.
    Each driver inherits from this property and implements the Validate and Write
    methods. */
class DCTEST_EXECUTIVE: public UTL_PROPERTY_STRUCT_PINML
{
protected:
	/// Storage for the supported VI drivers
	const std::vector<UTL_DRIVER*>& SupportedVIDrivers;

	/// Storage for the supported CPMU drivers
	const std::vector<UTL_DRIVER*>& SupportedCPMUDrivers;

	/// Storage for the supported Digital drivers
	const std::vector<UTL_DRIVER*>& SupportedDigitalDrivers;

	/// Storage for accumulating measurement results
	static FloatM1D MeasurementResults;

	/// Pointer to the DCTEST property manager for performance reasons
 	UTL_PROPERTY_MANAGER *DCTestPropMan;

	/// Pointer to the VI property manager for performance reasons
 	UTL_PROPERTY_MANAGER *VIPropMan;

	/// Pointer to the CPMU property manager for performance reasons
 	UTL_PROPERTY_MANAGER *CPMUPropMan;

	/// Pointer to the DIGITAL property manager for performance reasons
 	UTL_PROPERTY_MANAGER *DigitalPropMan;

	/// Pointer to the delay manager for performance reasons
 	UTL_DELAY_MANAGER    *DelayMan;

    /// Empty hardware type container
	const utl_HWAttr	 EmptyHWAttr;

	/// Performs a serial (per pin) DCTEST measurement through the VI drivers.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes pins, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	void MeasureVISerial   (utl_IPinML pins, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   UTL_DCTEST_PIN_GROUP_SETUP* setup); 

	/// Performs a parallel DCTEST measurement through the VI drivers.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes pins, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	void MeasureVIParallel (utl_IPinML pins, const UTL_DCTEST_EXECUTE_STRUCT& st, 
    					   UTL_DCTEST_PIN_GROUP_SETUP* setup); 

	/// Performs a validation for the DCTEST execute property through the VI drivers.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes pins, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	bool ValidateVI 	   (const utl_IPinML& pins, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   UTL_DCTEST_PIN_GROUP_SETUP* setup) const;

	/// Performs a validation for the DCTEST execute property through the VI drivers.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes a hardware type, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	bool ValidateVI 	   (int hw_type, int pin_index, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   UTL_DCTEST_PIN_GROUP_SETUP* setup) const;

	/// Performs a DCTEST measurement through the CPMU driver.
    /** It's shared between the DCTestCPMU and DCTestMix drivers. 
        It takes pins, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	void MeasureCPMU   	   (utl_IPinML pins, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					  	UTL_DCTEST_PIN_GROUP_SETUP* setup); 

	/// Performs a validation for the DCTEST execute property through the CPMU driver.
    /** It's shared between the DCTestCPMU and DCTestMix drivers. 
        It takes pins, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	bool ValidateCPMU 	     (const utl_IPinML& pins, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					     UTL_DCTEST_PIN_GROUP_SETUP* setup) const;

	/// Performs a validation for the DCTEST execute property through the CPMU driver.
    /** It's shared between the DCTestCPMU and DCTestMix drivers. 
        It takes a hardware type, the DCTEST measure statement arguments in the structure,
        and the DCTEST setup for the given pins. */
	bool ValidateCPMU 	     (int hw_type, int pin_index, const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   	 UTL_DCTEST_PIN_GROUP_SETUP* setup) const;

	/// Obtains the constraints for a given property, a property manager, and a list of drivers.
	void GetConstraints (UTL_PROPERTY_MANAGER* prop_man, 
    					 const std::vector<UTL_DRIVER*>& drivers,
                         int property_id, 
    					 const utl_IPinML& pins, FloatM1D& cmin, FloatM1D& cmax) const; 

    /// Converts a force type and a measure type to a force/measure type needed by the CPMU driver.
	VI_FORCE_MEASURE_TYPE GetForceMeasureType (VI_FORCE_TYPE ftype, VI_MEASURE_TYPE mtype) const; 

public:    

    /// Constructor - it passes a list of VI, CPMU, and/or digital drivers to support.   
	DCTEST_EXECUTIVE (const std::vector<UTL_DRIVER*>& supported_vi_drivers,
    				  const std::vector<UTL_DRIVER*>& supported_cpmu_drivers,
                      const std::vector<UTL_DRIVER*>& supported_digital_drivers);

	/// Obtains accumulated serial measurement results
	static const FloatM1D& GetMeasurementResults()
    {return MeasurementResults;}
};


/// DCTest Read Measurement Property
/** This is a collection of methods shared between the 3 DCTest drivers.
    Each driver inherits from this property and implements the Read method. */
class DCTEST_READ_MEASURE: public UTL_PROPERTY_FLOAT_PM1D
{
protected:
	/// Storage for the supported VI drivers
	const std::vector<UTL_DRIVER*>& SupportedVIDrivers;

	/// Storage for the supported CPMU drivers
	const std::vector<UTL_DRIVER*>& SupportedCPMUDrivers;

	/// Pointer to the DCTEST property manager for performance reasons
 	UTL_PROPERTY_MANAGER *DCTestPropMan;

	/// Pointer to the VI property manager for performance reasons
 	UTL_PROPERTY_MANAGER *VIPropMan;

	/// Pointer to the CPMU property manager for performance reasons
 	UTL_PROPERTY_MANAGER *CPMUPropMan;

    /// Empty hardware type container
	const utl_HWAttr	 EmptyHWAttr;
    
public:
    /// Constructor - it passes a list of VI and/or CPMU drivers to support.   
    DCTEST_READ_MEASURE(const std::vector<UTL_DRIVER*>& supported_vi_drivers,
    					const std::vector<UTL_DRIVER*>& supported_cpmu_drivers);

	/// Performs a parallel DCTEST measurement read through the VI drivers.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes pins and a value to store the results. */
	void ReadVIParallel   (const utl_IPinML& pins, FloatM1D& value);

	/// Performs a DCTEST measurement read through the CPMU drivers.
    /** It's shared between the DCTestCPMU and DCTestMix drivers. 
        It takes pins and a value to store the results. */
	void ReadCPMU         (const utl_IPinML& pins, FloatM1D& value);

	/// Performs a DCTEST measurement read from accumulated results of serial VI measurements.
    /** It's shared between the DCTestVI and DCTestMix drivers. 
        It takes pins and a value to store the results. */
	void ReadSerial 	  (const utl_IPinML& pins, FloatM1D& value);
};
