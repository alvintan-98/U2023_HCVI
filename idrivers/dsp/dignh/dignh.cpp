/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
// Unison Header Files
#include "UnisonDriver.h"
#include "dignh.h"
#include "target_name.h"
#include "pthread.h"
#include "errno.h"
#include "dignh_hardware.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

// #define TRACE_DIGNH 1Spr_connect
#define MaxBBInput 0.600
#define MinEnvelopeFilterLength 1
#define MaxEnvelopeFilterLength 256

using namespace LTXC;

struct  BoardPartInfo
{
  unsigned      short   pfx;
  unsigned      short   id;
  unsigned      short   var;
  unsigned      short   rev;
  unsigned int    serNum;
};//From rf32_hardware.h

// DEFINES
#define	FOUR_MEGASAMPLES           		4194304
#define	EIGHT_MEGASAMPLES           		8388608
#define SIXTEEN_MEGASAMPLES			16777216

#define DIGNH_BRICK_1                           1
#define DIGNH_BRICK_2                           2

// Macro for SetCache - sets cache for all shared hw resources
#define SET_CACHE(Property, Instance, Value)                                         \
(                                                                                    \
    {                                                                                \
		Property->SetCache( Instance, Value);   						 			 \
    }                                                                                \
) 

#define SET_CACHE_2(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = Instance & 0xfffffffE;									 \
        for ( int idx = 0; idx < 2; idx++ ) 										 \
			Property->SetCache( firstInstance + idx, Value);   						 \
    }                                                                                \
) 

#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = Instance & 0xfffffffC;									 \
        for ( int idx = 0; idx < 4; idx++ ) 										 \
			Property->SetCache( firstInstance + idx, Value);   						 \
    }                                                                                \
) 

#define SET_CACHE_8(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
		int firstInstance = Instance & 0xfffffff8;									 \
        for ( int idx = 0; idx < 8; idx++ ) 										 \
			Property->SetCache( firstInstance + idx, Value);   						 \
    }                                                                                \
) 



// Constants
static const float		MaxSampleRate = 125e6;
static const float		MinSampleRate =40e6/256;    //Min Sample rate/Max decimation

// File Scope Statics
static DIGNH_HARDWARE *         DIGNHHardware = NULL;
static DIGNH_DRIVER*            UnisonDriver = NULL;    // Ptr to physical Unison driver
static UTL_PROPERTY_MANAGER*    PropertyMgr = NULL;	// Ptr to property manager
static UTL_PROPERTY_MANAGER*    RfPropertyManager = NULL;	// Ptr to RF property manager
static UTL_WAVEFORM_MANAGER*	WaveformMgr = NULL;     // Ptr to DSP instance of UTL_WAVEFORM_MANAGER
static UTL_DELAY_MANAGER*       DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
//static const UnsignedM2D*       MarkerSimData;          // Used between READ and DATA properties for markers
bool DIGNHIsDiag = false;

struct StartedHWInfo{
  StartedHWInfo (const unsigned int& slot, const unsigned int& channel, const unsigned int& instance) : Slot(slot), Channel(channel), Instance(instance) {}
  unsigned int Slot;
  unsigned int Channel;
  unsigned int Instance;
}; 

// '==' operator needs to be defined for List operation  move() 
// just checking Slot and Channel is sufficient
bool operator == (StartedHWInfo a, StartedHWInfo b) {
    return (a.Slot == b.Slot) && (a.Channel == b.Channel);
}
 
void LoadBBCalfactors(void);

// Structure retained between read and subsequent data collection
static const UTL_DSP_WAVEFORM_READ_STRUCT*	MostRecentWaveformReadSettings;
// Simulated overrange flag
static BoolM1D  SimulatedOverrangeFlag;

// used for abus connection management
//static unsigned abusConnectionID = 0;

static bool debugLog=false;

// Helper function to determine if the DIGNH is being simulated
bool SimulatingDIGHNH()
{
    bool    returnValue = UnisonDriver->GetPropertyManager()->GetSimulation();
    return returnValue;
}

char ConvertInstanceToTerminal(int instance)
{
	int	modulus = instance % 2;
	
	return ((modulus == 0) ? 'P' : 'N');
}

char ConvertInstanceToInput(int instance)
{
	int	modulus = instance % 4;
	
	return ((modulus == 0 || modulus == 1) ? 'A' : 'B');
}

double GetRangePropertyCache(unsigned instance);
double GetOffsetPropertyCache(unsigned instance);


static bool WaveformReadInteger=false;
static IntS WaveformScaleFactor;

#ifdef BOB //Not supported
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_BAND_REJECT_FILTER 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Not used in DIGNH, just keep value around in cache but ignore otherwise. The cache will retain whatever value the user
// set, but internally it's never used because DIGNH doesn't support a band reject filter.
// 
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_BAND_REJECT_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:

    // Constructor
    UTL_DIGNH_PR_BAND_REJECT_FILTER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (id, description, maxResources, DSP_FILTER_BYPASS) 
    {
        AddConstraint(DSP_FILTER_BYPASS);
        AddConstraint(DSP_FILTER_BAND_REJECT);
    }
};

static UTL_DIGNH_PR_BAND_REJECT_FILTER* BandRejectFilterProperty = NULL;
#endif
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CARRIER 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// This property is used to cache and provide constraints for the carrier frequency value used in downconversion.  This
// value is written using the UTL_DIGNH_PR_DOWNCONVERSION structure based property.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_CARRIER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGNH_PR_CARRIER* CarrierProperty = NULL;

/*********************************************************************
 * UTL_DIGNH_PR_CONFIGURATION
 *
 * Note below is from dighsb. Nighthawk does the same thing
 **********************************************************************/
// UTL_DIGNH_PR_CONFIGURATION 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Not used in DIGNH.  For this instrument, regardless of what user set, the get function should return DSP_DIRECT.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONFIG>
{
public:

    // Constructor
    UTL_DIGNH_PR_CONFIGURATION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONFIG> (id, description, maxResources, DSP_CONFIG_DIRECT) 
    {
        AddConstraint(DSP_CONFIG_DIRECT);
        AddConstraint(DSP_CONFIG_NULL);
    }

    // Read is overridden to always return DSP_CONFIG_DIRECT regardless of what was set by user
#if 0 
    void Read(const utl_IPinML& pins, DSPConfigM1D& config)
    {
        utl_IPinMLIter          iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            int         pinIndex = (*iter).GetPinIndex();
            SITE     	site = (*iter).GetSite();
            
            config[site][pinIndex] = DSP_CONFIG_DIRECT;
        }
    }
#endif

};

static UTL_DIGNH_PR_CONFIGURATION* ConfigurationProperty = NULL;


//-------------------------------------------------------------------------------
//  UTL_DIGNH_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------

class UTL_DIGNH_PR_SELECTED_PATTERN_NAME: public UTL_PROPERTY_STRING_PM1D
{
public:    
    UTL_DIGNH_PR_SELECTED_PATTERN_NAME (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_STRING_PM1D(propertyId, description, maxResources, "")
        {}
};

static UTL_DIGNH_PR_SELECTED_PATTERN_NAME* SelectedPatternName = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONNECT_MODE_DUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect modes allowed by the DIGNH for the DUT path.  Validates against a set of enumerations.  Note that this list of
// valid modes was determined using Cadence syntax implementation, which is a subset of the instrument's StepTech capabilities.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGNH_PR_CONNECT_MODE_DUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
        AddConstraint(DSP_MODE_SE);
    }
};

static UTL_DIGNH_PR_CONNECT_MODE_DUT* ConnectModeDUTProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONNECT_MODE_IF
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATION
//
// Connect modes allowed by the DIGNH for the NIGHTHAWK IF path.  The property isn't validated because the mode is irrelevant when
// the path is set to IF.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONNECT_MODE_IF : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGNH_PR_CONNECT_MODE_IF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
        AddConstraint(DSP_MODE_SE);
    }
};

static UTL_DIGNH_PR_CONNECT_MODE_IF* ConnectModeIFProperty = NULL;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONNECT_STATE_DUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGNH for the DUT path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGNH_PR_CONNECT_STATE_DUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGNH_PR_CONNECT_STATE_DUT* ConnectStateDUTProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONNECT_STATE_IF
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGNH for the IF path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONNECT_STATE_IF : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGNH_PR_CONNECT_STATE_IF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGNH_PR_CONNECT_STATE_IF* ConnectStateIFProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_DECIMATION_RATIO
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Decimation ratio is read from hardware by the UTL_DIGNH_PR_ENABLE_DOWNCONVERSION property.  It isn't set by users, just
// read back from hardware so cache isn't needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_DECIMATION_RATIO(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

};

static UTL_DIGNH_PR_DECIMATION_RATIO* DecimationRatioProperty = NULL;



//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_DOWNCONVERSION_STATUS 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// Set by the UTL_DIGNH_PR_ENABLE_DOWNCONVERSION property.  No need for validation as this is a boolean value.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_DOWNCONVERSION_STATUS : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_DOWNCONVERSION_STATUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGNH_PR_DOWNCONVERSION_STATUS* DownconversionStatusProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_DUT_IMPEDANCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Not used in DIGNH, just keep value around in cache but ignore otherwise.  The cache will simply return what the user
// had set in this call, but it's never used.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_DUT_IMPEDANCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 50.0) 
    {
    }
    // Constraints for the offset
    void GetConstraints(double& min, double& max) const
  {
    min = 0.0;//BOB Need to change these but not sure what they should be
    max = 10e9;//Pick some number;
    }
  void Write(const utl_IPinML& pins, const FloatM1D& impedance)
  {
    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	unsigned int    slot = (*iter).GetBoardSlot();
	unsigned int    channel = (*iter).GetBoardChannel();
	int             pinIndex = (*iter).GetPinIndex();
	SITE            site = (*iter).GetSite();
	int             instance = (*iter).GetInstance();
	double          impedanceValue = impedance[site][pinIndex];
	
	if (!IsRedundant(instance, impedanceValue))
	  {
	    DIG_CONNECT::ConnectBBTermination(slot, channel, impedanceValue);
	    SetCache(instance, impedanceValue);
	
	    
	    //Need to reset the offset voltage with new impedance value
	    if(NH_STS_ERROR == DIG_IO::SetBBOffsetVoltage(slot, channel,  GetCache(instance),GetRangePropertyCache(instance), GetOffsetPropertyCache(instance))){
	      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetBBOffsetVoltage in dignh driver failed", 
			      *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	    }
	  }
      }
  }
};

static UTL_DIGNH_PR_DUT_IMPEDANCE* DUTImpedanceProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONVERTER_RATE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_CONVERTER_RATE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGNH_PR_CONVERTER_RATE* ConverterRateProperty = NULL;




//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_IF 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// This property is used to cache and provide constraints for the intermediate frequency value used in downconversion.  This
// value is written using the UTL_DIGNH_PR_DOWNCONVERSION structure based property.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_IF : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_IF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGNH_PR_IF*  IFProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_INVALID_MEASURE_VALUE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the "invalid measure value" used to indicate "invalid" data.  It's only cached and doesn't need validation.  This 
// value is not written to DIGNH hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_INVALID_MEASURE_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGNH_PR_INVALID_MEASURE_VALUE* InvalidMeasureValueProperty = NULL;


//-------------------------------------------------------------------------------------------------------------------------- 
// UTL_DIGNH_PR_LOOP_COUNT 
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE 
//  
// Defines the loop count for a waveform.  Users call SetLoopCount() in the generic driver to specify how many loops will be  
// performed for a waveform as the DIGNH provides the ability to capture a sample set multiple times (loops). This setting  
// is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn will call the GetConstraints() of this property.   
// The hardware setting is subsequently read by the GetLoopCount() statement in the generic driver which reads the cached value  
// for this setting. 
//-------------------------------------------------------------------------------------------------------------------------- 
class UTL_DIGNH_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D 
{ 
public: 
 
    // Constructor 
    UTL_DIGNH_PR_LOOP_COUNT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1)  
    { 
    } 
}; 
 
static UTL_DIGNH_PR_LOOP_COUNT* LoopCountProperty = NULL; 
 

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_LOW_PRECISION_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the low precision mode of the DIGNH.  This value is cached for later use writing to hardware.  No validation 
// needed for bool.  This value is written to hardware during the definition or reading of a waveform.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_LOW_PRECISION_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_LOW_PRECISION_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGNH_PR_LOW_PRECISION_MODE* LowPrecisionModeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_LOW_SAMPLING_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the low sampling mode of the DIGNH.  This value is written to cache only.  However, it will be transmitted to
// hardware on ReadWaveform() or DefineWaveform() statements. No validation needed for bool.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_LOW_SAMPLING_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_LOW_SAMPLING_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGNH_PR_LOW_SAMPLING_MODE* LowSamplingModeProperty = NULL;
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_OFFSET
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the offset voltage.  Constraints are between -5V and +5V.  Users call SetOffset() in the generic driver to
// specify the offset voltage, but the value is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn 
// will call GetConstraints().  The hardware value is subsequently read by the GetOffset() statement in the generic driver 
// which will utilize this UTL_DIGNH_PR_OFFSET property if the pin was prepared, else it will simply return the value from 
// the Waveform instance in the generic driver.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_OFFSET;
static UTL_DIGNH_PR_OFFSET* OffsetProperty = NULL;

class UTL_DIGNH_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_OFFSET(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    // Constraints for the offset
    void GetConstraints(double& min, double& max) const
    {
      min = -5.0;//BOB Need to change these but not sure what they should be
        max = 5.0;
    }
	
    // Writes the offset value to hardware
  void Write(const utl_IPinML& pins, const FloatM1D& offset)
  {

    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	unsigned int    slot = (*iter).GetBoardSlot();
	unsigned int    channel = (*iter).GetBoardChannel();
	int             pinIndex = (*iter).GetPinIndex();
	SITE            site = (*iter).GetSite();
	int             instance = (*iter).GetInstance();
	double          offsetValue = offset[site][pinIndex];
	
	if (!OffsetProperty->IsRedundant(instance, offsetValue))
	  {
	    if(NH_STS_ERROR == DIG_IO::SetBBOffsetVoltage(slot,channel, DUTImpedanceProperty->GetCache(instance), GetRangePropertyCache(instance), offsetValue)){
	      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetBBOffsetVoltage in dignh driver failed", 
			      *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	    }else
	      OffsetProperty->SetCache(instance, offsetValue);
	  }
      }
  }
};

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_OFFSET_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
// 
// Defines the offset mode.  Constraints are composed of a set of enumerations.  Value is written to hardware and cached.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_OFFSET_MODE;
static UTL_DIGNH_PR_OFFSET_MODE*	OffsetModeProperty = NULL;

class UTL_DIGNH_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>
{
public:

    // Constructor
    UTL_DIGNH_PR_OFFSET_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE> (id, description, maxResources, DSP_OFFSET_GROUND) 
    {
        AddConstraint(DSP_OFFSET_GROUND);
        AddConstraint(DSP_OFFSET_DUT);
        AddConstraint(DSP_OFFSET_INTERNAL); 
    }

    // Writes the offset mode (reference) to hardware
    void Write(const utl_IPinML& pins, const DSPOffsetModeM1D& mode)
    {

      logStatus("IN: UTL_DIGNH_PR_OFFSET_MODE::Write");
      utl_IPinMLIter iter;
      for (iter = pins.Begin(); !iter.End(); iter++)
        {
	  unsigned int        slot = (*iter).GetBoardSlot();
	  unsigned int        channel = (*iter).GetBoardChannel();
	  int                 pinIndex = (*iter).GetPinIndex();
	  SITE                site = (*iter).GetSite();
	  int                 instance = (*iter).GetInstance();
	  //char                input = (((instance + 1) >> 1) % 2) ? 'B' : 'A';
	  DIG_IO::BB_DC_OFFSET   offsetMode = DIG_IO::BB_USER_DC;
	  DSP_OFFSET_MODE     modeEnum = mode[site][pinIndex];
	  
	  // If not redundant, then write to legacy driver and save to cache
	  if (!OffsetModeProperty->IsRedundant(instance, modeEnum))
            {
	      // Write to hardware and cache
	      DIG_CONNECT::ConnectBBOffsetMode(slot, channel, offsetMode);
	      OffsetModeProperty->SetCache(instance, modeEnum);

	      //Need to recalculate the offset voltage with new mode
	      if(NH_STS_ERROR == DIG_IO::SetBBOffsetVoltage(slot, channel,  DUTImpedanceProperty->GetCache(instance), 
							    GetRangePropertyCache(instance), GetOffsetPropertyCache(instance))){
		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetBBOffsetVoltage in dignh driver failed", 
				*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	      }
            }
        }
    }
};
//BOB I don't think we support this. Waiting to hear back from Rich
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_OVERRANGE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE
// 
// Reads the overrange flag from hardware.  It isn't set by users, just read back from hardware so cache isn't needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_OVERRANGE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_OVERRANGE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

    // Reads overrange flag for passed pins
    void Read(const utl_IPinML& pins, BoolM1D& overrangeFlag)
    {
        utl_IPinMLIter      iter;
        utl_IRWBoolM1DIter  valueIter(overrangeFlag, iter);
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            if (SimulatingDIGHNH())
            {

                int             pinIndex = (*iter).GetPinIndex();
                SITE            site = (*iter).GetSite();
                
                (*valueIter) = SimulatedOverrangeFlag[site][pinIndex];
            }
            else
            {
                unsigned int slot = (*iter).GetBoardSlot();
                unsigned int channel = (*iter).GetBoardChannel();

                (*valueIter) = DIG_IO::GetOverRangeFlag(slot, channel);
            }
        }

    }
};

static UTL_DIGNH_PR_OVERRANGE* OverrangeProperty = NULL;

/**************************************************************************************
 * UTL_DIGNH_PR_TRIGGER_SKEW
 * ATOMIC PROPERTY
 * UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE
 * 
 * Reads the trigger skew registers from FPGA.  It isn't set by users, just read back from hardware so cache isn't needed.
 *
 ***********************************************************************************************/
class UTL_DIGNH_PR_TRIGGER_SKEW : public  UTL_PROPERTY_UNSIGNED_PM1D 
{
public:

  // Constructor
  UTL_DIGNH_PR_TRIGGER_SKEW(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_UNSIGNED_PM1D(id, description, maxResources, false) 
  {
  }

  // Reads overrange flag for passed pins
  void Read(const utl_IPinML& pins, UnsignedM1D& triggerSkew)
  {

    utl_IPinMLIter      iter;
    utl_IRWUnsignedM1DIter  valueIter(triggerSkew, iter);
    for (iter = pins.Begin() ; !iter.End() ; iter++)
      {
	int             pinIndex = (*iter).GetPinIndex();
	//SITE            site = (*iter).GetSite();
	unsigned slot = (*iter).GetBoardSlot();
	unsigned channel = (*iter).GetBoardChannel();
	
	(*valueIter) = DIG_IO::GetTriggerSkewRegister(slot, channel);
      }
  }
};

static UTL_DIGNH_PR_TRIGGER_SKEW* TriggerSkewProperty = NULL;
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_POINTS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the number of points allowed in a waveform.  Users call SetPoints() in the generic driver for a particular waveform
// to specify the number of points in that waveform, but the value is only written to hardware during execution of the Prepare 
// statement, which in turn will call GetConstraints().  When a user calls the GetPoints() statement in the generic driver,
// that statement will utilize this UTL_DIGNH_PR_POINTS property if the pin was prepared, else it will simply return the value 
// from the Waveform instance in the generic driver.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_POINTS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

    // Constraints for the offset
    void GetConstraints(unsigned int& min, unsigned int& max) const
    {
        min = 1;
        max = SIXTEEN_MEGASAMPLES;
    }
};

static UTL_DIGNH_PR_POINTS* PointsProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_RANGE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the voltage range.  Constraints are between 0 - .66 v peak-to-peak  Users call SetRange() in the generic driver to
// specify the voltage range, but the value is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn 
// will call GetConstraints().  The hardware value is subsequently read by the GetRange() statement in the generic 
// driver which uses the UTL_DSP_PR_WAVEFORM_SETUP_READ property, task set to UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK.
//
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_RANGE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

  // There are 3 BB gain paths; x 1.55,  x 4, and x16.
  // The max voltage into the ADC is 1.024V. Therefore max BB input voltage is 1.024/ 1.55 (nominally 660.6mV)
  // Except, the 1.55 gain path may not be exactly 1.55 so we need to get the calibrated actual gain to figure out max voltage
  // Exceot the gain varies depending on input impedance (50 ohms or HI Z).
  // Except the gain varies from channel to channel
  // Except different channels may have different impedance
  // So at Prepare time we need to do 
  //      Prepare BB impedance first
  //      then prepare BB range.....which will call this function
  //      then prepare BBoffset
    void GetConstraints(double& min, double& max) const
    {
        min = 0;
        max = MaxBBInput; //BOB For now pick level all channels will be sure to meet. Waiting for value from Rich
    }
};

static UTL_DIGNH_PR_RANGE* RangeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_RESOLUTION
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the resolution.  For this instrument, only valid setting is DSP_RESOLUTION_HS.  Other DSPResolution enumerated 
// values will be accepted, but ignored and won't generate faults. The cache will always return whatever the user had set
// even though only DSP_RESOLUTION_HS is used.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_RESOLUTION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_RESOLUTION>
{
public:

    // Constructor
    UTL_DIGNH_PR_RESOLUTION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_RESOLUTION> (id, description, maxResources, UTL::DSP_RESOLUTION_HR) 
    {
        AddConstraint(DSP_RESOLUTION_HR);
        AddConstraint(DSP_RESOLUTION_HS);
    }
};

static UTL_DIGNH_PR_RESOLUTION* ResolutionProperty = NULL;

#ifdef BOB //Not supported
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the sample clock reference.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and has only one valid 
// setting for the DIGNH: DSP_CLOCK_REF_AUTO.  
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF>
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF> (id, description, maxResources, DSP_CLOCK_REF_AUTO) 
    {
        AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

static UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE* SampleClockReferenceProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the SyncRef string used for sample clock.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and must
// be constrained to a valid set of SyncRef values for the pins it is being used on.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGNH_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF* SampleClockReferenceSyncrefProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the sample clock source.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and validates against a 
// set of enumerations.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE>
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE> (id, description, maxResources, DSP_CLOCK_INTERNAL) 
    {
        AddConstraint(DSP_CLOCK_INTERNAL);
	// AddConstraint(DSP_CLOCK_DUT);
        //AddConstraint(DSP_CLOCK_EXTERNAL);
        //AddConstraint(DSP_CLOCK_SYNCBUS);
    }
};

static UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE* SampleClockSourceProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE_SYNCREF
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the SyncRef string used for sample clock reference.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property 
// and must be constrained to a valid set of SyncRef values for the pins it is being used on.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE_SYNCREF : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE_SYNCREF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGNH_PR_SAMPLE_CLOCK_SOURCE_SYNCREF* SampleClockSourceSyncrefProperty = NULL;
#endif
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLE_RATE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the sample rate.  Constraints are between 0 and 105MSPS.  Users call SetSampleRate() in the generic driver to
// specify the sample rate, but the value is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn 
// will call GetConstraints().  The hardware value is subsequently read by the GetSampleRate() statement in the generic 
// driver which uses the UTL_DSP_PR_WAVEFORM_SETUP_READ property, task set to UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK.
// 
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLE_RATE;
static UTL_DIGNH_PR_SAMPLE_RATE* SampleRateProperty = NULL;

class UTL_DIGNH_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLE_RATE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      logStatus("IN: UTL_DIGNH_PR_SAMPLE_RATE::GetConstraints");
	mini = MinSampleRate;  // 40 Mhz
	maxi = MaxSampleRate;  // 140Mhz
    }
        
  bool Validate(const unsigned instance,  double sampleRate){
    if(sampleRate<MinSampleRate || sampleRate>MaxSampleRate)
      return false;
    else
      return true;
  }
    // Validate the sample rate.  We can't just override GetConstraints() since the validation depends on other setup. 
    // If no downconversion is used, then the maximum sample rate is 50 MHz, otherwise it is the instrument's upper limit 
    // which is 105 MHz.
    bool Validate(const utl_IPinML& pins, const FloatM1D& sampleRate)
    {
      logStatus("IN: UTL_DIGNH_PR_SAMPLE_RATE::Validate");
        utl_IPinMLIter          iter;
        utl_IRFloatM1DIter  valueIter(sampleRate, iter);
        
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            float       min, max;
            int         instance = (*iter).GetInstance();
            
            if (DownconversionStatusProperty->GetCache(instance))
            {
                min = MinSampleRate;
                max = 140e6;//BOB to check
            }
            else
            {
                min = MinSampleRate;
                max = MaxSampleRate;
            }
            
            float value = *valueIter;
            if (value < min || value > max)
            {
                return false;
            }
        }
        
        return true;
    }

  // Sets the Digitizer clock rate which may be the sampleRate, 
  // or if decimation is being used, will set to sampleRate*decimationRatio
  bool PrepareSampleRate(const unsigned int slot, const unsigned int instance, float sampleRate)
  {
    if(isLogOn())
      logStatus("IN: UTL_DIGNH_PR_SAMPLE_RATE::PrepareSampleRate sampleRate=%d",sampleRate);
    
    double SampleClockFrequency;
    unsigned deciRatio=DecimationRatioProperty->GetCache(instance);
    
    //Will return SampleClockFrequency based on SampleRate and decimationRatio.
    //May change decimation ratio
    if(DIG_IO::GetDigSampleClockFreq(slot, sampleRate, deciRatio,SampleClockFrequency) == NH_STS_ERROR)
      return false;
    
    if(!DecimationRatioProperty->IsRedundant(instance,deciRatio))
      SET_CACHE_4(DecimationRatioProperty,instance, deciRatio);
    
    if(debugLog)
      printf("    PrepareSampleRate sampleRate=%9.3fMhz deciRatio=%d SampleClockFrequency=%9.3fMhz\n",
	     sampleRate/1000000,deciRatio,SampleClockFrequency/1000000);
    
    DIG_IO::SetSampleRate(slot, SampleClockFrequency);
    SET_CACHE_4(SampleRateProperty, instance, sampleRate);
    SET_CACHE_4(ConverterRateProperty, instance, SampleClockFrequency);//BOB Waiting to hear back from James if this is legit...
    
    return true;
  }

    void Write (const utl_IPinML& pins, const FloatM1D &value)
    {
        utl_IPinMLIter     ipin;
	utl_IRFloatM1DIter iSampleRate(value, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
	    int hwType = (*ipin).GetHardwareType();

	    // set sample rate iff dignh
	    if (hwType == UnisonDriver->HWTypeDIGNH) 
	    {

		unsigned int slot     = (*ipin).GetBoardSlot();
		unsigned int instance = (*ipin).GetInstance();

		if(false == PrepareSampleRate(slot, instance, *iSampleRate)){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error setting sampleRate",  
				  UTL_VOID, NO_SITES, "property", this->GetName(), __FILE__, __LINE__); 
		}else
		  DelayManager->QueueSystemDelay   (1.0e-3);//BOB Not sure what this does
	    }
	}
    }

};

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_SAMPLES_PER_POINT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// Number of samples per point.  Any value accepted, but this is always one internally to the DIGNH.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_SAMPLES_PER_POINT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_SAMPLES_PER_POINT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D(id, description, maxResources, 1) 
    {
    }
};

static UTL_DIGNH_PR_SAMPLES_PER_POINT* SamplesPerPointProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_STOP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Stops the digitizer from running.  The value is superfluous and isn't cached.  What the UTL_DIGNH_PR_STOP property really 
// uses is the Write() method to send a signal to stop the hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
public:   

    // Constructor
    UTL_DIGNH_PR_STOP (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Writes simply stops the digitizer hardware from running 
    void Write (const utl_IPinML& pins, const int& value) 
  	{
	  logStatus("IN: UTL_DIGNH_PR_STOP::Write");
        utl_IPinMLIter iter;
	bool brick1Stopped=false, brick2Stopped=false;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            unsigned int slot = (*iter).GetBoardSlot();
            unsigned int channel = (*iter).GetBoardChannel();

	    unsigned brick=SLOT_TO_BRICK(slot);
	    if( (brick == 1 & !brick1Stopped) || (brick == 2 & !brick2Stopped) )
		DIG_IO::StopWaveform(slot, channel);
        }
    }
};

static UTL_DIGNH_PR_STOP* StopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_TIMEOUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Sets the timeout value that is used when waiting on digitizing.  This is cached and doesn't reside in hardware.  Therefore,
// no read or write methods needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:

    // Constructor
    UTL_DIGNH_PR_TIMEOUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_FLOAT_S (id, description, 1.0) 
    {
    }

    // Constrain between 0 and 120 seconds
    void GetConstraints(double& min, double& max) const
    {
        min = 0.0;
        max = 120.0;
    }
};

static UTL_DIGNH_PR_TIMEOUT* TimeoutProperty = NULL;

/************************************************
 * UTL_DIGNH_PR_TRIGGER_DELAY
 ***********************************************/
class UTL_DIGNH_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

  // Constructor
  UTL_DIGNH_PR_TRIGGER_DELAY(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
  {
  }

  void GetConstraints(double& min, double& max) const
  {
    min = -255 / 105e6; // use default sample rate of 105e6 samples/second => -2.428uS
    max = 255 / 105e6;  // use default sample rate of 105e6 samples/second =>  2.428uS
  }

  void Write(const utl_IPinML& pins, const FloatM1D& delay)
  {
    utl_IPinMLIter iter;
    utl_IRFloatM1DIter  delayIter(delay, iter);
    float sampleRate;
    int   samples;
    
    for (iter = pins.Begin(); !iter.End(); iter++)
    {
	    unsigned    slot = (*iter).GetBoardSlot();
	    unsigned    channel = (*iter).GetBoardChannel();
        int    instance = (*iter).GetInstance();
 
        // sample rate is in cache
        sampleRate = SampleRateProperty->GetCache(instance);
        samples = (int)((*delayIter) * sampleRate); //convert from seconds to samples
        
        DIG_IO::SetTriggerDelayRegister(slot, channel, samples);
    }
  }

  void Read(const utl_IPinML& pins, FloatM1D& delay)
  {
    utl_IPinMLIter iter;
    utl_IRWFloatM1DIter  delayIter(delay, iter);
    float sampleRate, samples;
    
    for (iter = pins.Begin(); !iter.End(); iter++)
    {
	    unsigned    slot = (*iter).GetBoardSlot();
	    unsigned    channel = (*iter).GetBoardChannel();
        int    instance = (*iter).GetInstance();
 
        // sample rate is in cache
        sampleRate = SampleRateProperty->GetCache(instance);
        samples = DIG_IO::GetTriggerDelayRegister(slot, channel);
        (*delayIter) = ((float)samples)/sampleRate; //convert from samples to seconds
    }
  }
};

static UTL_DIGNH_PR_TRIGGER_DELAY* TriggerDelayProperty = NULL;

class UTL_DIGNH_PR_TRIGGER_TIME_OFFSET : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    UTL_DIGNH_PR_TRIGGER_TIME_OFFSET(UTL_DSP_PR  id, UTL_PROPERTY_DESCRIPTION description):
                        UTL_PROPERTY_STRUCT_PINML(id, description){}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT& st = (const UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT&) value;
        DSPTriggerTypeS  Type = st.Type;
        float sampleRate;
        int samples;
        FloatM1D Offset = st.Offset;    //Offset is specified in seconds
        utl_IPinMLIter iter;
        utl_IRWFloatM1DIter  offsetIter(Offset, iter);
        
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
	        unsigned    slot    = (*iter).GetBoardSlot();
	        unsigned    channel = (*iter).GetBoardChannel();
	        int    instance = (*iter).GetInstance();
            // sample rate is in cache
            sampleRate = SampleRateProperty->GetCache(instance);
            
            if(st.Task == UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK)
            {
                samples = (int)((*offsetIter) * sampleRate); //convert from seconds to samples
                //The RF and DSP API use positive numbers to indicate a delay and negative numbers to indicate a pre-trigger
                //The NightHawk FPGA uses the opposite, so we will invert the sign here.
                samples *= -1;  
                DIG_IO::SetTriggerDelayRegister(slot, channel, samples);
            }
            else if(st.Task == UTL_DSP_GET_TRIGGER_TIME_OFFSET_TASK)
            {
                samples = DIG_IO::GetTriggerDelayRegister(slot, channel);
                //The RF and DSP API use positive numbers to indicate a delay and negative numbers to indicate a pre-trigger
                //The NightHawk FPGA uses the opposite, so we will invert the sign here.
                samples *= -1;  
                (*offsetIter) = ((float)samples)/sampleRate; //convert from samples to seconds
            }
        }
    }
};
static UTL_DIGNH_PR_TRIGGER_TIME_OFFSET* TriggerTimeOffsetProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_TRIGGER_EVENT_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger event for the START trigger of the DIGNH instrument.  The generic driver writes the trigger event
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerEvent(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_TRIGGER_EVENT_START : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>
{
public:

    // Constructor
    UTL_DIGNH_PR_TRIGGER_EVENT_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT> (id, description, maxResources, DSP_TRIGGER_RISING) 
    {
        AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_DIGNH_PR_TRIGGER_EVENT_START* TriggerEventStartProperty = NULL;




//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_TRIGGER_SOURCE_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger source for the START trigger of the DIGNH instrument.  The generic driver writes the trigger source
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSource(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_TRIGGER_SOURCE_START : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE>
{
public:

    // Constructor
    UTL_DIGNH_PR_TRIGGER_SOURCE_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE> (id, description, maxResources, DSP_TRIGGER_SYNCBUS) 
    {
        AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_DIGNH_PR_TRIGGER_SOURCE_START* TriggerSourceStartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_TRIGGER_STATUS_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger state for the START trigger of the DIGNH instrument.  The generic driver writes the trigger state
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerConnectionState(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_TRIGGER_STATUS_START : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGNH_PR_TRIGGER_STATUS_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGNH_PR_TRIGGER_STATUS_START* TriggerStatusStartProperty = NULL;



//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_UTP_AVERAGES
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the UTP averages for a waveform.  Constraints are between 1 and 65535 for DIGNH.  Users call SetUTPAverages() in 
// the generic driver to specify how many averages will be performed for a waveform.  The DIGNH provides hardware averaging
// capabilities.  This setting is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn will call the
// GetConstraints() of this property.  The hardware setting is subsequently read by the GetUTPAverages() statement in the generic 
// driver which reads the cached value for this setting.
//
// NOTE: The Write method of the UTL_DSP_PR_PREPARE property will need to check if the average count is one and if so, it 
// will need to disable UTP averaging in hardware, otherwise enable UTP averaging in hardware with count specified by user.
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_UTP_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_UTP_AVERAGES(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

    // Constraints are from 2 to 65535 in the DIGNH hardware, but we allow a value of 1 to indicate no averaging done.
    void GetConstraints(unsigned int& min, unsigned int& max) const
    {
        min = 1;
        max = 1024; //limiting to 1024 as per SPR 148566
    }
};

static UTL_DIGNH_PR_UTP_AVERAGES* UTPAveragesProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_WAIT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Performs a wait operation that returns after execution complete or a timeout. Timeout status is obtained returned by the 
// legacy driver's GetTimeOutFlag() call.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGNH_PR_WAIT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

    // Performs a wait operation that returns after execution complete or a timeout.
    void Read(const utl_IPinML& pins, BoolM1D& waitResult)
    {
		
      utl_IPinMLIter      iter;
      utl_IRWBoolM1DIter valueIter(waitResult, iter);
      for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
	  unsigned int slot = (*iter).GetBoardSlot();
	  unsigned int chan = (*iter).GetBoardChannel();
	  
	  (*valueIter) = DIG_IO::Wait(slot,TimeoutProperty->GetCache(), chan);
        }			
    }
};

static UTL_DIGNH_PR_WAIT* WaitProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_INITIALIZE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Initializes a set of pins on the DIGHSB instrument to power up settings basically acting like a "reset" on a per pin basis.  
// The actual value of this property isn't relevant and therefore isn't cached.  The legacy driver for the DIGHSB does the
// following upon calling it's BoardInit method:
//      Initializes firmware
//      Sets 10MHz clock
//      Initializes memory
//      Sets sample rate to 75 MHz on both channels
//      Sets clock to DDS (internal clock) for both channels
//      Disconnects sync trigger on both channels
//      Sets filter to none for both channels
//      Sets range to none for both channels
//      Sets measure type to TIME for both channels
//      Stops any execution on both channels
//      Sets the offset to GND for both channels
//      Disconnects both channels
//      Sets LO frequency to 75 MHz for both channels
//      Disables downconversion on both channels
//      Disables the point clock divider on both channels (related to low sampling mode)
//      Sets UTP averaging to 1 for both channels (done in shadow memory)
//      Gets calibration state
//
// We call the BoardInit first for each slot of DIGHSB present but we must also take the appropriate actioins to update the 
// Unison cache to ensure that it is synchronized with the actions taken in BoardInit.  Additionally we may also need to
// override the initialization settings of the legacy driver so that we setup the instrument according to the initialization
// defaults indicated in the DSPSyntax document.  Here are the overrides:
//      Disable markers
//      Set sample rate to 105MHz (MAX) for pins being initialized
//      Set range to 5V (MAX) for pins being initialized
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   

    // Constructor
  UTL_DIGNH_PR_INITIALIZE (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(id, description) 
  {
  }
  
  void InitializeChannel( const unsigned int& slot, const unsigned int& channel, const unsigned int& instance)
  {


    //NH_IO_STATUS           status = NH_STS_ERROR;
    
    //Cache only properties
    ConfigurationProperty->SetCache(instance,DSP_CONFIG_DIRECT );
    SET_CACHE_4(UTPAveragesProperty,          instance, 1);
    SET_CACHE_4(LoopCountProperty,            instance, 1); 
    SET_CACHE_4(PointsProperty,               instance, 1);
    SET_CACHE_4(ResolutionProperty,           instance, DSP_RESOLUTION_HS);
    TimeoutProperty->SetCache(1);                     
    InvalidMeasureValueProperty->SetCache(instance, 2e33);
    SET_CACHE_4(LowPrecisionModeProperty,     instance, false);
    SET_CACHE_4(LowSamplingModeProperty,      instance, false);
    SET_CACHE_4(SelectedPatternName,          instance, " ");
	
	
	
    // Disconnect Channel
    DIG_CONNECT::Disconnect(slot,channel);
    
    ConnectStateDUTProperty->SetCache(instance, CONNECT_OFF);
    ConnectStateIFProperty->SetCache(instance, CONNECT_OFF);
    
    ConnectModeDUTProperty->SetCache(instance, DSP_MODE_SE);
    ConnectModeIFProperty->SetCache(instance, DSP_MODE_SE);
	

    //Initialize channel connections per Rich's diagram	
    DIG_CONNECT::ConnectBBTermination(slot, channel, 50.0);
    DUTImpedanceProperty->SetCache(instance, 50.0);
    OffsetModeProperty->SetCache(instance, DSP_OFFSET_GROUND);
    RangeProperty->SetCache(instance, MaxBBInput);

    //Set up BB offset voltage
    DIG_IO::SetBBOffsetVoltage(slot, channel, 50, DIG_IO::GetResolvedBBRange(MaxBBInput), 0.0);
    OffsetProperty->SetCache(instance, 0.0);
	
    // Set decimation ratio to 0
    DIG_IO::SetDigDecimationStages(slot,0);
    SET_CACHE_4(DecimationRatioProperty,      instance, 0);

    //Set default sample rate
    DIG_IO::SetSampleRate(slot,77.75879e6); //77.75879e6 is the default value set by the hardware. Original Value = 105e6;
    SET_CACHE_4(SampleRateProperty, instance, 77.75879e6);

    // Set downconversion freq to 0
    DIG_IO::SetDigDDC_NCOFreq(slot,0.0,105e6);
    SET_CACHE_4(DownconversionStatusProperty, instance, false);
    SET_CACHE_4(CarrierProperty,              instance, 0.0);
    SET_CACHE_4(IFProperty,                   instance, 0.0);
    SET_CACHE_4(ConverterRateProperty,        instance, 0.0);

    //BOB Need to set trigger delay to 0 when we have API done. See spr  148146
    DIG_IO::SetTriggerDelayRegister(slot, channel, 0);
    TriggerDelayProperty->SetCache(instance, 0.0);


    //Set up triggers for all channels to trigger on  CPU_0
    DIG_IO::SetTriggerConnection(slot, DIG_IO::NH_TRIGGER_CPU,DIG_IO::NH_TRIGGER_INTERNAL);
    //BOB Need to figure out what to do with caches

#ifdef BOB

                 
     TriggerConnectProperty->SetCache(instance, );
     TriggerDelayProperty->SetCache(instance, );
     TriggerEventStartProperty->SetCache(instance, );                
     TriggerEventStepProperty->SetCache(instance, );                
     TriggerSourceStartProperty->SetCache(instance, );               
            
     TriggerStatusStartProperty->SetCache(instance, );
     TriggerStatusStepProperty->SetCache(instance, );
     TriggerSyncrefStartProperty->SetCache(instance, );              
     TriggerSyncrefStepProperty->SetCache(instance, );              

     WaveformDataProperty->SetCache(instance, );
     WaveformProperty->SetCache(instance, );
     WaveformReadProperty->SetCache(instance, );
     WaveformSetupReadProperty->SetCache(instance, );
     ConverterRateProperty->SetCache(instance, );

#endif
	    
	
	
	
	
	
	// Synchronize cache for start trigger
	SET_CACHE_8(TriggerStatusStartProperty,   instance, CONNECT_OFF);
	
    
	


	DelayManager->QueueSystemDelay   (1.0e-3);

    }

    // Write initial settings to the hardware
    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter  iter;

        // Synchronize cache to reflect initialization that occurred in legacy driver's BoardInit.  Also, make any Unison 
        // adjustments to the legacy driver's initialized state for cases where the default board initialization doesn't 
        // agree with what we have decided in the DSPSyntax document.
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
	    unsigned int    	        channel = (*iter).GetBoardChannel();
            unsigned int    	        slot    = (*iter).GetBoardSlot();
            int     	        instance = (*iter).GetInstance();
            //NH_IO_STATUS           status;

            InitializeChannel ( slot, channel, instance );

	    // Initialize the simulated overrange flag if we are in simulation
	    if (SimulatingDIGHNH())
	    {
	      int             pinIndex = (*iter).GetPinIndex();
	      SITE            site = (*iter).GetSite();
            
	      SimulatedOverrangeFlag[site][pinIndex] = false;
	    }
        }

        #ifdef TRACE_DIGNH
            printf("TRACE[DIGNH]=> Leaving UTL_DIGNH_PR_INITIALIZE::Write\n");
        #endif
    }

};

static UTL_DIGNH_PR_INITIALIZE* InitializeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_WAVEFORM_DATA
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Reads existing data that was previously captured and currently resides in digitizer buffers. This property should be used
// only after the UTL_DIGNH_PR_WAVEFORM_READ property's Write method was invoked.  That method saves off a pointer to the
// UTL_DSP_WAVEFORM_READ_STRUCT sent by the generic DSP driver and is used here in the UTL_DIGNH_PR_WAVEFORM_DATA::Read()
// method to control how data is read.
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
{
public:
    // Constructor
    UTL_DIGNH_PR_WAVEFORM_DATA(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_FLOAT_PM2D (id, description) 
    {
    }

    void ReadTask(const utl_IPinML& pins, FloatM2D& data);
  //    void ReadFloatTask(const char* waveName, const unsigned& slot, const unsigned& channel, 
  //	       const unsigned& offset, const unsigned& count, const float* dataPtr, unsigned Averages);
    void ReadFloatTask(const char* waveName, const unsigned& slot, const unsigned& channel, 
		       const unsigned& offset, const unsigned& count, const double* dataPtr, unsigned Averages);
    void Read(const utl_IPinML& pins, FloatM2D& data);
};

void UTL_DIGNH_PR_WAVEFORM_DATA::ReadTask(const utl_IPinML& pins, FloatM2D& data)
{
  logStatus("IN: UTL_DIGNH_PR_WAVEFORM_DATA::ReadTask");
  UTL_DSP_WAVEFORM*	waveform = NULL;
  bool				isComplex = false;
  utl_IPinMLIter      iter;
  bool stopBrick1 = false;
  bool stopBrick2 = false;
  pthread_t threads[8];
  bool threadActive[8]={false, false,false, false,false, false,false, false};
  DIG_IO::ProcessWaveformParams p[8];
		
    // Insure that waveform was read and that the waveform exists in waveform manager.
    if (MostRecentWaveformReadSettings == NULL)
    {
	UTL_ReportError(UTL_ERR_INTERNAL, "UTL_DIGNH_PR_WAVEFORM_DATA::Read() was invoked without prior invokation of UTL_DIGNH_PR_WAVEFORM_READ", 
			UTL_VOID, NO_SITES, "Marker", IntS(1), __FILE__, __LINE__);
    }
    else
    {
        if (WaveformMgr->Contains(MostRecentWaveformReadSettings->Waveform))
	{
	    waveform = MostRecentWaveformReadSettings->Waveform;
	}
	else
	{
	    UTL_ReportError(UTL_ERR_INTERNAL, "Attempted to read waveform data for an undefined waveform", 
			    UTL_VOID, NO_SITES, "Waveform Name", StringS(MostRecentWaveformReadSettings->Waveform->GetName()), __FILE__, __LINE__);
	}
    }
		
    // If the waveform is arbitrary and complex, we need to accomodate twice as many samples (real and complex pairs).
    UTL_DSP_ARBITRARY_WAVEFORM*	arbitraryWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
    if (arbitraryWaveform)
    {
	isComplex = arbitraryWaveform->IsComplex();
    }
		
    // get size of buffer array
    unsigned returnValueSize = data.GetSize(1);
    
    // Either turn around simulation data when simulating a tester or read from hardware if real tester is in use.
    if (SimulatingDIGHNH())
    {
        // Walk though data checking for overrange.  If any value exceeds the current range, then set simulated overrange flag.
        for (iter = pins.Begin() ; !iter.End() ; iter++)
	{
	    int     instance = (*iter).GetInstance();
	    int     pinIndex = (*iter).GetPinIndex();
	    SITE    site = (*iter).GetSite();
	    float   range = RangeProperty->GetCache(instance);
	    unsigned int   loop     = LoopCountProperty->GetCache(instance); 
	    unsigned int   dataSize = MostRecentWaveformReadSettings->Waveform->GetPoints()[site]; 
	    //bool    isDownConversion = DownconversionStatusProperty->GetCache(instance);
	    
			// double the dataSize if complexWaveform
			if ( isComplex )
					dataSize *= 2;

	    // if looped measure, adjust dataSize accordingly
	    if ( loop )
	        dataSize = dataSize*loop;

			// assume requested size if applicable
			if (dataSize != MostRecentWaveformReadSettings->CountM1D[site][pinIndex])
				dataSize = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];

	    if ( returnValueSize >= dataSize )
	    {
	        SimulatedOverrangeFlag[site][pinIndex] = false;
                for (int i=0; i<data.GetSize(); i++)
		{
                    if (data[site][pinIndex][i] > range)
                    {
                        SimulatedOverrangeFlag[site][pinIndex] = true;
                        break;
                    }
                }
            }

	    StartedHWInfo readPin ((*iter).GetBoardSlot(), (*iter).GetBoardChannel(), (*iter).GetInstance());
	} 

	// Return the simulation data as the "read" data
	data = MostRecentWaveformReadSettings->DataM2D;
    }//if simulating
    else
    {
        // loop thru all pins to see if any is still busy
        // if so, all measure is invalid and boardInit and clockReset is initiated

        //bool digitizerBusy = false;
	//int  busyHWType, busySlot, busyPin;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
	{
	  unsigned slot = (*iter).GetBoardSlot();
	  if (DIG_IO::DigIsBusy(slot))
	    {
	      unsigned brick = SLOT_TO_BRICK(slot);
	      if(brick == 1)
		stopBrick1 = true;
	      if(brick == 2)
		stopBrick2 = true;
	      //digitizerBusy = true;
	      //busyHWType = (*iter).GetHardwareType();
	      //busySlot   = (*iter).GetBoardSlot();
	      //busyPin    = (*iter).GetBoardChannel();
	      break;
	    }
	}
	// Read the waveform data for each pin/site combination	
	for (iter = pins.Begin() ; !iter.End() ; iter++)
	{
		unsigned int            slot = (*iter).GetBoardSlot();
		unsigned int            channel = (*iter).GetBoardChannel();
		int             instance = (*iter).GetInstance();
		int             pinIndex = (*iter).GetPinIndex();
		//int     		hwType   = (*iter).GetHardwareType();
		SITE            site = (*iter).GetSite();
		unsigned int   loop     = LoopCountProperty->GetCache(instance); 
		unsigned int   dataSize = MostRecentWaveformReadSettings->Waveform->GetPoints()[site];
		//double			invalidMeasureValue = InvalidMeasureValueProperty->GetCache(instance);
		bool            isDownConversion    = DownconversionStatusProperty->GetCache(instance);
		//const char *  pinName = (*iter).GetPinName();

		// double the dataSize if complexWaveform
		if ( isComplex )
			dataSize *= 2;

		// if looped measure, adjust dataSize accordingly
		if (loop)
			dataSize = dataSize*loop;

		// assume requested size if applicable
		if (dataSize != MostRecentWaveformReadSettings->CountM1D[site][pinIndex])
			dataSize = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];
		
		if (returnValueSize >= dataSize)
		{
		//bool lowPrecisionMode = LowPrecisionModeProperty->GetCache(instance);
		// DEBUG_TRACE stuff
		if(debugLog){		
		  const char*	name = MostRecentWaveformReadSettings->Waveform->GetName();
		  printf("   PR_WAVEFORM_DATA::ReadTask Waveform name=%s\n",name);
		}
		
		// Read data using STI legacy driver class.  We need to specify any offset and count, as well as low precision mode.
		NH_IO_STATUS status= NH_STS_OK;
		bool bb = ConnectStateDUTProperty->GetCache(instance) == CONNECT_ON ? true : false;
		double GainCalFactor;
		if(bb == false)
		  GainCalFactor=1.0;
		else
		  GainCalFactor= DIG_IO::GetBBGainCalFactor(slot,channel,DUTImpedanceProperty->GetCache(instance),RangeProperty->GetCache(instance));
		
		double *data_ptr, *dummy;
		FloatS2DRef data_ref= data[site];
		data_ref.GetPointers(data_ptr, dummy);
		data_ptr += (pinIndex * dataSize);

		bool acquireFailed=false;
		
		
		status = DIG_IO::AcquireWaveform(slot, 
						 MostRecentWaveformReadSettings->OffsetM1D==UTL_VOID ? 0 : MostRecentWaveformReadSettings->OffsetM1D[site][pinIndex],
						 dataSize,channel, LowPrecisionModeProperty->GetCache(instance));
		
		if (status != NH_STS_OK)
		  acquireFailed=true;

		//Following can occur if the same DIGNH channel is used for multiple sites. In that case we must wait for first thread to finish
		//befor starting the next one
		if(threadActive[instance] == true){
		  void * sts;
		  int err=pthread_join(threads[instance], &sts);
		  if(err){
		    char buf[1000];
		    snprintf(buf,1000,"Call to pthread_join failed in dignh driver with error: %s",strerror(err));
		    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
				    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  }else if(sts){
		    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Pthread returned error status in dignh driver", 
				    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  }
		}

		p[instance].slot=slot;
		p[instance].sampleOffset=MostRecentWaveformReadSettings->OffsetM1D==UTL_VOID ? 0 : MostRecentWaveformReadSettings->OffsetM1D[site][pinIndex];
		p[instance].numPoints=dataSize;
		p[instance].chan=channel;
		p[instance].data=data_ptr;
		p[instance].Idata=NULL;
		p[instance].averages=MostRecentWaveformReadSettings->Waveform->GetUTPAverages()[site]; 
		p[instance].downConversion=isDownConversion;
		p[instance].readBB=bb;
		p[instance].gainCalfactor=GainCalFactor;
		p[instance].invalidMeasValue=InvalidMeasureValueProperty->GetCache(instance);
		p[instance].lowPrecision=LowPrecisionModeProperty->GetCache(instance);
		p[instance].raw=false;
		p[instance].instance=instance;
		p[instance].acquireFailed=acquireFailed;
		
		int err=pthread_create(&threads[instance],NULL, DIG_IO::ProcessWaveformThread,&p[instance]);
		if(err !=0){
		  char buf[1000];
		  snprintf(buf,1000,"Call to  pthread_create failed in dignh driver with error: %s",strerror(err));

		  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
				  *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  return;
		}else
		  threadActive[instance]=true;
		
#ifdef BOB
	    if (status == NH_STS_OK)
	      {
#ifdef BOB
		// Pass back captured data in the property's FloatM2D argument
		double *data_ptr, *dummy;
		FloatS2DRef data_ref= data[site];
		data_ref.GetPointers(data_ptr, dummy);
		data_ptr += (pinIndex * dataSize);
		for (unsigned int i = 0; i < dataSize; i++)
		  {
		    data_ptr[i] = capturedData[i]; 
		  }
		
		
		// Fill any extra memory in return value with the invalid measure value
		if (returnValueSize > dataSize)
		  {
		    for (unsigned int j=dataSize; j<returnValueSize; j++)
		      {
			data[site][pinIndex][j] = invalidMeasureValue;
		      }
		  }
		
		StartedHWInfo readPin(slot, channel, instance);
#endif			
	      }
	    else
	      {
		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadWaveform in legacy driver failed", 
				*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	      }
#endif
	  }//if returnValueSize
	else
	  {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Data variable not large enough to hold waveform data", 
			    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	  }
    }//For pins
    for(int i=0; i<8; i++){
      if(threadActive[i]){
	void * sts;
	int err=pthread_join(threads[i], &sts);
	if(err){
	  char buf[1000];
	  snprintf(buf,1000,"Call to pthread_join failed in dignh driver with error: %s",strerror(err));
	  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
			  *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	  return;
	}else if(sts){
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Pthread returned error status in dignh driver", 
			    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	}
      }
    }
}//else not simulating
    
    // Reset the pointer to most recent waveform read settings.
    MostRecentWaveformReadSettings = NULL;
    if(stopBrick1){
      unsigned slot = GetNHBrickSlot(1);
      if(slot != -1)
	DIG_IO::StopWaveform(slot);
    }
    if(stopBrick2){
      unsigned slot = GetNHBrickSlot(2);
      if(slot != -1)
	DIG_IO::StopWaveform(slot);
    }

  return;
}

void UTL_DIGNH_PR_WAVEFORM_DATA::Read(const utl_IPinML& pins, FloatM2D& data)
{
  logStatus("IN: UTL_DIGNH_PR_WAVEFORM_DATA::Read");
    if (MostRecentWaveformReadSettings)
    {
        switch (MostRecentWaveformReadSettings->Task)
	{
	    case UTL_DSP_WAVEFORM_READ_TASK:
	    {
	    if(WaveformReadInteger == false)
	        ReadTask(pins, data);
	    }
	    break;
	    default:
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the UTL_DIGNH_PR_WAVEFORM_DATA", 
				NO_SITES, IntS((int)MostRecentWaveformReadSettings->Task), __FILE__, __LINE__);
	    }
	  break;
	}

      // Reset the pointer to the most recent waveform read setting
      MostRecentWaveformReadSettings = NULL;
    }
    
}

static UTL_DIGNH_PR_WAVEFORM_DATA* WaveformDataProperty = NULL;


/**************************************************************
 * UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA
 *
 * UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
 *
 * Reads existing data that was previously captured and currently resides in digitizer buffers. This property should be used
 * only after the UTL_DIGNH_PR_WAVEFORM_READ property's Write method was invoked.  That method saves off a pointer to the
 * UTL_DSP_WAVEFORM_READ_STRUCT sent by the generic DSP driver and is used here in the UTL_DIGNH_PR_WAVEFORM_DATA::Read()
 * method to control how data is read.
 *****************************************************************/
class UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA : public UTL_PROPERTY_INT_PM2D
{
public:
    // Constructor
    UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_INT_PM2D (id, description) 
    {
    }

    void ReadTask(const utl_IPinML& pins, IntM2D& data);
  //    void ReadFloatTask(const char* waveName, const unsigned& slot, const unsigned& channel, 
  //	       const unsigned& offset, const unsigned& count, const float* dataPtr, unsigned Averages);
    void ReadFloatTask(const char* waveName, const unsigned& slot, const unsigned& channel, 
		       const unsigned& offset, const unsigned& count, const int* dataPtr, unsigned Averages);
    void Read(const utl_IPinML& pins, IntM2D& data);
};

void UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA::ReadTask(const utl_IPinML& pins, IntM2D& data)
{
  logStatus("IN: UTL_DIGNH_PR_WAVEFORM_DATA::ReadTask");
  UTL_DSP_WAVEFORM*	waveform = NULL;
  bool				isComplex = false;
  utl_IPinMLIter      iter;
  bool stopBrick1 = false;
  bool stopBrick2 = false;
  pthread_t threads[8];
  bool threadActive[8]={false, false,false, false,false, false,false, false};
  DIG_IO::ProcessWaveformParams p[8];
		
    // Insure that waveform was read and that the waveform exists in waveform manager.
    if (MostRecentWaveformReadSettings == NULL)
    {
	UTL_ReportError(UTL_ERR_INTERNAL, "UTL_DIGNH_PR_WAVEFORM_DATA::Read() was invoked without prior invokation of UTL_DIGNH_PR_WAVEFORM_READ", 
			UTL_VOID, NO_SITES, "Marker", IntS(1), __FILE__, __LINE__);
    }
    else
    {
        if (WaveformMgr->Contains(MostRecentWaveformReadSettings->Waveform))
	{
	    waveform = MostRecentWaveformReadSettings->Waveform;
	}
	else
	{
	    UTL_ReportError(UTL_ERR_INTERNAL, "Attempted to read waveform data for an undefined waveform", 
			    UTL_VOID, NO_SITES, "Waveform Name", StringS(MostRecentWaveformReadSettings->Waveform->GetName()), __FILE__, __LINE__);
	}
    }
		
    // If the waveform is arbitrary and complex, we need to accomodate twice as many samples (real and complex pairs).
    UTL_DSP_ARBITRARY_WAVEFORM*	arbitraryWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
    if (arbitraryWaveform)
    {
	isComplex = arbitraryWaveform->IsComplex();
    }
		
    // get size of buffer array
    unsigned returnValueSize = data.GetSize(1);
    
    // Either turn around simulation data when simulating a tester or read from hardware if real tester is in use.
    if (SimulatingDIGHNH())
    {
        // Walk though data checking for overrange.  If any value exceeds the current range, then set simulated overrange flag.
        for (iter = pins.Begin() ; !iter.End() ; iter++)
	{
	    int     instance = (*iter).GetInstance();
	    int     pinIndex = (*iter).GetPinIndex();
	    SITE    site = (*iter).GetSite();
	    float   range = RangeProperty->GetCache(instance);
	    unsigned int   loop     = LoopCountProperty->GetCache(instance); 
	    unsigned int   dataSize = MostRecentWaveformReadSettings->Waveform->GetPoints()[site]; 
	    //bool    isDownConversion = DownconversionStatusProperty->GetCache(instance);
	    
			// double the dataSize if complexWaveform
			if ( isComplex )
					dataSize *= 2;

	    // if looped measure, adjust dataSize accordingly
	    if ( loop )
	        dataSize = dataSize*loop;

			// assume requested size if applicable
			if (dataSize != MostRecentWaveformReadSettings->CountM1D[site][pinIndex])
				dataSize = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];

	    if ( returnValueSize >= dataSize )
	    {
	        SimulatedOverrangeFlag[site][pinIndex] = false;
                for (int i=0; i<data.GetSize(); i++)
		{
                    if (data[site][pinIndex][i] > range)
                    {
                        SimulatedOverrangeFlag[site][pinIndex] = true;
                        break;
                    }
                }
            }

	    StartedHWInfo readPin ((*iter).GetBoardSlot(), (*iter).GetBoardChannel(), (*iter).GetInstance());
	} 

	// Return the simulation data as the "read" data
	data = MostRecentWaveformReadSettings->IDataM2D;
    }//if simulating
    else
    {
        // loop thru all pins to see if any is still busy
        // if so, all measure is invalid and boardInit and clockReset is initiated

        //bool digitizerBusy = false;
	//int  busyHWType, busySlot, busyPin;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
	{
	  unsigned slot = (*iter).GetBoardSlot();
	  if (DIG_IO::DigIsBusy(slot))
	    {
	      unsigned brick = SLOT_TO_BRICK(slot);
	      if(brick == 1)
		stopBrick1 = true;
	      if(brick == 2)
		stopBrick2 = true;
	      //digitizerBusy = true;
	      //busyHWType = (*iter).GetHardwareType();
	      //busySlot   = (*iter).GetBoardSlot();
	      //busyPin    = (*iter).GetBoardChannel();
	      break;
	    }
	} 
	// Read the waveform data for each pin/site combination	
	for (iter = pins.Begin() ; !iter.End() ; iter++)
	  {
	    unsigned int            slot = (*iter).GetBoardSlot();
	    unsigned int            channel = (*iter).GetBoardChannel();
	    int             instance = (*iter).GetInstance();
	    int             pinIndex = (*iter).GetPinIndex();
	    //int     		hwType   = (*iter).GetHardwareType();
	    SITE            site = (*iter).GetSite();
	    unsigned int   loop     = LoopCountProperty->GetCache(instance); 
	    unsigned int   dataSize = MostRecentWaveformReadSettings->Waveform->GetPoints()[site];
	    //double			invalidMeasureValue = InvalidMeasureValueProperty->GetCache(instance);
	    bool            isDownConversion    = DownconversionStatusProperty->GetCache(instance);
	    //const char *  pinName = (*iter).GetPinName();
	    
	    // double the dataSize if complexWaveform
	    if ( isComplex )
	      dataSize *= 2;
	    
	    // if looped measure, adjust dataSize accordingly
	    if (loop)
	      dataSize = dataSize*loop;
	    
	    // assume requested size if applicable
	    if (dataSize != MostRecentWaveformReadSettings->CountM1D[site][pinIndex])
	      dataSize = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];
	    
	    if (returnValueSize >= dataSize) 
	      { 
		//bool lowPrecisionMode = LowPrecisionModeProperty->GetCache(instance);
		
		// DEBUG_TRACE stuff
		if(debugLog){		
		  const char*	name = MostRecentWaveformReadSettings->Waveform->GetName();
		  printf("   PR_WAVEFORM_DATA::ReadTask Waveform name=%s\n",name);
		}
		
		// Read data using STI legacy driver class.  We need to specify any offset and count, as well as low precision mode.
		NH_IO_STATUS status= NH_STS_OK;
		bool bb = ConnectStateDUTProperty->GetCache(instance) == CONNECT_ON ? true : false;
		double GainCalFactor;
		if(bb == false)
		  GainCalFactor=1.0;
		else
		  GainCalFactor= DIG_IO::GetBBGainCalFactor(slot,channel,DUTImpedanceProperty->GetCache(instance),RangeProperty->GetCache(instance));
		
		int *data_ptr, *dummy;
		IntS2DRef data_ref= data[site];
		data_ref.GetPointers(data_ptr, dummy);
		data_ptr += (pinIndex * dataSize);

		bool acquireFailed=false;
		
		
		status = DIG_IO::AcquireWaveform(slot, 
						 MostRecentWaveformReadSettings->OffsetM1D==UTL_VOID ? 0 : MostRecentWaveformReadSettings->OffsetM1D[site][pinIndex],
						 dataSize,channel, LowPrecisionModeProperty->GetCache(instance));
		
		if (status != NH_STS_OK)
		  acquireFailed=true;

		//Following can occur if the same DIGNH channel is used for multiple sites. In that case we must wait for first thread to finish
		//befor starting the next one
		if(threadActive[instance] == true){
		  void * sts;
		  int err=pthread_join(threads[instance], &sts);
		  if(err){
		    char buf[1000];
		    snprintf(buf,1000,"Call to pthread_join failed in dignh driver with error: %s",strerror(err));
		    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
				    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  }else if(sts){
		    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Pthread returned error status in dignh driver", 
				    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  }
		}

		p[instance].slot=slot;
		p[instance].sampleOffset=MostRecentWaveformReadSettings->OffsetM1D==UTL_VOID ? 0 : MostRecentWaveformReadSettings->OffsetM1D[site][pinIndex];
		p[instance].numPoints=dataSize;
		p[instance].chan=channel;
		p[instance].data=NULL;
		p[instance].Idata=data_ptr;
		p[instance].averages=MostRecentWaveformReadSettings->Waveform->GetUTPAverages()[site]; 
		p[instance].downConversion=isDownConversion;
		p[instance].readBB=bb;
		p[instance].gainCalfactor=GainCalFactor;
		p[instance].invalidMeasValue=InvalidMeasureValueProperty->GetCache(instance);
		p[instance].lowPrecision=LowPrecisionModeProperty->GetCache(instance);
		p[instance].raw=false;
		p[instance].instance=instance;
		p[instance].acquireFailed=acquireFailed;
		p[instance].scaleFactor = WaveformScaleFactor;
		
		int err=pthread_create(&threads[instance],NULL, DIG_IO::ProcessWaveformThread,&p[instance]);
		if(err !=0){
		  char buf[1000];
		  snprintf(buf,1000,"Call to  pthread_create failed in dignh driver with error: %s",strerror(err));

		  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
				  *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		  return;
		}else
		  threadActive[instance]=true;
		
#ifdef BOB
	    if (status == NH_STS_OK)
	      {
#ifdef BOB
		// Pass back captured data in the property's FloatM2D argument
		double *data_ptr, *dummy;
		FloatS2DRef data_ref= data[site];
		data_ref.GetPointers(data_ptr, dummy);
		data_ptr += (pinIndex * dataSize);
		for (unsigned int i = 0; i < dataSize; i++)
		  {
		    data_ptr[i] = capturedData[i]; 
		  }
		
		
		// Fill any extra memory in return value with the invalid measure value
		if (returnValueSize > dataSize)
		  {
		    for (unsigned int j=dataSize; j<returnValueSize; j++)
		      {
			data[site][pinIndex][j] = invalidMeasureValue;
		      }
		  }
		
		StartedHWInfo readPin(slot, channel, instance);
#endif			
	      }
	    else
	      {
		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadWaveform in legacy driver failed", 
				*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	      }
#endif
	  }//if returnValueSize
	else
	  {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Data variable not large enough to hold waveform data", 
			    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	  }
    }//For pins
    for(int i=0; i<8; i++){
      if(threadActive[i]){
	void * sts;
	int err=pthread_join(threads[i], &sts);
	if(err){
	  char buf[1000];
	  snprintf(buf,1000,"Call to pthread_join failed in dignh driver with error: %s",strerror(err));
	  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,buf, 
			  *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	  return;
	}else if(sts){
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Pthread returned error status in dignh driver", 
			    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
	}
      }
    }
}//else not simulating
    
    
    // Reset the pointer to most recent waveform read settings.
    MostRecentWaveformReadSettings = NULL;
    if(stopBrick1){
      unsigned slot = GetNHBrickSlot(1);
      if(slot != -1)
	DIG_IO::StopWaveform(slot);
    }
    if(stopBrick2){
      unsigned slot = GetNHBrickSlot(2);
      if(slot != -1)
	DIG_IO::StopWaveform(slot);
    }
        
    return;
}

void UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA::Read(const utl_IPinML& pins, IntM2D& data)
{
  logStatus("IN: UTL_DIGNH_PR_WAVEFORM_DATA::Read");
    if (MostRecentWaveformReadSettings)
    {
        switch (MostRecentWaveformReadSettings->Task)
	{
	case UTL_DSP_WAVEFORM_READ_INTEGER_TASK:
	  {
	    if(WaveformReadInteger == true)
	      ReadTask(pins, data);
	  }
	  break;
	default:
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA", 
			    NO_SITES, IntS((int)MostRecentWaveformReadSettings->Task), __FILE__, __LINE__);
	  }
	  break;
	}
	
      // Reset the pointer to the most recent waveform read setting
      MostRecentWaveformReadSettings = NULL;
    }
    
}

static UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA* WaveformIntegerDataProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_CONNECT 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Writes connection settings to hardware. The allowed combinations of path and mode are designed to allow the very same
// combinations that the Cadence language deemed acceptable, NOT what the instrument is capable of.  The DIGNH instrument 
// can do more, but we are only supporting the Cadence combinations.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGNH_PR_CONNECT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Override of UTL_PROPERTY::Validate
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_CONNECT::Validate ");
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        // Only validate if structure represents a connect attempt
        if (connectStruct.Task == UTL_DSP_CONNECT_TASK)
        {
	    for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++)
	    {
 	        SITE  site   = (*iter).GetSite();
		unsigned int  pinIdx = (*iter).GetPinIndex();

		DSPConnectPathS   path = connectStruct.Path[site][pinIdx];

		DSPConnectModeM1D mode (pins.GetNumPins(), DSPConnectModeM(connectStruct.Mode));
		
		  logStatus("    path=%d",path.GetScalarValue());
	        // Validate mode based upon path requested
	        switch (path)
		{
		    case DSP_TO_DUT:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, mode)) return false;
			break;
		    case DSP_TO_IF:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_IF, pins, mode)) return false;
			break;
		    default:
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGNH", 
					NO_SITES, IntS((int)path), __FILE__, __LINE__);
			return false;
		}
	    }
        }

        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_CONNECT::Validate2");
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        // Only validate if structure represents a connect attempt
        if (connectStruct.Task == UTL_DSP_CONNECT_TASK)
        { 
	    SiteIter siter = ActiveSites.Begin();

	      DSPConnectPathS   path = connectStruct.Path[(*siter)][pin_index];
	      logStatus("    path=%d",path.GetScalarValue());
            // Validate mode based upon path requested
            switch (connectStruct.Path[(*siter)][pin_index])
            {
            case DSP_TO_DUT:
                if (!ConnectModeDUTProperty->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            case DSP_TO_IF:
                if (!ConnectModeIFProperty->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGNH", 
                    hw_type, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
        }
        return true;
    }

    // Handler for UTL_DSP_CONNECT_TASK
    void ConnectTask(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& connectStruct)
    {
      logStatus("IN: UTL_DIGNH_PR_CONNECT::ConnectTask");

		//bool redundant = true;
        
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            unsigned int            slot    = (*iter).GetBoardSlot();
            unsigned int            channel = (*iter).GetBoardChannel();
            unsigned int            pinIdx   = (*iter).GetPinIndex();
            SITE            site     = (*iter).GetSite();
            int             instance = (*iter).GetInstance();
            //char            terminal = ConvertInstanceToTerminal(instance);
            //char            input = ConvertInstanceToInput(instance);
            DSPConnectPathS path     = connectStruct.Path[site][pinIdx];
            DSPConnectModeS mode = connectStruct.Mode;

            // Check for redundancy.  If path state and mode are redundant, then don't call out to legacy driver.
            switch (path)
            {
            case DSP_TO_DUT:
	      {
		DSP_OFFSET_MODE mode = OffsetModeProperty->GetCache(instance);
		DIG_CONNECT::BB_DC_OFFSET digMode;
		switch(mode)
		  {
		  case DSP_OFFSET_GROUND:
		    digMode=DIG_CONNECT::BB_GND;
		    break;
		  case DSP_OFFSET_DUT:
		    digMode=DIG_CONNECT::BB_USER_DC;
		    break;
		  case DSP_OFFSET_INTERNAL:
		    digMode=DIG_CONNECT::BB_INTERNAL;
		    break;
		  default:
		    //Cant get here because constraints would fail
		    break;
		  };
		
		NH_IO_STATUS sts=DIG_CONNECT::ConnectBB(slot,channel, RangeProperty->GetCache(instance),DUTImpedanceProperty->GetCache(instance),digMode);
		if(sts == NH_STS_OK){
		  ConnectStateDUTProperty->SetCache(instance, CONNECT_ON);
		  ConnectModeDUTProperty->SetCache(instance, mode);
		  ConnectStateIFProperty->SetCache(instance, CONNECT_OFF);
		}else{
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error connecting DIGNH BB Path", 
				  *((const utl_PinSRec*)iter), IntS((int)path), __FILE__, __LINE__);
		}
	      }
	      break;
	      
            case DSP_TO_IF:
	      if (ConnectStateIFProperty->IsRedundant(instance, CONNECT_ON))
		continue;
	      DIG_CONNECT::ConnectIF(slot,channel);
	      ConnectStateIFProperty->SetCache(instance, CONNECT_ON);
	      ConnectModeIFProperty->SetCache(instance,mode);
	      ConnectStateDUTProperty->SetCache(instance, CONNECT_OFF);
	      break;
				
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGNH", 
                    *((const utl_PinSRec*)iter), IntS((int)path), __FILE__, __LINE__);
                break;
            }

	}
	DelayManager->QueueSystemDelay (1e-3);
    }

    // Handler for UTL_DSP_DISCONNECT_TASK
    void DisconnectTask(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& connectStruct)
    {
      logStatus("IN: UTL_DIGNH_PR_CONNECT::DisconnectTask");
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            unsigned int 	channel = (*iter).GetBoardChannel();
            unsigned int 	slot    = (*iter).GetBoardSlot();
            unsigned int        pinIdx   = (*iter).GetPinIndex();
            SITE 	site     = (*iter).GetSite();
            int 	instance = (*iter).GetInstance();
	    
	    DSPConnectPathS path = connectStruct.Path[site][pinIdx];

            // If not redundant, then write to hardware and cache
            switch (path)
            {
            case DSP_TO_DUT:
                if (ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF)) 
		  continue;
		DIG_CONNECT::Disconnect(slot, channel);
                break;
            case DSP_TO_IF:
                if (ConnectStateIFProperty->IsRedundant(instance, CONNECT_OFF)) 
		  continue;
		DIG_CONNECT::Disconnect(slot, channel);
                break;
            }

	    ConnectStateDUTProperty->SetCache(instance, CONNECT_OFF);
	    ConnectModeDUTProperty->SetCache(instance, DSP_MODE_SE);
	    
	    ConnectStateIFProperty->SetCache(instance, CONNECT_OFF);
	    ConnectModeIFProperty->SetCache(instance, DSP_MODE_SE);

        }
	
	DelayManager->QueueSystemDelay (1e-3);
    }

    // Write settings to hardware based upon task
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      logStatus("IN: UTL_DIGNH_PR_CONNECT::Write");
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        switch (connectStruct.Task)
        {
        case UTL_DSP_CONNECT_TASK : 
	    if ( CONNECT_REPLACE == connectStruct.Method )
	    {
	      DisconnectTask(pins, connectStruct);
	    }
            ConnectTask(pins, connectStruct);    
            break;
        case UTL_DSP_DISCONNECT_TASK : 
            DisconnectTask(pins, connectStruct); 
            break;
	    default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }

    }
};

static UTL_DIGNH_PR_CONNECT* ConnectProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_DOWNCONVERSION
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Sets up downconversion by allowing specification of the carrier and intermediate frequency.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_DOWNCONVERSION : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGNH_PR_DOWNCONVERSION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validates settings (carrier and IF)
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_DOWNCONVERSION::Validate#1");
        const UTL_DSP_DOWNCONVERSION_STRUCT& downconvertStruct = (const UTL_DSP_DOWNCONVERSION_STRUCT&)value;

        // Validation only when enabling of downconversion.  According to Jim Kondel, the only constraint is that the IF
        // can't be greater than the carrier frequency, otherwise there are no individual restrictions on IF, LO or carrier.
        if (downconvertStruct.Task == UTL_DSP_DOWNCONVERSION_ENABLE_TASK)
        {
            utl_IPinMLIter      iter;
            utl_IRFloatM1DIter  carrierFreqIter(downconvertStruct.Carrier, iter);
            utl_IRFloatM1DIter  intermediateFreqIter(downconvertStruct.IF, iter);

            for (iter = pins.Begin() ; !iter.End() ; iter++)
            {
                //unsigned int    pinIndex = (*iter).GetPinIndex(); 
                //SITE    site     = (*iter).GetSite(); 
		unsigned int    instance = (*iter).GetInstance();

				float	intermediate = *intermediateFreqIter;
				float	carrier = *carrierFreqIter;

                if (intermediate > carrier)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The IF cannot be greater than the carrier frequency", 
				    *(const utl_PinSRec*)iter, "IF", FloatS(intermediate), 
				    "Carrier", FloatS(carrier), 
				    __FILE__, __LINE__); 
                    return false; 
                } 

		//BOB Don't think we support low sampling mode. Check with Xiaojun/James
		if ( LowSamplingModeProperty->GetCache(instance) )
		{
		    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "LowSamplingClock cannot be enabled during Downconversion",  
				    UTL_VOID, NO_SITES, 
				    "property", this->GetName(),
				    __FILE__, __LINE__); 
                    return false;
                }
            }
        }
        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
       logStatus("IN: UTL_DIGNH_PR_DOWNCONVERSION::Validate#2");
            const UTL_DSP_DOWNCONVERSION_STRUCT& downconvertStruct = (const UTL_DSP_DOWNCONVERSION_STRUCT&) value;

            // Validation only when enabling of downconversion.  According to Jim Kondel, the only constraint is that the IF
            // can't be greater than the carrier frequency, otherwise there are no individual restrictions on IF, LO or carrier.
            if (downconvertStruct.Task == UTL_DSP_DOWNCONVERSION_ENABLE_TASK)
            { 
                if (downconvertStruct.IF[pin_index] > downconvertStruct.Carrier[pin_index])
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The IF cannot be greater than the carrier frequency", 
                        hw_type, "IF", downconvertStruct.IF, "Carrier", downconvertStruct.Carrier,
                        __FILE__, __LINE__);
                    return false;
                }
            }

        return true;
    }

    // Handler for UTL_DSP_DOWNCONVERSION_ENABLE_TASK
    void EnableTask(const utl_IPinML& pins, const UTL_DSP_DOWNCONVERSION_STRUCT& downconvertStruct)
    {
      logStatus("IN: UTL_DIGNH_PR_DOWNCONVERSION::EnableTask");
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            //unsigned int                slot    = (*iter).GetBoardSlot();
            //unsigned int                channel = (*iter).GetBoardChannel();
            int                 pinIndex = (*iter).GetPinIndex();
            SITE                site = (*iter).GetSite();
            int                 instance = (*iter).GetInstance();

            // Get the specific values for carrier and IF for this pin/site combination
            float carrier = downconvertStruct.Carrier[site][pinIndex];
            float IF = downconvertStruct.IF[site][pinIndex];

            // Calculate the LO from carrier and IF
            //float LO = carrier - IF;

            // If not redundant, then write to legacy driver and save to cache
            if (!CarrierProperty->IsRedundant(instance, carrier) || !IFProperty->IsRedundant(instance, IF))
            {
	      //BOB don't think we need to do this ->DIGNHHardware->EnableDDC(slot, channel);
	      SET_CACHE_4(CarrierProperty             , instance, carrier);
	      SET_CACHE_4(IFProperty                  , instance, IF);
	      SET_CACHE_4(DownconversionStatusProperty, instance, true);
	    }
        }
    }

    // Handler for UTL_DSP_DOWNCONVERSION_DISABLE_TASK
    void DisableTask(const utl_IPinML& pins)
    {
      logStatus("IN: UTL_DIGNH_PR_DOWNCONVERSION::DisableTask");
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            //unsigned int    slot    = (*iter).GetBoardSlot();
            //unsigned int    channel = (*iter).GetBoardChannel();
            int     instance = (*iter).GetInstance();
            
	    SET_CACHE_4(CarrierProperty             , instance, 0.0);
	    SET_CACHE_4(IFProperty                  , instance, 0.0);
	    SET_CACHE_4(DownconversionStatusProperty, instance, false);
	}
    }

    // Writes settings to hardware (carrier and IF)
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      logStatus("IN: UTL_DIGNH_PR_DOWNCONVERSION::Write");
        const UTL_DSP_DOWNCONVERSION_STRUCT& downconvertStruct = (const UTL_DSP_DOWNCONVERSION_STRUCT&) value;

        switch (downconvertStruct.Task)
        {
        case UTL_DSP_DOWNCONVERSION_ENABLE_TASK : 
            EnableTask(pins, downconvertStruct);    
            break;
        case UTL_DSP_DOWNCONVERSION_DISABLE_TASK : 
            DisableTask(pins); 
            break;
	    default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }
    }
};

static UTL_DIGNH_PR_DOWNCONVERSION* DownconversionProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_TRIGGER_CONNECT 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Makes or breaks trigger connections. The DIGNH does not support SyncBus based triggering.
// The generic DSP supports the ConnectTrigger, ConnectDUTTrigger and ConnectInternalTrigger APIs, but only the
// ConnectTrigger API, which supports triggering via the SyncBus, is supported by the DIGHSB.  In addition, only two types
// of triggers are supported by the DIGHSB: start and step triggers.  Any other trigger type will produce a fault.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{

private:
  


public:

    // Constructor
    UTL_DIGNH_PR_TRIGGER_CONNECT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::Validate #1");
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
      
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The DIGNH does not support Sync Bus triggers", 
			  UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	    return false;
	  }
      // Validate connect task. 
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
      {
	    if(st.Type == DSP_TRIGGER_ENVELOPE_DETECTOR)
        {
	        return true;
 	    }else if(st.Type == DSP_TRIGGER_START)
	      return true;
	      else if(st.Type == DSP_TRIGGER_AWG_START)
	        return true;
	       else
	         return false;
	  }

      //Validate connect DUT task
      if(st.Task ==UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
	  {
	    if(st.Type == DSP_TRIGGER_START || st.Type == DSP_TRIGGER_START_TOGETHER )
	    {
	      if((st.Event != DSP_TRIGGER_RISING) && (st.Event != DSP_TRIGGER_FALLING))
		{
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "If DUT Trigger, Event must be DSP_TRIGGER_RISING or DSP_TRIGGER_FALLING", 
				  UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		  return false;
		}else
		  return true;
	    }else
	      return false;
	  }
      
      //Validate set envelope threshold task
      if(st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK){
	    utl_IPinMLIter      i_pin;
	    utl_IRFloatMIter i_threshold(st.Threshold, i_pin);
	    utl_IRFloatMIter i_filterParam(st.FilterParam, i_pin);
        
	    if((st.Event != DSP_TRIGGER_RISING) && (st.Event != DSP_TRIGGER_FALLING))
		{
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "If Envelope Trigger, Event must be DSP_TRIGGER_RISING or DSP_TRIGGER_FALLING", 
				  UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		  return false;
		}
        
	    for (i_pin = pins.Begin() ; !i_pin.End(); i_pin++){
	
      #if 0   //not sure yet what the valid ranges for threshold are
	      if((*i_threshold) <0 || (*i_threshold) >1)
          {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Threshold must be >=0 and <=1.0", 
			    UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	        return false;
          }

	      if((*i_filterParam) <0 || (*i_filterParam) >1)
          {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Filter parameter must be >=0 and <=1.0", 
			    UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	        return false;
          }
    #endif
	    } //end for
        return true;
      }

      //
      if( (st.Type != DSP_TRIGGER_START ) &&
	  (st.Type != DSP_TRIGGER_ENVELOPE_DETECTOR ) &&
	  (st.Type != DSP_TRIGGER_START_TOGETHER ) &&
	  (st.Type != DSP_TRIGGER_AWG_START) ){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Trigger Type for Nighthawk Disconnect", 
			UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	    return false;
      }
      
      return true;
    }
  
    // Hardware type validation
  bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
  {
    logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::Validate #2");
#ifdef BOB
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    
    if (st.Task == UTL_DSP_NH_TRIGGER_CONNECT_TASK) 
    {
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The DIGNH does not support Sync Bus triggers", 
			UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	  return false;
    }
    // Validate connect task. 
    if (st.Task == UTL_DSP_NH_TRIGGER_CONNECT_TASK)
    {
      if(st.Type == DSP_TRIGGER_ENVELOPE_DETECTOR)
        return true;
	  if(st.Type == DSP_TRIGGER_CPU)
	    return true;
	  //Must be DUT trigger
	  if((st.Event != DSP_TRIGGER_RISING) && (st.Event != DSP_TRIGGER_FALLING)){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "If DUT Trigger, Event must be DSP_TRIGGER_RISING or DSP_TRIGGER_FALLING", 
			  UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
	    return false;
	  }else
	    return true;
    }else //Must be disconnect task
	  return true;
#endif
    return true;
  }
  
  

  // UTL_DSP_TRIGGER_DISCONNECT_TASK
  void DisconnectTask (const utl_IPinML& pins, const DSPTriggerTypeS& type)
  {
    logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::DisconnectTask");
    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	//unsigned                channel = (*iter).GetBoardChannel();
	unsigned                slot    = (*iter).GetBoardSlot();
	int                 instance = (*iter).GetInstance();
	
	DIG_IO::SetTriggerConnection(slot,  DIG_IO::NH_TRIGGER_DISCONNECT);
	
      }
  }
  
  
  
  void Initialize (const utl_IPinML& pins)
  {
    
    logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::Initialize");
#ifdef BOB //Need to figuire out what if anything we do here
    utl_IPinMLIter iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	unsigned int        channel = (*iter).GetBoardChannel();
	unsigned int        slot    = (*iter).GetBoardSlot();
	int         instance = (*iter).GetInstance();
	NH_IO_STATUS   status;
	
	// Call legacy driver to disconnect the start trigger.
	status = DIGNHHardware->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_START);
	if (status == NH_STS_OK)
	  {
	    SET_CACHE_4(TriggerStatusStartProperty , instance, CONNECT_OFF);
	    SET_CACHE_4(TriggerSyncrefStartProperty, instance, ""); 
	    SET_CACHE_4(TriggerSourceStartProperty , instance, DSP_TRIGGER_SYNCBUS);
	    SET_CACHE_4(TriggerEventStartProperty  , instance, DSP_TRIGGER_RISING);
	  }
	else
	  {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
			    *((const utl_PinSRec*)iter), "Source", StringS("SyncBus"), "Type", StringS("Start"), __FILE__, __LINE__);
	  }
	
	// Call legacy driver to disconnect the step trigger.
	status = DIGNHHardware->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_SINGLESTEP);
	if (status == NH_STS_OK)
	  {
	    SET_CACHE_4(TriggerStatusStepProperty , instance, CONNECT_OFF);
	    //BOBSET_CACHE_4(TriggerSourceStepProperty , instance, DSP_TRIGGER_SYNCBUS);
	    SET_CACHE_4(TriggerEventStepProperty  , instance, DSP_TRIGGER_RISING);
	    SET_CACHE_4(TriggerSyncrefStepProperty, instance, "");
	  }
	else
	  {
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
			    *((const utl_PinSRec*)iter), "Source", StringS("SyncBus"), "Type", StringS("Step"), __FILE__, __LINE__);
	  }
	
	// disconnect from internal trigger; no need to check status - always returns NH_STS_OK
	DIGNHHardware->DisconnectInternalTrigger(slot, channel);
      }
#endif
    } 
  /****************************************************
*******************************************************/
  void ConnectInternalTriggerTask (const utl_IPinML& pins, const DSPTriggerTypeS&  type, const DSPTriggerEventS& event)
  {
    logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::ConnectInternatTriggerTask");
    DIG_IO::NH_DIG_TRIGGER_POLARITY polarity=DIG_IO::NH_TRIGGER_RISING;
    
    if(event == DSP_TRIGGER_FALLING)
      polarity=DIG_IO::NH_TRIGGER_FALLING;
    
    utl_IPinMLIter      iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	//unsigned  channel = (*iter).GetBoardChannel();
	unsigned  slot    = (*iter).GetBoardSlot();
	//int       instance = (*iter).GetInstance();
	
	
	if (type ==DSP_TRIGGER_START) {
	  DIG_IO::SetTriggerConnection(slot,  DIG_IO::NH_TRIGGER_CPU);
	}else if(type == DSP_TRIGGER_ENVELOPE_DETECTOR){
	  DIG_IO::SetTriggerConnection(slot, DIG_IO::NH_TRIGGER_ENVELOP_DET, polarity);
	}else if(type == DSP_TRIGGER_AWG_START){
	  DIG_IO::SetTriggerConnection(slot, DIG_IO::NH_TRIGGER_AWG_START);
	}
      }
  }
  void ConnectDutTriggerTask (const utl_IPinML& pins, const DSPTriggerTypeS&  type, const DSPTriggerEventS& event){

    logStatus("IN: UTL_DIGNH_PR_TRIGGER_CONNECT::ConnectDutTriggerTask");
    DIG_IO::NH_DIG_TRIGGER_POLARITY polarity=DIG_IO::NH_TRIGGER_RISING;
    
    if(event == DSP_TRIGGER_FALLING)
      polarity=DIG_IO::NH_TRIGGER_FALLING;
    
    utl_IPinMLIter      iter;
    for (iter = pins.Begin(); !iter.End(); iter++)
      {
	//unsigned  channel = (*iter).GetBoardChannel();
	unsigned  slot    = (*iter).GetBoardSlot();
	//int       instance = (*iter).GetInstance();
	
	if(type == DSP_TRIGGER_START){
	  DIG_IO::SetTriggerConnection(slot,  DIG_IO::NH_TRIGGER_DUT , polarity);
	}else if(type ==DSP_TRIGGER_START_TOGETHER ){
	  DIG_IO::SetTriggerConnection(slot,  DIG_IO::NH_TRIGGER_ALL_DUT_SIGNAL , polarity);
	}
      }
  }
  //BOB Need to figure out if it is necessary to cache this and if so, how
 
  void SetEnvelopeThreshold(const utl_IPinML& pins, const DSPTriggerEventS& event, const FloatM& threshold_in, const FloatM& filterParam, const FloatM& rfCalFactor, 
                             const BoolS& filterType, bool rf){


    utl_IPinMLIter      i_pin;
    utl_IRFloatMIter    i_threshold(threshold_in, i_pin);
    utl_IRFloatMIter    i_filterParam(filterParam, i_pin);
    utl_IRFloatMIter    i_rfCalFactor(rfCalFactor, i_pin);
    
     for (i_pin = pins.Begin() ; !i_pin.End(); i_pin++)
     {
        unsigned  channel = (*i_pin).GetBoardChannel();
        unsigned  slot    = (*i_pin).GetBoardSlot();
        int       instance = (*i_pin).GetInstance();
        bool      complex = true;
        bool      edgeRising = true;
        double   threshold1, threshold2;
        unsigned filterWidth1, filterWidth2, filterMax;
        unsigned uThresh1, uThresh2;
        double   sampleRate = SampleRateProperty->GetCache(instance);
        
        
        if(rf)
        {
          //Threshold is specified in dbm when coming from RF API so we need to convert to volts
          threshold1 = CONV.dBmToVolts(FloatS(*i_threshold-*i_rfCalFactor), 50.0) * MATH.Sqrt(2.0); //calf is the receiver calfactor. This is the RxCalfactor+IfCalfactor from the caltable.
        }          
        else
          //Threshold is specified in volts when coming from the DSP API
          threshold1 = (*i_threshold) * MATH.Sqrt(2.0);
                
        complex = DownconversionStatusProperty->GetCache(instance);
        if(complex)
          threshold1 /= 2.0;
        threshold1 *= threshold1;   //fpga is working based on power not magnitude
        threshold2 = threshold1;

        if(filterType)
        {   // Filter Parameter is specified as bandwidth.
            // filter bandwitdh is first null in sinc function = 1/filterPeriod.
            filterWidth1 = (unsigned)MATH.Round((1/(*i_filterParam))*sampleRate);
        }
        else
        {   //Filter Parameter is specified as width in seconds
        
            filterWidth1 = (unsigned)MATH.Round((*i_filterParam)*sampleRate);
        }
        
        filterWidth2 = filterWidth1;
        filterMax = (unsigned)pow(2,21);
        
        uThresh1 = (unsigned)((double)filterMax*threshold1)*filterWidth1;   //Envelope filter is really a moving integrator so we scale our threshold by the filter width
        uThresh2 = (unsigned)((double)filterMax*threshold2)*filterWidth2;   
        
        if(DSP_TRIGGER_FALLING == event)
            edgeRising = 0;
        
        DIG_IO::SetEnvelopeThreshold(slot, channel, edgeRising, uThresh1, uThresh2, 
                                   filterWidth1, filterWidth2);
     } //end pin iter
  }
  /******************************************************8
  *******************************************************/
  // Write settings to hardware based on task
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
  {
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    
    // Process the task in structure
    switch (st.Task)
    {
      case UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK:
	    ConnectInternalTriggerTask(pins, st.Type, st.Event);
	    break;
      case UTL_DSP_TRIGGER_CONNECT_DUT_TASK:
	    ConnectDutTriggerTask(pins, st.Type, st.Event);
	    break;
      case UTL_DSP_TRIGGER_DISCONNECT_TASK : 
	    DisconnectTask(pins, st.Type);      
	    break;
      case UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK:
	    SetEnvelopeThreshold(pins, st.Event, st.Threshold, st.FilterParam, st.RfCalFactor, st.FilterTypeFreq, st.RfAPI);
	    break;
    }
  }
};

static UTL_DIGNH_PR_TRIGGER_CONNECT* TriggerConnectProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_WAVEFORM
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Used to manage/synchronize waveforms at the physical driver level with waveforms in the generic driver's waveform manager.
// The StepTech driver for the DIGHSB instrument allows named "capture locations" that are somewhat analogous to the concept
// of waveforms in the generic driver.  The use of the IDriver StepTech code implies usage of these capture locations.  
// Therefore, we must synchronize the waveforms in the waveform manager with the "capture locations" in the DIGHSB StepTech
// driver as much as we can.  
// 
// The StepTech driver allows for creation or overwriting of named capture locations, but does not allow for deletion of these 
// locations.  The only way to reset these capture locations is to re-initialize the physical driver.In addition, the StepTech 
// driver allows for a maximum of 100 uniquely named capture locations PER CHANNEL.  Therefore, we will necessarily be limited 
// in the DIGHSB to 100 uniquely named waveforms per channel for this instrument.  
//
// DEVELOPMENT_STATUS: NOT USED (for now at least)
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
public:

    // Constructor
    UTL_DIGNH_PR_WAVEFORM(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM::Validate");
        //const UTL_DSP_WAVEFORM_STRUCT& waveformStruct =(const UTL_DSP_WAVEFORM_STRUCT&) value;
  
        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM::Validate2");
        const UTL_DSP_WAVEFORM_STRUCT& waveformStruct = (const UTL_DSP_WAVEFORM_STRUCT&) value;

        return true;
    }

    // UTL_DSP_WAVEFORM_DEFINE_TASK
    void WaveformDefineTask (UTL_DSP_WAVEFORM* waveform) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM::WaveformDefineTask");
        // Nothing done here as we'll create waveforms in the Prepare statement, but placeholder here for future use
    }

    // UTL_DSP_WAVEFORM_DELETE_TASK
    void WaveformDeleteTask (UTL_DSP_WAVEFORM* waveform) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM::WaveformDeleteTask");
        // Nothing done here as Step Tech drivers don't allow for deletion of waveforms
    }

    // UTL_DSP_WAVEFORM_DELETE_ALL_TASK
    void WaveformDeleteAllTask () 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM::WaveformDeleteAllTask");
        // Nothing done here as Step Tech drivers don't allow for deletion of waveforms
    }

    // Process command for synchronization with waveforms in generic driver
    void Write (const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&) value;
	logStatus("IN: UTL_DIGNH_PR_WAVEFORM::Write task=%d",st.Task);
         switch (st.Task)
        {
        case UTL_DSP_WAVEFORM_DEFINE_TASK: 
            WaveformDefineTask (st.Waveform);   
            break;
        case UTL_DSP_WAVEFORM_DELETE_TASK: 
            WaveformDeleteTask (st.Waveform); 
            break;
        case UTL_DSP_WAVEFORM_DELETE_ALL_TASK: 
            WaveformDeleteAllTask ();   
            break;
	    default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }
    }
};

static UTL_DIGNH_PR_WAVEFORM* WaveformProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_WAVEFORM_READ
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Initiates a read operation of waveform data from hardware. Doesn't collect data from instrument, just initiates the read
// within the DIGHSB which must subsequently be read via the UTL_DSP_PR_WAVEFORM_DATA property.  The generic DSP driver will
// utilize both the UTL_DIGNH_PR_WAVEFORM_READ and UTL_DSP_PR_WAVEFORM_DATA properties in that order within a single API
// call.  Therefore, this property can save a pointer to the waveform read settings that will be later used by the 
// UTL_DSP_PR_WAVEFORM_DATA property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGNH_PR_WAVEFORM_READ(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        logStatus("IN: UTL_DIGNH_PR_WAVEFORM_READ::Validate#1");
        const UTL_DSP_WAVEFORM_READ_STRUCT& waveformReadStruct =(const UTL_DSP_WAVEFORM_READ_STRUCT&) value;
  
        // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
        if (waveformReadStruct.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
        {
            // invalid task
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(waveformReadStruct.Task), __FILE__, __LINE__);
            return false;
        }

        // Insure that waveform exists in waveform manager.
        if (!WaveformMgr->Contains(waveformReadStruct.Waveform))
        {
            UTL_ReportError(UTL_ERR_INTERNAL, "Requested a read of data for an undefined waveform", 
                waveformReadStruct.Waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveformReadStruct.Waveform->GetName()), __FILE__, __LINE__);
            return false;
        }
                
        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        logStatus("IN: UTL_DIGNH_PR_WAVEFORM_READ::Validate#2");
        const UTL_DSP_WAVEFORM_READ_STRUCT& waveformReadStruct = (const UTL_DSP_WAVEFORM_READ_STRUCT&) value;

        // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
        if (waveformReadStruct.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
        {
            // invalid task
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(waveformReadStruct.Task), __FILE__, __LINE__);
            return false;
        }

        // Insure that waveform exists in waveform manager.
        if (!WaveformMgr->Contains(waveformReadStruct.Waveform))
        {
            UTL_ReportError(UTL_ERR_INTERNAL, "Requested a read of data for an undefined waveform", 
                waveformReadStruct.Waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveformReadStruct.Waveform->GetName()), __FILE__, __LINE__);
            return false;
        }
                
        return true;
    }

    // Writes command to hardware that reads data into physical driver buffer (later used by UTL_DIGNH_PR_WAVEFORM_DATA)
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_WAVEFORM_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_READ_STRUCT &) value;
        logStatus("IN: UTL_DIGNH_PR_WAVEFORM_READ::Write task=%d",st.Task);
        // Save the settings for read (like offset and count) that will be used by UTL_DIGNH_PR_WAVEFORM_DATA property
        MostRecentWaveformReadSettings = &((const UTL_DSP_WAVEFORM_READ_STRUCT&)value);
        if(st.Task == UTL_DSP_WAVEFORM_READ_INTEGER_TASK){
            WaveformReadInteger=true;
            WaveformScaleFactor=st.ScaleFactor;
        }
        else
            WaveformReadInteger=false;
    }
};
static UTL_DIGNH_PR_WAVEFORM_READ* WaveformReadProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_WAVEFORM_SETUP_READ
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE
// 
// Reads waveform settings from hardware. This consists of the band reject filter, the sample rate, the filter and the range.
// The filter selection and range are resolved by the StepTech legacy driver.  Therefore, the user's filter frequency and
// range values are simply "suggestions" and the legacy driver finds the closest discrete choice that will be adequate for
// these suggested values.  Therefore, we'll read the filter and range from the legacy driver's shadow memory to determine
// what values the legacy driver resolved these suggestions to.
//
// NOTE: For range and filter, the Unison cache will still retain the user settings.  This will allow redundancy checking to
// work as expected.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
    UTL_DSP_WAVEFORM*   waveform;

public:

    // Constructor
    UTL_DIGNH_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation of waveform in structure
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::Validate");
        const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& waveformSetupStruct =(const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;
  
        // Insure that waveform exists in waveform manager.
		if (!WaveformMgr->Contains(waveformSetupStruct.Waveform))
		{
            UTL_ReportError(UTL_ERR_INTERNAL, "Requested a read of setup information for an undefined waveform", 
                waveformSetupStruct.Waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveformSetupStruct.Waveform->GetName()), __FILE__, __LINE__);
            return false;
		}
		
        return true;
    }

    // Hardware type validation of waveform in structure
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::Validate2");
        const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& waveformSetupStruct = (const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;

        // Insure that waveform exists in waveform manager.
		if (!WaveformMgr->Contains(waveformSetupStruct.Waveform))
		{
            UTL_ReportError(UTL_ERR_INTERNAL, "Requested a read of setup information for an undefined waveform", 
                waveformSetupStruct.Waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveformSetupStruct.Waveform->GetName()), __FILE__, __LINE__);            return false;
		}
		
        return true;
    }

    // UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK
  //We don't have one so return BYPASS
    void ReadBandRejectTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::ReadBandRejectTask");
        setupReadStruct.BandRejectFilter = DSPFilterTypeM1D(pins.GetNumPins(), DSP_FILTER_BYPASS);
    }

    // UTL_DSP_WAVEFORM_SETUP_FILTER_TASK
  //We don't have one so return BYPASS
    void ReadFilterTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::ReadFilterTask");
        DSPFilterTypeM1D    filter(pins.GetNumPins(), DSP_FILTER_BYPASS);
        utl_IPinMLIter  	iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
	    filter[site][pinIndex] = DSP_FILTER_BYPASS;
	}
	setupReadStruct.Filter = filter;
    }

    // UTL_DSP_WAVEFORM_SETUP_FILTER_FREQUENCY_TASK
  //We don't have one so return 0.0
    void ReadFilterFrequencyTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::ReadFilterFrequencyTask");
        FloatM1D        filterFrequency(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
	    float               resolvedFilterFrequency=0.0;
 
	    filterFrequency[site][pinIndex] = resolvedFilterFrequency;
        }

        setupReadStruct.FilterFrequency = filterFrequency;
    }

    // UTL_DSP_WAVEFORM_SETUP_RANGE_TASK
    void ReadRangeTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::ReadRangeTask");
        FloatM1D        range(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            //unsigned int    	        slot    = (*iter).GetBoardSlot();
            //unsigned int    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
	    int                 instance = (*iter).GetInstance();

	    float               resolvedRange = DIG_IO::GetResolvedBBRange(RangeProperty->GetCache(instance));

            // Write the resolved range from hardware into the structure that will be returned to user.
	    range[site][pinIndex] = resolvedRange;
        }

        setupReadStruct.Range = range;
    }

    // UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
    void ReadSampleRateTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct )
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::ReadSampleRateTask");
        FloatM1D        sampleRate(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            //unsigned int    	        slot    = (*iter).GetBoardSlot();
            //unsigned int    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
	    int                 instance = (*iter).GetInstance();

            // sample rate is in cache
            sampleRate[site][pinIndex] = SampleRateProperty->GetCache(instance);
        }

        setupReadStruct.SampleRate = sampleRate;
    }

    // Read waveform settings from hardware
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
      logStatus("IN: UTL_DIGNH_PR_WAVEFORM_SETUP_READ::Read");
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct = (UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;
        switch (setupReadStruct.Task)
        {
        case UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK: 
            ReadBandRejectTask(pins, setupReadStruct);   
            break;
        case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK: 
            ReadFilterTask(pins, setupReadStruct); 
            break;
        case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK: 
            ReadFilterFrequencyTask(pins, setupReadStruct); 
            break;
        case UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK: 
            ReadRangeTask(pins, setupReadStruct);        
            break;
        case UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: 
            ReadSampleRateTask(pins, setupReadStruct);   
            break;
        default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }
    }
};

static UTL_DIGNH_PR_WAVEFORM_SETUP_READ* WaveformSetupReadProperty = NULL;


static struct {
  bool prepareFlag;
  char waveName[64];
  unsigned  instance;
} prepareInfo[MAX_NH_RESOURCES_PER_BRICK * MAX_NH_BRICK_PER_BUCKET + 1];


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Starts the digitizer hardware up.  The value is superfluous and isn't cached.  What the UTL_DIGNH_PR_START property really 
// uses is the Write() method to send a signal to start the hardware.  The legacy driver Start method also takes UTP averages,
// as well as step and start trigger flags.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_START: public UTL_PROPERTY_INT_PINML
{
public:   

  // Constructor
  UTL_DIGNH_PR_START (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
    UTL_PROPERTY_INT_PINML(id, description),
    maxResources(maxResources)
  {}

  // Write simply starts the digitizer hardware running for all selected and prepared waveforms 
  void Write (const utl_IPinML& pins, const int& value) 
  {
    logStatus("IN: UTL_DIGNH_PR_START::Write");
    DelayManager->WaitForSystem();
    
    bool startChans[maxResources]; //From StartMeasure API

    bool startModule[2]={false,false};   
    //bool startTriggerDefinedSlot[2] = {false,false};
    //bool stepTriggerDefinedSlot[2]  = {false,false}; 				     
    unsigned points[2];
    //unsigned loops[2];
    unsigned  UTPAvg[2];
    bool ddcEnabled[2] = {false,false};
    bool lowPrecision[2] = {false,false};
    int slot[2];
    slot[0]= GetNHBrickSlot(1);
    slot[1]= GetNHBrickSlot(2);

			     
    for(int i = 0; i<maxResources; i++){
      startChans[i]=false;
    }
    
    
    //Get list of NH channels selected in MeasureStart
    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++) 
    {
	    startChans[(*ipin).GetInstance()]=true;
    }
    
    //Determine which HN Bricks need to get started (all channels on a brick get started regardless if they are selected) 
    unsigned module;
    unsigned instance;
    bool firstModule[2] = {true,true};
    for(int i = 0; i< maxResources; ++i)
    {
        if(startChans[i] == true)
        {
	        module   = (i<4) ? 0 : 1;
	        instance = i;

	        if(firstModule[module])
            {  //Check to see if the channels on a brick are programmed for different resolutions
	            lowPrecision[module]  = LowPrecisionModeProperty->GetCache(instance);
	            firstModule[module]=false;
	        }else if(lowPrecision[module] != LowPrecisionModeProperty->GetCache(instance))
            {
	            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Cannot mix low precision & hi precision channels within 1 Nighthawk module" , 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	            return;
	        }

	        startModule[module]             = (slot[module] !=-1) ? true : false; //don't start module unless there is a slot assigned to it
	        UTPAvg[module]                  = UTPAveragesProperty->GetCache(instance);
	        //startTriggerDefinedSlot[module] = (TriggerStatusStartProperty->GetCache(instance) == CONNECT_ON);          
	        points[module]                  = PointsProperty->GetCache(instance);
	        //loops[module]                   = LoopCountProperty->GetCache(instance);
	        ddcEnabled[module]              = DownconversionStatusProperty->GetCache(instance);
        }
    }

    for(module = 0; module <2; module++)
    {
      if ( startModule[module] == true)
      {	
	    logStatus("     starting module=%d",module);
	    if(points[module] <16)
        {   //Minimum samples
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Waveform sample size less than 16" , UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	        return;
	    }
	    
        if(lowPrecision[module]==true && UTPAvg[module]>1)
        {	
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid UTP average greater than 1 in low precision mode" , UTL_VOID, NO_SITES, 
			  "Property", this->GetName(), __FILE__, __LINE__);
	        return;
	    }
	    
        DIG_IO::StartWaveform(slot[module],0,points[module],UTPAvg[module],ddcEnabled[module],lowPrecision[module]);
      }
    }
  }//End Write

  int const maxResources;
};

static UTL_DIGNH_PR_START* StartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGNH_PR_PREPARE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Prepares DIGHSB hardware using waveform instances previously selected via the generic driver's Select statement.  As each
// selected Unison waveform is iterated over, this property will generate an internal waveform structure in the legacy driver
// which is required in order to interact with the legacy driver concerning waveforms.  Next, each of these Unison waveforms
// is read and the settings are transferred to the legacy driver and hardware.  For each of these settings, if the write to
// the legacy hardware is successful, then the Unison cache is updated with the user settings.  For a few of the user settings,
// the hardware may resolve the user setting to a different (but close) value compared to the user setting.  These resolved
// values are returned to the user via the GetRange and GetFilter APIs in the generic DSP driver, but the Unison cache still
// retains the user settings, not the resolved values.
//
// NOTE: When iterating through waveforms to prepare, it's important to filter out any waveforms not created explicitly for
// the DIGHSB instrument.  This is because other waveforms may exist in the generic driver (e.g. for AWGHSB) and we don't 
// want these to be applied to the DIGHSB hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGNH_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
public:   

    // Constructor
    UTL_DIGNH_PR_PREPARE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
        UTL_PROPERTY_INT_PINML(id, description), maxBoards(maxBoards)
    {}


    // Sets the range into the hardware.
    bool PrepareRange(const unsigned int slot, const unsigned int channel, const unsigned int instance, double range)
    {
      logStatus("IN: UTL_DIGNH_PR_PREPARE::PrepareRange");
      if (!RangeProperty->IsRedundant(instance, range))
        {
          if(NH_STS_OK == DIG_IO::SetBBRange(slot, channel, DUTImpedanceProperty->GetCache(instance),range))
	      {
		RangeProperty->SetCache(instance, range);
		return true;
	      }
	     else 
	      {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Call to SetRanger failed", 
                                UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
	      }
	}
      return false;
    }


 
  // Sets the number of points
  void PreparePoints(const unsigned int slot, const unsigned int channel, const unsigned int instance, unsigned points)
  {
    SET_CACHE_4(PointsProperty, instance, points);  
  }

  // Sets the number of UTP averages
  void PrepareUTPAverages(const unsigned int slot, const unsigned int channel, const unsigned int instance, unsigned utpAverages)
  {
    SET_CACHE_4(UTPAveragesProperty, instance, utpAverages);
  }

  // Sets the number of loops to digitize 
  void PrepareLoops(const unsigned int slot, const unsigned int channel, const unsigned int instance, unsigned loops) 
  { 
    SET_CACHE_4(LoopCountProperty, instance, loops); 
  } 

    // Prepare all selected waveforms for DIGNH
  void Write (const utl_IPinML& pins, const int& value) 
  {
    logStatus("IN: UTL_DIGNH_PR_PREPARE::Write");

    //int const maxChannels(maxBoards * MAX_NH_RESOURCES_PER_BRICK);
    bool  isBoardPrepared[maxBoards];
    
    //	memset(prepareInfo,     0, maxChannels * sizeof(prepareInfo[0])  );
    //	memset(isBoardPrepared, 0, maxBoards * sizeof(bool)              );
    std::fill_n(isBoardPrepared, maxBoards, false);
    double accumulated_delay = 0;
    
    
    // keep track of resources to be prepared by
    // iterating thru selected pins and 
    // setting flags for channels to be started
    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++) 
      {
	int     hwType   = (*ipin).GetHardwareType();
	
	if (hwType != UnisonDriver->HWTypeDIGNH)
	  {
	    continue;
	  }
	
	
	unsigned int channel = (*ipin).GetInstance();  
	prepareInfo[channel].prepareFlag = true;
	
	// Iterate through hash map of selected waveforms
	UTL_CONST_WAVEFORM_ITERATOR waveformIter;
	UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetFirstSelectedWaveform(waveformIter));
	while (waveform)
	  {
	    if(debugLog){
	      std::cout << "UTL_DIGNH_PR_PREPARE:\n    Write arbitrary waveform named " << waveform->GetName() << " on " << waveform->GetSelectedPins() << std::endl;
	    }
	    
	    // Filter all waveforms by hardware type as there may be waveforms for other instruments
	    utl_IPinML filteredPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
	    
	    // Define waveforms internally to legacy DIGHSB driver for every slot/channel combination derived from filtered pins
	    utl_IPinMLIter      iter;
	    for (iter = filteredPins.Begin() ; !iter.End() ; iter++)
	      {
		SITE    site     = (*iter).GetSite();
		unsigned int    slot     = (*iter).GetBoardSlot();
                unsigned int    channel  = (*iter).GetBoardChannel();
                //unsigned int    pinIndex = (*iter).GetPinIndex();
                unsigned int    instance = (*iter).GetInstance();
		int     hwType   = (*iter).GetHardwareType();
                unsigned int    bdChannel= (instance) >> 2;   // resource resolves to board_channel level
                unsigned int    board    = (instance) >> 3;   // resource resolves to board level
		
		
		
		// all pins may not be dignh
		if (hwType != UnisonDriver->HWTypeDIGNH)
		  {
		    continue;
		  }
		
	        // waveform has to be arbitrary waveforms for DIGHSB
	        if (waveform->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
		  {
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform Type - DIGHSB only supports UTL_WAVEFORM_TYPE_ARBITRARY", 
				    waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
		    continue;
		  }
	        
	        // make sure the waveform is complex if downconversion is enabled
	        if (DownconversionStatusProperty->GetCache(instance) == true)
		  {
		    UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
		    if (!(arbWaveform != NULL && arbWaveform->IsComplex()))
		      {
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ComplexWaveform must be selected when downconversion is enabled", 
					waveform->GetPins(), NO_SITES, 
					"Waveform Name", StringS(waveform->GetName()), 
					__FILE__, __LINE__);
			continue;
		      }
		  }
		
		// fill prepareInfo Structure (used later in Start)
		strcpy(prepareInfo[bdChannel].waveName, waveform->GetName());
		prepareInfo[bdChannel].instance = instance;

		//BOB nedd to talk to James about this stuff (offset/range)
		// if range not set explicitly using SetRange(), set it to cached value
		if (waveform->GetRange() == UTL_VOID)
		  {
		    waveform->SetRange(MaxBBInput);   // Range is not set; just open it to 660Mv
		  }
		
		// Ensure the offset plus the range are within spec:
		//BOB Not sure this needs to be done....Let DIG_IO do it
		double offset = OffsetProperty->GetCache(instance);
		double absrange = DIG_IO::GetResolvedBBRange(waveform->GetRange()[site]);
		if ((offset + absrange > 2) || (offset - absrange < -2)) //BOB Need to look at this
		  {
		    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "The sum of the waveform range and the common-mode offset is out of the instrument constraints.", 
				    *iter, "Range", FloatS(absrange), "Offset", FloatS(offset),
				    "Min constraint", FloatS(-2), "Max constraint", FloatS(2),
				    __FILE__, __LINE__);
                    continue;             
		  }else if(ConnectStateDUTProperty->GetCache(instance) == CONNECT_ON){

		    double z= DUTImpedanceProperty->GetCache(instance);  
		    double offset = OffsetProperty->GetCache(instance);
		    double absrange = DIG_IO::GetResolvedBBRange(waveform->GetRange()[site]);


		    if(NH_STS_ERROR == DIG_IO::SetBBOffsetVoltage(slot, channel, z, absrange, offset)){
		      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetBBOffsetVoltage in dignh driver failed", 
				      *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		    }
		  }
  
          
		  // PrepareLoops        
		SET_CACHE_4(LoopCountProperty, instance,waveform->GetLoopCount()[site]); 
		// PreparePoints        (slot, channel, instance, waveform->GetPoints()[site]); 
		SET_CACHE_4(PointsProperty, instance,waveform->GetPoints()[site] );  
                //PrepareUTPAverages   (slot, channel, instance, waveform->GetUTPAverages()[site]); 
		SET_CACHE_4(UTPAveragesProperty, instance,waveform->GetUTPAverages()[site] );
		if (PrepareRange     (slot, channel, instance, absrange) && accumulated_delay < 0.001)
		  accumulated_delay = 0.001;     
		
		//Prepare sample rate
		unsigned deciRatio;
		UnsignedM ratio = waveform->GetDecimationRatio();
		if( ratio == UTL_VOID)
		  deciRatio=0;
		else
		  deciRatio=ratio[site];
		  
		SET_CACHE_4(DecimationRatioProperty, instance,deciRatio);//May get changed when we set sample rate
		double SampleRate=waveform->GetSampleRate()[site];
		if(false == SampleRateProperty->Validate(instance, SampleRate)){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Sample Rate",  
				  UTL_VOID, NO_SITES, "property", this->GetName(), __FILE__, __LINE__); 
		  continue;
		}
		if(false ==SampleRateProperty->PrepareSampleRate(slot, instance, SampleRate)){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error setting sampleRate",  
				  UTL_VOID, NO_SITES, "property", this->GetName(), __FILE__, __LINE__); 
		  continue;
		}
		//Prepare decimation
		deciRatio=DecimationRatioProperty->GetCache(instance);//May have changed when we set up ADC clock Rate
		if(NH_STS_ERROR == DIG_IO::SetDigDecimationStages(slot, deciRatio)){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error setting decimation Ratio",  
				  UTL_VOID, NO_SITES, "property", this->GetName(), __FILE__, __LINE__); 
		  continue;
		}

		//Set up downconverter
		double LO=0.0;
		double SampleClockFrequency=ConverterRateProperty->GetCache(instance);
		if (DownconversionStatusProperty->GetCache(instance) == true){ 
		  double carrier = CarrierProperty->GetCache(instance); 
		  double IF      = IFProperty     ->GetCache(instance); 
		  LO      = carrier - IF;
		}
		if( (LO!=0) && (deciRatio <2)){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "At least one stage of decimation required with DDC", 
				  UTL_VOID, NO_SITES, "property", this->GetName() , __FILE__, __LINE__);
		  return;
		}

		if(DIG_IO::SetDigDDC_NCOFreq(slot,LO,SampleClockFrequency) == NH_STS_ERROR){
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error setting Digitizer Downconversion local oscillator",  
				  UTL_VOID, NO_SITES, "property", this->GetName(), __FILE__, __LINE__); 
		  continue;
		}

                                       


	        // Mark the pin/site combination as prepared
	        waveform->SetStatus((*iter).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
	            
	        // set prepared flag for this board
	        isBoardPrepared[board] = true;
            }
        
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetNextSelectedWaveform(waveformIter));
        }


	}
    }
        
    void LogWave(const utl_IPinML& pins, const UnsignedM1D& value, const std::string name) const
    {
        utl_IPinMLIter          iter;
        utl_IRUnsignedM1DIter   valueIter(value, iter);
                
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
	  logStatus("    %s=%d",name.c_str(),*valueIter);
	}
    }
    void LogWave(const utl_IPinML& pins, const FloatM1D& value, const std::string name) const
    {
        utl_IPinMLIter          iter;
        utl_IRFloatM1DIter   valueIter(value, iter);
                
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
	  logStatus("    %s=%f",name.c_str(),*valueIter);
	}
    }
    // Validate the number of samples required to capture waveform (NumSamples = NumLoops * NumPoints).
    // 
    // Here's the validation table...
    // REAL Data with Low Precision             16 MSamples
    // REAL Data with High Precision             8 MSamples
    // COMPLEX Data with Low Precision           8 MSamples
    // COMPLEX Data with High Precision          4 MSamples
    //
    bool ValidateSamples(const utl_IPinML& pins, const UnsignedM1D& samples) const
    {
      logStatus("IN: UTL_DIGNH_PR_PREPARE::ValidateSamples");
        utl_IPinMLIter          iter;
        utl_IRUnsignedM1DIter   valueIter(samples, iter);
                
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
	  unsigned    max=0x1000000;//Sewt to 64m//BOB was 8000000;
            //int         instance = (*iter).GetInstance();
	    //int     	hwType   = (*iter).GetHardwareType();
#ifdef BOB	    
	    if (LowPrecisionModeProperty->GetCache(instance) || hwType == UnisonDriver->HWTypeDIGHSB)
	      {
                if (DownconversionStatusProperty->GetCache(instance))
                {
                    max = EIGHT_MEGASAMPLES;
                }
                else
                {
                    max = SIXTEEN_MEGASAMPLES;
                }
            }
	    else
            {
                if (DownconversionStatusProperty->GetCache(instance))
                {
                    max = FOUR_MEGASAMPLES;
                }
                else
                {
                    max = EIGHT_MEGASAMPLES;
                }
            }
#endif
	    logStatus("    samples=%d max=%d", *valueIter,max)   ;
            if (*valueIter > max)
            {
                return false;
            }
        }
                
        return true;
    }

    bool Validate(const utl_IPinML &pins, const int &value) const;

private:
  int const maxBoards;
};

static UTL_DIGNH_PR_PREPARE* PrepareProperty = NULL;


// Validates all settings for all selected waveforms that are for the DIGHSB
bool UTL_DIGNH_PR_PREPARE::Validate(const utl_IPinML &pins, const int &value) const
{
      logStatus("IN: UTL_DIGNH_PR_PREPARE::Validate");
        // Initialize an array of sample rates per board.  This will ensure that the user doesn't try to individually set the 
        // sample rate per channel on the same board as there is only one shared clock per board.
        //double          sampleRatesPerBoard[MAX_NH_BRICK_PER_BUCKET];
        //for (int i=0; i<MAX_NH_BRICK_PER_BUCKET; i++) sampleRatesPerBoard[i] = -1.0;

        // Iterate through hash map of selected waveforms validating all information
        UTL_CONST_WAVEFORM_ITERATOR waveformIter;
        UTL_DSP_WAVEFORM*           waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetFirstSelectedWaveform(waveformIter));
                
		static utl_HWAttr 			intersect_attr, 
        							empty_attr;
        while (waveform)
        {
	    // Filter all waveforms by hardware type as there may be waveforms for other instruments
	    utl_IPinML filteredPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
    	intersect_attr = filteredPins.GetHWTypes() * UnisonDriver->GetHWTypeFilter();     
    	if (intersect_attr == empty_attr)
        {
		    // Next waveform
		    waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetNextSelectedWaveform(waveformIter));
			continue;            
        }
        filteredPins.SetFilter(intersect_attr);
	logStatus("Validating WAVEFORM: %s     ",waveform->GetName());
#ifdef BOB
	logStatus("   Points=%d                ",waveform->GetPoints());
	logStatus("   SampleRate=%f            ",waveform->GetSampleRate());
	logStatus("   Range=%f                 ",waveform->GetRange());
	logStatus("   BandRejectFilter=%d      ",waveform->GetBandRejectFilter());
	logStatus("   Filter=%d                ",waveform->GetFilter());
	logStatus("   UTPAverages=%d           ",waveform->GetUTPAverages());
	logStatus("   LoopCount=%d             ",waveform->GetLoopCount());
	logStatus("   SelectionStartOffset=%d  ",waveform->GetSelectionStartOffset());
	logStatus("   SelectionCount=%d        ",waveform->GetSelectionCount());
	logStatus("   ForceType=%d             ",waveform->GetForceType());
	logStatus("   SamplesPerPoint=%d       ",waveform->GetSamplesPerPoint());
	logStatus("   MeasureMode=%d           ",waveform->Get()MeasureMode);
	logStatus("   IsRangeSetByUser=%d      ",waveform->Get()IsRangeSetByUser);
	logStatus("   IsSameDataForAllSites=%d ",waveform->GetIsSameDataForAllSites());
	logStatus("   IsSelectionUsed=%d       ",waveform->GetIsSelectionUsed());
#endif
	    // Validate number of samples being requested from hardware
	    if (waveform->GetLoopCount() == 0)
	      {
		// just check the first pin
		utl_IPinML utl_wavePins = UTL_GetInternalPinML(waveform->GetSelectedPins());
		utl_IPinMLIter iWavePin = utl_wavePins.Begin();

		//int hwType = (*iWavePin).GetHardwareType();

		waveform->SetLoopCount(1);
	      }
	    
	    UnsignedM1D     loops(filteredPins.GetNumPins(), waveform->GetLoopCount());
	    UnsignedM1D     points(filteredPins.GetNumPins(), waveform->GetPoints());
	    UnsignedM1D     samples = loops * points;
	    LogWave(filteredPins,loops,"loops");
	    LogWave(filteredPins,points,"points");
	    LogWave(filteredPins,samples,"samples");
	    if (!ValidateSamples(filteredPins, samples))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of samples specified for waveform", 
	          	      waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Samples", samples, __FILE__, __LINE__);
	        return false;
	    }
                                  
	    // Validate number of UTP averages
	    UnsignedM1D utpAverages(filteredPins.GetNumPins(), waveform->GetUTPAverages());
	    LogWave(filteredPins,utpAverages,"utpAverages");
	    if (!UTPAveragesProperty->Validate(filteredPins, utpAverages))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of averages specified for waveform", 
	          	      waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Averages", utpAverages, __FILE__, __LINE__);
	        return false;
	    }
                                  
	    // Validate sample rate specified for waveform
	    FloatM1D sampleRate(filteredPins.GetNumPins(), waveform->GetSampleRate());
	    LogWave(filteredPins,sampleRate,"sampleRate");
	    if (!SampleRateProperty->Validate(filteredPins, sampleRate))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid sample rate specified for waveform", 
	          	      waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Sample Rate", sampleRate, __FILE__, __LINE__);
	        return false;
	    }
	    
#ifdef BOB  //TODO   Check if sample rate different on channels within one brick. I don't think they can be
	    // Validate that user isn't trying to program independent sample rates per channel on the same board
	    utl_IPinMLIter      iter;
	    utl_IRFloatM1DIter  valueIter(sampleRate, iter);
	    for (iter = filteredPins.Begin() ; !iter.End() ; iter++)
	    {
	        unsigned int        slot = (*iter).GetBoardSlot();
	    
	        // If we haven't recorded a sample rate for this board yet, then just record it.  Otherwise, check to 
	        // see if the sample rate is different than what was previously recorded.  If so, then it's an error.
	        if (sampleRatesPerBoard[slot] < 0)
	        {
	            sampleRatesPerBoard[slot] = *valueIter;
	        }
	        else
	        {
	            if (sampleRatesPerBoard[slot] != *valueIter)
	            {
	                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample rate cannot be different for two channels on the same DIGHSB board", 
	          		      *((const utl_PinSRec*)iter), "Waveform Name", StringS(waveform->GetName()), "Sample Rate", sampleRate, "Slot#", IntS(slot), __FILE__, __LINE__);
	                return false;
	            }
	        }
	    }
#endif
                                          
	    // Validate range
	    if ( waveform->GetRange() != UTL_VOID )
	    {
	        FloatM1D range(filteredPins.GetNumPins(), waveform->GetRange());
		if (!RangeProperty->Validate(filteredPins, range))
		{
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid range specified for waveform", 
				    waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Range", range, __FILE__, __LINE__);
		    return false;
		}
	    }
	    
	    // Next waveform
	    waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetNextSelectedWaveform(waveformIter));
        }
                
        return true;
}


class UTL_DIGNH_PR_DRIVER : public UTL_PROPERTY_STRUCT
{
public:

  UTL_DIGNH_PR_DRIVER(UTL_DSP_PR  id, UTL_PROPERTY_DESCRIPTION description):
    UTL_PROPERTY_STRUCT(id, description) 
  { }

private:
  void writeHelp(void){
    std::cout<<"DIGNH: Valid commands are:"<<std::endl;
    std::cout<<"    HELP              :  displays this message"<<std::endl;
    std::cout<<"                      :* indicates default driver state"<<std::endl;
    std::cout<<"    LOG_ON            :* Enables All Log files "<<std::endl;
    std::cout<<"    LOG_OFF           :  Disables All Log files"<<std::endl<<std::endl;
    std::cout<<"    IO_LOG_ON         :  Enables IO Log files "<<std::endl;
    std::cout<<"    IO_LOG_OFF        :* Disables IO Log files"<<std::endl<<std::endl;
    std::cout<<"    DATAVIEWER_ON     :  Enables printf messages to dataviewer"<<std::endl;
    std::cout<<"    DATAVIEWER_OFF    :* Disables printf messages to dataviewer (DEFAULT)"<<std::endl<<std::endl;
    std::cout<<"    WAVEFORM_DUMP_ON  :  Enables write of read wavewforms to /tmp/digDataFloat or /tmp/digDataDouble"<<std::endl;
    std::cout<<"    WAVEFORM_DUMP_OFF :* Disables write of read wavewforms to /tmp/digDataFloat or /tmp/digDataDouble (DEFAULT)"<<std::endl<<std::endl;
    std::cout<<"    DUMP_STATUS       :  Dump Digitizer status to dataviewer"<<std::endl;
    std::cout<<"    IO_DELAY_ON       :  Enables delay after each IO Read/Write "<<std::endl;
    std::cout<<"    IO_DELAY_OFF      :  DISABLES delay after each IO Read/Write "<<std::endl;
    std::cout<<"    IO_DELAY_1USEC    :  Sets IO Delay value "<<std::endl;
    std::cout<<"    IO_DELAY_10USEC   :  Sets IO Delay value "<<std::endl;
    std::cout<<"    IO_DELAY_100USEC  :  Sets IO Delay value "<<std::endl;
    std::cout<<"    DIG_DEBUG_ON      :  Enables certain DIGNH Debug messages in dataviewer"<<std::endl;
    std::cout<<"    DIG_DEBUG_OFF     :  Disables DIGNH Debug messages"<<std::endl;
    std::cout<<std::endl;
  }
public:
  void Write(const UTL_GENERIC_STRUCT& value) {
    const UTL_DSP_DRIVER_STRUCT& st = (const UTL_DSP_DRIVER_STRUCT&) value;
    if(st.Task == UTL_DSP_DRIVER_EX_COMMAND){
      std::cout<<std::endl<<"DIGNH: GOT DRIVER COMMAND: "<<st.Command<<std::endl;
      if(st.Command == "HELP")
	writeHelp();
      else if(st.Command == "LOG_ON")
	turnLogOn();
      else if(st.Command == "LOG_OFF")
	turnLogOff();
      else if(st.Command == "IO_LOG_ON")
	turnIOLogOn();
      else if(st.Command == "IO_LOG_OFF")
	turnIOLogOff();
      else if(st.Command == "DATAVIEWER_ON")
	turnDataviewerOn();
      else if(st.Command == "DATAVIEWER_OFF")
	turnDataviewerOff();
      else if(st.Command == "WAVEFORM_DUMP_ON")
	DIG_IO::setDumpWaveform(true);
      else if(st.Command == "WAVEFORM_DUMP_OFF")
	DIG_IO::setDumpWaveform(false);
      else if(st.Command == "DUMP_STATUS"){
	unsigned slot=GetNHBrickSlot(1);
	if(slot == -1)
	  return;
	DIG_CONNECT::DumpConnections(slot);
	slot=GetNHBrickSlot(2);
	if(slot == -1)
	  return;
	DIG_CONNECT::DumpConnections(slot);
      }
      else if(st.Command == "IO_DELAY_ON")
	NHIODelay(true);
      else if(st.Command == "IO_DELAY_OFF")
	NHIODelay(false);
      else if(st.Command == "IO_DELAY_1USEC")
	NHIODelayTime(1);
       else if(st.Command == "IO_DELAY_10USEC")
	NHIODelayTime(10);
      else if(st.Command == "IO_DELAY_100USEC")
	NHIODelayTime(100);
      else if(st.Command == "DIG_DEBUG_ON"){
	DIG_IO::EnableLog(true);
	debugLog=true;
      }else if(st.Command == "DIG_DEBUG_OFF"){
	DIG_IO::EnableLog(false);
	debugLog=false;
      }
    }
  }
};

double GetRangePropertyCache(unsigned instance){
  return RangeProperty->GetCache(instance);
}
double GetOffsetPropertyCache(unsigned instance){
  return OffsetProperty->GetCache(instance);
}

/******************************************************************************************
 ******************************************************************************************
 *
 * Following are properties we support but have not defined how they work in FPGA chip
 *
 *******************************************************************************************
 *********************************************************************************************/
/******************************************************************************************
 ******************************************************************************************
 *
 * Following are properties we need to support but do not use
 *
 *******************************************************************************************
 *********************************************************************************************/

//=========================================================================================================================//
//=========================================================================================================================//
//=========================================================================================================================//
// UNISON GDT CLASS
//=========================================================================================================================//
//=========================================================================================================================//
//=========================================================================================================================//

//-------------------------------------------------------------------------------------------------
// Class used to create the DIGHSB GDT panels and enumerations.
//-------------------------------------------------------------------------------------------------
class DIGHSB_GDT_Instrument: public DSP_GDT_Instrument
{
private:
	enum DIGHSB_GDT_PANEL
	{
		DIGHSB_GDT_PANEL_MAIN
	};
	
public:
	DIGHSB_GDT_Instrument(int hw_type) : DSP_GDT_Instrument(hw_type) {}
	~DIGHSB_GDT_Instrument() {}
	
	virtual void InitializeSpecific()	
	{
		//const char*	xmlFile = "dighsb.xml" ;
		
        #ifdef TRACE_DIGNH
            printf("TRACE[DIGNH]=> Entering DIGHSB_GDT_Instrument::InitializeSpecific\n");
        #endif

	    /*************************************************************
	     *  BOB
		// Register the GDT panel for the DIGHSB 
        if ( GetHardwareType() == UnisonDriver->HWTypeDIGHSB_BL3 )
        {
            RegisterPanel("dighsb", DIGHSB_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGHSB_Link1", "dighsb_bl3.xml", "dighsb_bl3", UnisonDriver->HWTypeDIGHSB_BL3));
            #ifdef TRACE_DIGNH
                printf("TRACE[DIGNH] ==> DIGHSB_GDT_Instrument::InitializeSpecific (HardwareType(%d)) -- Registered GDT Panel for dighsb_bl3\n", GetHardwareType()); 
            #endif 
        }
        else if ( GetHardwareType() == UnisonDriver->HWTypeDIGHSB )
        {
            RegisterPanel("dighsb", DIGHSB_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGHSB_Link1", "dighsb.xml",     "dighsb",     UnisonDriver->HWTypeDIGHSB));
            #ifdef TRACE_DIGNH
                printf("TRACE[DIGNH] ==> DIGHSB_GDT_Instrument::InitializeSpecific (HardwareType(%d)) -- Registered GDT Panel for dighsb\n", GetHardwareType()); 
            #endif 
        }
	    ********************************************************************/
		
		// Load the valid DIGHSB enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE", DSP_MODE_SE);
		

#ifdef BOB //Needs to get added for GDT support
		// Load the valid DIGNH enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_IF, 0, "DSP_MODE_SE", DSP_MODE_SE);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_IF, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
#endif
		// Load the valid DIGHSB enumerations for offset mode.
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", DSP_OFFSET_GROUND);
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT", DSP_OFFSET_DUT);
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_INTERNAL", DSP_OFFSET_INTERNAL);
		
		// Load the valid DIGHSB enumerations for clock source.
		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", DSP_CLOCK_INTERNAL);
		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 1, "DSP_CLOCK_DUT", DSP_CLOCK_DUT);
		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 2, "DSP_CLOCK_EXTERNAL", DSP_CLOCK_EXTERNAL);
		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 3, "DSP_CLOCK_SYNCBUS", DSP_CLOCK_SYNCBUS);
		
		// Load the valid DIGHSB enumerations for clock reference.
		LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 0, "DSP_CLOCK_REF_AUTO", DSP_CLOCK_REF_AUTO);
		
		// Load the valid DIGHSB enumerations for start trigger.
		LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", CONNECT_ON);
		LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF);
		
		// Load the valid DIGHSB enumerations for step trigger.
		LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 0, "CONNECT_ON", CONNECT_ON);
		LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 1, "CONNECT_OFF", CONNECT_OFF);
		
		// Load the valid DIGHSB enumerations for resolution.
		LoadEnum(DSP_GDT_PR_RESOLUTION, 0, "DSP_RESOLUTION_HR", DSP_RESOLUTION_HR);
		LoadEnum(DSP_GDT_PR_RESOLUTION, 1, "DSP_RESOLUTION_HS", DSP_RESOLUTION_HS);
		
		// Load the valid DIGHSB enumerations for configuration.
		LoadEnum(DSP_GDT_PR_CONFIGURATION, 0, "DSP_CONFIG_DIRECT", DSP_CONFIG_DIRECT);
		LoadEnum(DSP_GDT_PR_CONFIGURATION, 1, "DSP_CONFIG_NULL", DSP_CONFIG_NULL);
		
		// Load the valid DIGHSB enumerations for function.
		LoadEnum(DSP_GDT_PR_FUNCTION, 0, "DSP_FUNCTION_AC", DSP_FUNCTION_AC);
		LoadEnum(DSP_GDT_PR_FUNCTION, 1, "DSP_FUNCTION_DC", DSP_FUNCTION_DC);

		// Load the valid DIGHSB enumerations for waveform type.
		LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 0, "Real Arbitrary Waveform", UTL_REAL);
		LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 1, "Complex Arbitrary Waveform", UTL_COMPLEX);
		
		// Load the valid DIGHSB enumerations for filter.
		LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
		LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "DSP_FILTER_LOW_PASS", DSP_FILTER_LOW_PASS);
		
		// Load the valid DIGHSB enumerations for band reject filter.
		LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
		LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 1, "DSP_FILTER_BAND_REJECT", DSP_FILTER_BAND_REJECT);
	
        #ifdef TRACE_DIGNH
            printf("TRACE[DIGNH]=> Leaving DIGHSB_GDT_Instrument::InitializeSpecific\n");
        #endif

	}
};

//=========================================================================================================================//
//=========================================================================================================================//
//=========================================================================================================================//
// UNISON PHYSICAL DRIVER CLASS
//=========================================================================================================================//
//=========================================================================================================================//
//=========================================================================================================================//

/*****************************************************************
 *  DIGNH_DRIVER::DIGNH_DRIVER()
 *******************************************************************/
DIGNH_DRIVER::DIGNH_DRIVER() :
 UTL_DRIVER("dignh", "dsp", DIGNH_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{
  setLogFileName("dignh");
  logStatus("IN: DIGNH_DRIVER::DIGNH_DRIVER");		
  HWTypeDIGNH=RegisterHardwareType(UTL_NH_HWTYPE_DIGNH);
}

/*****************************************************************
 *  DIGNH_DRIVER::~DIGNH_DRIVER()
 *******************************************************************/
DIGNH_DRIVER::~DIGNH_DRIVER()
{
  if(DIGNHHardware != NULL)
    delete DIGNHHardware;
  DIGNHHardware = NULL;
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::Initialize()
//
// There are some properties defined in UTLDspSupport.h that are unsupported in the DIGHSB driver and are listed below.  Any
// attempt to access these properties results in an error condition.
//
//      GainProperty is AWG only
//      InterpolationModeProperty is AWG only
//      InterpolationRatioProperty is AWG only
//      UpconversionProperty is AWG only
//      QInversionProperty is AWG only
//      UpconversionStatusProperty is AWG only
//      SequencerProperty is AWG only
//      SequencerWaitProperty is AWG only
//      SequencerFlagProperty is AWG only
//      StaticDCProperty is AWG only
//      WaveformLoadProperty is AWG only
//--------------------------------------------------------------------------------------------------------------------------
void DIGNH_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	logStatus("IN: DIGHN_DRIVER::Initialize");
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
	{
    // Register the resource descriptor:
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_NH_HWTYPE_DIGNH, MAX_NH_RESOURCES_PER_BRICK, 1, 1, EVc_AnalogPin, PINTYPE_DSP_PIN ));
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    boardInfo.HardwareType = HWTypeDIGNH;
    boardInfo.BoardName = BOARD_NAME_NIGHTHAWK;
    boardInfo.PartNumber = "979-1455";
    boardInfo.Revision = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 0xff;
    rsrc->SetPrefix("DIG");
    rsrc->AddHardwareType(HWTypeDIGNH, boardInfo);
    RegisterResource(rsrc);
#if 0
    logStatus("    resc: name=%s num=%d type=%d",rsrc->GetResourceTypeName(),rsrc->GetResourceNum(),rsrc->GetRDType());
#else
    logStatus("    resc: name=%s num=%d",rsrc->GetResourceTypeName(),rsrc->GetResourceNum());
#endif
  }

  int maxResourcesPerBucket(MAX_NH_RESOURCES_PER_BRICK * MAX_NH_BRICK_PER_BUCKET);

  SimulatedOverrangeFlag.Resize(maxResourcesPerBucket * GetResourceManager()->GetCagesPerTester()); // Resize to max of pins (all boards, all channels, all cages)
  // Get pointer to legacy StepTech driver as file scope pointer and it'll be referenced by many other entities in file scope
  //LegacyDriver = (StiDigHsb*)GetIDriverPointer(TH_SLOT_DIGHSB);
  //logStatus("calling  DIGNH_HARDWARE constructor");
	
  if(DIGNHHardware==NULL)
    DIGNHHardware=new DIGNH_HARDWARE();

  // Get pointer to DSP waveform manager instance that will be used by other entities in file scope
  WaveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();

  // Create singleton property instances
  int maxBoards(MAX_NH_BRICK_PER_BUCKET * GetResourceManager()->GetCagesPerTester());
  // maxResourcesPerBucket will internally be multiplied

#define UPDesc       UTL_PROPERTY_DESCRIPTION 
#define UPCacheOnly  UTL_PROPERTY_CACHE_ONLY
#define UPwoValidate UTL_PROPERTY_WITHOUT_VALIDATE
#define UPwoCache    UTL_PROPERTY_WITHOUT_CACHE
#define UPwoRead     UTL_PROPERTY_WITHOUT_READ
#define UPwoWrite    UTL_PROPERTY_WITHOUT_WRITE
#define UPwoConstraints UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
    CarrierProperty             = new UTL_DIGNH_PR_CARRIER                (UTL_DSP_PR_CARRIER,                (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    ConfigurationProperty       = new UTL_DIGNH_PR_CONFIGURATION          (UTL_DSP_PR_CONFIGURATION,          (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    ConnectModeDUTProperty      = new UTL_DIGNH_PR_CONNECT_MODE_DUT       (UTL_DSP_PR_CONNECT_MODE_DUT,       (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    ConnectModeIFProperty       = new UTL_DIGNH_PR_CONNECT_MODE_IF        (UTL_DSP_PR_CONNECT_MODE_IF,        (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    ConnectStateDUTProperty     = new UTL_DIGNH_PR_CONNECT_STATE_DUT      (UTL_DSP_PR_CONNECT_STATE_DUT,      (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    ConnectStateIFProperty      = new UTL_DIGNH_PR_CONNECT_STATE_IF       (UTL_DSP_PR_CONNECT_STATE_IF,       (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    DecimationRatioProperty     = new UTL_DIGNH_PR_DECIMATION_RATIO       (UTL_DSP_PR_DECIMATION_RATIO,       (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    DownconversionStatusProperty = new UTL_DIGNH_PR_DOWNCONVERSION_STATUS (UTL_DSP_PR_DOWNCONVERSION_STATUS,  (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket);
    DUTImpedanceProperty        = new UTL_DIGNH_PR_DUT_IMPEDANCE          (UTL_DSP_PR_DUT_IMPEDANCE,          (UPDesc)(UPwoRead), maxResourcesPerBucket);
    IFProperty                  = new UTL_DIGNH_PR_IF                     (UTL_DSP_PR_IF,                     (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    InvalidMeasureValueProperty = new UTL_DIGNH_PR_INVALID_MEASURE_VALUE  (UTL_DSP_PR_INVALID_MEASURE_VALUE,  (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    LoopCountProperty           = new UTL_DIGNH_PR_LOOP_COUNT             (UTL_DSP_PR_LOOP_COUNT,             (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    LowPrecisionModeProperty    = new UTL_DIGNH_PR_LOW_PRECISION_MODE     (UTL_DSP_PR_LOW_PRECISION_MODE,     (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    LowSamplingModeProperty     = new UTL_DIGNH_PR_LOW_SAMPLING_MODE      (UTL_DSP_PR_LOW_SAMPLING_MODE,      (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    OffsetProperty              = new UTL_DIGNH_PR_OFFSET                 (UTL_DSP_PR_OFFSET,                 (UPDesc)(UPwoRead), maxResourcesPerBucket); 
    OffsetModeProperty          = new UTL_DIGNH_PR_OFFSET_MODE            (UTL_DSP_PR_OFFSET_MODE,            (UPDesc)(UPwoRead), maxResourcesPerBucket); 
    OverrangeProperty           = new UTL_DIGNH_PR_OVERRANGE              (UTL_DSP_PR_OVERRANGE_FLAG,         (UPDesc)(UPwoCache|UPwoWrite), maxResourcesPerBucket); 
    TriggerSkewProperty         = new UTL_DIGNH_PR_TRIGGER_SKEW           (UTL_DSP_PR_TRIGGER_SKEW,           (UPDesc)(UPwoCache|UPwoWrite), maxResourcesPerBucket); 
    PointsProperty              = new UTL_DIGNH_PR_POINTS                 (UTL_DSP_PR_POINTS,                 (UPDesc)(UPwoRead|UPwoWrite), maxResourcesPerBucket); 
    RangeProperty               = new UTL_DIGNH_PR_RANGE                  (UTL_DSP_PR_RANGE,                  (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    ResolutionProperty          = new UTL_DIGNH_PR_RESOLUTION             (UTL_DSP_PR_RESOLUTION,             (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 

    SampleRateProperty          = new UTL_DIGNH_PR_SAMPLE_RATE            (UTL_DSP_PR_SAMPLE_RATE,            (UPDesc)(UPwoRead), maxResourcesPerBucket); 
    SamplesPerPointProperty     = new UTL_DIGNH_PR_SAMPLES_PER_POINT      (UTL_DSP_PR_SAMPLES_PER_POINT,      (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket); 
    StopProperty                = new UTL_DIGNH_PR_STOP                   (UTL_DSP_PR_STOP,                   (UPDesc)(UPwoCache|UPwoRead|UPwoValidate)); 
    TimeoutProperty             = new UTL_DIGNH_PR_TIMEOUT                (UTL_DSP_PR_TIMEOUT,                (UPDesc)(UPCacheOnly)); 
    TriggerDelayProperty        = new UTL_DIGNH_PR_TRIGGER_DELAY          (UTL_DSP_PR_TRIGGER_DELAY,          (UPDesc)(UPwoCache), maxResourcesPerBucket); 
    TriggerTimeOffsetProperty   = new UTL_DIGNH_PR_TRIGGER_TIME_OFFSET    (UTL_DSP_PR_TRIGGER_TIME_OFFSET,    (UPDesc)(UPwoCache|UPwoRead|UPwoValidate)); 
    TriggerEventStartProperty   = new UTL_DIGNH_PR_TRIGGER_EVENT_START    (UTL_DSP_PR_TRIGGER_EVENT_START,    (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    TriggerSourceStartProperty  = new UTL_DIGNH_PR_TRIGGER_SOURCE_START   (UTL_DSP_PR_TRIGGER_SOURCE_START,   (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    TriggerStatusStartProperty  = new UTL_DIGNH_PR_TRIGGER_STATUS_START   (UTL_DSP_PR_TRIGGER_STATUS_START,   (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    UTPAveragesProperty         = new UTL_DIGNH_PR_UTP_AVERAGES           (UTL_DSP_PR_UTP_AVERAGES,           (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    WaitProperty                = new UTL_DIGNH_PR_WAIT                   (UTL_DSP_PR_WAIT,                   (UPDesc)(UPwoCache|UPwoWrite|UPwoValidate), maxResourcesPerBucket); 
    WaveformDataProperty        = new UTL_DIGNH_PR_WAVEFORM_DATA          (UTL_DSP_PR_WAVEFORM_DATA,          (UPDesc)(UPwoWrite|UPwoValidate)); 
    ConnectProperty             = new UTL_DIGNH_PR_CONNECT                (UTL_DSP_PR_CONNECT,                (UPDesc)(UPwoCache|UPwoRead)); 
    DownconversionProperty      = new UTL_DIGNH_PR_DOWNCONVERSION         (UTL_DSP_PR_DOWNCONVERSION,         (UPDesc)(UPwoCache|UPwoRead)); 
    TriggerConnectProperty      = new UTL_DIGNH_PR_TRIGGER_CONNECT        (UTL_DSP_PR_TRIGGER_CONNECT,        (UPDesc)(UPwoCache|UPwoRead)); 
    WaveformProperty            = new UTL_DIGNH_PR_WAVEFORM               (UTL_DSP_PR_WAVEFORM,               (UPDesc)(UPwoCache|UPwoRead|UPwoValidate)); 
    WaveformReadProperty        = new UTL_DIGNH_PR_WAVEFORM_READ          (UTL_DSP_PR_WAVEFORM_READ,          (UPDesc)(UPwoCache|UPwoRead)); 
    WaveformSetupReadProperty   = new UTL_DIGNH_PR_WAVEFORM_SETUP_READ    (UTL_DSP_PR_WAVEFORM_SETUP_READ,    (UPDesc)(UPwoCache|UPwoWrite)); 
    InitializeProperty          = new UTL_DIGNH_PR_INITIALIZE             (UTL_DSP_PR_INITIALIZE,             (UPDesc)(UPwoCache|UPwoRead|UPwoValidate)); 
    StartProperty               = new UTL_DIGNH_PR_START                  (UTL_DSP_PR_START,                  (UPDesc)(UPwoCache|UPwoRead|UPwoValidate), maxResourcesPerBucket);
    PrepareProperty             = new UTL_DIGNH_PR_PREPARE                (UTL_DSP_PR_PREPARE,                (UPDesc)(UPwoCache|UPwoRead), maxBoards);

    ConverterRateProperty       = new UTL_DIGNH_PR_CONVERTER_RATE         (UTL_DSP_PR_CONVERTER_RATE,         (UPDesc)(UPCacheOnly), maxResourcesPerBucket); 
    WaveformIntegerDataProperty = new UTL_DIGNH_PR_WAVEFORM_INTEGER_DATA (UTL_DSP_PR_WAVEFORM_INTEGER_DATA,(UPDesc)(UPwoWrite|UPwoValidate)); 

    // Register singleton properties
    // RegisterProperty (BandRejectFilterProperty);
    RegisterProperty (CarrierProperty);
    RegisterProperty (ConnectProperty);
    RegisterProperty (ConfigurationProperty);
    RegisterProperty (ConnectModeDUTProperty);                 
    //RegisterProperty (ConnectModeCOAX3Property); 	                
    RegisterProperty (ConnectModeIFProperty); 	                

    RegisterProperty (ConnectStateDUTProperty);                
    //RegisterProperty (ConnectStateCOAX3Property);	                

    RegisterProperty (DecimationRatioProperty);
    RegisterProperty (DownconversionProperty);
    RegisterProperty (DownconversionStatusProperty);
    RegisterProperty (DUTImpedanceProperty);
    RegisterProperty (IFProperty);
    RegisterProperty (InitializeProperty);
    RegisterProperty (InvalidMeasureValueProperty);
    RegisterProperty (LoopCountProperty);
    RegisterProperty (LowPrecisionModeProperty);
    RegisterProperty (LowSamplingModeProperty);
    RegisterProperty (OffsetProperty);
    RegisterProperty (OffsetModeProperty);
    RegisterProperty (OverrangeProperty);
    RegisterProperty (TriggerSkewProperty);
    RegisterProperty (PointsProperty);
    RegisterProperty (PrepareProperty);
    RegisterProperty (RangeProperty);
    RegisterProperty (ResolutionProperty);
    RegisterProperty (SampleRateProperty);
    RegisterProperty (StartProperty);
    RegisterProperty (StopProperty);
    RegisterProperty (TimeoutProperty);                     
    RegisterProperty (TriggerConnectProperty);
    RegisterProperty (TriggerDelayProperty);
    RegisterProperty (TriggerTimeOffsetProperty);
    RegisterProperty (TriggerEventStartProperty);                
    RegisterProperty (TriggerSourceStartProperty);               
    RegisterProperty (TriggerStatusStartProperty);
    RegisterProperty (UTPAveragesProperty);
    RegisterProperty (WaitProperty);
    RegisterProperty (WaveformDataProperty);
    RegisterProperty (WaveformProperty);
    RegisterProperty (WaveformReadProperty);
    RegisterProperty (WaveformSetupReadProperty);
    RegisterProperty (WaveformIntegerDataProperty);

 
    // property to store selected pattern name
    SelectedPatternName         = new UTL_DIGNH_PR_SELECTED_PATTERN_NAME  (UTL_DSP_PR_SELECTED_PATTERN_NAME, (UPDesc)(UPCacheOnly|UPwoValidate), maxResourcesPerBucket);
    RegisterProperty (SelectedPatternName);
    RegisterProperty (ConverterRateProperty);

    RegisterProperty(new UTL_DIGNH_PR_DRIVER (UTL_DSP_PR_DRIVER, (UPDesc)(UPwoRead|UPwoValidate))); 

    // Register the GDT instrument for the hardware type
    //RegisterGDTInstrument(new DIGHSB_GDT_Instrument(HWTypeDIGNH    )); 
	
    // Get instance of property manager as file scope pointer
    PropertyMgr = UnisonDriver->GetPropertyManager();

    RfPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf");

    DIGNHIsDiag = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;

	#ifdef TRACE_DIGNH
        printf("TRACE[DIGNH]=> Leaving DIGHSB_DRIVER::Initialize\n");
    #endif
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::InitializeCache()
//--------------------------------------------------------------------------------------------------------------------------
void DIGNH_DRIVER::InitializeCache()
{
    for (int i = 0; i < GetPropertiesNum(); i++)
    {
        if (GetProperty(i))
        {
            GetProperty(i)->InitializeCache();
        }
    }
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::InitializeAllBoards()
//--------------------------------------------------------------------------------------------------------------------------
void DIGNH_DRIVER::InitializeAllBoards()
{
  for( unsigned brick=1, instance = 0; brick<3; brick++,instance+=4){
    unsigned slot=GetNHBrickSlot(brick);
    if(slot != -1){
      for(unsigned chan =1; chan<5; chan++)
	InitializeProperty->InitializeChannel(slot,chan,instance);
    }
  }
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGNH_DRIVER::SetBoardIDs()
//--------------------------------------------------------------------------------------------------------------------------
// This is called by the driver manager need to set OkayToUnload to false in the case of DIGNH boards
// the input value for OkayToUnload is true
void DIGNH_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload) 
{
  std::string me("IN: DIGNH_DRIVER::SetBoardIDs ");
  bool RFNH_DEBUG_PWRUP = false;
  if(getenv("RFNH_DEBUG_PWRUP")) RFNH_DEBUG_PWRUP = true;

  OkayToUnload = true;
  std::string const &systemType(Core::TesterBusIf().getSystemConfiguratorName());
  if (RFNH_DEBUG_PWRUP) logStatus("%s. systemType=%s", me.c_str(), systemType.c_str());

  if (systemType.empty()){
    logStatus("  Tester type empty");
    return; // no tester type found
  }

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_NIGHTHAWK);

  if (OkayToUnload)
  {
    if(RFNH_DEBUG_PWRUP) logStatus("SetBoardIDs: OkayToUnload lets get out" );
      return;
  }

  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable      &instTable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  Core::TesterBus::InstrumentTable::InstrBaseList const &instruments( instTable.getInstruments() );
  Cosmos::BitMask const &nhSlots(instTable.getLabeledSlots(BOARD_NAME_NIGHTHAWK)); // available only after testerBusIf.initBus()
  for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itrInstr(instruments.begin()), iEnd(instruments.end()); itrInstr != iEnd; ++itrInstr)
  {
    Core::InstrumentBase *const instBase( *itrInstr );
    Core::InstrumentId const &instID(instBase->getId());
    if(RFNH_DEBUG_PWRUP) logStatus("     in for loop boardName=%s",instID.getName().c_str());

    std::string const &boardName(instID.getName());
    if (!boardName.compare(BOARD_NAME_NIGHTHAWK))
    {
      int	slot(instBase->getSlotId());
      unsigned short const	PNvariation ( atoi(instID.variationId().c_str()));
      unsigned int const		serial      ( atol( instID.serialNum().c_str() ) );

      std::string const& revision(instID.revisionId());
      char revNum[3] = {'\0', '\0', '\0' };
      strncpy(revNum, revision.c_str(), 2);
      unsigned short const	PNrevision  ( ( (revNum[ 0 ] << 8) & 0xFF00 ) + ( revNum[ 1 ] & 0x00FF ) );

      if(RFNH_DEBUG_PWRUP) logStatus( "     Slot # %3d  : board name %-20s : P/N %-14s : var %3d : rev %-3s / %4X : S/N %8d\n", 
                                      slot, boardName.c_str(), instID.partNum().c_str(), PNvariation, revision.c_str(), PNrevision, serial );
	    
      if (nhSlots[slot])
      {
        if(DIGNHHardware==NULL) DIGNHHardware = new DIGNH_HARDWARE();
        DIGNHHardware->AddHardware(slot);
      }
    }
  }
}

/*******************************************************
 * LoadBBCalfactors
 ********************************************************/
void LoadBBCalfactors(void){

  bool needDefaults=false;
  bool Valid=false;
  unsigned numElements=4;

  std::string err;
  numElements = sizeof(DigBBCalfactors)/sizeof(double);
  double  * BBCalStruct = new double[numElements]();
  for(unsigned brick =DIGNH_BRICK_1; brick <=DIGNH_BRICK_2; brick++){
    if(GetNHBrickSlot(brick) == -1)
      continue;
    char buf[100];
    sprintf(buf,"#%d",brick);
    for( unsigned chan=0; chan<4; chan++){
      for(unsigned gain =DIG_IO::BB_GAIN_16; gain <DIG_IO::BB_MAX_GAIN; gain ++){
	for(unsigned z = DIG_IO::BB_50_OHMS; z < DIG_IO::BB_MAX_Z; z++){
	  RfPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_BB_CAL_TASK, 
													      brick, z, gain, chan,  Valid, numElements,BBCalStruct));
	  if(Valid==false){
	    if(!using_sim && !DIGNHIsDiag){ 
	      err.assign("Unable to load DIGNH BB cal factors for Brick ");
	      err.append(buf);
	      UTL_ReportWarning(err.c_str());
	    }
	    needDefaults=true;
	  }
	  
	  if(NH_STS_ERROR == DIG_IO::StoreBBCalFactors(brick,z,gain,chan, BBCalStruct)){
	    err.assign("Error storing DIGNH BB cal factors for Brick ");
	    err.append(buf);
	    UTL_ReportWarning(err.c_str());
	    needDefaults=true;
	  }
	}
      }
    }
  }
  delete [] BBCalStruct;
  if(needDefaults)
    DIG_IO::LoadDefaultBBCalFactors();

}
/*******************************************************
 * LoadIFCalfactors
 ********************************************************/
void LoadIFCalfactors(void){

  //Get cal IF factor for brick 1
  bool Valid=false;
  unsigned numElements=4;
  unsigned * data=new unsigned [numElements]();

  RfPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_IF_CAL_TASK, 
												     DIGNH_BRICK_1, Valid, numElements,data));

  if(Valid==false){
    if(using_sim || DIGNHIsDiag){ //Driver initializes cal factors to nominal
      delete [] data;
      return;
    }else{
      UTL_ReportWarning("Unable to load DIGNH IF cal factors for Brick #1");
      delete [] data;
      return;
    }
  }

  if(NH_STS_ERROR == DIG_DAC::StoreIfDcNullCalFactors(DIGNH_BRICK_1, data, numElements)){
    UTL_ReportWarning("Error storing DIGNH IF cal factors");
    delete [] data;
    return;
  }

  //See if there is a second brick and load it's IF calfactor

  if(GetNHBrickSlot(DIGNH_BRICK_2) != -1){
    RfPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_IF_CAL_TASK, 
												    DIGNH_BRICK_2, Valid, numElements,data));
    if(Valid==false){
	if(using_sim || DIGNHIsDiag){
		delete [] data;
		return;
	}else
      		UTL_ReportWarning("Unable to load DIGNH IF cal factors for Brick #2");
    }else if(NH_STS_ERROR == DIG_DAC::StoreIfDcNullCalFactors(DIGNH_BRICK_2, data, numElements))
      UTL_ReportFatalError( "Error storing DIGNH IF cal factors for Brick #2"); 
  }
  delete [] data;
  return;
}
//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::ProcessEvent()
//--------------------------------------------------------------------------------------------------------------------------
void DIGNH_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:  
      incLogTestCount();
      break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: 
      {
	//static bool f=true;
	//while(f);  //To attach totalview    
	LoadIFCalfactors();
	LoadBBCalfactors();
	break;
      }
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:  //OnUnload flow finished & Program unloaded   
        InitializeCache();  
        InitializeAllBoards();     
	unsigned slot;
	slot=GetNHBrickSlot(1);
	if(slot !=-1)
	  DIG_ADC::DisableADCOutput(slot);
 	slot=GetNHBrickSlot(2);
	if(slot !=-1)
	  DIG_ADC::DisableADCOutput(slot);
       break;

    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
    case UTL_DRIVER_EVENT_END_OF_TEST: 
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
      break;

    case UTL_DRIVER_EVENT_POST_INITIALIZE:
      /// All drivers have been initialized,
      // i.e. the Initialize method of each driver has been called.
      InitializeCache(); 
      InitializeAllBoards();                                   
      break;
    default:                                                                        
      break;
    }
}

//--------------------------------------------------------------------------------------------------------------------------
// get_dignh_driver_instance()
//--------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dignh_driver_instance()
{
    if (!UnisonDriver)
    {
        UnisonDriver = new DIGNH_DRIVER();
    }
    return UnisonDriver;
}
















