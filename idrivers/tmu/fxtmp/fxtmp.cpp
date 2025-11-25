//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FXTMP.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical FXTMP  instrument driver wrappers the existing driver in /vobs/ltx_drivers/msd/etic.

// 
// IMPLEMENTATION:
// FXTMP_IDRIVER in managed by the UTL driver managers and used by the generic TMU driver.
// Properties that implement generic property IDs.
// Execute property FXTMP_PR_EXECUTE_M1.22nd February 2012
// 
// 2010-1-4 krl performance changes
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//#define UNUSED_VALIDATION_CODE

#define TPA 1   // required to pick up definition of evReg
#include "msd/etic/EVm_TMU.h"
#undef TPA

#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLBurstSupport.h"
#include "fxtmp.h"
#include "xs/XS_Plid.h"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include "hwp.h"
#include <algorithm>
#define COMPILE_DEBUG_CODE 0
using namespace UTL;
using namespace std;

#define FXTMP_NAME          "fxtmp"
#define FXTMP_GENERIC_NAME  "tmu"
#define FXTMP_VERSION       "fix_later"  // BUILD_ID
int msd_status = MSD_OK;

#define UTL_FXTMP_MAX_DIGITAL_CHANNELS 1024
#define UTL_FXTMP_MAX_ANALOG_CHANNELS    12
#define UTL_FXTMP_MAX_CHANNELS         1024

#define MAX_V_BUF1_RANGE 100.0
#define MIN_V_BUF1_RANGE -15.0
#define MAX_V_BUF2_RANGE 25.0
#define MIN_V_BUF2_RANGE -5.0
#define MAX_V_DIR_RANGE 2.5
#define MIN_V_DIR_RANGE -2.5

#define MAX_V_BUF1_HYST_RANGE 2.0
#define MIN_V_BUF1_HYST_RANGE 0.40
#define MAX_V_BUF2_HYST_RANGE 0.50
#define MIN_V_BUF2_HYST_RANGE 0.10
#define MAX_V_DIR_HYST_RANGE 0.10
#define MIN_V_DIR_HYST_RANGE 0.02

#define MAX_FILTER_FREQ 1.0e7

#define CHECK_MSD_STATUS(a)  if (msd_status != MSD_OK)  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, (a), NO_SITES, UTL_VOID, __FILE__, __LINE__);

namespace
{
const int MAX_CAGE_SLOTS     = 32;

FXTMP_DRIVER  			*FXTMPDriver		  = NULL;
UTL_PROPERTY_MANAGER	*fxtmpPropertyManager = NULL;
UTL_DELAY_MANAGER 		*DelayManager		  = UTL_DELAY_MANAGER::GetDelayManager();
int                      HWTypeFXTMP          = UTL_INVALID_HARDWARE_TYPE;

/// Base class for TMU resource descriptor classes. 
/** The resource names have _A, _B, _TRIG suffixes and the relationship with
    the IUs is 3:1. */
// Act as cache for SetTrigger instruction.
PinML LatestTriggerPins;
PinML LatestRefPins;
}

// Hold the value of the 1st fxtmp resource number
int first_fxtmp_instance = 0;

//////////////////// Start Measure Stuff ////////////////////////////////////
std::vector<fxtmp_meas_element*> MeasElementVector;
FloatM1D      StartMeasureResultM1D(1, 0.0);    // Gets resized before use.
FloatM2D StartMeasureResultM2D(1, 1, 0.0);  // Gets resized before use.
utl_IPinML    StartMeasurePins;
int           StartMeasureValidResult = 0;  // 0 - Invalid, 1 - M1D valid, 2 - M2D valid
UnsignedM1D StartMeasureSamples(1, 1);
unsigned      trig_types = 0;


// Default to UTL_TMU_START_USER, only UTL_TMU_START_MEASURE does special stuff
static UTL_TMU_START_TYPE SaveStartType = UTL_TMU_START_USER;

int		FXTMP_DRIVER::HWTypeFXTMP  	= 0;
int		FXTMP_DRIVER::HWTypeFX1 	= 0;
int		FXTMP_DRIVER::HWTypeFX2 	= 0;
int		FXTMP_DRIVER::HWTypeFXHV 	= 0;
int		FXTMP_DRIVER::HWTypeFXHS 	= 0;

std::vector<int> ValidHWTypeV;  // To hold the HWTypes to filter the pins.
//     Max Freq count        FXTMP  FX1	    FX2	    FXHV   FXHS
const double MaxEValues[] = { 80.e6, 300.e6, 400.e6, 70.e6, 800.e6 };
std::vector<double> MaxExpectedFreqs(MaxEValues, MaxEValues + 5);

#define dbreak(a) if (BREAK_FLAG) EV_BreakPoint(a);

void GateNeedsDelay(int instance);

//
// this is just a holding structure for some per-channel information that gets generated
// as part of MEASURE_COUNT_SETUP::Write
struct channelInfo
{
    UTL::SITE m_site;
    int m_instance;
    int m_patgen;
    int m_range;
    bool m_usePrescaler;
    double m_gateTime;
    double m_resolution;
    int m_pulseCount;

    channelInfo()
    {
    }

    channelInfo(UTL::SITE site, int instance, int patgen, int range, bool usePrescaler, double gateTime) :
    m_site(site), m_instance(instance), m_patgen(patgen), m_range(range), m_usePrescaler(usePrescaler), 
            m_gateTime(gateTime),
            m_resolution(1 / gateTime), m_pulseCount(0)
    {
    }
};

// global data struct, yuck! 
// this holds setup info and results from the last MEASURE_COUNT_SETUP call.
static std::map<int, channelInfo> MeasureCountChannels;

// Properties.

// instantiation and Initialization
FXTMP_DRIVER::FXTMP_DRIVER() :
        UTL_DRIVER(FXTMP_NAME, FXTMP_GENERIC_NAME, FXTMP_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeFXTMP  = RegisterHardwareType("FXTMU");
    HWTypeFX1    = RegisterHardwareType("FX1");
    HWTypeFX2    = RegisterHardwareType("FX2");
    HWTypeFXHV   = RegisterHardwareType("FXHV");
    HWTypeFXHS   = RegisterHardwareType("FXHS");
    }

////////////////////////////////////////////////////////////////////////
//
// GDT Class
//
// Define the GDT class here to be used up by this physical driver
//
////////////////////////////////////////////////////////////////////////
class FXTMP_GDT_Instrument: public UTL_SYS_TMU_GDT_Instrument
{

public:

    FXTMP_GDT_Instrument(int hw_type) :
            UTL_SYS_TMU_GDT_Instrument(hw_type)
	{ 
        Set_Fxtmp_Rsrc(first_fxtmp_instance);
	}

	~FXTMP_GDT_Instrument()
    {
    }

    virtual void InitializeSpecific(void);

};


void FXTMP_GDT_Instrument::InitializeSpecific(void)
{
    const char *xmlFile = "FXTMP.xml";

	//  register the first GDT panel for the hardware type

    RegisterPanel(FXTMP_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_FXTMP_Link1", xmlFile, "FXTMP", GetHardwareType()));
 
	//
 	//	register the all possible enum values for this physical GDT instrument
	//
 
	//	Measure type enums
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 0, "TMU_MEASURE_FREQUENCY", TMU_MEASURE_FREQUENCY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 1, "TMU_MEASURE_DUTY_CYCLE", TMU_MEASURE_DUTY_CYCLE);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 2, "TMU_MEASURE_PERIOD", TMU_MEASURE_PERIOD);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 3, "TMU_MEASURE_DELAY", TMU_MEASURE_DELAY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 4, "TMU_MEASURE_RISE_TIME", TMU_MEASURE_RISE_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 5, "TMU_MEASURE_FALL_TIME", TMU_MEASURE_FALL_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 6, "TMU_MEASURE_DIGITIZED", TMU_MEASURE_DIGITIZED);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 7, "TMU_MEASURE_PULSE_WIDTH", TMU_MEASURE_PULSE_WIDTH);

	//	digitize mode enums
    LoadEnum(TMU_GDT_PR_DIGITIZE_MODE, 0, "TMU_DIGITIZE_ABSOLUTE", TMU_DIGITIZE_ABSOLUTE);
    LoadEnum(TMU_GDT_PR_DIGITIZE_MODE, 1, "TMU_DIGITIZE_RELATIVE", TMU_DIGITIZE_RELATIVE);

	//	trigger type enums
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 0, "TMU_TRIGGER_IMMEDIATE", TMU_TRIGGER_IMMEDIATE);
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 1, "TMU_TRIGGER_ON_PIN", TMU_TRIGGER_ON_PIN);
   	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE, 	2,	"TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );

	//start edge enums
    LoadEnum(TMU_GDT_PR_START_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_START_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//start digital comparator enums
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);

	//start direct comparator enums
    LoadEnum(TMU_GDT_PR_START_DIRECT_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_START_DIRECT_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);

	//start filter  enums
    LoadEnum(TMU_GDT_PR_START_FILTER_TYPE, 0, "TMU_FILTER_BYPASS", TMU_FILTER_BYPASS);
    LoadEnum(TMU_GDT_PR_START_FILTER_TYPE, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);

	//start connect  enums
    LoadEnum(TMU_GDT_PR_START_CONNECT_PATH, 0, "TMU_DIRECT_TO_DUT", TMU_DIRECT_TO_DUT);
    LoadEnum(TMU_GDT_PR_START_CONNECT_PATH, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);
    LoadEnum(TMU_GDT_PR_START_CONNECT_PATH, 2, "TMU_DISCONNECTED", TMU_DISCONNECTED);

	//Mux Mode enums
    LoadEnum(TMU_GDT_PR_MUX_MODE, 0, "TMU_NON_MUXED", TMU_NON_MUXED);
    LoadEnum(TMU_GDT_PR_MUX_MODE, 1, "TMU_DUAL_MUXED", TMU_DUAL_MUXED);

	//stop edge enums
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//stop digital comparator enums
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);

	//stop direct comparator enums
    LoadEnum(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);

	//stop filter  enums
    LoadEnum(TMU_GDT_PR_STOP_FILTER_TYPE, 0, "TMU_FILTER_BYPASS", TMU_FILTER_BYPASS);
    LoadEnum(TMU_GDT_PR_STOP_FILTER_TYPE, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);

	//stop connect  enums
    LoadEnum(TMU_GDT_PR_STOP_CONNECT_PATH, 0, "TMU_DIRECT_TO_DUT", TMU_DIRECT_TO_DUT);
    LoadEnum(TMU_GDT_PR_STOP_CONNECT_PATH, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);
    LoadEnum(TMU_GDT_PR_STOP_CONNECT_PATH, 2, "TMU_DISCONNECTED", TMU_DISCONNECTED);

	//trigger edge enums
    LoadEnum(TMU_GDT_PR_TRIGGER_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_TRIGGER_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//trigger filter  enums
    LoadEnum(TMU_GDT_PR_TRIGGER_FILTER_TYPE, 0, "TMU_FILTER_BYPASS", TMU_FILTER_BYPASS);
    LoadEnum(TMU_GDT_PR_TRIGGER_FILTER_TYPE, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);

	//trigger connect  enums
    LoadEnum(TMU_GDT_PR_TRIGGER_CONNECT_PATH, 0, "TMU_DIRECT_TO_DUT", TMU_DIRECT_TO_DUT);
    LoadEnum(TMU_GDT_PR_TRIGGER_CONNECT_PATH, 1, "TMU_FILTER_LOW_PASS", TMU_FILTER_LOW_PASS);
    LoadEnum(TMU_GDT_PR_TRIGGER_CONNECT_PATH, 2, "TMU_DISCONNECTED", TMU_DISCONNECTED);

}
//##############################################################################
//##############################################################################
//
//    UTILITY ROUTINES  Enumeration tranlators etc
//
//##############################################################################
//##############################################################################

MSD_TMU_EDGE convert_utl_msd_edge(TMU_EDGE_TYPE edge)
    {
    switch (edge)
        {
        case TMU_RISING_EDGE:
            return MSD_TMU_RISING_EDGE;
        case TMU_FALLING_EDGE:
            return MSD_TMU_FALLING_EDGE;
        default:
            return MSD_TMU_RISING_EDGE;
        }
    }

MSD_TMU_ARM convert_utl_msd_arm(TMU_TRIGGER_TYPE type)
    {
    switch (type)
        {
        case TMU_TRIGGER_IMMEDIATE:
            return MSD_TMU_ARM_IMMEDIATELY;
        case TMU_TRIGGER_ON_PIN:
            return MSD_TMU_ARM_ON_DIGITAL_CHANNEL;
        case TMU_TRIGGER_ON_SYNCREF:
            return MSD_TMU_ARM_ON_PATTERN_TRIGGER;
        default:
            return MSD_TMU_ARM_IMMEDIATELY;
        }
    }

enum MSD_TMU_DIGITIZE convert_utl_msd_digitize(TMU_DIGITIZE_MODE mode)
    {
    switch (mode)
        {
        case TMU_DIGITIZE_ABSOLUTE:
            return MSD_TMU_ABSOLUTE;
        case TMU_DIGITIZE_RELATIVE:
            return MSD_TMU_RELATIVE;
        default:
            return MSD_TMU_ABSOLUTE;
        }
    }

enum MSD_TMU_INPUT convert_utl_msd_input(TMU_COMPARATOR state)
    {
    switch (state)
        {
        case TMU_CMP_LOW:
            return MSD_TMU_CMPLO_INPUT;
        case TMU_CMP_HIGH:
            return MSD_TMU_CMPHI_INPUT;
        default:
            return MSD_TMU_CMPHI_INPUT;
        }
    }

// For the purposes of this conversion, 0 = start and 1 = stop
enum MSD_TMU_DIGITAL_DIRECTION convert_utl_msd_direction(TMU_DELAY_DIRECTION dir, int type)
    {
    switch (dir)
        {
        case TMU_DELAY_INPUT_TO_INPUT:
            return MSD_TMU_DIGITAL_RECEIVE;
        case TMU_DELAY_INPUT_TO_OUTPUT:
            return (type == 0) ? MSD_TMU_DIGITAL_RECEIVE : MSD_TMU_DIGITAL_DRIVE;
        case TMU_DELAY_OUTPUT_TO_INPUT:
            return (type == 0) ? MSD_TMU_DIGITAL_DRIVE : MSD_TMU_DIGITAL_RECEIVE;
        case TMU_DELAY_OUTPUT_TO_OUTPUT:
            return MSD_TMU_DIGITAL_DRIVE;
        default:
            return MSD_TMU_DIGITAL_RECEIVE;
        }
    }

#if UNUDED_CODE
enum MSD_TMU_FILTER convert_utl_msd_filter (FloatS filterInput)
    {
    if (filterInput == UTL_VOID) return(MSD_TMU_FILTER_NONE);
    else if (filterInput <= 100001) return(MSD_TMU_FILTER_100KHZ);
    else if (filterInput <= 1000010) return(MSD_TMU_FILTER_1MHZ);
    else if (filterInput <= 10000100) return(MSD_TMU_FILTER_10MHZ);
    else return(MSD_TMU_FILTER_NOT_SPECIFIED);	// Error condition
}
#endif

#if COMPILE_DEBUG_CODE
void PrintTMUStatus()
    {
    MSD_TMU_INPUT startCompType;
    MSD_TMU_DIGITAL_DIRECTION startChanType;
    MSD_TMU_EDGE startEdgeType;
    MSD_TMU_INPUT stopCompType;
    MSD_TMU_DIGITAL_DIRECTION stopChanType;
    MSD_TMU_EDGE stopEdgeType;
    MSD_TMU_EDGE armEdgeType;

    msd_status = EVm_GetTMUStatus(&startCompType, &startChanType, &startEdgeType, &stopCompType,
                                  &stopChanType, &stopEdgeType, &armEdgeType);

    if (msd_status != MSD_OK)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Legacy driver error in PrintTMUStatus.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    cout << "TMU Status : " << startCompType << startChanType << startEdgeType << stopCompType << stopChanType << stopEdgeType << armEdgeType << endl;

    }

void PrintTMUMeasStatus()
    {
    MSD_TMU_MEASURE meas_type;
    MSD_TMU_ARM arm_mode;
    int arm_pin;
    int periods;
    unsigned samples;
    int event_delay;
    float time_delay;

    msd_status = EVm_GetTMUMeasStatus(&meas_type, &arm_mode, &arm_pin, &periods, &samples, &event_delay, &time_delay );

    if (msd_status != MSD_OK)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Legacy driver error in PrintTMUMeasStatus.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    cout << "TMU Measure Status :" << meas_type << arm_mode << arm_pin << periods << samples << event_delay << time_delay << endl;
    }
#endif

fxtmp_meas_element::~fxtmp_meas_element()
    {
    }

fxtmp_meas_element::fxtmp_meas_element(PinM& dpin, PinM& rpin, PinM& tpin, int tmask,
                                       int pindex,
                                       bool site_serial, bool pin_serial)
        {
        DigPinML = dpin;
        if (rpin.Valid())
            RefPinML = rpin;
        if (tpin.Valid())
            TrigPinML = tpin;
        numpins = 1;
        pinIndex[0] = pindex;
        tmuMask = tmask;
    siteSerialize = site_serial;
    pinSerialize = pin_serial;
        }

#if UNUDED_CODE // Unused constructors
fxtmp_meas_element::fxtmp_meas_element (const fxtmp_meas_element& me)
        {
        DigPinML = me.DigPinML;
    if (me.RefPinML.Valid()) RefPinML = me.RefPinML;
    if (me.TrigPinML.Valid()) TrigPinML = me.TrigPinML;
        numpins = me.numpins;
        for (int i = 0; i < me.numpins; i++)
    {
            pinIndex[i] = me.pinIndex[i];
    }
        tmuMask = me.tmuMask;
        siteSerialize = me.siteSerialize;
        pinSerialize = me.pinSerialize;
        }

fxtmp_meas_element::fxtmp_meas_element ()
        {
        tmuMask = 0;
        siteSerialize = false;
        }

fxtmp_meas_element::fxtmp_meas_element (int tmask, bool site_serial, bool pin_serial)
        {
        tmuMask = tmask;
        siteSerialize = site_serial;
        pinSerialize = pin_serial;
        }
#endif

// Need to delete the fxtmp_meas_elements the vector points to in order to
// deallocate the dynamic pins it contains

void release_MeasElementVector()
    {
    std::vector<fxtmp_meas_element*>::iterator me_ptr;

    for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
        delete *me_ptr;
    }

#if COMPILE_DEBUG_CODE
void dump_fxtmp_measure_element_array()
    {
    std::vector<fxtmp_meas_element*>::iterator me_ptr;

    int i = 0;

    for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
        {
        cout << "Measure Vector[" << i++ << "]" << endl;
        cout << "    Dig          " << (*me_ptr)->DigPinML << endl;
        cout << "    Ref          " << (*me_ptr)->RefPinML << endl;
        cout << "    Trig         " << (*me_ptr)->TrigPinML << endl;
        cout << "    mask         " << hex <<(*me_ptr)->tmuMask << endl;
        cout << "    site_serial  " << (*me_ptr)->siteSerialize << endl;
        cout << "    pin_serial   " << (*me_ptr)->pinSerialize << endl;
        cout << "    numpins      " << (*me_ptr)->numpins;
        cout << " [ ";
        for (i = 0; i < (*me_ptr)->numpins; i++)
            cout << " " << (*me_ptr)->pinIndex[i];
        cout << " ] " << endl;
        }
    }
#endif

bool is_fxtmp_pin(int res)
{
    int resType = UTL_RESOURCE_MANAGER::instance()->GetLegacyResourceType(res);
    if (!((resType == EVc_LogicPin) || (resType == EVc_HighSpeedPin)))
    {
    return ((res >= first_fxtmp_instance) && (res <= first_fxtmp_instance + 11));
    }
    return false;
}

#if COMPILE_DEBUG_CODE
StringS resource_to_fx_chan_name(int res)
    {
    if (!is_fxtmp_pin (res))
        return ("Digital Pin");

    switch (res - first_fxtmp_instance)
        {
        case 0: return ("FXTMU1_A");
        case 1: return ("FXTMU1_B");
        case 2: return ("FXTMU1_TRIG");
        case 3: return ("FXTMU2_A");
        case 4: return ("FXTMU2_B");
        case 5: return ("FXTMU2_TRIG");
        case 6: return ("FXTMU3_A");
        case 7: return ("FXTMU3_B");
        case 8: return ("FXTMU3_TRIG");
        case 9: return ("FXTMU4_A");
        case 10: return ("FXTMU4_B");
        case 11: return ("FXTMU4_TRIG");
        }
    return ("Unknown");
    }

void dump_pin_info(const utl_IPinML& pins)
    {
    utl_IPinMLIter piter;

    int pgid = pins.GetPgid();

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int res, ht, inst, mod, slot, chan, pg, idx, pt, site, fx;

        res = (*piter).GetResource();
        ht = (*piter).GetHardwareType();
        inst = (*piter).GetInstance();
        slot = (*piter).GetBoardSlot();
        chan = (*piter).GetBoardChannel();
        pg = (*piter).GetPgid();
        idx = (*piter).GetPinIndex();
        pt = (*piter).GetPinTypeID();
        site = (*piter).GetSite();
        fx = FXTMPDriver->GetHardwareType();

        StringS pn = (*piter).GetPinName();

        StringS cn = resource_to_fx_chan_name(res);

        cout << "\t  " << pn << " [ " << cn << "]: pgid " << pgid << " res " << res << " ht " << ht << " inst " << inst << " slot " << slot << " chan " << chan << " pg " << pg << " idx " << idx << " pt " << pt << " site " << site << " fx " << fx << endl;
        }
    }


void dump_pin_info_piter(utl_IPinMLIter piter)
    {
    int res, ht, inst, mod, slot, chan, pg, idx, pt, site, fx;
    
    res = (*piter).GetResource();
    ht = (*piter).GetHardwareType();
    inst = (*piter).GetInstance();
    slot = (*piter).GetBoardSlot();
    chan = (*piter).GetBoardChannel();
    pg = (*piter).GetPgid();
    idx = (*piter).GetPinIndex();
    pt = (*piter).GetPinTypeID();
    site = (*piter).GetSite();
    fx = FXTMPDriver->GetHardwareType();
    
    StringS pn = (*piter).GetPinName();
    
    StringS cn = resource_to_fx_chan_name(res);
    
    cout << pn << "[ " << cn << "]:  res " << res << " ht " << ht << " inst " << inst << " slot " << slot << " chan " << chan << " pg " << pg << " idx " << idx << " pt " << pt << " site " << site << " fx " << fx << endl;
    }
#endif

bool ReleaseParallelTmuPins()
    {
    bool release_ok = true;

    if (!MeasElementVector.empty())
        {
        release_MeasElementVector();
        MeasElementVector.clear();
        }

    return (release_ok);
    }

// This routine checks for all pins to be fxtmp type

bool all_fxtmp_pins(const utl_IPinML& pins)
    {
    //dump_pin_info(pins);

    utl_IPinMLIter piter;
    bool all_fxtmp = true;
    int ht = FXTMPDriver->GetHardwareType();
    int pht = 0;

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        pht = (*piter).GetHardwareType();
        
        if (pht != ht)
            all_fxtmp = false;
        }
    return (all_fxtmp);
    }


//-----------------------------------------------------------------------------------------------------
//---------------------------            1. Connect Section:                ---------------------------
//-----------------------------------------------------------------------------------------------------
// 
////////////////////////////////////////////////////////////////////////////////
////////   CONNECT   ///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class FXTMP_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_CONNECT_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
#ifdef UNUSED_VALIDATION_CODE
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


class FXTMP_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    FXTMP_PR_CONNECT_PATH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, UTL::TMU_DISCONNECTED)
        {
        AddConstraint(TMU_DIRECT_TO_DUT);
        AddConstraint(TMU_BUFFERED_TO_DUT);
        AddConstraint(TMU_DISCONNECTED);           
        }   
};


////////////////////////////////////////////////////////////////////////////////
////////////   SET RANGE   /////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class FXTMP_PR_RANGE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_RANGE_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(UTL::TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))
    {
    }

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    // This validate is called during the validate mode
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

class FXTMP_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_RANGE_VMAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};
    


class FXTMP_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_RANGE_VMIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};



////////////////////////////////////////////////////////////////////////////////
/////////   SET FILTER   ///////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class FXTMP_PR_FILTER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_FILTER_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(UTL::TMU_PR_FILTER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


class FXTMP_PR_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_FILTER_TYPE>
{
public:
    FXTMP_PR_FILTER_TYPE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_FILTER_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, TMU_FILTER_BYPASS)
        {
            AddConstraint(TMU_FILTER_BYPASS); 
            AddConstraint(TMU_FILTER_LOW_PASS);                           
        }
};


class FXTMP_PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_FILTER_FREQUENCY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = FXTMP_MIN_EXP_FREQ;
        max = FXTMP_MAX_EXP_FREQ;
    }
};



//-----------------------------------------------------------------------------------------------------
//---------------------------            2. Levels Section:                 ---------------------------
//-----------------------------------------------------------------------------------------------------
// 
// 
////////////////////////////////////////////////////////////////////////////////
//////////   SET V LEVELS   ////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class FXTMP_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_VLEVELS_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(UTL::TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

class FXTMP_PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VOH(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};

class FXTMP_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VOH_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};

class FXTMP_PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};

class FXTMP_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VOL_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};

class FXTMP_PR_VTRIG: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VTRIG(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};

class FXTMP_PR_VTRIG_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_VTRIG_HYST(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
    {
        min = FXTMP_MIN_VOLTAGE;
        max = FXTMP_MAX_VOLTAGE;
    }
};


////////////////////////////////////////////////////////////////////////////////
/////////   COMPARE STATE    ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class FXTMP_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE>
{
public:
    FXTMP_PR_CMP_VSTATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE>(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, TMU_CMP_STATE_LOW)
        {
            AddConstraint(TMU_CMP_STATE_LOW); 
            AddConstraint(TMU_CMP_STATE_HIGH);                       
        }
#if 0 // QQQ bogus validation. won't ever be called
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
#endif
#ifdef UNUSED_VALIDATION_CODE
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
#endif
    void Read(const utl_IPinML& pins, TMUCMPStateM1D& value);
};


class FXTMP_PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>
{
public:
    FXTMP_PR_TEST_STATE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>(propertyId, usageFlags, UTL_FXTMP_MAX_ANALOG_CHANNELS, TM_NOTEST)
        {
            AddConstraint(TM_PASS); 
            AddConstraint(TM_FAIL);   
            AddConstraint(TM_NOTEST); 
        }
};

class FXTMP_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_TEST_CMP_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(UTL::TMU_PR_TEST_CMP_SETUP,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
#ifdef UNUSED_VALIDATION_CODE
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


//-----------------------------------------------------------------------------------------------------
//---------------------------            3. Trigger Section:                ---------------------------
//-----------------------------------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////
//////////   TRIGGER SETUP   ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class FXTMP_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_TRIGGER_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

class FXTMP_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE>
{
public:
    FXTMP_PR_TRIGGER_TYPE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, TMU_TRIGGER_IMMEDIATE)
        {
        AddConstraint(TMU_TRIGGER_IMMEDIATE); 
        AddConstraint(TMU_TRIGGER_ON_PIN);                           
        AddConstraint(TMU_TRIGGER_ON_SYNCREF);
        }
};

class FXTMP_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    FXTMP_PR_TRIGGER_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, TMU_RISING_EDGE)
    {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
    }
};


class FXTMP_PR_TRIGGER_SYNC: public UTL_PROPERTY_STRING_PM1D
{
public:
    FXTMP_PR_TRIGGER_SYNC(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRING_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, "")
    {
    }
    bool Validate(const utl_IPinML& pins, const StringM1D &value) const
                  {
        return true;
    }  // need implementation
    bool Validate(const utl_IPinML& pins, const StringM &value) const
                  {
        return true;
    }  // need implementation
};

// class FXTMP_PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_PM1D{
// public:
// 	FXTMP_PR_TRIGGER_SYNC_LINE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
//         : UTL_PROPERTY_INT_PM1D (propertyId , usageFlags , UTL_FXTMP_MAX_CHANNELS, -1) {}   
// };

////////////////////////////////////////////////////////////////////////////////
//////////   TRIGGER DELAY SETUP   /////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class FXTMP_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FXTMP_PR_TRIGGER_DELAY_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_DELAY_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
    }
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

class FXTMP_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_TRIGGER_TIME_DELAY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, FXTMP_MIN_TRIGGER_TIME_DELAY)
    {
    }
    void GetConstraints(double& min, double& max) const  //
        {
        min = 0.0;
        max = FXTMP_MAX_TRIGGER_TIME_DELAY;
        }
};

class FXTMP_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_TRIGGER_EVENT_DELAY(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0)
    {
    }
    void GetConstraints(unsigned& min, unsigned& max) const  //
        {
        min = FXTMP_MIN_TRIGGER_EVENT_DELAY;
        max = FXTMP_MAX_TRIGGER_EVENT_DELAY;
        }
};

//----------------------------            Trigger Mode                   -----------------------

class FXTMP_PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE>
{
public:
    FXTMP_PR_MEASURE_TRIGGER_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_TRIGGER_NOW)
	{
		AddConstraint(UTL::TMU_TRIGGER_NOW);
		AddConstraint(UTL::TMU_TRIGGER_START);
	}
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Frequency measurement by count
//
class FXTMP_PR_DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_DIGITAL_FREQ_COUNT(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 1000)
    {
    }

    void GetConstraints(unsigned int & min, unsigned int & max) const  //
    {
        min = 0;
        max = 0xffffffff;
    }

    void Read(const utl_IPinML& pins, UnsignedM1D& invalue)
    {
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter(invalue, piter);

        for (piter = pins.Begin(); !piter.End(); piter++)
            (*viter) = GetCache((*piter).GetInstance());

        if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 0;
            return;
        }
	} // void Read (const utl_IPinML& pins,   UnsignedM1D& invalue  )
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Frequency measurement gate time
//
class FXTMP_READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_READ_GATE_TIME(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0)
    {
    }

    void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);

        for (piter = pins.Begin(); !piter.End(); piter++)
            (*viter) = GetCache((*piter).GetInstance());

        if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 0;
            return;
        }
    }  // void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
};

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Frequency measurement gate time
//
class FXTMP_PR_READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_READ_RESOLUTION(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0)
    {
    }

    void Read(const utl_IPinML& pins, FloatM1D& invalue)
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
            (*viter) = GetCache((*piter).GetInstance());

        if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = 0;
            return;
        }

    } // void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
};

//-----------------------------------------------------------------------------------------------------
//---------------------------            4. Measure Section:                ---------------------------
//-----------------------------------------------------------------------------------------------------

class FXTMP_PR_START: public UTL_PROPERTY_INT_PINML
{
public:
    FXTMP_PR_START(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }

    void Write(const utl_IPinML& pins, const int& value);
};

// class FXTMP_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
// {
// public:   
// 	FXTMP_PR_WAIT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
//            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, false ) {}

//     void Read (const utl_IPinML& pins, BoolM1D& value); 
// };

class FXTMP_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
    FXTMP_PR_INVALID_MEASURE_VALUE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL_FAIL_VALUE)
    {
    }

};


class FXTMP_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    FXTMP_PR_MEASURE_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }
    
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    // The following attributes carry setup information to the Read properties that
    // execute or finish the last measurement.
    static bool              LastMeasureStarted;
    static TMUMeasureTypeS   LastMeasureType;  
};

class FXTMP_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE>
{
public:
    FXTMP_PR_MEASURE_TYPE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_MEASURE_DELAY)
        {
        AddConstraint(TMU_MEASURE_FREQUENCY);
        AddConstraint(TMU_MEASURE_DUTY_CYCLE);
        AddConstraint(TMU_MEASURE_PERIOD);
        AddConstraint(TMU_MEASURE_DELAY);
        AddConstraint(TMU_MEASURE_RISE_TIME);
        AddConstraint(TMU_MEASURE_FALL_TIME);
        AddConstraint(TMU_MEASURE_DIGITIZED);
        AddConstraint(TMU_MEASURE_PULSE_WIDTH);
        AddConstraint(TMU_MEASURE_FREQUENCY_COUNTER);
        }   
};


class FXTMP_PR_START_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
    FXTMP_PR_START_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_CMP_HIGH)
        {
        AddConstraint(TMU_CMP_HIGH);
        AddConstraint(TMU_CMP_LOW);
        }   
};

class FXTMP_PR_STOP_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
    FXTMP_PR_STOP_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_CMP_HIGH)
        {
        AddConstraint(TMU_CMP_HIGH);
        AddConstraint(TMU_CMP_LOW);
        }   
};


class FXTMP_PR_START_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    FXTMP_PR_START_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_RISING_EDGE)
        {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
        }   
};

class FXTMP_PR_STOP_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    FXTMP_PR_STOP_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_RISING_EDGE)
        {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE);
        }   
};


class FXTMP_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_SAMPLES(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 1)
    {
    }
    void GetConstraints(unsigned int & min, unsigned int& max) const  //
        {
        min = 1; 
        max = FXTMP_MAX_SAMPLES;
        }
};

class FXTMP_PR_EXPECTED_FREQ: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_EXPECTED_FREQ(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const  //
        {
        min = FXTMP_MIN_EXP_FREQ; 
        max = FXTMP_MAX_EXP_FREQ;
        }
};


class FXTMP_PR_EVENTS: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_EVENTS(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 1)
    {
    }
    void GetConstraints(unsigned int & min, unsigned int& max) const  //
        {
        min = 1; 
        max = FXTMP_MAX_EVENTS;
        }
};


class FXTMP_PR_DELAY_DIRECTION: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DELAY_DIRECTION>
{
public:
    FXTMP_PR_DELAY_DIRECTION(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DELAY_DIRECTION>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_DELAY_INPUT_TO_OUTPUT)
        {
        AddConstraint(TMU_DELAY_INPUT_TO_INPUT);
        AddConstraint(TMU_DELAY_INPUT_TO_OUTPUT);
        AddConstraint(TMU_DELAY_OUTPUT_TO_INPUT);
        AddConstraint(TMU_DELAY_OUTPUT_TO_OUTPUT);
        }   
};

class FXTMP_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE>
{
public:
    FXTMP_PR_DIGITIZE_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_DIGITIZE_ABSOLUTE)
        {
        AddConstraint(TMU_DIGITIZE_ABSOLUTE);
        AddConstraint(TMU_DIGITIZE_RELATIVE);
        }   
};

class FXTMP_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    FXTMP_PR_TIMEOUT_BOOL(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, false)
    {
    }

    void Read(const utl_IPinML& pins, BoolM1D& value);
};

class FXTMP_PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
    FXTMP_PR_READ_STATUS(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_STATUS_MEASURING)
    {
    }

    void Read(const utl_IPinML& pins, TMUStatusM1D& invalue)
    {
        utl_IPinMLIter piter = pins.Begin();
        utl_IRWEnumM1DIter viter(invalue, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
                *viter = GetCache((*piter).GetInstance());
        }
};

class FXTMP_PR_READ_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    FXTMP_PR_READ_SAMPLES(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags)
    {
    }
    void Read(const utl_IPinML& pins, FloatM2D& invalue);
};

class FXTMP_PR_READ_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_READ_AVERAGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0.0)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class FXTMP_PR_READ_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_READ_MIN(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0.0)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class FXTMP_PR_READ_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_READ_MAX(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0.0)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class FXTMP_PR_READ_STDDEV: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    FXTMP_PR_READ_STDDEV(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0.0)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class FXTMP_PR_READ_EVENT_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_READ_EVENT_COUNT(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 0)
    {
    }
    void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//////////   Misc   ////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class FXTMP_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    FXTMP_PR_TIMEOUT(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, 1.0)
    {
    }
    void GetConstraints(double& min, double& max) const //
    {
        min = 0.0;
        max = 120.0;
    }
};

class FXTMP_PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE>
{
public:
    FXTMP_PR_MUX_MODE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE>(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, UTL::TMU_NON_MUXED)
    {
    }
};

class FXTMP_PR_PRESCALER: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    FXTMP_PR_PRESCALER(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, UTL_FXTMP_MAX_CHANNELS, 1)
    {
    }

    bool Validate(const utl_IPinML& pins, const UnsignedM1D& invalue) const;
#ifdef UNUSED_VALIDATION_CODE
    bool Validate (int hw_type, int pin_index, const UnsignedM1D& invalue) const;
#endif
#if 0 // Cache only Property
    void Write (const utl_IPinML& pins, UnsignedM1D& invalue);
#endif
};

//-----------------------------------------------------------------------------------------------------
//---------------------------            global pointers                          ---------------------
//-----------------------------------------------------------------------------------------------------

// global pointers to the properties.

static FXTMP_PR_CONNECT_PATH*        FXTMPPRConnectPath = NULL;
static FXTMP_PR_RANGE_VMAX*          FXTMPPRMaxVRange   = NULL;
static FXTMP_PR_RANGE_VMIN*          FXTMPPRMinVRange   = NULL;
static FXTMP_PR_FILTER_TYPE*         FXTMPPRFilterType  = NULL;
static FXTMP_PR_FILTER_FREQUENCY*    FXTMPPRFilterFreq  = NULL;

static FXTMP_PR_VOH*                 FXTMPPRVoh        = NULL;
static FXTMP_PR_VOH_HYST*            FXTMPPRVohHyst    = NULL;
static FXTMP_PR_VOL*                 FXTMPPRVol        = NULL;
static FXTMP_PR_VOL_HYST*            FXTMPPRVolHyst    = NULL;
static FXTMP_PR_VTRIG*               FXTMPPRVTrig      = NULL;
static FXTMP_PR_VTRIG_HYST*          FXTMPPRVTrigHyst  = NULL;
static FXTMP_PR_CMP_VSTATE*          FXTMPPRCmpVState  = NULL;
static FXTMP_PR_TEST_STATE*          FXTMPPRTestState  = NULL;

static FXTMP_PR_TRIGGER_TYPE*        FXTMPPRTriggerType        = NULL;
static FXTMP_PR_TRIGGER_EDGE*        FXTMPPRTriggerEdge        = NULL;
static FXTMP_PR_TRIGGER_SYNC*        FXTMPPRTriggerSync        = NULL;
static FXTMP_PR_TRIGGER_TIME_DELAY*  FXTMPPRTriggerTimeDelay   = NULL;
static FXTMP_PR_TRIGGER_EVENT_DELAY* FXTMPPRTriggerEventDelay  = NULL;

//	Measure
static FXTMP_PR_INVALID_MEASURE_VALUE*  FXTMPPRInvalidMeasureValue = NULL; 
static FXTMP_PR_MEASURE_TYPE* 		FXTMPPRMeasureType	   = NULL;
static FXTMP_PR_START_COMPARATOR* 	FXTMPPRStartComparator	   = NULL;
static FXTMP_PR_STOP_COMPARATOR* 	FXTMPPRStopComparator	   = NULL;
static FXTMP_PR_START_EDGE* 		FXTMPPRStartEdge	   = NULL;
static FXTMP_PR_STOP_EDGE* 		FXTMPPRStopEdge	           = NULL;
static FXTMP_PR_DELAY_DIRECTION* 	FXTMPPRDelayDirection	   = NULL;
static FXTMP_PR_DIGITIZE_MODE* 		FXTMPPRDigitizeMode        = NULL;
static FXTMP_PR_EXPECTED_FREQ* 		FXTMPPRExpectedFreq        = NULL;

static FXTMP_PR_SAMPLES* 		FXTMPPRSamples	           = NULL;
static FXTMP_PR_EVENTS* 		FXTMPPREvents	           = NULL;

static FXTMP_PR_TIMEOUT_BOOL*           FXTMPPRTimeoutBool          = NULL;

static FXTMP_PR_READ_STATUS*            FXTMPPRReadStatus           = NULL;
static FXTMP_PR_READ_SAMPLES*           FXTMPPRReadSamples          = NULL;
static FXTMP_PR_READ_AVERAGE*           FXTMPPRReadAverage          = NULL;
static FXTMP_PR_READ_MIN*               FXTMPPRReadMin              = NULL;
static FXTMP_PR_READ_MAX*               FXTMPPRReadMax              = NULL;
static FXTMP_PR_READ_STDDEV*            FXTMPPRReadStddev           = NULL;
static FXTMP_PR_READ_EVENT_COUNT*       FXTMPPRReadEventCount       = NULL;

static FXTMP_PR_MEASURE_TRIGGER_MODE* 	FXTMPMeasureTriggerMode	    = NULL;
static FXTMP_PR_DIGITAL_FREQ_COUNT*     FXTMPPulseCount	  	    = NULL;
static FXTMP_READ_GATE_TIME*            FXTMPGateTime	  	    = NULL;
static FXTMP_PR_READ_RESOLUTION*        FXTMPResolution	  	    = NULL;


static FXTMP_PR_TIMEOUT*       FXTMPPRTimeout       = NULL;
static FXTMP_PR_MUX_MODE*      FXTMPPRMuxMode       = NULL;
static FXTMP_PR_PRESCALER*     FXTMPPRPrescaler     = NULL;


////////////////////////////////////////////////////////////////////////////////
////////   CONNECT   ///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool FXTMP_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&) value;
    
    // Make sure all of the pins are fxtmp pins
    if (!all_fxtmp_pins(pins))  
    {
        // TMU_DIGITAL_TO_DUT path used with digital pins. The combination has meaning for GX1x instruments only.
        // Should be silently ignored elsewhere.
        if (st.Path == TMU_DIGITAL_TO_DUT || st.Path == TMU_DISCONNECTED) return true;

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Non fxtmp pin found in TMU Connect/Disconnect stmt", NO_SITES, UTL_VOID,
                        __FILE__,
                        __LINE__);
        return false;
    }
    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            return true;
        case UTL_TMU_CONNECT_TASK:
            if ((st.Path != TMU_DIRECT_TO_DUT) && (st.Path != TMU_BUFFERED_TO_DUT) && (st.Path != TMU_DISCONNECTED)
                && (st.Path != TMU_DIGITAL_TO_DUT))
                //if (!fxtmpPropertyManager->ValidateProperty (TMU_PR_CONNECT_PATH, pins, (st.Path)))
                return false;
            return true;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (TMU.Connect/Disconnect)", NO_SITES, UTL_VOID, __FILE__,
                            __LINE__);
    }
    return false;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            return true;
        case UTL_TMU_CONNECT_TASK:
            if ((st.Path != TMU_DIRECT_TO_DUT) && (st.Path != TMU_BUFFERED_TO_DUT) && (st.Path != TMU_DISCONNECTED)
                && (st.Path != TMU_DIGITAL_TO_DUT)) return false;
            return true;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (TMU.Connect/Disconnect)", hw_type, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}
#endif

void update_connect(const utl_IPinML& pins)
    {
    ev_multi_float      effreq, ermin, ermax;
    FloatS              ffreq, rmin, rmax;
    TMUConnectPathS     tmpPath;
    utl_IPinMLIter      piter;
    TMUFilterTypeM      ftype;
 
    int ppgid = 0;
    int instance = 0;
    int numpins = pins.GetNumPins();
    int pgid = pins.GetPgid();
    SITE site;

    for (int pindex = 0; pindex < numpins; pindex++)
        {
        // For all sites of this pin
        for (piter = pins.Begin(pindex); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            site = (*piter).GetSite();
            ppgid = (*piter).GetPgid();
            tmpPath = FXTMPPRConnectPath->GetCache(instance);

            //build the ev_multi_floats
            ftype = FXTMPPRFilterType->GetCache(instance);
            if (ftype == TMU_FILTER_BYPASS)
                ffreq = TR_NO_FLOAT;
            else
                ffreq = FXTMPPRFilterFreq->GetCache(instance);
            rmin  = FXTMPPRMinVRange->GetCache(instance);
            rmax  = FXTMPPRMaxVRange->GetCache(instance);

            effreq[site] = ffreq;
            ermin[site] = rmin;
            ermax[site] = rmax;
            }

        if (tmpPath == TMU_DIRECT_TO_DUT)
            {
            msd_status = EVm_ConnectTMUDirectPath(ppgid, effreq, ermin, ermax);
            msd_status |= EVm_ConnectTMUDutPath(ppgid);
            //cout << "Connect ["<< instance << "] TMU_DIRECT_TO_DUT - Freq: " << effreq << "  Min: " << ermin << "  Max: " << ermax << "Filter: " << ftype << endl;
            }
        else if (tmpPath == TMU_BUFFERED_TO_DUT)
            {
            msd_status = EVm_ConnectTMUBufferedPath(ppgid, effreq, ermin, ermax);
            msd_status |= EVm_ConnectTMUDutPath(ppgid);
            //cout << "Connect ["<< instance << "] TMU_BUFFERED_TO_DUT - Freq: " << effreq << "  Min: " << ermin << "  Max: " << ermax << "Filter: " << ftype << endl;
            }
        else if (tmpPath == TMU_DISCONNECTED)
            {
            msd_status = EVm_DisconnectTMUPath(ppgid);
            //cout << "Connect ["<< instance << "] TMU_DISCONNECTED" << "Filter: " << ftype << endl;
            }
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Connect/Disconnect)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        if (msd_status != MSD_OK)
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Legacy driver error in connect.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }


void FXTMP_PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&) value;
    int instance = 0;

    // TMU_DIGITAL_TO_DUT path used with digital pins. The combination has meaning for GX1x instruments only. 
    // Should be silently ignored elsewere.
    if (all_fxtmp_pins(pins))
    {
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
        {
        instance  = (*piter).GetInstance();
        FXTMPPRConnectPath->SetCache(instance, st.Path);
        }

    update_connect(pins);
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////   SET RANGE   /////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool FXTMP_PR_RANGE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter minRng(st.Min, piter);
    utl_IRFloatM1DIter maxRng(st.Max, piter);

    double minval, maxval;

    // Make sure all of the pins are fxtmp pins
    if (!all_fxtmp_pins(pins))  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Non fxtmp pin found in TMU.SetRange stmt", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        maxval = *maxRng;
        minval = *minRng;

        if ((maxval > MAX_V_BUF1_RANGE) || (maxval < MIN_V_BUF1_RANGE))
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "Invalid connection range max value.",
                            *piter,
                            "Value",
                            FloatS(maxval),
                            "Min constraint",
                            FloatS(MIN_V_BUF1_RANGE),
                            "Max constraint",
                            FloatS(MAX_V_BUF1_RANGE),
                            __FILE__,
                            __LINE__);
            return false;
            }

        if ((minval < MIN_V_BUF1_RANGE) || (minval < MIN_V_BUF1_RANGE))
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "Invalid connection range min value.",
                            *piter,
                            "Value",
                            FloatS(minval),
                            "Min constraint",
                            FloatS(MIN_V_BUF1_RANGE),
                            "Max constraint",
                            FloatS(MAX_V_BUF1_RANGE),
                            __FILE__,
                            __LINE__);
            return false;
            }

        if (maxval < minval)
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "Invalid connection range values, min > max.",
                            *piter,
                            "Min Value",
                            FloatS(minval),
                            "Max Value",
                            FloatS(maxval),
                            __FILE__,
                            __LINE__);
            return false;
        }
    }
    return true;
}
        

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_RANGE_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&) value;
    if (!FXTMPPRMaxVRange->Validate(hw_type, st.Max[pin_index]))
        return false;

    if (!FXTMPPRMinVRange->Validate(hw_type, st.Min[pin_index]))
        return false;

    return true;
    }
#endif

void FXTMP_PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_RANGE_STRUCT& st = (const UTL_TMU_RANGE_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter minRng(st.Min, piter);
    utl_IRFloatM1DIter maxRng(st.Max, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int      instance  = (*piter).GetInstance();  
        FXTMPPRMaxVRange->SetCache(instance, *maxRng);
        FXTMPPRMinVRange->SetCache(instance, *minRng);
        }
    update_connect(pins);
    }

////////////////////////////////////////////////////////////////////////////////
/////////   SET FILTER   ///////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool FXTMP_PR_FILTER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_TMU_FILTER_STRUCT& st = (const UTL_TMU_FILTER_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter maxFreq(st.Frequency, piter);
    double maxf;

    // Make sure all of the pins are fxtmp pins
    if (!all_fxtmp_pins(pins))  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Non fxtmp pin found in TMU.SetFilter stmt", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        maxf = *maxFreq;
        if (maxf > MAX_FILTER_FREQ)
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                             "Invalid connection filter max value.", 
                             *piter,          
                            "Value",
                            FloatS(maxf),
                            "Max constraint",
                            FloatS(MAX_FILTER_FREQ),
                            __FILE__,
                            __LINE__);
            return false;
        }
    }
    return true;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_FILTER_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_FILTER_STRUCT& st = (const UTL_TMU_FILTER_STRUCT&) value;
    return true;
}
#endif

void FXTMP_PR_FILTER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_FILTER_STRUCT& st = (const UTL_TMU_FILTER_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter setFreq(st.Frequency, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int      instance  = (*piter).GetInstance();  

        FXTMPPRFilterType->SetCache(instance, st.FilterType);
        FXTMPPRFilterFreq->SetCache(instance, *setFreq);
        }
    update_connect(pins);
    }

////////////////////////////////////////////////////////////////////////////////
/////////   PRESCALER VALUE   //////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

//    RegisterPropertyName (TMU_PR_PRESCALER,   		"Prescaler Value",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);	
bool FXTMP_PR_PRESCALER::Validate(const utl_IPinML& pins, const UnsignedM1D& value) const  //
    {
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter setPrescale(value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int scale_value = *setPrescale;
        switch (scale_value)
            {
            case 1:
                break;
            case 2:
                break;
            case 4:
                break;
            case 8:
                break;
            case 16:
                break;
            default:
                return false;
            }
        }
    return true;
    }

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_PRESCALER::Validate(int hw_type, int pin_index, const UnsignedM1D& value) const  //
    {
    return true;
    }
#endif

#if 0 // Cashe only property
void FXTMP_PR_PRESCALER::Write(const utl_IPinML& pins, UnsignedM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter setPrescale(value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();  

        FXTMPPRPrescaler->SetCache(instance, *setPrescale);
        }
    }
#endif

////////////////////////////////////////////////////////////////////////////////
/////////   COMPARE STATE    ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool FXTMP_PR_TEST_CMP_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_TEST_CMP_STRUCT& st = (const UTL_TMU_TEST_CMP_STRUCT&) value;
    utl_IPinMLIter piter;

    if (st.Type != TMU_CMP_VOLTAGE)
        {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                         "Only TMU_CMP_VOLTAGE compare type allowed", 
                         *piter,          
                        "Value",
                        st.Type,
                        __FILE__,
                        __LINE__);
        return false;
    }
    return true;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_TEST_CMP_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_TEST_CMP_STRUCT& st = (const UTL_TMU_TEST_CMP_STRUCT&) value;
    if (st.Type != TMU_CMP_VOLTAGE)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Only TMU_CMP_VOLTAGE compare type allowed",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return true;
}
#endif

void FXTMP_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TEST_CMP_STRUCT& st = (const UTL_TMU_TEST_CMP_STRUCT&) value;
          
    utl_IPinMLIter piter;
    //    TMUCMPStateS cstate;
    ev_multi_int   cstate;
    SITE site;

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();  
        int ppgid    = (*piter).GetPgid();
        site = (*piter).GetSite();

        // msd_status = EVm_GetCompareState(ppgid, cstate)

        if (cstate[site] == st.State)  // Will have to convert State name probably
            FXTMPPRTestState->SetCache(instance, TM_PASS);
        else
            FXTMPPRTestState->SetCache(instance, TM_FAIL);
        }
    }

#if 0 // QQQ bogus validation. won't ever be called
bool FXTMP_PR_CMP_VSTATE::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_TMU_TEST_CMP_STRUCT& st =(const UTL_TMU_TEST_CMP_STRUCT&) value;

    if (st.Type != TMU_CMP_VOLTAGE)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Only TMU_CMP_VOLTAGE compare type allowed", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
        }
    return true;
    }
#endif


#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_CMP_VSTATE::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_TEST_CMP_STRUCT& st = (const UTL_TMU_TEST_CMP_STRUCT&) value;
    if (st.Type != TMU_CMP_VOLTAGE)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Only TMU_CMP_VOLTAGE compare type allowed", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
        }
    return true;
    }
#endif

void FXTMP_PR_CMP_VSTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& value)
    {
    utl_IPinMLIter piter;
    ev_multi_int   cstate;
    //SITE site;
    //    utl_IRWBoolM1DIter viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();  
        int ppgid    = (*piter).GetPgid();
        //site = (*piter).GetSite();

        // msd_status = EVm_GetCompareState(ppgid, cstate)

        }
    }

////////////////////////////////////////////////////////////////////////////////
//////////   SET V LEVELS    ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


bool FXTMP_PR_VLEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_VLEVELS_STRUCT& st = (const UTL_TMU_VLEVELS_STRUCT&) value;
    utl_IPinMLIter piter;
    int      instance;
    FloatS   maxLvl, minLvl, hval, lval, trigval, lHystVal, hHystVal, trigHystVal;

    // Make sure all of the pins are fxtmp pins
    if (!all_fxtmp_pins(pins))  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Non fxtmp pin found in TMU Levels stmt", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    
    switch (st.Task)
        {  
        case UTL_TMU_VOH_TASK:  //
            {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                instance  = (*piter).GetInstance();  
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                hval = *vohVal;
                
                if ((hval > maxLvl) || (hval < minLvl))
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }


    	case UTL_TMU_VOH_HYST_TASK:  //
        {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter vohHyst(st.VohHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                hval = *vohVal;
                hHystVal = (*vohHyst / 2.0);

                if ((hval > maxLvl) || (hval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((hval + hHystVal > maxLvl) || (hval - hHystVal < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh hyst value.",
                                    *piter,
                                    "Value", FloatS(*vohHyst),
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }


    	case UTL_TMU_VOL_TASK:  //
        {
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                lval = *volVal;
                
                if ((lval > maxLvl) || (lval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol value.",
                                    *piter,
                                    "Value", lval,
                                    "Max constraint",
                                    maxLvl, __FILE__, __LINE__);
                    return false;
                }
            }
            return true;
        }


    	case UTL_TMU_VOL_HYST_TASK:  //
        {
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);
            utl_IRFloatM1DIter volHyst(st.VolHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                lval = *volVal;
                lHystVal = (*volHyst / 2.0);

                if ((lval > maxLvl) || (lval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol value.",
                                    *piter,
                                    "Value", lval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((lval + lHystVal > maxLvl) || (lval - lHystVal < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol hyst value.",
                                    *piter,
                                    "Value", FloatS(*volHyst),
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }


    	case UTL_TMU_VOHVOL_TASK:  //
        {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                hval = *vohVal;
                lval = *volVal;
                
                if ((hval > maxLvl) || (hval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((lval > maxLvl) || (lval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol value.",
                                    *piter,
                                    "Value", lval,
                                    "Max constraint",
                                    maxLvl, __FILE__, __LINE__);
                    return false;
                }

            }
            return true;
        }

#if 0 // no such API in tmu.cpp
        case UTL_TMU_VOHVOL_HYST_TASK:  //
        {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter vohHyst(st.VohHysteresis, piter);
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);
            utl_IRFloatM1DIter volHyst(st.VolHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                hval = *vohVal;
                hHystVal = (*vohHyst / 2.0);
                lval = *volVal;
                lHystVal = (*volHyst / 2.0);

                if ((hval > maxLvl) || (hval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((hval + hHystVal > maxLvl) || (hval - hHystVal < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid voh hyst value.",
                                    *piter,
                                    "Value", FloatS(*vohHyst),
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((lval > maxLvl) || (lval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol value.",
                                    *piter,
                                    "Value", lval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((lval + lHystVal > maxLvl) || (lval - lHystVal < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vol hyst value.",
                                    *piter,
                                    "Value", FloatS(*volHyst),
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }
#endif

        case UTL_TMU_VTRIG_TASK:  //
        {
            utl_IRFloatM1DIter vtrigVal(st.VtrigLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance = (*piter).GetInstance();
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                trigval = *vtrigVal;
                
                if ((hval > maxLvl) || (hval < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vtrig value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }

        case UTL_TMU_VTRIG_HYST_TASK:  //
        {
            utl_IRFloatM1DIter vtrigVal(st.VtrigLevel, piter);
            utl_IRFloatM1DIter vtrigHyst(st.VtrigHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                instance  = (*piter).GetInstance();  
                maxLvl = FXTMPPRMaxVRange->GetCache(instance);
                minLvl = FXTMPPRMinVRange->GetCache(instance);
                trigval = *vtrigVal;
                trigHystVal = (*vtrigHyst / 2.0);

                if ((hval > maxLvl) || (hval < minLvl))
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vtrig value.",
                                    *piter,
                                    "Value", hval,
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if ((hval + hHystVal > maxLvl) || (hval - hHystVal < minLvl))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid vtrig hyst value.",
                                    *piter,
                                    "Value", FloatS(*vtrigHyst),
                                    "Min constraint",
                                    minLvl, "Max constraint", maxLvl,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            return true;
        }


        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Set Levels)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_VLEVELS_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_VLEVELS_STRUCT& st = (const UTL_TMU_VLEVELS_STRUCT&) value;

    return true;
}
#endif


void FXTMP_PR_VLEVELS_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;
    utl_IPinMLIter piter;
    int      instance;
    FloatS   maxLvl, minLvl, hval, lval, trigval, lHystVal, hHystVal, trigHystVal;
    int pgid = pins.GetPgid();
    int ppgid = 0;

    switch (st.Task)
        {  
        case UTL_TMU_VOH_TASK:  //
            {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance(); 

                FXTMPPRVoh->SetCache(instance, *vohVal);

                msd_status = EVm_SetTMUVoh(ppgid, *vohVal);
                }
            }
            break;

        case UTL_TMU_VOH_HYST_TASK:  //
        {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter vohHyst(st.VohHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVoh->SetCache(instance, *vohVal);
                FXTMPPRVohHyst->SetCache(instance, *vohHyst);

                msd_status = EVm_SetTMUVoh(ppgid, *vohVal);
                msd_status |= EVm_SetTMUVohHyst(ppgid, *vohHyst);
                }
            }
            break;

        case UTL_TMU_VOL_TASK:  //
        {
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVol->SetCache(instance, *volVal);

                msd_status = EVm_SetTMUVol(ppgid, *volVal);
                }
            }
            break;

        case UTL_TMU_VOL_HYST_TASK:  //
        {
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);
            utl_IRFloatM1DIter volHyst(st.VolHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVol->SetCache(instance, *volVal);
                FXTMPPRVolHyst->SetCache(instance, *volHyst);

                msd_status = EVm_SetTMUVol(ppgid, *volVal);
                msd_status |= EVm_SetTMUVolHyst(ppgid, *volHyst);
                }
            }
            break;

        case UTL_TMU_VOHVOL_TASK:  //
        {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVoh->SetCache(instance, *vohVal);
                FXTMPPRVol->SetCache(instance, *volVal);

                msd_status = EVm_SetTMUVoh(ppgid, *vohVal);
                msd_status |= EVm_SetTMUVol(ppgid, *volVal);
                }
            }
            break;

#if 0 // no such API in tmu.cpp
        case UTL_TMU_VOHVOL_HYST_TASK:  //
            {
            utl_IRFloatM1DIter vohVal(st.VohLevel, piter);
            utl_IRFloatM1DIter vohHyst(st.VohHysteresis, piter);
            utl_IRFloatM1DIter volVal(st.VolLevel, piter);
            utl_IRFloatM1DIter volHyst(st.VolHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVoh->SetCache(instance, *vohVal);
                FXTMPPRVohHyst->SetCache(instance, *vohHyst);
                FXTMPPRVol->SetCache(instance, *volVal);
                FXTMPPRVolHyst->SetCache(instance, *volHyst);

                msd_status = EVm_SetTMUVoh(ppgid, *vohVal);
                msd_status |= EVm_SetTMUVohHyst(ppgid, *vohHyst);
                msd_status |= EVm_SetTMUVol(ppgid, *volVal);
                msd_status |= EVm_SetTMUVolHyst(ppgid, *volHyst);
                }
            }
            break;
#endif

    	case UTL_TMU_VTRIG_TASK:  //
            {
            utl_IRFloatM1DIter vtrigVal(st.VtrigLevel, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVTrig->SetCache(instance, *vtrigVal);

                msd_status = EVm_SetTMUVtrig(ppgid, *vtrigVal);
                }
            }
            break;

        case UTL_TMU_VTRIG_HYST_TASK:  //
        {
            utl_IRFloatM1DIter vtrigVal(st.VtrigLevel, piter);
            utl_IRFloatM1DIter vtrigHyst(st.VtrigHysteresis, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                ppgid = (*piter).GetPgid();
                instance = (*piter).GetInstance();  

                FXTMPPRVTrig->SetCache(instance, *vtrigVal);
                FXTMPPRVTrigHyst->SetCache(instance, *vtrigHyst);

                msd_status = EVm_SetTMUVtrig(ppgid, *vtrigVal);
                msd_status |= EVm_SetTMUVtrigHyst(ppgid, *vtrigHyst);
                }
            }
            break;


        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Set Levels)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    
    if (msd_status != MSD_OK)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Legacy driver error in setting TMU levels.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }


////////////////////////////////////////////////////////////////////////////////
//////////   TRIGGERS   ////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool FXTMP_PR_TRIGGER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    bool valid_type = true;
    bool valid_edge = false;
    bool valid_sync = true;

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:
            valid_type = fxtmpPropertyManager->ValidateProperty(TMU_PR_TRIGGER_TYPE, pins,
                                                                TMUTriggerTypeM1D(pins.GetNumPins(), TMUTriggerTypeM(st.Type)));
            valid_edge = fxtmpPropertyManager->ValidateProperty(TMU_PR_TRIGGER_EDGE, pins,
                                                                TMUEdgeTypeM1D(pins.GetNumPins(), TMUEdgeTypeM(st.Edge)));
            return (valid_type && valid_edge && pins.Valid());

    	case UTL_TMU_TRIGGER_ON_SYNC_TASK:
            valid_sync = fxtmpPropertyManager->ValidateProperty(TMU_PR_TRIGGER_SYNC, pins,
                                                                StringM1D(pins.GetNumPins(), st.SyncRef));
            return (valid_sync);
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_TRIGGER_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    bool valid_type = true;
    bool valid_edge = false;

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:
            valid_type = FXTMPPRTriggerType->Validate(hw_type, TMUTriggerTypeM(st.Type));
            valid_edge = FXTMPPRTriggerEdge->Validate(hw_type, TMUEdgeTypeM(st.Edge));
            return (valid_type && valid_edge);

    	case UTL_TMU_TRIGGER_ON_SYNC_TASK:
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Trigger)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    return false;
    }
#endif

void FXTMP_PR_TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;
    utl_IPinMLIter piter;

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:  //
        case UTL_TMU_TRIGGER_ON_SYNC_TASK:  //
            {
            LatestTriggerPins = st.TriggerPins;
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                FXTMPPRTriggerType->SetCache(instance, st.Type);
                FXTMPPRTriggerEdge->SetCache(instance, st.Edge);
                FXTMPPRTriggerSync->SetCache(instance, st.SyncRef);
                }
            break;
            }
        }
    }

//==============================================================================
//   Trigger Delay Setup
//==============================================================================

bool FXTMP_PR_TRIGGER_DELAY_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;

    switch (st.Task)
        {
    	case UTL_TMU_TIME_DELAY_TASK:
            return (fxtmpPropertyManager->ValidateProperty(TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay));

    	case UTL_TMU_EVENT_DELAY_TASK:
            return (fxtmpPropertyManager->ValidateProperty(TMU_PR_TRIGGER_EVENT_DELAY, pins, st.EventDelay));

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.TriggerDelay)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    return false;
    }
        
#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_TRIGGER_DELAY_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
            return (FXTMPPRTriggerTimeDelay->Validate(hw_type, st.TimeDelay[pin_index]));

        case UTL_TMU_EVENT_DELAY_TASK:
            return (FXTMPPRTriggerEventDelay->Validate(hw_type, st.EventDelay[pin_index]));
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.TriggerDelay)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}
#endif

void FXTMP_PR_TRIGGER_DELAY_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter time_iter(st.TimeDelay, piter);
    utl_IRUnsignedM1DIter event_iter(st.EventDelay, piter);
    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:  //
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                FXTMPPRTriggerTimeDelay->SetCache(instance, *time_iter);
                }
            break;
            }

        case UTL_TMU_EVENT_DELAY_TASK:  //
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                FXTMPPRTriggerEventDelay->SetCache(instance, *event_iter);
                }

            break;
            }
        }
    }

//******************************************************************************
//******************************************************************************
//   MEASURE SETUP ROUTINES
//******************************************************************************
//******************************************************************************

void MeasureDutyCycleSetup(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
    {
    int numpins = pins.GetNumPins();
    TMUEdgeTypeS Edge = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
    utl_IPinMLIter      piter;
    utl_IRFloatM1DIter ExpFreq_iter(st.ExpectedFreq, piter);

    UnsignedM1D tmpSamples(numpins, 1);
    if (st.Samples.Valid())
        tmpSamples = st.Samples;
    utl_IRUnsignedM1DIter Samples_iter = utl_IRUnsignedM1DIter(tmpSamples, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        double freq = *ExpFreq_iter;
        
        FXTMPPRMeasureType->SetCache(instance, st.Type);

        // MUX MODE
        if ((freq > 20e+6) && (freq <= 80e+6)) 
            {
            FXTMPPRMuxMode->SetCache(instance, TMU_DUAL_MUXED);
            //cout << "Setting Muxed mode TMU_DUAL_MUXED" << endl;
            }
        else
            {
            FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
            //cout << "Setting Muxed mode TMU_NON_MUXED" << endl;
            }
        
        // Prescaler is not used... set to one.
        FXTMPPRPrescaler->SetCache(instance, 1);
        FXTMPPRStartEdge->SetCache(instance, Edge);
        FXTMPPRSamples->SetCache(instance, *Samples_iter);
        }
    }

void MeasureDigitizeSetup(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
    {
    int numpins = pins.GetNumPins();
    utl_IPinMLIter      piter;
    
    // This sets up everything but the digitize mode and measure type
    MeasureDutyCycleSetup(pins, st);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        FXTMPPRMeasureType->SetCache(instance, st.Type);
        FXTMPPRDigitizeMode->SetCache(instance, st.Mode);
        // Prescaler is not used... set to one.
        FXTMPPRPrescaler->SetCache(instance, 1);
        }
    }

void MeasureFrequencySetup(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
    {
    int numpins = pins.GetNumPins();
    TMUEdgeTypeS Edge = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
    utl_IPinMLIter      piter;
    utl_IRFloatM1DIter ExpFreq_iter(st.ExpectedFreq, piter);

    UnsignedM1D tmpSamples(numpins, 1);
    if (st.Samples.Valid())
        tmpSamples = st.Samples;
    utl_IRUnsignedM1DIter Samples_iter = utl_IRUnsignedM1DIter(tmpSamples, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        double freq = *ExpFreq_iter;
        
        FXTMPPRMeasureType->SetCache(instance, st.Type);

        // MUX MODE
        if ((freq > 20e+6) && (freq <= 80e+6)) 
            {
            FXTMPPRMuxMode->SetCache(instance, TMU_DUAL_MUXED);
            //cout << "Setting Muxed mode TMU_DUAL_MUXED" << endl;
            }
        else
            {
            FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
            //cout << "Setting Muxed mode TMU_NON_MUXED" << endl;
            }
        
        FXTMPPRStartEdge->SetCache(instance, Edge);
        FXTMPPRSamples->SetCache(instance, *Samples_iter);
        }
    }

void MeasurePeriodSetup(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
    {
    // This sets up everything 
    MeasureFrequencySetup(pins, st);
    }

//----------------------------------------------------------------------
// NOTE:  For delay measurements the pins argument is the stop pin
//----------------------------------------------------------------------
void MeasureDelaySetup(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
    {
    int numpins = pins.GetNumPins();
    TMUDelayDirectionS DDir = st.Direction.Valid() ? st.Direction : TMUDelayDirectionS(TMU_DELAY_INPUT_TO_OUTPUT);
    utl_IPinMLIter      piter;
    utl_HWAttr HW_Types(ValidHWTypeV);

    UnsignedM1D tmpSamples(numpins, 1);
    if (st.Samples.Valid())
        tmpSamples = st.Samples;
    utl_IRUnsignedM1DIter Samples_iter = utl_IRUnsignedM1DIter(tmpSamples, piter);
    
    LatestRefPins = st.RefPins;

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        FXTMPPRMeasureType->SetCache(instance, st.Type);
        FXTMPPRStartEdge->SetCache(instance, st.StartEdge);
        FXTMPPRStartComparator->SetCache(instance, st.StartComparator);
        FXTMPPRStopEdge->SetCache(instance, st.StopEdge);
        FXTMPPRStopComparator->SetCache(instance, st.StopComparator);
        FXTMPPRDelayDirection->SetCache(instance, DDir);
        FXTMPPRSamples->SetCache(instance, *Samples_iter);
        FXTMPPRPrescaler->SetCache(instance, 1);
        FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
        }

    utl_IPinML irefpins = UTL_GetInternalPinML(LatestRefPins);
    irefpins.SetFilter(HW_Types);

    for (piter = irefpins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();  
        FXTMPPRMeasureType->SetCache(instance, st.Type);
        FXTMPPRStopEdge->SetCache(instance, st.StopEdge);
        FXTMPPRStopComparator->SetCache(instance, st.StopComparator);
        FXTMPPRDelayDirection->SetCache(instance, DDir);
        FXTMPPRSamples->SetCache(instance, *Samples_iter);
        FXTMPPRPrescaler->SetCache(instance, 1);
        FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
        }
    }



////////////////////////////////////////////////////////////////////////////////
//////////   MEASURE   /////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


//     bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//     bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
//     void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
bool FXTMP_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
    {
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    utl_IPinMLIter piter;
    int      instance;
    int numpins = pins.GetNumPins();
    bool res;
    utl_HWAttr HW_Types(ValidHWTypeV);

    switch (st.Task)
        {  
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:  //
        case UTL_TMU_MEASURE_RISETIME_TASK:  //
        {
        	if (st.Samples.Valid())
        	{
                if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples))
        			return false;
        	}
        	return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:  //
        case UTL_TMU_MEASURE_FALLTIME_TASK:  //
        {
        	if (st.Samples.Valid())
        	{
                if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples))
        			return false;
        	}
        	return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:  //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
        {
            if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(pins.GetNumPins(), TMUEdgeTypeM(st.StartEdge)))
                || !fxtmpPropertyManager->ValidateProperty(TMU_PR_START_COMPARATOR, pins, TMUComparatorM1D(pins.GetNumPins(), TMUComparatorM(st.StartComparator)))
                || !fxtmpPropertyManager->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D(pins.GetNumPins(), TMUComparatorM(st.StopComparator))))
                return false;
            if (st.Samples.Valid())
            {
                if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples))
                    return false;
            }
            return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
        case UTL_TMU_MEASURE_DELAY_TASK:  //
            {
            //----------------------------------------------------------------------
            // NOTE:  For delay measurements the pins argument is the stop pin
            //----------------------------------------------------------------------
            if (!pins.Valid())
                return false;
            if (!st.RefPins.Valid())
                return false;

            LatestRefPins = st.RefPins;

            utl_IPinML refpins = UTL_GetInternalPinML(LatestRefPins);
            refpins.SetFilter(HW_Types);

            if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_START_EDGE, refpins,
                                                        TMUEdgeTypeM1D(numpins, UTL::TMU_EDGE_TYPE(st.StartEdge))))
                return false;

            if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_START_COMPARATOR, refpins,
                                                        TMUComparatorM1D(numpins, UTL::TMU_COMPARATOR(st.StartComparator))))
                return false;

            if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_STOP_EDGE, pins,
                                                        TMUEdgeTypeM1D(numpins, UTL::TMU_EDGE_TYPE(st.StopEdge))))
                return false;

            if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins,
                                                        TMUComparatorM1D(numpins, UTL::TMU_COMPARATOR(st.StopComparator))))
                return false;

            if (st.Direction.Valid())
                {
                if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_DELAY_DIRECTION, pins,
                                           TMUDelayDirectionM1D(numpins, UTL::TMU_DELAY_DIRECTION(st.Direction))))
                    return false;
                }
            if (st.Samples.Valid())
                {
                utl_IRUnsignedM1DIter Samples_iter(st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
                for (piter = pins.Begin(); !piter.End(); piter++)
                    {
                    if (*Samples_iter > FXTMP_MAX_SAMPLES)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                         "Invalid Samples value.", 
                                         *piter,          
                                        "Value",
                                        UnsignedS(*Samples_iter),
                                        "Min constraint",
                                        UnsignedS(1),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_SAMPLES),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //
            {
            TMUDigitizeModeM1D dm_array(numpins, UTL::TMU_DIGITIZE_MODE(st.Mode));
            res = fxtmpPropertyManager->ValidateProperty(TMU_PR_DIGITIZE_MODE, pins, dm_array);
            if (!res)
                return false;

            utl_IRFloatM1DIter ExpFreq_iter(st.ExpectedFreq, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                if (*ExpFreq_iter > FXTMP_MAX_EXP_FREQ)
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                     "Invalid Expected Frequency value.", 
                                     *piter,          
                                    "Value",
                                    FloatS(*ExpFreq_iter),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(FXTMP_MAX_EXP_FREQ),
                                    __FILE__,
                                    __LINE__);
                }
            }

            if (st.Samples.Valid())
            {
                utl_IRUnsignedM1DIter Samples_iter(st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
                for (piter = pins.Begin(); !piter.End(); piter++)
                    {
                    if (*Samples_iter > FXTMP_MAX_DIGITIZE_EVENTS)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                         "Invalid Samples to Capture value.", 
                                         *piter,          
                                        "Value",
                                        UnsignedS(*Samples_iter),
                                        "Min constraint",
                                        UnsignedS(1),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_DIGITIZE_EVENTS),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                TMUEdgeTypeM1D se_array(numpins, UTL::TMU_EDGE_TYPE(st.StartEdge));
                res = fxtmpPropertyManager->ValidateProperty(TMU_PR_START_EDGE, pins, se_array);
                if (!res)
                    return false;
            }
            return true;
        }

        case UTL_TMU_MEASURE_PERIOD_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:  //
        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:  //
        {
            utl_IRFloatM1DIter ExpFreq_iter(st.ExpectedFreq, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                if ((*ExpFreq_iter > FXTMP_MAX_EXP_FREQ))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Invalid Expected Frequency value.",
                                    *piter,
                                    "Value",
                                    FloatS(*ExpFreq_iter),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(FXTMP_MAX_EXP_FREQ),
                                    __FILE__,
                                    __LINE__);
                }
            }

            if (st.Samples.Valid())
            {
                utl_IRUnsignedM1DIter Samples_iter(st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
                for (piter = pins.Begin(); !piter.End(); piter++)
                    {
                    if (*Samples_iter > FXTMP_MAX_PERIODS)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                         "Invalid Samples to Average value.", 
                                         *piter,          
                                        "Value",
                                        UnsignedS(*Samples_iter),
                                        "Min constraint",
                                        UnsignedS(1),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_PERIODS),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                TMUEdgeTypeM1D se_array(numpins, UTL::TMU_EDGE_TYPE(st.StartEdge));
                res = fxtmpPropertyManager->ValidateProperty(TMU_PR_START_EDGE, pins, se_array);
                if (!res)
                    return false;
            }
            return true;
        }

        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:  //
        {
            utl_IRFloatM1DIter ExpFreq_iter(st.ExpectedFreq, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                if (*ExpFreq_iter > FXTMP_MAX_EXP_FREQ)
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Invalid Expected Frequency value.",
                                    *piter,
                                    "Value",
                                    FloatS(*ExpFreq_iter),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(FXTMP_MAX_EXP_FREQ),
                                    __FILE__,
                                    __LINE__);
                }
            }

            if (st.Samples.Valid())
            {
                utl_IRUnsignedM1DIter Samples_iter(st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
                for (piter = pins.Begin(); !piter.End(); piter++)
                    {
                    if (*Samples_iter > FXTMP_MAX_DUTY_CYCLE_SAMPLES)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                         "Invalid Samples to Average value.", 
                                         *piter,          
                                        "Value",
                                        UnsignedS(*Samples_iter),
                                        "Min constraint",
                                        UnsignedS(1),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_DUTY_CYCLE_SAMPLES),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                TMUEdgeTypeM1D se_array(numpins, UTL::TMU_EDGE_TYPE(st.StartEdge));
                res = fxtmpPropertyManager->ValidateProperty(TMU_PR_START_EDGE, pins, se_array);
                if (!res)
                    return false;
            }
            return true;
        }

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Set Measure)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_MEASURE_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    bool res;

    switch (st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:  //
        case UTL_TMU_MEASURE_RISETIME_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:  //
        case UTL_TMU_MEASURE_FALLTIME_TASK:  //
            if (st.Samples.Valid())
            {
                if (!FXTMPPRSamples->Validate(hw_type, st.Samples[pin_index]))
                    return false;
            }
            return true;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:  //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
            if (!FXTMPPRStartEdge->Validate(hw_type, st.StartEdge))
                return false;
            if (!FXTMPPRStartComparator->Validate(hw_type, st.StartComparator))
                return false;
            if (!FXTMPPRStopComparator->Validate(hw_type, st.StopComparator))
                return false;
            if (st.Samples.Valid())
            {
                if (!FXTMPPRSamples->Validate(hw_type, st.Samples[pin_index]))
                    return false;
            }
            return true;

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
        case UTL_TMU_MEASURE_DELAY_TASK:  //
            if (!FXTMPPRStartEdge->Validate(hw_type, st.StartEdge))
                return false;
            if (!FXTMPPRStartComparator->Validate(hw_type, st.StartComparator))
                return false;
            if (!FXTMPPRStopEdge->Validate(hw_type, st.StopEdge))
                return false;
            if (!FXTMPPRStopComparator->Validate(hw_type, st.StopComparator))
                return false;
            if (st.Direction.Valid())
                {
                if (!FXTMPPRDelayDirection->Validate(hw_type, st.Direction))
                    return false;
                }
            if (st.Samples.Valid())
                {
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    if (st.Samples[*siter][pin_index] > FXTMP_MAX_SAMPLES)
                        {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                        "Invalid Samples to Average value.",
                                        hw_type,
                                        "Value",
                                        UnsignedS(st.Samples[*siter][pin_index]),
                                        "Min constraint",
                                        UnsignedS(0),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_SAMPLES),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            return true;

        ///////////////////////////////////////////////////////////////////////////////////////
        // Intentionally falling through to DutyCycle to validate expr freq, edge and samples
        ///////////////////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //
            {
            if (!FXTMPPRDigitizeMode->Validate(hw_type, st.Mode))
                return false;

            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                if (st.ExpectedFreq[*siter][pin_index] > 80e+6)
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Invalid Expected Frequency value.",
                                    hw_type,
                                    "Value",
                                    FloatS(st.ExpectedFreq[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(80e+6),
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            if (st.Samples.Valid())
            {
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    if (st.Samples[*siter][pin_index] > FXTMP_MAX_DIGITIZE_EVENTS)
                    {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                        "Invalid Samples to Capture value.",
                                        hw_type,
                                        "Value",
                                        UnsignedS(st.Samples[*siter][pin_index]),
                                        "Min constraint",
                                        UnsignedS(0),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_DIGITIZE_EVENTS),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                res = FXTMPPRStartEdge->Validate(hw_type, st.StartEdge);
                if (!res)
                    return false;
            }
            return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:  //
        case UTL_TMU_MEASURE_PERIOD_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:  //
        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
        {
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                if (st.ExpectedFreq[*siter][pin_index] > 80e+6)
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Invalid Expected Frequency value.",
                                    hw_type,
                                    "Value",
                                    FloatS(st.ExpectedFreq[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(80e+6),
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            if (st.Samples.Valid())
            {
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    if (st.Samples[*siter][pin_index] > FXTMP_MAX_PERIODS)
                    {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                        "Invalid Samples to Average value.",
                                        hw_type,
                                        "Value",
                                        UnsignedS(st.Samples[*siter][pin_index]),
                                        "Min constraint",
                                        UnsignedS(0),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_PERIODS),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                res = FXTMPPRStartEdge->Validate(hw_type, st.StartEdge);
                if (!res)
                    return false;
            }
            return true;
        }

        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:  //
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:  //
        {
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                if (st.ExpectedFreq[*siter][pin_index] > 80e+6)
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Invalid Expected Frequency value.",
                                    hw_type,
                                    "Value",
                                    FloatS(st.ExpectedFreq[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(0),
                                    "Max constraint",
                                    FloatS(80e+6),
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            if (st.Samples.Valid())
            {
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    if (st.Samples[*siter][pin_index] > FXTMP_MAX_DUTY_CYCLE_SAMPLES)
                    {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                        "Invalid Samples to Average value.",
                                        hw_type,
                                        "Value",
                                        UnsignedS(st.Samples[*siter][pin_index]),
                                        "Min constraint",
                                        UnsignedS(0),
                                        "Max constraint",
                                        UnsignedS(FXTMP_MAX_DUTY_CYCLE_SAMPLES),
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
            if (st.StartEdge.Valid())
            {
                res = FXTMPPRStartEdge->Validate(hw_type, st.StartEdge);
                if (!res)
                    return false;
            }
            return true;
        }

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Set Measure)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return true;
}
#endif

void FXTMP_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    int numpins = pins.GetNumPins();
    utl_HWAttr HW_Types(ValidHWTypeV);
    UnsignedM1D tmpSamples(numpins, 1);
    utl_IPinMLIter piter;

    switch (st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:  //
        case UTL_TMU_MEASURE_RISETIME_TASK:  //
        case UTL_TMU_MEASURE_FALLTIME_TASK:  //
        {
            if (st.Samples.Valid())
                tmpSamples = st.Samples;
            utl_IRUnsignedM1DIter Samples_iter = utl_IRUnsignedM1DIter(tmpSamples, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = (*piter).GetInstance();
                FXTMPPRMeasureType->SetCache(instance, st.Type);
                FXTMPPRSamples->SetCache(instance, *Samples_iter);
                FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
                // Prescaler is not used... set to one.
                FXTMPPRPrescaler->SetCache(instance, 1);
            }
        }
            break;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:  //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
        {
            if (st.Samples.Valid())
                tmpSamples = st.Samples;
            utl_IRUnsignedM1DIter Samples_iter = utl_IRUnsignedM1DIter(tmpSamples, piter);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = (*piter).GetInstance();
                FXTMPPRMeasureType->SetCache(instance, st.Type);
                FXTMPPRStartEdge->SetCache(instance, st.StartEdge);
                FXTMPPRStartComparator->SetCache(instance, st.StartComparator);
                FXTMPPRStopComparator->SetCache(instance, st.StopComparator);
                FXTMPPRSamples->SetCache(instance, *Samples_iter);
                FXTMPPRMuxMode->SetCache(instance, TMU_NON_MUXED);
                // Prescaler is not used... set to one.
                FXTMPPRPrescaler->SetCache(instance, 1);
            }
        }
            break;

        case UTL_TMU_MEASURE_DELAY_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
            MeasureDelaySetup(pins, st);
            break;

        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:  //
            MeasureFrequencySetup(pins, st);
            break;

        case UTL_TMU_MEASURE_PERIOD_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:  //
            MeasurePeriodSetup(pins, st);
            break;

        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:  //
            MeasureDutyCycleSetup(pins, st);
            break;

        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
            MeasureDigitizeSetup(pins, st);
            break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (TMU.Set Measure)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }


////////////////////////////////////////////////////////////////////////////////
//////////   START UTILITIES   /////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int TmuChanToTMU(int start, int stop, int trig)
    {
    bool installedTMU[NUM_FX1TMUS];

    if (UTL_PROPERTY_MANAGER::GetSimulation())
        {
        for (int i = 0; i < NUM_FX1TMUS; i++)
            installedTMU[i] = true;
        }
    else
        EVm_InstalledTMUs(installedTMU);

    int start_cage = start;
    int stop_cage = stop;
    int trig_cage = trig;
    
    if ((start_cage == 3) && (stop_cage == 3) && (trig_cage == 3) && installedTMU[3])
        return 3;
    if ((start_cage >= 2) && (stop_cage >= 2) && (trig_cage >= 2) && installedTMU[2])
        return 2;
    if ((start_cage == 1) && (stop_cage == 1) && (trig_cage == 1) && installedTMU[1])
        return 1;
    return 0;
    }

//------------------------------------------------------------------------------
// This routine returns true if there is no duplicate use of a tmu
//------------------------------------------------------------------------------
//
//  This routine needs to be rewritten taking into account the fxtmp boards that
//  are actually present.  i.e.  FXTMP1_A and chan 134 is illegal if there are 4
//  fxtmps in the system, but legal is there is only 1.
//------------------------------------------------------------------------------ 
bool CheckTmuParallelMeasOK(const utl_IPinML& pins, TMUMeasureTypeS mtype)
    {
    // All fxtmp pins should be OK
    if (all_fxtmp_pins(pins))
        return (true);

    utl_IPinMLIter      piter = pins.Begin();
    int instance = (*piter).GetInstance();
    bool fxtmp_start, fxtmp_ref, fxtmp_trig;
    int res, ref_res, trig_res;

    TMU_TRIGGER_TYPE    ttype      = FXTMPPRTriggerType->GetCache(instance);

    int cage, slot, ref_cage, ref_slot, trig_cage, trig_slot;
    int old_tmu, new_tmu, tmu_num;
    int mtype_val = mtype.GetScalarValue();

    utl_HWAttr HW_Types(ValidHWTypeV);

    if (ttype != TMU_TRIGGER_ON_PIN && (mtype != TMU_MEASURE_DELAY))  //Only one pin - start
        {
        old_tmu = 0;
        for (utl_IPinMLIter piter_start = pins.Begin(); !piter_start.End(); piter_start++)
            {
            res = (*piter_start).GetResource();
            if (is_fxtmp_pin(res))
            cage = (res - first_fxtmp_instance) / 3;
            else
                {
                slot = (*piter_start).GetBoardSlot();
                cage = (slot / (MAX_CAGE_SLOTS + 1));
                }
            new_tmu = 1 << cage;
            if (old_tmu & new_tmu)   // We're already using that tmu
                return false;
            old_tmu |= new_tmu;      // Mark it used
            }
        return true;
        }

    if (ttype == TMU_TRIGGER_ON_PIN && (mtype != TMU_MEASURE_DELAY))  //two pins - start, trig
        {
        old_tmu = 0;
        utl_IPinMLIter piter_start;
        utl_IPinMLIter piter_trig;

        utl_IPinML TrigIPins = UTL_GetInternalPinML(LatestTriggerPins);
        TrigIPins.SetFilter(HW_Types);

        for (piter_start = pins.Begin(), piter_trig = TrigIPins.Begin(); 
             !piter_start.End() && !piter_trig.End(); piter_start++, piter_trig++)
            {
            res = (*piter_start).GetResource();
            fxtmp_start = is_fxtmp_pin(res);
            trig_res = (*piter_trig).GetResource();
            fxtmp_trig = is_fxtmp_pin(trig_res);

            // START CHAN
            res = (*piter_start).GetResource();
            if (fxtmp_start)
            cage = (res - first_fxtmp_instance) / 3;
            else
                {
                slot = (*piter_start).GetBoardSlot();
                cage = (slot / (MAX_CAGE_SLOTS + 1));
                }

            // TRIG CHAN
            trig_res = (*piter_trig).GetResource();
            if (fxtmp_trig)
            trig_cage = (trig_res - first_fxtmp_instance) / 3;
            else
                {
                trig_slot = (*piter_trig).GetBoardSlot();
                trig_cage = (trig_slot / (MAX_CAGE_SLOTS + 1));
                }

            // If either channel is fxtmp, then both cages must be the same
            if (fxtmp_start || fxtmp_trig)
                {
                if (cage != trig_cage)
                    return false;
                else
                    tmu_num = cage;
                }
            else  // all digital chans
            tmu_num = TmuChanToTMU(cage, trig_cage, trig_cage);

                new_tmu = 1 << tmu_num;
            if (old_tmu & new_tmu)   // We're already using that tmu
                return false;
            old_tmu |= new_tmu;      // Mark it used
            }
        }
   
    if (ttype != TMU_TRIGGER_ON_PIN && (mtype == TMU_MEASURE_DELAY))  //two pins - start, ref
        {
        old_tmu = 0;
        utl_IPinMLIter piter_start;
        utl_IPinMLIter piter_ref;

        utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
        RefIPins.SetFilter(HW_Types);

        for (piter_start = pins.Begin(), piter_ref = RefIPins.Begin(); 
             !piter_start.End() && !piter_ref.End(); piter_start++, piter_ref++)
            {
            res = (*piter_start).GetResource();
            fxtmp_start = is_fxtmp_pin(res);
            ref_res = (*piter_ref).GetResource();
            fxtmp_ref = is_fxtmp_pin(ref_res);

            // START CHAN
            res = (*piter_start).GetResource();
            if (fxtmp_start)
            cage = (res - first_fxtmp_instance) / 3;
            else
                {
                slot = (*piter_start).GetBoardSlot();
                cage = (slot / (MAX_CAGE_SLOTS + 1));
                }

            // REF CHAN
            ref_res = (*piter_ref).GetResource();
            if (fxtmp_ref)
            ref_cage = (ref_res - first_fxtmp_instance) / 3;
            else
                {
                ref_slot = (*piter_ref).GetBoardSlot();
                ref_cage = (ref_slot / (MAX_CAGE_SLOTS + 1));
                }

            // If either channel is fxtmp, then both cages must be the same
            if (fxtmp_start || fxtmp_ref)
                {
                if (cage != ref_cage)
                    return false;
                else
                    tmu_num = cage;
                }
            else  // all digital chans
            tmu_num = TmuChanToTMU(cage, ref_cage, ref_cage);

                new_tmu = 1 << tmu_num;
            if (old_tmu & new_tmu)   // We're already using that tmu
                return false;
            old_tmu |= new_tmu;      // Mark it used
            }
        }

    if (ttype == TMU_TRIGGER_ON_PIN && (mtype == TMU_MEASURE_DELAY))  //three pins - start, ref, trig
        {
        old_tmu = 0;
        utl_IPinMLIter piter_start;
        utl_IPinMLIter piter_ref;
        utl_IPinMLIter piter_trig;

        utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
        RefIPins.SetFilter(HW_Types);

        utl_IPinML TrigIPins = UTL_GetInternalPinML(LatestTriggerPins);
        TrigIPins.SetFilter(HW_Types);

        for (piter_start = pins.Begin(), piter_ref = RefIPins.Begin(), piter_trig = TrigIPins.Begin(); 
             !piter_start.End() && !piter_ref.End() && !piter_trig.End(); 
             piter_start++, piter_ref++, piter_trig++)
            {
            res = (*piter_start).GetResource();
            fxtmp_start = is_fxtmp_pin(res);
            ref_res = (*piter_ref).GetResource();
            fxtmp_ref = is_fxtmp_pin(ref_res);
            trig_res = (*piter_trig).GetResource();
            fxtmp_trig = is_fxtmp_pin(trig_res);

            // START CHAN
            res = (*piter_start).GetResource();
            if (fxtmp_start)
            cage = (res - first_fxtmp_instance) / 3;
            else
                {
                slot = (*piter_start).GetBoardSlot();
                cage = (slot / (MAX_CAGE_SLOTS + 1));
                }

            // REF CHAN
            ref_res = (*piter_ref).GetResource();
            if (fxtmp_ref)
            ref_cage = (ref_res - first_fxtmp_instance) / 3;
            else
                {
                ref_slot = (*piter_ref).GetBoardSlot();
                ref_cage = (ref_slot / (MAX_CAGE_SLOTS + 1));
                }

            // TRIG CHAN
            trig_res = (*piter_trig).GetResource();
            if (fxtmp_trig)
            trig_cage = (trig_res - first_fxtmp_instance) / 3;
            else
                {
                trig_slot = (*piter_trig).GetBoardSlot();
                trig_cage = (trig_slot / (MAX_CAGE_SLOTS + 1));
                }

            // If any channel is fxtmp, then all cages must be the same
            // This will only really be true when the available fxtmp boards are
            // taken into account in the calculation of the cages. If only one
            // fxtmp board is present in the system, then all cages resolve to 0.
            if (fxtmp_start || fxtmp_ref || fxtmp_trig)
                {
                if ((cage != trig_cage) || (cage != ref_cage))
                    return false;
                else
                    tmu_num = cage;
                }
            else  // all digital chans
            tmu_num = TmuChanToTMU(cage, ref_cage, trig_cage);

                new_tmu = 1 << tmu_num;
            if (old_tmu & new_tmu)   // We're already using that tmu
                return false;
            old_tmu |= new_tmu;      // Mark it used
            }
        }
    return true;
    }

bool isM1DVarsScalar(const utl_IPinML& pins)
{
    UnsignedM1D samplesM1D;
    bool isSameSamples(FXTMPPRSamples->GetScalar(pins, samplesM1D));
    if (!isSameSamples)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "All Sample values must be the same for a measurement.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
        }
    FloatM1D triggerTimeDelayM1D;
    bool isSametriggerTimeDelay(FXTMPPRTriggerTimeDelay->GetScalar(pins, triggerTimeDelayM1D));
    if (!isSametriggerTimeDelay)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "All Trigger Time Delay values must be the same for a measurement.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
        }
    UnsignedM1D triggerEventDelayM1D;
    bool isSametriggerEventDelay(FXTMPPRTriggerEventDelay->GetScalar(pins, triggerEventDelayM1D));
    if (!isSametriggerEventDelay)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "All Trigger Event Delay values must be the same for a measurement.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
        }
    return true;
}

void SetTMUArm(const utl_IPinML& pins)
{
    utl_HWAttr HW_Types(ValidHWTypeV);
    utl_IPinML TrigIPins = UTL_GetInternalPinML(LatestTriggerPins);
    TrigIPins.SetFilter(HW_Types);
    int armPgid = TrigIPins.GetPgid();

    int numpins = pins.GetNumPins();
    utl_IPinMLIter      piter = pins.Begin();
    int instance = (*piter).GetInstance();

    TMUMeasureTypeS mtype = FXTMPPRMeasureType->GetCache(instance);
    MSD_TMU_EDGE trigger_edge = convert_utl_msd_edge(FXTMPPRTriggerEdge->GetCache(instance));
    MSD_TMU_ARM trigger_mode = convert_utl_msd_arm(FXTMPPRTriggerType->GetCache(instance));
    StringS sync = FXTMPPRTriggerSync->GetCache(instance);

    double   trigger_time_delay  = 0.0;
    unsigned trigger_event_delay = 0; // TODO: or TR_NO_FLOAT

    switch (mtype.GetScalarValue())
        {
        case TMU_MEASURE_FREQUENCY:  //
        case TMU_MEASURE_DUTY_CYCLE:  //
        case TMU_MEASURE_PERIOD:  //
        case TMU_MEASURE_DIGITIZED:  //
        	trigger_event_delay = FXTMPPRTriggerEventDelay->GetCache(instance);
        case TMU_MEASURE_DELAY:  //
        case TMU_MEASURE_RISE_TIME:  //
        case TMU_MEASURE_FALL_TIME:  //
        case TMU_MEASURE_PULSE_WIDTH:  //
        	trigger_time_delay = FXTMPPRTriggerTimeDelay->GetCache(instance);
        	break;
        default:
        	break;
        }
    
    TMU_TRIGGER_TYPE    ttype      = FXTMPPRTriggerType->GetCache(instance);
    //cout << "===== Setting trigger mode to " << trigger_mode << "  " << ttype << endl;
    
    //
    // Note that this routine or's in the msd_status into the static variable
    //   and checking the status is the job of the caller.
    //
    msd_status |= EVm_SetTMUArm(trigger_mode, false, trigger_edge,
    		       armPgid,
    		       trigger_time_delay,
                                trigger_event_delay,
                                (const char *) sync);
    }



////////////////////////////////////////////////////////////////////////////////////
//
// GetParallelTmuPins fills the std::vector<fxtmp_meas_element*> MeasElementVector
//
// Each fxtmp_meas_element has a pinML for the digital pins and an tmu mask to
// indicate which cages are used by this element.  In addition it
// contains a site serialization flag to indicate that because of tmu conflicts within
// a pin the measurements must be made within a site loop
//
// NOTE:  This needs to be updated to take into account the fact that the tester
//        may not have all 4 TMUs in the system.  If there is only 1 tmu then no
//        parallel measurements can be made.  
//
////////////////////////////////////////////////////////////////////////////////////

bool GetParallelTmuPins(const utl_IPinML& pins)
    {
    int numpins = pins.GetNumPins();
    PinML returnPins;
    unsigned int slot, cage, tmask, ref_cage, ref_slot, trig_cage, trig_slot, tmu_num;
    bool added_to_array = false;
    utl_IPinMLIter      piter = pins.Begin();
    int instance = (*piter).GetInstance();
    bool fxtmp_start, fxtmp_ref, fxtmp_trig;
    int res, ref_res, trig_res;

    const PinML *tmpPinML = fxtmpPropertyManager->GetCurrentPins();
    PinML digPins = *tmpPinML;
    utl_HWAttr HW_Types(ValidHWTypeV);

    // It's OK to get just the first instance since they were verified to all be
    // the same value across the pins
    TMU_TRIGGER_TYPE ttype = FXTMPPRTriggerType->GetCache(instance);
    TMU_MEASURE_TYPE mtype = FXTMPPRMeasureType->GetCache(instance);
    unsigned    samplesVal = FXTMPPRSamples->GetCache(instance);

    ReleaseParallelTmuPins();
    std::vector<fxtmp_meas_element*>::iterator me_ptr;

    // For every digital pin in the input utl_IPinML
    for (int pindex = 0; pindex < numpins; pindex++)
        {
        // Components for an fxtmp_meas_element
        int temp_mask = 0;
        bool site_serialize = false;
        bool pin_serialize = (samplesVal > 1) | (ttype == TMU_TRIGGER_ON_SYNCREF);

        added_to_array = false;

        // ############ NON DELAY MEASURE, NO TRIGGER ################################
        if (ttype != TMU_TRIGGER_ON_PIN && (mtype != TMU_MEASURE_DELAY))  //Only one pin - start
            {
            trig_types = START_PIN;

            // For all sites of this pin
            for (piter = pins.Begin(pindex); !piter.End(); piter++)
                {
                res = (*piter).GetResource();
                if (is_fxtmp_pin(res))
                cage = (res - first_fxtmp_instance) / 3;
                else
                    {
                    slot = (*piter).GetBoardSlot();
                    cage = (slot / (MAX_CAGE_SLOTS + 1));
                    }

                tmask = 1 << cage;

                // Check TmuMask, if conflict then set siteSerialize to true.
                if (temp_mask & tmask)
                    site_serialize = true;

                temp_mask |= tmask;
                }
            // See if this measurement can be combined with any existing one.

            // If this isn't the first measurement element and isn't site_serialized
            // and the pinSite_Serialize is not set.
            if (!pin_serialize && !site_serialize && (!(MeasElementVector.empty())))
                {
                // Check to see if the current measurement element can be combined
                // with an existing one in the vector if we're not doing a serial measurement
                for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
                    {
                    // If no tmu collision then OR into previous measurement
                    if ((((*me_ptr)->tmuMask & temp_mask) == 0) && (!((*me_ptr)->pinSerialize)) &&
                        (!((*me_ptr)->siteSerialize))
                        && !added_to_array)
                        {
                        (*me_ptr)->DigPinML += digPins[pindex];
                        (*me_ptr)->tmuMask |= temp_mask;
                        (*me_ptr)->pinIndex[(*me_ptr)->numpins++] = pindex;
                        added_to_array = true;
                        break;
                        }
                    }
                }
            if (!added_to_array)
                {
                fxtmp_meas_element* new_me = new fxtmp_meas_element(digPins[pindex], UTL_VOID,
                                                                    UTL_VOID,
                                                                    temp_mask, pindex, site_serialize, pin_serialize);
                MeasElementVector.push_back(new_me);
                }
            }
        // ############ NON DELAY MEASURE, TRIGGER ################################
        else if (ttype == TMU_TRIGGER_ON_PIN && (mtype != TMU_MEASURE_DELAY))  //two pins - start, trig
            {
            trig_types = START_PIN + TRIG_PIN;

            utl_IPinMLIter piter_start;
            utl_IPinMLIter piter_trig;

            utl_IPinML TrigIPins = UTL_GetInternalPinML(LatestTriggerPins);
            TrigIPins.SetFilter(HW_Types);

            for (piter_start = pins.Begin(pindex), piter_trig = TrigIPins.Begin(pindex);
                 !piter_start.End() && !piter_trig.End(); piter_start++, piter_trig++)
                {
                res = (*piter_start).GetResource();
                fxtmp_start = is_fxtmp_pin(res);
                trig_res = (*piter_trig).GetResource();
                fxtmp_trig = is_fxtmp_pin(trig_res);
                
                // START CHAN
                res = (*piter_start).GetResource();
                if (fxtmp_start)
                cage = (res - first_fxtmp_instance) / 3;
                else
                    {
                    slot = (*piter_start).GetBoardSlot();
                    cage = (slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // TRIG CHAN
                trig_res = (*piter_trig).GetResource();
                if (fxtmp_trig)
                trig_cage = (trig_res - first_fxtmp_instance) / 3;
                else
                    {
                    trig_slot = (*piter_trig).GetBoardSlot();
                    trig_cage = (trig_slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // If either channel is fxtmp, then both cages must be the same
                if (fxtmp_start || fxtmp_trig)
                    {
                    if (cage != trig_cage)
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                 "All channels in a measurment must resolve to a single fxtmp.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    else
                        tmu_num = cage;
                    }
                else  // all digital chans
                tmu_num = TmuChanToTMU(cage, trig_cage, trig_cage);

                // Might need to return a mask of TMUs not just a number.  If
                // one pin is in crate 0 and another in crate 2 aren't both TMU0
                // and TMU2 unusable for other parallel measures?
                tmask = 1 << tmu_num;

                // Check TmuMask, if conflict then set siteSerialize to true.
                if (temp_mask & tmask)
                    site_serialize = true;

                temp_mask |= tmask;
                }
            // See if this measurement can be combined with any existing one.

            // If this isn't the first measurement element and isn't serialized
            if (!pin_serialize && !site_serialize && (!(MeasElementVector.empty())))
                {
                // Check to see if the current measurement element can be combined
                // with an existing one in the vector if we're not doing a serial measurement
                for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
                    {
                    // If no tmu collision then OR into previous measurement
                    if ((((*me_ptr)->tmuMask & temp_mask) == 0) && !((*me_ptr)->pinSerialize) &&
                        !((*me_ptr)->siteSerialize)
                        && !added_to_array)
                        {
                        (*me_ptr)->DigPinML += digPins[pindex];
                        (*me_ptr)->TrigPinML += LatestTriggerPins[pindex];
                        (*me_ptr)->tmuMask |= temp_mask;
                        (*me_ptr)->pinIndex[(*me_ptr)->numpins++] = pindex;
                        added_to_array = true;
                        break;
                        }
                    }
                }
             if (!added_to_array)
                {
                fxtmp_meas_element* new_me = new fxtmp_meas_element(digPins[pindex], UTL_VOID,
                                                                    LatestTriggerPins[pindex],
                                                                    temp_mask, pindex,
                                                                    site_serialize,
                                                                    pin_serialize);
                MeasElementVector.push_back(new_me);
                }
           }
        // ############ DELAY MEASURE, NO TRIGGER ################################
        else if (ttype != TMU_TRIGGER_ON_PIN && (mtype == TMU_MEASURE_DELAY))  //two pins - start, ref
            {
            trig_types = START_PIN + REF_PIN;

            utl_IPinMLIter piter_start;
            utl_IPinMLIter piter_ref;

            utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
            RefIPins.SetFilter(HW_Types);

            for (piter_start = pins.Begin(pindex), piter_ref = RefIPins.Begin(pindex);
                 !piter_start.End() && !piter_ref.End(); piter_start++, piter_ref++)
                {
                res = (*piter_start).GetResource();
                fxtmp_start = is_fxtmp_pin(res);
                ref_res = (*piter_ref).GetResource();
                fxtmp_ref = is_fxtmp_pin(ref_res);
                
                // START CHAN
                res = (*piter_start).GetResource();
                if (fxtmp_start)
                cage = (res - first_fxtmp_instance) / 3;
                else
                    {
                    slot = (*piter_start).GetBoardSlot();
                    cage = (slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // REF CHAN
                ref_res = (*piter_ref).GetResource();
                if (fxtmp_ref)
                ref_cage = (ref_res - first_fxtmp_instance) / 3;
                else
                    {
                    ref_slot = (*piter_ref).GetBoardSlot();
                    ref_cage = (ref_slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // If either channel is fxtmp, then both cages must be the same
                if (fxtmp_start || fxtmp_ref)
                    {
                    if (cage != ref_cage)
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                 "All channels in a measurment must resolve to a single fxtmp.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    else
                        tmu_num = cage;
                    }
                else  // all digital chans
                tmu_num = TmuChanToTMU(cage, ref_cage, ref_cage);
                //
                // Might need to return a mask of TMUs not just a number.  If
                // one pin is in crate 0 and another in crate 2 aren't both TMU0
                // and TMU2 unusable for other parallel measures?
                tmask = 1 << tmu_num;

                // Check TmuMask, if conflict then set siteSerialize to true.
                if (temp_mask & tmask)
                    site_serialize = true;

                temp_mask |= tmask;
                }
            // See if this measurement can be combined with any existing one.

            // If this isn't the first measurement element and isn't serialized
            if (!pin_serialize && !site_serialize && (!(MeasElementVector.empty())))
                {
                // Check to see if the current measurement element can be combined
                // with an existing one in the vector if we're not doing a serial measurement
                for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
                    {
                    // If no tmu collision then OR into previous measurement
                    if ((((*me_ptr)->tmuMask & temp_mask) == 0) && !((*me_ptr)->pinSerialize) &&
                        !((*me_ptr)->siteSerialize)
                        && !added_to_array)
                        {
                        (*me_ptr)->DigPinML += digPins[pindex];
                        (*me_ptr)->RefPinML += LatestRefPins[pindex];
                        (*me_ptr)->tmuMask |= temp_mask;
                        (*me_ptr)->pinIndex[(*me_ptr)->numpins++] = pindex;
                        added_to_array = true;
                        break;
                        }
                    }
                }
            if (!added_to_array)
                {
                fxtmp_meas_element* new_me = new fxtmp_meas_element(digPins[pindex],
                                                                    LatestRefPins[pindex],
                                                                    UTL_VOID, temp_mask,
                                                                    pindex,
                                                                    site_serialize, pin_serialize);
                MeasElementVector.push_back(new_me);
                }
            }

        // ############ DELAY MEASURE, TRIGGER ################################
        else if (ttype == TMU_TRIGGER_ON_PIN && (mtype == TMU_MEASURE_DELAY))  //three pins - start, ref, trig
            {
            trig_types = START_PIN + REF_PIN + TRIG_PIN;

            utl_IPinMLIter piter_start;
            utl_IPinMLIter piter_ref;
            utl_IPinMLIter piter_trig;

            utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
            RefIPins.SetFilter(HW_Types);

            utl_IPinML TrigIPins = UTL_GetInternalPinML(LatestTriggerPins);
            TrigIPins.SetFilter(HW_Types);

            for (piter_start = pins.Begin(pindex), piter_ref = RefIPins.Begin(pindex),
                  piter_trig = TrigIPins.Begin(pindex);
                 !piter_start.End() && !piter_ref.End() && !piter_trig.End();
                 piter_start++, piter_ref++, piter_trig++)
                {
                res = (*piter_start).GetResource();
                fxtmp_start = is_fxtmp_pin(res);
                ref_res = (*piter_ref).GetResource();
                fxtmp_ref = is_fxtmp_pin(ref_res);
                trig_res = (*piter_trig).GetResource();
                fxtmp_trig = is_fxtmp_pin(trig_res);
                
                // START CHAN
                res = (*piter_start).GetResource();
                if (fxtmp_start)
                cage = (res - first_fxtmp_instance) / 3;
                else
                    {
                    slot = (*piter_start).GetBoardSlot();
                    cage = (slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // REF CHAN
                ref_res = (*piter_ref).GetResource();
                if (fxtmp_ref)
                ref_cage = (ref_res - first_fxtmp_instance) / 3;
                else
                    {
                    ref_slot = (*piter_ref).GetBoardSlot();
                    ref_cage = (ref_slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // TRIG CHAN
                trig_res = (*piter_trig).GetResource();
                if (fxtmp_trig)
                trig_cage = (trig_res - first_fxtmp_instance) / 3;
                else
                    {
                    trig_slot = (*piter_trig).GetBoardSlot();
                    trig_cage = (trig_slot / (MAX_CAGE_SLOTS + 1));
                    }
                
                // If any channel is fxtmp, then all cages must be the same
                // This will only really be true when the available fxtmp boards are
                // taken into account in the calculation of the cages. If only one
                // fxtmp board is present in the system, then all cages resolve to 0.
                if (fxtmp_start || fxtmp_ref || fxtmp_trig)
                    {
                    if ((cage != trig_cage) || (cage != ref_cage))
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                 "All channels in a measurment must resolve to a single fxtmp.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    else
                        tmu_num = cage;
                    }
                else  // all digital chans
                tmu_num = TmuChanToTMU(cage, ref_cage, trig_cage);

                // Might need to return a mask of TMUs not just a number.  If
                // one pin is in crate 0 and another in crate 2 aren't both TMU0
                // and TMU2 unusable for other parallel measures?
                tmask = 1 << tmu_num;

                // Check TmuMask, if conflict then set siteSerialize to true.
                if (temp_mask & tmask)
                    site_serialize = true;

                temp_mask |= tmask;
                }
            // See if this measurement can be combined with any existing one.

            // If this isn't the first measurement element and isn't serialized
            if (!pin_serialize && !site_serialize && (!(MeasElementVector.empty())))
                {
                // Check to see if the current measurement element can be combined
                // with an existing one in the vector if we're not doing a serial measurement
                for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
                    {
                    // If no tmu collision then OR into previous measurement
                    if ((((*me_ptr)->tmuMask & temp_mask) == 0) && !((*me_ptr)->pinSerialize) &&
                        !((*me_ptr)->siteSerialize)
                        && !added_to_array)
                        {
                        (*me_ptr)->DigPinML += digPins[pindex];
                        (*me_ptr)->RefPinML += LatestRefPins[pindex];
                        (*me_ptr)->TrigPinML += LatestTriggerPins[pindex];
                        (*me_ptr)->tmuMask |= temp_mask;
                        (*me_ptr)->pinIndex[(*me_ptr)->numpins++] = pindex;
                        added_to_array = true;
                        break;
                        }
                    }
                }

            if (!added_to_array)
                {
                fxtmp_meas_element* new_me = new fxtmp_meas_element(digPins[pindex], LatestRefPins[pindex],
                                                                    LatestTriggerPins[pindex],
                                                                    temp_mask, pindex,
                                                                    site_serialize,
                                                                    pin_serialize);
                MeasElementVector.push_back(new_me);
                }
            }
        }
    // Clear the event measure vector
//    ReleaseParallelTmuPins();

    return true;  // No error conditions not caught by validate.
    }


//------------------------------------------------------------------------------
// This routine does the copies from properties to legacy driver shadow for a
// measurement.  We have already checked that all relevant properties are the 
// for all involved pins so no pin loop is required for this, just using the
// first instance.
//------------------------------------------------------------------------------
void DoTmuMeasureSetup(const utl_IPinML& pins)
    {
    int numpins = pins.GetNumPins();
    utl_IPinMLIter      piter;
    int instance;
    int pgid    = pins.GetPgid();
    utl_HWAttr HW_Types(ValidHWTypeV);

    piter = pins.Begin();               
    instance = (*piter).GetInstance();    

    // Getting the properties that are most common
    TMUMeasureTypeS mtype = FXTMPPRMeasureType->GetCache(instance);
    MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(FXTMPPRStartEdge->GetCache(instance));
    unsigned samples = FXTMPPRSamples->GetCache(instance);
    TMUMuxModeS mmode = FXTMPPRMuxMode->GetCache(instance);
    unsigned prescale = FXTMPPRPrescaler->GetCache(instance);
    
    msd_status = MSD_OK;

    switch (mtype.GetScalarValue())
        {
        case TMU_MEASURE_FREQUENCY:  //
            {
            // There might be other Properties that need to be sent to the legacy driver here.
            SetTMUArm(pins);
            msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
            msd_status |= EVm_SetTMUClkDiv(prescale);
            msd_status |= EVm_SetTMUFrequencyMeasure(pgid, msd_start_edge, samples);
            }
            break;
            
        case TMU_MEASURE_DUTY_CYCLE:  //
            {
            // There might be other Properties that need to be sent to the legacy driver here.
            SetTMUArm(pins);
            msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
            msd_status |= EVm_SetTMUClkDiv(prescale);
            msd_status |= EVm_SetTMUDutyCycleMeasure(pgid, msd_start_edge, samples);
            }
            break;
            
        case TMU_MEASURE_PERIOD:  //
            {
            // There might be other Properties that need to be sent to the legacy driver here.
            SetTMUArm(pins);
            msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
            msd_status |= EVm_SetTMUClkDiv(prescale);
            msd_status |= EVm_SetTMUPeriodMeasure(pgid, msd_start_edge, samples);
            }
            break;
            
        case TMU_MEASURE_DELAY:  //
            {
            utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
            RefIPins.SetFilter(HW_Types);
            int ref_pgid = RefIPins.GetPgid();

            MSD_TMU_EDGE msd_stop_edge = convert_utl_msd_edge(FXTMPPRStopEdge->GetCache(instance));
            MSD_TMU_INPUT msd_start_input = convert_utl_msd_input(FXTMPPRStartComparator->GetCache(instance));
            MSD_TMU_INPUT msd_stop_input = convert_utl_msd_input(FXTMPPRStopComparator->GetCache(instance));
            MSD_TMU_DIGITAL_DIRECTION msd_start_dir = convert_utl_msd_direction(FXTMPPRDelayDirection->GetCache(instance), 0);
            MSD_TMU_DIGITAL_DIRECTION msd_stop_dir = convert_utl_msd_direction(FXTMPPRDelayDirection->GetCache(instance), 1);

            SetTMUArm(pins);
            msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
            msd_status |= EVm_SetTMUDelayMeasure(pgid, ref_pgid, msd_start_edge, msd_stop_edge, samples, 
                                                 msd_start_input,
                                                 msd_stop_input, msd_start_dir, msd_stop_dir);
            }
            break;
            
        case TMU_MEASURE_RISE_TIME:  //
            {
            SetTMUArm(pins);
            msd_status |= EVm_SetTMURiseTimeMeasure(pgid, samples);
            }
            break;
            
        case TMU_MEASURE_FALL_TIME:  //
            {
            SetTMUArm(pins);
            msd_status |= EVm_SetTMUFallTimeMeasure(pgid, samples);
            }
            break;
            
        case TMU_MEASURE_DIGITIZED:  //
            {
            TMUDigitizeModeS dmode = FXTMPPRDigitizeMode->GetCache(instance);

            // There might be other Properties that need to be sent to the legacy driver here.
            SetTMUArm(pins);
            msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
            msd_status |= EVm_SetTMUClkDiv(prescale);
            msd_status |= EVm_SetTMUDigitizedMeasure(pgid, msd_start_edge, samples, convert_utl_msd_digitize(dmode));
            }
            break;
            
        case TMU_MEASURE_PULSE_WIDTH:  //
            {
            MSD_TMU_EDGE  msd_start_edge = convert_utl_msd_edge(FXTMPPRStartEdge->GetCache(instance));
            MSD_TMU_INPUT msd_start_comp = convert_utl_msd_input(FXTMPPRStartComparator->GetCache(instance));
            MSD_TMU_INPUT msd_stop_comp = convert_utl_msd_input(FXTMPPRStopComparator->GetCache(instance));

            SetTMUArm(pins);
            msd_status |= EVm_SetTMUPulseWidthMeasure(pgid, msd_start_edge, samples, msd_start_comp, msd_stop_comp);
            }
            break;
            
        case TMU_MEASURE_FREQUENCY_COUNTER:  //
            {
            }
            break;
            
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unrecognized Measure Type (TMU.Measure)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    if (msd_status != MSD_OK)
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Legacy driver error in measure setup.)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }

////////////////////////////////////////////////////////////////////////////////
//////////   START   ///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void FXTMP_PR_START::Write(const utl_IPinML& pins, const int& value)
    {
    int numpins = pins.GetNumPins();
    utl_IPinMLIter      piter = pins.Begin();
    int instance = (*piter).GetInstance();
    
    bool meas_ok = false;
    
    // Avoid a pin loop until we know what type of measurement and what
    // parameters we have to check for consistency.  Grab the common parameters now.
    TMUMeasureTypeS     mtype      = FXTMPPRMeasureType->GetCache(instance);
    TMUMuxModeS         mmode      = FXTMPPRMuxMode->GetCache(instance);
    TMUEdgeTypeS        start_edge = FXTMPPRStartEdge->GetCache(instance);
    TMUEdgeTypeS        stop_edge  = FXTMPPRStopEdge->GetCache(instance);
    TMUComparatorS      start_cmp  = FXTMPPRStartComparator->GetCache(instance);
    TMUComparatorS      stop_cmp   = FXTMPPRStopComparator->GetCache(instance);
    TMUDelayDirectionS  delay_dir  = FXTMPPRDelayDirection->GetCache(instance);
    unsigned            samples    = FXTMPPRSamples->GetCache(instance);
    unsigned            prescale   = FXTMPPRPrescaler->GetCache(instance);
    TMU_TRIGGER_TYPE    ttype      = FXTMPPRTriggerType->GetCache(instance);
    TMUDigitizeModeS    dmode      = FXTMPPRDigitizeMode->GetCache(instance);
    
    // Save the type of start
    SaveStartType = (UTL::UTL_TMU_START_TYPE) value;
    
    // Clear all the timeout flags of the pins to be measured
    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        instance = (*piter).GetInstance();
        FXTMPPRTimeoutBool->SetCache(instance, false);   //Clear timeout for each channel started
        }	
    // Does every measurement use Samples, Time Delay and Event Delay?
    if (SaveStartType == UTL_TMU_START_USER)
	{
    	if (!isM1DVarsScalar(pins))
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "All Measure types must be the same for a Frequency measurement.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
            }
	}
    
    int pgid = pins.GetPgid();
#if 0
    cout << "\t  PGID for start pins is:" << pgid << endl;
    dump_pin_info(pins);
    cout << endl;
#endif
    
    switch (mtype.GetScalarValue())
    {
        case TMU_MEASURE_FREQUENCY:  //
            {
            // Go through the pin list to make sure all the instances are the
            // same then set the modes and use the PinML pgid for the measure.
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                
//                 //
//                 // DEBUGGING================================================================================
//                 int res = (*piter).GetResource();
//                 //const utl_IPinML UTL_GetIPinMLFromResources(const int *res, int num_res);               
//                 utl_IPinML dbgpins = UTL_GetIPinMLFromResources(&res, 1);
//                 for ( utl_IPinMLIter dbgpiter = dbgpins.Begin(); !dbgpiter.End(); dbgpiter++ )
//                     {
//                     int pg = (*dbgpiter).GetPgid();
//                     cout << "Rebuilt pgid from resource is:" << pg << endl;
//                     }

//                 //================================================================================
                
                FXTMPPRTimeoutBool->SetCache(instance, false);   //Clear timeout for each channel started

                // Measure type
                if (mtype != FXTMPPRMeasureType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Measure types must be the same for a Frequency measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Prescaler
                if (prescale != FXTMPPRPrescaler->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Frequency measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Mux Mode
                if (mmode != FXTMPPRMuxMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Frequency measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                if (samples != FXTMPPRSamples->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Sample values must be the same for a Frequency measurement.)", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START EDGE
                if (start_edge != FXTMPPRStartEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start edge values must be the same for a Frequency measurement.)", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Trigger Type
                if (ttype != FXTMPPRTriggerType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All trigger type values must be the same for a Frequency measurement.)", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            
            // This is as far as we go if we're in a TMU.Measure... instruction. 
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_FREQUENCY);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(start_edge);
                
                //================================================================================
                //   Make the calls to the legacy
                //================================================================================
                // There might be other Properties that need to be sent to the legacy driver here.
                msd_status = MSD_OK;
                
                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                msd_status |= EVm_SetTMUClkDiv(prescale);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUFrequencyMeasure(pgid, convert_utl_msd_edge(start_edge), samples);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status =  EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in frequency measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_DUTY_CYCLE:  //
            {
            int numpins = pins.GetNumPins();
            utl_IPinMLIter      piter;
            
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                // Measure type
                if (mtype != FXTMPPRMeasureType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Measure types must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Prescaler
                if (prescale != FXTMPPRPrescaler->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Mux Mode
                if (mmode != FXTMPPRMuxMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                if (samples != FXTMPPRSamples->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Sample values must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START EDGE
                if (start_edge != FXTMPPRStartEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start edge values must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Trigger Type
                if (ttype != FXTMPPRTriggerType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All trigger type values must be the same for a Duty_Cycle measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            
            // This is as far as we go if we're in a TMU.Measure... instruction.
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_DUTY_CYCLE);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(start_edge);
                
                //================================================================================
                //   Make the calls to the legacy
                //================================================================================
                // There might be other Properties that need to be sent to the legacy driver here.
                msd_status = MSD_OK;
                
                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                msd_status |= EVm_SetTMUClkDiv(prescale);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUDutyCycleMeasure(pgid, convert_utl_msd_edge(start_edge), samples);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status =  EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in duty cycle measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_PERIOD:  //
            {
            int numpins = pins.GetNumPins();
            utl_IPinMLIter      piter;
            
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                // Measure type
                if (mtype != FXTMPPRMeasureType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Measure types must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Prescaler
                if (prescale != FXTMPPRPrescaler->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Mux Mode
                if (mmode != FXTMPPRMuxMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                if (samples != FXTMPPRSamples->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Sample values must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START EDGE
                if (start_edge != FXTMPPRStartEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start edge values must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Trigger Type
                if (ttype != FXTMPPRTriggerType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All trigger type values must be the same for a Period measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            
            // This is as far as we go if we're in a TMU.Measure... instruction.
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_PERIOD);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(start_edge);
                
                //================================================================================
                //   Make the calls to the legacy
                //================================================================================
                // There might be other Properties that need to be sent to the legacy driver here.
                msd_status = MSD_OK;
                
                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                msd_status |= EVm_SetTMUClkDiv(prescale);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUPeriodMeasure(pgid, convert_utl_msd_edge(start_edge), samples);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status =  EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in period measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_DELAY:  //
            {
            int numpins = pins.GetNumPins();
            utl_IPinMLIter      piter;
            
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                // Measure type
                if (mtype != FXTMPPRMeasureType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Measure types must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Prescaler
                if (prescale != FXTMPPRPrescaler->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Mux Mode
                if (mmode != FXTMPPRMuxMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                if (samples != FXTMPPRSamples->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Sample values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START EDGE
                if (start_edge != FXTMPPRStartEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start edge values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // STOP EDGE
                if (stop_edge != FXTMPPRStopEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All stop edge values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START COMPARATOR
                if (start_cmp != FXTMPPRStartComparator->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start comparator values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // STOP COMPARATOR
                if (stop_cmp != FXTMPPRStopComparator->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All stop comparator values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // DELAY DIRECTION
                if (delay_dir != FXTMPPRDelayDirection->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All delay direction values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Trigger Type
                if (ttype != FXTMPPRTriggerType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All trigger type values must be the same for a Delay measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            
            // This is as far as we go if we're in a TMU.Measure... instruction.
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_DELAY);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(start_edge);
                MSD_TMU_EDGE msd_stop_edge = convert_utl_msd_edge(stop_edge);
                MSD_TMU_DIGITAL_DIRECTION msd_start_dir = convert_utl_msd_direction(delay_dir, 0);
                MSD_TMU_DIGITAL_DIRECTION msd_stop_dir = convert_utl_msd_direction(delay_dir, 1);
                MSD_TMU_INPUT msd_start_cmp = convert_utl_msd_input(start_cmp);
                MSD_TMU_INPUT msd_stop_cmp = convert_utl_msd_input(stop_cmp);
                utl_IPinML RefIPins = UTL_GetInternalPinML(LatestRefPins);
                int ref_pgid = RefIPins.GetPgid();
                
                //================================================================================
                //   Make the calls to the legacy
                //================================================================================
                // There might be other Properties that need to be sent to the legacy driver here.
                msd_status = MSD_OK;

                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUDelayMeasure(pgid, ref_pgid, msd_start_edge, msd_stop_edge,
                                                     samples,
                                                     msd_start_cmp, msd_stop_cmp, msd_start_dir,
                                                     msd_stop_dir);
                
                if (msd_status == MSD_OK)
                    {
                // Start the measure
                msd_status =  EVm_TMUStart();
                }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in delay measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_RISE_TIME:  //
            {
            // This is as far as we go if we're in a TMU.Measure... instruction.
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_FREQUENCY);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                    }
                msd_status = MSD_OK;
                
                SetTMUArm(pins);
                msd_status |= EVm_SetTMURiseTimeMeasure(pgid, samples);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status = EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in rise time measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_FALL_TIME:  //
            {
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_FREQUENCY);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                    }
                msd_status = MSD_OK;
                
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUFallTimeMeasure(pgid, samples);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status = EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in fall time measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_DIGITIZED:  //
            {
            int numpins = pins.GetNumPins();
            utl_IPinMLIter      piter;
            
            for (piter = pins.Begin(); !piter.End(); piter++)
                {
                int instance = (*piter).GetInstance();
                // Measure type
                if (mtype != FXTMPPRMeasureType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Measure types must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Prescaler
                if (prescale != FXTMPPRPrescaler->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Mux Mode
                if (mmode != FXTMPPRMuxMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Expected Frequency values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }

                // Digitize Mode
                if (dmode != FXTMPPRDigitizeMode->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Digitize Mode values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }

                if (samples != FXTMPPRSamples->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All Sample values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // START EDGE
                if (start_edge != FXTMPPRStartEdge->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All start edge values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                // Trigger Type
                if (ttype != FXTMPPRTriggerType->GetCache(instance))
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "All trigger type values must be the same for a Digitized measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            
            // This is as far as we go if we're in a TMU.Measure... instruction.
            // The rest is done in the TMU.Read part
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_DIGITIZED);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                
                MSD_TMU_EDGE msd_start_edge = convert_utl_msd_edge(start_edge);
                
                //================================================================================
                //   Make the calls to the legacy
                //================================================================================
                // There might be other Properties that need to be sent to the legacy driver here.
                msd_status = MSD_OK;
                
                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                msd_status |= EVm_SetTMUClkDiv(prescale);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUDigitizedMeasure(pgid, msd_start_edge, samples, convert_utl_msd_digitize(dmode));
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status =  EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in digitize measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_PULSE_WIDTH:  //
            {
            if (SaveStartType == UTL_TMU_START_USER)
                {
                // Check and make sure the measurement can be done in parallel
                meas_ok = CheckTmuParallelMeasOK(pins, TMU_MEASURE_PULSE_WIDTH);
                if (!meas_ok)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "TMU conflict in parallel measurement.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                    }
                
                MSD_TMU_EDGE  msd_start_edge = convert_utl_msd_edge(start_edge);
                MSD_TMU_INPUT msd_start_comp = convert_utl_msd_input(FXTMPPRStartComparator->GetCache(instance));
                MSD_TMU_INPUT msd_stop_comp = convert_utl_msd_input(FXTMPPRStopComparator->GetCache(instance));
                
                msd_status = MSD_OK;
                
                msd_status |= EVm_SetTMUMuxMode(mmode == TMU_DUAL_MUXED);
                msd_status |= EVm_SetTMUClkDiv(prescale);
                SetTMUArm(pins);
                msd_status |= EVm_SetTMUPulseWidthMeasure(pgid, msd_start_edge, samples, msd_start_comp, msd_stop_comp);
                
                if (msd_status == MSD_OK)
                    {
                    // Start the measure
                    msd_status = EVm_TMUStart();
                    }
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in pulse width measure setup.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }
            break;
            
        case TMU_MEASURE_FREQUENCY_COUNTER:  //
            {
            }
            break;
            
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unrecognized Measure Type (TMU.Start)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }

////////////////////////////////////////////////////////////////////////////////
//////////   READ   ////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


void FXTMP_PR_TIMEOUT_BOOL::Read(const utl_IPinML& pins, BoolM1D& value)
    {
    ev_multi_boolean timeout_bool = false;
    float timeout = FXTMPPRTimeout->GetCache();
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter(value, piter);
    int pgid;
    SITE site;

    // Initialize the array to false
    for (piter = pins.Begin(); !piter.End(); piter++)
        *viter = false;

    // If we are in a TMU.MeasureSomething... Return the all false result so
    // the generic driver will execute the ReadProperty(TMU_PR_READ_AVERAGE)
    if (SaveStartType == UTL_TMU_START_MEASURE)
        return;

        // Only by walking through the pins can we create the BoolM1D from the BoolM
        // returned from the legacy.
    for (piter = pins.Begin(); !piter.End(); piter++)
            {
            int instance = (*piter).GetInstance();
            pgid     = (*piter).GetPgid();
            site = (*piter).GetSite();

            // Set the pin that EVm_Waitms will use
            msd_status = EVm_SetTMUTestPin(pgid);
        if (msd_status != MSD_OK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Legacy driver error in read timeout.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

            // This api appears to return a BoolM indicating if any of the pins had
            // a timeout.  It also doesn't appear to initialize the return data,
            // only setting timeout sites true.
            msd_status =  EVm_TMUWaitms(timeout, &timeout_bool);
            if (timeout_bool[site] == true)
                {
            FXTMPPRTimeoutBool->SetCache(instance, true); 
                *viter = true;
                timeout_bool[site] = false;  // reset it
                }
            }
        }

void FXTMP_PR_READ_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
	int numpins = pins.GetNumPins();
	int pgid    = pins.GetPgid();
	utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter(invalue, piter);
	utl_HWAttr HW_Types(ValidHWTypeV);
	float timeout = FXTMPPRTimeout->GetCache();
	double *resultPtr, *resultEnd, *resultStart;
	Sites saved_sites;
	unsigned int slot;
	SITE site;
	int instance = 0;
	int pindex, result_idx;
	int ppgid, rpgid, tpgid;
    bool site_loop_done = false;
    int chan, refchan, res;
    int samples, sample_cnt;
    double result, min, max, stddev, avg;
    FloatM tmp_value;
    ev_multi_boolean timeout_bool = false;    

    piter = pins.Begin();
    instance = (*piter).GetInstance();
    msd_status = EVm_GetTMUSamples(&samples);  

    // Measure Frequency Counter code

    if (FXTMPPRMeasureType->GetCache(instance) ==  TMU_MEASURE_FREQUENCY_COUNTER)
        {
        for (piter = pins.Begin(); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            if (FXTMPPRReadStatus->GetCache(instance) == TMU_STATUS_OVERFLOW)  // overflow
                {
                *viter = FXTMPPRInvalidMeasureValue->GetCache(instance);
                }
            else
                {
                *viter = GetCache(instance);
                }
            }
        return;
        }


    // If we are in a TMU.MeasureSomething... We still need to do the whole set, start
    // wait before we actually read anything.
    if (SaveStartType == UTL_TMU_START_MEASURE)
    {
    	// Since the setup stuff is measure type related and likely big, we'll put it elsewhere
    	DoTmuMeasureSetup(pins);

    	// Create the fxtmp_meas_element vector
    	GetParallelTmuPins(pins);

    	// Now loop through the measure event vector and make the measurements
    	std::vector<fxtmp_meas_element*>::iterator me_ptr;

    	// For each measure vector we need to set the start, stop and trigger
    	// pins in the TMU shadow memory.
    	for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
    	{
    		//============================================================
    		// Set the pins for start, stop & trigger as needed
    		//============================================================
    		utl_IPinML PinIPins = UTL_GetInternalPinML((*me_ptr)->DigPinML);
    		PinIPins.SetFilter(HW_Types);
    		int ev_numpins = PinIPins.GetNumPins();  // Number of pins in this event
    		ppgid = PinIPins.GetPgid();
    		msd_status = EVm_SetTMUTestPin(ppgid);

    		if (trig_types & REF_PIN)
    		{
    			utl_IPinML RefIPins = UTL_GetInternalPinML((*me_ptr)->RefPinML);
    			RefIPins.SetFilter(HW_Types);
    			rpgid = RefIPins.GetPgid();
                msd_status |= EVm_SetTMURefPin(rpgid);
    		}

    		if (trig_types & TRIG_PIN)
    		{
    			utl_IPinML TrigIPins = UTL_GetInternalPinML((*me_ptr)->TrigPinML);
    			TrigIPins.SetFilter(HW_Types);
    			tpgid = TrigIPins.GetPgid();
                msd_status |= EVm_SetTMUArmPin(tpgid);
                }
            
            //How are we doing so far?
            if (msd_status != MSD_OK)
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Legacy driver error in read average setup.)",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
    		}

    		// SITE SERIALIZED ===========================
    		if ((*me_ptr)->siteSerialize)
    		{
    			saved_sites = ActiveSites;
    			for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    			{
                    RunTime.SetActiveSites(*siter);

    				// The actual START - WAIT - MEASURE ----------------
    				msd_status = EVm_TMUStart();
                    if (msd_status != MSD_OK)
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Legacy driver error in Read average serial start.)",
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    msd_status = EVm_TMUWait(timeout);
                    if (msd_status == MSD_TIMEOUT)
                        {
                        //Some channel timed out.  Set the property
                        //cout << "Site serial time out" << endl;
                        for (piter = PinIPins.Begin((*siter)); !piter.End(); piter++)
                            {
                            instance = (*piter).GetInstance();
                            FXTMPPRTimeoutBool->SetCache(instance, true); 
                            }
                        msd_status = MSD_OK;
                        }
                    msd_status |= EVm_MakeTMUAvgMeasurements(ppgid);
                    if (msd_status != MSD_OK)
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Legacy driver error in Read average serial get.)",
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    }
                RunTime.SetActiveSites(saved_sites);
                }
            else  // MULTISITE ===============================
                {
                // The actual START - WAIT - MEASURE ----------------
                msd_status = EVm_TMUStart();
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in Read average multisite start.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                msd_status = EVm_TMUWaitms(timeout, &timeout_bool);
                if ((msd_status == MSD_TIMEOUT) || (msd_status == MSD_TIMEOUT))
                    {
                    //cout << "Multisite serial time out" << endl;
                    //Some channel timed out.  Set the property
                    for (piter = PinIPins.Begin(); !piter.End(); piter++)
                        {
                        instance = (*piter).GetInstance();
                        site = (*piter).GetSite();
                        if (timeout_bool[site])
                            {
                            FXTMPPRTimeoutBool->SetCache(instance, true); 
                            timeout_bool[site] = false;  // reset it
                            }
                        }
                    msd_status = MSD_OK;
                    }
                msd_status |= EVm_MakeTMUAvgMeasurements(ppgid);
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in Read average multisite get.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
            }

        // Put this back to User so the read timeout doesn't return all false
        ReleaseParallelTmuPins();
        SaveStartType = UTL_TMU_START_USER;
    }
    else
    {
    	// Probably should check that the pgid is the same as what was used
    	// to start the measurement
        msd_status = EVm_MakeTMUAvgMeasurements(pgid);
        if (msd_status != MSD_OK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Legacy driver error in Read average.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
        }
    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        chan = (*piter).GetInstance();
        ppgid = (*piter).GetPgid();
        instance = (*piter).GetInstance();
        if (FXTMPPRTimeoutBool->GetCache(instance))
            {
            //dump_pin_info_piter(piter);
            *viter = FXTMPPRInvalidMeasureValue->GetCache(instance);
            }
        else
            {
            res = (*piter).GetResource();
            if (is_fxtmp_pin(res))
            {
                chan = res;
            }
    	EVm_GetTMUMeasResults(chan, &refchan, &result, &min, &max, &stddev, &avg);
    	*viter = avg;
    }
}
    if (UTL_PROPERTY_MANAGER::GetSimulation())
    {
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = 0.0;
    }
}

void FXTMP_PR_READ_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& invalue)
{
    // Indexing in EVm_GetTMUMeasurements
    //
    // Digitzed Measure   - measurements[numevents][site]
    // Duty Cycle Measure - measurements[pin_index][site]
    // Frequency Measure  - measurements[pin_index][site]
    // Period Measure     - measurements[pin_index][site]
    // Other Measures     - measurements[num_samples][site]
    //
    // So only Digitized, Delay, Pulse Width can have M2D results

    int pgid    = pins.GetPgid();
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int invalue_dim = invalue.GetSize(1);
    double timeout = FXTMPPRTimeout->GetCache();
    int arraysize, samples, index_start;
    double *resultPtr, *resultStart, *resultEnd;
    Sites saved_sites;
    SITE site;
    int pindex, result_idx, int_site;
    int ppgid, rpgid, tpgid;
    utl_HWAttr HW_Types(ValidHWTypeV);
    TMUMeasureTypeS mtype;
    //bool timedout;
    int instance = 0;

    int midx;
    int sites[4];
    EV_Pgid pgids[4];
    int pin_indexes[4];
    double *measure_ptrs[4];
    int num_loops = 0;
    double inv_val;

    // This boolean when true indicates that samples results are returned.
    bool DigitizedMeas = false;

    if (UTL_PROPERTY_MANAGER::GetSimulation())
	{
        //
        // Figure out how to init the results to 0.0
        //
        // return;
	}

    
    // If we are in a TMU.MeasureSomething... We still need to do the whole set, start
    // wait before we actually read anything.  
    if (SaveStartType == UTL_TMU_START_MEASURE)
        {
        // Since the setup stuff is measure type related and likely big, we'll put it elsewhere
        DoTmuMeasureSetup(pins);
        GetParallelTmuPins(pins);

        msd_status = EVm_GetTMUEvents(&arraysize);   // Number of events
        msd_status |= EVm_GetTMUSamples(&samples);    // Number of samples
        MSD_TMU_MEASURE measType;
        EVm_GetTMUMeasType(&measType);
        DigitizedMeas = (measType == MSD_TMU_DIGITIZED_MEASURE);

        if (!DigitizedMeas)
            arraysize = samples;    // return data size is number of samples
        else
            samples = arraysize;   // Just to keep the code the same.
        
		if (invalue.GetSize(1) < samples)
		{
			invalue.Resize(pins.GetNumPins(), samples, 0.0); // TODO: pad with invalid value instead of zeroes
		}

		// Now loop through the measure event vector and make the measurements
        std::vector<fxtmp_meas_element*>::iterator me_ptr;

        if (msd_status != MSD_OK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Legacy driver error in read samples setup.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
        
        // For each measure vector we need to set the start, stop and trigger
        // pins in the TMU shadow memory.
        for (me_ptr = MeasElementVector.begin(); me_ptr != MeasElementVector.end(); me_ptr++)
            {
            //============================================================
            // Set the pins for start, stop & trigger as needed
            //============================================================
            utl_IPinML PinIPins = UTL_GetInternalPinML((*me_ptr)->DigPinML);
            PinIPins.SetFilter(HW_Types);
            int ev_numpins = PinIPins.GetNumPins();  // Number of pins in this event
            ppgid = PinIPins.GetPgid();
            msd_status = EVm_SetTMUTestPin(ppgid);

            if (trig_types & REF_PIN)
                {
                utl_IPinML RefIPins = UTL_GetInternalPinML((*me_ptr)->RefPinML);
                RefIPins.SetFilter(HW_Types);
                rpgid = RefIPins.GetPgid();
                msd_status |= EVm_SetTMURefPin(rpgid);
                }

            if (trig_types & TRIG_PIN)
                {
                utl_IPinML TrigIPins = UTL_GetInternalPinML((*me_ptr)->TrigPinML);
                TrigIPins.SetFilter(HW_Types);
                tpgid = TrigIPins.GetPgid();
                msd_status |= EVm_SetTMUArmPin(tpgid);
                }
            if (msd_status != MSD_OK)
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Legacy driver error in read samples pin setup.)",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }

            //============================================================
            // Because FloatM2D[index][samples][site] can't be assigned
            // to we need to put the site loop as the inner loop and create a
            // simple FloatM1D (tvalue) that we can use with SetValue()
            // 
            // We only need to do this for the measurement types that can
            // actually return an M2D result. Digitized, Delay, Pulse Width
            //============================================================
            if (DigitizedMeas) 
                {
                for (pindex = 0; pindex < (*me_ptr)->numpins; pindex++)
                    {
                    index_start = (((*me_ptr)->pinIndex[pindex]) * samples);
                    
                    piter = PinIPins.Begin();
                    instance = (*piter).GetInstance();
                    inv_val = FXTMPPRInvalidMeasureValue->GetCache(instance);

                  // SITE SERIALIZED ===========================
                    if ((*me_ptr)->siteSerialize)
                        {
                        saved_sites = ActiveSites;
                        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                            {
                            //timedout = false;
                            site = *siter;
                            int_site = *siter;
                            RunTime.SetActiveSites(site);
                            
                            // The actual START - WAIT - MEASURE ----------------
                            msd_status = EVm_TMUStart();
                            if (msd_status != MSD_OK)
                                {
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                                "Legacy driver error in Read samples digitize start.)",
                                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                }

                            msd_status = EVm_TMUWait(timeout);
                            if (msd_status == MSD_TIMEOUT)
                                {
                                //Some channel timed out.  Set the property
                                //cout << "Site serial time out" << endl;
                                for (piter = PinIPins.Begin((*siter)); !piter.End(); piter++)
                                    {
                                    instance = (*piter).GetInstance();
                                    FXTMPPRTimeoutBool->SetCache(instance, true);
                                    //timedout = true;
                                    }
                                msd_status = MSD_OK;
                                }

                            // get pointer to the FloatS1D for this site/pin_index
                            FloatS2DRef tmpRef = invalue[site];
														tmpRef.GetPointers(resultStart, resultEnd);
                            resultPtr = resultStart + index_start;
                            sites[0] = int_site;
                            pgids[0] = (EV_Pgid) ppgid;
                            pin_indexes[0] = pindex;
                            measure_ptrs[0] = resultPtr;

                            msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, 1, samples);
                            if (msd_status != MSD_OK)
                                {
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                                "Legacy driver error in read samples get measurements.)",
                                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                }
                            
//                             for (int i = index_start; i < index_start + samples ; i++)
//                                 *resultPtr++ =  timedout ? FXTMPPRInvalidMeasureValue->GetCache(instance) : 
//                                                            get_value[i][int_site];
                            }
                        RunTime.SetActiveSites(saved_sites);
                        }
                    else  // MULTISITE ===============================
                        {
                        // The actual START - WAIT - MEASURE ----------------
                        msd_status = EVm_TMUStart();
                        if (msd_status != MSD_OK)
                            {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Legacy driver error in Read samples digitize ms start.)",
                                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            }
                        
                        msd_status = EVm_TMUWait(timeout);
                        if (msd_status == MSD_TIMEOUT)
                            {
                            //Some channel timed out.  Set the property
                            //cout << "Site serial time out" << endl;
                            for (utl_IPinMLIter piter = pins.Begin(pindex); !piter.End(); piter++)
                                {
                                instance = (*piter).GetInstance();
                                FXTMPPRTimeoutBool->SetCache(instance, true); 
                                }
                            msd_status = MSD_OK;
                            }
                        
                        for (piter = pins.Begin(pindex), midx = 0; !piter.End(); piter++, midx++)
                            {
                            site = (*piter).GetSite();
                            int_site = (int) site;
                            instance = (*piter).GetInstance();
                            /*timedout =*/ FXTMPPRTimeoutBool->GetCache(instance); 

                            // get pointer to the FloatS1D for this site/pin_index
                            FloatS2DRef tmpRef = invalue[site];
                            tmpRef.GetPointers(resultStart, resultEnd);
                            resultPtr = resultStart + index_start;

                            sites[midx] = int_site;
                            pgids[midx] = (EV_Pgid) ppgid;
                            pin_indexes[midx] = 0;
                            measure_ptrs[midx] = resultPtr;
                            num_loops = midx + 1;

//                             for (int i = index_start; i < index_start + samples ; i++)
//                                 *resultPtr++ = timedout ? FXTMPPRInvalidMeasureValue->GetCache(instance) : 
//                                                           get_value[i][int_site];
                            }

                        msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, num_loops, samples);
//                         msd_status |= EVm_GetTMUMeasurements (ppgid, get_value);
                        if (msd_status != MSD_OK)
                            {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Legacy driver error in read samples digitize ms setup.)",
                                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            }

                        }
                    }
                }
            else  // DigitizedMeas is false.  This is very much liks a MeasAverage
                {
                // SITE SERIALIZED ===========================
                if ((*me_ptr)->siteSerialize)
                    {
                    saved_sites = ActiveSites; 
                    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                        {
                        //timedout = false;
                        site = *siter;
                        int_site = *siter;
                        RunTime.SetActiveSites(site);
                        
                        // The actual START - WAIT - MEASURE ----------------
                        msd_status = EVm_TMUStart();
                        if (msd_status != MSD_OK)
                            {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Legacy driver error in Read samples serial start.)",
                                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            }
                        msd_status = EVm_TMUWait(timeout);            

//                         if (msd_status == MSD_TIMEOUT)
//                             {
//                             //Some channel timed out.  Set the property
//                             //cout << "Site serial time out" << endl;
//                             for ( piter = PinIPins.Begin((*siter)); !piter.End(); piter++ )
//                                 {
//                                 instance = (*piter).GetInstance();
//                                 FXTMPPRTimeoutBool->SetCache(instance, true); 
//                                 timedout = true;
//                                 msd_status = MSD_OK;
//                                 }
//                             }
                        
                        // Set up the meas results etc arrays

                        for (pindex = 0, midx = 0; pindex < (*me_ptr)->numpins; pindex++)
                            {
                            index_start = (((*me_ptr)->pinIndex[pindex]) * samples);
                            for (piter = pins.Begin(pindex); !piter.End(); piter++, midx++)
                                {
                                site = (*piter).GetSite();
                                int_site = (int) site;
                                instance = (*piter).GetInstance();
                                inv_val = FXTMPPRInvalidMeasureValue->GetCache(instance);
                                /*timedout =*/ FXTMPPRTimeoutBool->GetCache(instance); 

                                // get pointer to the FloatS1D for this site/pin_index
                                FloatS2DRef tmpRef = invalue[site];
                                tmpRef.GetPointers(resultStart, resultEnd);
                                resultPtr = resultStart + index_start;

                                sites[midx] = int_site;
                                pgids[midx] = (EV_Pgid) ppgid;
                                pin_indexes[midx] = pindex;
                                measure_ptrs[midx] = resultPtr;
                                num_loops = midx + 1;
                                }
                            }

                        msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, num_loops, samples);
//                         msd_status |= EVm_GetTMUMeasurements (ppgid, get_value);
                        if (msd_status != MSD_OK)
                            {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Legacy driver error in read samples serial setup.)",
                                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            }
                        
//                         for (int i = 0; i < arraysize ; i++)
//                             invalue[site][(*me_ptr)->pinIndex[0]][i] = timedout ?
//                                                                        FXTMPPRInvalidMeasureValue->GetCache(instance) : 
//                                                                        get_value[i][site];

// //                         FloatS2DRef tmpRef = invalue[*siter];
// //                         utl_GetValidInternalVariable(tmpRef)->GetPointers(resultStart, resultEnd);
                        
// //                         for (pindex = 0 ; pindex < ev_numpins ; pindex++)
// //                             {
// //                             // Bump by the initial pin index
// //                             resultPtr = resultStart + (*me_ptr)->pinIndex[pindex];
                            
// //                             *resultPtr = get_value[pindex][*siter];
// //                             }
                        }
                    RunTime.SetActiveSites(saved_sites);    
                    }
                else  // MULTISITE ===============================
                    {
                    // The actual START - WAIT - MEASURE ----------------
                    msd_status = EVm_TMUStart();
                    if (msd_status != MSD_OK)
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Legacy driver error in Read samples ms start.)",
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        }
                    msd_status = EVm_TMUWait(timeout);            
                    if (msd_status == MSD_TIMEOUT)
                        {
                        //Some channel timed out.  Set the property
                        //cout << "Site serial time out" << endl;
                        for (piter = PinIPins.Begin(); !piter.End(); piter++)
                            {
                            instance = (*piter).GetInstance();
                            FXTMPPRTimeoutBool->SetCache(instance, true);
                            }
                        msd_status = MSD_OK;
                        }

//                     msd_status |= EVm_GetTMUMeasurements (ppgid, get_value);
//                     if (msd_status != MSD_OK)
//                         {
//                         UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
//                                         "Legacy driver error in read samples multisite setup.)",
//                                         NO_SITES, UTL_VOID, __FILE__, __LINE__);
//                         }

                    for (pindex = 0, midx = 0; pindex < (*me_ptr)->numpins; pindex++)
                        {
                        index_start = (((*me_ptr)->pinIndex[pindex]) * samples);
                        for (piter = pins.Begin(pindex); !piter.End(); piter++, midx++)
                            {
                            site = (*piter).GetSite();
                            int_site = (int) site;
                            instance = (*piter).GetInstance();
                            inv_val = FXTMPPRInvalidMeasureValue->GetCache(instance);
                            /*timedout =*/ FXTMPPRTimeoutBool->GetCache(instance); 
                            
                            // get pointer to the FloatS1D for this site/pin_index
                            FloatS2DRef tmpRef = invalue[site];
                            tmpRef.GetPointers(resultStart, resultEnd);
                            resultPtr = resultStart + index_start;
                            
                            sites[midx] = int_site;
                            pgids[midx] = (EV_Pgid) ppgid;
                            pin_indexes[midx] = pindex;
                            measure_ptrs[midx] = resultPtr;
                            num_loops = midx + 1;
                            }
                        }
                    
                    msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, num_loops, samples);

//                     for (piter = pins.Begin(); !piter.End(); piter++)
//                         {
//                         site = (*piter).GetSite();
//                         int_site = (int)site;
//                         instance = (*piter).GetInstance();
//                         timedout = FXTMPPRTimeoutBool->GetCache(instance);

//                         for (int i = 0; i < arraysize ; i++)
//                             invalue[site][(*me_ptr)->pinIndex[0]][i] = timedout ? FXTMPPRInvalidMeasureValue->GetCache(instance) : 
//                                                                                   get_value[i][site];
//                         }
                    
// //                     for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
// //                         {
// //                         // get pointers to the FloatS1D for this site/pin_index
// //                         FloatS2DRef tmpRef = invalue[*siter];
// //                         utl_GetValidInternalVariable(tmpRef)->GetPointers(resultStart, resultEnd);
                        
// //                         for (pindex = 0 ; pindex < ev_numpins ; pindex++)
// //                             {
// //                             // Bump by the initial pin index
// //                             resultPtr = resultStart + (*me_ptr)->pinIndex[pindex];
                            
// //                             *resultPtr = get_value[pindex][*siter];
// //                             }
// //                         }
                    }
            }                        // Single Value Meas
            }
        ReleaseParallelTmuPins();
        }
    else  // Part of the user's Start, Wait Read
        {
        // Regular samples read here.
        utl_IPinMLIter      piter = pins.Begin();
        int numpins = pins.GetNumPins();
        MSD_TMU_MEASURE measType;
        EVm_GetTMUMeasType(&measType);

        msd_status = EVm_GetTMUEvents(&arraysize);   // Number of events
        msd_status |= EVm_GetTMUSamples(&samples);    // Number of samples
        if (msd_status != MSD_OK)
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Legacy driver error in read samples setup.)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

        DigitizedMeas = (measType == MSD_TMU_DIGITIZED_MEASURE);

        if (measType != MSD_TMU_DIGITIZED_MEASURE)
            arraysize = samples;    // return data size is number of samples
        else
            samples = arraysize;   // Just to keep the code the same.
        
		if (invalue.GetSize(1) < samples)
		{
			invalue.Resize(pins.GetNumPins(), samples, 0.0); // TODO: pad with invalid value instead of zeroes
		}

        // A digitized measure still returns data in a different format
        // Only a single pin can be used with digitized.
        if (DigitizedMeas)
            {
            if (numpins > 1)
                {
                // Error
                }
            else
                {
                // Set up arrays for meas call
                midx = 0;
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                    {
                    piter = pins.Begin((*siter));
                    site = (*piter).GetSite();
                    int_site = (int) site;
                    instance = (*piter).GetInstance();
                    inv_val = FXTMPPRInvalidMeasureValue->GetCache(instance);
                    /*timedout =*/ FXTMPPRTimeoutBool->GetCache(instance); 
                    
                    // get pointer to the FloatS1D for this site/pin_index
                    FloatS2DRef tmpRef = invalue[site];
                    tmpRef.GetPointers(resultStart, resultEnd);

                    sites[midx] = int_site;
                    pgids[midx] = (*piter).GetPgid();
                    pin_indexes[midx] = pindex;
                    measure_ptrs[midx] = resultStart;
                    num_loops = midx + 1;
                    midx++;
                    }
                msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, num_loops, samples);

//                 for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
//                     {
//                     site = *siter;
//                     int_site = *siter;

//                     // get pointer to the FloatS1D for this site/pin_index
//                     FloatS2DRef tmpRef = invalue[site];
//                     utl_GetValidInternalVariable(tmpRef)->GetPointers(resultStart, resultEnd);
//                     index_start = 0;  // Only one pin
//                     for (int i = index_start; i < index_start + samples ; i++)
//                         *resultStart++ = get_value[i][int_site];
//                     }

//                 msd_status = EVm_GetTMUMeasurements (pgid, get_value);
                if (msd_status != MSD_OK)
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Legacy driver error in read samples.)",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }

//                 for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
//                     {
//                     site = *siter;
//                     int_site = *siter;

//                     // get pointer to the FloatS1D for this site/pin_index
//                     FloatS2DRef tmpRef = invalue[site];
//                     utl_GetValidInternalVariable(tmpRef)->GetPointers(resultStart, resultEnd);
//                     index_start = 0;  // Only one pin
//                     for (int i = index_start; i < index_start + samples ; i++)
//                         *resultStart++ = get_value[i][int_site];
//                     }
                }
            }
        else   // Not digitized, so multiple pins are OK
            {
            for (int pindex = 0, midx = 0; pindex < numpins; pindex++)
                {
                for (piter = pins.Begin(pindex); !piter.End(); piter++)
                    {
                    site = (*piter).GetSite();
                    int_site = (int) site;
                    instance = (*piter).GetInstance();
                    inv_val = FXTMPPRInvalidMeasureValue->GetCache(instance);
                    /*timedout =*/ FXTMPPRTimeoutBool->GetCache(instance); 
                    
                    // get pointer to the FloatS1D for this site/pin_index
                    FloatS2DRef tmpRef = invalue[site];
                    tmpRef.GetPointers(resultStart, resultEnd);
                    resultPtr = resultStart + (pindex * samples);
                    
                    sites[midx] = int_site;
                    pgids[midx] = (*piter).GetPgid();
                    pin_indexes[midx] = pindex;
                    measure_ptrs[midx] = resultPtr;
                    num_loops = midx + 1;
                    midx++;
                    }
                }

            msd_status |= EVm_GetTMUSampleMeasurements(measure_ptrs, sites, pgids, pin_indexes, inv_val, num_loops, samples);

//             for (int pindex = 0; pindex < numpins; pindex++)
//                 {
//                 piter = pins.Begin(pindex);
//                 int pgid    = (*piter).GetPgid();
//                 EVm_GetTMUMeasurements (pgid, get_value);
//                 for (piter = pins.Begin(pindex); !piter.End(); piter++)
//                     {
//                     SITE site = (*piter).GetSite();
//                     for (int nSample = 0; nSample < samples; nSample++)
//                         {
//                         invalue[site][pindex][nSample] = get_value[nSample][site];
//                         }
//                     }
//                 }
            }
	}
}


void FXTMP_PR_READ_MIN::Read (const utl_IPinML& pins,   FloatM1D& invalue)
{
	if (SaveStartType == UTL_TMU_START_USER)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING,
				"The ReadMeasureStats() is not supported if user starts measure with Start() API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	utl_IPinMLIter piter;
	utl_IRWFloatM1DIter viter (invalue, piter);

	{
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int chan, refchan;
			double result, min, max, stddev, avg;
			chan = (*piter).GetInstance();
                        int res = (*piter).GetResource();
                        if (is_fxtmp_pin(res))
		    {
			   chan = res;
		    }
			EVm_GetTMUMeasResults(chan, &refchan, &result, &min, &max, &stddev, &avg);
			*viter = min;
		}
	}
	if ( UTL_PROPERTY_MANAGER::GetSimulation() )
	{
		for (piter = pins.Begin(); !piter.End(); piter++)
			*viter = 0.0;
		return;
	}
}

void FXTMP_PR_READ_MAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
	if (SaveStartType == UTL_TMU_START_USER)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING,
				"The ReadMeasureStats() is not supported if user starts measure with Start() API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter(invalue, piter);

	{
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int chan, refchan;
			double result, min, max, stddev, avg;
            chan = (*piter).GetInstance();
                        int res = (*piter).GetResource();
                        if (is_fxtmp_pin(res))
            {
                chan = res;
            }
			EVm_GetTMUMeasResults(chan, &refchan, &result, &min, &max, &stddev, &avg);
			*viter = max;
		}
	}
    if (UTL_PROPERTY_MANAGER::GetSimulation())
	{
		for (piter = pins.Begin(); !piter.End(); piter++)
			*viter = 0.0;
		return;
	}
}

void FXTMP_PR_READ_STDDEV::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
	if (SaveStartType == UTL_TMU_START_USER)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING,
				"The ReadMeasureStats() is not supported if user starts measure with Start() API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter(invalue, piter);

	{
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int chan, refchan;
			double result, min, max, stddev, avg;
            chan = (*piter).GetInstance();
                        int res = (*piter).GetResource();
                        if (is_fxtmp_pin(res))
            {
                chan = res;
            }
			EVm_GetTMUMeasResults(chan, &refchan, &result, &min, &max, &stddev, &avg);
			*viter = stddev;
		}
	}
    if (UTL_PROPERTY_MANAGER::GetSimulation())
	{
		for (piter = pins.Begin(); !piter.End(); piter++)
			*viter = 0.0;
		return;
	}
}

void FXTMP_PR_READ_EVENT_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
	if (SaveStartType == UTL_TMU_START_USER)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING,
				"The ReadMeasureStats() is not supported if user starts measure with Start() API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter(invalue, piter);

	{
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
		}
	}
    if (UTL_PROPERTY_MANAGER::GetSimulation())
	{
		for (piter = pins.Begin(); !piter.End(); piter++)
			*viter = 0;
		return;
	}
}
//-----------------------------------------------------------------------------------------------------
//-----------------------                 Measure By Count                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class FXTMP_PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    FXTMP_PR_MEASURE_COUNT_SETUP(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
#ifdef UNUSED_VALIDATION_CODE
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;  //
#endif
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool FXTMP_PR_MEASURE_COUNT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    if (!fxtmpPropertyManager->ValidateProperty(TMU_PR_DIGITAL_FREQ_COUNT, pins, st.PulseCount)/*|| !fxtmpPropertyManager->ValidateProperty( TMU_PR_READ_RESOLUTION, pins, st.Expected ) */)
        return (false);

    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        utl_IRFloatM1DIter ExpFreq_iter(st.Expected, piter);
            int hwType = (*piter).GetHardwareType();
	    int hwIndex = 0;
	    for (int jj = 0; jj < ValidHWTypeV.size(); jj++) 
	    {
            if (ValidHWTypeV[jj] == hwType)
		{
		    hwIndex = jj;
		    break;
		}
	    }
	    FloatS maxFreq = MaxExpectedFreqs[hwIndex];
        if ((*ExpFreq_iter > maxFreq) ||
            (*ExpFreq_iter < FXTMP_MIN_EXP_FREQ_BY_COUNT))
            {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Invalid Expected Frequency value.", 
                                *piter,          
                            "Value",
                            FloatS(*ExpFreq_iter),
                            "Min constraint",
                            FloatS(FXTMP_MIN_EXP_FREQ_BY_COUNT),
                            "Max constraint",
                            maxFreq,
                            __FILE__,
                            __LINE__);
        }
    }

    UTL_PROPERTY_MANAGER *digPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:  //
            break;
        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:  //
        {
            if (st.TriggerMode == UTL::TMU_TRIGGER_START && ((st.TriggerPatternId == -1) || (st.TriggerLabelId == -1)))
            {
	 	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"TMU_TRIGGER_START requires Trigger location (FXTMP_PR_MEASURE_COUNT_SETUP)",
				NO_SITES,
				UTL_VOID,
			__FILE__, __LINE__);
                return (false);
            }
            if (!digPropertyManager->ValidateProperty(DIGITAL_PR_PB_PAT_START, st.BurstId) ||
                !fxtmpPropertyManager->ValidateProperty(TMU_PR_MEASURE_TRIGGER_MODE, pins,
                                                        TMUTriggerModeM1D(pins.GetNumPins(), st.TriggerMode.GetScalarValue())))
                return (false);
            }
            break;
	default:
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FXTMP_PR_MEASURE_COUNT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
	} // switch(st.Task)
    return (true);
} // bool FXTMP_PR_MEASURE_COUNT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

#ifdef UNUSED_VALIDATION_CODE
bool FXTMP_PR_MEASURE_COUNT_SETUP::Validate(int /*hw_type*/, int /*pin_index*/, const UTL_GENERIC_STRUCT& /*value*/) const
                                            {
    return (true);
} // bool FXTMP_PR_MEASURE_COUNT_SETUP::Validate (int hw_type, ......
#endif

void FXTMP_PR_MEASURE_COUNT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    UTL_PROPERTY_MANAGER *digPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");

    const int CHANS_PER_PATGEN = 4;
    const int32 EVe_GATE_ACTIVE         = 0x200000;  // TSFREQC Gate Active bit
    const int32 EVe_MEASURE_OVERFLOW    = 0x100000;  // TSFREQC Overflow bit
    const int32 EVe_MEASURE_VALID_BITS  = 0xFFFFF;

    const int32 EVe_FREQ_RESET          = 0x80000;   // TSFREQM RESET Frequency Counter
    const int32 EVe_FREQ_ASYNC_ENABLE   = 0x3000;    // TSFREQM Freq Count Enable

// Prescaler bit is in SETUP register as "DIV" not in TSFREQM.
// DCOMP bit should be turned on together 
// so the data is 0x16000 instead of 0x14000.
    const int32 EVe_FREQ_PRESCALER_ON   = 0x16000;   // SETUP Divide mode / DCOMP
    const int32 EVe_FREQ_PRESCALER_OFF  = 0x12000;   // SETUP No Divide mode / DCOMP
    const double EVe_FREQ_PRESCALER_F   = 200e6;     // Prescaler turned on above 200MHz
    const int32 EVe_FREQ_PRESCALER_V    = 8;         // Prescaler divides by 8
    const int32 MAX_SAMPLES             = 0xfffff;   // The hardware can count up to 20 bits
    //
    // these values represent the ranges available in the hardware.
    struct EVe_FrequencyLookupT
    {
        float gateTime;   // gate time for this range
        int32 sync_bits;  // TSFREQM bits to set up this range with a pattern
        int32 async_bits; // TSFREQM bits to set up this range asynchronously
    };

    static struct EVe_FrequencyLookupT EVe_FrequencyLookup[] = {
        { 10e-6, 0x80860, 0x80840 },
        { 100e-6, 0x80960, 0x80940 },
        { 1e-3, 0x80A60, 0x80A40 },
        { 10e-3, 0x80B60, 0x80B40 },
        { 100e-3, 0x80C60, 0x80C40 },
        { 1000e-3, 0x80D60, 0x80D40 }
    };

    int32 numRanges = sizeof(EVe_FrequencyLookup) / sizeof(EVe_FrequencyLookupT);

    double RangeScaler = ev_conf.GetBasePeriod() / MIN_BASE_PERIOD;  // The ranges change with the base period so adjust
    double FreqScaler = 1.0 / RangeScaler;                         //   them if the base period is not at default
    MeasureCountChannels.clear();
    /////////////////////////////////////////////////////////////////////////
    // Iterate over the pin list and get some information about each channel
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter expIter(st.Expected, piter);
    utl_IRUnsignedM1DIter pulseIter(st.PulseCount, piter);
    int max_patgen = 0;          // largest patgen in use
    bool all_same_range = true;  // all channels use the same range and prescale
    bool last_prescale = false;
    int last_range = -1;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        double expFrequency = *expIter;
        unsigned int expPulseCount = *pulseIter;
        int instance = (*piter).GetInstance();
        int patgen = instance / CHANS_PER_PATGEN;
        max_patgen = std::max(patgen, max_patgen);
        UTL::SITE site = (*piter).GetSite();
        int channelRange = -1;
        bool usePrescaler = false;

        // pick a range based on the expected value, or just pick one
        // if we don't even have that.
        if (expPulseCount == 0 || expFrequency == 0)
        {
            double gateTime = TR_NO_FLOAT;
            if (expFrequency == 0 || expFrequency >= (10e6 * FreqScaler))
                channelRange = 2;
            else if (expFrequency >= (100e3 * FreqScaler)) 
                channelRange = 3;
            else if (expFrequency >= (10e3 * FreqScaler))
                channelRange = 4;
            else
                channelRange = 5;
        }
        else // select range based on expected value and pulse count
        {
            usePrescaler = (expFrequency > EVe_FREQ_PRESCALER_F);
            double gateTime = expPulseCount / expFrequency;
            // find the range with the largest gate time that is smaller
            // than the expected signal duration and won't overflow the
            // result register
            for (int range = numRanges - 1; range >= 0; range--)
            {
                double rangeGateTime = EVe_FrequencyLookup[range].gateTime * RangeScaler;
                int samples = (int) (rangeGateTime * expFrequency);
                samples /= (usePrescaler) ? EVe_FREQ_PRESCALER_V : 1;
                if (gateTime >= rangeGateTime && (samples < MAX_SAMPLES))
                {
                    channelRange = range;
                    break;
                }
            }
            // expected duration is too short, this will probably result in an underflow
            if (channelRange == -1) 
                channelRange = 0;
        }
        // checks to see if all channels use the same range / prescale value
        // if they do we can use broadcast writes to set up the measurement
        if (last_range != -1 && 
            (last_range != channelRange || last_prescale != usePrescaler))
            all_same_range = false;
        last_range = channelRange;
        last_prescale = usePrescaler;
        //
        // Store in cache
        double GateTime = EVe_FrequencyLookup[channelRange].gateTime * RangeScaler;
        FXTMPGateTime->SetCache(instance, GateTime);
        FXTMPResolution->SetCache(instance, 1 / GateTime);
        FXTMPPRReadStatus->SetCache(instance, TMU_STATUS_BUSY);
        MeasureCountChannels[instance] = channelInfo(site, instance, instance / CHANS_PER_PATGEN, channelRange, usePrescaler,
                                                     GateTime);
    }

    //////////////////////////////////////////////////////////////////////////////////////
    // There is only one hardware resource per patgen for this measurement.
    // If the user requests more than one channel per patgen, we have to run
    // multiple times. These are the phases.
    //////////////////////////////////////////////////////////////////////////////////////
    // figure out how many channels we have for each patgen. The max will be the number
    // of phases
    std::vector<int> phaseCount;  // number of channels in use per patgen
    phaseCount.resize(max_patgen + 1, 0);
    for (std::map<int, channelInfo>::iterator channelsIter = MeasureCountChannels.begin(); 
        channelsIter != MeasureCountChannels.end(); channelsIter++)
    {
        int patgen = channelsIter->second.m_patgen;
        phaseCount[patgen]++;
    }
    int numPhases = *(std::max_element(phaseCount.begin(), phaseCount.end()));
    //
    // Assign channels to phases
    std::vector<std::vector<int> > phaseChans;  // array of channels per phase
    phaseCount.clear();
    phaseCount.resize(max_patgen + 1, 0);
    phaseChans.resize(numPhases);
    for (std::map<int, channelInfo>::iterator channelsIter = MeasureCountChannels.begin();
            channelsIter != MeasureCountChannels.end();
        channelsIter++)
    {
        // If the number of phases is the max (i.e. all channels on at least one patgen require measuring)
        // we can use broadcast writes to set up the channels, so stuff each channel into a phase based
        // on it's slice on the patgen.
        // If not, assign each patgen's channels to phases first-come, first-served. This should minimize
        // the number of phases we need to execute
        int channel = channelsIter->first;
        int patgen = channelsIter->second.m_patgen;
        int patgenChan = channel % CHANS_PER_PATGEN;
        int phase = (numPhases == CHANS_PER_PATGEN) ? patgenChan : phaseCount[patgen]++;
        phaseChans[phase].push_back(channel);
    }

    //
    // MAIN LOOP, iterate over phases
    std::map<int, double> results;  // frequency measurements per channel
    std::map<int, int> pulseCount;  // pulse count per channel
    for (int phase = 0; phase < numPhases; phase++)
    {
        evReg.Write(CBALL, 0, 3);
        evReg.Write(TSFREQM, 0, EVe_FREQ_RESET);
        evReg.Write(CBALL, 0, 2);
        //
        // Select frequency measure input
        if (numPhases == CHANS_PER_PATGEN)
        {   // we are using all of the phases, set them up with a broadcast write
            evReg.Write(CBALL, 0, 3);
            evReg.Write(TSFREQM, 0, ((0x10) | phase));
            evReg.Write(CBALL, 0, 2);
        }
        else
        {   // not using all phases, iterate over the pin list for each phase
            for (std::vector<int>::iterator channelIter = phaseChans[phase].begin(); 
                channelIter != phaseChans[phase].end(); channelIter++)
                evReg.Write(TSFREQM, *channelIter,
                             ((0x10) | (*channelIter % CHANS_PER_PATGEN)));
        }
        //
        // Select range and prescale
        int max_range = 0;
        if (all_same_range)
        {   // broadcast write
            evReg.Write(CBALL, 0, 3);
            int tsfreqm = (st.Task == UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK) ? 
                          EVe_FrequencyLookup[last_range].async_bits : 
                          EVe_FrequencyLookup[last_range].sync_bits;
            evReg.Write(TSFREQM, 0, tsfreqm);
            evReg.Write(SETUP, 0, (last_prescale) ? EVe_FREQ_PRESCALER_ON : EVe_FREQ_PRESCALER_OFF);
            evReg.Write(CBALL, 0, 2);
            max_range = last_range;
        }
        else
        {   // serial write
            for (std::vector<int>::iterator channelIter = phaseChans[phase].begin(); 
                channelIter != phaseChans[phase].end(); channelIter++)
            {
                int range = MeasureCountChannels[*channelIter].m_range;
                max_range = std::max(range, max_range);
                bool usePrescaler = MeasureCountChannels[*channelIter].m_usePrescaler;
                int tsfreqm =
                        (st.Task == UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK || st.TriggerMode == TMU_TRIGGER_NOW) ?
                              EVe_FrequencyLookup[range].async_bits : 
                              EVe_FrequencyLookup[range].sync_bits;
                evReg.Write(TSFREQM, *channelIter, tsfreqm);
                evReg.Write(SETUP, *channelIter, usePrescaler ? EVe_FREQ_PRESCALER_ON : EVe_FREQ_PRESCALER_OFF);
            }
        }
        //
        // Start Pattern
        if (st.Task == UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK)  // PatSetup
        {
            // Setup up trigger on address mode
            int triggerAddr = -1;
            UTLBurstExecSupport ActBurstSupport(st.BurstId);
            UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
            sliceItr.Begin();
            XS_Plid plid(*sliceItr, st.TriggerLabelId);
            if (plid.Valid())
            {
                unsigned int patternLoadAddr(0xFFFFFFFF);
                XS_PatternLV *lv = XS_PatternLVManager::Instance()->GetPatternPid(plid.GetPid());
                patternLoadAddr = lv->GetPhysicalAddr();
                triggerAddr = plid.GetVectorOffset() + patternLoadAddr;
            }

            // program trigger on address to label address
            if (triggerAddr != -1)
            {
                evReg.Write(CPATM1, 0, EVr_AC_TRIGADD_ON);
                evReg.Write(CPAFTA, 0, triggerAddr);
            }
            UTL_PAT_BURST_STRUCT burstStruct(UTL_PAT_BURST_EXECUTE, IntS(st.BurstId));
            digPropertyManager->WriteProperty(DIGITAL_PR_BURST_TASK, burstStruct);
            ev_delay(50e-6); // allow pattern system to come up
        }

        //
        // Trigger asynchronous measurement (no pattern and trigger now modes)
        if (st.Task == UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK || st.TriggerMode == TMU_TRIGGER_NOW)
        {   // asynchronous measurement, no pattern execution necessary
            evReg.Write(CBALL, 0, 3);
            evReg.Write(TSFREQM, 0, EVe_FREQ_ASYNC_ENABLE);
            evReg.Write(CBALL, 0, 2);
            DelayManager->QueueSystemDelay(EVe_FrequencyLookup[max_range].gateTime * RangeScaler);
            DelayManager->WaitForSystem();
            if (st.Task == UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK)
                digPropertyManager->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_ABORT));
        }
        else
        {
            digPropertyManager->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_WAIT));
            evReg.Write(CPATM1, 0, EVr_AC_TRIGADD_OFF);
        }
        //
        // Read the results, this should get moved to the read etic, or maybe just stuffed into a cache
        for (std::vector<int>::iterator channelIter = phaseChans[phase].begin(); 
            channelIter != phaseChans[phase].end(); channelIter++)
        {
            int channel = *channelIter;
            UTL::SITE site = MeasureCountChannels[channel].m_site;
            int instance = MeasureCountChannels[channel].m_instance;
            int pulseCount = -1;
            pulseCount = evReg.Read(TSFREQC, channel);
            if (pulseCount & EVe_GATE_ACTIVE)
            {
                while (((pulseCount & EVe_GATE_ACTIVE) == EVe_GATE_ACTIVE) &&
                       ((pulseCount & EVe_MEASURE_OVERFLOW) != EVe_MEASURE_OVERFLOW))
                {
                    pulseCount = evReg.Read(TSFREQC, channel);
                    UTL_DRIVER::CheckForReset();
                }
            }
            if ((pulseCount & EVe_MEASURE_OVERFLOW) == 0)   // Check for overflow
            {
                pulseCount &= EVe_MEASURE_VALID_BITS;
                if (pulseCount < 3)                         // Check for underflow
                    pulseCount = 0;
                else if (MeasureCountChannels[channel].m_usePrescaler)
                    pulseCount *= EVe_FREQ_PRESCALER_V;
                FXTMPPRReadStatus->SetCache(instance, TMU_STATUS_IDLE);  // no error
            }
            else
            {
                FXTMPPRReadStatus->SetCache(instance, TMU_STATUS_OVERFLOW);  // overflow
            }
            FXTMPPulseCount->SetCache(instance, pulseCount);
            FXTMPPRMeasureType->SetCache(instance, TMU_MEASURE_FREQUENCY_COUNTER);
            MeasureCountChannels[channel].m_pulseCount = pulseCount; // store the result
            FXTMPPRReadAverage->SetCache(instance, pulseCount * MeasureCountChannels[channel].m_resolution);
        } // for (std::vector<int>::iterator channelIter = phaseChans[phase].begin()
    } // for (int phase = 0; phase < numPhases; phase++)
    evReg.Write(CBALL, 0, 3);
    evReg.Write(TSFREQM, 0, EVe_FREQ_RESET);
    evReg.Write(SETUP, 0, 0x10000);  // Turn DCOMP bit OFF
    evReg.Write(CBALL, 0, 2);
} // void FXTMP_PR_MEASURE_COUNT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)

//-----------------------------------------------------------------------------------------------------
//-----------------------                   MISC                              -------------------------
//-----------------------------------------------------------------------------------------------------

// CHECK INITIALIZE VALUES   --

class FXTMP_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    FXTMP_PR_INITIALIZE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }
    
    void Write(const utl_IPinML& pins, const int& value);
};

void FXTMP_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
        {
    if (getenv("FXTMP_LEGACY_DEBUG") != NULL)
        EVm_SetTMUDebugFlag(true);
    else
        EVm_SetTMUDebugFlag(false);

    utl_IPinMLIter   piter;
    double           invalid = UTL_FAIL_VALUE;
    double           def_freq = FXTMP_MIN_EXP_FREQ;
    TMUMeasureTypeS mtype(TMU_MEASURE_RISE_TIME);
    TMUFilterTypeS def_ftype(TMU_FILTER_BYPASS);
    TMUConnectPathS def_path(TMU_DISCONNECTED);
    TMUComparatorS def_cmp_lo(TMU_CMP_LOW);
    TMUComparatorS def_cmp_hi(TMU_CMP_HIGH);
    TMUEdgeTypeS def_rising(TMU_RISING_EDGE);
    TMUTriggerTypeS def_trigger(TMU_TRIGGER_IMMEDIATE);

    FXTMPPRTimeout->SetCache(1.0);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        int res = (*piter).GetResource();
        if (is_fxtmp_pin(res))
        {
            FXTMPPRFilterType->SetCache(instance, def_ftype);
            FXTMPPRFilterFreq->SetCache(instance, def_freq);
            FXTMPPRConnectPath->SetCache(instance, def_path);
        }

        FXTMPPRSamples->SetCache(instance, 1);
        FXTMPPREvents->SetCache(instance, 1);
        FXTMPPRPrescaler->SetCache(instance, 1);
        FXTMPPRTriggerEventDelay->SetCache(instance, 0);        
        FXTMPPRTriggerTimeDelay->SetCache(instance, 0.0);

            //--------Levels
            
        FXTMPPRInvalidMeasureValue->SetCache(instance, invalid);
        FXTMPPRTimeoutBool->SetCache(instance, false);
        FXTMPPRMeasureType->SetCache(instance, mtype);
        FXTMPPRStartComparator->SetCache(instance, def_cmp_lo);
        FXTMPPRStopComparator->SetCache(instance, def_cmp_hi);
        FXTMPPRStartEdge->SetCache(instance, def_rising);
        FXTMPPRStopEdge->SetCache(instance, def_rising);

        //--------Triggers
        FXTMPPRTriggerType->SetCache(instance, def_trigger);
        FXTMPPRTriggerEdge->SetCache(instance, def_rising);
        }
    }



//-----------------------------------------------------------------------------------------------------
//---------------------------                   Initialize                  ---------------------------
//-----------------------------------------------------------------------------------------------------

void FXTMP_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
    {
    // if runtime 
    if (UTL_DRIVER_MODE_RUNTIME ==  driver_mode)
	{
        // create new resource descriptor
        UTL_RESOURCE_DESCRIPTOR *fxtmp_resource = new UTL_RESOURCE_DESCRIPTOR("FXTMU", 1, 3, 1, EVc_AnalogPin, UTL::PINTYPE_TMU_PIN);

        // add hardware types
        UTL_RESOURCE_BOARD_INFO	boardInfo;
        boardInfo.HardwareType = HWTypeFXTMP;
        boardInfo.BoardName    = "TH_TMBDFX_TMU";
        boardInfo.PartNumber   = "974-1011";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        fxtmp_resource->AddHardwareType(HWTypeFXTMP, boardInfo);
        
        boardInfo.HardwareType = HWTypeFXTMP;
        boardInfo.BoardName    = "TH_TMBDFX_TMU_REFCLK";
        boardInfo.PartNumber   = "974-0500";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        fxtmp_resource->AddHardwareType(HWTypeFXTMP, boardInfo);
        
        boardInfo.HardwareType = HWTypeFXTMP;
        boardInfo.BoardName    = "TH_TMBDFX_DIR_TMP";
        boardInfo.PartNumber   = "974-1108";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        fxtmp_resource->AddHardwareType(HWTypeFXTMP, boardInfo);
        
        boardInfo.HardwareType = HWTypeFXTMP;
        boardInfo.BoardName    = "TH_TMBDFX_DIR_TMP_REFCLK";
        boardInfo.PartNumber   = "974-1110";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        fxtmp_resource->AddHardwareType(HWTypeFXTMP, boardInfo);
        
        std::vector<std::string> fxtmpPrefixes;
        fxtmpPrefixes.push_back("TMU");
        fxtmp_resource->SetPrefixes(fxtmpPrefixes);

        std::vector<std::string> fxtmpSuffixes;
        fxtmpSuffixes.push_back("A");
        fxtmpSuffixes.push_back("B");
        fxtmpSuffixes.push_back("TRIG");
        fxtmp_resource->SetSuffixes(fxtmpSuffixes);

        // register descriptor with resource manager
        RegisterResource(fxtmp_resource);
	}

    // Set up the utl_HWAttr to filter the pin lists

    ValidHWTypeV.push_back(HWTypeFXTMP);
    ValidHWTypeV.push_back(HWTypeFX1);
    ValidHWTypeV.push_back(HWTypeFX2);
    ValidHWTypeV.push_back(HWTypeFXHV);
    ValidHWTypeV.push_back(HWTypeFXHS);

    // REGISTER PROPERTIES
    //connect
    
    RegisterProperty (                         new FXTMP_PR_CONNECT_SETUP          (TMU_PR_CONNECT_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                         new FXTMP_PR_RANGE_SETUP            (TMU_PR_RANGE_SETUP,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                         new FXTMP_PR_FILTER_SETUP           (TMU_PR_FILTER_SETUP,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                         new FXTMP_PR_TEST_CMP_SETUP         (TMU_PR_TEST_CMP_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty ( FXTMPPRConnectPath    = new FXTMP_PR_CONNECT_PATH           (TMU_PR_CONNECT_PATH,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( FXTMPPRMaxVRange      = new FXTMP_PR_RANGE_VMAX             (TMU_PR_RANGE_VMAX,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( FXTMPPRMinVRange      = new FXTMP_PR_RANGE_VMIN             (TMU_PR_RANGE_VMIN,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( FXTMPPRFilterType     = new FXTMP_PR_FILTER_TYPE            (TMU_PR_FILTER_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( FXTMPPRFilterFreq     = new FXTMP_PR_FILTER_FREQUENCY       (TMU_PR_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    
    //levels
    
    RegisterProperty (                    new FXTMP_PR_VLEVELS_SETUP        (TMU_PR_VLEVELS_SETUP,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new FXTMP_PR_TRIGGER_SETUP        (TMU_PR_TRIGGER_SETUP,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new FXTMP_PR_TRIGGER_DELAY_SETUP  (TMU_PR_TRIGGER_DELAY_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty ( FXTMPPRVoh       = new FXTMP_PR_VOH                  (TMU_PR_VOH,                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRVohHyst   = new FXTMP_PR_VOH_HYST             (TMU_PR_VOH_HYST,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRVol       = new FXTMP_PR_VOL                  (TMU_PR_VOL,                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRVolHyst   = new FXTMP_PR_VOL_HYST             (TMU_PR_VOL_HYST,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRVTrig     = new FXTMP_PR_VTRIG                (TMU_PR_VTRIG,               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRVTrigHyst = new FXTMP_PR_VTRIG_HYST           (TMU_PR_VTRIG_HYST,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRCmpVState = new FXTMP_PR_CMP_VSTATE           (TMU_PR_CMP_VSTATE,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( FXTMPPRTestState = new FXTMP_PR_TEST_STATE           (TMU_PR_TEST_STATE,          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    
    // Measure
    
    RegisterProperty (                               new FXTMP_PR_MEASURE_SETUP          (TMU_PR_MEASURE_SETUP,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                               new FXTMP_PR_MEASURE_COUNT_SETUP    (TMU_PR_MEASURE_COUNT_SETUP,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty ( FXTMPPRInvalidMeasureValue  = new FXTMP_PR_INVALID_MEASURE_VALUE  (TMU_PR_INVALID_MEASURE_VALUE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    
    RegisterProperty ( FXTMPPRMeasureType          = new FXTMP_PR_MEASURE_TYPE         (TMU_PR_MEASURE_TYPE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRStartComparator      = new FXTMP_PR_START_COMPARATOR     (TMU_PR_START_COMPARATOR,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRStopComparator       = new FXTMP_PR_STOP_COMPARATOR      (TMU_PR_STOP_COMPARATOR,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRStartEdge            = new FXTMP_PR_START_EDGE           (TMU_PR_START_EDGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRStopEdge             = new FXTMP_PR_STOP_EDGE            (TMU_PR_STOP_EDGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty ( FXTMPPRDelayDirection       = new FXTMP_PR_DELAY_DIRECTION      (TMU_PR_DELAY_DIRECTION,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRDigitizeMode         = new FXTMP_PR_DIGITIZE_MODE        (TMU_PR_DIGITIZE_MODE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRSamples              = new FXTMP_PR_SAMPLES              (TMU_PR_SAMPLES,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty ( FXTMPPREvents               = new FXTMP_PR_EVENTS               (TMU_PR_EVENTS,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty (                               new FXTMP_PR_START                (TMU_PR_START,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
//     RegisterProperty (                               new FXTMP_PR_WAIT                 (TMU_PR_WAIT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty ( FXTMPPRTimeoutBool          = new FXTMP_PR_TIMEOUT_BOOL         (TMU_PR_TIMEOUT_BOOL,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty ( FXTMPPRReadStatus           = new FXTMP_PR_READ_STATUS         (TMU_PR_READ_STATUS,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRReadSamples          = new FXTMP_PR_READ_SAMPLES         (TMU_PR_READ_SAMPLES,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRReadAverage          = new FXTMP_PR_READ_AVERAGE         (TMU_PR_READ_AVERAGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRReadMin              = new FXTMP_PR_READ_MIN         (TMU_PR_READ_MIN,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRReadMax              = new FXTMP_PR_READ_MAX         (TMU_PR_READ_MAX,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRReadStddev           = new FXTMP_PR_READ_STDDEV         (TMU_PR_READ_STDDEV,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRReadEventCount       = new FXTMP_PR_READ_EVENT_COUNT         (TMU_PR_READ_EVENT_COUNT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty ( FXTMPPRTriggerTimeDelay     = new FXTMP_PR_TRIGGER_TIME_DELAY  (TMU_PR_TRIGGER_TIME_DELAY,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRTriggerEventDelay    = new FXTMP_PR_TRIGGER_EVENT_DELAY  (TMU_PR_TRIGGER_EVENT_DELAY,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPulseCount             = new FXTMP_PR_DIGITAL_FREQ_COUNT    (TMU_PR_DIGITAL_FREQ_COUNT,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    RegisterProperty ( FXTMPGateTime               = new FXTMP_READ_GATE_TIME    (TMU_READ_GATE_TIME,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    RegisterProperty ( FXTMPResolution             = new FXTMP_PR_READ_RESOLUTION    (TMU_PR_READ_RESOLUTION,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    RegisterProperty ( FXTMPMeasureTriggerMode	   = new FXTMP_PR_MEASURE_TRIGGER_MODE	(TMU_PR_MEASURE_TRIGGER_MODE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

//------------Triggers

    RegisterProperty ( FXTMPPRTriggerType   	   = new FXTMP_PR_TRIGGER_TYPE	       (TMU_PR_TRIGGER_TYPE,  	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRTriggerEdge          = new FXTMP_PR_TRIGGER_EDGE	       (TMU_PR_TRIGGER_EDGE,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRTriggerSync          = new FXTMP_PR_TRIGGER_SYNC         (TMU_PR_TRIGGER_SYNC,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

// ------------------ Misc
    RegisterProperty (                               new FXTMP_PR_INITIALIZE		( TMU_PR_INITIALIZE,	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( FXTMPPRTimeout	= new FXTMP_PR_TIMEOUT	( TMU_PR_TIMEOUT,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRMuxMode	= new FXTMP_PR_MUX_MODE	( TMU_PR_MUX_MODE,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( FXTMPPRPrescaler	= new FXTMP_PR_PRESCALER( TMU_PR_PRESCALER,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    //TO DO: REGISTER SETUP PROPERTIES
    
    fxtmpPropertyManager = ::FXTMPDriver->GetPropertyManager();

    // Set up the FXTMP direct path resource numbers
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    int ResTypeTMU = mgr->GetResourceType("FXTMU");  
    first_fxtmp_instance = mgr->GetFirstResource(ResTypeTMU);
    
    //cout << "######### Early Setting FXTMU1_A to " << first_fxtmp_instance << " ################" << endl;
    EVm_SetTMUResourceID(first_fxtmp_instance);
    
    //
    //  register the GDT instrument for the hardware type
    //  Save ptrs to the classes to call Set_Fxtmp_Rsrc in each.
    //
    RegisterGDTInstrument(new FXTMP_GDT_Instrument(HWTypeFXTMP));
    RegisterGDTInstrument(new FXTMP_GDT_Instrument(HWTypeFX1));
    RegisterGDTInstrument(new FXTMP_GDT_Instrument(HWTypeFX2));

    }

void FXTMP_DRIVER::InitializeEntirePropertyCache ()
    {
    for (int i = 0 ; i < GetPropertiesNum() ; i++)
        if (GetProperty (i))
            GetProperty (i)->InitializeCache();
    }

void FXTMP_DRIVER::SetBoardIDs(std::vector<UTL_BOARD_ENTRY>&crate_board_info, bool &OkayToUnload)
{
    const char *fxTMPName1 	= "TH_TMBDFX_TMU";
    const char *fxTMPName2 	= "TH_TMBDFX_TMU_REFCLK";
    //const char *fxTMPName3 = "TH_TMBDFX_DIR";
    //const char *fxTMPName4 = "TH_TMBDFX_DIR_REFCLK";
    const char *fxTMPName5 	= "TH_TMBDFX_DIR_TMP";
    const char *fxTMPName6 	= "TH_TMBDFX_DIR_TMP_REFCLK";
    
    //	Go through the passed boards and set flag to false if it finds boards this driver can 
    //	control. Otherwise this driver will end up loaded on HF/HFi and it will try to talk to 
    //	X-series hardware.
    
    OkayToUnload = true;
    for (int board = 0; board < crate_board_info.size(); board++)
	{
        if (strcmp((const char *) (crate_board_info[board].brd_name), fxTMPName1) == 0
            || strcmp((const char *) (crate_board_info[board].brd_name), fxTMPName2) == 0
            || strcmp((const char *) (crate_board_info[board].brd_name), fxTMPName5) == 0
            || strcmp((const char *) (crate_board_info[board].brd_name), fxTMPName6) == 0)
            {
            OkayToUnload = false;
            break;
            }
	}
}

void FXTMP_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
    {
    int pin_idx = 0;
    int slot_idx = 0;
    switch (driver_event)
        {
    
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
            {
            //cout << "######### Setting FXTMU1_A to " << first_fxtmp_instance << " ################" << endl;
            EVm_SetTMUResourceID(first_fxtmp_instance);
            EVm_InitTMU();
            }
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            {
            InitializeEntirePropertyCache();
            //cout << "####UTL_DRIVER_EVENT_PROGRAM_START##### Setting FXTMU1_A to " << first_fxtmp_instance << " ################" << endl;
            EVm_SetTMUResourceID(first_fxtmp_instance);
            EVm_InitTMU();
            }     
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            //intialize FXTMP
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: 
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;  
        case UTL_DRIVER_EVENT_END_OF_TEST:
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

extern "C" UTL_DRIVER* get_fxtmp_driver_instance()
    {
    if (!FXTMPDriver) FXTMPDriver = new FXTMP_DRIVER();
    //    memset (ClearMeasurementsBySlots, 0, sizeof (ClearMeasurementsBySlots));
    return FXTMPDriver;
    }
