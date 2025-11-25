#include "ppmu_lib.h"

#if 0
const	bool DEBUG_FLAG	= true;
#else
const	bool DEBUG_FLAG	= false;
#endif

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Miscellaneous
//
class PPMU_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
    PPMU_PR_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, VI_ACCURACY_HIGH)
	{
		AddConstraint( VI_ACCURACY_HIGH );
		AddConstraint( VI_ACCURACY_LOW );
	} 
	void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare) 
  	{ 
		//	intentionally left blank :  fx1 ppmu doesn't care about it
    }	// Write
};

class PPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
{
public:
    PPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
};

class PPMU_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS *ppmuDriverConstants ) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_VFORCE)
  {	constants = ppmuDriverConstants;}
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MAX_VFORCE;
	max = constants->ppmu_MAX_VFORCE;
  }
private:
  PPMU_CONSTANTS *constants;  
};
   
class PPMU_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS *ppmuDriverConstants ) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MIN_VFORCE)
  {constants = ppmuDriverConstants;}
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_VFORCE;
	max = constants->ppmu_MIN_VFORCE;
  }
private:
  PPMU_CONSTANTS *constants;  
};

class PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
	PPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

	bool Validate ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) const { return true; }
    bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const { return true; }
	void Write 	  ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) {}		
};

class PPMU_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	PPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, FALSE ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value) 
  	{
		value = true;
	}
};

class PPMU_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	PPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, FALSE ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value) 
  	{
		value = true;
	}
};

class PPMU_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
	PPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}

	void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT	& value)
  	{
		UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
		st.Alarms = VI_ALARM_NONE;
	}
};

class PPMU_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
	PPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, 1.0 ) {}

	void Read (const utl_IPinML& pins, FloatM1D& value) 
  	{
		value = 1.0;
	}
};

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//	config setup
//

class PPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
  PPMU_PR_CONFIG_SETUP( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags ) 
	: UTL_PROPERTY_STRUCT_PINML( propertyId, usageFlags )
  {
	ppmuPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
  }
  
  //bool	Validate( const utl_IPinML& pins,	 const	UTL_GENERIC_STRUCT& value ) const;
  //bool 	Validate( int 	hw_type, int pin_index,	const UTL_GENERIC_STRUCT& value ) const;
  //void	Write	( const utl_IPinML& pins,	 const	UTL_GENERIC_STRUCT& value);

  //private:
  //UTL_PROPERTY_MANAGER *ppmuPM;
  //};


  //bool PPMU_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;

	if ( DEBUG_FLAG ) printf( "\t\tPPMU_PR_CONFIG_SETUP::Validate called task\n" );

	switch (st.Task)
	{
		case	UTL_VI_SET_CONFIG_INDEPENDENT_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tPPMU_PR_CONFIG_SETUP::Validate for a Config Independent task\n" );

			break;
		}
		case	UTL_VI_SET_CONFIG_NO_MODE_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONFIG_NO_MODE_SETUP::Validate for a Config task\n" );

			FloatM1D		maxV  ( pins.GetNumPins(), st.MaxV );
			FloatM1D		maxI  ( pins.GetNumPins(), st.MaxI );

			if (   ! ppmuPM->ValidateProperty( VI_PR_CONFIG_V, 	 pins, maxV   )
				|| ! ppmuPM->ValidateProperty( VI_PR_CONFIG_I, 	 pins, maxI   ) )
			{
				return false;
			}
			break;
		}
		case	UTL_VI_SET_CONFIG_WITH_MODE_TASK :
		{
			if ( DEBUG_FLAG ) printf( "\t\tXS_PPMU_PR_CONFIG_WITH_MODE_SETUP::Validate for a Config task\n" );

			FloatM1D		maxV  ( pins.GetNumPins(), st.MaxV );
			FloatM1D		maxI  ( pins.GetNumPins(), st.MaxI );
			VIConfigModeM1D	config( pins.GetNumPins(), st.Config );

			if (   ! ppmuPM->ValidateProperty( VI_PR_CONFIG_MODE, pins, config )
				|| ! ppmuPM->ValidateProperty( VI_PR_CONFIG_V, 	 pins, maxV   )
				|| ! ppmuPM->ValidateProperty( VI_PR_CONFIG_I, 	 pins, maxI   ) )
			{
				return false;
			}
			break;
		}
	}
	return true;
}

  //bool PPMU_PR_CONFIG_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	if(DEBUG_FLAG) printf(" UTL_VI_CONFIG_SETUP Validate hwtype \n ");

	const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
	switch(st.Task)
	{
		case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
		{
			break;
		}
		case UTL_VI_SET_CONFIG_NO_MODE_TASK:
		{
			break;
		}
		case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
		{
			break;
		}

	}
	return true;
}


  //void PPMU_PR_CONFIG_SETUP::Write( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value )
void Write( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value )
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
  
  if ( DEBUG_FLAG ) printf(" UTL_VI_CONFIG_SETUP Write  \n ");
  
  //bool redundant = true;
  switch (st.Task)
	{ // copied from dpin96
	case	UTL_VI_SET_CONFIG_INDEPENDENT_TASK :
	case	UTL_VI_SET_CONFIG_NO_MODE_TASK:
	case	UTL_VI_SET_CONFIG_WITH_MODE_TASK:
	  // NoOp: Not supported by DPIN96_PPMU
	  break;
	default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
							"Unsupported API ( CONFIG_SETUP )",
							NO_SITES,
							UTL_VOID,
							__FILE__, __LINE__);
			break;
	}
}

private:
  UTL_PROPERTY_MANAGER *ppmuPM;
};
	  

class XS_PPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>
{
public:
    XS_PPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> (propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, VI_CONFIG_CONTINUOUS )
	{
	} 
};

class PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS,  ppmuDriverConstants->ppmu_MAX_VFORCE)
  { constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_VFORCE;
	max = constants->ppmu_MAX_VFORCE;
  }
private:
  PPMU_CONSTANTS *constants;  
};

class PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_IFORCE)
  { constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_IFORCE;
	max = constants->ppmu_MAX_IFORCE;
  }
private:
  PPMU_CONSTANTS *constants;  
};

class PPMU_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>
{
public:
    PPMU_PR_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, VI_SWITCH_AUTO)
	{
	}   
};

class PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    PPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, UTL::VI_GATE_ON)
	{
		AddConstraint(VI_GATE_ON);
		AddConstraint(VI_GATE_OFF_LOZ);
	}   

   // write (empty version needed to prevent saving to cache)
	void Write( const utl_IPinML &pins, const VIGateStateM1D &gateState )
	{
	} 
};


// SPR 140879: Restore clamp properties to original state
class PPMU_PR_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants)
          : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MIN_VCLAMP_LO)
  { constants = ppmuDriverConstants; }
  
  void GetConstraints (double& min, double& max) const
  {
        min = constants->ppmu_MIN_VCLAMP_LO;
        max = constants->ppmu_MAX_VCLAMP_LO;
  }

private:
  PPMU_CONSTANTS *constants;
};

// SPR 140879: Restore clamp properties to original state
class PPMU_PR_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants)
          : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_VCLAMP_HI)
  { constants = ppmuDriverConstants; }

  void GetConstraints (double& min, double& max) const
  {
        min = constants->ppmu_MIN_VCLAMP_HI;
        max = constants->ppmu_MAX_VCLAMP_HI;
  }

private:
  PPMU_CONSTANTS *constants;
};



class PPMU_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MIN_ICLAMP )
  { constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_ICLAMP;
	max = constants->ppmu_MAX_ICLAMP;
  }
private:
  PPMU_CONSTANTS *constants;  
};

class PPMU_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS,  ppmuDriverConstants->ppmu_MAX_ICLAMP)
  { constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_ICLAMP;
	max = constants->ppmu_MAX_ICLAMP;
  }
private:
  PPMU_CONSTANTS *constants;  
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	connect
//
class PPMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>
{
public:
    PPMU_PR_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, VI_DISCONNECTED)
	{
		AddConstraint(VI_TO_DUT);
		AddConstraint(VI_DISCONNECTED);
	} 
};

class PPMU_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    PPMU_PR_HS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, VI_MODE_VM)
	{
		AddConstraint( VI_MODE_LOCAL );
		AddConstraint( VI_MODE_REMOTE ); // no-op: not supported but no fault
		AddConstraint( VI_MODE_VM );
	}   
};

class PPMU_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    PPMU_PR_LS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, VI_MODE_LOCAL)
	{
		AddConstraint( VI_MODE_LOCAL );
		AddConstraint( VI_MODE_REMOTE ); // no-op: not supported but no fault
	}   
};

class PPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D {
public:
  PPMU_PR_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, 0.0)
  {
	constants = ppmuDriverConstants;
  }

  void GetConstraints (double& min, double& max) const
  {
	min = constants->ppmu_MIN_VFORCE;
	max = constants->ppmu_MAX_VFORCE;
  }

  // void GetConstraints (double& min, double& max) const;
 private:
  PPMU_CONSTANTS *constants;  
};

class PPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
   PPMU_PR_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, VI_FORCE_V )
	{
		AddConstraint( VI_FORCE_V );
		AddConstraint( VI_FORCE_I );
	} 
};

//
// sets the upper and lower limit for the voltage pin type constraints
// see /vobs/objects/models/UTLPinType.cpp
//
class PPMU_PR_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    // SPR 140879: Default value should alway be within VFORCE constraints, so set to VFORCE_MAX.
    PPMU_PR_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_VRANGE)
  { constants = ppmuDriverConstants; }
  //
  // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
  // to encompass both the VFORCE and VCLAMP ranges.
  //
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_VRANGE;
	max = constants->ppmu_MAX_VRANGE;
  }
  //
  // SPR 140879: Used to perform runtime checking of the voltage range. This should be the
  // return the same limits as VFORCE during runtime checking. Not used to construct the
  // HW Pin Type constraints.
  //
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const {
      utl_IPinMLIter      piter;
      utl_IRWFloatM1DIter minIter(min, piter);
      utl_IRWFloatM1DIter maxIter(max, piter);

      for (piter = pins.Begin(); !piter.End(); piter++) {
          *minIter = constants->ppmu_MIN_VRANGE;
          *maxIter = constants->ppmu_MAX_VRANGE;
      }
  }
  //
  // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
  // to encompass both the VFORCE and VCLAMP ranges.
  //
  void GetConstraints (int hardware_type_id, double& min, double& max) const {
      min = std::min(constants->ppmu_MIN_VRANGE, constants->ppmu_MIN_VCLAMP_LO);
      max = std::max(constants->ppmu_MAX_VRANGE, constants->ppmu_MAX_VCLAMP_HI);
  }
  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
  {
      return(true);
  }

  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(int hardware_type_id, const FloatM& value) const
  {
      return(true);
  }

  // not in DPIN, therefor commenting out.
  //void Read     (const utl_IPinML& pins,       IntM1D& value);
private:
  PPMU_CONSTANTS *constants;
};

// sets the upper and lower limit for the current pin type constraints
// see /vobs/objects/models/UTLPinType.cpp
class PPMU_PR_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  PPMU_PR_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS,  ppmuDriverConstants->ppmu_MAX_IRANGE)
  { constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_IRANGE;
	max = constants->ppmu_MAX_IRANGE;
  }

  //
  // SPR 140879: The IRANGE value is used to best fix the range. Thus, any IRANGE value
  // should be legal. The driver will select the best fix range.
  //
  bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
  {
      return(true);
  }

  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(int hardware_type_id, const FloatM& value) const
  {
      return(true);
  }

private:
  PPMU_CONSTANTS *constants;
};       

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	force current setup
//
//
class PPMU_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS,  0.0) {constants = ppmuDriverConstants;}
  void GetConstraints (double& min, double& max) const {
	min = constants->ppmu_MIN_IFORCE;
	max = constants->ppmu_MAX_IFORCE;
  }
private:
  PPMU_CONSTANTS *constants;  
};

// *********************** START MEASURE SECTION ****************************
//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Measurement
//
class PPMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    PPMU_PR_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS, VI_MEASURE_UNDEFINED)
	{
		AddConstraint(VI_MEASURE_UNDEFINED);
		AddConstraint(VI_MEASURE_V);
		AddConstraint(VI_MEASURE_I);
	}   
};

class PPMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE>
{
public:
    PPMU_PR_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, VI_MEASURE_AVERAGE)
	{
	}   
};

class PPMU_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    PPMU_PR_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS, VI_FILTER_BYPASS)
	{
		AddConstraint( VI_FILTER_BYPASS );
	}   
};

class PPMU_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PPMU_PR_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS, 1) {}
  void GetConstraints (unsigned int & min, unsigned int& max) const { min = 1; max = 128; } //1 << 20; } // no sampling mode so sample can only be 1
};

class PPMU_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS,   0.0) {}
    void GetConstraints (double& min, double& max) const { min = 0.00; max = 120.0; }					//	same max as diamond no value gets set but no error sent back either
};

class PPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    PPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags,  1.0) {}
    void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
};

class PPMU_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    PPMU_PR_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (propertyId , usageFlags , MEASURE_PARALLEL)
	{
		AddConstraint(MEASURE_SERIAL);
		AddConstraint(MEASURE_PARALLEL);
	}   
};

class PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
	PPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
            : UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, UTL_FAIL_VALUE ) {}

	void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }
};

class PPMU_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  PPMU_PR_MEASURE_VRANGE( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants ) 
	: UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_VMEAS )
  {	constants = ppmuDriverConstants; }
  //
  // SPR 140879: Used to construct the HW Pin Type Constraints. Set the MEASURE_VRANGE min and max
  // to encompass both the VFORCE and VCLAMP ranges.
  //
  void GetConstraints (double& min, double& max) const {
        min = constants->ppmu_MIN_VMEAS;
        max = constants->ppmu_MAX_VMEAS;
  }
  //
  // SPR 140879: Used to construct the HW Pin Type Constraints. Set the MEASURE_VRANGE min and max
  // to encompass both the VFORCE and VCLAMP ranges.
  //
  void GetConstraints (int hardware_type_id, double& min, double& max) const {
      min = std::min(constants->ppmu_MIN_VMEAS, constants->ppmu_MIN_VCLAMP_LO);
      max = std::max(constants->ppmu_MAX_VMEAS, constants->ppmu_MAX_VCLAMP_HI);
  }
  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
  {
      return(true);
  }

  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(int hardware_type_id, const FloatM& value) const
  {
      return(true);
  }


private:
  PPMU_CONSTANTS *constants;
};

class PPMU_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  PPMU_PR_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_CONSTANTS* ppmuDriverConstants) 
	: UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, ppmuDriverConstants->ppmu_MAX_IMEAS)
  {	constants = ppmuDriverConstants; }
  void GetConstraints (double& min, double& max) const  {
	min = constants->ppmu_MIN_IMEAS;
	max = constants->ppmu_MAX_IMEAS;
  }

  //
  // SPR 140879: The IRANGE value is used to best fix the range. Thus, any IRANGE value
  // should be legal, and will set the HW to the best fit IRANGE.
  //
  bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
  {
      return(true);
  }

  //
  // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
  // should be legal, and will set the HW to the only VRANGE supported.
  //
  bool Validate(int hardware_type_id, const FloatM& value) const
  {
      return(true);
  }

private:
  PPMU_CONSTANTS *constants;
};

class PPMU_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
  PPMU_PR_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
  
  void Write (const utl_IPinML& pins, const int& value) 
  {
  }
};

class PPMU_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  PPMU_PR_READ_MEASURE_COUNT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_PROPERTIES* ppmuDriverProperties) 
	: UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags, XS_NUM_DIGITAL_CHANNELS, 0 )
  {properties = ppmuDriverProperties;} 
  
  void Read (const utl_IPinML& pins,  UnsignedM1D& value) 
  {
	utl_IPinMLIter   		pIter;
	utl_IRWUnsignedM1DIter	valueIter( value,	pIter );
	
	for( pIter = pins.Begin() ; !pIter.End() ; pIter++ )
	  {
		int	instance = (*pIter).GetInstance();
		
		*valueIter = properties->common_ppmu_MEASURE_SAMPLES->GetCache( instance );
	  }
  }
private:
  PPMU_PROPERTIES *properties;
};

class PPMU_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , XS_NUM_DIGITAL_CHANNELS,   0.0) {}
    void GetConstraints (double& min, double& max) const { min = 0.00; max = 0.0; }					//	no value gets set but no error sent back either
};


// behavior is different on FX1 and FX2, so this class needs to be here
class PPMU_PR_PPMU_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>
{
public:
  PPMU_PR_PPMU_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_PROPERTIES* ppmuDriverProperties, int hw_type)
        : UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, UTL_PASSIVE)
  {
        properties = ppmuDriverProperties;
        hwType = hw_type;
  }

  bool Validate ( const utl_IPinML& pins,       const UTL_GENERIC_STRUCT& value ) const { return true; }
  bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const { return true; }
  void Read     (const utl_IPinML& pins, UTL::EnumM1D<UTL_VI_DCL_PPMU_STATE>& ppmuState)
  {
        int nPins = pins.GetNumPins();
        VIConnectPathM1D ppmuPath(nPins);
        VIConnectModeM1D ppmuMode(nPins);
    properties->common_ppmu_CONNECT_PATH->Get(pins, ppmuPath);
    properties->common_ppmu_HS_CONNECT_MODE->Get(pins, ppmuMode);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
          for (int pIdx = 0; pIdx < nPins; pIdx++) {

                if ((ppmuPath[ *siter ][ pIdx ] == VI_TO_DUT) && !(ppmuMode[ *siter ][ pIdx ] == VI_MODE_VM))
                  ppmuState[*siter][pIdx] = UTL_ACTIVE;
                else
                  ppmuState[*siter][pIdx] = UTL_PASSIVE;
          }
        }
  }
private:
  PPMU_PROPERTIES *properties;
  int hwType;
};

class PPMU_PR_DCL_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>
{
public:
  PPMU_PR_DCL_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_PROPERTIES* ppmuDriverProperties, int hw_type, bool is_combo = true)
        : UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, UTL_PASSIVE)
  {
        digPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
        properties = ppmuDriverProperties;
        hwType = hw_type;
        isCombo = is_combo;
  }

  bool Validate ( const utl_IPinML& pins,       const UTL_GENERIC_STRUCT& value ) const { return true; }
  bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const { return true; }
  void Read     (const utl_IPinML& pins, EnumM1D<UTL_VI_DCL_PPMU_STATE>& dclState)
  {
        int nPins = pins.GetNumPins();
        VIConnectModeM1D ppmuMode(nPins);
        ConnectStateM1D digitalValue(nPins); // create a container which the digital driver can put is connect state into

        UTL_PROPERTY_MANAGER::StuffContext stuffer(digPropMan, DIGITAL_PR_DCL_PATH, hwType); // needed to set the correct set of registered properties to look through.  Without this, will only look at VI properties
        digPropMan->GetProperty(DIGITAL_PR_DCL_PATH, pins, digitalValue); // actually get the data from the digital.  returned in "digitalValue"

    properties->common_ppmu_HS_CONNECT_MODE->Get(pins, ppmuMode);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
          for (int pIdx = 0; pIdx < nPins; pIdx++) {

                if ((digitalValue[ *siter ][ pIdx ] == CONNECT_ON) && (!isCombo || (ppmuMode[ *siter ][ pIdx ] == VI_MODE_VM)))
                  dclState[ *siter ][ pIdx ] = UTL_ACTIVE;
                else
                  dclState[ *siter ][ pIdx ] = UTL_PASSIVE;
          }
        }
  }

private:
  UTL_PROPERTY_MANAGER *digPropMan;
  PPMU_PROPERTIES *properties;
  int hwType;
  bool isCombo;
};

class PPMU_PR_COMBO_DCL_PPMU_RELAY: public UTL_PROPERTY_BOOL_PM1D
{
public:
  PPMU_PR_COMBO_DCL_PPMU_RELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_PROPERTIES* ppmuDriverProperties, int hw_type )
        : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, FALSE )
  {
        digPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
        properties = ppmuDriverProperties;
        hwType = hw_type;
  }

  void Read (const utl_IPinML& pins, BoolM1D& value)
  {
        int npins = pins.GetNumPins();
        VIConnectPathM1D ppmuValue(npins);
        ConnectStateM1D digitalValue(npins); // create a container which the digital driver can put is connect state into

        UTL_PROPERTY_MANAGER::StuffContext stuffer(digPropMan, DIGITAL_PR_DCL_PATH, hwType); // needed to set the correct set of registered properties to look through.  Without this, will only look at VI properties
        digPropMan->GetProperty(DIGITAL_PR_DCL_PATH, pins, digitalValue); // actually get the data from the digital.  returned in "digitalValue"
        //digPropMan->SetDriver(VI_PR_COMBO_DCL_PPMU_RELAY, hwType); // don't think this is necessary.  (tell the property manager to set the driver back to this one)

    properties->common_ppmu_CONNECT_PATH->Get(pins, ppmuValue);
        //cout << endl << "ppmu " << digitalValue << endl;
        //cout << "ppmu " << ppmuValue << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
          {
                for (int pIdx = 0; pIdx < npins; pIdx++)
                  {
                        if ((digitalValue[ *siter ][ pIdx ] == CONNECT_ON) || (ppmuValue[ *siter ][ pIdx ] == VI_TO_DUT))
                          value[ *siter ][ pIdx ] = true;
                        else
                          value[ *siter ][ pIdx ] = false;
                  }
          }
  }

private:
  UTL_PROPERTY_MANAGER *digPropMan;
  PPMU_PROPERTIES *properties;
  int hwType;
};

class PPMU_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PPMU_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PPMU_PROPERTIES* /*ppmuDriverProperties*/, int /*hw_type*/):
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
    {
        const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
        
        switch (st.Task) 
        {
            case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
                return true;

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Triggers are not supported by FX PPMU.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
        }
    }
};
