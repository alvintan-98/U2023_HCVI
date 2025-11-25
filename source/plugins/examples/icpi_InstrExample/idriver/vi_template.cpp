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

#include "dev/UnisonDriver.h"
#include "vi_template.h"
#include "dev/UTLDriverSupport.h"
#include "testerbus/manager/TesterBusIf.h"   // for TesterBusIf
#include "testerbus/resource/SlotRsrcIter.h"
#include "../config/SampleViGlobals.h"
#include "../config/SampleCalData.h"

using namespace LTXC;
using namespace dummy_VI;
//
//	this should be from the generic include file
//
enum GENERIC_GDT_PANEL
{
	GENERIC_GDT_PANEL_MAIN,
	GENERIC_GDT_PANEL_SECONDARY
};

namespace {

const char *dummy_VI_NAME         = "vi_example";
const char *dummy_VI_GENERIC_NAME = "vi";   // other possibilities are digital, tmu, dsp, etc.
const char *dummy_VI_VERSION      = "version_unknown"; // change this to your own version number for your drivers

std::map<int, const DeveloperXyz::SampleBoardCalData*> SlotCalTable;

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

dummy_VI_DRIVER	*dummy_VIDriver = NULL;
UTL_PROPERTY_MANAGER *propMgr(NULL);


    enum registerConstants {
        HW_VFORCE = 0x210, HW_VFORCE_MASK=0x7fff,
        HW_VRANGE = 0x214, HW_VRANGE_MASK=0xf,
        HW_ICMAX  = 0x218, HW_ICLAMP_MASK=0xf,
        HW_ICMIN  = 0x21C, 
        HW_IFORCE = 0x220, HW_IFORCE_MASK=0x7fff,
        HW_IRANGE = 0x224, HW_IRANGE_MASK=0xf,
        HW_VCMAX  = 0x228, HW_VCLAMP_MASK=0xf,
        HW_VCMIN  = 0x22C, 
        hwregEnd
    };

    //Simple conversion Float to HW,  HW to Float.
    const double DacLsb(0.0000124);  // 12.4uv Per lsb
    int dconvertIClamp(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    int dconvertVRange(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    int dconvertVForce(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    int dconvertVClamp(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    int dconvertIRange(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    int dconvertIForce(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }
    double iconvertIClamp(int hwValue) {
        return hwValue * DacLsb;
    }
    double iconvertVRange(int hwValue) {
        return hwValue * DacLsb;
    }
    double iconvertVForce(int hwValue) {
        return hwValue * DacLsb;
    }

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

class example_VI_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML {
    enum CRITERIA_ID {
        CRITERIA_ID_VFORCE,
        CRITERIA_ID_VRANGE,
        CRITERIA_ID_ICLAMPMAX,
        CRITERIA_ID_ICLAMPMIN
    };
    UTL_SERIALIZE_CRITERIA criteria;
public: 
    example_VI_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION);
    bool Validate (const utl_IPinML&, const UTL_GENERIC_STRUCT&) const;
    void Write (const utl_IPinML&, const UTL_GENERIC_STRUCT&);
};

class example_VI_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  example_VI_FORCEI_SETUP (VI_PR, UTL_PROPERTY_DESCRIPTION) ;
  bool Validate (const utl_IPinML&, const UTL_GENERIC_STRUCT&) const;
  void Write (const utl_IPinML&, const UTL_GENERIC_STRUCT&);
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
class example_VI_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MIN_VCLAMP )
  { }
  
  void GetConstraints (double& min, double& max) const {
	min = MIN_VCLAMP;
	max = MAX_VCLAMP;
  }
};

class example_VI_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_VCLAMP)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_VCLAMP;
	max = MAX_VCLAMP;
  }
};

class example_VI_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MIN_ICLAMP )
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_ICLAMP;
	max = MAX_ICLAMP;
  }
};

class example_VI_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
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

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Force
//
class dummy_VI_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
   dummy_VI_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
        : UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (propertyId, usageFlags, maxRsrcsPerIma, VI_FORCE_V ) 
	{
		AddConstraint( VI_FORCE_V );
		AddConstraint( VI_FORCE_I );
	} 
};

class example_VI_VFORCE : public UTL_PROPERTY_FLOAT_PM1D {
public:
  example_VI_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
  : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcsPerIma, 0.0)
  {
  }

  void GetConstraints (double& min, double& max) const
  {
	min = MIN_VFORCE;
	max = MAX_VFORCE;
  }

  void Read(const utl_IPinML& pins, FloatM1D& value) // Define to read real HW value.
  {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext for our thread
      Core::Register &reg(hwc.getRegister());
      utl_IPinMLIter piter;
      utl_IRWFloatM1DIter viter (value, piter);
      for (piter = pins.Begin(); !piter.End(); piter++) { // Read all selected resources (pins).
          reg.setResource(piter->GetTesterBusResourceItem());
          *viter = iconvertVForce(reg.read(HW_VFORCE)&HW_VFORCE_MASK);  
      }
  }
};

class example_VI_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_VRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_VCLAMP)
  { }
  void GetConstraints (double& mini, double& maxi) const {
	mini = MIN_VCLAMP;
	maxi = MAX_VCLAMP;
  }
  void Read(const utl_IPinML& pins, FloatM1D& value)
  {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext for our thread
      Core::Register &reg(hwc.getRegister());
      utl_IPinMLIter piter;
      utl_IRWFloatM1DIter viter (value, piter);
      for (piter = pins.Begin(); !piter.End(); piter++) { // Read all selected resources (pins).
          reg.setResource(piter->GetTesterBusResourceItem());
          *viter = iconvertVRange(reg.read(HW_VRANGE)&HW_VRANGE_MASK);  
      }
  }
};

class example_VI_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    example_VI_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	  : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma,  0.0)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_IFORCE;
	max = MAX_IFORCE;
  }
};

class example_VI_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  example_VI_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcsPerIma) 
	: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxRsrcsPerIma, MAX_IFORCE)
  { }
  void GetConstraints (double& min, double& max) const {
	min = MIN_IRANGE;
	max = MAX_IRANGE;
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

} //XXXXXX}
namespace {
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

// force
dummy_VI_FORCE_TYPE*               dummy_VI_ForceType          = NULL;

example_VI_VFORCE      *cache_VForce  = NULL;
example_VI_VRANGE      *cache_VRange  = NULL;
example_VI_ICLAMP_MAX  *cache_ICMax   = NULL;
example_VI_ICLAMP_MIN  *cache_ICMin   = NULL;
                                      
example_VI_IFORCE      *cache_IForce  = NULL;
example_VI_IRANGE      *cache_IRange  = NULL;
example_VI_VCLAMP_MAX  *cache_VCMax   = NULL;
example_VI_VCLAMP_MIN  *cache_VCMin   = NULL;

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

}

example_VI_FORCEV_SETUP::example_VI_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
    criteria.AddDouble(CRITERIA_ID_VFORCE,    UTL_CRITERION_SCALAR, cache_VForce);
    criteria.AddDouble(CRITERIA_ID_VRANGE,    UTL_CRITERION_SCALAR, cache_VRange);
    criteria.AddDouble(CRITERIA_ID_ICLAMPMAX, UTL_CRITERION_SCALAR, cache_ICMax);
    criteria.AddDouble(CRITERIA_ID_ICLAMPMIN, UTL_CRITERION_SCALAR, cache_ICMin);
}

bool example_VI_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
    switch (val.Task) { // atomic validation, drop thru.
    case UTL_VI_SET_ICLAMPS_TASK: // Clamps only.
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK: 
        if (!propMgr->ValidateProperty(VI_PR_ICLAMP_MAX, pins, val.Iclampmax)) return false;
        if (!propMgr->ValidateProperty(VI_PR_ICLAMP_MIN, pins, val.Iclampmin)) return false;
        if (val.Task == UTL_VI_SET_ICLAMPS_TASK) break; // Clamps only.

    case UTL_VI_FORCEV_WITH_RANGE_TASK:
        if (!propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, val.Vrange)) return false;
    case UTL_VI_FORCEV_TASK:
        return propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce);
            
    default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API FORCEV_SETUP", UTL_VOID, NO_SITES,
                        "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    }
}

void example_VI_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // Serializer version of setup:  Serialize iterates thru all pins 
    //   and groups matching values by resource group

    UTL_SERIALIZER serializer(pins, criteria);
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
    switch ( st.Task ) {// Assign values to serializer.
    case UTL_VI_SET_ICLAMPS_TASK: // Clamps only.
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK: // Clamps & range & force
        serializer.SetDouble(CRITERIA_ID_ICLAMPMAX, st.Iclampmax);
        serializer.SetDouble(CRITERIA_ID_ICLAMPMIN, st.Iclampmin);
        if (st.Task == UTL_VI_SET_ICLAMPS_TASK) break; // Clamps only.

    case UTL_VI_FORCEV_WITH_RANGE_TASK: // Range & force.
        serializer.SetDouble(CRITERIA_ID_VRANGE, st.Vrange);
    case UTL_VI_FORCEV_TASK: // force only
        serializer.SetDouble(CRITERIA_ID_VFORCE, st.Vforce);
        break;
    }

    // Serializer will iterate to all groups of pins with same values.
    UTL_SERIALIZER_PHX_ITER itr(serializer);
    for (itr.Begin(); !itr.End(); ++itr) {
        // serializer preloads the selected resource into the register.
        Core::Register &reg(itr.GetRegister());
        switch ( st.Task ) {
        case UTL_VI_SET_ICLAMPS_TASK: // Clamps only.
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK: // Clamps & range & force
            reg.write(HW_ICMAX, dconvertIClamp(itr.GetNewDoubleValue(CRITERIA_ID_ICLAMPMAX)));
            reg.write(HW_ICMIN, dconvertIClamp(itr.GetNewDoubleValue(CRITERIA_ID_ICLAMPMIN)));
            if (st.Task == UTL_VI_SET_ICLAMPS_TASK) break; // Clamps only.
        case UTL_VI_FORCEV_WITH_RANGE_TASK: // Range & force.
            reg.write(HW_VRANGE, dconvertVRange(itr.GetNewDoubleValue(CRITERIA_ID_VRANGE)));
        case UTL_VI_FORCEV_TASK: // force only
            reg.write(HW_VFORCE, dconvertVForce(itr.GetNewDoubleValue(CRITERIA_ID_VFORCE)));
        }
    }
}

//--------------------------------------------------------------------------------------------------
example_VI_FORCEI_SETUP::example_VI_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
}

bool example_VI_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));
    switch (val.Task) { // atomic validation, drop thru.
    case UTL_VI_SET_VCLAMPS_TASK: // Clamps only.
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK: 
        if (!propMgr->ValidateProperty(VI_PR_VCLAMP_MAX, pins, val.Vclampmax)) return false;
        if (!propMgr->ValidateProperty(VI_PR_VCLAMP_MIN, pins, val.Vclampmin)) return false;
        if (val.Task == UTL_VI_SET_VCLAMPS_TASK) return true; // Clamps only.

    case UTL_VI_FORCEI_WITH_RANGE_TASK:
        if (!propMgr->ValidateProperty(VI_PR_IFORCE_RANGE, pins, val.Irange)) return false;
    case UTL_VI_FORCEI_TASK:
        return propMgr->ValidateProperty(VI_PR_IFORCE, pins, val.Iforce);
            
    default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API FORCEV_SETUP", UTL_VOID, NO_SITES,
                        "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    }
}

void example_VI_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext for our thread
    Core::Register &reg(hwc.getRegister());
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter frc_iter  (st.Iforce,    piter);
    utl_IRFloatM1DIter rng_iter  (st.Irange,    piter);
    utl_IRFloatM1DIter cMax_iter (st.Vclampmax, piter);
    utl_IRFloatM1DIter cMin_iter (st.Vclampmin, piter);

    for (piter = pins.Begin(); !piter.End(); piter++) { // Read all selected resources (pins).
        reg.setResource(piter->GetTesterBusResourceItem());
        switch ( st.Task ) {
        case UTL_VI_SET_VCLAMPS_TASK: // Clamps only.
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK: // Clamps & range & force
            reg.write(HW_VCMAX, dconvertVClamp(*cMax_iter));
            reg.write(HW_VCMIN, dconvertVClamp(*cMin_iter));
            if (st.Task == UTL_VI_SET_VCLAMPS_TASK) break; // Clamps only.

        case UTL_VI_FORCEI_WITH_RANGE_TASK: // Range & force.
            reg.write(HW_IRANGE, dconvertIRange(*rng_iter));
        case UTL_VI_FORCEI_TASK: // force only
            reg.write(HW_IFORCE, dconvertIForce(*frc_iter));
        }
    }
}

//--------------------------------------------------------------------------------------------------
namespace dummy_VI{

int dummy_VI_DRIVER::HWTypedummy_VI = 0;

// constructor creates single object 
dummy_VI_DRIVER::dummy_VI_DRIVER() 
	: UTL_DRIVER( dummy_VI_NAME, dummy_VI_GENERIC_NAME, dummy_VI_VERSION, UTL_DRIVER_TYPE_PHYSICAL )
{
	// register all supported hardware types
	HWTypedummy_VI	= RegisterHardwareType(DeveloperXyz::SampleVI_HWTYPE_Name);
}

void dummy_VI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
    // Determine tester type.
    // This must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return; // no tester type found (when no user_config)
    
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode ) {
        //		args : Resource Type Name, Number Channels per Board, first Instance Offset, Legacy Type, pin type
        UTL_RESOURCE_DESCRIPTOR *utlRsrc(new UTL_RESOURCE_DESCRIPTOR(DeveloperXyz::SampleVI_HWTYPE_Name, 
                                                                     DeveloperXyz::SampleVI_NumChannelsPerInstrument,
                                                                     1, 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN));

        UTL_RESOURCE_BOARD_INFO	boardInfo;
        boardInfo.HardwareType = HWTypedummy_VI;
        boardInfo.BoardName    = DeveloperXyz::SampleVI_Board_Name, 
        boardInfo.PartNumber 	 = "123-4569";
        boardInfo.Revision   	 = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;

        utlRsrc->AddHardwareType( HWTypedummy_VI, boardInfo );
        utlRsrc->SetPrefix("VI");
        RegisterResource(utlRsrc);
	}
  
  // register all required properties. For those properties which you wish to implement methods for, 
  //   remove the appropriate UTL_PROPERTY_DESCRIPTION(s). Examples;
  //   - add a write method, remove UTL_PROPERTY_WITHOUT_CACHE and UTL_PROPERTY_WITHOUT_WRITE
  //   - add a read method, remove UTL_PROPERTY_WITHOUT_CACHE and UTL_PROPERTY_WITHOUT_READ
  //   - add a validate method, remove UTL_PROPTERTY_WITHOUT_VALIDATE
  //   - for constant constraints (same constraints for all pins), implement GetConstraints(double &min, double &max)
  //   - for non-constant constraints (i.e. per pin constraints), add UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS and implement
  //        GetConstraints(int hw_type, double &min, double &max) and
  //        GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max)

  Core::Resource allOurRsrcs(DeveloperXyz::SampleVI_HWTYPE_Name);
  int totalNumRsrcs = allOurRsrcs.getNumResourceItems(); // Determine # of items we have for cache max sizing.
  for(Core::SlotRsrcIter sitr(allOurRsrcs); !sitr.atEnd(); ++sitr) // Fill our SlotCalTable structure for the driver usage.
      SlotCalTable[sitr.getSlotId()] = &DeveloperXyz::SampleBoardCalData::reference(sitr.getInstrInfo());

  RegisterProperty( new example_VI_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_THREAD_SAFE)));
  RegisterProperty( new example_VI_FORCEI_SETUP(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_THREAD_SAFE)));

  RegisterProperty( new dummy_VI_INITIALIZE           (VI_PR_INITIALIZE,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONNECT_SETUP        (VI_PR_CONNECT_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_INITIALIZE   (VI_PR_MEASURE_INITIALIZE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_SETUP        (VI_PR_MEASURE_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_READ_MEASURE_AVERAGE (VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  
  RegisterProperty( new dummy_VI_ACCURACY          (VI_PR_ACCURACY,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_DEFAULT_BANDWIDTH (VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_VRAIL_MAX         (VI_PR_VRAIL_MAX,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_VRAIL_MIN         (VI_PR_VRAIL_MIN,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_RAILSV_SETUP      (VI_PR_RAILSV_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_WAIT              (VI_PR_WAIT,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_WAIT_FOR_CHARGE   (VI_PR_WAIT_FOR_CHARGE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  //RegisterProperty( new dummy_VI_ALARM_STATUS    (VI_PR_ALARM_STATUS,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_DUTY_CYCLE_CREDIT (VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_CONFIG_SETUP      (VI_PR_CONFIG_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONFIG_MODE       (VI_PR_CONFIG_MODE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_CONFIG_V          (VI_PR_CONFIG_V,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_CONFIG_I          (VI_PR_CONFIG_I,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_SWITCH_MODE       (VI_PR_SWITCH_MODE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_GATE_STATE        (VI_PR_GATE_STATE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_CONNECT_PATH      (VI_PR_CONNECT_PATH,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_HS_CONNECT_MODE   (VI_PR_HS_CONNECT_MODE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_LS_CONNECT_MODE   (VI_PR_LS_CONNECT_MODE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_FORCE_TYPE        (VI_PR_FORCE_TYPE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));

  RegisterProperty( cache_VForce = new example_VI_VFORCE (VI_PR_VFORCE,        UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_VRange = new example_VI_VRANGE (VI_PR_VFORCE_RANGE,  UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_ICMin  = new example_VI_ICLAMP_MIN(VI_PR_ICLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_ICMax  = new example_VI_ICLAMP_MAX(VI_PR_ICLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_IForce = new example_VI_IFORCE (VI_PR_IFORCE,        UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_IRange = new example_VI_IRANGE (VI_PR_IFORCE_RANGE,  UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_VCMin  = new example_VI_VCLAMP_MIN(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));
  RegisterProperty( cache_VCMax  = new example_VI_VCLAMP_MAX(VI_PR_VCLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, totalNumRsrcs));

  RegisterProperty( new dummy_VI_MEASURE_TYPE      (VI_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_MODE      (VI_PR_MEASURE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_FILTER_TYPE (VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_SAMPLES   (VI_PR_MEASURE_SAMPLES,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_DELAY     (VI_PR_MEASURE_DELAY,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_TIMEOUT           (VI_PR_TIMEOUT,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_MEASURE_METHOD    (VI_PR_MEASURE_METHOD,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_INVALID_MEASURE_VALUE (VI_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_VRANGE    (VI_PR_MEASURE_VRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_IRANGE    (VI_PR_MEASURE_IRANGE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_CLEAR     (VI_PR_MEASURE_CLEAR,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_READ_MEASURE_COUNT (VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_MEASURE_FILTER_FREQUENCY (VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));

  RegisterProperty( new dummy_VI_TRIGGER_CONNECT      (VI_PR_TRIGGER_CONNECT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_CONNECT_RIPPLE_SETUP (VI_PR_CONNECT_RIPPLE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_BANDWIDTHV_SETUP     (VI_PR_BANDWIDTHV_SETUP,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty( new dummy_VI_RIPPLE_CONNECT_PATH  (VI_PR_RIPPLE_CONNECT_PATH,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_RIPPLE_MODE          (VI_PR_RIPPLE_MODE,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_RIPPLE_GAIN          (VI_PR_RIPPLE_GAIN,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_COMPENSATIONV_TYPE   (VI_PR_COMPENSATIONV_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_READ), totalNumRsrcs));
  RegisterProperty( new dummy_VI_COMPENSATIONV_CLOAD  (VI_PR_COMPENSATIONV_CLOAD,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), totalNumRsrcs));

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
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, DeveloperXyz::SampleVI_Board_Name);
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
	if ( dummy_VIDriver == NULL ) {
		dummy_VIDriver = new dummy_VI_DRIVER();
        propMgr = dummy_VIDriver->GetPropertyManager();
	}

	return dummy_VIDriver;
}
