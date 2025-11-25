//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighr.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-02 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"


#include "dighr.h"
#include "target_name.h"

// IDrivers
#include "DspHr/DigHr.h"
#include "InitTester.h"
#include "UTLConnectionManager.h"
#include "config/xseries_dighr/DIGHRGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define UTL_DIGHR_MAX_CHANNELS 128


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
static DIGHR_DRIVER* DIGHRDriver = NULL;

// property manager pointer
static UTL_PROPERTY_MANAGER* DIGHRPropertyManager = NULL;

// current waveform pointer
static const UTL_DSP_WAVEFORM* DIGHRWaveform = NULL;

// current marker requested
static DSP_MARKER DIGHRMarker= UTL::DSP_MARKER_ALL;

// waveform count
static UnsignedM1D DIGHRWaveformCount;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_BAND_REJECT_FILTER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_BAND_REJECT_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
  public:

    // constructor
    UTL_DIGHR_PR_BAND_REJECT_FILTER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_FILTER_BYPASS) 
    {
      AddConstraint(DSP_FILTER_BYPASS);
      AddConstraint(DSP_FILTER_BAND_REJECT);
    }
};

static UTL_DIGHR_PR_BAND_REJECT_FILTER* DIGHRBandRejectFilter = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONFIGURATION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONFIGURATION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_CONFIG_DIRECT) 
    {
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const DSPConfigM1D& config)
    {
    }
};

static UTL_DIGHR_PR_CONFIGURATION* DIGHRConfiguration = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_MODE_ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_MODE_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_MODE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_MODE_SE) 
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_DIGHR_PR_CONNECT_MODE_ABUS* DIGHRConnectModeABUS = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_MODE_COAX1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_MODE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_MODE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_MODE_SE) 
    {
      // add valid connection states: on and off
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_DIGHR_PR_CONNECT_MODE_COAX1* DIGHRConnectModeCOAX1 = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_MODE_DUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_MODE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_MODE_SE) 
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_DIGHR_PR_CONNECT_MODE_DUT* DIGHRConnectModeDUT = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_STATE_ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_STATE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CONNECT_OFF) 
    {
      // add valid connection states: on and off
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHR_PR_CONNECT_STATE_ABUS* DIGHRConnectStateABUS = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_STATE_COAX1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_STATE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_STATE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CONNECT_OFF) 
    {
      // add valid connection paths: COAX1, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHR_PR_CONNECT_STATE_COAX1* DIGHRConnectStateCOAX1 = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, CONNECT_OFF) 
    {
      // add valid connection states: on and off
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_DIGHR_PR_CONNECT_STATE_DUT* DIGHRConnectStateDUT = NULL;


// Define to enable AWGHR tracing 
//#define TRACE_AWGHR                                      1
static unsigned abusConnectionID = 0; // used for abus connection management
UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

//-------------------------------------------------------------------------------
//  ABUS_CONNECT_QUERY
//-------------------------------------------------------------------------------

class UTL_DIGHR_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
    public:    
    UTL_DIGHR_PR_ABUS_CONNECT_QUERY (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT_PINML(propertyId, description)
    {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};


void UTL_DIGHR_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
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
                int chanType = instance % 4;
                if (chanType == 0)        // OddPos
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1;
                else if (chanType == 1)  // OddNeg 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_2;
                else if (chanType == 2)  // EvenPos 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_3;
                else if (chanType == 3)  // EvenNeg 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HS | UTL_CALBUS_LS;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_DIFF == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                int chanType = instance % 4;
                if (chanType == 0 || chanType == 1 )        // Odd
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2;
                else  // chanType == 2 || chanType == 3   Even
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_3 | UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HS | UTL_CALBUS_LS;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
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

//-------------------------------------------------------------------------------
//  ABUS_CONNECT_SETUP
//-------------------------------------------------------------------------------

class UTL_DIGHR_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
  public:    
  UTL_DIGHR_PR_ABUS_CONNECT_SETUP (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML (propertyId, description)
  {}
  bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool UTL_DIGHR_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    
    if ( (SYS_DSP_MODE_SE == setup.Mode)
        || (SYS_DSP_MODE_DIFF == setup.Mode) )
    {
        // valid mode for AWGHR
        return true;
    }
    
    return false;
}


bool UTL_DIGHR_PR_ABUS_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    
    if ( (SYS_DSP_MODE_SE == setup.Mode)
        || (SYS_DSP_MODE_DIFF == setup.Mode) )
    {
        // valid mode for AWGHR
        return true;
    }
    
    return false;
}

void UTL_DIGHR_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    int              num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;
    
    SITE             site;
    int              instance  = 0;
    int              pin_index = 0;
    UINT             channel   = 0;
    UINT             slot      = 0;
    UINT             points    = 0;
    
    // get driver pointer
    DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
    DIGHR_CONNECTIONTYPE conn = DIGHR_CONNECTIONTYPE_MAX;

    
#ifdef TRACE_DIGHR
    const char *     ctype;    // used for debug messages
#endif
    
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    
#ifdef TRACE_DIGHR
    printf( "TRACE[DIGHR] => _PR_ABUS_CONNECT_SETUP::Write");
    printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ? "Connect" : "Disconnect", num_pins);
    printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        instance = (*piter).GetInstance();
        channel = (*piter).GetBoardChannel();
        slot = (*piter).GetBoardSlot();
        pin_index = (*piter).GetPinIndex();
        site = (*piter).GetSite();
        printf ("TRACE[DIGHR] => ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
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
                bool positive = ((instance % 2) == 0);
                switch (setup.Mode)
                {
                    case SYS_DSP_MODE_SE:
                        if ( positive)
                        {
#ifdef TRACE_DIGHR
                            ctype          = "DIGHR_ANA_SINGLE_ENDED_POS";
#endif
                            conn =  DIGHR_ANA_SINGLE_ENDED_POS; 
                        }
                        else 
                        {
#ifdef TRACE_DIGHR
                            ctype          = "DIGHR_ANA_SINGLE_ENDED_NEG";
#endif
                            conn =  DIGHR_ANA_SINGLE_ENDED_NEG;
                        }
                        break;
                    case SYS_DSP_MODE_DIFF:
#ifdef TRACE_AWGHR
                        ctype          = "DIGHR_ANA_DIFFERENTIAL";
#endif
                        conn =  DIGHR_ANA_DIFFERENTIAL;
                        break;
                    default:
#ifdef TRACE_DIGHR
                        ctype = " Huh???";   // if validate properly, should never happen
#endif
                        break;
                }
                /*
                // check if calbus is to be used
                if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))  //(points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
                {
                #ifdef TRACE_DIGHR
                ctype          = "AWGHR_CONN_CAL_DIFF";
                #endif
                
                connectionType =  AWGHR_CONN_CAL_DIFF;
                dspConnectMode =  DSP_MODE_DIFF;
                }
                else if (points == (UTL_CALBUS_HS | UTL_CALBUS_LF))//(points == UTL_CALBUS_HF)
                {
                #ifdef TRACE_DIGHR
                ctype          = (instance%2) ? "AWGHR_CONN_CAL_SE_P" : "AWGHR_CONN_CAL_SE_N";
                #endif
                
                connectionType =  (instance%2) ? AWGHR_CONN_CAL_SE_P : AWGHR_CONN_CAL_SE_N;
                dspConnectMode =  DSP_MODE_SE;
                }
                */
                // call AwgHrConnect() in legacy driver
                
                // make connection
                dighr->Connect(slot,channel, conn);

                // save to appropriate cache
                DIGHRConnectStateABUS->SetCache(instance, CONNECT_ON);
                DIGHRConnectModeABUS->SetCache(instance, (setup.Mode == SYS_DSP_MODE_SE) ? DSP_MODE_SE : DSP_MODE_DIFF);
                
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
                
                dighr->Disconnect(slot, channel);
                
#ifdef TRACE_AWGHR
                printf("TRACE[TRACE_DIGHR] => Calling dighr->Disconnect(slot=%d, channel=%d)\n", slot, channel);
#endif
                DIGHRConnectStateABUS->SetCache(instance, CONNECT_OFF);
            }
        }
    }
    DelayManager->QueueSystemDelay (1e-3);
    return;
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_DECIMATION_RATIO
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_UNSIGNED_PM1D UTL_DIGHR_PR_DECIMATION_RATIO;

static UTL_DIGHR_PR_DECIMATION_RATIO* DIGHRDecimationRatio = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_DIVIDER_VALUE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_UNSIGNED_PM1D UTL_DIGHR_PR_DIVIDER_VALUE;

static UTL_DIGHR_PR_DIVIDER_VALUE* DIGHRDividerValue = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_DUT_IMPEDANCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// just save the dut impedance value in the cache and do nothing with it
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0Hz to 1MHz
      mini = 0.0;
      maxi = 0.0;
    }
};

static UTL_DIGHR_PR_DUT_IMPEDANCE* DIGHRDUTImpedance = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_FILTER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
  public:

    // constructor
    UTL_DIGHR_PR_FILTER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_FILTER_BYPASS) 
    {
      // add valid lowpass filter modes: none, antialias and noise reduction
      AddConstraint(DSP_FILTER_BYPASS);
      AddConstraint(DSP_FILTER_LOW_PASS);
      AddConstraint(DSP_FILTER_NOISE);
    }
};

static UTL_DIGHR_PR_FILTER* DIGHRFilter = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_FILTER_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_FILTER_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0Hz to 1MHz
      mini = 0.0;
      maxi = 1e6;
    }
};

static UTL_DIGHR_PR_FILTER_FREQUENCY* DIGHRFilterFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_FUNCTION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_FUNCTION : public UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>
{
  public:

    // constructor
    UTL_DIGHR_PR_FUNCTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_FUNCTION_AC) 
    {
      AddConstraint(DSP_FUNCTION_AC);
      AddConstraint(DSP_FUNCTION_DC);
    }
};

static UTL_DIGHR_PR_FUNCTION* DIGHRFunction = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_INVALID_MEASURE_VALUE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_FLOAT_PM1D UTL_DIGHR_PR_INVALID_MEASURE_VALUE;

static UTL_DIGHR_PR_INVALID_MEASURE_VALUE* DIGHRInvalidMeasureValue = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_LOW_PRECISION_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_LOW_PRECISION_MODE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_LOW_PRECISION_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, false) 
    {
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const BoolM1D& mode)
    {
    }
};

static UTL_DIGHR_PR_LOW_PRECISION_MODE* DIGHRLowPrecisionMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_LOW_SAMPLING_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_LOW_SAMPLING_MODE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_LOW_SAMPLING_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, false) 
    {
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const BoolM1D& mode)
    {
    }
};

static UTL_DIGHR_PR_LOW_SAMPLING_MODE* DIGHRLowSamplingMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_MARKER_STATE
// UTL_DIGHR_PR_MARKER_STATE_1
// UTL_DIGHR_PR_MARKER_STATE_2
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_BOOL_PM1D UTL_DIGHR_PR_MARKER_STATE;

static UTL_DIGHR_PR_MARKER_STATE* DIGHRMarkerState = NULL;
static UTL_DIGHR_PR_MARKER_STATE* DIGHRMarkerState1 = NULL;
static UTL_DIGHR_PR_MARKER_STATE* DIGHRMarkerState2 = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_OFFSET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: -6V to +6V
      mini = -6.0;
      maxi = 6.0;
    }

    // write
    //
    void Write (const utl_IPinML& pins, const FloatM1D &value) 
    {
       // get driver pointer
       DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
       // loop pins
       //
       utl_IPinMLIter ipin;
       utl_IRFloatM1DIter iOffset( value, ipin);
       for (ipin = pins.Begin(); !ipin.End(); ipin++)
       {
         // get pin info
         int instance = (*ipin).GetInstance();
         if ( this->IsRedundant( instance, *iOffset ) )
         {
           continue;
         }
        // set the offset
        dighr->SetOffset( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iOffset );

        this->SetCache( instance, *iOffset );
      }
    }
};

static UTL_DIGHR_PR_OFFSET* DIGHROffset = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_OFFSET_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>
{
  public:

    // constructor
    UTL_DIGHR_PR_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_OFFSET_GROUND) 
    {
      // add valid offset modes: ground and internal
      AddConstraint(DSP_OFFSET_GROUND);
      AddConstraint(DSP_OFFSET_INTERNAL);
    }
};

static UTL_DIGHR_PR_OFFSET_MODE* DIGHROffsetMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_OUTPUT_CLOCK_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_OUTPUT_CLOCK_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_OUTPUT_CLOCK_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 1e6) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0Hz to 25Mhz
      mini = 0.0;
      maxi = 25e6;
    }
};

static UTL_DIGHR_PR_OUTPUT_CLOCK_FREQUENCY* DIGHROutputClockFrequency = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_OUTPUT_CLOCK_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_OUTPUT_CLOCK_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_MODE>
{
  public:

    // constructor
    UTL_DIGHR_PR_OUTPUT_CLOCK_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_MODE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_CLOCK_MODE_OFF) 
    {
      // add valid output clock modes : off, sine and square
      AddConstraint(DSP_CLOCK_MODE_OFF);
      AddConstraint(DSP_CLOCK_MODE_SINE);
      AddConstraint(DSP_CLOCK_MODE_SQUARE);
    }
};

static UTL_DIGHR_PR_OUTPUT_CLOCK_MODE* DIGHROutputClockMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_POINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_POINTS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 1) 
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const
    {
      // set constraints: 1 to 512K
      mini = 1;
      maxi = 512*1024;
    }
};

static UTL_DIGHR_PR_POINTS* DIGHRPoints = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_RANGE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_RANGE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: -6V to +6V
      mini = -6.0;
      maxi = 6.0;
    }
};

static UTL_DIGHR_PR_RANGE* DIGHRRange = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_RESOLUTION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_RESOLUTION : public UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>
{
  public:

    // constructor
    UTL_DIGHR_PR_RESOLUTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_RESOLUTION_HR) 
    {
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const DSPResolutionM1D& resoltution)
    {
    }
};

static UTL_DIGHR_PR_RESOLUTION* DIGHRResolution = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_CLOCK_REFERENCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_SAMPLE_CLOCK_REFERENCE : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF>
{
  public:

    // constructor
    UTL_DIGHR_PR_SAMPLE_CLOCK_REFERENCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_CLOCK_REF_AUTO) 
    {
      // add valid clock references : auto
      AddConstraint(DSP_CLOCK_REF_AUTO);
    }
};

static UTL_DIGHR_PR_SAMPLE_CLOCK_REFERENCE* DIGHRSampleClockReference = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>
{
  public:

    // constructor
    UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_CLOCK_INTERNAL) 
    {
      // add valid clock sources : internal and syncbus
      AddConstraint(DSP_CLOCK_INTERNAL);
      AddConstraint(DSP_CLOCK_SYNCBUS);
    }
};

static UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE* DIGHRSampleClockSource = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_INT_PM1D UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE;

static UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE* DIGHRSampleClockSourceSyncLine = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCREF
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_STRING_PM1D UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCREF;

static UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCREF* DIGHRSampleClockSourceSyncRef = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_RATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_SAMPLE_RATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0Hz to 500kHz
      mini = 0.0;
      maxi = 500e3;
    }
};

static UTL_DIGHR_PR_SAMPLE_RATE* DIGHRSampleRate = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TIMEOUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
  public:

    // constructor
    UTL_DIGHR_PR_TIMEOUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_S (property_id, description, 1.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0s to 100s
      mini = 0.0;
      maxi = 100.0;
    }
};

static UTL_DIGHR_PR_TIMEOUT* DIGHRTimeout = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_DELAY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_TRIGGER_DELAY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 0.0) 
    {
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const FloatM1D& delay)
    {
    }
};

static UTL_DIGHR_PR_TRIGGER_DELAY* DIGHRTriggerDelay = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_EVENT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_TRIGGER_EVENT : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>
{
  public:

    // constructor
    UTL_DIGHR_PR_TRIGGER_EVENT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_TRIGGER_RISING) 
    {
      // add valid trigger events: rising
      AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_DIGHR_PR_TRIGGER_EVENT *DIGHRTriggerEventStart = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_TRIGGER_SOURCE : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
    UTL_DIGHR_PR_TRIGGER_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, UTL_DIGHR_MAX_CHANNELS, DSP_TRIGGER_SYNCBUS) 
    {
      // add valid trigger sources: syncbus
      AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_DIGHR_PR_TRIGGER_SOURCE *DIGHRTriggerSourceStart = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_STATUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> UTL_DIGHR_PR_TRIGGER_STATUS;

static UTL_DIGHR_PR_TRIGGER_STATUS *DIGHRTriggerStatusStart = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_SYNCLINE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_INT_PM1D UTL_DIGHR_PR_TRIGGER_SYNCLINE;

static UTL_DIGHR_PR_TRIGGER_SYNCLINE *DIGHRTriggerSyncLineStart = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_SYNCREF
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef UTL_PROPERTY_STRING_PM1D UTL_DIGHR_PR_TRIGGER_SYNCREF;

static UTL_DIGHR_PR_TRIGGER_SYNCREF *DIGHRTriggerSyncRefStart = NULL;

// UTL_DIGHR_PR_UTP_AVERAGES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_UTP_AVERAGES : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_UTP_AVERAGES(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, 1) 
    {
    }

    // get constraints
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const
    {
      // set constraints: 1 to 512K
      mini = 1;
      maxi = 512*1024;
    }
};

static UTL_DIGHR_PR_UTP_AVERAGES* DIGHRUTPAverages = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_WAIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_DIGHR_PR_WAIT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_BOOL_PM1D (property_id, description, UTL_DIGHR_MAX_CHANNELS, false) 
    {
    }

    // read
    void Read(const utl_IPinML& pins, BoolM1D& wait)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
      if (!dighr)
        return;

      // loop pins
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
        // wait
        STISTATUS status = dighr->Wait((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), DIGHRTimeout->GetCache());
        if (status == STISTATUS_ERROR)
          return;

        // save result
        wait[(*ipin).GetSite()][(*ipin).GetPinIndex()] = (status == STISTATUS_OK ? true : false);
      }
    }
};

static UTL_DIGHR_PR_WAIT* DIGHRWait = NULL;




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXEC PROPERTIES (STRUCT_PINML, INT_PINML or READ only)
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_CONNECT 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;

      DSPConnectPathM1D pathM1D = st.Path;
  
      // validate task UTL_DSP_CONNECT_TASK
      if (st.Task == UTL_DSP_CONNECT_TASK)
      {
        // convert modes from S to M1D
        DSPConnectModeM1D mode(pins.GetNumPins(), DSPConnectModeM(st.Mode));

	utl_IPinMLIter     ipin;
	utl_IRWEnumM1DIter pathIter( pathM1D, ipin );
        for ( ipin = pins.Begin(); !ipin.End(); ipin++ )
        {

	  // validate path
	  if (*pathIter != DSP_TO_DUT && st.Path != DSP_TO_COAX1)
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return false;
	  }

	  // validate mode 
	  if (*pathIter == DSP_TO_DUT && !(DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, mode)))
	    return false;
	  else if (*pathIter == DSP_TO_COAX1 && !(DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, pins, mode)))
	    return false;
	}

	// create channel array
	bool channels[UTL_DIGHR_MAX_CHANNELS/2];
	for (short channel = 0 ; channel < (UTL_DIGHR_MAX_CHANNELS/2) ; channel++)
	  channels[channel] = false;

	// loop pins and check for duplicated channels
	bool duplicated = false;
	for (ipin = pins.Begin(); !ipin.End(); ipin++)
	  if (channels[(*ipin).GetInstance()/2])
            {
              duplicated = true;
              break;
            }
	
	// if duplicated report error
	if (duplicated)
          {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid duplicate channel", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
          }

        // otherwise return valid
        return true;
      }

      // validate task UTL_DSP_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
      {

	utl_IPinMLIter     ipin;
	utl_IRWEnumM1DIter pathIter( pathM1D, ipin );
        for ( ipin = pins.Begin(); !ipin.End(); ipin++ )
        {

	  // validate path
	  if (*pathIter != DSP_TO_DUT && *pathIter != DSP_TO_COAX1)
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return false;
	  }
	}
	 
	// otherwise return valid
	return true;
      }

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;

      SiteIter siter = ActiveSites.Begin();
      DSPConnectPathS pathS = st.Path[(*siter)][pin_index];

      // validate task UTL_DSP_CONNECT_TASK
      if (st.Task == UTL_DSP_CONNECT_TASK)
      {
        // validate path
        if (pathS != DSP_TO_DUT && pathS != DSP_TO_COAX1)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return false;
        }

        // validate mode (convert from S to M)
        if (pathS == DSP_TO_DUT && !(DIGHRConnectModeDUT->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;
        else if (pathS == DSP_TO_COAX1 && !(DIGHRConnectModeCOAX1->Validate(hw_type, DSPConnectModeM(st.Mode))))
          return false;

        // otherwise return valid
        return true;
      }

      // validate task UTL_DSP_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
      {
        // validate path
        if (pathS != DSP_TO_DUT && pathS != DSP_TO_COAX1)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return false;
        }

        // otherwise return valid
        return true;
      }

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // UTL_DSP_CONNECT_TASK
    void WriteConnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      DSPConnectPathM1D pathM1D = st.Path;

      // loop pins
      utl_IPinMLIter ipin;
      utl_IRWEnumM1DIter pathIter( pathM1D, ipin );
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get instance
        int instance = (*ipin).GetInstance();

        // redundancy check
        if (*pathIter == DSP_TO_DUT && DIGHRConnectStateDUT->IsRedundant (instance, CONNECT_ON) && DIGHRConnectModeDUT->IsRedundant (instance, st.Mode))
          continue;
        else if (*pathIter == DSP_TO_COAX1 && DIGHRConnectStateCOAX1->IsRedundant (instance, CONNECT_ON) && DIGHRConnectModeCOAX1->IsRedundant (instance, st.Mode))
          continue;

        // define connection
        DIGHR_CONNECTIONTYPE conn = DIGHR_CONNECTIONTYPE_MAX;
        bool positive = ((instance % 2) == 0);
        if (*pathIter == DSP_TO_DUT && st.Mode == DSP_MODE_SE)
          conn = positive ? DIGHR_SINGLE_ENDED_POS : DIGHR_SINGLE_ENDED_NEG;
        else if (*pathIter == DSP_TO_DUT && st.Mode == DSP_MODE_DIFF)
          conn = DIGHR_DIFFERENTIAL;
        else if (*pathIter == DSP_TO_COAX1 && st.Mode == DSP_MODE_SE)
          conn = positive ? DIGHR_AUX_SINGLE_ENDED_POS : DIGHR_AUX_SINGLE_ENDED_NEG;
        else if (*pathIter == DSP_TO_COAX1 && st.Mode == DSP_MODE_DIFF)
          conn = DIGHR_AUX_DIFFERENTIAL;

        // make connection
        dighr->Connect((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), conn);

        // cache path and mode
        if (*pathIter == DSP_TO_DUT)
        {
          DIGHRConnectStateDUT->SetCache(instance, CONNECT_ON);
          DIGHRConnectModeDUT->SetCache(instance, st.Mode);
        }
        else if (*pathIter == DSP_TO_COAX1)
        {
          DIGHRConnectStateCOAX1->SetCache(instance, CONNECT_ON);
          DIGHRConnectModeCOAX1->SetCache(instance, st.Mode);
        }
      }
    }

    // UTL_DSP_DISCONNECT_TASK
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      DSPConnectPathM1D pathM1D = st.Path;
      
      // loop pins
      utl_IPinMLIter ipin;
      utl_IRWEnumM1DIter pathIter( pathM1D, ipin );
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get instance
        int instance = (*ipin).GetInstance();

        // redundancy check
        if (*pathIter == DSP_TO_DUT && DIGHRConnectStateDUT->IsRedundant (instance, CONNECT_OFF))
          continue;
        else if (*pathIter == DSP_TO_COAX1 && DIGHRConnectStateCOAX1->IsRedundant (instance, CONNECT_OFF))
          continue;

        // disconnect path
        dighr->Disconnect((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());

        // cache path and mode
        if (*pathIter == DSP_TO_DUT)
          DIGHRConnectStateDUT->SetCache(instance, CONNECT_OFF);
        else if (*pathIter == DSP_TO_COAX1)
          DIGHRConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
      }
    }

    // make connection
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

      // task UTL_DSP_CONNECT_TASK
      if (st.Task == UTL_DSP_CONNECT_TASK)
        WriteConnect (pins, st);

      // task UTL_DSP_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
        WriteDisconnect (pins, st); 
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_INITIALIZE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DIGHR_PR_INITIALIZE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
  	{
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // create local list of dighr boards to be initialized
      bool dighrs[OEM_TOTAL_SLOTS];
      for (short slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        dighrs[slot] = false;

      // loop all pins and save slot
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
          int   instance = (*ipin).GetInstance();
          SITE  site     = (*ipin).GetSite();
          int   pinIndex = (*ipin).GetPinIndex();
          int   slot     = (*ipin).GetBoardSlot();
          int   channel  = (*ipin).GetBoardChannel();
          // initialize boards
          if ( dighrs[slot] == false )
          {
              dighr->BoardInit(slot);
          }
          // reset clock mode and frequency
          dighr->SetPClock(slot, DSPHR_PCLOCK_OFF, 1.0e6);
          // save to cache
          DIGHROutputClockMode->SetCache(instance, DSP_CLOCK_MODE_OFF);
          DIGHROutputClockFrequency->SetCache(instance,  1.0e6);

          DIGHRSampleClockSource-> SetCache( instance, DSP_CLOCK_INTERNAL);
          DIGHRSampleClockSourceSyncRef-> SetCache( instance, "");

          dighrs[slot] = true;
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_MARKER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_MARKER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;

      // validate tasks UTL_DSP_MARKER_ENABLE_TASK, UTL_DSP_MARKER_DISABLE_TASK and UTL_DSP_MARKER_READ_TASK
      if (st.Task == UTL_DSP_MARKER_ENABLE_TASK || st.Task == UTL_DSP_MARKER_DISABLE_TASK || st.Task == UTL_DSP_MARKER_READ_TASK) 
      {
        // validate marker type
        if (st.Marker != UTL::DSP_MARKER_1 && st.Marker != UTL::DSP_MARKER_2 && st.Marker != UTL::DSP_MARKER_ALL)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // otherwise return valid
        return true;
      }

      // validate tasks UTL_DSP_MARKER_ENABLE_TASK, UTL_DSP_MARKER_DISABLE_TASK, UTL_DSP_MARKER_GET_STATE_TASK and UTL_DSP_MARKER_READ_TASK
      else if (st.Task == UTL_DSP_MARKER_GET_STATE_TASK) 
      {
        // validate marker type
        if (st.Marker != UTL::DSP_MARKER_1 && st.Marker != UTL::DSP_MARKER_2)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // otherwise return valid
        return true;
      }

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;

      // validate tasks UTL_DSP_MARKER_ENABLE_TASK, UTL_DSP_MARKER_DISABLE_TASK and UTL_DSP_MARKER_READ_TASK
      if (st.Task == UTL_DSP_MARKER_ENABLE_TASK || st.Task == UTL_DSP_MARKER_DISABLE_TASK || st.Task == UTL_DSP_MARKER_READ_TASK) 
      {
        // validate marker type
        if (st.Marker != UTL::DSP_MARKER_1 && st.Marker != UTL::DSP_MARKER_2 && st.Marker != UTL::DSP_MARKER_ALL)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // otherwise return valid
        return true;
      }

      // validate tasks UTL_DSP_MARKER_ENABLE_TASK, UTL_DSP_MARKER_DISABLE_TASK, UTL_DSP_MARKER_GET_STATE_TASK and UTL_DSP_MARKER_READ_TASK
      else if (st.Task == UTL_DSP_MARKER_GET_STATE_TASK) 
      {
        // validate marker type
        if (st.Marker != UTL::DSP_MARKER_1 && st.Marker != UTL::DSP_MARKER_2)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // otherwise return valid
        return true;
      }

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // UTL_DSP_MARKER_ENABLE_TASK
    void WriteEnable (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // define marker
      bool marker1 = (st.Marker == UTL::DSP_MARKER_1 || st.Marker == DSP_MARKER_ALL);
      bool marker2 = (st.Marker == UTL::DSP_MARKER_2 || st.Marker == DSP_MARKER_ALL);
      DSPHR_MARKERTYPE marker = (marker1 && marker2 ? DSPHR_MARKER_BOTH : (marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2));

      // loop pins
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get pin info
        int instance = (*ipin).GetInstance();

        // redundancy check
        if (!((marker1 && !DIGHRMarkerState1->IsRedundant(instance, marker1)) || (marker2 && !DIGHRMarkerState2->IsRedundant(instance, marker2))))
          continue;

        // enable marker
        if (dighr->EnableMarker((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), marker) != STISTATUS_OK)
          return;

        // save to cache
        if (marker1)
          DIGHRMarkerState1->SetCache(instance, true);
        if (marker2)
          DIGHRMarkerState2->SetCache(instance, true);
      }
    }

    // UTL_DSP_MARKER_DISABLE_TASK
    void WriteDisable (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // define marker
      bool marker1 = (st.Marker == UTL::DSP_MARKER_1 || st.Marker == DSP_MARKER_ALL);
      bool marker2 = (st.Marker == UTL::DSP_MARKER_2 || st.Marker == DSP_MARKER_ALL);
      DSPHR_MARKERTYPE marker = (marker1 && marker2 ? DSPHR_MARKER_BOTH : (marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2));

      // loop pins
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get pin info
        int instance = (*ipin).GetInstance();

        // redundancy check
        if (!((marker1 && DIGHRMarkerState1->IsRedundant(instance, true)) || (marker2 && DIGHRMarkerState2->IsRedundant(instance, true))))
          continue;

        // disable driver
        if (dighr->DisableMarker((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), marker) != STISTATUS_OK)
          return;

        // save to cache
        if (marker1)
          DIGHRMarkerState1->SetCache(instance, false);
        if (marker2)
          DIGHRMarkerState2->SetCache(instance, false);
      }
    }

    // UTL_DSP_GET_STATE_TASK
    void WriteGetState (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
    {
      // loop pins
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // save to cache (copy from _1 or _2 properties to base one)
        int instance = (*ipin).GetInstance();
        DIGHRMarkerState->SetCache(instance, (st.Marker == UTL::DSP_MARKER_1 ? DIGHRMarkerState1->GetCache(instance) : DIGHRMarkerState2->GetCache(instance)));
      }
    }

    // UTL_DSP_MARKER_READ_TASK
    void WriteReadData (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
    {
      // save waveform pointer
      DIGHRWaveform = st.Waveform;

      // save marker type
      DIGHRMarker = st.Marker;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_MARKER_STRUCT& st = (const UTL_DSP_MARKER_STRUCT&) value;

      // task UTL_DSP_MARKER_ENABLE_TASK
      if (st.Task == UTL_DSP_MARKER_ENABLE_TASK)
        WriteEnable (pins, st);          

      // task UTL_DSP_MARKER_DISABLE_TASK
      else if (st.Task == UTL_DSP_MARKER_DISABLE_TASK)
        WriteDisable (pins, st);         

      // task UTL_DSP_MARKER_GET_STATE_TASK
      else if (st.Task == UTL_DSP_MARKER_GET_STATE_TASK)
        WriteGetState (pins, st);        

      // task UTL_DSP_MARKER_READ_TASK
      else if (st.Task == UTL_DSP_MARKER_READ_TASK)
        WriteReadData (pins, st);            
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_MARKER_DATA
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_MARKER_DATA : public UTL_PROPERTY_UNSIGNED_PM2D
{
  public:

    // constructor
    UTL_DIGHR_PR_MARKER_DATA(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_UNSIGNED_PM2D (property_id, description) 
    {
    }

    // read
    void Read(const utl_IPinML& pins, UnsignedM2D& data)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // define marker
      bool marker1 = (DIGHRMarker == UTL::DSP_MARKER_1 || DIGHRMarker == DSP_MARKER_ALL);
      bool marker2 = (DIGHRMarker == UTL::DSP_MARKER_2 || DIGHRMarker == DSP_MARKER_ALL);
      DSPHR_MARKERTYPE marker = (marker1 && marker2 ? DSPHR_MARKER_BOTH : (marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2));

      // loop pins
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get pin info
        SITE site = (*ipin).GetSite();
        int instance = (*ipin).GetInstance();
        int pin_index = (*ipin).GetPinIndex();
        UINT slot    = (*ipin).GetBoardSlot();
        UINT channel = (*ipin).GetBoardChannel();

        // get # of points
        unsigned int points = DIGHRWaveform->GetPoints()[site];

        // get internal data pointer
        unsigned int *data_ptr, *data_ptr_end;
        UnsignedS2DRef tmpRef = data[site];
        tmpRef.GetPointers(data_ptr, data_ptr_end);

        // read marker data
        short* local_data = new short[points];
        if (dighr->ReadMarker(slot, channel, points, local_data, marker, DIGHRTimeout->GetCache()) != STISTATUS_OK)
        {
          UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ReadMarker in legacy driver failed",  
                *((const utl_PinSRec*)ipin), UTL_VOID, 
                   __FILE__, __LINE__); 
          delete [] local_data;
          return;
        }

        // move it to data array
        // copy from one dimensional array (locla_data) to two dimensional marker array (data_ptr)  
        // in the array word - bit0 is marker 1, bit1 is marker 2
        unsigned int offset = pin_index * points;
        int j = 0;
        for (int i = 0 ; i < points ; i++)
        {
          data_ptr[offset + j++] = local_data[i] & 1;
          data_ptr[offset + j++] = (local_data[i] & 2) >> 1 ;
        }
        // delete local array
        delete [] local_data;
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_OUTPUT_CLOCK 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_OUTPUT_CLOCK : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_OUTPUT_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_OUTPUT_CLOCK_STRUCT& st =(const UTL_DSP_OUTPUT_CLOCK_STRUCT&) value;
  
      // check task
      if (st.Task == UTL_DSP_OUTPUT_CLOCK_MODE_TASK)
      {
        // validate mode (convert from S to M1D)
        if (!DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_OUTPUT_CLOCK_MODE, pins, DSPClockModeM1D(pins.GetNumPins(), DSPClockModeM(st.Mode))))
          return false;

        // validate frequency
        if (!DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, pins, st.Frequency))
          return false;

        // if all ok return valid
        return true;
      }

      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate for hardware type
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_OUTPUT_CLOCK_STRUCT& st = (const UTL_DSP_OUTPUT_CLOCK_STRUCT&) value;

      // check task
      if (st.Task == UTL_DSP_OUTPUT_CLOCK_MODE_TASK)
      {
        // validate mode (convert from S to M)
        if (!(DIGHROutputClockMode->Validate(hw_type, DSPClockModeM(st.Mode))))
          return false;

        // validate frequency (convert from M1D to M)
        if (!(DIGHROutputClockFrequency->Validate(hw_type, st.Frequency[pin_index])))
          return false;

        // if all ok return valid
        return true;
      }

      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_OUTPUT_CLOCK_STRUCT& st = (const UTL_DSP_OUTPUT_CLOCK_STRUCT&) value;

      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // define clock mode
      DSPHR_PCLOCKMODE mode = DSPHR_PCLOCK_OFF;
      if (st.Mode == DSP_CLOCK_MODE_SINE)
        mode = DSPHR_PCLOCK_SINE;
      else if (st.Mode == DSP_CLOCK_MODE_SQUARE)
        mode = DSPHR_PCLOCK_SQUARE;

      // loop pins and data
      utl_IPinMLIter ipin;
      utl_IRFloatM1DIter ifrequency(st.Frequency, ipin);
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get pin info
        int instance = (*ipin).GetInstance();

        // redundancy check
        if (DIGHROutputClockMode->IsRedundant(instance, st.Mode) && DIGHROutputClockFrequency->IsRedundant(instance, *ifrequency))
          continue;

        // set clock mode and frequency
        dighr->SetPClock((*ipin).GetBoardSlot(), mode, *ifrequency);

        // save to cache
        DIGHROutputClockMode->SetCache(instance, st.Mode);
        DIGHROutputClockFrequency->SetCache(instance, *ifrequency);
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_PREPARE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DIGHR_PR_PREPARE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const int& value) const
    {
      // get waveform manager instance
      UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
      if (!waveform_manager)
        return false;

      // get first selected waveform
      UTL_CONST_WAVEFORM_ITERATOR iwave;
      const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM *>(waveform_manager->GetFirstSelectedWaveform(iwave));

      // check waveform type
      if (waveform == NULL || waveform->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not arbitrary", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
      }

      // loop all waveforms
      bool valid = true;
      while(waveform)
      {
        // get pins, convert to internal and filter by hardware type
        utl_IPinML mypins = UTL_GetInternalPinML(waveform->GetSelectedPins());
        mypins.SetFilter(utl_HWAttr(DIGHRDriver->HWTypeDIGHR));

        // check range (convert from M to M1D)
        if (!DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(pins.GetNumPins(), waveform->GetRange())))
          return false;

        // check points (convert from M to M1D)
        if (!DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_POINTS, pins, UnsignedM1D(pins.GetNumPins(), waveform->GetPoints())))
          return false;

        // check utp averages (convert from M to M1D)
        if (!DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_UTP_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), waveform->GetUTPAverages())))
          return false;

        // get next waveform
        waveform = dynamic_cast<const UTL_DSP_WAVEFORM *>(waveform_manager->GetNextSelectedWaveform(iwave));
      }

      // if all ok return valid
      return true;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const int& value) const
    {
      // get waveform manager instance
      UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
      if (!waveform_manager)
        return false;

      // get pin
      PinM& pin = (PinM&)((DIGHRPropertyManager->GetCurrentPins())[pin_index]);

      // get first selected waveform
      UTL_CONST_WAVEFORM_ITERATOR iwave;
      const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM *>(waveform_manager->GetFirstSelectedWaveform(iwave));

      // loop all waveforms
      bool valid = true;
      while(waveform)
      {
        // check waveform type
        if (waveform->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not arbitrary", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // check if pin belongs to waveform
        if (!(waveform->GetSelectedPins() >= pin))
          continue;

        // check range
        if (!DIGHRRange->Validate(hw_type, waveform->GetRange()))
          return false;

        // check points
        if (!DIGHRPoints->Validate(hw_type, waveform->GetPoints()))
          return false;

        // check utp averages
        if (!DIGHRUTPAverages->Validate(hw_type, waveform->GetUTPAverages()))
          return false;

        // get next waveform
        waveform = dynamic_cast<const UTL_DSP_WAVEFORM *>(waveform_manager->GetNextSelectedWaveform(iwave));
      }

      // if all ok return valid
      return true;
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
  	{
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);
      if (!dighr)
        return;

      // get waveform manager instance
      UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
      if (!waveform_manager)
        return;

      // waveform iterator
      UTL_CONST_WAVEFORM_ITERATOR iwave;

      // get first selected waveform
      UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetFirstSelectedWaveform(iwave));

      // loop all waveforms
      while(waveform)
      {
        // get selected pins, convert to internal and filter by hardware type
        utl_IPinML wave_pins = UTL_GetInternalPinML(waveform->GetSelectedPins());
        wave_pins.SetFilter(utl_HWAttr(DIGHRDriver->HWTypeDIGHR));

        // loop all pins and prepare waveform
        utl_IPinMLIter ipin;
        for (ipin = wave_pins.Begin() ; !ipin.End() ; ipin++)
        {
          // get pin info
          int instance = (*ipin).GetInstance();
          SITE site = (*ipin).GetSite();
          UINT slot    = (*ipin).GetBoardSlot();
          UINT channel = (*ipin).GetBoardChannel();

          // sample rate
          double sample_rate = waveform->GetSampleRate()[site]; 
          dighr->SetClock(slot, ((instance % 2) == 0) ? DSPHR_DDS_A : DSPHR_DDS_B, sample_rate);

          // save to cache
          DIGHRSampleRate->SetCache(instance, sample_rate);

          // select clock source
          DSPHR_CLOCKSELECT clockSelect;
          DSPClockSourceS clock = (DSPClockSourceS)(DIGHRSampleClockSource->GetCache(instance));
          if (clock == DSP_CLOCK_INTERNAL)
              clockSelect = (((instance % 2) == 0) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B); 
          else // DSP_CLOCK_SYNCBUS
              clockSelect = (DSPHR_CLOCKSELECT)(DIGHRSampleClockSourceSyncLine->GetCache(instance) + DSPHR_CLOCK_SYNC_1); // cache is 0 based, clocks go from 8 to 15
          dighr->SelectClock(slot, channel, clockSelect);

          // # of points (consider UTP averaging)
          unsigned int points = waveform->GetPoints()[site];
          unsigned int utp_averages = waveform->GetUTPAverages()[site];
          if (!(DIGHRPoints->IsRedundant (instance, points) && DIGHRUTPAverages->IsRedundant (instance, utp_averages)))
          {
            // set # of points
            dighr->SetPoints(slot, channel, points * utp_averages);

            // save to cache
            DIGHRPoints->SetCache(instance, points);
            DIGHRUTPAverages->SetCache(instance, utp_averages);
          }

          // range
          double range = waveform->GetRange()[site]; 
          if (!DIGHRRange->IsRedundant (instance, range))
          {
            // set range
            dighr->SetRange(slot, channel, range);

            // save to cache
            DIGHRRange->SetCache(instance, range);
          }

          // filter
          UTL::DSP_FILTER_TYPE band_reject_filter = waveform->GetBandRejectFilter();
          UTL::DSP_FILTER_TYPE filter = waveform->GetFilter();
          if (!(DIGHRFilter->IsRedundant (instance, filter) && DIGHRBandRejectFilter->IsRedundant (instance, band_reject_filter)))
          {
            // define filter
            DIGHR_FILTERTYPE dighr_filter = DIGHR_FILTER_LP_BYPASS_BR_BYPASS;
            if (filter == DSP_FILTER_LOW_PASS)
              if (band_reject_filter == DSP_FILTER_BAND_REJECT)
                dighr_filter = DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH;
              else
                dighr_filter = DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS;
            else if (waveform->GetFilter() == DSP_FILTER_NOISE)
              if (band_reject_filter == DSP_FILTER_BAND_REJECT)
                dighr_filter = DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH;
              else
                dighr_filter = DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS;
            else if (band_reject_filter == DSP_FILTER_BAND_REJECT)
              dighr_filter = DIGHR_FILTER_LP_BYPASS_BR_NOTCH;

            // set filter
            dighr->SetFilter(slot, channel, dighr_filter);

            // save to cache
            DIGHRFilter->SetCache(instance, filter);
            DIGHRBandRejectFilter->SetCache(instance, band_reject_filter);
          }

          // set as prepared
          waveform->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
        }

        // get next waveform
        waveform = (UTL_DSP_WAVEFORM*)(waveform_manager->GetNextSelectedWaveform(iwave));
      }
    }
};

static UTL_DIGHR_PR_PREPARE* DIGHRPrepare = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_START
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_START: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_DIGHR_PR_START (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const int& value) 
  	{
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // create local list of instances
      bool my_instances[UTL_DIGHR_MAX_CHANNELS+1];
      for (short instance = 0 ; instance <= UTL_DIGHR_MAX_CHANNELS ; instance++)
        my_instances[instance] = false;

      // loop all pins and save instance
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        my_instances[(*ipin).GetInstance()] = true;

      // loop all pins
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
        // get pin info
        int instance = (*ipin).GetInstance();
        UINT slot    = (*ipin).GetBoardSlot();
        UINT channel = (*ipin).GetBoardChannel();

        // get # of points
        ULONG points = dighr->GetBoard(slot)->GetPoints(channel);

        // get trigger
        DSPHR_TRIGGERSRC trigger;
        if (DIGHRTriggerStatusStart->GetCache(instance) == CONNECT_ON)
          trigger = (DSPHR_TRIGGERSRC) (DIGHRTriggerSyncLineStart->GetCache(instance) + DSPHR_TRIGGER_SYNC_1); // cache is 0 based, triggers go from 1 to 8
        else
          trigger = DSPHR_TRIGGER_CPU;

        // select appropriate clock
        DSPHR_CLOCKSELECT clockSelect;
        DSPClockSourceS clock = (DSPClockSourceS)(DIGHRSampleClockSource->GetCache(instance));
        if (clock == DSP_CLOCK_INTERNAL)
            clockSelect = (((instance % 2) == 0) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
        else // DSP_CLOCK_SYNCBUS
            clockSelect = (DSPHR_CLOCKSELECT)(DIGHRSampleClockSourceSyncLine->GetCache(instance) + DSPHR_CLOCK_SYNC_1); // cache is 0 based, clocks go from 8 to 15
        dighr->SelectClock(slot, channel, clockSelect);

        // start channel (check for dual channel)
        if ( ((instance % 2) ==0) && my_instances[instance+1])
          dighr->Start(slot, DIGHR_DUAL_CHAN, points, trigger, false);
        else if ((((instance % 2) ==0) && (!my_instances[instance+1])) || (((instance % 2) != 0) && !my_instances[instance-1]))
          dighr->Start(slot, channel, points, trigger, false);
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_STOP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
  public:   

    // constructor
    UTL_DIGHR_PR_STOP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
  	{
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // iterate pins and stop channel
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        dighr->Stop((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel());
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_SAMPLE_CLOCK 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_SAMPLE_CLOCK : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_SAMPLE_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
  
      // task UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK
      if (st.Task == UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK)
        return DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, pins, DSPClockRefM1D(pins.GetNumPins(), DSPClockRefM(st.Reference)));

      // task UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK
      else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK)
        return DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, pins, DSPClockSourceM1D(pins.GetNumPins(), DSPClockSourceM(st.Source)));

      // task UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK
      else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK)
        return true;

      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
  
      // task UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK
      if (st.Task == UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK)
        return DIGHRSampleClockReference->Validate(hw_type, DSPClockRefM(st.Reference));

      // task UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK
      else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK)
        return DIGHRSampleClockSource->Validate(hw_type, DSPClockSourceM(st.Source));

      // task UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK
      else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK)
        return true;

      // report invalid task and return not valid
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_SAMPLE_CLOCK_STRUCT& st = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

      // check task
      utl_IPinMLIter ipin;
      switch (st.Task)
      {
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK:
          for (ipin = pins.Begin(); !ipin.End(); ipin++)
            DIGHRSampleClockReference->SetCache((*ipin).GetInstance(), st.Reference);
          break;

        case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK:         
          for (ipin = pins.Begin(); !ipin.End(); ipin++)
            DIGHRSampleClockSource->SetCache((*ipin).GetInstance(), st.Source);
          break;

        case UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK: 
          {
            utl_IRIntM1DIter isyncline(st.SourceSyncLine, ipin);
            for (ipin = pins.Begin(); !ipin.End(); ipin++)
            {
              DIGHRSampleClockSourceSyncRef->SetCache((*ipin).GetInstance(), st.SourceSyncRef);
              DIGHRSampleClockSourceSyncLine->SetCache((*ipin).GetInstance(), *isyncline);
            }
          }
          break;
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_TRIGGER_CONNECT 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
  
      // validate trigger type
      if (st.Type != DSP_TRIGGER_START)
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), "Value", st.Type, __FILE__, __LINE__);
        return false;
      }
  
      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
      {
        // validate event
        DSPTriggerEventM1D event(pins.GetNumPins(), DSPTriggerEventM(st.Event));
        if (st.Type == DSP_TRIGGER_START && !(DIGHRPropertyManager->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_START, pins, event)))
          return false;

        // return valid if we got here
        return true;
      }

      // task UTL_DSP_TRIGGER_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
        return true;

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

      // validate trigger type
      if (st.Type != DSP_TRIGGER_START)
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), "Value", st.Type, __FILE__, __LINE__);
        return false;
      }

      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
      {
        // validate event
        if (st.Type == DSP_TRIGGER_START && !(DIGHRTriggerEventStart->Validate(hw_type, DSPTriggerEventM(st.Event))))
          return false;

        // return valid if we got here
        return true;
      }

      // task UTL_DSP_TRIGGER_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
        return true;

      // invalid task
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) 
      {
        // loop pins
        utl_IPinMLIter ipin;
        utl_IRIntM1DIter isyncline(st.SyncLine, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          // save to cache
          int instance = (*ipin).GetInstance();
          if (st.Type == DSP_TRIGGER_START)
          {
            DIGHRTriggerStatusStart->SetCache(instance, CONNECT_ON);
            DIGHRTriggerSyncRefStart->SetCache(instance, st.SyncRef);
            DIGHRTriggerSyncLineStart->SetCache(instance, *isyncline);
          }
        }
      }

      // task UTL_DSP_TRIGGER_DISCONNECT_TASK
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
      {
        // loop pins
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          // save to cache
          if (st.Type == DSP_TRIGGER_START)
            DIGHRTriggerStatusStart->SetCache((*ipin).GetInstance(), CONNECT_OFF);
            DIGHRTriggerSyncRefStart->SetCache((*ipin).GetInstance(), "");
        }
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_WAVEFORM
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
  public:

    // constructor
    UTL_DIGHR_PR_WAVEFORM(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
    {
    }

    // write
    void Write (const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&) value;

      // check task
      switch (st.Task)
      {
        case UTL_DSP_WAVEFORM_DELETE_TASK: 
        case UTL_DSP_WAVEFORM_DELETE_ALL_TASK:
          break;

        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return;
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_WAVEFORM_DATA
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
{
  public:

    // constructor
    UTL_DIGHR_PR_WAVEFORM_DATA(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_FLOAT_PM2D (property_id, description) 
    {
    }

    // read
    void Read(const utl_IPinML& pins, FloatM2D& data)
    {
      // get driver pointer
      DigHR* dighr = (DigHR*) GetIDriverPointer (TH_SLOT_DIGHR);

      // iterate pins
      unsigned int data_size = data.GetSize(1);
      utl_IPinMLIter ipin;
      utl_IRUnsignedM1DIter i_count(DIGHRWaveformCount, ipin);
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
        // get pin info
        SITE site = (*ipin).GetSite();

        // get # of points (from waveform and from return array)
        unsigned int points = DIGHRWaveform->GetPoints()[site];

        // check data size against wave size
        if (*i_count > data_size)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid data size", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return;
        }
        
        // get # of UTP averages
        unsigned short averages = DIGHRWaveform->GetUTPAverages()[site];

        // get internal data pointer
        double *data_ptr, *data_ptr_end;
        FloatS2DRef tmpRef = data[site];
        tmpRef.GetPointers(data_ptr, data_ptr_end);
        if (data_ptr == NULL)
        {
          // report error
          return;
        }

        // read data with no averages
        if (averages == 1)
          dighr->ReadWaveform((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *i_count, (double*)(data_ptr + (*ipin).GetPinIndex() * *i_count), DIGHRTimeout->GetCache());

        // read data with averages
        else
        {
          // read data into temporary array
          double* double_data = new double[points * averages];
          dighr->ReadWaveform((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), points * averages, double_data, DIGHRTimeout->GetCache());

          // perform averaging
          for (unsigned int i = 0 ; i < *i_count ; i++)
          {
            for (unsigned short j = 1 ; j < averages ; j++)
              double_data[i] += double_data[i + j * averages];
            double_data[i] /= averages;
          }

          // copy data to final array
          memcpy((double*)(data_ptr + (*ipin).GetPinIndex() * *i_count), (double*)double_data, *i_count);

          // delete temporary array
          delete [] double_data;
        }
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_WAVEFORM_READ
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_WAVEFORM_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      const UTL_DSP_WAVEFORM_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_READ_STRUCT&) value;

      // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
      if (st.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
      {
        // invalid task
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        return false;
      }

      // check offset = 0
      if (!(st.Offset == 0))
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform offset not supported", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
      }

      // return valid
      return true;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      return true;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const UTL_DSP_WAVEFORM_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_READ_STRUCT&) value;

      // save waveform pointer
      DIGHRWaveform = st.Waveform;

      // save waveform count
      DIGHRWaveformCount = st.CountM1D;
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHR_PR_WAVEFORM_SETUP_READ
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_DIGHR_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_DIGHR_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // read
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;

      // create pin iterator
      utl_IPinMLIter ipin;

      // task UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK
      if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK)
      {
        utl_IRWEnumM1DIter ifilter(st.BandRejectFilter, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *ifilter = DIGHRBandRejectFilter->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
      {
        utl_IRWFloatM1DIter ifrequency(st.FilterFrequency, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *ifrequency = DIGHRFilterFrequency->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
      {
        utl_IRWFloatM1DIter irange(st.Range, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *irange = DIGHRRange->GetCache((*ipin).GetInstance());
      }

      // task UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
      else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK)
      {
        utl_IRWFloatM1DIter isample_rate(st.SampleRate, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
          *isample_rate = DIGHRSampleRate->GetCache((*ipin).GetInstance());
      }

      // invalid task
      else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    }
};




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::DIGHR_DRIVER()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHR_DRIVER::DIGHR_DRIVER() : UTL_DRIVER(DIGHR_NAME, DIGHR_GENERIC_NAME, DIGHR_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  HWTypeDIGHR = RegisterHardwareType("DIGHR");
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::Initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
    return; // no tester type found (when no user_config)

  // if runtime 
  if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
  {
    // create new resource descriptor
    UTL_RESOURCE_DESCRIPTOR *dighrResource = new UTL_RESOURCE_DSP_DESCRIPTOR("DIGHR", 2, 2, 1, EVc_AnalogPin );
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    boardInfo.HardwareType = HWTypeDIGHR;
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;

    if (!testerType.compare("Xseries")) // legacy tester
    {
      boardInfo.BoardName    = "DIGHR";
      boardInfo.PartNumber   = "974-0240";
    }
    else
    {
      boardInfo.BoardName    = "PHX_DIGHR";
      boardInfo.PartNumber   = "982-0240";
    }

    // add hardware types
    dighrResource->AddHardwareType(HWTypeDIGHR, boardInfo);

    std::vector< std::string > digPrefixes;
    digPrefixes.push_back( "DIG" );
    dighrResource->SetPrefixes( digPrefixes );

    std::vector< std::string > digSuffixes;
    digSuffixes.push_back( "P" );
    digSuffixes.push_back( "N" );
    dighrResource->SetSuffixes( digSuffixes );

    // register descriptor with resource manager
    RegisterResource(dighrResource);
  }

  // register atomic properties
  RegisterProperty (DIGHRBandRejectFilter             = new UTL_DIGHR_PR_BAND_REJECT_FILTER             (UTL_DSP_PR_BAND_REJECT_FILTER,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConfiguration                = new UTL_DIGHR_PR_CONFIGURATION                  (UTL_DSP_PR_CONFIGURATION,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRConnectModeABUS              = new UTL_DIGHR_PR_CONNECT_MODE_ABUS              (UTL_DSP_PR_CONNECT_MODE_ABUS,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConnectModeCOAX1             = new UTL_DIGHR_PR_CONNECT_MODE_COAX1             (UTL_DSP_PR_CONNECT_MODE_COAX1,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConnectModeDUT               = new UTL_DIGHR_PR_CONNECT_MODE_DUT               (UTL_DSP_PR_CONNECT_MODE_DUT,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConnectStateABUS             = new UTL_DIGHR_PR_CONNECT_STATE_ABUS             (UTL_DSP_PR_CONNECT_STATE_ABUS,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConnectStateCOAX1            = new UTL_DIGHR_PR_CONNECT_STATE_COAX1            (UTL_DSP_PR_CONNECT_STATE_COAX1,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRConnectStateDUT              = new UTL_DIGHR_PR_CONNECT_STATE_DUT              (UTL_DSP_PR_CONNECT_STATE_DUT,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRDecimationRatio              = new UTL_DIGHR_PR_DECIMATION_RATIO               (UTL_DSP_PR_DECIMATION_RATIO,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, 1));
  RegisterProperty (DIGHRDividerValue                 = new UTL_DIGHR_PR_DIVIDER_VALUE                  (UTL_DSP_PR_DIVIDER_VALUE,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, 1));
  RegisterProperty (DIGHRDUTImpedance                 = new UTL_DIGHR_PR_DUT_IMPEDANCE                  (UTL_DSP_PR_DUT_IMPEDANCE,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRFunction                     = new UTL_DIGHR_PR_FUNCTION                       (UTL_DSP_PR_FUNCTION,                       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRInvalidMeasureValue          = new UTL_DIGHR_PR_INVALID_MEASURE_VALUE          (UTL_DSP_PR_INVALID_MEASURE_VALUE,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, UTL_FAIL_VALUE));
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), UTL_DIGHR_MAX_CHANNELS, false));
  RegisterProperty (DIGHRLowPrecisionMode             = new UTL_DIGHR_PR_LOW_PRECISION_MODE             (UTL_DSP_PR_LOW_PRECISION_MODE,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRLowSamplingMode              = new UTL_DIGHR_PR_LOW_SAMPLING_MODE              (UTL_DSP_PR_LOW_SAMPLING_MODE,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRFilter                       = new UTL_DIGHR_PR_FILTER                         (UTL_DSP_PR_FILTER,                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (DIGHRFilterFrequency              = new UTL_DIGHR_PR_FILTER_FREQUENCY               (UTL_DSP_PR_FILTER_FREQUENCY,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRMarkerState                  = new UTL_DIGHR_PR_MARKER_STATE                   (UTL_DSP_PR_MARKER_STATE,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, false));
  RegisterProperty (DIGHRMarkerState1                 = new UTL_DIGHR_PR_MARKER_STATE                   (UTL_DSP_PR_MARKER_STATE_1,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, false));
  RegisterProperty (DIGHRMarkerState2                 = new UTL_DIGHR_PR_MARKER_STATE                   (UTL_DSP_PR_MARKER_STATE_2,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, false));
  RegisterProperty (DIGHROffset                       = new UTL_DIGHR_PR_OFFSET                         (UTL_DSP_PR_OFFSET,                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (DIGHROffsetMode                   = new UTL_DIGHR_PR_OFFSET_MODE                    (UTL_DSP_PR_OFFSET_MODE,                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHROutputClockFrequency         = new UTL_DIGHR_PR_OUTPUT_CLOCK_FREQUENCY         (UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHROutputClockMode              = new UTL_DIGHR_PR_OUTPUT_CLOCK_MODE              (UTL_DSP_PR_OUTPUT_CLOCK_MODE,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRPoints                       = new UTL_DIGHR_PR_POINTS                         (UTL_DSP_PR_POINTS,                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (DIGHRRange                        = new UTL_DIGHR_PR_RANGE                          (UTL_DSP_PR_RANGE,                          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRResolution                   = new UTL_DIGHR_PR_RESOLUTION                     (UTL_DSP_PR_RESOLUTION,                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRSampleClockReference         = new UTL_DIGHR_PR_SAMPLE_CLOCK_REFERENCE         (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRSampleClockSource            = new UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE            (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRSampleClockSourceSyncRef     = new UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCREF    (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, ""));
  RegisterProperty (DIGHRSampleClockSourceSyncLine    = new UTL_DIGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE   (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, -1));
  RegisterProperty (DIGHRSampleRate                   = new UTL_DIGHR_PR_SAMPLE_RATE                    (UTL_DSP_PR_SAMPLE_RATE,                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRTimeout                      = new UTL_DIGHR_PR_TIMEOUT                        (UTL_DSP_PR_TIMEOUT,                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRTriggerDelay                 = new UTL_DIGHR_PR_TRIGGER_DELAY                  (UTL_DSP_PR_TRIGGER_DELAY,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (DIGHRTriggerEventStart            = new UTL_DIGHR_PR_TRIGGER_EVENT                  (UTL_DSP_PR_TRIGGER_EVENT_START,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRTriggerSourceStart           = new UTL_DIGHR_PR_TRIGGER_SOURCE                 (UTL_DSP_PR_TRIGGER_SOURCE_START,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (DIGHRTriggerStatusStart           = new UTL_DIGHR_PR_TRIGGER_STATUS                 (UTL_DSP_PR_TRIGGER_STATUS_START,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, CONNECT_OFF));
  RegisterProperty (DIGHRTriggerSyncRefStart          = new UTL_DIGHR_PR_TRIGGER_SYNCREF                (UTL_DSP_PR_TRIGGER_SYNCREF_START,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, ""));
  RegisterProperty (DIGHRTriggerSyncLineStart         = new UTL_DIGHR_PR_TRIGGER_SYNCLINE               (UTL_DSP_PR_TRIGGER_SYNCLINE_START,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY|UTL_PROPERTY_WITHOUT_VALIDATE), UTL_DIGHR_MAX_CHANNELS, -1));
  RegisterProperty (DIGHRUTPAverages                  = new UTL_DIGHR_PR_UTP_AVERAGES                   (UTL_DSP_PR_UTP_AVERAGES,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (DIGHRWait                         = new UTL_DIGHR_PR_WAIT                           (UTL_DSP_PR_WAIT,                           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_CACHE)));

  // register struct pinml, int pinml or read only properties
  RegisterProperty (new UTL_DIGHR_PR_CONNECT              (UTL_DSP_PR_CONNECT,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_INITIALIZE           (UTL_DSP_PR_INITIALIZE,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_MARKER               (UTL_DSP_PR_MARKER,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_MARKER_DATA          (UTL_DSP_PR_MARKER_DATA,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_OUTPUT_CLOCK         (UTL_DSP_PR_OUTPUT_CLOCK,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_PREPARE              (UTL_DSP_PR_PREPARE,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_SAMPLE_CLOCK         (UTL_DSP_PR_SAMPLE_CLOCK,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_START                (UTL_DSP_PR_START,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_STOP                 (UTL_DSP_PR_STOP,                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_TRIGGER_CONNECT      (UTL_DSP_PR_TRIGGER_CONNECT,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_WAVEFORM             (UTL_DSP_PR_WAVEFORM,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_WAVEFORM_DATA        (UTL_DSP_PR_WAVEFORM_DATA,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new UTL_DIGHR_PR_WAVEFORM_READ        (UTL_DSP_PR_WAVEFORM_READ,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty (new UTL_DIGHR_PR_WAVEFORM_SETUP_READ  (UTL_DSP_PR_WAVEFORM_SETUP_READ,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_DIGHR_PR_ABUS_CONNECT_QUERY   (UTL_DSP_PR_ABUS_CONNECT_QUERY,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY )));
  RegisterProperty (new UTL_DIGHR_PR_ABUS_CONNECT_SETUP   (UTL_DSP_PR_ABUS_CONNECT_SETUP,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY)));

  // get instance of property manager
  DIGHRPropertyManager = ::DIGHRDriver->GetPropertyManager();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_DRIVER::InitializeEntirePropertyCache ()
{
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// DIGHR_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false 
// in the case of DIGHR boards, the input value for OkayToUnload is true

void DIGHR_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
{
	LTXC::Core::TesterBusIf testerBusIf;
  OkayToUnload = true;
  std::string boardName(testerBusIf.getSystemConfiguratorName());   // available only after testerBusIf.probeBus()
  if (!boardName.compare("PHX"))
    boardName += '_'; // PHX tester
  else if (! boardName.compare("Xseries"))
    boardName.clear(); // legacy tester
  else {
		// DMD, Generic, and anything else not supported for dighr
    return; // not supported system
	}
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, (boardName + LTXC::UTL_HWTYPE_DIGHR).c_str());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHR_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHR_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
  DigHR* dighr = (DigHR*)GetIDriverPointer(TH_SLOT_DIGHR);
  switch (driver_event)
  {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
      InitializeEntirePropertyCache (); 
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
      dighr->AllBoardInit();    
      break;
    case UTL_DRIVER_EVENT_PROGRAM_START:                                            break;
    case UTL_DRIVER_EVENT_END_OF_TEST:
    {
        abusConnectionID = 0;                  // used in abus connection management
        break;
    }
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        break; 
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   break;
    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     break;
    default:                                                                        break;
  }
}




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_dighr_driver_instance()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dighr_driver_instance()
{
  if (!DIGHRDriver)
    DIGHRDriver = new DIGHR_DRIVER();
  return DIGHRDriver;
}

