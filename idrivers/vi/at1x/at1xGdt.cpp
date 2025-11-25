/**************************************************************************\
 * (c) Copyright 2016-2017, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 *                                                                         *
 * AT1x VI GDT                                                             *
 \*************************************************************************/

#include <string.h>
#include <stdio.h>
#include "at1xGdt.h"
#include "vi/at1x/at1xHelper.h"
#include "at1xProperty.h"
#include <support_lib/at1x/relay_control/at1xRelayControl.h>
#include "cosmlib/numeric/EngValue.h"    // for SecondValue
using namespace std;
using namespace UTL;
using namespace AT1x_HELPER;
using namespace AT1x_RELAY_CONTROL;
#define ENABLE_SIMULATIONS  0

namespace
{
enum AT1x_VI_GDT_PR
{
    VI_GDT_PR_SEQUENCE_NAME = VI_GDT_PR_NUMBER + 1,
    VI_GDT_PR_SEQUENCE_NUM_WAVELETS,

    VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT,
    VI_GDT_PR_MEASUREMENTS_LEAKAGE_VOLTAGE,
    VI_GDT_PR_MEASUREMENTS_LEAKAGE_CURRENT,
    VI_GDT_PR_MEASUREMENTS_LEAKAGE_TIME,
    VI_GDT_PR_MEASUREMENTS_PEAK_VOLTAGE,
    VI_GDT_PR_MEASUREMENTS_PEAK_CURRENT,
    VI_GDT_PR_MEASUREMENTS_PEAK_TIME,
    VI_GDT_PR_MEASUREMENTS_MEASURE_COUNT,

    VI_GDT_PR_SWITCH_WFMS,
    VI_GDT_PR_SWITCH_LINDCL,
    VI_GDT_PR_SWITCH_CANLOADS,
    VI_GDT_PR_SWITCH_DIGITAL_PASSTHRU,
    VI_GDT_PR_SWITCH_DC_PASSTHRU,
    VI_GDT_PR_SWITCH_LEAKAGE,
    VI_GDT_PR_SWITCH_DISCHARGE,
    VI_GDT_PR_SWITCH_TD,
    VI_GDT_PR_SLMS_SEQ,
};

#define NOT_AVAILABLE       "N/A"
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define VOLTS               "V"
#define AMPERS              "A"
#define SECONDS             "s"

#if 0
#include "at1xGdtDebug.h"
#else

////////////////////////////////////////////////////////////////////////////////
//
uint32_t verboseLevel()
{
#if 0
    static char *tmp = getenv("VERBOSE");
    int verboseLevel = 0;
    if (tmp)
        verboseLevel = strtol(tmp, 0, 10);
    return verboseLevel;
#else
    return 0;
#endif
}

////////////////////////////////////////////////////////////////////////////////
//
#define dout if (verboseLevel()>=1) cout
#define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define dname if (verboseLevel()>=1) cout<<__LINE__ <<":" <<__FUNCTION__  << " "

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE(text) \
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;

#endif
}

////////////////////////////////////////////////////////////////////////////////
//
AT1x_GDT_Instrument::AT1x_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType) :
        UTL_GDT_INSTRUMENT(VI_GDT_NAME, hwType), viPropMgr(viPropMgr)
{
}

////////////////////////////////////////////////////////////////////////////////
//
int AT1x_GDT_Instrument::Initialize()
{
    dname << endl;

    RegisterOperation(VI_GDT_OP_INITIALIZE, new UTL_GDT_OPERATION("Initialize"));
    RegisterOperation(VI_GDT_OP_READ_ALARMS, new UTL_GDT_OPERATION("Read Alarms"));
    RegisterOperation(VI_GDT_OP_MEASURE, new UTL_GDT_OPERATION("Measure Immed"));

    RegisterProperty(VI_GDT_PR_ALARM_TRANSIENT_HILIMIT, new UTL_GDT_PROPERTY("Transient Hi Alarm", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Transient High Limit Detection Alarm"));
    RegisterProperty(VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT, new UTL_GDT_PROPERTY("Transient Lo Alarm", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, "Transient Low Limit Detection Alarm"));

    RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_STATE, new UTL_GDT_PROPERTY("Start Trigger State", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "CONNECT_ON, CONNECT_OFF"));
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, new UTL_GDT_PROPERTY("Start Trigger SyncRef", GDT_PROPERTY_TYPE_STRING, NO_UNITS, WRITEABLE, "Start trigger syncref"));
    RegisterProperty(VI_GDT_PR_SEQUENCE_NAME, new UTL_GDT_PROPERTY("LastSequence/Name", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, !WRITEABLE, "Last executed sequence"));
    RegisterProperty(VI_GDT_PR_SEQUENCE_NUM_WAVELETS, new UTL_GDT_PROPERTY("LastSequence/Num Wavelets", GDT_PROPERTY_TYPE_UINT, NO_UNITS, !WRITEABLE, "Number wavelets in last executed sequence"));

    RegisterProperty(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, new UTL_GDT_PROPERTY("Leakage/Result", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_LEAKAGE_VOLTAGE, new UTL_GDT_PROPERTY("Leakage/Voltage", GDT_PROPERTY_TYPE_FLOAT, VOLTS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_LEAKAGE_CURRENT, new UTL_GDT_PROPERTY("Leakage/Current", GDT_PROPERTY_TYPE_FLOAT, AMPERS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TIME, new UTL_GDT_PROPERTY("Leakage/Time", GDT_PROPERTY_TYPE_FLOAT, SECONDS, !WRITEABLE, "Last measurement result"));

    RegisterProperty(VI_GDT_PR_MEASUREMENTS_PEAK_CURRENT, new UTL_GDT_PROPERTY("Peak/Current", GDT_PROPERTY_TYPE_FLOAT, AMPERS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_PEAK_TIME, new UTL_GDT_PROPERTY("Peak/Time", GDT_PROPERTY_TYPE_FLOAT, SECONDS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_MEASURE_COUNT, new UTL_GDT_PROPERTY("Measure Count", GDT_PROPERTY_TYPE_UINT, NO_UNITS, !WRITEABLE, "Last measurement result"));
    RegisterProperty(VI_GDT_PR_MEASUREMENTS_PEAK_VOLTAGE, new UTL_GDT_PROPERTY("Peak/Voltage", GDT_PROPERTY_TYPE_FLOAT, VOLTS, !WRITEABLE, "Last measurement result"));

    RegisterProperty(VI_GDT_PR_VFORCE, new UTL_GDT_PROPERTY("Vforce", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Voltage value to force"));
	RegisterProperty (VI_GDT_PR_RAILS_MODE,	new UTL_GDT_PROPERTY ("Rails Mode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	WRITEABLE,	"POSITIVE, NEGATIVE" ) );

    RegisterProperty(VI_GDT_PR_MEASURE_VALUE, new UTL_GDT_PROPERTY("Measurement", GDT_PROPERTY_TYPE_DOUBLE, AMPERS, !WRITEABLE, "Measurement made"));
    RegisterProperty(VI_GDT_PR_MEASURE_SAMPLES, new UTL_GDT_PROPERTY("Measure Samples", GDT_PROPERTY_TYPE_UINT, NULL, WRITEABLE, "Number of samples in measurement"));
    RegisterProperty(VI_GDT_PR_MEASURE_DELAY, new UTL_GDT_PROPERTY("Measure Delay", GDT_PROPERTY_TYPE_DOUBLE, "s", WRITEABLE, "Time to delay between samples"));

	RegisterProperty (VI_GDT_PR_CONNECT_MODE,	new UTL_GDT_PROPERTY ("Connect Mode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	WRITEABLE,	"LOCAL, REMOTE, DISCHARGE" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_PATH,	new UTL_GDT_PROPERTY ("Connect Path",			GDT_PROPERTY_TYPE_ENUM,		NULL,	WRITEABLE,	"DUT, DISCONNECT" ) );

    RegisterProperty(VI_GDT_PR_SWITCH_LEAKAGE, new UTL_GDT_PROPERTY("VI", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_LOCAL/REMOTE"));
    RegisterProperty(VI_GDT_PR_SWITCH_DISCHARGE, new UTL_GDT_PROPERTY("DISCHARGE", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI Connect - VI_TO_DUT, VI_MODE_DISCHARGE"));
    RegisterProperty(VI_GDT_PR_SWITCH_WFMS, new UTL_GDT_PROPERTY("TMU", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "TMU Connect - TMU_DIRECT_TO_DUT"));
    RegisterProperty(VI_GDT_PR_SWITCH_LINDCL, new UTL_GDT_PROPERTY("LIN_DCL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL.Connect - DIGITAL_LIN_DCL_TO_DUT"));
    RegisterProperty(VI_GDT_PR_SWITCH_TD, new UTL_GDT_PROPERTY("TRANSIENT_DETECT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "VI SetTransientLimit, EnableTrasientDetect"));
    RegisterProperty(VI_GDT_PR_SWITCH_CANLOADS, new UTL_GDT_PROPERTY("CAN_LOAD", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "DIGITAL Connect - DIGITAL_CAN_DCL_TO_DUT"));
    RegisterProperty(VI_GDT_PR_SWITCH_DIGITAL_PASSTHRU, new UTL_GDT_PROPERTY("DIGITAL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DIGITAL"));
    RegisterProperty(VI_GDT_PR_SWITCH_DC_PASSTHRU, new UTL_GDT_PROPERTY("DC", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "MATRIX Connect - AT_#, AT_#_DC"));

    RegisterProperty(VI_GDT_PR_TRANSIENT_ENABLED, new UTL_GDT_PROPERTY("Transient Detect Enable", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Transient Detection enabled or disabled"));
    RegisterProperty(VI_GDT_PR_TRANSIENT_TYPE, new UTL_GDT_PROPERTY("Transient Detect Type", GDT_PROPERTY_TYPE_STRING, NO_UNITS, !WRITEABLE, "Voltage"));
    RegisterProperty(VI_GDT_PR_TRANSIENT_MODE, new UTL_GDT_PROPERTY("Transient Detect Mode", GDT_PROPERTY_TYPE_ENUM, NULL, WRITEABLE, "HIGH, LOW, NONE"));
    RegisterProperty(VI_GDT_PR_TRANSIENT_HILIMIT, new UTL_GDT_PROPERTY("Transient Detect Limit", GDT_PROPERTY_TYPE_FLOAT, VOLTS, WRITEABLE, "Transient Detection Limit"));

    //RegisterProperty(VI_GDT_PR_SLMS_SEQ, new UTL_GDT_PROPERTY("tableSlmsSeq", GDT_PROPERTY_TYPE_TABLE, NO_UNITS, WRITEABLE, "SlmsSeq", true));
    RegisterProperty(VI_GDT_PR_SLMS_SEQ, new UTL_GDT_PROPERTY("tableSlmsSeq", GDT_PROPERTY_TYPE_TABLE, NO_UNITS, !WRITEABLE, "SlmsSeq"));

    InitializeSpecific();
    
    // Trigger setup
    LoadEnum(VI_GDT_PR_MEAS_TRIG_START_STATE, 0, "CONNECT_ON", CONNECT_ON);
    LoadEnum(VI_GDT_PR_MEAS_TRIG_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF);
    
    LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 0, "VI_TRANSIENT_TRIP_HIGH", VI_TRANSIENT_TRIP_HIGH);
    LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 1, "VI_TRANSIENT_TRIP_LOW", VI_TRANSIENT_TRIP_LOW);
    LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 2, "VI_TRANSIENT_TRIP_NONE", VI_TRANSIENT_TRIP_NONE);
    
    LoadEnum(VI_GDT_PR_RAILS_MODE, 0, "VI_RAILS_POSITIVE", VI_RAILS_POSITIVE);
    LoadEnum(VI_GDT_PR_RAILS_MODE, 1, "VI_RAILS_NEGATIVE", VI_RAILS_NEGATIVE);
    
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 2, "VI_MODE_DISCHARGE", VI_MODE_DISCHARGE);
    
    LoadEnum(VI_GDT_PR_CONNECT_PATH, 0, "VI_TO_DUT", VI_TO_DUT);
    LoadEnum(VI_GDT_PR_CONNECT_PATH, 1, "VI_DISCONNECTED", VI_DISCONNECTED);

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
//
void AT1x_GDT_Instrument::InitializeSpecific()
{
    dname << endl;

    RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_AT1x_SLMS_Link", "at1xSlms.xml", LTXC::PHX_AT1x::UTL_PHX_HWTYPE_AT1x, GetHardwareType()));
    RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_SECONDARY, new UTL_GDT_PANEL("GDT_AT1x_SEQ_Link", "at1xSeq.xml", LTXC::PHX_AT1x::UTL_PHX_HWTYPE_AT1x, GetHardwareType()));
}

////////////////////////////////////////////////////////////////////////////////
//
void AT1x_GDT_Instrument::GetProperties(PinML const &pins)
{
    dname << endl;
    int const numPins(pins.GetNumPins());

    UpdateSyncProperties(pins);
    UpdateLeakageResults(pins);
    UpdateSwitchProperties(pins);
    UpdateTransientProperties(pins);
    UpdateAlarmProperties(pins);
    UpdateSequenceTable(pins);
    UpdateSequenceProperties(pins);
    UpdateForceRailsProperties(pins);
    UpdateMeasureResults(pins);
    
}

void AT1x_GDT_Instrument::UpdateSwitchProperties(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UnsignedM1D connectedSubsystems(pins.GetNumPins());
    RelayControl::getInstance()->Read(ipins, connectedSubsystems);
    VIConnectPathM1D connectPath = VI.GetConnectPath(pins);
    VIConnectModeM1D connectMode = VI.GetConnectMode(pins);
    
    SetPropertyValueIntM1D(VI_GDT_PR_CONNECT_PATH, pins, connectPath);
    SetPropertyValueIntM1D(VI_GDT_PR_CONNECT_MODE, pins, connectMode);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int connectStatus = connectedSubsystems[siteNo][pinNo];                      
            if (connectStatus & SUBSYS_LIN_DCL)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_LINDCL, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_CAN_DCL)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_CANLOADS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DIGITAL)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DIGITAL_PASSTHRU, pinNo, siteNo, "Disconnected");
            }

            if (connectStatus & SUBSYS_DC)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DC_PASSTHRU, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_TRANSIENT)
            { 
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_TD, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_TD, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_DISCHARGE)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_DISCHARGE, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_TMU)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_WFMS, pinNo, siteNo, "Disconnected");
            }
    
            if (connectStatus & SUBSYS_VI)
            {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Connected");
            } else {
                SetPropertyValueStringS(VI_GDT_PR_SWITCH_LEAKAGE, pinNo, siteNo, "Disconnected");
            }
        }
    }
}

void AT1x_GDT_Instrument::UpdateAlarmProperties(PinML const &pins)
{
    int numPins = pins.GetNumPins();

    IntM1D alarms = VI.ReadAlarms(pins, 0);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            bool result;
            result = (alarms[siteNo][pinNo] & VI_ALARM_TRANSIENT_HIGHLIMIT) == VI_ALARM_TRANSIENT_HIGHLIMIT;
            SetPropertyValueBoolS(VI_GDT_PR_ALARM_TRANSIENT_HILIMIT, pinNo, siteNo, result);

            result = (alarms[siteNo][pinNo] & VI_ALARM_TRANSIENT_LOWLIMIT) == VI_ALARM_TRANSIENT_LOWLIMIT;
            SetPropertyValueBoolS(VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT, pinNo, siteNo, result);
        }
    }
}

void AT1x_GDT_Instrument::UpdateTransientProperties(PinML const &pins)
{

    int numPins = pins.GetNumPins();

    BoolM1D transientEnable = VI.GetTransientEnable(pins);
    FloatM1D transientHighLimit = VI.GetTransientHighLimit(pins);
    FloatM1D transientLowLimit = VI.GetTransientLowLimit(pins);
    VITransientStatusM1D transientMode = VI.GetTransientMode(pins);
    VIMeasureTypeM1D transientType = VI.GetTransientType(pins);

    SetPropertyValueBoolM1D(VI_GDT_PR_TRANSIENT_ENABLED, pins, transientEnable);
    SetPropertyValueIntM1D(VI_GDT_PR_TRANSIENT_MODE, pins, transientMode);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            switch (transientMode[siteNo][pinNo])
            {
                case VI_TRANSIENT_TRIP_HIGH:
                    SetPropertyValueFloatS(VI_GDT_PR_TRANSIENT_HILIMIT, pinNo, siteNo, transientHighLimit[siteNo][pinNo]);
                    break;
                case VI_TRANSIENT_TRIP_LOW:
                    SetPropertyValueFloatS(VI_GDT_PR_TRANSIENT_HILIMIT, pinNo, siteNo, transientLowLimit[siteNo][pinNo]);
                    break;
                case VI_TRANSIENT_TRIP_NONE:
                    SetPropertyValueFloatS(VI_GDT_PR_TRANSIENT_HILIMIT, pinNo, siteNo, transientHighLimit[siteNo][pinNo]);
                    break;
                default:
                    break;

            }
            switch (transientType[siteNo][pinNo])
            {
                case VI_MEASURE_I:
                    SetPropertyValueStringS(VI_GDT_PR_TRANSIENT_TYPE, pinNo, siteNo, "VI_MEASURE_I");
                    break;
                case VI_MEASURE_V:
                    SetPropertyValueStringS(VI_GDT_PR_TRANSIENT_TYPE, pinNo, siteNo, "VI_MEASURE_V");
                    break;
                default:
                    SetPropertyValueStringS(VI_GDT_PR_TRANSIENT_TYPE, pinNo, siteNo, NOT_AVAILABLE);
                    break;
            }
        }
    }
}

void AT1x_GDT_Instrument::UpdateLeakageResults(PinML const &pins)
{

    int numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    UnsignedM1D waveformCount;
    TMResultM1D testResult(numPins);
    FloatM1D leakageCurrent(numPins);
    FloatM1D leakageVoltage(numPins);
    FloatM1D leakageTime(numPins);
    FloatM1D peakCurrent(numPins);
    FloatM1D peakCurrentVoltage(numPins);
    FloatM1D peakCurrentTime(numPins);

    LTXC::PHX_AT1x::prLeakageResult->Get(ipins, testResult);
    LTXC::PHX_AT1x::prLeakageCurrentResult->Get(ipins, leakageCurrent);
    LTXC::PHX_AT1x::prLeakageVoltageResult->Get(ipins, leakageVoltage);
    LTXC::PHX_AT1x::prLeakageTimeResult->Get(ipins, leakageTime);
    LTXC::PHX_AT1x::prPeekCurrentResult->Get(ipins, peakCurrent);
    LTXC::PHX_AT1x::prPeekVoltageResult->Get(ipins, peakCurrentVoltage);
    LTXC::PHX_AT1x::prPeekTimeResult->Get(ipins,peakCurrentTime);

    VI.ReadMeasureWaveformCount(pins, waveformCount, UnsignedM(UTL_VOID));

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            switch (testResult[siteNo][pinNo])
            {
                case TM_PASS:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_PASS");
                    break;
                case TM_FAIL:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_FAIL");
                    break;
                case TM_NOTEST:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_NOTEST");
                    break;
                case TM_PARAM_FAIL:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_PARAM_FAIL");
                    break;
                case TM_REPAIRABLE:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_REPAIRABLE");
                    break;
                case TM_TIMEOUT:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, "TM_TIMEOUT");
                    break;
                default:
                    SetPropertyValueStringS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TEST_RESULT, pinNo, siteNo, NOT_AVAILABLE);
                    break;
            }

            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_VOLTAGE, pinNo, siteNo, leakageVoltage[siteNo][pinNo]);
            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_CURRENT, pinNo, siteNo, leakageCurrent[siteNo][pinNo]);
            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_LEAKAGE_TIME, pinNo, siteNo, leakageTime[siteNo][pinNo]);

            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_PEAK_VOLTAGE, pinNo, siteNo, peakCurrentVoltage[siteNo][pinNo]);
            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_PEAK_CURRENT, pinNo, siteNo, peakCurrent[siteNo][pinNo]);
            SetPropertyValueFloatS(VI_GDT_PR_MEASUREMENTS_PEAK_TIME, pinNo, siteNo, peakCurrentTime[siteNo][pinNo]);
            SetPropertyValueUnsignedS(VI_GDT_PR_MEASUREMENTS_MEASURE_COUNT, pinNo, siteNo, waveformCount[siteNo][pinNo]);
        }
    }
}

void AT1x_GDT_Instrument::UpdateMeasureResults(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    FloatM1D measureAverage(numPins);
    FloatM1D measureDelay(numPins);
    UnsignedM1D measureSamples(numPins);
    
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    LTXC::PHX_AT1x::prLastSingleShotMeasure->Get(ipins, measureAverage);
    SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, measureAverage);

    measureDelay = VI.GetMeasureDelay(pins);
    SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_DELAY, pins, measureDelay);
    
    measureSamples = VI.GetMeasureSamples(pins);
    SetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_SAMPLES, pins, measureSamples);    
}

void AT1x_GDT_Instrument::UpdateForceRailsProperties(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    
    FloatM1D forceV = VI.GetForceV(pins);
    SetPropertyValueFloatM1D(VI_GDT_PR_VFORCE, pins, forceV);
    
    VIRailsModeM1D railsMode = VI.GetRailsMode(pins);    
    SetPropertyValueIntM1D(VI_GDT_PR_RAILS_MODE, pins, railsMode);    
}

void AT1x_GDT_Instrument::UpdateSyncProperties(PinML const &pins)
{
    int numPins = pins.GetNumPins();
    ConnectStateM1D triggerState = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
    StringS1D syncRef = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
    
    SetPropertyValueIntM1D(VI_GDT_PR_MEAS_TRIG_START_STATE, pins, triggerState);


//    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
//    {
//        SITE siteNo = siter.GetValue();

//        for (int pinNo = 0; pinNo < numPins; pinNo++)
//        {

//            switch (triggerState[siteNo][pinNo])
//            {
//                case CONNECT_OFF:
//                    SetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_STATE, pinNo, siteNo, "CONNECT_OFF");
//                    break;
//                case CONNECT_ON:
//                    SetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_STATE, pinNo, siteNo, "CONNECT_ON");
//                    break;
//                default:
//                    SetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_STATE, pinNo, siteNo, NOT_AVAILABLE);
//                    break;
//            }
//        }
//    }
    SetPropertyValueStringM1D(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, syncRef);
}

#define   WHITE   0
#define   BLACK   0
#define   BROWN   1
#define   YELLOW  2
#define   RED     3
#define   GREEN   4
#define   BLUE    5

struct Cell
{
    Cell()
    {
        mText = "";
        mBackgroundColor = WHITE;
        mForegroundColor = BLACK;
    }
    string mText;
    int mBackgroundColor;
    int mForegroundColor;
};

struct Table: public map<int, map<int, map<int, Cell> > >
{
};

/// Get the list of pins names for a given sequence
StringS getSequencePinsNames(StringS name)
{
    UTL_CONST_SEQUENCE_MAP_ITERATOR iter;

    UTL_SEQUENCE* sequence = UTL_WAVEFORM_MANAGER::GetVIInstance()->GetFirstSequence(iter);
    while (sequence)
    {
        if (sequence->GetName() == name)
        {
            return sequence->GetPins().GetText();
        }
        sequence = UTL_WAVEFORM_MANAGER::GetVIInstance()->GetNextSequence(iter);
    }
    return "N/A";
}

void AT1x_GDT_Instrument::UpdateSequenceTable(PinML const &pins)
{
    if (PropertyExists(VI_GDT_PR_SLMS_SEQ))
    {
        Table table;
        int numPins = pins.GetNumPins();
        int numColumns = 7;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            PinM pin = pins[pinNo];
            StringS1D seqs = VI.GetSequenceNames(pin);
            //cout<< seqs << endl;
            int rowNo = -1;

            for (RStringS1DIter it = seqs.Begin(); !it.End(); ++it)
            {
                StringS seq = *it;

                rowNo += 1;

                // Header
                for (int columnNo = 0; columnNo < numColumns; columnNo++)
                {

                    switch (columnNo)
                    {
                        case 0:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = YELLOW;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Sequence Name";
                            break;

                        case 1:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = YELLOW;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Sequence Params";
                            break;
                        case 2:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = YELLOW;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Pins";
                            break;
                        default:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = YELLOW;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "";
                            break;
                    }
                }

                rowNo += 1;
                for (int columnNo = 0; columnNo < numColumns; columnNo++)
                {
                    switch (columnNo)
                    {
                        case 0:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = seq;
                            break;
                        case 2:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            //table[pinNo][rowNo][columnNo].mText = pin.GetName();
                            table[pinNo][rowNo][columnNo].mText = getSequencePinsNames(seq);
                            break;
                        default:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "";
                            break;
                    }
                }

                rowNo += 1;
                for (int columnNo = 0; columnNo < numColumns; columnNo++)
                {
                    switch (columnNo)
                    {
                        case 1:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Wavelet Params";
                            break;

                        case 2:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Force Voltage";
                            break;
                        case 3:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Step Time";
                            break;
                        case 4:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Current Limit";
                            break;
                        case 5:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Peak Detect";
                            break;
                        case 6:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "Num Samples";
                            break;

                        default:
                            table[pinNo][rowNo][columnNo].mBackgroundColor = BROWN;
                            table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                            table[pinNo][rowNo][columnNo].mText = "";
                            break;
                    }
                }

                int numWavelets = VI.GetWaveletCount(seq);

                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    rowNo += 1;
                    VILeakageWavelet wavelet;
                    VI.GetWaveletSettings(seq, waveletNo, wavelet);
                    for (int columnNo = 0; columnNo < numColumns; columnNo++)
                    {
                        char text[32];
                        switch (columnNo)
                        {
                            case 2:
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                table[pinNo][rowNo][columnNo].mText = LTXC::Cosmos::VoltageValue(wavelet.ForceV);
                                break;
                            case 3:
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                table[pinNo][rowNo][columnNo].mText = LTXC::Cosmos::SecondsValue(wavelet.StepTime);
                                break;
                            case 4:
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                if (wavelet.ILimit != UTL_VOID)
                                table[pinNo][rowNo][columnNo].mText = LTXC::Cosmos::AmperageValue(wavelet.ILimit);
                                else
                                table[pinNo][rowNo][columnNo].mText = "UTL_VOID";
                                break;
                            case 5:
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                if (wavelet.PeakDetect)
                                table[pinNo][rowNo][columnNo].mText = "TRUE";
                                else
                                table[pinNo][rowNo][columnNo].mText = "FALSE";
                                break;
                            case 6:
                                snprintf(text, 12, "%d", (int) wavelet.NumSamples);
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                table[pinNo][rowNo][columnNo].mText = text;
                                break;

                            default:
                                table[pinNo][rowNo][columnNo].mBackgroundColor = WHITE;
                                table[pinNo][rowNo][columnNo].mForegroundColor = BLACK;
                                table[pinNo][rowNo][columnNo].mText = "";
                                break;
                        }
                    }
                }
            }
        }

        EVD_GDTProperty *propx = get_property("tableSlmsSeq");
        if (propx)
        {

            ////////////////////////////////////////////////////////////////////
            //
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                int numRows = propx->num_property_table_rows(pinNo);
                for (int rowNo = 0; rowNo < numRows; rowNo++)
                {
                    for (int columnNo = 0; columnNo < numColumns; columnNo++)
                    {
                        propx->change_property_tablestr(pinNo, "", rowNo, columnNo);

                        GdtTableCell* pCell = propx->get_property_data(pinNo)->GetCell(rowNo, columnNo);
                        pCell->SetString("");
                        pCell->SetForeground(WHITE);
                        pCell->SetBackground(BLACK);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            //
            for (Table::iterator it = table.begin(); it != table.end(); it++)
            {
                int pinNo = it->first;
                map<int, map<int, Cell> > & pinTable = it->second;
//                dprintf("%s : \n",( const char* ) pins[pinNo].GetName());
                for (map<int, map<int, Cell> >::iterator it = pinTable.begin(); it != pinTable.end(); it++)
                {
                    int rowNo = it->first;
                    map<int, Cell>& columns = it->second;
                    for (map<int, Cell>::iterator it = columns.begin(); it != columns.end(); it++)
                    {
                        int columnNo = it->first;
                        Cell& cell = it->second;
                        propx->change_property_tablestr(pinNo, "", rowNo, columnNo);
                        GdtTableCell* pCell = propx->get_property_data(pinNo)->GetCell(rowNo, columnNo);
//                        dprintf("%18s",cell.mText.c_str());
                        pCell->SetString(cell.mText.c_str());
                        pCell->SetForeground(cell.mForegroundColor);
                        pCell->SetBackground(cell.mBackgroundColor);
                    }
//                    dprintf("\n");
                }
            }
        }
    }
}

void AT1x_GDT_Instrument::UpdateSequenceProperties(PinML const &pins)
{
//    dname << endl;

    int numPins = pins.GetNumPins();

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    StringM1D namesM1D(numPins, "");

    for (utl_IPinMLIter it = ipins.Begin(); !it.End(); ++it)
    {
        int instance = it->GetInstance();
        int pinNo = it->GetPinIndex();
        SITE siteNo = it->GetSite();
        StringS seq = LTXC::PHX_AT1x::prLastExecutedSequence->GetCache(instance);
        if (seq!="")
            namesM1D[siteNo][pinNo] = seq;
        else
            namesM1D[siteNo][pinNo] = NOT_AVAILABLE;
    }

    SetPropertyValueStringM1D(VI_GDT_PR_SEQUENCE_NAME, pins, namesM1D);

    ////////////////////////////////////////////////////////////////////////////
    //
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        const PinM& pin = pins[pinNo];
        int numWavelets = 0;
        StringS seq = GetPropertyValueStringS(VI_GDT_PR_SEQUENCE_NAME, pin);
        if (seq != NOT_AVAILABLE)
        {
            numWavelets = VI.GetWaveletCount(seq);
        }
        SetPropertyValueUnsignedM(VI_GDT_PR_SEQUENCE_NUM_WAVELETS, pin, numWavelets);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void AT1x_GDT_Instrument::CheckProperties(PinM const &pin)
{
    dname << endl;
}

////////////////////////////////////////////////////////////////////////////////
//
void AT1x_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    dname << endl;

    if (PropertyHasNewValue(VI_GDT_PR_CONNECT_PATH, pin) || PropertyHasNewValue(VI_GDT_PR_CONNECT_MODE, pin))
    {
        int path = GetPropertyValueIntS(VI_GDT_PR_CONNECT_PATH, pin);
        int mode = GetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE, pin);
        if (path == VI_DISCONNECTED)
            VI.Disconnect(pin, false);
        else 
            VI.Connect(pin, static_cast<VI_CONNECT_PATH>(path), static_cast<VI_CONNECT_MODE>(mode));
    }
    
    if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin))
    {
        int triggerState = GetPropertyValueIntS(VI_GDT_PR_MEAS_TRIG_START_STATE, pin);
        StringS syncRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin);
        if (triggerState == CONNECT_ON)
            VI.ConnectMeasureTrigger(pin, VI_TRIGGER_START, syncRef);
        else
            VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_START);
    }
    
    bool tdEnable = GetPropertyValueBoolS(VI_GDT_PR_TRANSIENT_ENABLED, pin);
    if (PropertyHasNewValue(VI_GDT_PR_TRANSIENT_HILIMIT, pin) || PropertyHasNewValue(VI_GDT_PR_TRANSIENT_MODE, pin)) 
    {
        int tdMode = GetPropertyValueIntS(VI_GDT_PR_TRANSIENT_MODE, pin);
        FloatS tdLimit = GetPropertyValueFloatS(VI_GDT_PR_TRANSIENT_HILIMIT, pin);
        VI.SetTransientLimits(pin, VI_MEASURE_V, static_cast<VI_TRANSIENT_STATUS>(tdMode), tdLimit, tdLimit);
    }
    
    if ( !tdEnable)
        VI.DisableTransientDetect(pin);
    else 
        VI.EnableTransientDetect(pin);
                
    if (PropertyHasNewValue(VI_GDT_PR_VFORCE, pin))
    {
        FloatS value = GetPropertyValueFloatS(VI_GDT_PR_VFORCE, pin);
        VI.ForceV(pin, value);
    }
    if (PropertyHasNewValue(VI_GDT_PR_RAILS_MODE, pin))
    {
        int railMode = GetPropertyValueIntS(VI_GDT_PR_RAILS_MODE, pin);
        VI.SetRailsV(pin, UTL_VOID, UTL_VOID, static_cast<VI_RAILS_MODE>(railMode));        
    }
    if (PropertyHasNewValue(VI_GDT_PR_MEASURE_SAMPLES, pin))
    {
        UnsignedS samples = GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pin);
        VI.SetMeasureSamples(pin, samples);
    }
    if (PropertyHasNewValue(VI_GDT_PR_MEASURE_DELAY, pin))
    {
        FloatS delay = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_DELAY, pin);
        VI.SetMeasureDelay(pin, delay);
    }
//    UpdateSequenceProperties(pin);
//    UpdateWaveletProperties(pin);
}

////////////////////////////////////////////////////////////////////////////////
//
void AT1x_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
    dname << endl;

    switch (operation)
    {
        case VI_GDT_OP_READ_ALARMS:
            VI.ReadAlarms(pins);
            UpdateAlarmProperties(pins);
            break;
        case VI_GDT_OP_INITIALIZE:
            VI.Initialize(pins);
            break;
        case VI_GDT_OP_MEASURE_INITIALIZE:
            VI.InitializeMeasure(pins);
            break;
        case VI_GDT_OP_MEASURE_CLEAR:
            VI.ClearMeasurements(pins);
            break;
        case VI_GDT_OP_MEASURE_START:
            break;
        case VI_GDT_OP_MEASURE_READ_AVE:
            break;
        case VI_GDT_OP_MEASURE:
        {
            FloatM1D measureAverage;
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pins, measureAverage, UnsignedM(UTL_VOID));
        }
            break;
        default:
            break;
    }
}
