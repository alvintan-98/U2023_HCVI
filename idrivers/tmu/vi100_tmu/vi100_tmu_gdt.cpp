/*******************************************************************\
* (c) Copyright 2024-, LTX-Credence Corporation                    *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/



#include "vi100_tmu.h"
#include "vi100_tmu_gdt.h"
#include "config/phx_vi100/VI100Globals.h"
#include "testerbus/manager/TesterBusIf.h" // for sim mode

using namespace UTL;
using namespace LTXC;

extern  bool  CurrentTmuPinsFromGDT;

namespace 
{
    constexpr auto VOLTS("V");
    constexpr auto AMPERES("A");
    constexpr uint DEFAULT_PRECISION(3);
    const StringS stringFromFloat(const double floatVal, const int precision = DEFAULT_PRECISION, const char *units = VOLTS)
    {
        static std::stringstream strm;
        strm.str(""); // clear contents
#if 0
        strm.precision(precision); // e.g., precision of 3 -> 2.45V
#else
        strm.precision(10); // enforce at most 10 digits on floating point display
#endif
        strm << floatVal << units;
        return StringS(strm.str().c_str());
    }

    template <class T>
    class PinToTypeMap
    {
    public:
        PinToTypeMap(const T& initialValue) : _map(), _initialValue(initialValue) {}

        T &operator [](PinM pin)
        {
            const int pgid(UTL_GetInternalPinML(pin).GetPgid());
            auto itr = _map.find(pgid);
            if (itr != _map.end()) return itr->second;

            return _map.insert(itr, std::pair<int, T>(pgid, _initialValue))->second;
        }
    private:
        PinToTypeMap& operator=(const PinToTypeMap &) = delete;
        PinToTypeMap (const PinToTypeMap &) = delete; 
        std::map<int, T> _map;
        T _initialValue;
    };

    bool isSim(false);
    PinToTypeMap<StringS>  refPinNameMap("");
}

////////////////////////////////////////////////////////////////////////////////
VI100_TMU_GDT_Instrument::VI100_TMU_GDT_Instrument(UTL_PROPERTY_MANAGER const &tmuPropMgr, int hwType) : 
                                                   UTL_GDT_INSTRUMENT(TMU_GDT_NAME, hwType), tmuPropMgr(tmuPropMgr)
{
    isSim = Core::TesterBusIf().isSimMode();
    _hwType = hwType;

    PrGDT_RESULT = NULL;
    PrGDT_SIMVALUE = NULL;
}

VI100_TMU_GDT_Instrument::~VI100_TMU_GDT_Instrument()
{
}

////////////////////////////////////////////////////////////////////////////////
int VI100_TMU_GDT_Instrument::Initialize ( void )
{
    // ------------------------------ General Settings ------------------------------ //
    RegisterProperty (TMU_GDT_PR_MEASURE_MODE,
        new UTL_GDT_PROPERTY ("TMU Mode", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Measure Mode"));

    RegisterProperty (TMU_GDT_PR_TRIGGER_TYPE,
        new UTL_GDT_PROPERTY ("TriggerType", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Trigger Type"));

    RegisterProperty (VI100_TMU_GDT_PR_IRANGE,
        new UTL_GDT_PROPERTY ("Measure Irange", GDT_PROPERTY_TYPE_DOUBLE,
                              AMPERES, false, "VI Current Range"));

    RegisterProperty (VI100_TMU_GDT_PR_VRANGE,
        new UTL_GDT_PROPERTY ("Measure Vrange", GDT_PROPERTY_TYPE_DOUBLE,
                              VOLTS, false, "VI Voltage Range"));

    RegisterProperty (VI100_TMU_GDT_PR_INVALID_MEASURE_VAL,
        new UTL_GDT_PROPERTY ("Invalid Measure Val", GDT_PROPERTY_TYPE_DOUBLE,
                              NULL, true, "TMU Invalid Measure Value"));

    RegisterProperty (TMU_GDT_PR_TIMEOUT,
        new UTL_GDT_PROPERTY ("Timeout Val", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "TMU Timeout Value"));

    // ------------------------------ Levels ------------------------------ //
    RegisterProperty (TMU_GDT_PR_START_THRESHOLD,
        new UTL_GDT_PROPERTY ("CPO Start", GDT_PROPERTY_TYPE_STRING,
                              VOLTS, true, "TMU Compare High Level"));

    RegisterProperty (TMU_GDT_PR_STOP_THRESHOLD,
        new UTL_GDT_PROPERTY ("CPO Stop", GDT_PROPERTY_TYPE_STRING,
                              VOLTS, true, "TMU Compare Low Level"));

    RegisterProperty (VI100_TMU_GDT_PR_READ_CMP_STATE,
        new UTL_GDT_PROPERTY ("TMUResultCmpState", GDT_PROPERTY_TYPE_STRING,
                              NULL, false, "TMU Read Compare State"));

    RegisterProperty (VI100_TMU_GDT_PR_SIM_VALUE_CMP,
        new UTL_GDT_PROPERTY ("Simulated Value Cmp", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Simulated Value Read CmpState"));

    // ------------------------------ Frequency Counter ------------------------------ //
    RegisterProperty (TMU_GDT_PR_EXPECTED_FREQ,
        new UTL_GDT_PROPERTY ("expFreq", GDT_PROPERTY_TYPE_DOUBLE,
                              "Hz", true, "Expected frequency"));

    RegisterProperty (TMU_GDT_PR_MEASURING_PULSE_COUNT,
        new UTL_GDT_PROPERTY ("PulseCount", GDT_PROPERTY_TYPE_UINT,
                              NULL, true, "FrequencyMeasure Pulse Count"));

    RegisterProperty (TMU_GDT_PR_TRIGGER_EDGE,
        new UTL_GDT_PROPERTY ("TriggerEdge", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Trigger Edge Type"));

    RegisterProperty (TMU_GDT_PR_TIME_DELAY,
        new UTL_GDT_PROPERTY ("TriggerTimeDelay", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "Trigger Time Delay"));

    // ------------------------------ Measure Setup ------------------------------ //
    RegisterProperty (TMU_GDT_PR_MEASURE_TYPE,
        new UTL_GDT_PROPERTY ("MeasureFunction", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Measure Function"));

    RegisterProperty (TMU_GDT_PR_START_DIRECT_COMPARATOR,
        new UTL_GDT_PROPERTY ("StartPathSelCmp", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Start Comparator"));

    RegisterProperty (TMU_GDT_PR_START_EDGE,
        new UTL_GDT_PROPERTY ("StartSlopeSel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Start Slope"));

    RegisterProperty (TMU_GDT_PR_STOP_DIRECT_COMPARATOR,
        new UTL_GDT_PROPERTY ("StopPathSelCmp", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Stop Comparator"));

    RegisterProperty (TMU_GDT_PR_STOP_EDGE,
        new UTL_GDT_PROPERTY ("StopSlopeSel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Stop Slope"));

    RegisterProperty (TMU_GDT_PR_SAMPLES,
        new UTL_GDT_PROPERTY ("numSamples", GDT_PROPERTY_TYPE_INT,
                              NULL, true, "Samples"));
    
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_PIN,
        new UTL_GDT_PROPERTY ("RefPin", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "The RefPin for a TMU.SetDelayMeasure()."));

    RegisterProperty (TMU_GDT_PR_DIGITIZE_MODE,
        new UTL_GDT_PROPERTY ("digitizeAbsRel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Digitize Mode"));

    RegisterProperty (TMU_GDT_PR_SYNC_REF,
        new UTL_GDT_PROPERTY ("TriggerSyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Trigger SyncRef"));

    RegisterProperty (TMU_GDT_PR_EVENT_SKIP,
        new UTL_GDT_PROPERTY ("TriggerEventSkip", GDT_PROPERTY_TYPE_INT,
                              NULL, true, "Trigger Event Skip"));
                              
    // ------------------------------ Measurements ------------------------------ //
    RegisterProperty (TMU_GDT_PR_TIMEOUT_LAMP,
        new UTL_GDT_PROPERTY ("LedTimeout", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Timeout occurred during the last measurement"));

    RegisterProperty (VI100_TMU_GDT_PR_LED_OVERFLOW,
        new UTL_GDT_PROPERTY ("LedOverflow", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Overflow occurred during the last measurement"));

    RegisterProperty (TMU_GDT_PR_MEASURE_SIMULATED_VALUE,
        PrGDT_SIMVALUE = new UTL_GDT_PROPERTY ("Read Simulated Value", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "Measure Simulated Value"));

    RegisterProperty (TMU_GDT_PR_RESULTS,
        PrGDT_RESULT = new UTL_GDT_PROPERTY ("TMUResultStart", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", false, "TMU Result"));

    RegisterProperty (TMU_GDT_PR_PULSE_COUNT,
        new UTL_GDT_PROPERTY ("ReadPulseCount", GDT_PROPERTY_TYPE_INT,
                              NULL, false, "FrequencyCounter Read Pulse Count"));

    RegisterProperty (TMU_GDT_PR_GATE_TIME,
        new UTL_GDT_PROPERTY ("ReadGateTime", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", false, "FrequencyCounter Read Gate Time"));

    RegisterProperty (TMU_GDT_PR_RESOLUTION,
        new UTL_GDT_PROPERTY ("ReadResolution", GDT_PROPERTY_TYPE_DOUBLE,
                              "Hz", false, "FrequencyCounter Read Resolution"));

    // Operations
    RegisterOperation(TMU_GDT_OP_MEASURE_START,
            new UTL_GDT_OPERATION("Start"));
    
    RegisterOperation(TMU_GDT_OP_MEASURE_READ,
            new UTL_GDT_OPERATION("Read Average"));

    RegisterOperation(VI100_TMU_GDT_OP_READ_STATE,
            new UTL_GDT_OPERATION("Read CmpState"));

    RegisterOperation(TMU_GDT_OP_INITIALIZE,
            new UTL_GDT_OPERATION("Initialize"));

    InitializeSpecific();
    
    return 0;
}

void VI100_TMU_GDT_Instrument::InitializeSpecific( void )
{
    //  register the GDT panel for the hardware types
    //
    const std::string tabBaseName(_hwType == VI100_TMU_DRIVER::GetHardwareType16() ? LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_16 :
                                                                                     LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_32 );
    const std::string tmuTabName(tabBaseName + " TMU");
    RegisterPanel( VI100_TMU::DRIVER_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VI100_TMU_Link", "vi100TMUGDT.xml", tmuTabName.c_str(), GetHardwareType() ) );

    //  register the all possible enum values for this physical GDT instrument

    //  trigger type enums
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  0,  "TRIGGER_IMMEDIATE",  TMU_TRIGGER_IMMEDIATE );
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  1,  "TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );

    // digitize
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE, 0,  "DIGITIZE_ABSOLUTE",  TMU_DIGITIZE_ABSOLUTE );
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE, 1,  "DIGITIZE_RELATIVE",  TMU_DIGITIZE_RELATIVE  );

    // Measure type enums
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  0,  "MEASURE_FREQUENCY",  TMU_MEASURE_FREQUENCY );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  1,  "MEASURE_DUTY_CYCLE", TMU_MEASURE_DUTY_CYCLE );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  2,  "MEASURE_PERIOD",     TMU_MEASURE_PERIOD );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  3,  "MEASURE_DELAY",      TMU_MEASURE_DELAY );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  4,  "MEASURE_RISE_TIME",  TMU_MEASURE_RISE_TIME );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  5,  "MEASURE_FALL_TIME",  TMU_MEASURE_FALL_TIME );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  6,  "MEASURE_DIGITIZED",  TMU_MEASURE_DIGITIZED );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  7,  "MEASURE_PULSE_WIDTH",TMU_MEASURE_PULSE_WIDTH );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  8,  "FREQUENCY COUNTER",  TMU_MEASURE_FREQUENCY_COUNTER );

    //start direct comparator enums
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   0,  "CMP_HIGH",  TMU_CMP_HIGH );
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   1,  "CMP_LOW",   TMU_CMP_LOW  );

    //start edge enums
    LoadEnum( TMU_GDT_PR_START_EDGE,    0,  "RISING_EDGE",  TMU_RISING_EDGE );
    LoadEnum( TMU_GDT_PR_START_EDGE,    1,  "FALLING_EDGE", TMU_FALLING_EDGE);

    //stop direct comparator enums
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    0,  "CMP_HIGH",  TMU_CMP_HIGH );
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    1,  "CMP_LOW",   TMU_CMP_LOW  );

    //stop edge enums
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     0,  "RISING_EDGE",  TMU_RISING_EDGE );
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     1,  "FALLING_EDGE", TMU_FALLING_EDGE);

    //  Measure mode enums
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  0,  "MEASURE_VOLTAGE",  TMU_MEASURE_VOLTAGE );
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  1,  "MEASURE_CURRENT",  TMU_MEASURE_CURRENT );

    //  Trigger Edge enums
    LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  0,  "RISING_EDGE",   TMU_RISING_EDGE );
    LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  1,  "FALLING_EDGE",  TMU_FALLING_EDGE );

    // Simulated Compare enums
    LoadEnum( VI100_TMU_GDT_PR_SIM_VALUE_CMP,  0,  "CMP_STATE_HIGH",   TMU_CMP_STATE_HIGH  );
    LoadEnum( VI100_TMU_GDT_PR_SIM_VALUE_CMP,  1,  "CMP_STATE_FLOAT",  TMU_CMP_STATE_FLOAT );
    LoadEnum( VI100_TMU_GDT_PR_SIM_VALUE_CMP,  2,  "CMP_STATE_LOW",    TMU_CMP_STATE_LOW );        
}

////////////////////////////////////////////////////////////////////////////////
void VI100_TMU_GDT_Instrument::GetProperties (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();

    // ------------------------------ General Settings ------------------------------ //
    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE))
    {
        TMUMeasureModeM1D mMode = TMU.GetMeasureMode(pins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_MODE, pins, mMode);
    }
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, pins, TMU.GetTriggerType(pins));
    }

    if (PropertyExists(VI100_TMU_GDT_PR_IRANGE))
    {
        SetPropertyValueFloatM1D(VI100_TMU_GDT_PR_IRANGE, pins, VI.GetMeasureIRange(pins));
    }

    if (PropertyExists(VI100_TMU_GDT_PR_VRANGE))
    {
        SetPropertyValueFloatM1D(VI100_TMU_GDT_PR_VRANGE, pins, VI.GetMeasureVRange(pins));
    }

    if (PropertyExists(VI100_TMU_GDT_PR_INVALID_MEASURE_VAL))
    {
        SetPropertyValueFloatM1D(VI100_TMU_GDT_PR_INVALID_MEASURE_VAL, pins, TMU.GetInvalidMeasureValue(pins));
    }    

    if (PropertyExists(TMU_GDT_PR_TIMEOUT))
    {
        const double timeout = TMU.GetTimeout();
        SetPropertyValueFloatM1D(TMU_GDT_PR_TIMEOUT, pins, FloatM1D(npins, timeout));
    }    

    // ------------------------------ Levels ------------------------------ //
    if (PropertyExists(TMU_GDT_PR_START_THRESHOLD) && PropertyExists(TMU_GDT_PR_STOP_THRESHOLD))
    {
        TMUMeasureModeM1D mMode = TMU.GetMeasureMode(pins);

        FloatM1D iol(npins);
        FloatM1D ioh(npins);
        FloatM1D vol(npins);
        FloatM1D voh(npins);

        iol = TMU.GetIol(pins);
        ioh = TMU.GetIoh(pins);
        vol = TMU.GetVol(pins);
        voh = TMU.GetVoh(pins);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(TMU_MEASURE_CURRENT == mMode[*siter][pIdx])
                {
                    SetPropertyValueStringS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, stringFromFloat(ioh[*siter][pIdx], 6, AMPERES));
                    SetPropertyValueStringS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, stringFromFloat(iol[*siter][pIdx], 6, AMPERES));
                }
                else
                {
                    SetPropertyValueStringS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, stringFromFloat(voh[*siter][pIdx], 6, VOLTS));
                    SetPropertyValueStringS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, stringFromFloat(vol[*siter][pIdx], 6, VOLTS));
                }
            }
        }
    }

    // ------------------------------ Frequency Counter ------------------------------ //
    if (PropertyExists(TMU_GDT_PR_TRIGGER_EDGE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_EDGE, pins, TMU.GetTriggerEdge(pins));
    }

    if (PropertyExists(TMU_GDT_PR_TIME_DELAY))
    {
        SetPropertyValueFloatM1D (TMU_GDT_PR_TIME_DELAY, pins, TMU.GetTriggerTimeDelay(pins));
    }
    
    // ------------------------------ Measure Setup ------------------------------ //
    if (PropertyExists(TMU_GDT_PR_MEASURE_TYPE))
    {
        TMUMeasureTypeM1D mType = TMU.GetMeasurementType(pins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins, mType);
    }

    if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_COMPARATOR, pins, TMU.GetStartComparator(pins));
    }

    if (PropertyExists(TMU_GDT_PR_START_EDGE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_START_EDGE, pins, TMU.GetStartEdge(pins));
    }

    if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pins, TMU.GetStopComparator(pins));
    }

    if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_STOP_EDGE, pins, TMU.GetStopEdge(pins));
    }

    if (PropertyExists(TMU_GDT_PR_SAMPLES))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_SAMPLES, pins, TMU.GetMeasureSamples(pins));
    }

    if (PropertyExists(TMU_GDT_PR_START_DIGITAL_PIN))
    {
        TMUMeasureTypeM1D mType = TMU.GetMeasurementType(pins);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                const PinM& pin(pins[pIdx]);
                StringS refPinName(refPinNameMap[pin]);
                if (refPinName == "") {
                    PinM refPin = UTL::TMU.GetMeasureRefPin( pins[pIdx] );
                    if(mType[*siter][pIdx] == TMU_MEASURE_DELAY && refPin != UTL_VOID)
                    {
                        SetPropertyValueStringS (TMU_GDT_PR_START_DIGITAL_PIN, pIdx, *siter, refPin.GetName());
                    }    
                }
                else
                {
                    SetPropertyValueStringS (TMU_GDT_PR_START_DIGITAL_PIN, pIdx, *siter, refPinName);
                }                
            }
        }
    }
    
    if (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, pins, TMU.GetDigitizeMode(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_SYNC_REF))
    {
        SetPropertyValueStringM1D (TMU_GDT_PR_SYNC_REF, pins, TMU.GetTriggerSyncRef(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_EVENT_SKIP))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_EVENT_SKIP, pins, TMU.GetTriggerEventDelay(pins));
    }

    // ------------------------------ Measurements ------------------------------ //
    if (PropertyExists(VI100_TMU_GDT_PR_LED_OVERFLOW))
    {
        TMUStatusM1D status;
        TMU.ReadStatus(pins, status, TMU_STATUS_IDLE);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {        
                SetPropertyValueBoolS(VI100_TMU_GDT_PR_LED_OVERFLOW, pIdx, *siter, (status[*siter][pIdx] == TMU_STATUS_OVERFLOW));
            }
        }
    }       
 
    if (PropertyExists(TMU_GDT_PR_PULSE_COUNT) && PropertyExists(TMU_GDT_PR_MEASURING_PULSE_COUNT))
    {
        UnsignedM1D sim_pulse(npins, UTL_VOID);
        UnsignedM1D res_pulse(npins);
        
        TMU.ReadPulseCount(pins, res_pulse, sim_pulse);
        SetPropertyValueIntM1D (TMU_GDT_PR_PULSE_COUNT, pins, res_pulse);
    }

    if (PropertyExists(TMU_GDT_PR_GATE_TIME))
    {
        FloatM1D sim_gate(npins, UTL_VOID);
        FloatM1D res_gate(npins);
        TMU.ReadGateTime(pins, res_gate, sim_gate);
        SetPropertyValueFloatM1D (TMU_GDT_PR_GATE_TIME, pins, res_gate);
    }

    if (PropertyExists(TMU_GDT_PR_RESOLUTION))
    {
        FloatM1D sim_resolution(npins, UTL_VOID);
        FloatM1D res_resolution(npins);
        TMU.ReadResolution(pins, res_resolution, sim_resolution);
        SetPropertyValueFloatM1D (TMU_GDT_PR_RESOLUTION, pins, res_resolution);
    }

    if (PropertyExists(TMU_GDT_PR_RESULTS))
    {
        FloatM1D results(npins);
        tmuPropMgr.GetProperty(TMU_PR_READ_AVERAGE, pins, results);
        SetPropertyValueFloatM1D (TMU_GDT_PR_RESULTS, pins, results);
    }   
}

void VI100_TMU_GDT_Instrument::ApplyProperties (const UTL::PinM&  pin)
{
    // Follow tmu_GDT.cpp, Let the driver know not to update the ref and trig pins
    CurrentTmuPinsFromGDT = true;    

    // ------------------------------ General Settings ------------------------------ //
    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE) && PropertyHasNewValue(TMU_GDT_PR_MEASURE_MODE, pin))
    {
        const int mMode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        TMU.SetMeasureMode(pin, static_cast<TMU_MEASURE_MODE>(mMode));
    }

    if (PropertyExists(VI100_TMU_GDT_PR_INVALID_MEASURE_VAL) && PropertyHasNewValue(VI100_TMU_GDT_PR_INVALID_MEASURE_VAL, pin))
    {
        const double invalid = GetPropertyValueFloatS(VI100_TMU_GDT_PR_INVALID_MEASURE_VAL, pin);
        TMU.SetInvalidMeasureValue(pin, invalid);
    }

    if (PropertyExists(TMU_GDT_PR_TIMEOUT) && PropertyHasNewValue(TMU_GDT_PR_TIMEOUT, pin))
    {
        const double timeout = GetPropertyValueFloatS(TMU_GDT_PR_TIMEOUT, pin);
        TMU.SetTimeout(timeout);
    }

    // ------------------------------ Trigger Settings ------------------------------ //
    if ( (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE) && PropertyHasNewValue(TMU_GDT_PR_TRIGGER_TYPE, pin)) ||
         (PropertyExists(TMU_GDT_PR_SYNC_REF) && PropertyHasNewValue(TMU_GDT_PR_SYNC_REF, pin)) ||
         (PropertyExists(TMU_GDT_PR_TRIGGER_EDGE) && PropertyHasNewValue(TMU_GDT_PR_TRIGGER_EDGE, pin))
       )
    {
        const int ttype = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_TYPE, pin);
        const UTL::StringS syncref = GetPropertyValueStringS(TMU_GDT_PR_SYNC_REF, pin);
        const int tedge = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_EDGE, pin);
        if (ttype == TMU_TRIGGER_IMMEDIATE)
            TMU.SetTrigger(pin, pin, static_cast<TMU_TRIGGER_TYPE>(ttype), static_cast<TMU_EDGE_TYPE>(tedge));
        else
            TMU.SetTrigger(pin, static_cast<TMU_TRIGGER_TYPE>(ttype), syncref);
    }

    if(PropertyExists(TMU_GDT_PR_TIME_DELAY) && PropertyHasNewValue(TMU_GDT_PR_TIME_DELAY, pin))
    {
        TMU.SetTriggerTimeDelay(pin, GetPropertyValueFloatS(TMU_GDT_PR_TIME_DELAY, pin));
    }
    
    if(PropertyExists(TMU_GDT_PR_EVENT_SKIP) && PropertyHasNewValue(TMU_GDT_PR_EVENT_SKIP, pin))
    {
        TMU.SetTriggerEventDelay(pin, GetPropertyValueIntS(TMU_GDT_PR_EVENT_SKIP, pin));
    }

    // ------------------------------ Level Settings ------------------------------ //
    if(PropertyExists(TMU_GDT_PR_START_THRESHOLD) && PropertyHasNewValue(TMU_GDT_PR_START_THRESHOLD, pin))
    {
        const StringS thresholdstr = GetPropertyValueStringS(TMU_GDT_PR_START_THRESHOLD, pin);
        double threshold(0);
        try
        {
            threshold = std::stof(std::string(thresholdstr));
        } catch (const std::logic_error &error) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid compare high value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        };        
        const int mmode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        
        if(TMU_MEASURE_VOLTAGE == mmode)
            TMU.SetVoh(pin, threshold);
        else
            TMU.SetIoh(pin, threshold);
    }
    
    if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD) && PropertyHasNewValue(TMU_GDT_PR_STOP_THRESHOLD, pin))
    {
        const StringS thresholdstr = GetPropertyValueStringS(TMU_GDT_PR_STOP_THRESHOLD, pin);
        double threshold(0);
        try
        {
            threshold = std::stof(std::string(thresholdstr));
        } catch (const std::logic_error &error) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid compare high value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        };        
        const int mmode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        
        if(TMU_MEASURE_VOLTAGE == mmode)
            TMU.SetVol(pin, threshold);
        else
            TMU.SetIol(pin, threshold);
    }
    
    // ------------------------------ Measure Setup ------------------------------ //
    if ( PropertyExists(TMU_GDT_PR_START_DIGITAL_PIN) && PropertyHasNewValue(TMU_GDT_PR_START_DIGITAL_PIN, pin) )
    {
        refPinNameMap[pin] = GetPropertyValueStringS(TMU_GDT_PR_START_DIGITAL_PIN, pin);
    }

    bool isDigitizeModeChange(PropertyExists(TMU_GDT_PR_DIGITIZE_MODE) && PropertyHasNewValue(TMU_GDT_PR_DIGITIZE_MODE, pin));
    bool isStartComparatorChange(PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR) && PropertyHasNewValue(TMU_GDT_PR_START_DIRECT_COMPARATOR, pin));
    bool isStopComparatorChange(PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR) && PropertyHasNewValue(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin));
    bool isStartEdgeChange(PropertyExists(TMU_GDT_PR_START_EDGE) && PropertyHasNewValue(TMU_GDT_PR_START_EDGE, pin));
    bool isStopEdgeChange(PropertyExists(TMU_GDT_PR_STOP_EDGE) && PropertyHasNewValue(TMU_GDT_PR_STOP_EDGE, pin));
    if ( (PropertyExists(TMU_GDT_PR_MEASURE_TYPE) && PropertyHasNewValue(TMU_GDT_PR_MEASURE_TYPE, pin))            ||
         (isStartComparatorChange) || (isStopComparatorChange) || (isStartEdgeChange) || (isStopEdgeChange)        ||
         (isDigitizeModeChange)                                                                                    ||
         (PropertyExists(TMU_GDT_PR_START_DIGITAL_PIN) && PropertyHasNewValue(TMU_GDT_PR_START_DIGITAL_PIN, pin))  ||
         (PropertyExists(TMU_GDT_PR_SAMPLES) && PropertyHasNewValue(TMU_GDT_PR_SAMPLES, pin))
       )
    {
        const int mType         = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_TYPE, pin);
        const int cpoStart      = GetPropertyValueIntS(TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
        const int cpoStop       = GetPropertyValueIntS(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
        const int edgeStart     = GetPropertyValueIntS(TMU_GDT_PR_START_EDGE, pin);
        const int edgeStop      = GetPropertyValueIntS(TMU_GDT_PR_STOP_EDGE, pin);
        const int dzMode        = GetPropertyValueIntS(TMU_GDT_PR_DIGITIZE_MODE, pin);
        const double expFreq    = 0;

        int nSamples            = GetPropertyValueIntS(TMU_GDT_PR_SAMPLES, pin);
        if(0 == nSamples)
        {
            nSamples = 1;
        }
        
        switch(mType)
        {
            case TMU_MEASURE_FREQUENCY:
            {
                PrGDT_RESULT->set_unit_string("Hz");
                PrGDT_SIMVALUE->set_unit_string("Hz");                
                TMU.SetFrequencyMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart), 
                        nSamples);
                break;
            }
            case TMU_MEASURE_PERIOD:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetPeriodMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        nSamples);
                break;
            }
            case TMU_MEASURE_DELAY:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetDelayMeasure(
                        pin,
                        refPinNameMap[pin],
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_COMPARATOR>(cpoStart),
                        static_cast<TMU_EDGE_TYPE>(edgeStop),
                        static_cast<TMU_COMPARATOR>(cpoStop),
                        nSamples);
                break;
            }
            case TMU_MEASURE_RISE_TIME:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetRiseTimeMeasure(
                        pin,
                        nSamples);
                break;
            }
            case TMU_MEASURE_FALL_TIME:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetFallTimeMeasure(
                        pin,
                        nSamples);
                break;
            }
            case TMU_MEASURE_DUTY_CYCLE:
            {
                PrGDT_RESULT->set_unit_string("");
                PrGDT_SIMVALUE->set_unit_string("");                
                TMU.SetDutyCycleMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        nSamples);
                break;
            }
            case TMU_MEASURE_DIGITIZED:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetDigitizeMeasure(
                        pin,
                        expFreq,
                        nSamples,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_DIGITIZE_MODE>(dzMode));
                break;
            }
            case TMU_MEASURE_PULSE_WIDTH:
            {
                PrGDT_RESULT->set_unit_string("s");
                PrGDT_SIMVALUE->set_unit_string("s");                
                TMU.SetPulseWidthMeasure(
                        pin,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_COMPARATOR>(cpoStart),
                        static_cast<TMU_COMPARATOR>(cpoStop),
                        nSamples);
                break;
            }
            case TMU_MEASURE_FREQUENCY_COUNTER:
            {
                PrGDT_RESULT->set_unit_string("Hz");
                PrGDT_SIMVALUE->set_unit_string("Hz");                 
                tmuPropMgr.WriteProperty(TMU_PR_MEASURE_TYPE, pin, TMUMeasureTypeM1D(1, TMU_MEASURE_FREQUENCY_COUNTER));
                break;
            }
            default:
                break;
        }

        // report warning if the setting cannot be changed
        if (isDigitizeModeChange && mType != TMU_MEASURE_DIGITIZED)
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "[GDT] DigitizedMode cannot be changed if Measure Type is not MEASURE_DIGITIZED.");
        if (isStartComparatorChange && (mType != TMU_MEASURE_PULSE_WIDTH && mType != TMU_MEASURE_DELAY))
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "[GDT] Start Comparator cannot be changed if Measure Type is not MEASURE_PULSE_WIDTH or MEASURE_DELAY.");
        if (isStopComparatorChange && (mType != TMU_MEASURE_PULSE_WIDTH && mType != TMU_MEASURE_DELAY))
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "[GDT] Stop Comparator cannot be changed if Measure Type is not MEASURE_PULSE_WIDTH or MEASURE_DELAY.");
        if (isStartEdgeChange && (mType == TMU_MEASURE_RISE_TIME || mType == TMU_MEASURE_FALL_TIME || mType == TMU_MEASURE_FREQUENCY_COUNTER))
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "[GDT] Start Edge cannot be changed if Measure Type is MEASURE_RISE_TIME or MEASURE_FALL_TIME or MEASURE_FREQUENCY_COUNTER.");
        if (isStopEdgeChange && (mType != TMU_MEASURE_DELAY))
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "[GDT] Stop Edge cannot be changed if Measure Type is not MEASURE_DELAY.");
    }

    // Follow tmu_GDT.cpp, Let the driver know apply properties is done.
    CurrentTmuPinsFromGDT = false;    
}

void VI100_TMU_GDT_Instrument::DoOperation(const UTL::PinML& pins, int operationId)
{
    int npins = pins.GetNumPins();

    //clear error string
    set_error_string("");
    
    switch (operationId)
    {
        case TMU_GDT_OP_INITIALIZE:
        {
            TMU.Initialize(pins);
            break;
        }
        case TMU_GDT_OP_MEASURE_START:
        {
            IntM1D mmodeM1D(npins);
            mmodeM1D = GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins);
            
            if (mmodeM1D.AllNotEqual(TMU_MEASURE_FREQUENCY_COUNTER))
            {          
                TMU.Start(pins);
            }
            else {
                UnsignedM1D pulseCount(npins);
                FloatM1D expFreq(npins);
                FloatM1D results(npins);
                FloatM1D simValue(npins);
                
                pulseCount = GetPropertyValueUnsignedM1D(TMU_GDT_PR_MEASURING_PULSE_COUNT, pins);
                expFreq = GetPropertyValueFloatM1D(TMU_GDT_PR_EXPECTED_FREQ, pins);
                simValue = GetPropertyValueFloatM1D(TMU_GDT_PR_MEASURE_SIMULATED_VALUE, pins);
                
                TMU.MeasureFrequencyByCount(pins, pulseCount, expFreq, results, simValue);
                SetPropertyValueBoolM1D (TMU_GDT_PR_TIMEOUT_LAMP, pins, TMU.Wait(pins));                
            }            
            break;
        }
        case TMU_GDT_OP_MEASURE_READ:
        {
            IntM1D mmodeM1D(npins);
            mmodeM1D = GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins);
            
            if (mmodeM1D.AllNotEqual(TMU_MEASURE_FREQUENCY_COUNTER)) {            
                FloatM1D results(npins);
                FloatM1D simvalues(npins);
                simvalues = GetPropertyValueFloatM1D(TMU_GDT_PR_MEASURE_SIMULATED_VALUE, pins);
                
                SetPropertyValueBoolM1D (TMU_GDT_PR_TIMEOUT_LAMP, pins, TMU.Wait(pins));
                
                TMU.ReadMeasureAverage(pins, results, simvalues);
            }
            
            break;
        }
        case VI100_TMU_GDT_OP_READ_STATE:
        {
            IntM1D mtypeM1D(npins);
            IntM1D simresM1D(npins);
            
            mtypeM1D = GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins);
            simresM1D = GetPropertyValueIntM1D(VI100_TMU_GDT_PR_SIM_VALUE_CMP, pins);
            
            StringM1D resultM1D(npins);
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                for (int pIdx = 0; pIdx < npins; pIdx++)
                {
                    TMUCMPTypeS ctype(mtypeM1D[*siter][pIdx]);
                    TMUCMPStateM result;
                    
                    if(isSim)
                    {
                        TMUCMPStateM simres(simresM1D[*siter][pIdx]);
                        TMU.ReadCompareState(pins[pIdx], ctype, result, simres);
                    }
                    else
                    {
                        TMU.ReadCompareState(pins[pIdx], ctype, result, UTL_VOID);
                    }
                        
                    
                    if(TMU_CMP_STATE_LOW == result[*siter])
                        resultM1D[*siter][pIdx] = "CMP_STATE_LOW";
                    else if(TMU_CMP_STATE_HIGH == result[*siter])
                        resultM1D[*siter][pIdx] = "CMP_STATE_HIGH";
                    else
                        resultM1D[*siter][pIdx] = "CMP_STATE_FLOAT";
                }
            }
            SetPropertyValueStringM1D(VI100_TMU_GDT_PR_READ_CMP_STATE, pins, resultM1D);
            break;
        }
        default:
            break;
    }    
}
