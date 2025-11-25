////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Dighsb.cpp - Implementation file for the DIGHSB Unison physical driver. 
//  Converted to config loaded plugin driver.  SetBoardID no longer used.
//
// There can be at most 24 DIGHSB boards in the system (6 slots * 4 cages).  Each of these boards
// has two distinct physical channels channel 1 and channel 2, thus at most 48 DIGHSB channels.
// Therefore, system wide, there are at most 96 physical DIGHSB channels each of which
// are considered DIGHSB resources.  For each DIGHSB resource, both the input (A/B) and terminal (P/N) must 
// be defined.  These are indicated by the resource name that matches the naming convention shown below.
//
// Parse the resource name to determine the instance "handle" number
// Format is "Slotxxx.DIG_C_IT"
//	C is the physical channel number 1,2
//	I is the input (A or B)
//	T is the terminal (P or N for positive or negative)
//
// instance_offset = 1 (zero or one based, for DSP instruments, it's always 1 based)
//
//	NOTE :
//			After SPR 155537 instance is ALWAYS zero based but channels may be 0 or 1 based.
//
// resource_type_name = DIGHSB;
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Unison Header Files
#include "UnisonDriver.h"
#include "dev/UTLConnectionManager.h"
#include "dighsb.h"
#include "target_name.h"

// StepTech Legacy IDrivers
#include "DigHsb/DigHsb.h"
#include "InitTester.h"

#include "xseries_dighsb/DIGHSBGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

#include <math.h>

//	#define	DEBUG_TIMING
#ifdef	DEBUG_TIMING
#include <sys/time.h>
#endif

// DEFINEs
#define	FOUR_MEGASAMPLES           		4194304
#define	EIGHT_MEGASAMPLES           		8388608
#define SIXTEEN_MEGASAMPLES			16777216


// Macro for SetCache - sets cache for all shared hw resources
#define SET_CACHE_2(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffE );                     \
        for (int ii= 0; ii<2; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
) 

#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCache(firstInstance+ii, Value);     \
    }                                                                                \
) 

#define SET_CACHE_8(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffff8 );                     \
        for (int ii= 0; ii<8; ii++) Property->SetCache(firstInstance+ii, Value);     \
    }                                                                                \
) 

// Macro for SetCacheDirty - sets cache for all shared hw resources
#define SET_CACHE_DIRTY_4(Property, Instance)                                        \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCacheDirty( firstInstance+ii);      \
    }                                                                                \
)


//	#define TRACE_DIGHSB				1               // Define to enable DIGHSB tracing, don't define to disable DIGHSB tracing

// Constants
static const float		MaxSampleRate = 105e6;	// Hz
static const float		MinSampleRate = 763;	// Hz

// File Scope Statics
static StiDigHsb*               LegacyDriver = NULL;    // Ptr to legacy driver
static DIGHSB_DRIVER*           UnisonDriver = NULL;    // Ptr to physical Unison driver
static UTL_PROPERTY_MANAGER*    PropertyMgr = NULL;	// Ptr to property manager
static UTL_WAVEFORM_MANAGER*	WaveformMgr = NULL;     // Ptr to DSP instance of UTL_WAVEFORM_MANAGER
static UTL_DELAY_MANAGER*       DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
static const UnsignedM2D*       MarkerSimData;          // Used between READ and DATA properties for markers
static UTL_RESOURCE_DESCRIPTOR* DighsbResourceDescriptor;

struct StartedHWInfo{
  StartedHWInfo (const UINT& slot, const UINT& channel, const UINT& instance) : Slot(slot), Channel(channel), Instance(instance) {}
  UINT Slot;
  UINT Channel;
  UINT Instance;
}; 

// '==' operator needs to be defined for List operation  move() 
// just checking Slot and Channel is sufficient
bool operator == (StartedHWInfo a, StartedHWInfo b) {
    return (a.Slot == b.Slot) && (a.Channel == b.Channel);
}
 
static std::list<StartedHWInfo>         DighsbStartedList;

// Structure retained between read and subsequent data collection
static const UTL_DSP_WAVEFORM_READ_STRUCT*	MostRecentWaveformReadSettings;
// Simulated overrange flag
static BoolM1D  SimulatedOverrangeFlag;

// used for abus connection management
static unsigned abusConnectionID = 0;

// Helper function to determine if the DIGHSB is being simulated
bool SimulatingDIGHSB()
{
    bool    returnValue = UnisonDriver->GetPropertyManager()->GetSimulation();
    return returnValue;
}

char ConvertInstanceToTerminal(int instance)
{
	int	modulus = instance % 2;
	
	return ((modulus != 1) ? 'P' : 'N');
}

char ConvertInstanceToInput(int instance)
{
	int	modulus = instance % 4;
	
	return ((modulus == 0 || modulus == 1) ? 'A' : 'B');
}

static UTL_PROPERTY_STRING_PM1D* SelectedWaveformsProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_BAND_REJECT_FILTER 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Not used in DIGHSB, just keep value around in cache but ignore otherwise. The cache will retain whatever value the user
// set, but internally it's never used because DIGHSB doesn't support a band reject filter.
// 
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_BAND_REJECT_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_BAND_REJECT_FILTER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (id, description, maxResources, DSP_FILTER_BYPASS) 
    {
        AddConstraint(DSP_FILTER_BYPASS);
        AddConstraint(DSP_FILTER_BAND_REJECT);
    }
};

static UTL_DIGHSB_PR_BAND_REJECT_FILTER* BandRejectFilterProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CARRIER 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// This property is used to cache and provide constraints for the carrier frequency value used in downconversion.  This
// value is written using the UTL_DIGHSB_PR_DOWNCONVERSION structure based property.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CARRIER : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_CARRIER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGHSB_PR_CARRIER* CarrierProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONFIGURATION 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Not used in DIGHSB.  For this instrument, regardless of what user set, the get function should return DSP_DIRECT.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONFIG>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONFIGURATION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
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

static UTL_DIGHSB_PR_CONFIGURATION* ConfigurationProperty = NULL;


//-------------------------------------------------------------------------------
//  UTL_DIGHSB_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------

class UTL_DIGHSB_PR_SELECTED_PATTERN_NAME: public UTL_PROPERTY_STRING_PM1D
{
public:    
    UTL_DIGHSB_PR_SELECTED_PATTERN_NAME (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_STRING_PM1D(propertyId, description, maxResources, "")
        {}
};

static UTL_DIGHSB_PR_SELECTED_PATTERN_NAME* SelectedPatternName = NULL;



//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_DZ
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// ConnectDZ() is no-op api for hsb instrument.  
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_DZ : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_DZ_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_DZ(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_DZ_MODE> (id, description, maxResources, DSP_DZ_LOCAL) 
    {
        AddConstraint(DSP_DZ_LOCAL );
        AddConstraint(DSP_DZ_REMOTE);
    }
};

static UTL_DIGHSB_PR_CONNECT_DZ* ConnectDZProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_DUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect modes allowed by the DIGHSB for the DUT path.  Validates against a set of enumerations.  Note that this list of
// valid modes was determined using Cadence syntax implementation, which is a subset of the instrument's StepTech capabilities.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_DUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
        AddConstraint(DSP_MODE_SE);
        AddConstraint(DSP_MODE_DIFF);
        AddConstraint(DSP_MODE_DIFF_AC);
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_DUT* ConnectModeDUTProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_COAX1
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATION
//
// Connect modes allowed by the DIGHSB for the COAX1 path.  The property isn't validated because the mode is irrelevant when
// the path is set to COAX1.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_COAX1(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_COAX1* ConnectModeCOAX1Property = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_COAX2
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATION
//
// Connect modes allowed by the DIGHSB for the COAX2 path.  The property isn't validated because the mode is irrelevant when
// the path is set to COAX2.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_COAX2(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_COAX2* ConnectModeCOAX2Property = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_COAX3
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATION
//
// Connect modes allowed by the DIGHSB for the COAX3 path.  The property isn't validated because the mode is irrelevant when
// the path is set to COAX3.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_COAX3 : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_COAX3(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_COAX3* ConnectModeCOAX3Property = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_ABUS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect modes allowed by the DIGHSB for the ABUS path.  Validates against a set of enumerations.  Note that this list of
// valid modes was determined using Cadence syntax implementation, which is a subset of the instrument's StepTech capabilities.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_ABUS : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_ABUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
        AddConstraint(DSP_MODE_SE);
        AddConstraint(DSP_MODE_DIFF);
        AddConstraint(DSP_MODE_DIFF_AC);
        AddConstraint(DSP_MODE_SE_SHORTED);
        AddConstraint(DSP_MODE_DIFF_SHORTED);
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_ABUS* ConnectModeABUSProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_MODE_DUT_ABUS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect modes allowed by the DIGHSB for the DUT_ABUS path. Validates against a set of enumerations.  Note that this list of
// valid modes was determined using Cadence syntax implementation, which is a subset of the instrument's StepTech capabilities.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_MODE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_MODE_DUT_ABUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE> (id, description, maxResources, DSP_MODE_SE) 
    {
        AddConstraint(DSP_MODE_SE);
        AddConstraint(DSP_MODE_DIFF);
        AddConstraint(DSP_MODE_SE_SHORTED);
        AddConstraint(DSP_MODE_DIFF_SHORTED);
    }
};

static UTL_DIGHSB_PR_CONNECT_MODE_DUT_ABUS* ConnectModeDUT_ABUSProperty = NULL;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_DUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the DUT path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_DUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_DUT* ConnectStateDUTProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_COAX1
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the COAX1 path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_COAX1(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_COAX1* ConnectStateCOAX1Property = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_COAX2
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the COAX2 path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_COAX2 : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_COAX2(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_COAX2* ConnectStateCOAX2Property = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_COAX3
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the COAX3 path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_COAX3 : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_COAX3(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_COAX3* ConnectStateCOAX3Property = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_ABUS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the ABUS path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_ABUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_ABUS* ConnectStateABUSProperty = NULL;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
// GJW 12-09-2009 - Changes for new analog bus syntax 
// This code commented out due to handling of analog bus commands elsewhere
//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT_STATE_DUT_ABUS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Connect states allowed by the DIGHSB for the DUT_ABUS path.  Validates against a set of enumerations. 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT_STATE_DUT_ABUS : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT_STATE_DUT_ABUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_CONNECT_STATE_DUT_ABUS* ConnectStateDUT_ABUSProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DIVIDER_VALUE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Divider value is only used for GDT purposes.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_DIVIDER_VALUE : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_DIVIDER_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

    // Reads divider value directly from the instrument into the cache for property
    void Read(const utl_IPinML& pins, UnsignedM1D& dividerValue)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_DIVIDER_VALUE::Read\n");
#endif

        utl_IPinMLIter          iter;
        utl_IRWUnsignedM1DIter  valueIter(dividerValue, iter);
    
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                slot     = (*iter).GetBoardSlot();
            UINT                channel  = (*iter).GetBoardChannel();
			int                 instance = (*iter).GetInstance();
            StiDigHsbBoard*     board    = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow   = board->GetShadowPtr();

            (*valueIter) = shadow->GetDivVal(channel);
	    SetCache(instance, shadow->GetDivVal(channel));

	    //printf("UTL_DIGHSB_PR_DIVIDER_VALUE::Read() [%02d][%02d] PointClockDivider: %u\n", 
	    //slot, channel, shadow->GetDivVal(channel));
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_DIVIDER_VALUE::Read\n");
#endif
    }
};

static UTL_DIGHSB_PR_DIVIDER_VALUE* DividerValueProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DECIMATION_RATIO
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_DECIMATION_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_DECIMATION_RATIO(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

    // Reads decimation ratio directly from the instrument into the cache for property
    void Read(const utl_IPinML& pins, UnsignedM1D& decimation)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_DECIMATION_RATIO::Read\n");
#endif

        utl_IPinMLIter          iter;
        utl_IRWUnsignedM1DIter  valueIter(decimation, iter);
    
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                slot     = (*iter).GetBoardSlot();
            UINT                channel  = (*iter).GetBoardChannel();
			int                 instance = (*iter).GetInstance();
            StiDigHsbBoard*     board    = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow   = board->GetShadowPtr();

            (*valueIter) = (shadow->GetDecimationRatio(channel)) ? shadow->GetDecimationRatio(channel) : 1;

	    // cache
	    SetCache(instance, (*valueIter));
	    DividerValueProperty->SetCache(instance, shadow->GetDivVal(channel));

	    //printf("UTL_DIGHSB_PR_DECIMATION_RATIO::Read() [%02d][%02d] DecimationRatio: %u\n", slot, channel, (*valueIter));
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_DECIMATION_RATIO::Read\n");
#endif
    }
};

static UTL_DIGHSB_PR_DECIMATION_RATIO* DecimationRatioProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_VCO_DIVIDER_VALUE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Divider value is only used for determining necessary settling time; no user API
// This property updated in Prepare()
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_VCO_DIVIDER_VALUE : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_VCO_DIVIDER_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 0)
    {
    }
};

static UTL_DIGHSB_PR_VCO_DIVIDER_VALUE* VcoDividerValueProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DOWNCONVERSION_STATUS 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// Set by the UTL_DIGHSB_PR_ENABLE_DOWNCONVERSION property.  No need for validation as this is a boolean value.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_DOWNCONVERSION_STATUS : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_DOWNCONVERSION_STATUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGHSB_PR_DOWNCONVERSION_STATUS* DownconversionStatusProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SYNCHRONIZE_DDC
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WRITE_ONLY
//
// Set by the UTL_DIGHSB_PR_ENABLE_DOWNCONVERSION property.  No need for validation as this is a boolean value.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SYNCHRONIZE_DDC : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_SYNCHRONIZE_DDC(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

#if 0
    void Write(const utl_IPinML& pins, const BoolM1D& synchronizeDDC)
    {
        utl_IPinMLIter iter;
	//utl_IRWBoolM1DIter viter (synchronizeDDC, iter);
	for (iter = pins.Begin(); !iter.End(); iter++)
	{
	  UINT slot     = (*iter).GetBoardSlot();
	  UINT pinIndex = (*iter).GetPinIndex();
	  SITE site     = (*iter).GetSite();

	  if ( synchronizeDDC[site][pinIndex] )
	  {
	      LegacyDriver->EnableSynchronizeDDC_LO(slot);
	  }
	  else 
	  {
	      LegacyDriver->ResetDDC_LO(slot);
	  }
	}
    }
#endif

};
static UTL_DIGHSB_PR_SYNCHRONIZE_DDC* SynchronizeDDCProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_ENABLE_UTP_SYNC
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WRITE_ONLY
//
// Set by the UTL_DIGHSB_PR_ENABLE_UTP_SYNC property.  No need for validation as this is a boolean value.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_ENABLE_UTP_SYNC : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_ENABLE_UTP_SYNC(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

#if 0
    void Write(const utl_IPinML& pins, const BoolM1D& enableUTPSync)
    {
        utl_IPinMLIter iter;
	//utl_IRWBoolM1DIter viter (enableUTPSync, iter);
	for (iter = pins.Begin(); !iter.End(); iter++)
	{
  	    UINT slot    = (*iter).GetBoardSlot();
	    UINT channel = (*iter).GetBoardChannel();
	    UINT pinIndex = (*iter).GetPinIndex();
	    SITE site     = (*iter).GetSite();

	    if ( enableUTPSync[site][pinIndex] )
	    {
	        unsigned int delayCount = 0;
	        LegacyDriver->ClockPerUTPSync(slot, channel, delayCount);
	    }
	    else 
	    {
	        LegacyDriver->DisableUTPSync(slot, channel);
	    }
	}
    }
#endif

};
static UTL_DIGHSB_PR_ENABLE_UTP_SYNC* EnableUTPSyncProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DUT_IMPEDANCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Not used in DIGHSB, just keep value around in cache but ignore otherwise.  The cache will simply return what the user
// had set in this call, but it's never used.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_DUT_IMPEDANCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 50.0) 
    {
    }
};

static UTL_DIGHSB_PR_DUT_IMPEDANCE* DUTImpedanceProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_FILTER
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Used only for providing validation. Only BYPASS and LOW_PASS are valid for DIGHSB hardware, but the others are accepted. 
//
// Users call SetFilter() in the generic driver to specify the filter type, but the value is only written to hardware 
// by the UTL_DSP_PR_PREPARE property.  The hardware will take the filter frequency specified by user and resolve it to one
// of the discrete filter choices available in the DIGHSB.  The UTL_DSP_PR_WAVEFORM_SETUP_READ property, will return this
// resolved value to the user.
//
// NOTE: Although the DIGHSB physical driver accepts any enumeration, only BYPASS and LOW_PASS are used.  If the filter 
// setting isn't BYPASS, then it's assumed to be LOW_PASS.
// 
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_FILTER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (id, description, maxResources, DSP_FILTER_BYPASS) 
    {
        AddConstraint(DSP_FILTER_BYPASS);
        AddConstraint(DSP_FILTER_LOW_PASS);
        AddConstraint(DSP_FILTER_BANDPASS);     // Not applicable, but doesn't generate fault
        AddConstraint(DSP_FILTER_NOISE);        // Not applicable, but doesn't generate fault
        AddConstraint(DSP_FILTER_BAND_REJECT);  // Not applicable, but doesn't generate fault
    }
};

static UTL_DIGHSB_PR_FILTER* FilterProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_FILTER_FREQUENCY
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Used only for providing constraints between 0 and 40 MHz.  Do we really need this if hardware resolves to proper filter
// selection regardless of what is passed?
//
// Users call SetFilter() in the generic driver to specify the filter frequency, but the value is only written to hardware 
// by the UTL_DSP_PR_PREPARE property, which in turn will call GetConstraints().  The hardware value is subsequently read by 
// the GetFilterFrequency() statement in the generic driver which uses the UTL_DSP_PR_WAVEFORM_SETUP_READ property, task set 
// to UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK.
// 
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_FILTER_FREQUENCY(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    void GetConstraints(double& min, double& max) const
    {
        // highest filter setting for dighsb is 40MHz.
        // any frequency > 40MHz will set filter to BYPASS mode

        min = 0.0;
        max = 1.0e9;          
    }
};

static UTL_DIGHSB_PR_FILTER_FREQUENCY* FilterFrequencyProperty = NULL;




//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONVERTER_RATE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONVERTER_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONVERTER_RATE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGHSB_PR_CONVERTER_RATE* ConverterRateProperty = NULL;



//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_FUNCTION
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
//
// Not used in DIGHSB, just keep value around in cache but ignore otherwise
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_FUNCTION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FUNCTION>
{
public:

    // Constructor
    UTL_DIGHSB_PR_FUNCTION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FUNCTION> (id, description, maxResources, DSP_FUNCTION_AC) 
    {
        AddConstraint(DSP_FUNCTION_AC);
        AddConstraint(DSP_FUNCTION_DC);
    }
};

static UTL_DIGHSB_PR_FUNCTION* FunctionProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_IF 
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// This property is used to cache and provide constraints for the intermediate frequency value used in downconversion.  This
// value is written using the UTL_DIGHSB_PR_DOWNCONVERSION structure based property.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_IF : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_IF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGHSB_PR_IF*  IFProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_INVALID_MEASURE_VALUE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the "invalid measure value" used to indicate "invalid" data.  It's only cached and doesn't need validation.  This 
// value is not written to DIGHSB hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_INVALID_MEASURE_VALUE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_INVALID_MEASURE_VALUE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, UTL_FAIL_VALUE)
    {
    }
};

static UTL_DIGHSB_PR_INVALID_MEASURE_VALUE* InvalidMeasureValueProperty = NULL;


//-------------------------------------------------------------------------------------------------------------------------- 
// UTL_DIGHSB_PR_LOOP_COUNT 
// ATOMIC PROPERTY 
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE 
//  
// Defines the loop count for a waveform.  Users call SetLoopCount() in the generic driver to specify how many loops will be  
// performed for a waveform as the DIGHSB provides the ability to capture a sample set multiple times (loops). This setting  
// is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn will call the GetConstraints() of this property.   
// The hardware setting is subsequently read by the GetLoopCount() statement in the generic driver which reads the cached value  
// for this setting. 
//-------------------------------------------------------------------------------------------------------------------------- 
class UTL_DIGHSB_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D 
{ 
public: 
 
    // Constructor 
    UTL_DIGHSB_PR_LOOP_COUNT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1)  
    { 
    } 
}; 
 
static UTL_DIGHSB_PR_LOOP_COUNT* LoopCountProperty = NULL; 
 

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_LOW_PRECISION_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the low precision mode of the DIGHSB.  This value is cached for later use writing to hardware.  No validation 
// needed for bool.  This value is written to hardware during the definition or reading of a waveform.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_LOW_PRECISION_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_LOW_PRECISION_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGHSB_PR_LOW_PRECISION_MODE* LowPrecisionModeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_LOW_SAMPLING_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the low sampling mode of the DIGHSB.  This value is written to cache only.  However, it will be transmitted to
// hardware on ReadWaveform() or DefineWaveform() statements. No validation needed for bool.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_LOW_SAMPLING_MODE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_LOW_SAMPLING_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGHSB_PR_LOW_SAMPLING_MODE* LowSamplingModeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_MARKER_DATA
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines marker data that is read from the instrument.  Data isn't cached and validation not pertinent.  Marker data always
// corresponds to the last waveform read.  That waveform is indicated by the "MostRecentWaveformReadSettings" structure which
// is required by the ReadWaveform statement.  Marker data comes from DIGHSB as an array of up to 512 addresses each of which
// represents a single event recorded at a point in the waveform just read.  We will convert this "compressed" approach to an
// "uncompressed" data array as would be natively generated in the DIGHR instrument.  This data array will have a 1 bit set
// for each marker address returned by the DIGHSB legacy driver.  If there were more than one marker allowed, then each marker
// would have it's own bit to represent a marker event.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_MARKER_DATA : public UTL_PROPERTY_UNSIGNED_PM2D
{
public:

    // Constructor
    UTL_DIGHSB_PR_MARKER_DATA(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_UNSIGNED_PM2D (id, description) 
    {
    }

    // Reads marker data from the instrument
    void Read(const utl_IPinML& pins, UnsignedM2D& data)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_MARKER_DATA::Read\n");
#endif
		
        // Either turn around simulation data when simulating or read from hardware when real tester is in use.
        if (SimulatingDIGHSB())
        {
            // Make sure that have a valid pointer to simulated data that should have been set by the UTL_DIGHSB_PR_MARKER 
            // property with a UTL_DSP_MARKER_READ_TASK specified.  All of this should be done in the generic driver's
            // ReadMarkers() API.
            if (MarkerSimData != NULL)
            {
                data = *MarkerSimData;
                MarkerSimData = NULL;
            }
            else
            {
                UTL_ReportError(UTL_ERR_INTERNAL, "Null simulated marker data pointer", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
        }
        else
        {
            // Create an uncompressed marker data array from the marker addresses returned by the DIGHSB legacy driver.
            utl_IPinMLIter iter;
            for (iter = pins.Begin(); !iter.End(); iter++)
            {
                UINT 		slot = (*iter).GetBoardSlot();
                UINT 		channel = (*iter).GetBoardChannel();
                int     	instance = (*iter).GetInstance();
                int         pinIndex = (*iter).GetPinIndex();
                SITE     	site = (*iter).GetSite();
			    STISTATUS 	status;
                USHORT      markerCount = 0;
                ULONG       markerAddresses[512];

			    // Get marker count from legacy driver.
			    status = LegacyDriver->ReadMarkerCount(slot, channel, &markerCount);
                if (status == STISTATUS_OK) 
                {
            		// Check to ensure that the data is sized appropriately for each of the active sites
                	if (data[site][pinIndex].GetSize() >= markerCount)
                	{
			            status = LegacyDriver->ReadMarkers(slot, channel, markerAddresses);
    	                if (status == STISTATUS_OK) 
        	            {
            	            // Create the uncompressed data for markers using the addresses returned from legacy driver.  For each address
                	        // returned, set bit zero of the  value in the data return array to a 1 to signify that marker 1 event was 
                    	    // captured for that marker location in the waveform (other instruments allow multiple markers/bits).
                        	for (USHORT i=0; i<markerCount; i++)
	                        {
    	                        ULONG   address = markerAddresses[i];
        	                    data[site][pinIndex][address] = 1;
            	            }
                	    }
                    	else
 	                   	{
    	                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadMarkers in legacy driver failed", 
        	                    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
            	        }
               		}
					else
					{
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Data variable not large enough to hold marker data", 
                            *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
					}
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadMarkerCount in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_MARKER_DATA::Read\n");
#endif
    }
};

static UTL_DIGHSB_PR_MARKER_DATA* MarkerDataProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_MARKER_STATE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines whether a marker is turned on or off.  Cached, but doesn't need validation since it's a simple bool value.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_MARKER_STATE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_MARKER_STATE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }
};

static UTL_DIGHSB_PR_MARKER_STATE* MarkerStateProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_OFFSET
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the offset voltage.  Constraints are between -5V and +5V.  Users call SetOffset() in the generic driver to
// specify the offset voltage, but the value is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn 
// will call GetConstraints().  The hardware value is subsequently read by the GetOffset() statement in the generic driver 
// which will utilize this UTL_DIGHSB_PR_OFFSET property if the pin was prepared, else it will simply return the value from 
// the Waveform instance in the generic driver.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_OFFSET;
static UTL_DIGHSB_PR_OFFSET* OffsetProperty = NULL;

class UTL_DIGHSB_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_OFFSET(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    // Constraints for the offset
    void GetConstraints(double& min, double& max) const
    {
        min = -5.0;
        max = 5.0;
    }
	
    bool SetOffset(UINT slot, UINT channel, UINT instance, float offsetValue)
    {
	bool success = true;

	//printf("SetOffset : ");

	if (!OffsetProperty->IsRedundant(instance, offsetValue))
	{

	    //printf("called LegacyDriver->SetOffsetVoltage (%d, %d, %f)", slot, channel, offsetValue);
	    if ( STISTATUS_OK == LegacyDriver->SetOffsetVoltage(slot, channel, offsetValue) )
	    {
		    SET_CACHE_4(OffsetProperty, instance, offsetValue);
	    }
	    else
	    {
		success = false;
	    }
	}
	
        //StiDigHsbBoard*  board  = LegacyDriver->GetBoard (slot);
        //StiDigHsbShadow* shadow = board->GetShadowPtr();
	//float            hwOffsetVal = shadow->GetOffsetDac(channel);
	//printf("  [%f]\n", hwOffsetVal);

	return success;
    }
	
    // Writes the offset value to hardware
    void Write(const utl_IPinML& pins, const FloatM1D& offset)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_OFFSET::Write\n");
#endif

        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    slot = (*iter).GetBoardSlot();
            UINT    channel = (*iter).GetBoardChannel();
            int     pinIndex = (*iter).GetPinIndex();
            SITE    site = (*iter).GetSite();
            int     instance = (*iter).GetInstance();
            float   offsetValue = offset[site][pinIndex];
                        
            if (!OffsetProperty->IsRedundant(instance, offsetValue))
            {
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB]=> Writing offset value of %f to legacy hardware for slot %d, channel %d\n", offsetValue, slot, channel);
#endif
		if (!SetOffset(slot, channel, instance, offsetValue))
		{
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetOffsetVoltage in legacy driver failed", 
                                    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }
};

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_OFFSET_MODE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_READ
// 
// Defines the offset mode.  Constraints are composed of a set of enumerations.  Value is written to hardware and cached.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_OFFSET_MODE;
static UTL_DIGHSB_PR_OFFSET_MODE*	OffsetModeProperty = NULL;

class UTL_DIGHSB_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_OFFSET_MODE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE> (id, description, maxResources, DSP_OFFSET_GROUND) 
    {
        AddConstraint(DSP_OFFSET_GROUND);
        AddConstraint(DSP_OFFSET_DUT);
        AddConstraint(DSP_OFFSET_INTERNAL);
        AddConstraint(DSP_OFFSET_NONE); 
    }

    bool SetOffsetMode(UINT slot, UINT channel, UINT instance, DSP_OFFSET_MODE modeEnum)
    {
#ifdef	DEBUG_TIMING
		struct	timeval	tStart;
		struct	timeval	tEnd;
		gettimeofday( &tStart, NULL );
#endif
	bool success = true;
            DIGHSB_OFFSET_TYPE  type;

	//printf("SetOffsetMode : ");

            char                input = (((instance >> 1) % 2) == 1) ? 'B' : 'A';

                // Convert DspOffsetMode to DIGHSB_OFFSET_TYPE for legacy driver
                switch (modeEnum)
                {
                case DSP_OFFSET_DUT:        // DUT A or B
                    type = (input == 'A') ? DIGHSB_OFFSET_DUT_A : DIGHSB_OFFSET_DUT_B;
                    break;
                case DSP_OFFSET_INTERNAL:   // DAC
                    type = DIGHSB_OFFSET_DAC;
                    break;
                case DSP_OFFSET_GROUND:     // Ground
                    type = DIGHSB_OFFSET_GND;
                    break;
                case DSP_OFFSET_NONE:     // NONE
                default: 
		    type = DIGHSB_OFFSET_NONE;
                }

#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> Calling LegacyDriver->SetOffsetReference(%d, %d, %d)\n", slot, channel, type);
#endif
	    //printf("calling LegacyDriver->SetOffsetReference(%d, %d, %d)", slot, channel, type);

                // Write to hardware and cache
	    if (STISTATUS_OK == LegacyDriver->SetOffsetReference(slot, channel, type))
                {
		    SET_CACHE_4(OffsetModeProperty, instance, modeEnum);
                }
                else
                {
		success = false;
	    }

        //StiDigHsbBoard*  board  = LegacyDriver->GetBoard (slot);
        //StiDigHsbShadow* shadow = board->GetShadowPtr();
	//DIGHSB_OFFSET_TYPE hwOffsetMode = shadow->GetReference(channel);
	//printf("   [%d]\n", hwOffsetMode);
#ifdef	DEBUG_TIMING
		gettimeofday( &tEnd, NULL );
		printf( "\t #######  SetOffsetMode Instance %4d : slot %3d channel %4d :: Time = %12.8f ms\n", 
			instance, slot, channel, (tEnd.tv_sec - tStart.tv_sec) * 1.e3 + (tEnd.tv_usec - tStart.tv_usec) * 1.e-3 );
#endif
	return success;
    }

    // Writes the offset mode (reference) to hardware
    void Write(const utl_IPinML& pins, const DSPOffsetModeM1D& mode)
    {
        #ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_OFFSET_MODE::Write\n");
        #endif

        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                slot = (*iter).GetBoardSlot();
            UINT        		channel = (*iter).GetBoardChannel();
            int                 pinIndex = (*iter).GetPinIndex();
            SITE                site = (*iter).GetSite();
            int                 instance = (*iter).GetInstance();
            DSP_OFFSET_MODE     modeEnum = mode[site][pinIndex];

			// If not redundant, then write to legacy driver and save to cache
            if (!OffsetModeProperty->IsRedundant(instance, modeEnum))
			{
	    if (!SetOffsetMode(slot, channel, instance, modeEnum))
	    {
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB]=> Writing offset mode of %d to legacy hardware for slot %d, channel %d\n", modeEnum, slot, channel);
#endif
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetOffsetReference in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
		}

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_OFFSET_MODE::Write\n");
#endif
    }
};

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_OVERRANGE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE
// 
// Reads the overrange flag from hardware.  It isn't set by users, just read back from hardware so cache isn't needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_OVERRANGE : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_OVERRANGE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

    // Reads overrange flag for passed pins
    void Read(const utl_IPinML& pins, BoolM1D& overrangeFlag)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_OVERRANGE::Read\n");
#endif

        utl_IPinMLIter      iter;
        utl_IRWBoolM1DIter  valueIter(overrangeFlag, iter);
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            if (SimulatingDIGHSB())
            {
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> Reading simulated overrange flag\n");
#endif

                int             pinIndex = (*iter).GetPinIndex();
                SITE            site = (*iter).GetSite();
                
                (*valueIter) = SimulatedOverrangeFlag[site][pinIndex];
            }
            else
            {
                UINT slot = (*iter).GetBoardSlot();
                UINT channel = (*iter).GetBoardChannel();

                (*valueIter) = LegacyDriver->GetOverRangeFlag(slot, channel);
            }
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_OVERRANGE::Read\n");
#endif
    }
};

static UTL_DIGHSB_PR_OVERRANGE* OverrangeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_STATUS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE
// 
// Reads the channel status from hardware.  It isn't set by users, just read back from hardware so cache isn't needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------

class UTL_DIGHSB_PR_STATUS : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_STATUS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D(id, description, maxResources, "Idle") 
    {
    }

    // Reads channel status for passed pins
    void Read(const utl_IPinML& pins, StringM1D& statusVal)
    {
        utl_IPinMLIter      iter;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
			int     pinIndex = (*iter).GetPinIndex();
			SITE    site 	 = (*iter).GetSite();
			UINT 	slot 	 = (*iter).GetBoardSlot();
			UINT 	channel  = (*iter).GetBoardChannel();

			StiDigHsbBoard*  board  = LegacyDriver->GetBoard (slot);
			StiDigHsbShadow* shadow = board->GetShadowPtr();

			//	only use status associated with DIGHSB new FW
			//	old FW is likely not supported under Unison
			//
			int	status = shadow->GetChannel( channel ).state;
			switch( status )
			{
				case 0 :
					statusVal[ site ][ pinIndex ]  = "  IDLE";
					break;
				case 1 :
					statusVal[ site ][ pinIndex ]  = "  SSTEP";
					break;
				case 2 :
					statusVal[ site ][ pinIndex ]  = "  ARMED";
					break;
				case 3 :
					statusVal[ site ][ pinIndex ]  = "  RUNNING";
					break;
				case 4 :
					statusVal[ site ][ pinIndex ]  = "  STOP";
					break;
				case 5 :
					statusVal[ site ][ pinIndex ]  = "  WAIT";
					break;
				case 6 :
					statusVal[ site ][ pinIndex ]  = "  SSTEP_ARM";
					break;
				case 7 :
					statusVal[ site ][ pinIndex ]  = "  MEM_FILL";
					break;
				default:
					statusVal[ site ][ pinIndex ]  = "  ** ERROR";
					break;
			}
        }
    }
};

static UTL_DIGHSB_PR_STATUS* StatusProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_POINTS
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the number of points allowed in a waveform.  Users call SetPoints() in the generic driver for a particular waveform
// to specify the number of points in that waveform, but the value is only written to hardware during execution of the Prepare 
// statement, which in turn will call GetConstraints().  When a user calls the GetPoints() statement in the generic driver,
// that statement will utilize this UTL_DIGHSB_PR_POINTS property if the pin was prepared, else it will simply return the value 
// from the Waveform instance in the generic driver.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_POINTS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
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

static UTL_DIGHSB_PR_POINTS* PointsProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_RANGE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE
// 
// Defines the voltage range.  Constraints are between -5V and +5V.  Users call SetRange() in the generic driver to
// specify the voltage range, but the value is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn 
// will call GetConstraints().  The hardware value is subsequently read by the GetRange() statement in the generic 
// driver which uses the UTL_DSP_PR_WAVEFORM_SETUP_READ property, task set to UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK.
//
// NOTE: This property has cache, but it's only used for redundancy checking, not for reflecting values in hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_RANGE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    // Constraints are between -5v and +5V unless the coax input is connected, in which case, the maximum is preset to 1/2V.
    void GetConstraints(double& min, double& max) const
    {
        min = -5.0;
        max = 5.0;
    }
};

static UTL_DIGHSB_PR_RANGE* RangeProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_RESOLUTION
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the resolution.  For this instrument, only valid setting is DSP_RESOLUTION_HS.  Other DSPResolution enumerated 
// values will be accepted, but ignored and won't generate faults. The cache will always return whatever the user had set
// even though only DSP_RESOLUTION_HS is used.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_RESOLUTION : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_RESOLUTION>
{
public:

    // Constructor
    UTL_DIGHSB_PR_RESOLUTION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_RESOLUTION> (id, description, maxResources, UTL::DSP_RESOLUTION_HS) 
    {
        AddConstraint(DSP_RESOLUTION_HR);
        AddConstraint(DSP_RESOLUTION_HS);
    }
};

static UTL_DIGHSB_PR_RESOLUTION* ResolutionProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the sample clock reference.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and has only one valid 
// setting for the DIGHSB: DSP_CLOCK_REF_AUTO.  
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF>
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF> (id, description, maxResources, DSP_CLOCK_REF_AUTO) 
    {
        AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

static UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE* SampleClockReferenceProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the SyncRef string used for sample clock.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and must
// be constrained to a valid set of SyncRef values for the pins it is being used on.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF* SampleClockReferenceSyncrefProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the sample clock source.  This value is written by the UTL_DSP_PR_SAMPLE_CLOCK property and validates against a 
// set of enumerations.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE> (id, description, maxResources, DSP_CLOCK_INTERNAL) 
    {
        AddConstraint(DSP_CLOCK_INTERNAL);
        //        AddConstraint(DSP_CLOCK_DUT);
        //        AddConstraint(DSP_CLOCK_EXTERNAL);
        //        AddConstraint(DSP_CLOCK_SYNCBUS);
    }
};

static UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE* SampleClockSourceProperty = NULL;



//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DIGITAL_FILTER
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Cache for Digital Filter Cutoff Frequency  =  rate at the end of decimation stage * 0.44
//                                            =  adc rate / decimation ratio * 0.44
// 
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------

class UTL_DIGHSB_PR_DIGITAL_FILTER : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_DIGITAL_FILTER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D(id, description, maxResources, DBL_MAX) 
    {
    }
};

static UTL_DIGHSB_PR_DIGITAL_FILTER* DigitalFilterProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLE_RATE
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
class UTL_DIGHSB_PR_SAMPLE_RATE;
static UTL_DIGHSB_PR_SAMPLE_RATE* SampleRateProperty = NULL;

class UTL_DIGHSB_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLE_RATE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
	mini = MinSampleRate;  // 763 Hz
	maxi = MaxSampleRate;  // 105e6 Hz  (52.5e6 for downconversion)
    }
        
    // Validate the sample rate.  We can't just override GetConstraints() since the validation depends on other setup. 
    // If no downconversion is used, then the maximum sample rate is 52.5 MHz, otherwise it is the instrument's upper limit 
    // which is 105 MHz.
    bool Validate(const utl_IPinML& pins, const FloatM1D& sampleRate)
    {
        utl_IPinMLIter          iter;
        utl_IRFloatM1DIter  valueIter(sampleRate, iter);
        
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            float       min, max;
            int         instance = (*iter).GetInstance();
            
            if (DownconversionStatusProperty->GetCache(instance))
            {
                min = MinSampleRate;
                max = MaxSampleRate/2.0;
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

    // Sets the effective sample rate.
    // NOTE: We need to also set the clock source here, but we'll simply use the existing value from legacy driver's shadow.
    bool PrepareSampleRate(const UINT slot, const UINT channel, const UINT instance, double sampleRate, UINT decimationRatio )
    {
        // Set the sample rate (use the currently selected clock from legacy driver shadow memory)

        StiDigHsbBoard*  board  = LegacyDriver->GetBoard (slot);
        StiDigHsbShadow* shadow = board->GetShadowPtr();

        if ( LowSamplingModeProperty->GetCache(instance) )
		{
			decimationRatio = 1;
		}
		STISTATUS status;
		double 	clockRate = sampleRate * decimationRatio;
		if ( (decimationRatio > 1) && (clockRate >= 50.0e6) && (clockRate <= 105.0e6) )
		{
			status = LegacyDriver->SetClock(slot, shadow->GetSelectedClock(), clockRate);
			if (status == STISTATUS_OK)
			{
				status = LegacyDriver->SetDecimationRatio( slot, channel, decimationRatio );
			}
		}
		else
		{
			status = LegacyDriver->SetSampleRate(slot, shadow->GetSelectedClock(), sampleRate );
		}
		if (status == STISTATUS_OK)
		{
#ifdef TRACE_DIGHSB
			printf("TRACE[DIGHSB]=> Writing sample rate value of %f to legacy hardware for slot %d\n", sampleRate, slot);
#endif
			SET_CACHE_8(SampleRateProperty, 		instance, sampleRate);
			SET_CACHE_8(ConverterRateProperty,  	instance, shadow->GetClockFreq());
			SET_CACHE_4(DecimationRatioProperty, 	instance, shadow->GetDecimationRatio(channel));
			SET_CACHE_4(DividerValueProperty,  		instance, shadow->GetDivVal(channel));
			return true;
		}
		else
		{
			UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetSampleRate in legacy driver failed", 
                                UTL_VOID, NO_SITES, "Slot", IntS(slot), __FILE__, __LINE__);
		}
        return false;
    }

    void Write (const utl_IPinML& pins, const FloatM1D &value)
    {
        utl_IPinMLIter     ipin;
		utl_IRFloatM1DIter iSampleRate(value, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
			int hwType = (*ipin).GetHardwareType();

			// set sample rate iff dighsb
			if ( (hwType == UnisonDriver->HWTypeDIGHSB) || (hwType == UnisonDriver->HWTypeDIGHSB_BL3) )
			{
				UINT slot     	= (*ipin).GetBoardSlot();
				UINT channel  	= (*ipin).GetBoardChannel();
				UINT instance 	= (*ipin).GetInstance();

				if ( !SampleRateProperty->IsRedundant(instance, *iSampleRate) )
				{
					unsigned 	ratio = DecimationRatioProperty->GetCache( instance );
					PrepareSampleRate(slot, channel, instance, *iSampleRate, ratio);

					StiDigHsbBoard*     board      = LegacyDriver->GetBoard(slot);
					StiDigHsbShadow*    shadow     = board->GetShadowPtr();

					// if vcodivider has changed add 20msec for delay for PLL to settle
					unsigned int vcoDivider = shadow->GetVcoDivider();
					if ( !VcoDividerValueProperty->IsRedundant(instance, vcoDivider) )
					{
						DelayManager->QueueSystemDelay   (20.0e-3);
						SET_CACHE_8(VcoDividerValueProperty, instance, vcoDivider);
					}
					else
					{
						DelayManager->QueueSystemDelay   (1.0e-3);
					}
				}
			}
		}
    }

};

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLES_PER_POINT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
//
// Number of samples per point.  Any value accepted, but this is always one internally to the DIGHSB.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SAMPLES_PER_POINT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLES_PER_POINT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D(id, description, maxResources, 1) 
    {
    }
};

static UTL_DIGHSB_PR_SAMPLES_PER_POINT* SamplesPerPointProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_STOP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Stops the digitizer from running.  The value is superfluous and isn't cached.  What the UTL_DIGHSB_PR_STOP property really 
// uses is the Write() method to send a signal to stop the hardware.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
public:   

    // Constructor
    UTL_DIGHSB_PR_STOP (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Writes simply stops the digitizer hardware from running 
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
  	{
        utl_IPinMLIter iter;
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            UINT slot = (*iter).GetBoardSlot();
            UINT channel = (*iter).GetBoardChannel();

            STISTATUS status = LegacyDriver->Stop(slot, channel);
            if (status != STISTATUS_OK)
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Stop in legacy driver failed", 
                    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
            }
        }
    }
};

static UTL_DIGHSB_PR_STOP* StopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TIMEOUT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Sets the timeout value that is used when waiting on digitizing.  This is cached and doesn't reside in hardware.  Therefore,
// no read or write methods needed.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:

    // Constructor
    UTL_DIGHSB_PR_TIMEOUT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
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

static UTL_DIGHSB_PR_TIMEOUT* TimeoutProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_DELAY
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Not used in DIGHSB, just keep value around in cache but ignore otherwise.  The value the user had previously set is kept
// in cache and returned, but it's never used internally.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_DELAY(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_FLOAT_PM1D (id, description, maxResources, 0.0) 
    {
    }
};

static UTL_DIGHSB_PR_TRIGGER_DELAY* TriggerDelayProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_EVENT_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger event for the START trigger of the DIGHSB instrument.  The generic driver writes the trigger event
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerEvent(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_EVENT_START : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_EVENT_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT> (id, description, maxResources, DSP_TRIGGER_RISING) 
    {
        AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_DIGHSB_PR_TRIGGER_EVENT_START* TriggerEventStartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_EVENT_STEP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger event for the STEP trigger of the DIGHSB instrument.  The generic driver writes the trigger event
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerEvent(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_STEP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_EVENT_STEP : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_EVENT_STEP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT> (id, description, maxResources, DSP_TRIGGER_RISING) 
    {
        AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_DIGHSB_PR_TRIGGER_EVENT_STEP* TriggerEventStepProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_EVENT_LOOP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger event for the LOOP trigger of the DIGHSB instrument.  The generic driver writes the trigger event
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerEvent(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_LOOP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_EVENT_LOOP : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_EVENT_LOOP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_EVENT> (id, description, maxResources, DSP_TRIGGER_RISING) 
    {
        AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_DIGHSB_PR_TRIGGER_EVENT_LOOP* TriggerEventLoopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SOURCE_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger source for the START trigger of the DIGHSB instrument.  The generic driver writes the trigger source
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSource(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SOURCE_START : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SOURCE_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE> (id, description, maxResources, DSP_TRIGGER_SYNCBUS) 
    {
        AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_DIGHSB_PR_TRIGGER_SOURCE_START* TriggerSourceStartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger source for the STEP trigger of the DIGHSB instrument.  The generic driver writes the trigger source
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSource(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_STEP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE> (id, description, maxResources, DSP_TRIGGER_SYNCBUS) 
    {
        AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP* TriggerSourceStepProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger source for the LOOP trigger of the DIGHSB instrument.  The generic driver writes the trigger source
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSource(type) method, the generic driver 
// examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_LOOP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SOURCE_LOOP : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SOURCE_LOOP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_TRIGGER_SOURCE> (id, description, maxResources, DSP_TRIGGER_SYNCBUS) 
    {
        AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_DIGHSB_PR_TRIGGER_SOURCE_LOOP* TriggerSourceLoopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_STATUS_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger state for the START trigger of the DIGHSB instrument.  The generic driver writes the trigger state
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerConnectionState(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_STATUS_START : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_STATUS_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_TRIGGER_STATUS_START* TriggerStatusStartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_STATUS_STEP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger state for the STEP trigger of the DIGHSB instrument.  The generic driver writes the trigger state
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerConnectionState(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_STEP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_STATUS_STEP : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_STATUS_STEP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_TRIGGER_STATUS_STEP* TriggerStatusStepProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_STATUS_LOOP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the trigger state for the LOOP trigger of the DIGHSB instrument.  The generic driver writes the trigger state
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerConnectionState(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_LOOP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_STATUS_LOOP : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_STATUS_LOOP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (id, description, maxResources, CONNECT_OFF) 
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHSB_PR_TRIGGER_STATUS_LOOP* TriggerStatusLoopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SYNCREF_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the trigger syncref for the START trigger of the DIGHSB instrument.  The generic driver writes the trigger syncref
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSyncRef(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_START", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SYNCREF_START : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SYNCREF_START(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGHSB_PR_TRIGGER_SYNCREF_START* TriggerSyncrefStartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SYNCREF_STEP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the trigger syncref for the STEP trigger of the DIGHSB instrument.  The generic driver writes the trigger syncref
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSyncRef(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_STEP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SYNCREF_STEP : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SYNCREF_STEP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGHSB_PR_TRIGGER_SYNCREF_STEP* TriggerSyncrefStepProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_SYNCREF_LOOP
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Defines the trigger syncref for the LOOP trigger of the DIGHSB instrument.  The generic driver writes the trigger syncref
// through the UTL_DSP_PR_TRIGGER_CONNECT property.  Upon invocation of the GetTriggerSyncRef(type) method, the generic 
// driver examines the DSPTriggerTypeS type argument and then if the type is "DSP_TRIGGER_LOOP", invokes this property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_SYNCREF_LOOP : public UTL_PROPERTY_STRING_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_SYNCREF_LOOP(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_STRING_PM1D (id, description, maxResources, "") 
    {
    }
};

static UTL_DIGHSB_PR_TRIGGER_SYNCREF_LOOP* TriggerSyncrefLoopProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_UTP_AVERAGES
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_CACHE_ONLY
// 
// Defines the UTP averages for a waveform.  Constraints are between 1 and 512 for DIGHSB.  Users call SetUTPAverages() in 
// the generic driver to specify how many averages will be performed for a waveform.  The DIGHSB provides hardware averaging
// capabilities.  This setting is only written to hardware by the UTL_DSP_PR_PREPARE property, which in turn will call the
// GetConstraints() of this property.  The hardware setting is subsequently read by the GetUTPAverages() statement in the generic 
// driver which reads the cached value for this setting.
//
// NOTE: The Write method of the UTL_DSP_PR_PREPARE property will need to check if the average count is one and if so, it 
// will need to disable UTP averaging in hardware, otherwise enable UTP averaging in hardware with count specified by user.
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_UTP_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_UTP_AVERAGES(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_UNSIGNED_PM1D (id, description, maxResources, 1) 
    {
    }

    // Constraints are from 2 to 1024 in the DIGHSB hardware, but we allow a value of 1 to indicate no averaging done.
    // allows up to 1024 for DDC mode (512 for non-DDC mode)
    // this property is checked again in Prepare() to make sure that it's below 512 in non-DDC mode
    void GetConstraints(unsigned int& min, unsigned int& max) const
    {
        min = 1;
        max = 1024;
    }
};

static UTL_DIGHSB_PR_UTP_AVERAGES* UTPAveragesProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_WAIT
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Performs a wait operation that returns after execution complete or a timeout. Timeout status is obtained returned by the 
// legacy driver's GetTimeOutFlag() call.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
public:

    // Constructor
    UTL_DIGHSB_PR_WAIT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxResources) : 
        UTL_PROPERTY_BOOL_PM1D (id, description, maxResources, false) 
    {
    }

    // Performs a wait operation that returns after execution complete or a timeout.
    void Read(const utl_IPinML& pins, BoolM1D& waitResult)
    {
#ifdef TRACE_DIGHSB
			printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_WAIT::Read\n");
#endif
		
        utl_IPinMLIter      iter;
        utl_IRWBoolM1DIter valueIter(waitResult, iter);
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            UINT slot = (*iter).GetBoardSlot();
            UINT channel = (*iter).GetBoardChannel();

			// Call legacy driver Wait method (note we don't check return value, as per Cadence implementation)
            STISTATUS status = LegacyDriver->Wait(slot, channel, TimeoutProperty->GetCache());
			
#ifdef TRACE_DIGHSB
			printf("TRACE[DIGHSB]=> Called legacy driver Wait function with timeout of %f for pin index %d, site %d\n", 
					TimeoutProperty->GetCache(), (*iter).GetPinIndex(), (*iter).GetSite());
#endif

			// Return the value of the legacy driver's timeout flag into the waitResult			
                (*valueIter) = LegacyDriver->GetTimeOutFlag(slot, channel);
        }
			
#ifdef TRACE_DIGHSB
			printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_WAIT::Read\n");
#endif
    }
};

static UTL_DIGHSB_PR_WAIT* WaitProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_INITIALIZE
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
class UTL_DIGHSB_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   

    // Constructor
    UTL_DIGHSB_PR_INITIALIZE (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_INT_PINML(id, description) 
    {
    }

    void BoardInit( const UINT& slot, const UINT& channel, const UINT& instance)
    {
        StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
	StiDigHsbShadow*    shadow = board->GetShadowPtr();
	STISTATUS           status = STISTATUS_ERROR;

	// reset DDC
	LegacyDriver->ResetDDC_LO(slot);

	// Synchronize cache for sample clock source and reference
	SET_CACHE_8(SampleClockSourceProperty,    instance, DSP_CLOCK_INTERNAL);
	SET_CACHE_8(SampleClockReferenceProperty, instance, DSP_CLOCK_REF_AUTO);
	
	// Synchronize cache for low precision mode
	SET_CACHE_8(LowPrecisionModeProperty,     instance, false);
	
	// Synchronize cache for low sampling mode
	SET_CACHE_8(LowSamplingModeProperty,      instance, false);
	
	
	// Synchronize cache for invalid measure value
	SET_CACHE_8(InvalidMeasureValueProperty,  instance, UTL_FAIL_VALUE);
	
	// Synchronize cache for UTP averages
	SET_CACHE_8(UTPAveragesProperty,          instance, 1);
	
	// Synchronize cache for loop count 
	SET_CACHE_8(LoopCountProperty,            instance, 1); 
	
	// Synchronize cache for decimation ratio
	SET_CACHE_8(DecimationRatioProperty,      instance, 1);
	
	// Synchronize cache for downconversion
	SET_CACHE_8(DownconversionStatusProperty, instance, false);
	SET_CACHE_8(CarrierProperty,              instance, 0.0);
	SET_CACHE_8(IFProperty,                   instance, 0.0);
	SET_CACHE_8(ConverterRateProperty,        instance, shadow->GetClockFreq());
	SET_CACHE_8(DigitalFilterProperty,        instance, 0.44* shadow->GetClockFreq() / (shadow->GetDecimationRatio(channel) ? shadow->GetDecimationRatio(channel) : 1));
	SET_CACHE_8(BandRejectFilterProperty,     instance, DSP_FILTER_BYPASS);
	
	// Synchronize cache for configuration and trigger delay (DCTM)
	SET_CACHE_8(ConfigurationProperty,        instance, DSP_CONFIG_DIRECT);
	SET_CACHE_8(TriggerDelayProperty,         instance, 0.0);
	
	// Synchronize cache for resolution
	SET_CACHE_8(ResolutionProperty,           instance, DSP_RESOLUTION_HS);
	
	// Synchronize cache for DUT impedance
	SET_CACHE_8(DUTImpedanceProperty,         instance, 50.0);
	
	// Synchronize cache for points
	SET_CACHE_8(PointsProperty,               instance, 1);
	
	// Synchronize cache for decimation ratio
	SET_CACHE_8(FunctionProperty,             instance, DSP_FUNCTION_DC);
	
	// Synchronize cache for start trigger
	SET_CACHE_8(TriggerStatusStartProperty,   instance, CONNECT_OFF);
	SET_CACHE_8(TriggerSyncrefStartProperty,  instance, "");
	
	// Synchronize cache for step trigger
	SET_CACHE_8(TriggerStatusStepProperty,    instance, CONNECT_OFF);
	SET_CACHE_8(TriggerSyncrefStepProperty,   instance, "");
	
	// Synchronize cache for loop trigger
	SET_CACHE_8(TriggerStatusLoopProperty,    instance, CONNECT_OFF);
	SET_CACHE_8(TriggerSyncrefLoopProperty,   instance, "");
	
	// clear all selected pattern names
	SET_CACHE_8(SelectedPatternName,          instance, " ");
	
	// set connection and sync with cache
	status = LegacyDriver->Disconnect(slot, channel);
	if (status == STISTATUS_OK)
	{
	    SET_CACHE_8(ConnectStateDUTProperty     , instance, CONNECT_OFF);
	    SET_CACHE_8(ConnectStateCOAX1Property   , instance, CONNECT_OFF);
	    SET_CACHE_8(ConnectStateCOAX2Property   , instance, CONNECT_OFF);
	    SET_CACHE_8(ConnectStateCOAX3Property   , instance, CONNECT_OFF);
	    SET_CACHE_8(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF);
	    SET_CACHE_8(ConnectModeDUTProperty      , instance, DSP_MODE_SE);
	    SET_CACHE_8(ConnectModeCOAX1Property    , instance, DSP_MODE_SE);
	    SET_CACHE_8(ConnectModeCOAX2Property    , instance, DSP_MODE_SE);
	    SET_CACHE_8(ConnectModeCOAX3Property    , instance, DSP_MODE_SE);
	    SET_CACHE_8(ConnectModeDUT_ABUSProperty , instance, DSP_MODE_SE);
	}
	else
	{
	    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Disconnect in legacy driver failed", 
			    UTL_VOID, NO_SITES, "Slot#", IntS(slot), __FILE__, __LINE__);
	}

	// Synchronize cache for offset mode and value
	SET_CACHE_DIRTY_4        (OffsetProperty, instance);
	SET_CACHE_DIRTY_4        (OffsetModeProperty, instance);
	SET_CACHE_4 (OffsetModeProperty, instance, DSP_OFFSET_NONE);  // second chance to force, if setcachedirty isn't working
	OffsetProperty->SetOffset        (slot, channel, instance, 0.0);
	OffsetModeProperty->SetOffsetMode(slot, channel, instance, DSP_OFFSET_GROUND);
	
        // Synchronize cache for filter
	if ( STISTATUS_OK == LegacyDriver->SetFilter(slot, channel, DIGHSB_FILTER_BYPASS) )
	{
	    SET_CACHE_8(FilterProperty,               instance, DSP_FILTER_BYPASS);
	    SET_CACHE_8(FilterFrequencyProperty,      instance, 0.0);
	}

	if ( STISTATUS_OK == LegacyDriver->SelectClock(slot, DIGHSB_CLKSEL_DDS) )
	{
	    SET_CACHE_8(SampleClockSourceProperty, instance, DSP_CLOCK_INTERNAL);
	}

        // Set sample rate in legacy driver to the maximum for these pins (105 MHz) and synchronize cache
        status = LegacyDriver->SetSampleRate(slot, DIGHSB_CLKSEL_DDS, 105e6);
	if (status == STISTATUS_OK)
	{
	    SET_CACHE_8(SampleRateProperty, instance, 105e6);

	    // check if vcoDivider on SampleClock has changed, if so, add 20mS delay for settling
	    unsigned int vcoDivider = shadow->GetVcoDivider();
	    if ( !VcoDividerValueProperty->IsRedundant(instance, vcoDivider) )
	    {
	        DelayManager->QueueSystemDelay   (20.0e-3);
	        SET_CACHE_8(VcoDividerValueProperty, instance, vcoDivider);
	    }
	    else
	    {
	        DelayManager->QueueSystemDelay   (1.0e-3);
	    }
	}
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetSampleRate in legacy driver failed", 
			    UTL_VOID, NO_SITES, "Slot#", IntS(slot), __FILE__, __LINE__);
        }

        // Set range in legacy driver to the maximum for these pins (5.0 volts) and synchronize cache
        status = LegacyDriver->SetRange(slot, channel, DIGHSB_RANGE_5V);
        if (status == STISTATUS_OK)
        {
	    SET_CACHE_8(RangeProperty, instance, 5.0);
        }
        else 
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed", 
			    UTL_VOID, NO_SITES, "Slot#", IntS(slot), __FILE__, __LINE__);
        }

        // Disable markers in legacy driver for these pins and synchronize cache
	    	status = LegacyDriver->DisableMarker(slot, channel);
        if (status == STISTATUS_OK) 
        {
	    SET_CACHE_8(MarkerStateProperty, instance, false);
        }
        else
        {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisableMarker in legacy driver failed", 
			    UTL_VOID, NO_SITES, "Slot#", IntS(slot), __FILE__, __LINE__);
        }
    }

    // Write initial settings to the hardware
    void Write (const utl_IPinML& pins, const int& value) 
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_INITIALIZE::Write\n");
#endif
        utl_IPinMLIter  iter;
        bool            slots[OEM_TOTAL_SLOTS+1];

        // Perform board level initialization on every slot that has a DIGHSB, then follow it up with further explicit
        // initializations that will properly setup the cache to represent the desired Unison initialization state.
        for (short slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++) slots[slot] = false;
        for (iter = pins.Begin() ; !iter.End() ; iter++) 
        {
            slots[(*iter).GetBoardSlot()] = true;
        }

        for (short slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        {
            if (slots[slot])
            {
                #ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> Calling LegacyDriver->BoardInit(%d, FALSE)\n", slot);
                #endif

                STISTATUS status = LegacyDriver->BoardInit(slot, FALSE);
                    if (status != STISTATUS_OK)
                            {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to BoardInit in legacy driver failed", 
                        UTL_VOID, NO_SITES, "Slot#", IntS(slot), __FILE__, __LINE__);
                    }

                    // reset DDC
                    //              LegacyDriver->ResetDDC_LO(slot);
            }
        }

        // Synchronize cache to reflect initialization that occurred in legacy driver's BoardInit.  Also, make any Unison 
        // adjustments to the legacy driver's initialized state for cases where the default board initialization doesn't 
        // agree with what we have decided in the DSPSyntax document.
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
			UINT    	        channel = (*iter).GetBoardChannel();
            UINT    	        slot    = (*iter).GetBoardSlot();
            int     	        instance = (*iter).GetInstance();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();
            STISTATUS           status;

		BoardInit ( slot, channel, instance );

		// Initialize the simulated overrange flag if we are in simulation
		if (SimulatingDIGHSB())
		{
              int             pinIndex = (*iter).GetPinIndex();
              SITE            site = (*iter).GetSite();
            
              SimulatedOverrangeFlag[site][pinIndex] = false;
            }
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_INITIALIZE::Write\n");
#endif
    }

};

static UTL_DIGHSB_PR_INITIALIZE* InitializeProperty = NULL;

//------------------------------------------------------------------------------------------
//- Begin of Read capture with threaded support. -------------------------------------------
using namespace LTXC;

namespace {
	int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded.
	// Threadable reader for DigHSB capture data.
	//  contains an table based on cards (instrument instances)
	//   each card contains a list of pins to read.
	//    card / pinInfo contains reference to:
	//      . pin info to determine Capture data location in HW.
	//           pointers to utl result buffer where to put data.
	//  
	//   data is read from hw per-card / per-pin.
	//    if multi-threading is enabled each card runs in its own thread
	//    otherwise readback / conversion occurs in calling thread.
	//   
	class DigHsbThreadableReader { 
	public:
		typedef struct {		// Pin info captured in read setup loop.
			const utl_PinSRec *pin;
			double       *utlDRef;	// Reference to the Utl structured variable data.
			unsigned int arrSize; //  Raw size of the array.
			unsigned int dataSize;
			unsigned int offset;
			double        fillVal;
			bool        lowPrecision;
			bool        goodRead;
		} PinInfo;

	private: // Waveform references used to fill in exception messages where needed.
		const char *_waveName;
		StiDigHsb  &_digHsb; // The instrument driver for the DigHSB instrument type.

		//------------------------------------------------------------------------------------
		// CardReader for each instrument instance, contains pin list for instrument.
		//  This object will run the readCapture and processing in a separate thread.
		class CardReader : public Cosmos::FutureData { // REM this is a managed object.
			const DigHsbThreadableReader &_parent;
			std::vector<PinInfo> _pins;
			const utl_PinSRec *_curPin;
			const utl_PinSRec *_timeoutPin;

			virtual ~CardReader() { // Only deleteable by base-class destroy method.
			}

		public:
			CardReader(const DigHsbThreadableReader &p):
				_parent(p), _curPin(0), _timeoutPin(0) {
			}

			void addPin(const PinInfo &pInfo) {
				_pins.push_back(pInfo);
				_pins.back().goodRead = false; // Init goodRead to false.
			}

			void serialPinLoop() { // Pin loop from main thread. Must manually setDone state.
				for(int i(0); i< _pins.size(); ++i)
					_pins[i].goodRead = doPinCapture(_pins[i]);
				setDone();	// Set to done.
			}

			bool clearStartedHW() {
				bool hadErr(false);
				if (!isDone()) {
					_timeoutPin = _curPin; // For timeout, last pin info is fine.
					kill();	// Timeout, kill thread to trigger shutdown.
					hadErr = true;
				}
				for(int i(0); i< _pins.size(); ++i) {
					const PinInfo &pInfo(_pins[i]);
					if (pInfo.goodRead) {			
						StartedHWInfo readPin(pInfo.pin->GetBoardSlot(), 
											  pInfo.pin->GetBoardChannel(),
											  pInfo.pin->GetInstance());
						DighsbStartedList.remove(readPin);
					}
					else hadErr = true;
				}
				return hadErr | hasException();
		    }

			void logErrors() {
				if (hasException()) { // Exceptions take precidence for errors.
					if (!_curPin) _curPin = _pins[0].pin; // Default to first pin if not set.
					if (getBaseException() != 0) {
						UTL_ReportError(UTL_ERR_INTERNAL, getBaseException()->what(),
										*_curPin, "Waveform Name", StringS(_parent._waveName),
										__FILE__, __LINE__);
					}
					else if (!getStdExceptionString().empty()) {
						UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str(),
										*_curPin, "Waveform Name", StringS(_parent._waveName),
										__FILE__, __LINE__);
					}
					else {
						UTL_ReportError(UTL_ERR_INTERNAL, 
										"Requested read of waveform data encountered an unknown exception", 
										*_curPin, "Waveform Name", StringS(_parent._waveName),
										__FILE__, __LINE__);
					}
				}
				else if (_timeoutPin) {
					UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,
									"Call to ReadWaveform in legacy driver timed-out", 
									*_timeoutPin, "Waveform Name", StringS(_parent._waveName),
									__FILE__, __LINE__);
				}
				else 
					for(int i(0); i< _pins.size(); ++i)
						if (!_pins[i].goodRead) {
							UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,
											"Call to ReadWaveform in legacy driver failed", 
											*_pins[i].pin, "Waveform Name", StringS(_parent._waveName),
											__FILE__, __LINE__);
						}
			}

		private:
			//***********************************************************************************
			// Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
			bool doPinCapture(const PinInfo &pInfo) {
				_curPin = pInfo.pin; // Let parent see pin for possible exceptions.
				STISTATUS status(_parent._digHsb.ReadWaveform(_curPin->GetBoardSlot(), 
															  _curPin->GetBoardChannel(),
															  _parent._waveName,
															  pInfo.utlDRef, NULL, pInfo.dataSize, 
															  pInfo.offset, pInfo.lowPrecision));
				if (status != STISTATUS_OK) 
					return false; // Pin data is bad.

				// Fill any extra memory in return value with the invalid measure value
				for(unsigned int idx(pInfo.dataSize); idx < pInfo.arrSize; idx++)
					pInfo.utlDRef[idx] = pInfo.fillVal;

				return true; // Pin data is good.
			}

			void UserCode() { // Method called by FutureData when assigned an active thread.
				for(int i(0); i< _pins.size(); ++i)
					_pins[i].goodRead = doPinCapture(_pins[i]);
			}
			// End of threading code.
			//***********************************************************************************
			// Disallow copies of any kind.
			CardReader(const CardReader&);
			CardReader &operator=(const CardReader&);
		};
		typedef Cosmos::ManagedObjectMap<int, CardReader> ThreadTable;
		ThreadTable _threads;

	public:
		//----------------------------------------------------------------------------------------
		DigHsbThreadableReader(const char *wName, StiDigHsb  &drv):
			_waveName(wName), _digHsb(drv) {
		}

		~DigHsbThreadableReader() { 
		}

		void addPin(const PinInfo &pInfo) {
			int slot(pInfo.pin->GetBoardSlot());
			CardReader *cRdr(_threads[slot]);
			if (!cRdr) 
				_threads.insert(slot, cRdr = new CardReader(*this));

			cRdr->addPin(pInfo);
		}

		void waitForDone() {
			// Multi-thread only usable on Phoenix system databus, Xseries bus only has 1 dma engine.
      bool forceSerial = 0;
			if(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") != 0)  forceSerial = 1;
			forceSerial |= (_threads.size() < 2); // If only 1 threadable entry, use serial mode.
			forceSerial |= (testMode == 1);
			if (testMode == 2) forceSerial = false;
			/*if (!_threads.empty() && testMode)
				std::cout<<"DigHsb capture readback forced to read mode:"
						 <<(forceSerial?"Serial":"Threaded")
						 <<":"<<pthread_self()<<std::endl;
			*/
			if (forceSerial) {
				for(ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
					itr->second->serialPinLoop();
			}
			else { // For threading, assure we have a thread for each item.
				Cosmos::FutureData::ThreadPool::Reserve(_threads.size());
				// For each card (threadable item) trigger execution.
				for(ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
					itr->second->triggerExecution();

				// For each card wait for done, using 5sec as an arbitrary timeout value.
				//  NOTE this is read data so is only dependent on data size, 5 sec is way overkill.
				Cosmos::MicroSecDelay timOut(5000000);
				for(ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
					itr->second->waitForDone(timOut);
			}

			bool hadErr(false); // Remove good pins from startedList to prevent HW lockup.
			for(ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
				hadErr |= itr->second->clearStartedHW();

			if (hadErr) // Log errors ** First error may issue exception.
				for(ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
					itr->second->logErrors();
		}

	private: // Disallow copies of any kind.
		DigHsbThreadableReader(const DigHsbThreadableReader&);
		DigHsbThreadableReader &operator=(const DigHsbThreadableReader&);
	};
}

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_WAVEFORM_DATA
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Reads existing data that was previously captured and currently resides in digitizer buffers. This property should be used
// only after the UTL_DIGHSB_PR_WAVEFORM_READ property's Write method was invoked.  That method saves off a pointer to the
// UTL_DSP_WAVEFORM_READ_STRUCT sent by the generic DSP driver and is used here in the UTL_DIGHSB_PR_WAVEFORM_DATA::Read()
// method to control how data is read.
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
{
public:
    // Constructor
    UTL_DIGHSB_PR_WAVEFORM_DATA(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_FLOAT_PM2D (id, description) 
    {
    }

    void ReadTask(const utl_IPinML& pins, FloatM2D& data);
    template <typename T> void ReadFloatTask(const char* waveName, const unsigned& slot, const unsigned& channel, const unsigned& offset, const unsigned& count, const T* dataPtr);
    void Read(const utl_IPinML& pins, FloatM2D& data);
};

void UTL_DIGHSB_PR_WAVEFORM_DATA::ReadTask(const utl_IPinML& pins, FloatM2D& data)
{
    const UTL_DSP_WAVEFORM*	waveform = NULL;
    bool				isComplex = false;
    utl_IPinMLIter      iter;
		
#ifdef TRACE_DIGHSB
    printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_WAVEFORM_DATA::Read\n");
#endif
		
    // Insure that waveform was read and that the waveform exists in waveform manager.
    if (MostRecentWaveformReadSettings == NULL) {
	  UTL_ReportError(UTL_ERR_INTERNAL, "UTL_DIGHSB_PR_WAVEFORM_DATA::Read() was invoked without prior invokation of UTL_DIGHSB_PR_WAVEFORM_READ", 
			UTL_VOID, NO_SITES, "Marker", IntS(1), __FILE__, __LINE__);
    }
    else {
      if (WaveformMgr->Contains(MostRecentWaveformReadSettings->Waveform)) {
	    waveform = MostRecentWaveformReadSettings->Waveform;
	  }
	  else {
		UTL_ReportError(UTL_ERR_INTERNAL, "Attempted to read waveform data for an undefined waveform", 
			    UTL_VOID, NO_SITES, "Waveform Name", StringS(MostRecentWaveformReadSettings->Waveform->GetName()), __FILE__, __LINE__);
	  }
    }
		
    // If the waveform is arbitrary and complex, we need to accomodate twice as many samples (real and complex pairs).
    const UTL_DSP_ARBITRARY_WAVEFORM*	arbitraryWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
    if (arbitraryWaveform) {
	  isComplex = arbitraryWaveform->IsComplex();
    }
		
    // get size of buffer array
    unsigned returnValueSize = data.GetSize(1);
    
    // Either turn around simulation data when simulating a tester or read from hardware if real tester is in use.
    if (SimulatingDIGHSB()) {
	  // Walk though data checking for overrange.  If any value exceeds the current range, then set simulated overrange flag.
      for (iter = pins.Begin() ; !iter.End() ; iter++) {
	    int     instance = (*iter).GetInstance();
	    int     pinIndex = (*iter).GetPinIndex();
	    SITE    site = (*iter).GetSite();
	    float   range = RangeProperty->GetCache(instance);
	    unsigned int   loop     = LoopCountProperty->GetCache(instance); 
	    unsigned int   dataSize = MostRecentWaveformReadSettings->Waveform->GetPoints()[site]; 
	    bool    isDownConversion = DownconversionStatusProperty->GetCache(instance);
	    
		// double the dataSize if complexWaveform
		if ( isComplex )
			dataSize *= 2;

	    // if looped measure, adjust dataSize accordingly
	    if ( loop )
	        dataSize = dataSize*loop;

		// assume requested size if applicable
		if (dataSize != MostRecentWaveformReadSettings->CountM1D[site][pinIndex])
			dataSize = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];

	    if ( returnValueSize >= dataSize ) {
	      SimulatedOverrangeFlag[site][pinIndex] = false;
		  for (int i=0; i<data.GetSize(); i++) {
			if (data[site][pinIndex][i] > range) {
			  SimulatedOverrangeFlag[site][pinIndex] = true;
			  break;
			}
		  }
		}

	    StartedHWInfo readPin ((*iter).GetBoardSlot(), (*iter).GetBoardChannel(), (*iter).GetInstance());
	    DighsbStartedList.remove(readPin);
	  } 

	  // Return the simulation data as the "read" data
	  data = MostRecentWaveformReadSettings->DataM2D;
    }
    else {
        // loop thru all pins to see if any is still busy
        // if so, all measure is invalid and boardInit and clockReset is initiated

      bool digitizerBusy = false;
	  int  busyHWType, busySlot, busyPin;
	  for (iter = pins.Begin() ; !iter.End() ; iter++) {
	    if (LegacyDriver->IsBusy((*iter).GetBoardSlot(), (*iter).GetBoardChannel())) {
		  digitizerBusy = true;
		  busyHWType = (*iter).GetHardwareType();
		  busySlot   = (*iter).GetBoardSlot();
		  busyPin    = (*iter).GetBoardChannel();
		  break;
	    }
	  }

	  // attempting to read while digitizer is not idle causes problems;
	  // -- dighsb to time out on all subsequent measures, lockup, etc ...
	  // if busyStatus is nozero,  skip reading

	  if (digitizerBusy) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempting to read while digitizer is not idle", 
			    busyHWType,
			    "Slot ", IntS(busySlot),
			    "Pin  ", IntS(busyPin),
			    __FILE__, __LINE__);
	  }
	  
	  const UTL_DSP_WAVEFORM* waveform(MostRecentWaveformReadSettings->Waveform);
	  DigHsbThreadableReader threadReader(waveform->GetName(), *LegacyDriver);

	  // Read the waveform data for each pin/site combination	
	  for (iter = pins.Begin() ; !iter.End() ; iter++) {
		DigHsbThreadableReader::PinInfo pInfo;
		pInfo.pin      = &(*iter);

		int  instance = pInfo.pin->GetInstance();
		int  pinIndex = pInfo.pin->GetPinIndex();
		SITE site     = pInfo.pin->GetSite();

		pInfo.arrSize      = returnValueSize; //  Raw size of the array.
		pInfo.dataSize     = waveform->GetPoints()[site];
		pInfo.offset       = MostRecentWaveformReadSettings->OffsetM1D[site][pinIndex];
		pInfo.fillVal      = InvalidMeasureValueProperty->GetCache(instance);
		pInfo.lowPrecision = LowPrecisionModeProperty->GetCache(instance);

		// double the dataSize if complexWaveform
		if ( isComplex )
		  pInfo.dataSize *= 2;

		// if looped measure, adjust dataSize accordingly
		unsigned int loop  = LoopCountProperty->GetCache(instance);
		if (loop)
		  pInfo.dataSize *= loop;

		// assume requested size if applicable
		unsigned int count = MostRecentWaveformReadSettings->CountM1D[site][pinIndex];
		if (pInfo.dataSize != count)
		  pInfo.dataSize = count;

		if (pInfo.arrSize < pInfo.dataSize) { 
		  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Data variable not large enough to hold waveform data", 
						  *pInfo.pin, UTL_VOID, __FILE__, __LINE__);
		}
		else {
#ifdef TRACE_DIGHSB             // DEBUG_TRACE stuff
		  bool isDownConversion = DownconversionStatusProperty->GetCache(instance);
		  printf("TRACE[DIGHSB]=> Reading data for pin index %d and site %d (isComplex=%s, isDownConversion=%s, dataSize=%lu)\n",  
				 pinIndex, site, isComplex ? "true" : "false", isDownConversion ? "true" : "false", pInfo.dataSize); 
		    
		  printf("TRACE[DIGHSB]=> Arguments to STI::ReadWaveform(slot=%u, channel=%u, name=%s, count=%u, offset=%u, lowPrecMode=%s)\n", 
				 pInfo.pin->GetBoardSlot(), pInfo.pin->GetBoardChannel(), waveform->GetName(), 
				 pInfo.dataSize, pInfo.offset, pInfo.lowPrecision ? "true" : "false"); 
		    
#endif
		  if (pInfo.pin->GetHardwareType() == UnisonDriver->HWTypeDIGHSB) 
			  pInfo.lowPrecision = true; //BL2 supports only low precision
            	
		  // get the data_ptr (pointer to double) to FloatM2D data
		  double *data_ptr, *dummy;
		  FloatS2DRef tmpRref= data[site];
		  tmpRref.GetPointers(data_ptr, dummy);
		  data_ptr += (pinIndex * pInfo.dataSize);
		  pInfo.utlDRef = data_ptr; // PinInfo references the UTL array for stuffing the data.

		  // Add pin to reader.
		  threadReader.addPin(pInfo);
		}
	  }

	  threadReader.waitForDone(); // Do the read of the hw in a thread if possible.

	}
    // Reset the pointer to most recent waveform read settings.
    MostRecentWaveformReadSettings = NULL;
		
#ifdef TRACE_DIGHSB
    printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_WAVEFORM_DATA::Read\n");
#endif

    return;
}

template <typename T> 
void UTL_DIGHSB_PR_WAVEFORM_DATA::ReadFloatTask(const char *waveName, const unsigned& slot,   const unsigned& channel, 
						const unsigned& offset, const unsigned& count, const T* dataPtr)
{
  STISTATUS status = LegacyDriver->ReadWaveform(slot, channel, 
						waveName,
						(T *)dataPtr, NULL, 
						count,
						offset,
						false);

  StartedHWInfo readPin (slot, channel, 1);
  DighsbStartedList.remove(readPin);

  return;
}

void UTL_DIGHSB_PR_WAVEFORM_DATA::Read(const utl_IPinML& pins, FloatM2D& data)
{
    if (MostRecentWaveformReadSettings)
    {
        switch (MostRecentWaveformReadSettings->Task)
	{
	    case UTL_DSP_WAVEFORM_READ_TASK:
	    {
	        ReadTask(pins, data);
	    }
	    break;

	    case UTL_DSP_WAVEFORM_READ_FLOAT_TASK:
	    {
	        ReadFloatTask((const char *)(MostRecentWaveformReadSettings->Waveform->GetName()),
			      MostRecentWaveformReadSettings->Slot,
			      MostRecentWaveformReadSettings->Channel,
			      MostRecentWaveformReadSettings->Offset,
			      MostRecentWaveformReadSettings->Count,
			      MostRecentWaveformReadSettings->FloatPtr);
	    }
	    break;

			case UTL_DSP_WAVEFORM_READ_DOUBLE_TASK:
			{
					ReadFloatTask((const char *)(MostRecentWaveformReadSettings->Waveform->GetName()),
						MostRecentWaveformReadSettings->Slot,
						MostRecentWaveformReadSettings->Channel,
						MostRecentWaveformReadSettings->Offset,
						MostRecentWaveformReadSettings->Count,
						MostRecentWaveformReadSettings->DoublePtr);
			}
			break;
	
	    default:
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the UTL_DIGHSB_PR_WAVEFORM_DATA", 
				NO_SITES, IntS((int)MostRecentWaveformReadSettings->Task), __FILE__, __LINE__);
	    }
	}

      // Reset the pointer to the most recent waveform read setting
      MostRecentWaveformReadSettings = NULL;
    }
    
}

static UTL_DIGHSB_PR_WAVEFORM_DATA* WaveformDataProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_CONNECT 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Writes connection settings to hardware. The allowed combinations of path and mode are designed to allow the very same
// combinations that the Cadence language deemed acceptable, NOT what the instrument is capable of.  The DIGHSB instrument 
// can do more, but we are only supporting the Cadence combinations.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGHSB_PR_CONNECT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Override of UTL_PROPERTY::Validate
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        // Only validate if structure represents a connect attempt
        if (connectStruct.Task == UTL_DSP_CONNECT_TASK)
        {
	    for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++)
	    {
 	        SITE  site   = (*iter).GetSite();
		UINT  pinIdx = (*iter).GetPinIndex();

		DSPConnectPathS   path = connectStruct.Path[site][pinIdx];

		DSPConnectModeM1D mode (pins.GetNumPins(), DSPConnectModeM(connectStruct.Mode));
		
	        // Validate mode based upon path requested
	        switch (path)
		{
		    case DSP_TO_DUT:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT,   pins, mode)) return false;
			break;
		    case DSP_ABUS_TO_DUT:
		      if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT_ABUS, pins, mode)) return false;
                break;
		    case DSP_TO_COAX1:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, pins, mode)) return false;
			break;
		    case DSP_TO_COAX2:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, pins, mode)) return false;
			break;
		    case DSP_TO_COAX3:
		        if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX3, pins, mode)) return false;
			break;
		    default:
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGHSB", 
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
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        // Only validate if structure represents a connect attempt
        if (connectStruct.Task == UTL_DSP_CONNECT_TASK)
        { 
	    SiteIter siter = ActiveSites.Begin();

            // Validate mode based upon path requested
            switch (connectStruct.Path[(*siter)][pin_index])
            {
            case DSP_TO_DUT:
                if (!ConnectModeDUTProperty->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            case DSP_ABUS_TO_DUT:
                if (!ConnectModeDUT_ABUSProperty->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            case DSP_TO_COAX1:
                if (!ConnectModeCOAX1Property->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            case DSP_TO_COAX2:
                if (!ConnectModeCOAX2Property->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            case DSP_TO_COAX3:
                if (!ConnectModeCOAX3Property->Validate(hw_type, DSPConnectModeM(connectStruct.Mode))) return false;
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGHSB", 
                    hw_type, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
        }
        return true;
    }

    // Handler for UTL_DSP_CONNECT_TASK
    void ConnectTask(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& connectStruct)
    {
#ifdef TRACE_DIGHSB
			StringS	legacyEnum, resourceName;
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_CONNECT::ConnectTask\n");
#endif

		bool redundant = true;
        
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT            slot    = (*iter).GetBoardSlot();
            UINT            channel = (*iter).GetBoardChannel();
            UINT            pinIdx   = (*iter).GetPinIndex();
            SITE            site     = (*iter).GetSite();
            int             instance = (*iter).GetInstance();
            char            terminal = ConvertInstanceToTerminal(instance);
            char            input = ConvertInstanceToInput(instance);
            DSPConnectPathS path     = connectStruct.Path[site][pinIdx];
            DSPConnectModeS mode = connectStruct.Mode;
            DIGHSB_CONN_TYPE connection = DIGHSB_CONN_NONE;

            // Check for redundancy.  If path state and mode are redundant, then don't call out to legacy driver.
            switch (path)
            {
            case DSP_TO_DUT:
                if (ConnectStateDUTProperty->IsRedundant(instance, CONNECT_ON) && ConnectModeDUTProperty->IsRedundant(instance, mode)) continue;
                break;
            case DSP_TO_COAX1:
                if (ConnectStateCOAX1Property->IsRedundant(instance, CONNECT_ON) && ConnectModeCOAX1Property->IsRedundant(instance, mode)) continue;
                break;
            case DSP_TO_COAX2:
                if (ConnectStateCOAX2Property->IsRedundant(instance, CONNECT_ON) && ConnectModeCOAX2Property->IsRedundant(instance, mode)) continue;
                break;
            case DSP_TO_COAX3:
                if (ConnectStateCOAX3Property->IsRedundant(instance, CONNECT_ON) && ConnectModeCOAX3Property->IsRedundant(instance, mode)) continue;
                break;
				
#ifdef ABUS_CONNECTION_IS_DONE_BY_SYSTEM_DRIVER
                // GJW 12-09-2009 - Changes for new analog bus syntax  
		// Removed so that these ABUS connect paths fall through and generate errors since they are now 
		// being handled in a separate analog bus connection statement
            case DSP_TO_ABUS:
                if (ConnectStateABUSProperty->IsRedundant(instance, CONNECT_ON) && ConnectModeABUSProperty->IsRedundant(instance, connectStruct.Mode)) continue;
                break;
#endif
            case DSP_ABUS_TO_DUT:
                if (ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_ON) && ConnectModeDUT_ABUSProperty->IsRedundant(instance, connectStruct.Mode)) continue;
                break;
			
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for the DIGHSB", 
                    *((const utl_PinSRec*)iter), IntS((int)path), __FILE__, __LINE__);
                break;
            }

            //Translate the path and mode into a legacy DIGHSB_CONN_TYPE enumeration
            switch (path)
            {
            case DSP_TO_DUT:
                if (mode == DSP_MODE_SE)
                {
                    if (terminal == 'P')
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_P_A : DIGHSB_CONN_DUT_SE_P_B;
#ifdef TRACE_DIGHSB
						legacyEnum = (input == 'A') ? "DIGHSB_CONN_DUT_SE_P_A" : "DIGHSB_CONN_DUT_SE_P_B";
#endif
                    }
                    else
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_N_A : DIGHSB_CONN_DUT_SE_N_B;
#ifdef TRACE_DIGHSB
                            legacyEnum = (input == 'A') ? "DIGHSB_CONN_DUT_SE_N_A" : "DIGHSB_CONN_DUT_SE_N_B";
#endif
                    }
                }
                else if (mode == DSP_MODE_DIFF)
                {
                    connection = (input == 'A') ? DIGHSB_CONN_DUT_DIFF_A : DIGHSB_CONN_DUT_DIFF_B;
#ifdef TRACE_DIGHSB
                        legacyEnum = (input == 'A') ? "DIGHSB_CONN_DUT_DIFF_A" : "DIGHSB_CONN_DUT_DIFF_B";
#endif
                }
                else if (mode == DSP_MODE_DIFF_AC)
                {
                    // Legacy driver requires a range of 1.25V to 5V for a DIFF_AC connection to DUT.  Therefore, we must check
                    // to ensure that our range is at least 1.25 volts and if our range isn't acceptable here, then force 
                    // a setting of 5 volt range.
                    if (RangeProperty->GetCache(instance) < 1.25)
                    {
#ifdef TRACE_DIGHSB
                            printf("TRACE[DIGHSB]=> Forcing range to 5 volts by calling LegacyDriver->SetRange(%d, %d, DIGHSB_RANGE_5V)\n", slot, channel);
#endif
       		            STISTATUS status = LegacyDriver->SetRange(slot, channel, DIGHSB_RANGE_5V);
       		            if (status == STISTATUS_OK)
                        {
			    SET_CACHE_4(RangeProperty, instance, 5.0);
                        }
                        else
			{
			    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed", 
					    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
			}
                    }
                    connection = (input == 'A') ? DIGHSB_CONN_DUT_A_AC_COUPLED : DIGHSB_CONN_DUT_B_AC_COUPLED;
#ifdef TRACE_DIGHSB
                        legacyEnum = (input == 'A') ? "DIGHSB_CONN_DUT_A_AC_COUPLED" : "DIGHSB_CONN_DUT_B_AC_COUPLED";
#endif
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode for DSP_TO_DUT path of the DIGHSB", 
                        *((const utl_PinSRec*)iter), IntS((int)mode), __FILE__, __LINE__);
                }
                break;
				
#ifdef ABUS_CONNECTION_IS_DONE_BY_SYSTEM_DRIVER
                // GJW 12-09-2009 - Changes for new analog bus syntax  
            case DSP_TO_ABUS:
                if (mode == DSP_MODE_SE)
                {
                    connection = (terminal == 'P') ? DIGHSB_CONN_ABUS_SE_P : DIGHSB_CONN_ABUS_SE_N;
                }
                else if (mode == DSP_MODE_DIFF)
                {
                    connection = DIGHSB_CONN_ABUS_DIFF;
                }
                else if (mode == DSP_MODE_DIFF_AC)
                {
                    connection = DIGHSB_CONN_ABUS_AC_COUPLED;
                }
                else if (mode == DSP_MODE_SE_SHORTED)
                {
                    connection = (terminal == 'P') ? DIGHSB_CONN_ABUS_SE_P_KELVIN : DIGHSB_CONN_ABUS_SE_N_KELVIN;
                }
                else if (mode == DSP_MODE_DIFF_SHORTED)
                {
                    connection = DIGHSB_CONN_ABUS_DIFF_KELVIN;
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode for DSP_TO_ABUS path of the DIGHSB", 
                        *((const utl_PinSRec*)iter), IntS((int)connectStruct.Mode), __FILE__, __LINE__);
                }
                break;
#endif

            case DSP_ABUS_TO_DUT:
                if (mode == DSP_MODE_SE)
                {
                    if (terminal == 'P')
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_P_A_ABUS_1 : DIGHSB_CONN_DUT_SE_P_B_ABUS_1;
                    }
                    else
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_N_A_ABUS_3 : DIGHSB_CONN_DUT_SE_N_B_ABUS_3;
                    }
                }
                else if (mode == DSP_MODE_DIFF)
                {
                    connection = (input == 'A') ? DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3 : DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3;
                }
                else if (mode == DSP_MODE_SE_SHORTED)
                {
                    if (terminal == 'P')
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN : DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN;
                    }
                    else
                    {
                        connection = (input == 'A') ? DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN : DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN;
                    }
                }
                else if (mode == DSP_MODE_DIFF_SHORTED)
                {
                    connection = (input == 'A') ? DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN : DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN;
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode for DSP_ABUS_TO_DUT path of the DIGHSB", 
                        *((const utl_PinSRec*)iter), IntS((int)connectStruct.Mode), __FILE__, __LINE__);
                }
                break;
			
            case DSP_TO_COAX1:
                connection = DIGHSB_CONN_COAX_USER;
                break;
            case DSP_TO_COAX2:
                connection = DIGHSB_CONN_COAX_SYS;
                break;
	    case DSP_TO_COAX3:
	        connection = DIGHSB_CONN_COAX_CAL;
		break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path for DIGHSB", 
                    *((const utl_PinSRec*)iter), IntS((int)path), __FILE__, __LINE__);
                break;
            }

            // Write values to legacy driver and save values to cache being sure to set cache to reflect disconnect of any
            // current connections on pins as that's what the legacy driver will do in hardware so we must update the cache
            // to show the disconnected state for any previous connection.
#ifdef TRACE_DIGHSB
#if 0
                printf("TRACE[DIGHSB]=> Making connection for resource '%s' {instance %d, terminal %c, input %c}\n", 
					DighsbResourceDescriptor->GetResourceNameFromInstance(instance), instance, terminal, input);
#endif
                printf("TRACE[DIGHSB]=> Calling LegacyDriver->Connect(%d, %d, %s, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE)\n", 
					slot, channel, (const char*)legacyEnum);
#endif
            STISTATUS status = LegacyDriver->Connect(slot, channel, connection, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE);
            if (status == STISTATUS_OK)
            {
                switch (path)
                {
                case DSP_TO_DUT:
					if (DSP_MODE_DIFF == mode ||
                    	DSP_MODE_DIFF_SHORTED == mode ||
                        DSP_MODE_DIFF_AC == mode)
                	{
					    SET_CACHE_2(ConnectStateDUTProperty, instance, CONNECT_ON);
            	        SET_CACHE_2(ConnectModeDUTProperty,  instance, mode);
                	}
                	else
                	{
	              		ConnectStateDUTProperty->SetCache(instance, CONNECT_ON);
	             	 	ConnectModeDUTProperty->SetCache(instance, mode);
                	}    
                    if (!ConnectStateCOAX1Property->IsRedundant(instance, CONNECT_OFF))    SET_CACHE_4(ConnectStateCOAX1Property,    instance, CONNECT_OFF);
                    if (!ConnectStateCOAX2Property->IsRedundant(instance, CONNECT_OFF))    SET_CACHE_4(ConnectStateCOAX2Property,    instance, CONNECT_OFF);
                    if (!ConnectStateCOAX3Property->IsRedundant(instance, CONNECT_OFF))    SET_CACHE_4(ConnectStateCOAX3Property,    instance, CONNECT_OFF);
                    if (!ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_OFF)) SET_CACHE_4(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF); 
					
                    break;
                case DSP_TO_COAX1:
		    SET_CACHE_4(ConnectStateCOAX1Property, instance, CONNECT_ON);
                    SET_CACHE_4(ConnectModeCOAX1Property,  instance, mode);
                    if (!ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF))      SET_CACHE_4(ConnectStateDUTProperty,      instance, CONNECT_OFF);
                    if (!ConnectStateCOAX2Property->IsRedundant(instance, CONNECT_OFF))    SET_CACHE_4(ConnectStateCOAX2Property,    instance, CONNECT_OFF);
                    if (!ConnectStateCOAX3Property->IsRedundant(instance, CONNECT_OFF))    SET_CACHE_4(ConnectStateCOAX3Property,    instance, CONNECT_OFF);
                    if (!ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_OFF)) SET_CACHE_4(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF);
				
                    break;
                case DSP_TO_COAX2:
		    SET_CACHE_4(ConnectStateCOAX2Property, instance, CONNECT_ON);
                    SET_CACHE_4(ConnectModeCOAX2Property,  instance, mode);
                    if (!ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF))      SET_CACHE_4(ConnectStateDUTProperty,      instance, CONNECT_OFF);
                    if (!ConnectModeCOAX1Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX1Property,    instance, CONNECT_OFF);
                    if (!ConnectModeCOAX3Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX3Property,    instance, CONNECT_OFF);
                    if (!ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_OFF)) SET_CACHE_4(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF);
					
                    break;
                case DSP_TO_COAX3:
		    SET_CACHE_4(ConnectStateCOAX3Property, instance, CONNECT_ON);
                    SET_CACHE_4(ConnectModeCOAX3Property,  instance, mode);
                    if (!ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF))      SET_CACHE_4(ConnectStateDUTProperty,      instance, CONNECT_OFF);
                    if (!ConnectModeCOAX1Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX1Property,    instance, CONNECT_OFF);
                    if (!ConnectModeCOAX2Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX2Property,    instance, CONNECT_OFF);
                    if (!ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_OFF)) SET_CACHE_4(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF);
					
                    break;
                case DSP_ABUS_TO_DUT:
					if (DSP_MODE_DIFF == mode ||
                    	DSP_MODE_DIFF_SHORTED == mode)
                	{
					    SET_CACHE_2(ConnectStateDUT_ABUSProperty, instance, CONNECT_ON);
		    			SET_CACHE_2(ConnectModeDUT_ABUSProperty,  instance, mode);
                	}
                	else
                	{
	              		ConnectStateDUT_ABUSProperty->SetCache(instance, CONNECT_ON);
	             	 	ConnectModeDUT_ABUSProperty->SetCache(instance, mode);
                	}    
                    if (!ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF))      SET_CACHE_4(ConnectStateDUTProperty,   instance, CONNECT_OFF);
                    if (!ConnectModeCOAX1Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX1Property, instance, CONNECT_OFF);
                    if (!ConnectModeCOAX2Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX2Property, instance, CONNECT_OFF);
                    if (!ConnectModeCOAX3Property->IsRedundant(instance, CONNECT_OFF))     SET_CACHE_4(ConnectStateCOAX3Property, instance, CONNECT_OFF);
                    break;
                }
            }
            else
            {
	        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Connect in legacy driver failed", 
				*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
            }
        }

#ifdef TRACE_DIGHSB
	printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_CONNECT::ConnectTask\n");
#endif

	DelayManager->QueueSystemDelay (1e-3);
    }

    // Handler for UTL_DSP_DISCONNECT_TASK
    void DisconnectTask(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& connectStruct, bool keepOffsetMode = false)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT 	channel = (*iter).GetBoardChannel();
            UINT 	slot    = (*iter).GetBoardSlot();
            UINT        pinIdx   = (*iter).GetPinIndex();
            SITE 	site     = (*iter).GetSite();
            int 	instance = (*iter).GetInstance();
	    
	    DSPConnectPathS path = connectStruct.Path[site][pinIdx];

            // If not redundant, then write to hardware and cache
            switch (path)
            {
            case DSP_TO_DUT:
                if (ConnectStateDUTProperty->IsRedundant(instance, CONNECT_OFF)) continue;
                break;
            case DSP_TO_COAX1:
                if (ConnectStateCOAX1Property->IsRedundant(instance, CONNECT_OFF)) continue;
                break;
            case DSP_TO_COAX2:
                if (ConnectStateCOAX2Property->IsRedundant(instance, CONNECT_OFF)) continue;
                break;
            case DSP_TO_COAX3:
                if (ConnectStateCOAX3Property->IsRedundant(instance, CONNECT_OFF)) continue;
                break;
				
            case DSP_ABUS_TO_DUT:
                if (ConnectStateDUT_ABUSProperty->IsRedundant(instance, CONNECT_OFF)) continue;
                break;
            }

			if ( DSP_OFFSET_DUT == OffsetModeProperty->GetCache( instance ) )
			{
				//	for safety, resetting offset mode to NONE if DSP_OFFSET_DUT
				//	if DSP_OFFSET_GND or DSP_OFFSET_DAC, leave it alone as per Envision
				//
				//	NOTE : if DSP::Disconnect was issued, keepOffsetMode is already false
				//
				keepOffsetMode = false;
			}
            // Write values to legacy driver and save values to cache
	    // (Upon disconnect, restore the mode to initialization value...DSP_MODE_SE)
			STISTATUS status = LegacyDriver->Disconnect(slot, channel, keepOffsetMode);
            if (status == STISTATUS_OK)
            {
	        SET_CACHE_4(ConnectStateDUTProperty     , instance, CONNECT_OFF);
		SET_CACHE_4(ConnectModeDUTProperty      , instance, DSP_MODE_SE);

		SET_CACHE_4(ConnectStateCOAX1Property   , instance, CONNECT_OFF);
		SET_CACHE_4(ConnectStateCOAX2Property   , instance, CONNECT_OFF);
		SET_CACHE_4(ConnectStateCOAX3Property   , instance, CONNECT_OFF);
		SET_CACHE_4(ConnectStateDUT_ABUSProperty, instance, CONNECT_OFF);
		SET_CACHE_4(ConnectModeCOAX1Property    , instance, DSP_MODE_SE);
		SET_CACHE_4(ConnectModeCOAX2Property    , instance, DSP_MODE_SE);
		SET_CACHE_4(ConnectModeCOAX3Property    , instance, DSP_MODE_SE);
		SET_CACHE_4(ConnectModeDUT_ABUSProperty , instance, DSP_MODE_SE);
		
				// The legacy driver disconnect blew away the offset in Envision:
				// Synchronize cache for offset mode and value if offsetMode set to DIGHSB_OFFSET_NONE
				//		which is now Unison behaviour; DSP_OFFSET_GND and DSP_OFFSET_INTERNAL should
				//		now be left alone by the disconnect when keepOffsetMode is true - this occurs
				//		for the Disconnect prior to Connect (CONNECT_REPLACE option)
				//
				StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
				StiDigHsbShadow*    shadow = board->GetShadowPtr();
				int					offsetMode = shadow->GetReference( channel ); 
				if ( DIGHSB_OFFSET_NONE == offsetMode )
				{
		SET_CACHE_4(OffsetProperty              , instance, 0.0);
					SET_CACHE_4(OffsetModeProperty, instance, DSP_OFFSET_NONE);
				}
            }
            else
            {
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Disconnect in legacy driver failed", 
						  *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
			}
        }
	DelayManager->QueueSystemDelay (1e-3);
    }

    // Write settings to hardware based upon task
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_CONNECT_STRUCT& connectStruct = (const UTL_DSP_CONNECT_STRUCT&) value;

        switch (connectStruct.Task)
        {
        case UTL_DSP_CONNECT_TASK : 
	    if ( CONNECT_REPLACE == connectStruct.Method )
	    {
	      DisconnectTask(pins, connectStruct, true);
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

static UTL_DIGHSB_PR_CONNECT* ConnectProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_DOWNCONVERSION
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Sets up downconversion by allowing specification of the carrier and intermediate frequency.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_DOWNCONVERSION : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGHSB_PR_DOWNCONVERSION(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validates settings (carrier and IF)
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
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
                UINT    pinIndex = (*iter).GetPinIndex(); 
                SITE    site     = (*iter).GetSite(); 
		UINT    instance = (*iter).GetInstance();

				float	intermediate = *intermediateFreqIter;
				float	carrier = *carrierFreqIter;

                // UNDO SPR 152820 if (fabs(intermediate) > fabs(carrier))
                if (intermediate > carrier)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The IF cannot be greater than the carrier frequency", 
				    *(const utl_PinSRec*)iter, "IF", FloatS(intermediate), 
				    "Carrier", FloatS(carrier), 
				    __FILE__, __LINE__); 
                    return false; 
                } 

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
        // Only baseline 3 and higher support downconversion
        if (hw_type == UnisonDriver->HWTypeDIGHSB_BL3)
        {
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
        }
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only DIGHSB baseline 3 and higher boards support digital downconversion", 
                hw_type, IntS(hw_type), __FILE__, __LINE__);
            return false;
        }

        return true;
    }

    // Handler for UTL_DSP_DOWNCONVERSION_ENABLE_TASK
    void EnableTask(const utl_IPinML& pins, const UTL_DSP_DOWNCONVERSION_STRUCT& downconvertStruct)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                slot    = (*iter).GetBoardSlot();
            UINT                channel = (*iter).GetBoardChannel();
            int                 pinIndex = (*iter).GetPinIndex();
            SITE                site = (*iter).GetSite();
            int                 instance = (*iter).GetInstance();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();

            // Get the specific values for carrier and IF for this pin/site combination
            float carrier = downconvertStruct.Carrier[site][pinIndex];
            float IF = downconvertStruct.IF[site][pinIndex];

            // Calculate the LO from carrier and IF
            float LO = carrier - IF;

            // No API available in legacy driver to set carrier explicitly, so we must do it through board shadow
            // (see Cadence syntax implementation set_dighsb_sample_rate_s in extm_dighsb_driver.cpp) 
            shadow->SetCarrierFrequency(channel, carrier);

            // If not redundant, then write to legacy driver and save to cache
            if ( !( CarrierProperty->IsRedundant(instance, carrier) 
		    && IFProperty->IsRedundant(instance, IF)
		    && DownconversionStatusProperty->IsRedundant(instance, true) ) )
            {
                // Set the LO through the legacy driver (set the ADC rate to clock frequency to indicate it's not relevant)
                LegacyDriver->EnableDDC(slot, channel);
                STISTATUS stiStatus = LegacyDriver->SetLoFrequency(slot, channel, LO, shadow->GetClockFreq());
                if (stiStatus == STISTATUS_OK)
                {
		    SET_CACHE_4(CarrierProperty             , instance, carrier);
		    SET_CACHE_4(IFProperty                  , instance, IF);
		    SET_CACHE_4(DownconversionStatusProperty, instance, true);
		    SET_CACHE_4(ConverterRateProperty,        instance, shadow->GetClockFreq());
		    SET_CACHE_4(DigitalFilterProperty,        instance, 0.44* shadow->GetClockFreq() / (shadow->GetDecimationRatio(channel) ? shadow->GetDecimationRatio(channel) : 1));
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetLoFrequency in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }

    // Handler for UTL_DSP_DOWNCONVERSION_DISABLE_TASK
    void DisableTask(const utl_IPinML& pins)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    slot    = (*iter).GetBoardSlot();
            UINT    channel = (*iter).GetBoardChannel();
            int     instance = (*iter).GetInstance();
            
            STISTATUS stiStatus = LegacyDriver->DisableDDC(slot, channel);     
            if (stiStatus == STISTATUS_OK)
	    {
	        SET_CACHE_4(CarrierProperty             , instance, 0.0);
		SET_CACHE_4(IFProperty                  , instance, 0.0);
		SET_CACHE_4(DownconversionStatusProperty, instance, false);
	    }
	    else
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisableDDC in legacy driver failed", 
                    *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
            }
        }
    }

    // Writes settings to hardware (carrier and IF)
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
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

static UTL_DIGHSB_PR_DOWNCONVERSION* DownconversionProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_MARKER 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Writes marker settings to hardware. 
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{
private:

    // Private validation method used by both Validate variants.
    bool ValidateCommon(const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_MARKER_STRUCT& markerStruct = (const UTL_DSP_MARKER_STRUCT&) value;

        // The UTL_DSP_MARKER_LOAD_TASK task is not valid for DIGHSB
        if (markerStruct.Task == UTL_DSP_MARKER_LOAD_TASK)
        {
            // Not allowed for DIGHSB therefore this task shouldn't ever appear for this physical driver
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the DIGHSB", 
                NO_SITES, IntS((int)markerStruct.Task), __FILE__, __LINE__);
            return false;
        }

        // Only DSP_MARKER_1 or DSP_MARKER_ALL are accepted 
        if (markerStruct.Marker != DSP_MARKER_1 && markerStruct.Marker != DSP_MARKER_ALL)
        {
            // Not allowed for DIGHSB therefore this task shouldn't ever appear for this physical driver
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid marker for the DIGHSB", 
                NO_SITES, IntS((int)markerStruct.Marker), __FILE__, __LINE__);
            return false;
        }
  
        return true;
    }

public:

    // Constructor
    UTL_DIGHSB_PR_MARKER(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        return ValidateCommon(value);
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        return ValidateCommon(value);
    }

    // UTL_DSP_MARKER_ENABLE_TASK
    void EnableTask (const utl_IPinML& pins)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    slot = (*iter).GetBoardSlot();
            UINT    channel = (*iter).GetBoardChannel();
            int     instance = (*iter).GetInstance();

            // If not redundant, write to legacy driver and save to cache
            if (!MarkerStateProperty->IsRedundant(instance, true))
            {
                STISTATUS status = LegacyDriver->EnableMarker(slot, channel);
                if (status == STISTATUS_OK)
                {
		    SET_CACHE_4(MarkerStateProperty, instance, true);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to EnableMarker in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }

    // UTL_DSP_MARKER_DISABLE_TASK
    void DisableTask (const utl_IPinML& pins)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT 		slot = (*iter).GetBoardSlot();
            UINT 		channel = (*iter).GetBoardChannel();
            int     	instance = (*iter).GetInstance();
			STISTATUS 	status;
			
            // If not redundant, write to legacy driver and save to cache
            if (!MarkerStateProperty->IsRedundant(instance, false))
            {
				// Clear marker data
                status = LegacyDriver->ClearMarker(slot, channel, 0, DIGHSB_REG_SPACE);
                if (status != STISTATUS_OK) 
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ClearMarker in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
                
				// Disable marker
				status = LegacyDriver->DisableMarker(slot, channel);
                if (status == STISTATUS_OK) 
                {
		    SET_CACHE_4(MarkerStateProperty, instance, false);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisableMarker in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }

    // Write settings to hardware based upon task
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_MARKER_STRUCT& markerStruct = (const UTL_DSP_MARKER_STRUCT&) value;

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_MARKER::Write(Task=%d)\n", (int)markerStruct.Task);
#endif

        switch (markerStruct.Task)
        {
        case UTL_DSP_MARKER_ENABLE_TASK : 
            EnableTask(pins);            
            break;
        case UTL_DSP_MARKER_DISABLE_TASK : 
            DisableTask(pins);            
            break;
        case UTL_DSP_MARKER_GET_STATE_TASK : 
            // No hardware access needed here since marker state is cached            
            break;
        case UTL_DSP_MARKER_READ_TASK : 
            // Simply keep a copy of the simulation data around for use by UTL_DSP_PR_MARKER_DATA property if we are in simulation
            // mode.  Note that all marker data is read in the UTL_DSP_PR_MARKER_DATA property's get function.
            if (SimulatingDIGHSB())
            {
                MarkerSimData = &(markerStruct.Data);
            }
            break;
	    default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_MARKER::Write\n");
#endif
    }
};

static UTL_DIGHSB_PR_MARKER* MarkerProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_SAMPLE_CLOCK 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Supports the generic DSP driver's API for controlling the sample clock.  

// The sample clock source for the DIGHSB can be set to any of the following choices: DSP_CLOCK_SYNCBUS, DSP_CLOCK_INTERNAL, 
// DSP_CLOCK_DUT or DSP_CLOCK_EXTERNAL.  Any other sample clock source is considered invalid and is checked by the method
// UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE::Validate(). The generic DSP driver contains the SetClockSource() API which will allow 
// selection of DSP_CLOCK_INTERNAL, DSP_CLOCK_DUT or DSP_CLOCK_EXTERNAL.  To select the SyncBus as the clock source, the 
// SetClockSourceSyncRef() API must be used which allows an additional SyncRef string to be specified.
//
// The sample clock reference can be set only to DSP_CLOCK_REF_AUTO for the DIGHSB.  Any other sample clock reference is 
// considered invalid and is caught by the UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE::Validate() method.  The generic DSP driver
// provides the SetClockReference() API to specify the clock reference.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_SAMPLE_CLOCK : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGHSB_PR_SAMPLE_CLOCK(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_SAMPLE_CLOCK_STRUCT& sampleClock =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
        bool isValid = true;
  
        switch (sampleClock.Task)
        {
        case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK:
            isValid = PropertyMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, pins, 
							DSPClockSourceM1D(pins.GetNumPins(), DSPClockSourceM(sampleClock.Source)));
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK:
            isValid = PropertyMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, pins, 
							DSPClockRefM1D(pins.GetNumPins(), DSPClockRefM(sampleClock.Reference)));
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK:
            // Not allowed for DIGHSB therefore these tasks shouldn't ever appear for this physical driver
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the DIGHSB", 
                NO_SITES, IntS((int)sampleClock.Task), __FILE__, __LINE__);
            return false;
        }

        return isValid;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_SAMPLE_CLOCK_STRUCT& clockStruct =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
        bool isValid = true;
  
        switch (clockStruct.Task)
        {
        case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK:
            isValid = SampleClockSourceProperty->Validate(hw_type, clockStruct.Source); 
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK:
            isValid = SampleClockReferenceProperty->Validate(hw_type, clockStruct.Reference); 
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK:
            // Not allowed for DIGHSB therefore these tasks shouldn't ever appear for this physical driver
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for the DIGHSB", 
                hw_type, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        return isValid;
    }

    // UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK
    void SourceTask (const utl_IPinML& pins, const DSPClockSourceS& clockSource)
    {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_SAMPLE_CLOCK::SourceTask\n");
#endif

        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    channel = (*iter).GetBoardChannel();
            UINT    slot    = (*iter).GetBoardSlot();
            int     instance = (*iter).GetInstance();

            // If not redundant, then write to hardware and cache
            if (!SampleClockSourceProperty->IsRedundant(instance, clockSource))
            {
                DIGHSB_CLKSEL   legacyClockSource = DIGHSB_CLKSEL_NONE;

                // Translate the clock settings to hardware enumeration
                if (clockSource == DSP_CLOCK_INTERNAL) legacyClockSource = DIGHSB_CLKSEL_DDS;
                //                else if (clockSource == DSP_CLOCK_DUT) legacyClockSource = DIGHSB_CLKSEL_EXT_DUT;
                //                else if (clockSource == DSP_CLOCK_EXTERNAL) legacyClockSource = DIGHSB_CLKSEL_EXT_SYS;
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid clock source", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    continue;
                }

                // Write to hardware and cache
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> Calling LegacyDriver->SelectClock(%d, %d)\n", slot, legacyClockSource);
#endif
                STISTATUS status = LegacyDriver->SelectClock(slot, legacyClockSource);
                if (status == STISTATUS_OK)
                {
		    SET_CACHE_4(SampleClockSourceProperty, instance, clockSource);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SelectClock in legacy driver failed", 
                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_SAMPLE_CLOCK::SourceTask\n");
#endif
    }


    // Write settings to hardware based upon task
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_SAMPLE_CLOCK_STRUCT& clockStruct = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
        switch (clockStruct.Task)
        {
        case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK : 
            SourceTask(pins, clockStruct.Source);            
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK : 
            // DIGHSB only allows default of DSP_CLOCK_REF_AUTO so ignore any attempt to modify this 
            break;
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK : 
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGHSB does not allow sample clock reference to be modified", 
					UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            break;
	    default:
            // Any new tasks defined will be silently ignored by DIGHSB unless Unison developers add functionality to handle it
            break;
        }
    }
};

static UTL_DIGHSB_PR_SAMPLE_CLOCK* SampleClockProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_TRIGGER_CONNECT 
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Makes or breaks trigger connections. The DIGHSB only supports SyncBus based triggering, not DUT or INTERNAL trigger 
// sources.  The generic DSP supports the ConnectTrigger and ConnectDUTTrigger APIs, but only the ConnectTrigger API, 
// which supports triggering via the SyncBus, is supported by the DIGHSB.  In addition, only three types of triggers 
// are supported by the DIGHSB: start, step and loop triggers.  Any other trigger type will produce a fault.
//
// DEVELOPMENT_STATUS: COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{

private:

    //Validation of trigger source and trigger type 
    bool ValidateTriggerSourceAndTriggerType(const UTL_DSP_TRIGGER_CONNECT_STRUCT& triggerStruct) const
    {
        // Check that the task is supported by DIGHSB.  This will indicate the trigger source (SyncBus, DUT or Internal) and 
        // the DIGHSB only supports the SyncBus trigger source.  We'll also allow the disconnect task of course.
        if (triggerStruct.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The DIGHSB does not support DUT based triggers, only SyncBus triggers are supported.", 
			    UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return false;
        }
		// now supports INTERNL_TRIGGER for RF32
        else if (triggerStruct.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
        {
			// Check that the trigger type is valid for DIGHSB instrument which only supports START, STEP and LOOP trigger types.
			if (triggerStruct.Type != DSP_TRIGGER_START) 
			{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The DIGHSB does not support internal triggers, only SyncBus triggers are supported.", 
			    UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return false;
        }
        }
        // Check that the trigger type is valid for DIGHSB instrument which only supports START, STEP and LOOP trigger types.
		//	else if (triggerStruct.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
        {
        if ((triggerStruct.Type != DSP_TRIGGER_START) 
            && (triggerStruct.Type != DSP_TRIGGER_STEP)
            && (triggerStruct.Type != DSP_TRIGGER_LOOP)) 
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid trigger type for DIGHSB.", UTL_VOID, NO_SITES, 
                "Property", GetName(), "Task", IntS(triggerStruct.Task), __FILE__, __LINE__);
            return false;
        }
		}
        return true;
    }

public:

    // Constructor
    UTL_DIGHSB_PR_TRIGGER_CONNECT(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_TRIGGER_CONNECT_STRUCT& triggerStruct =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

        // Validate the trigger source and type.
        if (!ValidateTriggerSourceAndTriggerType(triggerStruct)) return false;

        // Validate syncref members of property only when task is to connect to SyncBus. 
        if (triggerStruct.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
        {
            DSPTriggerEventM1D event(pins.GetNumPins(), DSPTriggerEventM(triggerStruct.Event));
            StringM1D syncref(pins.GetNumPins(), StringM(triggerStruct.SyncRef));
            if (triggerStruct.Type == DSP_TRIGGER_START)
            {
                if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_START, pins, event) ||
                    !PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START, pins, syncref))
                {
                    return false;
                }
            }
            else if (triggerStruct.Type == DSP_TRIGGER_STEP)
            {
                if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_STEP, pins, event) ||
                    !PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STEP, pins, syncref))
                {
                    return false;
                }
            }
			else
            {
                if (!PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_LOOP, pins, event) ||
                    !PropertyMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCREF_LOOP, pins, syncref))
                {
                    return false;
                }
            }
        }
        
        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_TRIGGER_CONNECT_STRUCT& triggerStruct =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

        // Validate the trigger source and type.
        if (!ValidateTriggerSourceAndTriggerType(triggerStruct)) return false;

        // Validate syncref members of property only when connecting to SyncBus. 
        if (triggerStruct.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
        {
            //StringM1D syncref(pins.GetNumPins(), StringM(triggerStruct.SyncRef));
            if (triggerStruct.Type == DSP_TRIGGER_START)
            {
                if (!TriggerSyncrefStartProperty->Validate(hw_type, triggerStruct.SyncRef))
                {
                    return false;
                }
            }
            else if (triggerStruct.Type == DSP_TRIGGER_STEP)
            {
                if (!TriggerSyncrefStepProperty->Validate(hw_type, triggerStruct.SyncRef))
                {
                    return false;
                }
            }
            else
            {
                if (!TriggerSyncrefLoopProperty->Validate(hw_type, triggerStruct.SyncRef))
                {
                    return false;
                }
            }
        }
        
        return true;
    }

    // UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
    void ConnectSyncbusTask (const utl_IPinML& pins, const DSPTriggerTypeS& type, const StringS& syncref, const IntM1D& syncLine)
    {
        utl_IPinMLIter      iter;
        utl_IRIntM1DIter    valueIter(syncLine, iter);
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT            channel = (*iter).GetBoardChannel();
            UINT            slot    = (*iter).GetBoardSlot();
            int             instance = (*iter).GetInstance();
            SYNCBUS_LINE    syncLine = (SYNCBUS_LINE)(*valueIter);

            // Handle both start and step triggers.  We only check the status and syncref properties for redundancy
            // since the source and event properties are always fixed at a single choice (DSP_TRIGGER_SYNCBUS and
            // DSP_TRIGGER_RISING respectively)
            if (type == DSP_TRIGGER_START)
            {
                if (!TriggerStatusStartProperty->IsRedundant(instance, true) ||
                    !TriggerSyncrefStartProperty->IsRedundant(instance, syncref))
                {
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DIGHSB_SYNC_START, syncline=%d)\n", 
                           slot, channel, (*valueIter));
#endif

                    STISTATUS status = LegacyDriver->ConnectSyncTrigger(slot, channel, DIGHSB_SYNC_START, syncLine);
                    if (status == STISTATUS_OK) 
                    { 
		        SET_CACHE_4(TriggerStatusStartProperty , instance, CONNECT_ON); 
                        SET_CACHE_4(TriggerStatusStepProperty  , instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerStatusLoopProperty  , instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerSyncrefStartProperty, instance, syncref); 
                        SET_CACHE_4(TriggerSyncrefStepProperty,  instance,  "");
                        SET_CACHE_4(TriggerSyncrefLoopProperty,  instance,  ""); 
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectSyncTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            else if (type == DSP_TRIGGER_STEP)
            {
                if (!TriggerStatusStepProperty->IsRedundant(instance, true) ||
                    !TriggerSyncrefStepProperty->IsRedundant(instance, syncref))
                {
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DIGHSB_SYNC_SINGLESTEP, syncline=%d)\n", 
                           slot, channel, (*valueIter));
#endif

                    STISTATUS status = LegacyDriver->ConnectSyncTrigger(slot, channel, DIGHSB_SYNC_SINGLESTEP, syncLine);
                    if (status == STISTATUS_OK) 
                    { 
		        SET_CACHE_4(TriggerStatusStartProperty, instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerStatusStepProperty , instance, CONNECT_ON);
                        SET_CACHE_4(TriggerStatusLoopProperty , instance, CONNECT_OFF);
                        SET_CACHE_4(TriggerSyncrefStartProperty,instance, ""); 
                        SET_CACHE_4(TriggerSyncrefStepProperty, instance, syncref);
                        SET_CACHE_4(TriggerSyncrefLoopProperty, instance,  ""); 
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectSyncTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            else if (type == DSP_TRIGGER_LOOP) 
            { 
                if (!TriggerStatusLoopProperty->IsRedundant(instance, true) ||
                    !TriggerSyncrefLoopProperty->IsRedundant(instance, syncref))
                { 
#ifdef TRACE_DIGHSB
                        printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectSyncTrigger(slot=%d, channel=%d, DIGHSB_SYNC_TRIGGER, syncline=%d)\n", 
                               slot, channel, (*valueIter));
#endif
                    STISTATUS status = LegacyDriver->ConnectSyncTrigger(slot, channel, DIGHSB_SYNC_TRIGGER, syncLine);
                    if (status == STISTATUS_OK) 
                    { 
						SET_CACHE_4(TriggerStatusStartProperty,  instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerStatusStepProperty,   instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerStatusLoopProperty,   instance, CONNECT_ON); 
                        SET_CACHE_4(TriggerSyncrefStartProperty, instance, ""); 
                        SET_CACHE_4(TriggerSyncrefStepProperty,  instance, ""); 
                        SET_CACHE_4(TriggerSyncrefLoopProperty,  instance, syncref); 
                    } 
                    else 
                    { 
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectSyncTrigger in legacy driver failed",  
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__); 
                    } 
                } 
            } 
        }
    }

    // UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK
    void ConnectInternalTriggerTask (const utl_IPinML& pins, const DSPTriggerTypeS& type)
    {
        utl_IPinMLIter      iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT            channel = (*iter).GetBoardChannel();
            UINT            slot    = (*iter).GetBoardSlot();
            int             instance = (*iter).GetInstance();

            if (type == DSP_TRIGGER_START)
            {
	        if (!TriggerStatusStartProperty->IsRedundant(instance, true))
                {
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectInternalTrigger(slot=%d, channel=%d, DIGHSB_SYNC_START)\n", 
                           slot, channel);
#endif

                    STISTATUS status = LegacyDriver->ConnectInternalTrigger(slot, channel, DIGHSB_SYNC_START);
                    if (status == STISTATUS_OK) 
                    { 
		        SET_CACHE_4(TriggerStatusStartProperty,  instance, CONNECT_ON); 
                        SET_CACHE_4(TriggerSyncrefStartProperty, instance, ""); 
                        SET_CACHE_4(TriggerStatusStepProperty,   instance, CONNECT_OFF); 
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectInternalTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            else if (type == DSP_TRIGGER_STEP)
            {
	        if ( TriggerStatusStepProperty->IsRedundant(instance, true) )
                {
#ifdef TRACE_DIGHSB
                    printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectInternalTrigger(slot=%d, channel=%d, DIGHSB_SYNC_SINGLESTEP)\n", 
                           slot, channel);
#endif

                    STISTATUS status = LegacyDriver->ConnectInternalTrigger(slot, channel, DIGHSB_SYNC_SINGLESTEP);
                    if (status == STISTATUS_OK) 
                    { 
		        SET_CACHE_4(TriggerStatusStartProperty, instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerStatusStepProperty,  instance, CONNECT_ON);
                        SET_CACHE_4(TriggerSyncrefStepProperty, instance, "");
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectInternalTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            else if (type == DSP_TRIGGER_LOOP) 
            { 
                //if (!TriggerStatusStepProperty->IsRedundant(instance, true))
                { 
#ifdef TRACE_DIGHSB
		  printf("TRACE[DIGHSB]=> calling LegacyDriver->ConnectInternalTrigger(slot=%d, channel=%d, DIGHSB_SYNC_TRIGGER)\n",
			 slot, channel);
#endif

                    STISTATUS status = LegacyDriver->ConnectInternalTrigger(slot, channel, DIGHSB_SYNC_TRIGGER);
                    if (status == STISTATUS_OK) 
                    { 
		        SET_CACHE_4(TriggerStatusStartProperty,  instance, CONNECT_ON); 
			SET_CACHE_4(TriggerStatusStepProperty,   instance, CONNECT_OFF); 
			SET_CACHE_4(TriggerSyncrefStartProperty, instance, ""); 
                    } 
                    else 
                    { 
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectInternalTrigger in legacy driver failed",  
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__); 
                    } 
                } 
            } 
        }
    }


    // UTL_DSP_TRIGGER_DISCONNECT_TASK
    void DisconnectTask (const utl_IPinML& pins, const DSPTriggerTypeS& type)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT                channel = (*iter).GetBoardChannel();
            UINT                slot    = (*iter).GetBoardSlot();
            int                 instance = (*iter).GetInstance();

            // Handle both start and step triggers.  We only check the status property for redundancy since the syncref
            // is irrelevant when disconnecting and the source and event properties are always fixed at a single choice 
            // (DSP_TRIGGER_SYNCBUS and DSP_TRIGGER_RISING respectively)
            if (type == DSP_TRIGGER_START)
            {
                if (!TriggerStatusStartProperty->IsRedundant(instance, false))
                {
                    STISTATUS status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_START);
                    if (status == STISTATUS_OK)
                    {
		        SET_CACHE_4(TriggerStatusStartProperty,  instance, CONNECT_OFF);
			SET_CACHE_4(TriggerSyncrefStartProperty, instance, "");
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }       
            }
            else if (type == DSP_TRIGGER_STEP)
            {
                if (!TriggerStatusStepProperty->IsRedundant(instance, false))
                {
                    STISTATUS status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_SINGLESTEP);
                    if (status == STISTATUS_OK)
                    {
		        SET_CACHE_4(TriggerStatusStepProperty,  instance, CONNECT_OFF);
			SET_CACHE_4(TriggerSyncrefStepProperty, instance, "");
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            else if (type == DSP_TRIGGER_LOOP)
            {
                if (!TriggerStatusLoopProperty->IsRedundant(instance, false))
                {
                    STISTATUS status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_TRIGGER);
                    if (status == STISTATUS_OK)
                    {
                        SET_CACHE_4(TriggerStatusLoopProperty,   instance, CONNECT_OFF); 
                        SET_CACHE_4(TriggerSyncrefLoopProperty,  instance, ""); 
                    }
                    else
                    {
                        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
                                        *((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }

	    // disconnect internal trigger; no need to check status - always returns STISTATUS_OK
	    LegacyDriver->DisconnectInternalTrigger(slot, channel);
        }
    }
        

    // Initializes triggers for passed pins by disconnecting triggers on those pins.  Also, for DIGHSB the 
    // only valid trigger source is DSP_TRIGGER_SYNCBUS and the only valid event is DSP_TRIGGER_RISING so
    // those are setup by default upon initialization.

    void Initialize (const utl_IPinML& pins)
    {
        utl_IPinMLIter iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT        channel = (*iter).GetBoardChannel();
            UINT        slot    = (*iter).GetBoardSlot();
            int         instance = (*iter).GetInstance();
            STISTATUS   status;

            // Call legacy driver to disconnect the start trigger.
            status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_START);
            if (status == STISTATUS_OK)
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
            status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_SINGLESTEP);
            if (status == STISTATUS_OK)
            {
	        SET_CACHE_4(TriggerStatusStepProperty , instance, CONNECT_OFF);
                SET_CACHE_4(TriggerSourceStepProperty , instance, DSP_TRIGGER_SYNCBUS);
                SET_CACHE_4(TriggerEventStepProperty  , instance, DSP_TRIGGER_RISING);
                SET_CACHE_4(TriggerSyncrefStepProperty, instance, "");
            }
            else
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
                                *((const utl_PinSRec*)iter), "Source", StringS("SyncBus"), "Type", StringS("Step"), __FILE__, __LINE__);
            }

            // Call legacy driver to disconnect the loop trigger.
            status = LegacyDriver->DisconnectSyncTrigger(slot, channel, DIGHSB_SYNC_TRIGGER);
            if (status == STISTATUS_OK)
            {
				SET_CACHE_4(TriggerStatusLoopProperty , instance, CONNECT_OFF);
                SET_CACHE_4(TriggerSourceLoopProperty , instance, DSP_TRIGGER_SYNCBUS);
                SET_CACHE_4(TriggerEventLoopProperty,   instance, DSP_TRIGGER_RISING);
                SET_CACHE_4(TriggerSyncrefLoopProperty, instance, "");
            }
            else
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncTrigger in legacy driver failed", 
                                *((const utl_PinSRec*)iter), "Source", StringS("SyncBus"), "Type", StringS("Loop"), __FILE__, __LINE__);
            }

	    // disconnect from internal trigger; no need to check status - always returns STISTATUS_OK
	    LegacyDriver->DisconnectInternalTrigger(slot, channel);
        }
    } 

    // Write settings to hardware based on task
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_TRIGGER_CONNECT_STRUCT& triggerStruct = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

        // Process the task in structure
        switch (triggerStruct.Task)
        {
        case UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK : 
            ConnectSyncbusTask(pins, triggerStruct.Type, triggerStruct.SyncRef, triggerStruct.SyncLine);  
            break;
        case UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK :
            ConnectInternalTriggerTask(pins, triggerStruct.Type);  
            break;
        case UTL_DSP_TRIGGER_DISCONNECT_TASK : 
            DisconnectTask(pins, triggerStruct.Type);      
            break;
        }
    }
};

static UTL_DIGHSB_PR_TRIGGER_CONNECT* TriggerConnectProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_WAVEFORM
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
class UTL_DIGHSB_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
public:

    // Constructor
    UTL_DIGHSB_PR_WAVEFORM(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_WAVEFORM_STRUCT& waveformStruct =(const UTL_DSP_WAVEFORM_STRUCT&) value;
  
        return true;
    }

    // Hardware type validation
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_WAVEFORM_STRUCT& waveformStruct = (const UTL_DSP_WAVEFORM_STRUCT&) value;

        return true;
    }

    // UTL_DSP_WAVEFORM_DEFINE_TASK
    void WaveformDefineTask (UTL_DSP_WAVEFORM* waveform) 
    {
        // Nothing done here as we'll create waveforms in the Prepare statement, but placeholder here for future use
    }

    // UTL_DSP_WAVEFORM_DELETE_TASK
    void WaveformDeleteTask (UTL_DSP_WAVEFORM* waveform) 
    {
        // Nothing done here as Step Tech drivers don't allow for deletion of waveforms
    }

    // UTL_DSP_WAVEFORM_DELETE_ALL_TASK
    void WaveformDeleteAllTask () 
    {
        // Nothing done here as Step Tech drivers don't allow for deletion of waveforms
    }

    // Process command for synchronization with waveforms in generic driver
    void Write (const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&) value;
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

static UTL_DIGHSB_PR_WAVEFORM* WaveformProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_WAVEFORM_READ
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ
// 
// Initiates a read operation of waveform data from hardware. Doesn't collect data from instrument, just initiates the read
// within the DIGHSB which must subsequently be read via the UTL_DSP_PR_WAVEFORM_DATA property.  The generic DSP driver will
// utilize both the UTL_DIGHSB_PR_WAVEFORM_READ and UTL_DSP_PR_WAVEFORM_DATA properties in that order within a single API
// call.  Therefore, this property can save a pointer to the waveform read settings that will be later used by the 
// UTL_DSP_PR_WAVEFORM_DATA property.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
{
public:

    // Constructor
    UTL_DIGHSB_PR_WAVEFORM_READ(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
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

    // Writes command to hardware that reads data into physical driver buffer (later used by UTL_DIGHSB_PR_WAVEFORM_DATA)
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        // Save the settings for read (like offset and count) that will be used by UTL_DIGHSB_PR_WAVEFORM_DATA property
        MostRecentWaveformReadSettings = &((const UTL_DSP_WAVEFORM_READ_STRUCT&)value);
    }
};

static UTL_DIGHSB_PR_WAVEFORM_READ* WaveformReadProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_WAVEFORM_SETUP_READ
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
class UTL_DIGHSB_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
    const UTL_DSP_WAVEFORM*   waveform;

public:

    // Constructor
    UTL_DIGHSB_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML(id, description) 
    {
    }

    // Validation of waveform in structure
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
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
    void ReadBandRejectTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
        setupReadStruct.BandRejectFilter = DSPFilterTypeM1D(pins.GetNumPins(), DSP_FILTER_BYPASS);
    }

    // UTL_DSP_WAVEFORM_SETUP_FILTER_TASK
    void ReadFilterTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
        DSPFilterTypeM1D    filter(pins.GetNumPins(), DSP_FILTER_BYPASS);
        utl_IPinMLIter  	iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    	        slot    = (*iter).GetBoardSlot();
            UINT    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();

            // Get the resolved filter choice from the hardware and pass back to user.
            DIGHSB_FILTER    resolvedFilter = shadow->GetFilter(channel);
            if (resolvedFilter == DIGHSB_FILTER_NONE || resolvedFilter == DIGHSB_FILTER_BYPASS) 
			{
				filter[site][pinIndex] = DSP_FILTER_BYPASS;
			}
            else if (resolvedFilter == DIGHSB_FILTER_40MHZ || resolvedFilter == DIGHSB_FILTER_28MHZ || resolvedFilter == DIGHSB_FILTER_22MHZ) 
			{
				filter[site][pinIndex] = DSP_FILTER_LOW_PASS;
			}
    		else
    		{
        		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to GetFilter in legacy driver returned an invalid filter", 
	        		*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
    		}
        }

        setupReadStruct.Filter = filter;
    }

    // UTL_DSP_WAVEFORM_SETUP_FILTER_FREQUENCY_TASK
    void ReadFilterFrequencyTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
        FloatM1D        filterFrequency(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    	        slot    = (*iter).GetBoardSlot();
            UINT    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();
			float               resolvedFilterFrequency;

            // Get the resolved filter choice from the hardware and convert to a filter frequency to pass back to user.
            DIGHSB_FILTER    resolvedFilter = shadow->GetFilter(channel);
            if (resolvedFilter == DIGHSB_FILTER_NONE || resolvedFilter == DIGHSB_FILTER_BYPASS) 
			{
				resolvedFilterFrequency = 0.0;
			}
            else if (resolvedFilter == DIGHSB_FILTER_40MHZ) 
			{
				resolvedFilterFrequency = 40e6;
			}
            else if (resolvedFilter == DIGHSB_FILTER_28MHZ) 
			{
				resolvedFilterFrequency = 28e6;
			}
            else if (resolvedFilter == DIGHSB_FILTER_22MHZ) 
			{
				resolvedFilterFrequency = 22e6;
			}
    		else
    		{
        		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to GetFilter in legacy driver returned an invalid filter", 
	        		*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
    		}

    		filterFrequency[site][pinIndex] = resolvedFilterFrequency;
        }

        setupReadStruct.FilterFrequency = filterFrequency;
    }

    // UTL_DSP_WAVEFORM_SETUP_RANGE_TASK
    void ReadRangeTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct) 
    {
        FloatM1D        range(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    	        slot    = (*iter).GetBoardSlot();
            UINT    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();
			float               resolvedRange;

            // Get the range from the hardware's shadow memory and convert to a voltage value
            DIGHSB_RANGE        shadowRange = shadow->GetRange(channel);
            if (shadowRange == DIGHSB_RANGE_NONE) resolvedRange = 0.0; 
            else if (shadowRange == DIGHSB_RANGE_75MV) resolvedRange = 0.075; 
            else if (shadowRange == DIGHSB_RANGE_100MV) resolvedRange = 0.100;
            else if (shadowRange == DIGHSB_RANGE_150MV) resolvedRange = 0.150;
            else if (shadowRange == DIGHSB_RANGE_200MV) resolvedRange = 0.200;
            else if (shadowRange == DIGHSB_RANGE_310MV) resolvedRange = 0.310;
            else if (shadowRange == DIGHSB_RANGE_400MV) resolvedRange = 0.400;
            else if (shadowRange == DIGHSB_RANGE_625MV) resolvedRange = 0.625;
            else if (shadowRange == DIGHSB_RANGE_875MV) resolvedRange = 0.875;
            else if (shadowRange == DIGHSB_RANGE_1_25V) resolvedRange = 1.250;
            else if (shadowRange == DIGHSB_RANGE_1_75V) resolvedRange = 1.750;
            else if (shadowRange == DIGHSB_RANGE_2_5V) resolvedRange = 2.500;
            else if (shadowRange == DIGHSB_RANGE_3_5V) resolvedRange = 3.500;
            else if (shadowRange == DIGHSB_RANGE_5V) resolvedRange = 5.000;
		    else
    		{
        		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to GetRange in legacy driver returned an invalid voltage range", 
	        		*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
    		}

            // Write the resolved range from hardware into the structure that will be returned to user.
			range[site][pinIndex] = resolvedRange;
        }

        setupReadStruct.Range = range;
    }

    // UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
    void ReadSampleRateTask (const utl_IPinML& pins, UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& setupReadStruct )
    {
        FloatM1D        sampleRate(pins.GetNumPins(), 0.0F);
        utl_IPinMLIter  iter;
        for (iter = pins.Begin(); !iter.End(); iter++)
        {
            UINT    	        slot    = (*iter).GetBoardSlot();
            UINT    	        channel = (*iter).GetBoardChannel();
            SITE                site = (*iter).GetSite();
            int                 pinIndex = (*iter).GetPinIndex();
            StiDigHsbBoard*     board = LegacyDriver->GetBoard(slot);
            StiDigHsbShadow*    shadow = board->GetShadowPtr();

            // Get the sample rate from the hardware
            sampleRate[site][pinIndex] = shadow->GetSampleRate(channel);
        }

        setupReadStruct.SampleRate = sampleRate;
    }

    // Read waveform settings from hardware
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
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

namespace {
UTL_DIGHSB_PR_WAVEFORM_SETUP_READ* WaveformSetupReadProperty = NULL;

struct PrepareInfo {
  bool prepareFlag;
  char waveName[64];
  unsigned  instance;
};
PrepareInfo *prepareInfo;
}

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_START
// ATOMIC PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE
// 
// Starts the digitizer hardware up.  The value is superfluous and isn't cached.  What the UTL_DIGHSB_PR_START property really 
// uses is the Write() method to send a signal to start the hardware.  The legacy driver Start method also takes UTP averages,
// as well as step and start trigger flags.
//
// DEVELOPMENT_STATUS : COMPLETE
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_START: public UTL_PROPERTY_INT_PINML
{
public:   

    // Constructor
    UTL_DIGHSB_PR_START (UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) : 
        UTL_PROPERTY_INT_PINML(id, description),
        maxBoards(maxBoards)
    {}

    // Writes simply starts the digitizer hardware running for all selected and prepared waveforms 
    void Write (const utl_IPinML& pins, const int& value) 
    {
        DelayManager->WaitForSystem();

#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_START::Write\n");
#endif
        int const maxChannels(maxBoards * LTXC::MAX_CHANNELS_PER_BOARD_DIGHSB);
        bool channelStatus[maxChannels];
        bool boardStatus[maxBoards];

        for (int chNum = 0; chNum < maxChannels; ++chNum) channelStatus[chNum] = false;
        for (int board = 0; board < maxBoards; ++board) boardStatus[board] = false;

        // keep track of dighsb channels to be started
        // iterate thru selected pins and set flags on channels to be started
        for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++) 
        {
            // resolve nAP, nAN, nBP, nBN resouces to a single channel
            // i.e>  DIGHSB1AP, DIGHSB1AN, DIGHSB1AP and DIGHSB1AN to a resource 0;
            //       DIGHSB2AP, DIGHSB2AN, DIGHSB2AP and DIGHSB2AN to a resource 1;
            //       etc ....

            UINT channelNum = (*ipin).GetInstance() >> 2;  
            channelStatus[channelNum] = true;
        }

		for (utl_IPinMLIter iStartPin = pins.Begin(); !iStartPin.End(); iStartPin++)
		{
			UINT    slot        = (*iStartPin).GetBoardSlot();					           
			UINT    channel     = (*iStartPin).GetBoardChannel();  // 1 or 2			           
			int     instance    = (*iStartPin).GetInstance();					           
			int 	resource 	= instance >> 2;   // resource resolves to board_channel level
			int 	board 		= instance >> 3;   // resource resolves to board level
			int     hwType      = (*iStartPin).GetHardwareType();					   
			bool    dualSync    = false;								   
														      	     
			// if other channel has started already, it's in dual 					   
			// channel mode and no need to start second channel					   
			if (boardStatus[board])									   
				continue;
																				     
			// Check to see if the other channel on the board is slated to start as well 						     
			// if resource is even number, the other channel's resource is resource+1						     
			// if resource is odd  number, the other channel's resource is resource-1						     
			char waveName1[64];
			char waveName2[64];
			USHORT  UTPAvg1;
			USHORT  UTPAvg2;
			int instanceCh1 = (resource % 2 ? instance - 4 : instance);
			int instanceCh2 = (resource % 2 ? instance : instance + 4);

			if (channelStatus[resource] && channelStatus[resource + (resource % 2 ? -1 : 1)])
			{								
				channel = DIGHSB_CHAN_DUAL;
				dualSync = true;
				boardStatus[board] = true;
				strcpy(waveName1, SelectedWaveformsProperty->GetCache(instanceCh1));
				strcpy(waveName2, SelectedWaveformsProperty->GetCache(instanceCh2));
				UTPAvg1 = UTPAveragesProperty->GetCache(instanceCh1);
				UTPAvg2 = UTPAveragesProperty->GetCache(instanceCh2);
			}

			// Convert enumerations for triggering into booleans for use with legacy Start function					     
			bool    startTriggerDefined = (TriggerStatusStartProperty->GetCache(instance) == CONNECT_ON);				     
			bool    stepTriggerDefined = (TriggerStatusStepProperty->GetCache(instance) == CONNECT_ON);				     
			                													     
			STISTATUS status = STISTATUS_ERROR;
			if (channel == DIGHSB_CHAN_DUAL)
			{
#ifdef TRACE_DIGHSB													     
			    printf("TRACE[DIGHSB]=> Calling legacy Start(slot=%u, chan=%u, wave=%s, wave2=%s, startTrig=%s, stepTrig=%s, sync=%s)\n",   
				   slot, channel, waveName1, waveName2, startTriggerDefined ? "true" : "false", 					     
				   stepTriggerDefined ? "true" : "false", dualSync ? "true" : "false");	     
#endif															     

			    // Start waveform with specified triggering arguments, UTP averaging, and dualSync
			    status = LegacyDriver->Start(slot, channel, 
							 waveName1, UTPAvg1,
							 waveName2, UTPAvg2,
							 startTriggerDefined, stepTriggerDefined, 
							 dualSync);		     
			}
			else
			{
#ifdef TRACE_DIGHSB													     
				strcpy(waveName1, SelectedWaveformsProperty->GetCache(instance));
			    printf("TRACE[DIGHSB]=> Calling legacy Start(slot=%u, chan=%u, wave=%s, startTrig=%s, stepTrig=%s, UTPAvg=%u, sync=%s)\n",   
				   slot, channel, waveName1, startTriggerDefined ? "true" : "false", 					     
				   stepTriggerDefined ? "true" : "false", UTPAveragesProperty->GetCache(instance), dualSync ? "true" : "false");	     
#endif															     

			    // Start waveform with specified triggering arguments, UTP averaging, and dualSync					     
				status = LegacyDriver->Start(slot, channel, SelectedWaveformsProperty->GetCache(instance), startTriggerDefined,
							 stepTriggerDefined, UTPAveragesProperty->GetCache(instance), dualSync);		     
			}
																				     
			// Check for legacy driver errors											     
			if (status != STISTATUS_OK)												     
			{															     
			    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Start in legacy driver failed", 					     
			                *((const utl_PinSRec*)iStartPin), UTL_VOID, __FILE__, __LINE__);						     
			}															     
			
			// add 'pins' to the List of started pins
			if (channel == DIGHSB_CHAN_DUAL)
			{
			    StartedHWInfo startedPin1(slot, 1, instanceCh1);
			    StartedHWInfo startedPin2(slot, 2, instanceCh2);
			    DighsbStartedList.push_front(startedPin1);
			    DighsbStartedList.push_front(startedPin2);
			}
			else
			{
			    StartedHWInfo startedPin(slot, channel, instance);
			    DighsbStartedList.push_front(startedPin);
			}

#ifdef TRACE_DIGHSB													     
			printf("TRACE[DIGHSB]=> Legacy DIGHSB started\n");									     
#endif                                                                                                                       
		}
#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_START::Write\n");
#endif
    }

    int const maxBoards;
};

static UTL_DIGHSB_PR_START* StartProperty = NULL;

//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_PREPARE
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
class UTL_DIGHSB_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
public:   

    // Constructor
    UTL_DIGHSB_PR_PREPARE(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description, int maxBoards) :
        UTL_PROPERTY_INT_PINML(id, description), maxBoards(maxBoards)
    {}

    // Sets the filter frequency into the hardware.  We will use the legacy driver that auto-selects appropriate filter
    // based upon frequency.
    void PrepareFilter(const UINT slot, const UINT channel, const UINT instance, double filterFrequency, DSPFilterTypeS filterType)
    {
        if (!FilterFrequencyProperty->IsRedundant(instance, filterFrequency)  
	    || !FilterProperty->IsRedundant(instance, filterType) )   
        {
	    DIGHSB_FILTER dighsbFilter = DIGHSB_FILTER_BYPASS;

	    if ( filterType == DSP_FILTER_LOW_PASS )
	    {
			if (filterFrequency <= 22.0e+006)
			{
				dighsbFilter = DIGHSB_FILTER_22MHZ;
				filterFrequency = 22.0e+006;
			}
			else if (filterFrequency <= 28.0e+006)
			{
				dighsbFilter = DIGHSB_FILTER_28MHZ;
				filterFrequency = 28.0e+006;
			}
			else if (filterFrequency <= 40.0e+006)
			{
				dighsbFilter = DIGHSB_FILTER_40MHZ;
				filterFrequency = 40.0e+006;
			}
	    }

            STISTATUS status = LegacyDriver->SetFilter(slot, channel, dighsbFilter);
            if (status == STISTATUS_OK)
            {   
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB]=> Writing filter frequency value of %lf to legacy hardware for slot %d, channel %d\n", filterFrequency, slot, channel);
#endif
                        
                SET_CACHE_4(FilterFrequencyProperty, instance, filterFrequency);
                SET_CACHE_4(FilterProperty,          instance, filterType);
            }
            else
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetFilter in legacy driver failed", 
                                UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
            }
        }
    }

    // Sets the range into the hardware.
    bool PrepareRange(const UINT slot, const UINT channel, const UINT instance, double range)
    {
	// SPR142342: Redundancy check on this property is omitted.
	// corresponding value in legacy driver changes by other statments (i.e. Connect())
	// without notifying unison driver.
        //if (!RangeProperty->IsRedundant(instance, range))
        {
            STISTATUS status = LegacyDriver->SetRange(slot, channel, range);
            if (status == STISTATUS_OK)
            {
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB]=> Writing range value of %f to legacy hardware for slot %d, channel %d\n", range, slot, channel);
#endif
                SET_CACHE_4(RangeProperty, instance, range);
                return true;
            }
            else 
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetRange in legacy driver failed", 
                                UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
            }
        }
        return false;
    }

    // Sets up the downconversion
    void PrepareDownconversion(const UINT slot, const UINT channel, const UINT instance) 
    { 
        StiDigHsbBoard*     board    = LegacyDriver->GetBoard(slot); 
        StiDigHsbShadow*    shadow   = board->GetShadowPtr(); 
                 
        // Set the sample rate (use the currently selected clock from legacy driver shadow memory) 
        if (DownconversionStatusProperty->GetCache(instance) == true)
        { 
            float carrier = CarrierProperty->GetCache(instance); 
            float IF      = IFProperty     ->GetCache(instance); 
            float LO      = carrier - IF;
            
            // No API available in legacy driver to set carrier explicitly, so we must do it through board shadow 
            // (see Cadence syntax implementation set_dighsb_sample_rate_s in extm_dighsb_driver.cpp) 
            shadow->SetCarrierFrequency(channel, carrier); 

#ifdef TRACE_DIGHSB 
            printf("TRACE[DIGHSB]=> Preparing Downconversion for LO Freq %f to legacy hardware for slot %d, channel %d\n", LO, slot, channel); 
#endif 

            if (STISTATUS_ERROR == LegacyDriver->SetLoFrequency(slot, channel, LO, shadow->GetClockFreq()))
            {
                UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetLoFrequency in legacy driver failed",  
                                UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
            }
	    else
	    {
#if 0  // no need to set, it's already set		
		SET_CACHE_4(CarrierProperty             , instance, carrier);
		SET_CACHE_4(IFProperty                  , instance, IF);
		SET_CACHE_4(DownconversionStatusProperty, instance, true);
#endif
		SET_CACHE_4(ConverterRateProperty,        instance, shadow->GetClockFreq());
		SET_CACHE_4(DigitalFilterProperty,        instance, 0.44* shadow->GetClockFreq() / (shadow->GetDecimationRatio(channel) ? shadow->GetDecimationRatio(channel) : 1));
	    }

        }

    } 


    // Sets up the Low Sampling Mode
    void PrepareLowSampling(const UINT slot, const UINT channel, const UINT instance, const double sampleRate) 
    { 
        StiDigHsbBoard*     board    = LegacyDriver->GetBoard(slot); 
        StiDigHsbShadow*    shadow   = board->GetShadowPtr(); 
                 
        // Set the sample rate (use the currently selected clock from legacy driver shadow memory) 
        if (LowSamplingModeProperty->GetCache(instance) == true)
        { 
			if ( sampleRate < (double)50e6/(double)4096.0 )
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
					  "SampleRate out of range for PointClockDivider", 
					UTL_VOID, NO_SITES, 
					  "SampleRate",     FloatS(sampleRate),
					"Min", FloatS(50e6/4096.0), 
					  "Max",            FloatS(105.0e6),
					  __FILE__, __LINE__);

				return;
			}
			else
			{
#ifdef TRACE_DIGHSB 
				printf("TRACE[DIGHSB]=> Enabling LowSamplingMode\n");
#endif 
                if (STISTATUS_OK == LegacyDriver->EnablePointClockDivider(slot, channel))
                {
                    // LOW_SAMPLING MODE (aka EnablePointClockDivider())
                    // - Legacy driver forces DDC Flag to 'false' when in LOW_SAMPLING_MODE both channels
                    //   thus, we need to bring the unison driver cache in sync with legacy driver
                    // - Legacy driver also modifies decimationratio and divider val for both channels
                    SET_CACHE_8(DownconversionStatusProperty, instance, shadow->GetDDCFlag(channel)        );
                    SET_CACHE_8(DividerValueProperty,         instance, shadow->GetDivVal(channel)         );
                    SET_CACHE_8(DecimationRatioProperty,      instance, (shadow->GetDecimationRatio(channel)) ? shadow->GetDecimationRatio(channel) : 1);
                }
                else
				{
					UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to EnablePointClockDivider in legacy driver failed",  
							UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
				}
			}
        }
		else
		{
#ifdef TRACE_DIGHSB 
			printf("TRACE[DIGHSB]=> Disabling LowSamplingMode\n");
#endif 
            if (STISTATUS_OK == LegacyDriver->DisablePointClockDivider(slot, channel))
            {
                // Disabling LOW_SAMPLING_MODE
                // - Legacy driver forces DDC Flag to 'false' when in LOW_SAMPLING_MODE for both channels
                //   thus, we need to bring the unison driver cache in sync with legacy driver 
                // - Legacy driver modifies decimation ratio and divier val both channels
				SET_CACHE_8(DividerValueProperty,         instance, shadow->GetDivVal(channel)         );
				SET_CACHE_8(DecimationRatioProperty,      instance, (shadow->GetDecimationRatio(channel)) ? shadow->GetDecimationRatio(channel) : 1);
            }
            else
			{
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisablePointClockDivider in legacy driver failed",  
					UTL_VOID, NO_SITES, "Slot", IntS(slot), "Channel", IntS(channel), __FILE__, __LINE__);
			}
		}
    } 

 
    // Sets the number of points
    void PreparePoints(const UINT slot, const UINT channel, const UINT instance, unsigned points)
    {
        if (!PointsProperty->IsRedundant(instance, points))
        {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Setting cache for points property value of %u for slot %d, channel %d\n", points, slot, channel);
#endif
            SET_CACHE_4(PointsProperty, instance, points);
        }
    }

    // Sets the number of UTP averages
    void PrepareUTPAverages(const UINT slot, const UINT channel, const UINT instance, unsigned utpAverages)
    {
        if (!UTPAveragesProperty->IsRedundant(instance, utpAverages))
        {
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Setting cache for UTP averages property value of %u for slot %d, channel %d\n", utpAverages, slot, channel);
#endif
            SET_CACHE_4(UTPAveragesProperty, instance, utpAverages);
        }
    }

    // Sets the number of loops to digitize 
    void PrepareLoops(const UINT slot, const UINT channel, const UINT instance, unsigned loops) 
    { 
        if (!LoopCountProperty->IsRedundant(instance, loops)) 
        { 
#ifdef TRACE_DIGHSB 
            printf("TRACE[DIGHSB]=> Setting cache for loop count property value of %u for slot %d, channel %d\n", loops, slot, channel); 
#endif 
            SET_CACHE_4(LoopCountProperty, instance, loops); 
        } 
    } 

    // Prepare all selected waveforms for DIGHSB
    void Write (const utl_IPinML& pins, const int& value) 
    {

#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Entering UTL_DIGHSB_PR_PREPARE::Write\n");
#endif
                
        int const maxChannels(maxBoards * LTXC::MAX_CHANNELS_PER_BOARD_DIGHSB);
        bool  isBoardPrepared[maxBoards];

	memset(prepareInfo,     0, maxChannels * sizeof(prepareInfo[0])  );
	memset(isBoardPrepared, 0, maxBoards * sizeof(bool)              );
		double accumulated_delay = 0;
        
        // Iterate through hash map of selected waveforms and determing all channels to be prepared
        UTL_CONST_WAVEFORM_ITERATOR waveformIter0;
        const UTL_DSP_WAVEFORM* waveform0 = dynamic_cast<const UTL_DSP_WAVEFORM*>(WaveformMgr->GetFirstSelectedWaveform(waveformIter0));
        while (waveform0)
        {
            utl_IPinML wavePins = UTL_GetInternalPinML(waveform0->GetSelectedPins());
            wavePins.DisableInvalidPins();
            utl_IPinMLIter      iter;
            for (iter = wavePins.Begin() ; !iter.End() ; iter++)
            {
                int     hwType   = (*iter).GetHardwareType();
                // all pins may not be dighsb
                if ( hwType != UnisonDriver->HWTypeDIGHSB && hwType != UnisonDriver->HWTypeDIGHSB_BL3 )
                    continue;

		        UINT    instance = (*iter).GetInstance();
		        UINT    bdChannel= instance >> 2;   // resource resolves to board_channel level

		prepareInfo[bdChannel].prepareFlag = true;
		SET_CACHE_4(SelectedWaveformsProperty, instance, waveform0->GetName());

#ifdef TRACE_DIGHSB
		printf("TRACE[DIGHSB]=> prepareInfo[%d].prepareFlag: true\n", bdChannel);
#endif
	    }

            // Next waveform
            waveform0 = dynamic_cast<const UTL_DSP_WAVEFORM*>(WaveformMgr->GetNextSelectedWaveform(waveformIter0));
        }


        // Iterate through hash map of selected waveforms
        UTL_CONST_WAVEFORM_ITERATOR waveformIter;
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetFirstSelectedWaveform(waveformIter));
        while (waveform)
        {

#ifdef TRACE_DIGHSB
			std::cout << "TRACE[DIGHSB]=> Preparing selected arbitrary waveform named " << waveform->GetName() << " on " << waveform->GetSelectedPins() << std::endl;
#endif
            
            // Filter all waveforms by hardware type as there may be waveforms for other instruments
            utl_IPinML filteredPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
            filteredPins.DisableInvalidPins();           
            // Define waveforms internally to legacy DIGHSB driver for every slot/channel combination derived from filtered pins
            utl_IPinMLIter      iter;
            for (iter = filteredPins.Begin() ; !iter.End() ; iter++)
            {
                int hwType = (*iter).GetHardwareType();
                // all pins may not be dighsb
                if ( hwType != UnisonDriver->HWTypeDIGHSB && hwType != UnisonDriver->HWTypeDIGHSB_BL3 )
                    continue;

                SITE    site     = (*iter).GetSite();
                UINT    slot     = (*iter).GetBoardSlot();
                UINT    channel  = (*iter).GetBoardChannel();
                UINT    pinIndex = (*iter).GetPinIndex();
                UINT    instance = (*iter).GetInstance();
                UINT    bdChannel= instance >> 2;   // resource resolves to board_channel level
                UINT    board    = instance >> 3;   // resource resolves to board level

		StiDigHsbBoard*     dighsbBoard = LegacyDriver->GetBoard(slot);
		StiDigHsbShadow*    shadow      = dighsbBoard->GetShadowPtr();

                       
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB]=> Defining legacy driver waveform with name of '%s' for pin index %d, site %d\n", waveform->GetName(), pinIndex, site);
#endif

		// all pins may not be dighsb
		if ( (hwType != UnisonDriver->HWTypeDIGHSB)
		     && (hwType != UnisonDriver->HWTypeDIGHSB_BL3) )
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
		    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
		    if (!(arbWaveform && arbWaveform->IsComplex()))
		    {
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ComplexWaveform must be selected when downconversion is enabled", 
					waveform->GetPins(), NO_SITES, 
					"Waveform Name", StringS(waveform->GetName()), 
					__FILE__, __LINE__);
			continue;
		    }
	        }

		// make sure that the waveform loop count does not exceed 0xffff
		if ( waveform->GetLoopCount()[site] > 65535)
		{
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Loop Count: count exceeds 65535", 
				    waveform->GetPins(), NO_SITES, 
				    "Waveform Name", StringS(waveform->GetName()), 
				    "LoopCount", UnsignedS(waveform->GetLoopCount()[site]), 
				    __FILE__, __LINE__);
		    continue;
		}

		bool low_precision_mode = (hwType != UnisonDriver->HWTypeDIGHSB) ?
              	LowPrecisionModeProperty->GetCache(instance): true; //BL2 supports only low precision

		unsigned int waveformLoopCount = waveform->GetLoopCount()[site];
		if (waveformLoopCount == 0) waveformLoopCount =1;
                    
                if ( STISTATUS_ERROR == LegacyDriver->DefineWaveform(slot, channel, 
								     waveform->GetName(), 
								     0, waveform->GetPoints()[site],  
								     waveformLoopCount,
								     low_precision_mode))
	        {
	            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DefineWaveform in legacy driver failed", 
	                		*((const utl_PinSRec*)iter), UTL_VOID, __FILE__, __LINE__);
		    continue;
	        }

		// fill prepareInfo Structure (used later in Start)
		strcpy(prepareInfo[bdChannel].waveName, waveform->GetName());
		prepareInfo[bdChannel].instance = instance;


		double waveformRange = 5.0; // if range not set explicitly using SetRange(), set it to 5.0

		if (waveform->GetRange() != UTL_VOID and waveform->GetRange()[site] != UTL_VOID_VALUE)
		{
		        waveformRange = waveform->GetRange()[site];
		}

		// Ensure the offser plus the range are within spec:
		double offset = OffsetProperty->GetCache(instance);
                double absrange = LegacyDriver->GetActualRange(waveformRange);
                if ((offset + absrange > 5) || (offset - absrange < -5))
                {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "The sum of the waveform range and the common-mode offset is out of the instrument constraints.",
                                *iter, "Range", FloatS(absrange), "Offset", FloatS(offset),
                                "Min constraint", FloatS(-5), "Max constraint", FloatS(5),
                                 __FILE__, __LINE__);
                        continue;
                }
                PrepareLoops         (slot, channel, instance, waveformLoopCount);
                PreparePoints        (slot, channel, instance, waveform->GetPoints()[site]); 

		// do couple  more validations for utp average
		// 1. if dighsb baseline is less than 3, only valid utpAvgNum is one.
		// 2. if non-DDC, maximum utpAvgNum allowed is 512 (in DDC, max is at 1024)
		unsigned utpAvgNum = waveform->GetUTPAverages()[site];
		if ((utpAvgNum != 1) && (hwType == UnisonDriver->HWTypeDIGHSB))
		{
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only DIGHSB baseline 3 or higher boards support UTP Averaging", 
				    *(const utl_PinSRec*)iter, "Baseline", IntS(0), 
				    __FILE__, __LINE__);
		    continue;
		}
		else if ((false == DownconversionStatusProperty->GetCache(instance)) && (utpAvgNum > 512))
		{
		    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "The invalid UTP average count specified for non-DDC mode.", 
				    *iter, "UTPAverageCount", FloatS(utpAvgNum), 
				    "Min constraint", FloatS(1), "Max constraint", FloatS(512),
				    __FILE__, __LINE__);
		    continue;
		}
		else
		{
		    PrepareUTPAverages   (slot, channel, instance, utpAvgNum); 
		}


                PrepareFilter        (slot, channel, instance, waveform->GetFilterFrequency()[site], waveform->GetFilter());
		if (PrepareRange	 (slot, channel, instance, absrange) &&
		    accumulated_delay < 0.001)
		    accumulated_delay = 0.001;     

                // if sample rate is less than 50MHz, Low sampling must be enabled and decimation greater than 0
                if ( hwType == UnisonDriver->HWTypeDIGHSB )  // only BL2 has DecimationRatio
                {
                    if ( (LowSamplingModeProperty->GetCache(instance) == false)
                         && ( shadow->GetDecimationRatio(channel) == 0 )
                         && ( waveform->GetSampleRate()[site] < 50.0e6 ) )
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SampleRate out of range", 
                                        *iter,
                                        "Sample Rate", FloatS(waveform->GetSampleRate()[site]),
                                        "Min Rate", FloatS(50.0e6),
                                        "Max Rate", FloatS(MaxSampleRate),
                                        __FILE__, __LINE__);
                        continue;
                    }
                }
                else  // Baseline 3 has decimationRatio and additional divider
                {
                    // legacy driver doesn't have any sample rate check for this case
                    // additional divider maybe enough for all frequency.
                    // if any check is required for samplerate for baseline 3
                    // add it here
                }


		FloatM    LocalSampleRate = waveform->GetSampleRate();
		UnsignedM ratio 		  = waveform->GetDecimationRatio();
		if ( ratio == UTL_VOID )
		{
			ratio = 1;
		}
	    if 	( !SampleRateProperty->IsRedundant(instance, LocalSampleRate[site]) || ( !DecimationRatioProperty->IsRedundant(instance, ratio[site]) && ratio[site] > 1) )
	    {
			if ((SampleRateProperty->PrepareSampleRate(slot, channel, instance, LocalSampleRate[site], ratio[site] )) && (accumulated_delay < 0.002))
				accumulated_delay = 0.002;     
		}

		PrepareLowSampling (slot, channel, instance, LocalSampleRate[site]);
		PrepareDownconversion(slot, channel, instance);
                                       
	        // if DUAL_CHANNEL and Downconversion enabled, synchronize DDC
	        if (DownconversionStatusProperty->GetCache(instance) == true)
	        {
		  if ( SynchronizeDDCProperty->GetCache(instance) )
		    {
		      LegacyDriver->EnableSynchronizeDDC_LO(slot);
		    }
	        }

		// Check to see if the other channel on the board is slated to start as well 
		// if resource is even number, the other channel's resource is resource+1
		// if resource is odd  number, the other channel's resource is resource-1
		if (bdChannel % 2)     // odd
		{
		    if ( prepareInfo[bdChannel].prepareFlag && prepareInfo[bdChannel-1].prepareFlag )
		    {
			channel = DIGHSB_CHAN_DUAL;
		    }
#ifdef TRACE_DIGHSB
		    printf("TRACE[DIGHSB]=> Preparing waveform in dual channel mode - instance %d, bdchannel %d, prepareFlag %s prepareFlag-1 %s\n", 
			   (*iter).GetInstance(), bdChannel, prepareInfo[bdChannel].prepareFlag?"true":"false", prepareInfo[bdChannel-1].prepareFlag?"true":"false");
#endif
		}
		else // even
		{
		    if ( prepareInfo[bdChannel].prepareFlag && prepareInfo[bdChannel+1].prepareFlag )
		    {
			channel = DIGHSB_CHAN_DUAL;
		    }
#ifdef TRACE_DIGHSB
		    printf("TRACE[DIGHSB]=> Starting waveform in dual channel mode - instance %d, bdchannel %d, prepareFlag %s prepareFlag+1 %s\n", 
			   (*iter).GetInstance(), bdChannel, prepareInfo[bdChannel].prepareFlag?"true":"false", prepareInfo[bdChannel+1].prepareFlag?"true":"false");
#endif
		}

	        if ( !isBoardPrepared[board] )
	        {
		    //////////////////////////////////////////////////////////////////
		    // any prepare needs to be done with _DUAL_CHANNEL here
		    //////////////////////////////////////////////////////////////////
		    
                // Prepare UTPSync
	        if ( EnableUTPSyncProperty->GetCache(instance) )
	        {
	            LegacyDriver->DisableUTPSync  (slot, channel);

		    StiDigHsbBoard*     board      = LegacyDriver->GetBoard(slot);
		    StiDigHsbShadow*    shadow     = board->GetShadowPtr();
                    unsigned int       points     = waveform->GetPoints()[site];
			unsigned int       decRatio   = (channel == DIGHSB_CHAN_DUAL) ? shadow->GetDecimationRatio(DIGHSB_CHAN_1) : shadow->GetDecimationRatio(channel);
			unsigned int       delayCount = points * decRatio;  
		    
		    if (DownconversionStatusProperty->GetCache(instance) == true)
		    {
		        delayCount *= 2;
		    }

	            LegacyDriver->ClockPerUTPSync (slot, channel, delayCount);

	        }
	        else
	        {
	            LegacyDriver->DisableUTPSync  (slot, channel);
	        }

		}

		// check if vcoDivider on SampleClock has changed, if so, add 20mS delay for settling
		unsigned int vcoDivider = shadow->GetVcoDivider();
		if ( !VcoDividerValueProperty->IsRedundant(instance, vcoDivider) )
		{
		    DelayManager->QueueSystemDelay   (20.0e-3);
		    SET_CACHE_4(VcoDividerValueProperty, instance, vcoDivider);
		}
		else
		{
		    DelayManager->QueueSystemDelay   (1.0e-3);
		}

		// update converter rate at the end of prepare for every instance
		SET_CACHE_4(ConverterRateProperty, instance, shadow->GetClockFreq());
		SET_CACHE_4(DigitalFilterProperty, instance, 0.44* shadow->GetClockFreq() / (shadow->GetDecimationRatio(channel) ? shadow->GetDecimationRatio(channel) : 1));

	        // Mark the pin/site combination as prepared
	        waveform->SetStatus((*iter).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
	            
	        // set prepared flag for this board
	        isBoardPrepared[board] = true;
            }
        
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetNextSelectedWaveform(waveformIter));
        }

#if 0                
        // Queue a settling delay:
        if (accumulated_delay != 0)
    	    DelayManager->QueueSystemDelay (accumulated_delay); 
#endif


#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Leaving UTL_DIGHSB_PR_PREPARE::Write\n");
#endif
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
        utl_IPinMLIter          iter;
        utl_IRUnsignedM1DIter   valueIter(samples, iter);
                
        for (iter = pins.Begin() ; !iter.End() ; iter++)
        {
            unsigned    max;
            int         instance = (*iter).GetInstance();
			int     	hwType   = (*iter).GetHardwareType();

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
                        
            if (*valueIter > max)
            {
                return false;
            }
        }
                
        return true;
    }

    // Validates all settings for all selected waveforms that are for the DIGHSB
    bool Validate (const utl_IPinML& pins, const int& value) const;

private:
  int const maxBoards;
};

static UTL_DIGHSB_PR_PREPARE* PrepareProperty = NULL;


// Validates all settings for all selected waveforms that are for the DIGHSB
bool UTL_DIGHSB_PR_PREPARE::Validate(const utl_IPinML &pins, const int &value) const
{
        // Initialize an array of sample rates per board.  This will ensure that the user doesn't try to individually set the 
        // sample rate per channel on the same board as there is only one shared clock per board.
        double          sampleRatesPerBoard[OEM_TOTAL_SLOTS];
        for (int i=0; i<OEM_TOTAL_SLOTS; i++) sampleRatesPerBoard[i] = -1.0;

        // Iterate through hash map of selected waveforms validating all information
        UTL_CONST_WAVEFORM_ITERATOR waveformIter;
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformMgr->GetFirstSelectedWaveform(waveformIter));
                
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
	    
	    // Validate number of samples being requested from hardware
	    UnsignedM1D     loops(filteredPins.GetNumPins(), waveform->GetLoopCount());
	    UnsignedM1D     points(filteredPins.GetNumPins(), waveform->GetPoints());
	    UnsignedM1D     samples(filteredPins.GetNumPins(), 0);

	    utl_IPinMLIter          iter;
	    utl_IRWUnsignedM1DIter   samplesIter(samples, iter);
	    utl_IRUnsignedM1DIter   loopsIter(loops, iter);
	    utl_IRUnsignedM1DIter   pointsIter(points, iter);
        for (iter = filteredPins.Begin() ; !iter.End() ; ++iter)
        {
                unsigned int numLoops =  *loopsIter;
                if (numLoops == 0) numLoops = 1;
                *samplesIter =  *samplesIter *numLoops;
        }

	    if (!ValidateSamples(filteredPins, samples))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of samples specified for waveform", 
				UTL_VOID, NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Samples", samples, __FILE__, __LINE__);
	        return false;
	    }
                                  
	    // Validate number of UTP averages
	    UnsignedM1D utpAverages(filteredPins.GetNumPins(), waveform->GetUTPAverages());
	    if (!UTPAveragesProperty->Validate(filteredPins, utpAverages))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of averages specified for waveform", 
				UTL_VOID, NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Averages", utpAverages, __FILE__, __LINE__);
	        return false;
	    }

                                  
	    // Validate sample rate specified for waveform
	    FloatM1D sampleRate(filteredPins.GetNumPins(), waveform->GetSampleRate());
	    if (!SampleRateProperty->Validate(filteredPins, sampleRate))
	    {
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid sample rate specified for waveform", 
				UTL_VOID, NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Sample Rate", sampleRate, __FILE__, __LINE__);
	        return false;
	    }
	    
	    // Validate that user isn't trying to program independent sample rates per channel on the same board
	    utl_IRFloatM1DIter  valueIter(sampleRate, iter);
	    for (iter = filteredPins.Begin() ; !iter.End() ; iter++)
	    {
	        UINT        slot = (*iter).GetBoardSlot();
	    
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
	    
	    // Validate filter frequency
            DSPFilterTypeS ftype = waveform->GetFilter();
            if (ftype != DSP_FILTER_BYPASS)
                {
                FloatM1D filterFrequency(filteredPins.GetNumPins(), waveform->GetFilterFrequency());
                if (!FilterFrequencyProperty->Validate(filteredPins, filterFrequency))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid filter frequency specified for waveform", 
                                    waveform->GetPins(), NO_SITES, "Waveform Name", StringS(waveform->GetName()), "Filter Frequency", filterFrequency, __FILE__, __LINE__);
                    return false;
                    }
                }
                                          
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


//-------------------------------------------------------------------------------
//  UTL_DIGHSB_PR_ABUS_CONNECT_QUERY
//-------------------------------------------------------------------------------

class UTL_DIGHSB_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_DIGHSB_PR_ABUS_CONNECT_QUERY (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, description)
        {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};


void UTL_DIGHSB_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinMLIter   piter;

    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance   = (*piter).GetInstance();
        UINT channel   = (*piter).GetBoardChannel();
        UINT slot      = (*piter).GetBoardSlot();
        SITE site      = (*piter).GetSite();
        int  pin_index = (*piter).GetPinIndex();

	if (SYS_PATH_INSTRUMENT == query.Path)
	{
	    if ( SYS_DSP_MODE_SE == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 2;
		query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? UTL_ABUS_1 : UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
		query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
		query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 2;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
		query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
		query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_SE_SHORTED == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? (UTL_ABUS_1 | UTL_ABUS_2) : (UTL_ABUS_3 | UTL_ABUS_4);
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_SHORTED == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_AC == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_AC_SHORTED == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
    	else
        {
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified",  
                    NO_SITES, UTL_VOID, __FILE__, __LINE__); 
        	return;
    	}
	}
        else if (SYS_PATH_DUT == query.Path)
	{
	    if ( SYS_DSP_MODE_SE == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 2;
		query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? UTL_ABUS_1 : UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
		query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
		query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 2;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
		query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
		query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_SE_SHORTED == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = ((instance % 2) == 0) ? (UTL_ABUS_1 | UTL_ABUS_2) : (UTL_ABUS_3 | UTL_ABUS_4);
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_SHORTED == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_AC == query.Mode )
	    {
  	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_3;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
	    else if ( SYS_DSP_MODE_DIFF_AC_SHORTED == query.Mode )
	    {
	    query.ConnectionNum[site][pin_index] = 1;
		query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4;
		query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
	    }
    	else
        {
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified",  
                    NO_SITES, UTL_VOID, __FILE__, __LINE__); 
        	return;
    	}
	}
    else
    {
    	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Path Specified",  
                    NO_SITES, UTL_VOID, __FILE__, __LINE__); 
	    return;
    }
    }

    return;
}


static UTL_DIGHSB_PR_ABUS_CONNECT_QUERY* AbusQueryProperty = NULL;


////////////////////////////////////////////////////////////////////////////////
//  UTL_DIGHSB_ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class UTL_DIGHSB_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_DIGHSB_PR_ABUS_CONNECT_SETUP (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (propertyId, description)
        {}
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool UTL_DIGHSB_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if (setup.Path == SYS_PATH_RIPPLE)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path Specified- SYS_PATH_RIPPLE",  
                        UTL_VOID, NO_SITES, 
                        "Property", this->GetName(),
                        __FILE__, __LINE__); 
	return false;
    }
    
    // valid modes for dighsb are SYS_DSP_MODE_SE thru SYS_DSP_MODE_DIFF_AC_SHORTED
    // see enum SYS_CONNECT_MODE in /vobs/idrivers/system/apps/SYSTEM.h

    if ( (setup.Mode < SYS_DSP_MODE_SE) || (setup.Mode > SYS_DSP_MODE_DIFF_AC_SHORTED))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Mode Specified",  
                        UTL_VOID, NO_SITES, 
                        "Property", this->GetName(),
                        __FILE__, __LINE__); 
	return false;
    }
    
    return true;

}

bool UTL_DIGHSB_PR_ABUS_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if (setup.Path == SYS_PATH_RIPPLE)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path Specified- SYS_PATH_RIPPLE",  
                        UTL_VOID, NO_SITES, 
                        "Property", this->GetName(),
                        __FILE__, __LINE__); 
	return false;
    }
    
    // valid modes for dighsb are SYS_DSP_MODE_SE thru SYS_DSP_MODE_DIFF_AC_SHORTED
    // see enum SYS_CONNECT_MODE in /vobs/idrivers/system/apps/SYSTEM.h

    if ( (setup.Mode < SYS_DSP_MODE_SE) || (setup.Mode > SYS_DSP_MODE_DIFF_AC_SHORTED))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Mode Specified",  
                        UTL_VOID, NO_SITES, 
                        "Property", this->GetName(),
                        __FILE__, __LINE__); 
	return false;
    }
    
    return true;

}

void UTL_DIGHSB_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    int              num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;

    SITE             site;
    int              instance  = 0;
    int              pin_index = 0;
    UINT             channel   = 0;
    UINT             slot      = 0;
    UINT             points    = 0;

    DIGHSB_CONN_TYPE connectionType = DIGHSB_CONN_NONE;
    DSP_CONNECT_MODE dspConnectMode = DSP_MODE_DIFF;

#ifdef TRACE_DIGHSB
    const char *     ctype;    // used for debug messages
#endif

    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

#ifdef TRACE_DIGHSB
    printf( "TRACE[DIGHSB] =>_PR_ABUS_CONNECT_SETUP::Write");
    printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ?
	    "Connect" : "Disconnect", num_pins);
    printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        instance = (*piter).GetInstance();
	channel = (*piter).GetBoardChannel();
	slot = (*piter).GetBoardSlot();
	pin_index = (*piter).GetPinIndex();
	site = (*piter).GetSite();
	printf ("TRACE[DIGHSB] => ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
		setup.ConnectionID[site][pin_index], instance, channel, slot);
    }
#endif

    if ( SYS_PATH_INSTRUMENT == setup.Path )
    {
	if (setup.Task == UTL_ABUS_CONNECT_TASK)
	{
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
	        instance  = (*piter).GetInstance();
		site      = (*piter).GetSite();
		pin_index = (*piter).GetPinIndex();
		channel   = (*piter).GetBoardChannel();
		slot      = (*piter).GetBoardSlot();
		points    = setup.ConnectionPoints[site][pin_index];
                
		switch (setup.Mode)
		{
		    case SYS_DSP_MODE_SE:
	        
		        if ( (instance % 2) == 0 )
			{
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_ABUS_SE_P";
#endif

			    connectionType =  DIGHSB_CONN_ABUS_SE_P;
			}
			else 
			{
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_ABUS_SE_N";
#endif

			    connectionType =  DIGHSB_CONN_ABUS_SE_N;
			}
			dspConnectMode = DSP_MODE_SE;
			break;
                
		    case SYS_DSP_MODE_DIFF:

#ifdef TRACE_DIGHSB
		        ctype          = "DIGHSB_CONN_ABUS_DIFF";
#endif

			connectionType =  DIGHSB_CONN_ABUS_DIFF;
			dspConnectMode =  DSP_MODE_DIFF;
			break;
                
		    case SYS_DSP_MODE_SE_SHORTED:

                        if ( (instance % 2) == 0 )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_ABUS_SE_P_KELVIN";
#endif
          
                            connectionType =  DIGHSB_CONN_ABUS_SE_P_KELVIN;
                        }
                        else 
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_ABUS_SE_N_KELVIN";
#endif
         
                            connectionType =  DIGHSB_CONN_ABUS_SE_N_KELVIN;
                        }

			dspConnectMode =  DSP_MODE_SE;
			break;
	        
		    case SYS_DSP_MODE_DIFF_SHORTED:

#ifdef TRACE_DIGHSB
		        ctype          = "DIGHSB_CONN_ABUS_DIFF_KELVIN";
#endif

			connectionType =  DIGHSB_CONN_ABUS_DIFF_KELVIN;
			dspConnectMode =  DSP_MODE_DIFF;
			break;
                
		    case SYS_DSP_MODE_DIFF_AC:

#ifdef TRACE_DIGHSB
		        ctype          = "DIGHSB_CONN_ABUS_DIFF_AC_COUPLED";
#endif

			connectionType =  DIGHSB_CONN_ABUS_AC_COUPLED;
			dspConnectMode =  DSP_MODE_DIFF;
			break;

		    case SYS_DSP_MODE_DIFF_AC_SHORTED:

#ifdef TRACE_DIGHSB
		        ctype          = "DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN";
#endif

			connectionType =  DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN;
			dspConnectMode =  DSP_MODE_DIFF;
			break;

		    default:
#ifdef TRACE_DIGHSB
		        ctype = " Huh???";   // if validate properly, should never happen
#endif
			break;
		}


                if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
		{
#ifdef TRACE_DIGHSB
		    ctype          = ((instance % 2) == 0) ? "DIGHSB_CONN_CALBUS_SE_P" : "DIGHSB_CONN_CALBUS_SE_N" ;
#endif

		    connectionType = ((instance % 2) == 0) ? DIGHSB_CONN_CALBUS_SE_P : DIGHSB_CONN_CALBUS_SE_N;
		    dspConnectMode = DSP_MODE_SE;
		}

		LegacyDriver->Connect(slot, channel, connectionType,
				      DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE,
				      false);

#ifdef TRACE_DIGHSB
		printf("TRACE[DIGHSB]=> Calling LegacyDriver->Connect(slot=%d, channel=%d, connType=%s, points=%d, external_offset:false)\n",
		       slot, channel, ctype, points);
#endif

		// save to appropriate cache
		if (dspConnectMode ==  DSP_MODE_DIFF ||
        	dspConnectMode ==  DSP_MODE_DIFF_SHORTED)
        {
			SET_CACHE_2(ConnectStateABUSProperty, instance, CONNECT_ON);
			SET_CACHE_2(ConnectModeABUSProperty,  instance, dspConnectMode);
	    }
    	else
        {
	        ConnectStateABUSProperty->SetCache(instance, CONNECT_ON);
	        ConnectModeABUSProperty ->SetCache(instance, dspConnectMode);
        }
	    }
	}
        else  //UTL_ABUS_DISCONNECT_TASK
	{
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
                instance  = (*piter).GetInstance();
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

		LegacyDriver->Disconnect(slot, channel);

#ifdef TRACE_DIGHSB
		printf("TRACE[DIGHSB]=> Calling LegacyDriver->Disconnect(slot=%d, channel=%d)\n", slot, channel);
#endif

		SET_CACHE_4(ConnectStateABUSProperty, instance, CONNECT_OFF);

		// LegacyDriver->Disconnect() also changes OffsetMode in the legacy driver
		SET_CACHE_4(OffsetProperty,     instance, 0);
		SET_CACHE_4(OffsetModeProperty, instance, DSP_OFFSET_NONE); 
            }
        }
    }
    else  // setup.Path == SYS_PATH_DUT
    {
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
	{
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
				instance  = (*piter).GetInstance();
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

			int resourcePath = instance % 4;  // 0=AP, 1=AN, 2=BP, 3=BN

		switch (setup.Mode)
		{
		    case SYS_DSP_MODE_SE:
	        
		        if ( 0 == resourcePath ) 
		        {
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_DUT_SE_P_A_ABUS_1";
#endif

			    connectionType =  DIGHSB_CONN_DUT_SE_P_A_ABUS_1;
			}
			else if ( 1 == resourcePath )
			{
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_DUT_SE_N_A_ABUS_3";
#endif

			    connectionType =  DIGHSB_CONN_DUT_SE_N_A_ABUS_3;
			}
			else if ( 2 == resourcePath )
			{
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_DUT_SE_P_B_ABUS_1";
#endif

			    connectionType =  DIGHSB_CONN_DUT_SE_P_B_ABUS_1;
			}
			else if ( 3 == resourcePath )
			{
#ifdef TRACE_DIGHSB
			    ctype          = "DIGHSB_CONN_DUT_SE_N_B_ABUS_3";
#endif

			    connectionType =  DIGHSB_CONN_DUT_SE_N_B_ABUS_3;
			}

			dspConnectMode =  DSP_MODE_SE;
			break;
                
		    case SYS_DSP_MODE_DIFF:

                        if ( (0 == resourcePath) || (1 == resourcePath) )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3;
                        }
                        if ( (2 == resourcePath) || (3 == resourcePath) )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3;
                        }
        
			dspConnectMode =  DSP_MODE_DIFF;
                        break;
                
	    	    case SYS_DSP_MODE_SE_SHORTED:
	            
                        if ( 0 == resourcePath ) 
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN;
                        }
                        else if ( 1 == resourcePath )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN;
                        }
                        else if ( 2 == resourcePath )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN;
                        }
                        else if ( 3 == resourcePath )
                        {
#ifdef TRACE_DIGHSB
                            ctype          = "DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN";
#endif
            
                            connectionType =  DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN;
                        }
        
			dspConnectMode =  DSP_MODE_SE_SHORTED;
                    break;
                
		case SYS_DSP_MODE_DIFF_SHORTED:

                    if ( (0 == resourcePath) || (1 == resourcePath) )
                    {
#ifdef TRACE_DIGHSB
                        ctype          = "DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN";
#endif
        
                        connectionType =  DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN;
                    }
                    if ( (2 == resourcePath) || (3 == resourcePath) )
                    {
#ifdef TRACE_DIGHSB
                        ctype          = "DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN";
#endif
        
                        connectionType =  DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN;
                    }

		    dspConnectMode =  DSP_MODE_DIFF_SHORTED;
                    break;

                default:
#ifdef TRACE_DIGHSB
 	            ctype = " Huh???";   // if validated properly, should never happen
#endif
                    break;
		}

		// check if the cal bus is used instead
                if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
		{
#ifdef TRACE_DIGHSB
		    ctype          = ((instance % 2) == 0) ? "DIGHSB_CONN_CALBUS_SE_P" : "DIGHSB_CONN_CALBUS_SE_N" ;
#endif

		    connectionType = ((instance % 2) == 0) ? DIGHSB_CONN_CALBUS_SE_P : DIGHSB_CONN_CALBUS_SE_N;
		    dspConnectMode = DSP_MODE_SE;
		}

		LegacyDriver->Connect(slot, channel, connectionType,
				      DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE,
				      false);

#ifdef TRACE_DIGHSB
		printf("TRACE[DIGHSB]=> Calling LegacyDriver(slot=%d, channel=%d, connType=%s points=%d, external_offset=false)\n",
		       slot, channel, ctype, points);
#endif

		// save to appropriate cache
		if (dspConnectMode ==  DSP_MODE_DIFF ||
        	dspConnectMode ==  DSP_MODE_DIFF_SHORTED)
        {
			SET_CACHE_2(ConnectStateABUSProperty, instance, CONNECT_ON);
			SET_CACHE_2(ConnectModeABUSProperty,  instance, dspConnectMode);
	    }
    	else
        {
	        ConnectStateABUSProperty->SetCache(instance, CONNECT_ON);
	        ConnectModeABUSProperty ->SetCache(instance, dspConnectMode);
        }
	    }
	}
        else  //UTL_ABUS_DISCONNECT_TASK
	{
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
                instance  = (*piter).GetInstance();
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

		LegacyDriver->Disconnect(slot, channel);

		// save to appropriate cache
		SET_CACHE_4(ConnectStateABUSProperty, instance, CONNECT_OFF);

#ifdef TRACE_DIGHSB
		printf("TRACE[DIGHSB]=> Calling LegacyDriver->Disconnect(slot=%d, channel=%d)\n", slot, channel);
#endif
            }
        }
    }

    DelayManager->QueueSystemDelay (1e-3);
    return;
}

static     UTL_DIGHSB_PR_ABUS_CONNECT_SETUP* AbusSetupProperty = NULL;


//--------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHSB_PR_GENERATE_TRIGGERS
// STRUCT PROPERTY
// UTL_DESCRIPTION = UTL_PROPERTY_WRITE_ONLY
// 
// 
// DEVELOPMENT_STATUS: 
//--------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHSB_PR_GENERATE_TRIGGERS : public UTL_PROPERTY_INT_PINML
{
public:

    // Constructor
    UTL_DIGHSB_PR_GENERATE_TRIGGERS(UTL_DSP_PR id, UTL_PROPERTY_DESCRIPTION description) : 
      UTL_PROPERTY_INT_PINML(id, description) 
    {
    }

    // Write settings to hardware based upon task
    void Write(const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter   piter;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
	    UINT slot    = (*piter).GetBoardSlot();
	    UINT channel = (*piter).GetBoardChannel();
	    LegacyDriver->GenerateTrigger(slot, channel);
	}
    }
};

static UTL_DIGHSB_PR_GENERATE_TRIGGERS* GenerateTriggerProperty = NULL;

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

#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Entering DIGHSB_GDT_Instrument::InitializeSpecific\n");
	    printf("             => GetHardwareType returned       %d\n", GetHardwareType());
	    printf("             => UnisonDriver->HWTypeDIGHSB     %d\n", UnisonDriver->HWTypeDIGHSB);
	    printf("             => UnisonDriver->HWTypeDIGHSB_BL3 %d\n", UnisonDriver->HWTypeDIGHSB_BL3);
#endif
		// Register the GDT panel for the DIGHSB 
	    if ( GetHardwareType() == UnisonDriver->HWTypeDIGHSB_BL3 )   // assume baseline 3
	    {
		RegisterPanel("dighsb", DIGHSB_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGHSB_Link1", "dighsb_bl3.xml", "dighsb_bl3", UnisonDriver->HWTypeDIGHSB_BL3));
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB] ==> DIGHSB_GDT_Instrument::InitializeSpecific (HardwareType(%d)) -- Registered GDT Panel for dighsb_bl3\n", GetHardwareType()); 
#endif 
	    }
	    else if ( GetHardwareType() == UnisonDriver->HWTypeDIGHSB )
	    {
		RegisterPanel("dighsb", DIGHSB_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGHSB_Link1", "dighsb.xml",     "dighsb",     UnisonDriver->HWTypeDIGHSB));
#ifdef TRACE_DIGHSB
                printf("TRACE[DIGHSB] ==> DIGHSB_GDT_Instrument::InitializeSpecific (HardwareType(%d)) -- Registered GDT Panel for dighsb\n", GetHardwareType()); 
#endif 
	    }
        
		// Load the valid DIGHSB enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE", DSP_MODE_SE);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 2, "DSP_MODE_DIFF_AC", DSP_MODE_DIFF_AC);
		
		// Load the valid DIGHSB enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX1, 0, "DSP_MODE_SE", DSP_MODE_SE);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX1, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
		
		// Load the valid DIGHSB enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX2, 0, "DSP_MODE_SE", DSP_MODE_SE);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX2, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
		
		// Load the valid DIGHSB enumerations for connect mode.
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX3, 0, "DSP_MODE_SE", DSP_MODE_SE);
		LoadEnum(DSP_GDT_PR_CONNECT_MODE_COAX3, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);

		// Load the valid DIGHSB enumerations for offset mode.
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", DSP_OFFSET_GROUND);
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT", DSP_OFFSET_DUT);
		LoadEnum(DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_INTERNAL", DSP_OFFSET_INTERNAL);
		
		// Load the valid DIGHSB enumerations for clock source.
		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", DSP_CLOCK_INTERNAL);
        //		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 1, "DSP_CLOCK_DUT", DSP_CLOCK_DUT);
        //		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 2, "DSP_CLOCK_EXTERNAL", DSP_CLOCK_EXTERNAL);
        //		LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 3, "DSP_CLOCK_SYNCBUS", DSP_CLOCK_SYNCBUS);
		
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
	
#ifdef TRACE_DIGHSB
            printf("TRACE[DIGHSB]=> Leaving DIGHSB_GDT_Instrument::InitializeSpecific\n");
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

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::DIGHSB_DRIVER()
//--------------------------------------------------------------------------------------------------------------------------
DIGHSB_DRIVER::DIGHSB_DRIVER() :
  UTL_DRIVER(DIGHSB_PHYSICAL_NAME, DIGHSB_GENERIC_NAME, DIGHSB_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{

#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Entering DIGHSB_DRIVER::DIGHSB_DRIVER\n");
#endif
		
    // register all supported hardware types
    HWTypeDIGHSB     = RegisterHardwareType(LTXC::UTL_HWTYPE_DIGHSB);
    HWTypeDIGHSB_BL3 = RegisterHardwareType(LTXC::UTL_HWTYPE_DIGHSB_BL3);

#ifdef TRACE_DIGHSB 
        printf("TRACE[DIGHSB]=> Registered hardware type 'DIGHSB_BASELINE_3' %d\n", HWTypeDIGHSB_BL3); 
        printf("TRACE[DIGHSB]=> Registered hardware type 'DIGHSB'            %d\n", HWTypeDIGHSB    ); 
#endif 
         
#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Leaving DIGHSB_DRIVER::DIGHSB_DRIVER\n");
#endif

    prepareInfo = 0;
}

DIGHSB_DRIVER::~DIGHSB_DRIVER()
{
  if (prepareInfo)
    delete [] prepareInfo;
}

// Informs driver manager if there are any boards (if so, keeps driver loaded)
void DIGHSB_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload)
{
  LTXC::Core::Resource digRsrcs("DIGHSB");  // Awghsb is the basic type all boards support.
  OkayToUnload = digRsrcs.empty();
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::Initialize()
//
// There are some properties defined in dev/UTLDspSupport.h that are unsupported in the DIGHSB driver and are listed below.  Any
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
void DIGHSB_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Entering DIGHSB_DRIVER::Initialize\n");
#endif
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
        return; // no tester type found (when no user_config)

    int maxBoards(0);

    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
        // Register the resource descriptor:
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_DIGHSB, LTXC::MAX_CHANNELS_PER_BOARD_DIGHSB, LTXC::MAX_RESOURCES_PER_CHANNEL_DIGHSB, 1, EVc_AnalogPin );

        UTL_RESOURCE_BOARD_INFO	boardInfo;
        if (!testerType.compare("Xseries")) { // legacy tester
            maxBoards = LTXC::MAX_BOARDS_XSERIES_DIGHSB;

			boardInfo.HardwareType 	= HWTypeDIGHSB_BL3;
			boardInfo.BoardName 	= "DIGHSB_BL3";
			boardInfo.PartNumber 	= "974-1004";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 3;
			boardInfo.MaxVariation  = 99;
			rsrc->AddHardwareType( HWTypeDIGHSB_BL3, boardInfo );

			boardInfo.HardwareType 	= HWTypeDIGHSB;
			boardInfo.BoardName 	= "DIGHSB";
			boardInfo.PartNumber 	= "974-1004";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 2;
			rsrc->AddHardwareType( HWTypeDIGHSB, boardInfo );
        }
        else if (!testerType.compare("PHX")) { // PHX tester
            LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
            maxBoards = translator.getMaxPhysicalSlotsPerCage();

			boardInfo.HardwareType 	= HWTypeDIGHSB_BL3;
			boardInfo.BoardName 	= "DIGHSB_BL3";
			boardInfo.PartNumber 	= "982-1004";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			rsrc->AddHardwareType( HWTypeDIGHSB, boardInfo );

#if 0
			boardInfo.HardwareType 	= HWTypeDIGHSB;
			boardInfo.BoardName 	= "DIGHSB";
			boardInfo.PartNumber 	= "982-1004";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 2;
			rsrc->AddHardwareType( HWTypeDIGHSB, boardInfo );
#endif
        }

		std::vector< std::string >	digPrefixes;
		digPrefixes.push_back( "DIG" );
		rsrc->SetPrefixes( digPrefixes );

		std::vector< std::string >	digSuffixes;
		digSuffixes.push_back( "AP" );
		digSuffixes.push_back( "AN" );
		digSuffixes.push_back( "BP" );
		digSuffixes.push_back( "BN" );
		rsrc->SetSuffixes( digSuffixes );

        RegisterResource(rsrc);
    }

    // maxResources will internally be multiplied
    int maxResources(maxBoards * LTXC::MAX_RESOURCES_PER_BOARD_DIGHSB);
    maxBoards *= GetResourceManager()->GetCagesPerTester();
    prepareInfo = new PrepareInfo[maxResources + 1];

    SimulatedOverrangeFlag.Resize(maxResources * GetResourceManager()->GetCagesPerTester()); // Resize to max of pins (all boards, all channels, all cages)
    // Get pointer to legacy StepTech driver as file scope pointer and it'll be referenced by many other entities in file scope
    LegacyDriver = (StiDigHsb*)GetIDriverPointer(TH_SLOT_DIGHSB);

    // Get pointer to DSP waveform manager instance that will be used by other entities in file scope
    WaveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();

    // Create singleton property instances
    BandRejectFilterProperty    = new UTL_DIGHSB_PR_BAND_REJECT_FILTER     (UTL_DSP_PR_BAND_REJECT_FILTER,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    CarrierProperty             = new UTL_DIGHSB_PR_CARRIER                (UTL_DSP_PR_CARRIER,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    ConfigurationProperty       = new UTL_DIGHSB_PR_CONFIGURATION          (UTL_DSP_PR_CONFIGURATION,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectDZProperty           = new UTL_DIGHSB_PR_CONNECT_DZ             (UTL_DSP_PR_CONNECT_DZ,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources);
    ConnectModeDUTProperty      = new UTL_DIGHSB_PR_CONNECT_MODE_DUT       (UTL_DSP_PR_CONNECT_MODE_DUT,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectModeCOAX1Property    = new UTL_DIGHSB_PR_CONNECT_MODE_COAX1     (UTL_DSP_PR_CONNECT_MODE_COAX1,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    ConnectModeCOAX2Property    = new UTL_DIGHSB_PR_CONNECT_MODE_COAX2     (UTL_DSP_PR_CONNECT_MODE_COAX2,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    ConnectModeABUSProperty     = new UTL_DIGHSB_PR_CONNECT_MODE_ABUS      (UTL_DSP_PR_CONNECT_MODE_ABUS,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectModeCOAX3Property    = new UTL_DIGHSB_PR_CONNECT_MODE_COAX3     (UTL_DSP_PR_CONNECT_MODE_COAX3,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    ConnectModeDUT_ABUSProperty = new UTL_DIGHSB_PR_CONNECT_MODE_DUT_ABUS  (UTL_DSP_PR_CONNECT_MODE_DUT_ABUS,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectStateDUT_ABUSProperty= new UTL_DIGHSB_PR_CONNECT_STATE_DUT_ABUS (UTL_DSP_PR_CONNECT_STATE_DUT_ABUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectStateDUTProperty     = new UTL_DIGHSB_PR_CONNECT_STATE_DUT      (UTL_DSP_PR_CONNECT_STATE_DUT,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectStateCOAX1Property   = new UTL_DIGHSB_PR_CONNECT_STATE_COAX1    (UTL_DSP_PR_CONNECT_STATE_COAX1,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectStateCOAX2Property   = new UTL_DIGHSB_PR_CONNECT_STATE_COAX2    (UTL_DSP_PR_CONNECT_STATE_COAX2,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ConnectStateABUSProperty    = new UTL_DIGHSB_PR_CONNECT_STATE_ABUS     (UTL_DSP_PR_CONNECT_STATE_ABUS,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    DecimationRatioProperty     = new UTL_DIGHSB_PR_DECIMATION_RATIO       (UTL_DSP_PR_DECIMATION_RATIO,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    DigitalFilterProperty       = new UTL_DIGHSB_PR_DIGITAL_FILTER         (UTL_DSP_PR_DIGITAL_FILTER,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    DividerValueProperty        = new UTL_DIGHSB_PR_DIVIDER_VALUE          (UTL_DSP_PR_DIVIDER_VALUE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    DownconversionStatusProperty = new UTL_DIGHSB_PR_DOWNCONVERSION_STATUS (UTL_DSP_PR_DOWNCONVERSION_STATUS,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources);
    DUTImpedanceProperty        = new UTL_DIGHSB_PR_DUT_IMPEDANCE          (UTL_DSP_PR_DUT_IMPEDANCE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    FilterFrequencyProperty     = new UTL_DIGHSB_PR_FILTER_FREQUENCY       (UTL_DSP_PR_FILTER_FREQUENCY,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    FilterProperty              = new UTL_DIGHSB_PR_FILTER                 (UTL_DSP_PR_FILTER,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    FunctionProperty            = new UTL_DIGHSB_PR_FUNCTION               (UTL_DSP_PR_FUNCTION,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    IFProperty                  = new UTL_DIGHSB_PR_IF                     (UTL_DSP_PR_IF,                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    InvalidMeasureValueProperty = new UTL_DIGHSB_PR_INVALID_MEASURE_VALUE  (UTL_DSP_PR_INVALID_MEASURE_VALUE,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    LoopCountProperty           = new UTL_DIGHSB_PR_LOOP_COUNT             (UTL_DSP_PR_LOOP_COUNT,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    LowPrecisionModeProperty    = new UTL_DIGHSB_PR_LOW_PRECISION_MODE     (UTL_DSP_PR_LOW_PRECISION_MODE,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    LowSamplingModeProperty     = new UTL_DIGHSB_PR_LOW_SAMPLING_MODE      (UTL_DSP_PR_LOW_SAMPLING_MODE,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    ConnectStateCOAX3Property   = new UTL_DIGHSB_PR_CONNECT_STATE_COAX3    (UTL_DSP_PR_CONNECT_STATE_COAX3,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    MarkerDataProperty          = new UTL_DIGHSB_PR_MARKER_DATA            (UTL_DSP_PR_MARKER_DATA,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)); 
    MarkerStateProperty         = new UTL_DIGHSB_PR_MARKER_STATE           (UTL_DSP_PR_MARKER_STATE,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    OffsetProperty              = new UTL_DIGHSB_PR_OFFSET                 (UTL_DSP_PR_OFFSET,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources); 
    OffsetModeProperty          = new UTL_DIGHSB_PR_OFFSET_MODE            (UTL_DSP_PR_OFFSET_MODE,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources); 
    OverrangeProperty           = new UTL_DIGHSB_PR_OVERRANGE              (UTL_DSP_PR_OVERRANGE_FLAG,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE), maxResources); 
    StatusProperty           	= new UTL_DIGHSB_PR_STATUS	               (UTL_DSP_PR_STATUS,         		   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE), maxResources); 
    PointsProperty              = new UTL_DIGHSB_PR_POINTS                 (UTL_DSP_PR_POINTS,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE), maxResources); 
    RangeProperty               = new UTL_DIGHSB_PR_RANGE                  (UTL_DSP_PR_RANGE,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    ResolutionProperty          = new UTL_DIGHSB_PR_RESOLUTION             (UTL_DSP_PR_RESOLUTION,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    SampleClockReferenceProperty= new UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    SampleClockSourceProperty   = new UTL_DIGHSB_PR_SAMPLE_CLOCK_SOURCE    (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 

    SampleClockReferenceSyncrefProperty = new UTL_DIGHSB_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 

    SampleRateProperty          = new UTL_DIGHSB_PR_SAMPLE_RATE            (UTL_DSP_PR_SAMPLE_RATE,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), maxResources); 
    SamplesPerPointProperty     = new UTL_DIGHSB_PR_SAMPLES_PER_POINT      (UTL_DSP_PR_SAMPLES_PER_POINT,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    StopProperty                = new UTL_DIGHSB_PR_STOP                   (UTL_DSP_PR_STOP,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)); 
    TimeoutProperty             = new UTL_DIGHSB_PR_TIMEOUT                (UTL_DSP_PR_TIMEOUT,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)); 
    TriggerDelayProperty        = new UTL_DIGHSB_PR_TRIGGER_DELAY          (UTL_DSP_PR_TRIGGER_DELAY,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    TriggerEventStartProperty   = new UTL_DIGHSB_PR_TRIGGER_EVENT_START    (UTL_DSP_PR_TRIGGER_EVENT_START,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerEventStepProperty    = new UTL_DIGHSB_PR_TRIGGER_EVENT_STEP     (UTL_DSP_PR_TRIGGER_EVENT_STEP,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerEventLoopProperty    = new UTL_DIGHSB_PR_TRIGGER_EVENT_LOOP     (UTL_DSP_PR_TRIGGER_EVENT_LOOP,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerSourceStartProperty  = new UTL_DIGHSB_PR_TRIGGER_SOURCE_START   (UTL_DSP_PR_TRIGGER_SOURCE_START,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerSourceStepProperty   = new UTL_DIGHSB_PR_TRIGGER_SOURCE_STEP    (UTL_DSP_PR_TRIGGER_SOURCE_STEP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerSourceLoopProperty   = new UTL_DIGHSB_PR_TRIGGER_SOURCE_LOOP    (UTL_DSP_PR_TRIGGER_SOURCE_LOOP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerStatusStartProperty  = new UTL_DIGHSB_PR_TRIGGER_STATUS_START   (UTL_DSP_PR_TRIGGER_STATUS_START,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerStatusStepProperty   = new UTL_DIGHSB_PR_TRIGGER_STATUS_STEP    (UTL_DSP_PR_TRIGGER_STATUS_STEP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerStatusLoopProperty   = new UTL_DIGHSB_PR_TRIGGER_STATUS_LOOP    (UTL_DSP_PR_TRIGGER_STATUS_LOOP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    TriggerSyncrefStartProperty = new UTL_DIGHSB_PR_TRIGGER_SYNCREF_START  (UTL_DSP_PR_TRIGGER_SYNCREF_START,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    TriggerSyncrefStepProperty  = new UTL_DIGHSB_PR_TRIGGER_SYNCREF_STEP   (UTL_DSP_PR_TRIGGER_SYNCREF_STEP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    TriggerSyncrefLoopProperty  = new UTL_DIGHSB_PR_TRIGGER_SYNCREF_LOOP   (UTL_DSP_PR_TRIGGER_SYNCREF_LOOP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    UTPAveragesProperty         = new UTL_DIGHSB_PR_UTP_AVERAGES           (UTL_DSP_PR_UTP_AVERAGES,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
    VcoDividerValueProperty     = new UTL_DIGHSB_PR_VCO_DIVIDER_VALUE      (UTL_DSP_PR_VCO_DIVIDER_VALUE,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    WaitProperty                = new UTL_DIGHSB_PR_WAIT                   (UTL_DSP_PR_WAIT,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources); 
    WaveformDataProperty        = new UTL_DIGHSB_PR_WAVEFORM_DATA          (UTL_DSP_PR_WAVEFORM_DATA,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)); 
    ConnectProperty             = new UTL_DIGHSB_PR_CONNECT                (UTL_DSP_PR_CONNECT,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    DownconversionProperty      = new UTL_DIGHSB_PR_DOWNCONVERSION         (UTL_DSP_PR_DOWNCONVERSION,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    MarkerProperty              = new UTL_DIGHSB_PR_MARKER                 (UTL_DSP_PR_MARKER,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    SampleClockProperty         = new UTL_DIGHSB_PR_SAMPLE_CLOCK           (UTL_DSP_PR_SAMPLE_CLOCK,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    TriggerConnectProperty      = new UTL_DIGHSB_PR_TRIGGER_CONNECT        (UTL_DSP_PR_TRIGGER_CONNECT,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    WaveformProperty            = new UTL_DIGHSB_PR_WAVEFORM               (UTL_DSP_PR_WAVEFORM,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)); 
    WaveformReadProperty        = new UTL_DIGHSB_PR_WAVEFORM_READ          (UTL_DSP_PR_WAVEFORM_READ,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)); 
    WaveformSetupReadProperty   = new UTL_DIGHSB_PR_WAVEFORM_SETUP_READ    (UTL_DSP_PR_WAVEFORM_SETUP_READ,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE)); 
    InitializeProperty          = new UTL_DIGHSB_PR_INITIALIZE             (UTL_DSP_PR_INITIALIZE,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)); 
    StartProperty 				= new UTL_DIGHSB_PR_START 				   (UTL_DSP_PR_START, 				   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE), maxBoards);
    PrepareProperty             = new UTL_DIGHSB_PR_PREPARE                (UTL_DSP_PR_PREPARE,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ), maxBoards);

    AbusQueryProperty           = new UTL_DIGHSB_PR_ABUS_CONNECT_QUERY     (UTL_DSP_PR_ABUS_CONNECT_QUERY,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY ));
    AbusSetupProperty           = new UTL_DIGHSB_PR_ABUS_CONNECT_SETUP     (UTL_DSP_PR_ABUS_CONNECT_SETUP,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY));

    GenerateTriggerProperty     = new UTL_DIGHSB_PR_GENERATE_TRIGGERS      (UTL_DSP_PR_GENERATE_TRIGGERS,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE));
#if 0
    SynchronizeDDCProperty      = new UTL_DIGHSB_PR_SYNCHRONIZE_DDC        (UTL_DSP_PR_SYNCHRONIZE_DDC,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources);
    EnableUTPSyncProperty       = new UTL_DIGHSB_PR_ENABLE_UTP_SYNC        (UTL_DSP_PR_ENABLE_UTP_SYNC,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources);
#else
    SynchronizeDDCProperty      = new UTL_DIGHSB_PR_SYNCHRONIZE_DDC        (UTL_DSP_PR_SYNCHRONIZE_DDC,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources);
    EnableUTPSyncProperty       = new UTL_DIGHSB_PR_ENABLE_UTP_SYNC        (UTL_DSP_PR_ENABLE_UTP_SYNC,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources);
#endif

    ConverterRateProperty       = new UTL_DIGHSB_PR_CONVERTER_RATE         (UTL_DSP_PR_CONVERTER_RATE,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources); 
		SelectedWaveformsProperty   = new UTL_PROPERTY_STRING_PM1D             (UTL_DSP_PR_SELECTED_WAVEFORM,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources, ""); 

    // Register singleton properties
    RegisterProperty (BandRejectFilterProperty);
    RegisterProperty (CarrierProperty);
    RegisterProperty (ConnectProperty);
    RegisterProperty (ConfigurationProperty);
    RegisterProperty (ConnectDZProperty);                 
    RegisterProperty (ConnectModeDUTProperty);                 
    RegisterProperty (ConnectModeCOAX1Property);                 
    RegisterProperty (ConnectModeCOAX2Property); 
    RegisterProperty (ConnectModeCOAX3Property); 	                
    RegisterProperty (ConnectModeABUSProperty);                 

    RegisterProperty (ConnectModeDUT_ABUSProperty);                 
    RegisterProperty (ConnectStateDUT_ABUSProperty);             

    RegisterProperty (ConnectStateDUTProperty);                
    RegisterProperty (ConnectStateCOAX1Property);                
    RegisterProperty (ConnectStateCOAX2Property);
    RegisterProperty (ConnectStateCOAX3Property);	                
    RegisterProperty (ConnectStateABUSProperty);                

    RegisterProperty (DecimationRatioProperty);
    RegisterProperty (DigitalFilterProperty);
    RegisterProperty (DividerValueProperty);
    RegisterProperty (DownconversionProperty);
    RegisterProperty (DownconversionStatusProperty);
    RegisterProperty (DUTImpedanceProperty);
    RegisterProperty (FilterProperty);
    RegisterProperty (FilterFrequencyProperty);
    RegisterProperty (FunctionProperty);
    RegisterProperty (IFProperty);
    RegisterProperty (InitializeProperty);
    RegisterProperty (InvalidMeasureValueProperty);
    RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxResources, false));
    RegisterProperty (LoopCountProperty);
    RegisterProperty (LowPrecisionModeProperty);
    RegisterProperty (LowSamplingModeProperty);
    RegisterProperty (MarkerProperty);
    RegisterProperty (MarkerDataProperty);
    RegisterProperty (MarkerStateProperty);
    RegisterProperty (OffsetProperty);
    RegisterProperty (OffsetModeProperty);
    RegisterProperty (OverrangeProperty);
    RegisterProperty (StatusProperty);
    RegisterProperty (PointsProperty);
    RegisterProperty (PrepareProperty);
    RegisterProperty (RangeProperty);
    RegisterProperty (ResolutionProperty);
    RegisterProperty (SampleClockProperty);
    RegisterProperty (SampleClockReferenceProperty);        
    RegisterProperty (SampleClockReferenceSyncrefProperty); 
    RegisterProperty (SampleClockSourceProperty);           
    RegisterProperty (SampleRateProperty);
    RegisterProperty (StartProperty);
    RegisterProperty (StopProperty);
    RegisterProperty (TimeoutProperty);                     
    RegisterProperty (TriggerConnectProperty);
    RegisterProperty (TriggerDelayProperty);
    RegisterProperty (TriggerEventStartProperty);                
    RegisterProperty (TriggerEventStepProperty);                
    RegisterProperty (TriggerEventLoopProperty);                
    RegisterProperty (TriggerSourceStartProperty);               
    RegisterProperty (TriggerSourceStepProperty);               
    RegisterProperty (TriggerSourceLoopProperty);               
    RegisterProperty (TriggerStatusStartProperty);
    RegisterProperty (TriggerStatusStepProperty);
    RegisterProperty (TriggerStatusLoopProperty);
    RegisterProperty (TriggerSyncrefStartProperty);              
    RegisterProperty (TriggerSyncrefStepProperty);              
    RegisterProperty (TriggerSyncrefLoopProperty);              
    RegisterProperty (UTPAveragesProperty);
    RegisterProperty (VcoDividerValueProperty);
    RegisterProperty (WaitProperty);
    RegisterProperty (WaveformDataProperty);
    RegisterProperty (WaveformProperty);
    RegisterProperty (WaveformReadProperty);
    RegisterProperty (WaveformSetupReadProperty);

    // ABUS Connection Related Properties
    RegisterProperty (AbusQueryProperty);
    RegisterProperty (AbusSetupProperty);

    RegisterProperty (SynchronizeDDCProperty);
    RegisterProperty (EnableUTPSyncProperty);

    RegisterProperty (GenerateTriggerProperty);
 
    // property to store selected pattern name
    SelectedPatternName         = new UTL_DIGHSB_PR_SELECTED_PATTERN_NAME  (UTL_DSP_PR_SELECTED_PATTERN_NAME, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), maxResources);
    RegisterProperty (SelectedPatternName);
    RegisterProperty (ConverterRateProperty);

    // Register the GDT instrument for the hardware type
    RegisterGDTInstrument(new DIGHSB_GDT_Instrument(HWTypeDIGHSB    )); 
    RegisterGDTInstrument(new DIGHSB_GDT_Instrument(HWTypeDIGHSB_BL3)); 
	
    // Get instance of property manager as file scope pointer
    PropertyMgr = UnisonDriver->GetPropertyManager();
    
#ifdef TRACE_DIGHSB
        printf("TRACE[DIGHSB]=> Leaving DIGHSB_DRIVER::Initialize\n");
#endif
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::InitializeCache()
//--------------------------------------------------------------------------------------------------------------------------
void DIGHSB_DRIVER::InitializeCache()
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
void DIGHSB_DRIVER::InitializeAllBoards()
{
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
        if (LegacyDriver->IsThis(i))
        {
            STISTATUS status = LegacyDriver->BoardInit(i, FALSE);

        	if (status != STISTATUS_OK)
	    {
		UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to BoardInit in legacy driver failed", 
				UTL_VOID, NO_SITES, "Board #", IntS(i), __FILE__, __LINE__);
	    }
        }
    }
}

//--------------------------------------------------------------------------------------------------------------------------
// DIGHSB_DRIVER::ProcessEvent()
//--------------------------------------------------------------------------------------------------------------------------
void DIGHSB_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
    case UTL_DRIVER_EVENT_POWER_CYCLED:
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        InitializeAllBoards();     
        InitializeCache();  
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        break;
    case UTL_DRIVER_EVENT_END_OF_TEST: 
        {
	    bool  slotInitialized[OEM_TOTAL_SLOTS];
	    for (short slot=0; slot<OEM_TOTAL_SLOTS; slot++) slotInitialized[slot] = false;
	    
	    // Read was not completed, reset board upon end of test
	    while ( !DighsbStartedList.empty() )
	    {
	        utl_IPinMLIter          iter;
		StartedHWInfo           unfinished = DighsbStartedList.front();

#if 0
		// COMMENTED THIS OUT
		// NOTE: this is done in LegacyDriver->BoardInit() below when 2nd parameter set to true
		// reset all clock domain
		if ( STISTATUS_OK != LegacyDriver->ResetClock(unfinished.Slot) )
		{
		    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ResetClock in legacy driver failed", 
				    UTL_VOID, NO_SITES, "Slot #", IntS(unfinished.Slot), __FILE__, __LINE__);
		}
		printf("===========================>EOT : initializing slot:%d  channel:%d\n", unfinished.Slot, unfinished.Channel);
#endif
                // make sure to call Legacy Driver BoardInit ONCE per Slot
		if (!slotInitialized[unfinished.Slot])
		{
		    LegacyDriver->BoardInit(unfinished.Slot, true);
		    slotInitialized[unfinished.Slot] = true;
		}
		InitializeProperty->BoardInit(unfinished.Slot, unfinished.Channel, unfinished.Instance);

		StartedHWInfo unfinishedPin (unfinished.Slot, unfinished.Channel, unfinished.Instance);
		DighsbStartedList.remove(unfinishedPin);

		DelayManager->Wait(20.0e-3);
	    }
	}
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
        break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        break;
    default:                                                                        
        break;
    }
}

#ifdef DIGHSB_PLUGIN
//**************************************************************************************************
namespace {
    // AWGHSB changed to a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class DIGHSBFactory : public UTL_DRIVER_MANAGER::PluginFactory<DIGHSB_DRIVER> {
    public:
        DIGHSBFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<DIGHSB_DRIVER>(DIGHSB_PHYSICAL_NAME) {
            UnisonDriver = static_cast<DIGHSB_DRIVER*>(getDriver());
        }
        ~DIGHSBFactory() {}
    };
    DIGHSBFactory dighsbFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
#else
//--------------------------------------------------------------------------------------------------------------------------
// get_dighsb_driver_instance()
//--------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dighsb_driver_instance()
{
    if (!UnisonDriver)
    {
        UnisonDriver = new DIGHSB_DRIVER();
    }
    return UnisonDriver;
}
#endif
