//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Hcovi board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "HcoviBoard.h"

#define HCOVI_BOARD_VERSION 1

StiHcoviShadow::StiHcoviShadow ()
{
    int i, j;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = HCOVI_HS_KEY;
    for (i = 0 ; i < HCOVI_PINS ; i++)
    {
        HcoviChannelState& chs  = m_altHs.channelStatus[i];
        chs.forceDac		    =  0.0;
        chs.clampHiDac	        =  0.1;
        chs.clampLoDac	        = -0.1;
        chs.clampHiDacParallel  =  0.1;
        chs.clampLoDacParallel  = -0.1;
        chs.measurePeriod       = SAMPLE_PERIOD_MINIMUM;
        chs.lastMeasurePeriod   = SAMPLE_PERIOD_MINIMUM;
        chs.forceDacParallel    = 0.0;
        chs.averageCount        = 1;
        chs.measureSamples      = 1;
        chs.lastMeasure         = INVALID_FLOAT;
        chs.lastCurrentMeasure  = INVALID_FLOAT;
        chs.lastVoltageMeasure  = INVALID_FLOAT;
        chs.voltageMeasureRange = HCOVI_RANGE_8V;
        chs.currentMeasureRange = HCOVI_RANGE_1A;
        chs.lastVoltageMeasureRange = HCOVI_RANGE_8V;
        chs.lastCurrentMeasureRange = HCOVI_RANGE_1A;
        chs.lastMeasureRange    = HCOVI_RANGE_8V;
        chs.measureMode	        = HCOVI_MODE_VOLTAGE;
        chs.lastMeasureMode     = HCOVI_MODE_VOLTAGE;
        chs.range		        = HCOVI_RANGE_8V;
        chs.clampRange          = HCOVI_RANGE_1A;
        chs.mode			    = HCOVI_MODE_VOLTAGE;
        chs.compensationGain1   = HCOVI_COMP_GAIN1_X0;
        chs.compensationGain2   = HCOVI_COMP_GAIN2_X1P5;
        chs.compensationTime    = HCOVI_COMP_TIME_5000US;
        chs.compensationDCTest  = HCOVI_COMP_DCTEST_OFF;
        chs.compensationCap     = INVALID_FLOAT;
        chs.compensationCapGain = INVALID_FLOAT;
        chs.compensationCapTime = INVALID_FLOAT;
        chs.safeSettingsActive  = FALSE;
        chs.deviantCompensation.capacitance = INVALID_FLOAT;
        chs.deviantCompensation.gain        = INVALID_FLOAT;
        chs.deviantCompensation.time        = INVALID_FLOAT;
        chs.deviantCompensation.range       = HCOVI_RANGE_500UA;
        chs.deviantCompensation.traceActive = FALSE;
        chs.connection	        = HCOVI_DISCONNECTED;
        chs.analogConnection    = HCOVI_DISCONNECTED;
        chs.switchMode          = HCOVI_GATE_SWITCH;
        chs.measureSenseConnected = FALSE;
        chs.measureSetupMode    = HCOVI_INTERNAL;
        chs.measureIsSetup      = FALSE;
        chs.measureSyncbusLine  = SYNCBUS_LINE_1;
        chs.clampAlarms         = HCOVI_ALARM_NONE;
        chs.clampAlarmPlus      = FALSE;
        chs.clampAlarmMinus     = FALSE;
        chs.temperatureAlarm    = FALSE;
        chs.boardTemperature    = 0.0;
        chs.FIFOCount           = 0;
        chs.samplesReadFromFIFO = 0;
        chs.gated		        = TRUE;
        chs.externalSlave       = FALSE;
        chs.parallelState       = HCOVI_INDEPENDENT;
        chs.paralleledWithThisMaster = 1;
        memset (chs.masterPinName, 0, HCOVI_PIN_NAME_LENGTH);
        for (j = 0 ; j < HCOVI_RELAY_OUTPUT; j++)
            chs.relays[j] = HCOVI_RELAY_OPEN;
        chs.relays[HCOVI_RELAY_DIFF] = HCOVI_RELAY_CLOSE;
        for (j = 0 ; j < HCOVI_PINS; j++)
            chs.internalSlaves[j] = FALSE;
        chs.modeIndex           = HCOVI_MODE_VOLTAGE;
        chs.measureModeIndex    = HCOVI_MODE_VOLTAGE;
        chs.modeParms[HCOVI_MODE_VOLTAGE].forceDac = 0.0;
        chs.modeParms[HCOVI_MODE_VOLTAGE].clampHiDac = 0.1;
        chs.modeParms[HCOVI_MODE_VOLTAGE].clampLoDac = -0.1;
        chs.modeParms[HCOVI_MODE_VOLTAGE].range = HCOVI_RANGE_8V;
        chs.modeParms[HCOVI_MODE_VOLTAGE].clampRange = HCOVI_RANGE_1A;
        chs.modeParms[HCOVI_MODE_VOLTAGE].paralleledWithThisMaster = 1;
        chs.modeParms[HCOVI_MODE_CURRENT].forceDac = 0.0;
        chs.modeParms[HCOVI_MODE_CURRENT].clampHiDac = 0.8;
        chs.modeParms[HCOVI_MODE_CURRENT].clampLoDac = -0.8;
        chs.modeParms[HCOVI_MODE_CURRENT].range = HCOVI_RANGE_500UA;
        chs.modeParms[HCOVI_MODE_CURRENT].clampRange = HCOVI_RANGE_8V;
        chs.modeParms[HCOVI_MODE_CURRENT].paralleledWithThisMaster = 1;
        chs.measureRanges[HCOVI_MODE_VOLTAGE] = HCOVI_RANGE_8V;
        chs.measureRanges[HCOVI_MODE_CURRENT] = HCOVI_RANGE_1A;
        chs.measureRanges[HCOVI_MODE_DIFFERENTIAL] = HCOVI_RANGE_1V;
        chs.localGroundSense = HCOVI_RELAY_OPEN;
        chs.pinNumber       = 0;
        chs.analogForceLine = 0;
        chs.analogSenseLine = 0;
        if (i == 0)
        {
            chs.analogForceLine = 1;
            chs.analogSenseLine = 2;
        }
        if (i == 1)
        {
            chs.analogForceLine = 3;
            chs.analogSenseLine = 4;
        }
    }
    for (j = 0 ; j <= HCOVI_RELAY_ABUS4 ; j++)
        m_altHs.abRelays[j] = HCOVI_RELAY_OPEN;
    for (j = 0 ; j <= HCOVI_RELAY_CAL_GND ; j++)
        m_altHs.gsRelays[j] = HCOVI_RELAY_OPEN;
    m_altHs.masterBus = HCOVI_PARALLEL_DISC;
    m_altHs.slaveBus  = HCOVI_PARALLEL_DISC;
}

StiHcoviShadow::StiHcoviShadow (const StiHcoviShadow& source)
{
    *this = source;
}

StiHcoviShadow& StiHcoviShadow::operator = (const StiHcoviShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiHcoviShadow::~StiHcoviShadow ()
{
}

void StiHcoviShadow::SetTestState (UINT pin, HcoviChannelState* testState)
{
    m_testState = testState;
}

HcoviHardwareStatus* StiHcoviShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiHcoviShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == HCOVI_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiHcoviShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (HcoviHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

const HcoviChannelState& StiHcoviShadow::GetChannel(UINT pin) const
{
    if (m_hs)
    {
        if (m_testState /*&& pin == m_testPin*/)
		{
            return *m_testState;
		}
        else
		{
            return m_hs->channelStatus[pin];
		}
    }
    else 
	{
        return m_altHs.channelStatus[pin];
	}
}

HcoviChannelState* StiHcoviShadow::GetChannelPtr(UINT pin)
{
    HcoviChannelState* chs = &m_altHs.channelStatus[pin];

    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}


HcoviChannelState* StiHcoviShadow::GetChannelStatePtr(UINT pin)
{
    HcoviChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

BOOL StiHcoviShadow::GetParallelChannelList(UINT pin, HcoviParallelList& list)
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        list.pins[i] = 0xFFFFFFFF;
    list.count = 0;
    list.pins[list.count] = pin;    // Master channel always in index 0.
    list.count++;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        if (GetChannel(pin).internalSlaves[i])
        {
            list.pins[list.count] = i;
            list.count++;
        }
    return list.count != 0;
}
BOOL StiHcoviShadow::GetBase1ParallelChannelList(UINT pin, HcoviParallelList& list)
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        list.pins[i] = 0xFFFFFFFF;
    list.count = 0;
    list.pins[list.count] = pin;    // Master channel always in index 0.
    list.count++;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        if (GetChannel(pin-1).internalSlaves[i])
        {
            list.pins[list.count] = i+1;
            list.count++;
        }
    return list.count != 0;
}
void StiHcoviShadow::SetRange (UINT pin, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->range = range;
    chs->mode = mode;
    chs->modeIndex = mode;
    chs->modeParms[HCOVI_MODE_VOLTAGE].paralleledWithThisMaster = 1;
    chs->modeParms[HCOVI_MODE_CURRENT].paralleledWithThisMaster = 1;
    if (mode == HCOVI_MODE_CURRENT)    // Remove this when SetMeasure activated.
    {
        chs->modeParms[HCOVI_MODE_CURRENT].range = range;
        chs->modeParms[HCOVI_MODE_CURRENT].paralleledWithThisMaster = chs->paralleledWithThisMaster;
    }
    else
    {
        chs->modeParms[HCOVI_MODE_VOLTAGE].range = range;
        chs->modeParms[HCOVI_MODE_VOLTAGE].paralleledWithThisMaster = chs->paralleledWithThisMaster;
    }
}

void StiHcoviShadow::SetParallel (UINT masterPin, UINT slavePin, BOOL parallel, const char* masterPinName)
{
    int i;
    HcoviChannelState* mchs = GetChannelPtr(masterPin);
    HcoviChannelState* schs = GetChannelPtr(slavePin);
    mchs->internalSlaves[slavePin] = parallel;
    schs->parallelState = HCOVI_INDEPENDENT;
    snprintf (schs->masterPinName, HCOVI_PIN_NAME_LENGTH, "%s", masterPinName);
    if (parallel)
    {
        mchs->parallelState = HCOVI_MASTER;
        schs->parallelState = (HCOVI_PARALLEL_STATE) (HCOVI_SLAVE_TO_1 + masterPin / 2);
    }
    else
    {
        mchs->parallelState = HCOVI_INDEPENDENT;
        
        for (i = 0 ; i < HCOVI_PINS ; i++)
            if (mchs->internalSlaves[i])
                mchs->parallelState = HCOVI_MASTER;
    }
}

void StiHcoviShadow::SetParallelCount (UINT masterPin, int count, BOOL parallel)
{
    HcoviChannelState* mchs = GetChannelPtr(masterPin);
    mchs->paralleledWithThisMaster = 1;
    mchs->modeParms[HCOVI_MODE_VOLTAGE].paralleledWithThisMaster = 1;
    mchs->modeParms[HCOVI_MODE_CURRENT].paralleledWithThisMaster = 1;
    if (parallel)
    {
        mchs->paralleledWithThisMaster = count;
        mchs->modeParms[mchs->modeIndex].paralleledWithThisMaster = count;
    }
}

void StiHcoviShadow::SetExternalSlave(UINT slavePin, BOOL parallel)
{
    HcoviChannelState* chs = GetChannelPtr(slavePin);
    chs->externalSlave = parallel;
}

void StiHcoviShadow::SetMasterBus   (HCOVI_PARALLEL_BUS master)
{
    HcoviHardwareStatus* hs = GetHs();
    hs->masterBus = master;
}

void StiHcoviShadow::SetSlaveBus    (HCOVI_PARALLEL_BUS slave)
{
    HcoviHardwareStatus* hs = GetHs();
    hs->slaveBus = slave;
}

BOOL StiHcoviShadow::IsStateChanged(UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES fRange)
{
    BOOL changed = FALSE;
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (chs->mode != mode)
        changed = TRUE;
    else
    {
        if (chs->range != fRange)
            changed = TRUE;
    }
    return changed;
}

BOOL StiHcoviShadow::AreClampsChanged(UINT pin, double clampHi, double clampLo)
{
    BOOL changed = FALSE;
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (clampHi == INVALID_FLOAT || clampLo == INVALID_FLOAT)
        return FALSE;
    if (chs->clampHiDac != clampHi)
        changed = TRUE;
    if (chs->clampLoDac != clampLo)
        changed = TRUE;
    return changed;
}

BOOL StiHcoviShadow::IsIMeasureChanged(UINT pin, HCOVI_RANGES iMeasureRange)
{
    BOOL changed = FALSE;
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (iMeasureRange == HCOVI_RANGE_NO_CHANGE)
        return FALSE;
    if (iMeasureRange != HCOVI_RANGE_AUTO)
        if (chs->currentMeasureRange != iMeasureRange)
            changed = TRUE;
    return changed;
}

void StiHcoviShadow::SetClamps (UINT pin, double clampHi, double clampLo, HCOVI_RANGES clampRange) 
{
    HcoviParallelList list;
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->clampHiDac = clampHi;
    chs->clampLoDac = clampLo;
    chs->clampHiDacParallel = clampHi;
    chs->clampLoDacParallel = clampLo;
    if (GetParallelChannelList(pin, list) && chs->mode == HCOVI_MODE_VOLTAGE)
    {
        chs->clampHiDacParallel = clampHi * list.count;
        chs->clampLoDacParallel = clampLo * list.count;
    }
    if (clampRange != HCOVI_RANGE_NO_CHANGE)
        chs->clampRange  = clampRange;

    if (chs->mode == HCOVI_MODE_CURRENT)
    {
        chs->modeParms[HCOVI_MODE_CURRENT].clampHiDac = chs->clampHiDacParallel;
        chs->modeParms[HCOVI_MODE_CURRENT].clampLoDac = chs->clampLoDacParallel;
        chs->modeParms[HCOVI_MODE_CURRENT].clampRange = clampRange;
    }
    else
    {
        chs->modeParms[HCOVI_MODE_VOLTAGE].clampHiDac = chs->clampHiDacParallel;
        chs->modeParms[HCOVI_MODE_VOLTAGE].clampLoDac = chs->clampLoDacParallel;
        chs->modeParms[HCOVI_MODE_VOLTAGE].clampRange = clampRange;
    }
}

void StiHcoviShadow::SetForce(UINT pin, double force)
{
    HcoviParallelList list;
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->forceDac = force;
    chs->forceDacParallel = force;
    if (GetParallelChannelList(pin, list) && chs->mode == HCOVI_MODE_CURRENT)
        chs->forceDacParallel = force * list.count;

    if (chs->mode == HCOVI_MODE_CURRENT)
        chs->modeParms[HCOVI_MODE_CURRENT].forceDac = chs->forceDacParallel;
    else
        chs->modeParms[HCOVI_MODE_VOLTAGE].forceDac = chs->forceDacParallel;
}

void StiHcoviShadow::SetMeasure(UINT pin, double measureValue, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode, int average)
{
    HcoviChannelState* chs   = GetChannelPtr(pin);
    chs->lastMeasure      = measureValue;
    chs->lastMeasureRange = range;
    chs->lastMeasureMode  = mode;
    chs->averageCount     = average;
    chs->lastMeasurePeriod = chs->measurePeriod;
    chs->measureIsSetup   = FALSE;
    if (chs->measureMode == HCOVI_MODE_CURRENT ||
        chs->measureMode == HCOVI_MODE_PARALLEL_CURRENT)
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

void StiHcoviShadow::SetMeasureSetup(UINT pin, int measureSamples, double period, HCOVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->measureSamples   = measureSamples;
    chs->measureSetupMode = mode;
    if (period != INVALID_FLOAT)
        chs->measurePeriod = period;
    chs->measureSyncbusLine = line;
    chs->measureIsSetup   = TRUE;
}

void StiHcoviShadow::SetSetMeasure(UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->measureMode = mode;
    if (range != HCOVI_RANGE_NO_CHANGE)
    {
        if (mode == HCOVI_MODE_CURRENT || mode == HCOVI_MODE_PARALLEL_CURRENT)
            chs->currentMeasureRange = range;
        else
            chs->voltageMeasureRange = range;
    }
}

void StiHcoviShadow::SetSetMeasureCurrent(UINT pin, HCOVI_RANGES range)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (range != HCOVI_RANGE_NO_CHANGE && range != HCOVI_RANGE_AUTO)
        chs->currentMeasureRange = range;
}

void StiHcoviShadow::SetCompensation (UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest)
{
    HcoviChannelState* chs  = GetChannelPtr(pin);
    chs->compensationGain1  = gain1;
    chs->compensationGain2  = gain2;
    chs->compensationTime   = time;
    chs->compensationDCTest = dcTest;
}

void StiHcoviShadow::SetCompensationUser (UINT pin, double gain, double time)
{
    HcoviChannelState* chs  = GetChannelPtr(pin);
    chs->compensationCapGain = gain;
    chs->compensationCapTime = time;
}

void StiHcoviShadow::GetCompensationUser (UINT pin, double& gain, double& time)
{
    HcoviChannelState* chs  = GetChannelPtr(pin);
    gain = chs->compensationCapGain;
    time = chs->compensationCapTime;
}

void StiHcoviShadow::SetCompensationCap (UINT pin, double capacitance)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->compensationCap   = capacitance;
    chs->safeSettingsActive = (chs->compensationCap != INVALID_FLOAT);
}

void StiHcoviShadow::SetCompensationDeviantRange (UINT pin, double capacitance, HCOVI_RANGES iRange, double gain, double time, BOOL active)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->deviantCompensation.traceActive = active;
    chs->deviantCompensation.capacitance = capacitance;
    chs->deviantCompensation.range       = iRange;
    chs->deviantCompensation.gain        = gain;
    chs->deviantCompensation.time        = time;
}

void StiHcoviShadow::SetRelay (UINT pin, HCOVI_RELAY_SET set, HCOVI_RELAY_COMMAND command)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->relays[set] = command;
}

void StiHcoviShadow::SetABRelay (HCOVI_BOARD_RELAY_SET relay, HCOVI_RELAY_COMMAND command)
{
    HcoviHardwareStatus* hs = GetHs();
    hs->abRelays[relay] = command;
}

void StiHcoviShadow::SetGSRelay (HCOVI_GS_RELAY relay, HCOVI_RELAY_COMMAND command)
{
    int i;
    HcoviHardwareStatus* hs = GetHs();
    hs->gsRelays[relay] = command;
    if (relay == HCOVI_RELAY_CAL_GND)
        for (i = 0 ; i < HCOVI_PINS ; i++)
            GetChannelPtr(i)->localGroundSense = command;
}

void StiHcoviShadow::SetConnection (UINT pin, HCOVI_CONNECTION_MODE connection, HCOVI_SWITCH_MODE switchMode)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->connection = connection;
    chs->switchMode = switchMode;
}

void StiHcoviShadow::SetAnalogConnection (UINT pin, HCOVI_CONNECTION_MODE connection)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->analogConnection = connection;
}

void StiHcoviShadow::SetBoardTemperature (double temperature)
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        GetChannelPtr(i)->boardTemperature = temperature;
}

void StiHcoviShadow::SetFIFOCount (int count)
{   // Count comes from FPGA.
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        GetChannelPtr(i)->FIFOCount = count - GetChannelPtr(i)->samplesReadFromFIFO;
}

int StiHcoviShadow::GetFIFOCount (UINT pin) const  //SPR114552_DROTH
{   // Count comes from FPGA.
    if ( pin >= HCOVI_PINS )
    	return -1;
    	
    return GetChannel(pin).FIFOCount;	
}

void StiHcoviShadow::IncrementSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        GetChannelPtr(i)->samplesReadFromFIFO++;
}

void StiHcoviShadow::ClearSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        GetChannelPtr(i)->samplesReadFromFIFO = 0;
}

void StiHcoviShadow::SetClampAlarms (UINT pin, HCOVI_CLAMP_ALARM_STATE alarm)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->clampAlarms     = alarm;
    chs->clampAlarmPlus  = FALSE;
    chs->clampAlarmMinus = FALSE;
    if (alarm == HCOVI_ALARM_POSITIVE || alarm == HCOVI_ALARM_BOTH)
        chs->clampAlarmPlus = TRUE;
    if (alarm == HCOVI_ALARM_NEGATIVE || alarm == HCOVI_ALARM_BOTH)
        chs->clampAlarmMinus = TRUE;
}

void StiHcoviShadow::SetTemperatureAlarm (UINT pin, BOOL alarm)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->temperatureAlarm  = alarm;
}

void StiHcoviShadow::SetPinNumber (UINT pin, int pinNumber)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->pinNumber = pinNumber;
}

int StiHcoviShadow::GetPinNumber (UINT pin) const
{
    return GetChannel(pin).pinNumber;
}

HCOVI_RANGES StiHcoviShadow::GetVoltageMeasureRange (UINT pin) const 
{
    return GetChannel(pin).voltageMeasureRange;
}

HCOVI_RANGES StiHcoviShadow::GetCurrentMeasureRange (UINT pin) const 
{
    return GetChannel(pin).currentMeasureRange;
}

HCOVI_CHANNEL_MODE StiHcoviShadow::GetMeasureMode (UINT pin) const 
{
    return GetChannel(pin).measureMode;
}


HCOVI_RANGES StiHcoviShadow::GetClampRange (UINT pin) const 
{
    return GetChannel(pin).clampRange;
}

double StiHcoviShadow::GetForce (UINT pin) const
{
    return GetChannel(pin).forceDacParallel;
}

HCOVI_RANGES StiHcoviShadow::GetRange (UINT pin) const 
{
    return GetChannel(pin).range;
}

HCOVI_CHANNEL_MODE StiHcoviShadow::GetMode (UINT pin) const 
{
    return GetChannel(pin).mode;
}

HCOVI_SWITCH_MODE StiHcoviShadow::GetSwitchMode (UINT pin) const
{
    return GetChannel(pin).switchMode;
}

double StiHcoviShadow::GetClampHi(UINT pin) const
{
    return GetChannel(pin).clampHiDacParallel;
}

double StiHcoviShadow::GetClampLo(UINT pin) const
{
    return GetChannel(pin).clampLoDacParallel;
}


HCOVI_COMP_TIME StiHcoviShadow::GetCompensationTime  (UINT pin) const
{
    return GetChannel(pin).compensationTime;
}

BOOL StiHcoviShadow::IsDeviantSetup (UINT pin, double capacitance, HCOVI_RANGES range) const
{
    HcoviChannelState chs = GetChannel(pin);
    BOOL active = FALSE;
    if (chs.deviantCompensation.capacitance == capacitance &&
        chs.deviantCompensation.range       == range)
        active = chs.deviantCompensation.traceActive;
    return active;
}

BOOL StiHcoviShadow::GetDeviantCompSettings (UINT pin, double* gain, double* time) const
{
    HcoviChannelState chs = GetChannel(pin);
    if (chs.deviantCompensation.traceActive)
    {
        *gain = chs.deviantCompensation.gain;
        *time = chs.deviantCompensation.time;
    }
    return chs.deviantCompensation.traceActive;
}


HCOVI_PARALLEL_STATE StiHcoviShadow::GetParallelState (UINT pin) const 
{
    return GetChannel(pin).parallelState;
}

BOOL StiHcoviShadow::GetGated (UINT pin) const 
{
    return GetChannel(pin).gated;
}

void StiHcoviShadow::SetGated (UINT pin, BOOL in) 
{    
    HcoviChannelState* chs = GetChannelPtr(pin);
    chs->gated = in;
}

void StiHcoviShadow::SwitchModeIndex(UINT pin)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (chs->mode != chs->modeIndex)
    {
        chs->forceDacParallel   = chs->modeParms[chs->mode].forceDac;
        chs->clampHiDacParallel = chs->modeParms[chs->mode].clampHiDac;
        chs->clampLoDacParallel = chs->modeParms[chs->mode].clampLoDac;
        chs->range              = chs->modeParms[chs->mode].range;
        chs->clampRange         = chs->modeParms[chs->mode].clampRange;
        chs->modeIndex          = chs->mode;
    }
}

void StiHcoviShadow::SwitchMeasureModeIndex(UINT pin)
{
    HcoviChannelState* chs = GetChannelPtr(pin);
    if (chs->measureMode != chs->measureModeIndex)
    {
//        chs->measureRanges[chs->measureModeIndex] = chs->measureRange;
//        chs->measureRange = chs->measureRanges[chs->measureMode];
        chs->measureModeIndex  = chs->measureMode;
    }
}

//---------------------------------------------------------------------------

double StiHcoviCalibration::GetParallelMeasureGain(int masterPin, int slaveCount, int range) const
{
    return m_parallelMeasureSet[masterPin/2][slaveCount][range - HCOVI_RANGE_1A].gain;
}

double StiHcoviCalibration::GetParallelMeasureOffset(int masterPin, int slaveCount, int range) const
{
    return m_parallelMeasureSet[masterPin/2][slaveCount][range - HCOVI_RANGE_1A].offset;
}

void StiHcoviCalibration::SetParallelMeasureGain(int masterPin, int slaveCount, int range, double gain)
{
    m_parallelMeasureSet[masterPin/2][slaveCount][range - HCOVI_RANGE_1A].gain = gain;
}

void StiHcoviCalibration::SetParallelMeasureOffset(int masterPin, int slaveCount, int range, double offset)
{
    m_parallelMeasureSet[masterPin/2][slaveCount][range - HCOVI_RANGE_1A].offset = offset;
}

void StiHcoviCalibration::LoadCompatible  (CalFactor parallelMeasureCSet [HCOVI_PINS][HCOVI_RANGE_MAX])
{
    int i, j;
    for (i = 0 ; i < HCOVI_PINS ; i++)
    {
        for (j = 0 ; j < HCOVI_RANGE_MAX ; j++)
        {
            parallelMeasureCSet[i][j].gain   = 1.0;
            parallelMeasureCSet[i][j].offset = 0.0;
        }
    }
    for (i = 0 ; i < HCOVI_PINS ; i++)
        parallelMeasureCSet[0][i] = m_parallelMeasureSet [0][i][0];
    for (i = 0 ; i < 2 ; i++)
        parallelMeasureCSet[2][i] = m_parallelMeasureSet [1][i][0];
    for (i = 0 ; i < 4 ; i++)
        parallelMeasureCSet[4][i] = m_parallelMeasureSet [2][i][0];
    for (i = 0 ; i < 2 ; i++)
        parallelMeasureCSet[6][i] = m_parallelMeasureSet [3][i][0];
}

void StiHcoviCalibration::StoreCompatible (CalFactor parallelMeasureCSet [HCOVI_PINS][HCOVI_RANGE_MAX])
{
    int i;
    for (i = 0 ; i < HCOVI_PINS ; i++)
        m_parallelMeasureSet [0][i][0] = parallelMeasureCSet[0][i];
    for (i = 0 ; i < 2 ; i++)
        m_parallelMeasureSet [1][i][0] = parallelMeasureCSet[2][i];
    for (i = 0 ; i < 4 ; i++)
        m_parallelMeasureSet [2][i][0] = parallelMeasureCSet[4][i];
    for (i = 0 ; i < 2 ; i++)
        m_parallelMeasureSet [3][i][0] = parallelMeasureCSet[6][i];
}

StiHcoviCalibration::StiHcoviCalibration ()
{
	int i,j,k;
    for (i = 0 ; i < HCOVI_PINS ; i++)
    {
        for (j = 0 ; j < HCOVI_RANGE_MAX ; j++)
        {
            SetForceGain        (i, j, 1.0);
            SetForceOffset      (i, j, 0.0);
            SetMeasureGain      (i, j, 1.0);
            SetMeasureOffset    (i, j, 0.0);
        }
    }
    for (i = 0 ; i < HCOVI_PINS ; i+=2)
    {
        for (j = 0 ; j < HCOVI_PINS ; j++)
        {
            for (k = HCOVI_RANGE_1A ; k < HCOVI_RANGE_MAX; k++)
            {
                SetParallelMeasureGain  (i, j, k, 1.0);
                SetParallelMeasureOffset(i, j, k, 0.0);
            }
        }
    }
}

StiHcoviCalibration::StiHcoviCalibration (const StiHcoviCalibration& source)
{
    *this = source;
}

StiHcoviCalibration& StiHcoviCalibration::operator = (const StiHcoviCalibration& source)
{
	int i,j,k;
    for (i = 0 ; i < HCOVI_PINS ; i++)
    {
        for (j = 0 ; j < HCOVI_RANGE_MAX ; j++)
        {
            SetForceGain        (i, j, source.GetForceGain    (i, j));
            SetForceOffset      (i, j, source.GetForceOffset  (i, j));
            SetMeasureGain      (i, j, source.GetMeasureGain  (i, j));
            SetMeasureOffset    (i, j, source.GetMeasureOffset(i, j));
        }
    }
    for (i = 0 ; i < HCOVI_PINS ; i+=2)
    {
        for (j = 0 ; j < HCOVI_PINS ; j++)
        {
            for (k = HCOVI_RANGE_1A ; k < HCOVI_RANGE_MAX ; k++)
            {
                SetParallelMeasureGain  (i, j, k, source.GetParallelMeasureGain(i, j, k));
                SetParallelMeasureOffset(i, j, k, source.GetParallelMeasureOffset(i, j, k));
            }
        }
    }
    return *this;
}

StiHcoviCalibration::~StiHcoviCalibration ()
{
}

//IMPLEMENT_SERIAL (StiHcoviCalibration, CObject, 0x0001)
void StiHcoviCalibration::Serialize(CArchive& ar)
{
	int i,j;
    CalFactor parallelMeasureCSet [HCOVI_PINS][HCOVI_RANGE_MAX];
	if (ar.IsStoring())
	{
        LoadCompatible (parallelMeasureCSet);
		ar << OEMTESTER_VERSION + HCOVI_BOARD_VERSION;
        for (i = 0 ; i < HCOVI_PINS ; i++)
        {
            for (j = 0 ; j < HCOVI_RANGE_MAX ; j++)
            {
                ar << GetForceGain    (i, j);
                ar << GetForceOffset  (i, j);
                ar << GetMeasureGain  (i, j);
                ar << GetMeasureOffset(i, j);
                ar << parallelMeasureCSet[i][j].gain;
                ar << parallelMeasureCSet[i][j].offset;
            }
        }
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > HCOVI_BOARD_VERSION)
            MakeFileError ("Hcovi Board Calibration", OEMTESTER_VERSION + HCOVI_BOARD_VERSION, version); 
        for (i = 0 ; i < HCOVI_PINS ; i++)
        {
            for (j = 0 ; j < HCOVI_RANGE_MAX ; j++)
            {
                ar >> m_forceSet  [i][j].gain  ;
                ar >> m_forceSet  [i][j].offset;
                ar >> m_measureSet[i][j].gain  ;
                ar >> m_measureSet[i][j].offset;
                ar >> parallelMeasureCSet[i][j].gain  ;
                ar >> parallelMeasureCSet[i][j].offset;
            }
        }
        StoreCompatible (parallelMeasureCSet);
	}
}

static  const char* rangeStrings[] =
{   "8V",
    "4V",
    "2V",
    "1V",
    "XV",
    "XA",
    "1A",
    "50mA",
    "5mA",
    "500uA",
    "50uA",
    "5uA"
};

int StiHcoviCalibration::StringToRangeEnum (const char * string)
{
//------------------------------------------------------------------------------
// Search the string table for the given range string.
//------------------------------------------------------------------------------
    int i = 0;
	while (i < HCOVI_RANGE_MAX)
	{
        if (strcmp(rangeStrings[i], string) == 0)
            return i;
		i++;
	}
    return -1;
}

void StiHcoviCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i, j, k;
	outFile.WriteString("Chan\tRange\t      Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset\n");
    for (i = 0 ; i < HCOVI_PINS ; i++)
	{
		for (int j = 0 ; j < HCOVI_RANGE_MAX ; j++)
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

	outFile.WriteString("Chan\tSlaves\tRange\t      Para Measure Gain\t    Para Measure Offset\n");
    for (i = 0 ; i < HCOVI_PINS ; i+=2)
	{
//        for (j = 0 ; j < HCOVI_PINS ; j++)
        for (j = 1 ; j < HCOVI_PINS ; j++)
	    {
//		    for (k = HCOVI_RANGE_1A ; k < HCOVI_RANGE_MAX ; k++)
		    for (k = HCOVI_RANGE_1A ; k < HCOVI_RANGE_50MA ; k++)
		    {
    			sprintf (tmp, "% 2d\t% 2d\t%s\t%16.8lf\t%16.10lf\n",
	    				i+1,
                        j,
		    			rangeStrings    [k],
			    		GetParallelMeasureGain  (i, j, k),
				    	GetParallelMeasureOffset(i, j, k));
    			outFile.WriteString(tmp);
	    	}
//		    outFile.WriteString("\n");
        }
        outFile.WriteString("\n");
	}
    outFile.WriteString("\n");
}

int StiHcoviCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
    char rangeString[64];
	int ri=0,rj=0;
	double rForceGain=0,rForceOffset=0,rMeasureGain=0,rMeasureOffset=0;
    int i, j, k;

	inFile.ReadString(tmp, 512);     // Skip column heading.
    for (i = 0 ; i < HCOVI_PINS ; i++)
	{
		for (j = 0;  j < HCOVI_RANGE_MAX;  j++ )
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

	inFile.ReadString(tmp, 512);     // Skip column heading.
    for (i = 0 ; i < HCOVI_PINS ; i++)
	{
        for (j = 0 ; j < HCOVI_PINS ; j++)
	    {
		    for (k = HCOVI_RANGE_SPAREA ; k < HCOVI_RANGE_MAX ; k++)
    		{
	    		inFile.ReadString(tmp, 512);
		    	if (sscanf(tmp," %d %63s %lf %lf",&ri,rangeString,&rMeasureGain,&rMeasureOffset)!=4)
			        return 1;
                rj = StringToRangeEnum(rangeString);
                if (((i+1)!=ri) || (j!=rj)) return 1;
		    	SetParallelMeasureGain  (i, j, k, rMeasureGain);
			    SetParallelMeasureOffset(i, j, k, rMeasureOffset);
            }
		}
	    inFile.ReadString(tmp, 512);	  
	}
    return 0;
}

//---------------------------------------------------------------------------

StiHcoviBoard::StiHcoviBoard ()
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

StiHcoviBoard::StiHcoviBoard (const StiHcoviBoard& source)
{
    *this = source;
}

StiHcoviBoard& StiHcoviBoard::operator = (const StiHcoviBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

StiHcoviBoard::~StiHcoviBoard ()
{
}

void StiHcoviBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiHcoviBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiHcoviBoard, CObject, 0x0001)
void StiHcoviBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + HCOVI_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > HCOVI_BOARD_VERSION)
            MakeFileError ("Hcovi Board", OEMTESTER_VERSION + HCOVI_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiHcoviBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiHcoviBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiHcoviBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiHcoviBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

HCOVI_RANGES StiHcoviBoard::RangeFromString (const char* rangeString)
{
    return (HCOVI_RANGES) StiHcoviCalibration::StringToRangeEnum(rangeString);
}

BOOL StiHcoviBoard::AddMeasureTag (UINT sequenceTag)
{   // Translate sequence tag to HCOVI tag.
//---------------------------------------------------------------------------
// Sequencer Measure Tag Format:  ssssssss DDDPPPMM RRRRSSSS SSSSSSSS
// s = slot, X = spare, P = pin, M = measure mode, R = measure range, S = sample count.
//---------------------------------------------------------------------------
    UINT diffPin = (sequenceTag & 0x00E00000) >> 21;
    UINT pin     = (sequenceTag & 0x001C0000) >> 18;
    HCOVI_CHANNEL_MODE mode = (HCOVI_CHANNEL_MODE) ((sequenceTag & 0x00030000) >> 16);
    HCOVI_RANGES range = (HCOVI_RANGES) ((sequenceTag & 0x0000F000) >> 12);
    return AddMeasureTag(pin, diffPin, mode, range, sequenceTag & 0x00000FFF);
}

UINT StiHcoviBoard::AddToMeasurePointer (UINT pointer, UINT increment)
{
    pointer += increment;
    if (pointer >= HCOVI_FIFO_SIZE)
        pointer -= HCOVI_FIFO_SIZE;
    return pointer;
}

BOOL StiHcoviBoard::AddMeasureTag (UINT pin, UINT diffPin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range, int samples)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XDDDXPPP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    HCOVI_MEASURE_TAG tag;
    tag = (diffPin << 12) + (pin << 8) + (mode << 5) + range;
    for (int i = 0 ; i < samples ; i++)
        if (m_setupSampleCount < HCOVI_FIFO_SIZE)
        {
            m_measureTags[m_measureEnd] = tag;
            m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
            m_setupSampleCount++;
        }
    return TRUE;
}

void StiHcoviBoard::ResetMeasureTags ()
{
    m_measureStart      = 0;
    m_measureEnd        = 0;
    m_setupSampleCount  = 0;
}

HCOVI_MEASURE_TAG StiHcoviBoard::GetNextMeasureTag ()
{
    HCOVI_MEASURE_TAG tag = HCOVI_INVALID_MEASURE_TAG;
    if (m_setupSampleCount > 0)
    {
        tag = m_measureTags[m_measureStart];
        m_measureTags[m_measureStart] = HCOVI_INVALID_MEASURE_TAG;
        m_measureStart = AddToMeasurePointer (m_measureStart, 1);
        m_setupSampleCount--;
    }
    return tag;
}

void StiHcoviBoard::ResetFifoQueue ()
{
    m_fifoStart = 0;
    m_fifoEnd   = 0;
    m_fifoCount = 0;
}

BOOL StiHcoviBoard::SaveFifoValue (STEPREG value)
{
//---------------------------------------------------------------------------
// 
//---------------------------------------------------------------------------
    if (m_fifoCount < HCOVI_FIFO_SIZE)
    {
        m_fifoQueue [m_fifoEnd] = value;
        m_fifoEnd = AddToMeasurePointer (m_fifoEnd, 1);
        m_fifoCount++;
    }
    return TRUE;
}

STEPREG StiHcoviBoard::GetNextFifoValue ()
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
    0xFFFF00FC, 0xFFFFFFFC, 0xFFF000FF, 0xFF000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHcoviBoard::IsRegisterIllegal (UINT regAddress)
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
    0xFFFFA6FF, 0xFFFFFFFF, 0xFFF080FF, 0xFF000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHcoviBoard::IsRegisterNoShadow (UINT regAddress)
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
    0x00000000, 0x00000000, 0x000C0000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiHcoviBoard::IsRegisterMustShadow (UINT regAddress)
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
    0x0000,     //   8 0X0008   R/W HCOVI_SYNCBUS_CONTROL
    0x2009,     //   9 0X0009   S   HCOVI_CONTROL_STATUS
    0x0000,     //  10 0X000A   S   CLAMP_ALARM_REGISTER
    0x0000,     //  11 0X000B   R/W AVERAGE_DELAY
    0x0000,     //  12 0X000C   R/W AVERAGE_NUMBER
    0x0000,     //  13 0X000D   S   SAMPLE_COUNT
    0x0000,     //  14 0X000E   R/W MUX_CONTROL_REGISTER
    0x0000,     //  15 0X000F   S   TEMPERATURE_ALARMS
    0x0000,     //  16 0X0010   N 
    0x0000,     //  17 0X0011   N
    0x0000,     //  18 0X0012   N
    0x0000,     //  19 0X0013   N
    0x0000,     //  20 0X0014   N
    0x0000,     //  21 0X0015   N
    0x0000,     //  22 0X0016   N
    0x0000,     //  23 0X0017   N
    0x0000,     //  24 0X0018   N
    0x0000,     //  25 0X0019   N
    0x0000,     //  26 0X001A   N
    0x0000,     //  27 0X001B   N
    0x0000,     //  28 0X001C   N
    0x0000,     //  29 0X001D   N
    0x0000,     //  30 0X001E   N
    0x0000,     //  31 0X001F   N
    0x0000,     //  32 0X0020   S   HV_DATAFIFO
    0x0000,     //  33 0X0021   S   HV_ADC_DIAGNOSTICS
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
    0x0003,     //  48 0X0030   N 
    0x0003,     //  49 0X0031   N
    0x0003,     //  50 0X0032   N
    0x0003,     //  51 0X0033   N
    0x0003,     //  52 0X0034   N
    0x0003,     //  53 0X0035   N
    0x0003,     //  54 0X0036   N
    0x0003,     //  55 0X0037   N
    0x0000,     //  56 0X0038   N
    0x0000,     //  57 0X0039   N
    0x0000,     //  58 0X003A   N
    0x0000,     //  59 0X003B   N
    0x0000,     //  60 0X003C   N  
    0x0000,     //  61 0X003D   N  
    0x0000,     //  62 0X003E   N
    0x0000,     //  63 0X003F   N
    0x0000,     //  64 0X0040   N  
    0x0000,     //  65 0X0041   N
    0x0000,     //  66 0X0042   N
    0x0000,     //  67 0X0043   N
    0x0000,     //  68 0X0044   N
    0x0000,     //  69 0X0045   N
    0x0000,     //  70 0X0046   N
    0x0000,     //  71 0X0047   N
    0x0001,     //  72 0X0048   R/W RELAY_FORCE
    0x0001,     //  73 0X0049   R/W RELAY_SENSE
    0x0001,     //  74 0X004A   R/W RELAY_ANALOG
    0x0001,     //  75 0X004B   R/W RELAY_CALIBRATION
    0x0001,     //  76 0X004C   R/W RELAY_DIFF
    0x0001,     //  77 0X004D   R/W RELAY_CBITS
    0x0001,     //  78 0X004E   R/W RELAY_ISENSE_ANALOG
    0x0001,     //  79 0X004F   N
    0x0000,     //  80 0X0050   R/W RELAY_ISHARE_SLAVE
    0xFFE0,     //  81 0X0051   R/W RELAY_ISHARE_EXT
    0xFFE0,     //  82 0X0052   W   CPU_GATE_ON
    0xFFE0,     //  83 0X0053   W   CPU_GATE_OFF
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
    0xFFFF,     //  96 0X0060   R/W RANGE_BASE
    0xFFFF,     //  97 0X0061   R/W 
    0xFFFF,     //  98 0X0062   R/W
    0xFFFF,     //  99 0X0063   R/W
    0xFFFF,     // 100 0X0064   R/W
    0xFFFF,     // 101 0X0065   R/W
    0xFFFF,     // 102 0X0066   R/W
    0xFFFF,     // 103 0X0067   R/W
    0xFFFF,     // 104 0X0068   R/W FORCE_DAC_BASE
    0xFFFF,     // 105 0X0069   R/W
    0xFFFF,     // 106 0X006A   R/W
    0xFFFF,     // 107 0X006B   R/W
    0xFFFF,     // 108 0X006C   R/W
    0xFFFF,     // 109 0X006D   R/W
    0xFFFF,     // 110 0X006E   R/W
    0xFFFF,     // 111 0X006F   R/W
    0xFFFF,     // 112 0X0070   R/W COMPENSATION_BASE
    0xFFFF,     // 113 0X0071   R/W
    0xFFFF,     // 114 0X0072   R/W
    0xFFFF,     // 115 0X0073   R/W
    0xFFFF,     // 116 0X0074   R/W
    0xFFFF,     // 117 0X0075   R/W
    0xFFFF,     // 118 0X0076   R/W
    0xFFFF,     // 119 0X0077   R/W
    0xFFFF,     // 120 0X0078   N
    0xFFFF,     // 121 0X0079   N
    0xFFFF,     // 122 0X007A   N
    0xFFFF,     // 123 0X007B   N
    0xFFFF,     // 124 0X007C   N
    0xFFFF,     // 125 0X007D   N
    0xFFFF,     // 126 0X007E   N
    0xFFFF,     // 127 0X007F   N
    0x7FFF,     // 128 0X0080   W   CLAMP_DAC_BASE
    0x8000,     // 129 0X0081   W
    0x7FFF,     // 130 0X0082   N
    0x8000,     // 131 0X0083   N
    0x7FFF,     // 132 0X0084   N  
    0x8000,     // 133 0X0085   N
    0x7FFF,     // 134 0X0086   N
    0x8000,     // 135 0X0087   N
    0x7FFF,     // 136 0X0088   N
    0x8000,     // 137 0X0089   N
    0x7FFF,     // 138 0X008A   N
    0x8000,     // 139 0X008B   N
    0x7FFF,     // 140 0X008C   N
    0x8000,     // 141 0X008D   N
    0x7FFF,     // 142 0X008E   N
    0x8000,     // 143 0X008F   N
    0x8000,     // 144 0X0090   N
    0x8000,     // 145 0X0091   N
    0x8000,     // 146 0X0092   N
    0x8000,     // 147 0X0093   N
    0x8000,     // 148 0X0094   N
    0x8000,     // 149 0X0095   N
    0x8000,     // 150 0X0096   N
    0x8000,     // 151 0X0097   N
    0x8000,     // 152 0X0098   N
    0x8000,     // 153 0X0099   N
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

void StiHcoviBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
