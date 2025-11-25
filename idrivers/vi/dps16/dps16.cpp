///////////////////////////////////////////////////////
// VI driver for DPS16 on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dps16.h"
#include "DPS16Type.h"
#include <string>
#include <map>
#include "dev/UTLLevelsDriverSupport.h"
#include <cmath>
#include "target_name.h"

#include "testerbus/manager/TesterBusIf.h"

#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include "include/Profiler/Region_Timer.hxx"
#include "primitives.h"

//#define HW_DEBUG

//#define TIME_DEBUG
using namespace LTXC;

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  csc::teInstrumentType const DMD_TYPE = csc::keInstrumentType_DPS16;
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

  int const MAX_NUM_PINS(1024);
  int const MAX_NUM_SITES(64);
  double const MAX_CURRENT(DPS16_IRANGE_2A);
  double const DPS16_FORCEV_LSB((DPS16_VFORCE_MAX + 0.1) / 8191.0);
  double const MIN_FLOAT(-std::numeric_limits<float>::max());
  int const MAX_GANGED_CHANNELS(8);
  unsigned int const MIN_MEASURE_SAMPLES(1);  // min average sample count

  typedef enum {
    MEAS_TYPE_BIT        = 0x0001,
    MEAS_MODE_BIT        = 0x0002,
    MEAS_RANGE_BIT       = 0x0004,
    MEAS_SAMPLES_BIT     = 0x0008,
    MEAS_DELAY_BIT       = 0x0010,                    // Note: delay between sample
    ALL_MEAS_BITS    = MEAS_TYPE_BIT |
                       MEAS_MODE_BIT |
                       MEAS_RANGE_BIT |
                       MEAS_SAMPLES_BIT |
                       MEAS_DELAY_BIT
  } MEAS_FIELD_MODIFIED;

  typedef enum {
    DBG_CONFIG         = 0x0001,
    DBG_CONNECT        = 0x0002,
    DBG_CLAMP          = 0x0004,
    DBG_FORCE          = 0x0008,
    DBG_MEASURE        = 0x0010,
    DBG_WAVEFORM       = 0x0020,
    DBG_COMPENSATION   = 0x0040,
    DBG_MISC           = 0x0080,
    DBG_ALL            = DBG_CONFIG       |
                         DBG_CONNECT      |
                         DBG_CLAMP        |
                         DBG_FORCE        |
                         DBG_MEASURE      |
                         DBG_WAVEFORM     |
                         DBG_COMPENSATION |
                         DBG_MISC
  } DBG_FIELDS;

  double getVSettlingTime(double vDiff)
  {
	  double time = 776.0e-6;

	  if (abs(vDiff) > 0.6)
	  {
		  double slope = vDiff > 0 ? 47.407e-6
				                   : 550.0e-6;

		  time = slope * abs(vDiff) + 747.6e-6;
	  }
	  return time;
  }

  typedef std::vector<double> MeasuredSamples; // per-pin measured samples
  // map <pin index, MeasuredSamples>
  typedef std::map<int, MeasuredSamples> MeassuredSampleMap;
  MeassuredSampleMap measuredSampleMap;
}

int VI_DPS16_DRIVER::hwType = 0;
CSCInstrumentType * VI_DPS16_DRIVER::m_instrument = 0;

#define DEBUG_FLAG false

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class DPS16_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

	DPS16_GDT_Instrument( int hw_type )  : UTL_VI_GDT_Instrument( hw_type )
	{
		//	printf( "\n *****     Created DPS16_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~DPS16_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


void DPS16_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "dps16.xml" ;

	//	printf( "\n *****     Initialize Specific FX1_PPMU_GDT_Instrument\n" );

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( "dps16", VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_DPS16_Link", xmlFile, "DPS16", GetHardwareType() ) );

	//
 	//	register the all possible enum values for this physical GDT instrument
	//

	//	connect paths enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT );			//	DUT
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	DISCONNECTED

	//	connect HS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_REMOTE",	VI_MODE_REMOTE );			//	REMOTE only

	//	connect LS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_REMOTE",	VI_MODE_REMOTE );			//	REMOTE only

	//
	//	measure types	-	just these three for FX1_PPMU
	//
	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 0, measureTypes[ VI_MEASURE_I ], 			VI_MEASURE_I );
	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 1, measureTypes[ VI_MEASURE_V ], 			VI_MEASURE_V );

	//	measure method enums
	//
	StringS1D 	measureMethod( 2 ) ;
	measureMethod[ 0 ] = "MEASURE_PARALLEL";
	measureMethod[ 1 ] = "MEASURE_SERIAL";
	LoadEnums( VI_GDT_PR_MEASURE_METHOD, measureMethod );

	//	filter type enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_LOW_PASS", VI_FILTER_LOW_PASS );		//	LOW_PASS only

	//	switch mode enums
	//
	LoadEnum( VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_HOT", VI_SWITCH_HOT );				//	HOT only

	//	gate state enums
	//
	LoadEnum( VI_GDT_PR_GATE_STATE,		0,	"VI_GATE_ON",			VI_GATE_ON );					//	0 ON
	LoadEnum( VI_GDT_PR_GATE_STATE,		1,	"VI_GATE_OFF_LOZ",		VI_GATE_OFF_LOZ );				//	1 OFF_LOZ
}

// VI_DPS16_DRIVER class
// driver name is the unique driver directory name
VI_DPS16_DRIVER::VI_DPS16_DRIVER() :
  UTL_DRIVER("dps16", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType= RegisterHardwareType(UTL_DMD_HWTYPE_DPS16);
}

// Properties

//-------------------Config
class DPS16_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>{
public:
  DPS16_PR_CONFIG_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>(propertyId, usageFlags, maxResourcesPerBucket, VI_CONFIG_CONTINUOUS) {
    		AddConstraint(VI_CONFIG_CONTINUOUS);
    		AddConstraint(VI_CONFIG_PULSED);
	}
};

class DPS16_PR_CONFIG_V : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_CONFIG_V(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_VFORCE_MAX)
  {}
  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = DPS16_VFORCE_MAX;
  }
};

class DPS16_PR_CONFIG_I : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_CONFIG_I(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_IRANGE_2A)
  {}
  void GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const;
  void GetConstraints(int hw_type, double &min, double &max) const {
    min = 0.0;
    max = MAX_CURRENT;
  }
};


// -------------- Connect
class DPS16_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
  DPS16_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>(propertyId, usageFlags, maxResourcesPerBucket, UTL::VI_DISCONNECTED) {
		AddConstraint(VI_TO_DUT);
    //AddConstraint(VI_TO_ABUS);
		AddConstraint(UTL::VI_DISCONNECTED);
	}
};

class DPS16_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
  DPS16_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>(propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_REMOTE) {
    //AddConstraint(VI_MODE_LOCAL);
    AddConstraint(VI_MODE_REMOTE);
    //AddConstraint(VI_MODE_REMOTE_HIZ);
    //AddConstraint(VI_MODE_VM);
  }
};

class DPS16_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
  DPS16_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>(propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_REMOTE) {
		// only local sense can be passed, DPS16 driver selects local/remote sense by itself
		//AddConstraint(VI_MODE_LOCAL);
		AddConstraint(VI_MODE_REMOTE);
    //AddConstraint(VI_MODE_REMOTE_HIZ);
    //AddConstraint(VI_MODE_VM);
	}
};

class DPS16_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
  DPS16_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>(propertyId, usageFlags, maxResourcesPerBucket, VI_SWITCH_HOT) {
		AddConstraint(VI_SWITCH_AUTO);
		AddConstraint(VI_SWITCH_HOT);
	}
    // no-op
  void Write(utl_IPinML const &pins, VISwitchModeM1D const &value) {}
};


// -------------- Force
class DPS16_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
// If the property constraints are not a function of the setup (e.g.
// range) the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in
// the property description and the new type of GetConstraints
// method should be implemented. In this scenario the base class
// Validate functions for HW types and pins will pick up the
// constraints and don't need to be implemented in this class.
//UTL_PROPERTY_CONSTANT_CONSTRAINTS  is default now you specify when there are not constant constraints
{
public:
  DPS16_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_VFORCE_MIN) // DPS16_VFORCE_MIN = 0.0
  {}
  void GetConstraints(double &min, double &max) const {
    min = DPS16_VFORCE_MIN; // 0.0V
    max = DPS16_VFORCE_MAX; // 6.0V
  }
};


// DPS16 has only one VForce range DPS16_VFORCE_RANGE = 6.0
class DPS16_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_VFORCE_RANGE)
  {}
  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = DPS16_VFORCE_RANGE;
  }
};

// DPS16 hasn't IclampMin
class DPS16_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0)
  {}
  void GetConstraints(double &min, double &max) const {
    min = MIN_FLOAT;
    max = 0.0;
  }
};

class DPS16_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_ICLAMP_MIN)
  {}
  void GetConstraints(int hw_type, double &min, double &max) const {
    double mmin = 0.0;
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
      mmin = DPS16_ICLAMP_MIN;
    min = mmin;
    max = DPS16_ICLAMP_MAX;
  }
  void GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const;
};


// DPS16 has no VCLAMPs, but this property was added so that we can test the
// pin type parameters, which should act as NO-OP.
class DPS16_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_VFORCE_RANGE)
  {}
  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = DPS16_VFORCE_RANGE;
  }
};


// DPS16 has no VCLAMPs, but these property was added so that we can test the
// pin type parameters, which should act as NO-OP.
class DPS16_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)
  {}
  void GetConstraints(double &min, double &max) const {
    min = max = 0.0;
  }
};


class DPS16_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
{
public:
  DPS16_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, VI_FORCE_V) {
    AddConstraint(VI_FORCE_V);
  }
};

//-------------Measure
class DPS16_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_INVALID_MEASURE_VALUE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, UTL_FAIL_VALUE)
  {}
};

class DPS16_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_MEAS_8V_RANGE)
  {}
  void GetConstraints(double &min, double &max) const {
    min = 0;
    max = DPS16_MEAS_8V_RANGE;
  }
};

class DPS16_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_IRANGE_2MA)
  {} // initial value from CSCDPS16CardImp::initCommon() function
  void GetConstraints(int hw_type, double &min, double &max) const {
    min = 0.0;
    max = DPS16_IRANGE_2A;
  }
  void GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const;
};

class DPS16_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  DPS16_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_SAMPLES_MIN)
  {} // initial value from CSCDPS16CardImp::initCommon() function
  void GetConstraints(unsigned int &min, unsigned int &max) const {
    min = DPS16_SAMPLES_MIN;
    max = DPS16_SAMPLES_MAX;
  }
};

class DPS16_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DPS16_SAMPLE_INTERVAL_MIN)
  {} // initial value from CSCDPS16CardImp::initCommon() function
  void GetConstraints(double &min, double &max) const {
    min = DPS16_SAMPLE_INTERVAL_MIN;
    max = DPS16_SAMPLE_INTERVAL_MAX;
  }
};

class DPS16_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
{
public:
  DPS16_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, UTL::VI_FILTER_LOW_PASS) {
		AddConstraint(VI_FILTER_BYPASS);
		AddConstraint(VI_FILTER_LOW_PASS);
	}
};

class DPS16_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_MEASURE_FILTER_FREQUENCY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 1990.0)
  {} // initial value (80uS) from CSCDPS16CardImp::initCommon() function
  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = DBL_MAX;
  }
};

class DPS16_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
{
public:
  DPS16_PR_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>(propertyId , usageFlags , UTL::MEASURE_PARALLEL) {
    AddConstraint(MEASURE_PARALLEL);
    AddConstraint(MEASURE_SERIAL);
  }
};

class DPS16_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
{
public:
  DPS16_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, UTL::VI_MEASURE_I) {
		AddConstraint(VI_MEASURE_I);
		AddConstraint(VI_MEASURE_V);
	}
};

class DPS16_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
  DPS16_PR_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
       : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId , usageFlags, maxResourcesPerBucket, UTL::VI_MEASURE_AVERAGE) {
		AddConstraint(VI_MEASURE_AVERAGE);
		AddConstraint(VI_MEASURE_SAMPLES);
	}
};



//-----------------------------------------------------------------------------------------------------
//---------------------------                   Read                    -------------------------------
//-----------------------------------------------------------------------------------------------------

class DPS16_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxResourcesPerBucket, 0.0 )
  {}
  void Read(utl_IPinML const &pins, FloatM1D &invalue);
};

class DPS16_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
{
public:
  DPS16_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags)
  {}

  void Read(utl_IPinML const &pins, FloatM2D &results);
};

class DPS16_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  DPS16_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)
  {}

  void Read(utl_IPinML const &pins, UnsignedM1D &results);
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Default Bandwidth                 --------------------
//-----------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_INT_PINML DPS16_PR_DEFAULT_BANDWIDTH;

//------------------Bandwidth
class DPS16_PR_COMPENSATIONV_TYPE : public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
  DPS16_PR_COMPENSATIONV_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, VI_COMP_MIN_OVERSHOOT) {
    AddConstraint(VI_COMP_MIN_RISE_TIME);
    AddConstraint(VI_COMP_MIN_SETTLING_TIME);
    AddConstraint(VI_COMP_MIN_OVERSHOOT);
  }
};

class DPS16_PR_COMPENSATIONV_CLOAD : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  DPS16_PR_COMPENSATIONV_CLOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0)
  {}

  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = 10e-6;
  }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                   Timeout                    ----------------------------
//-----------------------------------------------------------------------------------------------------
class DPS16_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
  DPS16_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, 1.0)
  {}
  void GetConstraints(double &min, double &max) const {
    min = 0.0;
    max = 120.0;
  }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Wait                   ---------------------------
//-----------------------------------------------------------------------------------------------------
#if 0
typedef UTL_PROPERTY_BOOL_PM1D DPS16_PR_WAIT;
typedef UTL_PROPERTY_BOOL_PM1D DPS16_PR_WAIT_FOR_CHARGE;
#endif

class DPS16_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
    DPS16_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, bool val)
		: UTL_PROPERTY_BOOL_PM1D((int)propertyId, usageFlags, maxChannels, val ) {}

    virtual void Read (const utl_IPinML& pins, BoolM1D& value);
};

//misc
static DPS16_PR_TIMEOUT* 					DPS16PRTimeout  			= NULL;

void DPS16_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value) 
{
	double const timeout(DPS16PRTimeout->GetCache());

	bool retValue = false;

	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		*viter = retValue;
	}
}

class DPS16_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    DPS16_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, bool val)
		: UTL_PROPERTY_BOOL_PM1D((int)propertyId, usageFlags, maxChannels, val ) {}
    virtual void Read (const utl_IPinML& pins, BoolM1D& value);
};


void DPS16_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value) 
{
	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		*viter = false;
	}
}

class DPS16_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML //UTL_PROPERTY_ENUM_PM1D<UTL::VI_ALARMS>
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:
  DPS16_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
	  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
  {}

  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value) {
        UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
        if (instrument == NULL) {
        	st.Alarms = UTL::VI_ALARM_NONE;
            return;
        }
        UTL_DMDSites sites(instrument); // loop through active sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        	csc::Site dmdSite = UTL_DMDSites::getDMDSite(site);
        	for (piter = pins.Begin(site); !piter.End(); ++piter)
        	{
				csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
			    CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));

				try
				{
					bool status = instrument->getOverCurrentLatchStatus(sigrefID, dmdSite);
					if (status)
						*viter = UTL::VI_ALARM_CLAMP_MAX + UTL::VI_ALARM_CLAMP;
					else
						*viter = UTL::VI_ALARM_NONE;
				}
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site, st.Alarms)
        	}//piter
        } //for
	}
};

typedef UTL_PROPERTY_FLOAT_PM1D DPS16_PR_DUTY_CYCLE_CREDIT;
typedef UTL_PROPERTY_FLOAT_PM1D DPS16_PR_VRAIL_MAX;
typedef UTL_PROPERTY_FLOAT_PM1D DPS16_PR_VRAIL_MIN;

class DPS16_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
  DPS16_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>(propertyId, usageFlags, maxResourcesPerBucket, UTL::VI_ACCURACY_HIGH) {
        	AddConstraint(UTL::VI_ACCURACY_HIGH);
        	AddConstraint(UTL::VI_ACCURACY_LOW);
        }
};

//////////////////////////////
// PinType section
//////////////////////////////
class DPS16_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
  public:
  DPS16_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket);
  ~DPS16_PIN_TYPE_INTERPRETER();

  virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

private:
  int maxResources;
  int *UsageMap;
};

static struct {
  int NChans;
  int Mask;
  int ChanOffset;
} DPS16GangInfo[] = {
  { 1, 0x0, 0 },		// 1 channel
  { 2, 0x1, 16 },		// 2 channels
  { 4, 0x3, 24 },		// 3 channels
  { 4, 0x3, 24 },		// 4 channels
  { 8, 0x7, 28 },		// 5 channels
  { 8, 0x7, 28 },		// 6 channels
  { 8, 0x7, 28 },		// 7 channels
  { 8, 0x7, 28 },		// 8 channels
};

// Config
static DPS16_PR_CONFIG_V*     			DPS16PRConfigV			= NULL;
static DPS16_PR_CONFIG_I*     			DPS16PRConfigI			= NULL;
static DPS16_PR_CONFIG_MODE*     		DPS16PRConfigMode		= NULL;

// Connect
static DPS16_PR_CONNECT_PATH*           DPS16PRConnectPath		= NULL;
static DPS16_PR_HS_CONNECT_MODE*     	DPS16PRHSConnectMode  	= NULL;
static DPS16_PR_LS_CONNECT_MODE*      	DPS16PRLSConnectMode  	= NULL;
static DPS16_PR_SWITCH_MODE*			DPS16PRSwitchMode 		= NULL;

// Force
static DPS16_PR_VFORCE*                 DPS16PRVForce     		= NULL;
static DPS16_PR_VFORCE_RANGE*           DPS16PRVRange     		= NULL;
static DPS16_PR_ICLAMP_MIN*             DPS16PRIClampMin  		= NULL;
static DPS16_PR_ICLAMP_MAX*             DPS16PRIClampMax  		= NULL;
static DPS16_PR_INVALID_MEASURE_VALUE* 	DPS16PRMeasureInvalid	= NULL;
static DPS16_PR_FORCE_TYPE*           	DPS16PRForceType     	= NULL;

// Measure
static DPS16_PR_MEASURE_TYPE*           DPS16PRMeasureType		= NULL;
static DPS16_PR_MEASURE_VRANGE*       	DPS16PRMeasureVRange	= NULL;
static DPS16_PR_MEASURE_IRANGE*        	DPS16PRMeasureIRange	= NULL;

static DPS16_PR_MEASURE_MODE*           DPS16PRMeasureMode		= NULL;
static DPS16_PR_MEASURE_SAMPLES*      	DPS16PRMeasureSamples	= NULL;
static DPS16_PR_MEASURE_DELAY*          DPS16PRMeasureDelay		= NULL;

static DPS16_PR_MEASURE_METHOD*  		    DPS16PRMeasureMethod		= NULL;
static DPS16_PR_MEASURE_FILTER_TYPE*  		DPS16PRMeasureFilterType	= NULL;
static DPS16_PR_MEASURE_FILTER_FREQUENCY* 	DPS16PRMeasureFilterFreq	= NULL;

// bandwidth
static DPS16_PR_COMPENSATIONV_TYPE*         DPS16PRCompensationVType	= NULL;
static DPS16_PR_COMPENSATIONV_CLOAD* 		DPS16PRCompensationVCLoad	= NULL;

#if 0
//misc
static DPS16_PR_TIMEOUT* 					DPS16PRTimeout  			= NULL;
//static DPS16_PR_ACCURACY*				DPS16PRAccuracy			= NULL;
#endif

class DPS16_PR_GATE_STATE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
	enum GateCriteria
	{
		CRITERIA_ID_GATE_STATE,		// new value for Gate state
		CRITERIA_ID_GATE_VFORCE,	// existing VForce from cache
		CRITERIA_ID_GATE_ICONFIG,	// existing IConfig from cache
		CRITERIA_ID_GATE_ICLAMPMAX	// existing IClampMax from cache
	};

	UTL_SERIALIZE_CRITERIA GateStateCriteria;
public:

  DPS16_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>(propertyId, usageFlags, maxResourcesPerBucket, VI_GATE_OFF_LOZ) {
  		GateStateCriteria.AddInt   ( CRITERIA_ID_GATE_STATE,     UTL_CRITERION_SCALAR, this );
  		GateStateCriteria.AddDouble( CRITERIA_ID_GATE_VFORCE,    UTL_CRITERION_SCALAR, DPS16PRVForce );
  		GateStateCriteria.AddDouble( CRITERIA_ID_GATE_ICONFIG,   UTL_CRITERION_SCALAR, DPS16PRConfigI );
  		GateStateCriteria.AddDouble( CRITERIA_ID_GATE_ICLAMPMAX, UTL_CRITERION_SCALAR, DPS16PRIClampMax );
  		AddConstraint(VI_GATE_ON);
  		AddConstraint(VI_GATE_OFF_LOZ);
  		//AddConstraint(VI_GATE_OFF_HIZ); Not valid for dps16
  }

  void Write(utl_IPinML const &pins, VIGateStateM1D const &value);
};

static DPS16_PR_GATE_STATE* 			DPS16PRGateState		= NULL;

// map<instant, gangMultiplier>
typedef std::map<int, unsigned int> GangMultiplierMap;
GangMultiplierMap gangMultiplierMap;


/*******************************************************
*****              PinType Section                  ****
*******************************************************/
DPS16_PIN_TYPE_INTERPRETER::DPS16_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket) :
  VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type), UsageMap(0)
{
  maxResources = maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
  UsageMap = new int[maxResources];
  memset(UsageMap, char(-1), sizeof(int) * maxResources);
}

DPS16_PIN_TYPE_INTERPRETER::~DPS16_PIN_TYPE_INTERPRETER()
{
  if (UsageMap != NULL) {
    delete []UsageMap;
    UsageMap = NULL;
  }
}

void DPS16_PIN_TYPE_INTERPRETER::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PIN_TYPE_INTERPRETER::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
  if (pt_struct.DoReset) {
      memset(UsageMap, char(-1), sizeof (int) * maxResources); // reset our usage map, new configuration coming
    return;
  }
  UTLPinType PT = pt_struct.PinTypeObjID;
  if (PT.Valid())
  {
    int num_channels = 1;
    FloatS ICCMax = MAX_CURRENT;
    if (PT.GetBasicType() == PINTYPE_VI_PIN)
    {
      UTLVIPinType PPT = PT.GetVIPinType();
      if (PPT.Valid() && PPT.CheckControlFlag(UTLVIPinType::AllowGanging)) {
        ICCMax = PPT.GetMaxAbsoluteCurrent();
        if (ICCMax != UTL_VOID)	// user defined current
          num_channels = (int)ceil((double)ICCMax / MAX_CURRENT);
        if ((num_channels > 0) && (num_channels <= 8))
          num_channels = DPS16GangInfo[num_channels - 1].NChans;	// calculate the number of hardware channels needed
      }
    }
    if (num_channels > MAX_GANGED_CHANNELS) // error condition, can't supply requested current
    {
      UTL_ReportError(
       	UTL_ERR_INVALID_PARAMETER,
       	"DPS16 ganged current request too large! Max allowed is 2.048A.",
       	NO_SITES,
       	ICCMax,
       	__FILE__,
       	__LINE__);
        PT.SetResolveError();
      return;
    }
    bool HasErrors = false;
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // check for improper usage
    {
      int res = (*pinItr).GetInstance(); // all instances start at 0
      if ((res >= 0) && (res < MAX_NUM_PINS))
      {
        for (int ii = 0; ii < num_channels; ii++) // check for usage conflicts
        {
          if (UsageMap[res + ii] >= 0) // error condition, channel already used
          {
            PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[res + ii]);
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Channel usage error - channel already used by another pin or site",
              this_pin,
              (*pinItr).GetSite(),
              other_pin,
              __FILE__,
              __LINE__);
            PT.SetResolveError();
            HasErrors = true;
          }
        }
        if (num_channels > 0) // check for alignment errors
        {
          int mask = DPS16GangInfo[num_channels - 1].Mask;
          if ((res & mask) != 0) // not the first channel of the group
          {
            PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
       	    UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Channel usage error - Channel not first channel of ganged group",
              this_pin,
              (*pinItr).GetSite(),
              IntS(res + 1),
              __FILE__,
              __LINE__);
              PT.SetResolveError();
              HasErrors = true;
          }
        }
      }
    }
    if (HasErrors)
      return;
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // update usage map
    {
      int const inst((*pinItr).GetInstance());
      int res = inst; // all instances start at 0
      int bd_chan = (*pinItr).GetBoardChannel();
      int new_bd_chan = DPS16GangInfo[num_channels - 1].ChanOffset + ((res % MAX_CHANNELS_PER_BOARD_DPS16) / num_channels);
      if (bd_chan != new_bd_chan) { // Changing channel configuration
        UTL_UpdatePinMap((*pinItr).GetBoardSlot(), bd_chan, new_bd_chan);
        DPS16PRConfigI->SetCache(inst, MAX_CURRENT * num_channels);
        DPS16PRIClampMax->SetCache(inst, DPS16_ICLAMP_MIN * num_channels);
        DPS16PRMeasureIRange->SetCache(inst, DPS16_IRANGE_2MA * num_channels);
        gangMultiplierMap[inst] = num_channels;
      }
      if ((res >= 0) && (res < MAX_NUM_PINS))
      {
        int pgid = (*pinItr).GetPgid();
        for (int ii = 0; ii < num_channels; ii++)
          UsageMap[res + ii] = pgid;
      }
    }
    double max_cs = MAX_CURRENT * num_channels;
    double min_cs = 0;
    PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);
  }
}

//-----------------------------------------------------------------------------------------------------
//-----------------------------                    Config                  ----------------------------
//-----------------------------------------------------------------------------------------------------
void DPS16_PR_CONFIG_I::GetConstraints (utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(min, pinItr);
    utl_IRWFloatM1DIter maxItr(max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
        // need to adjust max/min to support ganged mode
        *maxItr = DPS16PRConfigI->GetCache((*pinItr).GetInstance());
        *minItr = 0;
    }
}

void DPS16_PR_ICLAMP_MAX::GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  double mmin = 0.0;
  if (UTL_DRIVER_MANAGER::IsExtendedValidation())
      mmin = DPS16_ICLAMP_MIN;
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>((DPS16PRConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT))));
    *minItr = mmin;
    *maxItr = DPS16_ICLAMP_MAX * gangMultiplier;
  }
}

void DPS16_PR_MEASURE_IRANGE::GetConstraints(utl_IPinML const &pins, FloatM1D &min, FloatM1D &max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>((DPS16PRConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT))));
    *minItr = 0.0;
    *maxItr = DPS16_IRANGE_2A * gangMultiplier;
  }
}

//This is a unique structure no cache

class DPS16_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:
	DPS16_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

	bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
	bool Validate(int hw_type, UTL_GENERIC_STRUCT const  &value) const;
	void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const  &value);
};

bool DPS16_PR_CONFIG_SETUP::Validate (utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  if(DEBUG_FLAG) printf(" UTL_VI_CONFIG_SETUP Validate \n ");
  const UTL_VI_CONFIG_SETUP_STRUCT &st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
  switch(st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    break;
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
    FloatM1D	maxV(pins.GetNumPins(), st.MaxV);
    FloatM1D	maxI(pins.GetNumPins(), st.MaxI);
    if (!propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV)
        || !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
				return false;
		break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
    FloatM1D	maxV(pins.GetNumPins(), st.MaxV);
    FloatM1D	maxI(pins.GetNumPins(), st.MaxI);
    VIConfigModeM1D	config(pins.GetNumPins(), st.Config);
    if (!propMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, config)
        || !propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV)
        || !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
      return false;
    break;
  }
	}
	return true;
}

bool DPS16_PR_CONFIG_SETUP::Validate (int hw_type, UTL_GENERIC_STRUCT const &value) const
{
	if(DEBUG_FLAG) printf(" UTL_VI_CONFIG_SETUP Validate hwtype \n ");
	const UTL_VI_CONFIG_SETUP_STRUCT &st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
	switch(st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    break;
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
    return (DPS16PRConfigV->Validate(hw_type, st.MaxV) &&
            DPS16PRConfigI->Validate(hw_type, st.MaxI));
    break;
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
    return (DPS16PRConfigV->Validate(hw_type, st.MaxV) &&
            DPS16PRConfigI->Validate(hw_type, st.MaxI) &&
            DPS16PRConfigMode->Validate(hw_type, st.Config));
    break;
	}
  return true;
}


void DPS16_PR_CONFIG_SETUP::Write( utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value )
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_CONFIG_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTL_VI_CONFIG_SETUP_STRUCT &st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
    // no-op: not supported but no fault - change ganging on the fly is not supported.
    break;
  default:
    break;
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Gate                    ---------------------------
//-----------------------------------------------------------------------------------------------------

void DPS16_PR_GATE_STATE::Write (utl_IPinML const &pins, VIGateStateM1D const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_GATE_STATE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  double accumulatedTime = 0;

  UTL_SERIALIZER serializer (pins, GateStateCriteria );
  serializer.SetInt( CRITERIA_ID_GATE_STATE, value );
  UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );

  for( iter.Begin(); !iter.End(); ++iter )
  {
	  VI_GATE_STATE const gateState = (UTL::VI_GATE_STATE) iter.GetNewIntValue( CRITERIA_ID_GATE_STATE );
	  double const vForce = iter.GetOldDoubleValue( CRITERIA_ID_GATE_VFORCE );
	  double const iClampMax = iter.GetOldDoubleValue( CRITERIA_ID_GATE_ICLAMPMAX );
	  double const configI = iter.GetOldDoubleValue( CRITERIA_ID_GATE_ICONFIG );
	  unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>((configI / MAX_CURRENT))));

	  csc::SignalID  sigrefID = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
	    try {

#ifdef HW_DEBUG
	  readHwStatus(DBG_ALL, "DPS16_PR_GATE_STATE::Write(): Before setGateState", instrument, sigrefID, gateState);
#endif

	      if (instrument != NULL)
	          instrument->setIClamp(sigrefID, DPS16_ICLAMP_MAX, iClampMax);

	      // setVForce does not work with ganged by 4 and ganged by 8 in pin group
	      // but work fine with non-gang or ganged by 2
	      if (gangMultiplier <= 2 || iter.GetCurrentMode() == UTL_SERIALIZER_ITER::SERIAL_GROUP) {
	        if (instrument != NULL) {
	          if (gateState == VI_GATE_ON)
	            instrument->setVForce(sigrefID, DPS16_VFORCE_MAX, vForce);
	          else
	            instrument->setVForce(sigrefID, DPS16_VFORCE_MAX, 0.0);
	        }
	      } else {
	    	  UTL_DMDSites sites(instrument);
	    	  // get signal per pin
	    	  // loop through active sites and set DMD HW sites
	    	  utl_IPinML ipins(iter.GetIPinML());
	    	  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
	    		  // iterate pins for a site
	    		  for (utl_IPinMLIter pinItr(ipins.Begin(site)); !pinItr.End(); ++pinItr) {
	    			  csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
	    			  if (instrument != NULL) {
	    				  if (gateState == VI_GATE_ON)
	    					  instrument->setVForce(sigrefID, DPS16_VFORCE_MAX, vForce);
	    				  else
	    					  instrument->setVForce(sigrefID, DPS16_VFORCE_MAX, 0.0);
	    			  }
	    		  }
	    	  }
	      }
	      double settlingTime = getVSettlingTime(gateState == VI_GATE_ON ? vForce : -vForce);
	      if (settlingTime > accumulatedTime)
	    	  accumulatedTime = settlingTime;

	    }
	    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
	      propMgr->GetPropertyName(VI_PR_GATE_STATE), value)
  }

  if (accumulatedTime != 0)
  	DelayManager->QueueSystemDelay (accumulatedTime);
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Connect                    ---------------------------
//-----------------------------------------------------------------------------------------------------
class DPS16_PR_SURETEST_SUPPORT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DPS16_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}
    
    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
        switch (st.Task)
        {
            case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
                {
                VIConnectPathM1D ppmuPath(pins.GetNumPins());
                DPS16PRConnectPath->Get(pins, ppmuPath);
                if (ppmuPath.AnyEqual(VI_DISCONNECTED))
                {
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DPS16 pins must be connected prior to DCMeasure.");
                    return false;
                }
            }
            break;
    
            case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
                break;
    
            default:
                {
                std::ostringstream s;
                s << "DPS16" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            }
                return false;
        }
        return true;
    }
    
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
    {
    }
};

//UTL_VI_CONNECT_STRUCT
class DPS16_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:

	enum ConnectCriteria
     {
        CRITERIA_ID_PATH,         // new value for connect_path mode
     };
     UTL_SERIALIZE_CRITERIA ConnectOnCriteria;

	DPS16_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) //{}
     {
        // Configure the serialization criteria for connect on
        ConnectOnCriteria.AddInt  (CRITERIA_ID_PATH,      UTL_CRITERION_SCALAR,    DPS16PRConnectPath);
     }

	bool Validate (utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
  	{
		const UTL_VI_CONNECT_STRUCT &st = (const UTL_VI_CONNECT_STRUCT&) value;

		// Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
		// can save the values into the property cache in the  event of data entry when the Write method will not be called.
		switch (st.Task) {
		case UTL_VI_DISCONNECT_TASK:
			break;
		case UTL_VI_CONNECT_TASK:
			if (!propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, st.Path)
				|| !propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode)
				)
				return false;
			break;
		case UTL_VI_CONNECT_DZ_TASK:
			if (!propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode)
				)
				return false;
			break;
		default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported Task (VI.Connect, VI.Disconnect or VI.ConnectDZ) for DPS16",
                        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                        return false;
		}

		return true;
	}

	// Validation against hardware types. The structure-based properties
	// need to have this, because the system does not know to which
	// properties the structure members correspond.
	bool Validate (int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const
  	{
		const UTL_VI_CONNECT_STRUCT &st = (const UTL_VI_CONNECT_STRUCT&) value;
		// Call the validate methods of the atomic properties, for which
		// there have to be global references:

		switch (st.Task) {
		case UTL_VI_DISCONNECT_TASK:
			break;
		case UTL_VI_CONNECT_TASK:
			if (!DPS16PRConnectPath->Validate(hw_type, st.Path[pin_index])
			    || !DPS16PRHSConnectMode->Validate(hw_type, st.HSMode[pin_index])
			    )
				return false;
			break;
		case UTL_VI_CONNECT_DZ_TASK:
			if (!DPS16PRLSConnectMode->Validate(hw_type, st.LSMode[pin_index])
			    )
				return false;
			break;
		}

		return true;
	}//bool Validate (int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const



	void Write (utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
	{
		const UTL_VI_CONNECT_STRUCT &st = (const UTL_VI_CONNECT_STRUCT&) value;
        CSCInstrumentType  *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
		switch (st.Task) {
		case UTL_VI_CONNECT_TASK:
		{
   		       // TURNING Connect for CONNECT_SETUP::Write
		     { // This block ensures that the serializer is destructed and everything gets cleaned up
			    UTL_SERIALIZER serializer (pins, ConnectOnCriteria);
			    serializer.SetInt (CRITERIA_ID_PATH, st.Path);
			    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
		        for (iter.Begin(); !iter.End(); ++iter)
		        {
					csc::SignalID sigrefID = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
 	                UTL::VI_CONNECT_PATH path = (UTL::VI_CONNECT_PATH)iter.GetNewIntValue(CRITERIA_ID_PATH);
// 	                UTL::VI_CONNECT_PATH prevpath = (UTL::VI_CONNECT_PATH)iter.GetOldIntValue(CRITERIA_ID_PREVPATH);
//		            if (path == prevpath)
//		                continue;

 	                // Do the hardware writes for turning connect on for this pgid
		            try
		            {
		                if (instrument != NULL) {
		                    if (path == UTL::VI_DISCONNECTED)
		                        instrument->disConnectOutPut(sigrefID);
		                    else if (path == VI_TO_DUT)
		                        instrument->connectOutPut(sigrefID);
		                }
		            }
					UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							                   propMgr->GetPropertyName(VI_PR_CONNECT_PATH), st.Path)
		        }
		     }
			break;
		}
		case UTL_VI_CONNECT_DZ_TASK:
			// no-op: nothing to do here
			break;
		case UTL_VI_DISCONNECT_TASK: {
		    // no scalar or redundancy check since there are no parameter
		    // get signal per pingroup (for this instrument only) for broadcasting
			utl_IPinMLIter    piter;
		    csc::SignalID     sigrefID(UTL_DMDGetSignalID(pins, VI_DPS16_DRIVER::GetHardwareType()));
		    CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
		    try
		    {
		      if (instrument != NULL)
		        instrument->disConnectOutPut(sigrefID);
		      // Need to update the cache after a successful write to the hw
		      for (piter = pins.Begin(); !piter.End(); ++piter)
		      {
		        int instance = (*piter).GetInstance();
		        DPS16PRConnectPath->SetCache(instance, VI_DISCONNECTED);
		      }
		    }
		    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
			break;
		}
		default:
			break;
		}  // switch (st.Task)
  	}//write
};

static DPS16_PR_CONNECT_SETUP* DPS16PRConnectSetup = NULL;

class DPS16_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
  DPS16_PR_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
  {
	  const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
	  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type);
	  switch (st.Task) {
	  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect measure trigger is not supported (DPS16/TRIGGER_CONNECT)",
				  NO_SITES,
				  VITriggerTypeS(type),
				  __FILE__,
				  __LINE__);
		  return false;
	  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
		  return true;
	  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect source trigger is not supported (DPS16/TRIGGER_CONNECT)",
				  NO_SITES,
				  VITriggerTypeS(type),
				  __FILE__,
				  __LINE__);
		  return false;
	  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
		  return true;
	  default:
		  return false;
	  }
	  return true;
  }

  bool Validate (int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const
  {
	  const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
	  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type);
	  switch (st.Task) {
	  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect measure trigger is not supported (DPS16/TRIGGER_CONNECT)",
				  NO_SITES,
				  VITriggerTypeS(type),
				  __FILE__,
				  __LINE__);
		  return false;
	  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
		  return true;
	  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect source trigger is not supported (DPS16/TRIGGER_CONNECT)",
				  NO_SITES,
				  VITriggerTypeS(type),
				  __FILE__,
				  __LINE__);
		  return false;
	  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
		  return true;
	  default:
		  return false;
	  }
	  return true;
  }

};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force V                    ---------------------------
//-----------------------------------------------------------------------------------------------------

//UTL_VI_FORCEV_SETUP_STRUCT
class DPS16_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup
{
public:
  enum ForceVSetupCriteria
   {
      CRITERIA_ID_VFORCE,      // new value for VForce value
      CRITERIA_ID_RANGE,       // new value for actRange value
      CRITERIA_ID_ICLAMPMAX,   // new value for Iclampmax value
      CRITERIA_ID_CONFIGI,     // new value for ConfigI value
      CRITERIA_ID_GATE,        // new value for gate_state mode
   };
  UTL_SERIALIZE_CRITERIA ForceVTaskCriteria;

  DPS16_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) // {}
     {
       // Configure the serialization criteria for ForceV task
	   ForceVTaskCriteria.AddDouble (CRITERIA_ID_VFORCE,    UTL_CRITERION_SCALAR, DPS16PRVForce);
	   ForceVTaskCriteria.AddDouble (CRITERIA_ID_RANGE,     UTL_CRITERION_SCALAR, DPS16PRVRange);
	   ForceVTaskCriteria.AddDouble (CRITERIA_ID_ICLAMPMAX, UTL_CRITERION_SCALAR, DPS16PRIClampMax);
	   ForceVTaskCriteria.AddDouble (CRITERIA_ID_CONFIGI,   UTL_CRITERION_SCALAR, DPS16PRConfigI);
	   ForceVTaskCriteria.AddInt    (CRITERIA_ID_GATE,      UTL_CRITERION_SCALAR, DPS16PRGateState);
     }

  // The structure-based properties have no cache unless the developer implements one.
  // The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
  // features a bus sequencer (X-series) and for  some reason this particular instrument does
  // not support it (X-series digital) or this  property does read-modify-write.

  // Validation against pins. The structure-based properties
  // need to have this, because the system does not know to which
  // properties the structure members correspond.
  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;

  // Validation against hardware types. The structure-based properties
  // need to have this, because the system does not know to which
  // properties the structure members correspond.
  bool Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const;

  // This is the Do-It! method. This function may end up very long so please
  // implement the separate tasks (if too many or too long) in separate functions.
  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

private:

  bool validateVForceAgainstVRange(utl_IPinML const &pins, UTL_VI_FORCEV_SETUP_STRUCT const &st) const;
  bool promoteVForceRange(double const &range, double &actualRange) const;

  void setVoltage(
    CSCInstrumentType *instrument,
    csc::SignalID const &sigrefID,
    double const &vForce,
    double const &actualVForceRange,
    double const &iClampMax,
    VI_GATE_STATE gateState,
    unsigned int gangMultiplier);
  void setVoltage(
    CSCInstrumentType *instrument,
    csc::SignalID const &sigrefID,
    utl_IPinML const &pins,
    double const &vForce,
    double const &actualVForceRange,
    double const &iClampMax,
    VI_GATE_STATE gateState,
    unsigned int gangMultiplier);
}; //class VI_PR_FORCEV_SETUP

bool DPS16_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT &st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties. Note that this should be
  // done through the Property Manager so that it can save the values into the
  // property cache in the  event of data entry when the Write method will not
  // be called.
  if (st.Task == UTL_VI_FORCEV_TASK)
  {
  	//tmankuly
	//if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce))
    	//  return false;
      
	// Call this to check against the pin type constraints:
	if (!DPS16PRVForce->Validate(pins, st.Vforce)) return false;
      
    return true;
  }

  if (st.Task == UTL_VI_FORCEV_WITH_RANGE_TASK)
  {
  	//tmankuly
	//if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce) || !propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, st.Vrange))
	//	return false;
	
	if (!validateVForceAgainstVRange(pins, st))
		return false;
      
      
	// Call this to check against the pin type constraints:	
	if (!DPS16PRVRange->Validate(pins, st.Vrange)) return false;
	if (!DPS16PRVForce->Validate(pins, st.Vforce)) return false;

      
    return true;
  }

  if (st.Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK)
  {
    // set clamps uses forceV setup so this needs to be done inside the
    // switch since set clamps doesnt have a range or voltage
    //tmankuly
    
    //if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce) || !propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, st.Vrange))
	//return false;
    if (!validateVForceAgainstVRange(pins, st))
      return false;
    //if (!propMgr->ValidateProperty(VI_PR_ICLAMP_MAX, pins, st.Iclampmax))
    //  return false;


	// Call this to check against the pin type constraints:
	if (!DPS16PRVForce->Validate(pins, st.Vforce))	
		return false;
    		
	if (!DPS16PRVRange->Validate(pins, st.Vrange))
        	return false;
    		
	if (!DPS16PRIClampMax->Validate(pins, st.Iclampmax))
    	   	return false;



    return true;
  }//if (st->Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK)

  if (st.Task == UTL_VI_SET_ICLAMPS_TASK)
  {
    if (!propMgr->ValidateProperty(VI_PR_ICLAMP_MAX, pins, st.Iclampmax))
      return false;
    return true;  
  }//if (st->Task ==  UTL_VI_SET_ICLAMPS_TASK)

  return false;  //  st.Task == ??
}

bool DPS16_PR_FORCEV_SETUP::Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT &st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
  // Call the validate methods of the atomic properties, for which
  // there have to be global references:

  if (st.Task == UTL_VI_FORCEV_TASK)
  {
    if (!DPS16PRVForce->Validate(hw_type, st.Vforce[pin_index]))
      return false;
    return true;
  }

  if (st.Task == UTL_VI_FORCEV_WITH_RANGE_TASK)
  {
    if (!DPS16PRVForce->Validate(hw_type, st.Vforce[pin_index]) ||
        !DPS16PRVRange->Validate(hw_type, st.Vrange[pin_index]))
      return false;
    return true;
  }

  if (st.Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK)
  {
    if (!DPS16PRVForce->Validate(hw_type, st.Vforce[pin_index]) ||
        !DPS16PRVRange->Validate(hw_type, st.Vrange[pin_index]))
      return false;

    if (!DPS16PRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
      return false;
    return true;
  }//if (st->Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK)

  if (st.Task == UTL_VI_SET_ICLAMPS_TASK)
  {
    if (!DPS16PRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
      return false;
    return true;
  }//if (st->Task == UTL_VI_SET_ICLAMPS_TASK)

  return false; //st->Task == ??
}



// This is the Do-It! method.
void DPS16_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_FORCEV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  const UTL_VI_FORCEV_SETUP_STRUCT &st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
  utl_IPinMLIter pinItr;
  double accumulatedTime = 0, settlingTime;

  switch (st.Task) {
  case UTL_VI_FORCEV_TASK:
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
     {
	   // Convert the range. Need to ensure the scalar nature is reflected in the SV.
       double   actualVRange, vDiff;
       FloatM1D actualVRangeM1D (pins.GetNumPins());
  	   if (st.Vrange.GetDataConfig() == SV_SCALAR_S)
       {
           if (!promoteVForceRange(st.Vrange.GetScalarValue(), actualVRange))
              return;
  	       actualVRangeM1D = actualVRange;
       }
  	   else
       {
           utl_IRWFloatM1DIter  actualVRangeItr(actualVRangeM1D, pinItr);
           utl_IRFloatM1DIter   vRangeItr(st.Vrange, pinItr);
           for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
       	   {
               if (!promoteVForceRange(*vRangeItr, actualVRange))
                   return;
  	           (*actualVRangeItr) = actualVRange;
           }
       }

       // Figure out the settling time.
       utl_IRFloatM1DIter vForceItr(st.Vforce, pinItr);
       for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
       {
	       vDiff = (*vForceItr) - DPS16PRVForce->GetCache ((*pinItr).GetInstance());
	       settlingTime = getVSettlingTime(vDiff);
		   if (settlingTime > accumulatedTime)
    	       accumulatedTime = settlingTime;
       }
	     // TURNING ForceVTaskCriteria
       { // This block ensures that the serializer is destructed and everything gets cleaned up
	     UTL_SERIALIZER serializer (pins, ForceVTaskCriteria);
	     serializer.SetDouble (CRITERIA_ID_VFORCE, st.Vforce);
	     serializer.SetDouble (CRITERIA_ID_RANGE,  actualVRangeM1D);
	     UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
         for (iter.Begin(); !iter.End(); ++iter)
	       {
	         csc::SignalID sigrefID  = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
	         double vForce           = iter.GetNewDoubleValue(CRITERIA_ID_VFORCE);
	         double vRange           = iter.GetNewDoubleValue(CRITERIA_ID_RANGE);
	         double iClampMax        = iter.GetOldDoubleValue(CRITERIA_ID_ICLAMPMAX);
	         double configI          = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
	         UTL::VI_GATE_STATE gateState  = (UTL::VI_GATE_STATE)iter.GetOldIntValue(CRITERIA_ID_GATE);
             unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

			 // Since there are two lower-level routines - one for broadcasting and
        	 // another for execution per pi&site, we will call each in the corresponding
        	 // pass of the serializer iterator. The need for the two special low-level
        	 // routines comes from the fact that the instrument has a broadcasting limitation
        	 // in some cases.
             try
             {
               if (instrument != NULL) {
                   if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                   {
                       utl_IPinML ipins = iter.GetIPinML();
                       // Program the voltage force, range, and type for DPS16
                       setVoltage(instrument,
                                  sigrefID,
                                  ipins,
                                  vForce,
                                  vRange,
                                  iClampMax,
                                  gateState,
                                  gangMultiplier);
                   }
                   else // i.e. when the serializer iterator is iterating pins and sites:
                       setVoltage(instrument,
                                  sigrefID,
                                  vForce,
                                  vRange,
                                  iClampMax,
                                  gateState,
                                  gangMultiplier);
               }
             }
             UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                   propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                   propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
	       }
	   }
       break;

     }
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
     {
	   // Convert the range. Need to ensure the scalar nature is reflected in the SV.
       double   actualVRange, vDiff;
       FloatM1D actualVRangeM1D (pins.GetNumPins());
  	   if (st.Vrange.GetDataConfig() == SV_SCALAR_S)
       {
           if (!promoteVForceRange(st.Vrange.GetScalarValue(), actualVRange))
              return;
  	       actualVRangeM1D = actualVRange;
       }
  	   else
       {
           utl_IRWFloatM1DIter  actualVRangeItr(actualVRangeM1D, pinItr);
           utl_IRFloatM1DIter   vRangeItr(st.Vrange, pinItr);
           for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
       	   {
               if (!promoteVForceRange(*vRangeItr, actualVRange))
                   return;
  	           (*actualVRangeItr) = actualVRange;
           }
       }

       // Figure out the settling time and trim the clamp in the bottom side.
       FloatM1D 			clampmaxI (st.Iclampmax);
       utl_IRWFloatM1DIter 	IclampmaxItr (clampmaxI, pinItr);
       utl_IRFloatM1DIter 	vForceItr (st.Vforce, pinItr);
       for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
       {
           if ((*IclampmaxItr) < DPS16_ICLAMP_MIN) (*IclampmaxItr) = DPS16_ICLAMP_MIN;
	       vDiff = (*vForceItr) - DPS16PRVForce->GetCache ((*pinItr).GetInstance());
	       settlingTime = getVSettlingTime(vDiff);
		   if (settlingTime > accumulatedTime)
    	       accumulatedTime = settlingTime;
       }

	     // TURNING ForceVTaskCriteria with Iclamp
       { // This block ensures that the serializer is destructed and everything gets cleaned up
	     UTL_SERIALIZER serializer (pins, ForceVTaskCriteria);
	     serializer.SetDouble (CRITERIA_ID_VFORCE,    st.Vforce);
	     serializer.SetDouble (CRITERIA_ID_RANGE,     actualVRangeM1D);
	     serializer.SetDouble (CRITERIA_ID_ICLAMPMAX, clampmaxI);
	     UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
         for (iter.Begin(); !iter.End(); ++iter)
	       {
		     csc::SignalID sigrefID  = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
	         double vForce           = iter.GetNewDoubleValue(CRITERIA_ID_VFORCE);
	         double vRange           = iter.GetNewDoubleValue(CRITERIA_ID_RANGE);
	         double iClampMax        = iter.GetNewDoubleValue(CRITERIA_ID_ICLAMPMAX);
	         double configI          = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
	         UTL::VI_GATE_STATE gateState  = (UTL::VI_GATE_STATE)iter.GetOldIntValue(CRITERIA_ID_GATE);
             unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
             // Do the hardware writes for turning connect on for this pgid

			 // Since there are two lower-level routines - one for broadcasting and
        	 // another for execution per pi&site, we will call each in the corresponding
        	 // pass of the serializer iterator. The need for the two special low-level
        	 // routines comes from the fact that the instrument has a broadcasting limitation
        	 // in some cases.
             try
             {
                 if (instrument != NULL) {
                     if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                     {
                         utl_IPinML ipins = iter.GetIPinML();
                         // Program the voltage force, range, and type for DPS16
                         setVoltage(instrument,
                                    sigrefID,
                                    ipins,
                                    vForce,
                                    vRange,
                                    iClampMax,
                                    gateState,
                                    gangMultiplier);
                     }
                     else // i.e. when the serializer iterator is iterating pins and sites:
                         setVoltage(instrument,
                                    sigrefID,
                                    vForce,
                                    vRange,
                                    iClampMax,
                                    gateState,
                                    gangMultiplier);
                 }
             }
             UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                   propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                   propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
	       }
	   }
       break;
     }
  case UTL_VI_SET_ICLAMPS_TASK:
     {
       // Trim the clamp if necessary:
       FloatM1D clampmaxI (pins.GetNumPins());
  	   if (st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
       {
          if (st.Iclampmax.GetScalarValue() < DPS16_ICLAMP_MIN)
          	clampmaxI = DPS16_ICLAMP_MIN;
          else
            clampmaxI = st.Iclampmax;
       }
       else
       {
       	  clampmaxI = st.Iclampmax;
          utl_IRWFloatM1DIter IclampmaxItr (clampmaxI, pinItr);
          for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            if ((*IclampmaxItr) < DPS16_ICLAMP_MIN)  (*IclampmaxItr) = DPS16_ICLAMP_MIN;
	   }

	     // TURNING ForceVTaskCriteria for SetIClamps
       { // This block ensures that the serializer is destructed and everything gets cleaned up
	     UTL_SERIALIZER serializer (pins, ForceVTaskCriteria);
	     serializer.SetDouble (CRITERIA_ID_ICLAMPMAX, clampmaxI);
	     UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
         for (iter.Begin(); !iter.End(); ++iter)
	       {
		     csc::SignalID sigrefID  = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
	         double vForce           = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE);
	         double vRange           = iter.GetOldDoubleValue(CRITERIA_ID_RANGE);
	         double iClampMax        = iter.GetNewDoubleValue(CRITERIA_ID_ICLAMPMAX);
	         double configI          = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
	         UTL::VI_GATE_STATE gateState  = (UTL::VI_GATE_STATE)iter.GetOldIntValue(CRITERIA_ID_GATE);
             unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

			 // Since there are two lower-level routines - one for broadcasting and
        	 // another for execution per pi&site, we will call each in the corresponding
        	 // pass of the serializer iterator. The need for the two special low-level
        	 // routines comes from the fact that the instrument has a broadcasting limitation
        	 // in some cases.
             try
             {
                 if (instrument != NULL) {
                     if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                     {
                         utl_IPinML ipins = iter.GetIPinML();
                         // Program the voltage force, range, and type for DPS16
                         setVoltage(instrument,
                                    sigrefID,
                                    ipins,
                                    vForce,
                                    vRange,
                                    iClampMax,
                                    gateState,
                                    gangMultiplier);
                     }
                     else // i.e. when the serializer iterator is iterating pins and sites:
                         setVoltage(instrument,
                                    sigrefID,
                                    vForce,
                                    vRange,
                                    iClampMax,
                                    gateState,
                                    gangMultiplier);
                 }
             }
             UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
               propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
               propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax)
	       }
       }
       break;
     }
  default:
    break; // should never reach here thanks to Validate

  }//switch;

  if (accumulatedTime != 0)
  	DelayManager->QueueSystemDelay (accumulatedTime);
}//Write



bool DPS16_PR_FORCEV_SETUP::validateVForceAgainstVRange(utl_IPinML const &pins, UTL_VI_FORCEV_SETUP_STRUCT const &st) const
{
  if (st.Vrange.GetDataConfig() == SV_SCALAR_S &&
      st.Vforce.GetDataConfig() == SV_SCALAR_S)
  {
    double vRange(st.Vrange.GetScalarValue());
    double const &vForce(st.Vforce.GetScalarValue());
    double actualRange;
    if (!promoteVForceRange(vRange, actualRange))
      return false;
    if (fabs(vForce) > actualRange) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(DPS16_VFORCE_MIN),
                      "Max constraint", FloatS(vRange),
                      __FILE__, __LINE__);
      return false;
    }
    vRange = fabs(vRange);
    if (fabs(vForce) - vRange > DPS16_FORCEV_LSB) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(DPS16_VFORCE_MIN),
                      "Max constraint", FloatS(vRange),
                      __FILE__, __LINE__);
      return false;
    }
  }
  else
  {
    // The range/force values are not single valued, we have to iterate:
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter vfiter(st.Vforce, pinItr), vriter(st.Vrange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      double vRange(*vriter);
      double const &vForce(*vfiter);
      double actualRange;
      if (!promoteVForceRange(vRange, actualRange))
        return false;
      if (fabs(vForce) > actualRange) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
                        "Min constraint", FloatS(DPS16_VFORCE_MIN),
                        "Max constraint", FloatS(vRange),
                        __FILE__, __LINE__);
        return false;
      }
      vRange = fabs(*vriter);
      if (fabs(vForce) - vRange > DPS16_FORCEV_LSB) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
                        "Min constraint", FloatS(DPS16_VFORCE_MIN),
                        "Max constraint", FloatS(vRange),
                        __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}

bool DPS16_PR_FORCEV_SETUP::promoteVForceRange(double const &range, double &actualRange) const
{
  if (range <= DPS16_VFORCE_RANGE) {
    actualRange = DPS16_VFORCE_RANGE;
  } else {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "This force voltage range is not supported in the DPS16.",
      NO_SITES,
      FloatS(range),
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

void DPS16_PR_FORCEV_SETUP::setVoltage(
  CSCInstrumentType *instrument,
  csc::SignalID const &sigrefID,
  double const &vForce,
  double const &actualVForceRange,
  double const &iClampMax,
  VI_GATE_STATE gateState,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVoltage for an undefined instrument type" << std::endl;
      return;
  }
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_FORCEV_SETUP::setVoltage - 1", __FILE__, __LINE__, "M1D");
#endif

  instrument->setIClamp(sigrefID, DPS16_ICLAMP_MAX, iClampMax);
  if (gateState == VI_GATE_ON) {
    instrument->setVForce(sigrefID, actualVForceRange, vForce);
  } else {
    instrument->setVForce(sigrefID, actualVForceRange, 0.0);
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "DPS16_PR_FORCEV_SETUP::setVoltage(): ", instrument, sigrefID, gateState);
#endif

}

void DPS16_PR_FORCEV_SETUP::setVoltage(
  CSCInstrumentType *instrument,
  csc::SignalID const &sigrefID,
  utl_IPinML const &pins,
  double const &vForce,
  double const &actualVForceRange,
  double const &iClampMax,
  VI_GATE_STATE gateState,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVoltage for an undefined instrument type" << std::endl;
      return;
  }
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_FORCEV_SETUP::setVoltage - 2", __FILE__, __LINE__, "M1D");
#endif

  utl_IPinMLIter pinItr;
  instrument->setIClamp(sigrefID, DPS16_ICLAMP_MAX, iClampMax);

  // setVForce does not work with ganged by 4 and ganged by 8 with pin group
  // but it works with non-gang and ganged by 2
  if (gangMultiplier <= 2) {
    if (gateState == VI_GATE_ON)
      instrument->setVForce(sigrefID, actualVForceRange, vForce);
    else
      instrument->setVForce(sigrefID, actualVForceRange, 0.0);
  } else {
    UTL_DMDSites sites(instrument);
    // get signal per pin
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        if (gateState == VI_GATE_ON)
          instrument->setVForce(sigrefID, actualVForceRange, vForce);
        else
          instrument->setVForce(sigrefID, actualVForceRange, 0.0);
      }
    }
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "DPS16_PR_FORCEV_SETUP::setVoltage(): ", instrument, sigrefID, gateState);
#endif

}

static DPS16_PR_FORCEV_SETUP* DPS16PRVForceSetup = NULL; 

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force I                    ---------------------------
//-----------------------------------------------------------------------------------------------------
//UTL_VI_FORCEI_SETUP_STRUCT
class DPS16_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force current setup. For DPS it only indicates that
// the voltage clamps have not been programmed. It does nothing else. This allows the
// pin type object to pass down clamps.
{
public:
	DPS16_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

	bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
  	{
		const UTL_VI_FORCEI_SETUP_STRUCT &st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;

		if (st.Task == UTL_VI_SET_VCLAMPS_TASK)
			return true;

	  	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Unsupported API (VI_PR_FORCEI_SETUP)",
			NO_SITES,
			UTL_VOID,
	   		__FILE__, __LINE__);
		return false;
	}

	bool Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const
  	{
		const UTL_VI_FORCEI_SETUP_STRUCT &st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
		if (st.Task == UTL_VI_SET_VCLAMPS_TASK)
			return true;

	  	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"Unsupported API (VI_FORCEI_SETUP)",
			NO_SITES,
			UTL_VOID,
	   		__FILE__, __LINE__);
		return false;
	}

	void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
	{}
};//class VI_PR_FORCEI_SETUP;

//-----------------------------------------------------------------------------------------------------
//----------------------------                    Measure                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class DPS16_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

  enum MeasureSetupCriteria
    {
	  CRITERIA_ID_MEASTYPE,         // new value for measeType value
      CRITERIA_ID_MEASMODE,         // new value for measMode  value
	  CRITERIA_ID_MEASRANGE,        // new value for actV/IRange value
      CRITERIA_ID_MEASSAMPLES,      // new value for measSample value
      CRITERIA_ID_MEASDELAY,        // new value for measDelay value
      CRITERIA_ID_CONFIGI           // new value for ConfigI value
    };

  enum MeasureRangeCriteria
    {
      CRITERIA_ID_RMEASTYPE,        // new value for measeType value
      CRITERIA_ID_RMEASRANGE,       // new value for actVRange value
      CRITERIA_ID_RCONFIGI,         // new value for ConfigI value
    };

  enum MeasureSampleDelayCriteria
    {
      CRITERIA_ID_MEASSAMPLE,       // new value for measSample value
      CRITERIA_ID_MEASDELAYS,       // new value for measDelay value
      CRITERIA_ID_MEASMODES         // new value for measMode  value
    };

  enum MeasureFilterCriteria
    {
      CRITERIA_ID_MEASFILTERFREQ,    // new value for measFilterFreq value
      CRITERIA_ID_MEASFILTERTYPE,    // new value for measFilterType value
    };


  UTL_SERIALIZE_CRITERIA StartMeasureVCriteria, 	StartMeasureICriteria,
  						 MeasureVAverageCriteria, 	MeasureVSamplesCriteria,
  						 MeasureIAverageCriteria, 	MeasureISamplesCriteria,
                                                 SetVRangeCriteria,             SetIRangeCriteria,
                         SetSampleDelayCriteria, 	SetFilterCriteria;


  DPS16_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      StartMeasureVCriteria(false), StartMeasureICriteria(false),
      MeasureVAverageCriteria(false), MeasureVSamplesCriteria (false),
      MeasureIAverageCriteria(false), MeasureISamplesCriteria (false)
  {
    // Configure the serialization criteria for StartMeasureV
    StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, DPS16PRMeasureType, VI_MEASURE_V);
    StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_SCALAR, 	DPS16PRMeasureMode);
    StartMeasureVCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,	DPS16PRMeasureVRange);
    StartMeasureVCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR, 	DPS16PRMeasureSamples);
    StartMeasureVCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR, 	DPS16PRMeasureDelay);
    StartMeasureVCriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR, 	DPS16PRConfigI);

    // Configure the serialization criteria for StartMeasureI
    StartMeasureICriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, DPS16PRMeasureType, VI_MEASURE_I);
    StartMeasureICriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_SCALAR, 	DPS16PRMeasureMode);
    StartMeasureICriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,	DPS16PRMeasureIRange);
    StartMeasureICriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR, 	DPS16PRMeasureSamples);
    StartMeasureICriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR, 	DPS16PRMeasureDelay);
    StartMeasureICriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR, 	DPS16PRConfigI);


    // Configure the serialization criteria for MeasureVAverage
    MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, 	DPS16PRMeasureType, VI_MEASURE_V);
    MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT, 	DPS16PRMeasureMode, VI_MEASURE_AVERAGE);
    MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,		DPS16PRMeasureVRange);
    MeasureVAverageCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR, 	DPS16PRMeasureSamples);
    MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR, 	DPS16PRMeasureDelay);
    MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR, 	DPS16PRConfigI);

    // Configure the serialization criteria for MeasureVSamples
    MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, 	DPS16PRMeasureType, VI_MEASURE_V);
    MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   DPS16PRMeasureMode, VI_MEASURE_SAMPLES);
    MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     DPS16PRMeasureVRange);
    MeasureVSamplesCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     DPS16PRMeasureSamples);
    MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     DPS16PRMeasureDelay);
    MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR,     DPS16PRConfigI);

    // Configure the serialization criteria for MeasureIAverage
    MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   DPS16PRMeasureType, VI_MEASURE_I);
    MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   DPS16PRMeasureMode, VI_MEASURE_AVERAGE);
    MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     DPS16PRMeasureIRange);
    MeasureIAverageCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     DPS16PRMeasureSamples);
    MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     DPS16PRMeasureDelay);
    MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR,     DPS16PRConfigI);

    // Configure the serialization criteria for MeasureISamples
    MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   DPS16PRMeasureType, VI_MEASURE_I);
    MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   DPS16PRMeasureMode, VI_MEASURE_SAMPLES);
    MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     DPS16PRMeasureIRange);
    MeasureISamplesCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     DPS16PRMeasureSamples);
    MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     DPS16PRMeasureDelay);
    MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_CONFIGI,     UTL_CRITERION_SCALAR,     DPS16PRConfigI);


    // Configure the serialization criteria for SetVMeasureRange
    SetVRangeCriteria.AddInt    (CRITERIA_ID_RMEASTYPE,  UTL_CRITERION_CONSTANT, DPS16PRMeasureType, VI_MEASURE_V);
    SetVRangeCriteria.AddDouble (CRITERIA_ID_RMEASRANGE, UTL_CRITERION_SCALAR,   DPS16PRMeasureVRange);

    // Configure the serialization criteria for SetMeasureIRange
    SetIRangeCriteria.AddInt    (CRITERIA_ID_RMEASTYPE,  UTL_CRITERION_CONSTANT, DPS16PRMeasureType, VI_MEASURE_I);
    SetIRangeCriteria.AddDouble (CRITERIA_ID_RMEASRANGE, UTL_CRITERION_SCALAR,   DPS16PRMeasureIRange);
    SetIRangeCriteria.AddDouble (CRITERIA_ID_RCONFIGI,   UTL_CRITERION_SCALAR,   DPS16PRConfigI);

    // Configure the serialization criteria for MeasureSetSampleDelayCriteria
    SetSampleDelayCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLE, UTL_CRITERION_SCALAR, DPS16PRMeasureSamples);
    SetSampleDelayCriteria.AddDouble   (CRITERIA_ID_MEASDELAYS, UTL_CRITERION_SCALAR, DPS16PRMeasureDelay);
    SetSampleDelayCriteria.AddInt      (CRITERIA_ID_MEASMODES,  UTL_CRITERION_SCALAR, DPS16PRMeasureMode);

    // Configure the serialization criteria for MeasureSetFilterCriteria
	SetFilterCriteria.AddDouble   (CRITERIA_ID_MEASFILTERFREQ, UTL_CRITERION_SCALAR, DPS16PRMeasureFilterFreq);
	SetFilterCriteria.AddInt      (CRITERIA_ID_MEASFILTERTYPE, UTL_CRITERION_SCALAR, DPS16PRMeasureFilterType);
  }

  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
  bool Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const;
  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

private:
  void checkCache(int inst,
                  VI_MEASURE_TYPE measType,
                  VI_MEASURE_MODE measMode,
                  unsigned int &measFieldModified);

  void checkCache(const int inst,
                  const VI_MEASURE_TYPE &measType,
                  const double          actualRange,
                  const VI_MEASURE_MODE &measMode,
                  const unsigned int    measSamples,
                  const double          measDelay,
                  unsigned int &measFieldModified);

  void setMeasure( CSCInstrumentType *instrument,
                   const csc::SignalID &sigrefID,
                   utl_IPinML const &pins,
                   VI_MEASURE_TYPE measType,
                   const double actualRange,
                   VI_MEASURE_MODE measMode,
                   MEASURE_METHOD measMethod,
                   unsigned int measSamples,
                   const double measDelay,
                   unsigned int measFieldModified,
                   unsigned int gangMultipler);

  void setMeasure( CSCInstrumentType *instrument,
                   const csc::SignalID &sigrefID,
                   int inst,
                   const utl_PinSRec& pin,
                   int dmdSite,
                   VI_MEASURE_TYPE measType,
                   const double actualRange,
                   VI_MEASURE_MODE measMode,
                   unsigned int measSamples,
                   const double measDelay,
                   unsigned int measFieldModified,
                   unsigned int gangMultipler);

  void updateCache( const int inst,
                    const VI_MEASURE_TYPE measType,
                    const double actualRange,
                    const VI_MEASURE_MODE measMode,
                    const unsigned int measSamples,
                    const double measDelay,
                    const unsigned int measFieldModified);

  void updateCache( const int inst,
                    const VI_MEASURE_TYPE measType,
                    const VI_MEASURE_MODE measMode,
                    const unsigned int measFieldModified);

  void startMeasure      (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void startAtomicMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void setMeasureVRange  (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void setMeasureIRange  (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void setMeasureSamples (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void setMeasureDelay   (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void setMeasureFilter  (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);
  void measureAvgSamples (utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st);

  double promoteMeasRange(VI_MEASURE_TYPE measType, const double range, unsigned int gangMultiplier);
};

bool DPS16_PR_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_MEASURE_SETUP_STRUCT const &st= (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK: {
    // here we need to check the pin and make sure they are from the same board.
    VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
      return false;
    if (st.MeasType == VI_MEASURE_I) {
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
        return false;
    } else {
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
        return false;
    }
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay) )
      return false;

    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
      return false;
    break;
  }
  case UTL_VI_MEASURE_VRANGE_TASK:
    //just the v range is passed in isnt this validated by the add constraints?
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
      return false;
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
      return false;
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
      return false;
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay) )
      return false;
    break;
  case UTL_VI_MEASURE_FILTER_TASK:
  {
    VIFilterTypeM1D filtType( pins.GetNumPins(), VIFilterTypeM(st.FilterType) );
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_FILTER_TYPE, pins, filtType) )
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_FILTER_FREQUENCY, pins, st.FilterFrequency) )
      return false;
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    break; // no supported but no fault
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (DPS16_PR_MEASURE_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

bool DPS16_PR_MEASURE_SETUP::Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_MEASURE_SETUP_STRUCT const &st= (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  switch (st.Task)
  {
  case UTL_VI_MEASURE_START_TASK:
    if (!DPS16PRMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
      return false;
    if (!DPS16PRMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
      return false;
    if (st.MeasType == VI_MEASURE_I) {
      if (!DPS16PRMeasureIRange->Validate(hwType, st.Range[pinIndex]))
        return false;
    } else {
      if (!DPS16PRMeasureVRange->Validate(hwType, st.Range[pinIndex]))
        return false;
    }
    // TBD: need to make sure if we can support measure samples or not?
    if (!DPS16PRMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
      return false;
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    if (!DPS16PRMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
      return false;
    if (!DPS16PRMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    if (!DPS16PRMeasureVRange->Validate(hwType, st.Range[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    if (!DPS16PRMeasureIRange->Validate(hwType, st.Range[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    if (!DPS16PRMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
    if (!DPS16PRMeasureDelay->Validate(hwType, st.Delay[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_FILTER_TASK:
  {
    if (!DPS16PRMeasureFilterType->Validate(hwType, VIFilterTypeM(st.FilterType)) ||
        !DPS16PRMeasureFilterFreq->Validate(hwType, st.FilterFrequency[pinIndex]) )
      return false;
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    break; // no supported but no fault
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (OVI_PR_MEASURE_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch
  return true;
}

void DPS16_PR_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_MEASURE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  utl_IPinMLIter pinItr;

  UTL_VI_MEASURE_SETUP_STRUCT const &st = static_cast<UTL_VI_MEASURE_SETUP_STRUCT const&>(value);

  switch ( st.Task )
  {
  case UTL_VI_MEASURE_START_TASK:
    startMeasure(pins, st);
    break;

  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    startAtomicMeasure(pins, st);
    break;

  case UTL_VI_MEASURE_VRANGE_TASK:
    setMeasureVRange(pins, st);
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    setMeasureIRange(pins, st);
    break;

  case UTL_VI_MEASURE_SAMPLES_TASK:
    setMeasureSamples( pins, st );
    break;

  case UTL_VI_MEASURE_DELAY_TASK:
    setMeasureDelay( pins, st);
    break;

  case UTL_VI_MEASURE_FILTER_TASK:
    setMeasureFilter( pins, st);
    break;

  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measureAvgSamples(pins, st);
    break;
  default:
    break;
  }
}

void DPS16_PR_MEASURE_SETUP::checkCache( int inst,
                                    VI_MEASURE_TYPE measType,
                                    VI_MEASURE_MODE measMode,
                                    unsigned int &measFieldModified)
{
  if (!(measFieldModified & MEAS_TYPE_BIT) && !DPS16PRMeasureType->IsRedundant(inst, measType))
    measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
  if (!(measFieldModified & MEAS_MODE_BIT) && !DPS16PRMeasureMode->IsRedundant(inst, measMode))
    measFieldModified |= MEAS_MODE_BIT;
}

void DPS16_PR_MEASURE_SETUP::checkCache( const int inst,
                                    const VI_MEASURE_TYPE &measType,
                                    const double actualRange,
                                    const VI_MEASURE_MODE &measMode,
                                    const unsigned int measSamples,
                                    const double   measDelay,
                                    unsigned int &measFieldModified)
{
  if (!(measFieldModified & MEAS_TYPE_BIT) && !DPS16PRMeasureType->IsRedundant(inst, measType))
    measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
  if (!(measFieldModified & MEAS_RANGE_BIT))
  {
    if (measType == VI_MEASURE_I)
    {
      if (!DPS16PRMeasureIRange->IsRedundant(inst, actualRange))
        measFieldModified |= MEAS_RANGE_BIT;
    }
    else
    {
      if (!DPS16PRMeasureVRange->IsRedundant(inst, actualRange))
        measFieldModified |= MEAS_RANGE_BIT;
    }
  }
  if (!(measFieldModified & MEAS_MODE_BIT) && !DPS16PRMeasureMode->IsRedundant(inst, measMode))
    measFieldModified |= MEAS_MODE_BIT;
  if (!(measFieldModified & MEAS_SAMPLES_BIT) && !DPS16PRMeasureSamples->IsRedundant(inst, measSamples))
    measFieldModified |= MEAS_SAMPLES_BIT;
  if (!(measFieldModified & MEAS_DELAY_BIT) && !DPS16PRMeasureDelay->IsRedundant(inst, measDelay))
    measFieldModified |= MEAS_DELAY_BIT;
}

double DPS16_PR_MEASURE_SETUP::promoteMeasRange(
                             VI_MEASURE_TYPE measType,
                             const double range,
                             unsigned int gangMultiplier = 1)
{
  double rng;
  if (measType == VI_MEASURE_I)
  {
    if (range < (DPS16_IRANGE_200UA + DPS16_DATA_TOLERANCE) * gangMultiplier)
      rng = DPS16_IRANGE_200UA * gangMultiplier;
    else if (range < (DPS16_IRANGE_2MA + DPS16_DATA_TOLERANCE) * gangMultiplier)
      rng = DPS16_IRANGE_2MA * gangMultiplier;
    else if (range < (DPS16_IRANGE_200MA + DPS16_DATA_TOLERANCE) * gangMultiplier)
      rng = DPS16_IRANGE_200MA * gangMultiplier;
    else
      rng = DPS16_IRANGE_2A * gangMultiplier;
  }
  else
  {
    if (range > DPS16_MEAS_4V_RANGE + DPS16_DATA_TOLERANCE)
      rng = DPS16_MEAS_8V_RANGE;
    else
      rng = DPS16_MEAS_4V_RANGE;
  }
  return rng;
}


void DPS16_PR_MEASURE_SETUP::startMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
    utl_IPinMLIter 		 pinItr;
    CSCInstrumentType 	*instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    MEASURE_METHOD       measMethod(DPS16PRMeasureMethod->GetCache());
    VI_MEASURE_TYPE      measType = st.MeasType;

	// Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
  	double 				 firstRange = MAXDOUBLE;
	bool				 isRangeScalar = true;
	unsigned 		     gangMultiplier;
    double				 actMeasRange;
    FloatM1D             actMeasRangeM1D(pins.GetNumPins());
    utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
    utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        gangMultiplier 		= (unsigned)(DPS16PRConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT);
        actMeasRange 		= promoteMeasRange (measType, *measRangeItr, gangMultiplier);
        (*actMeasRangeItr) 	= actMeasRange;
    	if (firstRange == MAXDOUBLE)
    		firstRange = actMeasRange;
    	else if (firstRange != actMeasRange)
    		isRangeScalar = false;
    }
  	if (isRangeScalar)
  		actMeasRange = firstRange;

  	// Setup the serializer:
    UTL_SERIALIZER serializer (pins,
    	(measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
    serializer.SetInt   	(CRITERIA_ID_MEASMODE, st.MeasMode);
    serializer.SetDouble 	(CRITERIA_ID_MEASRANGE, actMeasRangeM1D);
    serializer.SetUnsigned 	(CRITERIA_ID_MEASSAMPLES,  st.Samples);
    serializer.SetDouble 	(CRITERIA_ID_MEASDELAY, st.Delay);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
    {
	    csc::SignalID sigrefID    = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
        VI_MEASURE_MODE measMode  = (VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEASMODE));
        actMeasRange          	  = iter.GetNewDoubleValue(CRITERIA_ID_MEASRANGE);
        unsigned measSamples      = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLES);
        double measDelay          = iter.GetNewDoubleValue(CRITERIA_ID_MEASDELAY);
        double configI            = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
        gangMultiplier 			  = (unsigned)(configI / MAX_CURRENT);

		// Since there are two lower-level routines - one for broadcasting and
        // another for execution per pi&site, we will call each in the corresponding
        // pass of the serializer iterator. The need for the two special low-level
        // routines comes from the fact that the instrument has a broadcasting limitation
        // in some cases.
        try
        {
            unsigned measFieldModified(0);
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            {
	            utl_IPinML ipins = iter.GetIPinML();
 	           	for (pinItr = ipins.Begin(); !pinItr.End() &&
               		(~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
              		checkCache((*pinItr).GetInstance(),
                 		measType,
                 		actMeasRange,
                 		measMode,
                 		measSamples,
                 		measDelay,
                 		measFieldModified);

 	           	if (instrument != NULL)
 	           	    setMeasure(instrument, sigrefID, ipins,
 	           	               measType,
 	           	               actMeasRange,
 	           	               measMode,
 	           	               measMethod,
 	           	               measSamples,
 	           	               measDelay,
 	           	               measFieldModified,
 	           	               gangMultiplier);
            }
            else // i.e. when the serializer iterator is iterating pins and sites:
            {
            	utl_PinSRec pin = iter.GetPinSRec();
	            int  instance = pin.GetInstance();
                SITE site = pin.GetSite();
                checkCache(instance,
                	measType,
                	actMeasRange,
                	measMode,
                	measSamples,
                	measDelay,
                	measFieldModified);

                if (instrument != NULL)
                    setMeasure(instrument, sigrefID, instance, pin, UTL_DMDSites::getDMDSite(site),
                               measType,
                               actMeasRange,
                               measMode,
                               measSamples,
                               measDelay,
                               measFieldModified,
                               gangMultiplier);
            }

        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(actMeasRange))
    }
}


void DPS16_PR_MEASURE_SETUP::startAtomicMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
    utl_IPinMLIter 		 pinItr;
    CSCInstrumentType 	*instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    MEASURE_METHOD       measMethod(DPS16PRMeasureMethod->GetCache());
    VI_MEASURE_TYPE      measType = st.MeasType;

  	// Setup the serializer:
    UTL_SERIALIZER serializer (pins,
    	(measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
    serializer.SetInt(CRITERIA_ID_MEASMODE, st.MeasMode);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
    {
	    csc::SignalID sigrefID    = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
        VI_MEASURE_MODE measMode  = (VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEASMODE));
        double actMeasRange       = iter.GetOldDoubleValue(CRITERIA_ID_MEASRANGE);
        unsigned measSamples  	  = iter.GetOldUnsignedValue(CRITERIA_ID_MEASSAMPLES);
        double measDelay          = iter.GetOldDoubleValue(CRITERIA_ID_MEASDELAY);
        double configI            = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
        unsigned gangMultiplier   = (unsigned)(configI / MAX_CURRENT);

		// Since there are two lower-level routines - one for broadcasting and
        // another for execution per pi&site, we will call each in the corresponding
        // pass of the serializer iterator. The need for the two special low-level
        // routines comes from the fact that the instrument has a broadcasting limitation
        // in some cases.
        try
        {
            unsigned measFieldModified(0);
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            {
	            utl_IPinML ipins = iter.GetIPinML();
 	           	for (pinItr = ipins.Begin(); !pinItr.End() &&
               		(~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
              		checkCache((*pinItr).GetInstance(),
                 		measType,
                 		measMode,
                 		measFieldModified);

 	           	if (instrument != NULL)
 	           	    setMeasure(instrument, sigrefID, ipins,
 	           	               measType,
 	           	               actMeasRange,
 	           	               measMode,
 	           	               measMethod,
 	           	               measSamples,
 	           	               measDelay,
 	           	               measFieldModified,
 	           	               gangMultiplier);
            }
            else // i.e. when the serializer iterator is iterating pins and sites:
            {
            	utl_PinSRec pin = iter.GetPinSRec();
	            int  instance = pin.GetInstance();
                SITE site = pin.GetSite();
                checkCache(instance,
                	measType,
                	measMode,
                	measFieldModified);

                if (instrument != NULL)
                    setMeasure(instrument, sigrefID, instance, pin, UTL_DMDSites::getDMDSite(site),
                               measType,
                               actMeasRange,
                               measMode,
                               measSamples,
                               measDelay,
                               measFieldModified,
                               gangMultiplier);
            }

        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
    }
}


void DPS16_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  const csc::SignalID &sigrefID,
  utl_IPinML const &pins,
  VI_MEASURE_TYPE measType,
  const double actualRange,
  VI_MEASURE_MODE measMode,
  MEASURE_METHOD measMethod,
  unsigned int measSamples,
  const double measDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_MEASURE_SETUP::setMeasure - 1", __FILE__, __LINE__, "M1D");
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "DPS16_PR_MEASURE_SETUP::setMeasure(): Begin", instrument, sigrefID);
#endif
  utl_IPinMLIter pinItr;
  if (measFieldModified & (MEAS_DELAY_BIT | MEAS_SAMPLES_BIT | MEAS_MODE_BIT))
  {
    if (measMode == VI_MEASURE_SAMPLES)
      instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, 1);
    else
      instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, measSamples);
  }
 
  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_TYPE_BIT || measFieldModified & MEAS_RANGE_BIT) {
      // Begin of work-around for the multiple site set measure vrange issue
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
          instrument->setMeasVRange(sigrefID, actualRange);
        }
      }
      // End of work-around for the multiple site set measure mode issue
    }
  } else {
    // setMeasMode does not appear to work with ganged by 4 and
    // ganged by 8 in pin group but works fine with non-gang or
    // ganged by 2
    //
    if (measFieldModified & MEAS_TYPE_BIT) {
      // Begin of work-around for the multiple site set measure mode issue
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
          instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_CURRENT);
        }
      }
      // End of work-around for the multiple site set measure mode issue
    }
    if (measFieldModified & MEAS_RANGE_BIT) {
      if (gangMultiplier <= 2) {
         instrument->setIRange(sigrefID, actualRange / gangMultiplier);
      } else {
         UTL_DMDSites sites(instrument);
         // get signal per pin
         // loop through active sites and set DMD HW sites
         for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
            // iterate pins for a site
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
               csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
               instrument->setIRange(sigrefID, actualRange / gangMultiplier);
            }
         }  //site loop
      }  //ganged by 4 or 8
    }  //measType != VI_MEASURE_V
  }

  if (measMode == VI_MEASURE_SAMPLES) {
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      MeasuredSamples &measuredSamples(measuredSampleMap[inst]);
      measuredSamples.clear();
    }
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "DPS16_PR_MEASURE_SETUP::setMeasure(): before startMeas", instrument, sigrefID);
#endif

//  DelayManager->Wait(0.0002);
  const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Cosmos::MicroSecDelay usDelInst;
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr)
  {
	  reg.setRegisterBus(segItr.getRegisterBus());
	  usDelInst |= reg.getTag(200).get();
  }
  usDelInst.wait();

  // If CPU trigger, we always need to trigger to generate measurement(s)
  unsigned int numOfCpuTrigs((measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : measSamples);
  for (int i = 0; i < numOfCpuTrigs; ++i) {
    if (measMethod == MEASURE_PARALLEL) {
//      DelayManager->Wait(0.5);
      instrument->startMeas(sigrefID, 0); // trigger all sites and pins to together
    }
  { UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      int const dmdSite = UTL_DMDSites::getDMDSite(site);
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
        if (measMethod == MEASURE_SERIAL) {
//          DelayManager->Wait(0.5);
          instrument->startMeas(sigrefID, 0); // trigger individually per site per pin
        }
        if (measMode == VI_MEASURE_SAMPLES) {
          MeasuredSamples &measuredSamples(measuredSampleMap[inst]);
          measuredSamples.push_back(instrument->getMeasData(sigrefID, dmdSite));
        }
      }
    }
   }
  }
}

void DPS16_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  const csc::SignalID &sigrefID,
  int inst,
  const utl_PinSRec& pin,
  int dmdSite,
  VI_MEASURE_TYPE measType,
  const double actualRange,
  VI_MEASURE_MODE measMode,
  unsigned int measSamples,
  const double measDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_MEASURE_SETUP::setMeasure - 2", __FILE__, __LINE__, "M1D");
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "DPS16_PR_MEASURE_SETUP::setMeasure(): Begin", instrument, sigrefID);
#endif
  if (measFieldModified & (MEAS_DELAY_BIT | MEAS_SAMPLES_BIT | MEAS_MODE_BIT))
  {
    // ADC delay can be 100us to 100ms with 10us resolution, 10 * DPS16_DELAY_MIN = 100us
    if (measMode == VI_MEASURE_SAMPLES)
      instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, 1);
    else
      instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, measSamples);
  }
  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_TYPE_BIT || measFieldModified & MEAS_RANGE_BIT) {
      instrument->setMeasVRange(sigrefID, actualRange); // already inside the site and pin loops

      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus( pin.GetTesterBusResourceItem().getRegisterBus() );
      Cosmos::MicroSecDelay::wait(reg.getTag(200).get());
    }
  } else {
    if (measFieldModified & MEAS_TYPE_BIT) {
      instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_CURRENT);

      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus( pin.GetTesterBusResourceItem().getRegisterBus() );
      Cosmos::MicroSecDelay::wait(reg.getTag(200).get());
    }

    if (measFieldModified & MEAS_RANGE_BIT)
      instrument->setIRange(sigrefID, actualRange / gangMultiplier);
  }

  MeasuredSamples &measuredSamples(measuredSampleMap[inst]);
  measuredSamples.clear();

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "DPS16_PR_MEASURE_SETUP::setMeasure(): Before startMeas", instrument, sigrefID);
#endif

  // If CPU trigger, we always need to trigger to generate measurement(s)
  unsigned int numOfCpuTrigs((measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : measSamples);
  for (int i = 0; i < numOfCpuTrigs; ++i) {
    instrument->startMeas(sigrefID, 0);
    if (measMode == VI_MEASURE_SAMPLES)
      measuredSamples.push_back(instrument->getMeasData(sigrefID, dmdSite));
  }
}

void DPS16_PR_MEASURE_SETUP::setMeasureVRange(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
    bool isDelayNeeded = false;
    utl_IPinMLIter 		pinItr;
    CSCInstrumentType  *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
    FloatM1D actMeasRangeM1D(pins.GetNumPins());
    double	 actMeasRange;
    if (st.Range.GetDataConfig() == SV_SCALAR_S)
        actMeasRangeM1D = promoteMeasRange (VI_MEASURE_V, st.Range.GetScalarValue());
    else
    {
        utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
        utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);

        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            (*actMeasRangeItr) = promoteMeasRange (VI_MEASURE_V, *measRangeItr);
    }

    // Setup the serializer for VRange

    UTL_SERIALIZER serializer (pins, SetVRangeCriteria);
    serializer.SetDouble (CRITERIA_ID_RMEASRANGE, actMeasRangeM1D);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    // Do setup the Range. Also handles updating MeasureType cache.
    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID   sigrefID        = iter.GetSignalID(VI_DPS16_DRIVER::GetHardwareType() );
        actMeasRange                    = iter.GetNewDoubleValue(CRITERIA_ID_RMEASRANGE);

        try
        {
            if (instrument != NULL) {
                isDelayNeeded = true;
                utl_IPinML ipins = iter.GetIPinML();
                UTL_DMDSites sites(instrument);
                for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
                    for (pinItr = ipins.Begin(site); !pinItr.End(); ++pinItr)
                        instrument->setMeasVRange(UTL_DMDGetSignalID(*pinItr), actMeasRange);
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(VI_MEASURE_V),
                        propMgr->GetPropertyName(VI_PR_MEASURE_VRANGE), FloatS(actMeasRange))
    }

    if (isDelayNeeded) {
        const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        Cosmos::MicroSecDelay usDelInst;
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr)
        {
            reg.setRegisterBus(segItr.getRegisterBus());
            usDelInst |= reg.getTag(200).get();
        }
        usDelInst.wait();
    }
}

void DPS16_PR_MEASURE_SETUP::setMeasureIRange(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
    bool isDelayNeeded = false;

    utl_IPinMLIter 	pinItr;
    CSCInstrumentType  *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
    double 		 firstRange = MAXDOUBLE;
    bool		 isRangeScalar = true;
    unsigned int	 gangMultiplier;
    double		 actMeasRange;
    FloatM1D             actMeasRangeM1D(pins.GetNumPins());
    utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
    utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        gangMultiplier 		= static_cast<unsigned int>(static_cast<int>(DPS16PRConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT));
        actMeasRange 		= promoteMeasRange (VI_MEASURE_I, *measRangeItr, gangMultiplier);
        (*actMeasRangeItr) 	= actMeasRange;

    	if (firstRange == MAXDOUBLE)
    		firstRange = actMeasRange;
    	else if (firstRange != actMeasRange)
    		isRangeScalar = false;
    }

    if (isRangeScalar)
        actMeasRange = firstRange;

    try
    {
        UTL_DMDSites sites(instrument);

        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        {
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr)
            {
                int instance = (*pinItr).GetInstance();

                if (!DPS16PRMeasureType->IsRedundant( instance, VI_MEASURE_I ))
                {
                    if (instrument != NULL)
                        instrument->setMeasMode(UTL_DMDGetSignalID(*pinItr), CSC::DMD::MEAS_CURRENT);
                    isDelayNeeded = true;
                }
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(VI_MEASURE_I))

    if (isDelayNeeded) {
        const Core::Resource groupRsrc(pins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        Cosmos::MicroSecDelay usDelInst;
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr)
        {
            reg.setRegisterBus(segItr.getRegisterBus());
            usDelInst |= reg.getTag(200).get();
        }
        usDelInst.wait();
    }

    // Setup the serializer for VRange

    UTL_SERIALIZER serializer (pins, SetIRangeCriteria);
    serializer.SetDouble (CRITERIA_ID_RMEASRANGE, actMeasRangeM1D);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    // Do setup range. Also handles the update of the MeasureType cache
    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID   sigrefID        = iter.GetSignalID(VI_DPS16_DRIVER::GetHardwareType() );
        actMeasRange                    = iter.GetNewDoubleValue(CRITERIA_ID_RMEASRANGE);
        double configI                  = iter.GetOldDoubleValue(CRITERIA_ID_RCONFIGI);
        gangMultiplier                  = (unsigned)(configI / MAX_CURRENT);

        try
        {
            if (instrument != NULL) {
                // Set the range
                if ((iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) && (gangMultiplier > 2)) {
                    // Must set range serial for Gang Modes above x2 (e.g., x4 and x8)
                    utl_IPinML ipins = iter.GetIPinML();
                    UTL_DMDSites sites(instrument);
                    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
                        for (pinItr = ipins.Begin(site); !pinItr.End(); ++pinItr)
                            instrument->setIRange(UTL_DMDGetSignalID(*pinItr), actMeasRange / gangMultiplier);
                }
                else
                    // i.e. when the serializer iterator is iterating pins and sites:
                    instrument->setIRange(sigrefID, actMeasRange / gangMultiplier);
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(VI_MEASURE_I),
                            propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), FloatS(actMeasRange))
    }
}

void DPS16_PR_MEASURE_SETUP::setMeasureSamples(utl_IPinML const &pins, const UTL_VI_MEASURE_SETUP_STRUCT &st)
{
    utl_IPinMLIter pinItr;
    CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
       // TURNING SetSampleDelayCriteria for SetMeasureSamples
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER serializer (pins, SetSampleDelayCriteria);
        serializer.SetUnsigned (CRITERIA_ID_MEASSAMPLE,  st.Samples);
        UTL_SERIALIZER_DMD_ITER iter(serializer);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            csc::SignalID sigrefID   = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
            unsigned int measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLE);
            double measDelay         = iter.GetOldDoubleValue(CRITERIA_ID_MEASDELAYS);
            VI_MEASURE_MODE measMode = (VI_MEASURE_MODE)(iter.GetOldIntValue(CRITERIA_ID_MEASMODES));

            try
            {
                if (instrument != NULL)
                {
              	  if (measMode == VI_MEASURE_SAMPLES)
              	  {
              		    instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, 1);
              	  }
              	  else
              	  {
              		    instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, measSamples);
              	  }
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(measSamples))

        }
    }
}


void DPS16_PR_MEASURE_SETUP::setMeasureDelay(utl_IPinML const &pins, const UTL_VI_MEASURE_SETUP_STRUCT &st)
{
	utl_IPinMLIter pinItr;
    CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    // TURNING SetSampleDelayCriteria for SetMeasureDelay
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER serializer (pins, SetSampleDelayCriteria);
        serializer.SetDouble   (CRITERIA_ID_MEASDELAYS, st.Delay);
        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            csc::SignalID sigrefID   = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
           double measDelay         = iter.GetNewDoubleValue(CRITERIA_ID_MEASDELAYS);
           unsigned int measSamples = iter.GetOldUnsignedValue(CRITERIA_ID_MEASSAMPLE);
           VI_MEASURE_MODE measMode = (VI_MEASURE_MODE)(iter.GetOldIntValue(CRITERIA_ID_MEASMODES));

           try
           {
               if (instrument != NULL)
               {
             	  if (measMode == VI_MEASURE_SAMPLES)
             	  {
             		    instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, 1);
             	  }
             	  else
             	  {
             		    instrument->setMeasParam(sigrefID, 0, 10 * DPS16_DELAY_MIN, measDelay, measSamples);
             	  }
               }
           }
           UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), FloatS(measDelay))

        }
    }
}


void DPS16_PR_MEASURE_SETUP::setMeasureFilter(utl_IPinML const &pins, const UTL_VI_MEASURE_SETUP_STRUCT &st)
{
	utl_IPinMLIter pinItr;
    CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    FloatM1D            filterFreq(st.FilterFrequency);
    utl_IRWFloatM1DIter filterFreqItr(filterFreq, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      {
        double filterTimeConst = DPS16_SLOW_FILTER;		// 270e-6 sec
        if ((*filterFreqItr) > 1990.0 + DPS16_DATA_TOLERANCE)
          filterTimeConst = DPS16_FAST_FILTER;		// 15e-6 sec
        else if ((*filterFreqItr) > 589.0 + DPS16_DATA_TOLERANCE)
          filterTimeConst = DPS16_MED_FILTER;			// 80e-6 sec
        (*filterFreqItr) = filterTimeConst;
      }

       // TURNING SetFilterCriteria for SetMeasureFilter
  { // This block ensures that the serializer is destructed and everything gets cleaned up
    UTL_SERIALIZER serializer (pins, SetFilterCriteria);
    serializer.SetDouble   (CRITERIA_ID_MEASFILTERFREQ, st.FilterFrequency);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
      {
	    csc::SignalID sigrefID  = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
        double freq  = iter.GetNewDoubleValue(CRITERIA_ID_MEASFILTERFREQ);

        utl_IPinML ipins(iter.GetIPinML());
        pinItr = ipins.Begin();
        utl_IRFloatM1DIter filterFrequencyIter (filterFreq, pinItr);
        const double  &filterTimeConst(*filterFrequencyIter);

        try
        {
            if (instrument != NULL)
                instrument->setMeasFilter(sigrefID, filterTimeConst);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_MEASURE_FILTER_FREQUENCY), FloatS(freq))

      }
  }
}


void DPS16_PR_MEASURE_SETUP::measureAvgSamples(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
    utl_IPinMLIter 		 pinItr;
    CSCInstrumentType 	*instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
    MEASURE_METHOD const measMethod(DPS16PRMeasureMethod->GetCache());
    VI_MEASURE_TYPE      measType =
    	(st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
         st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? VI_MEASURE_I: VI_MEASURE_V;
	VI_MEASURE_MODE 	measMode =
	    (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
    	 st.Task == UTL_VI_MEASURE_IAVERAGE_TASK) ? VI_MEASURE_AVERAGE: VI_MEASURE_SAMPLES;

  	// Setup the serializer:
    UTL_SERIALIZER serializer (pins,
    	(measType == VI_MEASURE_V) ?
        	((measMode == VI_MEASURE_AVERAGE) ?
            	MeasureVAverageCriteria: MeasureVSamplesCriteria):
        	((measMode == VI_MEASURE_AVERAGE) ?
            	MeasureIAverageCriteria: MeasureISamplesCriteria));
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
    {
	    csc::SignalID sigrefID    = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
        double actMeasRange       = iter.GetOldDoubleValue(CRITERIA_ID_MEASRANGE);
        unsigned measSamples  	  = iter.GetOldUnsignedValue(CRITERIA_ID_MEASSAMPLES);
        double measDelay          = iter.GetOldDoubleValue(CRITERIA_ID_MEASDELAY);
        double configI            = iter.GetOldDoubleValue(CRITERIA_ID_CONFIGI);
        unsigned gangMultiplier   = (unsigned)(configI / MAX_CURRENT);

		// Since there are two lower-level routines - one for broadcasting and
        // another for execution per pi&site, we will call each in the corresponding
        // pass of the serializer iterator. The need for the two special low-level
        // routines comes from the fact that the instrument has a broadcasting limitation
        // in some cases.
		// Determine which of the individual measure settings have changed:
        try
        {
            unsigned measFieldModified(0);
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            {
	            utl_IPinML ipins = iter.GetIPinML();
 	           	for (pinItr = ipins.Begin(); !pinItr.End() &&
               		(~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
              		checkCache((*pinItr).GetInstance(),
                 		measType,
                 		measMode,
                 		measFieldModified);

 	           	if (instrument != NULL)
 	           	    setMeasure(instrument, sigrefID, ipins,
 	           	               measType,
 	           	               actMeasRange,
 	           	               measMode,
 	           	               measMethod,
 	           	               measSamples,
 	           	               measDelay,
 	           	               measFieldModified,
 	           	               gangMultiplier);
            }
            else // i.e. when the serializer iterator is iterating pins and sites:
            {
            	utl_PinSRec pin = iter.GetPinSRec();
	            int  instance = pin.GetInstance();
                SITE site = pin.GetSite();
                checkCache(instance,
                	measType,
                	measMode,
                	measFieldModified);

                if (instrument != NULL)
                    setMeasure(instrument, sigrefID, instance, pin, UTL_DMDSites::getDMDSite(site),
                               measType,
                               actMeasRange,
                               measMode,
                               measSamples,
                               measDelay,
                               measFieldModified,
                               gangMultiplier);
            }

        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
    }
}


//-----------------------------------------------------------------------------------------------------
//-------------------------       class DPS16_PR_READ_MEASURE_AVERAGE   --------------------------------
//-----------------------------------------------------------------------------------------------------

void DPS16_PR_READ_MEASURE_AVERAGE::Read(utl_IPinML const &pins, FloatM1D &results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_READ_MEASURE_AVERAGE::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
      results = GetInitValue();
      return;
  }
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter   resultItr(results, pinItr);

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      int inst = (*pinItr).GetInstance();
      VI_MEASURE_MODE const measMode(DPS16PRMeasureMode->GetCache(inst));
      VI_MEASURE_TYPE const measType(DPS16PRMeasureType->GetCache(inst));
      unsigned int const sample(DPS16PRMeasureSamples->GetCache(inst));
      unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        if (measMode == VI_MEASURE_AVERAGE) {
          *resultItr = instrument->getMeasData(sigrefID, dmdSite);
        } else {
          MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
          if (measSampleItr != measuredSampleMap.end()) {
            MeasuredSamples const &measuredSamples(measSampleItr->second);
            double sum(0.0);
            MeasuredSamples::const_iterator itr(measuredSamples.begin());
            MeasuredSamples::const_iterator end(measuredSamples.end());
            for ( ; itr != end; ++itr)
              sum += *itr;
            *resultItr = sum / measuredSamples.size();

          }
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site, results)
    }//pinItr
  }//site
}//read

//-----------------------------------------------------------------------------------------------------
//-------------------------       class DPS16_PR_READ_MEASURE_SAMPLES   --------------------------------
//-----------------------------------------------------------------------------------------------------

void DPS16_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_READ_MEASURE_SAMPLES::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr;

  int const totalDataSize(results.GetSize(1));

{ UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);

    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int const pinIdx((*pinItr).GetPinIndex());
      int inst = (*pinItr).GetInstance();
      VI_MEASURE_MODE const measMode(DPS16PRMeasureMode->GetCache(inst));
      VI_MEASURE_TYPE const measType(DPS16PRMeasureType->GetCache(inst));
      unsigned int const sample(DPS16PRMeasureSamples->GetCache(inst));
      unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);
      double const &invalid(DPS16PRMeasureInvalid->GetCache(inst));

      if (measSamples > totalDataSize) {
        std::stringstream msg;
        msg << "The array data size (" << totalDataSize
            << ") allocated for FloatM2D is smaller than the actual measure samples ("
            << measSamples << ").";

        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          msg.str().c_str(),
          site,
          UTL_VOID,
          __FILE__,
          __LINE__);
        return;
      }

      double *resultPtr, *resultEnd;
      FloatS2DRef tmpRef = results[site];
      tmpRef.GetPointers(resultPtr, resultEnd);
      resultPtr += (pinIdx * measSamples);

      int idx(0);
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        if (instrument != NULL) {
            double measuredValue;
            if (measMode == VI_MEASURE_AVERAGE) {
                measuredValue = instrument->getMeasData(sigrefID, dmdSite);
            }

            if (measMode == VI_MEASURE_AVERAGE) {
                // measSamples is always 1 for the measure mode = measure average
                for ( ; idx < measSamples; ++idx)
                    resultPtr[idx] = measuredValue;
            } else {
                int const inst((*pinItr).GetInstance());
                MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
                if (measSampleItr != measuredSampleMap.end()) {
                    MeasuredSamples const &measuredSamples(measSampleItr->second);
                    MeasuredSamples::const_iterator valueItr(measuredSamples.begin());
                    MeasuredSamples::const_iterator valueEnd(measuredSamples.end());
                    for ( ; valueItr != valueEnd && idx < measSamples; ++idx, ++valueItr)
                        resultPtr[idx] = *valueItr;
                }
            }
        }
        for ( ; idx < totalDataSize; ++idx) // padded with invalid measured value
          resultPtr[idx] = invalid;
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    }//pinItr
  }//site
}
}

//-----------------------------------------------------------------------------------------------------
//------------------------         class DPS16_PR_READ_MEASURE_COUNT      ------------------------------
//-----------------------------------------------------------------------------------------------------

void DPS16_PR_READ_MEASURE_COUNT::Read(utl_IPinML const &pins, UnsignedM1D &results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_READ_MEASURE_COUNT::Read", __FILE__, __LINE__, "M1D");
#endif

  utl_IPinMLIter   		piter;
  utl_IRWUnsignedM1DIter	resultsIter( results,	piter );

  for( piter = pins.Begin() ; !piter.End() ; piter++ )
  {
    int instance = (*piter).GetInstance();

    if (DPS16PRMeasureMode->GetCache(instance) == VI_MEASURE_SAMPLES)
      *resultsIter = DPS16PRMeasureSamples->GetCache( instance );
    else
      *resultsIter = 1;
  }
}


//-----------------------------------------------------------------------------------------------------
//---------------------------                    Bandwidth                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPS16_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	DPS16_PR_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

	bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
  	{
       const UTL_VI_BANDWIDTH_SETUP_STRUCT &st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

       if(st.Task == UTL_VI_BANDWIDTHV_TASK)
	   {
			if (!propMgr->ValidateProperty(VI_PR_COMPENSATIONV_TYPE, pins, st.CompensationType) ||
				!propMgr->ValidateProperty(VI_PR_COMPENSATIONV_CLOAD, pins, st.Load))
				return false;
	   }

		return true;
	}

	bool Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const
  	{
		if(DEBUG_FLAG) printf("VI_PR_BANDWIDTHV_SETUP Validate hdw type \n ");
        const UTL_VI_BANDWIDTH_SETUP_STRUCT &st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

	    if(st.Task == UTL_VI_BANDWIDTHV_TASK)
	    {
			if (!DPS16PRCompensationVType->Validate(hw_type, st.CompensationType[pin_index]) ||
				!DPS16PRCompensationVCLoad->Validate(hw_type, st.Load[pin_index]))
				return false;
		}

		return true;
	}

	void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
  	{
		if(DEBUG_FLAG) printf("VI_PR_BANDWIDTHV_SETUP Write  \n ");
		const UTL_VI_BANDWIDTH_SETUP_STRUCT &st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

		switch (st.Task)
		{
		case  UTL_VI_BANDWIDTHV_TASK:
			DPS16PRCompensationVCLoad->SetCache(pins, st.Load);
		}//switch
	}

};


//-----------------------------------------------------------------------------------------------------
//----------------------------                    Rails                  -----------------------------
//-----------------------------------------------------------------------------------------------------

//not supported by ovi but no fault will be set
class DPS16_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
  DPS16_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
  bool Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const;
  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
};


bool DPS16_PR_RAILSV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
   return true;
}

bool DPS16_PR_RAILSV_SETUP::Validate(int hw_type, int pin_index, UTL_GENERIC_STRUCT const &value) const
{
   return true;
}

void DPS16_PR_RAILSV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_RAILSV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

	UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
	if (val.Task == UTL_AUTO_RAILS_TASK) {
	  UTL_ReportError(
	    UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "EnableAutoRails is not supported for DPS16.",
	    NO_SITES,
	    UTL_VOID,
	    __FILE__,
	    __LINE__);
	  return;
	}
}


//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Clear                    ---------------------
//---------------------------       Not supported, but no fault will be set       ---------------------
//-----------------------------------------------------------------------------------------------------
class DPS16_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:
  DPS16_PR_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
  void Write(utl_IPinML const &pins, int const &value);
};

void DPS16_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_MEASURE_CLEAR::Write", __FILE__, __LINE__, "M1D");
#endif

  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    MeasuredSamples &measuredSamples(measuredSampleMap[inst]);
    measuredSamples.clear();
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Init                    ----------------------
//-----------------------------------------------------------------------------------------------------
class DPS16_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
  enum MeasureInitializeCriteria
   {
      CRITERIA_ID_MEASIRANGE,       // new value for actIRange value
	  CRITERIA_ID_MEASVRANGE,       // new value for actVRange value
      CRITERIA_ID_MEASSAMPLES,      // new value for measSample value
      CRITERIA_ID_MEASDELAY,        // new value for measDelay value
      CRITERIA_ID_FILTERFREQ,       // new value for measFilterFreq value
      CRITERIA_ID_INVALID,          // new value for invalidValue value
   };

  UTL_SERIALIZE_CRITERIA MeasureInitCriteria;

  DPS16_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) //{}
  {
    // Configure the serialization criteria for MeasureSetup
    MeasureInitCriteria.AddDouble   (CRITERIA_ID_MEASIRANGE,  UTL_CRITERION_CONSTANT, DPS16PRMeasureIRange, DPS16_IRANGE_2A);
    MeasureInitCriteria.AddDouble   (CRITERIA_ID_MEASVRANGE,  UTL_CRITERION_CONSTANT, DPS16PRMeasureVRange, DPS16_MEAS_8V_RANGE);
    MeasureInitCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_CONSTANT, DPS16PRMeasureSamples, 1);
    MeasureInitCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_CONSTANT, DPS16PRMeasureDelay, DPS16_SAMPLE_INTERVAL_MIN);
    MeasureInitCriteria.AddDouble   (CRITERIA_ID_FILTERFREQ,  UTL_CRITERION_CONSTANT, DPS16PRMeasureFilterFreq, 1990.0);
    MeasureInitCriteria.AddDouble   (CRITERIA_ID_INVALID,     UTL_CRITERION_CONSTANT, DPS16PRMeasureInvalid, UTL_FAIL_VALUE);
  }
  void Write(utl_IPinML const &pins, int const &value);
};


void DPS16_PR_MEASURE_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter   pinItr;

    // TURNING MeasureInitCriteria for DPS16_PR_MEASURE_INITIALIZE::Write
  { // This block ensures that the serializer is destructed and everything gets cleaned up
    UTL_SERIALIZER serializer (pins, MeasureInitCriteria);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigrefID    = iter.GetSignalID( VI_DPS16_DRIVER::GetHardwareType() );
        double measIRange         = iter.GetNewDoubleValue(CRITERIA_ID_MEASIRANGE);
        double measVRange         = iter.GetNewDoubleValue(CRITERIA_ID_MEASVRANGE);
        unsigned int measSamples  = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLES);
        double measDelay          = iter.GetNewDoubleValue(CRITERIA_ID_MEASDELAY);
        double filterFreq         = iter.GetNewDoubleValue(CRITERIA_ID_FILTERFREQ);

        try
        {
            if (instrument != NULL) {
                if (fabs(measVRange - DPS16_MEAS_8V_RANGE) > DPS16_DATA_TOLERANCE) {
                    utl_IPinML ipins = iter.GetIPinML();
                    UTL_DMDSites sites(instrument);
                    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
                        for (pinItr = ipins.Begin(site); !pinItr.End(); ++pinItr)
                            instrument->setMeasVRange(UTL_DMDGetSignalID(*pinItr), DPS16_MEAS_8V_RANGE);
                }
                if (fabs(measIRange - DPS16_IRANGE_2A) > DPS16_DATA_TOLERANCE)
                    instrument->setIRange(sigrefID, DPS16_IRANGE_2A);
                if (fabs(measDelay - DPS16_SAMPLE_INTERVAL_MIN) > DPS16_DATA_TOLERANCE || measSamples != 1)
                    instrument->setMeasParam(sigrefID, 0, DPS16_DELAY_MIN, DPS16_SAMPLE_INTERVAL_MIN, 1);
                if (fabs(filterFreq - 1990.0) > DPS16_DATA_TOLERANCE)
                    instrument->setMeasFilter(sigrefID, DPS16_MED_FILTER);
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(value))
      }
  }

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      const int inst((*pinItr).GetInstance());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(DPS16PRConfigI->GetCache(inst) / MAX_CURRENT)));
      DPS16PRMeasureIRange->SetCache (inst, DPS16_IRANGE_2A * gangMultiplier);
    }
}


//-----------------------------------------------------------------------------------------------------
//---------------------------                   DPS16 Init                    ---------------------------
//-----------------------------------------------------------------------------------------------------
class DPS16_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
  DPS16_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

  void Write(utl_IPinML const &pins, int const &value);
};

void DPS16_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DPS16_PR_INITIALIZE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_DPS16_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter   piter;

  UTL_DMDSites sites(instrument);
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate pins for a site
    for (piter = pins.Begin(site); !piter.End(); ++piter) {
      int instance = (*piter).GetInstance();
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(DPS16PRConfigI->GetCache((*piter).GetInstance()) / MAX_CURRENT)));
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));

      DPS16PRSwitchMode->SetCache (instance, VI_SWITCH_HOT);
      DPS16PRVRange->SetCache (instance, DPS16_VFORCE_RANGE );
      DPS16PRIClampMin->SetCache (instance, 0.0 );
      DPS16PRMeasureInvalid->SetCache (instance, UTL_FAIL_VALUE );
      DPS16PRHSConnectMode->SetCache (instance, VI_MODE_REMOTE);
      DPS16PRLSConnectMode->SetCache (instance, VI_MODE_REMOTE);
      DPS16PRConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);
      DPS16PRMeasureType->SetCache(instance, VI_MEASURE_I);
      DPS16PRMeasureMode->SetCache(instance, VI_MEASURE_AVERAGE);
      int channel = (*piter).GetBoardChannel();

      try {
        if (instrument != NULL) {
            instrument->disConnectOutPut(sigrefID);
            instrument->setVForce(sigrefID, DPS16_VFORCE_MAX, 0.0);
            instrument->setIClamp(sigrefID, DPS16_ICLAMP_MAX, DPS16_ICLAMP_MIN * gangMultiplier);
            instrument->setMeasVRange(sigrefID, DPS16_MEAS_8V_RANGE); // already inside the site and pin loops
            instrument->setIRange(sigrefID, DPS16_IRANGE_2MA);
            instrument->setMeasParam(sigrefID, 0, DPS16_DELAY_MIN, DPS16_SAMPLE_INTERVAL_MIN, 1);
            instrument->setMeasFilter(sigrefID, DPS16_MED_FILTER);
            instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_CURRENT);
        }
        DPS16PRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
        DPS16PRVForce->SetCache (instance, 0.0 );
        DPS16PRGateState->SetCache (instance, VI_GATE_OFF_LOZ );
        DPS16PRIClampMax->SetCache (instance, DPS16_ICLAMP_MIN * gangMultiplier);
        DPS16PRMeasureType->SetCache(instance, VI_MEASURE_I);
        DPS16PRMeasureVRange->SetCache (instance, DPS16_MEAS_8V_RANGE );
        DPS16PRMeasureIRange->SetCache (instance, DPS16_IRANGE_2MA * gangMultiplier);
        DPS16PRMeasureSamples->SetCache (instance, 1 );
        DPS16PRMeasureDelay->SetCache (instance, DPS16_SAMPLE_INTERVAL_MIN );
        DPS16PRMeasureFilterFreq->SetCache(instance, 1990.0);

      }
      UTL_DMD_HANDLE_EXCEPTIONS(*piter,
        propMgr->GetPropertyName(VI_PR_INITIALIZE), IntS(value))
    }
  }
}

class DPS16_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
{
public:
  DPS16_PR_CLEAR_INSTRUMENT_PTR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
  void Write (const utl_IPinML& pins, const int& value)
  {
    VI_DPS16_DRIVER::ClearInstrumentPtr();
  }
};


void VI_DPS16_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("DMD") && testerType.compare("PHX")))
    return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc(new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_DMD_HWTYPE_DPS16, MAX_CHANNELS_PER_BOARD_DPS16, 1, 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN));
    rsrc->SetMaxSite(256);	// DPS16 limited to 256 sites by DMD service layer software

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.Revision   	 = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    if (!testerType.compare("DMD")) { // DMD tester
      boardInfo.BoardName 	 = "DMD_DPS16";
      boardInfo.PartNumber 	 = "672-6136";
    }
    else if (!testerType.compare("PHX")) { // PHX tester
      boardInfo.BoardName 	 = "PHX_DPS16";
      boardInfo.PartNumber 	 = "982-6136";
    }
    rsrc->AddHardwareType(hwType, boardInfo);

    std::vector<std::string> dps16Prefixes;
    dps16Prefixes.push_back("VI");
    rsrc->SetPrefixes(dps16Prefixes);

    RegisterResource(rsrc);
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DPS16);

  // Register properties here.
//new properties for the performance fixes
	//new structures
  RegisterProperty(new DPS16_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_CACHE_ONLY));
	RegisterProperty(new DPS16_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, UTL_PROPERTY_WRITE_ONLY));

	//--------Config/ Connect
	RegisterProperty(DPS16PRConfigI = new DPS16_PR_CONFIG_I(VI_PR_CONFIG_I, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
	RegisterProperty(DPS16PRConfigV = new DPS16_PR_CONFIG_V(VI_PR_CONFIG_V, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRConfigMode = new DPS16_PR_CONFIG_MODE(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY));

	RegisterProperty(DPS16PRConnectPath = new DPS16_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket)); // no constant constraints
	RegisterProperty(DPS16PRHSConnectMode = new DPS16_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRLSConnectMode = new DPS16_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRSwitchMode = new DPS16_PR_SWITCH_MODE(VI_PR_SWITCH_MODE, UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRConnectSetup = new DPS16_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY));
	RegisterProperty(new DPS16_PR_SURETEST_SUPPORT(VI_PR_SURETEST_SUPPORT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE)));

	//---------Force
	RegisterProperty(DPS16PRForceType = new DPS16_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRVForce = new DPS16_PR_VFORCE(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRVRange = new DPS16_PR_VFORCE_RANGE(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRIClampMin = new DPS16_PR_ICLAMP_MIN(VI_PR_ICLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRIClampMax = new DPS16_PR_ICLAMP_MAX(VI_PR_ICLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
//	RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, 0));
	RegisterProperty(DPS16PRGateState = new DPS16_PR_GATE_STATE(VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_VCLAMP_MIN(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_VCLAMP_MAX(VI_PR_VCLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRVForceSetup = new DPS16_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new DPS16_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, UTL_PROPERTY_WRITE_ONLY));

	//---------Ripple

	//--------Bandwith
	RegisterProperty(new DPS16_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty(DPS16PRCompensationVCLoad = new DPS16_PR_COMPENSATIONV_CLOAD(VI_PR_COMPENSATIONV_CLOAD, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRCompensationVType = new DPS16_PR_COMPENSATIONV_TYPE(VI_PR_COMPENSATIONV_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ /*| UTL_PROPERTY_WITHOUT_VALIDATE*/), maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY));


	//------------Misc
	RegisterProperty(DPS16PRTimeout = new DPS16_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY));
	RegisterProperty(new DPS16_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, false));
	RegisterProperty(new DPS16_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, false));
	RegisterProperty(new DPS16_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 1.0));
	RegisterProperty(new DPS16_PR_VRAIL_MAX(VI_PR_VRAIL_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, 6.0));
	RegisterProperty(new DPS16_PR_VRAIL_MIN(VI_PR_VRAIL_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, 0.0));
	RegisterProperty(new DPS16_PR_ACCURACY(VI_PR_ACCURACY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));

	//------------Measure
	RegisterProperty(DPS16PRMeasureInvalid = new DPS16_PR_INVALID_MEASURE_VALUE(VI_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureVRange = new DPS16_PR_MEASURE_VRANGE(VI_PR_MEASURE_VRANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureIRange = new DPS16_PR_MEASURE_IRANGE(VI_PR_MEASURE_IRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureSamples = new DPS16_PR_MEASURE_SAMPLES(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureDelay = new DPS16_PR_MEASURE_DELAY(VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureFilterType = new DPS16_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureFilterFreq = new DPS16_PR_MEASURE_FILTER_FREQUENCY(VI_PR_MEASURE_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureMethod = new DPS16_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY));

	RegisterProperty(new DPS16_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty(new DPS16_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

	RegisterProperty(DPS16PRMeasureType = new DPS16_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
	RegisterProperty(DPS16PRMeasureMode = new DPS16_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));

	RegisterProperty(new DPS16_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, UTL_PROPERTY_READ_ONLY, maxResourcesPerBucket));
	RegisterProperty(new DPS16_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE))); // cannot have cache
	RegisterProperty(new DPS16_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, UTL_PROPERTY_READ_ONLY, maxResourcesPerBucket));
    RegisterProperty(new DPS16_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY));

	RegisterProperty(new DPS16_PR_INITIALIZE(VI_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty(new DPS16_PR_CLEAR_INSTRUMENT_PTR(VI_PR_CLEAR_INSTRUMENT_PTR, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

//GDT Properties
//GDT?    RegisterProperty (new MEASURED_TYPE_PM1D        (VI_PR_MEASURED_MODE_PM1D,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_DIFFV_PM1D       (VI_PR_MEASURED_DIFFV_PM1D,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_V_PM1D           (VI_PR_MEASURED_V_PM1D,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_I_PM1D           (VI_PR_MEASURED_I_PM1D,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

//GDT?    RegisterProperty (new MEASURED_READ_PM1D        (VI_PR_MEASURED_READ_PM1D,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new VMEASURED_RANGE_PM1D      (VI_PR_VMEASURED_RANGE_PM1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new IMEASURED_RANGE_PM1D      (VI_PR_IMEASURED_RANGE_PM1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_SAMPLES_PM1D     (VI_PR_MEASURED_SAMPLES_PM1D,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_PERIOD_PM1D      (VI_PR_MEASURED_PERIOD_PM1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
//    propMgr = ::driverInstance->GetPropertyManager();

    RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
    RegisterProperty(new DPS16_PIN_TYPE_INTERPRETER(this, hwType, maxResourcesPerBucket));
    RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));

    // DeviceSetup intialization should be done after all other properties are registed.
    initDeviceSetup(maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());


    //	RegisterGDTPanel( hwType, VI_GDT_PANEL_MAIN, "GDT_DPS16_Link", "dps16.xml", "DPS16" );
    //
    //  register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument( new DPS16_GDT_Instrument( hwType ) );
}

void VI_DPS16_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty())
    return; // no tester type found
  boardName += '_';
  boardName += UTL_DMD_HWTYPE_DPS16;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCInstrumentType *VI_DPS16_DRIVER::GetInstrumentPtr()
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

void VI_DPS16_DRIVER::initPropertyCachesForGang()
{
  GangMultiplierMap::iterator itr(gangMultiplierMap.begin());
  GangMultiplierMap::iterator end(gangMultiplierMap.end());
  for ( ; itr != end; ++itr) {
    int const inst(itr->first);
    unsigned int const gangMultiplier(itr->second);
    DPS16PRIClampMax->SetCache(inst, gangMultiplier * DPS16_ICLAMP_MIN);
    DPS16PRMeasureIRange->SetCache(inst, gangMultiplier * DPS16_IRANGE_2MA);
  }
}

void VI_DPS16_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // Changes to the adapterboard (which trigger the event UTL_DRIVER_EVENT_PROGRAM_PINMAP
  // rebuild the instruments, so void our cached pointer.
  if (event == UTL_DRIVER_EVENT_PROGRAM_PINMAP) {
     m_instrument = NULL;
     return;
  }

  // Get DMD DPS16 Instrument for all pins (or pin independent)
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType *instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

  if (!instrument)
    return; // resources not used (not created): nothing to do

  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP: // handled above
	break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx) && GetProperty(idx)->GetID() != VI_PR_CONFIG_I)
        GetProperty(idx)->InitializeCache();
    initPropertyCachesForGang();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    // initialize property cache to match the hardware
    // Connect
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    GetProperty(VI_PR_HS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_LS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
    GetProperty(VI_PR_GATE_STATE)->InitializeCache();
    // Force/Clamp
    GetProperty(VI_PR_FORCE_TYPE)->InitializeCache();
    GetProperty(VI_PR_VFORCE)->InitializeCache();
    GetProperty(VI_PR_VFORCE_RANGE)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MIN)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MAX)->InitializeCache();
    // Measure
    GetProperty(VI_PR_MEASURE_IRANGE)->InitializeCache();
    // re-initialize iclamp/irange for game channels
    initPropertyCachesForGang();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // initialize property cache to match the hardware
    // Connect
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
    // Force/Clamp
    GetProperty(VI_PR_FORCE_TYPE)->InitializeCache();
    GetProperty(VI_PR_VFORCE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_IRANGE)->InitializeCache();
    // re-initialize iclamp/irange for game channels
    initPropertyCachesForGang();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dps16_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new VI_DPS16_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}
