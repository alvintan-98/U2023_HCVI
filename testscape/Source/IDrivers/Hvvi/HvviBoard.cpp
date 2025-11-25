//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Hvvi board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "HvviBoard.h"
#include "manager/TesterBusIf.h"

#define HVVIx_BOARD_VERSION 2
#define HVVI_BOARD_VERSION 1

static bool is_PHX_Tester      = false; // is tester type Phoenix ?
static bool is_set_Tester_type = false; // is set is_PHX_Tester ?

StiHvviShadow::StiHvviShadow ()
{
    int i, j;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = HVVI_HS_KEY;
    for (i = 0 ; i < HVVI_PINS ; i++)
    {
        HvviChannelState& chs   = m_altHs.channelStatus[i];
        chs.forceDac		    =   0.0;
        chs.clampHiDac          =  10.0;
        chs.clampLoDac          = -10.0;
        chs.clampVHiDac	        =  10.0;
        chs.clampVLoDac	        = -10.0;
        chs.clampIHiDac	        =  10.0;
        chs.clampILoDac	        = -10.0;
        chs.measurePeriod       = SAMPLE_PERIOD_MINIMUM;
        chs.lastMeasurePeriod   = SAMPLE_PERIOD_MINIMUM;
        chs.averageCount        = 1;
        chs.measureSamples      = 1;
        chs.lastMeasure	        = INVALID_FLOAT;
        chs.lastVoltageMeasure  = INVALID_FLOAT;
        chs.lastCurrentMeasure  = INVALID_FLOAT;
        chs.maxPulsePeriod      = INVALID_FLOAT;
        chs.pulsePeriod         = INVALID_FLOAT;
        chs.measureRange        = HVVI_RANGE_10V;
        chs.currentMeasureRange = HVVI_RANGE_5UA;
        chs.lastMeasureRange    = HVVI_RANGE_10V;
        chs.lastVoltageMeasureRange = HVVI_RANGE_10V;
        chs.lastCurrentMeasureRange = HVVI_RANGE_5UA;
        chs.measureMode	        = HVVI_MODE_VOLTAGE;
        chs.lastMeasureMode     = HVVI_MODE_VOLTAGE;
        chs.range		        = HVVI_RANGE_10V;
        chs.clampRange          = HVVI_RANGE_5UA;
        chs.iClampRange         = HVVI_RANGE_5UA;
        chs.vClampRange         = HVVI_RANGE_100V;
        chs.mode			    = HVVI_MODE_VOLTAGE;
        chs.bandWidth	        = 5300.0;
        chs.connection	        = HVVI_DISCONNECTED;
        chs.measureSetupMode    = HVVI_INTERNAL;
        chs.measureIsSetup      = FALSE;
        chs.measureSyncbusLine  = SYNCBUS_LINE_1;
        chs.gateOffMode         = HVVI_GATEOFF_LOW_Z;
        chs.gateCommand         = HVVI_GATE_COMMAND_OFF_LOW_Z;
        chs.gateSource          = HVVI_CPU;
        chs.clampAlarms         = HVVI_ALARM_NONE;
        chs.clampAlarmPlus      = FALSE;
        chs.clampAlarmMinus     = FALSE;
        chs.gateAlarms          = HVVI_ALARM_OK;
        chs.gateAlarm           = FALSE;
        chs.dutyAlarm           = FALSE;
        chs.ampMeterCompensation = FALSE;
        chs.modulation	        = HVVI_MOD_100V_NORMAL;
        chs.modulationSource	= HVVI_MODULATION_DISC;
        chs.highPowerOn         = FALSE;
        chs.boardTemperature[0] = 0.0;
        chs.boardTemperature[1] = 0.0;
        chs.boardTemperature[2] = 0.0;
        chs.FIFOCount           = 0;
        chs.samplesReadFromFIFO = 0;
        chs.pinNumber           = 0;
        chs.gated		        = TRUE;
        chs.localGroundSense    = HVVI_RELAY_OPEN;
        for (j = 0 ; j < HVVI_RELAY_OUTPUT; j++)
            chs.relays[j] = HVVI_RELAY_OPEN;
        chs.modeIndex         = HVVI_MODE_VOLTAGE;
        chs.modeParms[HVVI_MODE_VOLTAGE].forceDac = 0.0;
        chs.modeParms[HVVI_MODE_VOLTAGE].range = HVVI_RANGE_100V;
        chs.modeParms[HVVI_MODE_VOLTAGE].bandWidth = 5300.0;
        chs.modeParms[HVVI_MODE_VOLTAGE].maxPulsePeriod = INVALID_FLOAT;
        chs.modeParms[HVVI_MODE_CURRENT].forceDac = 0.0;
        chs.modeParms[HVVI_MODE_CURRENT].range = HVVI_RANGE_500UA;
        chs.modeParms[HVVI_MODE_CURRENT].bandWidth = 5300.0;
        chs.modeParms[HVVI_MODE_CURRENT].maxPulsePeriod = INVALID_FLOAT;
        chs.measureModeIndex  = HVVI_MODE_VOLTAGE;
        chs.measureRanges[HVVI_MODE_VOLTAGE] = HVVI_RANGE_100V;
        chs.measureRanges[HVVI_MODE_CURRENT] = HVVI_RANGE_500UA;
        chs.measureRanges[HVVI_MODE_DIFFERENTIAL] = HVVI_RANGE_100V;
        chs.gated = TRUE;
        chs.rails = HVVI_RAIL_POSITIVE;
        chs.auto_rails = FALSE;
        chs.rails_changed = FALSE;
    	chs.m_TransientAlarmHigh = FALSE;
    	chs.m_TransientAlarmLow  = FALSE;
        chs.m_TransientAlarms    = HVVI_TRANSIENT_ALARM_NONE;
        chs.m_TransientVImode    = HVVI_MODE_VOLTAGE;
        chs.m_TransientLimMode   = HVVI_TRANSIENT_TRIP_BOTH;
        chs.m_TransientHighLimit = HVVI_MAX_VOLTAGE;
        chs.m_TransientLowLimit  = -HVVI_MAX_VOLTAGE;
        chs.m_TransientEnable    = FALSE;
    }
    for (j = 0 ; j <= HVVI_RELAY_CAL_GND ; j++)
        m_altHs.gsRelays[j] = HVVI_RELAY_OPEN;
    for (j = 0 ; j <= HVVI_RELAY_MOD_ANA4 ; j++)
        m_altHs.modulationRelays[j] = HVVI_RELAY_OPEN;
    m_altHs.gateStatus.triggerMode = HVVI_EDGE;
    m_altHs.gateStatus.syncbusLine = SYNCBUS_LINE_1;
    m_altHs.gateStatus.onTime      = 0.0;
}

void StiHvviShadow::SetTestState (UINT pin, HvviChannelState* testState)
{
    m_testState = testState;
}

StiHvviShadow::StiHvviShadow (const StiHvviShadow& source)
{
    *this = source;
}

StiHvviShadow& StiHvviShadow::operator = (const StiHvviShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiHvviShadow::~StiHvviShadow ()
{
}

HvviHardwareStatus* StiHvviShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiHvviShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == HVVI_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiHvviShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (HvviHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

const HvviChannelState& StiHvviShadow::GetChannel(UINT pin) const
{
    if (m_hs)
    {
        if (m_testState /*&& pin == m_testPin*/)
            return *m_testState;
        else
            return m_hs->channelStatus[pin];
    }
    else 
        return m_altHs.channelStatus[pin];
}

HvviChannelState* StiHvviShadow::GetChannelPtr(UINT pin)
{
    HvviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}

HvviChannelState* StiHvviShadow::GetChannelStatePtr(UINT pin)
{
    HvviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

void StiHvviShadow::SetRange (UINT pin, HVVI_RANGES range, HVVI_CHANNEL_MODE mode)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->range = range;
    chs->mode = mode;
    chs->modeIndex = mode;
    if (mode == HVVI_MODE_CURRENT)    // Remove this when SetMeasure activated.
    {
        chs->modeParms[HVVI_MODE_CURRENT].range = range;
        chs->currentMeasureRange = range;
    }
    else
        chs->modeParms[HVVI_MODE_VOLTAGE].range = range;
}

BOOL StiHvviShadow::IsStateChanged(UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
{
    BOOL changed = FALSE;
    HvviChannelState* chs = GetChannelPtr(pin);
    if (chs->mode != mode)
        changed = TRUE;
    else
    {
        if (chs->range     != fRange)
            changed = TRUE;
		if (bandWidth != HVVI_BAND_NOCHANGE)
			if (chs->bandWidth != bandWidth)
				changed = TRUE;
        if (chs->ampMeterCompensation != ampMeterCompensation)
            changed = TRUE;
        if ((is_PHX_Tester) && (chs->rails_changed))
            changed = TRUE;
    }
    return changed;
}

void StiHvviShadow::SetIClamps (UINT pin, double iClampHi, double iClampLo, HVVI_RANGES iClampRange) 
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->modeParms[HVVI_MODE_VOLTAGE].maxPulsePeriod = INVALID_FLOAT;
    if (iClampRange == HVVI_RANGE_500MA)
        if (iClampHi > 10.0 || iClampLo < -10.0)
            chs->modeParms[HVVI_MODE_VOLTAGE].maxPulsePeriod = 0.01;
    if (chs->mode != HVVI_MODE_CURRENT)
    {
        chs->clampHiDac = iClampHi;
        chs->clampLoDac = iClampLo;
        chs->maxPulsePeriod = chs->modeParms[HVVI_MODE_VOLTAGE].maxPulsePeriod;
    }
    chs->clampIHiDac = iClampHi;
    chs->clampILoDac = iClampLo;
    if (iClampRange != HVVI_RANGE_NO_CHANGE)
    {
        if (chs->mode != HVVI_MODE_CURRENT)
            chs->clampRange  = iClampRange;
        chs->iClampRange = iClampRange;
        chs->currentMeasureRange = iClampRange;
    }
}

void StiHvviShadow::SetVClamps (UINT pin, double vClampHi, double vClampLo, HVVI_RANGES vClampRange) 
{
    HvviChannelState* chs = GetChannelPtr(pin);
    if (chs->mode == HVVI_MODE_CURRENT)
    {
        chs->clampHiDac  = vClampHi;
        chs->clampLoDac  = vClampLo;
    }
    chs->clampVHiDac = vClampHi;
    chs->clampVLoDac = vClampLo;
    if (vClampRange != HVVI_RANGE_NO_CHANGE)
    {
        if (chs->mode == HVVI_MODE_CURRENT)
            chs->clampRange  = vClampRange;
        chs->vClampRange = vClampRange;
    }
}

void StiHvviShadow::SetForce(UINT pin, double force)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->forceDac    = force;
    if (chs->mode == HVVI_MODE_CURRENT)
    {
        chs->modeParms[HVVI_MODE_CURRENT].forceDac = force;
        chs->modeParms[HVVI_MODE_CURRENT].maxPulsePeriod = INVALID_FLOAT;
        if (force > 0.05 || force < -0.05)
            chs->modeParms[HVVI_MODE_CURRENT].maxPulsePeriod = 0.01;
        chs->maxPulsePeriod = chs->modeParms[HVVI_MODE_CURRENT].maxPulsePeriod;
    }
    else
        chs->modeParms[HVVI_MODE_VOLTAGE].forceDac = force;
    if (is_PHX_Tester)
    	chs->rails_changed = FALSE;
}

void StiHvviShadow::SetBandWidth(UINT pin, double bandWidth)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->bandWidth = bandWidth;
    if (chs->mode == HVVI_MODE_CURRENT)
        chs->modeParms[HVVI_MODE_CURRENT].bandWidth = bandWidth;
    else
        chs->modeParms[HVVI_MODE_VOLTAGE].bandWidth = bandWidth;
}

void StiHvviShadow::SetMeasure(UINT pin, double measureValue, HVVI_RANGES range, HVVI_CHANNEL_MODE mode, int average)
{
    HvviChannelState* chs   = GetChannelPtr(pin);
    chs->lastMeasure      = measureValue;
    chs->lastMeasureRange = range;
    chs->lastMeasureMode  = mode;
    chs->averageCount     = average;
    chs->lastMeasurePeriod = chs->measurePeriod;
    chs->measureIsSetup   = FALSE;
    if (chs->measureMode == HVVI_MODE_CURRENT)
    {
        chs->lastCurrentMeasure = measureValue;
        chs->lastCurrentMeasureRange = range;
    }
    else
    {
        chs->lastVoltageMeasure = measureValue;
        chs->lastVoltageMeasureRange = range;
    }
}

void StiHvviShadow::SetMeasureSetup(UINT pin, int measureSamples, double period, HVVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->measureSamples   = measureSamples;
    if (period != INVALID_FLOAT)
        chs->measurePeriod = period;
    chs->measureSetupMode = mode;
    chs->measureSyncbusLine = line;
    chs->measureIsSetup   = TRUE;
}

void StiHvviShadow::SetSetMeasure(UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES range)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->measureMode = mode;
    if (mode != HVVI_MODE_CURRENT)
        chs->measureRange = range;
}

void StiHvviShadow::SetRelay (UINT pin, HVVI_RELAY_SET set, HVVI_RELAY_COMMAND command)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->relays[set] = command;
}

void StiHvviShadow::SetGSRelay (HVVI_GS_RELAY relay, HVVI_RELAY_COMMAND command)
{
    int i;
    HvviHardwareStatus* hs = GetHs();
    hs->gsRelays[relay] = command;
    if (relay == HVVI_RELAY_CAL_GND)
        for (i = 0 ; i < HVVI_PINS ; i++)
            GetChannelPtr(i)->localGroundSense = command;
}

void StiHvviShadow::SetModRelay (HVVI_MOD_RELAY relay, HVVI_RELAY_COMMAND command)
{
    HvviHardwareStatus* hs = GetHs();
    hs->modulationRelays[relay] = command;
}

void StiHvviShadow::SetConnection (UINT pin, HVVI_CONNECTION_MODE connection, HVVI_SWITCH_MODE switchMode)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->connection = connection;
    chs->switchMode = switchMode;
}

void StiHvviShadow::SetSwitchMode (UINT pin, HVVI_SWITCH_MODE switchMode)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->switchMode = switchMode;
}

void StiHvviShadow::SetModulation (UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->modulationSource = source;
    chs->modulation = mode;
}

void StiHvviShadow::SetGateControl (HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    HvviGateState& hs = GetHs()->gateStatus;
//    chs->gateSource      = source;
    hs.triggerMode = mode;
    hs.syncbusLine = line;
}

void StiHvviShadow::SetGateTime (double onTime)
{
    HvviGateState& hs = GetHs()->gateStatus;
    hs.onTime = onTime;
}

void StiHvviShadow::SetAmpMeterComp (UINT pin, BOOL comp)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->ampMeterCompensation = comp;
}

void StiHvviShadow::SetFIFOCount (int count)
{   // Count comes from FPGA.
    int i;
    for (i = 0 ; i < HVVI_PINS ; i++)
        GetChannelPtr(i)->FIFOCount = count - GetChannelPtr(i)->samplesReadFromFIFO;
}

int StiHvviShadow::GetFIFOCount (UINT chan) const  //SPR114552_DROTH
{   // Count comes from FPGA.
    if ( chan >= HVVI_PINS )
    	return -1;
    	
    return GetChannel(chan).FIFOCount;	
}

void StiHvviShadow::IncrementSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < HVVI_PINS ; i++)
        GetChannelPtr(i)->samplesReadFromFIFO++;
}

void StiHvviShadow::ClearSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < HVVI_PINS ; i++)
        GetChannelPtr(i)->samplesReadFromFIFO = 0;
}

void StiHvviShadow::SetClampAlarms (UINT pin, HVVI_CLAMP_ALARM_STATE alarm)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->clampAlarms     = alarm;
    chs->clampAlarmPlus  = FALSE;
    chs->clampAlarmMinus = FALSE;
    if (alarm == HVVI_ALARM_POSITIVE || alarm == HVVI_ALARM_BOTH)
        chs->clampAlarmPlus = TRUE;
    if (alarm == HVVI_ALARM_NEGATIVE || alarm == HVVI_ALARM_BOTH)
        chs->clampAlarmMinus = TRUE;
}

void StiHvviShadow::SetGateAlarms (UINT pin, HVVI_GATE_ALARM_STATE alarm)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->gateAlarms = alarm;
    chs->gateAlarm  = FALSE;
    chs->dutyAlarm  = FALSE;
    if (alarm == HVVI_ALARM_GATE || alarm == HVVI_ALARM_GATE_BOTH)
        chs->gateAlarm = TRUE;
    if (alarm == HVVI_ALARM_DUTY || alarm == HVVI_ALARM_GATE_BOTH)
        chs->dutyAlarm = TRUE;
}

void StiHvviShadow::SetPulseSetup (UINT pin, double pulsePeriod)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->pulsePeriod = pulsePeriod;
}

void StiHvviShadow::SetHighPowerOn (BOOL powerOn)
{
    int i;
    for (i = 0 ; i < HVVI_PINS ; i++)
        GetChannelPtr(i)->highPowerOn = powerOn;
}

void StiHvviShadow::SetBoardTemperature (int thermometer, double temperature)
{
    int i;
    for (i = 0 ; i < HVVI_PINS ; i++)
        GetChannelPtr(i)->boardTemperature[thermometer] = temperature;
}

void StiHvviShadow::SetGateOffMode (UINT pin, HVVI_GATEOFF_MODE mode)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->gateOffMode = mode;
}

void StiHvviShadow::SetPinNumber (UINT pin, int pinNumber)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->pinNumber = pinNumber;
}

int StiHvviShadow::GetPinNumber (UINT pin) const
{
    return GetChannel(pin).pinNumber;
}

HVVI_RANGES StiHvviShadow::GetMeasureRange (UINT pin) const 
{
    return GetChannel(pin).measureRange;
}

HVVI_CHANNEL_MODE StiHvviShadow::GetMeasureMode (UINT pin) const 
{
    return GetChannel(pin).measureMode;
}

BOOL StiHvviShadow::IsAnyMeasureSetupOnBoard () const
{
    int i;
    BOOL setup = FALSE;
    for (i = 0 ; i < HVVI_PINS ; i++)
        setup |= GetChannel(i).measureIsSetup;
    return setup;
}

HVVI_RANGES StiHvviShadow::GetIClampRange (UINT pin) const 
{
    return GetChannel(pin).iClampRange;
}

double StiHvviShadow::GetLastVoltageMeasure (UINT pin) const
{
    return GetChannel(pin).lastVoltageMeasure;
}

double StiHvviShadow::GetForce (UINT pin) const
{
    return GetChannel(pin).forceDac;
}

HVVI_RANGES StiHvviShadow::GetRange (UINT pin) const 
{
    return GetChannel(pin).range;
}

HVVI_CHANNEL_MODE StiHvviShadow::GetMode (UINT pin) const 
{
    return GetChannel(pin).mode;
}

HVVI_SWITCH_MODE StiHvviShadow::GetSwitchMode (UINT pin) const
{
    return GetChannel(pin).switchMode;
}

HVVI_GATEOFF_MODE StiHvviShadow::GetGateOffMode (UINT pin) const
{
    return GetChannel(pin).gateOffMode;
}

double StiHvviShadow::GetBandWidth(UINT pin) const
{
    return GetChannel(pin).bandWidth;
}

double StiHvviShadow::GetIClampHi(UINT pin) const
{
    return GetChannel(pin).clampIHiDac;
}

double StiHvviShadow::GetIClampLo(UINT pin) const
{
    return GetChannel(pin).clampILoDac;
}

int StiHvviShadow::GetMeasureSamples (UINT pin) const 
{
    return GetChannel(pin).measureSamples;
}

BOOL StiHvviShadow::GetGated (UINT pin) const 
{
    return GetChannel(pin).gated;
}

void StiHvviShadow::SetGated (UINT pin, BOOL in) 
{    
    HvviChannelState* chs = GetChannelPtr(pin);
    chs->gated = in;
    if (! in)
        chs->gateCommand = HVVI_GATE_COMMAND_ON;
    else
        if (chs->gateOffMode == HVVI_GATEOFF_LOW_Z)
            chs->gateCommand = HVVI_GATE_COMMAND_OFF_LOW_Z;
        else
            chs->gateCommand = HVVI_GATE_COMMAND_OFF_HIGH_Z;
}

void StiHvviShadow::SwitchModeIndex(UINT pin)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    if (chs->mode != chs->modeIndex)
    {
        chs->forceDac   = chs->modeParms[chs->mode].forceDac;
        chs->range      = chs->modeParms[chs->mode].range;
        chs->bandWidth  = chs->modeParms[chs->mode].bandWidth;
        chs->maxPulsePeriod = chs->modeParms[chs->mode].maxPulsePeriod;
        chs->modeIndex  = chs->mode;
        if (chs->mode == HVVI_MODE_CURRENT)
        {
            chs->clampHiDac = chs->clampVHiDac;
            chs->clampLoDac = chs->clampVLoDac;
            chs->clampRange = chs->vClampRange;
        }
        else
        {
            chs->clampHiDac = chs->clampIHiDac;
            chs->clampLoDac = chs->clampILoDac;
            chs->clampRange = chs->iClampRange;
        }
    }
}

void StiHvviShadow::SwitchMeasureModeIndex(UINT pin)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    if (chs->measureMode != chs->measureModeIndex)
    {
//        chs->measureRanges[chs->measureModeIndex] = chs->measureRange;
//        chs->measureRange = chs->measureRanges[chs->measureMode];
        chs->measureModeIndex  = chs->measureMode;
    }
}

HVVI_POWER_RAIL StiHvviShadow::GetRails (UINT pin) const // HVVIx
{
    return GetChannel(pin).rails;
}

void StiHvviShadow::SetRails (UINT pin, HVVI_POWER_RAIL rails) // HVVIx
{
    HvviChannelState* chs = GetChannelPtr(pin);
    if (rails != HVVI_RAIL_AUTO)
    {
        chs->rails = rails;
        chs->rails_changed = TRUE;
        chs->auto_rails = FALSE;
    }
    else
        chs->auto_rails = TRUE;
}

// Transient Detect section
//=========================================
// Set Transient Detect alarm flags by mask
void StiHvviShadow::SetTransientDetectAlarms (UINT pin, HVVI_TRANSIENT_ALARM_STATE alarm, HVVI_TRANSIENT_ALARM_STATE mask)
{
    HvviChannelState* chs = GetChannelPtr(pin);
    if (mask & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
        chs->m_TransientAlarmHigh = ((alarm & HVVI_ALARM_TRANSIENT_HIGHLIMIT) == HVVI_ALARM_TRANSIENT_HIGHLIMIT);
    if (mask & HVVI_ALARM_TRANSIENT_LOWLIMIT)
        chs->m_TransientAlarmLow = ((alarm & HVVI_ALARM_TRANSIENT_LOWLIMIT) == HVVI_ALARM_TRANSIENT_LOWLIMIT);
    if (chs->m_TransientAlarmHigh == FALSE)
    	if (chs->m_TransientAlarmLow == FALSE)
    		chs->m_TransientAlarms = HVVI_TRANSIENT_ALARM_NONE;
    	else
    		chs->m_TransientAlarms = HVVI_ALARM_TRANSIENT_LOWLIMIT;
    else
    	if (chs->m_TransientAlarmLow == FALSE)
    		chs->m_TransientAlarms = HVVI_ALARM_TRANSIENT_HIGHLIMIT;
    	else
    		chs->m_TransientAlarms = HVVI_TRANSIENT_ALARM_BOTH;
}

void StiHvviShadow::SetTransientDetect (UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, BOOL enable)
{
	HvviChannelState* chs = GetChannelPtr(pin);
	chs->m_TransientVImode = VImode;
	chs->m_TransientLimMode = limMode;
	chs->m_TransientHighLimit = highlimit;
	chs->m_TransientLowLimit = lowlimit;
	chs->m_TransientEnable = enable;
}

void StiHvviShadow::SetTransientDetectEnable (UINT pin, BOOL enable)
{
	HvviChannelState* chs = GetChannelPtr(pin);
	chs->m_TransientEnable = enable;
}

HVVI_TRANSIENT_STATUS StiHvviShadow::GetTransientLimMode (UINT pin) const
{
	return GetChannel(pin).m_TransientLimMode;
}

double StiHvviShadow::GetTransientHighLimit (UINT pin) const
{
	return GetChannel(pin).m_TransientHighLimit;
}

double StiHvviShadow::GetTransientLowLimit (UINT pin) const
{
	return GetChannel(pin).m_TransientLowLimit;
}

BOOL StiHvviShadow::GetTransientEnable (UINT pin) const
{
	return GetChannel(pin).m_TransientEnable;
}

// End of Transient Detect section

//---------------------------------------------------------------------------

StiHvviCalibration::StiHvviCalibration ()
{
	int i,j,k;
    SetAnalogSpareDac (0x0800);
    for (i = 0 ; i < HVVI_PINS ; i++)
    {
        SetCMRDac (i, 0x0800);
        for (j = 0 ; j < HVVI_RANGE_MAX ; j++)
        {
            for (k = 0 ; k < HVVI_RAIL_MAX ; k++)
            {
                SetForceGain   (i, j, 1.0, k);
                SetForceOffset (i, j, 0.0, k);
            }
            SetLowZOffset    (i, j, 0x8000);
            SetHighZOffset   (i, j, 0x8000);

			//	included even if not HVVIx - simply don't use the values
			//
           	SetTransientDetectHighGain  (i, j, 1.0);
           	SetTransientDetectHighOffset(i, j, 0.0);
           	SetTransientDetectLowGain   (i, j, 1.0);
           	SetTransientDetectLowOffset (i, j, 0.0);
        }
        for (j = 0 ; j < HVVI_MEASURE_RANGE_MAX ; j++)
        {
            SetMeasureGain   (i, j, 1.0);
            SetMeasureOffset (i, j, 0.0);
        }
        for (j = 0 ; j < HVVI_PINS ; j++)
		{
            SetAnalogCMRDac (i, j, 0x0800);
		}
    }
}

StiHvviCalibration::StiHvviCalibration (const StiHvviCalibration& source)
{
    *this = source;
}

StiHvviCalibration& StiHvviCalibration::operator = (const StiHvviCalibration& source)
{
	int i,j,k;
    SetAnalogSpareDac (source.GetAnalogSpareDac ());
    for (i = 0 ; i < HVVI_PINS ; i++)
    {
        SetCMRDac (i, source.GetCMRDac (i));
        for (j = 0 ; j < HVVI_RANGE_MAX ; j++)
        {
            for (k = 0 ; k < HVVI_RAIL_MAX ; k++)
            {
                SetForceGain   (i, j, source.GetForceGain   (i, j, k), k);
                SetForceOffset (i, j, source.GetForceOffset (i, j, k), k);
            }
            SetLowZOffset    (i, j, source.GetLowZOffset   (i, j));
            SetHighZOffset   (i, j, source.GetHighZOffset  (i, j));

			//	included even if not HVVIx - simply don't use the values
			//
           	SetTransientDetectHighGain  (i, j, source.GetTransientDetectHighGain  (i, j));
           	SetTransientDetectHighOffset(i, j, source.GetTransientDetectHighOffset(i, j));
           	SetTransientDetectLowGain   (i, j, source.GetTransientDetectLowGain   (i, j));
           	SetTransientDetectLowOffset (i, j, source.GetTransientDetectLowOffset (i, j));
        }
        for (j = 0 ; j < HVVI_MEASURE_RANGE_MAX ; j++)
        {
            SetMeasureGain   (i, j, source.GetMeasureGain  (i, j));
            SetMeasureOffset (i, j, source.GetMeasureOffset(i, j));
		}
        for (j = 0 ; j < HVVI_PINS ; j++)
		{
            SetAnalogCMRDac (i, j, source.GetAnalogCMRDac (i, j));
		}
    }
    return *this;
}

StiHvviCalibration::~StiHvviCalibration ()
{
}

//IMPLEMENT_SERIAL (StiHvviCalibration, CObject, 0x0001)
void StiHvviCalibration::Serialize(CArchive& ar)
{
	int i,j,k;
  int curr_HVVI_BoardVersion;
  
  if (is_PHX_Tester)
    curr_HVVI_BoardVersion = HVVIx_BOARD_VERSION;
  else
    curr_HVVI_BoardVersion = HVVI_BOARD_VERSION;
  
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + curr_HVVI_BoardVersion;
        ar << GetAnalogSpareDac();
        for (i = 0 ; i < HVVI_PINS ; i++)
        {
            ar << GetCMRDac (i);
            for (j = 0 ; j < HVVI_RANGE_MAX ; j++)
            {
                if (is_PHX_Tester)
                    for (k = 0 ; k < HVVI_RAIL_MAX ; k++)
                    {
                        ar << GetForceGain   (i, j, k);
                        ar << GetForceOffset (i, j, k);
                    }
                else
                {
                    ar << GetForceGain   (i, j);
                    ar << GetForceOffset (i, j);
                    ar << GetMeasureGain  (i, j);
                    ar << GetMeasureOffset(i, j);
                }
                ar << GetLowZOffset   (i, j);
                ar << GetHighZOffset  (i, j);
                if (is_PHX_Tester && ((j == HVVI_RANGE_100V) || (j >= HVVI_RANGE_500MA)))
                {
                	ar << GetTransientDetectHighGain  (i, j);
                	ar << GetTransientDetectHighOffset(i, j);
                	ar << GetTransientDetectLowGain   (i, j);
                	ar << GetTransientDetectLowOffset (i, j);
                }
            }
            if (is_PHX_Tester)
            	for (j = 0 ; j < HVVI_MEASURE_RANGE_MAX ; j++)
            	{
            		ar << GetMeasureGain  (i, j);
            		ar << GetMeasureOffset(i, j);
            	}
        }
        for (i = 0 ; i < HVVI_PINS ; i++)
		{
		    for (int j = 0 ; j < HVVI_PINS ; j++)
			{
                ar << GetAnalogCMRDac(i, j);
			}
		}
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > curr_HVVI_BoardVersion)
            MakeFileError ("Hvvi Board Calibration", OEMTESTER_VERSION + curr_HVVI_BoardVersion, version); 
        ar >> m_analogSpareDac;
        for (i = 0 ; i < HVVI_PINS ; i++)
        {
            ar >> m_cmrDac [i];
            for (j = 0 ; j < HVVI_RANGE_MAX ; j++)
            {
                if (is_PHX_Tester)
                    for (k = 0 ; k < HVVI_RAIL_MAX ; k++)
                    {
                        ar >> m_forceSet[k][i][j].gain  ;
                        ar >> m_forceSet[k][i][j].offset;
                    }
                else
                {
                    ar >> m_forceSet[0][i][j].gain  ;
                    ar >> m_forceSet[0][i][j].offset;
                    ar >> m_measureSet[i][j].gain  ;
                    ar >> m_measureSet[i][j].offset;
                }
                ar >> m_lowZOffsetDac [i][j];
                ar >> m_highZOffsetDac[i][j];
                if (is_PHX_Tester && ((j == HVVI_RANGE_100V) || (j >= HVVI_RANGE_500MA)))
                {
                	ar >> m_transientDetectHighSet[i][j].gain  ;
                	ar >> m_transientDetectHighSet[i][j].offset;
                	ar >> m_transientDetectLowSet[i][j].gain  ;
                	ar >> m_transientDetectLowSet[i][j].offset;
                }
            }
            if (is_PHX_Tester)
            	for (j = 0 ; j < HVVI_MEASURE_RANGE_MAX ; j++)
            	{
            		ar >> m_measureSet[i][j].gain  ;
            		ar >> m_measureSet[i][j].offset;
            	}
        }
        for (i = 0 ; i < HVVI_PINS ; i++)
		{
		    for (j = 0 ; j < HVVI_PINS ; j++)
			{
                ar >> m_analogCmrDac[i][j];
			}
		}
	}
}

static  const char* rangeStrings[] =
{   "100V",
    "X50PM",
    "X50NM",
    "X5PM",
    "X5NM",
    "50V",
    "25V",
    "10V",
    "5V",
    "2.5V",
    "500mA",
    "50mA",
    "5mA",
    "500uA",
    "50uA",
    "5uA"
};

int StiHvviCalibration::StringToRangeEnum (const char * string)
{
//------------------------------------------------------------------------------
// Search the string table for the given range string.
//------------------------------------------------------------------------------
    int i = 0;
	while (i < HVVI_RANGE_MAX)
	{
        if (strcmp(rangeStrings[i], string) == 0)
            return i;
		i++;
	}
    return -1;
}

static  const char* railsStrings[] =
{   "P120V_N60V",
    "P60V_N120V",
    "P60V_N60V",
    "P120V_N120V"
};

int StiHvviCalibration::StringToRailsEnum (const char * string)
{
//------------------------------------------------------------------------------
// Search the string table for the given rails string.
//------------------------------------------------------------------------------
    int i = 0;
	while (i < HVVI_RAIL_MAX)
	{
        if (strcmp(railsStrings[i], string) == 0)
            return i;
		i++;
	}
    return -1;
}

void StiHvviCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i;
    sprintf (tmp, "Analog Spare Dac 0x%04x\n", GetAnalogSpareDac());
    outFile.WriteString(tmp);
    outFile.WriteString("\n");
    for (i = 0 ; i < HVVI_PINS ; i++)
    {
        sprintf (tmp, "CMRDac channel %d 0x%04x\n", i + 1, GetCMRDac(i));
		outFile.WriteString(tmp);
    }
    outFile.WriteString("\n");
	if (is_PHX_Tester)
		outFile.WriteString("Chan\tRange\tRails\t\t      Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset\n");
	else
		outFile.WriteString("Chan\tRange\t      Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset\n");
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
		for (int j = 0 ; j < HVVI_RANGE_MAX ; j++)
		{
			if (is_PHX_Tester)
			{
				sprintf (tmp, "% 2d\t%s\t%s\t%16.8lf\t%16.10lf\t%16.8lf\t%16.10lf\n",
						i+1,
						rangeStrings    [j],
						railsStrings    [0],
						GetForceGain    (i, j),
						GetForceOffset  (i, j),
						GetMeasureGain  (i, j),
						GetMeasureOffset(i, j));
				for (int k = 1 ; k < HVVI_RAIL_MAX ; k++)
				{
					outFile.WriteString(tmp);
					sprintf (tmp, "\t\t%s\t%16.8lf\t%16.10lf\n",
							railsStrings  [k],
							GetForceGain  (i, j, k),
							GetForceOffset(i, j, k));
				}
			}
			else
				sprintf (tmp, "% 2d\t%s\t%16.8lf\t%16.10lf\t%16.8lf\t%16.10lf\n",
						i+1,
						rangeStrings    [j],
						GetForceGain    (i, j),
						GetForceOffset  (i, j),
						GetMeasureGain  (i, j),
						GetMeasureOffset(i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}

	outFile.WriteString("Chan\tRange\t\tLow Z Offset\tHigh Z Offset\t\n");
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
		for (int j = HVVI_RANGE_500MA ; j < HVVI_RANGE_MAX ; j++)
		{
			sprintf (tmp, "% 2d\t%s\t\t0x%04x\t\t0x%04x\n",
					i+1,
					rangeStrings    [j],
					GetLowZOffset   (i, j),
					GetHighZOffset  (i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}

    sprintf (tmp, "\t1\t2\t3\t4\t5\t6\t7\t8\n");
    outFile.WriteString(tmp);
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
        sprintf (tmp, "%d", i + 1);
        outFile.WriteString(tmp);
		for (int j = 0 ; j < HVVI_PINS ; j++)
		{
            sprintf (tmp, "\t0x%04x", GetAnalogCMRDac(i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}
    outFile.WriteString("\n");
}

int StiHvviCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
    char rangeString[64];
    char s1[64], s2[64], s3[64];
	int ri=0, rj=0, rk=0;
	double rForceGain=0,rForceOffset=0,rMeasureGain=0,rMeasureOffset=0;
	int cmr, i, j, k;
    int dacv[HVVI_PINS];

	inFile.ReadString(tmp, 512);
	if (sscanf(tmp,"%63s %63s %63s 0x%04x",s1, s2, s3, (unsigned int*)&cmr)!=4)  //SPR 161389
        return 1;
    SetAnalogSpareDac(cmr);
    inFile.ReadString(tmp, 512);

    for (i = 0 ; i < HVVI_PINS ; i++)
    {
	    inFile.ReadString(tmp, 512);
		if (sscanf(tmp,"%63s %63s %d 0x%04x",s1, s2, &ri, (unsigned int*)&cmr)!=4)
            return 1;
        if ((i+1)!=ri) return 1;
        SetCMRDac(i, cmr);
    }
	inFile.ReadString(tmp, 512);

	inFile.ReadString(tmp, 512);     // Skip column heading.
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
		for (j = 0;  j < HVVI_RANGE_MAX;  j++ )
        {
			inFile.ReadString(tmp, 512);
			if (is_PHX_Tester)
			{
				if (sscanf(tmp," %d %63s %63s %lf %lf %lf %lf",&ri,rangeString,s1,&rForceGain,&rForceOffset,&rMeasureGain,&rMeasureOffset)!=7)
					return 1;
				rj = StringToRangeEnum(rangeString);
				rk = StringToRailsEnum(s1);
				if (((i+1)!=ri) || (j!=rj) || (0!=rk)) return 1;
				SetForceGain(i, j, rForceGain, 0);
				SetForceOffset  (i, j, rForceOffset, 0);
				SetMeasureGain  (i, j, rMeasureGain);
				SetMeasureOffset(i, j, rMeasureOffset);
				for (k = 1 ; k < HVVI_RAIL_MAX ; k++)
				{
					inFile.ReadString(tmp, 512);
					if (sscanf(tmp," %63s %lf %lf",s1,&rForceGain,&rForceOffset)!=3) return 1;
					rk = StringToRailsEnum(s1);
					if (k !=rk) return 1;
					SetForceGain(i, j, rForceGain, k);
					SetForceOffset  (i, j, rForceOffset, k);
				}
			}
			else
			{
				if (sscanf(tmp," %d %63s %lf %lf %lf %lf",&ri,rangeString,&rForceGain,&rForceOffset,&rMeasureGain,&rMeasureOffset)!=6)
					return 1;
				rj = StringToRangeEnum(rangeString);
				if (((i+1)!=ri) || (j!=rj)) return 1;
				SetForceGain(i, j, rForceGain);
				SetForceOffset  (i, j, rForceOffset);
				SetMeasureGain  (i, j, rMeasureGain);
				SetMeasureOffset(i, j, rMeasureOffset);
			}
		}

	    inFile.ReadString(tmp, 512);	  
	}

    inFile.ReadString(tmp, 512);	  
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
		for (j = HVVI_RANGE_500MA ; j < HVVI_RANGE_MAX ; j++)
		{
            inFile.ReadString(tmp, 512);	  
	        if (sscanf(tmp,"%d %63s 0x%04x 0x%04x", &ri, rangeString, (unsigned int*)&dacv[0], (unsigned int*)&dacv[1])!=4) 
                return 1;
            SetLowZOffset  (i, j, dacv[0]);
            SetHighZOffset (i, j, dacv[1]);
		}
        inFile.ReadString(tmp, 512);	  
	}
    
    inFile.ReadString(tmp, 512);	  
    for (i = 0 ; i < HVVI_PINS ; i++)
	{
		inFile.ReadString(tmp, 512);
	    if (sscanf(tmp,"%d 0x%04x 0x%04x 0x%04x 0x%04x 0x%04x 0x%04x 0x%04x 0x%04x", &ri, 
            (unsigned int*)&dacv[0], (unsigned int*)&dacv[1], (unsigned int*)&dacv[2], (unsigned int*)&dacv[3], (unsigned int*)&dacv[4], (unsigned int*)&dacv[5], (unsigned int*)&dacv[6], (unsigned int*)&dacv[7])!=9)
            return 1;
		for (j = 0 ; j < HVVI_PINS ; j++)
            SetAnalogCMRDac(i, j, dacv[j]);
	}
    return 0;
}

//---------------------------------------------------------------------------

StiHvviBoard::StiHvviBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
    ResetMeasureTags();
    ResetFifoQueue  ();
    memset (m_measureTags, 0xFF, sizeof(m_measureTags));
    memset (m_fifoQueue,   0xFF, sizeof(m_fifoQueue));
    ResetRegisterShadow  ();
    if (!is_set_Tester_type)
    {
    	is_PHX_Tester = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
    	is_set_Tester_type = true;
    }
}

StiHvviBoard::StiHvviBoard (const StiHvviBoard& source)
{
    *this = source;
}

StiHvviBoard& StiHvviBoard::operator = (const StiHvviBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

StiHvviBoard::~StiHvviBoard ()
{
}

void StiHvviBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiHvviBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiHvviBoard, CObject, 0x0001)
void StiHvviBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
    
  int curr_HVVI_BoardVersion;
  
  if (is_PHX_Tester)
    curr_HVVI_BoardVersion = HVVIx_BOARD_VERSION;
  else
    curr_HVVI_BoardVersion = HVVI_BOARD_VERSION;
  
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + curr_HVVI_BoardVersion;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > curr_HVVI_BoardVersion)
            MakeFileError ("Hvvi Board", OEMTESTER_VERSION + curr_HVVI_BoardVersion, version); 
	}
    m_calibration.Serialize (ar);
}

void StiHvviBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiHvviBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiHvviBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiHvviBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

HVVI_RANGES StiHvviBoard::RangeFromString (const char* rangeString)
{
    return (HVVI_RANGES) StiHvviCalibration::StringToRangeEnum(rangeString);
}

BOOL StiHvviBoard::AddMeasureTag (UINT sequenceTag)
{   // Translate sequence tag to HVVI tag.
//---------------------------------------------------------------------------
// Sequencer Measure Tag Format:  ssssssss XPPPMMMR RRRRSSSS SSSSSSSS
// s = slot, X = spare, P = pin, M = measure mode, R = measure range, S = sample count.
//---------------------------------------------------------------------------
    UINT pin = (sequenceTag & 0x00700000) >> 20;
    HVVI_CHANNEL_MODE mode = (HVVI_CHANNEL_MODE) ((sequenceTag & 0x000E0000) >> 17);
    HVVI_RANGES range = (HVVI_RANGES) ((sequenceTag & 0x0001F000) >> 12);
    return AddMeasureTag(pin, 0, mode, range, sequenceTag & 0x00000FFF);
}

UINT StiHvviBoard::AddToMeasurePointer (UINT pointer, UINT increment)
{
    pointer += increment;
    if (pointer >= HVVI_FIFO_SIZE)
        pointer -= HVVI_FIFO_SIZE;
    return pointer;
}

BOOL StiHvviBoard::AddMeasureTag (UINT pin, UINT diffPin, HVVI_CHANNEL_MODE mode, HVVI_RANGES range, int samples)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XDDDXPPP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    HVVI_MEASURE_TAG tag;
    tag = (diffPin << 12) + (pin << 8) + (mode << 5) + range;
    for (int i = 0 ; i < samples ; i++)
        if (m_setupSampleCount < HVVI_FIFO_SIZE)
        {
            m_measureTags[m_measureEnd] = tag;
            m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
            m_setupSampleCount++;
        }
    return TRUE;
}

void StiHvviBoard::DuplicateMeasureTag ()
{
    if (m_setupSampleCount < HVVI_FIFO_SIZE)
    {
        m_measureTags[m_measureEnd] = m_measureTags[m_measureEnd - 1];
        m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
        m_setupSampleCount++;
    }
}

void StiHvviBoard::ResetMeasureTags ()
{
    m_measureStart      = 0;
    m_measureEnd        = 0;
    m_setupSampleCount  = 0;
}

HVVI_MEASURE_TAG StiHvviBoard::GetNextMeasureTag ()
{
    HVVI_MEASURE_TAG tag = HVVI_INVALID_MEASURE_TAG;
    if (m_setupSampleCount > 0)
    {
        tag = m_measureTags[m_measureStart];
        m_measureTags[m_measureStart] = HVVI_INVALID_MEASURE_TAG;
        m_measureStart = AddToMeasurePointer (m_measureStart, 1);
        m_setupSampleCount--;
    }
    return tag;
}

void StiHvviBoard::ResetFifoQueue ()
{
    m_fifoStart = 0;
    m_fifoEnd   = 0;
    m_fifoCount = 0;
}

BOOL StiHvviBoard::SaveFifoValue (STEPREG value)
{
//---------------------------------------------------------------------------
// 
//---------------------------------------------------------------------------
    if (m_fifoCount < HVVI_FIFO_SIZE)
    {
        m_fifoQueue [m_fifoEnd] = value;
        m_fifoEnd = AddToMeasurePointer (m_fifoEnd, 1);
        m_fifoCount++;
    }
    return TRUE;
}

STEPREG StiHvviBoard::GetNextFifoValue ()
{
    STEPREG value = 0xFFFF;
    if (m_fifoCount > 0)
    {
        value = m_fifoQueue[m_fifoStart];
        m_fifoStart = AddToMeasurePointer (m_fifoStart, 1);
        m_fifoCount--;
    }
    return value;
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x000000FC, 0xC000FFF0, 0xFFFC00FE, 0xFFFFFFFC, 0xFC000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHvviBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x000026FF, 0xC000FFF0, 0xFFFFFFFF, 0xFFFFFFFC, 0xFC000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHvviBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x3000000F, 0x00000000, 0x00000000, 0x03FF0000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiHvviBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_mustShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[REGISTER_SIZE] = 
{
    0x00F6,     //   0 0X0000   S   BOARD_ID
    0x0200,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   N
    0x0000,     //   3 0X0003   N
    0x0000,     //   4 0X0004   N
    0x0000,     //   5 0X0005   N
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   R/W HVVI_SYNCBUS_CONTROL
    0x2009,     //   9 0X0009   S   HVVI_CONTROL_STATUS
    0x0000,     //  10 0X000A   S   CLAMP_ALARM_REGISTER
    0x0000,     //  11 0X000B   R/W AVERAGE_DELAY
    0x0000,     //  12 0X000C   R/W AVERAGE_NUMBER
    0x0000,     //  13 0X000D   S   SAMPLE_COUNT
    0x0000,     //  14 0X000E   R/W MUX_CONTROL_REGISTER1
    0x0000,     //  15 0X000F   R/W MUX_CONTROL_REGISTER2
    0x0000,     //  16 0X0010   R/W RANGE_BASE
    0x0000,     //  17 0X0011   R/W
    0x0000,     //  18 0X0012   R/W
    0x0000,     //  19 0X0013   R/W
    0x0000,     //  20 0X0014   R/W
    0x0000,     //  21 0X0015   R/W
    0x0000,     //  22 0X0016   R/W
    0x0000,     //  23 0X0017   R/W
    0x0000,     //  24 0X0018   R/W BANDWIDTH_BASE
    0x0000,     //  25 0X0019   R/W
    0x0000,     //  26 0X001A   R/W
    0x0000,     //  27 0X001B   R/W
    0x0000,     //  28 0X001C   R/W
    0x0000,     //  29 0X001D   R/W
    0x0000,     //  30 0X001E   R/W
    0x0000,     //  31 0X001F   R/W
    0x0000,     //  32 0X0020   W   CLAMP_DAC_BASE
    0x0000,     //  33 0X0021   W
    0x0000,     //  34 0X0022   W
    0x0000,     //  35 0X0023   W
    0x0000,     //  36 0X0024   N
    0x0000,     //  37 0X0025   N
    0x0000,     //  38 0X0026   N
    0x0000,     //  39 0X0027   N
    0x0000,     //  40 0X0028   N
    0x0000,     //  41 0X0029   N
    0x0000,     //  42 0X002A   N
    0x0000,     //  43 0X002B   N
    0x0000,     //  44 0X002C   N
    0x0000,     //  45 0X002D   N
    0x0000,     //  46 0X002E   N
    0x0000,     //  47 0X002F   N
    0x0003,     //  48 0X0030   R/W GATEOFF_MODE_BASE
    0x0003,     //  49 0X0031   R/W
    0x0003,     //  50 0X0032   R/W
    0x0003,     //  51 0X0033   R/W
    0x0003,     //  52 0X0034   R/W
    0x0003,     //  53 0X0035   R/W
    0x0003,     //  54 0X0036   R/W
    0x0003,     //  55 0X0037   R/W
    0x0000,     //  56 0X0038   R/W GATE_CONTROL
    0x0000,     //  57 0X0039   R/W RAILS_CONTROL
    0x0000,     //  58 0X003A   R/W GATE_TIME
    0x0000,     //  59 0X003B   R/W
    0x0000,     //  60 0X003C   W   CPU_GATE_ON
    0x0000,     //  61 0X003D   W   CPU_GATE_OFF
    0x0000,     //  62 0X003E   N
    0x0000,     //  63 0X003F   N
    0x0000,     //  64 0X0040   S   GATE_ALARM_REGISTER/WATCHDOG_RESET
    0x0000,     //  65 0X0041   N
    0x0000,     //  66 0X0042   N
    0x0000,     //  67 0X0043   N
    0x0000,     //  68 0X0044   N
    0x0000,     //  69 0X0045   N
    0x0000,     //  70 0X0046   N
    0x0000,     //  71 0X0047   N
    0x0001,     //  72 0X0048   S   WATCHDOG_STATE_BASE
    0x0001,     //  73 0X0049   S
    0x0001,     //  74 0X004A   S
    0x0001,     //  75 0X004B   S
    0x0001,     //  76 0X004C   S
    0x0001,     //  77 0X004D   S
    0x0001,     //  78 0X004E   S
    0x0001,     //  79 0X004F   S
    0x0000,     //  80 0X0050   M   HV_DATAFIFO
    0xFFE0,     //  81 0X0051   S   HV_ADC_DIAGNOSTICS
    0xFFE0,     //  82 0X0052   N
    0xFFE0,     //  83 0X0053   N
    0xFFE0,     //  84 0X0054   N
    0xFFE2,     //  85 0X0055   N
    0xFFE2,     //  86 0X0056   N
    0xFFE2,     //  87 0X0057   N
    0xFFE2,     //  88 0X0058   N
    0xFFE2,     //  89 0X0059   N
    0xFFE2,     //  90 0X005A   N
    0xFFE2,     //  91 0X005B   N
    0xFFE2,     //  92 0X005C   N
    0xFFE2,     //  93 0X005D   N
    0xFFE2,     //  94 0X005E   N
    0xFFE2,     //  95 0X005F   N
    0xFFFF,     //  96 0X0060   R/W RELAY_FORCE_SENSE
    0xFFFF,     //  97 0X0061   R/W RELAY_CAL_MOD
    0xFFFF,     //  98 0X0062   N
    0xFFFF,     //  99 0X0063   N
    0xFFFF,     // 100 0X0064   N
    0xFFFF,     // 101 0X0065   N
    0xFFFF,     // 102 0X0066   N
    0xFFFF,     // 103 0X0067   N
    0xFFFF,     // 104 0X0068   N
    0xFFFF,     // 105 0X0069   N
    0xFFFF,     // 106 0X006A   N
    0xFFFF,     // 107 0X006B   N
    0xFFFF,     // 108 0X006C   N
    0xFFFF,     // 109 0X006D   N
    0xFFFF,     // 110 0X006E   N
    0xFFFF,     // 111 0X006F   N
    0xFFFF,     // 112 0X0070   N
    0xFFFF,     // 113 0X0071   N
    0xFFFF,     // 114 0X0072   N
    0xFFFF,     // 115 0X0073   N
    0xFFFF,     // 116 0X0074   N
    0xFFFF,     // 117 0X0075   N
    0xFFFF,     // 118 0X0076   N
    0xFFFF,     // 119 0X0077   N
    0xFFFF,     // 120 0X0078   N
    0xFFFF,     // 121 0X0079   N
    0xFFFF,     // 122 0X007A   N
    0xFFFF,     // 123 0X007B   N
    0xFFFF,     // 124 0X007C   N
    0xFFFF,     // 125 0X007D   N
    0xFFFF,     // 126 0X007E   N
    0xFFFF,     // 127 0X007F   N
    0x7FFF,     // 128 0X0080   R/W PP_FORCE_DAC_BASE
    0x8000,     // 129 0X0081   R/W PP_FORCE_GATE_DAC_BASE
    0x7FFF,     // 130 0X0082   R/W
    0x8000,     // 131 0X0083   R/W
    0x7FFF,     // 132 0X0084   R/W
    0x8000,     // 133 0X0085   R/W
    0x7FFF,     // 134 0X0086   R/W
    0x8000,     // 135 0X0087   R/W
    0x7FFF,     // 136 0X0088   R/W
    0x8000,     // 137 0X0089   R/W
    0x7FFF,     // 138 0X008A   R/W
    0x8000,     // 139 0X008B   R/W
    0x7FFF,     // 140 0X008C   R/W
    0x8000,     // 141 0X008D   R/W
    0x7FFF,     // 142 0X008E   R/W
    0x8000,     // 143 0X008F   R/W
    0x8000,     // 144 0X0090   W   CMR_DAC_BASE
    0x8000,     // 145 0X0091   W
    0x8000,     // 146 0X0092   W
    0x8000,     // 147 0X0093   W
    0x8000,     // 148 0X0094   W
    0x8000,     // 149 0X0095   W
    0x8000,     // 150 0X0096   W
    0x8000,     // 151 0X0097   W
    0x8000,     // 152 0X0098   W   ANALOG_CMR_DAC
    0x8000,     // 153 0X0099   W   ANALOG_SPARE_DAC
    0x8000,     // 154 0X009A   N
    0x8000,     // 155 0X009B   N
    0x8000,     // 156 0X009C   N
    0x8000,     // 157 0X009D   N
    0x8000,     // 158 0X009E   N
    0x8000,     // 159 0X009F   N
    0x8000,     // 160 0X00A0   N
    0x8000,     // 161 0X00A1   N
    0x8000,     // 162 0X00A2   N
    0x8000,     // 163 0X00A3   N
    0x8000,     // 164 0X00A4   N
    0x8000,     // 165 0X00A5   N
    0x8000,     // 166 0X00A6   N
    0x8000,     // 167 0X00A7   N
    0x8000,     // 168 0X00A8   N
    0x8000,     // 169 0X00A9   N
    0x8000,     // 170 0X00AA   N
    0x8000,     // 171 0X00AB   N
    0x8000,     // 172 0X00AC   N
    0x8000,     // 173 0X00AD   N
    0x8000,     // 174 0X00AE   N
    0x8000,     // 175 0X00AF   N
    0x8000,     // 176 0X00B0   N
    0x0019,     // 177 0X00B1   R/W		PAR_MEAS_SAMPLE_RATE
    0x8000,     // 178 0X00B2   R/W		PAR_MEAS_ADC_CONTROL
    0x8000,     // 179 0X00B3   N
    0x8000,     // 180 0X00B4   N
    0x8000,     // 181 0X00B5   N
    0x8000,     // 182 0X00B6   N
    0x8000,     // 183 0X00B7   R		PAR_EXT_CPLD_RDBACK
    0x8000,     // 184 0X00B8   R		PAR_EXT_CPLD_VERSION
    0x8000,     // 185 0X00B9   N
    0x8000,     // 186 0X00BA   N
    0x8000,     // 187 0X00BB   N
    0x8000,     // 188 0X00BC   N
    0x8000,     // 189 0X00BD   N
    0x8000,     // 190 0X00BE   N
    0x8000,     // 191 0X00BF   N
    0x8000,     // 192 0X00C0   N
    0x8000,     // 193 0X00C1   N
    0x8000,     // 194 0X00C2   N
    0x8000,     // 195 0X00C3   N
    0x8000,     // 196 0X00C4   N
    0x8000,     // 197 0X00C5   N
    0x8000,     // 198 0X00C6   N
    0x8000,     // 199 0X00C7   N
    0x8000,     // 200 0X00C8   N
    0x8000,     // 201 0X00C9   N
    0x8000,     // 202 0X00CA   N
    0x8000,     // 203 0X00CB   N
    0x8000,     // 204 0X00CC   N
    0x8000,     // 205 0X00CD   N
    0x8000,     // 206 0X00CE   N
    0x8000,     // 207 0X00CF   N
    0x8000,     // 208 0X00D0   N
    0x8000,     // 209 0X00D1   N
    0x8000,     // 210 0X00D2   N
    0x8000,     // 211 0X00D3   N
    0x8000,     // 212 0X00D4   N
    0x8000,     // 213 0X00D5   N
    0x8000,     // 214 0X00D6   N
    0x8000,     // 215 0X00D7   N
    0x8000,     // 216 0X00D8   N
    0x8000,     // 217 0X00D9   N
    0x8000,     // 218 0X00DA   N
    0x8000,     // 219 0X00DB   N
    0x8000,     // 220 0X00DC   N
    0x8000,     // 221 0X00DD   N
    0x8000,     // 222 0X00DE   N
    0x8000,     // 223 0X00DF   N
    0x8000,     // 224 0X00E0   N
    0x8000,     // 225 0X00E1   N
    0x8000,     // 226 0X00E2   N
    0x8000,     // 227 0X00E3   N
    0x8000,     // 228 0X00E4   N
    0x8000,     // 229 0X00E5   N
    0x8000,     // 230 0X00E6   N
    0x8000,     // 231 0X00E7   N
    0x8000,     // 232 0X00E8   N
    0x8000,     // 233 0X00E9   N
    0x8000,     // 234 0X00EA   N
    0x8000,     // 235 0X00EB   N
    0x8000,     // 236 0X00EC   N
    0x8000,     // 237 0X00ED   N
    0x8000,     // 238 0X00EE   N
    0x8000,     // 239 0X00EF   N
    0x8000,     // 240 0X00F0   N
    0x8000,     // 241 0X00F1   N
    0x8000,     // 242 0X00F2   N
    0x8000,     // 243 0X00F3   N
    0x8000,     // 244 0X00F4   N
    0x8000,     // 245 0X00F5   N
    0x8000,     // 246 0X00F6   N
    0x8000,     // 247 0X00F7   N
    0x8000,     // 248 0X00F8   N
    0x8000,     // 249 0X00F9   N
    0x8000,     // 250 0X00FA   N
    0x8000,     // 251 0X00FB   N
    0x8000,     // 252 0X00FC   N
    0x8000,     // 253 0X00FD   N
    0x8000,     // 254 0X00FE   N
    0x8000,     // 255 0X00FF   N
    0x8000,     // 256 0X0100   R/W		PAR_MEAS_NUM_SAMPLES
    0x8000,     // 257 0X0101   R/W
    0x8000,     // 258 0X0102   R/W
    0x8000,     // 259 0X0103   R/W
    0x8000,     // 260 0X0104   R/W
    0x8000,     // 261 0X0105   R/W
    0x8000,     // 262 0X0106   R/W
    0x8000,     // 263 0X0107   R/W
    0x8000,     // 264 0X0108   R/W		PAR_MEAS_SKIP_COUNT
    0x8000,     // 265 0X0109   R/W
    0x8000,     // 266 0X010A   R/W
    0x8000,     // 267 0X010B   R/W
    0x8000,     // 268 0X010C   R/W
    0x8000,     // 269 0X010D   R/W
    0x8000,     // 270 0X010E   R/W
    0x8000,     // 271 0X010F   R/W
    0x8000,     // 272 0X0110   R/W		PAR_MEAS_ACQ_CTRL
    0x8000,     // 273 0X0111   R/W
    0x8000,     // 274 0X0112   R/W
    0x8000,     // 275 0X0113   R/W
    0x8000,     // 276 0X0114   R/W
    0x8000,     // 277 0X0115   R/W
    0x8000,     // 278 0X0116   R/W
    0x8000,     // 279 0X0117   R/W
    0x8000,     // 280 0X0118   R		PAR_MEAS_FIFO_SAMPLES
    0x8000,     // 281 0X0119   R
    0x8000,     // 282 0X011A   R
    0x8000,     // 283 0X011B   R
    0x8000,     // 284 0X011C   R
    0x8000,     // 285 0X011D   R
    0x8000,     // 286 0X011E   R
    0x8000,     // 287 0X011F   R
    0x8000,     // 288 0X0120   R		PAR_MEAS_FIFO_MTAG
    0x8000,     // 289 0X0121   R
    0x8000,     // 290 0X0122   R
    0x8000,     // 291 0X0123   R
    0x8000,     // 292 0X0124   R
    0x8000,     // 293 0X0125   R
    0x8000,     // 294 0X0126   R
    0x8000,     // 295 0X0127   R
    0x8000,     // 296 0X0128   M		PAR_MEAS_FIFO_RESULT
    0x8000,     // 297 0X0129   M
    0x8000,     // 298 0X012A   M
    0x8000,     // 299 0X012B   M
    0x8000,     // 300 0X012C   M
    0x8000,     // 301 0X012D   M
    0x8000,     // 302 0X012E   M
    0x8000,     // 303 0X012F   M
    0x8000,     // 304 0X0130   N
    0x8000,     // 305 0X0131   N
    0x8000,     // 306 0X0132   N
    0x8000,     // 307 0X0133   N
    0x8000,     // 308 0X0134   N
    0x8000,     // 309 0X0135   N
    0x8000,     // 310 0X0136   N
    0x8000,     // 311 0X0137   N
    0x8000,     // 312 0X0138   N
    0x8000,     // 313 0X0139   N
    0x8000,     // 314 0X013A   N
    0x8000,     // 315 0X013B   N
    0x8000,     // 316 0X013C   N
    0x8000,     // 317 0X013D   N
    0x8000,     // 318 0X013E   N
    0x8000,     // 319 0X013F   N
    0x8000,     // 320 0X0140   N
    0x8000,     // 321 0X0141   N
    0x8000,     // 322 0X0142   N
    0x8000,     // 323 0X0143   N
    0x8000,     // 324 0X0144   N
    0x8000,     // 325 0X0145   N
    0x8000,     // 326 0X0146   N
    0x8000,     // 327 0X0147   N
    0x8000,     // 328 0X0148   N
    0x8000,     // 329 0X0149   N
    0x8000,     // 330 0X014A   N
    0x8000,     // 331 0X014B   N
    0x8000,     // 332 0X014C   N
    0x8000,     // 333 0X014D   N
    0x8000,     // 334 0X014E   N
    0x8000,     // 335 0X014F   N
    0x8000,     // 336 0X0150   N
    0x8000,     // 337 0X0151   N
    0x8000,     // 338 0X0152   N
    0x8000,     // 339 0X0153   N
    0x8000,     // 340 0X0154   N
    0x8000,     // 341 0X0155   N
    0x8000,     // 342 0X0156   N
    0x8000,     // 343 0X0157   N
    0x8000,     // 344 0X0158   N
    0x8000,     // 345 0X0159   N
    0x8000,     // 346 0X015A   N
    0x8000,     // 347 0X015B   N
    0x8000,     // 348 0X015C   N
    0x8000,     // 349 0X015D   N
    0x8000,     // 350 0X015E   N
    0x8000,     // 351 0X015F   N
    0x8000,     // 352 0X0160   N
    0x8000,     // 353 0X0161   N
    0x8000,     // 354 0X0162   N
    0x8000,     // 355 0X0163   N
    0x8000,     // 356 0X0164   N
    0x8000,     // 357 0X0165   N
    0x8000,     // 358 0X0166   N
    0x8000,     // 359 0X0167   N
    0x8000,     // 360 0X0168   N
    0x8000,     // 361 0X0169   N
    0x8000,     // 362 0X016A   N
    0x8000,     // 363 0X016B   N
    0x8000,     // 364 0X016C   N
    0x8000,     // 365 0X016D   N
    0x8000,     // 366 0X016E   N
    0x8000,     // 367 0X016F   N
    0x8000,     // 368 0X0170   N
    0x8000,     // 369 0X0171   N
    0x8000,     // 370 0X0172   N
    0x8000,     // 371 0X0173   N
    0x8000,     // 372 0X0174   N
    0x8000,     // 373 0X0175   N
    0x8000,     // 374 0X0176   N
    0x8000,     // 375 0X0177   N
    0x8000,     // 376 0X0178   N
    0x8000,     // 377 0X0179   N
    0x8000,     // 378 0X017A   N
    0x8000,     // 379 0X017B   N
    0x8000,     // 380 0X017C   N
    0x8000,     // 381 0X017D   N
    0x8000,     // 382 0X017E   N
    0x8000,     // 383 0X017F   N
    0x8000,     // 384 0X0180   N
    0x8000,     // 385 0X0181   N
    0x8000,     // 386 0X0182   N
    0x8000,     // 387 0X0183   N
    0x8000,     // 388 0X0184   N
    0x8000,     // 389 0X0185   N
    0x8000,     // 390 0X0186   N
    0x8000,     // 391 0X0187   N
    0x8000,     // 392 0X0188   N
    0x8000,     // 393 0X0189   N
    0x8000,     // 394 0X018A   N
    0x8000,     // 395 0X018B   N
    0x8000,     // 396 0X018C   N
    0x8000,     // 397 0X018D   N
    0x8000,     // 398 0X018E   N
    0x8000,     // 399 0X018F   N
    0x8000,     // 400 0X0190   N
    0x8000,     // 401 0X0191   N
    0x8000,     // 402 0X0192   N
    0x8000,     // 403 0X0193   N
    0x8000,     // 404 0X0194   N
    0x8000,     // 405 0X0195   N
    0x8000,     // 406 0X0196   N
    0x8000,     // 407 0X0197   N
    0x8000,     // 408 0X0198   N
    0x8000,     // 409 0X0199   N
    0x8000,     // 410 0X019A   N
    0x8000,     // 411 0X019B   N
    0x8000,     // 412 0X019C   N
    0x8000,     // 413 0X019D   N
    0x8000,     // 414 0X019E   N
    0x8000,     // 415 0X019F   N
    0x8000,     // 416 0X01A0   N
    0x8000,     // 417 0X01A1   N
    0x8000,     // 418 0X01A2   N
    0x8000,     // 419 0X01A3   N
    0x8000,     // 420 0X01A4   N
    0x8000,     // 421 0X01A5   N
    0x8000,     // 422 0X01A6   N
    0x8000,     // 423 0X01A7   N
    0x8000,     // 424 0X01A8   N
    0x8000,     // 425 0X01A9   N
    0x8000,     // 426 0X01AA   N
    0x8000,     // 427 0X01AB   N
    0x8000,     // 428 0X01AC   N
    0x8000,     // 429 0X01AD   N
    0x8000,     // 430 0X01AE   N
    0x8000,     // 431 0X01AF   N
    0x8000,     // 432 0X01B0   N
    0x8000,     // 433 0X01B1   N
    0x8000,     // 434 0X01B2   N
    0x8000,     // 435 0X01B3   N
    0x8000,     // 436 0X01B4   N
    0x8000,     // 437 0X01B5   N
    0x8000,     // 438 0X01B6   N
    0x8000,     // 439 0X01B7   N
    0x8000,     // 440 0X01B8   N
    0x8000,     // 441 0X01B9   N
    0x8000,     // 442 0X01BA   N
    0x8000,     // 443 0X01BB   N
    0x8000,     // 444 0X01BC   N
    0x8000,     // 445 0X01BD   N
    0x8000,     // 446 0X01BE   N
    0x8000,     // 447 0X01BF   N
    0x8000,     // 448 0X01C0   N
    0x8000,     // 449 0X01C1   N
    0x8000,     // 450 0X01C2   N
    0x8000,     // 451 0X01C3   N
    0x8000,     // 452 0X01C4   N
    0x8000,     // 453 0X01C5   N
    0x8000,     // 454 0X01C6   N
    0x8000,     // 455 0X01C7   N
    0x8000,     // 456 0X01C8   N
    0x8000,     // 457 0X01C9   N
    0x8000,     // 458 0X01CA   N
    0x8000,     // 459 0X01CB   N
    0x8000,     // 460 0X01CC   N
    0x8000,     // 461 0X01CD   N
    0x8000,     // 462 0X01CE   N
    0x8000,     // 463 0X01CF   N
    0x8000,     // 464 0X01D0   N
    0x8000,     // 465 0X01D1   N
    0x8000,     // 466 0X01D2   N
    0x8000,     // 467 0X01D3   N
    0x8000,     // 468 0X01D4   N
    0x8000,     // 469 0X01D5   N
    0x8000,     // 470 0X01D6   N
    0x8000,     // 471 0X01D7   N
    0x8000,     // 472 0X01D8   N
    0x8000,     // 473 0X01D9   N
    0x8000,     // 474 0X01DA   N
    0x8000,     // 475 0X01DB   N
    0x8000,     // 476 0X01DC   N
    0x8000,     // 477 0X01DD   N
    0x8000,     // 478 0X01DE   N
    0x8000,     // 479 0X01DF   N
    0x8000,     // 480 0X01E0   N
    0x8000,     // 481 0X01E1   N
    0x8000,     // 482 0X01E2   N
    0x8000,     // 483 0X01E3   N
    0x8000,     // 484 0X01E4   N
    0x8000,     // 485 0X01E5   N
    0x8000,     // 486 0X01E6   N
    0x8000,     // 487 0X01E7   N
    0x8000,     // 488 0X01E8   N
    0x8000,     // 489 0X01E9   N
    0x8000,     // 490 0X01EA   N
    0x8000,     // 491 0X01EB   N
    0x8000,     // 492 0X01EC   N
    0x8000,     // 493 0X01ED   N
    0x8000,     // 494 0X01EE   N
    0x8000,     // 495 0X01EF   N
    0x8000,     // 496 0X01F0   N
    0x8000,     // 497 0X01F1   N
    0x8000,     // 498 0X01F2   N
    0x8000,     // 499 0X01F3   N
    0x8000,     // 500 0X01F4   N
    0x8000,     // 501 0X01F5   N
    0x8000,     // 502 0X01F6   N
    0x8000,     // 503 0X01F7   N
    0x8000,     // 504 0X01F8   N
    0x8000,     // 505 0X01F9   N
    0x8000,     // 506 0X01FA   N
    0x8000,     // 507 0X01FB   N
    0x8000,     // 508 0X01FC   N
    0x8000,     // 509 0X01FD   N
    0x8000,     // 510 0X01FE   N
    0x8000,     // 511 0X01FF   N
};

void StiHvviBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}

bool StiHvviBoard::isPHXTester() { return is_PHX_Tester; }
