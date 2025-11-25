////////////////////////////////////////////////////////////////////////////////
//  TMU physical driver on Diamondx

#include <cmath>
#include <algorithm>

#include <dev/UTLDigitalSupport.h>
#include <config/phx_at1x/at1xGlobals.h>
#include "at1xTmu.h"
#include "at1xTmuGDT.h"
#include <support_lib/at1x/relay_control/at1xRelayControl.h>


using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::PHX_AT1x;
using namespace AT1x_RELAY_CONTROL;


////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_TMU
{

enum TMU_GDT_PR
{
    TMU_GDT_PR_SPECIFIC = TMU_GDT_PR_NUMBER,

    TMU_GDT_PR_RISE_VOL,
    TMU_GDT_PR_RISE_VMID,
    TMU_GDT_PR_RISE_VOH,

    TMU_GDT_PR_FALL_VOL,
    TMU_GDT_PR_FALL_VMID,
    TMU_GDT_PR_FALL_VOH,

    TMU_GDT_PR_WAVEFORM_PERIOD,
    TMU_GDT_PR_WAVEFORM_TYPE,
    TMU_GDT_PR_WAVEFORM_RATE,
    TMU_GDT_PR_WAVEFORM_ACTUAL_RATE,
    TMU_GDT_PR_MEASURED_SAMPLES,
    TMU_GDT_PR_WAVEFORM_COUNT,

    TMU_GDT_PR_DELAY_DIRECTION,

    TMU_GDT_PR_CURSOR1,
    TMU_GDT_PR_CURSOR2,
    TMU_GDT_PR_CURSOR_DELAY_DIRECTION,
    TMU_GDT_PR_DELTA_T,
    TMU_GDT_PR_DELTA_V,
    TMU_GDT_PR_DUTY,

    TMU_GDT_PR_CONNECT_PATH,
    TMU_GDT_PR_SWITCH_WFMS,
    TMU_GDT_PR_SWITCH_LINDCL,
    TMU_GDT_PR_SWITCH_CANLOADS,
    TMU_GDT_PR_SWITCH_DIGITAL_PASSTHRU,
    TMU_GDT_PR_SWITCH_DC_PASSTHRU,
    TMU_GDT_PR_SWITCH_LEAKAGE,
    TMU_GDT_PR_SWITCH_DISCHARGE,
    TMU_GDT_PR_SWITCH_TD,

    TMU_GDT_PR_TRL,
    TMU_GDT_PR_TRM,
    TMU_GDT_PR_TRH,
    TMU_GDT_PR_TFL,
    TMU_GDT_PR_TFM,
    TMU_GDT_PR_TFH,
    TMU_GDT_PR_TRREF,
    TMU_GDT_PR_TFREF,
};

#define PROP_CHECK_OFF      0
#define PROP_CHECK_ON       1


#define NOT_AVAILABLE       "N/A"
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define VOLTS               "V"
#define AMPERS              "A"
#define SECONDS             "s"

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM& state)
{
  SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()]);
}
void TMU_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM1D& state)
{
  SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()][0]);
}

void TMU_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}


////////////////////////////////////////////////////////////////////////////////
TMU_GDT_Instrument::TMU_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType) :
        UTL_GDT_INSTRUMENT(TMU_GDT_NAME, hwType), propMgr(propMgr)
{
    /* Intentionally left blank */
}


int TMU_GDT_Instrument::Initialize()
{
    // Create and register properties by specifying an ID, name, type,units, flags and optional tool tip and property check flags.
    // Waveform Measure Setup
    RegisterProperty(TMU_GDT_PR_MEASURE_MODE, new UTL_GDT_PROPERTY("Measure Mode", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Single Ended / Differential"));
    RegisterProperty(TMU_GDT_PR_WAVEFORM_PERIOD, new UTL_GDT_PROPERTY("Waveform Period", GDT_PROPERTY_TYPE_FLOAT, SECONDS, WRITEABLE, "Waveform Period"));
    RegisterProperty(TMU_GDT_PR_WAVEFORM_RATE, new UTL_GDT_PROPERTY("Waveform Rate", GDT_PROPERTY_TYPE_FLOAT, SECONDS, WRITEABLE, "Waveform Rate"));
    RegisterProperty(TMU_GDT_PR_WAVEFORM_TYPE, new UTL_GDT_PROPERTY("Waveform Type", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Waveform Type", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_SAMPLES, new UTL_GDT_PROPERTY("Number of Samples", GDT_PROPERTY_TYPE_UINT, NULL, !WRITEABLE, "Total Number of samples in a Measurement"));

    // Last Measurement
    RegisterProperty(TMU_GDT_PR_MEASURE_TYPE, new UTL_GDT_PROPERTY("Measurement Type", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Measurement Type"));
    RegisterProperty(TMU_GDT_PR_START_EDGE, new UTL_GDT_PROPERTY("Start Edge", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Start Edge", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_START_DIGITAL_COMPARATOR, new UTL_GDT_PROPERTY("Start Comparator", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Start Comparator", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_STOP_EDGE, new UTL_GDT_PROPERTY("Stop Edge", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Stop Edge", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, new UTL_GDT_PROPERTY("Stop Comparator", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Stop Comparator", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_DELAY_DIRECTION, new UTL_GDT_PROPERTY("Delay Direction", GDT_PROPERTY_TYPE_ENUM, NULL, !WRITEABLE, "Delay Direction", PROP_CHECK_OFF));


    RegisterProperty(TMU_GDT_PR_RESULTS, new UTL_GDT_PROPERTY("Results", GDT_PROPERTY_TYPE_FLOAT, NULL, !WRITEABLE, "Result of last measurement"));
    RegisterProperty(TMU_GDT_PR_WAVEFORM_ACTUAL_RATE, new UTL_GDT_PROPERTY("Waveform Actual Rate", GDT_PROPERTY_TYPE_FLOAT, SECONDS, !WRITEABLE, "Waveform Actual Rate"));

    RegisterProperty(TMU_GDT_PR_MEASURED_SAMPLES, new UTL_GDT_PROPERTY("Measured Samples", GDT_PROPERTY_TYPE_INT, NULL, !WRITEABLE, "Measured Samples"));
    RegisterProperty(TMU_GDT_PR_WAVEFORM_COUNT, new UTL_GDT_PROPERTY("Waveform Count", GDT_PROPERTY_TYPE_INT, NULL, !WRITEABLE, "Waveform Count"));

    // Level Setup box
    RegisterProperty(TMU_GDT_PR_RISE_VOL, new UTL_GDT_PROPERTY("RiseVol", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Rise Vol"));
    RegisterProperty(TMU_GDT_PR_RISE_VMID, new UTL_GDT_PROPERTY("RiseVmid", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Rise Vmid"));
    RegisterProperty(TMU_GDT_PR_RISE_VOH, new UTL_GDT_PROPERTY("RiseVoh", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Rise Voh"));

    RegisterProperty(TMU_GDT_PR_FALL_VOL, new UTL_GDT_PROPERTY("FallVol", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Fall Vol"));
    RegisterProperty(TMU_GDT_PR_FALL_VMID, new UTL_GDT_PROPERTY("FallVmid", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Fall Vmid"));
    RegisterProperty(TMU_GDT_PR_FALL_VOH, new UTL_GDT_PROPERTY("FallVoh", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Fall Voh"));


    RegisterProperty(TMU_GDT_PR_TRL, new UTL_GDT_PROPERTY("Trl", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));
    RegisterProperty(TMU_GDT_PR_TRM, new UTL_GDT_PROPERTY("Trm", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));
    RegisterProperty(TMU_GDT_PR_TRH, new UTL_GDT_PROPERTY("Trh", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));

    RegisterProperty(TMU_GDT_PR_TFL, new UTL_GDT_PROPERTY("Tfl", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));
    RegisterProperty(TMU_GDT_PR_TFM, new UTL_GDT_PROPERTY("Tfm", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));
    RegisterProperty(TMU_GDT_PR_TFH, new UTL_GDT_PROPERTY("Tfh", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));

    RegisterProperty(TMU_GDT_PR_TRREF, new UTL_GDT_PROPERTY("Trref", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));
    RegisterProperty(TMU_GDT_PR_TFREF, new UTL_GDT_PROPERTY("Tfref", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Valid - Black"));

    // Cursor Measurement
    RegisterProperty(TMU_GDT_PR_CURSOR1, new UTL_GDT_PROPERTY("Cursor1", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Cursor"));
    RegisterProperty(TMU_GDT_PR_CURSOR2, new UTL_GDT_PROPERTY("Cursor2", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Cursor"));
    RegisterProperty(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, new UTL_GDT_PROPERTY("Cursor Delay Direction", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Delay Direction", PROP_CHECK_OFF));
    RegisterProperty(TMU_GDT_PR_DELTA_V, new UTL_GDT_PROPERTY("DeltaV", GDT_PROPERTY_TYPE_FLOAT, VOLTS, !WRITEABLE, "Voltage difference between cursor2 and cursor1"));
    RegisterProperty(TMU_GDT_PR_DELTA_T, new UTL_GDT_PROPERTY("DeltaT", GDT_PROPERTY_TYPE_FLOAT, SECONDS, !WRITEABLE, "Time difference between cursor2 and cursor1"));
    RegisterProperty(TMU_GDT_PR_DUTY, new UTL_GDT_PROPERTY("Duty", GDT_PROPERTY_TYPE_FLOAT, NULL, !WRITEABLE, "Duty cycle"));

    // Trigger setup box
    RegisterProperty(TMU_GDT_PR_TRIGGER_TYPE, new UTL_GDT_PROPERTY("Trigger Type", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "Trigger Type"));
    RegisterProperty(TMU_GDT_PR_SYNC_REF, new UTL_GDT_PROPERTY("Sync Name", GDT_PROPERTY_TYPE_STRING, NULL, WRITEABLE, "SyncRef for Measure Trigger "));

    // Connection Switch Setup
   	RegisterProperty(TMU_GDT_PR_CONNECT_PATH,	new UTL_GDT_PROPERTY ("Connect Path",			GDT_PROPERTY_TYPE_ENUM,		NULL,	WRITEABLE,	"" ) );

    RegisterProperty(TMU_GDT_PR_SWITCH_LEAKAGE, new UTL_GDT_PROPERTY("VI", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_LOCAL/REMOTE"));
    RegisterProperty(TMU_GDT_PR_SWITCH_DISCHARGE, new UTL_GDT_PROPERTY("DISCHARGE", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_DISCHARGE"));
    RegisterProperty(TMU_GDT_PR_SWITCH_WFMS, new UTL_GDT_PROPERTY("TMU", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "TMU Connect - TMU_DIRECT_TO_DUT"));
    RegisterProperty(TMU_GDT_PR_SWITCH_LINDCL, new UTL_GDT_PROPERTY("LIN_DCL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL.Connect - DIGITAL_LIN_DCL_TO_DUT"));
    RegisterProperty(TMU_GDT_PR_SWITCH_TD, new UTL_GDT_PROPERTY("TRANSIENT_DETECT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI SetTransientLimit, EnableTrasientDetect"));
    RegisterProperty(TMU_GDT_PR_SWITCH_CANLOADS, new UTL_GDT_PROPERTY("CAN_LOAD", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL Connect - DIGITAL_CAN_DCL_TO_DUT"));
    RegisterProperty(TMU_GDT_PR_SWITCH_DIGITAL_PASSTHRU, new UTL_GDT_PROPERTY("DIGITAL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DIGITAL"));
    RegisterProperty(TMU_GDT_PR_SWITCH_DC_PASSTHRU, new UTL_GDT_PROPERTY("DC", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DC"));
    
    // Actions
    RegisterOperation(TMU_GDT_OP_INITIALIZE, new UTL_GDT_OPERATION("Initialize"));
    RegisterOperation(TMU_GDT_OP_MEASURE_START, new UTL_GDT_OPERATION("Start"));
    RegisterOperation(TMU_GDT_OP_MEASURE_READ, new UTL_GDT_OPERATION("Read"));

    // Miscellaneous
    // RegisterProperty(TMU_GDT_PR_TIMEOUT, new UTL_GDT_PROPERTY("Timeout", GDT_PROPERTY_TYPE_DOUBLE, SECONDS, WRITEABLE, "Timeout (0 to disable timeout)"));

    char const xmlFile[] = "at1xTmuGDT.xml";
    // Register the GDT panel for the TMU
    RegisterPanel(DRIVER_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_TMU_Link", xmlFile, UTL_PHX_BOARD_NAME_AT1x, GetHardwareType()));

    // Waveform Measure Setup
    LoadEnum(TMU_GDT_PR_MEASURE_MODE, 0, "TMU_MEASURE_SE", TMU_MEASURE_SE);
    LoadEnum(TMU_GDT_PR_MEASURE_MODE, 1, "TMU_MEASURE_DIFF", TMU_MEASURE_DIFF);
    LoadEnum(TMU_GDT_PR_WAVEFORM_TYPE, 0, "TMU_WAVEFORM_REPETITIVE", TMU_WAVEFORM_REPETITIVE);
    LoadEnum(TMU_GDT_PR_WAVEFORM_TYPE, 1, "TMU_WAVEFORM_SINGLE_SHOT", TMU_WAVEFORM_SINGLE_SHOT);

    // Last Measurement
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 0, "TMU_MEASURE_DUTY_CYCLE", TMU_MEASURE_DUTY_CYCLE);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 1, "TMU_MEASURE_DELAY", TMU_MEASURE_DELAY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 2, "TMU_MEASURE_RISE_TIME", TMU_MEASURE_RISE_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 3, "TMU_MEASURE_FALL_TIME", TMU_MEASURE_FALL_TIME);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 4, "TMU_MEASURE_DIGITIZED", TMU_MEASURE_DIGITIZED);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 5, "TMU_MEASURE_PULSE_WIDTH", TMU_MEASURE_PULSE_WIDTH);

    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 2, "TMU_CMP_MID", TMU_CMP_MID);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 3, "TMU_CMP_REF_PIN", TMU_CMP_REF_PIN);
    LoadEnum(TMU_GDT_PR_START_DIGITAL_COMPARATOR, 4, "TMU_CMP_REF_PIN_MASK", TMU_CMP_REF_PIN_MASK);

    LoadEnum(TMU_GDT_PR_DELAY_DIRECTION, 0, "TMU_DELAY_REF_TO_OUTPUT", TMU_DELAY_REF_TO_OUTPUT);
    LoadEnum(TMU_GDT_PR_DELAY_DIRECTION, 1, "TMU_DELAY_REF_TO_INPUT", TMU_DELAY_REF_TO_INPUT);
    LoadEnum(TMU_GDT_PR_DELAY_DIRECTION, 2, "", -1);

    LoadEnum(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, 0, "TMU_DELAY_REF_TO_OUTPUT", TMU_DELAY_REF_TO_OUTPUT);
    LoadEnum(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, 1, "TMU_DELAY_REF_TO_INPUT", TMU_DELAY_REF_TO_INPUT);
    LoadEnum(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, 2, "UTL_VOID", -1);

    LoadEnum(TMU_GDT_PR_START_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_START_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 0, "TMU_CMP_HIGH", TMU_CMP_HIGH);
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 1, "TMU_CMP_LOW", TMU_CMP_LOW);
    LoadEnum(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 2, "TMU_CMP_MID", TMU_CMP_MID);

    LoadEnum(TMU_GDT_PR_STOP_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

    // Cursor Measurement
    LoadEnum(TMU_GDT_PR_CURSOR1, 0, "RISE_VOH", PR_CURSOR::RISE_VOH);
    LoadEnum(TMU_GDT_PR_CURSOR1, 1, "RISE_VMID", PR_CURSOR::RISE_VMID);
    LoadEnum(TMU_GDT_PR_CURSOR1, 2, "RISE_VOL", PR_CURSOR::RISE_VOL);
    LoadEnum(TMU_GDT_PR_CURSOR1, 3, "RISE_REF_PIN", PR_CURSOR::RISE_TREF);
    LoadEnum(TMU_GDT_PR_CURSOR1, 4, "FALL_VOH", PR_CURSOR::FALL_VOH);
    LoadEnum(TMU_GDT_PR_CURSOR1, 5, "FALL_VMID", PR_CURSOR::FALL_VMID);
    LoadEnum(TMU_GDT_PR_CURSOR1, 6, "FALL_VOL", PR_CURSOR::FALL_VOL);
    LoadEnum(TMU_GDT_PR_CURSOR1, 7, "FALL_REF_PIN", PR_CURSOR::FALL_TREF);
    LoadEnum(TMU_GDT_PR_CURSOR1, 8, "REF_PIN_MASK", PR_CURSOR::ZERO);

    LoadEnum(TMU_GDT_PR_CURSOR2, 0, "RISE_VOH", PR_CURSOR::RISE_VOH);
    LoadEnum(TMU_GDT_PR_CURSOR2, 1, "RISE_VMID", PR_CURSOR::RISE_VMID);
    LoadEnum(TMU_GDT_PR_CURSOR2, 2, "RISE_VOL", PR_CURSOR::RISE_VOL);

    LoadEnum(TMU_GDT_PR_CURSOR2, 3, "FALL_VOH", PR_CURSOR::FALL_VOH);
    LoadEnum(TMU_GDT_PR_CURSOR2, 4, "FALL_VMID", PR_CURSOR::FALL_VMID);
    LoadEnum(TMU_GDT_PR_CURSOR2, 5, "FALL_VOL", PR_CURSOR::FALL_VOL);

    // Trigger setup
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 0, "TMU_TRIGGER_IMMEDIATE", TMU_TRIGGER_IMMEDIATE);
    LoadEnum(TMU_GDT_PR_TRIGGER_TYPE, 1, "TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF);

    // Connect Setup
    LoadEnum(TMU_GDT_PR_CONNECT_PATH, 0, "TMU_DIRECT_TO_DUT", TMU_DIRECT_TO_DUT);
    LoadEnum(TMU_GDT_PR_CONNECT_PATH, 1, "TMU_DISCONNECTED", TMU_DISCONNECTED);
    
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::GetProperties(PinML const &pins)
{
    int const numPins(pins.GetNumPins());

    UpdateWaveformMeasureSetup(pins);
    UpdateConnectionSwitchSetup(pins);
    UpdateLastMeasurement(pins);
    UpdateTriggerSetup(pins);
    UpdateLevelSetup(pins);
    UpdateCursorMeasurement(pins);
}

void TMU_GDT_Instrument::UpdateWaveformMeasureSetup(PinML const &pins)
{
    int numPins = pins.GetNumPins();

    SetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_MODE, pins, UTL::TMU.GetMeasureMode(pins));
    SetPropertyValueUnsignedM1D(TMU_GDT_PR_SAMPLES, pins, UTL::TMU.GetMeasureSamples(pins));

    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
//        ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//        ipins.DisableInvalidPins();

        int numPins = ipins.GetNumPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                int instance = ipins.GetPinRec(siteNo, pinNo).GetInstance();
                SetPropertyValueFloatS(TMU_GDT_PR_WAVEFORM_PERIOD, pinNo, siteNo, prDutWaveformPeriod->GetCache(instance));
                SetPropertyValueFloatS(TMU_GDT_PR_WAVEFORM_RATE, pinNo, siteNo, prDutWaveformUserResolution->GetCache(instance));
                SetPropertyValueIntS(TMU_GDT_PR_WAVEFORM_TYPE, pinNo, siteNo, prDutWaveformType->GetCache(instance));
            }
        }
    }
}

void TMU_GDT_Instrument::ApplyWaveformMeasureSetup(PinM const &pin)
{
    bool setupChanged = false;

    setupChanged = PropertyHasNewValue(TMU_GDT_PR_MEASURE_MODE, pin)
                   || PropertyHasNewValue(TMU_GDT_PR_WAVEFORM_PERIOD, pin)
                   || PropertyHasNewValue(TMU_GDT_PR_WAVEFORM_TYPE, pin)
                   || PropertyHasNewValue(TMU_GDT_PR_WAVEFORM_RATE, pin);

    if (setupChanged)
    {
        int numPins = 1;

        TMULevelStruct riseLevels(numPins, GetPropertyValueFloatS(TMU_GDT_PR_RISE_VOH, pin), GetPropertyValueFloatS(TMU_GDT_PR_RISE_VMID, pin), GetPropertyValueFloatS(TMU_GDT_PR_RISE_VOL, pin));
        TMULevelStruct fallLevels(numPins, GetPropertyValueFloatS(TMU_GDT_PR_FALL_VOH, pin), GetPropertyValueFloatS(TMU_GDT_PR_FALL_VMID, pin), GetPropertyValueFloatS(TMU_GDT_PR_FALL_VOL, pin));
        TMUMeasureModeS measureModeS = (TMUMeasureModeS) GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        TMUWaveformTypeS waveformTypeS = (TMUWaveformTypeS) GetPropertyValueIntS(TMU_GDT_PR_WAVEFORM_TYPE, pin);
        FloatS waveformPeriodS = (FloatS) GetPropertyValueFloatS(TMU_GDT_PR_WAVEFORM_PERIOD, pin);
        FloatS waveformResulutionS = (FloatS) GetPropertyValueFloatS(TMU_GDT_PR_WAVEFORM_RATE, pin);

        TMU.SetupWaveformMeasure(pin, measureModeS, riseLevels, fallLevels, waveformPeriodS, waveformResulutionS, waveformTypeS, 1);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::ApplyConnectionSwitchSetup(PinM const &pin)
{
    if (PropertyHasNewValue(TMU_GDT_PR_CONNECT_PATH, pin))
    {    
        int path = GetPropertyValueIntS(TMU_GDT_PR_CONNECT_PATH, pin);       
        if (path == TMU_DISCONNECTED)
            TMU.Disconnect(pin, false);
        else 
            TMU.Connect(pin, TMU_DIRECT_TO_DUT);
    }
}

void TMU_GDT_Instrument::UpdateConnectionSwitchSetup(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);
    TMUConnectPathM1D connectPath = TMU.GetConnectPath(pins);
    
    SetPropertyValueIntM1D(TMU_GDT_PR_CONNECT_PATH, pins, connectPath);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int connectStatus = connectedSubsystems[siteNo][pinNo];  
           
            if (connectStatus & SUBSYS_LIN_DCL)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_CAN_DCL)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DIGITAL)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Disconnected");
            }

            if (connectStatus & SUBSYS_DC)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_TRANSIENT)
            { 
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_TD, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_TD, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DISCHARGE)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_TMU)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_VI)
            {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(TMU_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Disconnected");
            }
        }
    }
}




void TMU_GDT_Instrument::UpdateLastMeasurement(PinML const &pins)
{
    int numPins = pins.GetNumPins();

    SetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins, UTL::TMU.GetMeasurementType(pins));
    SetPropertyValueIntM1D(TMU_GDT_PR_START_EDGE, pins, UTL::TMU.GetStartEdge(pins));
    SetPropertyValueIntM1D(TMU_GDT_PR_START_DIGITAL_COMPARATOR, pins, UTL::TMU.GetStartComparator(pins));
    SetPropertyValueIntM1D(TMU_GDT_PR_STOP_EDGE, pins, UTL::TMU.GetStopEdge(pins));
    SetPropertyValueIntM1D(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pins, UTL::TMU.GetStopComparator(pins));

    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
//        ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//        ipins.DisableInvalidPins();

//        TMUDelayDirectionM1D delayDirection;
//        prDelayDirection->Get(ipins, delayDirection);
//        SetPropertyValueIntM1D(TMU_GDT_PR_DELAY_DIRECTION, pins, delayDirection);

        int numPins = ipins.GetNumPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& pinSrec = ipins.GetPinRec(siteNo, pinNo);
                int instance = pinSrec.GetInstance();
                double invalidMeasureValue = prInvalidMeasureValue->GetCache(instance);

                double result = prMeasureResult->GetCache(instance);
                if (isNan(result)) result = invalidMeasureValue;

                double measureRate = prMeasureRate->GetCache(instance);
                if (isNan(measureRate)) measureRate = invalidMeasureValue;


                SetPropertyValueFloatS(TMU_GDT_PR_RESULTS, pinNo, siteNo, result);
                SetPropertyValueFloatS(TMU_GDT_PR_WAVEFORM_ACTUAL_RATE, pinNo, siteNo, measureRate);
                SetPropertyValueIntS(TMU_GDT_PR_DELAY_DIRECTION, pinNo, siteNo, prDelayDirection->GetCache(instance));
                SetPropertyValueIntS(TMU_GDT_PR_MEASURED_SAMPLES, pinNo, siteNo, prMeasuredSamples->GetCache(instance));
            }
        }

        UnsignedM1D  actualWaveformCountM1D(numPins,0);
        prMeasureActualWaveformCount->Read(ipins, actualWaveformCountM1D);
        SetPropertyValueIntM1D(TMU_GDT_PR_WAVEFORM_COUNT, pins, actualWaveformCountM1D);
    }
}


void TMU_GDT_Instrument::UpdateLevelSetup(PinML const &pins)
{
     utl_IPinML ipins = UTL_GetInternalPinML(pins);
//     ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//     ipins.DisableInvalidPins();

     int numPins = ipins.GetNumPins();

#if 0
    FloatM1D levels(numPins);
    prRiseVolValue->Get(ipins, levels);

    SetPropertyValueFloatM1D(TMU_GDT_PR_RISE_VOL, pins, levels);

    prRiseVmidValue->Get(ipins, levels);
    SetPropertyValueFloatM1D(TMU_GDT_PR_RISE_VMID, pins, levels);

    prRiseVohValue->Get(ipins, levels);
    SetPropertyValueFloatM1D(TMU_GDT_PR_RISE_VOH, pins, levels);

    SetPropertyValueFloatM1D(TMU_GDT_PR_FALL_VOL, pins, levels);

    prFallVmidValue->Get(ipins, levels);
    SetPropertyValueFloatM1D(TMU_GDT_PR_FALL_VMID, pins, levels);

    prFallVohValue->Get(ipins, levels);
    SetPropertyValueFloatM1D(TMU_GDT_PR_FALL_VOH, pins, levels);
#else

    FloatM1D trref = SupportMethods::getTref(ipins, TMU_RISING_EDGE);
    FloatM1D tfref = SupportMethods::getTref(ipins, TMU_FALLING_EDGE);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int instance = ipins.GetPinRec(siteNo, pinNo).GetInstance();
            SetPropertyValueFloatS(TMU_GDT_PR_RISE_VOL, pinNo, siteNo, prRiseVolValue->GetCache(instance));
            SetPropertyValueFloatS(TMU_GDT_PR_RISE_VMID, pinNo, siteNo, prRiseVmidValue->GetCache(instance));
            SetPropertyValueFloatS(TMU_GDT_PR_RISE_VOH, pinNo, siteNo, prRiseVohValue->GetCache(instance));
            SetPropertyValueFloatS(TMU_GDT_PR_FALL_VOL, pinNo, siteNo, prFallVolValue->GetCache(instance));
            SetPropertyValueFloatS(TMU_GDT_PR_FALL_VMID, pinNo, siteNo, prFallVmidValue->GetCache(instance));
            SetPropertyValueFloatS(TMU_GDT_PR_FALL_VOH, pinNo, siteNo, prFallVohValue->GetCache(instance));

            SetPropertyValueBoolS(TMU_GDT_PR_TRL, pinNo, siteNo, isNan(prRiseVolTime->GetCache(instance)));
            SetPropertyValueBoolS(TMU_GDT_PR_TRM, pinNo, siteNo, isNan(prRiseVmidTime->GetCache(instance)));
            SetPropertyValueBoolS(TMU_GDT_PR_TRH, pinNo, siteNo, isNan(prRiseVohTime->GetCache(instance)));
            SetPropertyValueBoolS(TMU_GDT_PR_TFL, pinNo, siteNo, isNan(prFallVolTime->GetCache(instance)));
            SetPropertyValueBoolS(TMU_GDT_PR_TFM, pinNo, siteNo, isNan(prFallVmidTime->GetCache(instance)));
            SetPropertyValueBoolS(TMU_GDT_PR_TFH, pinNo, siteNo, isNan(prFallVohTime->GetCache(instance)));

            SetPropertyValueBoolS(TMU_GDT_PR_TRREF, pinNo, siteNo, isNan(trref[siteNo][pinNo]));
            SetPropertyValueBoolS(TMU_GDT_PR_TFREF, pinNo, siteNo, isNan(tfref[siteNo][pinNo]));
        }
    }
#endif
}

void TMU_GDT_Instrument::ApplyLevelSetup(PinM const &pin)
{
    bool levelsChanged = false;

    levelsChanged = PropertyHasNewValue(TMU_GDT_PR_RISE_VOL, pin)
                    || PropertyHasNewValue(TMU_GDT_PR_FALL_VOL, pin)
                    || PropertyHasNewValue(TMU_GDT_PR_RISE_VMID, pin)
                    || PropertyHasNewValue(TMU_GDT_PR_FALL_VMID, pin)
                    || PropertyHasNewValue(TMU_GDT_PR_RISE_VOH, pin)
                    || PropertyHasNewValue(TMU_GDT_PR_FALL_VOH, pin);

    if (levelsChanged)
    {
        utl_IPinML ipins = UTL_GetInternalPinML((PinML) pin);
//        ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//        ipins.DisableInvalidPins();

        int numPins = 1;

        TMULevelStruct riseLevels(numPins, GetPropertyValueFloatS(TMU_GDT_PR_RISE_VOH, pin), GetPropertyValueFloatS(TMU_GDT_PR_RISE_VMID, pin), GetPropertyValueFloatS(TMU_GDT_PR_RISE_VOL, pin));
        TMULevelStruct fallLevels(numPins, GetPropertyValueFloatS(TMU_GDT_PR_FALL_VOH, pin), GetPropertyValueFloatS(TMU_GDT_PR_FALL_VMID, pin), GetPropertyValueFloatS(TMU_GDT_PR_FALL_VOL, pin));

        int instance = ipins.GetPinRec(ActiveSites.Begin().GetValue(), 0).GetInstance();

//        TMU.SetupWaveformMeasure(pin, prMeasureMode->GetCache(instance), riseLevels, fallLevels, prDutWaveformPeriod->GetCache(instance), prDutWaveformUserResolution->GetCache(instance), prDutWaveformType->GetCache(instance),1);
        if (prSetupWaveformMeasure->ValidateLevels(ipins, riseLevels, fallLevels)) {
            prSetupWaveformMeasure->UpdateLevels(ipins, riseLevels, fallLevels);
            SupportMethods::updatePostProcessResults(ipins);
        }
    }
}

void TMU_GDT_Instrument::UpdateCursorMeasurement(PinML const &pins)
{

    utl_IPinML ipins = UTL_GetInternalPinML(pins);

//    ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//    ipins.DisableInvalidPins();

    int numPins = ipins.GetNumPins();

    IntM1D delayDirection =  GetPropertyValueIntM1D(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, pins);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = ipins.GetPinRec(siteNo, pinNo);
            int instance = pinSrec.GetInstance();
            int cursor1 = prCursor1->GetCache(instance);
            int cursor2 = prCursor2->GetCache(instance);
            double waveformPeriod = prDutWaveformPeriod->GetCache(instance);
            double invalidMeasureValue = prInvalidMeasureValue->GetCache(instance);

            SetPropertyValueIntS(TMU_GDT_PR_CURSOR1, pinNo, siteNo, cursor1);
            SetPropertyValueIntS(TMU_GDT_PR_CURSOR2, pinNo, siteNo, cursor2);

            TMU_EDGE_TYPE startEdge;
            TMU_COMPARATOR startComparator;
            TMU_EDGE_TYPE stopEdge;
            TMU_COMPARATOR stopComparator;
            double V1;
            double V2;

            double T1;
            double T2;

            switch (cursor1)
            {
                case PR_CURSOR::RISE_VOH:
                    startEdge = TMU_RISING_EDGE;
                    startComparator = TMU_CMP_HIGH;
                    V1 = prRiseVohValue->GetCache(instance);
                    T1 = prRiseVohTime->GetCache(instance);
                    break;
                case PR_CURSOR::RISE_VMID:
                    startEdge = TMU_RISING_EDGE;
                    startComparator = TMU_CMP_MID;
                    V1 = prRiseVmidValue->GetCache(instance);
                    T1 = prRiseVmidTime->GetCache(instance);
                    break;
                case PR_CURSOR::RISE_VOL:
                    startEdge = TMU_RISING_EDGE;
                    startComparator = TMU_CMP_LOW;
                    V1 = prRiseVolValue->GetCache(instance);
                    T1 = prRiseVolTime->GetCache(instance);
                    break;
                case PR_CURSOR::RISE_TREF:
                    startEdge = TMU_RISING_EDGE;
                    startComparator = TMU_CMP_REF_PIN;
                    V1 = NAN;
                    T1 = prRiseVolTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VOH:
                    startEdge = TMU_FALLING_EDGE;
                    startComparator = TMU_CMP_HIGH;
                    V1 = prFallVohValue->GetCache(instance);
                    T1 = prFallVohTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VMID:
                    startEdge = TMU_FALLING_EDGE;
                    startComparator = TMU_CMP_MID;
                    V1 = prFallVmidValue->GetCache(instance);
                    T1 = prFallVmidTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VOL:
                    startEdge = TMU_FALLING_EDGE;
                    startComparator = TMU_CMP_LOW;
                    V1 = prFallVolValue->GetCache(instance);
                    T1 = prFallVolTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_TREF:
                    startEdge = TMU_FALLING_EDGE;
                    startComparator = TMU_CMP_REF_PIN;
                    V1 = NAN;
                    T1 = prRiseVolTime->GetCache(instance);
                    break;
                case PR_CURSOR::ZERO:
                    startEdge = TMU_FALLING_EDGE;
                    startComparator = TMU_CMP_REF_PIN_MASK;
                    V1 = NAN;
                    T1 = prRiseVolTime->GetCache(instance);
                    break;
            }

            switch (cursor2)
            {
                case PR_CURSOR::RISE_VOH:
                    stopEdge = TMU_RISING_EDGE;
                    stopComparator = TMU_CMP_HIGH;
                    V2 = prRiseVohValue->GetCache(instance);
                    T2 = prRiseVohTime->GetCache(instance);
                    break;
                case PR_CURSOR::RISE_VMID:
                    stopEdge = TMU_RISING_EDGE;
                    stopComparator = TMU_CMP_MID;
                    V2 = prRiseVmidValue->GetCache(instance);
                    T2 = prRiseVmidTime->GetCache(instance);
                    break;
                case PR_CURSOR::RISE_VOL:
                    stopEdge = TMU_RISING_EDGE;
                    stopComparator = TMU_CMP_LOW;
                    V2 = prRiseVolValue->GetCache(instance);
                    T2 = prRiseVolTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VOH:
                    stopEdge = TMU_FALLING_EDGE;
                    stopComparator = TMU_CMP_HIGH;
                    V2 = prFallVohValue->GetCache(instance);
                    T2 = prFallVohTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VMID:
                    stopEdge = TMU_FALLING_EDGE;
                    stopComparator = TMU_CMP_MID;
                    V2 = prFallVmidValue->GetCache(instance);
                    T2 = prFallVmidTime->GetCache(instance);
                    break;
                case PR_CURSOR::FALL_VOL:
                    stopEdge = TMU_FALLING_EDGE;
                    stopComparator = TMU_CMP_LOW;
                    V2 = prFallVolValue->GetCache(instance);
                    T2 = prFallVolTime->GetCache(instance);
                    break;
            }


            if (SupportMethods::validateMeasurementParams(ipins, UTL_TMU_READ_DELAY_MEASURE_TASK, startEdge, startComparator, stopEdge, stopComparator, (TMU_DELAY_DIRECTION) delayDirection[siteNo][pinNo], "Average"))
            {
                FloatM1D deltaTM1D(numPins, 0);
                SupportMethods::readMeasurementAverage(ipins, deltaTM1D, UTL_TMU_READ_DELAY_MEASURE_TASK, startEdge, startComparator, stopEdge, stopComparator, (TMU_DELAY_DIRECTION) delayDirection[siteNo][pinNo]);
                FloatM1D dutyCycleTM1D(numPins, 0);
                SupportMethods::readMeasurementAverage(ipins, dutyCycleTM1D, UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK, startEdge, startComparator, stopEdge, stopComparator, (TMU_DELAY_DIRECTION) delayDirection[siteNo][pinNo]);

                double deltaV = V2 - V1;
                double deltaT = deltaTM1D[siteNo][pinNo];

                if (isNan(deltaV)) deltaV = invalidMeasureValue;
                if (isNan(deltaT)) deltaT = invalidMeasureValue;

                SetPropertyValueFloatS(TMU_GDT_PR_DELTA_V, pinNo, siteNo, deltaV);
                SetPropertyValueFloatS(TMU_GDT_PR_DELTA_T, pinNo, siteNo, deltaT);
                SetPropertyValueFloatS(TMU_GDT_PR_DUTY, pinNo, siteNo, dutyCycleTM1D[siteNo][pinNo]);
            }
        }
    }
}

void TMU_GDT_Instrument::ApplyCursorMeasurement(PinM const &pin)
{
    bool setupChanged = false;

    setupChanged = PropertyHasNewValue(TMU_GDT_PR_CURSOR1, pin)
                   || PropertyHasNewValue(TMU_GDT_PR_CURSOR2, pin);

    if (setupChanged)
    {
        utl_IPinML ipins = UTL_GetInternalPinML((PinML) pin);
//        ipins.SetFilter(TMU_DRIVER::GetHWAttrFilter());
//        ipins.DisableInvalidPins();

        int numPins = 1;

        int cursor1 = (int) GetPropertyValueIntS(TMU_GDT_PR_CURSOR1, pin);
        int cursor2 = (int) GetPropertyValueIntS(TMU_GDT_PR_CURSOR2, pin);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            SITE siteNo = siter.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& pinSrec = ipins.GetPinRec(siteNo, pinNo);
                int instance = pinSrec.GetInstance();
                prCursor1->SetCache(instance, cursor1);
                prCursor2->SetCache(instance, cursor2);

#if 0 //Graying  TMU_GDT_PR_CURSOR_DELAY_DIRECTION property if not applicable. It doesn't work well enough, thus is commented.
                switch (cursor1)
                {
                    case PR_CURSOR::RISE_TREF:  //
                    case PR_CURSOR::FALL_TREF:  //
                        SetPropertyValueIntS(TMU_GDT_PR_CURSOR_DELAY_DIRECTION,  pinNo, siteNo, GetPropertyValueIntS(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, pin));
                        SetEditable(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, pinNo, siteNo, true);
                        break;
                    default:
                        SetPropertyValueIntS(TMU_GDT_PR_CURSOR_DELAY_DIRECTION,  pinNo, siteNo, 0);
                        SetEditable(TMU_GDT_PR_CURSOR_DELAY_DIRECTION, pinNo, siteNo, false);
                        break;
                }
#endif
            }
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::UpdateTriggerSetup(PinML const &pins)
{
    SetPropertyValueIntM1D(TMU_GDT_PR_TRIGGER_TYPE, pins, UTL::TMU.GetTriggerType(pins));
    SetPropertyValueStringM1D(TMU_GDT_PR_SYNC_REF, pins, UTL::TMU.GetTriggerSyncRef(pins));
}

void TMU_GDT_Instrument::ApplyTriggerSetup(PinM const &pin)
{
    bool setupChanged = false;

    setupChanged = PropertyHasNewValue(TMU_GDT_PR_TRIGGER_TYPE, pin)
                   || PropertyHasNewValue(TMU_GDT_PR_SYNC_REF, pin);

    if (setupChanged)
    {
        TMU_TRIGGER_TYPE tmuTriggerType = (TMU_TRIGGER_TYPE) GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_TYPE, pin);
        StringS syncRef = GetPropertyValueStringS(TMU_GDT_PR_SYNC_REF, pin);

        switch (tmuTriggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
                TMU.SetTrigger(pin, pin, TMU_TRIGGER_IMMEDIATE);
                break;
            case TMU_TRIGGER_ON_SYNCREF:
                TMU.SetTrigger(pin, TMU_TRIGGER_ON_SYNCREF, syncRef);
                break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::CheckProperties(PinM const &pin)
{
    //UTL_TMU_GDT_Instrument::CheckProperties(pin);
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    ApplyConnectionSwitchSetup(pin);
    ApplyTriggerSetup(pin);
    ApplyLevelSetup(pin);
    ApplyWaveformMeasureSetup(pin);
    ApplyCursorMeasurement(pin);
}

////////////////////////////////////////////////////////////////////////////////
//
PinML TMU_GDT_Instrument::PopulateWithdDifferentialPairs(PinML const &pins, Sites sites)
{
    PinML allPins;

    IntM1D measureMode =  GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_MODE, pins);
    StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
    utl_IPinML adapterBoardPins = UTL_GetInternalPinML(TestProg.GetActiveAdapterboard().GetPinList());
    uint32_t numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    for (utl_IPinMLIter piter1 = ipins.Begin(); !piter1.End(); piter1++)
    {
        SITE siteNo = piter1->GetSite();
        int pinNo = piter1->GetPinIndex();

        allPins += piter1->GetPinName();

        if ((TMU_MEASURE_MODE)measureMode[siteNo][pinNo] == TMU_MEASURE_DIFF)
        {
            int searchSlot = piter1->GetBoardSlot();
            int searchChannel = piter1->GetBoardChannel() ^ 1;
            int found = false;

            for (utl_IPinMLIter piter2 = ipins.Begin(); !piter2.End(); piter2++)
            {
                if (piter2->GetBoardSlot() == searchSlot && piter2->GetBoardChannel() == searchChannel)
                {
                    found = true;
                    continue;
                }
            }

            if (!found)
            {
                for (utl_IPinMLIter piter3 = adapterBoardPins.Begin(); !piter3.End(); piter3++)
                {
                    if (piter3->GetBoardSlot() == searchSlot && piter3->GetBoardChannel() == searchChannel)
                    {
                        allPins += piter3->GetPinName();
                    }
                }
            }
        }
    }
    return allPins;
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int numPins = pins.GetNumPins();
    switch (operation)
    {
        case TMU_GDT_OP_INITIALIZE:
            TMU.Initialize(pins);
            break;
        case TMU_GDT_OP_MEASURE_START:

            TMU.Start(PopulateWithdDifferentialPairs(pins));

            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                SITE siteNo = siter.GetValue();
                FloatM result;
                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    TMUMeasureTypeM measureTypeM = UTL::TMU.GetMeasurementType(pins)[pinNo];
                    TMUEdgeTypeM startEdgeM = TMU.GetStartEdge(pins)[pinNo];
                    TMUComparatorM startComparatorM = TMU.GetStartComparator(pins)[pinNo];
                    TMUEdgeTypeM stopEdgeM = TMU.GetStopEdge(pins)[pinNo];
                    TMUComparatorM stopComparatorM = TMU.GetStopComparator(pins)[pinNo];

                    const utl_PinSRec& pinSrec = ipins.GetPinRec(siteNo, pinNo);
                    int instance = pinSrec.GetInstance();

                    switch (measureTypeM[siteNo])
                    {
                        case TMU_MEASURE_DUTY_CYCLE:
                            TMU.ReadMeasureDutyCycleAverage(pins[siteNo], startEdgeM[siteNo], startComparatorM[siteNo], stopEdgeM[siteNo], stopComparatorM[siteNo], result, (UnsignedM) UTL_VOID);
                            break;
                        case TMU_MEASURE_DELAY:
                            TMU.ReadMeasureDelayAverage(pins[siteNo], startEdgeM[siteNo], startComparatorM[siteNo], stopEdgeM[siteNo], stopComparatorM[siteNo], prDelayDirection->GetCache(instance), result, (UnsignedM) UTL_VOID);
                            break;
                        case TMU_MEASURE_RISE_TIME:
                            TMU.ReadMeasureRiseTimeAverage(pins[siteNo], startComparatorM[siteNo], stopComparatorM[siteNo], result, (UnsignedM) UTL_VOID);
                            break;
                        case TMU_MEASURE_FALL_TIME:
                            TMU.ReadMeasureFallTimeAverage(pins[siteNo], startComparatorM[siteNo], stopComparatorM[siteNo], result, (UnsignedM) UTL_VOID);
                            break;
                        case TMU_MEASURE_PULSE_WIDTH:
                            TMU.ReadMeasurePulseWidthAverage(pins[siteNo], startEdgeM[siteNo], startComparatorM[siteNo], stopComparatorM[siteNo], result, (UnsignedM) UTL_VOID);
                            break;
                        default:
                            break;
                    }
                }
            }
            break;
        default:
            break;
    }
}

}
