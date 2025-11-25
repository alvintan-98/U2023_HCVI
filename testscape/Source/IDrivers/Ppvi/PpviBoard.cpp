//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Ppvi board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "GOemTester.h"
#include "PpviBoard.h"

#define PPVI_BOARD_VERSION 1

StiPpviShadow::StiPpviShadow ()
{
    int i, j;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = PPVI_HS_KEY;
    for (i = 0 ; i < PPVI_PINS ; i++)
    {
        PpviChannelState& chs   = m_altHs.channelStatus[i];
        chs.m_forceDac		    =   0.0;
        chs.m_clampHiDac	    =  10.0;
        chs.m_clampLoDac	    = -10.0;
        chs.m_clampVHiDac	    =  10.0;
        chs.m_clampVLoDac	    = -10.0;
        chs.m_clampIHiDac	    =  10.0;
        chs.m_clampILoDac	    = -10.0;
        chs.m_measurePeriod     = SAMPLE_PERIOD_MINIMUM;
        chs.m_lastMeasurePeriod = SAMPLE_PERIOD_MINIMUM;
        chs.m_averageCount      = 1;
        chs.m_measureSamples    = 1;
        chs.m_lastMeasure	    = INVALID_FLOAT;
        chs.m_lastVoltageMeasure= INVALID_FLOAT;
        chs.m_lastCurrentMeasure= INVALID_FLOAT;
        chs.m_maxPulsePeriod    = INVALID_FLOAT;
        chs.m_pulsePeriod       = INVALID_FLOAT;
        chs.m_measureRange      = PPVI_RANGE_10V;
        chs.m_currentMeasureRange = PPVI_RANGE_5UA;
        chs.m_lastMeasureRange  = PPVI_RANGE_10V;
        chs.m_lastVoltageMeasureRange = PPVI_RANGE_10V;
        chs.m_lastCurrentMeasureRange = PPVI_RANGE_500UA;
        chs.m_measureMode	    = PPVI_MODE_VOLTAGE;
        chs.m_lastMeasureMode   = PPVI_MODE_VOLTAGE;
        chs.m_range		        = PPVI_RANGE_10V;
        chs.m_clampRange        = PPVI_RANGE_500UA;
        chs.m_iClampRange       = PPVI_RANGE_500UA;
        chs.m_vClampRange       = PPVI_RANGE_100V;
        chs.m_mode			    = PPVI_MODE_VOLTAGE;
        chs.m_bandWidth	        = 5300.0;
        chs.m_connection	    = PPVI_DISCONNECTED;
        chs.m_measureSenseConnected = FALSE;
        chs.m_measureSetupMode  = PPVI_INTERNAL;
        chs.m_measureIsSetup    = FALSE;
        chs.m_measureSyncbusLine= SYNCBUS_LINE_1;
        chs.m_gateOffMode       = PPVI_GATEOFF_LOW_Z;
        chs.m_gateCommand       = PPVI_GATE_COMMAND_OFF_LOW_Z;
        chs.m_gateSource        = PPVI_CPU;
        chs.m_clampAlarms       = PPVI_ALARM_NONE;
        chs.m_clampAlarmPlus    = FALSE;
        chs.m_clampAlarmMinus   = FALSE;
        chs.m_gateAlarms        = PPVI_ALARM_OK;
        chs.m_gateAlarm         = FALSE;
        chs.m_dutyAlarm         = FALSE;
        chs.m_ampMeterCompensation = FALSE;
        chs.m_modulation	    = PPVI_MOD_10V_NORMAL;
        chs.m_modulationSource	= PPVI_MODULATION_DISC;
        chs.m_highPowerOn       = FALSE;
        chs.m_boardTemperature[0]= 0.0;
        chs.m_boardTemperature[1]= 0.0;
        chs.m_boardTemperature[2]= 0.0;
        chs.m_FIFOCount         = 0;
        chs.m_samplesReadFromFIFO= 0;
        chs.m_pinNumber         = 0;
        chs.m_gated		        = TRUE;
        chs.m_posRail           = PPVI_RAIL_40V;
        chs.m_negRail           = PPVI_RAIL_40V;
        chs.m_localGroundSense  = PPVI_RELAY_OPEN;
        for (j = 0 ; j < PPVI_RELAY_OUTPUT; j++)
            chs.m_relays[j] = PPVI_RELAY_OPEN;
        for (j = 0 ; j <= PPVI_RELAY_MOD_ANA4 ; j++)
            chs.modulationRelays[j] = PPVI_RELAY_OPEN;
        chs.m_modeIndex         = PPVI_MODE_VOLTAGE;
        chs.m_modeParms[PPVI_MODE_VOLTAGE].m_forceDac = 0.0;
        chs.m_modeParms[PPVI_MODE_VOLTAGE].m_range = PPVI_RANGE_10V;
        chs.m_modeParms[PPVI_MODE_VOLTAGE].m_bandWidth = 5300.0;
        chs.m_modeParms[PPVI_MODE_VOLTAGE].m_maxPulsePeriod = INVALID_FLOAT;
        chs.m_modeParms[PPVI_MODE_CURRENT].m_forceDac = 0.0;
        chs.m_modeParms[PPVI_MODE_CURRENT].m_range = PPVI_RANGE_500UA;
        chs.m_modeParms[PPVI_MODE_CURRENT].m_bandWidth = 5300.0;
        chs.m_modeParms[PPVI_MODE_CURRENT].m_maxPulsePeriod = INVALID_FLOAT;
        chs.m_measureModeIndex  = PPVI_MODE_VOLTAGE;
        chs.m_measureRanges[PPVI_MODE_VOLTAGE] = PPVI_RANGE_10V;
        chs.m_measureRanges[PPVI_MODE_CURRENT] = PPVI_RANGE_500UA;
        chs.m_measureRanges[PPVI_MODE_DIFFERENTIAL] = PPVI_RANGE_10V;
    }
    for (j = 0 ; j <= PPVI_RELAY_CAL_GND ; j++)
        m_altHs.gsRelays[j] = PPVI_RELAY_OPEN;
    m_altHs.gateStatus.triggerMode = PPVI_EDGE;
    m_altHs.gateStatus.syncbusLine = SYNCBUS_LINE_1;
    m_altHs.gateStatus.onTime      = 0.0;
}

void StiPpviShadow::SetTestState (UINT pin, PpviChannelState* testState)
{
    m_testState = testState;
}

StiPpviShadow::StiPpviShadow (const StiPpviShadow& source)
{
    *this = source;
}

StiPpviShadow& StiPpviShadow::operator = (const StiPpviShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiPpviShadow::~StiPpviShadow ()
{
}

PpviHardwareStatus* StiPpviShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiPpviShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == PPVI_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiPpviShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (PpviHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

const PpviChannelState& StiPpviShadow::GetChannel(UINT pin) const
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

PpviChannelState* StiPpviShadow::GetChannelPtr(UINT pin)
{
    PpviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}

const PpviChannelState& StiPpviShadow::GetChannelState(UINT pin)
{
    PpviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return *chs;
}

PpviChannelState* StiPpviShadow::GetChannelStatePtr(UINT pin)
{
    PpviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

void StiPpviShadow::SetRange (UINT pin, PPVI_RANGES range, PPVI_CHANNEL_MODE mode)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_range = range;
    chs->m_mode = mode;
    chs->m_modeIndex = mode;
    if (mode == PPVI_MODE_CURRENT)
    {
        chs->m_modeParms[PPVI_MODE_CURRENT].m_range = range;
        chs->m_currentMeasureRange = range;
    }
    else
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_range = range;
}

BOOL StiPpviShadow::IsStateChanged(UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
{
    BOOL changed = FALSE;
    PpviChannelState* chs = GetChannelPtr(pin);
    if (chs->m_mode      != mode)
        changed = TRUE;
    else
    {
        if (chs->m_range     != fRange)
            changed = TRUE;
		if (bandWidth != PPVI_BAND_NOCHANGE)
	        if (chs->m_bandWidth != bandWidth)
		        changed = TRUE;
        if (chs->m_ampMeterCompensation != ampMeterCompensation)
            changed = TRUE;
    }
    return changed;
}

void StiPpviShadow::SetIClamps (UINT pin, double iClampHi, double iClampLo, PPVI_RANGES iClampRange) 
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_modeParms[PPVI_MODE_VOLTAGE].m_maxPulsePeriod = INVALID_FLOAT;
    if (iClampRange == PPVI_RANGE_500MA)
        if (iClampHi > 50.0 || iClampLo < -50.0)
            chs->m_modeParms[PPVI_MODE_VOLTAGE].m_maxPulsePeriod = 0.1;
    if (iClampRange == PPVI_RANGE_10A)
    {
        double clamp = iClampHi;
        if (- iClampLo > iClampHi)
            clamp = - iClampLo;
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_maxPulsePeriod = MaxPulsePeriod(clamp / 10);
    }
    if (chs->m_mode != PPVI_MODE_CURRENT)
    {
        chs->m_clampHiDac = iClampHi;
        chs->m_clampLoDac = iClampLo;
        chs->m_maxPulsePeriod = chs->m_modeParms[PPVI_MODE_VOLTAGE].m_maxPulsePeriod;
    }
    chs->m_clampIHiDac = iClampHi;
    chs->m_clampILoDac = iClampLo;
    if (iClampRange != PPVI_RANGE_NO_CHANGE)
    {
        if (chs->m_mode != PPVI_MODE_CURRENT)
            chs->m_clampRange  = iClampRange;
        chs->m_iClampRange  = iClampRange;
        chs->m_currentMeasureRange = iClampRange;
    }
}

void StiPpviShadow::SetVClamps (UINT pin, double vClampHi, double vClampLo, PPVI_RANGES vClampRange) 
{
    PpviChannelState* chs = GetChannelPtr(pin);
    if (chs->m_mode == PPVI_MODE_CURRENT)
    {
        chs->m_clampHiDac  = vClampHi;
        chs->m_clampLoDac  = vClampLo;
    }
    chs->m_clampVHiDac = vClampHi;
    chs->m_clampVLoDac = vClampLo;
    if (vClampRange != PPVI_RANGE_NO_CHANGE)
    {
        if (chs->m_mode == PPVI_MODE_CURRENT)
            chs->m_clampRange  = vClampRange;
        chs->m_vClampRange  = vClampRange;
    }
}

double StiPpviShadow::MaxPulsePeriod (double current)
{
    double period = INVALID_FLOAT;
    if (current > 0.25 || current < -0.25)
        period = 0.1;
    if (current > 2.0 || current < -2.0)
        period = 0.05;
    if (current > 3.0 || current < -3.0)
        period = 0.02;
    if (current > 4.0 || current < -4.0)
        period = 0.005;
    if (current > 5.0 || current < -5.0)
        period = 0.002;
    if (current > 6.0 || current < -6.0)
        period = 0.001;
    if (current > 7.0 || current < -7.0)
        period = 0.0008;
    if (current > 8.0 || current < -8.0)
        period = 0.0004;
    if (current > 9.0 || current < -9.0)
        period = 0.0002;
    return period;
}

void StiPpviShadow::SetForce(UINT pin, double force)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_forceDac    = force;
    if (chs->m_mode == PPVI_MODE_CURRENT)
    {
        chs->m_modeParms[PPVI_MODE_CURRENT].m_forceDac = force;
        chs->m_modeParms[PPVI_MODE_CURRENT].m_maxPulsePeriod = MaxPulsePeriod (force);
        chs->m_maxPulsePeriod = chs->m_modeParms[PPVI_MODE_CURRENT].m_maxPulsePeriod;
    }
    else
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_forceDac = force;
}

void StiPpviShadow::SetBandWidth(UINT pin, double bandWidth)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_bandWidth = bandWidth;
    if (chs->m_mode == PPVI_MODE_CURRENT)
        chs->m_modeParms[PPVI_MODE_CURRENT].m_bandWidth = bandWidth;
    else
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_bandWidth = bandWidth;
}

void StiPpviShadow::SetMeasure(UINT pin, double measureValue, PPVI_RANGES range, PPVI_CHANNEL_MODE mode, int average)
{
    PpviChannelState* chs   = GetChannelPtr(pin);
    chs->m_lastMeasure      = measureValue;
    chs->m_lastMeasureRange = range;
    chs->m_lastMeasureMode  = mode;
    chs->m_averageCount     = average;
    chs->m_lastMeasurePeriod = chs->m_measurePeriod;
    chs->m_measureIsSetup   = FALSE;
    if (chs->m_measureMode == PPVI_MODE_CURRENT)
    {
        chs->m_lastCurrentMeasure = measureValue;
        chs->m_lastCurrentMeasureRange = range;
    }
    else
    {
        chs->m_lastVoltageMeasure = measureValue;
        chs->m_lastVoltageMeasureRange = range;
    }
}

void StiPpviShadow::SetMeasureSetup(UINT pin, int measureSamples, double period, PPVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_measureSamples   = measureSamples;
    if (period != INVALID_FLOAT)
        chs->m_measurePeriod = period;
    chs->m_measureSetupMode = mode;
    chs->m_measureSyncbusLine = line;
    chs->m_measureIsSetup   = TRUE;
}

void StiPpviShadow::SetSetMeasure(UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES range)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_measureMode = mode;
    if (mode != PPVI_MODE_CURRENT)
        chs->m_measureRange = range;
}

void StiPpviShadow::SetRelay (UINT pin, PPVI_RELAY_SET set, PPVI_RELAY_COMMAND command)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_relays[set] = command;
}

void StiPpviShadow::SetGSRelay (PPVI_GS_RELAY relay, PPVI_RELAY_COMMAND command)
{
    int i;
    PpviHardwareStatus* hs = GetHs();
    hs->gsRelays[relay] = command;
    if (relay == PPVI_RELAY_CAL_GND)
        for (i = 0 ; i < PPVI_PINS ; i++)
            GetChannelPtr(i)->m_localGroundSense = command;
}

void StiPpviShadow::SetModRelay (UINT pin, PPVI_MOD_RELAY relay, PPVI_RELAY_COMMAND command)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->modulationRelays[relay] = command;
}

void StiPpviShadow::SetConnection (UINT pin, PPVI_CONNECTION_MODE connection, PPVI_SWITCH_MODE switchMode)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_connection = connection;
    chs->m_switchMode = switchMode;
}

void StiPpviShadow::SetSwitchMode (UINT pin, PPVI_SWITCH_MODE switchMode)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_switchMode = switchMode;
}

void StiPpviShadow::SetMeasureSenseConnection (UINT pin, BOOL connected)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_measureSenseConnected = connected;
}

void StiPpviShadow::SetModulation (UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_modulationSource = source;
    chs->m_modulation = mode;
}

void StiPpviShadow::SetGateControl (PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    PpviGateState& hs = GetHs()->gateStatus;
//    chs->gateSource      = source;
    hs.triggerMode = mode;
    hs.syncbusLine = line;
}

void StiPpviShadow::SetGateTime (double onTime)
{
    PpviGateState& hs = GetHs()->gateStatus;
    hs.onTime = onTime;
}

void StiPpviShadow::SetPowerRails (UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_posRail = posRail;
    chs->m_negRail = negRail;
}

void StiPpviShadow::SetAmpMeterComp (UINT pin, BOOL comp)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_ampMeterCompensation = comp;
}

void StiPpviShadow::SetClampAlarms (UINT pin, PPVI_CLAMP_ALARM_STATE alarm)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_clampAlarms    = alarm;
    chs->m_clampAlarmPlus  = FALSE;
    chs->m_clampAlarmMinus = FALSE;
    if (alarm == PPVI_ALARM_POSITIVE || alarm == PPVI_ALARM_BOTH)
        chs->m_clampAlarmPlus = TRUE;
    if (alarm == PPVI_ALARM_NEGATIVE || alarm == PPVI_ALARM_BOTH)
        chs->m_clampAlarmMinus = TRUE;
}

void StiPpviShadow::SetGateAlarms (UINT pin, PPVI_GATE_ALARM_STATE alarm)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_gateAlarms     = alarm;
    chs->m_gateAlarm  = FALSE;
    chs->m_dutyAlarm  = FALSE;
    if (alarm == PPVI_ALARM_GATE || alarm == PPVI_ALARM_GATE_BOTH)
        chs->m_gateAlarm = TRUE;
    if (alarm == PPVI_ALARM_DUTY || alarm == PPVI_ALARM_GATE_BOTH)
        chs->m_dutyAlarm = TRUE;
}

void StiPpviShadow::SetPulseSetup (UINT pin, double pulsePeriod)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_pulsePeriod = pulsePeriod;
}

void StiPpviShadow::SetHighPowerOn (BOOL powerOn)
{
    int i;
    for (i = 0 ; i < PPVI_PINS ; i++)
        GetChannelPtr(i)->m_highPowerOn = powerOn;
}

void StiPpviShadow::SetBoardTemperature (int thermometer, double temperature)
{
    int i;
    for (i = 0 ; i < PPVI_PINS ; i++)
        GetChannelPtr(i)->m_boardTemperature[thermometer] = temperature;
}

void StiPpviShadow::SetFIFOCount (int count)
{   // Count comes from FPGA.
    int i;
    for (i = 0 ; i < PPVI_PINS ; i++)
        GetChannelPtr(i)->m_FIFOCount = count - GetChannelPtr(i)->m_samplesReadFromFIFO;
}

int StiPpviShadow::GetFIFOCount (UINT chan) const  //SPR114552_DROTH
{   // Count comes from FPGA.
    if ( chan >= PPVI_PINS )
    	return -1;
    	
    return GetChannel(chan).m_FIFOCount;	
}

void StiPpviShadow::IncrementSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < PPVI_PINS ; i++)
        GetChannelPtr(i)->m_samplesReadFromFIFO++;
}

void StiPpviShadow::ClearSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < PPVI_PINS ; i++)
        GetChannelPtr(i)->m_samplesReadFromFIFO = 0;
}

void StiPpviShadow::SetGateOffMode (UINT pin, PPVI_GATEOFF_MODE mode)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_gateOffMode = mode;
}

void StiPpviShadow::SetPinNumber (UINT pin, int pinNumber)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_pinNumber = pinNumber;
}

int StiPpviShadow::GetPinNumber (UINT pin) const
{
    return GetChannel(pin).m_pinNumber;
}

PPVI_RANGES StiPpviShadow::GetMeasureRange (UINT pin) const 
{
    return GetChannel(pin).m_measureRange;
}

PPVI_CHANNEL_MODE StiPpviShadow::GetMeasureMode (UINT pin) const 
{
    return GetChannel(pin).m_measureMode;
}

BOOL StiPpviShadow::IsAnyMeasureSetupOnBoard () const
{
    int i;
    BOOL setup = FALSE;
    for (i = 0 ; i < PPVI_PINS ; i++)
        setup |= GetChannel(i).m_measureIsSetup;
    return setup;
}

BOOL StiPpviShadow::IsMeasureSetup (UINT pin) const
{
    return GetChannel(pin).m_measureIsSetup;
}

PPVI_RANGES StiPpviShadow::GetIClampRange (UINT pin) const 
{
    return GetChannel(pin).m_iClampRange;
}

PPVI_RANGES StiPpviShadow::GetVClampRange (UINT pin) const 
{
    return GetChannel(pin).m_vClampRange;
}

double StiPpviShadow::GetLastVoltageMeasure (UINT pin) const
{
    return GetChannel(pin).m_lastVoltageMeasure;
}

double StiPpviShadow::GetForce (UINT pin) const
{
    return GetChannel(pin).m_forceDac;
}

PPVI_RANGES StiPpviShadow::GetRange (UINT pin) const 
{
    return GetChannel(pin).m_range;
}

PPVI_CHANNEL_MODE StiPpviShadow::GetMode (UINT pin) const 
{
    return GetChannel(pin).m_mode;
}

PPVI_SWITCH_MODE StiPpviShadow::GetSwitchMode (UINT pin) const
{
    return GetChannel(pin).m_switchMode;
}

PPVI_GATEOFF_MODE StiPpviShadow::GetGateOffMode (UINT pin) const
{
    return GetChannel(pin).m_gateOffMode;
}

PPVI_POWER_RAIL StiPpviShadow::GetPowerRail(UINT pin, BOOL pos) const
{
    if (pos)
        return GetChannel(pin).m_posRail;
    else
        return GetChannel(pin).m_negRail;
}

double StiPpviShadow::GetBandWidth(UINT pin) const
{
    return GetChannel(pin).m_bandWidth;
}

double StiPpviShadow::GetVClampHi(UINT pin) const
{
    return GetChannel(pin).m_clampVHiDac;
}

double StiPpviShadow::GetVClampLo(UINT pin) const
{
    return GetChannel(pin).m_clampVLoDac;
}

double StiPpviShadow::GetIClampHi(UINT pin) const
{
    return GetChannel(pin).m_clampIHiDac;
}

double StiPpviShadow::GetIClampLo(UINT pin) const
{
    return GetChannel(pin).m_clampILoDac;
}

int StiPpviShadow::GetMeasureSamples (UINT pin) const 
{
    return GetChannel(pin).m_measureSamples;
}

BOOL StiPpviShadow::GetGated (UINT pin) const 
{
    return GetChannel(pin).m_gated;
}

void StiPpviShadow::SetGated (UINT pin, BOOL in) 
{    
    PpviChannelState* chs = GetChannelPtr(pin);
    chs->m_gated = in;
    if (! in)
        chs->m_gateCommand = PPVI_GATE_COMMAND_ON;
    else
        if (chs->m_gateOffMode == PPVI_GATEOFF_LOW_Z)
            chs->m_gateCommand = PPVI_GATE_COMMAND_OFF_LOW_Z;
        else
            chs->m_gateCommand = PPVI_GATE_COMMAND_OFF_HIGH_Z;
}

void StiPpviShadow::SwitchModeIndex(UINT pin)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    if (chs->m_mode != chs->m_modeIndex)
    {
        chs->m_forceDac   = chs->m_modeParms[chs->m_mode].m_forceDac;
        chs->m_range      = chs->m_modeParms[chs->m_mode].m_range;
        chs->m_bandWidth  = chs->m_modeParms[chs->m_mode].m_bandWidth;
        chs->m_maxPulsePeriod = chs->m_modeParms[chs->m_mode].m_maxPulsePeriod;
        chs->m_modeIndex  = chs->m_mode;
        if (chs->m_mode == PPVI_MODE_CURRENT)
        {
            chs->m_clampHiDac = chs->m_clampVHiDac;
            chs->m_clampLoDac = chs->m_clampVLoDac;
            chs->m_clampRange = chs->m_vClampRange;
        }
        else
        {
            chs->m_clampHiDac = chs->m_clampIHiDac;
            chs->m_clampLoDac = chs->m_clampILoDac;
            chs->m_clampRange = chs->m_iClampRange;
        }
    }
}

void StiPpviShadow::SwitchMeasureModeIndex(UINT pin)
{
    PpviChannelState* chs = GetChannelPtr(pin);
    if (chs->m_measureMode != chs->m_measureModeIndex)
    {
//        chs->m_measureRanges[chs->measureModeIndex] = chs->measureRange;
//        chs->m_measureRange = chs->measureRanges[chs->measureMode];
        chs->m_measureModeIndex  = chs->m_measureMode;
    }
}

//---------------------------------------------------------------------------

StiPpviCalibration::StiPpviCalibration ()
{
	int i,j;
    SetAnalogSpareDac (0x8000);
    for (i = 0 ; i < PPVI_PINS ; i++)
    {
        SetCMRDac (i, 0x8000);
        for (j = 0 ; j < PPVI_RANGE_MAX ; j++)
        {
            SetForceGain     (i, j, 1.0);
            SetForceOffset   (i, j, 0.0);
            SetMeasureGain   (i, j, 1.0);
            SetMeasureOffset (i, j, 0.0);
            SetVMeterGain    (i, j, 1.0);
            SetVMeterOffset  (i, j, 0.0);
            SetLowZOffset    (i, j, 0x8000);
            SetHighZOffset   (i, j, 0x8000);
        }
        for (j = 0 ; j < PPVI_PINS ; j++)
        {
            SetAnalogCMRDac (i, j, 0x8000);
            SetVMeterCMRDac (i, j, 0x8000);
        }
     }
}

StiPpviCalibration::StiPpviCalibration (const StiPpviCalibration& source)
{
    *this = source;
}

StiPpviCalibration& StiPpviCalibration::operator = (const StiPpviCalibration& source)
{
	int i,j;
    SetAnalogSpareDac (source.GetAnalogSpareDac ());
    for (i = 0 ; i < PPVI_PINS ; i++)
    {
        SetCMRDac (i, source.GetCMRDac (i));
        for (j = 0 ; j < PPVI_RANGE_MAX ; j++)
        {
            SetForceGain     (i, j, source.GetForceGain    (i, j));
            SetForceOffset   (i, j, source.GetForceOffset  (i, j));
            SetMeasureGain   (i, j, source.GetMeasureGain  (i, j));
            SetMeasureOffset (i, j, source.GetMeasureOffset(i, j));
            SetVMeterGain    (i, j, source.GetVMeterGain   (i, j));
            SetVMeterOffset  (i, j, source.GetVMeterOffset (i, j));
        }
        for (j = 0 ; j < PPVI_PINS ; j++)
        {
            SetAnalogCMRDac (i, j, source.GetAnalogCMRDac (i, j));
            SetVMeterCMRDac (i, j, source.GetVMeterCMRDac (i, j));
        }
    }
    return *this;
}

StiPpviCalibration::~StiPpviCalibration ()
{
}

//IMPLEMENT_SERIAL (StiPpviCalibration, CObject, 0x0001)
void StiPpviCalibration::Serialize(CArchive& ar)
{
	int i,j;
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + PPVI_BOARD_VERSION;
        ar << GetAnalogSpareDac();
        for (i = 0 ; i < PPVI_PINS ; i++)
        {
            ar << GetCMRDac (i);
            for (j = 0 ; j < PPVI_RANGE_MAX ; j++)
            {
                ar << GetForceGain    (i, j);
                ar << GetForceOffset  (i, j);
                ar << GetMeasureGain  (i, j);
                ar << GetMeasureOffset(i, j);
                ar << GetVMeterGain   (i, j);
                ar << GetVMeterOffset (i, j);
                ar << GetLowZOffset   (i, j);
                ar << GetHighZOffset  (i, j);
            }
        }
        for (i = 0 ; i < PPVI_PINS ; i++)
		    for (j = 0 ; j < PPVI_PINS ; j++)
                ar << GetAnalogCMRDac(i, j);
        for (i = 0 ; i < PPVI_PINS ; i++)
		    for (j = 0 ; j < PPVI_PINS ; j++)
                ar << GetVMeterCMRDac(i, j);
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > PPVI_BOARD_VERSION)
            MakeFileError ("Ppvi Board Calibration", OEMTESTER_VERSION + PPVI_BOARD_VERSION, version); 
        ar >> m_analogSpareDac;
        for (i = 0 ; i < PPVI_PINS ; i++)
        {
            ar >> m_cmrDac [i];
            for (j = 0 ; j < PPVI_RANGE_MAX ; j++)
            {
                ar >> m_forceSet  [i][j].gain  ;
                ar >> m_forceSet  [i][j].offset;
                ar >> m_measureSet[i][j].gain  ;
                ar >> m_measureSet[i][j].offset;
                ar >> m_vMeterSet [i][j].gain  ;
                ar >> m_vMeterSet [i][j].offset;
                ar >> m_lowZOffsetDac [i][j];
                ar >> m_highZOffsetDac[i][j];
            }
        }
        for (i = 0 ; i < PPVI_PINS ; i++)
		    for (j = 0 ; j < PPVI_PINS ; j++)
                ar >> m_analogCmrDac[i][j];
        for (i = 0 ; i < PPVI_PINS ; i++)
		    for (j = 0 ; j < PPVI_PINS ; j++)
                ar >> m_vMeterCmrDac[i][j];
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
    "10A",
    "500mA",
    "50mA",
    "5mA",
    "500uA",
    "50uA",
    "5uA"
};

int StiPpviCalibration::StringToRangeEnum (const char * string)
{
//------------------------------------------------------------------------------
// Search the string table for the given range string.
//------------------------------------------------------------------------------
    int i = 0;
	while (i < PPVI_RANGE_MAX)
	{
        if (strcmp(rangeStrings[i], string) == 0)
            return i;
		i++;
	}
    return -1;
}

void StiPpviCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i;
    sprintf (tmp, "Analog Spare Dac 0x%04x\n", GetAnalogSpareDac());
    outFile.WriteString(tmp);
    outFile.WriteString("\n");
    for (i = 0 ; i < PPVI_PINS ; i++)
    {
        sprintf (tmp, "CMRDac channel %d 0x%04x\n", i + 1, GetCMRDac(i));
		outFile.WriteString(tmp);
    }
    outFile.WriteString("\n");
	outFile.WriteString("Chan\tRange\t      Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset\n");
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (int j = 0 ; j < PPVI_RANGE_MAX ; j++)
		{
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
    outFile.WriteString("\n");
	outFile.WriteString("Chan\tRange\t     VMeter Gain\t   VMeter Offset\n");
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (int j = 0 ; j <= PPVI_RANGE_2P5V ; j++)
		{
			sprintf (tmp, "% 2d\t%s\t%16.8lf\t%16.10lf\n",
					i+1,
					rangeStrings    [j],
					GetVMeterGain  (i, j),
					GetVMeterOffset(i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}

	outFile.WriteString("Chan\tRange\t\tLow Z Offset\tHigh Z Offset\t\n");
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (int j = PPVI_RANGE_10A ; j < PPVI_RANGE_MAX ; j++)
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
    
    sprintf (tmp, "\t1\t2\n");
    outFile.WriteString(tmp);
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
        sprintf (tmp, "%d", i + 1);
        outFile.WriteString(tmp);
		for (int j = 0 ; j < PPVI_PINS ; j++)
		{
            sprintf (tmp, "\t0x%04x", GetAnalogCMRDac(i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}
    outFile.WriteString("\n");
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
        sprintf (tmp, "VC%d", i + 1);
        outFile.WriteString(tmp);
		for (int j = 0 ; j < PPVI_PINS ; j++)
		{
            sprintf (tmp, "\t0x%04x", GetVMeterCMRDac(i, j));
			outFile.WriteString(tmp);
		}
		outFile.WriteString("\n");
	}
    outFile.WriteString("\n");
}

int StiPpviCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
    char rangeString[64];
    char s1[64], s2[64], s3[64];
	int ri=0,rj=0;
	double rForceGain=0,rForceOffset=0,rMeasureGain=0,rMeasureOffset=0;
    int cmr, i, j;
    int dacv[PPVI_PINS];

	inFile.ReadString(tmp, 512);
	if (sscanf(tmp,"%63s %63s %63s 0x%04d",s1, s2, s3, &cmr)!=4)
        return 1;
    SetAnalogSpareDac(cmr);
    inFile.ReadString(tmp, 512);

    for (i = 0 ; i < PPVI_PINS ; i++)
    {
	    inFile.ReadString(tmp, 512);
		if (sscanf(tmp,"%63s %63s %d 0x%04d",s1, s2, &ri, &cmr)!=4)
            return 1;
        if ((i+1)!=ri) return 1;
        SetCMRDac(i, cmr);
    }
	inFile.ReadString(tmp, 512);

	inFile.ReadString(tmp, 512);     // Skip column heading.
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (j = 0;  j < PPVI_RANGE_MAX;  j++ )
        {
			inFile.ReadString(tmp, 512);
			if (sscanf(tmp," %d %63s %lf %lf %lf %lf",&ri,rangeString,&rForceGain,&rForceOffset,&rMeasureGain,&rMeasureOffset)!=6)
			    return 1;
            rj = StringToRangeEnum(rangeString);
            if (((i+1)!=ri) || (j!=rj)) return 1;
			SetForceGain(i, j, rForceGain);
			SetForceOffset  (i, j, rForceOffset);
			SetMeasureGain  (i, j, rMeasureGain);
			SetMeasureOffset(i, j, rMeasureOffset);		
		}

	    inFile.ReadString(tmp, 512);	  
	}
	inFile.ReadString(tmp, 512);

	inFile.ReadString(tmp, 512);     // Skip column heading.
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (j = 0 ; j <= PPVI_RANGE_2P5V ; j++)
        {
			inFile.ReadString(tmp, 512);
			if (sscanf(tmp," %d %63s %lf %lf",&ri,rangeString,&rMeasureGain,&rMeasureOffset)!=4)
			    return 1;
            rj = StringToRangeEnum(rangeString);
            if (((i+1)!=ri) || (j!=rj)) return 1;
			SetVMeterGain  (i, j, rMeasureGain);
			SetVMeterOffset(i, j, rMeasureOffset);		
		}

	    inFile.ReadString(tmp, 512);	  
	}

    inFile.ReadString(tmp, 512);	  
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
		for (j = PPVI_RANGE_10A ; j < PPVI_RANGE_MAX ; j++)
		{
            inFile.ReadString(tmp, 512);	  
	        if (sscanf(tmp,"%d %63s 0x%04d 0x%04d", &ri, rangeString, &dacv[0], &dacv[1])!=4)
                return 1;
            SetLowZOffset  (i, j, dacv[0]);
            SetHighZOffset (i, j, dacv[1]);
		}
        inFile.ReadString(tmp, 512);	  
	}
    
    inFile.ReadString(tmp, 512);	  
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
        inFile.ReadString(tmp, 512);	  
	    if (sscanf(tmp,"%d 0x%04d 0x%04d", &ri, &dacv[0], &dacv[1])!=3)
            return 1;
		for (j = 0 ; j < PPVI_PINS ; j++)
            SetAnalogCMRDac(i, j, dacv[j]);
	}

    inFile.ReadString(tmp, 512);	  
    for (i = 0 ; i < PPVI_PINS ; i++)
	{
        inFile.ReadString(tmp, 512);	  
	    if (sscanf(tmp,"%63s 0x%04d 0x%04d", rangeString, &dacv[0], &dacv[1])!=3)
            return 1;
		for (j = 0 ; j < PPVI_PINS ; j++)
            SetVMeterCMRDac(i, j, dacv[j]);
	}
    return 0;
}

//---------------------------------------------------------------------------

StiPpviBoard::StiPpviBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
    ResetMeasureTags();
    ResetFifoQueue  ();
    memset (m_measureTags, 0xFF, sizeof(m_measureTags));
    memset (m_fifoQueue,   0xFF, sizeof(m_fifoQueue));
    ResetRegisterShadow  ();
}

StiPpviBoard::StiPpviBoard (const StiPpviBoard& source)
{
    *this = source;
}

StiPpviBoard& StiPpviBoard::operator = (const StiPpviBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

StiPpviBoard::~StiPpviBoard ()
{
}

void StiPpviBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiPpviBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiPpviBoard, CObject, 0x0001)
void StiPpviBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + PPVI_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > PPVI_BOARD_VERSION)
            MakeFileError ("Ppvi Board", OEMTESTER_VERSION + PPVI_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiPpviBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiPpviBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiPpviBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiPpviBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

PPVI_RANGES StiPpviBoard::RangeFromString (const char* rangeString)
{
    return (PPVI_RANGES) StiPpviCalibration::StringToRangeEnum(rangeString);
}

BOOL StiPpviBoard::AddMeasureTag (UINT sequenceTag)
{   // Translate sequence tag to PPVI tag.
//---------------------------------------------------------------------------
// Sequencer Measure Tag Format:  ssssssss XXDPMMMR RRRRSSSS SSSSSSSS
// s = slot, X = spare, P = pin, D = diff pin, M = measure mode, R = measure range, S = sample count.
//---------------------------------------------------------------------------
    UINT pinDiff = (sequenceTag & 0x00200000) >> 21;
    UINT pin = (sequenceTag & 0x00100000) >> 20;
    PPVI_CHANNEL_MODE mode = (PPVI_CHANNEL_MODE) ((sequenceTag & 0x000E0000) >> 17);
    PPVI_RANGES range = (PPVI_RANGES) ((sequenceTag & 0x0001F000) >> 12);
    return AddMeasureTag(pin, pinDiff, mode, range, sequenceTag & 0x00000FFF);
}

UINT StiPpviBoard::AddToMeasurePointer (UINT pointer, UINT increment)
{
    pointer += increment;
    if (pointer >= PPVI_FIFO_SIZE)
        pointer -= PPVI_FIFO_SIZE;
    return pointer;
}

BOOL StiPpviBoard::AddMeasureTag (UINT pin, UINT pinDiff, PPVI_CHANNEL_MODE mode, PPVI_RANGES range, int samples)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XXXDXXXP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    PPVI_MEASURE_TAG tag;
    tag = (pinDiff << 12) + (pin << 8) + (mode << 5) + range;
    for (int i = 0 ; i < samples ; i++)
        if (m_setupSampleCount < PPVI_FIFO_SIZE)
        {
            m_measureTags[m_measureEnd] = tag;
            m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
            m_setupSampleCount++;
        }
    return TRUE;
}

void StiPpviBoard::DuplicateMeasureTag ()
{
    if (m_setupSampleCount < PPVI_FIFO_SIZE)
    {
        m_measureTags[m_measureEnd] = m_measureTags[m_measureEnd - 1];
        m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
        m_setupSampleCount++;
    }
}

void StiPpviBoard::ResetMeasureTags ()
{
    m_measureStart      = 0;
    m_measureEnd        = 0;
    m_setupSampleCount  = 0;
}

PPVI_MEASURE_TAG StiPpviBoard::GetNextMeasureTag ()
{
    PPVI_MEASURE_TAG tag = PPVI_INVALID_MEASURE_TAG;
    if (m_setupSampleCount > 0)
    {
        tag = m_measureTags[m_measureStart];
        m_measureTags[m_measureStart] = PPVI_INVALID_MEASURE_TAG;
        m_measureStart = AddToMeasurePointer (m_measureStart, 1);
        m_setupSampleCount--;
    }
    return tag;
}

void StiPpviBoard::ResetFifoQueue ()
{
    m_fifoStart = 0;
    m_fifoEnd   = 0;
    m_fifoCount = 0;
}

BOOL StiPpviBoard::SaveFifoValue (STEPREG value)
{
//---------------------------------------------------------------------------
// 
//---------------------------------------------------------------------------
    if (m_fifoCount < PPVI_FIFO_SIZE)
    {
        m_fifoQueue [m_fifoEnd] = value;
        m_fifoEnd = AddToMeasurePointer (m_fifoEnd, 1);
        m_fifoCount++;
    }
    return TRUE;
}

STEPREG StiPpviBoard::GetNextFifoValue ()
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
    0xFF3000FC, 0xC2F8FFFE, 0xFFFCFCFE, 0xFFFFFFFC, 0xFCFCFFF0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiPpviBoard::IsRegisterIllegal (UINT regAddress)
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
    0xFF3026FF, 0xC2FCFFFE, 0xFFFFFFFF, 0xFFFFFFFC, 0xFCFCFFF0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiPpviBoard::IsRegisterNoShadow (UINT regAddress)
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
    0x00000000, 0x30000001, 0x00000000, 0x00000000, 0x03030000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiPpviBoard::IsRegisterMustShadow (UINT regAddress)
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
    0x0111,     //   0 0X0000   S   BOARD_ID
    0x0A00,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   N
    0x0000,     //   3 0X0003   N
    0x0000,     //   4 0X0004   N
    0x0000,     //   5 0X0005   N
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   R/W PPVI_SYNCBUS_CONTROL
    0x2009,     //   9 0X0009   S   PPVI_CONTROL_STATUS
    0x0000,     //  10 0X000A   S   CLAMP_ALARM_REGISTER
    0x0000,     //  11 0X000B   R/W AVERAGE_DELAY
    0x0000,     //  12 0X000C   R/W AVERAGE_NUMBER
    0x0000,     //  13 0X000D   S   SAMPLE_COUNT
    0x0000,     //  14 0X000E   R/W MUX_CONTROL_REGISTER1
    0x0000,     //  15 0X000F   R/W MUX_CONTROL_REGISTER2
    0x0000,     //  16 0X0010   R/W RANGE_BASE
    0x0000,     //  17 0X0011   R/W
    0x0000,     //  18 0X0012   R/W POWER_CONFIG_BASE
    0x0000,     //  19 0X0013   R/W
    0x0000,     //  20 0X0014   N  
    0x0000,     //  21 0X0015   N  
    0x0000,     //  22 0X0016   R/W BANDWIDTH_BASE
    0x0000,     //  23 0X0017   R/W
    0x0000,     //  24 0X0018   N   
    0x0000,     //  25 0X0019   N  
    0x0000,     //  26 0X001A   N
    0x0000,     //  27 0X001B   N
    0x0000,     //  28 0X001C   N
    0x0000,     //  29 0X001D   N
    0x0000,     //  30 0X001E   N
    0x0000,     //  31 0X001F   N
    0x0000,     //  32 0X0020   W   CLAMP_DAC     
    0x0000,     //  33 0X0021   N
    0x0000,     //  34 0X0022   N
    0x0000,     //  35 0X0023   N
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
    0x0000,     //  50 0X0032   S   POWER_TEMP_FLAG
    0x0000,     //  51 0X0033   N
    0x0000,     //  52 0X0034   N
    0x0000,     //  53 0X0035   N
    0x0000,     //  54 0X0036   N
    0x0000,     //  55 0X0037   N
    0x0000,     //  56 0X0038   R/W GATE_CONTROL
    0x0000,     //  57 0X0039   N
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
    0x0000,     //  74 0X004A   N
    0x0000,     //  75 0X004B   N
    0x0000,     //  76 0X004C   N
    0x0000,     //  77 0X004D   N
    0x0000,     //  78 0X004E   N
    0x0000,     //  79 0X004F   N
    0x0000,     //  80 0X0050   M   PP_DATAFIFO
    0xFFE4,     //  81 0X0051   S   PP_ADC_DIAGNOSTICS
    0xFFEF,     //  82 0X0052   N
    0xFFEF,     //  83 0X0053   N
    0xFFEF,     //  84 0X0054   N
    0xFFEF,     //  85 0X0055   N
    0xFFEF,     //  86 0X0056   N
    0xFFEF,     //  87 0X0057   N
    0xFFEF,     //  88 0X0058   N
    0xFFEF,     //  89 0X0059   N
    0xFFEF,     //  90 0X005A   N
    0xFFEF,     //  91 0X005B   N
    0xFFEF,     //  92 0X005C   N
    0xFFEF,     //  93 0X005D   N
    0xFFEF,     //  94 0X005E   N
    0xFFEF,     //  95 0X005F   N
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
    0x8000,     // 132 0X0084   N
    0x8000,     // 133 0X0085   N
    0x8000,     // 134 0X0086   N
    0x8000,     // 135 0X0087   N
    0x8000,     // 136 0X0088   N
    0x8000,     // 137 0X0089   N
    0x8000,     // 138 0X008A   N
    0x8000,     // 139 0X008B   N
    0x8000,     // 140 0X008C   N
    0x8000,     // 141 0X008D   N
    0x8000,     // 142 0X008E   N
    0x8000,     // 143 0X008F   N
    0x8000,     // 144 0X0090   W   CMR_DAC_BASE
    0x8000,     // 145 0X0091   W
    0x8000,     // 146 0X0092   N
    0x8000,     // 147 0X0093   N
    0x8000,     // 148 0X0094   N
    0x8000,     // 149 0X0095   N
    0x8000,     // 150 0X0096   N
    0x8000,     // 151 0X0097   N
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
    0x8000,     // 177 0X00B1   N
    0x8000,     // 178 0X00B2   N
    0x8000,     // 179 0X00B3   N
    0x8000,     // 180 0X00B4   N
    0x8000,     // 181 0X00B5   N
    0x8000,     // 182 0X00B6   N
    0x8000,     // 183 0X00B7   N
    0x8000,     // 184 0X00B8   N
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
    0x8000,     // 256 0X0100   N
    0x8000,     // 257 0X0101   N
    0x8000,     // 258 0X0102   N
    0x8000,     // 259 0X0103   N
    0x8000,     // 260 0X0104   N
    0x8000,     // 261 0X0105   N
    0x8000,     // 262 0X0106   N
    0x8000,     // 263 0X0107   N
    0x8000,     // 264 0X0108   N
    0x8000,     // 265 0X0109   N
    0x8000,     // 266 0X010A   N
    0x8000,     // 267 0X010B   N
    0x8000,     // 268 0X010C   N
    0x8000,     // 269 0X010D   N
    0x8000,     // 270 0X010E   N
    0x8000,     // 271 0X010F   N
    0x8000,     // 272 0X0110   N
    0x8000,     // 273 0X0111   N
    0x8000,     // 274 0X0112   N
    0x8000,     // 275 0X0113   N
    0x8000,     // 276 0X0114   N
    0x8000,     // 277 0X0115   N
    0x8000,     // 278 0X0116   N
    0x8000,     // 279 0X0117   N
    0x8000,     // 280 0X0118   N
    0x8000,     // 281 0X0119   N
    0x8000,     // 282 0X011A   N
    0x8000,     // 283 0X011B   N
    0x8000,     // 284 0X011C   N
    0x8000,     // 285 0X011D   N
    0x8000,     // 286 0X011E   N
    0x8000,     // 287 0X011F   N
    0x8000,     // 288 0X0120   N
    0x8000,     // 289 0X0121   N
    0x8000,     // 290 0X0122   N
    0x8000,     // 291 0X0123   N
    0x8000,     // 292 0X0124   N
    0x8000,     // 293 0X0125   N
    0x8000,     // 294 0X0126   N
    0x8000,     // 295 0X0127   N
    0x8000,     // 296 0X0128   N
    0x8000,     // 297 0X0129   N
    0x8000,     // 298 0X012A   N
    0x8000,     // 299 0X012B   N
    0x8000,     // 300 0X012C   N
    0x8000,     // 301 0X012D   N
    0x8000,     // 302 0X012E   N
    0x8000,     // 303 0X012F   N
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

void StiPpviBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
