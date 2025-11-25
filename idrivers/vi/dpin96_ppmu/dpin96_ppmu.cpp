//////////////////////////////////////////////////////
// PPMU driver for DPIN96 on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // #include <UnisonDriver.h>
#include "services/CPateRegDef.h"
   #include <stdint.h>  //contains declaration for uint64_t
#include "dpin96_ppmu.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTLConnectionManager.h"

#include "Profiler/Region_Timer.hxx"
#include "idTranslations.h"
#include "boost/array.hpp"

//#define DP96_RLOAD_DEBUG
//#define DP96_PPMU_DEBUG

UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

#define DEBUG_FLAG false
static double ADC_CONNECT_DELAY = 0.0002;
static double ADC_MEASURE_DELAY = 0.0002;
static double POST_ADC_SETUP_DELAY = 10e-6;

const double MIN_TIMEOUT(0.0);
const double MAX_TIMEOUT(120.0);
const double DEFAULT_TIMEOUT(1.0);

using namespace std;

namespace CSCDPIN96TypeUtil
{
    extern bool getIRangeFromRlv(const double rlv, double &irange);
}

double getDelayTime( double iRange );
double getDelayTime( int instance );

namespace {
	UTL_DRIVER *driverInstance = NULL;
	UTL_PROPERTY_MANAGER *propMgr = NULL;
	csc::teInstrumentType const DMD_TYPE = csc::keInstrumentType_DPin96;

	bool		g_bStart = true;		// Flag for determaining of Read measure method
	FloatM1D	g_aResults1D;				// Measurment resaults
	FloatM2D	g_aResults2D;				// Measurment resaults

	struct ADCSetup
	{
		int	nSite;
		int 	nSamples;
		double 	fDelay;
		double	fRange;
		double 	fForce;
		double	fInvalid;

		ADCSetup( int _nSite, int _nSamples, double _fDelay, double _fRange, double _fForce, double	_fInvalid) :
		         nSite(_nSite), nSamples(_nSamples), fDelay(_fDelay), fRange(_fRange), fForce(_fForce), fInvalid(_fInvalid)
		{
		}

		ADCSetup( double _fRange, double _fForce, double _fInvalid) :
		         fRange(_fRange), fForce(_fForce), fInvalid(_fInvalid)
		{
		}

		ADCSetup(){}
	};


	// getActualVrange
	//
	// Returns a descrete range that represents the voltage range being programmed from the
	// perspective of the hardware (Venus chipset VR1 of 8V or VR2 of 16V). These are the
	// range value to use for calls to the Diamond service layer (e.g., instrument object)
	// This version uses a range value to select the range.

	double getActualVrange(double rangeval )
	{
	    // check valid range.
	    // Voltage ranges: 8.0V (VR1), 16.0V (VR2)
	    if( (DPIN96_PPMU_VRANGE_8V_MIN <= rangeval) && (rangeval <= DPIN96_PPMU_VRANGE_8V_MAX) ) {
	        // VR1 8.0V range
	        return DPIN96_VRANGE_8V;   // Must be programmed to DPIN96 range expected by service layer (Venus range)
	    }
	    else {
	        // VR2 16.0V range
	        return DPIN96_VRANGE_16V;  // Must be programmed to DPIN96 range expected by service layer (Venus range)
	    }
	}


	// getActualVrange
	//
	// Returns a descrete range that represents the voltage range being programmed from the
	// perspective of the hardware (Venus chipset VR1 of 8V or VR2 of 16V). These are the
	// range value to use for calls to the Diamond service layer (e.g., instrument object)
	// This version use the min and max values to select the range.

	double getActualVrange( double minVal, double maxVal )
	{
	    if( minVal > maxVal )
	        return 0.0;

	    // check valid range.
	    // Voltage ranges: 8.0V (VR1), 16.0V (VR2)
	    if( (DPIN96_PPMU_VRANGE_8V_MIN <= minVal) && (maxVal <= DPIN96_PPMU_VRANGE_8V_MAX) ) {
	        // VR0 8.0V range
	        return DPIN96_VRANGE_8V;   // Must be programmed to DPIN96 range expected by service layer (Venus range)
	    }
	    else
	    {
	        // VR0 16.0V range
	        return DPIN96_VRANGE_16V;  // Must be programmed to DPIN96 range expected by service layer (Venus range)
	    }
	}


	// getCacheVRange
	//
	// Returns a descrete range value that represents the voltage range being programmed for the
	// DPIN96 Instrument per the Diamond specification (either 8V or 12V). These are the values
	// that are stored in the cache.

	double getCacheVRange(double rangeval )
	{
	    // check valid range.
	    // Voltage ranges: 8.0(VR1), 16.0(VR2)
	    if( (DPIN96_PPMU_VRANGE_8V_MIN <= rangeval) && (rangeval <= DPIN96_PPMU_VRANGE_8V_MAX) ) {
	        // VR1 8.0V range
	        return DPIN96_PPMU_VRANGE_8V;     // Must be programmed to spec (cache) range of DPIN96
	    }
	    else {//if( ( - DPIN96_PPMU_VRANGE_12V ) <= rangeval && rangeval <= DPIN96_PPMU_VRANGE_12V ) {
	        // VR1 12.0V range
	        return DPIN96_PPMU_VRANGE_12V;   // Must be programmed to value spec (cache) range of DPIN96
	    }
	}

	// getActualIRange
	//
	// Returns a descrete range that represents a current range of the DPIN96 Instrument. The current range
	// returned is suitable for saving to the software caches or for using to program the diamond service
	// layer.

	double getActualIRange(double rangeval )
	{
	    // check valid range.
	    // Current ranges: 2uA, 8uA, 32uA, 128uA, 512uA, 2mA, 8mA, 32mA
		if( (DPIN96_IRANGE_2UA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_2UA_MAX) ) {
	        // IR0 2.0uA range
	        return DPIN96_IRANGE_2UA;
	    }
		else if( (DPIN96_IRANGE_8UA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_8UA_MAX) ) {
	        // IR1 8.0uA range
	        return DPIN96_IRANGE_8UA;
	    }
		else if( (DPIN96_IRANGE_32UA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_32UA_MAX) ) {
	        // IR2 32.0uA range
	        return DPIN96_IRANGE_32UA;
	    }
		else if( (DPIN96_IRANGE_128UA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_128UA_MAX) ) {
	        // IR3 128.0uA range
	        return DPIN96_IRANGE_128UA;
	    }
	    else if( (DPIN96_IRANGE_512UA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_512UA_MAX) ) {
	        // IR4 512.0uA range
	        return DPIN96_IRANGE_512UA;
	    }
	    else if( (DPIN96_IRANGE_2MA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_2MA_MAX) ) {
	        // IR5 2.0mA range
	        return DPIN96_IRANGE_2MA;
	    }
	    else if( (DPIN96_IRANGE_8MA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_8MA_MAX) ) {
	        // IR6 8.0mA range
	        return DPIN96_IRANGE_8MA;
	    }
	    else { //if( (DPIN96_IRANGE_32MA_MIN <= rangeval) && (rangeval <= DPIN96_IRANGE_32MA_MAX) ) {
	        // IR7 32.0mA range
	        return DPIN96_IRANGE_32MA;
	    }
	}
}
//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Config
//
class DPIN96_PPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>{
public:
	DPIN96_PPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_CONFIG_CONTINUOUS )
	{
    		AddConstraint(VI_CONFIG_CONTINUOUS);
    		AddConstraint(VI_CONFIG_PULSED);
	}
};

class DPIN96_PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	DPIN96_PPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxResourcesPerBucket, DPIN96_PPMU_VRANGE_12V_MAX ) {}
	void GetConstraints (double& min, double& max) const
	{
		min = DPIN96_PPMU_VRANGE_12V_MIN;
		max = DPIN96_PPMU_VRANGE_12V_MAX;
	}
};

class DPIN96_PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	DPIN96_PPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, DPIN96_IRANGE_32MA_MAX ) {}
    void GetConstraints (double& min, double& max) const
    {
    	min = DPIN96_IRANGE_32MA_MIN;
    	max = DPIN96_IRANGE_32MA_MAX;
    }
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Connect
//

class DPIN96_PPMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>{
public:
    DPIN96_PPMU_PR_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_DISCONNECTED)
	{
		AddConstraint(UTL::VI_TO_DUT);
		AddConstraint(UTL::VI_DISCONNECTED);
	}
};

class DPIN96_PPMU_PR_HSCONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>{
public:
    DPIN96_PPMU_PR_HSCONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_MODE_LOCAL)
	{
		AddConstraint( UTL::VI_MODE_LOCAL );
		AddConstraint( UTL::VI_MODE_REMOTE );	// Not supported by DPIN96_PPMU
	}
};

class DPIN96_PPMU_PR_LSCONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>{
public:
    DPIN96_PPMU_PR_LSCONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
		: UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_MODE_LOCAL)
	{
		AddConstraint( UTL::VI_MODE_LOCAL );
		AddConstraint( UTL::VI_MODE_REMOTE );	// Not supported by DPIN96_PPMU
	}
};

class DPIN96_PPMU_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>{
public:
	DPIN96_PPMU_PR_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_SWITCH_HOT)
	{
		AddConstraint( UTL::VI_SWITCH_AUTO );	// Not supported by DPIN96_PPMU
		AddConstraint( UTL::VI_SWITCH_HOT );
	}

	void Write (const utl_IPinML& pins, const VISwitchModeM1D& value)
  	{
		// NoOp: Not supported by DPIN96_PPMU
	}
};

class DPIN96_PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
public:
	DPIN96_PPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_GATE_ON )
	{
		AddConstraint( UTL::VI_GATE_ON );
		AddConstraint( UTL::VI_GATE_OFF_LOZ );
		//AddConstraint(VI_GATE_OFF_HIZ); Not valid for dpin96_ppmu
	}

	void Write (const utl_IPinML& pins, const VIGateStateM1D& value)
  	{
		// NoOp: Not supported by DPIN96_PPMU
	}
};

//-------------------------------------------------------------------------------
// DPIN96_PR_CONNECT_STATE_ABUS
//-------------------------------------------------------------------------------
class DPIN96_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    DPIN96_PR_CONNECT_STATE_ABUS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
    {
      // add valid connection paths: ABUS, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

//-------------------------------------------------------------------------------
// Clamps
//-------------------------------------------------------------------------------
// FORCE V should restore V clamp, if FORCE V disables it.
// This cache will be true if V clamp should be restored, false otherwise.
class DPIN96_VCLAMP_DISABLED_BY_FORCE_V: public UTL_PROPERTY_BOOL_PM1D
{
public:

	DPIN96_VCLAMP_DISABLED_BY_FORCE_V(int maxChannels) :
            UTL_PROPERTY_BOOL_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, false)
    {
    }
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Force
//

class DPIN96_PPMU_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_PPMU_PR_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,  0.0) {}
    void GetConstraints (double& min, double& max) const
    {
		min = DPIN96_PPMU_VRANGE_12V_MIN;
		max = DPIN96_PPMU_VRANGE_12V_MAX;
	}
};


class DPIN96_PPMU_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,   0.0) {}
    void GetConstraints (double& min, double& max) const
    {
    	min = DPIN96_IRANGE_32MA_MIN;
    	max = DPIN96_IRANGE_32MA_MAX;
    }
};

class DPIN96_PPMU_PR_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,  DPIN96_PPMU_VRANGE_DFLT ) {}
    //
    // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
    // to encompass both the VFORCE and VCLAMP ranges.
    //
    void GetConstraints (double& min, double& max) const
    {
		min = std::min(DPIN96_PPMU_VRANGE_12V_MIN, DPIN96_PPMU_VCLAMP_MIN); // Use looser of VFORCE and VCLAMP min constraint
		max = std::max(DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VCLAMP_MAX); // Use looser of VFORCE and VCLAMP max constraint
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
            *minIter = DPIN96_PPMU_VRANGE_12V_MIN;
            *maxIter = DPIN96_PPMU_VRANGE_12V_MAX;
        }
    }

    //
    // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
    // to encompass both the VFORCE and VCLAMP ranges.
    //
    void GetConstraints (int hardware_type_id, double& min, double& max) const {
        min = std::min(DPIN96_PPMU_VRANGE_12V_MIN, DPIN96_PPMU_VCLAMP_MIN); // Use looser of VFORCE and VCLAMP min constraint
        max = std::max(DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VCLAMP_MAX); // Use looser of VFORCE and VCLAMP max constraint
    }
    //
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
};

class DPIN96_PPMU_PR_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_PPMU_IRANGE_DFLT) {}
    void GetConstraints (double& min, double& max) const
    {
    	min = DPIN96_IRANGE_32MA_MIN;
    	max = DPIN96_IRANGE_32MA_MAX;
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

};

class DPIN96_PPMU_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_IRANGE_32MA_MIN ) {}
    void GetConstraints (double& min, double& max) const
    {
		min = DPIN96_IRANGE_32MA_MIN;
		max = DPIN96_IRANGE_32MA_MAX;
	}
};

class DPIN96_PPMU_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_IRANGE_32MA_MAX ) {}
    void GetConstraints (double& min, double& max) const
    {
		min = DPIN96_IRANGE_32MA_MIN;
		max = DPIN96_IRANGE_32MA_MAX;
    }
};

class DPIN96_PPMU_PR_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_PPMU_VCLAMP_MIN ) {}
    void GetConstraints (double& min, double& max) const
    {
		min = DPIN96_PPMU_VCLAMP_MIN;
		max = DPIN96_PPMU_VCLAMP_MAX;
	}
};

class DPIN96_PPMU_PR_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,  DPIN96_PPMU_VCLAMP_MAX ) {}
    void GetConstraints (double& min, double& max) const
    {
		min = DPIN96_PPMU_VCLAMP_MIN;
		max = DPIN96_PPMU_VCLAMP_MAX;
    }
};

class DPIN96_PPMU_PR_VCLAMP_ENABLED: public UTL_PROPERTY_BOOL_PM1D
{
public:
	DPIN96_PPMU_PR_VCLAMP_ENABLED ( int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
		: UTL_PROPERTY_BOOL_PM1D (propertyId, usageFlags, maxResourcesPerBucket, false ) {}
};

class DPIN96_PPMU_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>{
public:
	DPIN96_PPMU_PR_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId , usageFlags , maxResourcesPerBucket,  VI_FORCE_R)
        {
            AddConstraint(VI_FORCE_V);
            AddConstraint(VI_FORCE_I);
            AddConstraint(VI_FORCE_R);
        }
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Measure
//

class DPIN96_PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	DPIN96_PPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, UTL_FAIL_VALUE ) {}
	void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX; }
};

class DPIN96_PPMU_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D{
public:
	DPIN96_PPMU_PR_MEASURE_VRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
		: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_PPMU_VRANGE_8V ) {}
	void GetConstraints (double& min, double& max) const
	{
		// SPR fix:: Measure range fix to check 8V to -8V to avoid changes to customer programs
		min = -DPIN96_VRANGE_8V;
		max = DPIN96_VRANGE_8V;
	}
};

class DPIN96_PPMU_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D{
// This property has no cache. It will obtain the value from the force I property.

public:
	DPIN96_PPMU_PR_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
		: UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,   DPIN96_PPMU_IRANGE_DFLT ) {}  // set initial value to max range ?
	void GetConstraints (double& min, double& max) const
	{
    	min = DPIN96_IRANGE_32MA_MIN;
    	max = DPIN96_IRANGE_32MA_MAX;
	}

    void Get (const utl_IPinML& pins, FloatM1D& value);
};

class DPIN96_PPMU_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D{
public:
	DPIN96_PPMU_PR_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxResourcesPerBucket, 1) {}
	// 1024 for measure average case, and 256 for measure samples case
    void GetConstraints (unsigned int & min, unsigned int& max) const { min = 1; max = 1024; }
};

class DPIN96_PPMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>{
public:
	DPIN96_PPMU_PR_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_MEASURE_V)
	{
		AddConstraint(VI_MEASURE_I);
		AddConstraint(VI_MEASURE_V);
	}
};

class DPIN96_PPMU_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D{
public:		// Not supported by DPIN96_PPMU, therefore min, miax values are just given from ovi
	DPIN96_PPMU_PR_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, 0.0 ) {}
    void GetConstraints (double& min, double& max) const { min = 0.0; max = 10.5e-3; }
};

class DPIN96_PPMU_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>{
public:
	DPIN96_PPMU_PR_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_FILTER_BYPASS)
	{
		AddConstraint( VI_FILTER_BYPASS );
		AddConstraint( VI_FILTER_LOW_PASS );
	}
};

class DPIN96_PPMU_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D{
public:	// Not supported by DPIN96_PPMU, therefore min, miax values are just given from ovi
	DPIN96_PPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxResourcesPerBucket, 0.0)  {}
	void GetConstraints (double& min, double& max) const { min = -16.0; max = 16.0; }
};

class DPIN96_PPMU_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>{
public:
	DPIN96_PPMU_PR_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId , 
	          (UTL_PROPERTY_DESCRIPTION) (usageFlags | UTL_PROPERTY_WITH_CONCURRENT_CACHE), 
		  UTL::MEASURE_PARALLEL)
	{
		AddConstraint(UTL::MEASURE_PARALLEL);
		AddConstraint(UTL::MEASURE_SERIAL);
	}
};

class DPIN96_PPMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>{
public:
	DPIN96_PPMU_PR_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_MEASURE_AVERAGE)   //bozo check this default!!!
	{
		AddConstraint(VI_MEASURE_AVERAGE);
		AddConstraint(VI_MEASURE_SAMPLES);
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Default Bandwidth                 --------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:
	DPIN96_PPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

	void Write (const utl_IPinML& pins, const int& value)
  	{
		// NoOp: Not supported by DPIN96_PPMU
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                   Timeout                    ----------------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    DPIN96_PPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_FLOAT_S (propertyId, (UTL_PROPERTY_DESCRIPTION)
	                                     (usageFlags |
					     UTL_PROPERTY_WITH_CONCURRENT_CACHE), DEFAULT_TIMEOUT) {}
    void GetConstraints (double& min, double& max) const { min = MIN_TIMEOUT; max = MAX_TIMEOUT; }

};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Misc                   ---------------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_PPMU_VRANGE_12V_MAX) {}
    void GetConstraints (double& min, double& max) const { min = DPIN96_PPMU_VRANGE_12V_MIN; max = DPIN96_PPMU_VRANGE_12V_MAX; }
};

class DPIN96_PPMU_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D{
public:
    DPIN96_PPMU_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, DPIN96_PPMU_VRANGE_12V_MIN ) {}
    void GetConstraints (double& min, double& max) const { min = DPIN96_PPMU_VRANGE_12V_MIN; max = DPIN96_PPMU_VRANGE_12V_MAX; }
};

class DPIN96_PPMU_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D{
public:
	DPIN96_PPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,   1.0) {}
	void Read (const utl_IPinML& pins, FloatM1D& value)
  	{
		utl_IPinMLIter piter;
		utl_IRWFloatM1DIter viter (value, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
			(*viter) = 1.0;
	}
};

class DPIN96_PPMU_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>{
public:
	DPIN96_PPMU_PR_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>(propertyId , usageFlags , maxResourcesPerBucket, UTL::VI_ACCURACY_HIGH)
        {
        	AddConstraint(UTL::VI_ACCURACY_HIGH);
        	AddConstraint(UTL::VI_ACCURACY_LOW);
        }
	void Write (const utl_IPinML& pins, const VIAccuracyM1D& value)
  	{
		// NoOp: Not supported by DPIN96_PPMU
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Wait                   ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
	DPIN96_PPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, true ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value)
  	{
		utl_IPinMLIter piter;
		utl_IRWBoolM1DIter viter (value, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
			(*viter) = true;
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                WaitForCharge                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
	DPIN96_PPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false ) {}

	void Read (const utl_IPinML& pins, BoolM1D& value)
  	{
		utl_IPinMLIter piter;
		utl_IRWBoolM1DIter viter (value, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
			(*viter) = false;
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                 Alarm status                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_ALARM_STATUS: public   UTL_PROPERTY_STRUCT_PINML       //UTL_PROPERTY_ENUM_PM1D<UTL::VI_ALARMS>
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:
	DPIN96_PPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags )
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}

	void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
  	{
		UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
		utl_IPinMLIter piter;
		utl_IRWIntM1DIter viter ( st.Alarms, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
			(*viter) = UTL::VI_ALARM_NONE;
	}
};


// Config
static DPIN96_PPMU_PR_CONFIG_MODE*		Dpin96PpmuConfigMode		= NULL;
static DPIN96_PPMU_PR_CONFIG_V*			Dpin96PpmuConfigV			= NULL;
static DPIN96_PPMU_PR_CONFIG_I*			Dpin96PpmuConfigI			= NULL;

// connect
static DPIN96_PPMU_PR_CONNECT_PATH*		Dpin96PpmuConnectPath		= NULL;
static DPIN96_PPMU_PR_HSCONNECT_MODE*	Dpin96PpmuHSConnectMode		= NULL;
static DPIN96_PPMU_PR_LSCONNECT_MODE*	Dpin96PpmuLSConnectMode		= NULL;
static DPIN96_PPMU_PR_SWITCH_MODE*		Dpin96PpmuSwitchMode		= NULL;
static DPIN96_PPMU_PR_GATE_STATE*		Dpin96PpmuGateState			= NULL;
static DPIN96_PR_CONNECT_STATE_ABUS* Dpin96ConnectStateABUS = NULL;

//------------------------------------------------------------------------------
static DPIN96_VCLAMP_DISABLED_BY_FORCE_V*    Dpin96PpmuVClampDisabledByForceV      = NULL;

// force
static DPIN96_PPMU_PR_VFORCE*           Dpin96PpmuVForce     		= NULL;
static DPIN96_PPMU_PR_VFORCE_RANGE*     Dpin96PpmuVRange     		= NULL;
static DPIN96_PPMU_PR_IFORCE*           Dpin96PpmuIForce     		= NULL;
static DPIN96_PPMU_PR_IFORCE_RANGE*     Dpin96PpmuIRange     		= NULL;
static DPIN96_PPMU_PR_ICLAMP_MIN*       Dpin96PpmuIClampMin  		= NULL;
static DPIN96_PPMU_PR_ICLAMP_MAX*       Dpin96PpmuIClampMax  		= NULL;
static DPIN96_PPMU_PR_VCLAMP_MIN*       Dpin96PpmuVClampMin  		= NULL;
static DPIN96_PPMU_PR_VCLAMP_MAX*       Dpin96PpmuVClampMax  		= NULL;
static DPIN96_PPMU_PR_VCLAMP_ENABLED*	Dpin96PpmuVClampEnabled  	= NULL;
static DPIN96_PPMU_PR_FORCE_TYPE*		Dpin96PpmuForceType     	= NULL;

// Misc
static DPIN96_PPMU_PR_VRAIL_MAX*		Dpin96PpmuRailMax            = NULL;
static DPIN96_PPMU_PR_VRAIL_MIN*		Dpin96PpmuRailMin            = NULL;

// Measure
static DPIN96_PPMU_PR_INVALID_MEASURE_VALUE* 	Dpin96PpmuMeasureInvalid	= NULL;
static DPIN96_PPMU_PR_MEASURE_VRANGE*			Dpin96PpmuMeasureVRange		= NULL;
static DPIN96_PPMU_PR_MEASURE_IRANGE*			Dpin96PpmuMeasureIRange		= NULL;
static DPIN96_PPMU_PR_MEASURE_SAMPLES*			Dpin96PpmuMeasureSamples	= NULL;
static DPIN96_PPMU_PR_MEASURE_TYPE*				Dpin96PpmuMeasureType		= NULL;
static DPIN96_PPMU_PR_MEASURE_DELAY*			Dpin96PpmuMeasureDelay		= NULL;
static DPIN96_PPMU_PR_MEASURE_FILTER_TYPE*  	Dpin96PpmuMeasureFilterType	= NULL;
static DPIN96_PPMU_PR_MEASURE_FILTER_FREQUENCY* Dpin96PpmuMeasureFilterFreq	= NULL;
static DPIN96_PPMU_PR_MEASURE_METHOD*			Dpin96PpmuMeasureMethod		= NULL;
static DPIN96_PPMU_PR_MEASURE_MODE*				Dpin96PpmuMeasureMode		= NULL;

int PPMU_DPIN96_DRIVER::hwTypeDD1096_32 = 0;
int PPMU_DPIN96_DRIVER::hwTypeDD1096_64 = 0;
CSCInstrumentType * PPMU_DPIN96_DRIVER::m_instrument = 0;

void ResizeM2D(const utl_IPinML& pins)
{
	utl_IPinMLIter     piter;
    unsigned int maxSamples = 0, samples;

	for (piter = pins.Begin() ; !piter.End() ; piter++)
	{
		samples = Dpin96PpmuMeasureSamples->GetCache( (*piter).GetInstance() );
		if( samples > maxSamples )
			maxSamples = samples;
	}

	g_aResults2D.Resize( pins.GetNumPins(), maxSamples );
}

void DPIN96_PPMU_PR_MEASURE_IRANGE::Get (const utl_IPinML& pins, FloatM1D& value)
{
    Dpin96PpmuIRange->Get (pins, value);
}

void setMeasureType( CSCInstrumentType *instrument, int instance, csc::SignalID sigrefID, UTL::VI_MEASURE_TYPE measType)
{
	if( measType == UTL::VI_MEASURE_I && !Dpin96PpmuMeasureType->IsRedundant( instance, UTL::VI_MEASURE_I ) )
  //if( measType == UTL::VI_MEASURE_I )
	{
		switch( Dpin96PpmuForceType->GetCache( instance ) )
		{
		case UTL::VI_FORCE_V: instrument->setPPmuForceMode( sigrefID, CSC::DMD::VFIM);
			break;
		case UTL::VI_FORCE_I: instrument->setPPmuForceMode( sigrefID, CSC::DMD::IFIM);
			break;
		case UTL::VI_FORCE_R: instrument->setPPmuForceMode( sigrefID, CSC::DMD::RFIM);
			break;
		}
	}
	else if( measType == UTL::VI_MEASURE_V && !Dpin96PpmuMeasureType->IsRedundant( instance, UTL::VI_MEASURE_V ) )
	{
		switch( Dpin96PpmuForceType->GetCache( instance ) )
		{
		case UTL::VI_FORCE_V: instrument->setPPmuForceMode( sigrefID, CSC::DMD::VFVM);
			break;
		case UTL::VI_FORCE_I: instrument->setPPmuForceMode( sigrefID, CSC::DMD::IFVM);
			break;
		case UTL::VI_FORCE_R: instrument->setPPmuForceMode( sigrefID, CSC::DMD::RFVM);
			break;
		}
	}
}


void setForceAndMeasureType( CSCInstrumentType *instrument, csc::SignalID sigrefID, UTL::VI_FORCE_TYPE forceType, UTL::VI_MEASURE_TYPE measureType)
{
	if( forceType == UTL::VI_FORCE_I )
	{
		if( measureType == UTL::VI_MEASURE_I ) 
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::IFIM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = IFIM" << endl;
#endif
		}
		else
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::IFVM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = IFVM" << endl;
#endif
		}
	}
	else if( forceType == UTL::VI_FORCE_V )
	{
		if( measureType == UTL::VI_MEASURE_I )
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::VFIM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = VFIM" << endl;
#endif
		}
		else
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::VFVM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = VFVM" << endl;
#endif
		}
	}
	else if( forceType == UTL::VI_FORCE_R )
	{
		if( measureType == UTL::VI_MEASURE_I )
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::RFIM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = RFIM" << endl;
#endif
		}
		else
		{
			instrument->setPPmuForceMode( sigrefID, CSC::DMD::RFVM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = RFVM" << endl;
#endif
		}
	}
}


double getMeasValueSerial(CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance )
{
	double rawResult, realResult;
	DelayManager->WaitForSystem();
	instrument->getADCMeasResult( sigrefID, rawResult );
	switch( Dpin96PpmuMeasureType->GetCache( instance ) )
	{
	case UTL::VI_MEASURE_V:
		instrument->convertRawVMeasToPPmuVMeas( sigrefID, rawResult,
		                DPIN96_VRANGE_8V,
				realResult );
		break;
	case UTL::VI_MEASURE_I:
		instrument->convertRawIMeasToPPmuIMeas( sigrefID, rawResult,
				Dpin96PpmuIRange->GetCache( instance ),
				Dpin96PpmuVForce->GetCache( instance ),
				realResult );
		break;
	}
	instrument->disconnectADC (sigrefID);

	if( realResult > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence)
			&& realResult < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence) )
		realResult = Dpin96PpmuMeasureInvalid->GetCache( instance );
	return realResult;
}
//-----------------------------------------------------------------------------------------------------
//-----------------------------                    Config                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:
	DPIN96_PPMU_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool DPIN96_PPMU_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	if(DEBUG_FLAG)
		printf(" UTL_VI_CONFIG_SETUP Validate \n ");
	const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
	switch(st.Task)
	{
		case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
			// NoOp: Not supported by DPIN96_PPMU
			break;
		case UTL_VI_SET_CONFIG_NO_MODE_TASK:
		{
				FloatM1D		maxV  ( pins.GetNumPins(), st.MaxV );
				FloatM1D		maxI  ( pins.GetNumPins(), st.MaxI );
				if (   ! propMgr->ValidateProperty( VI_PR_CONFIG_V, 	 pins, maxV   )
					|| ! propMgr->ValidateProperty( VI_PR_CONFIG_I, 	 pins, maxI   ) )
					return false;
			break;
		}
		case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
		{
				FloatM1D		maxV  ( pins.GetNumPins(), st.MaxV );
				FloatM1D		maxI  ( pins.GetNumPins(), st.MaxI );
				VIConfigModeM1D	config( pins.GetNumPins(), st.Config );

				if (   ! propMgr->ValidateProperty( VI_PR_CONFIG_MODE, pins, config )
					|| ! propMgr->ValidateProperty( VI_PR_CONFIG_V, 	 pins, maxV   )
					|| ! propMgr->ValidateProperty( VI_PR_CONFIG_I, 	 pins, maxI   ) )
				{
					return false;
				}
			break;
		}
		default:	break;
	}
	return true;
}

bool DPIN96_PPMU_PR_CONFIG_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	if(DEBUG_FLAG) printf(" UTL_VI_CONFIG_SETUP Validate hwtype \n ");
	const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
	switch(st.Task)
	{
		case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
			// NoOp: Not supported by DPIN96_PPMU
			break;
		case UTL_VI_SET_CONFIG_NO_MODE_TASK:
			if (   ! Dpin96PpmuConfigV->Validate( hw_type, st.MaxV )
				|| ! Dpin96PpmuConfigI->Validate( hw_type, st.MaxI ) )
				return false;
			break;
		case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
			if (   ! Dpin96PpmuConfigV->Validate( hw_type, st.MaxV )
				|| ! Dpin96PpmuConfigI->Validate( hw_type, st.MaxI )
				|| ! Dpin96PpmuConfigMode->Validate( hw_type, st.Config ) )
				return false;
			break;
		default:	break;
	}
	return true;
}

void DPIN96_PPMU_PR_CONFIG_SETUP::Write( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value )
{
	const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

	if ( DEBUG_FLAG ) printf(" UTL_VI_CONFIG_SETUP Write  \n ");

	bool redundant = true;
	switch (st.Task)
	{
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

//-----------------------------------------------------------------------------------------------------
//-----------------------         Digital resistive load mode support       ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_DIGITAL_LOAD_MODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
	enum RloadCriteriaId
	{
		CRITERIA_ID_LOAD_MODE,       // new value for rload mode
		CRITERIA_ID_FORCE_TYPE,      // new force type from contant
		CRITERIA_ID_RLOAD,           // existing rload from cache
		CRITERIA_ID_VREF,            // existing vref from cache
		CRITERIA_ID_MEASURE_TYPE     // existing measure type from cache
	};


	DPIN96_PPMU_PR_DIGITAL_LOAD_MODE (int maxResourcesPerBucket, DIGITAL_LOAD_MODE initValue = DIGITAL_LD_MODE_OFF) :
		UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> (VI_PR_DIGITAL_LOAD_MODE,
							   UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_VALIDATE),
							   maxResourcesPerBucket, initValue),
		RloadOnCriteria(),
		RloadOffCriteria(),
		prLoadMode(NULL),
		prDclPath(NULL)
	{
	}

	void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);

private:
	void InitSerializer()
	{
		if (prLoadMode == NULL)
		{
			UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
			UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, PPMU_DPIN96_DRIVER::GetHardwareType32() );
			prDclPath = (UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *)digDriver->GetProperty(DIGITAL_PR_DCL_PATH);
			UTL_PROPERTY_FLOAT_PM1D *prVref = (UTL_PROPERTY_FLOAT_PM1D *) digDriver->GetProperty(DIGITAL_PR_VREF);
			UTL_PROPERTY_FLOAT_PM1D *prRlv = (UTL_PROPERTY_FLOAT_PM1D *) digDriver->GetProperty(DIGITAL_PR_RLV);
			prLoadMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *)digDriver->GetProperty(DIGITAL_PR_LOADMODE);

			// Configure the serialization criteria for rload on

			RloadOnCriteria.AddInt    (CRITERIA_ID_LOAD_MODE,     UTL_CRITERION_SCALAR,   this);
			RloadOnCriteria.AddInt    (CRITERIA_ID_FORCE_TYPE,    UTL_CRITERION_CONSTANT, Dpin96PpmuForceType, VI_FORCE_R);
			RloadOnCriteria.AddDouble (CRITERIA_ID_RLOAD,         UTL_CRITERION_SCALAR,   prRlv);
			RloadOnCriteria.AddDouble (CRITERIA_ID_VREF,          UTL_CRITERION_SCALAR,   prVref);
			RloadOnCriteria.AddInt    (CRITERIA_ID_MEASURE_TYPE,  UTL_CRITERION_SCALAR,   Dpin96PpmuMeasureType);

			// Configure the serialization criteria for rload off

			RloadOffCriteria.AddInt (CRITERIA_ID_LOAD_MODE,    UTL_CRITERION_SCALAR,       this);
		}
	}

private:
	UTL_SERIALIZE_CRITERIA RloadOnCriteria;  // RLOAD ON serialization criteria.
	UTL_SERIALIZE_CRITERIA RloadOffCriteria; // RLOAD OFF serialization criteria.
	UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prLoadMode;
	UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *prDclPath;
};


void DPIN96_PPMU_PR_DIGITAL_LOAD_MODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
#ifdef DP96_RLOAD_DEBUG
        std::cout << "DPIN96_PPMU_PR_DIGITAL_LOAD_MODE::Write" << std::endl;
#endif
        Region_Timer rt ("DPIN96_PPMU_PR_DIGITAL_LOAD_MODE::Write", __FILE__, __LINE__, 0);

	// Get the Digital pin connect status. Load modes (such as RLOAD) are only realized when the pin is 
	// connected. If the pin is disconnected the user's intent for setting RLOAD will be cached - and 
	// it will be realized when the pin is connected.

	InitSerializer();

	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();

	if (instrument == NULL) {
		std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl;
		return;
	}
 
	bool valueValid = value.Valid();
        bool isFirstViLoadModeSet = false;
        bool isViLoadModeScalar = true;
        DIGITAL_LOAD_MODE firstViLoadMode;
	utl_IPinMLIter piter;
	utl_IREnumM1DIter  valueIter(value, piter);
	DigitalLoadModeM1D viLoadMode(pins.GetNumPins());
	utl_IRWEnumM1DIter  viLoadModeIter(viLoadMode, piter);

        {
	Region_Timer rt ("for (piter = pins.Begin(); !piter.End(); piter++)", __FILE__, __LINE__, 1); 

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
                 DIGITAL_LOAD_MODE loadMode;
                 int instance = (*piter).GetInstance();
                 CONNECT_STATE connect = prDclPath->GetCache(instance);

                 if (valueValid)
                     loadMode = static_cast<DIGITAL_LOAD_MODE>(*valueIter);
                 else
                     loadMode = prLoadMode->GetCache(instance);

                 if ((loadMode == DIGITAL_LD_MODE_RLOAD) && (connect == CONNECT_ON))
                           *viLoadModeIter = DIGITAL_LD_MODE_RLOAD;
                 else
                           *viLoadModeIter = DIGITAL_LD_MODE_OFF;

                 if (!isFirstViLoadModeSet)
                  {
                          firstViLoadMode = static_cast<DIGITAL_LOAD_MODE>(*viLoadModeIter);
                          isFirstViLoadModeSet = true;
                  }
                  else if (firstViLoadMode != *viLoadModeIter)
                          isViLoadModeScalar = false;
         }

         if (isViLoadModeScalar)
                 viLoadMode = firstViLoadMode; // Set it to a scalar value if ForceMask the same for all pins.

        }

	// Turn RLOAD On

        if (!isViLoadModeScalar || (viLoadMode.GetScalarValue() == DIGITAL_LD_MODE_RLOAD))
	{
	        Region_Timer rt ("Turn RLOAD on", __FILE__, __LINE__, 1);
		double queuedDelay = 0.0;

		// This block ensures that the serializer is destructed and everything gets cleaned up


		UTL_SERIALIZER serializer (pins, RloadOnCriteria);
		serializer.SetInt(CRITERIA_ID_LOAD_MODE, viLoadMode);
		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
		{
			DIGITAL_LOAD_MODE loadMode = static_cast<DIGITAL_LOAD_MODE>(iter.GetNewIntValue(CRITERIA_ID_LOAD_MODE));

			if (loadMode != DIGITAL_LD_MODE_RLOAD) continue;

			csc::SignalID sigId              = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
			double rload                     = iter.GetOldDoubleValue(CRITERIA_ID_RLOAD);
			double vref                      = iter.GetOldDoubleValue(CRITERIA_ID_VREF);
			UTL::VI_MEASURE_TYPE measureType = static_cast<VI_MEASURE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE));

			//
			// Do the hardware writes for turning rload on for this pgid

			try
			{
				Region_Timer rt ("HW Writes for RLoad On", __FILE__, __LINE__, 2);

				double vrange = ::getActualVrange(DPIN96_PPMU_VRANGE_12V);   // hardcoded vrange for RLOAD
				instrument->setDriveModeHiZ (sigId); // previous mode might be vihh
				setForceAndMeasureType(instrument, sigId, UTL::VI_FORCE_R, measureType);
				instrument->disableVClamp(sigId);
				instrument->setVForce(sigId, vrange, vref);
				instrument->setResistiveLoad(sigId, rload);
				instrument->turnOnPPmu(sigId, false);
				instrument->connectPPmuByPattern(sigId);
				double irange;
				bool status = CSCDPIN96TypeUtil::getIRangeFromRlv(rload, irange);
#ifdef DP96_RLOAD_DEBUG
				std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
				std::cout << "__PPMU: " << GetName() << " = DIGITAL_LD_MODE_RLOAD" << std::endl;
				std::cout << "__PPMU:  FORCE / MEASURE = " << ((measureType == VI_MEASURE_V) ? "RFVM": "RFIM") << std::endl;
				std::cout << "__PPMU:  FORCE (VREF) = " << vref << "V, RNG" << vrange << "V" << std::endl;
				std::cout << "__Value: RLV          = " << rload << " Ohms" << std::endl;
				std::cout << "__PPMU:  Irange       = " << irange << "A" << endl;
#endif

				if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
				{
                    utl_IPinML ipins(iter.GetIPinML());
					for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
					{
						int instance = (*piter).GetInstance();

						queuedDelay = std::max(queuedDelay, getDelayTime(instance));
						// normally the serialize would take care of updating the cache. However, it doesn't
						// know that we have written to these properties
						Dpin96PpmuVForce->SetCache (instance, vref);
						Dpin96PpmuVRange->SetCache (instance, DPIN96_PPMU_VRANGE_12V);
						Dpin96PpmuForceType->SetCache (instance, UTL::VI_FORCE_R);
						SetCache(instance, DIGITAL_LD_MODE_RLOAD);

						if (status)
						{
						        Dpin96PpmuIRange->SetCache(instance, irange);
						        Dpin96PpmuMeasureIRange->SetCache(instance, irange);
						}
					}
				}
				else
				{
					int instance = iter.GetPinSRec().GetInstance();
					queuedDelay = std::max(queuedDelay, getDelayTime(instance));
					// normally the serialize would take care of updating the cache. However, it doesn't
					// know that we have written to these properties
					Dpin96PpmuVForce->SetCache (instance, vref);
					Dpin96PpmuVRange->SetCache (instance, DPIN96_PPMU_VRANGE_12V);
					Dpin96PpmuForceType->SetCache (instance, UTL::VI_FORCE_R);
					SetCache(instance, DIGITAL_LD_MODE_RLOAD);

					if (status)
					{
					        Dpin96PpmuIRange->SetCache(instance, irange);
					        Dpin96PpmuMeasureIRange->SetCache(instance, irange);
					}
				}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "DigitalLoadModeM1D", value)
		}

		if (queuedDelay > 0.0)
	                DelayManager->QueueSystemDelay(queuedDelay);
	}
	
	// Turn RLOAD Off

	if (!isViLoadModeScalar || (viLoadMode.GetScalarValue() == DIGITAL_LD_MODE_OFF))
	{
		Region_Timer rt ("Turn RLOAD off", __FILE__, __LINE__, 1);

		// This block ensures that the serializer is destructed and everything gets cleaned up

		UTL_SERIALIZER serializer(pins, RloadOffCriteria);
		serializer.SetInt(CRITERIA_ID_LOAD_MODE, viLoadMode);
		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		// Only last iterator that is setting LOAD_MODE need update the caches.

		for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
		{
			DIGITAL_LOAD_MODE loadMode = static_cast<DIGITAL_LOAD_MODE>(iter.GetNewIntValue(CRITERIA_ID_LOAD_MODE));

			if ((loadMode != DIGITAL_LD_MODE_OFF) /*|| (forceType != VI_FORCE_R)*/) continue;

			try
			{
				Region_Timer rt ("HW Writes for RLoad Off", __FILE__, __LINE__, 2);

				csc::SignalID sigId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
				instrument->turnOffPPmu(sigId, true);
				instrument->disconnectPPmu(sigId);
#ifdef DP96_RLOAD_DEBUG
				std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
				std::cout << "__PPMU: " << GetName() << " = " << "DIGITAL_LD_MODE_OFF" << std::endl;
				std::cout << "__PPMU: Turned off and disconnected" << std::endl;
#endif
	       			if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
				{
                    utl_IPinML ipins(iter.GetIPinML());
					for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
					{
						int instance = (*piter).GetInstance();
						SetCache(instance, DIGITAL_LD_MODE_OFF);
					}
				}
				else
				{
					int instance = iter.GetPinSRec().GetInstance();
					SetCache(instance, DIGITAL_LD_MODE_OFF);
				}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "DigitalLoadModeM1D", value)
		}
	}
}



class DPIN96_PPMU_PR_DIGITAL_LOAD_VREF : public UTL_PROPERTY_FLOAT_PM1D
{
public:
        enum RloadForceCriteriaId
	{
		CRITERIA_ID_FORCE_MASK,      // Derived from DIGITAL_LOAD_MODE
		CRITERIA_ID_FORCE            // Rload force value (vref)
	};

        DPIN96_PPMU_PR_DIGITAL_LOAD_VREF (int maxResourcesPerBucket, double initValue = 0.0) : UTL_PROPERTY_FLOAT_PM1D (VI_PR_DIGITAL_LOAD_VREF,
								       UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_NORMAL),
								       maxResourcesPerBucket, initValue),
					      RloadForceCriteria(),
					      prLoadMode(NULL),
					      prVref(NULL)
	{
	}

	void GetConstraints (double& min, double& max) const;
	void Write (const utl_IPinML& pins, const FloatM1D& value);

private:
	void InitSerializer()
	{
		if (prVref == NULL)
		{
			UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
			UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, PPMU_DPIN96_DRIVER::GetHardwareType32() );
			prVref = (UTL_PROPERTY_FLOAT_PM1D *) digDriver->GetProperty(DIGITAL_PR_VREF);
			prLoadMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *)digDriver->GetProperty(DIGITAL_PR_LOADMODE);

			// Configure the serialization criteria for rload force

			RloadForceCriteria.AddBool   (CRITERIA_ID_FORCE_MASK,    UTL_CRITERION_SCALAR);
			RloadForceCriteria.AddDouble (CRITERIA_ID_FORCE,         UTL_CRITERION_SCALAR);
		}
	}


private:
	UTL_SERIALIZE_CRITERIA RloadForceCriteria;             // RLOAD Vref serialization criteria.
	UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prLoadMode; // Load Mode Property from DIGITAL
	UTL_PROPERTY_FLOAT_PM1D                   *prVref;     // Vref Property from DIGITAL
};


void DPIN96_PPMU_PR_DIGITAL_LOAD_VREF::GetConstraints (double& min, double& max) const
{
        min = DPIN96_PPMU_VRANGE_12V_MIN;
        max = DPIN96_PPMU_VRANGE_12V_MAX;
}


void DPIN96_PPMU_PR_DIGITAL_LOAD_VREF::Write (const utl_IPinML& pins, const FloatM1D& value)
{
#ifdef DP96_RLOAD_DEBUG
        std::cout << "DPIN96_PPMU_PR_DIGITAL_LOAD_VREF::Write" << std::endl;
#endif
	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();

	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl;
		return;
	}

	InitSerializer();

	{
		// This block ensures that the serializer is destructed and everything gets cleaned up

		Region_Timer rt ("DPIN96_PPMU_PR_DIGITAL_LOAD_VREF::Write site loop", __FILE__, __LINE__, 0);

		bool isFirstForceMaskSet = false;
		bool isForceMaskScalar = true;
		int instance;
		bool firstForceMask;
		BoolM1D forceMasks(pins.GetNumPins());

		utl_IPinMLIter piter;
		utl_IRFloatM1DIter valueIter (value, piter);
		utl_IRWBoolM1DIter forceMaskIter(forceMasks, piter);


		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			instance = (*piter).GetInstance();


			if (prLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
			{
				// normally the serialize would take care of updating the cache. However, it doesn't
				// know that we have written to these properties
				*forceMaskIter = true;
				
				prVref->SetCache(instance, *valueIter);
				Dpin96PpmuVForce->SetCache(instance, *valueIter);
				Dpin96PpmuVRange->SetCache(instance, DPIN96_PPMU_VRANGE_12V);
			}
			else 
			        *forceMaskIter = false;


			if (!isFirstForceMaskSet)
			{
				firstForceMask = *forceMaskIter;
				isFirstForceMaskSet = true;
			}
			else if (firstForceMask != *forceMaskIter)
			        isForceMaskScalar = false;
		}

		if (isForceMaskScalar)
		        forceMasks = firstForceMask; // Set it to a scalar value if ForceMask the same for all pins.
		

		UTL_SERIALIZER serializer (pins, RloadForceCriteria);
		serializer.SetBool(CRITERIA_ID_FORCE_MASK, forceMasks);
		serializer.SetDouble(CRITERIA_ID_FORCE, value);
		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		for (iter.Begin(); !iter.End(); ++iter)
		{
			bool forceMask  = iter.GetNewBoolValue(CRITERIA_ID_FORCE_MASK);
			double force    = iter.GetNewDoubleValue(CRITERIA_ID_FORCE);

			if (forceMask)
			{
				// Set resistive load value.

				csc::SignalID sigId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());


				// If the previous mode uses RLOAD, and the new mode uses RLOAD, and the VI is still in force-resistive mode, 
				// then there is nothing to do. This is independent of the analog Rlv or Vref values, as they would have been 
				// updated appropriately via their respective drivers.

				// Do the hardware writes for turning rload on for this pgid

				try
				{
					double vrange = ::getActualVrange(DPIN96_PPMU_VRANGE_12V);   // hardcoded vrange for RLOAD
					instrument->setVForce(sigId, vrange, force);
#ifdef DP96_RLOAD_DEBUG
					std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
					std::cout << "__PPMU: FORCE (VREF) = " << force << "V, Rng " << DPIN96_PPMU_VRANGE_12V << "V" << std::endl;
#endif
				}
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Force", value)
			}
		}
	}
}

// Load Mode property pointers

DPIN96_PPMU_PR_DIGITAL_LOAD_MODE* Dpin96PpmuDigitalLoadMode = NULL;
DPIN96_PPMU_PR_DIGITAL_LOAD_VREF* Dpin96PpmuDigitalLoadVref = NULL;

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Connect                    ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

    enum ConnectCriteriaId {
        CRITERIA_ID_CONNECT_PATH,
        CRITERIA_ID_FORCE_TYPE
    };

    DPIN96_PPMU_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML (propertyId, usageFlags ), ConnectCriteria()
    {
        // Configure the serialization criteria for the UTL_VI_CONNECT_TASK
        ConnectCriteria.AddInt(CRITERIA_ID_CONNECT_PATH, UTL_CRITERION_SCALAR, Dpin96PpmuConnectPath);
        ConnectCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuForceType);
    }
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
    UTL_SERIALIZE_CRITERIA ConnectCriteria;
};

bool DPIN96_PPMU_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
	bool isValid = true;

	switch ( st.Task)
	{
	case UTL_VI_CONNECT_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );
		if ( ! propMgr->ValidateProperty( VI_PR_CONNECT_PATH, pins, st.Path ) )
		{
			if ( DEBUG_FLAG) printf("Invalid connection path for DPIN96 PPMU\n" );
			isValid = false;
		}
		if ( ! propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode) )
		{
			if ( DEBUG_FLAG) printf("High sense mode for DPIN96 PPMU can only be set to VI_MODE_LOCAL\n" );
			isValid = false;
		}
		break;
	case UTL_VI_CONNECT_DZ_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

		if ( ! propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode) )
		{
			if ( DEBUG_FLAG) printf("Low sense mode for DPIN96 PPMU can only be set to VI_MODE_LOCAL\n" );
			isValid = false;
		}
		break;
	case UTL_VI_DISCONNECT_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n" );
		break;
	default:
		isValid = false;
		break;
	}

	return isValid;
}

bool DPIN96_PPMU_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
	bool isValid = true;

	switch (st.Task)
	{
	case UTL_VI_CONNECT_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

		if ( ! Dpin96PpmuConnectPath->Validate( hw_type, st.Path[ pin_index ] ) )
		{
			if ( DEBUG_FLAG) printf("Invalid connection path for DPIN96 PPMU\n" );
			isValid = false;
		}
		if ( ! Dpin96PpmuHSConnectMode->Validate( hw_type, st.HSMode[ pin_index ] ) )
		{
			if ( DEBUG_FLAG) printf("High sense mode for DPIN96 PPMU can only be set to VI_MODE_LOCAL\n" );
			isValid = false;
		}
		break;

	case UTL_VI_CONNECT_DZ_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n" );

		if ( ! Dpin96PpmuLSConnectMode->Validate( hw_type, st.LSMode[ pin_index ] ) )
		{
			if ( DEBUG_FLAG) printf("Low sense mode for DPIN96 PPMU can only be set to VI_MODE_LOCAL\n" );
			isValid = false;
		}
		break;

	case UTL_VI_DISCONNECT_TASK:
		if ( DEBUG_FLAG ) printf( "    DPIN96_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n" );
		break;
	default:
		isValid = false;
		break;
	}
	return isValid;
}

void DPIN96_PPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef DP96_PPMU_DEBUG
        std::cout << "DPIN96_PPMU_PR_CONNECT_SETUP::Write" << endl;
#endif
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&) value;
	utl_IPinMLIter     piter;
	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
	UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, PPMU_DPIN96_DRIVER::GetHardwareType32());

	switch (st.Task)
	{
	case UTL_VI_CONNECT_TASK:
	{
		// This block ensures that the serializer is destructed and everything gets cleaned up

		Region_Timer rt ("DPIN96_PPMU_PR_CONNECT_SETUP::Write site loop", __FILE__, __LINE__, 0);
		UTL_SERIALIZER serializer (pins, ConnectCriteria);
		serializer.SetInt (CRITERIA_ID_CONNECT_PATH, st.Path);
		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		for (iter.Begin(); !iter.End(); ++iter)
		{
			csc::SignalID sigrefID = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
			VI_CONNECT_PATH path = static_cast<VI_CONNECT_PATH>(iter.GetNewIntValue(CRITERIA_ID_CONNECT_PATH));
			VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));

			try
			{
				if (path == UTL::VI_DISCONNECTED )
				{
					if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
					{
						utl_IPinML ipins(iter.GetIPinML());
						for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
						{
							int instance = (*piter).GetInstance();
							if (Dpin96PpmuDigitalLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
							{
								((UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *) digDriver->GetProperty(DIGITAL_PR_LOADMODE))->SetCache(instance, DIGITAL_LD_MODE_OFF);
								Dpin96PpmuDigitalLoadMode->SetCache(instance, DIGITAL_LD_MODE_OFF);
							}

						}
					}
					else
					{
						int instance = iter.GetPinSRec().GetInstance();
						if (Dpin96PpmuDigitalLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
						{
							((UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *) digDriver->GetProperty(DIGITAL_PR_LOADMODE))->SetCache(instance, DIGITAL_LD_MODE_OFF);
							Dpin96PpmuDigitalLoadMode->SetCache(instance, DIGITAL_LD_MODE_OFF);
						}
					}
					instrument->turnOffPPmu(sigrefID, true); // goto tight loop
					instrument->disconnectPPmu(sigrefID);
#ifdef DP96_PPMU_DEBUG			
					std::cout << "PPMU: Disconnect and turn OFF" << endl;
#endif
				}
				else if (path == UTL::VI_TO_DUT )
				{
					instrument->turnOnPPmu(sigrefID, false); // set tight loop before connect
					DelayManager->Wait(ADC_CONNECT_DELAY); // 200 usec
					instrument->connectPPmu(sigrefID);
					instrument->turnOnPPmu(sigrefID, forceType != VI_FORCE_R); // determine if need to clear tight loop or not
					DelayManager->QueueSystemDelay(300e-6); // total delay = 500 usec (200 usec + 300 usec)

#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Connect and turn ON" << endl;
#endif
				}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "VIConnectPathM1D", st.Path)
		} // for (iter.Begin(); !iter.End(); ++iter)

		break;
	}
	case UTL_VI_CONNECT_DZ_TASK:
		break;	// Since ConnectDZ is no-op, do nothing here

	case UTL_VI_DISCONNECT_TASK:
	{
		// Only is called for a SYSTEM Disconnect device are being disconnected. All pins on Device will be disconnected.

		for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();
			if (Dpin96PpmuDigitalLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
			{
				((UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *) digDriver->GetProperty(DIGITAL_PR_LOADMODE))->SetCache(instance, DIGITAL_LD_MODE_OFF);
				Dpin96PpmuDigitalLoadMode->SetCache(instance, DIGITAL_LD_MODE_OFF);
			}
		}

		csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));

		try
		{
			instrument->disconnectPPmu(sigrefID);
			instrument->turnOffPPmu(sigrefID, true);
#ifdef DP96_PPMU_DEBUG
			std::cout << "PPMU disconnected and OFF" << endl;
#endif
			Dpin96PpmuConnectPath->SetCache( pins, EnumM1D<VI_CONNECT_PATH>( pins.GetNumPins(), VI_DISCONNECTED ) );
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "VIConnectPathM1D", st.Path)

		break;
	} // case UTL_VI_DISCONNECT_TASK:
	} // switch (st.Task)
}//DPIN96_PPMU_PR_CONNECT_SETUP::Write

class DPIN96_PPMU_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
	DPIN96_PPMU_PR_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

  bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
	  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type);
	  switch (st.Task) {
	  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect measure trigger is not supported (DPIN96/TRIGGER_CONNECT)",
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
				  "Connect source trigger is not supported (DPIN96/TRIGGER_CONNECT)",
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

  bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
  {
	  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
	  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type);
	  switch (st.Task) {
	  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
		  UTL_ReportError(
				  UTL_ERR_INVALID_PARAMETER,
				  "Connect measure trigger is not supported (DPIN96/TRIGGER_CONNECT)",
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
				  "Connect source trigger is not supported (DPIN96/TRIGGER_CONNECT)",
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

///////////////////////////////////////////////////////////////////////////////
// Analog/Cal BUS Connection Query and Setup
//

enum DPIN96_ABUS_CONNECTION_ID
{
    //DPIN96_ABUS_CONNECTION_ABUS_LOCAL,       // not supported
    //DPIN96_ABUS_CONNECTION_ABUS_REMOTE,      // not supported
    //DPIN96_ABUS_CONNECTION_ABUS_REMOTE_HIZ,  // not supported
    //DPIN96_ABUS_CONNECTION_ABUS_VM,          // not supported
    DPIN96_ABUS_CONNECTION_CALBUS_LOCAL_HF,    // supported - only cal bus is supported in legacy driver
    DPIN96_ABUS_CONNECTION_CALBUS_LOCAL_HFLF   // supported - only cal bus is supported in legacy driver
};

class DPIN96_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:
	DPIN96_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY) {}

	void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

void DPIN96_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	utl_IPinMLIter piter;
	UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;
	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	// Validate the path. We will do the validation here since this is a
	// Read property and the Validate method is not called.
	if (query.Path != SYS_PATH_INSTRUMENT)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",
					UTL_VOID, NO_SITES,
					"Path", query.Path, __FILE__, __LINE__);
		return;
	}

	// The instrument supports only CALBUS connections
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int  pin_index = (*piter).GetPinIndex();
		SITE site      = (*piter).GetSite();

		switch (query.Mode)
		{
			case SYS_VI_MODE_LOCAL:
				query.ConnectionNum[site][pin_index] = 2;
				query.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
				query.ConnectionID[site][pin_index][0] 	   = DPIN96_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
				query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF;
				query.ConnectionID[site][pin_index][1] 	   = DPIN96_ABUS_CONNECTION_CALBUS_LOCAL_HF;
				break;

			default:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid connect mode specified",
						UTL_VOID, NO_SITES,
						"Mode", query.Mode, __FILE__, __LINE__);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
class DPIN96_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
	DPIN96_PR_ABUS_CONNECT_SETUP ():
		UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,
			(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)) {}

	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
	{
		UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if (!instrument)
		{
			std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
			return;
		}

		int numPins = pins.GetNumPins();
		switch (setup.Task)
		{
		case UTL_ABUS_CONNECT_TASK:
		{
			utl_IPinMLIter piter;
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
				instrument->turnOnPPmu(sigrefID, true); // ????
				instrument->connectPPmuCalBus(sigrefID);
				int instance = (*piter).GetInstance();
				Dpin96ConnectStateABUS ->SetCache(instance, CONNECT_ON);
				Dpin96PpmuConnectPath->SetCache (instance, VI_TO_ABUS);
			}
			break;
		}
		case UTL_ABUS_DISCONNECT_TASK:
		{
			UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
			UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, PPMU_DPIN96_DRIVER::GetHardwareType32() );

			utl_IPinMLIter piter;
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
				instrument->disconnectPPmuCalBus(sigrefID);
				instrument->turnOffPPmu(sigrefID, true); // ????
				int instance = (*piter).GetInstance();
				Dpin96ConnectStateABUS ->SetCache(instance, CONNECT_OFF);
				Dpin96PpmuConnectPath->SetCache (instance, VI_DISCONNECTED);

				if (Dpin96PpmuDigitalLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
				{
					((UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *) digDriver->GetProperty(DIGITAL_PR_LOADMODE))->SetCache(instance, DIGITAL_LD_MODE_OFF);
					Dpin96PpmuDigitalLoadMode->SetCache(instance, DIGITAL_LD_MODE_OFF);
				}
			}
			break;
		}
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
					"Unsupported ABUS connect task", 
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force V                    ---------------------------
//-----------------------------------------------------------------------------------------------------

double getDelayTime( double iRange )
{
	if( iRange <= DPIN96_IRANGE_2UA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_2UA - pate::Data_Tolerence )
		return 4.0e-3;
	else if( iRange <= DPIN96_IRANGE_8UA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_8UA - pate::Data_Tolerence )
		return 1.0e-3;
	else if( iRange <= DPIN96_IRANGE_32UA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_32UA - pate::Data_Tolerence )
		return 400.0e-6;
	else if( iRange <= DPIN96_IRANGE_128UA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_128UA - pate::Data_Tolerence )
		return 100.0e-6;
	else if( iRange <= DPIN96_IRANGE_512UA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_512UA - pate::Data_Tolerence )
		return 25.0e-6;
	// Delay time is same for DPIN96_IRANGE_2MA, DPIN96_IRANGE_8MA and DPIN96_IRANGE_32MA ranges
	else if( iRange <= DPIN96_IRANGE_32MA + pate::Data_Tolerence && iRange >= DPIN96_IRANGE_2MA - pate::Data_Tolerence )
		return 20.0e-6;

	return 0.0;
}

double getDelayTime( int instance )
{
	return getDelayTime( Dpin96PpmuIRange->GetCache( instance ) );
}
class DPIN96_PPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup
{
public:
        enum ForceCriteriaId {
                CRITERIA_ID_FORCE_VALUE,
                CRITERIA_ID_FORCE_RANGE,
                CRITERIA_ID_FORCE_TYPE,
                CRITERIA_ID_MEASURE_TYPE,
                CRITERIA_ID_VCLAMP_ENABLED
        };

	DPIN96_PPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), forceCriteria()
	{
	        // Setup Force Criteria
	        forceCriteria.AddDouble(CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR,  Dpin96PpmuVForce);
	        forceCriteria.AddDouble(CRITERIA_ID_FORCE_RANGE, UTL_CRITERION_SCALAR,  Dpin96PpmuVRange);
	        forceCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  Dpin96PpmuForceType, VI_FORCE_V);
	        forceCriteria.AddInt(CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR,  Dpin96PpmuMeasureType);
	        forceCriteria.AddBool(CRITERIA_ID_VCLAMP_ENABLED, UTL_CRITERION_CONSTANT,  Dpin96PpmuVClampEnabled, false);
	}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
	bool ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
	bool ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
	bool ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
	bool ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;

private:
	UTL_SERIALIZE_CRITERIA forceCriteria;
};


bool DPIN96_PPMU_PR_FORCEV_SETUP::ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	double Vforce;
	double Vrange;

	if(DEBUG_FLAG) printf("inside ValidateVForceAndRange(pins, st) \n");

	// First, validate Vforce and Vrange against their range constraints:

	if (!Dpin96PpmuVForce->Validate( pins, st.Vforce) || !Dpin96PpmuVRange->Validate( pins, st.Vrange))
	        return false;

	// Check if they are single-valued for improved performance:

	if ((st.Vforce.GetDataConfig() == SV_SCALAR_S) && (st.Vrange.GetDataConfig() == SV_SCALAR_S))
	{
		Vforce = st.Vforce.GetScalarValue();
		Vrange = st.Vrange.GetScalarValue();

		// Check the Vforce value against the Vrange value.

		if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force voltage value out of range.",
				UTL_VOID,			// no pin
				NO_SITES,			// no sites
				propMgr->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
				propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
				__FILE__, __LINE__);
			return false;
		}
	}
	else
	{   // The vforce and vrange values are per pin / per-site, so we have to iterate:
		utl_IPinMLIter      piter;
		utl_IRFloatM1DIter  vfiter (st.Vforce, piter),
				    vriter (st.Vrange, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
		{
			Vforce = *vfiter;
			Vrange = *vriter;

			// Check the Vforce value against the Vrange value.

			if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
			{
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				        "Force voltage value out of range.",
					*piter,			// pin / site info
					propMgr->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
					propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
					__FILE__, __LINE__);
					return false;
				}
		}
	}

	return true;
}// ValidateVForceAndRange


//
// Validate the VFORCE value against constraints and the Voltage Range value.
//
bool DPIN96_PPMU_PR_FORCEV_SETUP::ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	SiteIter siter;
	double Vforce;
	double Vrange;

	if(DEBUG_FLAG) printf("inside ValidateVForceAndRange(hw_type, pin_index, st) \n");

	// First, check Vforce and Vrange against their range constraints.

	if (!Dpin96PpmuVForce->Validate(hw_type, st.Vforce[pin_index])
	                || !Dpin96PpmuVRange->Validate(hw_type, st.Vrange[pin_index]))
	        return false;

	// The vforce and vrange values may vary per site, so we have to iterate:

	for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		Vforce = st.Vforce[*siter][pin_index];
		Vrange = st.Vrange[*siter][pin_index];

		// The vforce and vrange values may vary per site, so we have to iterate:

		if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
		{
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Force current  value out of range.",
				hw_type,			// hardware type
				propMgr->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
				propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
	   			__FILE__, __LINE__);
			return false;
		}
	}
	return true;
} // ValidateVForceAndRange


//
// Validate the IClamps against constraints
//
bool DPIN96_PPMU_PR_FORCEV_SETUP::ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	double maxIClamp;
	double minIClamp;

	if(DEBUG_FLAG) printf("inside ValidateIClamps(pins, st) \n");

	// Check whether the Iclamps have been properly disabled.

	if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID))
	{
	        if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID))
	        {
	            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
	                            UTL_VOID, NO_SITES,
	                            propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
	                            propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
	                            __FILE__, __LINE__);
	            return false;
	        }

	        return true;
	}

	// Check the IClamps against their ranges constraints.

	if ( ! Dpin96PpmuIClampMin->Validate( pins, st.Iclampmin)
	             || ! Dpin96PpmuIClampMax->Validate( pins, st.Iclampmax))
	        return false;

	// Check if single-valued IClamps for improved performance:

	if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S && st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
	{
	        maxIClamp = std::max(std::min(st.Iclampmax.GetScalarValue(), DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
	        minIClamp = std::max(std::min(st.Iclampmin.GetScalarValue(), DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);

	        // Check the IClamps against their minimum separation constraint.

	        if ((maxIClamp - minIClamp) < DPIN96_PPMU_ICLAMP_DIFF_MIN )
	        {
	                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.",
	                                                  UTL_VOID, NO_SITES,
	                                                  propMgr->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(maxIClamp),
	                                                  propMgr->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(minIClamp),
	                                                  "Min separation constraint", FloatS( DPIN96_PPMU_ICLAMP_DIFF_MIN ),
	                                                  __FILE__, __LINE__);

	                return false;
	        }
	}
	else
	{       // The clamps are not single valued, we have to iterate:
	        utl_IPinMLIter      pIter;
	        utl_IRFloatM1DIter  maxiter (st.Iclampmax, pIter);
	        utl_IRFloatM1DIter  miniter (st.Iclampmin, pIter);

	        for ( pIter = pins.Begin(); !pIter.End(); pIter++ )
	        {
	                maxIClamp = std::max(std::min(*maxiter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
	                minIClamp = std::max(std::min(*miniter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);

	                // Check the IClamps against their minimum separation constraint.

	                if ( (maxIClamp - minIClamp) < DPIN96_PPMU_ICLAMP_DIFF_MIN )
	                {
	                          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.", *pIter,
	                                                          propMgr->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(minIClamp),
	                                                          propMgr->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(maxIClamp),
	                                                          "Min constraint", FloatS( DPIN96_PPMU_ICLAMP_DIFF_MIN ), __FILE__, __LINE__);
	                          return false;
	                }
	        }
	}

	if ( DEBUG_FLAG ) printf( "\n" );

	return true;
} // ValidateIClamps

//
// Validate the IClamps against constraints
//
bool DPIN96_PPMU_PR_FORCEV_SETUP::ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
	double maxIClamp;
	double minIClamp;

	if(DEBUG_FLAG) printf("inside ValidateIClamps(hw_type, pin_index, st) \n");

	// Check whether the Iclamps have been properly disabled.

	if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID)) {
	        if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID)) {
	            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
	                            UTL_VOID, NO_SITES,
	                            propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
	                            propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
	                            __FILE__, __LINE__);
	            return false;
	        }

	        return true;
	}

	// Check the IClamps against their ranges constraints.

	if (!Dpin96PpmuIClampMax->Validate(hw_type, st.Iclampmax[pin_index]) || !Dpin96PpmuIClampMin->Validate(hw_type, st.Iclampmin[pin_index]))
	      return false;

	// The IClamps may not be single valued for all sites, we have to iterate:

	SiteIter siter;

	for (siter = ActiveSites.Begin(); !siter.End(); ++siter) {
              maxIClamp = std::max(std::min(st.Iclampmax[*siter][pin_index], DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
	      minIClamp = std::max(std::min(st.Iclampmin[*siter][pin_index], DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);

	      // Check the IClamps against their minimum separation constraint.

	      if ((maxIClamp - minIClamp) < DPIN96_PPMU_ICLAMP_DIFF_MIN )
	      {
	          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	                          "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
	                          hw_type,                        // hardware type
	                          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS(minIClamp),
	                          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS(maxIClamp),
	                          "Min separation constraint", FloatS( DPIN96_PPMU_ICLAMP_DIFF_MIN ),
	                          __FILE__, __LINE__);

	          return false;
	      }
	}

	if ( DEBUG_FLAG ) printf( "\n" );

	return true;
}//ValidateIClamps


// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.

bool DPIN96_PPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
	bool sts = false;
   // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
   // can save the values into the property cache in the  event of data entry when the Write method will not be called.
	switch(st.Task)
	{
	case UTL_VI_FORCEV_TASK:
		{
			if(!Dpin96PpmuVForce->Validate( pins, st.Vforce))
				return false;
			if(!Dpin96PpmuVRange->Validate( pins, st.Vrange))
				return false;
		}
			return true;

	case UTL_VI_FORCEV_WITH_RANGE_TASK:
			return ValidateVForceAndRange(pins, st);
	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
			if (!ValidateVForceAndRange(pins, st))
				return false;
			return ValidateIClamps(pins, st);
	case UTL_VI_SET_ICLAMPS_TASK:
			return ValidateIClamps(pins, st);
	default:
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (FORCEV_SETUP)",
				NO_SITES,
				UTL_VOID,
	   		__FILE__, __LINE__);
	  return false;

	}//switch stmt
	return false; //The task is invalid:  the cases above will return true if valid.
}//bool Validate


// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.

bool DPIN96_PPMU_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
	//printf("inside UTL_VI_FORCEV_SETUP_STRUCT Validate  hw_type \n");
	// Call the validate methods of the atomic properties, for which
	// there have to be global references:
	switch(st.Task)
	{
	case UTL_VI_FORCEV_TASK:
		return Dpin96PpmuVForce->Validate(hw_type, st.Vforce[pin_index]);
	case UTL_VI_FORCEV_WITH_RANGE_TASK:
		return ValidateVForceAndRange( hw_type, pin_index, st);
	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
		if (!ValidateVForceAndRange( hw_type, pin_index, st))
			return false;
		return ValidateIClamps( hw_type, pin_index, st);
	case UTL_VI_SET_ICLAMPS_TASK:
		return ValidateIClamps( hw_type, pin_index, st);
	default:
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (FORCEV_SETUP)",
				NO_SITES,
				UTL_VOID,
	   		__FILE__, __LINE__);
	  return false;

	}//switch
	return false; //st->Task == ??   //default case return false
}//Validate


// This is the Do-It! method. This function may end up very long so please implement the separate
// tasks (if too many or too long) in separate functions.

void DPIN96_PPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef DP96_PPMU_DEBUG
        std::cout << "DPIN96_PPMU_PR_FORCEV_SETUP::Write" << std::endl;
#endif
	const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
	bool redundant = true;
	utl_IPinMLIter   piter;
	int instance;

	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	switch (st.Task)
	{
		case UTL_VI_FORCEV_TASK:
		case UTL_VI_FORCEV_WITH_RANGE_TASK:
		case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
		{
			Region_Timer rt ("DPIN96_PPMU_PR_FORCEV_SETUP::Write site loop", __FILE__, __LINE__, 0);
			
		bool clampsUsed = false;
		bool enableClamps = true;
		
		if (st.Task == UTL_VI_FORCEV_WITH_CLAMPS_TASK)
			clampsUsed = true;
		
		if (clampsUsed && (st.Iclampmax == UTL_VOID) && (st.Iclampmin == UTL_VOID))
			enableClamps = false;
		
		FloatM1D actualVrange(pins.GetNumPins());
		FloatM1D actualMaxClamp(pins.GetNumPins());
		FloatM1D actualMinClamp(pins.GetNumPins());
		
		bool isFirstRangeSet = false;
		bool isRangeScalar = true;
		double firstRange;
		double queuedDelay = 0.0;

		utl_IPinMLIter piter;
		utl_IRFloatM1DIter  userRangeIter(st.Vrange, piter);
		utl_IRFloatM1DIter  userMaxClampIter(st.Iclampmax, piter);
		utl_IRFloatM1DIter  userMinClampIter(st.Iclampmin, piter);
		utl_IRWFloatM1DIter vRangeIter(actualVrange, piter);
		utl_IRWFloatM1DIter maxClampIter(actualMaxClamp, piter);
		utl_IRWFloatM1DIter minClampIter(actualMinClamp, piter);

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();
			queuedDelay = std::max(queuedDelay, getDelayTime( instance ));

			// Save the first range value or check for scalar;
			*vRangeIter = ::getCacheVRange( *userRangeIter );

			        if (!isFirstRangeSet)
			        {
			                firstRange = *vRangeIter;
			                isFirstRangeSet = true;
			        }
			        else if (firstRange != *vRangeIter)
			                isRangeScalar = false;
				
			if (clampsUsed)
			{
				if (enableClamps)
				{
					*maxClampIter = std::max(std::min(*userMaxClampIter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
					*minClampIter = std::max(std::min(*userMinClampIter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
				
				}
				else
				{
					*maxClampIter     = DPIN96_PPMU_ICLAMP_MAX;
					*minClampIter     = DPIN96_PPMU_ICLAMP_MIN;
				}
				
				Dpin96PpmuIClampMax->SetCache ( instance, *maxClampIter );
				Dpin96PpmuIClampMin->SetCache ( instance, *minClampIter );	
			}
			if (Dpin96PpmuVClampEnabled->GetCache(instance))
				Dpin96PpmuVClampDisabledByForceV->SetCache(instance, true);
		}

		if (isRangeScalar)
			actualVrange = firstRange; // Set it to a scalar value if Vrange the same for all pins.

			UTL_SERIALIZER serializer(pins, forceCriteria);
			serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
		serializer.SetDouble(CRITERIA_ID_FORCE_RANGE, actualVrange);

		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

			
		for (iter.Begin(); !iter.End(); ++iter)
		{
			csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
			double force                 = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
			double range                 = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
			VI_MEASURE_TYPE measureType  = static_cast<VI_MEASURE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE));
			double hwRange               = ::getActualVrange(range);

				try
				{
#ifdef DP96_PPMU_DEBUG
					std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
					// Disable the VClamps
					instrument->disableVClamp( sigrefId );
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Disable VClamp" << endl;
#endif
					if( measureType == UTL::VI_MEASURE_I)
					{
						instrument->setPPmuForceMode( sigrefId, CSC::DMD::VFIM);
#ifdef DP96_PPMU_DEBUG
						std::cout << "PPMU: Force / Measure Mode = VFIM" << endl;
#endif
					}
					else
					{
						instrument->setPPmuForceMode( sigrefId, CSC::DMD::VFVM);
#ifdef DP96_PPMU_DEBUG
						std::cout << "PPMU: Force / Measure Mode = VFVM" << endl;
#endif
					}

					instrument->setVForce( sigrefId, hwRange, force );
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: VForce = " << force << "V, Rng " << range << "V" << endl;
#endif
				} // try
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
							propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
						"Hardware Range", FloatS(hwRange))
			} // for (iter.Begin(); !iter.End(); ++iter)

			if (queuedDelay > 0.0)
			        DelayManager->QueueSystemDelay(queuedDelay);

			break;
		}
		case UTL_VI_SET_ICLAMPS_TASK:
	{
		//bool clampEnabled;
		double clampMax, clampMin;
		utl_IRFloatM1DIter iclampminiter (st.Iclampmin, piter);
		utl_IRFloatM1DIter iclampmaxiter (st.Iclampmax, piter);

		// loop through active sites and set DMD HW sites

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
			instance    = (*piter).GetInstance();

			if ((st.Iclampmax == UTL_VOID) && (st.Iclampmin == UTL_VOID)) {
				//clampEnabled = false;
				clampMax = DPIN96_PPMU_ICLAMP_MAX;
				clampMin = DPIN96_PPMU_ICLAMP_MIN;
			}
			else {
				//clampEnabled = true;
				clampMin  = std::max(std::min(*iclampminiter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
				clampMax  = std::max(std::min(*iclampmaxiter, DPIN96_PPMU_ICLAMP_MAX), DPIN96_PPMU_ICLAMP_MIN);
			}

			//Dpin96PpmuIClampEnabled->SetCache( instance, clampEnabled );
			Dpin96PpmuIClampMin->SetCache ( instance, clampMin );
			Dpin96PpmuIClampMax->SetCache ( instance, clampMax );
		} // for (piter = pins.Begin(); !piter.End(); piter++)

		break;
	}
	}//switch;
  }//write



//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force I                    ---------------------------
//-----------------------------------------------------------------------------------------------------

//struct UTL_VI_FORCEI_SETUP_STRUCT
class DPIN96_PPMU_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force current setup
{
public:

	enum ForceCriteriaId {
                CRITERIA_ID_VCLAMP_MAX,
                CRITERIA_ID_VCLAMP_MIN,
                CRITERIA_ID_VCLAMP_ENABLED,
                CRITERIA_ID_FORCE_TYPE,
                CRITERIA_ID_FORCE_VALUE,
                CRITERIA_ID_FORCE_RANGE,
                CRITERIA_ID_MEASURE_TYPE
        };
	DPIN96_PPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
        {
        }

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;

private:
        void InitForceCriteria(UTL_SERIALIZE_CRITERIA& forceCriteria, bool clampsUsed, bool enableClamps)
        {
            // Setup Force Criteria
            forceCriteria.AddDouble(CRITERIA_ID_VCLAMP_MAX, UTL_CRITERION_SCALAR,  Dpin96PpmuVClampMax);
            forceCriteria.AddDouble(CRITERIA_ID_VCLAMP_MIN, UTL_CRITERION_SCALAR,  Dpin96PpmuVClampMin);

	   	if (clampsUsed) 
                	forceCriteria.AddBool(CRITERIA_ID_VCLAMP_ENABLED, UTL_CRITERION_CONSTANT,  Dpin96PpmuVClampEnabled, enableClamps);
            else
                forceCriteria.AddBool(CRITERIA_ID_VCLAMP_ENABLED, UTL_CRITERION_SCALAR,  Dpin96PpmuVClampEnabled);

            forceCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  Dpin96PpmuForceType, VI_FORCE_I);
            forceCriteria.AddDouble(CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR,  Dpin96PpmuIForce);
            forceCriteria.AddDouble(CRITERIA_ID_FORCE_RANGE, UTL_CRITERION_SCALAR,  Dpin96PpmuIRange);
            forceCriteria.AddInt(CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR,  Dpin96PpmuMeasureType);
        }

	void InitClampCriteria(UTL_SERIALIZE_CRITERIA& clampCriteria, bool enableClamps)
{
                 // Setup Clamp Criteria
                 clampCriteria.AddDouble(CRITERIA_ID_VCLAMP_MAX, UTL_CRITERION_SCALAR,  Dpin96PpmuVClampMax);
                 clampCriteria.AddDouble(CRITERIA_ID_VCLAMP_MIN, UTL_CRITERION_SCALAR,  Dpin96PpmuVClampMin);
                 clampCriteria.AddBool(CRITERIA_ID_VCLAMP_ENABLED, UTL_CRITERION_CONSTANT,  Dpin96PpmuVClampEnabled, enableClamps);
        }

	bool ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
	bool ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
	bool ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
	bool ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
} *Dpin96PpmuForceISetup = NULL;


bool DPIN96_PPMU_PR_FORCEI_SETUP::ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st)const
{
	double Iforce;
	double Irange;

	if(DEBUG_FLAG) printf("inside ValidateIForceAndRange(pins, st)\n");

	// First, validate Iforce and Irange against their range constraints

	if ( ! Dpin96PpmuIForce->Validate( pins, st.Iforce)
	                    || ! Dpin96PpmuIRange->Validate( pins, st.Irange))
	        return false;

		// Check if they are single-valued for improved performance:

	if (st.Iforce.GetDataConfig() == SV_SCALAR_S && st.Irange.GetDataConfig() == SV_SCALAR_S)
	{
		Iforce = st.Iforce.GetScalarValue();
		Irange = st.Irange.GetScalarValue();

		// Check to make sure Iforce values lie within the Irange value.

		if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
			                UTL_VOID,                       // no pin
			                NO_SITES,                       // no sites
			                propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
			                propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
			                __FILE__, __LINE__);
			return false;
		} //if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
	}//if (st.Iforce.GetDataConfig() == SV_SCALAR_S && st.Irange.GetDataConfig() == SV_SCALAR_S)
	else
	{   // The forces and ranges are not single valued, we have to iterate:
		utl_IPinMLIter      piter;
		utl_IRFloatM1DIter  ifiter (st.Iforce, piter),
				    iriter (st.Irange, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
		{
			Iforce = *ifiter;
			Irange = *iriter;

			// Check to make sure Iforce values lie within the Irange value.

			if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
			{
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
				                UTL_VOID,                       // no pin
				                NO_SITES,                       // no sites
				                propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
				                propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
				                __FILE__, __LINE__);
				return false;
			} // if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
		} // for (piter = pins.Begin() ; !piter.End() ; piter++)
	}//else
		return true;
}// ValidateIForceAndRange

//
// Validate the IFORCE value using the constraints and the current range value.
//
bool DPIN96_PPMU_PR_FORCEI_SETUP::ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	SiteIter siter;
	double Iforce;
	double Irange;

	if(DEBUG_FLAG) printf("inside ValidateIForceAndRange(hw_type, pin_index, st)\n");

	// First, validate Iforce and Irange against their range constraints

	if (!Dpin96PpmuIForce->Validate(hw_type, st.Iforce[pin_index])
	                || !Dpin96PpmuIRange->Validate(hw_type, st.Irange[pin_index]))
	        return false;

	// The forces and ranges may not have the same value for each site, we have to iterate:

	for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		Iforce = st.Iforce[*siter][pin_index];
		Irange = st.Irange[*siter][pin_index];

		// Check to make sure Iforce values lie within the Irange value.

		if (fabs(Iforce) > (fabs(Irange) + numeric_limits<double>::epsilon()))
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
			                UTL_VOID,                       // no pin
			                NO_SITES,                       // no sites
			                propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
			                propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
			                __FILE__, __LINE__);
			return false;
		}
	}
	return true;
} // ValidateIForceAndRange

//
// Validate the IFORCE value using the constraints and the current range value.
//
bool DPIN96_PPMU_PR_FORCEI_SETUP::ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	double maxVClamp;
	double minVClamp;

        if(DEBUG_FLAG) printf("inside ValidateVClamps \n");

	// First, check whether the Vclamps are disabled properly

	if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID))
	{
	        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID))
		{
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
		                        UTL_VOID, NO_SITES,
		                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
		                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
		                        __FILE__, __LINE__);
		        return false;
		}

		return true;
	}

	// Check the Max and Min Vclamps against their range constraints.

	if (!Dpin96PpmuVClampMin->Validate( pins, st.Vclampmin)
	                || !Dpin96PpmuVClampMax->Validate( pins, st.Vclampmax))
	        return false;

	// Let's say we have interdependent clamps. Check if they are single-valued for improved performance:

        if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S && st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
        {
		maxVClamp = std::max(std::min(st.Vclampmax.GetScalarValue(), DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
		minVClamp = std::max(std::min(st.Vclampmin.GetScalarValue(), DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);

		// Check whether the minumim separation constraint between Vclamps is satified

		if ((maxVClamp - minVClamp) < DPIN96_PPMU_VCLAMP_DIFF_MIN)
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
				UTL_VOID,			// no pin
				NO_SITES,			// no sites
				propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
				FloatS(minVClamp),
				propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
				FloatS(maxVClamp),
				"Min separation constraint",
				FloatS(DPIN96_PPMU_VCLAMP_DIFF_MIN),
				__FILE__, __LINE__);
			return false;
		}//if ((maxVClamp - minVClamp) < PIN96_PPMU_VCLAMP_DIFF_MIN)
        }//if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S && st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
        else
        {   // The clamps are not single valued, we have to iterate:

                utl_IPinMLIter      piter;
                utl_IRFloatM1DIter  maxiter (st.Vclampmax, piter),
                                                   miniter (st.Vclampmin, piter);

		for (piter = pins.Begin() ; !piter.End() ; piter++)
		{
			maxVClamp = std::max(std::min(*maxiter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
			minVClamp = std::max(std::min(*miniter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);

			// Check whether the minumim separation constraint between Vclamps is satified

			if ((maxVClamp - minVClamp) < DPIN96_PPMU_VCLAMP_DIFF_MIN)
                        {
                                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                                "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
                                                *piter,                 // pin/site info
                                                propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
						FloatS(minVClamp),
                                                propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
						FloatS(maxVClamp),
						"Min separation constraint",
						FloatS(DPIN96_PPMU_VCLAMP_DIFF_MIN),
						__FILE__, __LINE__);
				return false;
			}//if ((maxVClamp - minVClamp) < PIN96_PPMU_VCLAMP_DIFF_MIN)
		} // for
	}//else
	return true;
}// ValidateVClamps

//
// Validate the IFORCE value using the constraints and the current range value.
//
bool DPIN96_PPMU_PR_FORCEI_SETUP::ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
	SiteIter siter;
	double maxVClamp;
	double minVClamp;

        if(DEBUG_FLAG) printf("inside ValidateVClamps HT\n");

	// First, check whether the Vclamps are disabled properly

	if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID)) {
	        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID)) {
		           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
		                           UTL_VOID, NO_SITES,
		                           propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
		                           propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
		                           __FILE__, __LINE__);
		           return false;
		}
		return true;
	}

	// Check the Max and Min Vclamps against their range constraints.

	if (!Dpin96PpmuVClampMin->Validate(hw_type, st.Vclampmin[pin_index])
	                || !Dpin96PpmuVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
	      return false;

	// The clamps may not be single valued for all sites, we have to iterate:

	for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		maxVClamp = std::max(std::min(st.Vclampmax[*siter][pin_index], DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
		minVClamp = std::max(std::min(st.Vclampmin[*siter][pin_index], DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);

		// Check that the minumim separation constraint between Vclamps is satified

		if ((maxVClamp - minVClamp) < DPIN96_PPMU_VCLAMP_DIFF_MIN)
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
				hw_type,			// harddware type
				propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
				FloatS(minVClamp),
				propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
				FloatS(maxVClamp),
				"Min separation constraint",
				FloatS(DPIN96_PPMU_VCLAMP_DIFF_MIN),
				__FILE__, __LINE__);
			return false;
		}//if ((maxVClamp - minVClamp) < PIN96_PPMU_VCLAMP_DIFF_MIN)
        }//for (SiteIterator siter = ActiveSites.Begin(); !siter.End(); siter++)
        return true;
} // ValidateVClamps


bool DPIN96_PPMU_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
	const UTL_VI_FORCEI_SETUP_STRUCT& st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;
   // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
   // can save the values into the property cache in the  event of data entry when the Write method will not be called.
	switch(st.Task)
	{
	case UTL_VI_FORCEI_TASK:
		if (DEBUG_FLAG) printf( "Inside st.Task == UTL_VI_FORCEI_TASK\n"   );
		if(!Dpin96PpmuIForce->Validate(pins, st.Iforce))
			return false;
		if(!Dpin96PpmuIRange->Validate(pins, st.Irange))
			return false;
		return true;

	case UTL_VI_FORCEI_WITH_RANGE_TASK:
		if (DEBUG_FLAG) printf( "Inside st.Task == UTL_VI_FORCEI_WITH_RANGE_TASK\n"   );

		return ValidateIForceAndRange(pins, st);

	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		if (DEBUG_FLAG) printf( "Inside st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK\n"   );

		if (! ValidateIForceAndRange(pins, st) )
			return false;

		return ValidateVClamps(pins, st);

	case UTL_VI_SET_VCLAMPS_TASK:
	   if (DEBUG_FLAG) printf( " #### inside UTL_VI_SET_VCLAMPS_TASK before call to ValidateProperty \n"   );

		return ValidateVClamps(pins, st);
	default:
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (FORCEI_SETUP)",
				NO_SITES,
				UTL_VOID,
	   		__FILE__, __LINE__);
	  return false;
	}//switch

    return false;
}//Validate


bool DPIN96_PPMU_PR_FORCEI_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
	//printf("inside UTL_VI_FORCEI_SETUP_STRUCT Validate  hw_type \n");
	// Call the validate methods of the atomic properties, for which
	// there have to be global references:
	switch(st.Task)
	{
	case UTL_VI_FORCEI_TASK:
		return Dpin96PpmuIForce->Validate(hw_type, st.Iforce[pin_index]);

	case UTL_VI_FORCEI_WITH_RANGE_TASK:
		return ValidateIForceAndRange( hw_type, pin_index, st);

	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		if (! ValidateIForceAndRange( hw_type, pin_index, st) )
			return false;

		return ValidateVClamps( hw_type, pin_index, st);

	case UTL_VI_SET_VCLAMPS_TASK:
		return ValidateVClamps( hw_type, pin_index, st);

	default:
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (FORCEI_SETUP)",
				NO_SITES,
				UTL_VOID,
	   		__FILE__, __LINE__);
	  return false;
	}//switch

	return false; //st->Task == ??
}//Validate


void DPIN96_PPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef DP96_PPMU_DEBUG
        std::cout << "DPIN96_PPMU_PR_FORCEI_SETUP::Write" << endl;
#endif
	const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
	utl_IPinMLIter   piter;
	int instance;

	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	switch (st.Task)
	{
	case UTL_VI_FORCEI_TASK:
	case UTL_VI_FORCEI_WITH_RANGE_TASK:
	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
	{
		Region_Timer rt ("DPIN96_PPMU_PR_FORCEI_SETUP::Write site loop", __FILE__, __LINE__, 0);
		
		bool clampsUsed = false;
		bool enableClamps = true;
		
		if (st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK)
			clampsUsed = true;
		
		if (clampsUsed && (st.Vclampmax == UTL_VOID) && (st.Vclampmin == UTL_VOID))
			enableClamps = false;
		
		FloatM1D actualIrange(pins.GetNumPins());
		FloatM1D actualMaxClamp(pins.GetNumPins());
		FloatM1D actualMinClamp(pins.GetNumPins());
		
		bool isFirstRangeSet = false;
		bool isRangeScalar = true;
		bool isFirstMaxClampSet = false;
		bool isMaxClampScalar = true;
		bool isFirstMinClampSet = false;
		bool isMinClampScalar = true;
		double firstRange, firstMaxClamp, firstMinClamp;
		double queuedDelay = 0.0;
		
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter  userRangeIter(st.Irange, piter);
		utl_IRFloatM1DIter  userMaxClampIter(st.Vclampmax, piter);
		utl_IRFloatM1DIter  userMinClampIter(st.Vclampmin, piter);
		utl_IRWFloatM1DIter iRangeIter(actualIrange, piter);
		utl_IRWFloatM1DIter maxClampIter(actualMaxClamp, piter);
		utl_IRWFloatM1DIter minClampIter(actualMinClamp, piter);
		

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();
			queuedDelay = std::max(queuedDelay, getDelayTime( instance ));

			// Save the first range value or check for scalar;
			*iRangeIter = getActualIRange(*userRangeIter);

			if (!isFirstRangeSet)
			{
			        firstRange = *iRangeIter;
			        isFirstRangeSet = true;
			}
			else if (firstRange != *iRangeIter)
			        isRangeScalar = false;
				
			if (clampsUsed && enableClamps)
			{
				*maxClampIter = std::max(std::min(*userMaxClampIter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
				
				if (!isFirstMaxClampSet)
				{
			        	firstMaxClamp = *maxClampIter;
			        	isFirstMaxClampSet = true;
				}
				else if (firstMaxClamp != *maxClampIter)
			        	isMaxClampScalar = false;
				
				*minClampIter = std::max(std::min(*userMinClampIter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
				
				if (!isFirstMinClampSet)
				{
			        	firstMinClamp = *minClampIter;
			        	isFirstMinClampSet = true;
				}
				else if (firstMinClamp != *minClampIter)
			        	isMinClampScalar = false;
			}
			if (Dpin96PpmuVClampDisabledByForceV->GetCache(instance))
			{
				if (st.Task == UTL_VI_FORCEI_TASK || st.Task == UTL_VI_FORCEI_WITH_RANGE_TASK )
				{
					instrument->enableVClamp(UTL_DMDGetSignalID(*piter));
					Dpin96PpmuVClampEnabled->SetCache(instance, true);
				}
				Dpin96PpmuVClampDisabledByForceV->SetCache(instance, false);
			}
		}

		if (isRangeScalar)
			actualIrange = firstRange; // Set it to a scalar value if Irange the same for all pins.


		UTL_SERIALIZE_CRITERIA forceCriteria;

		InitForceCriteria(forceCriteria, clampsUsed, enableClamps);

		UTL_SERIALIZER serializer(pins, forceCriteria);
		serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);
		serializer.SetDouble(CRITERIA_ID_FORCE_RANGE, actualIrange);

		if (clampsUsed)
		{
			if (enableClamps)
			{
				if (isMaxClampScalar)
					actualMaxClamp = firstMaxClamp;
		
				if (isMinClampScalar)
					actualMinClamp = firstMinClamp;
			}
			else
			{
				actualMaxClamp = DPIN96_PPMU_VCLAMP_MAX;
				actualMinClamp = DPIN96_PPMU_VCLAMP_MIN;
			}
			
                        serializer.SetDouble(CRITERIA_ID_VCLAMP_MAX, actualMaxClamp);
		        serializer.SetDouble(CRITERIA_ID_VCLAMP_MIN, actualMinClamp);
		}

		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		for (iter.Begin(); !iter.End(); ++iter)
		{
			csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
			double force        = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
			double range        = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);

			VI_MEASURE_TYPE measureType  = static_cast<VI_MEASURE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE));

			try
			{
				// Change to force voltage mode
#ifdef DP96_PPMU_DEBUG
				std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
				if( measureType == UTL::VI_MEASURE_I)
				{
					instrument->setPPmuForceMode( sigrefId, CSC::DMD::IFIM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = IFIM" << endl;
#endif
				}
				else
				{
					instrument->setPPmuForceMode( sigrefId, CSC::DMD::IFVM);
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Force / Measure Mode = IFVM" << endl;
#endif
				}

				if (clampsUsed)
				{
					double clampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
					double clampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
					double vRange   = ::getActualVrange( clampMin, clampMax );

					instrument->setVClampHi( sigrefId, vRange, clampMax );
					instrument->setVClampLo( sigrefId, vRange, clampMin );

#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Vclamp MAX = " << clampMax << "V, Rng " << vRange << "V" << std::endl;
					std::cout << "PPMU: Vclamp MIN = " << clampMin << "V, Rng " << vRange << "V" << std::endl;
#endif
					if (enableClamps)
					{
					instrument->enableVClamp( sigrefId );
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Vclamps Enabled" << std::endl;
#endif
				}
					else 
					{
						instrument->disableVClamp( sigrefId );
#ifdef DP96_PPMU_DEBUG
						std::cout << "PPMU: Vclamps Disabled" << std::endl;
#endif					
					}
				}

				instrument->setIForce( sigrefId, range, force );
#ifdef DP96_PPMU_DEBUG
				std::cout << "PPMU: IForce = " << force << "A, Rng " << range << "A" << endl;
#endif
				if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
				{
                    utl_IPinML ipins(iter.GetIPinML());
                    for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
				        {
				                int instance = (*piter).GetInstance();
				                Dpin96PpmuMeasureIRange->SetCache(instance, range);
				        }
				}
				else
				{
				        int instance = iter.GetPinSRec().GetInstance();
				        Dpin96PpmuMeasureIRange->SetCache(instance, range);
				}
			} // try
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
						propMgr->GetPropertyName(VI_PR_VFORCE), st.Iforce,
						propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Irange,
						"Hardware Range", actualIrange)
		} // for (iter.Begin(); !iter.End(); ++iter)

		if (queuedDelay > 0.0)
			DelayManager->QueueSystemDelay(queuedDelay);

		break;
	}
	case UTL_VI_SET_VCLAMPS_TASK:
	{
		Region_Timer rt ("DPIN96_PPMU_PR_FORCEI_SETUP::Write site loop", __FILE__, __LINE__, 0);
		
		bool enableClamps = true;

		if ((st.Vclampmax == UTL_VOID) && (st.Vclampmin == UTL_VOID))
			enableClamps = false;
		
		FloatM1D actualMaxClamp(pins.GetNumPins());
		FloatM1D actualMinClamp(pins.GetNumPins());
		
		bool isFirstMaxClampSet = false;
		bool isMaxClampScalar = true;
		bool isFirstMinClampSet = false;
		bool isMinClampScalar = true;
		double firstMaxClamp, firstMinClamp;
		double queuedDelay = 0.0;
		
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter  userMaxClampIter(st.Vclampmax, piter);
		utl_IRFloatM1DIter  userMinClampIter(st.Vclampmin, piter);
		utl_IRWFloatM1DIter maxClampIter(actualMaxClamp, piter);
		utl_IRWFloatM1DIter minClampIter(actualMinClamp, piter);
		
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();
			queuedDelay = std::max(queuedDelay, getDelayTime( instance ));
			
			if (enableClamps)
			{
				
				*maxClampIter = std::max(std::min(*userMaxClampIter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
				
				if (!isFirstMaxClampSet)
				{
			       		firstMaxClamp = *maxClampIter;
			       		isFirstMaxClampSet = true;
				}
				else if (firstMaxClamp != *maxClampIter)
			      	 	isMaxClampScalar = false;
				
				*minClampIter = std::max(std::min(*userMinClampIter, DPIN96_PPMU_VCLAMP_MAX), DPIN96_PPMU_VCLAMP_MIN);
				
				if (!isFirstMinClampSet)
				{
			       		firstMinClamp = *minClampIter;
			       		isFirstMinClampSet = true;
				}
				else if (firstMinClamp != *minClampIter)
			   	    	isMinClampScalar = false;
			}

			if (Dpin96PpmuVClampDisabledByForceV->GetCache(instance))
			{
				Dpin96PpmuVClampDisabledByForceV->SetCache(instance, false);
			}
		}

		if (enableClamps)
		{
			if (isMaxClampScalar)
				actualMaxClamp = firstMaxClamp;
		
			if (isMinClampScalar)
				actualMinClamp = firstMinClamp;
		}
		else
		{
			actualMaxClamp = DPIN96_PPMU_VCLAMP_MAX;
			actualMinClamp = DPIN96_PPMU_VCLAMP_MIN;
		}

		UTL_SERIALIZE_CRITERIA clampCriteria;
		InitClampCriteria(clampCriteria, enableClamps);

		UTL_SERIALIZER serializer(pins, clampCriteria);

		serializer.SetDouble(CRITERIA_ID_VCLAMP_MAX, actualMaxClamp);
		serializer.SetDouble(CRITERIA_ID_VCLAMP_MIN, actualMinClamp);

		UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

		for (iter.Begin(); !iter.End(); ++iter)
		{
			csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
			double clampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
			double clampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
			double vRange   = ::getActualVrange( clampMin, clampMax );

			try
			{
				instrument->setVClampHi( sigrefId, vRange, clampMax );
				instrument->setVClampLo( sigrefId, vRange, clampMin );
#ifdef DP96_PPMU_DEBUG
				std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
				std::cout << "PPMU: Vclamp MAX = " << clampMax << "V, Rng " << vRange << "V" << endl;
				std::cout << "PPMU: Vclamp MIN = " << clampMin << "V, Rng " << vRange << "V" << endl;
#endif
				
				if (enableClamps)
				{
					instrument->enableVClamp( sigrefId );
#ifdef DP96_PPMU_DEBUG
				std::cout << "PPMU: Vclamps Enabled" << endl;
#endif
				}
				else
				{
					instrument->disableVClamp( sigrefId );
#ifdef DP96_PPMU_DEBUG
					std::cout << "PPMU: Vclamps Disabled" << endl;
#endif
				}
				
			} // try
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
						propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
						propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
						"Hardware Range", FloatS(vRange))
		} // for (iter.Begin(); !iter.End(); ++iter)

		if (queuedDelay > 0.0)
			DelayManager->QueueSystemDelay(queuedDelay);

		break;
	}
	}//switch;
}//write


//-----------------------------------------------------------------------------------------------------
//----------------------------                    Measure                  ----------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
        enum MeasureCriteriaId {
                CRITERIA_ID_FORCE_TYPE,
                CRITERIA_ID_MEASURE_TYPE,
                CRITERIA_ID_MEASURE_MODE,
                CRITERIA_ID_SAMPLES,
                CRITERIA_ID_DELAY,
		CRITERIA_ID_MEASURE_RANGE,
		CRITERIA_ID_IFORCE
        };

        enum RangeICriteriaId {
                CRITERIA_ID_VFORCE_TYPE,
                CRITERIA_ID_MEASURE_IRANGE,
		CRITERIA_ID_IFORCE_VALUE
        };

        DPIN96_PPMU_PR_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
                : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
        {
                rangeICriteria.AddInt(CRITERIA_ID_VFORCE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuForceType);
		rangeICriteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, Dpin96PpmuIRange);
		rangeICriteria.AddDouble(CRITERIA_ID_IFORCE_VALUE, UTL_CRITERION_CONSTANT, Dpin96PpmuIForce, 0.0);

		msFMMCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuForceType);
		msFMMCriteria.AddInt(CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureType);
		msFMMCriteria.AddInt(CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureMode);

		msFullCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuForceType);
		msFullCriteria.AddInt(CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureType);
		msFullCriteria.AddInt(CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureMode);
		msFullCriteria.AddUnsigned(CRITERIA_ID_SAMPLES, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureSamples);
		msFullCriteria.AddDouble(CRITERIA_ID_DELAY, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureDelay);
		msFullCriteria.AddDouble(CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, Dpin96PpmuIRange);

		msWORangeCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuForceType);
		msWORangeCriteria.AddInt(CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureType);
		msWORangeCriteria.AddInt(CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureMode);
		msWORangeCriteria.AddUnsigned(CRITERIA_ID_SAMPLES, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureSamples);
		msWORangeCriteria.AddDouble(CRITERIA_ID_DELAY, UTL_CRITERION_SCALAR, Dpin96PpmuMeasureDelay);

        }

        bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        void SetMeasureIRange(const utl_IPinML& pins, const FloatM1D& range);

protected:
        bool CheckSamplesCount( const utl_IPinML& pins, const VIMeasureModeM1D& measMode ) const;
        bool CheckSamplesCount( const utl_IPinML& pins, const UnsignedM1D& samples ) const;
        bool CheckSamplesCount( const utl_IPinML& pins, const VIMeasureModeM1D& measMode, const UnsignedM1D& samples ) const;

private:
        UTL_SERIALIZE_CRITERIA rangeICriteria, msFMMCriteria, msFullCriteria, msWORangeCriteria;
} *Dpin96PpmuMeasureSetup = NULL;



//  double MeasureAverage(CSCInstrumentType *instrument, csc::SignalID &sigrefID, int instance)
//	{
//    	// FIXME: The new firmware allows the ADC to measure multiple channels
//        // sequentially. This needs to be implemented. Also the measure method
//        // (serial/parallel) has to be implemented such that if the pins belong
//        // to different cards, the cards should be set up to measure in
//        // parallel. Keep in mind that at present the MON-OE switch must be
//        // disconnected after the measurement, otherwise if left connected and
//        // the site context changes, the connectADC function won't be able to
//        // disconnect it.
//
//        DelayManager->WaitForSystem();
//		instrument->connectADC (sigrefID);
//		DelayManager->Wait( ADC_CONNECT_DELAY );
//
//		double 	raw_result, real_result;
//        double 	sum = 0;
//        double 	range, force;
//        int 	i;
//
//		unsigned avg = Dpin96PpmuMeasureSamples->GetCache(instance);
//		switch (Dpin96PpmuMeasureType->GetCache(instance))
//		{
//			case UTL::VI_MEASURE_V:
//            	range = DPIN96_VRANGE_8V;
//				for (i = 0; i < avg; i++)
//        		{
//					instrument->startADCConversion (sigrefID);
//					DelayManager->Wait( ADC_MEASURE_DELAY );
//					instrument->getADCMeasResult (sigrefID, raw_result);
//        instrument->convertRawVMeasToPPmuVMeas (sigrefID, raw_result, range, real_result);
//                    sum += real_result;
//                }
//                break;
//			case UTL::VI_MEASURE_I:
//            	range = Dpin96PpmuIRange->GetCache (instance);
//            	force = Dpin96PpmuVForce->GetCache (instance);
//				for (i = 0; i < avg; i++)
//        		{
//					instrument->startADCConversion (sigrefID);
//					DelayManager->Wait( ADC_MEASURE_DELAY );
//					instrument->getADCMeasResult (sigrefID, raw_result);
//                	instrument->convertRawIMeasToPPmuIMeas (sigrefID,
//                    	raw_result, range, force, real_result);
//                    sum += real_result;
//                }
//                break;
//        }
//		instrument->disconnectADC (sigrefID);
//        sum /= avg;
//		return (sum > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
//				sum < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
//				Dpin96PpmuMeasureInvalid->GetCache (instance): sum;
//	}

// for UTL_VI_ATOMIC_MEASURE_START_TASK
bool DPIN96_PPMU_PR_MEASURE_SETUP::CheckSamplesCount( const utl_IPinML& pins, const VIMeasureModeM1D& measMode ) const
{
	utl_IPinMLIter 		piter;
	utl_IREnumM1DIter 	mmiter ( measMode, piter);
	int					nSamples;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		nSamples = Dpin96PpmuMeasureSamples->GetCache ((*piter).GetInstance());
		if( (*mmiter ) == VI_MEASURE_SAMPLES && nSamples > 256 )
		{
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"The samples count max value is 256 in the Measure_Samples case.",
				*piter,
				"Samples count", IntS(nSamples),
				__FILE__, __LINE__);
			return false;
		}
	}
	return true;
}



//for UTL_VI_MEASURE_SAMPLES_TASK
bool DPIN96_PPMU_PR_MEASURE_SETUP::CheckSamplesCount( const utl_IPinML& pins, const UnsignedM1D& samples ) const
{
	utl_IPinMLIter 		piter;
	utl_IRUnsignedM1DIter 	siter ( samples, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		if( Dpin96PpmuMeasureMode->GetCache ((*piter).GetInstance()) == VI_MEASURE_SAMPLES && (*siter) > 256 )
		{
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"The samples count max value is 256 in the Measure_Samples case.",
				*piter,
				"Samples count", IntS(*siter),
				__FILE__, __LINE__);
			return false;
		}
	}
	return true;
}



//for UTL_VI_MEASURE_START_TASK
bool DPIN96_PPMU_PR_MEASURE_SETUP::CheckSamplesCount( const utl_IPinML& pins, const VIMeasureModeM1D& measMode, const UnsignedM1D& samples ) const
{
	utl_IPinMLIter 		piter;
	utl_IRUnsignedM1DIter 	siter ( samples, piter);
	utl_IREnumM1DIter 	mmiter ( measMode, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		if( (*mmiter ) == VI_MEASURE_SAMPLES && (*siter) > 256 )
		{
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"The samples count max value is 256 in the Measure_Samples case.",
				*piter,
				"Samples count", IntS(*siter),
				__FILE__, __LINE__);
			return false;
		}
	}
	return true;
}

void DPIN96_PPMU_PR_MEASURE_SETUP::SetMeasureIRange (const utl_IPinML& pins, const FloatM1D& range)
{
	// The measure range needs the setIForce API to be called and we
	// need to determine the force I value. It can be 0 for FV pins and
	// has to remain unchanged for the FI pins. The range should not change
	// for the FI pins too.
#ifdef DP96_PPMU_DEBUG
        std::cout << "DPIN96_PPMU_PR_MEASURE_SETUP::SetMeasureIRange" << endl;
#endif
	Region_Timer rt("Set Measure I Range", __FILE__, __LINE__, 0);

	CSCInstrumentType       *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
    if (!instrument)
    {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl; //throw error
        return;
    }
	bool isFirstRangeSet = false;
	bool isRangeScalar = true;
	double firstRange = 0.0;

	FloatM1D actualIrange(pins.GetNumPins());

	{
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter  userRangeIter(range, piter);
		utl_IRWFloatM1DIter iRangeIter(actualIrange, piter);
		bool isForceIScalar = true;

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();

			VI_FORCE_TYPE oldIForceType = Dpin96PpmuForceType->GetCache(instance);

			if (oldIForceType == VI_FORCE_I)
			        *iRangeIter = Dpin96PpmuIRange->GetCache(instance);
			else 
			{
			        *iRangeIter = getActualIRange(*userRangeIter);
				isForceIScalar = false;
			}

			if (!isFirstRangeSet)
			{
			        firstRange = *iRangeIter;
				isFirstRangeSet = true;
			}
			else if (firstRange != *iRangeIter)
			        isRangeScalar = false;
		}

		if (isForceIScalar)
		       return;

		if (isRangeScalar)
		  actualIrange = firstRange; // Set it to a scalar value if Irange the same for all pins.
	}

	UTL_SERIALIZER serializer(pins, rangeICriteria);
	serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, actualIrange);
	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

	double queuedDelay = 0.0;

	for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
	{
		csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
		VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_VFORCE_TYPE));
		double irange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
					
		try
		{
		if (forceType != VI_FORCE_I)
		{
#ifdef DP96_PPMU_DEBUG
				std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
				// Setup Irange for Measurement

				instrument->setIForce (sigrefId, irange, 0.0);
#ifdef DP96_PPMU_DEBUG
				std::cout << "PPMU: I Measure Rng = " << irange << "A" << endl;
				std::cout << "PPMU: ForceI = 0.0A, Rng " << irange << "A" << endl;
#endif
				queuedDelay = std::max(queuedDelay, getDelayTime(irange));

				if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
				{
                    utl_IPinML ipins(iter.GetIPinML());
                    for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
					{
					        int instance = (*piter).GetInstance();
						Dpin96PpmuIRange->SetCache(instance, irange);
						Dpin96PpmuMeasureIRange->SetCache(instance, irange);
						Dpin96PpmuIForce->SetCache(instance, 0.0);
					}
				}
				else
				{
				        int instance = iter.GetPinSRec().GetInstance();
					Dpin96PpmuIRange->SetCache(instance, irange);
					Dpin96PpmuMeasureIRange->SetCache(instance, irange);
					Dpin96PpmuIForce->SetCache(instance, 0.0);
				}
			}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
						  propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), FloatS(irange))
	} // for (iter.Begin(); !iter.End(); ++iter)

	if (queuedDelay > 0.0)
	        DelayManager->QueueSystemDelay(queuedDelay);
}


bool DPIN96_PPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	if(DEBUG_FLAG)
		printf("DPIN96_PPMU_PR_MEASURE_SETUP Validate  \n ");

	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	switch(st.Task)
	{
	case UTL_VI_MEASURE_START_TASK:
	{
		VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
		if ( !propMgr->ValidateProperty( VI_PR_MEASURE_TYPE, pins, measType )
			|| !propMgr->ValidateProperty( VI_PR_MEASURE_MODE, pins, st.MeasMode )
			|| !propMgr->ValidateProperty( VI_PR_MEASURE_DELAY, pins, st.Delay )
			|| !propMgr->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples )
			|| !CheckSamplesCount( pins, st.MeasMode, st.Samples ) )
			return false;
		}

		if(st.MeasType == VI_MEASURE_V)
			return (propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range)) ? true: false;

	// Fall through to the measure I range check:
	case UTL_VI_MEASURE_IRANGE_TASK:
	{
		// Validate the range in all cases. Use the IForceRange property so that
		// the prop man can save the value into the cache in data entry mode.


		if (!propMgr->ValidateProperty (VI_PR_IFORCE_RANGE, pins, st.Range))
			return false;
		if (st.IsCalledFromMclExecutive) break;

		VIForceTypeM1D forceTypes;

		if (!Dpin96PpmuForceType->GetScalar (pins, forceTypes) ||
						forceTypes.GetScalarValue() == VI_FORCE_I)
		{
			// Either the force type is mixed or the force I value can be so
			// we will serialize in these corner cases.
			// We need to check here that if in FI mode the measure range is
			// smaller than the force range.

			utl_IPinMLIter          piter;
			utl_IREnumM1DIter       ftiter (forceTypes, piter);
			utl_IRFloatM1DIter      riter  (st.Range, piter);

			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				double firange = Dpin96PpmuIRange->GetCache ((*piter).GetInstance());

				if (*ftiter == VI_FORCE_I && *riter > firange)
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"The measure range cannot exceed the force range in force current mode.",
						*piter,
						"Measure range", FloatS (*riter),
						"Force range", FloatS (firange),
						__FILE__, __LINE__);
					return false;
				}
			}
		}

		break;
	}
	case UTL_VI_ATOMIC_MEASURE_START_TASK:
	{
		VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));

		if ( !propMgr->ValidateProperty( VI_PR_MEASURE_TYPE, pins, measType )
				|| !propMgr->ValidateProperty( VI_PR_MEASURE_MODE, pins, st.MeasMode )
				|| !CheckSamplesCount( pins, st.MeasMode ) )
			return false;
			break;
		}
	case UTL_VI_MEASURE_VRANGE_TASK:
		if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range) )
			return false;

		break;

	case UTL_VI_MEASURE_SAMPLES_TASK:
		if ( !propMgr->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples )
				|| !CheckSamplesCount( pins, st.Samples ) )
			return false;

		break;

	case UTL_VI_MEASURE_DELAY_TASK:
		if ( !propMgr->ValidateProperty( VI_PR_MEASURE_DELAY, pins, st.Delay ) )
			return false;

		break;

	case UTL_VI_MEASURE_VSAMPLES_TASK:
	case UTL_VI_MEASURE_ISAMPLES_TASK:
	case UTL_VI_MEASURE_FILTER_TASK:
	case UTL_VI_MEASURE_VAVERAGE_TASK:
	case UTL_VI_MEASURE_IAVERAGE_TASK:
		// nothing to validate
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DPIN96_PPMU_PR_MEASURE_SETUP)",
				NO_SITES,
				UTL_VOID,
				__FILE__, __LINE__);
		return false;
	} // switch(st.Task)

	return true;
} // bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const



bool DPIN96_PPMU_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	if(DEBUG_FLAG)
		printf("DPIN96_PPMU_PR_MEASURE_SETUP Validate hdw type \n ");

	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	switch(st.Task)
	{
	case UTL_VI_MEASURE_START_TASK:
	{
		if (!Dpin96PpmuMeasureType->Validate(hw_type, st.MeasType )
				|| !Dpin96PpmuMeasureMode->Validate(hw_type, st.MeasMode[pin_index])
				|| !Dpin96PpmuMeasureDelay->Validate(hw_type, st.Delay[pin_index])
				|| !Dpin96PpmuMeasureSamples->Validate(hw_type, st.Samples[pin_index]))
			return false;

		if( st.MeasType == VI_MEASURE_SAMPLES && st.Samples[pin_index] > 256)
			return false;

		if(st.MeasType == VI_MEASURE_I )
		{
			if (!Dpin96PpmuIRange->Validate(hw_type, st.Range[pin_index]))
				return false;
		}
		else
		{
			if (!Dpin96PpmuMeasureVRange->Validate(hw_type, st.Range[pin_index]))
				return false;
		}
		break;
	}
	case UTL_VI_ATOMIC_MEASURE_START_TASK:
		if (!Dpin96PpmuMeasureType->Validate(hw_type, st.MeasType )
				|| !Dpin96PpmuMeasureMode->Validate(hw_type, st.MeasMode[pin_index]))
			return false;

		if( st.MeasType == VI_MEASURE_SAMPLES && st.Samples[pin_index] > 256)
			return false;

		break;

	case UTL_VI_MEASURE_VRANGE_TASK:
		if (!Dpin96PpmuMeasureVRange->Validate(hw_type, st.Range[pin_index]))
			return false;

		break;


	case UTL_VI_MEASURE_IRANGE_TASK:
		if (!Dpin96PpmuIRange->Validate(hw_type, st.Range[pin_index]) )
			return false;

		break;

	case UTL_VI_MEASURE_SAMPLES_TASK:
		if (!Dpin96PpmuMeasureSamples->Validate(hw_type, st.Samples[pin_index]) )
			return false;

		break;

	case UTL_VI_MEASURE_DELAY_TASK:
		if (!Dpin96PpmuMeasureDelay->Validate(hw_type, st.Delay[pin_index]) )
			return false;

		break;

	case UTL_VI_MEASURE_FILTER_TASK:
	case UTL_VI_MEASURE_VAVERAGE_TASK:
	case UTL_VI_MEASURE_VSAMPLES_TASK:
	case UTL_VI_MEASURE_IAVERAGE_TASK:
	case UTL_VI_MEASURE_ISAMPLES_TASK:
		break;

	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DPIN96_PPMU_PR_MEASURE_SETUP)",
				NO_SITES,
				UTL_VOID,
				__FILE__, __LINE__);
		return false;
	} // switch(st.Task)

	return true;
} // bool DPIN96_PPMU_PR_MEASURE_SETUP::Validate (int hw_type, ......



void DPIN96_PPMU_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef DP96_PPMU_DEBUG
        std::cout << "DPIN96_PPMU_PR_MEASURE_SETUP::Write" << endl;
#endif
	if(DEBUG_FLAG)
		printf("DPIN96_PPMU_PR_MEASURE_SETUP Write  \n ");
	const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

	//VIMeasureTypeS		mtScalarValue = st.MeasType.GetScalarValue();
	utl_IPinMLIter 		piter;
	int instance;

	CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();

	if (!instrument) {
		std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	switch(st.Task)
	{
	case UTL_VI_MEASURE_START_TASK:
	{
		ProfilerTimer pt("UTL_VI_MEASURE_START_TASK", __FILE__, __LINE__, 0);

		if(DEBUG_FLAG)
		        printf("case UTL_VI_MEASURE_START_TASK \n");

		g_bStart = true;

		{
			Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);
			bool isFirstRangeSet = false;
			bool isRangeScalar = true;
			bool isForceIScalar = true;
			double firstRange = 0.0;
			FloatM1D actualIrange(pins.GetNumPins());
			

			VI_MEASURE_TYPE measureType = st.MeasType.GetScalarValue();
			VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), measureType );
			if (measureType == VI_MEASURE_I)
			{
			        utl_IPinMLIter piter;
				utl_IRFloatM1DIter  userRangeIter(st.Range, piter);
				utl_IRWFloatM1DIter iRangeIter(actualIrange, piter);

			  	for (piter = pins.Begin(); !piter.End(); piter++)
				{
				        int instance = (*piter).GetInstance();

					VI_FORCE_TYPE oldIForceType = Dpin96PpmuForceType->GetCache(instance);

					if (oldIForceType == VI_FORCE_I)
					        *iRangeIter = Dpin96PpmuIRange->GetCache(instance);
					else
					{
						*iRangeIter = getActualIRange(*userRangeIter);
						isForceIScalar = false;
					}

					if (!isFirstRangeSet)
					{
					  firstRange = *iRangeIter;
					  isFirstRangeSet = true;
					}
					else if (firstRange != *iRangeIter)
					  isRangeScalar = false;
				}

				if (isRangeScalar)
				        actualIrange = firstRange; // Set it to a scalar value if Irange the same for all pins.
			}

			bool isMeasureIRangeUsed = ((measureType == VI_MEASURE_I) && !isForceIScalar);

			UTL_SERIALIZER serializer(pins, msFullCriteria);
			serializer.SetInt(CRITERIA_ID_MEASURE_MODE, st.MeasMode);
			serializer.SetUnsigned(CRITERIA_ID_SAMPLES, st.Samples);
			serializer.SetDouble(CRITERIA_ID_DELAY, st.Delay);
			serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );

			if (isMeasureIRangeUsed)
			        serializer.SetDouble(CRITERIA_ID_MEASURE_RANGE, actualIrange);

			UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

			double queuedDelay = 0.0;
			

     			for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
			{
				csc::SignalID sigrefId      = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
				VI_FORCE_TYPE forceType     = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));
				VI_MEASURE_MODE measureMode = static_cast<VI_MEASURE_MODE>(iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE));
				unsigned int samples        = iter.GetNewUnsignedValue(CRITERIA_ID_SAMPLES);
				double delay                = iter.GetNewDoubleValue(CRITERIA_ID_DELAY);
				double irange;
				if (isMeasureIRangeUsed)
					irange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE);
				else
					irange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE);

				try
				{
#ifdef DP96_PPMU_DEBUG
                                        std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif				  
				        if ((measureType == VI_MEASURE_I) && (forceType != VI_FORCE_I)) 
					{
						instrument->setIForce (sigrefId, irange, 0.0);
#ifdef DP96_PPMU_DEBUG
						std::cout << "PPMU: I Measure Rng = " << irange << "A" << endl;
						std::cout << "PPMU: ForceI = 0.0A, Rng " << irange << "A" << endl;
#endif
						queuedDelay = std::max(queuedDelay, getDelayTime(irange));
					}

					setForceAndMeasureType(instrument, sigrefId, forceType, measureType);
					instrument->setupADC(sigrefId, samples, delay, measureMode == VI_MEASURE_AVERAGE);

					if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
					{
                        utl_IPinML ipins(iter.GetIPinML());
                        for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
						{
						        int instance = (*piter).GetInstance();

							if ((measureType == VI_MEASURE_I) && (forceType != VI_FORCE_I)) 
							{
								Dpin96PpmuIRange->SetCache(instance, irange);
								Dpin96PpmuIForce->SetCache(instance, 0.0);
							}

							Dpin96PpmuMeasureMode->SetCache(instance, measureMode);
							Dpin96PpmuMeasureSamples->SetCache(instance, samples);
							Dpin96PpmuMeasureDelay->SetCache(instance, delay);
						}
					}
					else
					{
					        int instance = iter.GetPinSRec().GetInstance();

					        if ((measureType == VI_MEASURE_I) && (forceType != VI_FORCE_I)) 
					        {
							Dpin96PpmuIRange->SetCache(instance, irange);
							Dpin96PpmuIForce->SetCache(instance, 0.0);
						}
					}
				}
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							  propMgr->GetPropertyName(VI_PR_MEASURE_MODE), IntS(measureMode),
							  propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(samples),
							  propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), FloatS(delay),
							  propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(measureType))
			} // for (iter.Begin(); !iter.End(); ++iter)
		
			if (queuedDelay > 0.0)
			         DelayManager->QueueSystemDelay(queuedDelay);
		}

		// the elements should be sorted from lowest to highest according to my information about maps, so there is no need to sort them to get the correct order
		{
			Region_Timer rt("Wait For Pending Delays", __FILE__, __LINE__, 0);
			DelayManager->WaitForSystem();
		}

		csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));

		try
		{
			if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
			{
				instrument->connectMultipleADC(sigrefID);
				DelayManager->Wait( POST_ADC_SETUP_DELAY );
				instrument->startADCConversion( sigrefID );
				DelayManager->QueueSystemDelay( ADC_MEASURE_DELAY );
			}
			else
			{
				instrument->connectADC(sigrefID);
				DelayManager->Wait( ADC_CONNECT_DELAY );
				instrument->startADCConversion();
				DelayManager->QueueSystemDelay( ADC_MEASURE_DELAY );
			}
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
					   "Connect and Start ADC Measure", IntS(1))

		break;
	}
	case UTL_VI_ATOMIC_MEASURE_START_TASK:
	{
		ProfilerTimer pt("UTL_VI_ATOMIC_MEASURE_START_TASK", __FILE__, __LINE__, 0);

		if(DEBUG_FLAG)
		        printf("case UTL_VI_ATOMIC_MEASURE_START_TASK \n");

		g_bStart = true;

		{
			Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);

			VI_MEASURE_TYPE measureType = st.MeasType.GetScalarValue();
			VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), measureType );
			UTL_SERIALIZER serializer(pins, msWORangeCriteria);
			serializer.SetInt(CRITERIA_ID_MEASURE_MODE, st.MeasMode);
			serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );
			UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

			double queuedDelay = 0.0;

			for (iter.Begin(); !iter.End(); ++iter)
			{
				csc::SignalID sigrefId      = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
				VI_FORCE_TYPE forceType     = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));
				VI_MEASURE_MODE measureMode = static_cast<VI_MEASURE_MODE>(iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE));
				unsigned int samples        = iter.GetNewUnsignedValue(CRITERIA_ID_SAMPLES);
				double delay                = iter.GetOldDoubleValue(CRITERIA_ID_DELAY);

				try
				{
					setForceAndMeasureType(instrument, sigrefId, forceType, measureType);
					instrument->setupADC(sigrefId, samples, delay, measureMode == VI_MEASURE_AVERAGE);
				}
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							  propMgr->GetPropertyName(VI_PR_MEASURE_MODE), IntS(measureMode),
							  propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(samples),
							  propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), FloatS(delay),
							  propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(measureType))
			} // for (iter.Begin(); !iter.End(); ++iter)
			
		
			if (queuedDelay > 0.0)
			         DelayManager->QueueSystemDelay(queuedDelay);
		}

		{
			Region_Timer rt("Wait For Pending Delays", __FILE__, __LINE__, 0);
			DelayManager->WaitForSystem();
		}

		csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));

		if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
		{
			instrument->connectMultipleADC(sigrefID);
			DelayManager->Wait( POST_ADC_SETUP_DELAY );
			instrument->startADCConversion( sigrefID );
			DelayManager->QueueSystemDelay( ADC_MEASURE_DELAY );
		}
		else
		{
			instrument->connectADC(sigrefID);
			DelayManager->Wait( ADC_CONNECT_DELAY );
			instrument->startADCConversion();
			DelayManager->QueueSystemDelay( ADC_MEASURE_DELAY );
		}

		break;
	}
	case UTL_VI_MEASURE_VRANGE_TASK:
		// It's just one 8V range - nothing to do.
		break;

	case UTL_VI_MEASURE_IRANGE_TASK:
		SetMeasureIRange (pins, st.Range);
		break;

	case UTL_VI_MEASURE_SAMPLES_TASK: {
			utl_IRUnsignedM1DIter	paramiter(st.Samples, piter);
			for (piter = pins.Begin() ; !piter.End() ; piter++)
				Dpin96PpmuMeasureSamples->SetCache ( (*piter).GetInstance(), *paramiter );
		}
		break;

	case UTL_VI_MEASURE_DELAY_TASK: {
			utl_IRFloatM1DIter 		paramiter(st.Delay, piter);
			for (piter = pins.Begin() ; !piter.End() ; piter++)
				Dpin96PpmuMeasureDelay->SetCache ( (*piter).GetInstance(), *paramiter );
		}
		break;

	case UTL_VI_MEASURE_FILTER_TASK: {
			utl_IRFloatM1DIter 		paramiter 		(st.FilterFrequency, piter);
			for (piter = pins.Begin() ; !piter.End() ; piter++)
				Dpin96PpmuMeasureFilterFreq->SetCache ( (*piter).GetInstance(), *paramiter );
		}
		break;

	case UTL_VI_MEASURE_VAVERAGE_TASK:
	{
		ProfilerTimer pt("UTL_VI_MEASURE_VAVERAGE_TASK", __FILE__, __LINE__, 0);
		if(DEBUG_FLAG)
			printf(" \n case UTL_VI_MEASURE_VAVERAGE_TASK \n");

		if (!DEBUG_FLAG) {
			if( UTL_PROPERTY_MANAGER::GetSimulation() ) // there is a failure in the simulator somewhere in here when sites are disabled. no point in getting measurements from the ADC in simulation and the busy bit will never clear, so skip the rest.
				return;
		}

		g_bStart = false;
		g_aResults1D.Resize(pins.GetNumPins());
		utl_IRWFloatM1DIter riter ( g_aResults1D, piter);
		double 	raw_result, real_result, range;
		CSC::DMD::CSCConnectStatus constat;

		if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
		{
			std::map<int, std::map< int, double*> > allBoardData;
			std::map<int, vector<double*> > instanceResults;
			std::map<int, std::map< int, double*> >::iterator  allBoardDataIter;
			std::map<int, double*>::iterator instanceValueIter;

			// add a map of instance to channel on board if the VPM has problems for some reason.
			// if the VPM doesn't work, use the alternate method
			//     instance, channel on board
			std::map<int, int> instanceNchannel;
			int nBoard, nChannel, instance;

			// Get the memory address in VPM of this pin group.
			// All we have to do for parallel measure is set the memory address point to this location.
			// The list of channels to be measured is already sitting there waiting for us to use them
			csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));
			csc::UINT16 sigGrp = getSignalGroup(sigrefID);
			int vpmAddress = sigGrp; // I am getting back a sigGrp > IC_VPM_User_StartGrp so don't need to " + IC_VPM_User_StartGrp;" // address in the VPM of this signal group, ICM_VPM_User_StartGrp is 4096

			{
				Region_Timer rt("Build allBoardData maps", __FILE__, __LINE__, 0);

				for (piter = pins.Begin(); !piter.End(); piter++)
				{
					instance = (*piter).GetInstance();
					nChannel = (*piter).GetBoardChannel();
					nBoard = (*piter).GetBoardSlot();
					allBoardData[nBoard][instance] = riter; // give a unique pointer to a double for a place holder. If more than one chan on a pin, will get the pointer to the last site's double*
					instanceResults[instance].push_back(riter); // give the pointer to the value passed in to the allBoardData map
					instanceNchannel[instance] = nChannel;
				}
			}
			{
				Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);

				VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), UTL::VI_MEASURE_V );
				UTL_SERIALIZER serializer(pins, msWORangeCriteria);
				serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );
				UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

				for (iter.Begin(); !iter.End(); ++iter)
				{
					csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
					VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));

					try
					{
#ifdef DP96_PPMU_DEBUG
						std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
						Region_Timer rt("setForceAndMeasureType", __FILE__, __LINE__, 0);
						// Change to force voltage mode
						setForceAndMeasureType(instrument, sigrefId, forceType, UTL::VI_MEASURE_V);
					} // try
					UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							propMgr->GetPropertyName(VI_PR_FORCE_TYPE), IntS(forceType),
							propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(UTL::VI_MEASURE_V))
				} // for (iter.Begin(); !iter.End(); ++iter)
			}

			// the elements should be sorted from lowest to highest according to my information about maps, so there is no need to sort them to get the correct order
			{
				Region_Timer rt("Wait For Pending Delays", __FILE__, __LINE__, 0);
				DelayManager->WaitForSystem();
			}

			// loop through the boards
			// for each board, write out channel specific information, e.g.  range, and fill in cache info
			// then start the measurement for the board, and move on to the next board so we get all the boards
			// measuring in parallel
			for (allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++ )
			{
				Region_Timer rt("Measure Setup", __FILE__, __LINE__, 0);
				unsigned int maxSamples = 0;
				double maxDelay = 0.0;
				nBoard = allBoardDataIter->first;

				{
					Region_Timer rt("Setup ADC Multi-Channel", __FILE__, __LINE__, 0);

					for ( instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++)
					{
					        // find the largest number of samples and delay.  These will have to be used for all the pins
					  int instance = instanceValueIter->first;
					  maxSamples = std::max(maxSamples, Dpin96PpmuMeasureSamples->GetCache( instance ));
					  maxDelay = std::max(maxDelay,  Dpin96PpmuMeasureDelay->GetCache( instance ));
					}


					instrument->setupADCMultiChannel(nBoard,
									 maxSamples,
									 maxDelay,
									 true ); // averaging
				}
				{
				Region_Timer rt("Connect ADC Multi-Channel", __FILE__, __LINE__, 0);

				// this is the preferred method.  The VPM should already have the channel map at the address associated with the pgid
				instrument->connectADCMultiChannel( nBoard, vpmAddress );// address in the VPM where the channel bit map is located
				}
			}

			DelayManager->Wait(POST_ADC_SETUP_DELAY);
			//DelayManager->Wait( ADC_CONNECT_DELAY );

			// now start all of the boards so they will do their measurements
			for( allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++ )
			{
				Region_Timer rt("Measure Start", __FILE__, __LINE__, 0);
				nBoard = allBoardDataIter->first;
				instrument->startADCMultiChannel ( nBoard, 1 ); // just need the board to start
			}

			// all the measurements for all the boards are started, now we wait for them to finish
			// then all the measurements are sitting in the FIFO for each board
			
			// iterate through the boards again.  we should never have to wait the ADC conversion time
			// since the time to setup all the later boards is probably more than the conversion time for the first board.
			bool firstBoard = true;
			//double *result;
			
			for (allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++)
			{
				Region_Timer rt("Measure V wait and get results", __FILE__, __LINE__, 0);

				if (firstBoard) { // only need to wait once, not for every board since they are all running in parallel
					DelayManager->Wait( ADC_MEASURE_DELAY );
					firstBoard = false;
				}

				nBoard = allBoardDataIter->first;

				if( UTL_PROPERTY_MANAGER::GetSimulation() )
				{
					// there is a failure in the simulator somewhere in here when sites are disabled. no point in getting measurements from the ADC in simulation and the busy bit will never clear, so skip the rest.
					// enhanced this so can do better debugging in simulation with the DEBUG_BIT turned on
					double tmpValue;
					tmpValue = -1e-2 + nBoard;
					for ( instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++)
					{
						*(instanceValueIter->second) = tmpValue;
						tmpValue -= 1e-2;
					}
				}
				else
				{
					Region_Timer rt("Measure V Wait and extract from FIFO", __FILE__, __LINE__, 0);
					instrument->getADCMeasMultiChannel( nBoard, allBoardDataIter->second ); // the method checks for busy
				}

				nBoard = allBoardDataIter->first;
				vector<double*>::iterator vit;

				for (instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++) {
					nChannel = instanceNchannel[instanceValueIter->first];
					instance = instanceValueIter->first;
					double &result = *(instanceValueIter->second);
					instrument->convertRawVMeasToPPmuVMeas( nBoard,
										(csc::Channel)nChannel,
										result,
										DPIN96_VRANGE_8V,
										result );

					if (result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
							result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
						result = Dpin96PpmuMeasureInvalid->GetCache (instance);

					// if the pin has the same channel for multiple sites, then fill in the rest of the results
					if (instanceResults[instance].size() > 1)
					{
						for ( vit = instanceResults[instance].begin() ; vit < instanceResults[instance].end(); vit++)
						{
							**vit = result;
						}
					}
				}
				//instrument->disconnectMultipleADC ( aTempBoardChan ); // this shouldd not be necessary
			} // fill in the result

		}// if measure_parallel
		else
		{
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			DelayManager->WaitForSystem();

			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
			{
				for (piter = pins.Begin( site ); !piter.End(); piter++)
				{
					csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));

					try
					{
						instance = (*piter).GetInstance();

						if( Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED )
						{
							setMeasureType( instrument, instance, sigrefID, UTL::VI_MEASURE_V);
							Dpin96PpmuMeasureType->SetCache( instance, UTL::VI_MEASURE_V );
							range = DPIN96_VRANGE_8V;
							instrument->setupADC ( sigrefID,
										Dpin96PpmuMeasureSamples->GetCache( instance ),
										Dpin96PpmuMeasureDelay->GetCache( instance ), true );
							instrument->connectADC ( sigrefID );
							DelayManager->Wait( ADC_CONNECT_DELAY );
							instrument->startADCConversion ();
							DelayManager->Wait( ADC_MEASURE_DELAY );
							instrument->getADCMeasResult ( raw_result );
							instrument->convertRawVMeasToPPmuVMeas (sigrefID, raw_result, range, real_result);
							instrument->disconnectADC (sigrefID);
							*riter = (real_result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
									real_result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
									Dpin96PpmuMeasureInvalid->GetCache (instance): real_result;
						}
						else
						{
							UTL_ReportError(UTL_ERR_INVALID_SETUP,
									"Measurement is not possible while the PPMU is disconnected",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
							*riter = Dpin96PpmuMeasureInvalid->GetCache( instance );
						}
					}
					catch (CSCErrorException &exc)
					{
						//THROW_FORMAT(exc);
					}
					CSCException::clearException();
				} // for (piter = pins.Begin( site ); !piter.End(); piter++)
			}
		}

		break;
	}

	case UTL_VI_MEASURE_IAVERAGE_TASK:
	{
		ProfilerTimer pt("UTL_VI_MEASURE_IAVERAGE_TASK", __FILE__, __LINE__, 0);
		if(DEBUG_FLAG)
			printf(" \n case UTL_VI_MEASURE_IAVERAGE_TASK \n");

		if (!DEBUG_FLAG) {
			if( UTL_PROPERTY_MANAGER::GetSimulation() ) // there is a failure in the simulator somewhere in here when sites are disabled. no point in getting measurements from the ADC in simulation and the busy bit will never clear, so skip the rest.
				return;
		}

		g_bStart = false;
		g_aResults1D.Resize( pins.GetNumPins() );

		utl_IRWFloatM1DIter riter ( g_aResults1D, piter);
		double 	raw_result, real_result, range, force;
		CSC::DMD::CSCConnectStatus constat;
			
		if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
		{
			std::map<int, std::map< int, double*> > allBoardData;
			std::map<int, vector<double*> > instanceResults;
			std::map<int, std::map< int, double*> >::iterator  allBoardDataIter;
			std::map<int, double*>::iterator instanceValueIter;

			// add a map of instance to channel on board if the VPM has problems for some reason.
			// if the VPM doesn't work, use the alternate method
			//     instance, channel on board
			std::map<int, int> instanceNchannel;
			int nBoard, nChannel, instance;

			// Get the memory address in VPM of this pin group.
			// All we have to do for parallel measure is set the memory address point to this location.
			// The list of channels to be measured is already sitting there waiting for us to use them
			csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));
			csc::UINT16 sigGrp = getSignalGroup(sigrefID);
			int vpmAddress = sigGrp; // I am getting back a sigGrp > IC_VPM_User_StartGrp so don't need to " + IC_VPM_User_StartGrp;" // address in the VPM of this signal group, ICM_VPM_User_StartGrp is 4096

			{
				Region_Timer rt("Build allBoardData Maps", __FILE__, __LINE__, 0);

				for (piter = pins.Begin(); !piter.End(); piter++)
				{
					instance = (*piter).GetInstance();
					nChannel = (*piter).GetBoardChannel();
					nBoard = (*piter).GetBoardSlot();
					allBoardData[nBoard][instance] = riter; // give a unique pointer to a double for a place holder. If more than one chan on a pin, will get the pointer to the last site's double*
					instanceResults[instance].push_back(riter); // give the pointer to the value passed in to the allBoardData map
					//cout << nBoard << " " << nChannel << " " << instance << " " << riter << endl;
					instanceNchannel[instance] = nChannel;
				}
			}
			{
				Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);

				VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), UTL::VI_MEASURE_I );
				UTL_SERIALIZER serializer(pins, msWORangeCriteria);
				serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );
				UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

				for (iter.Begin(); !iter.End(); ++iter)
				{
					csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
					VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));

					try
					{
#ifdef DP96_PPMU_DEBUG
						std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
						Region_Timer rt("setPPmuForceMode", __FILE__, __LINE__, 0);
						// Change to force voltage mode
						setForceAndMeasureType(instrument, sigrefId, forceType, UTL::VI_MEASURE_I);
					} // try
					UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
							          propMgr->GetPropertyName(VI_PR_FORCE_TYPE), IntS(forceType),
								  propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(UTL::VI_MEASURE_I))
				} // for (iter.Begin(); !iter.End(); ++iter)
			}

			// the elements should be sorted from lowest to highest according to my information about maps, so there is no need to sort them to get the correct order
			{
				Region_Timer rt("Wait For Pending Delays", __FILE__, __LINE__, 0);
				DelayManager->WaitForSystem();
			}

			// loop through the boards
			// for each board, write out channel specific information, e.g. current range, and fill in cache info
			// then start the measurement for the board, and move on to the next board so we get all the boards
			// measuring in parallel
			for (allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++ ) {
				Region_Timer rt("Measure Setup", __FILE__, __LINE__, 0);
				unsigned int maxSamples = 0;
				double maxDelay = 0.0;
				nBoard = allBoardDataIter->first;

				{
					Region_Timer rt("Setup ADC Multi-Channel", __FILE__, __LINE__, 0);

					for ( instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++)
					{
						// find the largest number of samples and delay.  These will have to be used for all the pins
						int instance = instanceValueIter->first;
						maxSamples = std::max(maxSamples, Dpin96PpmuMeasureSamples->GetCache( instance ));
						maxDelay = std::max(maxDelay,  Dpin96PpmuMeasureDelay->GetCache( instance ));
					}

					instrument->setupADCMultiChannel(nBoard,
									 maxSamples,
									 maxDelay,
									 true ); // averaging
				}
				{
				Region_Timer rt("Connect ADC Multi-Channel", __FILE__, __LINE__, 0);

				// this is the preferred method.  The VPM should already have the channel map at the address associated with the pgid
				instrument->connectADCMultiChannel( nBoard, vpmAddress );// address in the VPM where the channel bit map is located
				}
			}

			DelayManager->Wait(POST_ADC_SETUP_DELAY);
			//DelayManager->Wait( ADC_CONNECT_DELAY );

			// now start all of the boards so they will do their measurements

			for( allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++ )
			{
				Region_Timer rt("Measure Start", __FILE__, __LINE__, 0);
				nBoard = allBoardDataIter->first;
				instrument->startADCMultiChannel ( nBoard, 1 ); // just need the board to start
			}

			// all the measurements for all the boards are started, now we wait for them to finish
			// then all the measurements are sitting in the FIFO for each board
			
			// iterate through the boards again.  we should never have to wait the ADC conversion time
			// since the time to setup all the later boards is probably more than the conversion time for the first board.
			bool firstBoard = true;
			//double *result;
			
			for (allBoardDataIter = allBoardData.begin(); allBoardDataIter != allBoardData.end(); allBoardDataIter ++) {
				Region_Timer rt("Measure I wait and get results", __FILE__, __LINE__, 0);

				if (firstBoard) { // only need to wait once, not for every board since they are all running in parallel
					DelayManager->Wait( ADC_MEASURE_DELAY );
					firstBoard = false;
				}

				nBoard = allBoardDataIter->first;

				if( UTL_PROPERTY_MANAGER::GetSimulation() )
				{
					// there is a failure in the simulator somewhere in here when sites are disabled. no point in getting measurements from the ADC in simulation and the busy bit will never clear, so skip the rest.
					// enhanced this so can do better debugging in simulation with the DEBUG_BIT turned on
					double tmpValue;
					tmpValue = -1e-2 + nBoard;
					for ( instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++)
					{
						*(instanceValueIter->second) = tmpValue;
						tmpValue -= 1e-2;
					}
				}
				else
				{
					Region_Timer rt("Measure I Wait and extract from FIFO", __FILE__, __LINE__, 0);
					instrument->getADCMeasMultiChannel ( nBoard, allBoardDataIter->second ); // the method checks for busy
				}
				nBoard = allBoardDataIter->first;
				vector<double*>::iterator vit;

				for (instanceValueIter = allBoardDataIter->second.begin(); instanceValueIter != allBoardDataIter->second.end(); instanceValueIter++) {
					nChannel = instanceNchannel[instanceValueIter->first];
					instance = instanceValueIter->first;
					double &result = *(instanceValueIter->second);
					//csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
					instrument->convertRawIMeasToPPmuIMeas( nBoard,
										(csc::Channel)nChannel,
										result,
										Dpin96PpmuIRange->GetCache (instance),
										::getActualVrange(Dpin96PpmuVForce->GetCache (instance)),
										result );

					if (result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
							result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
						result = Dpin96PpmuMeasureInvalid->GetCache (instance);

					// if the pin has the same channel for multiple sites, then fill in the rest of the results
					if (instanceResults[instance].size() > 1)
					{
						for ( vit = instanceResults[instance].begin() ; vit < instanceResults[instance].end(); vit++)
						{
							**vit = result;
						}
					}
				}
				//instrument->disconnectMultipleADC ( aTempBoardChan ); // this shouldd not be necessary
			} // fill in the result
		} // if measure_parallel
		else // not measure_parallel
		{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				DelayManager->WaitForSystem();
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						try
						{
							instance = (*piter).GetInstance();
							if( Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED )
							{
								setMeasureType( instrument, instance, sigrefID, UTL::VI_MEASURE_I);
								Dpin96PpmuMeasureType->SetCache( instance, UTL::VI_MEASURE_I );
								range = Dpin96PpmuIRange->GetCache (instance);
								force = Dpin96PpmuVForce->GetCache (instance);
								instrument->setupADC ( sigrefID,
										Dpin96PpmuMeasureSamples->GetCache( instance ),
										Dpin96PpmuMeasureDelay->GetCache( instance ), true );
								instrument->connectADC (sigrefID);
								DelayManager->Wait( ADC_CONNECT_DELAY );
								instrument->startADCConversion ();
								DelayManager->Wait( ADC_MEASURE_DELAY );
								instrument->getADCMeasResult ( raw_result );
								instrument->convertRawIMeasToPPmuIMeas( sigrefID, raw_result, range, force, real_result);
								instrument->disconnectADC (sigrefID);
								*riter = (real_result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
										real_result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
										Dpin96PpmuMeasureInvalid->GetCache (instance): real_result;
							}
							else
							{
								UTL_ReportError(UTL_ERR_INVALID_SETUP,
									"Measurement is not possible while the PPMU is disconnected",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
								*riter = Dpin96PpmuMeasureInvalid->GetCache( instance );
							}
						}
						catch (CSCErrorException &exc)
						{
							//THROW_FORMAT(exc);
						}
						CSCException::clearException();
					} // for (piter = pins.Begin( site ); !piter.End(); piter++)
				}
			}
		}

		break;

	case UTL_VI_MEASURE_VSAMPLES_TASK:
	{
		ProfilerTimer pt("UTL_VI__MEASURE_VSAMPLES_TASK", __FILE__, __LINE__, 0);
		if(DEBUG_FLAG)
		        printf(" \n case UTL_VI_MEASURE_VSAMPLES_TASK \n");

		g_bStart = false;
		ResizeM2D( pins );
		if( UTL_PROPERTY_MANAGER::GetSimulation() )
			return;

		CSC::DMD::CSCConnectStatus constat;
		int instance, pinIndex;

		if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
		{
			// general map of boards and Channel-Value pairs per board, need for
			// organization of cycles
			std::map<int, vector< pair< csc::Channel, vector< double > > > > aBoardChanVal;
			std::map<int, vector< pair< csc::Channel, vector< double > > > >::iterator mapIter;
			vector< pair< csc::Channel, vector< double > > >::iterator chanValIter;
			// general map of boards and Channel-ADCSetup pairs per board, need for
			// organization of cycles
			std::map<int, vector< pair< csc::Channel, ADCSetup > > > aBoardChanSetup;
			// separate Values and Channel numbers arrays per cycle
			std::map<int, vector< double > *> aTempBoardVal;
			std::map<int, vector< double > *>::iterator iterTempBV;
			std::map<int, csc::Channel > aTempBoardChan;
			std::map<int, csc::Channel >::iterator aTempIter;

			// map of sites number and SiteCount-BitSet pairs
			// Note: c++0x in gcc4.4 appears to have an issue
			// with C arrays in pairs in maps. So using boost::array instead
			// which is equivalent to a C array, except encapsulated in a class
			// Performance will be identical to a C array
			typedef std::map<int, pair< int, boost::array<csc::UINT32,8> > > site_count_map_type;
			site_count_map_type aSiteCountBit;
			int nBoard, nChannel, nSiteCount = 0, nSamples;

			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					nSiteCount ++;
					site_count_map_type::mapped_type & count = aSiteCountBit[ site ];
					instrument->getQualifySite( count.first, count.second.c_array() );
				}
			}
			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						instance = (*piter).GetInstance();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						aBoardChanVal[ nBoard ].push_back( make_pair( nChannel, vector< double >() ) );
						aBoardChanSetup[ nBoard ].push_back( make_pair( nChannel,
												ADCSetup( site,
													  Dpin96PpmuMeasureSamples->GetCache( instance ),
													  Dpin96PpmuMeasureDelay->GetCache( instance ),
													  Dpin96PpmuMeasureVRange->GetCache (instance),
													  0.0,
													  Dpin96PpmuMeasureInvalid->GetCache (instance) ) ) );
					}
				}
			}
			{
				Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);

				VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), UTL::VI_MEASURE_V );
				UTL_SERIALIZER serializer(pins, msWORangeCriteria);
				serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );
				UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

				for (iter.Begin(); !iter.End(); ++iter)
				{
					csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
					VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));

					try
					{
#ifdef DP96_PPMU_DEBUG
						std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
						Region_Timer rt("setPPmuForceMode", __FILE__, __LINE__, 0);
						// Change to force voltage mode
						setForceAndMeasureType(instrument, sigrefId, forceType, UTL::VI_MEASURE_V);
					} // try
					UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
								  propMgr->GetPropertyName(VI_PR_FORCE_TYPE), IntS(forceType),
								  propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(UTL::VI_MEASURE_V))
				} // for (iter.Begin(); !iter.End(); ++iter)
			}

			bool bContinue = true;
			int nCycles = 0;
			DelayManager->WaitForSystem();

			while( bContinue )
			{
				aTempBoardVal.clear();
				aTempBoardChan.clear();

				for( mapIter = aBoardChanVal.begin(); mapIter != aBoardChanVal.end(); mapIter ++ )
				{
					if( mapIter->second.size() > nCycles )
					{
						mapIter->second[ nCycles ].second.resize(
									aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSamples );
						aTempBoardVal[ mapIter->first ] = &(mapIter->second[ nCycles ].second);
						aTempBoardChan[ mapIter->first ] = mapIter->second[ nCycles ].first;
						instrument->setupADC( mapIter->first,
								      nSiteCount,
								      aSiteCountBit[ aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSite ].second.c_array(),
								      aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSamples,
								      aBoardChanSetup[ mapIter->first ][ nCycles ].second.fDelay, false );
					}
				}

				if( aTempBoardVal.size() > 0 )
				{
					instrument->connectMultipleADC( aTempBoardChan );
					DelayManager->Wait( POST_ADC_SETUP_DELAY );
					instrument->startMultipleADCConversion ( aTempBoardChan );
					DelayManager->Wait( ADC_MEASURE_DELAY );
					instrument->getMultipleADCMeasResult ( aTempBoardVal );

					for( iterTempBV = aTempBoardVal.begin(); iterTempBV != aTempBoardVal.end(); iterTempBV++)
					{
						int nSize = (*(iterTempBV->second)).size();

						for( int n = 0; n < nSize; n++ )
						{
							double &result = (*(iterTempBV->second))[ n ];
							instrument->convertRawVMeasToPPmuVMeas ( iterTempBV->first,
												 aTempBoardChan[ iterTempBV->first ], result,
												 DPIN96_VRANGE_8V,
												 result );
							if( result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
							    result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
							        result = aBoardChanSetup[ iterTempBV->first ][ nCycles ].second.fInvalid;
						}
					}

					instrument->disconnectMultipleADC ( aTempBoardChan );
					nCycles ++;
				}
				else
				        bContinue = false;
			}
			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						instance = (*piter).GetInstance();
						pinIndex = (*piter).GetPinIndex();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();

						for( chanValIter = aBoardChanVal[ nBoard ].begin(); chanValIter != aBoardChanVal[ nBoard ].end(); chanValIter++ )
						{
							if( chanValIter->first == nChannel)
							{
								nSamples = Dpin96PpmuMeasureSamples->GetCache(instance);

								for( int x = 0; x < nSamples; x++ )
								{
									g_aResults2D[site][pinIndex][x] = chanValIter->second[ x ];
								}
								break;
							}
						}
					}
				}
			}
		}
		else
		{
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			double 	range, fInvalid;
			int nSize;
			vector< double > raw_result;
			DelayManager->WaitForSystem();

			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
			{
				for (piter = pins.Begin( site ); !piter.End(); piter++)
				{
					csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
					try
					{
						instance = (*piter).GetInstance();
						pinIndex = (*piter).GetPinIndex();
						fInvalid = Dpin96PpmuMeasureInvalid->GetCache (instance);
						if( Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED )
						{
							raw_result.clear();
							setMeasureType( instrument, instance, sigrefID, UTL::VI_MEASURE_V);
							Dpin96PpmuMeasureType->SetCache( instance, UTL::VI_MEASURE_V );
							range = DPIN96_VRANGE_8V;
							instrument->setupADC ( sigrefID,
									       Dpin96PpmuMeasureSamples->GetCache( instance ),
									       Dpin96PpmuMeasureDelay->GetCache( instance ), false );
							instrument->connectADC ( sigrefID );
							DelayManager->Wait( ADC_CONNECT_DELAY );
							instrument->startADCConversion ();
							DelayManager->Wait( ADC_MEASURE_DELAY );
							instrument->getADCMeasResult ( raw_result );
							nSize = raw_result.size();

							for( int x = 0; x < nSize; x++ )
							{
								instrument->convertRawVMeasToPPmuVMeas ( sigrefID,
													 raw_result[x], range, raw_result[x] );
								g_aResults2D[site][pinIndex][x] = (raw_result[x] > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
												   raw_result[x] < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
													fInvalid : raw_result[x];
							}

							instrument->disconnectADC (sigrefID);
						}
						else
						{
							nSize = Dpin96PpmuMeasureSamples->GetCache( instance );

							for( int x = 0; x < nSize; x++ )
							{
								g_aResults2D[site][pinIndex][x] = fInvalid;
							}

							UTL_ReportError(UTL_ERR_INVALID_SETUP,
									"Measurement is not possible while the PPMU is disconnected",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
						}
					}
					catch (CSCErrorException &exc)
					{
						//THROW_FORMAT(exc);
					}
					CSCException::clearException();
				} // for (piter = pins.Begin( site ); !piter.End(); piter++)
			}
		}

		break;
	}
	case UTL_VI_MEASURE_ISAMPLES_TASK:
	{
		ProfilerTimer pt("UTL_VI__MEASURE_ISAMPLES_TASK", __FILE__, __LINE__, 0);

		if(DEBUG_FLAG)
			printf(" \n case UTL_VI_MEASURE_ISAMPLES_TASK \n");

		g_bStart = false;
		ResizeM2D( pins );
		if( UTL_PROPERTY_MANAGER::GetSimulation() )
			return;

		CSC::DMD::CSCConnectStatus constat;
		int instance, pinIndex;

		if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
		{
			// general map of boards and Channel-Value pairs per board, need for
			// organization of cycles
			std::map<int, vector< pair< csc::Channel, vector< double > > > > aBoardChanVal;
			std::map<int, vector< pair< csc::Channel, vector< double > > > >::iterator mapIter;
			vector< pair< csc::Channel, vector< double > > >::iterator chanValIter;
			// general map of boards and Channel-ADCSetup pairs per board, need for
			// organization of cycles
			std::map<int, vector< pair< csc::Channel, ADCSetup > > > aBoardChanSetup;
			// separate Values and Channel numbers arrays per cycle
			std::map<int, vector< double > *> aTempBoardVal;
			std::map<int, vector< double > *>::iterator iterTempBV;
			std::map<int, csc::Channel > aTempBoardChan;
			std::map<int, csc::Channel >::iterator aTempIter;

			// map of sites number and SiteCount-BitSet pairs
			// Note: c++0x in gcc4.4 appears to have an issue
			// with C arrays in pairs in maps. So using boost::array instead
			// which is equivalent to a C array, except encapsulated in a class
			// Performance will be identical to a C array
			std::map<int, pair< int, boost::array<csc::UINT32,8> > > aSiteCountBit;
			int nBoard, nChannel, nSiteCount = 0, nSamples;

			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					nSiteCount ++;
					instrument->getQualifySite( aSiteCountBit[ site ].first, aSiteCountBit[ site ].second.c_array() );
				}
			}
			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						instance = (*piter).GetInstance();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						aBoardChanVal[ nBoard ].push_back( make_pair( nChannel, vector< double >() ) );
						aBoardChanSetup[ nBoard ].push_back( make_pair( nChannel,
									ADCSetup( site,
												Dpin96PpmuMeasureSamples->GetCache( instance ),
												Dpin96PpmuMeasureDelay->GetCache( instance ),
												Dpin96PpmuIRange->GetCache (instance),
												Dpin96PpmuVForce->GetCache (instance),
												Dpin96PpmuMeasureInvalid->GetCache (instance) ) ) );
					}
				}
			}

			{
				Region_Timer rt("Put channels in correct F and M mode", __FILE__, __LINE__, 0);

				VIMeasureTypeM1D measureTypeM1D( pins.GetNumPins(), UTL::VI_MEASURE_I );
				UTL_SERIALIZER serializer(pins, msFMMCriteria);
				serializer.SetInt(CRITERIA_ID_MEASURE_TYPE, measureTypeM1D );
				UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

				for (iter.Begin(); !iter.End(); ++iter)
				{
					csc::SignalID sigrefId = iter.GetSignalID(PPMU_DPIN96_DRIVER::GetHardwareType32());
					VI_FORCE_TYPE forceType = static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));

					try
					{
#ifdef DP96_PPMU_DEBUG
						std::cout << "Pins: " << DMD_GetPinNames(iter) << endl;
#endif
						Region_Timer rt("setPPmuForceMode", __FILE__, __LINE__, 0);
						// Change to force voltage mode
						setForceAndMeasureType(instrument, sigrefId, forceType, UTL::VI_MEASURE_I);
					} // try
					UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
								  propMgr->GetPropertyName(VI_PR_FORCE_TYPE), IntS(forceType),
								  propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), IntS(UTL::VI_MEASURE_I))
				} // for (iter.Begin(); !iter.End(); ++iter)
			}


			bool bContinue = true;
			int nCycles = 0;
			DelayManager->WaitForSystem();

			while( bContinue )
			{
				aTempBoardVal.clear();
				aTempBoardChan.clear();

				for( mapIter = aBoardChanVal.begin(); mapIter != aBoardChanVal.end(); mapIter ++ )
				{
					if( mapIter->second.size() > nCycles )
					{
						mapIter->second[ nCycles ].second.resize(
								aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSamples );
						aTempBoardVal[ mapIter->first ] = &(mapIter->second[ nCycles ].second);
						aTempBoardChan[ mapIter->first ] = mapIter->second[ nCycles ].first;
						instrument->setupADC( mapIter->first,
							nSiteCount,
							aSiteCountBit[ aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSite ].second.c_array(),
							aBoardChanSetup[ mapIter->first ][ nCycles ].second.nSamples,
							aBoardChanSetup[ mapIter->first ][ nCycles ].second.fDelay, false );
					}
				}

				if( aTempBoardVal.size() > 0 )
				{
					instrument->connectMultipleADC( aTempBoardChan );
					DelayManager->Wait( ADC_CONNECT_DELAY );
					instrument->startMultipleADCConversion ( aTempBoardChan );
					DelayManager->Wait( ADC_MEASURE_DELAY );
					instrument->getMultipleADCMeasResult ( aTempBoardVal );
					for( iterTempBV = aTempBoardVal.begin(); iterTempBV != aTempBoardVal.end(); iterTempBV++)
					{
						int nSize = (*(iterTempBV->second)).size();
						for( int n = 0; n < nSize; n++ )
						{
							double &result = (*(iterTempBV->second))[ n ];
							instrument->convertRawIMeasToPPmuIMeas ( iterTempBV->first,
									aTempBoardChan[ iterTempBV->first ], result,
									aBoardChanSetup[ iterTempBV->first ][ nCycles ].second.fRange,
									aBoardChanSetup[ iterTempBV->first ][ nCycles ].second.fForce,
									result );
							if( result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
									result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
								result = aBoardChanSetup[ iterTempBV->first ][ nCycles ].second.fInvalid;
						}
					}
					instrument->disconnectMultipleADC ( aTempBoardChan );
					nCycles ++;
				}
				else
					bContinue = false;
			}

			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				{
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						instance = (*piter).GetInstance();
						SITE site    = (*piter).GetSite();
						pinIndex = (*piter).GetPinIndex();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						for( chanValIter = aBoardChanVal[ nBoard ].begin(); chanValIter != aBoardChanVal[ nBoard ].end(); chanValIter++ )
							if( chanValIter->first == nChannel)
							{
								nSamples = Dpin96PpmuMeasureSamples->GetCache(instance);
								for( int x = 0; x < nSamples; x++ )
									g_aResults2D[site][pinIndex][x] = chanValIter->second[ x ];
								break;
							}
					}
				}
			}
		}
		else
		{
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			double 	range, fInvalid, force;
			int nSize;
			vector< double > raw_result;
			DelayManager->WaitForSystem();

			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
			{
				for (piter = pins.Begin( site ); !piter.End(); piter++)
				{
					csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
					try
					{
						instance = (*piter).GetInstance();
						pinIndex = (*piter).GetPinIndex();
						fInvalid = Dpin96PpmuMeasureInvalid->GetCache (instance);
						if( Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED )
						{
							raw_result.clear();
							setMeasureType( instrument, instance, sigrefID, UTL::VI_MEASURE_I);
							Dpin96PpmuMeasureType->SetCache( instance, UTL::VI_MEASURE_I );
							range = Dpin96PpmuIRange->GetCache (instance);
							force = Dpin96PpmuVForce->GetCache (instance);
							instrument->setupADC ( sigrefID,
									Dpin96PpmuMeasureSamples->GetCache( instance ),
									Dpin96PpmuMeasureDelay->GetCache( instance ), false );
							instrument->connectADC ( sigrefID );
							DelayManager->Wait( ADC_CONNECT_DELAY );
							instrument->startADCConversion ();
							DelayManager->Wait( ADC_MEASURE_DELAY );
							instrument->getADCMeasResult ( raw_result );
							nSize = raw_result.size();

							for( int x = 0; x < nSize; x++ )
							{
								instrument->convertRawIMeasToPPmuIMeas ( sigrefID,
													raw_result[x], range, force, raw_result[x] );
								g_aResults2D[site][pinIndex][x] = (raw_result[x] > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
										raw_result[x] < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
												fInvalid : raw_result[x];
							}

							instrument->disconnectADC (sigrefID);
						}
						else
						{
							nSize = Dpin96PpmuMeasureSamples->GetCache( instance );

							for( int x = 0; x < nSize; x++ )
							{
							        g_aResults2D[site][pinIndex][x] = fInvalid;
							}
							UTL_ReportError(UTL_ERR_INVALID_SETUP,
									"Measurement is not possible while the PPMU is disconnected",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
						}
					}
					catch (CSCErrorException &exc)
					{
						//THROW_FORMAT(exc);
					}
					CSCException::clearException();
				} // for (piter = pins.Begin( site ); !piter.End(); piter++)
			}
		}
		break;
	}
	default:
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DPIN96_PPMU_PR_MEASURE_SETUP)",
				NO_SITES,
				UTL_VOID,
	   		__FILE__, __LINE__);
		break;
	}//switch
}//write



//-----------------------------------------------------------------------------------------------------
//-----------------------                   Measure Read                    ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D{
public:
	DPIN96_PPMU_PR_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxResourcesPerBucket, 0.0 )  {}
	void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
	{
		if (DEBUG_FLAG) printf("DPIN96_PPMU_PR_READ_MEASURE_AVERAGE I AM INSIDE THE Read  \n ");

		utl_IPinMLIter piter;
		utl_IRWFloatM1DIter viter (invalue, piter);
		if( UTL_PROPERTY_MANAGER::GetSimulation() )
		  {
			if (DEBUG_FLAG) {
			  utl_IRWFloatM1DIter giter ( g_aResults1D, piter);
			  
			  for (piter = pins.Begin() ; !piter.End() ; piter++)
				(*viter) = (*giter); 
			}
			else {
			  for (piter = pins.Begin(); !piter.End(); piter++) {
				*viter = 0.0;
			  }
			}
			return;
		}
		if( g_bStart )
		{
			int instance;
			double 	raw_result, real_result;
			CSC::DMD::CSCConnectStatus constat;

			CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
			if (!instrument)
			{
				std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
				return;
			}

			if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
			{
				// general map of boards and Channel-Value pairs per board, need for
				// organization of cycles
				std::map<int, pair< csc::Channel, double > > aBoardChanVal;
				std::map<int, pair< csc::Channel, double > >::iterator mapIter;

				// general map of boards and Channel-ADCSetup pairs per board, need for
				// organization of cycles
				std::map<int, pair< csc::Channel, ADCSetup > > aBoardChanSetup;
				// separate Values and Channel numbers arrays per cycle
				std::map<int, double * > aTempBoardVal;
				std::map<int, double * >::iterator iterTempBV;
				std::map<int, csc::Channel > aTempBoardChan;
				std::map<int, csc::Channel >::iterator aTempIter;

				int nBoard, nChannel, instance;
				{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						instance = (*piter).GetInstance();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						aBoardChanVal[ nBoard ] = make_pair( nChannel, 0.0 );
						aBoardChanSetup[ nBoard ] = make_pair( nChannel,
									ADCSetup( Dpin96PpmuMeasureVRange->GetCache (instance),
									(Dpin96PpmuMeasureType->GetCache( instance ) == UTL::VI_MEASURE_V)
										? 0.0 : Dpin96PpmuVForce->GetCache (instance),
												Dpin96PpmuMeasureInvalid->GetCache (instance) ) );
					}
				}
				{
					UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
					for( mapIter = aBoardChanVal.begin(); mapIter != aBoardChanVal.end(); mapIter ++ )
					{
						aTempBoardVal[ mapIter->first ] = &(mapIter->second.second);
						aTempBoardChan[ mapIter->first ] = mapIter->second.first;
					}
					if( aTempBoardVal.size() > 0 )
					{
						DelayManager->WaitForSystem();
						instrument->getMultipleADCMeasResult ( aTempBoardVal );
						for( iterTempBV = aTempBoardVal.begin(); iterTempBV != aTempBoardVal.end(); iterTempBV++)
						{
							double &result = *(iterTempBV->second);
							if( aBoardChanSetup[ iterTempBV->first ].second.fForce == 0.0 )
								instrument->convertRawVMeasToPPmuVMeas ( iterTempBV->first,
										aTempBoardChan[ iterTempBV->first ], result,
										DPIN96_VRANGE_8V,
										result );
							else
								instrument->convertRawIMeasToPPmuIMeas( iterTempBV->first,
										aTempBoardChan[ iterTempBV->first ], result,
										aBoardChanSetup[ iterTempBV->first ].second.fRange,
										aBoardChanSetup[ iterTempBV->first ].second.fForce,
										result );
							if( result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
									result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
								result = aBoardChanSetup[ iterTempBV->first ].second.fInvalid;
						}
						instrument->disconnectMultipleADC ( aTempBoardChan );
					}
				}
				for (piter = pins.Begin() ; !piter.End() ; piter++)
				{
					nBoard = (*piter).GetBoardSlot();
					nChannel = (*piter).GetBoardChannel();
					if( aBoardChanVal[nBoard].first == nChannel)
					{
						*viter = aBoardChanVal[nBoard].second;
						break;
					}
				}
			}
			else
			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						try
						{
							instance = (*piter).GetInstance();
							if(Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED)
							{
								*viter = getMeasValueSerial( instrument, sigrefID, instance );
								return;
							}
							else
							{
								UTL_ReportError(UTL_ERR_INVALID_SETUP,
								  "Measurement is not possible while the PPMU is disconnected",
								  NO_SITES,
								  UTL_VOID,
								  __FILE__, __LINE__);
								*viter = Dpin96PpmuMeasureInvalid->GetCache( instance );
							}
						}
						UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS(*viter) )
					} // for (piter = pins.Begin( site ); !piter.End(); piter++)
			}
		} // if( g_bStart )
		else
		{
			utl_IRWFloatM1DIter giter ( g_aResults1D, piter);

			for (piter = pins.Begin() ; !piter.End() ; piter++)
				(*viter) = (*giter);
		}
	} // void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
};

class DPIN96_PPMU_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D{
public:
	DPIN96_PPMU_PR_READ_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_FLOAT_PM2D ( propertyId , usageFlags )  {}
	void Read (const utl_IPinML& pins,   FloatM2D& invalue  )
	{
		if (DEBUG_FLAG) printf("DPIN96_PPMU_PR_READ_MEASURE_SAMPLES I AM INSIDE THE Read  \n ");

		utl_IPinMLIter piter;
		int instance, pinIndex, nSamples;
		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if( UTL_PROPERTY_MANAGER::GetSimulation() )
		{
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				for (piter = pins.Begin( site ); !piter.End(); piter++)
				{
					instance = (*piter).GetInstance();
					pinIndex = (*piter).GetPinIndex();
					nSamples = Dpin96PpmuMeasureSamples->GetCache(instance);
					for( int x = 0; x < nSamples; x++ )
						invalue[site][pinIndex][x] = 0.0;
				}
			return;
		}
		if( g_bStart )
		{
			if (!instrument)
			{
				std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
				return;
			}

			if( Dpin96PpmuMeasureMethod->GetCache() == MEASURE_PARALLEL )
			{
				// general map of boards and Channel-Value pairs per board, need for
				// organization of cycles
				std::map<int, pair< csc::Channel, vector< double > > > aBoardChanVal;
				std::map<int, pair< csc::Channel, vector< double > > >::iterator mapIter;

				// general map of boards and Channel-ADCSetup pairs per board, need for
				// organization of cycles
				std::map<int, pair< csc::Channel, ADCSetup > > aBoardChanSetup;
				// separate Values and Channel numbers arrays per cycle
				std::map<int, vector< double > *> aTempBoardVal;
				std::map<int, vector< double > *>::iterator iterTempBV;
				std::map<int, csc::Channel > aTempBoardChan;
				std::map<int, csc::Channel >::iterator aTempIter;

				// map of sites number and SiteCount-BitSet pairs
				int nBoard, nChannel, nSiteCount = 0;
				{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						instance = (*piter).GetInstance();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						aBoardChanVal[ nBoard ] = make_pair( nChannel, vector< double >() );
						if( Dpin96PpmuMeasureType->GetCache( instance ) == UTL::VI_MEASURE_V )
							aBoardChanSetup[ nBoard ] = make_pair( nChannel,
										ADCSetup( site,
													Dpin96PpmuMeasureSamples->GetCache( instance ),
													Dpin96PpmuMeasureDelay->GetCache( instance ),
													Dpin96PpmuMeasureVRange->GetCache (instance),
													0.0,
													Dpin96PpmuMeasureInvalid->GetCache (instance) ) );
						else
							aBoardChanSetup[ nBoard ] = make_pair( nChannel,
											ADCSetup( site,
													Dpin96PpmuMeasureSamples->GetCache( instance ),
													Dpin96PpmuMeasureDelay->GetCache( instance ),
													Dpin96PpmuIRange->GetCache (instance),
													Dpin96PpmuVForce->GetCache (instance),
													Dpin96PpmuMeasureInvalid->GetCache (instance) ) );
					}
				}

				for( mapIter = aBoardChanVal.begin(); mapIter != aBoardChanVal.end(); mapIter ++ )
				{
					mapIter->second.second.resize(
							aBoardChanSetup[ mapIter->first ].second.nSamples );
					aTempBoardVal[ mapIter->first ] = &(mapIter->second.second);
					aTempBoardChan[ mapIter->first ] = mapIter->second.first;
				}
				if( aTempBoardVal.size() > 0 )
				{
					DelayManager->WaitForSystem();
					instrument->getMultipleADCMeasResult ( aTempBoardVal );
					for( iterTempBV = aTempBoardVal.begin(); iterTempBV != aTempBoardVal.end(); iterTempBV++)
					{
						int nSize = (*(iterTempBV->second)).size();
						for( int n = 0; n < nSize; n++ )
						{
							double &result = (*(iterTempBV->second))[ n ];
							if( aBoardChanSetup[ iterTempBV->first ].second.fForce == 0.0 )
								instrument->convertRawVMeasToPPmuVMeas ( iterTempBV->first,
										aTempBoardChan[ iterTempBV->first ], result,
										DPIN96_VRANGE_8V,
										result );
							else
								instrument->convertRawIMeasToPPmuIMeas( iterTempBV->first,
										aTempBoardChan[ iterTempBV->first ], result,
										aBoardChanSetup[ iterTempBV->first ].second.fRange,
										aBoardChanSetup[ iterTempBV->first ].second.fForce,
										result );
							if( result > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
									result < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence))
								result = aBoardChanSetup[ iterTempBV->first ].second.fInvalid;
						}
					}
					instrument->disconnectMultipleADC ( aTempBoardChan );
				}

				{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						instance = (*piter).GetInstance();
						pinIndex = (*piter).GetPinIndex();
						nBoard = (*piter).GetBoardSlot();
						nChannel = (*piter).GetBoardChannel();
						if( aBoardChanVal[nBoard].first == nChannel)
						{
							nSamples = Dpin96PpmuMeasureSamples->GetCache(instance);
							for( int x = 0; x < nSamples; x++ )
								invalue[site][pinIndex][x] = aBoardChanVal[nBoard].second[ x ];
							break;
						}
					}
				}
			}
			else
			{
				UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
				double 	range, fInvalid, force;
				vector< double > raw_result;
				for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
					for (piter = pins.Begin( site ); !piter.End(); piter++)
					{
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
						try
						{
							instance = (*piter).GetInstance();
							pinIndex = (*piter).GetPinIndex();
							fInvalid = Dpin96PpmuMeasureInvalid->GetCache (instance);
							if( Dpin96PpmuConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED )
							{
								raw_result.clear();
								DelayManager->WaitForSystem();
								instrument->getADCMeasResult ( sigrefID, raw_result );
								instrument->disconnectADC (sigrefID);
								nSamples = raw_result.size();
								if(Dpin96PpmuMeasureType->GetCache( instance ) == UTL::VI_MEASURE_V)
								{
									range = DPIN96_VRANGE_8V;
									for( int x = 0; x < nSamples; x++ )
									{
										instrument->convertRawVMeasToPPmuVMeas ( sigrefID,
																raw_result[x], range, raw_result[x] );
										invalue[site][pinIndex][x] = (raw_result[x] > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
												raw_result[x] < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
														fInvalid : raw_result[x];
									}
								}
								else
								{
									range = Dpin96PpmuIRange->GetCache (instance);
									force = ::getActualVrange(Dpin96PpmuVForce->GetCache (instance));
									for( int x = 0; x < nSamples; x++ )
									{
										instrument->convertRawIMeasToPPmuIMeas( sigrefID,
															raw_result[x], range, force, raw_result[x] );
										invalue[site][pinIndex][x] = (raw_result[x] > (CSC::DMD::INVALIDMEASVALUE - pate::Data_Tolerence) &&
												raw_result[x] < ( CSC::DMD::INVALIDMEASVALUE + pate::Data_Tolerence)) ?
														fInvalid : raw_result[x];
									}
								}
							}
							else
							{
								nSamples = Dpin96PpmuMeasureSamples->GetCache( instance );
								for( int x = 0; x < nSamples; x++ )
									invalue[site][pinIndex][x] = fInvalid;
								UTL_ReportError(UTL_ERR_INVALID_SETUP,
									"Measurement is not possible while the PPMU is disconnected",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
							}
						}
						catch (CSCErrorException &exc)
						{
							//THROW_FORMAT(exc);
						}
						CSCException::clearException();
					} // for (piter = pins.Begin( site ); !piter.End(); piter++)
			}
		} // if( g_bStart )
		else
		{
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
				for (piter = pins.Begin( site ); !piter.End(); piter++)
				{
					instance = (*piter).GetInstance();
					pinIndex = (*piter).GetPinIndex();
					nSamples = Dpin96PpmuMeasureSamples->GetCache(instance);
					for( int x = 0; x < nSamples; x++ )
						invalue[site][pinIndex][x] = g_aResults2D[site][pinIndex][x];
				}
		}
	} // void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
};

class DPIN96_PPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
	DPIN96_PPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
    : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)  {}

	void Read(const utl_IPinML& pins, UnsignedM1D& results)
	{
		utl_IPinMLIter piter;
		utl_IRWUnsignedM1DIter resultItr(results, piter);

		if( UTL_PROPERTY_MANAGER::GetSimulation() )
		{
			for (piter = pins.Begin(); !piter.End(); piter++)
				*resultItr = 0;
			return;
		}

		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if (!instrument)
		{
			std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
			return;
		}

		UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
		for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
			for (piter = pins.Begin( site ); !piter.End(); piter++)
			{
				csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
				try
				{
					*resultItr = instrument->getFIFOCount( sigrefID );
				}
				UTL_DMD_HANDLE_EXCEPTIONS( *piter, UnsignedS( *resultItr ) )
			} // for (piter = pins.Begin( site ); !piter.End(); piter++)
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Clear                    ---------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:
	DPIN96_PPMU_PR_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

	void Write (const utl_IPinML& pins, const int& value)
  	{
		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if (!instrument) {
			std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType " << std::endl; //throw error
			return;
		}

		csc::SignalID sigrefID(UTL_DMDGetSignalID( pins, PPMU_DPIN96_DRIVER::GetHardwareType32()));
		try
		{
			instrument->clearMeasurements( sigrefID );
		}
		catch (CSCErrorException &exc)
		{
			//THROW_FORMAT(exc);
		}
		CSCException::clearException();
	}
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Init                    ----------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
	DPIN96_PPMU_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

	void Write (const utl_IPinML& pins, const int& value)
  	{
		utl_IPinMLIter   piter;
		bool rangeChangeOk = true;

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
		      int instance = (*piter).GetInstance();

		      // SPR 143607: When any pins are forcing current, use the PMU_INITIALIZE_MEASURE_TASK_FORCEI
		      // variant to avoid changing the force value.
		      if (Dpin96PpmuForceType->GetCache( instance ) == UTL::VI_FORCE_I)
		      {
		              rangeChangeOk = false;
		              break;
		      }
		}

		if (rangeChangeOk)
		{
        FloatM1D irange (pins.GetNumPins(), DPIN96_PPMU_IRANGE_DFLT);
        Dpin96PpmuMeasureSetup->SetMeasureIRange (pins, irange);
		        Dpin96PpmuIRange->SetCache (pins, irange);
		}

		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance = (*piter).GetInstance();

			Dpin96PpmuMeasureSamples->SetCache (instance, 1 );
			Dpin96PpmuMeasureDelay->SetCache (instance, 0.0 );
			Dpin96PpmuMeasureInvalid->SetCache (instance, UTL_FAIL_VALUE );

		}
		Dpin96PpmuMeasureMethod->SetCache ( UTL::MEASURE_PARALLEL );
		if(DEBUG_FLAG) printf("measure init  \n ");
	}
};

//-----------------------------------------------------------------------------------------------------
//----------------------------                    Rails                  -----------------------------
//-----------------------------------------------------------------------------------------------------

//not supported by ovi but no fault will be set
class DPIN96_PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DPIN96_PPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


bool DPIN96_PPMU_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	   return true;
}

bool DPIN96_PPMU_PR_RAILSV_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	   return true;
}

void DPIN96_PPMU_PR_RAILSV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if(DEBUG_FLAG) printf("DPIN96_PPMU_PR_RAILSV_SETUP Write  \n ");
    //* - Not supported, but no fault will be set.
}

//-----------------------------------------------------------------------------------------------------
//-----------------------           Read output resistance                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class DPIN96_PPMU_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D{
public:
	DPIN96_PPMU_PR_READ_OUTPUT_RESISTANCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxResourcesPerBucket, 0.0 )  {}
	void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
	{
		if (DEBUG_FLAG) printf("DPIN96_PPMU_PR_READ_OUTPUT_RESISTANCE I AM INSIDE THE Read  \n ");

		utl_IPinMLIter piter;
		utl_IRWFloatM1DIter viter (invalue, piter);

		int instance;
		CSC::DMD::CSCConnectStatus constat;

		double rowResult, realResult, vRange;
		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if (!instrument)
		{
			std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
			return;
		}

		UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites

		double dPathResistance;
		bool   bPathResistance;
		for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
			for (piter = pins.Begin( site ); !piter.End(); piter++)
			{
				csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
				try
				{
					instrument->getPathResistance( sigrefID, dPathResistance, bPathResistance);
//					cout << sigrefID << "  dPathResistance = " << dPathResistance << endl;
					*viter = dPathResistance;
				}
				UTL_DMD_HANDLE_EXCEPTIONS( *piter, FloatS(*viter) )
			} // for (piter = pins.Begin( site ); !piter.End(); piter++)
	} // void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
};

//-----------------------------------------------------------------------------------------------------
//-----------------------                   DPIN96_PPMU Init                    -----------------------
//-----------------------------------------------------------------------------------------------------
class DPIN96_PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
	DPIN96_PPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}


	void Write (const utl_IPinML& pins, const int& value)
  	{
		UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
		UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, PPMU_DPIN96_DRIVER::GetHardwareType32() );

		utl_IPinMLIter   piter;
		CSCInstrumentType *instrument = PPMU_DPIN96_DRIVER::GetInstrumentPtr();
		if (!instrument)
		{
			std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
			return;
		}

		bool const ppmuVClampDisabledByForceVDef(Dpin96PpmuVClampDisabledByForceV->GetInitValue());
		VIMeasureTypeM1D 		measTypeM1D( pins.GetNumPins(), VIMeasureTypeM( UTL::VI_MEASURE_V ) );
		Dpin96PpmuMeasureType->SetCache ( pins, measTypeM1D );
		Dpin96PpmuMeasureMethod->SetCache ( UTL::MEASURE_PARALLEL );

		UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
		for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
		{
			for (piter = pins.Begin( site ); !piter.End(); piter++)
			{
				try
				{
					csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
					int instance = (*piter).GetInstance();

					//--------Config
					Dpin96PpmuConfigV->SetCache ( instance, DPIN96_PPMU_VRANGE_12V);
					Dpin96PpmuConfigI->SetCache ( instance, DPIN96_IRANGE_32MA_MAX );
					Dpin96PpmuConfigMode->SetCache ( instance, VI_CONFIG_CONTINUOUS );

					//--------Connect
					instrument->disconnectPPmu(sigrefID);
					instrument->turnOffPPmu(sigrefID, true);

					Dpin96PpmuConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
					Dpin96PpmuHSConnectMode->SetCache (instance, UTL::VI_MODE_LOCAL);
					Dpin96PpmuLSConnectMode->SetCache (instance, UTL::VI_MODE_LOCAL);
					Dpin96PpmuSwitchMode->SetCache(instance, UTL::VI_SWITCH_HOT);
					Dpin96PpmuGateState->SetCache (instance, UTL::VI_GATE_ON );
					Dpin96ConnectStateABUS->SetCache (instance, CONNECT_OFF );

					//---------Force
					instrument->disableVClamp( sigrefID );
					instrument->setVClampLo( sigrefID, ::getActualVrange(DPIN96_PPMU_VCLAMP), DPIN96_PPMU_VCLAMP_MIN );
					instrument->setVClampHi( sigrefID, ::getActualVrange(DPIN96_PPMU_VCLAMP), DPIN96_PPMU_VCLAMP_MAX );
					instrument->enableVClamp( sigrefID );

					Dpin96PpmuVClampEnabled->SetCache ( instance, true );
					Dpin96PpmuVClampMin->SetCache ( instance, DPIN96_PPMU_VCLAMP_MIN );
					Dpin96PpmuVClampMax->SetCache ( instance, DPIN96_PPMU_VCLAMP_MAX );

					instrument->setIForce( sigrefID, DPIN96_PPMU_IRANGE_DFLT, 0.0 );
					DelayManager->QueueSystemDelay( getDelayTime( DPIN96_PPMU_IRANGE_DFLT ) );

					Dpin96PpmuIForce->SetCache ( instance, 0.0 );
					Dpin96PpmuIRange->SetCache ( instance, DPIN96_PPMU_IRANGE_DFLT );

					instrument->disableVClamp( sigrefID );
					Dpin96PpmuVClampEnabled->SetCache ( instance, false );
					Dpin96PpmuVClampDisabledByForceV->SetCache(instance, ppmuVClampDisabledByForceVDef);

					Dpin96PpmuForceType->SetCache(instance, UTL::VI_FORCE_R);

					instrument->setVForce( sigrefID, ::getActualVrange(DPIN96_PPMU_VRANGE_8V), 0.0 );       // Use Venus oriented range.
					DelayManager->QueueSystemDelay( getDelayTime( instance ) );

					Dpin96PpmuVForce->SetCache ( instance, 0.0 );
					Dpin96PpmuVRange->SetCache ( instance, DPIN96_PPMU_VRANGE_8V ); // Use cache oriented range.

					//---------Measure
					instrument->setPPmuForceMode( sigrefID, CSC::DMD::RFIM);
					Dpin96PpmuMeasureType->SetCache( instance, UTL::VI_MEASURE_I );

					Dpin96PpmuMeasureInvalid->SetCache (instance, UTL_FAIL_VALUE );
					Dpin96PpmuMeasureSamples->SetCache (instance, 1 );
					Dpin96PpmuMeasureDelay->SetCache (instance, 0.0 );
					Dpin96PpmuMeasureFilterType->SetCache (instance, UTL::VI_FILTER_BYPASS );
					Dpin96PpmuMeasureFilterFreq->SetCache (instance, 0.0 );
					Dpin96PpmuMeasureMode->SetCache (instance, UTL::VI_MEASURE_AVERAGE );

					if (Dpin96PpmuDigitalLoadMode->GetCache(instance) == DIGITAL_LD_MODE_RLOAD)
					{
						((UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *) digDriver->GetProperty(DIGITAL_PR_LOADMODE))->SetCache(instance, DIGITAL_LD_MODE_OFF);
						Dpin96PpmuDigitalLoadMode->SetCache(instance, DIGITAL_LD_MODE_OFF);
					}
				}	// try
				UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
					propMgr->GetPropertyName( UTL::VI_PR_INITIALIZE ) )
			} // for (piter = pins.Begin(); !piter.End(); piter++)
	}
	}
};

class DPIN96_PPMU_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
{
public:
	DPIN96_PPMU_PR_CLEAR_INSTRUMENT_PTR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
	void Write (const utl_IPinML& pins, const int& value)
  	{
		PPMU_DPIN96_DRIVER::ClearInstrumentPtr();
	}
};


////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class DPIN96_PPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

	DPIN96_PPMU_GDT_Instrument( int hw_type )  : UTL_VI_GDT_Instrument( hw_type )
	{
		//	printf( "\n *****     Created DPIN96_PPMU_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~DPIN96_PPMU_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


void DPIN96_PPMU_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "DPIN96_PPMU.xml" ;

	//  register the GDT panel for the hardware types
	//
	int hwType = GetHardwareType();
	if ( hwType == PPMU_DPIN96_DRIVER::GetHardwareType32() )
		RegisterPanel( "dpin96_ppmu", VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_DPIN96_PPMU_Link", xmlFile, UTL_DMD_HWTYPE_DD1096_32, hwType ) );
	else if ( hwType == PPMU_DPIN96_DRIVER::GetHardwareType64() )
		RegisterPanel( "dpin96_ppmu", VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_DPIN96_PPMU_Link", xmlFile, UTL_DMD_HWTYPE_DD1096_64, hwType ) );

	//
 	//	register the all possible enum values for this physical GDT instrument
	//
	//	force types
	//
	StringS1D 	forceTypes( 3 ) ;
	forceTypes[ 0 ] = "VI_FORCE_V";
	forceTypes[ 1 ] = "VI_FORCE_I";
	forceTypes[ 2 ] = "VI_FORCE_R";
	LoadEnums( VI_GDT_PR_FORCE_TYPE, forceTypes );

	//	connect paths enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT );			//	0 : DUT
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	1 : DISCONNECTED

	StringS1D 	connModes( 2 ) ;
	connModes[ 0 ] = "VI_MODE_LOCAL";
	connModes[ 1 ] = "VI_MODE_REMOTE";

	//	connect HS mode enums
	//
	LoadEnums( VI_GDT_PR_CONNECT_MODE_HS, connModes );

	//	measure method enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL );			//	0 : PARALLEL
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",	MEASURE_SERIAL );			//	1 : SERIAL

	//	filter type enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS );		//	0 BYPASS

	//
	//	measure types
	//
	StringS1D dpin96MeasTypes (3);
	dpin96MeasTypes[ 0 ] = "VI_MEASURE_UNDEFINED";
	dpin96MeasTypes[ 1 ] = "VI_MEASURE_I";
	dpin96MeasTypes[ 2 ] = "VI_MEASURE_V";

	LoadEnums( VI_GDT_PR_MEASURE_TYPE, dpin96MeasTypes );

	//	switch mode enums
	//
	LoadEnum( VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO );		// Not supported by DPIN96_PPMU
	LoadEnum( VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_HOT", VI_SWITCH_HOT );

}

// PPMU_DPIN96_DRIVER class
// driver name is the unique driver directory name
PPMU_DPIN96_DRIVER::PPMU_DPIN96_DRIVER() :
  UTL_DRIVER("dpin96_ppmu", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
	// Register all supported hardware types:
	// Register same HWtype as in idrivers/digital/dmd
	hwTypeDD1096_32 = RegisterHardwareType( UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096 );
	hwTypeDD1096_64 = RegisterHardwareType( UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096 );
}

void PPMU_DPIN96_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("DMD") && testerType.compare("PHX")))
		return; // no tester type found (when no user_config)

	// resources already registered in idrivers/digital/dmd

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DD1096_32);

	//--------Config
	RegisterProperty ( Dpin96PpmuConfigMode		= new DPIN96_PPMU_PR_CONFIG_MODE	(VI_PR_CONFIG_MODE, 	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket) );
	RegisterProperty ( Dpin96PpmuConfigV 		= new DPIN96_PPMU_PR_CONFIG_V		(VI_PR_CONFIG_V,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuConfigI 		= new DPIN96_PPMU_PR_CONFIG_I		(VI_PR_CONFIG_I, 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

	//--------Connect
	RegisterProperty ( Dpin96PpmuConnectPath 	= new DPIN96_PPMU_PR_CONNECT_PATH	(VI_PR_CONNECT_PATH,   	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));  //no constant constraints
	RegisterProperty ( Dpin96PpmuHSConnectMode 	= new DPIN96_PPMU_PR_HSCONNECT_MODE	(VI_PR_HS_CONNECT_MODE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuLSConnectMode 	= new DPIN96_PPMU_PR_LSCONNECT_MODE	(VI_PR_LS_CONNECT_MODE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuSwitchMode		= new DPIN96_PPMU_PR_SWITCH_MODE 	(VI_PR_SWITCH_MODE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuGateState 		= new DPIN96_PPMU_PR_GATE_STATE 	(VI_PR_GATE_STATE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));

	//---------Force
	RegisterProperty ( Dpin96PpmuVForce 	= new DPIN96_PPMU_PR_VFORCE 			(VI_PR_VFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuIForce		= new DPIN96_PPMU_PR_IFORCE 			(VI_PR_IFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuVRange 	= new DPIN96_PPMU_PR_VFORCE_RANGE 		(VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuIRange		= new DPIN96_PPMU_PR_IFORCE_RANGE 		(VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuIClampMin 	= new DPIN96_PPMU_PR_ICLAMP_MIN   		(VI_PR_ICLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuIClampMax 	= new DPIN96_PPMU_PR_ICLAMP_MAX   		(VI_PR_ICLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuVClampMin 	= new DPIN96_PPMU_PR_VCLAMP_MIN   		(VI_PR_VCLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuVClampMax 	= new DPIN96_PPMU_PR_VCLAMP_MAX 		(VI_PR_VCLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuVClampEnabled = new DPIN96_PPMU_PR_VCLAMP_ENABLED 	(VI_PR_VCLAMP_ENABLED,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuForceType  = new DPIN96_PPMU_PR_FORCE_TYPE 		(VI_PR_FORCE_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty ( Dpin96ConnectStateABUS = new DPIN96_PR_CONNECT_STATE_ABUS 	(VI_PR_CONNECT_STATE_ABUS,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
	RegisterProperty (new DPIN96_PR_ABUS_CONNECT_SETUP());
	RegisterProperty (new DPIN96_PR_ABUS_CONNECT_QUERY());
	Dpin96PpmuVClampDisabledByForceV = new DPIN96_VCLAMP_DISABLED_BY_FORCE_V(maxResourcesPerBucket);

	//------------Measure
	RegisterProperty ( 					new DPIN96_PPMU_PR_MEASURE_INITIALIZE 	(VI_PR_MEASURE_INITIALIZE,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( 					new DPIN96_PPMU_PR_MEASURE_CLEAR 	 	    (VI_PR_MEASURE_CLEAR,		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( 					new DPIN96_PPMU_PR_READ_MEASURE_AVERAGE 	(VI_PR_READ_MEASURE_AVERAGE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 					new DPIN96_PPMU_PR_READ_MEASURE_SAMPLES 	(VI_PR_READ_MEASURE_SAMPLES,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty (						new DPIN96_PPMU_PR_READ_MEASURE_COUNT		(VI_PR_READ_MEASURE_COUNT,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureType		= new DPIN96_PPMU_PR_MEASURE_TYPE			(VI_PR_MEASURE_TYPE,  		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureInvalid		= new DPIN96_PPMU_PR_INVALID_MEASURE_VALUE	(VI_PR_INVALID_MEASURE_VALUE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureVRange		= new DPIN96_PPMU_PR_MEASURE_VRANGE			(VI_PR_MEASURE_VRANGE,  	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureIRange		= new DPIN96_PPMU_PR_MEASURE_IRANGE			(VI_PR_MEASURE_IRANGE,  	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureSamples 	= new DPIN96_PPMU_PR_MEASURE_SAMPLES		(VI_PR_MEASURE_SAMPLES,  	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureDelay 		= new DPIN96_PPMU_PR_MEASURE_DELAY			(VI_PR_MEASURE_DELAY,		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureFilterType	= new DPIN96_PPMU_PR_MEASURE_FILTER_TYPE 		(VI_PR_MEASURE_FILTER_TYPE,			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureFilterFreq	= new DPIN96_PPMU_PR_MEASURE_FILTER_FREQUENCY 	(VI_PR_MEASURE_FILTER_FREQUENCY,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuMeasureMethod		= new DPIN96_PPMU_PR_MEASURE_METHOD 		(VI_PR_MEASURE_METHOD,		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( Dpin96PpmuMeasureMode		= new DPIN96_PPMU_PR_MEASURE_MODE			(VI_PR_MEASURE_MODE,  		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));

	//--------Bandwith
	RegisterProperty ( new DPIN96_PPMU_PR_DEFAULT_BANDWIDTH		(VI_PR_DEFAULT_BANDWIDTH,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));

	//------------Misc
	RegisterProperty ( 								new DPIN96_PPMU_PR_TIMEOUT				(VI_PR_TIMEOUT,		 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( 								new DPIN96_PPMU_PR_WAIT					(VI_PR_WAIT,		 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 								new DPIN96_PPMU_PR_WAIT_FOR_CHARGE		(VI_PR_WAIT_FOR_CHARGE,		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 								new DPIN96_PPMU_PR_ALARM_STATUS			(VI_PR_ALARM_STATUS, 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));

	RegisterProperty ( Dpin96PpmuRailMax 			= new DPIN96_PPMU_PR_VRAIL_MAX	        (VI_PR_VRAIL_MAX,    		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuRailMin 			= new DPIN96_PPMU_PR_VRAIL_MIN	        (VI_PR_VRAIL_MIN,    		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 								new DPIN96_PPMU_PR_DUTY_CYCLE_CREDIT	(VI_PR_DUTY_CYCLE_CREDIT,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 								new DPIN96_PPMU_PR_ACCURACY        		(VI_PR_ACCURACY,  			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));
	RegisterProperty ( 								new DPIN96_PPMU_PR_INITIALIZE			(VI_PR_INITIALIZE,			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( 								new DPIN96_PPMU_PR_CLEAR_INSTRUMENT_PTR		(VI_PR_CLEAR_INSTRUMENT_PTR,			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	RegisterProperty ( 						  		new DPIN96_PPMU_PR_READ_OUTPUT_RESISTANCE (VI_PR_READ_OUTPUT_RESISTANCE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxResourcesPerBucket));

        RegisterProperty ( new VI_LEVELS_INTERPRETER 	(this, hwTypeDD1096_32) );
    	RegisterProperty ( new VI_PIN_TYPE_INTERPRETER	(this, hwTypeDD1096_32) );
        RegisterProperty ( new VI_MCL_EXECUTIVE 		(this, hwTypeDD1096_32) );

	//------------Digital resistive load support
	RegisterProperty ( Dpin96PpmuDigitalLoadMode		= new DPIN96_PPMU_PR_DIGITAL_LOAD_MODE(maxResourcesPerBucket));
	RegisterProperty ( Dpin96PpmuDigitalLoadVref		= new DPIN96_PPMU_PR_DIGITAL_LOAD_VREF(maxResourcesPerBucket));


	// Register properties that setup HW last because they depend on existence of simple properties

	RegisterProperty ( new DPIN96_PPMU_PR_FORCEV_SETUP          (VI_PR_FORCEV_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	RegisterProperty ( new DPIN96_PPMU_PR_TRIGGER_CONNECT   (VI_PR_TRIGGER_CONNECT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	RegisterProperty ( Dpin96PpmuForceISetup    = new DPIN96_PPMU_PR_FORCEI_SETUP               (VI_PR_FORCEI_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	RegisterProperty ( new DPIN96_PPMU_PR_CONFIG_SETUP          (VI_PR_CONFIG_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	RegisterProperty ( new DPIN96_PPMU_PR_CONNECT_SETUP         (VI_PR_CONNECT_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	RegisterProperty ( Dpin96PpmuMeasureSetup       = new DPIN96_PPMU_PR_MEASURE_SETUP              (VI_PR_MEASURE_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	RegisterProperty ( new DPIN96_PPMU_PR_RAILSV_SETUP          (VI_PR_RAILSV_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
	//
	//  register the GDT instrument for the hardware type
	//
    RegisterGDTInstrument( new DPIN96_PPMU_GDT_Instrument( hwTypeDD1096_32 ) );
    RegisterGDTInstrument( new DPIN96_PPMU_GDT_Instrument( hwTypeDD1096_64 ) );
}

void PPMU_DPIN96_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
  {
    return; // no tester type found (when no user_config)
  }

  std::string const boardNamePrefix(testerType + '_');
  std::string const boardName32(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_32);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
  std::string const boardName64(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_64);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());

  if (!testerType.compare("PHX")) {// PHX tester
    std::string const boardName32old(boardNamePrefix + "DD1096"); // backward compatibility
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32old.c_str());
  }
}

CSCInstrumentType *PPMU_DPIN96_DRIVER::GetInstrumentPtr()
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

void PPMU_DPIN96_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType * instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

  if (!instrument)
			return; // resources not used (not created): nothing to do
	// since dpin96_digital will call diamond service for each event. This
	// will not make any call.
	switch(driver_event) {
  	case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    	m_instrument = NULL;
	    break;
	case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
		// initialize all property cache to match the hardware
		for (int idx = GetPropertiesNum(); --idx >= 0;)
			if (GetProperty(idx))
				GetProperty(idx)->InitializeCache();
		break;
	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
		break;
	case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
	case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
		// initialize property cache to match the hardware
		//--------Config
		Dpin96PpmuConfigV->InitializeCache();
		Dpin96PpmuConfigI->InitializeCache();
		Dpin96PpmuConfigMode->InitializeCache();

		//--------Connect
		Dpin96PpmuConnectPath->InitializeCache();
		Dpin96PpmuHSConnectMode->InitializeCache();
		Dpin96PpmuLSConnectMode->InitializeCache();
		Dpin96PpmuSwitchMode->InitializeCache();
		Dpin96PpmuGateState->InitializeCache();
	
		//---------Force
		Dpin96PpmuVClampMin->InitializeCache();
		Dpin96PpmuVClampMax->InitializeCache();
		Dpin96PpmuVClampEnabled->InitializeCache();
		Dpin96PpmuVClampDisabledByForceV->InitializeCache();
		Dpin96PpmuIForce->InitializeCache();
		Dpin96PpmuIRange->InitializeCache();
		Dpin96PpmuForceType->InitializeCache();
		Dpin96PpmuVForce->InitializeCache();
		Dpin96PpmuVRange->InitializeCache();

		//---------Measure
		Dpin96PpmuMeasureType->InitializeCache();
		Dpin96PpmuMeasureIRange->InitializeCache();
		Dpin96PpmuMeasureInvalid->InitializeCache();
		Dpin96PpmuMeasureSamples->InitializeCache();
		Dpin96PpmuMeasureDelay->InitializeCache();
		Dpin96PpmuMeasureFilterType->InitializeCache();
		Dpin96PpmuMeasureFilterFreq->InitializeCache();
		Dpin96PpmuMeasureMode->InitializeCache();

		//----------LoadMode
		Dpin96PpmuDigitalLoadMode->InitializeCache();
		Dpin96PpmuDigitalLoadVref->InitializeCache();

		//---------Misc
		GetProperty(VI_PR_TIMEOUT)->InitializeCache();

		break;
	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
	// hardReset() is called to write reset register on board
	// should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
	case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
	case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
	default:
		break;
	}

}

int PPMU_DPIN96_DRIVER::GetHardwareType32()
{
	return hwTypeDD1096_32;
}

int PPMU_DPIN96_DRIVER::GetHardwareType64()
{
	return hwTypeDD1096_64;
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dpin96_ppmu_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new PPMU_DPIN96_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}
