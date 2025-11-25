/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

///////////////////////////////////////////////////////
//
//		EXAMPLE VI DRIVER
//
//	replace "dummy" below with the name of your driver
//
//	resources, hardware type, and properties below are 
//	as samples only and should modified and added to 
//	for the driver being created
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "vi_template.h"
#include "testerbus/manager/TesterBusIf.h"   // for TesterBusIf

// Make USE_CUSTOM_DISPATCHER 1 if you want to include an example of creating custom dispatcher
// The provided example uses the same dispatching way implemented in the inernal standard dispatcher.
// This allows us to use the same diagnostics library example for both cases.
#define USE_CUSTOM_DISPATCHER 0

#if USE_CUSTOM_DISPATCHER
#endif


using namespace dummy_VI;
//
//	this should be from the generic include file
//
enum GENERIC_GDT_PANEL
{
	GENERIC_GDT_PANEL_MAIN,
	GENERIC_GDT_PANEL_SECONDARY
};

// Defined in vi_DiagApiTemplate.cpp file.	
extern int g_ApiCheck_TotalMeasurmentsCounter;

namespace {

const char *dummy_VI_NAME         = "vi_example";
const char *dummy_VI_GENERIC_NAME = "vi";   // other possibilities are digital, tmu, dsp, etc.
const char *dummy_VI_VERSION      = "version_unknown"; // change this to your own version number for your drivers

const int    MAX_CHANNELS = 1; // Maximum number of channels this instrument type can occupy within a test head
const double MAX_VFORCE   = 0; // Maximum voltage force value for the instrument
const double MIN_VFORCE   = 0; // Minimum voltage force value for the instrument
const double MAX_IFORCE   = 0; // Maximum current force value for the instrument
const double MIN_IFORCE   = 0; // Minimum current force value for the instrument
const double MAX_VCLAMP   = 0; // Maximum voltage clamp value for the instrument
const double MIN_VCLAMP   = 0; // Minimum voltage clamp value for the instrument
const double MAX_ICLAMP   = 0; // Maximum current clamp value for the instrument
const double MIN_ICLAMP   = 0; // Minimum current clamp value for the instrument
const double MAX_IRANGE   = 0; // Maximum current range value for the instrument
const double MIN_IRANGE   = 0; // Minimum current range value for the instrument
const int    MAX_SAMPLES  = 1;
const double MAX_MEAS_DELAY = 1.00; // Maximum delay prior to making a measurement
const double MAX_TIMEOUT = 2.00; // Maximum amount of time a measurement can take

const int MAX_CHANNELS_PER_BOARD_EXP48  = 48;    // max # channels board (slot)
char const *const UTL_HWTYPE_EXP48      = "EXP48";     // upper-case by convention
char const *const BOARD_NAME            = "PHX_EXAMPLE48XX";

dummy_VI_DRIVER	*dummy_VIDriver = NULL;

class dummy_VI_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
	dummy_VI_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	  : UTL_PROPERTY_INT_PINML(propertyId, usageFlags )
  {}
  
  void Write (const utl_IPinML& pins, const int& value)
  {
  }
};

class dummy_VI_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML { 
 public:
  dummy_VI_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
  { }
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
	switch ( st.Task )
	  {
	  }
  }
};

class dummy_VI_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  dummy_VI_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
  { }
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
	const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
	switch ( st.Task )
	  {
	  }	
  }
};

class dummy_VI_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  dummy_VI_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
  { }
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
	switch ( st.Task )
	  {
	  }	
  }
};

class dummy_VI_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
	dummy_VI_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	  : UTL_PROPERTY_INT_PINML(propertyId, usageFlags )
  {
  }
void Write (const utl_IPinML& pins, const int& value) 
  {
  }
};

class dummy_VI_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML {
 public:
  dummy_VI_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
	{ }
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
	switch ( st.Task )
	  {
	  }	
  }
};

class dummy_VI_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxRsrcsPerIma, 0.0 )
  {
  }
  void Read (const utl_IPinML& pins,   FloatM1D& retValue  )
  {
	++g_ApiCheck_TotalMeasurmentsCounter;

	retValue = 4.9;  // return 'passing' value for call from ExampleVIDiag::Execute()
  }
};

//
//
class dummy_VI_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    dummy_VI_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
  }
};

class dummy_VI_CONNECT_RIPPLE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    dummy_VI_CONNECT_RIPPLE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void  Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
  }
};


class dummy_VI_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    dummy_VI_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	return true;
  }
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  {
	const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
	switch ( st.Task )
	  {
	  }	
  }
};

class dummy_VI_RIPPLE_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>
{
public:
  dummy_VI_RIPPLE_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH> (propertyId , usageFlags , maxRsrcsPerIma, VI_RIPPLE_DISCONNECTED) 
  {
	//AddConstraint(VI_RIPPLE_TO_DUT);
	//AddConstraint(VI_RIPPLE_TO_ABUS_DIFF);
	//AddConstraint(VI_RIPPLE_DISCONNECTED);
  }   
};

class dummy_VI_RIPPLE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>
{
public:
    dummy_VI_RIPPLE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE> (propertyId , usageFlags , maxRsrcsPerIma, VI_RIPPLE_NONINVERTED) 
        {
        AddConstraint(VI_RIPPLE_NONINVERTED);
        AddConstraint(VI_RIPPLE_INVERTED);
        }  
};

class dummy_VI_RIPPLE_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_RIPPLE_GAIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,   1) {}
    void GetConstraints (double& min, double& max) const { min = 1; max = 1;}
    
};

class dummy_VI_COMPENSATIONV_TYPE: public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
  dummy_VI_COMPENSATIONV_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> (propertyId , usageFlags, maxRsrcsPerIma,  VI_COMP_MIN_OVERSHOOT) 
  {
	//AddConstraint(VI_COMP_MIN_RISE_TIME);  
	//AddConstraint(VI_COMP_MIN_SETTLING_TIME);  
	AddConstraint(VI_COMP_MIN_OVERSHOOT);                    
  }
};

class dummy_VI_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_COMPENSATIONV_CLOAD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,   0.0) {}
    
    void GetConstraints (double& min, double& max) const { min = 0; max = DBL_MAX;}
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Miscellaneous
//
// If the instrument supports two accuracy modes this property is used to switch between them.
class dummy_VI_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
    dummy_VI_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>(propertyId, usageFlags, maxRsrcsPerIma, VI_ACCURACY_HIGH) 
	{
	  AddConstraint( VI_ACCURACY_HIGH );  // High accuracy Mode (slow)
	  AddConstraint( VI_ACCURACY_LOW );   // Low accuracy Mode (fast)
	} 
	void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare) 
  	{ 
    }
};

class dummy_VI_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
{
public:
    dummy_VI_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	  : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
  void Write (const utl_IPinML& pins, const int& value)
  {
  }
};

class dummy_VI_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxRsrcsPerIma, MAX_VFORCE) { }
  void GetConstraints (double& min, double& max) const {
	min = 0;
	max = MAX_VFORCE;
  }
};
   
class dummy_VI_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxRsrcsPerIma, MIN_VFORCE) {}
  void GetConstraints (double& min, double& max) const {
	min = MIN_VFORCE;
	max = 0;
  }
};

class dummy_VI_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
  dummy_VI_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  
  bool Validate ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) const
  {
	return true;
  }
  bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const
  {
	return true;
  }
  void Write 	  ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value )
  {
  }		
};

class dummy_VI_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	dummy_VI_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcsPerIma, false ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value) 
  	{
		value = true;
	}
};

class dummy_VI_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	dummy_VI_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcsPerIma, false ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value) 
  	{
		value = true;
	}
};

class dummy_VI_ALARM_STATUS: public UTL_PROPERTY_INT_PM1D
{
public:   
	dummy_VI_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
            : UTL_PROPERTY_INT_PM1D(propertyId, usageFlags, maxRsrcsPerIma, VI_ALARM_NONE ) {}

	void Read (const utl_IPinML& pins, IntM1D& value) 
  	{
		value = VI_ALARM_NONE;
	}
};

class dummy_VI_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
	dummy_VI_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcsPerIma, 1.0 ) {}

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
class dummy_VI_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
  dummy_VI_CONFIG_SETUP( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags ) 
	: UTL_PROPERTY_STRUCT_PINML( propertyId, usageFlags )
  {
  }
  
  bool	Validate( const utl_IPinML& pins,	 const	UTL_GENERIC_STRUCT& value ) const
  {
	return true;
  }
  bool 	Validate( int 	hw_type, int pin_index,	const UTL_GENERIC_STRUCT& value ) const
  {
	return true;
  }
  void	Write	( const utl_IPinML& pins,	 const	UTL_GENERIC_STRUCT& value)
  {
  }
};

class dummy_VI_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>
{
public:
    dummy_VI_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> (propertyId, usageFlags, maxRsrcsPerIma, VI_CONFIG_CONTINUOUS ) 
	{
	  AddConstraint( VI_CONFIG_PULSED); // remove if instrument does not support this
	  AddConstraint( VI_CONFIG_CONTINUOUS);
	} 
  void Read (const utl_IPinML& pins, VIConfigModeM1D& invalue )
  {
  }
};

class dummy_VI_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxRsrcsPerIma,  MAX_VFORCE)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_VFORCE;
	max = MAX_VFORCE;
  }
  void Read (const utl_IPinML& pins, FloatM1D& value) 
  {
  }
};

class dummy_VI_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxRsrcsPerIma, MAX_IFORCE)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_IFORCE;
	max = MAX_IFORCE;
  }
};

class dummy_VI_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>
{
public:
    dummy_VI_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE> (propertyId , usageFlags , maxRsrcsPerIma, VI_SWITCH_AUTO) 
	{
	  AddConstraint(VI_SWITCH_AUTO);
	  AddConstraint(VI_SWITCH_HOT);
	}   
};

class dummy_VI_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    dummy_VI_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> (propertyId , usageFlags , maxRsrcsPerIma, UTL::VI_GATE_ON) 
	{
		AddConstraint(VI_GATE_ON);
		AddConstraint(VI_GATE_OFF_LOZ); // remove any which the instrument does not support
		AddConstraint(VI_GATE_OFF_HIZ);
	}   

   // write (empty version needed to prevent saving to cache)
	void Write( const utl_IPinML &pins, const VIGateStateM1D &gateState )
	{
	} 
};

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//	clamps
//
class dummy_VI_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  dummy_VI_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MIN_VCLAMP )
  { }
  
  void GetConstraints (double& min, double& max) const {
	min = MIN_VCLAMP;
	max = MAX_VCLAMP;
  }
};

class dummy_VI_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_VCLAMP)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_VCLAMP;
	max = MAX_VCLAMP;
  }
};

class dummy_VI_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MIN_ICLAMP )
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_ICLAMP;
	max = MAX_ICLAMP;
  }
};

class dummy_VI_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,  MAX_ICLAMP)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_ICLAMP;
	max = MAX_ICLAMP;
  }
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	connect
//
class dummy_VI_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>
{
public:
    dummy_VI_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (propertyId , usageFlags , maxRsrcsPerIma, VI_DISCONNECTED) 
	{
		AddConstraint(VI_TO_DUT);
		//AddConstraint(VI_TO_ABUS);
		//AddConstraint(VI_LOOPBACK);
		AddConstraint(VI_DISCONNECTED);
	} 
};
// High Sense Connect Mode
class dummy_VI_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    dummy_VI_HS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId , usageFlags , maxRsrcsPerIma, VI_MODE_LOCAL) 
	{
		AddConstraint( VI_MODE_LOCAL );
		//AddConstraint( VI_MODE_REMOTE ); // no-op: not supported but no fault
		//AddConstraint( VI_MODE_REMOTE_HIZ );
		//AddConstraint( VI_MODE_VM );
		//AddConstraint( VI_MODE_THROUGH );
	}   
};
// Low Sense Connect Mode
class dummy_VI_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    dummy_VI_LS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId , usageFlags , maxRsrcsPerIma, VI_MODE_LOCAL) 
	{
		AddConstraint( VI_MODE_LOCAL );
		//AddConstraint( VI_MODE_REMOTE );
		//AddConstraint( VI_MODE_REMOTE_HIZ );
		//AddConstraint( VI_MODE_VM );
		//AddConstraint( VI_MODE_THROUGH );
	}   
};

class dummy_VI_VFORCE : public UTL_PROPERTY_FLOAT_PM1D {
public:
  dummy_VI_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcsPerIma, 0.0)
  {
  }

  void GetConstraints (double& min, double& max) const
  {
	min = MIN_VFORCE;
	max = MAX_VFORCE;
  }
};

class dummy_VI_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
   dummy_VI_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (propertyId, usageFlags, maxRsrcsPerIma, VI_FORCE_V ) 
	{
		AddConstraint( VI_FORCE_V );
		//AddConstraint( VI_FORCE_I );
		//AddConstraint( VI_FORCE_R );
	} 
};

class dummy_VI_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_VCLAMP)
  { }
  void GetConstraints (double& mini, double& maxi) const {
	mini = MIN_VCLAMP;
	maxi = MAX_VCLAMP;
  }
  void Read     (const utl_IPinML& pins,       IntM1D& value)
  {
  }
};

class dummy_VI_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  dummy_VI_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_IFORCE)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_IRANGE;
	max = MAX_IRANGE;
  }
};       

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	force current setup
//
class dummy_VI_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,  0.0)
  { }
  void GetConstraints (int hw_type, double& min, double& max) const {
	min = MIN_IFORCE;
	max = MAX_IFORCE;
  }
  void GetConstraints (const utl_IPinML& pins, FloatM1D &min, FloatM1D &max) const {
  }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Measurement
//
class dummy_VI_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    dummy_VI_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (propertyId , usageFlags, maxRsrcsPerIma, VI_MEASURE_UNDEFINED) 
	{
		AddConstraint(VI_MEASURE_UNDEFINED);
		AddConstraint(VI_MEASURE_V);
		AddConstraint(VI_MEASURE_I);
	}   
};

class dummy_VI_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE>
{
public:
    dummy_VI_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> (propertyId , usageFlags , maxRsrcsPerIma, VI_MEASURE_AVERAGE)
	{
		AddConstraint(VI_MEASURE_AVERAGE);
		AddConstraint(VI_MEASURE_SAMPLES);
	}   
};

class dummy_VI_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    dummy_VI_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (propertyId , usageFlags, maxRsrcsPerIma, VI_FILTER_BYPASS)  
	{
		AddConstraint( VI_FILTER_BYPASS );
	}   
};

class dummy_VI_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    dummy_VI_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxRsrcsPerIma, 1) {}
  void GetConstraints (unsigned int & min, unsigned int& max) const
  {
	min = 1;
	max = MAX_SAMPLES;
  }
};

class dummy_VI_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,   0.0) {}
  void GetConstraints (double& min, double& max) const
  {
	min = 0.00;
	max = MAX_MEAS_DELAY;
  }
};

class dummy_VI_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    dummy_VI_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags,  1.0) {}
  void GetConstraints (double& min, double& max) const
  {
	min = 0.0;
	max = 120.0; }
};

class dummy_VI_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    dummy_VI_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (propertyId , usageFlags , MEASURE_PARALLEL)
	{
		AddConstraint(MEASURE_SERIAL);
		AddConstraint(MEASURE_PARALLEL);
	}   
};

class dummy_VI_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
	dummy_VI_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
            : UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, maxRsrcsPerIma, UTL_FAIL_VALUE ) {}

  void GetConstraints (double& min, double& max) const
  {
	min = -DBL_MAX;
	max = DBL_MAX;
  }
};

class dummy_VI_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  dummy_VI_MEASURE_VRANGE( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, maxRsrcsPerIma, MAX_VFORCE )
  {	}
  void GetConstraints (double& min, double& max) const {
	min = MIN_VFORCE;
	max = MAX_VFORCE;
  }
};

class dummy_VI_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  dummy_VI_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D( propertyId, usageFlags, maxRsrcsPerIma, MAX_IFORCE)
  { }
  void GetConstraints (int hw_type, double& min, double& max) const  {
	min = MIN_IFORCE;
	max = MAX_IFORCE;
  }
  void GetConstraints (const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const  {
  }
};

class dummy_VI_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
  dummy_VI_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
  
  void Write (const utl_IPinML& pins, const int& value) 
  {
  }
};

class dummy_VI_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  dummy_VI_READ_MEASURE_COUNT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags, maxRsrcsPerIma, 0 )
  { } 
  
  void Read (const utl_IPinML& pins,  UnsignedM1D& value) 
  {
  }
};

class dummy_VI_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    dummy_VI_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,   0.0) {}
  void GetConstraints (double& min, double& max) const
  {
	min = 0.00;
	max = 0.00;
  }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------            global pointers                          ---------------------
//-----------------------------------------------------------------------------------------------------
// global pointers to the properties. These can be used to access dummy_VI properties from other dummy_VI properties.

/*
// force
dummy_VI_VFORCE*                   dummy_VI_VForce             = NULL;
dummy_VI_VFORCE_RANGE*             dummy_VI_VRange             = NULL;
dummy_VI_ICLAMP_MIN*               dummy_VI_IClampMin          = NULL;
dummy_VI_ICLAMP_MAX*               dummy_VI_IClampMax          = NULL;

dummy_VI_IFORCE*                   dummy_VI_IForce             = NULL;
dummy_VI_IFORCE_RANGE*             dummy_VI_IRange             = NULL;
dummy_VI_VCLAMP_MIN*               dummy_VI_VClampMin          = NULL;
dummy_VI_VCLAMP_MAX*               dummy_VI_VClampMax          = NULL;

dummy_VI_FORCE_TYPE*               dummy_VI_ForceType          = NULL;

// bandwidth
dummy_VI_COMPENSATIONV_CLOAD*      dummy_VI_CompensationVCLoad = NULL;
dummy_VI_COMPENSATIONV_TYPE*       dummy_VI_CompensationVType  = NULL;

// ripple
dummy_VI_RIPPLE_CONNECT_PATH*      dummy_VI_RipplePath         = NULL;
dummy_VI_RIPPLE_MODE*              dummy_VI_RippleMode         = NULL;

// connect
dummy_VI_CONFIG_V*                 dummy_VI_ConfigV            = NULL;
dummy_VI_CONFIG_I*                 dummy_VI_ConfigI            = NULL;
dummy_VI_CONFIG_MODE*              dummy_VI_ConfigMode         = NULL;
dummy_VI_CONNECT_PATH*             dummy_VI_ConnectPath        = NULL;
dummy_VI_HS_CONNECT_MODE*          dummy_VI_HSConnectMode      = NULL;  
dummy_VI_LS_CONNECT_MODE*          dummy_VI_LSConnectMode      = NULL;  
dummy_VI_SWITCH_MODE*              dummy_VI_SwitchMode         = NULL;

//misc
dummy_VI_TIMEOUT*                  dummy_VI_Timeout            = NULL;
dummy_VI_VRAIL_MAX*                dummy_VI_RailMax            = NULL;  
dummy_VI_VRAIL_MIN*                dummy_VI_RailMin            = NULL; 

// Measure 
dummy_VI_MEASURE_TYPE*             dummy_VI_MeasureType        = NULL;  
dummy_VI_MEASURE_VRANGE*           dummy_VI_MeasureVRange      = NULL; 
dummy_VI_MEASURE_IRANGE*           dummy_VI_MeasureIRange      = NULL;
dummy_VI_MEASURE_MODE*             dummy_VI_MeasureMode        = NULL; 
dummy_VI_MEASURE_SAMPLES*          dummy_VI_MeasureSamples     = NULL; 
dummy_VI_MEASURE_DELAY*            dummy_VI_MeasureDelay       = NULL;  
dummy_VI_MEASURE_METHOD*           dummy_VI_MeasureMethod      = NULL;
dummy_VI_MEASURE_FILTER_TYPE*      dummy_VI_MeasureFilterType  = NULL;
dummy_VI_MEASURE_FILTER_FREQUENCY* dummy_VI_MeasureFilterFreq  = NULL;
dummy_VI_INVALID_MEASURE_VALUE*    dummy_VI_InvalidMeasureValue= NULL; 
*/

UTL_PROPERTY_MANAGER *propMgr = NULL;

};

namespace dummy_VI{

int dummy_VI_DRIVER::HWTypedummy_VI = 0;

// constructor creates single object 
dummy_VI_DRIVER::dummy_VI_DRIVER() 
	: UTL_DRIVER( dummy_VI_NAME, dummy_VI_GENERIC_NAME, dummy_VI_VERSION, UTL_DRIVER_TYPE_PHYSICAL )
{
	// register all supported hardware types
	HWTypedummy_VI	= RegisterHardwareType( UTL_HWTYPE_EXP48 );
}

void dummy_VI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
  {
	  //		args : Resource Type Name, Number Channels per Board, first Instance Offset, Legacy Type, pin type
	  UTL_RESOURCE_DESCRIPTOR *dummy_VI_RESOURCE(new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_EXP48, MAX_CHANNELS_PER_BOARD_EXP48, 1, 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN));

	  UTL_RESOURCE_BOARD_INFO	boardInfo;
    if (!testerType.compare("DMD")) { // DMD infrastructure
      boardInfo.HardwareType = HWTypedummy_VI;
      boardInfo.BoardName    = "DMD_EXAMPLE48XX";
      boardInfo.PartNumber 	 = "672-0000";
      boardInfo.Revision   	 = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
    }
    else if (!testerType.compare("PHX")) { // PHX infrastructure
      boardInfo.HardwareType = HWTypedummy_VI;
      boardInfo.BoardName    = "PHX_EXAMPLE48XX";
      boardInfo.PartNumber 	 = "718-8013";
      boardInfo.Revision   	 = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
    }
    else // this idriver does not support this tester type
      return;

    dummy_VI_RESOURCE->AddHardwareType( HWTypedummy_VI, boardInfo );

    std::vector< std::string > dummy_viPrefixes;
    dummy_viPrefixes.push_back( "VI" );
    dummy_VI_RESOURCE->SetPrefixes( dummy_viPrefixes );

    std::vector< std::string > dummy_viSuffixes;
    dummy_VI_RESOURCE->SetPrefixes( dummy_viSuffixes );

    RegisterResource(dummy_VI_RESOURCE);
	}
  
  // register all required properties. For those properties which you wish to implement methods for, remove the appropriate UTL_PROPERTY_DESCRIPTION(s). Examples;
  //   - add a write method, remove UTL_PROPERTY_WITHOUT_CACHE and UTL_PROPERTY_WITHOUT_WRITE
  //   - add a read method, remove UTL_PROPERTY_WITHOUT_CACHE and UTL_PROPERTY_WITHOUT_READ
  //   - add a validate method, remove UTL_PROPTERTY_WITHOUT_VALIDATE
  //   - for constant constraints (same constraints for all pins), implement GetConstraints(double &min, double &max)
  //   - for non-constant constraints (i.e. per pin constraints), add UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS and implement
  //        GetConstraints(int hw_type, double &min, double &max) and
  //        GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max)

  // maxRsrcsPerCage is passed in to each property constructor as an argument, so it can be constructed for any supported tester type.
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxRsrcsPerCage = translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_EXP48;

  RegisterProperty( new dummy_VI_INITIALIZE           (VI_PR_INITIALIZE,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONNECT_SETUP        (VI_PR_CONNECT_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_FORCEV_SETUP         (VI_PR_FORCEV_SETUP,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_FORCEI_SETUP         (VI_PR_FORCEI_SETUP,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_INITIALIZE   (VI_PR_MEASURE_INITIALIZE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_SETUP        (VI_PR_MEASURE_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_READ_MEASURE_AVERAGE (VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  
  RegisterProperty( new dummy_VI_ACCURACY          (VI_PR_ACCURACY,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_DEFAULT_BANDWIDTH (VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_VRAIL_MAX         (VI_PR_VRAIL_MAX,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_VRAIL_MIN         (VI_PR_VRAIL_MIN,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_RAILSV_SETUP      (VI_PR_RAILSV_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_WAIT              (VI_PR_WAIT,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_WAIT_FOR_CHARGE   (VI_PR_WAIT_FOR_CHARGE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_ALARM_STATUS      (VI_PR_ALARM_STATUS,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_DUTY_CYCLE_CREDIT (VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_CONFIG_SETUP      (VI_PR_CONFIG_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONFIG_MODE       (VI_PR_CONFIG_MODE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_CONFIG_V          (VI_PR_CONFIG_V,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_CONFIG_I          (VI_PR_CONFIG_I,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_SWITCH_MODE       (VI_PR_SWITCH_MODE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_GATE_STATE        (VI_PR_GATE_STATE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_VCLAMP_MIN        (VI_PR_VCLAMP_MIN,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_VCLAMP_MAX        (VI_PR_VCLAMP_MAX,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_ICLAMP_MIN        (VI_PR_ICLAMP_MIN,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_ICLAMP_MAX        (VI_PR_ICLAMP_MAX,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_CONNECT_PATH      (VI_PR_CONNECT_PATH,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_HS_CONNECT_MODE   (VI_PR_HS_CONNECT_MODE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_LS_CONNECT_MODE   (VI_PR_LS_CONNECT_MODE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_VFORCE            (VI_PR_VFORCE,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_FORCE_TYPE        (VI_PR_FORCE_TYPE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_VFORCE_RANGE      (VI_PR_VFORCE_RANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_IFORCE_RANGE      (VI_PR_IFORCE_RANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_IFORCE            (VI_PR_IFORCE,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_TYPE      (VI_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_MODE      (VI_PR_MEASURE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_FILTER_TYPE (VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_SAMPLES   (VI_PR_MEASURE_SAMPLES,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_DELAY     (VI_PR_MEASURE_DELAY,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_TIMEOUT           (VI_PR_TIMEOUT,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_METHOD    (VI_PR_MEASURE_METHOD,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_INVALID_MEASURE_VALUE (VI_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_VRANGE    (VI_PR_MEASURE_VRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_IRANGE    (VI_PR_MEASURE_IRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_CLEAR     (VI_PR_MEASURE_CLEAR,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_READ_MEASURE_COUNT (VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_MEASURE_FILTER_FREQUENCY (VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));

  RegisterProperty( new dummy_VI_TRIGGER_CONNECT      (VI_PR_TRIGGER_CONNECT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONNECT_RIPPLE_SETUP (VI_PR_CONNECT_RIPPLE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_BANDWIDTHV_SETUP     (VI_PR_BANDWIDTHV_SETUP,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_RIPPLE_CONNECT_PATH  (VI_PR_RIPPLE_CONNECT_PATH,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_RIPPLE_MODE          (VI_PR_RIPPLE_MODE,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_RIPPLE_GAIN          (VI_PR_RIPPLE_GAIN,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_COMPENSATIONV_TYPE   (VI_PR_COMPENSATIONV_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), maxRsrcsPerCage));
  RegisterProperty( new dummy_VI_COMPENSATIONV_CLOAD  (VI_PR_COMPENSATIONV_CLOAD,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxRsrcsPerCage));

#if USE_CUSTOM_DISPATCHER
  // In order to create a custom dispatcher you have to register it with the property ID corresponding
  // to the physical driver. I.e. for VI it should be VI_PR_DCV_DISPATCH.
  //
  // The valid choices are:
  //
  // VI_PR_DCV_DISPATCH,
  // TMU_PR_DCV_DISPATCH,
  // UTL_SERDES_PR_DCV_DISPATCH,
  // UTL_RF_PR_DCV_DISPATCH,
  // UTL_DSP_PR_DCV_DISPATCH,
  // DIGITAL_PR_DCV_DISPATCH,
  // CBIT_PR_DCV_DISPATCH
  RegisterProperty( new dummy_VI_DCV_CUSTOM_DISPATCH        ( VI_PR_DCV_DISPATCH,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
#endif

  //RegisterProperty( new dummy_VI_ (, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));

  //
  //	register the GDT panel for the hardware type
  // 		
  //	RegisterGDTPanel( HWTypedummy_VI, GENERIC_GDT_PANEL_MAIN, "GDT_OVI_Link1", "dummy_VI.xml", "dummy_VI" );
}


void dummy_VI_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // Add your code here ...

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // Add your code here ...
    // initialize property cache to match the hardware
    //GetProperty(VI_PR_ACCURACY/*a VI property enum*/)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

void dummy_VI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
	// BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME );
}

}

//
//		keep instance name below lower case
//      replace "vi_example" with the name of your driver (which should match
//      the idrivers directory name)

// This is declared as extern "C" , because the driver manager searches for
// this function by symbol name.
extern "C" UTL_DRIVER* get_vi_example_driver_instance()
{
	if ( dummy_VIDriver == NULL )
	{
		dummy_VIDriver = new dummy_VI_DRIVER();
    propMgr = dummy_VIDriver->GetPropertyManager();
	}

	return dummy_VIDriver;
}
