////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, kjin
// HCOVI driver.
////////////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "UnisonDriver.h"
#include "hcovi.h"
#include "Hcovi/Hcovi.h"
//#include "Hcovi/HcoviPropertySet.h"
//#include "Hcovi/HcoviBoardEnums.h"

#include "InitTester.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "UTLVIParallelMeasureSupport.h"
#include "dev/UTLConnectionManager.h"
#include "Sequencer.h"    // for IsSeqRecording() API
#include "target_name.h"

using namespace std;

extern void EV_BreakPoint(const char* breakPointName);

#define UTL_DRV_TRACE debug_trace

#define DEBUG_FLAG true

////////////////////////////////////////////////////////////////////////////////
// Globals:
////////////////////////////////////////////////////////////////////////////////
namespace {
#define UTL_HCOVI_MAX_CHANNELS ( 640 )

#define HCOVI_MAX_RAIL         ( 20.0 )
#define HCOVI_MIN_RAIL         (-20.0 )

#define HCOVI_ICLAMP_MIN       (-1.0 )
#define HCOVI_ICLAMP_MAX       ( 1.0 )

#define HCOVI_VCLAMP_MIN       (-8.0 )
#define HCOVI_VCLAMP_MAX       ( 8.0 )

#define HCOVI_MAX_VOLTAGE      ( 8.0 ) 
#define HCOVI_MIN_VOLTAGE      (-8.0 )  // -2.0 SPR 164382

#define HCOVI_MAX_CURRENT      ( 1.0 ) 
#define HCOVI_MIN_CURRENT      (-1.0 ) 


#define HCOVI_MAX_VRANGE       ( 8.0 )   
#define HCOVI_MIN_VRANGE       ( 1.0 )   

#define HCOVI_MAX_IRANGE       ( 1.0 )   
#define HCOVI_MIN_IRANGE       ( 5e-6 )   

#define HCOVI_MEASURE_DELAY_MIN  ( 5.04e-6 )
#define HCOVI_MEASURE_DELAY_MAX  ( 0.005 )    // max measure delay of 5 mS

#define HCOVI_MAX_SAMPLES        ( 4096  )    // max samples
#define HCOVI_MIN_SAMPLES        ( 1     )    // min samples

int     HWTypeHCOVI = UTL_INVALID_HARDWARE_TYPE;

HCOVI_DRIVER          *HCOVIDriver      = NULL;
UTL_PROPERTY_MANAGER  *hcoviPropertyMgr = NULL;
UTL_DELAY_MANAGER     *delayMgr         = NULL;
StiHcovi              *hcovi            = NULL;

////////////////////////////////////////////////////
// GDT class
////////////////////////////////////////////////////
class HCOVI_GDT_Instrument: public UTL_VI_GDT_Instrument
{
public:
    HCOVI_GDT_Instrument(int hwType):UTL_VI_GDT_Instrument ( hwType )
    {
    }

    void InitializeSpecific(void);
};

unsigned int debug_trace = 0;
unsigned ConnID = 0;

int UsageMap[UTL_HCOVI_MAX_CHANNELS+1];


////////////////////////////////////////////////////////////////////////////////
// begin Settling time calculation
////////////////////////////////////////////////////////////////////////////////
// Ts = FA*dV + FB
struct hcovi_settling_time_factors
{
    double FA;        // slew rate
    double FB;        // settle time
};

// These arrays are addressed with the legacy VI_RANGES enum.
hcovi_settling_time_factors T5000us4V_factors[] = // 4V range, T=5000uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},            // skip V ranges 
    {0.002631, 0.002020},   	// 1    A 
    {0.002631, 0.002262},    	// 50  mA 
    {0.005401*1.05, 0.000205},      	// 5   mA 
    {0.005746*1.05,-0.000097},      	// 500 uA 
    {0.005746*1.05,-0.000097},      	// 50  uA
    {0.005806*1.05,-0.000278},      	// 5   uA
};    

hcovi_settling_time_factors T500us4V_factors[] = // 4V range, T=500uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000252, 0.000316},   	// 1    A 
    {0.000272, 0.000276},    	// 50  mA 
    {0.000585,-0.000077},      	// 5   mA 
    {0.000655,-0.000147},      	// 500 uA 
    {0.000655,-0.000147},      	// 50  uA
    {0.000660,-0.000137},      	// 5   uA
};    

hcovi_settling_time_factors T50us4V_factors[] = // 4V range, T=50uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000038, 0.000069},   	// 1    A 
    {0.000035, 0.000074},    	// 50  mA 
    {0.000081,-0.000016},      	// 5   mA 
    {0.000081, 0.000004},      	// 500 uA 
    {0.000081, 0.000004},      	// 50  uA
    {0.000083, 0.000004},      	// 5   uA
};    

hcovi_settling_time_factors T10us4V_factors[] = // 4V range, T=10uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000000, 0.000145},   	// 1    A 
    {0.000000, 0.000145},    	// 50  mA 
    {0.000000, 0.000145},      	// 5   mA 
    {0.000000, 0.000145},      	// 500 uA 
    {0.000000, 0.000145},      	// 50  uA
    {0.000000, 0.000145},      	// 5   uA
};    


hcovi_settling_time_factors T5000us8V_factors[] = // 8V range, T=5000uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.002550, 0.004842},   	// 1    A 
    {0.002621, 0.004701},    	// 50  mA 
    {0.005040*1.05, 0.002221},      	// 5   mA 
    {0.005564*1.05, 0.001959},      	// 500 uA 
    {0.005574*1.05, 0.001879},      	// 50  uA
    {0.005574*1.05, 0.001879},      	// 5   uA
};    

hcovi_settling_time_factors T500us8V_factors[] = // 8V range, T=500uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000265, 0.000501},   	// 1    A 
    {0.000270, 0.000501},    	// 50  mA 
    {0.000541, 0.000162},      	// 5   mA 
    {0.000600, 0.000115},      	// 500 uA 
    {0.000600, 0.000115},      	// 50  uA
    {0.000606, 0.000101},      	// 5   uA
};    

hcovi_settling_time_factors T50us8V_factors[] = // 8V range, T=50uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000034, 0.000078},   	// 1    A 
    {0.000034, 0.000078},    	// 50  mA 
    {0.000061, 0.000037},      	// 5   mA 
    {0.000066, 0.000032},      	// 500 uA 
    {0.000067, 0.000036},      	// 50  uA
    {0.000067, 0.000041},      	// 5   uA
};    

hcovi_settling_time_factors T10us8V_factors[] = // 8V range, T=10uS, Gain=0
{
    {0},{0},{0},{0},{0},{0},  	// skip V ranges 
    {0.000000, 0.000145},   	// 1    A 
    {0.000000, 0.000145},    	// 50  mA 
    {0.000000, 0.000145},      	// 5   mA 
    {0.000000, 0.000145},      	// 500 uA 
    {0.000000, 0.000145},      	// 50  uA
    {0.000000, 0.000145},      	// 5   uA
};    

void get_fv_settling_time (double vstart, double vstop,
                           HCOVI_RANGES vrange_enum, 
                           HCOVI_RANGES irange_enum, 
                           HCOVI_COMP_TIME t,
                           double& accumulated_time) 
// This function calculates the settling time in seconds for FV mode and 
// adds it to the accumulated_time argument.
{
    double settling_time = 0;
    double vstep = fabs(vstop - vstart);
	hcovi_settling_time_factors *pfactors;
    
    if (vrange_enum == HCOVI_RANGE_8V)
    	switch (t)
        {
        	case HCOVI_COMP_TIME_10US:
            	pfactors = T10us8V_factors;
                break;
        	case HCOVI_COMP_TIME_50US:
            	pfactors = T50us8V_factors;
                break;
        	case HCOVI_COMP_TIME_500US:
            	pfactors = T500us8V_factors;
                break;
        	case HCOVI_COMP_TIME_5000US:
        	case HCOVI_COMP_TIME_INFINITE:
            default:
            	pfactors = T5000us8V_factors;
                break;
        }
    else    
    	switch (t)
        {
        	case HCOVI_COMP_TIME_10US:
            	pfactors = T10us4V_factors;
                break;
        	case HCOVI_COMP_TIME_50US:
            	pfactors = T50us4V_factors;
                break;
        	case HCOVI_COMP_TIME_500US:
            	pfactors = T500us4V_factors;
                break;
        	case HCOVI_COMP_TIME_5000US:
        	case HCOVI_COMP_TIME_INFINITE:
            default:
            	pfactors = T5000us4V_factors;
                break;
        }

    settling_time = pfactors[irange_enum].FA*vstep + 
    				pfactors[irange_enum].FB;
        
    if (settling_time > accumulated_time)
        accumulated_time = settling_time;
}

enum HCOVI_CONNECTION_TYPE
{
    HCOVI_CONNECTION_FORCE_SENSE,
    HCOVI_CONNECTION_ABUS
};       

// This function returns the connection settling time in us.
void get_connect_settling_time (HCOVI_CONNECTION_TYPE type, CONNECT_STATE state, double& accumulated_time) 
{
    double settling_time = 0;

    switch (type)
    {
        case HCOVI_CONNECTION_FORCE_SENSE:
            settling_time = (CONNECT_ON == state) ? 400 : 200;
            break;
        case HCOVI_CONNECTION_ABUS:
	  //            settling_time = (CONNECT_ON == state) ? 300 : 50;
            settling_time = (CONNECT_ON == state) ? 300 : 50;
            break;
    }

    if (settling_time > accumulated_time)
      accumulated_time = settling_time;
}       
////////////////////////////////////////////////////////////////////////////////
// end Settling time calculation
////////////////////////////////////////////////////////////////////////////////
}

class HCOVI_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_CONFIG_I (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_I, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY 
							    | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 UTL_HCOVI_MAX_CHANNELS,
                                 HCOVI_MAX_CURRENT) 
    {
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;

    void GetConstraints(int hw_type, double &mini, double &maxi) const
    {
        mini = HCOVI_MIN_CURRENT;
        maxi = HCOVI_MAX_CURRENT;
    }
};
static HCOVI_PR_CONFIG_I*  HCOVIPRConfigI = NULL;

void HCOVI_PR_CONFIG_I::GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D &maxi) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(mini, pinItr); 
    utl_IRWFloatM1DIter maxItr(maxi, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) 
    {
        UINT slot    = (*pinItr).GetBoardSlot();
	UINT channel = (*pinItr).GetBoardChannel();

        if ( hcovi->ParallelChannels(slot, channel) > 1 )
	{
	    *maxItr =  HCOVIPRConfigI->GetCache((*pinItr).GetInstance());
	    *minItr = -HCOVIPRConfigI->GetCache((*pinItr).GetInstance());
	}
	else 
	{
	    *maxItr =  HCOVI_MAX_CURRENT;
	    *minItr =  HCOVI_MIN_CURRENT;
	}
    }
}



class HCOVI_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_ICLAMP_MIN (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_ICLAMP_MIN, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
				                 | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 HCOVI_ICLAMP_MIN)
    {
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const 
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(mini, pinItr); 
		utl_IRWFloatM1DIter maxItr(maxi, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) 
		{
		    UINT channel = (*pinItr).GetBoardChannel();
		    UINT slot    = (*pinItr).GetBoardSlot();
	  		int  num_channels = hcovi->ParallelChannels(slot, channel);
	    
	    	*minItr = HCOVI_ICLAMP_MIN * num_channels;
        	*maxItr = 0;
    	}
	}
    
    void GetConstraints (int hw_type, double& mini, double& maxi) const 
    {
        mini = HCOVI_ICLAMP_MIN*8;
        maxi = 0;               
    }

} *HCOVIPRIClampMin;
       

class HCOVI_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_ICLAMP_MAX (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_ICLAMP_MAX, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
				                 | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 HCOVI_ICLAMP_MAX)  
    {
    }

    void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
    {
        utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr); 
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) 
	{
	    UINT slot    = (*pinItr).GetBoardSlot();
	    UINT channel = (*pinItr).GetBoardChannel();
	    
	    int num_channels = hcovi->ParallelChannels(slot, channel);
	    
	    *minItr = 0.0;
	    *maxItr = HCOVI_ICLAMP_MAX * num_channels;
	}
    }

    void GetConstraints (int hw_type, double& mini, double& maxi) const 
    {
        mini = 0;
        maxi = HCOVI_ICLAMP_MAX*8;
    }

} *HCOVIPRIClampMax;
       


class HCOVI_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_MEASURE_IRANGE ()
        : UTL_PROPERTY_FLOAT_PM1D (VI_PR_MEASURE_IRANGE,
                                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY 
                                                              | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                   UTL_HCOVI_MAX_CHANNELS, 
                                   HCOVI_MAX_IRANGE) 
    {
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const 
    {
        utl_IPinMLIter          piter;
        utl_IRWFloatM1DIter mniter (mini, piter);          
        utl_IRWFloatM1DIter mxiter (maxi, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
	    UINT channel = (*piter).GetBoardChannel();
	    UINT slot    = (*piter).GetBoardSlot();
	    
	    int  num_channels = hcovi->ParallelChannels(slot, channel);
	    
	    *mniter = -HCOVI_MAX_IRANGE * num_channels;
            *mxiter =  HCOVI_MAX_IRANGE * num_channels;
        }
    }

    void GetConstraints (int hw_type, double& mini, double& maxi) const 
    {
        mini = -HCOVI_MAX_IRANGE*8;
        maxi = HCOVI_MAX_IRANGE*8;
    }

} *HCOVIPRMeasureIRange;




////////////////////////////////////////////////////////////////////////////////
// begin PinType section
////////////////////////////////////////////////////////////////////////////////

struct PinTypeInfo
{
    PinTypeInfo(const utl_IPinML& pins, const int& num_channels, const double& iccMax)
	: Pins(pins), NumChannels(num_channels), ICCMax(iccMax) {}
    
    utl_IPinML          Pins;
    int                 NumChannels;
    double              ICCMax;
};

static list<PinTypeInfo> PinTypeInfoList;


class HCOVI_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
    HCOVI_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type)
      : VI_PIN_TYPE_INTERPRETER (parent_driver, hw_type)
    {
    }

    virtual void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    virtual bool SetParallel (const utl_IPinML &pins, const int &num_channels, const double &ICCMax, double &max_cs);

public:
} *HCOVIPinTypeInterpreter;

static struct {
    int  boardChannelNumber;    // 1 thru 8 (0 is padding)
    int  maxGangedNum;
    bool isMaster;
} HCOVIGangInfo[] = {
  { 0, 0, false },              // padding
  { 1, 8,  true },              // chan 1
  { 2, 1, false },              // chan 2
  { 3, 2,  true },              // chan 3
  { 4, 1, false },              // chan 4 
  { 5, 4,  true },              // chan 5
  { 6, 1, false },              // chan 6
  { 7, 2,  true },              // chan 7
  { 8, 1, false }               // chan 8
};

void HCOVI_PIN_TYPE_INTERPRETER::Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;

    if (pt_struct.DoReset) 
    {
        memset(UsageMap, char(-1), sizeof(UsageMap)); // reset our usage map, new configuration coming
	hcovi->ParallelReset();                       // un-gang all hcovi channels in legacy driver; get ready for new PinTypes
	PinTypeInfoList.clear();
        return;
    }

    // UNcomment next line to debug this method
    //EV_BreakPoint("HCOVI_PIN_TYPE_INTERPRETER::Write");

    // invoke write() of base class for default setup
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);

    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid())
    {
        int num_channels = 1; 
        FloatS ICCMax = HCOVI_MAX_CURRENT;

        if (PT.GetBasicType() == PINTYPE_VI_PIN) 
        {
            UTLVIPinType PPT = PT.GetVIPinType();
            if (PPT.Valid() && PPT.CheckControlFlag(UTLVIPinType::AllowGanging)) 
            {
                ICCMax = PPT.GetMaxAbsoluteCurrent();
                if (ICCMax != UTL_VOID) // user defined current
                {
                    num_channels = (int)ceil((double)ICCMax / HCOVI_MAX_CURRENT);
                }
            }
        }

	double max_cs;
	bool success = HCOVIPinTypeInterpreter->SetParallel(pins, num_channels, ICCMax, max_cs);

	if (success)
	{
	    // save the pintype/ganging information to be used 
	    // to restore in case of dut power cycle
	    PinTypeInfoList.push_back(PinTypeInfo(pins, num_channels, ICCMax));

	    PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, -max_cs, max_cs); // update my constraint values
	}
	else
	{
            PT.SetResolveError();
	}
    }
}

bool HCOVI_PIN_TYPE_INTERPRETER::SetParallel (const utl_IPinML &pins, const int &num_channels, const double &ICCMax, double &max_cs)
{
        bool HasErrors  = false;

        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // check for improper usage
        {
	    bool statusFail = false;
            int  instance   = (*pinItr).GetInstance();
            int  channel    = (*pinItr).GetBoardChannel();
            int  slot       = (*pinItr).GetBoardSlot();     

            //////////////////////////////////////////////////
            // Check for master channl
            //////////////////////////////////////////////////
            if ( (num_channels > 1) && (!HCOVIGangInfo[channel].isMaster) )  // it's ganged but not master channel
            {
                PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Channel usage error - specified pin is not master channel of ganged group",
                                this_pin,
                                (*pinItr).GetSite(),
                                IntS(instance),
                                __FILE__,
                                __LINE__);
		statusFail = true;
            }

            //////////////////////////////////////////////////
            // Check for maximum allowed for ganged condition
            //////////////////////////////////////////////////

            else if ( num_channels > HCOVIGangInfo[channel].maxGangedNum ) 
            {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "HCOVI ganged current request exceeds maximum allowed.",
                                *pinItr, 
                                "Request Current", FloatS(ICCMax),
                                "Max", FloatS(HCOVI_MAX_CURRENT*(float)(HCOVIGangInfo[instance].maxGangedNum)),
                                __FILE__, 
                                __LINE__);
                statusFail = true;
            }

            /////////////////////////////////////////////////////////////
            // Check for availibility of all the pins in the ganged group
            /////////////////////////////////////////////////////////////
            for (int ii = 0; ii < num_channels; ii++) // check for usage conflicts
            {
                if (UsageMap[instance+ii] >= 0) // error condition, channel already used
                {
                    PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instance + ii]);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Channel usage error - channel already used by another pin or site",
                                    this_pin, 
                                    (*pinItr).GetSite(), 
                                    other_pin,
                                    __FILE__,
                                    __LINE__);
                    statusFail = true;
                }
            }

            // if no erorrs and channels need to be ganged, then call legacy driver
            if (!statusFail)
            {
	        STISTATUS status = STISTATUS_OK;
	        if (num_channels > 1)
			{
				int  numSlaveChannels = num_channels - 1;  // number of slave channel is total minus master channel
				UINT slaveChannel[] = {0, 0, 0, 0, 0, 0, 0};
				for (int idx = 0; idx < numSlaveChannels; idx++)
				{
					// construct array of slave channels
					slaveChannel[idx] = channel + idx + 1;
				}

				status = hcovi->SetParallel(slot, channel, slaveChannel, numSlaveChannels, TRUE);
			}

                if ( STISTATUS_ERROR == status )
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetParallel in legacy driver failed",  
                                    *((const utl_PinSRec*)pinItr), UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
                else
                {
		    if (num_channels > 1)
		    {
		        // update usage map
		        if ((instance >= 0) && (instance < UTL_HCOVI_MAX_CHANNELS))
			{
			    int pgid = (*pinItr).GetPgid();
			    for (int ii = 0; ii < num_channels; ii++)
			        UsageMap[instance + ii] = pgid;
			}
		    }

		    HCOVIPRConfigI->SetCache      (instance, (ICCMax                         ));
		    HCOVIPRIClampMax->SetCache    (instance, (HCOVI_ICLAMP_MAX * num_channels));
		    HCOVIPRMeasureIRange->SetCache(instance, (ICCMax                         ));
                }
            }

	    // if any failed, set HasErrors
	    if (statusFail)
		HasErrors = true;
        }

        max_cs = HCOVI_MAX_CURRENT * num_channels;

	return (HasErrors) ? false : true;      // return 'false' if 'hasError'
}




////////////////////////////////////////////////////////////////////////////////
// end PinType section
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
// begin Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    HCOVI_PR_TIMEOUT ():
        UTL_PROPERTY_FLOAT_S (VI_PR_TIMEOUT, 
                              UTL_PROPERTY_CACHE_ONLY,  
                              1.0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0.0;
        maxi = 120.0;
    }
} *HCOVIPRTimeout;



class HCOVI_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>
{
public:
    HCOVI_PR_ACCURACY (): 
        UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY,  
                                                 UTL_PROPERTY_WITHOUT_VALIDATE,
                                                 UTL_HCOVI_MAX_CHANNELS, 
                                                 VI_ACCURACY_HIGH) 
    {
    }
  
    void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating
        // the cache.
    }
} *HCOVIPRAccuracy;



class HCOVI_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
    HCOVI_PR_ALARM_STATUS (): 
    	UTL_PROPERTY_STRUCT_PINML(VI_PR_ALARM_STATUS,
            	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)) {}
 
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
        bool slot_read [OEM_TOTAL_SLOTS];
        bzero (slot_read, sizeof(slot_read));
        
        UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
        int alarmToClear = st.AlarmsToClear;
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT channel    = (*piter).GetBoardChannel();
            UINT slot       = (*piter).GetBoardSlot();
            int  alarms     = 0;

            HCOVI_CLAMP_ALARM_STATE clamp_state = hcovi->ClampAlarms(slot, channel);

            if (clamp_state & HCOVI_ALARM_POSITIVE)
                alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;

            if (clamp_state & HCOVI_ALARM_NEGATIVE)
                alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;
            
            if (hcovi->TemperatureAlarms(slot, channel))
                alarms |= VI_ALARM_TEMP;

            *viter = alarms;
            slot_read[slot] = true;
        }
        
        // Clear the alarms. Note that this is on a per slot basis 
        // and may wipe out alarms that have not been read.
        for (int i = 0; i < OEM_TOTAL_SLOTS; i++)
        {
            if (slot_read[i]) 
            {
            	if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
            	    hcovi->ClearClampAlarms(i);
            	if (alarmToClear & VI_ALARM_TEMP)
                    hcovi->ClearTemperatureAlarms(i);
            }
        }
    }
};


class HCOVI_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_DUTY_CYCLE_CREDIT (): 
        UTL_PROPERTY_FLOAT_PM1D(VI_PR_DUTY_CYCLE_CREDIT, 
                                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY 
                                                           | UTL_PROPERTY_WITHOUT_CACHE), 
                                UTL_HCOVI_MAX_CHANNELS, 
                                1) 
    {
    }
 
    void Read(const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter (value, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 1;
    }
};



////////////////////////////////////////////////////////////////////////////////
// end Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//  begin Config
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_CONFIG_V (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_V, 
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS,
                                 HCOVI_MAX_VOLTAGE) 
    {
    }
    
    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_MIN_VOLTAGE;
        maxi = HCOVI_MAX_VOLTAGE;
    }

} *HCOVIPRConfigV;




class HCOVI_PR_CONFIG_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
public:
    HCOVI_PR_CONFIG_MODE ():
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (VI_PR_CONFIG_MODE, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY),
                                                     UTL_HCOVI_MAX_CHANNELS, 
                                                     VI_CONFIG_CONTINUOUS) 
    {
        AddConstraint(VI_CONFIG_PULSED);
        AddConstraint(VI_CONFIG_CONTINUOUS);
    } 

    void Write (const utl_IPinML& pins, const  VIConfigModeM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating
        // the cache.
    }

} *HCOVIPRConfigMode;



class HCOVI_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HCOVI_PR_CONFIG_SETUP () : 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    //bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
  
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};

bool HCOVI_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    bool validated = true;

    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        {
            utl_IPinMLIter     piter;
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                UINT channel = (*piter).GetBoardChannel();

                if (!HCOVIGangInfo[channel].isMaster)
                {
#if 0
					//	just invalidate and ignore the request if it is not a master pin
					//
                    UTL_ReportError (UTL_ERR_INVALID_PIN,
                                     "SetConfigIndependent() must specify a master channel", 
                                     *((const utl_PinSRec*)piter), UTL_VOID, __FILE__, __LINE__);
#endif
                    validated = false;
                }                                    
            }
            break;
        }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        {
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                unsigned pinTypeID = (*pinIter).GetPinTypeID();
                int      hwType    = (*pinIter).GetHardwareType(); 

                // bail out if pinTypeID is invalid
                if ( pinTypeID == utl_PinSRec::MaxPinTypeID )
                {
                    // pinType is invalid
                    UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                     "Invalid Pin specified for SetConfig().", 
                                     *((const utl_PinSRec*)pinIter), UTL_VOID, __FILE__, __LINE__);
                    validated = false;
                }
                else
                {
                    UTLPinTypeStruct ptStruct(pinTypeID);
                    UTLPinType       pinType(ptStruct.PinTypeObjID);
                    if ( pinType.GetBasicType() == PINTYPE_VI_PIN )
                    {
                        UTLVIPinType powerPT = pinType.GetVIPinType();
                        if (powerPT.Valid() && powerPT.CheckControlFlag(UTLVIPinType::AllowGanging))
                        {
                            if (powerPT.GetMaxAbsoluteCurrent() > HCOVI_MAX_CURRENT)
                            {
                                // this is ganged from package tool; not valid to use with SetConfig()
                                UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                                 "Invalid Pin (Ganged) specified for SetConfig().", 
                                                 *((const utl_PinSRec*)pinIter), UTL_VOID, __FILE__, __LINE__);
                                validated = false;
                            }
                        }
                    }
                    else
                    {
                        // Invalid pin; must be PINTYPE_VI_PIN
                        UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                         "Invalid Pin Type specified for SetConfig().", 
                                         *((const utl_PinSRec*)pinIter), UTL_VOID, __FILE__, __LINE__);
                        validated = false;
                    }
                }

		if ( validated )
		{
		    FloatM1D maxV (pins.GetNumPins(), st.MaxV);
		    FloatM1D maxI (pins.GetNumPins(), st.MaxI);

		    if (!(hcoviPropertyMgr->ValidateProperty (VI_PR_CONFIG_V, pins, maxV)))
		    {
		        validated = false;
		    }
#if 0
		    else if (!(hcoviPropertyMgr->ValidateProperty (VI_PR_CONFIG_I, pins, maxI)))
		    {
			validated = false;
		    }
#endif
	        }

            }
            break;
        }
        default:
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported Task (VI.SetConfig)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            validated = false;
        }
    }

    return validated;
}



void HCOVI_PR_CONFIG_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        {
			int	num_pins	 = pins.GetNumPins();
			for (SiteIter sites = LoadedSites.Begin(); !sites.End(); ++sites) 
            {
				for ( int pi = 0; pi < num_pins; pi++)
				{
					utl_PinSRec	pin = pins.GetPinRec( *sites, pi );

					int      instance  = pin.GetInstance();
					UINT     slot      = pin.GetBoardSlot();
					UINT     channel   = pin.GetBoardChannel();
					int      hwType    = pin.GetHardwareType();
					unsigned pinTypeID = pin.GetPinTypeID();

                UINT numChannels = hcovi->ParallelChannels(slot, channel);
                
                if (STISTATUS_ERROR == hcovi->ParallelReset(slot, channel))
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ParallelReset in legacy driver failed",  
                                    pin, UTL_VOID, __FILE__, __LINE__); 
                }
                else
                {
                    // update usagemap
                    for (int idx=0; idx < numChannels; idx++)
                    {
                        UsageMap[instance+idx] = -1;
                    }
                }

				HCOVIPRConfigI->SetCache      (instance, HCOVI_MAX_CURRENT);
				HCOVIPRIClampMax->SetCache    (instance, HCOVI_ICLAMP_MAX );
				HCOVIPRMeasureIRange->SetCache(instance, HCOVI_MAX_CURRENT);

				UTLPinTypeStruct ptStruct(pinTypeID);
				UTLPinType       pinType(ptStruct.PinTypeObjID);
		
				// update hw constraints
				pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, -HCOVI_MAX_CURRENT, HCOVI_MAX_CURRENT); 
            }
        }
        }
        break;

        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        {
            FloatM1D        maxV (pins.GetNumPins(), st.MaxV);
            FloatM1D        maxI (pins.GetNumPins(), st.MaxI);
            
            utl_IPinMLIter pinIter;
            utl_IRWFloatM1DIter vIter (maxV, pinIter);
            utl_IRWFloatM1DIter iIter (maxI, pinIter);
            
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                int      instance  = (*pinIter).GetInstance();
		int      hwType    = (*pinIter).GetHardwareType();
		unsigned pinTypeID = (*pinIter).GetPinTypeID();
                HCOVIPRConfigV->SetCache(instance, *vIter);
                HCOVIPRConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);

		int num_channels = (int)ceil((double)(*iIter) / HCOVI_MAX_CURRENT);
		if (num_channels > 1)
		{
		    int  channel = (*pinIter).GetBoardChannel();
		    UINT slot    = (*pinIter).GetBoardSlot();

		    if (HCOVIGangInfo[channel].isMaster)
		    {
		        if ( num_channels > HCOVIGangInfo[channel].maxGangedNum )
			{
			    UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					     "Requested current beyond capacity of ganged channel.", 
					     *pinIter,          
					     "Requested Current", FloatS(*iIter),
					     "Max Capacity",  FloatS((HCOVIGangInfo[channel].maxGangedNum*HCOVI_MAX_CURRENT)),
					     __FILE__, __LINE__); 
			}
			else
			{
			    // Check Usage map
			    bool channelsAvailable = true;
							if (UsageMap[instance] >= 0)
			    {
								int prev_num_channels = (int)HCOVIPRIClampMax->GetCache(instance)/HCOVI_ICLAMP_MAX;
								// compare previous setting of SetConfig with this current 
								if ( num_channels != prev_num_channels  ||
									 *iIter !=  HCOVIPRConfigI->GetCache(instance)  || UsageMap[instance] != (*pinIter).GetPgid())
				{
				    channelsAvailable = false;
									UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						    "Required channels for ganging are not available",  
						    *((const utl_PinSRec*)pinIter), UTL_VOID, 
						    __FILE__, __LINE__); 
				}
			    }
			    if ( channelsAvailable )     // channels are available
			    {
			        int numSlaveChannels = num_channels - 1;  // number of slave channel is total minus master channel

				UINT slaveChannel[] = {0, 0, 0, 0, 0, 0, 0};
				for (int idx = 0; idx < numSlaveChannels; idx++)     
				{
				    // construct array of slave channels
				    slaveChannel[idx] = channel + idx + 1;
				}

			        if ( STISTATUS_ERROR == hcovi->SetParallel(slot, channel, slaveChannel, numSlaveChannels, TRUE) )
				{
				    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetParallel in legacy driver failed",  
						    *((const utl_PinSRec*)pinIter), UTL_VOID, 
						    __FILE__, __LINE__); 
				}
				else
				{
				    // update usage map
				    if ((instance >= 0) && (instance < UTL_HCOVI_MAX_CHANNELS))
				    {
				        int pgid = (*pinIter).GetPgid();
					for (int ii = 0; ii < num_channels; ii++)
					    UsageMap[instance + ii] = pgid;
				    }
				}
			    }
			}
		    }
		    else
		    {
		        UTL_ReportError(UTL_ERR_INVALID_PIN, "Master pin must be specified for ganging",  
					*((const utl_PinSRec*)pinIter), UTL_VOID, 
					__FILE__, __LINE__); 
		    }
		}

		// if channels are ganged update the current constraints
		HCOVIPRConfigI->SetCache      (instance, *iIter                       );
		HCOVIPRIClampMax->SetCache    (instance, HCOVI_ICLAMP_MAX*num_channels);
		HCOVIPRMeasureIRange->SetCache(instance, *iIter                       );

		UTLPinTypeStruct ptStruct(pinTypeID);
		UTLPinType       pinType(ptStruct.PinTypeObjID);
		
		// update hw constraints
		pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, -(*iIter), *iIter); 
            }
        }
        break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// end Config
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
// bigin Connect
////////////////////////////////////////////////////////////////////////////////
class HCOVI_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
    HCOVI_PR_SWITCH_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> ( VI_PR_SWITCH_MODE, 
                                                      UTL_PROPERTY_CACHE_ONLY, 
                                                      UTL_HCOVI_MAX_CHANNELS, 
                                                      VI_SWITCH_AUTO) 
    {
        AddConstraint (VI_SWITCH_AUTO);
        AddConstraint (VI_SWITCH_HOT);
    }   
} *HCOVIPRSwitchMode;


class HCOVI_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
    HCOVI_PR_CONNECT_PATH (): 
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> ( VI_PR_CONNECT_PATH, 
                                                  UTL_PROPERTY_CACHE_ONLY, 
                                                  UTL_HCOVI_MAX_CHANNELS, 
                                                  VI_DISCONNECTED) 
    {
        AddConstraint(VI_TO_DUT);
    } 
} *HCOVIPRConnectPath;


class HCOVI_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    HCOVI_PR_HS_CONNECT_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> ( VI_PR_HS_CONNECT_MODE, 
                                                       UTL_PROPERTY_CACHE_ONLY,
                                                       UTL_HCOVI_MAX_CHANNELS, 
                                                       VI_MODE_LOCAL ) 
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        AddConstraint(VI_MODE_REMOTE_HIZ);
        AddConstraint(VI_MODE_VM);
    }   
} *HCOVIPRHSConnectMode;


class HCOVI_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    HCOVI_PR_LS_CONNECT_MODE ():
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> ( VI_PR_LS_CONNECT_MODE, 
                                                       UTL_PROPERTY_CACHE_ONLY,
                                                       UTL_HCOVI_MAX_CHANNELS, 
                                                       VI_MODE_REMOTE ) 
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
    }   
} *HCOVIPRLSConnectMode;



class HCOVI_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HCOVI_PR_CONNECT_SETUP (): 
            UTL_PROPERTY_STRUCT_PINML (VI_PR_CONNECT_SETUP, 
                                       UTL_PROPERTY_WRITE_ONLY) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool HCOVI_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
        case UTL_VI_DISCONNECT_TASK:
            break;
        case UTL_VI_CONNECT_TASK:
            if ( !hcoviPropertyMgr->ValidateProperty (VI_PR_CONNECT_PATH, pins, (st.Path)) 
                 || !hcoviPropertyMgr->ValidateProperty (VI_PR_HS_CONNECT_MODE, pins, st.HSMode) )
              return false;
            break;
        case UTL_VI_CONNECT_DZ_TASK:          
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
                return false;
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI.Connect/Disconnect)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
    }

    // everything OK
    return true;
}


void HCOVI_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced 
// voltage has already been queued if the instrument is cated on or will be at
// the gate on time. The FV does not need the instrument to be connected in 
// order to settle since the scenario for which we have characterized the 
// settling assumes no load.
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    double settling_time = 0;

    // Store the channels&slots to act upon here:
    int                 ary_idx = 0;
    UINT                chan_ary[UTL_HCOVI_MAX_CHANNELS];
    UINT                slot_ary[UTL_HCOVI_MAX_CHANNELS];

    int                 instance;
    utl_IPinMLIter      piter;

    switch (st.Task)
    {
        case  UTL_VI_DISCONNECT_TASK:
        {
            // Build the channel&slot arrays and update the cache:
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                if (!HCOVIPRConnectPath->IsRedundant (instance, UTL::VI_DISCONNECTED))
                {    
                    HCOVIPRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
                    HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);

                    chan_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();
                    slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
                    ary_idx++;
                    
                    // Accumulate the settling time:
                    get_connect_settling_time (HCOVI_CONNECTION_FORCE_SENSE,
                                               CONNECT_OFF, settling_time);                                                                     
                }
            }

            // Update the HW:
            if (ary_idx)    
            {
                hcovi->Disconnect (slot_ary, chan_ary, ary_idx);
            }
        }
        break;

        case  UTL_VI_CONNECT_TASK:      // Connect()   - high sense
        {
            HCOVI_CONNECTION_MODE legacy_hs_mode;
            HCOVI_SWITCH_MODE     legacy_switch_mode;
            VI_CONNECT_MODE       hs_mode;
            UTL::VI_SWITCH_MODE   switch_mode;
            VISwitchModeM1D       switch_mode_m1d;
            
            
            // Check to see if the connect mode and switch mode are scalar values.
            // In that case we can use the parallel legacy API.
            if (HCOVIPRSwitchMode->GetScalar (pins, switch_mode_m1d) && 
                st.HSMode.GetDataConfig() == SV_SCALAR_S)
            {
                // Convert the connect mode:
                hs_mode = st.HSMode.GetScalarValue();
                if (hs_mode == VI_MODE_REMOTE)
                    legacy_hs_mode = HCOVI_REMOTE;
                else if (hs_mode == VI_MODE_REMOTE_HIZ)
                    legacy_hs_mode = HCOVI_REMOTE_HIZ;
                else if (hs_mode == VI_MODE_VM)
                    legacy_hs_mode = HCOVI_VM;
                else    
                    legacy_hs_mode   = HCOVI_LOCAL;
                    
                // Convert the switch mode:    
                switch_mode = switch_mode_m1d.GetScalarValue();
                if (switch_mode == VI_SWITCH_HOT)
                    legacy_switch_mode = HCOVI_HOT_SWITCH;
                else    
                    legacy_switch_mode = HCOVI_GATE_SWITCH;

                // Build the channel&slot arrays and update the cache: 
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    instance = (*piter).GetInstance();
                    if (!HCOVIPRHSConnectMode->IsRedundant (instance, hs_mode) 
                        ||!HCOVIPRConnectPath->IsRedundant (instance, VI_TO_DUT))
                    {
                        HCOVIPRHSConnectMode->SetCache (instance, hs_mode);
                        HCOVIPRConnectPath->SetCache (instance, VI_TO_DUT);

                        chan_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();
                        slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
                        ary_idx++;

                        // Accumulate the settling time:
                        get_connect_settling_time ( HCOVI_CONNECTION_FORCE_SENSE,
                                                    CONNECT_ON, settling_time);                                                                         
                    }
                }
                
                // Update the HW:    
                if (ary_idx)   
                {
                    hcovi->Connect (slot_ary, chan_ary, ary_idx, 
                                    legacy_hs_mode, legacy_switch_mode);
                }
            }
            else // non-scalar
            {
                utl_IREnumM1DIter hsmiter (st.HSMode, piter);
                utl_IREnumM1DIter smiter  (switch_mode_m1d, piter);
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    instance = (*piter).GetInstance();
                    VI_CONNECT_MODE hs_mode = (VI_CONNECT_MODE)*hsmiter;
                    if (!HCOVIPRHSConnectMode->IsRedundant (instance, hs_mode) 
                        || !HCOVIPRConnectPath->IsRedundant (instance, VI_TO_DUT))
                    {    
                        // Convert the connect mode:
                      if (hs_mode == VI_MODE_REMOTE)
                          legacy_hs_mode = HCOVI_REMOTE;
                      else if (hs_mode == VI_MODE_REMOTE_HIZ)
                          legacy_hs_mode = HCOVI_REMOTE;
                      else if (hs_mode == VI_MODE_VM)
                          legacy_hs_mode = HCOVI_VM;
                      else    
                          legacy_hs_mode = HCOVI_LOCAL;
                      
                      // Convert the switch mode:    
                      switch_mode = (UTL::VI_SWITCH_MODE)*smiter;
                      if (switch_mode == VI_SWITCH_HOT)
                        legacy_switch_mode = HCOVI_HOT_SWITCH;
                      else    
                        legacy_switch_mode = HCOVI_GATE_SWITCH;
                                        
                      // Update the HW:
                      hcovi->Connect ((*piter).GetBoardSlot(), 
                                      (*piter).GetBoardChannel(), 
                                      legacy_hs_mode, 
                                      legacy_switch_mode);  

                      // Update the cache:              
                      HCOVIPRHSConnectMode->SetCache (instance, hs_mode);
                      HCOVIPRConnectPath->SetCache (instance, VI_TO_DUT);
                    
                      // Accumulate the settling time:
                      get_connect_settling_time (HCOVI_CONNECTION_FORCE_SENSE,
                                                 CONNECT_ON, settling_time);  

                    }                           
                }
            } // end non-scalar
        }
        break;

        case  UTL_VI_CONNECT_DZ_TASK:
        {
            utl_IREnumM1DIter lsmiter (st.LSMode, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                VI_CONNECT_MODE ls_mode = (VI_CONNECT_MODE)*lsmiter;

                if (!HCOVIPRLSConnectMode->IsRedundant (instance, ls_mode))
                {
                    // Update the HW:
                    hcovi->ConnectLocalGroundSense ((*piter).GetBoardSlot(), 
                                                    (ls_mode == VI_MODE_LOCAL) ? HCOVI_RELAY_CLOSE: HCOVI_RELAY_OPEN); 
                        
                    // Set the cache for all channels in that slot, because the
                    // feature is per slot:   
                    int first_instance = (instance & 0xFFF8);  // zero out last 3 bits
                    for (int i =  first_instance; i < (first_instance+8); i++)     // 8 channels per board
                        HCOVIPRLSConnectMode->SetCache (i, ls_mode); 

                    // Accumulate the settling time:
                    get_connect_settling_time (HCOVI_CONNECTION_FORCE_SENSE,
                                               (ls_mode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF,
                                               settling_time);
                }
            }
        }
        break;
    }//end switch
    
    // Queue a settling delay:
    if (settling_time != 0)
        delayMgr->QueueSystemDelay (settling_time * 1e-6); //us -> s
}//end connect setup Write


////////////////////////////////////////////////////////////////////////////////
// end Connect
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// begin Trigger
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_MEASURE_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HCOVI_PR_MEASURE_TRIGGER_STATUS_START(): 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> ( VI_PR_MEASURE_TRIGGER_STATUS_START,
                                                UTL_PROPERTY_CACHE_ONLY, 
                                                UTL_HCOVI_MAX_CHANNELS, 
                                                CONNECT_OFF )
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }   
} *HCOVIPRMeasureTrigStatusStart;


class HCOVI_PR_MEASURE_TRIGGER_SYNCREF_START: public UTL_PROPERTY_STRING_PM1D
{
public:
    HCOVI_PR_MEASURE_TRIGGER_SYNCREF_START(): 
        UTL_PROPERTY_STRING_PM1D ( VI_PR_MEASURE_TRIGGER_SYNCREF_START,
                                   UTL_PROPERTY_CACHE_ONLY, 
                                   UTL_HCOVI_MAX_CHANNELS, 
                                   "") 
    {
    }

} *HCOVIPRMeasureTrigSyncRefStart;


class HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START: public UTL_PROPERTY_INT_PM1D
{
public:
    HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START(): 
        UTL_PROPERTY_INT_PM1D ( VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,
                                UTL_PROPERTY_CACHE_ONLY, 
                                UTL_HCOVI_MAX_CHANNELS, 
                                -1) 
    {
    }   

} *HCOVIPRMeasureTrigSyncRefLineStart;


class HCOVI_PR_MEASURE_TRIGGER_STATUS_STEP: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HCOVI_PR_MEASURE_TRIGGER_STATUS_STEP(): 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> ( VI_PR_MEASURE_TRIGGER_STATUS_STEP,
                                                UTL_PROPERTY_CACHE_ONLY, 
                                                UTL_HCOVI_MAX_CHANNELS, 
                                                CONNECT_OFF)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }   
} *HCOVIPRMeasureTrigStatusStep;


class HCOVI_PR_MEASURE_TRIGGER_SYNCREF_STEP: public UTL_PROPERTY_STRING_PM1D
{
public:
    HCOVI_PR_MEASURE_TRIGGER_SYNCREF_STEP(): 
        UTL_PROPERTY_STRING_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
                                  UTL_PROPERTY_CACHE_ONLY, 
                                  UTL_HCOVI_MAX_CHANNELS, 
                                  "") 
    {
    }   

} *HCOVIPRMeasureTrigSyncRefStep;


class HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP: public UTL_PROPERTY_INT_PM1D
{
public:
    HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP(): 
        UTL_PROPERTY_INT_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,
                               UTL_PROPERTY_CACHE_ONLY, 
                               UTL_HCOVI_MAX_CHANNELS, 
                               -1) 
    {
    }   

} *HCOVIPRMeasureTrigSyncRefLineStep;


class HCOVI_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HCOVI_PR_TRIGGER_CONNECT() : 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate       (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write          (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool HCOVI_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;

    // validate Task
    if ( (st.Task != UTL_VI_MEASURE_TRIGGER_CONNECT_TASK)
         && (st.Task != UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK) 
         && (st.Task != UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported trigger task", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    // validate Type
    if ( (st.Type != VI_TRIGGER_START)
         && (st.Type != VI_TRIGGER_STEP) 
         && (st.Task == UTL_VI_MEASURE_TRIGGER_CONNECT_TASK ||
             st.Task == UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported trigger type", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    
    return true;
}


void HCOVI_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    
    const VI_TRIGGER_TYPE       type = st.Type; 
    const StringS               empty_str("");
    utl_IPinMLIter              piter;

    // Update the cache:
    switch (st.Task) 
    {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        {
            utl_IRIntM1DIter liter (st.SyncRefLine, piter);
            for (piter = pins.Begin(); !piter.End(); piter++) 
            {
                if (type == VI_TRIGGER_START)
                {
                    int instance = (*piter).GetInstance();
                    // set to start trigger
                    HCOVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_ON);
                    HCOVIPRMeasureTrigSyncRefStart->SetCache    (instance, st.SyncRef);
                    HCOVIPRMeasureTrigSyncRefLineStart->SetCache        (instance, *liter);

                    // disconnect from step trigger
                    HCOVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_OFF);
                    HCOVIPRMeasureTrigSyncRefStep->SetCache     (instance, empty_str);
                    HCOVIPRMeasureTrigSyncRefLineStep->SetCache (instance, -1);
                }
                else
                {
                    int instance = (*piter).GetInstance();
                    
                    // connect to step trigger
                    HCOVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_ON);
                    HCOVIPRMeasureTrigSyncRefStep->SetCache     (instance, st.SyncRef);
                    HCOVIPRMeasureTrigSyncRefLineStep->SetCache (instance, *liter);

                    // disconnect from start trigger
                    HCOVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_OFF);
                    HCOVIPRMeasureTrigSyncRefStart->SetCache    (instance, empty_str);
                    HCOVIPRMeasureTrigSyncRefLineStart->SetCache        (instance, -1);
                }
            }
        }
        break;

        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        {
            for (piter = pins.Begin(); !piter.End(); piter++) 
            {
                if (type == VI_TRIGGER_START)
                {
                    int instance = (*piter).GetInstance();
                    HCOVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_OFF);
                    HCOVIPRMeasureTrigSyncRefStart->SetCache    (instance, empty_str);
                    HCOVIPRMeasureTrigSyncRefLineStart->SetCache        (instance, -1);
                }
                else    
                {
                    int instance = (*piter).GetInstance();
                    HCOVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_OFF);
                    HCOVIPRMeasureTrigSyncRefStep->SetCache     (instance, empty_str);
                    HCOVIPRMeasureTrigSyncRefLineStep->SetCache (instance, -1);
                }
            }
        }
        break;
    }
}


#if 0
class SYNC_REF_M1D : public UTL_PROPERTY_STRING_M1D
{
public:
    SYNC_REF_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRING_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, "") {}
    bool Validate (const utl_IPinML& pins, const StringM1D& value) const;
};

bool SYNC_REF_M1D::Validate (const utl_IPinML& pins, const StringM1D& syncRef) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
//    utl_IRStringM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        SITE site    = (*piter).GetSite();
        int pinIndex = (*piter).GetPinIndex();
        const char* ref = syncRef[site][pinIndex];
//        if (gain != 1.6)
//        {
//            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
//                            "Unsupported ripple gain", 
//                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
//            isValid = false;
//        }
    }
    return isValid;
}

#endif


////////////////////////////////////////////////////////////////////////////////
// end Trigger
////////////////////////////////////////////////////////////////////////////////







////////////////////////////////////////////////////////////////////////////////
// begin Rail 
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_VRAIL_MAX (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MAX, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE),
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 HCOVI_MAX_RAIL) 
    {
    }

    void Read (const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter          piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = HCOVI_MAX_RAIL;
    }

} *HCOVIPRVRailMax;

   
class HCOVI_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_VRAIL_MIN (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MIN, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE),
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 HCOVI_MIN_RAIL) 
    {
    }

    void Read (const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter          piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = HCOVI_MIN_RAIL;
    }

} *HCOVIPRVRailMin;


class HCOVI_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HCOVI_PR_RAILSV_SETUP (): 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_RAILSV_SETUP, 
                                   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WRITE_ONLY 
                                                               | UTL_PROPERTY_WITHOUT_VALIDATE ) )
    {
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        // do nothing here; hcovi does not support rail
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Rail 
////////////////////////////////////////////////////////////////////////////////



class HCOVI_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
    HCOVI_PR_FORCE_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> ( VI_PR_FORCE_TYPE, 
                                                UTL_PROPERTY_CACHE_ONLY, 
                                               UTL_HCOVI_MAX_CHANNELS, 
                                                VI_FORCE_V) 
        {
            AddConstraint(VI_FORCE_V); 
            AddConstraint(VI_FORCE_I);             
        }
} *HCOVIPRForceType;



////////////////////////////////////////////////////////////////////////////////
// begin Compensation
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_COMPENSATIONV_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
    HCOVI_PR_COMPENSATIONV_TYPE ():
        UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> ( VI_PR_COMPENSATIONV_TYPE, 
                                                             UTL_PROPERTY_WRITE_ONLY, 
                                                             UTL_HCOVI_MAX_CHANNELS, 
                                                             VI_COMP_MIN_OVERSHOOT) 
    {
        AddConstraint(VI_COMP_MIN_RISE_TIME);        // NOT SUPPORT, but should not fault
        AddConstraint(VI_COMP_MIN_SETTLING_TIME);    // NOT SUPPORT, but should not fault
        AddConstraint(VI_COMP_MIN_OVERSHOOT);
    }

    void Write (const utl_IPinML& pins, const  VICompensationTypeM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating the cache.
        // HCOVI only support VI_COMP_MIN_OVERSHOOT
    }

} *HCOVIPRCompensationVType;

class HCOVI_PR_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
{  
public:
    HCOVI_PR_COMPENSATIONV_CLOAD ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_COMPENSATIONV_CLOAD,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0; 
        maxi = DBL_MAX; 
    }
} *HCOVIPRCompensationVCLoad;


class HCOVI_PR_BANDWIDTH_T2: public UTL_PROPERTY_FLOAT_PM1D
{  
public:
    HCOVI_PR_BANDWIDTH_T2 ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_T2,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0; 
        maxi = DBL_MAX;    
    }
}  *HCOVIPRBandwidthT2;


class HCOVI_PR_BANDWIDTH_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{  
public:
    HCOVI_PR_BANDWIDTH_GAIN ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_GAIN,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0; 
        maxi = DBL_MAX;    
    }
}  *HCOVIPRBandwidthGain; 


class HCOVI_PR_BANDWIDTH_T1: public UTL_PROPERTY_FLOAT_PM1D
{  
public:
    HCOVI_PR_BANDWIDTH_T1 ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_T1,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0; 
        maxi = DBL_MAX;    
    }
} *HCOVIPRBandwidthT1;



class HCOVI_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HCOVI_PR_BANDWIDTHV_SETUP (): 
        UTL_PROPERTY_STRUCT_PINML( VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY ) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        // validate Task
        if ( st.Task != UTL_VI_BANDWIDTHV_TASK )
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported compensation Task", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        // validate compensation type
        if (!hcoviPropertyMgr->ValidateProperty (VI_PR_COMPENSATIONV_TYPE, pins, st.CompensationType))
        {
            return false;
        }

        return true;
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        utl_IPinMLIter      pinIter;
        utl_IRFloatM1DIter  loadIter (st.Load,             pinIter);

        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            int instance = (*pinIter).GetInstance();
                        
            // regardless of the value, set it to only supported type for hcovi, _OVERSHOOT
            VI_COMPENSATION_TYPE compType = (VI_COMPENSATION_TYPE)VI_COMP_MIN_OVERSHOOT;

            if (HCOVIPRForceType->GetCache (instance) == VI_FORCE_V)
            {                      
                UINT channel = (*pinIter).GetBoardChannel();
                UINT slot    = (*pinIter).GetBoardSlot();
                
                // Program the HW:
                hcovi->SetCompensation (slot, channel, *loadIter);

                // this API sets the compensation with a capacitance. We need to retrieve the
                // T2 and gain values from the legacy driver and update the cache
                 double gain, t2;
                 hcovi->GetCompensationUser (slot, channel, gain, t2);
                 HCOVIPRBandwidthGain->SetCache (instance, gain );      
                 HCOVIPRBandwidthT2->SetCache (instance, t2 ); 
            }
            
            // Update the cache. Allow update in FI mode.
            HCOVIPRCompensationVType->SetCache (instance,  VI_COMP_MIN_OVERSHOOT);
            HCOVIPRCompensationVCLoad->SetCache (instance, *loadIter);   
        }
    }
};


class HCOVI_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:   
    HCOVI_PR_DEFAULT_BANDWIDTH (): 
        UTL_PROPERTY_INT_PINML (VI_PR_DEFAULT_BANDWIDTH, 
                                UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter      piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
                        
            // regardless of the value, set it to only supported type for hcovi, _OVERSHOOT
            VI_COMPENSATION_TYPE compType = (VI_COMPENSATION_TYPE)VI_COMP_MIN_OVERSHOOT;

            if (HCOVIPRForceType->GetCache (instance) == VI_FORCE_V)
            {                      
                UINT channel = (*piter).GetBoardChannel();
                UINT slot    = (*piter).GetBoardSlot();
                
                // Program the HW:
                hcovi->SetCompensation (slot, channel, 0.0);

                // this API sets the compensation with a capacitance. We need to retrieve the
                // T2 and gain values from the legacy driver and update the cache
                 double gain, t2;
                 hcovi->GetCompensationUser (slot, channel, gain, t2);
                 HCOVIPRBandwidthGain->SetCache (instance, gain );      
                 HCOVIPRBandwidthT2->SetCache (instance, t2 ); 

            }
            
            // Update the cache. Allow update in FI mode.
            HCOVIPRCompensationVType->SetCache  (instance, VI_COMP_MIN_OVERSHOOT);
            HCOVIPRCompensationVCLoad->SetCache (instance, 0.0);
        }
    }
};


class HCOVI_PR_BANDWIDTH_FACTORS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HCOVI_PR_BANDWIDTH_FACTORS_SETUP (): 
        UTL_PROPERTY_STRUCT_PINML( VI_PR_BANDWIDTH_FACTORS_SETUP, UTL_PROPERTY_WRITE_ONLY ) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        // validate Task
        if ( st.Task != UTL_VI_BANDWIDTH_FACTORS_TASK )
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported compensation Task", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        // validate time constant
        if (!hcoviPropertyMgr->ValidateProperty (VI_PR_BANDWIDTH_T2, pins, st.T2))
        {
            return false;
        }

        // validate loop gain
        if (!hcoviPropertyMgr->ValidateProperty (VI_PR_BANDWIDTH_GAIN, pins, st.Gain))
        {
            return false;
        }

        // validate time constant and loop gain
        // kjin check to see if  this is valid pair ?


        return true;
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        utl_IPinMLIter      pinIter;
        utl_IRFloatM1DIter  gainIter (st.Gain, pinIter);
        utl_IRFloatM1DIter  t2Iter   (st.T2,   pinIter);

        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            int instance = (*pinIter).GetInstance();
                        
            // check for redundance using two properties            
            if ( (!HCOVIPRBandwidthT2->IsRedundant (instance, *gainIter))
                 || (!HCOVIPRBandwidthGain->IsRedundant (instance, *t2Iter)) )
            {                      
                UINT channel = (*pinIter).GetBoardChannel();
                UINT slot    = (*pinIter).GetBoardSlot();
                
                // Program the HW:
                hcovi->SetCompensation (slot, 
                                        channel, 
                                        *gainIter,
                                        *t2Iter);
            }
            
            // Update the cache. Allow update in FI mode.
            HCOVIPRBandwidthT2->SetCache (instance,  *t2Iter);
            HCOVIPRBandwidthGain->SetCache (instance, *gainIter);
        }
    }
};


////////////////////////////////////////////////////////////////////////////////
// end Compensation properties
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Begin Force 
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_MEASURE_VRANGE ()
        : UTL_PROPERTY_FLOAT_PM1D (VI_PR_MEASURE_VRANGE,
                                   UTL_PROPERTY_CACHE_ONLY,
                                   UTL_HCOVI_MAX_CHANNELS, 
                                   HCOVI_MAX_VRANGE) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_MIN_VOLTAGE;
        maxi = HCOVI_MAX_VOLTAGE;
    }

} *HCOVIPRMeasureVRange;


class HCOVI_PR_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_VFORCE_RANGE ()
        : UTL_PROPERTY_FLOAT_PM1D (VI_PR_VFORCE_RANGE, 
                                   UTL_PROPERTY_CACHE_ONLY,
                                   UTL_HCOVI_MAX_CHANNELS,  
                                   8.0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_MIN_VOLTAGE;
        maxi = HCOVI_MAX_VOLTAGE;
    }
} *HCOVIPRVForceRange;        


class HCOVI_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_VFORCE ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VFORCE,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_MIN_VOLTAGE;
        maxi = HCOVI_MAX_VOLTAGE;
    }


} *HCOVIPRVForce; 


class HCOVI_PR_VCLAMP: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_VCLAMP (VI_PR prop_id, double init_value): 
        UTL_PROPERTY_FLOAT_PM1D (prop_id, 
                                 UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 init_value) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_VCLAMP_MIN;
        maxi = HCOVI_VCLAMP_MAX;
    }
} *HCOVIPRVClampMin, *HCOVIPRVClampMax;

                
class HCOVI_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_IRANGE (VI_PR prop_id, double init_value): 
        UTL_PROPERTY_FLOAT_PM1D (prop_id, 
                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
							    //                                                            | UTL_PROPERTY_WITHOUT_VALIDATE),
				                            | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 init_value) 
    {
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const 
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(mini, pinItr); 
		utl_IRWFloatM1DIter maxItr(maxi, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) 
		{
		    UINT channel = (*pinItr).GetBoardChannel();
		    UINT slot    = (*pinItr).GetBoardSlot();
	  		int  num_channels = hcovi->ParallelChannels(slot, channel);
	    
	    	*minItr = -HCOVI_MAX_IRANGE * num_channels;
        	*maxItr =  HCOVI_MAX_IRANGE * num_channels;
    	}
	}
    
    void GetConstraints (int hw_type, double& mini, double& maxi) const 
    {
        mini = -HCOVI_MAX_IRANGE*8;
        maxi = HCOVI_MAX_IRANGE*8;
    }

} *HCOVIPRIForceRange;

class HCOVI_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_IFORCE ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_IFORCE,
                                UTL_PROPERTY_CACHE_ONLY,
							    UTL_HCOVI_MAX_CHANNELS,
                                HCOVI_MIN_IRANGE)
    {
    }

   void GetConstraints ( double& mini, double& maxi) const
    {
        mini = -HCOVI_MAX_IRANGE*8;
        maxi = HCOVI_MAX_IRANGE*8;
    }

} *HCOVIPRIForce;



class HCOVI_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    HCOVI_PR_GATE_STATE () : 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> ( VI_PR_GATE_STATE, 
                                                     UTL_PROPERTY_WRITE_ONLY, 
                                                     UTL_HCOVI_MAX_CHANNELS, 
                                                     VI_GATE_OFF_LOZ) 
    {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
        AddConstraint(VI_GATE_OFF_HIZ);
    }   

    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
    {
        utl_IPinMLIter          piter;
        utl_IREnumM1DIter       viter (value, piter);
        double                  settling_time = 0;
        
        // Update the HW and the cache:
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int                 instance        = (*piter).GetInstance();
            VI_GATE_STATE       gate_state      = (VI_GATE_STATE)*viter;
            if (!IsRedundant (instance, gate_state))
            {
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();

                switch(gate_state)
                {
                    case VI_GATE_ON:
                        hcovi->GateOn (slot, channel);              
                        break;
                    case VI_GATE_OFF_LOZ:
                        hcovi->GateOff (slot, channel);          
                        // force 0V --kjin
                        break;
                    case VI_GATE_OFF_HIZ:
                        hcovi->GateOff (slot, channel);                               
                        // force 0A --kjin
                        break;
                }

                SetCache (instance, gate_state);

                // Calculate the settling time in FV mode:
                if(HCOVIPRForceType->GetCache (instance) == VI_FORCE_V)
                  get_fv_settling_time (0, 
                                        HCOVIPRVForce->GetCache (instance),
                                        hcovi->GetVoltageRange (HCOVIPRVForceRange->GetCache(instance)),
                                        hcovi->GetCurrentRange (slot, channel, HCOVIPRMeasureIRange->GetCache(instance)),
                                        hcovi->GetCompensationTime (slot, channel), 
                                        settling_time);
            }    
        }
        
        // Queue a settling delay:
        if (settling_time != 0)
                delayMgr->QueueSystemDelay (settling_time); 
    }
} *HCOVIPRGateState;



class HCOVI_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HCOVI_PR_FORCEV_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEV_SETUP, 
                                   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  //    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    static void TrimClamps (double& clamp_max, double& clamp_min, double irange); 
    static void SetIRange  (UINT slot, UINT channel, int instance, double user_range);
};

bool HCOVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    switch(st.Task)
    {
        case UTL_VI_FORCEV_TASK:
        {
			// Call this to check againt the pin type constraints:
			if (!HCOVIPRVForce->Validate (pins, st.Vforce))
            	return false;
        } 
        break;

        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        {
			// Call this to check againt the pin type constraints:
        	if (!HCOVIPRVForce->Validate (pins, st.Vforce))
        	   	return false;
			if (!HCOVIPRVForceRange->Validate (pins, st.Vrange))
            	return false;

            utl_IPinMLIter     piter;
            utl_IRFloatM1DIter fvIter (st.Vforce, piter);          
            utl_IRFloatM1DIter frIter (st.Vrange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                double force_value = *fvIter;
                double force_range = *frIter;

                if ( fabs(force_value) > fabs(force_range) )
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Force voltage out of range.", 
                                     *piter,          
                                     "Value",           FloatS(force_value),
                                     "Range",        FloatS(force_range),
                                     __FILE__, __LINE__);
                    return false;
                }                                    
            }

        }
        break;

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
          	if (!HCOVIPRVForce->Validate (pins, st.Vforce))
            	return false;
    		if (!HCOVIPRVForceRange->Validate (pins, st.Vrange))
               	return false;
    		if (!HCOVIPRIClampMin->Validate (pins, st.Iclampmin))
    		   	return false;
    		if (!HCOVIPRIClampMax->Validate (pins, st.Iclampmax))
    		   	return false;

            utl_IPinMLIter              piter;
            utl_IRFloatM1DIter  fvIter  (st.Vforce, piter);          
            utl_IRFloatM1DIter  frIter  (st.Vrange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance    = (*piter).GetInstance();
                double force_value = *fvIter;
                double force_range = *frIter;
                
			    int num_channels = hcovi->ParallelChannels((*piter).GetBoardSlot(), (*piter).GetBoardChannel());
	    
                if ( fabs(force_value) > fabs(force_range) ) 
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                     "Force voltage out of range.", 
                                     *piter,          
                                     "Value",        FloatS(force_value),
                                     "Range",        FloatS(force_range),
                                   __FILE__, __LINE__);
                    return false;
                }                                    
            }

        }
        break;

        case UTL_VI_SET_ICLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
      		if (!HCOVIPRIClampMin->Validate (pins, st.Iclampmin))
        		return false;
        	if (!HCOVIPRIClampMax->Validate (pins, st.Iclampmax))
        		return false;
        break;
        }
        default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                             "Unsupported API (VI.Force/ForceV)", 
                             NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false; 
    }
    return true;
}
    

void HCOVI_PR_FORCEV_SETUP::TrimClamps (double& clamp_max, double& clamp_min, double irange)
// Trims the current clamp values to not exceed the current range and to
// not get closer to zero than 4% of the range.
{
    double clamp_separation = irange * 0.04;

    if (clamp_min < -irange)            clamp_min = -irange;
    if (clamp_min > -clamp_separation)  clamp_min = -clamp_separation;
    if (clamp_max > irange)             clamp_max = irange;
    if (clamp_max < clamp_separation)   clamp_max = clamp_separation;
}                                       

void HCOVI_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel, int instance, double user_range)
// This function sets the current range. It's isolated because we need it
// for the stand-alone measure task and for the start-measure task.
{
    // Convert the current range:
    HCOVI_RANGES irange_enum = hcovi->GetCurrentRange (slot, channel, user_range);
    double       irange      = hcovi->RangeMaximum (irange_enum) * 
    	hcovi->ParallelChannels(slot, channel);
                
    // Ignore the range in FI mode and update it in FV mode if not
    // redundant:
    if ( (HCOVIPRForceType->GetCache (instance) == VI_FORCE_V) 
         && !HCOVIPRMeasureIRange->IsRedundant (instance, irange) )
    {
        // Get the force voltage and range:                 
        double       vrange      = HCOVIPRVForceRange->GetCache(instance);
        HCOVI_RANGES vrange_enum = hcovi->GetVoltageRange (vrange);
        double       vforce      = HCOVIPRVForce->GetCache(instance);

        // Get and convert the compensation settings:
        //        VI_COMPENSATION_TYPE comp_type = HCOVIPRCompensationVType->GetCache(instance);
        //      VI_CONTROL_MODE      bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;

        // Get the clamps:                
        double clamp_min = HCOVIPRIClampMin->GetCache(instance);
        double clamp_max = HCOVIPRIClampMax->GetCache(instance);

        // Trim the clamps if necessary:
        TrimClamps (clamp_max, clamp_min, irange);

        // Program the HW:
        hcovi->SetVoltage (slot, channel, vforce, 
                           clamp_max, clamp_min, irange_enum, vrange_enum);
        
        // Update the cache.
        // The force and measure current ranges are the same.
        HCOVIPRMeasureIRange->SetCache (instance, irange);
        HCOVIPRIForceRange->SetCache (instance, irange);
        
        // No need to wait for settling because the range switches
        // are fast.
    }   
}
  
void HCOVI_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;
    double          settling_time = 0;

    switch (st.Task)
    {  
        case  UTL_VI_FORCEV_TASK:                  // VI.ForceV (pin, v)
        case  UTL_VI_FORCEV_WITH_RANGE_TASK:       // VI.ForceV (pin, v, vrange)
        {
            utl_IRFloatM1DIter fvIter (st.Vforce, piter);
            utl_IRFloatM1DIter frIter (st.Vrange, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance = (*piter).GetInstance();
                UINT   channel  = (*piter).GetBoardChannel();
                UINT   slot     = (*piter).GetBoardSlot();
                double vforce   = *fvIter;
                double vrange   = *frIter;

				// Get the actual voltage range:                 
                HCOVI_RANGES vrange_enum = hcovi->GetVoltageRange(vrange);
            	vrange = hcovi->RangeMaximum (vrange_enum); 

                // in the case we are switching from FI to FV we need to set the 
                // compensation back to the user setting. 
                if(HCOVIPRForceType->GetCache(instance) != VI_FORCE_V)
                {
                    hcovi->SetCompensation (slot,channel,
                                            HCOVIPRBandwidthGain->GetCache (instance), 
                                            HCOVIPRBandwidthT2->GetCache (instance));
					delayMgr->QueueSystemDelay( 1e-6 ); // This is needed otherwise it causes the tester to hang SPR 	137697
                }

                if ( (HCOVIPRForceType->GetCache(instance) != VI_FORCE_V)
                     || !HCOVIPRVForceRange->IsRedundant (instance, vrange) 
                     || !HCOVIPRVForce->IsRedundant (instance, vforce) )
                {
                    // Get the clamps:                
                    double clamp_min = HCOVIPRIClampMin->GetCache(instance);
                    double clamp_max = HCOVIPRIClampMax->GetCache(instance);

                    // Get and convert the current range:
                    double       irange      = HCOVIPRMeasureIRange->GetCache(instance);
                    HCOVI_RANGES irange_enum = hcovi->GetCurrentRange (slot, channel, irange);  

                    // Trim the clamps if necessary:
                    TrimClamps (clamp_max, clamp_min, irange);


                    // Program the HW:
                    hcovi->SetVoltage (slot, channel, vforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum, vrange_enum);    
                               
                    // Figure out the settling time if it's gated on:
                    if(HCOVIPRGateState->GetCache (instance) == VI_GATE_ON)
                        get_fv_settling_time (HCOVIPRVForce->GetCache (instance), 
                                              vforce, 
                                        	  vrange_enum,
                                              irange_enum, 
                                        	  hcovi->GetCompensationTime (slot, channel), 
                                              settling_time);
      
                    // Update the cache:
                    HCOVIPRVForce->SetCache (instance, vforce);
                    HCOVIPRVForceRange->SetCache (instance, vrange);
                    HCOVIPRForceType->SetCache(instance, VI_FORCE_V);
                                
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:    
        {
            utl_IRFloatM1DIter fvIter   (st.Vforce, piter);
            utl_IRFloatM1DIter frIter   (st.Vrange, piter);
            utl_IRFloatM1DIter cmnIter  (st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Iclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();

                // Get and convert  voltage range:                
                HCOVI_RANGES vrange_enum = hcovi->GetVoltageRange (*frIter);  
                double       vrange = hcovi->RangeMaximum (vrange_enum); 

                double       vforce = *fvIter;

                // Get and convert the current range:
                double       irange      = HCOVIPRMeasureIRange->GetCache(instance);
                HCOVI_RANGES irange_enum = hcovi->GetCurrentRange (slot, channel, irange);  
                
                // Get the clamps:
                double clamp_min = *cmnIter;
                double clamp_max = *cmxIter;

                // in the case we are switching from FI to FV we need to set the 
                // compensation back to the user setting. 
                if(HCOVIPRForceType->GetCache(instance) != VI_FORCE_V)
                {
                    hcovi->SetCompensation (slot,channel,
                                            HCOVIPRBandwidthGain->GetCache (instance), 
                                            HCOVIPRBandwidthT2->GetCache (instance));
					delayMgr->QueueSystemDelay( 1e-6 ); // This is needed otherwise it causes the tester to hang SPR 	137697
                }

                if (HCOVIPRForceType->GetCache(instance) != VI_FORCE_V
                    || !HCOVIPRVForceRange->IsRedundant (instance, vrange) 
                    || !HCOVIPRVForce->IsRedundant (instance, vforce) 
                    || !HCOVIPRIClampMin->IsRedundant (instance, clamp_min) 
                    || !HCOVIPRIClampMax->IsRedundant (instance, clamp_max))
                {

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    HCOVIPRIClampMin->SetCache(instance, clamp_min);
                    HCOVIPRIClampMax->SetCache(instance, clamp_max);
                    TrimClamps (clamp_max, clamp_min, irange);

                    // Program the HW:
                    hcovi->SetVoltage (slot, channel, vforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum, vrange_enum);
                               
                    // Figure out the settling time if it's gated on:
                    if(HCOVIPRGateState->GetCache (instance) == VI_GATE_ON)
                        get_fv_settling_time (HCOVIPRVForce->GetCache (instance), 
                                              vforce, vrange_enum, irange_enum, 
                                        	  hcovi->GetCompensationTime (slot, channel), 
                                              settling_time);

                    // Update the cache:
                    HCOVIPRVForce->SetCache (instance, vforce);
                    HCOVIPRVForceRange->SetCache (instance, vrange);
                    HCOVIPRForceType->SetCache(instance, VI_FORCE_V);
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_SET_ICLAMPS_TASK:
        {
            utl_IRFloatM1DIter cmnIter  (st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Iclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();

                // Get and convert the current range:
                double       irange      = HCOVIPRMeasureIRange->GetCache(instance);
                HCOVI_RANGES irange_enum = hcovi->GetCurrentRange (slot, channel, irange);  
                
                // Get the clamps:
                double clamp_min = *cmnIter;
                double clamp_max = *cmxIter;

                if (HCOVIPRForceType->GetCache(instance) != VI_FORCE_V)
                {
                    // SetClampsI() only valid in VI_FORCE_MODE; just cache new values for now
                    HCOVIPRIClampMin->SetCache(instance, clamp_min);
                    HCOVIPRIClampMax->SetCache(instance, clamp_max);
                }
                else if (!HCOVIPRIClampMin->IsRedundant (instance, clamp_min) 
                         || !HCOVIPRIClampMax->IsRedundant (instance, clamp_max))
                {
                    // Get the force voltage and range:                 
                    double       vrange      = HCOVIPRVForceRange->GetCache(instance);  
                    HCOVI_RANGES vrange_enum = hcovi->GetVoltageRange (vrange);

                    double vforce = HCOVIPRVForce->GetCache(instance);

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    HCOVIPRIClampMin->SetCache(instance, clamp_min);
                    HCOVIPRIClampMax->SetCache(instance, clamp_max);
                    TrimClamps (clamp_max, clamp_min, irange);

                    // Program the HW:
                    hcovi->SetVoltage (slot, channel, vforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum, vrange_enum);
                } // redundant
            } // pin loop
        }
        break;
    }//switch;
    
    // Queue a settling delay:
    if (settling_time != 0)
        delayMgr->QueueSystemDelay (settling_time); 
}


class HCOVI_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force current setup.
// The voltage clamps are tied to the measure voltage range. If a value outside of that
// range is passed, the corresponding clamp will be set to the maximum possible absolute
// value for the range and if a higher range that can accommodate the clamp setting is
// selected later on, the correct clamp value will be set automatically. In other words, the
// driver will always try to accommodate the clamp setting while clamps, ranges and modes
// are being changed, and if it can not, it will use the maximum possible absolute value for the
// current range.
{
public:    
    HCOVI_PR_FORCEI_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEI_SETUP, UTL_PROPERTY_WRITE_ONLY) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool HCOVI_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;

    switch(st.Task)
    {
        case UTL_VI_FORCEI_TASK:
        {
			// Call this to check againt the pin type constraints:
			if (!HCOVIPRIForce->Validate( pins, st.Iforce))
            	return false;
			if (!HCOVIPRIForceRange->Validate( pins, st.Irange))
			        	            	return false;

        } 
        break;

        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
			// Call this to check againt the pin type constraints:
        	if (!HCOVIPRIForce->Validate( pins, st.Iforce))
        	            	return false;
        	if (!HCOVIPRIForceRange->Validate( pins, st.Irange))
        	            	return false;

            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  fvIter (st.Iforce, piter);          
            utl_IRFloatM1DIter  frIter (st.Irange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance    = (*piter).GetInstance();
                double force_value = *fvIter;
                double force_range = *frIter;

                if (fabs(force_value) > fabs(force_range))
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                     "Force current out of range.", 
                                     *piter,          
                                     "Value",           FloatS(force_value),
                                     "Range", FloatS(force_range),
                                     __FILE__, __LINE__);
                    return false;
                }                                    
            }
            
            break;
        }

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:


            if (!HCOVIPRIForce->Validate( pins, st.Iforce))
                return false;
            if (!HCOVIPRIForceRange->Validate( pins, st.Irange))
                return false;
            if (!HCOVIPRVClampMin->Validate( pins, st.Vclampmin))
                return false;
            if (!HCOVIPRVClampMax->Validate( pins, st.Vclampmax))
                return false;

            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  fvIter  (st.Iforce, piter);          
            utl_IRFloatM1DIter  frIter  (st.Irange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance    = (*piter).GetInstance();
                double force_value = *fvIter;
                double force_range = *frIter;

                if (fabs(force_value) > fabs(force_range))
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Force current out of range.", 
                                     *piter,          
                                     "Value", FloatS(force_value),
                                     "Range", FloatS(force_range),
                                     __FILE__, __LINE__);
                    return false;
                }                                    

#if 0
                if (clamp_max - clamp_min < HCOVI_VCLAMP_SEPARATION)  // kjin
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Voltage clamp separation too small.", 
                                     *piter,          
                                     "Value",                FloatS(fabs(clamp_max - clamp_min)),
                                     "Constraint",   FloatS(VI16_VCLAMP_SEPARATION),
                                     __FILE__, __LINE__);
                    return false;
                }                                                        
#endif
            }

        }
        break;

        case UTL_VI_SET_VCLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
           	if (!HCOVIPRVClampMin->Validate( pins, st.Vclampmin))
               return false;
           	if (!HCOVIPRVClampMax->Validate( pins, st.Vclampmax))
           	 return false;
        }
        break;

        default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                             "Unsupported API (VI.Force/ForceI)", 
                             NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false; 
    }
    return true;
}
    
void HCOVI_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that the default compensation bandwidth (high) is used in FI mode - this
// is how it's done in the Cadence legacy wrapper.
// Also the Vclamps are not trimmed up to the Vmeas range.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;

    switch (st.Task)
    {  
        case  UTL_VI_FORCEI_TASK:
        case  UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
            utl_IRFloatM1DIter fvIter (st.Iforce, piter);
            utl_IRFloatM1DIter frIter (st.Irange, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance = (*piter).GetInstance();
                UINT   channel  = (*piter).GetBoardChannel();
                UINT   slot     = (*piter).GetBoardSlot();

                double iforce   = *fvIter;
                double irange   = *frIter;

                // Get the actual irange 
                HCOVI_RANGES irange_enum = hcovi->GetCurrentRange(slot, channel, irange);
            	irange = hcovi->RangeMaximum (irange_enum) * 
    				hcovi->ParallelChannels(slot, channel); 
                
                if ( (HCOVIPRForceType->GetCache(instance) != VI_FORCE_I)
                     || !HCOVIPRIForce->IsRedundant (instance, iforce) 
                     || !HCOVIPRIForceRange->IsRedundant (instance, irange) )
                {
                    // Get the clamps:                
                    double clamp_min = HCOVIPRVClampMin->GetCache(instance);
                    double clamp_max = HCOVIPRVClampMax->GetCache(instance);

                    // Program the HW:
                    hcovi->SetCurrent (slot, channel, iforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum);

					delayMgr->QueueSystemDelay( 1e-6 ); // This is needed otherwise it causes the tester to hang SPR 	137697

                    // the legacy wrapper sets the compensation after FI so we will do it here but we have to make sure
                    // we set it back to the user values before we FV.
             
                    switch(irange_enum)
                    {
                      case HCOVI_RANGE_1A:
                      case HCOVI_RANGE_50MA:
                      case HCOVI_RANGE_5MA:                 
                        hcovi->SetCompensation (slot, channel, 0, 5.0e-6); //gain = 0, time_constant = 5uS;
                      break;
                      case HCOVI_RANGE_500UA:
                      case HCOVI_RANGE_50UA:
                      case HCOVI_RANGE_5UA:
                        hcovi->SetCompensation (slot, channel, 0, 50.0e-6);  //gain = 0, time_constant = 50uS;
                      break;
                    }

                    // Update the cache:
                    // The force and measure current ranges are the same.
                    HCOVIPRIForce->SetCache (instance, iforce);
                    HCOVIPRIForceRange->SetCache (instance, irange);
                    HCOVIPRMeasureIRange->SetCache (instance, irange);   // kjin - is this true? can we change this independently?
                    HCOVIPRForceType->SetCache (instance, VI_FORCE_I);
                                
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:    
        {
            utl_IRFloatM1DIter fvIter   (st.Iforce, piter);
            utl_IRFloatM1DIter frIter   (st.Irange, piter);
            utl_IRFloatM1DIter cmnIter  (st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Vclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();

                double       iforce      = *fvIter;
                double       irange      = *frIter;
                HCOVI_RANGES irange_enum = hcovi->GetCurrentRange (slot, channel, *frIter);  
           		irange = hcovi->RangeMaximum (irange_enum) * 
    				hcovi->ParallelChannels(slot, channel); 
                double       clamp_min = *cmnIter;
                double       clamp_max = *cmxIter;

                if ( (HCOVIPRForceType->GetCache(instance) != VI_FORCE_I)
                     || !HCOVIPRIForce->IsRedundant (instance, iforce) 
                     || !HCOVIPRIForceRange->IsRedundant (instance, irange) 
                     || !HCOVIPRVClampMin->IsRedundant (instance, clamp_min)
                     || !HCOVIPRVClampMax->IsRedundant (instance, clamp_max) )
                {
                    // Program the HW:
                    hcovi->SetCurrent (slot, channel, iforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum);
                               
					delayMgr->QueueSystemDelay( 1e-6 ); // This is needed otherwise it causes the tester to hang SPR 	137697

                    // the legacy wrapper sets the compensation after FI so we will do it here but we have to make sure
                    // we set it back to the user values before we FV.
                    switch(irange_enum)
                    {
                      case HCOVI_RANGE_1A:
                      case HCOVI_RANGE_50MA:
                      case HCOVI_RANGE_5MA:                 
                        hcovi->SetCompensation (slot, channel, 0, 5.0e-6); //gain = 0, time_constant = 5uS;
                      break;
                      case HCOVI_RANGE_500UA:
                      case HCOVI_RANGE_50UA:
                      case HCOVI_RANGE_5UA:
                        hcovi->SetCompensation (slot, channel, 0, 50.0e-6);  //gain = 0, time_constant = 50uS;
                      break;
                    }
                              
                    // Update the cache. 
                    // The force and measure current ranges are the same.
                    HCOVIPRIForce->SetCache (instance, iforce);
                    HCOVIPRIForceRange->SetCache (instance, irange);
                    HCOVIPRMeasureIRange->SetCache (instance, irange);
                    HCOVIPRForceType->SetCache (instance, VI_FORCE_I);
                    HCOVIPRVClampMin->SetCache (instance, clamp_min);
                    HCOVIPRVClampMax->SetCache (instance, clamp_max);
                } // redundant
            } // pin loop
        }
        break;
        
        case UTL_VI_SET_VCLAMPS_TASK:
        {
            utl_IRFloatM1DIter cmnIter  (st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Vclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();

                // Get the clamps:
                double clamp_min = *cmnIter;
                double clamp_max = *cmxIter;

                if (HCOVIPRForceType->GetCache(instance) != VI_FORCE_I)
                {
                    // only valid in FORCE_I mode just cache the clamp values
                    HCOVIPRVClampMin->SetCache(instance, clamp_min);
                    HCOVIPRVClampMax->SetCache(instance, clamp_max);
                }
                else if ( !HCOVIPRVClampMin->IsRedundant (instance, clamp_min) 
                          || !HCOVIPRVClampMax->IsRedundant (instance, clamp_max) )
                {
                    // Get the force current and range:                 
                    double       irange      = HCOVIPRIForceRange->GetCache(instance);
                    HCOVI_RANGES irange_enum = hcovi->GetCurrentRange(slot, channel, irange);  
                    double       iforce      = HCOVIPRIForce->GetCache(instance);

                    // Program the HW:
                    hcovi->SetCurrent (slot, channel, iforce, 
                                       clamp_max, clamp_min, 
                                       irange_enum);

                               
                    // Update the cache:
                    HCOVIPRVClampMin->SetCache(instance, clamp_min);
                    HCOVIPRVClampMax->SetCache(instance, clamp_max);
                } // redundant
            } // pin loop
        }
        break;
    }//switch;
}


#if 0

class HCOVI_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
// If the property constraints are not a function of the setup (e.g. 
// range) the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in
// the property description and the new type of GetConstraints
// method should be implemented. In this scenario the base class
// Validate functions for HW types and pins will pick up the 
// constraints and don't need to be implemented in this class.
//UTL_PROPERTY_CONSTANT_CONSTRAINTS  is default now you specify when there are not constant constraints
{
public:
    HCOVI_PR_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_HCOVI_MAX_CHANNELS,  0.0) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -8.; maxi = 8.; }
};


class HCOVI_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D{
public:
    HCOVI_PR_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_HCOVI_MAX_CHANNELS,   0.0) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -1.; maxi = 1.; }
};
        

                
class HCOVI_PR_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D{
public:
    HCOVI_PR_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_HCOVI_MAX_CHANNELS,  0.0005) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -1.; maxi = 1.; }
};


// Properties.

// The HCOVI_PROPERTY_FLOAT_M1D, HCOVI_PROPERTY_INT_M1D, and HCOVI_PROPERTY_UNSIGNED_M1D classes are 
// used to for properties that are cached "exactly as needed" in the CX driver cache.
// The read functions work off of the CXPropertySet directly.
class HCOVI_PROPERTY_FLOAT_M1D : public UTL_PROPERTY_FLOAT_M1D
{   // Floating point properties where the read updates from the CX cache.
public:
   HCOVI_PROPERTY_FLOAT_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double initialValue)
        : UTL_PROPERTY_FLOAT_M1D(propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, initialValue),
    _min(mini), _max(maxi)
  {}

    void GetConstraints(double &mini, double &maxi) const { mini = _min; maxi = _max; }
    void Read     (const utl_IPinML& pins, FloatM1D& value, const char* cxPropertyName);

private:
  double _min, _max;
};

void HCOVI_PROPERTY_FLOAT_M1D::Read (const utl_IPinML& pins, FloatM1D& value, const char* cxPropertyName)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        double cxValue = hcoviSet.GetProperty (cxPropertyName).GetDoubleValue();
        (*viter) = cxValue;
    }
}

class HCOVI_PROPERTY_INT_M1D : public UTL_PROPERTY_INT_M1D
{   // Integer properties where the read updates from the CX cache.
public:
   HCOVI_PROPERTY_INT_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int mini, int maxi, int initialValue) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, initialValue),
    _min(mini), _max(maxi)
  {}
    void GetConstraints(int &mini, int &maxi) const { mini = _min; maxi = _max; }
    void Read     (const utl_IPinML& pins, IntM1D& value, const char* cxPropertyName);

private:
  int _min, _max;
};

void HCOVI_PROPERTY_INT_M1D::Read (const utl_IPinML& pins, IntM1D& value, const char* cxPropertyName)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        int cxValue = hcoviSet.GetProperty (cxPropertyName).GetIntValue();
        (*viter) = cxValue;
    }
}

class HCOVI_PROPERTY_UNSIGNED_M1D : public UTL_PROPERTY_UNSIGNED_M1D
{   // Integer properties where the read updates from the CX cache.
public:
   HCOVI_PROPERTY_UNSIGNED_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, unsigned int mini, unsigned int maxi, unsigned int initialValue) 
        : UTL_PROPERTY_UNSIGNED_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, initialValue),
    _min(mini), _max(maxi)
  {}
    void GetConstraints(unsigned int &mini, unsigned int &maxi) const { mini = _min; maxi = _max; }
    void Read     (const utl_IPinML& pins, UnsignedM1D& value, const char* cxPropertyName);

private:
  unsigned int _min, _max;
};

void HCOVI_PROPERTY_UNSIGNED_M1D::Read (const utl_IPinML& pins, UnsignedM1D& value, const char* cxPropertyName)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        unsigned int cxValue = hcoviSet.GetProperty (cxPropertyName).GetIntValue();
        *(viter) = cxValue;
    }
}

class ALWAYS_TRUE_BOOL_M1D : public UTL_PROPERTY_BOOL_M1D
{   // Integer properties where the read updates from the CX cache.
public:
    ALWAYS_TRUE_BOOL_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_BOOL_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, TRUE) {}
    void Read     (const utl_IPinML& pins, BoolM1D& value);
};

void ALWAYS_TRUE_BOOL_M1D::Read (const utl_IPinML& pins, BoolM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        *(viter) = TRUE;
    }
}


// Force
class FORCE_TYPE_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    FORCE_TYPE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, UTL::VI_FORCE_V) {}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
    bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
};

static UTL::VI_FORCE_TYPE utlChannelModes [2] =
{   // indexed by ::HCOVI_CHANNEL_MODE
    UTL::VI_FORCE_V,
    UTL::VI_FORCE_I
};

void FORCE_TYPE_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_CHANNEL_MODE mode = (::HCOVI_CHANNEL_MODE) hcoviSet.GetProperty ("Mode").GetIntValue();
        (*viter) = utlChannelModes[mode];
    }
}

bool FORCE_TYPE_M1D::Validate (const utl_IPinML& pins, const IntM1D& value) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        UTL::VI_FORCE_TYPE type = (UTL::VI_FORCE_TYPE) (*viter);
        if (type != UTL::VI_FORCE_V && type != UTL::VI_FORCE_I)
        {
            SITE site    = (*piter).GetSite();
            int pinIndex = (*piter).GetPinIndex();
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Unsupported force type.  Hcovi only supports VI_FORCE_V and VI_FORCE_I.", 
                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
            isValid = false;
        }
    }
    return isValid;
}

class VFORCE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
  VFORCE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    HCOVI_PROPERTY_FLOAT_M1D(propertyId, usageFlags, -16.0, 16.0, 0.0) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Force");}
};

class VRANGE_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    VRANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 16.0) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -16.0; maxi = 16.0; }
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void VRANGE_M1D::Read (const utl_IPinML& pins, FloatM1D& value)
{   // only valid to call with context of execute due to potential type mismatch.
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel = (*piter).GetBoardChannel();
        UINT slot    = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        double cxVoltageRange = hcovi->RangeMaximum ( (::HCOVI_RANGES) hcoviSet.GetProperty ("Range").GetIntValue());
        (*viter) = cxVoltageRange;
    }
}

class IFORCE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    IFORCE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -1.0, 1.0, 0.0) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Force");}
};

class IRANGE_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    IRANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0.0005) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -1.0; maxi = 1.0; }
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void IRANGE_M1D::Read (const utl_IPinML& pins, FloatM1D& value)
{   // only valid to call with context of execute due to potential type mismatch.
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel = (*piter).GetBoardChannel();
        UINT slot    = (*piter).GetBoardSlot();
        double cxVoltageRange = hcovi->RangeMaximum (hcovi->GetCurrentRange(slot, channel, 1.0)); //tbd 
        (*viter) = cxVoltageRange;
    }
}

class ICLAMP_MAX_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    ICLAMP_MAX_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -1.0, 1.0, 0.00005) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Max");}
};

class ICLAMP_MIN_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    ICLAMP_MIN_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -1.0, 1.0, -0.00005) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value)  { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Min");}
};

class ICLAMP_RANGE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    ICLAMP_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, 0.0, 1.0, 0.0005) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Min");}
};

class VCLAMP_MAX_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    VCLAMP_MAX_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -16.0, 16.0, 1.6) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Max");}
};

class VCLAMP_MIN_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    VCLAMP_MIN_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -16.0, 16.0, -1.6) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Min");}
};

class VCLAMP_RANGE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    VCLAMP_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -16.0, 16.0, 16.0) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Clamp Min");}
};


#endif


////////////////////////////////////////////////////////////////////////////////
// end Force 
////////////////////////////////////////////////////////////////////////////////









////////////////////////////////////////////////////////////////////////////////
// begin Measure
////////////////////////////////////////////////////////////////////////////////
class HCOVI_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
    HCOVI_PR_INVALID_MEASURE_VALUE (): 
        UTL_PROPERTY_FLOAT_PM1D ( VI_PR_INVALID_MEASURE_VALUE,
                                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY + 
                                                             UTL_PROPERTY_WITHOUT_VALIDATE),
                                 UTL_HCOVI_MAX_CHANNELS, 
                                 UTL_FAIL_VALUE )
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = -DBL_MAX; 
        maxi =  DBL_MAX;
    }
} *HCOVIPRInvalidMeasureValue;


class HCOVI_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    HCOVI_PR_MEASURE_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> ( VI_PR_MEASURE_TYPE, 
                                                  UTL_PROPERTY_CACHE_ONLY, 
                                                  UTL_HCOVI_MAX_CHANNELS, 
                                                  VI_MEASURE_UNDEFINED ) 
    {
        AddConstraint(VI_MEASURE_I);
        AddConstraint(VI_MEASURE_V);
        AddConstraint(VI_MEASURE_VDIFF);
    }   
} *HCOVIPRMeasureType;


class HCOVI_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
    HCOVI_PR_MEASURE_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> ( VI_PR_MEASURE_MODE, 
                                                       UTL_PROPERTY_CACHE_ONLY, 
                                                      UTL_HCOVI_MAX_CHANNELS, 
                                                       VI_MEASURE_AVERAGE )
    {
        AddConstraint(VI_MEASURE_AVERAGE);
        AddConstraint(VI_MEASURE_SAMPLES);
    }   
} *HCOVIPRMeasureMode;


class HCOVI_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    HCOVI_PR_MEASURE_FILTER_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> ( VI_PR_MEASURE_FILTER_TYPE, 
                                                 UTL_PROPERTY_WRITE_ONLY, 
                                                UTL_HCOVI_MAX_CHANNELS, 
                                                 VI_FILTER_BYPASS) 
    {
    }  

    void Write (const utl_IPinML& pins, const  VIFilterTypeM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating the cache.
        // Only valid option for HCOVI is VI_FILTER_BYPASS
    }

} *HCOVIPRMeasureFilterType;


class HCOVI_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HCOVI_PR_MEASURE_FILTER_FREQUENCY (): 
        UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY, 
                                UTL_PROPERTY_WRITE_ONLY, 
                               UTL_HCOVI_MAX_CHANNELS, 
                                100e6)     // not used in HCOVI, but 'no fault' is produced
    {
    }

    void Write (const utl_IPinML& pins, const  FloatM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating the cache.
        // Filter Frequency is not applicable to HCOVI
    }

} *HCOVIPRMeasureFilterFreq;


class HCOVI_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    HCOVI_PR_MEASURE_METHOD (): 
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD> ( VI_PR_MEASURE_METHOD, 
                                              UTL_PROPERTY_CACHE_ONLY, 
                                              MEASURE_PARALLEL)   
    {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL  );
    }   
} *HCOVIPRMeasureMethod;


class HCOVI_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
  // this property only applicable while in MEASURE_AVERAGE mode
public:
    HCOVI_PR_MEASURE_DELAY (): 
        UTL_PROPERTY_FLOAT_PM1D ( VI_PR_MEASURE_DELAY, 
                                  UTL_PROPERTY_CACHE_ONLY,
                                 UTL_HCOVI_MAX_CHANNELS, 
                                  HCOVI_MEASURE_DELAY_MIN ) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HCOVI_MEASURE_DELAY_MIN;   // 5.04 us
        maxi = HCOVI_MEASURE_DELAY_MAX;   // has to be less than 5.0 mS
    }

} *HCOVIPRMeasureDelay;


// for VI_MEASURE_AVERAGE mode, samples should be limited to 1 - 32768
// it will be checked in HCOVI_PR_MEASURE_SETUP()   kjin
class HCOVI_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HCOVI_PR_MEASURE_SAMPLES (): 
        UTL_PROPERTY_UNSIGNED_PM1D ( VI_PR_MEASURE_SAMPLES, 
                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
                                                                | UTL_PROPERTY_WITHOUT_VALIDATE), 
                                    UTL_HCOVI_MAX_CHANNELS, 
                                     1 ) 
    {
    }

} *HCOVIPRMeasureSamples;


class HCOVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HCOVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT (): 
        UTL_PROPERTY_UNSIGNED_PM1D ( VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, 
                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
                                                                | UTL_PROPERTY_WITHOUT_VALIDATE), 
				     UTL_HCOVI_MAX_CHANNELS, 
                                     1 ) 
    {
    }

} *HCOVIPRMeasureSamplesAverageCount;


class HCOVI_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HCOVI_PR_MEASURE_SETUP (): 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    //bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void StartMeasure           (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure     (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartMeasureDiff       (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    
    // The following attributes carry setup information to the Read properties that
    // execute or finish the last mesurement.
    static bool                 LastMeasureStarted;
    static HCOVI_CHANNEL_MODE   LastMeasureType;  
    
};

bool                HCOVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
HCOVI_CHANNEL_MODE  HCOVI_PR_MEASURE_SETUP::LastMeasureType    = HCOVI_MODE_VOLTAGE;

bool HCOVI_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;

    utl_IRFloatM1DIter  rangeiter    (st.Range, piter);

    switch (st.Task)
    {
        case UTL_VI_MEASURE_START_TASK:
        {
            const VI_MEASURE_TYPE meas_type = st.MeasType;

            if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHCOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hcoviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HCOVIPRMeasureType->SetCache ((*piter).GetInstance(), meas_type);
                }
            }
                        
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;

            if (!hcoviPropertyMgr->ValidateProperty ((meas_type == VI_MEASURE_V) ? 
                        VI_PR_MEASURE_VRANGE: VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   

            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
    
            return true;
        }
        
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
        {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHCOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hcoviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HCOVIPRMeasureType->SetCache ((*piter).GetInstance(), meas_type);
                }
            }
                        
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;
            
            return true;    
        }

        case UTL_VI_MEASURE_START_DIFF_TASK:
        {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHCOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hcoviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HCOVIPRMeasureType->SetCache ((*piter).GetInstance(), meas_type);
                }
            }
                        
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;

            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
        
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   

            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
    
            return true;
        }
    
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
        {
            if (pins.GetNumPins() != st.RefPins.GetNumPins())
            {
                UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                 "The reference pin group must be of the same length as the measure pin group.", 
                                 st.RefPins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
                
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHCOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hcoviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HCOVIPRMeasureType->SetCache ((*piter).GetInstance(), meas_type);
                }
            }
                        
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;
            
            return true;    
        }
    
        case UTL_VI_MEASURE_VRANGE_TASK:
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
            return true;

        case UTL_VI_MEASURE_IRANGE_TASK:
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            return true;
        case UTL_VI_MEASURE_SAMPLES_TASK:
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   
            return true;

        case UTL_VI_MEASURE_DELAY_TASK:
            if (!hcoviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
            return true;

        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        case UTL_VI_MEASURE_FILTER_TASK:
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
            // Defer the VDIFF check for the pins to belong to the same board 
            // until the Write for performance reasons.
            return true;
        
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported measure API",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return false;
}


void HCOVI_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter              pinIter;
    utl_IRUnsignedM1DIter       samplesIter     (st.Samples,  pinIter);
    utl_IRFloatM1DIter          delayIter       (st.Delay,    pinIter);
    utl_IREnumM1DIter           measureModeIter (st.MeasMode, pinIter);
    utl_IRFloatM1DIter          rangeIter       (st.Range,    pinIter);
    VI_MEASURE_TYPE             measureType = st.MeasType;
    HCOVI_CHANNEL_MODE          measureTypeEnum; // HCOVI_MODE_CURRENT, HCOVI_MODE_VOLTAGE
    HCOVI_MEASURE_MODE          triggerMode;     // legacy enum
    int                         triggerLine;     // legacy line num 0 thru 7
    
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {
        int  instance = (*pinIter).GetInstance();
        UINT channel  = (*pinIter).GetBoardChannel();
        UINT slot     = (*pinIter).GetBoardSlot();


        unsigned samples = *samplesIter;
        double   delay   = *delayIter;

	if (!IsSeqRecording())   // need DMDx equivalent, if hcovi it to be used in DMDx testers
	{
        // Check if there is enough space in the FIFO:
        if (hcovi->GetFIFOCount(slot, channel) + samples > HCOVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HCOVI_MAX_SAMPLES - hcovi->GetFIFOCount(slot, channel)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
	    }
        }

        // Update the measure range:
        if (measureType == VI_MEASURE_I) 
        {
            // Update the HW and cache:
            HCOVI_PR_FORCEV_SETUP::SetIRange (slot, channel, instance, *rangeIter);

            double       range     = HCOVIPRMeasureIRange->GetCache(instance);
            HCOVI_RANGES rangeEnum = hcovi->GetCurrentRange (slot, channel, range);

	    if (hcovi->ParallelChannels(slot, channel) > 1) 
	        measureTypeEnum = HCOVI_MODE_PARALLEL_CURRENT;
	    else
	        measureTypeEnum = HCOVI_MODE_CURRENT;

            // Update the shadow:
            hcovi->SetMeasure (slot, channel, measureTypeEnum, rangeEnum);
        }
        else
        {       
            HCOVI_RANGES rangeEnum = hcovi->GetMeasureVoltageRange (*rangeIter); 
            double       range     = hcovi->MVRangeMaximum (rangeEnum); 
       
            measureTypeEnum        = HCOVI_MODE_VOLTAGE;

            // Update the shadow:
            hcovi->SetMeasure (slot, channel, measureTypeEnum, rangeEnum);
            
            // Update the cache:
            HCOVIPRMeasureVRange->SetCache (instance, range);  
        }

        // Determine the trigger mode and line:
        if (HCOVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_ASYNC_TRIGGER;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HCOVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_SYNC;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HCOVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

        // Start the measurement:
        hcovi->MeasureSetup (slot, 
                             channel, 
                             triggerMode, 
                             samples, 
                             delay, 
                             (SYNCBUS_LINE)triggerLine, 
                             false);   
                
        // Update the cache:
        HCOVIPRMeasureSamples->SetCache (instance, samples);
        HCOVIPRMeasureDelay  ->SetCache (instance, delay);                
        HCOVIPRMeasureMode   ->SetCache (instance, *measureModeIter);  // VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES
        HCOVIPRMeasureType   ->SetCache (instance, measureType);       // VI_MEASURE_V, VI_MEASURE_V
    }

    // Save these for the read:
    LastMeasureType = measureTypeEnum;
    LastMeasureStarted = true;
}


void HCOVI_PR_MEASURE_SETUP::StartMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter              pinIter;
    utl_IRUnsignedM1DIter       samplesIter (st.Samples,  pinIter);
    utl_IRFloatM1DIter          delayIter   (st.Delay,    pinIter);
    utl_IREnumM1DIter           modeIter    (st.MeasMode, pinIter);
    utl_IRFloatM1DIter          rangeIter   (st.Range,    pinIter);
    HCOVI_MEASURE_MODE          triggerMode;    // legacy enum
    int                         triggerLine;

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

    for (pinIter = pins.Begin(), rpinIter = ref_pins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {    
        int  instance     = (*pinIter).GetInstance();
        UINT channel      = (*pinIter).GetBoardChannel();
        UINT slot         = (*pinIter).GetBoardSlot();

        UINT ref_channel  = (*rpinIter).GetBoardChannel();
        UINT ref_slot     = (*rpinIter).GetBoardSlot();
                
        // Check if both channels belong to the same slot:
        if (slot != ref_slot)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                             "The reference and measure channels must belong to the same slot.", 
                             *pinIter,          
                             "Measure channel slot",   FloatS(slot),
                             "Reference channel slot", FloatS(ref_slot),
                             __FILE__, __LINE__);
            return;
        }                                    

        unsigned samples = *samplesIter;
        double   delay   = *delayIter;

	if (!IsSeqRecording())   // need DMDx equivalent, if hcovi it to be used in DMDx testers
	{
        // Check if there is enough space in the FIFO:
        if (hcovi->GetFIFOCount(slot, channel) + samples > HCOVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HCOVI_MAX_SAMPLES - hcovi->GetFIFOCount(slot, channel)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
	    }
        }

        // Update the measure range:
        HCOVI_RANGES rangeEnum = hcovi->GetMeasureVoltageRange (*rangeIter); 
        double       range     = hcovi->MVRangeMaximum (rangeEnum); 

        hcovi->SetMeasure (slot, channel, HCOVI_MODE_DIFFERENTIAL, rangeEnum);

        // Determine the trigger mode and line:
        if (HCOVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_ASYNC_TRIGGER;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HCOVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_SYNC;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HCOVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

        // Start the measurement:
        hcovi->MeasureSetup (slot, 
                             channel, 
                             ref_channel, 
                             triggerMode, 
                             samples, 
                             delay, 
                             (SYNCBUS_LINE)triggerLine, 
                             false);
                        
        // Update the cache:
        HCOVIPRMeasureVRange->SetCache (instance, range);  
        HCOVIPRMeasureSamples->SetCache(instance, samples);
        HCOVIPRMeasureDelay->SetCache  (instance, delay);
        HCOVIPRMeasureMode->SetCache   (instance, *modeIter);
        HCOVIPRMeasureType->SetCache   (instance, VI_MEASURE_VDIFF);
    }

    // Save these for the read:
    LastMeasureType = HCOVI_MODE_DIFFERENTIAL;
    LastMeasureStarted = true;
}


void HCOVI_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter          pinIter;
    utl_IREnumM1DIter       modeIter (st.MeasMode, pinIter);
    VI_MEASURE_TYPE         measureType = st.MeasType;
    HCOVI_CHANNEL_MODE      measureTypeEnum; 
    HCOVI_MEASURE_MODE      triggerMode;     // legacy enum
    int                     triggerLine;

    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {
        int  instance = (*pinIter).GetInstance();
        UINT channel  = (*pinIter).GetBoardChannel();
        UINT slot     = (*pinIter).GetBoardSlot();

        unsigned  samples = HCOVIPRMeasureSamples->GetCache (instance);
        double    delay   = HCOVIPRMeasureDelay->GetCache (instance);


	if (!IsSeqRecording())
	{
        // Check if there is enough space in the FIFO:
        if (hcovi->GetFIFOCount(slot, channel) + samples > HCOVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HCOVI_MAX_SAMPLES - hcovi->GetFIFOCount(slot, channel)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
	    }
        }

        // Update the measure range if it's MV. MI is updated by its
        // own task.
        if (measureType == VI_MEASURE_I) 
        {
            // Legacy measure type:
            measureTypeEnum = HCOVI_MODE_CURRENT;

            HCOVI_RANGES range_enum = hcovi->GetCurrentRange (slot, channel, HCOVIPRMeasureIRange->GetCache (instance)); 

            // Update the shadow:
            hcovi->SetMeasure (slot, channel, measureTypeEnum, range_enum);
        }
        else
        {       
            HCOVI_RANGES range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
       
            // Legacy measure type:
            measureTypeEnum = HCOVI_MODE_VOLTAGE;

            // Update the shadow:
            hcovi->SetMeasure (slot, channel, measureTypeEnum, range_enum);
        }

        // Determine the trigger mode and line:
        if (HCOVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_ASYNC_TRIGGER;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HCOVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_SYNC;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HCOVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

        // Start the measurement:
        hcovi->MeasureSetup (slot, 
                             channel, 
                             triggerMode, 
                             samples,
                             delay, 
                             (SYNCBUS_LINE)triggerLine, 
                             false);
                
        // Update the cache:
        HCOVIPRMeasureMode->SetCache (instance, *modeIter);
        HCOVIPRMeasureType->SetCache (instance, measureType);
    }

    // Save these for the read:
    LastMeasureType = measureTypeEnum;
    LastMeasureStarted = true;
}                                          


void HCOVI_PR_MEASURE_SETUP::StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter     pinIter;
    utl_IREnumM1DIter  modeIter (st.MeasMode, pinIter);
    HCOVI_MEASURE_MODE triggerMode;   // legacy enum
    int                triggerLine;

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

    for (pinIter = pins.Begin(), rpinIter = ref_pins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {
        int  instance = (*pinIter).GetInstance();
        UINT channel  = (*pinIter).GetBoardChannel();
        UINT slot     = (*pinIter).GetBoardSlot();
        UINT ref_channel  = (*rpinIter).GetBoardChannel();
        UINT ref_slot     = (*rpinIter).GetBoardSlot();
                
        // Check if both channels belong to the same slot:
        if (slot != ref_slot)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                             "The reference and measure channels must belong to the same slot.", 
                             *pinIter,          
                             "Measure channel slot",   FloatS(slot),
                             "Reference channel slot", FloatS(ref_slot),
                             __FILE__, __LINE__);
            return;
        }                                    

        unsigned  samples = HCOVIPRMeasureSamples->GetCache (instance);
        double    delay   = HCOVIPRMeasureDelay->GetCache (instance);

	if (!IsSeqRecording())
	{
        // Check if there is enough space in the FIFO:
        if (hcovi->GetFIFOCount(slot, channel) + samples > HCOVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HCOVI_MAX_SAMPLES - hcovi->GetFIFOCount(slot, channel)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
	    }
        }

        // Update the measure range:
        HCOVI_RANGES range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
        hcovi->SetMeasure (slot, channel, HCOVI_MODE_DIFFERENTIAL, range_enum);

        // Determine the trigger mode and line:
        if (HCOVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_ASYNC_TRIGGER;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HCOVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HCOVI_SYNC;
            triggerLine = HCOVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HCOVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

        hcovi->MeasureSetup (slot, 
                             channel, 
                             ref_channel, 
                             triggerMode, 
                             samples, 
                             delay, 
                             (SYNCBUS_LINE)triggerLine, 
                             false);
                
        // Update the cache:
        HCOVIPRMeasureMode->SetCache (instance, *modeIter);
        HCOVIPRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
    }

    // Save these for the read:
    LastMeasureType    = HCOVI_MODE_DIFFERENTIAL;
    LastMeasureStarted = true;
}

void HCOVI_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

    switch(st.Task)
    {
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
	    {
		for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); pinIter++)
		{
                    // set to 1; not used in hcovi
		    HCOVIPRMeasureSamplesAverageCount->SetCache((*pinIter).GetInstance(), 1);
		}
	    }
	    break;

        case UTL_VI_MEASURE_VRANGE_TASK:
        {
            // Convert the measure voltage range and save it in the cache:
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter rangeIter (st.Range, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                int          instance  = (*pinIter).GetInstance();
                UINT         slot      = (*pinIter).GetBoardSlot();

                // if specified range exceeds the limit, clip it to it's limits
                double       rangeV    = (fabs(*rangeIter) > HCOVI_MAX_VRANGE) ? HCOVI_MAX_VRANGE 
                                          :(fabs(*rangeIter) < HCOVI_MIN_VRANGE) ? HCOVI_MIN_VRANGE : fabs(*rangeIter);

                HCOVI_RANGES rangeEnum = hcovi->GetMeasureVoltageRange(rangeV);  

                rangeV    = hcovi->MVRangeMaximum (rangeEnum);

                HCOVIPRMeasureVRange->SetCache (instance, rangeV);
            }
        }
        break;

        case UTL_VI_MEASURE_IRANGE_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter rangeIter (st.Range, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                int instance  = (*pinIter).GetInstance();

                HCOVI_PR_FORCEV_SETUP::SetIRange ( (*pinIter).GetBoardSlot(), 
                                                   (*pinIter).GetBoardChannel(), 
                                                   (*pinIter).GetInstance(), 
                                                   *rangeIter);
            }
        }
        break;

        case UTL_VI_MEASURE_SAMPLES_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRUnsignedM1DIter samplesIter (st.Samples, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureSamples->SetCache ((*pinIter).GetInstance(), *samplesIter);
            }
        }
        break;

        case UTL_VI_MEASURE_DELAY_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter delayIter (st.Delay, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureDelay->SetCache ((*pinIter).GetInstance(), *delayIter);
            }
        }
        break;

        case UTL_VI_MEASURE_VAVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureType->SetCache ((*pinIter).GetInstance(), VI_MEASURE_V);
                HCOVIPRMeasureMode->SetCache ((*pinIter).GetInstance(), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType    = HCOVI_MODE_VOLTAGE;
            LastMeasureStarted = false;
        }
        break;

        case UTL_VI_MEASURE_VSAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureType->SetCache ((*pinIter).GetInstance(), VI_MEASURE_V);
                HCOVIPRMeasureMode->SetCache ((*pinIter).GetInstance(), VI_MEASURE_SAMPLES);
            }    
            LastMeasureType = HCOVI_MODE_VOLTAGE;
            LastMeasureStarted = false;
        }
        break;
                
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureType->SetCache((*pinIter).GetInstance(), VI_MEASURE_VDIFF);
                HCOVIPRMeasureMode->SetCache((*pinIter).GetInstance(), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType    = HCOVI_MODE_DIFFERENTIAL;
            LastMeasureStarted = false;
        }
        break;

        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
          utl_IPinMLIter pinIter;
          for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
          {
              HCOVIPRMeasureType->SetCache ((*pinIter).GetInstance(), VI_MEASURE_VDIFF);
              HCOVIPRMeasureMode->SetCache ((*pinIter).GetInstance(), VI_MEASURE_SAMPLES);
          }    
          LastMeasureType    = HCOVI_MODE_DIFFERENTIAL;
          LastMeasureStarted = false;
        }
        break;

        case UTL_VI_MEASURE_IAVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureType->SetCache ((*pinIter).GetInstance(), VI_MEASURE_I);
                HCOVIPRMeasureMode->SetCache ((*pinIter).GetInstance(), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType    = HCOVI_MODE_CURRENT;
            LastMeasureStarted = false;
        }
        break;

        case UTL_VI_MEASURE_ISAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HCOVIPRMeasureType->SetCache ((*pinIter).GetInstance(), VI_MEASURE_I);
                HCOVIPRMeasureMode->SetCache ((*pinIter).GetInstance(), VI_MEASURE_SAMPLES);
            }    
            LastMeasureType    = HCOVI_MODE_CURRENT;
            LastMeasureStarted = false;
        }
        break;

        case UTL_VI_MEASURE_START_TASK:
            StartMeasure (pins, st);
            break;

        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            StartAtomicMeasure (pins, st);
            break;

        case UTL_VI_MEASURE_START_DIFF_TASK:
            StartMeasureDiff (pins, st);
            break;

        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
            StartAtomicMeasureDiff (pins, st);
            break;
    }
}



class HCOVI_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    HCOVI_PR_MEASURE_INITIALIZE ():
        UTL_PROPERTY_INT_PINML (VI_PR_MEASURE_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter pinIter;
        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            int  instance = (*pinIter).GetInstance();
            UINT channel  = (*pinIter).GetBoardChannel();
            UINT slot     = (*pinIter).GetBoardSlot();
            
            // Update the measure range and the cache:
            //            HCOVI_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, HCOVI_MAX_CURRENT);
            HCOVIPRMeasureIRange->SetCache  (instance, HCOVI_MAX_IRANGE);
            HCOVIPRMeasureVRange->SetCache  (instance, HCOVI_MAX_VRANGE);
            HCOVIPRMeasureSamples->SetCache (instance, 1);
            HCOVIPRMeasureDelay->SetCache   (instance, HCOVI_MEASURE_DELAY_MIN);
            HCOVIPRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE);
        }

        HCOVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
        HCOVI_PR_MEASURE_SETUP::LastMeasureType    = HCOVI_MODE_VOLTAGE;
    }
};


class HCOVI_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
    HCOVI_PR_MEASURE_CLEAR (): 
        UTL_PROPERTY_INT_PINML (VI_PR_MEASURE_CLEAR, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        // Use this array to skip the clearing of duplicate slots.
        bool slot_cleared [OEM_TOTAL_SLOTS];
        bzero (slot_cleared, sizeof(slot_cleared));

        utl_IPinMLIter pinIter;
        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            UINT slot = (*pinIter).GetBoardSlot();
            
            if ( ! slot_cleared[slot] )
            {
	        hcovi->ResetFIFO(slot);
		slot_cleared[slot] = true;
            }
        }
    }
};


class HCOVI_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HCOVI_PR_READ_MEASURE_COUNT (): 
        UTL_PROPERTY_UNSIGNED_PM1D (VI_PR_READ_MEASURE_COUNT, 
                                    UTL_PROPERTY_WITHOUT_CACHE, 
                                   UTL_HCOVI_MAX_CHANNELS, 
                                    0)  
    {
    }

    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
    {
        // The legacy function returns the same fifo count for all channels
        // of the board, i.e. the channel argument is ignored.
        utl_IPinMLIter pinIter;
        utl_IRWUnsignedM1DIter valueIter (value, pinIter);
        for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
        {
            *valueIter = hcovi->GetFIFOCount ((*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel());
        }
    }
};


class HCOVI_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D   
{
public:
    HCOVI_PR_READ_MEASURE_AVERAGE (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_READ_MEASURE_AVERAGE, 
                                 UTL_PROPERTY_READ_ONLY,
                                UTL_HCOVI_MAX_CHANNELS, 
                                 0) 
    {
    } 

    void Read                           (const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement         (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM1D& value);
} *HCOVIPRReadMeasureAverage;    

void HCOVI_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
// This function covers the following cases:
// 1. A parallel measurement has been started. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
    if (HCOVI_PR_MEASURE_SETUP::LastMeasureStarted)
    {
        ReadStartedMeasurement (pins, value);
    }
    else if (HCOVIPRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if (HCOVI_PR_MEASURE_SETUP::LastMeasureType == HCOVI_MODE_DIFFERENTIAL)
                MeasureDifferentialSerial (pins, value);
        else    
                MeasureNonDifferentialSerial (pins, value);
    }    
    else // parallel
    {
        if (HCOVI_PR_MEASURE_SETUP::LastMeasureType == HCOVI_MODE_DIFFERENTIAL)
                MeasureDifferentialParallel (pins, value);
        else    
                MeasureNonDifferentialParallel (pins, value);
    }        
}


void HCOVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter (value, pinIter);          

    double timeout = HCOVIPRTimeout->GetCache();

    for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
    {
        int  instance = (*pinIter).GetInstance();
        UINT slot     = (*pinIter).GetBoardSlot();
        UINT channel  = (*pinIter).GetBoardChannel();

        UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
        double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);

        // Wait for the measurement to finish. This will not work well
        // if the user makes a new measurement before the results of
        // the previous one have been read or cleared. It's a minor hole
        // and it's not worth the effort to plug it.
        STISTATUS status = hcovi->WaitForFifoCount (slot, samples, timeout);

        // Read the result:
        int fifoCount = hcovi->GetFIFOCount (slot, channel);
        int readCount = (samples <= fifoCount) 
                        ? samples : (fifoCount > 0) ? fifoCount: 0;
        double result = (status == STISTATUS_OK && readCount > 0) 
                        ? hcovi->ReadMeasuredAverage (slot, readCount): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }
}


void HCOVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter        pinIter;
    utl_IRWFloatM1DIter   valueIter (value, pinIter);          
    double                timeout = HCOVIPRTimeout->GetCache();

    // Ref pins and iterator:
    utl_IPinMLIter        rpinIter;
    utl_IPinML            ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    for (pinIter = pins.Begin(), rpinIter = ref_pins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {    
        int  instance = (*pinIter).GetInstance();
        UINT channel  = (*pinIter).GetBoardChannel();
        UINT slot     = (*pinIter).GetBoardSlot();

        UINT ref_channel  = (*rpinIter).GetBoardChannel();
        UINT ref_slot     = (*rpinIter).GetBoardSlot();

        // Check if both channels belong to the same slot:
        if (slot != ref_slot)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                             "The reference and measure channels must belong to the same slot.", 
                             *pinIter,          
                             "Measure channel slot",   FloatS(slot),
                             "Reference channel slot", FloatS(ref_slot),
                             __FILE__, __LINE__);
            return;
        }                                    

        // Get settings:   
        UINT          samples       = HCOVIPRMeasureSamples->GetCache(instance);
        double        delay         = HCOVIPRMeasureDelay->GetCache(instance);
        double        invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);
        HCOVI_RANGES  range_enum    = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache(instance)); 
    
        // Start the measure:
        hcovi->SetMeasure   (slot, channel, HCOVI_MODE_DIFFERENTIAL, range_enum);
        hcovi->MeasureSetup (slot, channel, ref_channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

        // Wait for the measurement to finish:
        STISTATUS status = hcovi->WaitForMeasure (slot, timeout);

        // Read the result:
        int fifoCount = hcovi->GetFIFOCount (slot, channel);
        int readCount = (samples <= fifoCount) 
                        ? samples : (fifoCount > 0) ? fifoCount: 0;
        double result = (status == STISTATUS_OK && readCount > 0) 
                        ? hcovi->ReadMeasuredAverage (slot, readCount): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }    
}


void HCOVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter      pinIter;
    utl_IRWFloatM1DIter valueIter (value, pinIter);          
    double              timeout = HCOVIPRTimeout->GetCache();
                
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {    
        int  instance = (*pinIter).GetInstance();
        UINT channel  = (*pinIter).GetBoardChannel();
        UINT slot     = (*pinIter).GetBoardSlot();
    
        // Get settings:   
        UINT   samples         = HCOVIPRMeasureSamples->GetCache(instance);
        double delay           = HCOVIPRMeasureDelay->GetCache(instance);
        double invalid_value   = HCOVIPRInvalidMeasureValue->GetCache (instance);

	HCOVI_CHANNEL_MODE   channelMode = HCOVI_PR_MEASURE_SETUP::LastMeasureType;  
	HCOVI_RANGES         range_enum;
    
	if (channelMode == HCOVI_MODE_CURRENT) 
	{
	    int num_channels = hcovi->ParallelChannels(slot, channel);
	    range_enum = hcovi->GetCurrentRange ((double)(HCOVIPRMeasureIRange->GetCache(instance)) / (double)num_channels);
	    if (num_channels>1) channelMode = HCOVI_MODE_PARALLEL_CURRENT;
	}
	else
	{
	    range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
	}

        // Start the measure:
        hcovi->SetMeasure   (slot, channel, channelMode, range_enum);
        hcovi->MeasureSetup (slot, channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

        // Wait for the measurement to finish:
        STISTATUS status = hcovi->WaitForMeasure (slot, timeout);

        // Read the result:
        int    fifoCount = hcovi->GetFIFOCount (slot, channel);
        int    readCount = (samples <= fifoCount) 
                           ? samples : (fifoCount > 0) ? fifoCount: 0;
        double result    = (status == STISTATUS_OK && readCount > 0) 
                           ? hcovi->ReadMeasuredAverage (slot, readCount): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }
}


void HCOVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in parallel mode
{
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, 
                                             UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), 
                                             slot_array, 
                                             value);
     
    // Check if there are pairs of channels that belong to different slots:
    if (slot_count < 0)
    {
        UTL_ReportError (UTL_ERR_INVALID_PIN,
                         "The reference and measure channels must belong to the same slot.", 
                         HWTypeHCOVI, UTL_VOID, __FILE__, __LINE__);
        return;
    }                                    

    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = HCOVIPRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr =  &(slot_array[slot_index]->SerialChannels[group_index]);
                int                    instance          = channel_data_ptr->Instance;
                UINT                   channel           = channel_data_ptr->Channel;
                UINT                   slot              = slot_array[slot_index]->Slot;
                UINT                   ref_channel       = channel_data_ptr->RefChannel;
                
                // Get settings:   
                UINT         samples    = HCOVIPRMeasureSamples->GetCache(instance);
                double       delay      = HCOVIPRMeasureDelay->GetCache(instance);
                HCOVI_RANGES range_enum = hcovi->GetMeasureVoltageRange(HCOVIPRMeasureVRange->GetCache(instance)); 
                
                // Start the measure:
                hcovi->SetMeasure (slot, channel, HCOVI_MODE_DIFFERENTIAL, range_enum);
                hcovi->MeasureSetup (slot, channel, ref_channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);
                int                    instance          = channel_data_ptr->Instance;
                UINT                   channel           = channel_data_ptr->Channel;
                UINT                   slot              = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
                double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = hcovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int    fifo_count = hcovi->GetFIFOCount (slot, channel);
                int    read_count = (samples <= fifo_count) 
                                    ? samples : (fifo_count > 0) ? fifo_count: 0;
                double result     = (status == STISTATUS_OK && read_count > 0) 
                                    ? hcovi->ReadMeasuredAverage (slot, read_count): invalid_value;
                
                // Check for unlikely fallout because of bad HW:   
                if (result == INVALID_FLOAT) result = invalid_value;
                
                // Save it in the destination and the cache for GDT:
                *(channel_data_ptr->ResultPtr) = result;    
                SetCache (instance, result);
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            {
                remaining_slot_count--; // This slot is done
            }
        }
    }    
}


void HCOVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in parallel mode
{
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, slot_array, value);
     
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = HCOVIPRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);
                int                    instance          = channel_data_ptr->Instance;
                UINT                   channel           = channel_data_ptr->Channel;
                UINT                   slot              = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT         samples     = HCOVIPRMeasureSamples->GetCache(instance);
                double       delay       = HCOVIPRMeasureDelay->GetCache(instance);

		HCOVI_CHANNEL_MODE   channelMode = HCOVI_PR_MEASURE_SETUP::LastMeasureType;  
                HCOVI_RANGES         range_enum;
                
		if (channelMode == HCOVI_MODE_CURRENT) 
		{
		    int num_channels = hcovi->ParallelChannels(slot, channel);
		    range_enum = hcovi->GetCurrentRange ((double)(HCOVIPRMeasureIRange->GetCache(instance)) / (double)num_channels);
		    if (num_channels>1) channelMode = HCOVI_MODE_PARALLEL_CURRENT;
		}
		else
		{
		    range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
		}
                
                // Start the measure:
                hcovi->SetMeasure   (slot, channel, channelMode, range_enum);
                hcovi->MeasureSetup (slot, channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);
                int                    instance          = channel_data_ptr->Instance;
                UINT                   channel           = channel_data_ptr->Channel;
                UINT                   slot              = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
                double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = hcovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int    fifo_count = hcovi->GetFIFOCount (slot, channel);
                int    read_count = (samples <= fifo_count) 
                                    ? samples : (fifo_count > 0) ? fifo_count: 0;
                double result     = (status == STISTATUS_OK && read_count > 0) 
                                    ? hcovi->ReadMeasuredAverage (slot, read_count): invalid_value;
                
                // Check for unlikely fallout because of bad HW:   
                if (result == INVALID_FLOAT) result = invalid_value;
                
                // Save it in the destination and the cache for GDT:
                *(channel_data_ptr->ResultPtr) = result;    
                SetCache (instance, result);
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            {
                remaining_slot_count--; // This slot is done
            }
        }
    }
}



class HCOVI_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D   
{
public:

    HCOVI_PR_READ_MEASURE_SAMPLES (): 
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, UTL_PROPERTY_READ_ONLY) 
    {
    } 

    void Read                           (const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasure             (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM2D& value);
};    

void HCOVI_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
// This function covers the following cases:
// 1. A parallel triggered measurement has been armed. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
    if (HCOVI_PR_MEASURE_SETUP::LastMeasureStarted)
    {
        ReadStartedMeasure (pins, value);
    }
    else if (HCOVIPRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if (HCOVI_PR_MEASURE_SETUP::LastMeasureType == HCOVI_MODE_DIFFERENTIAL)
            MeasureDifferentialSerial (pins, value);
        else    
            MeasureNonDifferentialSerial (pins, value);
    }    
    else // parallel
    {
        if (HCOVI_PR_MEASURE_SETUP::LastMeasureType == HCOVI_MODE_DIFFERENTIAL)
            MeasureDifferentialParallel (pins, value);
        else    
            MeasureNonDifferentialParallel (pins, value);
    }        
}


void HCOVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int value_dim = value.GetSize(1);

    double timeout = HCOVIPRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);

        // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int         instance = (*piter).GetInstance();
            UINT        slot     = (*piter).GetBoardSlot();
            int         channel  = (*piter).GetBoardChannel();
            double      *dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
            double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);

            // Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
            hcovi->WaitForFifoCount (slot, samples, timeout);
            
            // Read the result:
            int fifo_count = hcovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) 
                             ? samples : (fifo_count > 0) ? fifo_count: 0;
            if (read_count > value_dim)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *piter,          
                                 "Array size",                  FloatS(value_dim),
                                 "Collected samples",   FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
            }    
            if (read_count > 0)
                hcovi->ReadMeasured (slot, dest, read_count);

            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
                *ptr++ = invalid_value;
        }
    }    
}

void HCOVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter pinIter;
    double         *stptr, *spptr;
    int            value_dim = value.GetSize(1);
    double timeout = HCOVIPRTimeout->GetCache();

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML     ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);

        // Measure the channels for the current site:
        for (pinIter = pins.Begin(*siter), rpinIter = ref_pins.Begin(*siter); 
             !pinIter.End(); 
             pinIter++, rpinIter++)
          {    
            int         instance    = (*pinIter).GetInstance();
            UINT        channel     = (*pinIter).GetBoardChannel();
            UINT        slot        = (*pinIter).GetBoardSlot();
            UINT        ref_channel = (*rpinIter).GetBoardChannel();
            UINT        ref_slot    = (*rpinIter).GetBoardSlot();
            double      *dest       = stptr + value_dim * (*pinIter).GetPinIndex();

            // Check if both channels belong to the same slot:
            if (slot != ref_slot)
            {
                UTL_ReportError (UTL_ERR_INVALID_PIN,
                                 "The reference and measure channels must belong to the same slot.", 
                                 *pinIter,          
                                 "Measure channel slot",   FloatS(slot),
                                 "Reference channel slot", FloatS(ref_slot),
                                 __FILE__, __LINE__);
                return;
            }                                    

            // Get settings:   
            UINT         samples       = HCOVIPRMeasureSamples->GetCache(instance);
            double       delay         = HCOVIPRMeasureDelay->GetCache(instance);
            double       invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);
            HCOVI_RANGES range_enum    = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache(instance)); 
        
            // Start the measure:
            hcovi->SetMeasure   (slot, channel, HCOVI_MODE_DIFFERENTIAL, range_enum);
            hcovi->MeasureSetup (slot, channel, ref_channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

            // Wait for the measurement to finish:
            STISTATUS status = hcovi->WaitForMeasure (slot, timeout);

            // Read the result:
            int fifo_count = hcovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) 
                             ? samples : (fifo_count > 0) ? fifo_count: 0;
            if (read_count > value_dim)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *pinIter,          
                                 "Array size",                  FloatS(value_dim),
                                 "Collected samples",   FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
            }    

            if (read_count > 0)
                hcovi->ReadMeasured (slot, dest, read_count);

            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
                *ptr++ = invalid_value;
        }    
    }    
}   

void HCOVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter pinIter;
    double *stptr, *spptr;
    int value_dim  = value.GetSize(1);
    double timeout = HCOVIPRTimeout->GetCache();
                
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);

        // Read the channels for the current site:
        for (pinIter = pins.Begin(*siter); !pinIter.End(); pinIter++)
        {    
            int         instance = (*pinIter).GetInstance();
            UINT        channel  = (*pinIter).GetBoardChannel();
            UINT        slot     = (*pinIter).GetBoardSlot();
            double      *dest    = stptr + value_dim * (*pinIter).GetPinIndex();
            
            // Get settings:   
            UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
            double delay         = HCOVIPRMeasureDelay->GetCache(instance);
            double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);

	    HCOVI_CHANNEL_MODE   channelMode = HCOVI_PR_MEASURE_SETUP::LastMeasureType;  
	    HCOVI_RANGES         range_enum;
            
	    if (channelMode == HCOVI_MODE_CURRENT) 
	    {
	        int num_channels = hcovi->ParallelChannels(slot, channel);
		range_enum = hcovi->GetCurrentRange ((double)(HCOVIPRMeasureIRange->GetCache(instance)) / (double)num_channels);
		if (num_channels>1) channelMode = HCOVI_MODE_PARALLEL_CURRENT;
	    }
	    else
	    {
	        range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
	    }

            // Start the measure:
            hcovi->SetMeasure   (slot, channel, channelMode, range_enum);
            hcovi->MeasureSetup (slot, channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            
            // Wait for the measurement to finish:
            STISTATUS status = hcovi->WaitForMeasure (slot, timeout);
            
            // Read the result:
            int fifo_count = hcovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) 
                             ? samples : (fifo_count > 0) ? fifo_count: 0;
            if (read_count > value_dim)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *pinIter,          
                                 "Array size",                  FloatS(value_dim),
                                 "Collected samples",   FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
            }    
            if (read_count > 0)
                hcovi->ReadMeasured (slot, dest, read_count);
            
            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
              *ptr++ = invalid_value;
        }
    }    
}        

void HCOVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in parallel mode
{
    int value_dim = value.GetSize(1);

    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, 
                                             UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), 
                                             slot_array, 
                                             value);
     
    // Check if there are pairs of channels that belong to different slots:
    if (slot_count < 0)
    {
        UTL_ReportError (UTL_ERR_INVALID_PIN,
                         "The reference and measure channels must belong to the same slot.", 
                         HWTypeHCOVI, UTL_VOID, __FILE__, __LINE__);
        return;
    }                                    

    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = HCOVIPRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);

                int    instance     = channel_data_ptr->Instance;
                UINT   channel      = channel_data_ptr->Channel;
                UINT   slot         = slot_array[slot_index]->Slot;
                UINT   ref_channel  = channel_data_ptr->RefChannel;

                // Get settings:   
                UINT         samples    = HCOVIPRMeasureSamples->GetCache(instance);
                double       delay      = HCOVIPRMeasureDelay->GetCache(instance);
                HCOVI_RANGES range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache(instance)); 
    
                // Start the measure:
                hcovi->SetMeasure   (slot, channel, HCOVI_MODE_DIFFERENTIAL, range_enum);
                hcovi->MeasureSetup (slot, channel, ref_channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {     
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);

                int     instance = channel_data_ptr->Instance;
                UINT    channel  = channel_data_ptr->Channel;
                UINT    slot     = slot_array[slot_index]->Slot;
                double  *dest    = channel_data_ptr->ResultPtr;

                // Get settings: 
                UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
                double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);

                // Wait for the measurement to finish:
                STISTATUS status = hcovi->WaitForMeasure (slot, timeout);

                // Read the result:
                int fifo_count = hcovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) 
                                 ? samples : (fifo_count > 0) ? fifo_count: 0;
                if (read_count > value_dim)
                {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                     "The array size is insufficient to store the collected samples.", 
                                     HWTypeHCOVI,          
                                     "Array size",                      FloatS(value_dim),
                                     "Collected samples",       FloatS(read_count),
                                     __FILE__, __LINE__);
                    return;
                }    
                if (read_count > 0)
                    hcovi->ReadMeasured (slot, dest, read_count);

                // Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while (ptr < endptr) 
                        *ptr++ = invalid_value;
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            {
                remaining_slot_count--; // This slot is done
            }
        }
    }    
}

void HCOVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in parallel mode
{
    int value_dim = value.GetSize(1);

    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, slot_array, value);
     
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = HCOVIPRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);

                int  instance           = channel_data_ptr->Instance;
                UINT channel            = channel_data_ptr->Channel;
                UINT slot               = slot_array[slot_index]->Slot;
    
                // Get settings:   
                UINT          samples    = HCOVIPRMeasureSamples->GetCache(instance);
                double        delay      = HCOVIPRMeasureDelay->GetCache(instance);

		HCOVI_CHANNEL_MODE   channelMode = HCOVI_PR_MEASURE_SETUP::LastMeasureType;  
                HCOVI_RANGES         range_enum;
    
		if (channelMode == HCOVI_MODE_CURRENT) 
		{
		    int num_channels = hcovi->ParallelChannels(slot, channel);
		    range_enum = hcovi->GetCurrentRange ((double)(HCOVIPRMeasureIRange->GetCache(instance)) / (double)num_channels);
		    if (num_channels>1) channelMode = HCOVI_MODE_PARALLEL_CURRENT;
		}
		else
		{
		    range_enum = hcovi->GetMeasureVoltageRange (HCOVIPRMeasureVRange->GetCache (instance)); 
		}
    
                // Start the measure:
                hcovi->SetMeasure   (slot, channel, channelMode, range_enum);
                hcovi->MeasureSetup (slot, channel, HCOVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slot_index = 0; slot_index < slot_count; slot_index++)
        {
            if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = &(slot_array[slot_index]->SerialChannels[group_index]);

                int     instance        = channel_data_ptr->Instance;
                UINT    channel         = channel_data_ptr->Channel;
                UINT    slot            = slot_array[slot_index]->Slot;
                double  *dest           = channel_data_ptr->ResultPtr;

                // Get settings:   
                UINT   samples       = HCOVIPRMeasureSamples->GetCache(instance);
                double invalid_value = HCOVIPRInvalidMeasureValue->GetCache (instance);

                // Wait for the measurement to finish:
                STISTATUS status = hcovi->WaitForMeasure (slot, timeout);

                // Read the result:
                int fifo_count = hcovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) 
                                 ? samples : (fifo_count > 0) ? fifo_count: 0;
                if (read_count > value_dim)
                {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                     "The array size is insufficient to store the collected samples.", 
                                     HWTypeHCOVI,          
                                     "Array size",                      FloatS(value_dim),
                                     "Collected samples",       FloatS(read_count),
                                     __FILE__, __LINE__);
                    return;
                }    
                if (read_count > 0)
                    hcovi->ReadMeasured (slot, dest, read_count);

                // Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while (ptr < endptr) 
                        *ptr++ = invalid_value;
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            {    
                remaining_slot_count--; // This slot is done
            }
        }
    }
}        


#if 0

class CLEAR_FIFO_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    CLEAR_FIFO_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0) {}
    void Read  (const utl_IPinML& pins,       IntM1D& value);
    void Write (const utl_IPinML& pins, const IntM1D& value);
};

void CLEAR_FIFO_M1D::Write (const utl_IPinML& pins, const IntM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        ClearMeasurementsBySlots[slot] = (*viter);
    }
}

void CLEAR_FIFO_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        (*viter) = ClearMeasurementsBySlots[slot];
    }
}

class MEASURE_TYPE_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    MEASURE_TYPE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, UTL::VI_MEASURE_V) {}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
    void Write    (const utl_IPinML& pins, const IntM1D& value);
    bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
private:
    bool ValidateReferencePins   (const utl_IPinML& pins, const IntM1D& value) const;
    bool ValidateNoReferencePins (const utl_IPinML& pins, const IntM1D& value) const;
};

static ::HCOVI_CHANNEL_MODE measureTypes [3] =
{   // indexed by UTL::VI_MEASURE_TYPE
    ::HCOVI_MODE_CURRENT,
    ::HCOVI_MODE_VOLTAGE,
    ::HCOVI_MODE_DIFFERENTIAL
};

static ::HCOVI_MEASURE_MODE measureTriggers [3] =
{   // indexed by UTL::VI_TRIGGER_MODE
    ::HCOVI_INTERNAL,
    ::HCOVI_ASYNC_TRIGGER,
    ::HCOVI_SYNC
};

static ::SYNCBUS_LINE TranslateSyncRef (const char* syncRef)
{
    ::SYNCBUS_LINE line = SYNCBUS_LINE_1;
    if (strlen (syncRef) > 0)
        line = SYNCBUS_LINE_1;
    return line;
}

void MEASURE_TYPE_M1D::Write (const utl_IPinML& pins, const IntM1D& typeM1D)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    utl_IPinMLIter piter;
    utl_IPinMLIter piterRef;
    VITriggerModeM1D triggerModeM1D (pins.GetNumPins());
    UnsignedM1D      samplesM1D     (pins.GetNumPins());
    FloatM1D         MVRangeM1D     (pins.GetNumPins());
//    FloatM1D         MIRangeM1D     (pins.GetNumPins());  // CX hcovi does not use measure current range.
    FloatM1D         periodM1D      (pins.GetNumPins());
    StringM1D        syncRefM1D     (pins.GetNumPins());
    PinML            refPins;
    utl_IPinML       iRefPins;
    FloatS  timeoutS;
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_M1D,  pins, (IntM1D&) triggerModeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES_M1D,  pins, samplesM1D);
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_PERIOD_M1D,   pins, periodM1D);
    hcoviPropertyManager->GetProperty(VI_PR_VMEASURE_RANGE_M1D,   pins, MVRangeM1D);
//    hcoviPropertyManager->GetProperty(VI_PR_IMEASURE_RANGE_M1D,   pins, MIRangeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_SYNC_REF_M1D,         pins, syncRefM1D);
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_REFERENCE_PINS,     refPins);
    hcoviPropertyManager->GetProperty(VI_PR_TIMEOUT_S,                  timeoutS);
    utl_IRIntM1DIter    viterTypeM1D        (typeM1D,       piter);
    utl_IREnumM1DIter   viterTriggerModeM1D (triggerModeM1D,piter);
    utl_IRUnsignedM1DIter viterSamplesM1D   (samplesM1D,    piter);
    utl_IRFloatM1DIter  viterPeriodM1D      (periodM1D,     piter);
    utl_IRFloatM1DIter  viterMVRangeM1D     (MVRangeM1D,    piter);
//    utl_IRFloatM1DIter  viterMIRangeM1D     (MIRangeM1D,    piter);
    if (typeM1D == VI_MEASURE_VDIFF)
        iRefPins = UTL_GetInternalPinML (refPins);
    else
        iRefPins = pins;
    double timeout = timeoutS;

    for (piter = pins.Begin(), piterRef = iRefPins.Begin() ; !piter.End() ; piter++, piterRef++)
    {
        UINT slot       = (*piter).GetBoardSlot();
        UINT channel    = (*piter).GetBoardChannel();
        ::HCOVI_CHANNEL_MODE measureType = measureTypes    [(*viterTypeM1D)];
        ::HCOVI_MEASURE_MODE triggerMode = measureTriggers [(*viterTriggerModeM1D)];
        UINT samples    = (*viterSamplesM1D);
        double period   = (*viterPeriodM1D);
        ::HCOVI_RANGES measureVoltageRange = hcovi->GetMeasureVoltageRange((*viterMVRangeM1D));
        ::SYNCBUS_LINE line = TranslateSyncRef (syncRefM1D  [(*piter).GetSite()][(*piter).GetPinIndex()]);
        UINT channelRef = (*piterRef).GetBoardChannel();
        STISTATUS status = STISTATUS_OK;
        if (hcovi)
        {
            if (! ClearMeasurementsBySlots[slot])   // Wait for preceding serial measurement to complete.
            {
                status = hcovi->WaitForMeasure (slot, timeout);
//                status = hcovi->WaitForFifoCount (slot, samples, timeout);
                if (UTL_DRV_TRACE)
                    printf("%d = hcovi->WaitForMeasure (%d, %lf);\n", status, slot, timeout);
    //                printf("%d = hcovi->WaitForFifoCount (%d, %d, %lf);\n", status, slot, samples, timeout);
            }
            if (status == STISTATUS_ERROR)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Timeout on multisite/pin serial measurement, succeeding serial measurements skipped.", 
                                (*piter), timeoutS, __FILE__, __LINE__);
                ClearMeasurementsBySlots[slot] = 1;
            }
            else
            {
                hcovi->SetMeasure (slot, channel, measureType, measureVoltageRange);
                if (measureType == ::HCOVI_MODE_DIFFERENTIAL)
                    hcovi->MeasureSetup (slot, channel, channelRef, triggerMode, samples, period, line, ClearMeasurementsBySlots[slot]);
                else
                    hcovi->MeasureSetup (slot, channel, measureType, triggerMode, samples, period, line, ClearMeasurementsBySlots[slot]);
                if (UTL_DRV_TRACE)
                {
                    HcoviPropertySet emptySet;
                    char typeString [32];
                    emptySet.GetProperty("Mode").GetItemText (typeString, measureType);
                    char rangeString [32];
                    emptySet.GetProperty("Range").GetItemText (rangeString, measureVoltageRange);
                    char triggerString [32];
                    emptySet.GetProperty("Measure Trigger").GetItemText (triggerString, triggerMode);
                    printf ("hcovi->SetMeasure (%d, %d, %s, %s);\n", slot, channel, typeString, rangeString);
                    if (measureType == ::HCOVI_MODE_DIFFERENTIAL)
                        printf("hcovi->MeasureSetup (%d, %d, %d, %s, %d, %lf, %s, %d);\n", slot, channel, channelRef, triggerString, samples, period, "SYNCBUS_LINE_1", ClearMeasurementsBySlots[slot]);
                    else
                        printf("hcovi->MeasureSetup (%d, %d, %s, %s, %d, %lf, %s, %d);\n", slot, channel, typeString, triggerString, samples, period, "SYNCBUS_LINE_1", ClearMeasurementsBySlots[slot]);
                }
                ClearMeasurementsBySlots[slot] = 0;
            }
        }
    }
    FloatM1D rangeM1D (pins.GetNumPins());
    hcoviPropertyManager->ReadProperty(VI_PR_IMEASURE_RANGE_M1D, pins, rangeM1D);
    hcoviPropertyManager->ReadProperty(VI_PR_VMEASURE_RANGE_M1D, pins, rangeM1D);
}

static UTL::VI_MEASURE_TYPE utlMeasureModes [3] =
{   // indexed by ::VI_CHANNEL_MODE
    UTL::VI_MEASURE_V,
    UTL::VI_MEASURE_I,
    UTL::VI_MEASURE_VDIFF
};

void MEASURE_TYPE_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_CHANNEL_MODE mode = (::HCOVI_CHANNEL_MODE) hcoviSet.GetProperty ("Measure Mode").GetIntValue();
        (*viter) = utlMeasureModes[mode];
    }
}

bool MEASURE_TYPE_M1D::ValidateReferencePins (const utl_IPinML& pins, const IntM1D& typeM1D) const
{
    bool isValid = true;
    PinML          refPins;
    utl_IPinML     iRefPins;
    utl_IPinMLIter piter;
    utl_IPinMLIter piterRef;
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_REFERENCE_PINS, refPins);
    if (refPins.GetNumPins () == 0)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Diffential measurement pins not specified with differential measurement type", 
                        (*piter), refPins, __FILE__, __LINE__);
        isValid = false;
    }
    else
    {
        iRefPins = UTL_GetInternalPinML (refPins);
        if (iRefPins.GetNumPins () != pins.GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Diffential measurement number of pins mis-match between reference pins and pins", 
                            (*piter), refPins, __FILE__, __LINE__);
            isValid = false;
        }
        else for (piter = pins.Begin(), piterRef = iRefPins.Begin() ; !piter.End() && isValid ; piter++, piterRef++)
        {
            UINT channel    = (*piter).GetBoardChannel();
            UINT slot       = (*piter).GetBoardSlot();
            SITE site       = (*piter).GetSite();
            UINT slotRef    = (*piterRef).GetBoardSlot();
            UINT channelRef = (*piterRef).GetBoardChannel();
       
            if (slot != slotRef)
            {
                SITE site    = (*piter).GetSite();
                int pinIndex = (*piter).GetPinIndex();
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Diffential measurement pins cannot be on different slots", 
                                (*piter), refPins, __FILE__, __LINE__);
                isValid = false;
            }
            if (slot == slotRef && channel == channelRef)
            {
                SITE site    = (*piter).GetSite();
                int pinIndex = (*piter).GetPinIndex();
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Diffential measurement pins cannot be the same channel on the same slot", 
                                (*piter), refPins, __FILE__, __LINE__);
                isValid = false;
            }
        }
    }
    return isValid;
}

bool MEASURE_TYPE_M1D::ValidateNoReferencePins (const utl_IPinML& pins, const IntM1D& typeM1D) const
{
    bool isValid = true;
    PinML          refPins;
    utl_IPinML     iRefPins;
    utl_IPinMLIter piter;
    utl_IPinMLIter piterRef;
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_REFERENCE_PINS, refPins);
    if (refPins.GetNumPins () != 0)
    {
        SITE site    = (*piter).GetSite();
        int pinIndex = (*piter).GetPinIndex();
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Diffential measurement pins specified with non differential measurement type", 
                        (*piter), refPins, __FILE__, __LINE__);
        isValid = false;
    }
    return isValid;
}

bool MEASURE_TYPE_M1D::Validate (const utl_IPinML& pins, const IntM1D& value) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        UTL::VI_MEASURE_TYPE type = (UTL::VI_MEASURE_TYPE) (*viter);
        if (type != UTL::VI_MEASURE_V && type != UTL::VI_MEASURE_I && type != UTL::VI_MEASURE_VDIFF)
        {
            SITE site    = (*piter).GetSite();
            int pinIndex = (*piter).GetPinIndex();
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Unsupported measure type.  Hcovi only supports VI_MEASURE_V, VI_MEASURE_VDIFF, and VI_MEASURE_I.", 
                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
            isValid = false;
        }
        if (type == UTL::VI_MEASURE_VDIFF)
            isValid = ValidateReferencePins (pins, value);
        else
            isValid = ValidateNoReferencePins (pins, value);
    }
    return isValid;
}

class MEASURED_TYPE_M1D : public MEASURE_TYPE_M1D
{
public:
    MEASURED_TYPE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : MEASURE_TYPE_M1D (propertyId, usageFlags) {}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
};

void MEASURED_TYPE_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_CHANNEL_MODE mode = (::HCOVI_CHANNEL_MODE) hcoviSet.GetProperty ("Measured Mode").GetIntValue();
        (*viter) = utlMeasureModes[mode];
    }
}

class MEASURE_MODE_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    MEASURE_MODE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, UTL::VI_MEASURE_AVERAGE) {}
    bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
};

bool MEASURE_MODE_M1D::Validate (const utl_IPinML& pins, const IntM1D& value) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        UTL::VI_MEASURE_MODE mode = (UTL::VI_MEASURE_MODE) (*viter);
        if (mode != UTL::VI_MEASURE_AVERAGE && mode != UTL::VI_MEASURE_SAMPLES)
        {
            SITE site    = (*piter).GetSite();
            int pinIndex = (*piter).GetPinIndex();
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Unsupported measure mode.  Ovi only supports VI_MEASURE_AVERAGE, and VI_MEASURE_SAMPLES.", 
                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
            isValid = false;
        }
    }
    return isValid;
}

class MEASURE_TRIGGER_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    MEASURE_TRIGGER_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, UTL::VI_TRIGGER_NOW) {}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
    bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
};

static UTL::VI_TRIGGER_MODE utlMeasureTrigger [3] =
{   // indexed by ::VI_MEASURE_MODE
    UTL::VI_TRIGGER_NOW,
    UTL::VI_TRIGGER_START,
    UTL::VI_TRIGGER_SAMPLE
};

void MEASURE_TRIGGER_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_MEASURE_MODE mode = (::HCOVI_MEASURE_MODE) hcoviSet.GetProperty ("Measure Trigger").GetIntValue();
        (*viter) = utlMeasureTrigger[mode];
    }
}

bool MEASURE_TRIGGER_M1D::Validate (const utl_IPinML& pins, const IntM1D& value) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        UTL::VI_TRIGGER_MODE mode = (::VI_TRIGGER_MODE) (*viter);
        if (mode != UTL::VI_TRIGGER_NOW && mode != UTL::VI_TRIGGER_START && mode != UTL::VI_TRIGGER_SAMPLE)
        {
            SITE site    = (*piter).GetSite();
            int pinIndex = (*piter).GetPinIndex();
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Unsupported measure trigger.  Ovi only supports VI_TRIGGER_NOW, VI_TRIGGER_START, and VI_TRIGGER_SAMPLE.", 
                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
            isValid = false;
        }
    }
    return isValid;
}

class MEASURE_FILTER_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    MEASURE_FILTER_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, UTL::VI_MEASURE_FILTER_OFF) {}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
    bool Validate (const utl_IPinML& pins, const IntM1D& value) const;
};

void MEASURE_FILTER_M1D::Read (const utl_IPinML& pins, IntM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        (*viter) = UTL::VI_MEASURE_FILTER_OFF;
    }
}

bool MEASURE_FILTER_M1D::Validate (const utl_IPinML& pins, const IntM1D& value) const
{
    bool isValid = true;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() && isValid ; piter++)
    {
        UTL::VI_MEASURE_FILTER_MODE mode = (::VI_MEASURE_FILTER_MODE) (*viter);
        if (mode != UTL::VI_MEASURE_FILTER_OFF)
        {
            SITE site    = (*piter).GetSite();
            int pinIndex = (*piter).GetPinIndex();
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "Unsupported measure trigger.  Ovi only supports VI_MEASURE_FILTER_OFF.", 
                            (*piter), value[pinIndex][site], __FILE__, __LINE__);
            isValid = false;
        }
    }
    return isValid;
}

class VMEASURE_RANGE_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    VMEASURE_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 16.0) {}
    void GetConstraints(double &mini, double &maxi) const { mini = -16.0; maxi = 16.0; }
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void VMEASURE_RANGE_M1D::Read (const utl_IPinML& pins, FloatM1D& value)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_RANGES range = (::HCOVI_RANGES) hcoviSet.GetProperty ("Voltage Measure Range").GetIntValue();
        double cxValue = hcovi->RangeMaximum (range);
        (*viter) = cxValue;
    }
}

class IMEASURE_RANGE_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    IMEASURE_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0.00005) {}
    void GetConstraints(double &mini, double &maxi) const { mini = 0.0; maxi = 1.0; }
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void IMEASURE_RANGE_M1D::Read (const utl_IPinML& pins, FloatM1D& value)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    HcoviPropertySet hcoviSet;
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel    = (*piter).GetBoardChannel();
        UINT slot       = (*piter).GetBoardSlot();
        hcoviSet.CreateSet (&slot, &channel, 1);
        ::HCOVI_RANGES range = (::HCOVI_RANGES) hcoviSet.GetProperty ("Current Measure Range").GetIntValue();
        double cxValue = hcovi->RangeMaximum (range);
        (*viter) = cxValue;
    }
}

class MEASURE_SAMPLES_M1D : public HCOVI_PROPERTY_UNSIGNED_M1D
{
public:
    MEASURE_SAMPLES_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_UNSIGNED_M1D (propertyId, usageFlags, 0, 4096, 1) {}
    void Read     (const utl_IPinML& pins, UnsignedM1D& value) { HCOVI_PROPERTY_UNSIGNED_M1D::Read (pins, value, "Measure Samples");}
};

class MEASURE_PERIOD_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    MEASURE_PERIOD_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, SAMPLE_PERIOD_MINIMUM, SAMPLE_PERIOD_MAXIMUM, SAMPLE_PERIOD_MINIMUM) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Measure Period");}
};

// Measurement Results

class MEASURED_V_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    MEASURED_V_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0.0) {}
};

class MEASURED_I_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    MEASURED_I_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0.0) {}
};

class MEASURED_M1D : public UTL_PROPERTY_FLOAT_M1D
{
public:
    MEASURED_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0.0) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value);
};

void MEASURED_M1D::Read (const utl_IPinML& pins, FloatM1D& value)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    FloatS  timeoutS;
    UnsignedM1D samplesM1D (pins.GetNumPins());
    FloatM1D invalid (pins.GetNumPins());
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES_M1D, pins, samplesM1D);
    hcoviPropertyManager->GetProperty(VI_PR_TIMEOUT_S,                 timeoutS);
    hcoviPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE_M1D, pins, invalid);
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter viterSamplesM1D (samplesM1D, piter);
    utl_IRWFloatM1DIter viterInvalid (invalid, piter);
    utl_IRWFloatM1DIter viter (value, piter);
    double timeout = timeoutS;
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel = (*piter).GetBoardChannel();
        UINT slot    = (*piter).GetBoardSlot();
        UINT samples = (*viterSamplesM1D);
        STISTATUS status = hcovi->WaitForMeasure(slot, timeout);
        if (UTL_DRV_TRACE)
            printf("%d = hcovi->WaitForMeasure (%d, %lf);\n", status, slot, timeout);
        int  fifoCount = hcovi->GetFIFOCount (slot, channel);
        if (UTL_DRV_TRACE)
            printf("%d = hcovi->GetFIFOCount (%d, %d);\n", fifoCount, slot, channel);
        (*viter) = (*viterInvalid);
        if (samples <= fifoCount)
        {
            (*viter) = hcovi->ReadMeasuredAverage (slot, samples);
            if (UTL_DRV_TRACE)
                printf("%lf = hcovi->ReadMeasuredAverage (%d, %d);\n", (*viter), slot, samples);
            if ((*viter) == INVALID_FLOAT)
                (*viter) = (*viterInvalid);
        }
    }
}

class MEASURED_M2D : public UTL_PROPERTY_FLOAT_M2D
{
public:
    MEASURED_M2D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_M2D (propertyId, usageFlags) {}
    void Read     (const utl_IPinML& pins, FloatM2D& value);
};

void MEASURED_M2D::Read (const utl_IPinML& pins, FloatM2D& values)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    FloatS  timeoutS;
    UnsignedM1D samplesM1D (pins.GetNumPins());
    FloatM1D invalid (pins.GetNumPins());
    hcoviPropertyManager->GetProperty(VI_PR_MEASURE_SAMPLES_M1D, pins, samplesM1D);
    hcoviPropertyManager->GetProperty(VI_PR_TIMEOUT_S,                 timeoutS);
    hcoviPropertyManager->GetProperty(VI_PR_INVALID_MEASURE_VALUE_M1D, pins, invalid);
    double temp[4096];  // Replace with address of structure stuff
    double* pstart, pstop;
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter viterSamplesM1D (samplesM1D, piter);
    utl_IRWFloatM1DIter viterInvalid (invalid, piter);
    double timeout = timeoutS;
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int x;
        UINT channel = (*piter).GetBoardChannel();
        UINT slot    = (*piter).GetBoardSlot();
        SITE site    = (*piter).GetSite();
        int pinIndex = (*piter).GetPinIndex();
        UINT samples = samplesM1D [site][pinIndex];
        STISTATUS status = hcovi->WaitForMeasure(slot, timeout);
        if (UTL_DRV_TRACE)
            printf("%d = hcovi->WaitForMeasure (%d, %lf);\n", status, slot, timeout);
        int  fifoCount = hcovi->GetFIFOCount (slot, channel);
        if (UTL_DRV_TRACE)
            printf("%d = hcovi->GetFIFOCount (%d, %d);\n", fifoCount, slot, channel);
//        utl_GetInternalVariable(value[site][pinIndex])->GetInternalData(pstart, pstop);
        for (x = 0 ; x < samples ; x++)
            values [site][pinIndex][x] = (*viterInvalid);
        if (samples <= fifoCount)
        {
            hcovi->ReadMeasured (slot, temp, samples);
            for (x = 0 ; x < samples ; x++)
                values [site][pinIndex][x] = temp[x];
            if (UTL_DRV_TRACE)
                printf("hcovi->ReadMeasured (%d, %lf, %d);\n", slot, temp[0], samples);
        }
    }
}

class VMEASURED_RANGE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    VMEASURED_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -16.0, 16.0, 16.0) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Measured Range");}
};

class IMEASURED_RANGE_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    IMEASURED_RANGE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, -0.0, 1.0, 0.0005) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Measured Range");}
};

class MEASURED_SAMPLES_M1D : public HCOVI_PROPERTY_UNSIGNED_M1D
{
public:
    MEASURED_SAMPLES_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_UNSIGNED_M1D (propertyId, usageFlags, 1, 4096, 1) {}
    void Read     (const utl_IPinML& pins, UnsignedM1D& value) { HCOVI_PROPERTY_UNSIGNED_M1D::Read (pins, value, "Measured Samples");}
};

class MEASURED_PERIOD_M1D : public HCOVI_PROPERTY_FLOAT_M1D
{
public:
    MEASURED_PERIOD_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        :HCOVI_PROPERTY_FLOAT_M1D (propertyId, usageFlags, SAMPLE_PERIOD_MINIMUM, SAMPLE_PERIOD_MAXIMUM, SAMPLE_PERIOD_MINIMUM) {}
    void Read     (const utl_IPinML& pins, FloatM1D& value) { HCOVI_PROPERTY_FLOAT_M1D::Read (pins, value, "Measured Period");}
};

class MEASURED_UNREAD_COUNT_M1D : public UTL_PROPERTY_UNSIGNED_M1D
{
public:
    MEASURED_UNREAD_COUNT_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_UNSIGNED_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0) {}
    void Read     (const utl_IPinML& pins,       UnsignedM1D& value);
};

void MEASURED_UNREAD_COUNT_M1D::Read (const utl_IPinML& pins, UnsignedM1D& value)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        UINT channel = (*piter).GetBoardChannel();
        UINT slot    = (*piter).GetBoardSlot();
        (*viter)     = hcovi->GetFIFOCount(slot, channel);
        if (UTL_DRV_TRACE)
            printf("%d = hcovi->GetFIFOCount (%d, %d);\n", (*viter), slot, channel);
    }
}

#endif



////////////////////////////////////////////////////////////////////////////////
// end Measure
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// begin Initialize
////////////////////////////////////////////////////////////////////////////////
class HCOVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    HCOVI_PR_INITIALIZE (): 
        UTL_PROPERTY_INT_PINML (VI_PR_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }


    void Write (const utl_IPinML& pins, const int& value) 
    {
        bool slot_initialized [OEM_TOTAL_SLOTS];
        bzero (slot_initialized, sizeof(slot_initialized));

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
            if (!slot_initialized[slot])
            { 
                // Initialize the HW:
                hcovi->BoardInit (slot);
                slot_initialized[slot] = true;
                
                // global property for all boards
                HCOVIPRTimeout->SetCache(1.0);   // tested in EUT
                    
                // Update the cache for all channels of the slot:
                int instance = (*piter).GetInstance();
                int last_instance = (instance | 0x7) + 1;
                    
                for (int i = (instance & 0xfff8); i < last_instance; i++)
                {

                    HCOVIPRConfigMode->SetCache(i, VI_CONFIG_CONTINUOUS);        // tested in EUT
                    HCOVIPRAccuracy->SetCache(i, VI_ACCURACY_HIGH);              // tested in EUT
                    HCOVIPRMeasureFilterType->SetCache(i, VI_FILTER_BYPASS);     // tested in EUT


                    HCOVIPRSwitchMode->SetCache (i, VI_SWITCH_AUTO);             // tested in EUT
                    HCOVIPRConnectPath->SetCache (i, UTL::VI_DISCONNECTED);      // tested in EUT
                    HCOVIPRHSConnectMode->SetCache (i, VI_MODE_LOCAL);       
                    HCOVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE);          // tested in EUT
                    HCOVIPRGateState->SetCache (i, VI_GATE_OFF_LOZ);             // tested in EUT

                    HCOVIPRMeasureTrigStatusStart->SetCache (i, CONNECT_OFF);    // tested in EUT
                    HCOVIPRMeasureTrigStatusStep->SetCache (i, CONNECT_OFF);     // tested in EUT
                    HCOVIPRMeasureTrigSyncRefStart->SetCache (i, "");
                    HCOVIPRMeasureTrigSyncRefStep->SetCache (i, "");
                    HCOVIPRMeasureTrigSyncRefLineStart->SetCache (i, -1);
                    HCOVIPRMeasureTrigSyncRefLineStep->SetCache (i, -1);

                    HCOVIPRVRailMax->SetCache (i, HCOVI_MAX_VOLTAGE ); 

                    HCOVIPRVForce->SetCache (i, 0.0);
                    HCOVIPRVForceRange->SetCache   (i, HCOVI_MAX_VRANGE);
                    HCOVIPRMeasureVRange->SetCache (i, HCOVI_MAX_VRANGE);

                    HCOVIPRVClampMin->SetCache (i, HCOVI_VCLAMP_MIN);            // tested in EUT
                    HCOVIPRVClampMax->SetCache (i, HCOVI_VCLAMP_MAX);            // tested in EUT

                    HCOVIPRIForce->SetCache        (i, 0.0);
                    HCOVIPRIForceRange->SetCache   (i, HCOVI_MAX_IRANGE);
                    HCOVIPRMeasureIRange->SetCache (i, HCOVI_MAX_IRANGE);

                    HCOVIPRForceType->SetCache (i, VI_FORCE_V);

                    HCOVIPRIClampMin->SetCache (i, HCOVI_ICLAMP_MIN);            // tested in EUT
                    HCOVIPRIClampMax->SetCache (i, HCOVI_ICLAMP_MAX);            // tested in EUT

                    HCOVIPRMeasureSamples->SetCache (i, 1);                      // tested in EUT
                    HCOVIPRMeasureDelay->SetCache (i, HCOVI_MEASURE_DELAY_MIN);  // tested in EUT
                    HCOVIPRInvalidMeasureValue->SetCache (i, UTL_FAIL_VALUE);    // tested in EUT
                    HCOVIPRMeasureType->SetCache (i, VI_MEASURE_UNDEFINED); 
                    HCOVIPRMeasureMode->SetCache (i, VI_MEASURE_AVERAGE);
                    HCOVIPRReadMeasureAverage->SetCache (i, 0);
                    
                    HCOVIPRCompensationVType->SetCache (i, VI_COMP_MIN_OVERSHOOT);// tester in EUT
                    HCOVIPRCompensationVCLoad->SetCache (i, 0);

		    HCOVIPRMeasureSamplesAverageCount->SetCache(i, 1);            // always 1 for hcovi
                }
            }    
        }   
                HCOVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
                HCOVI_PR_MEASURE_SETUP::LastMeasureType    = HCOVI_MODE_VOLTAGE;
    }
};
////////////////////////////////////////////////////////////////////////////////
// end Initialize
////////////////////////////////////////////////////////////////////////////////





#if 0

/*

void FORCE_V_M1D::Write (const utl_IPinML& pins, const IntM1D& executeCode)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    utl_IPinMLIter piter;
    VIForceTypeM1D typeM1D              (pins.GetNumPins());
    FloatM1D voltageM1D                 (pins.GetNumPins());
    FloatM1D rangeM1D                   (pins.GetNumPins());
    FloatM1D clampMinM1D                (pins.GetNumPins());
    FloatM1D clampMaxM1D                (pins.GetNumPins());
//    FloatM1D clampRangeM1D              (pins.GetNumPins());
    VICompensationTypeM1D bandwidthM1D  (pins.GetNumPins());
    hcoviPropertyManager->GetProperty(VI_PR_FORCE_TYPE_M1D,      pins, (IntM1D&) typeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_VFORCE_M1D,          pins, voltageM1D);
    hcoviPropertyManager->GetProperty(VI_PR_VRANGE_M1D,          pins, rangeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_ICLAMP_MIN_M1D,      pins, clampMinM1D);
    hcoviPropertyManager->GetProperty(VI_PR_ICLAMP_MAX_M1D,      pins, clampMaxM1D);
    hcoviPropertyManager->GetProperty(VI_PR_BANDWIDTH_VTYPE_M1D, pins, (IntM1D&) bandwidthM1D);
    VI_FORCE_TYPE type;
    utl_IREnumM1DIter   viterTypeM1D     (typeM1D,     piter);
    utl_IRFloatM1DIter  viterVoltageM1D  (voltageM1D,  piter);
    utl_IRFloatM1DIter  viterClampMinM1D (clampMinM1D, piter);
    utl_IRFloatM1DIter  viterClampMaxM1D (clampMaxM1D, piter);
    utl_IRFloatM1DIter  viterRangeM1D    (rangeM1D,    piter);
    utl_IREnumM1DIter   viterBandwidthM1D(bandwidthM1D,piter);

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        type = (VI_FORCE_TYPE) (*viterTypeM1D);
        if (type == VI_FORCE_V)
        {
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel    = (*piter).GetBoardChannel();
            double voltage  = (*viterVoltageM1D);
            double clampMin = (*viterClampMinM1D);
            double clampMax = (*viterClampMaxM1D);
            ::VI_RANGES voltageRange = hcovi->GetVoltageRange(*viterRangeM1D);
//            VI_RANGES iClampRange  = hcovi->GetCurrentRange((*piter).GetBoardSlot(), max (fabs (clampMaxM1D[(*piter).GetSite()][(*piter).GetPinIndex()]), fabs (clampMinM1D[(*piter).GetSite()][(*piter).GetPinIndex()])));
            ::VI_CONTROL_MODE bandwidth = bandwidthModes [(*viterBandwidthM1D)];
            if (UTL_DRV_TRACE)
            {
                HcoviPropertySet emptySet;
                char vrangeString [32];
//                char crangeString [32];
                char bandwidthString [32];
                emptySet.GetProperty("Range").GetItemText (vrangeString, voltageRange);
//                emptySet.GetProperty("Range").GetItemText (crangeString, iClampRange);
                emptySet.GetProperty("Band Width").GetItemText (bandwidthString, bandwidth);
                printf("hcovi->SetVoltage (%d, %d, %lf, %lf, %lf, %s, %s, %s);\n", 
                       slot, channel, voltage, clampMax, clampMin, "Auto", vrangeString, bandwidthString);
            }
            if (hcovi)
                hcovi->SetVoltage (slot, channel, voltage, clampMax, clampMin, VI_RANGE_AUTO, voltageRange, bandwidth);
        }
    }
    if (type == VI_FORCE_V)
    {
        hcoviPropertyManager->ReadProperty(VI_PR_FORCE_TYPE_M1D,      pins, (IntM1D&) typeM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_VFORCE_M1D,          pins, voltageM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_VRANGE_M1D,          pins, rangeM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_ICLAMP_MIN_M1D,      pins, clampMinM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_ICLAMP_MAX_M1D,      pins, clampMaxM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_BANDWIDTH_VTYPE_M1D, pins, (IntM1D&) bandwidthM1D);
    }
}
*/

class FORCE_I_M1D : public UTL_PROPERTY_INT_M1D
{
public:
    FORCE_I_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0) {}
    void Write          (const utl_IPinML& p, const IntM1D& e);
};

void FORCE_I_M1D::Write (const utl_IPinML& pins, const IntM1D& executeCode)
{
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer (TH_SLOT_HCOVI);
    utl_IPinMLIter piter;
    VIForceTypeM1D typeM1D  (pins.GetNumPins());
    FloatM1D currentM1D     (pins.GetNumPins());
    FloatM1D rangeM1D       (pins.GetNumPins());
    FloatM1D clampMinM1D    (pins.GetNumPins());
    FloatM1D clampMaxM1D    (pins.GetNumPins());
    FloatM1D clampRangeM1D  (pins.GetNumPins());
    hcoviPropertyManager->GetProperty(VI_PR_FORCE_TYPE_M1D,  pins, (IntM1D&) typeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_IFORCE_M1D,      pins, currentM1D);
    hcoviPropertyManager->GetProperty(VI_PR_IRANGE_M1D,      pins, rangeM1D);
    hcoviPropertyManager->GetProperty(VI_PR_VCLAMP_MIN_M1D,  pins, clampMinM1D);
    hcoviPropertyManager->GetProperty(VI_PR_VCLAMP_MAX_M1D,  pins, clampMaxM1D);
    VI_FORCE_TYPE type;
    utl_IREnumM1DIter   viterTypeM1D        (typeM1D,     piter);
    utl_IRFloatM1DIter  viterCurrentM1D     (currentM1D,  piter);
    utl_IRFloatM1DIter  viterClampMinM1D    (clampMinM1D, piter);
    utl_IRFloatM1DIter  viterClampMaxM1D    (clampMaxM1D, piter);
    utl_IRFloatM1DIter  viterRangeM1D       (rangeM1D,    piter);
    utl_IRFloatM1DIter  viterClampRangeM1D  (clampRangeM1D,    piter);

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        type = (VI_FORCE_TYPE) (*viterTypeM1D);
        if (type == VI_FORCE_I)
        {
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel    = (*piter).GetBoardChannel();
            double current  = (*viterCurrentM1D);
            double clampMin = (*viterClampMinM1D);
            double clampMax = (*viterClampMaxM1D);
            ::HCOVI_RANGES currentRange  = hcovi->GetCurrentRange(slot, channel, (*viterRangeM1D));
            if (UTL_DRV_TRACE)
            {
                HcoviPropertySet emptySet;
                char crangeString [32];
                emptySet.GetProperty("Range").GetItemText (crangeString, currentRange);
                printf("hcovi->SetCurrent (%d, %d, %lf, %lf, %lf, %s, %s, %s);\n", 
                       slot, channel, current, clampMax, clampMin, crangeString, "8 V", "DEFAULT");
            }
            if (hcovi)
                hcovi->SetCurrent (slot,      channel,  current,               clampMax,        clampMin,        currentRange );
                     //SetCurrent (UINT slot, UINT pin, double forceCurrent,   double vClampHi, double vClampLo, HCOVI_RANGES iRange)

        }
    }
    if (type == VI_FORCE_I)
    {
        hcoviPropertyManager->ReadProperty(VI_PR_FORCE_TYPE_M1D, pins, (IntM1D&) typeM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_IFORCE_M1D,     pins, currentM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_IRANGE_M1D,     pins, rangeM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_VCLAMP_MIN_M1D, pins, clampMinM1D);
        hcoviPropertyManager->ReadProperty(VI_PR_VCLAMP_MAX_M1D, pins, clampMaxM1D);
    }
}

class DEBUG_TRACE_M1D : public UTL_PROPERTY_UNSIGNED_M1D
{
public:
    DEBUG_TRACE_M1D (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_UNSIGNED_M1D (propertyId, usageFlags, UTL_HCOVI_MAX_CHANNELS, 0) {}
    void Write          (const utl_IPinML& p, const UnsignedM1D& e);
    void Read           (const utl_IPinML& p,       UnsignedM1D& e);
};

void DEBUG_TRACE_M1D::Write (const utl_IPinML& pins, const UnsignedM1D& trace)
{
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter viter (trace, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
        debug_trace = (*viter);
//    IDriver::TraceBus (false);
//    if (trace == 0xFFFFFFFF)
//        IDriver::TraceBus (TRUE);
}

void DEBUG_TRACE_M1D::Read (const utl_IPinML& pins, UnsignedM1D& trace)
{
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter (trace, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
        (*viter) = debug_trace;
}
#endif




enum HCOVI_ABUS_CONNECTION_ID
{
	HCOVI_ABUS_CONNECTION_ABUS_LOCAL,
	HCOVI_ABUS_CONNECTION_ABUS_REMOTE,
	HCOVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,
	HCOVI_ABUS_CONNECTION_ABUS_VM,
	HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,
	HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF
};


////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HCOVI_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, 
                                                               UTL_PROPERTY_READ_ONLY) 
    {
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
    {
    printf ("Connect query struct: %s\n", note);
    printf ("Path: , Mode: \n");
    int s = qs.ConnectionNum.GetSize();
    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
        for (int c = 0; c < s; c++)
            {
            int s2 = qs.ConnectionPoints.GetSize(2);
            printf ("ConnectionNum[Site %d][%d] = %d\n",int(*siter), c, qs.ConnectionNum[*siter][c]);
            for (int c2 = 0; c2 < s2; c2++)
                {
                printf ("\tConnectionID[Site %d][%d][%d] = %d   ",int(*siter), c, c2,
                        qs.ConnectionID[*siter][c][c2]);
                printf ("ConnectionPoints[Site %d][%d][%d] = 0X%0X\n",int(*siter), c, c2,
                        qs.ConnectionPoints[*siter][c][c2]);
                
                }
            }
        }
    }
    

void HCOVI_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    // Validate the path. We will do the validation here since this is a
    // Read property and the Validate method is not called. 
    if (query.Path != SYS_PATH_INSTRUMENT)
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",  
                        *(hcoviPropertyMgr->GetCurrentPins()), NO_SITES, 
                        "Path", query.Path, __FILE__, __LINE__); 
		return;
    }
    
    // The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
    utl_IPinMLIter piter;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
	    int      instance  = (*piter).GetInstance();
	    UINT     slot      = (*piter).GetBoardSlot();
	    int      channel   = (*piter).GetBoardChannel();
	    int      pin_index = (*piter).GetPinIndex();
        SITE 	 site = (*piter).GetSite();

	    // Since Abus - Abus is preferred.  Abus connections listed first.
	    if ((channel == 1) || (channel == 2))
	    {
	        switch (query.Mode)
		{
		    case SYS_VI_MODE_LOCAL:
		    {
		    query.ConnectionNum[site][pin_index] = 3;
			query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_1: UTL_ABUS_3;
			query.ConnectionID[site][pin_index][0] 		= HCOVI_ABUS_CONNECTION_ABUS_LOCAL;
			query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
			query.ConnectionID[site][pin_index][1] 		= HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
			query.ConnectionPoints[site][pin_index][2] 	= UTL_CALBUS_HF;
			query.ConnectionID[site][pin_index][2] 		= HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
		    }
		    break;

		    case SYS_VI_MODE_REMOTE:
		    {
		    query.ConnectionNum[site][pin_index] = 1;
			query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
			query.ConnectionID[site][pin_index][0] 		= HCOVI_ABUS_CONNECTION_ABUS_REMOTE;
		    }
		    break;

		    case SYS_VI_MODE_REMOTE_HIZ:
		    {
		    query.ConnectionNum[site][pin_index] = 1;
			query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
			query.ConnectionID[site][pin_index][0] 		= HCOVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ;
		    }
		    break;
                    
		    case SYS_VI_MODE_VM:
		    {
		    query.ConnectionNum[site][pin_index] = 1;
			query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_2: UTL_ABUS_4;
			query.ConnectionID[site][pin_index][0] 		= HCOVI_ABUS_CONNECTION_ABUS_VM;
		    }
		    break;
                    
		    default:
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
					"Invalid connect mode specified",  
                        		*(hcoviPropertyMgr->GetCurrentPins()), NO_SITES, 
                        		"Mode", query.Mode, __FILE__, __LINE__); 
                }
	    }        
	    // Channels other than 1 or 2 can only use cal bus and support only local
	    else 
	    {
	        switch (query.Mode)
		{
		    case SYS_VI_MODE_LOCAL:
		    {
		    query.ConnectionNum[site][pin_index] = 2;
			query.ConnectionPoints[site][pin_index][0] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
			query.ConnectionID[site][pin_index][0] 		= HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
			query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF;
			query.ConnectionID[site][pin_index][1] 		= HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
		    }
		    break;
		
		    default:
		        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
					"Invalid connect mode; only valid in channels 1 and 2",  
					*(hcoviPropertyMgr->GetCurrentPins()), NO_SITES, 
					"Mode", query.Mode, __FILE__, __LINE__); 
		}
	    }        
    }
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HCOVI_PR_ABUS_CONNECT_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,
                                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + 
                                                              UTL_PROPERTY_WITHOUT_VALIDATE)) 
        {
        }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};


void HCOVI_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    double settling_time = 0;
    int num_pins = pins.GetNumPins();
    switch (setup.Task)
    {
        case UTL_ABUS_CONNECT_TASK:
	{
	    utl_IPinMLIter  		piter;
	    utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
	        int	instance = (*piter).GetInstance();
		UINT 	slot   	 = (*piter).GetBoardSlot();
		int 	channel	 = (*piter).GetBoardChannel();
                    
		// Convert the switch mode:    
		HCOVI_SWITCH_MODE	legacy_switch_mode;
		UTL::VI_SWITCH_MODE     switch_mode = HCOVIPRSwitchMode->GetCache(instance);

		legacy_switch_mode = (switch_mode == VI_SWITCH_HOT) ? HCOVI_HOT_SWITCH : HCOVI_GATE_SWITCH;
                    
		// Call the legacy to connect and update the cache:
		switch (*iditer)
		{
		    case HCOVI_ABUS_CONNECTION_ABUS_LOCAL:
		        hcovi->ConnectAnalog (slot, channel, HCOVI_LOCAL, legacy_switch_mode);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
			break;
                    	
		    case HCOVI_ABUS_CONNECTION_ABUS_REMOTE:
		        hcovi->ConnectAnalog (slot, channel, HCOVI_REMOTE, legacy_switch_mode);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_REMOTE);
			break;

		    case HCOVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ:
		        hcovi->ConnectAnalog (slot, channel, HCOVI_REMOTE_HIZ, legacy_switch_mode);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_REMOTE_HIZ);
			break;

		    case HCOVI_ABUS_CONNECTION_ABUS_VM:
		        hcovi->ConnectAnalog (slot, channel, HCOVI_VM, legacy_switch_mode);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_VM);
			break;

		    case HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
		    {
		        // Switch DZ to local and connect to CALLF path:
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);
                        
			// Set the cache for all channels in that slot, because the
			// feature is per slot:
			int last_instance = (instance | 0x7) + 1;
                    
			for (int i = (instance & 0xfff8); i < last_instance; i++)
			  HCOVIPRLSConnectMode->SetCache (i, VI_MODE_LOCAL); 

			// Connect to CAL HF path:
		        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

			// Accumulate the settling time:
			get_connect_settling_time (HCOVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
		    }    
		    break;
		
		    case HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
		        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			HCOVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
			break;
		}
					
		// Update more cache:
		HCOVIPRConnectPath->SetCache (instance, VI_TO_ABUS);

		// Accumulate the settling time:
		get_connect_settling_time (HCOVI_CONNECTION_ABUS, CONNECT_ON, settling_time);
	    }
	}   
	break;    

        case UTL_ABUS_DISCONNECT_TASK:
	{
	    // Call the disconnect property:
	    VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
	    VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
	    hcoviPropertyMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
					    UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

	    // Disconnect from cal bus and switch the DZ if necessary:
	    utl_IPinMLIter 			piter;
	    utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
	    for (piter = pins.Begin(); !piter.End(); piter++)
	    {
	        int		instance = (*piter).GetInstance();
		UINT 	slot   	 = (*piter).GetBoardSlot();
		int 	channel	 = (*piter).GetBoardChannel();
		
		// Convert the switch mode:    
		HCOVI_SWITCH_MODE	legacy_switch_mode;
		UTL::VI_SWITCH_MODE     switch_mode = HCOVIPRSwitchMode->GetCache(instance);

		switch (*iditer)
		{
		    case HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
		    {
		        // Switch DZ to remote:
		        hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN); 
                        
			// Set the cache for all channels in that slot, because the
			// feature is per slot:
			int last_instance = (instance | 0xf) + 1;
                    
			for (int i = (instance & 0xfff8); i < last_instance; i++)
			    HCOVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE); 

			// Accumulate the settling time:
			get_connect_settling_time (HCOVI_CONNECTION_FORCE_SENSE, CONNECT_OFF, settling_time);
                            
			// Disconnect the CAL HF path. The HSmode and path cache were
			// updated by the disconnect property above.
			hcovi->SetRelays (slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			
			// Accumulate the settling time:
			get_connect_settling_time (HCOVI_CONNECTION_ABUS, CONNECT_OFF, settling_time);
		    }    
		    break;

		    case HCOVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
		    {
		        // Disconnect for CAL HF. The HSmode and path cache were
		        // updated by the disconnect property above.
		        hcovi->SetRelays (slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);

			// Accumulate the settling time:
			get_connect_settling_time (HCOVI_CONNECTION_ABUS, CONNECT_OFF, settling_time);
                    }
		    break;

		    case HCOVI_ABUS_CONNECTION_ABUS_LOCAL:
		    case HCOVI_ABUS_CONNECTION_ABUS_REMOTE:
		    case HCOVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ:
		    case HCOVI_ABUS_CONNECTION_ABUS_VM:
		        hcovi->ConnectAnalog (slot, channel, HCOVI_DISCONNECTED, legacy_switch_mode);
			break;
		    
                }
	    }
	}    
	break;    

	default:
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			    "Unsupported ABUS connect task", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    // Queue a settling delay:
    if (settling_time != 0)
      delayMgr->QueueSystemDelay (settling_time * 1e-6); //us -> s

#if 0

    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer(TH_SLOT_HCOVI);
    
    int index = 0;

    int num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;
    int pin_idx = 0;
    UINT pin_ary[UTL_HCOVI_MAX_CHANNELS];
    UINT slot_ary[UTL_HCOVI_MAX_CHANNELS];

    int instance = (*piter).GetInstance();
    SITE site;
    int  pin_index = 0;
    UINT channel = 0;
    UINT slot = 0;
    UINT points = 0;

    UINT status;

    HCOVI_CONNECTION_MODE connectMode;

    if(DEBUG_FLAG)
    {
        printf( "HCOVI_PR_ABUS_CONNECT_SETUP::Write");
        printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ?
                "Connect" : "Disconnect", num_pins);
        printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
        
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            instance  = (*piter).GetInstance();
            channel   = (*piter).GetBoardChannel();
            slot      = (*piter).GetBoardSlot();
            pin_index = (*piter).GetPinIndex();
            site      = (*piter).GetSite();
            printf ("ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
                    setup.ConnectionID[site][pin_index], instance, channel, slot);
        }
    }

    const char * ctype;
    switch (setup.Mode)
        {
        case SYS_VI_MODE_LOCAL:  ///< Local
            ctype = "local";
            connectMode = HCOVI_LOCAL;
            break;
            
        case SYS_VI_MODE_REMOTE:                        ///< Remote
            ctype = "remote";
            connectMode = HCOVI_REMOTE;
            break;
            
        case SYS_VI_MODE_REMOTE_HIZ:                    ///< Remote with high impedance
            ctype = "remotehiz";
            connectMode = HCOVI_REMOTE_HIZ;
            break;
            
        case SYS_VI_MODE_VM:                            ///< Voltmeter
            ctype = "vm";
            connectMode = HCOVI_VM;
            break;
            
        default:
            break;
        }

    if (setup.Task == UTL_ABUS_CONNECT_TASK)
    {
        for (pin_idx = 0, piter = pins.Begin(); !piter.End(); piter++)
        {
            instance  = (*piter).GetInstance();
            site      = (*piter).GetSite();
            pin_index = (*piter).GetPinIndex();
            channel   = (*piter).GetBoardChannel();
            slot      = (*piter).GetBoardSlot();
            points    = setup.ConnectionPoints[site][pin_index];

            HCOVI_SWITCH_MODE switchMode = (HCOVIPRSwitchMode->GetCache(instance) == VI_SWITCH_HOT)
                                            ? HCOVI_HOT_SWITCH : HCOVI_GATE_SWITCH;

            if (points & UTL_CALBUS_HF)
            {
                if (points == UTL_CALBUS_HF)
                    printf("\tconnect hcovi chan %d %s to cal force hi bus\n", instance, ctype);
                status = hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
            }
            if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
            {
                printf("\tconnect hcovi chan %d %s to cal bus\n", instance, ctype);
                status = hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);
            }
            else  // Connect to analog bus
            {
                if(DEBUG_FLAG)
                    printf("\tconnect hcovi chan %d %s to analog bus\n", instance, ctype);
                if(channel == 1 || channel == 2)
                  status = hcovi->ConnectAnalog (slot, channel, connectMode, switchMode); 
            }

	    // Update more cache:
	    HCOVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
	
	    // Accumulate the settling time:
	    double settling_time = 0;
	    get_connect_settling_time (HCOVI_CONNECTION_ABUS, CONNECT_ON, settling_time);                    							
	}
    }
    else  //UTL_ABUS_DISCONNECT_TASK
    {
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            instance  = (*piter).GetInstance();
            site      = (*piter).GetSite();
            pin_index = (*piter).GetPinIndex();
            points    = setup.ConnectionPoints[site][pin_index];
            channel   = (*piter).GetBoardChannel();
            slot      = (*piter).GetBoardSlot();

            if (points & UTL_ANY_CALBUS)
                printf("\tabus_disconnect hcovi %d from cal bus\n", instance);
            else
                printf("\tabus_disconnect hcovi %d \n", instance);

            hcovi->SetRelays (slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
            hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN);
        }
    }
#endif
}




////////////////////////////////////////////////////////////////////////////////
// begin wait
////////////////////////////////////////////////////////////////////////////////

class HCOVI_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    HCOVI_PR_WAIT_FOR_CHARGE ():
        UTL_PROPERTY_BOOL_PM1D (VI_PR_WAIT_FOR_CHARGE, 
                                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE 
                                                           | UTL_PROPERTY_CACHE_ONLY),
                               UTL_HCOVI_MAX_CHANNELS,
                                false) 
    {
    }

    void Read (const utl_IPinML& pins, BoolM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
          (*viter) = false;
        }
    }
};


class HCOVI_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    HCOVI_PR_WAIT (): 
        UTL_PROPERTY_BOOL_PM1D (VI_PR_WAIT, 
                                UTL_PROPERTY_WITHOUT_CACHE, 
                                UTL_HCOVI_MAX_CHANNELS, 
                                false) 
        {
        }

    void Read (const utl_IPinML& pins, BoolM1D& value) 
    {
        // We will be getting the slot status here:
        int slot_status [OEM_TOTAL_SLOTS];
        for (int i = 0; i < OEM_TOTAL_SLOTS; i++)
                slot_status[i] = -1; // means not waited yet

        double timeout = HCOVIPRTimeout->GetCache();   

        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot       = (*piter).GetBoardSlot();
            int  instance   = (*piter).GetInstance();
            UINT samples    = HCOVIPRMeasureSamples->GetCache(instance);

            if (slot_status [slot] < 0)
            {
                //  kjin - which one?  WaitForFifoCount() or WaitForMeasure()
                slot_status[slot] = hcovi->WaitForFifoCount (slot, samples, timeout);
                //slot_status[slot] = hcovi->WaitForMeasure (slot, timeout);
            }
           
            *viter = (slot_status[slot] == STISTATUS_ERROR);
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// end wait
////////////////////////////////////////////////////////////////////////////////




////////////////////////////////////////////////////////////////////////////////
// Driver class Methods
////////////////////////////////////////////////////////////////////////////////

// Constructor
HCOVI_DRIVER::HCOVI_DRIVER() 
    : UTL_DRIVER( "hcovi", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    HWTypeHCOVI = RegisterHardwareType("HCOVI");
}


// BoardIDs  - sets flag to 'unload' driver if "HCOVI" board does not exist
void HCOVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "HCOVI");
}

// Driver Initialization
void HCOVI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {           
        UTL_RESOURCE_DESCRIPTOR *HCOVIResourceDescriptor = new UTL_RESOURCE_DESCRIPTOR("HCOVI", 8, 1, 1, EVc_AnalogPin, PINTYPE_VI_PIN );

		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType 	= HWTypeHCOVI;
		boardInfo.BoardName 	= "HCOVI";
		boardInfo.PartNumber 	= "974-1014";
		boardInfo.Revision   	= "";
		boardInfo.MinVariation  = 0;
		boardInfo.MaxVariation  = 255;
        HCOVIResourceDescriptor->AddHardwareType( HWTypeHCOVI, boardInfo );

		vector< std::string >	hcoviPrefixes;
		hcoviPrefixes.push_back( "VI" );
		HCOVIResourceDescriptor->SetPrefixes( hcoviPrefixes );

        RegisterResource( HCOVIResourceDescriptor );
    }

    // clear usage map (used in ganging)
    memset(UsageMap, char(-1), sizeof(UsageMap));


    // Config
    RegisterProperty (HCOVIPRConfigV       = new HCOVI_PR_CONFIG_V()    );
    RegisterProperty (HCOVIPRConfigI       = new HCOVI_PR_CONFIG_I()    );
    RegisterProperty (HCOVIPRConfigMode    = new HCOVI_PR_CONFIG_MODE() );
    RegisterProperty (                       new HCOVI_PR_CONFIG_SETUP());
#if 0
    RegisterProperty (new CONFIG_M1D               (VI_PR_CONFIG_M1D,               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_READ_ONLY)));
    RegisterProperty (new CONFIG_S1D               (VI_PR_CONFIG_S1D,               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new CONFIG_PINS              (VI_PR_CONFIG_PINS,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
#endif

    // Connect
    RegisterProperty (HCOVIPRSwitchMode                  = new HCOVI_PR_SWITCH_MODE()    ); 
    RegisterProperty (HCOVIPRConnectPath                 = new HCOVI_PR_CONNECT_PATH()   ); 
    RegisterProperty (HCOVIPRHSConnectMode               = new HCOVI_PR_HS_CONNECT_MODE()); 
    RegisterProperty (HCOVIPRLSConnectMode               = new HCOVI_PR_LS_CONNECT_MODE()); 
    RegisterProperty (HCOVIPRGateState                   = new HCOVI_PR_GATE_STATE()     ); 
    RegisterProperty (                                     new HCOVI_PR_CONNECT_SETUP()  ); 

    // Trigger
    RegisterProperty (HCOVIPRMeasureTrigStatusStart      = new HCOVI_PR_MEASURE_TRIGGER_STATUS_START());
    RegisterProperty (HCOVIPRMeasureTrigStatusStep       = new HCOVI_PR_MEASURE_TRIGGER_STATUS_STEP());
    RegisterProperty (HCOVIPRMeasureTrigSyncRefStart     = new HCOVI_PR_MEASURE_TRIGGER_SYNCREF_START());
    RegisterProperty (HCOVIPRMeasureTrigSyncRefStep      = new HCOVI_PR_MEASURE_TRIGGER_SYNCREF_STEP());
    RegisterProperty (HCOVIPRMeasureTrigSyncRefLineStart = new HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START());
    RegisterProperty (HCOVIPRMeasureTrigSyncRefLineStep  = new HCOVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP());
    RegisterProperty (                                     new HCOVI_PR_TRIGGER_CONNECT());

    // Compensation
    RegisterProperty (HCOVIPRCompensationVType           = new HCOVI_PR_COMPENSATIONV_TYPE()      ); 
    RegisterProperty (HCOVIPRCompensationVCLoad          = new HCOVI_PR_COMPENSATIONV_CLOAD()     ); 
    RegisterProperty (                                     new HCOVI_PR_BANDWIDTHV_SETUP()        ); 
    RegisterProperty (                                     new HCOVI_PR_DEFAULT_BANDWIDTH()       ); 
    RegisterProperty (HCOVIPRBandwidthT1                 = new HCOVI_PR_BANDWIDTH_T1()            ); 
    RegisterProperty (HCOVIPRBandwidthT2                 = new HCOVI_PR_BANDWIDTH_T2()            ); 
    RegisterProperty (HCOVIPRBandwidthGain               = new HCOVI_PR_BANDWIDTH_GAIN()          ); 
    RegisterProperty (                                     new HCOVI_PR_BANDWIDTH_FACTORS_SETUP ()); 

    // Rail
    RegisterProperty (HCOVIPRVRailMax                    = new HCOVI_PR_VRAIL_MAX()); 
    RegisterProperty (HCOVIPRVRailMin                    = new HCOVI_PR_VRAIL_MIN()); 
    RegisterProperty (                                     new HCOVI_PR_RAILSV_SETUP());
                                                         
    // Force                                             
    RegisterProperty (HCOVIPRVForce                      = new HCOVI_PR_VFORCE()                                        );
    RegisterProperty (HCOVIPRVForceRange                 = new HCOVI_PR_VFORCE_RANGE()                                  );
    RegisterProperty (HCOVIPRMeasureVRange               = new HCOVI_PR_MEASURE_VRANGE()                                );
    RegisterProperty (HCOVIPRMeasureIRange               = new HCOVI_PR_MEASURE_IRANGE()                                );
    RegisterProperty (HCOVIPRVClampMin                   = new HCOVI_PR_VCLAMP( VI_PR_VCLAMP_MIN,     HCOVI_VCLAMP_MIN ));
    RegisterProperty (HCOVIPRVClampMax                   = new HCOVI_PR_VCLAMP( VI_PR_VCLAMP_MAX,     HCOVI_VCLAMP_MAX ));
    RegisterProperty (HCOVIPRIForce                      = new HCOVI_PR_IFORCE()                                        );
    RegisterProperty (HCOVIPRIForceRange                 = new HCOVI_PR_IRANGE( VI_PR_IFORCE_RANGE,   HCOVI_MIN_IRANGE ));
    RegisterProperty (HCOVIPRIClampMin                   = new HCOVI_PR_ICLAMP_MIN()                                     );
    RegisterProperty (HCOVIPRIClampMax                   = new HCOVI_PR_ICLAMP_MAX()                                     );
    RegisterProperty (HCOVIPRForceType                   = new HCOVI_PR_FORCE_TYPE()                                     );
    RegisterProperty (                                     new HCOVI_PR_FORCEV_SETUP()                                   );
    RegisterProperty (                                     new HCOVI_PR_FORCEI_SETUP()                                   );
    
    // Measure
    RegisterProperty (HCOVIPRInvalidMeasureValue         = new HCOVI_PR_INVALID_MEASURE_VALUE()        );
    RegisterProperty (HCOVIPRMeasureType                 = new HCOVI_PR_MEASURE_TYPE()                 );
    RegisterProperty (HCOVIPRMeasureMode                 = new HCOVI_PR_MEASURE_MODE()                 );
    RegisterProperty (HCOVIPRMeasureSamples              = new HCOVI_PR_MEASURE_SAMPLES()              );
    RegisterProperty (HCOVIPRMeasureDelay                = new HCOVI_PR_MEASURE_DELAY()                );    
    RegisterProperty (HCOVIPRMeasureSamplesAverageCount  = new HCOVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT());
    RegisterProperty (HCOVIPRMeasureFilterType           = new HCOVI_PR_MEASURE_FILTER_TYPE()          );
    RegisterProperty (HCOVIPRMeasureFilterFreq           = new HCOVI_PR_MEASURE_FILTER_FREQUENCY()     );
    RegisterProperty (HCOVIPRMeasureMethod               = new HCOVI_PR_MEASURE_METHOD()               );  
    RegisterProperty (                                     new HCOVI_PR_MEASURE_SETUP ()               );
    RegisterProperty (                                     new HCOVI_PR_MEASURE_INITIALIZE ()          );
    RegisterProperty (                                     new HCOVI_PR_MEASURE_CLEAR ()               );
    RegisterProperty (                                     new HCOVI_PR_READ_MEASURE_COUNT ()          );  
    RegisterProperty (HCOVIPRReadMeasureAverage          = new HCOVI_PR_READ_MEASURE_AVERAGE ()        );  
    RegisterProperty (                                     new HCOVI_PR_READ_MEASURE_SAMPLES ()        );  

#if 0
    RegisterProperty (new MEASURED_UNREAD_COUNT_M1D(VI_PR_MEASURED_UNREAD_COUNT_M1D,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new MEASURED_M1D             (VI_PR_MEASURED_M1D,             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + /*UTL_PROPERTY_WITHOUT_CACHE + */UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new MEASURED_M2D             (VI_PR_MEASURED_M2D,             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + /*UTL_PROPERTY_WITHOUT_CACHE + */UTL_PROPERTY_WITHOUT_VALIDATE)));
#endif

    // Misc
    RegisterProperty (HCOVIPRTimeout                     = new HCOVI_PR_TIMEOUT()             ); 
    RegisterProperty (HCOVIPRAccuracy                    = new HCOVI_PR_ACCURACY()            );
    RegisterProperty (                                     new HCOVI_PR_WAIT_FOR_CHARGE()     );
    RegisterProperty (                                     new HCOVI_PR_WAIT()                );
    RegisterProperty (                                     new HCOVI_PR_INITIALIZE()          );
    RegisterProperty (                                     new HCOVI_PR_ALARM_STATUS()        );  
    RegisterProperty (                                     new HCOVI_PR_DUTY_CYCLE_CREDIT()   );
                                                                                              
    RegisterProperty (                                     new HCOVI_PR_ABUS_CONNECT_QUERY()  );
    RegisterProperty (                                     new HCOVI_PR_ABUS_CONNECT_SETUP()  );

    // to support pkgTools, etc..
    RegisterProperty (new VI_LEVELS_INTERPRETER         (this, HWTypeHCOVI));
    RegisterProperty (HCOVIPinTypeInterpreter            = new HCOVI_PIN_TYPE_INTERPRETER	(this, HWTypeHCOVI));
    RegisterProperty (new VI_MCL_EXECUTIVE 		(this, HWTypeHCOVI));

                                                           

#if 0
//GDT?    RegisterProperty (new MEASURED_TYPE_M1D        (VI_PR_MEASURED_MODE_M1D,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_DIFFV_M1D       (VI_PR_MEASURED_DIFFV_M1D,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_V_M1D           (VI_PR_MEASURED_V_M1D,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_I_M1D           (VI_PR_MEASURED_I_M1D,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_READ_M1D        (VI_PR_MEASURED_READ_M1D,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new VMEASURED_RANGE_M1D      (VI_PR_VMEASURED_RANGE_M1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new IMEASURED_RANGE_M1D      (VI_PR_IMEASURED_RANGE_M1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_SAMPLES_M1D     (VI_PR_MEASURED_SAMPLES_M1D,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
//GDT?    RegisterProperty (new MEASURED_PERIOD_M1D      (VI_PR_MEASURED_PERIOD_M1D,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                                      
                                                                      
//    RegisterProperty (new FORCE_V_M1D              (VI_PR_FORCE_V_M1D,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new FORCE_I_M1D              (VI_PR_FORCE_I_M1D,              (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new DEBUG_TRACE_S            (VI_PR_DEBUG_TRACE_S,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new DEBUG_TRACE_M1D          (VI_PR_DEBUG_TRACE_M1D,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
#endif

    // get pointer to hcovi legacy driver
    hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);

    // get point to the delay mananger
    delayMgr = ::HCOVIDriver->GetDelayManager();
    
    // get pointer to the property manager
    hcoviPropertyMgr = ::HCOVIDriver->GetPropertyManager();

	// Register the GDT:
    RegisterGDTInstrument (new HCOVI_GDT_Instrument(HWTypeHCOVI));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HCOVI_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HCOVI_DRIVER::InitializeEntirePropertyCache ()
{
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HCOVI_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Events processing:
void HCOVI_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch ( driver_event )
    {
        
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            InitializeEntirePropertyCache ();
            hcovi->AllBoardInit();
            break;
        case UTL_DRIVER_EVENT_POWER_CYCLED:
	    {
		InitializeEntirePropertyCache ();
		hcovi->AllBoardInit();
	    
		// after initializing, restore ganging/pintype setup
		memset(UsageMap, char(-1), sizeof(UsageMap)); 
		list<PinTypeInfo>::iterator iter;
		for (iter=PinTypeInfoList.begin(); iter!=PinTypeInfoList.end(); iter++ )
		{
		    utl_IPinML pins         = (*iter).Pins;
		    int        num_channels = (*iter).NumChannels;
		    double     ICCMax       = (*iter).ICCMax;
		    double     max_cs;
		    HCOVIPinTypeInterpreter->SetParallel(pins, num_channels, ICCMax, max_cs);
		}
	    }
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: 
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;  
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	    // after this event, PackageTool invokes HCOVI_PIN_TYPE_INTERPRETER::Write() with pt_struct.DoReset set
	    // which forces resetting/clearing the ganged channel info

	    // below is ifdef-ed out intentionally; left here as a note
#ifdef done_in_HCOVI_PIN_TYPE_INTERPRETER_Write_Method
	    memset(UsageMap, char(-1), sizeof(UsageMap));
	    hcovi->ParallelReset();                      
	    PinTypeInfoList.clear();
#endif
            break;  
        case UTL_DRIVER_EVENT_END_OF_TEST:
            {
            ConnID = 0;  // Used in abus connection manager.
            }
        default:
            break;
    }
}


extern "C" UTL_DRIVER* get_hcovi_driver_instance()
{
    if ( !HCOVIDriver )
        HCOVIDriver = new HCOVI_DRIVER();


    //    memset (ClearMeasurementsBySlots, 0, sizeof (ClearMeasurementsBySlots)); -- kjin
    return HCOVIDriver;
}

// GDT Initialize
void HCOVI_GDT_Instrument::InitializeSpecific (void)
{
	// Register the panel:
	RegisterPanel ("hcovi", VI_GDT_PANEL_MAIN, 
    		new UTL_GDT_PANEL ("GDT_HCOVI_Link", "hcovi.xml", "HCOVI", GetHardwareType()));

	// Load force type enum
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		0,	"VI_FORCE_V",		VI_FORCE_V);
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		1,	"VI_FORCE_I",		VI_FORCE_I);

	// Load connect path enum
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT);	
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	1,	"VI_TO_ABUS",  			VI_TO_ABUS);
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	2,	"VI_DISCONNECTED",		UTL::VI_DISCONNECTED);

	// Load	connect mode HS enum
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 2,	"VI_MODE_REMOTE_HIZ",	VI_MODE_REMOTE_HIZ);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 3,	"VI_MODE_VM",			VI_MODE_VM);

	// Load connect LS mode enums
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);

	// Load gate state enum
	LoadEnum (VI_GDT_PR_GATE_STATE,		0,	"VI_GATE_ON",			VI_GATE_ON);
	LoadEnum (VI_GDT_PR_GATE_STATE,		1,	"VI_GATE_OFF_LOZ",		VI_GATE_OFF_LOZ);	
	LoadEnum (VI_GDT_PR_GATE_STATE,		2,	"VI_GATE_OFF_HIZ",		VI_GATE_OFF_HIZ);

	//	Load switch mode enum
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	1, "VI_SWITCH_HOT",	 VI_SWITCH_HOT);

	// Load measure types
	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_UNDEFINED",	VI_MEASURE_UNDEFINED);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", 			VI_MEASURE_V);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  2, "VI_MEASURE_I", 			VI_MEASURE_I);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  3, "VI_MEASURE_VDIFF", 		VI_MEASURE_VDIFF);

	// Load measure method enum
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL);
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",		MEASURE_SERIAL);

	// Load filter type enum
	LoadEnum (VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS);

	// Load compensation type enum
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	0, "VI_COMP_MIN_SETTLING_TIME",	VI_COMP_MIN_SETTLING_TIME);
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	1, "VI_COMP_MIN_OVERSHOOT",	 	VI_COMP_MIN_OVERSHOOT);
}
