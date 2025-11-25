//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "ViBoard.h"
#include <math.h>

const unsigned int OVI_BOARD_VERSION	= 0x001;
const unsigned int OVI_STD_ACCURACY		= 0x0000;	// standard accuracy version
const unsigned int OVI_HIGH_ACCURACY	= 0x1000;	// high accuracy version


StiViShadow::StiViShadow ()
{
    int i;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = VI16_HS_KEY;
    m_altHs.m_isVi16B = FALSE;
    m_altHs.m_vi16BExtended = FALSE;
    for (i = 0 ; i < VI16_PINS ; i++)
    {
        ViChannelState& chs     = m_altHs.channelStatus[i];
        chs.m_forceDac		    = 0.0;
        chs.m_clampADac	        = 0.00005;
        chs.m_clampBDac	        = -0.00005;
        chs.m_measurePeriod     = SAMPLE_PERIOD_MINIMUM;
        chs.m_lastMeasurePeriod = SAMPLE_PERIOD_MINIMUM;
        chs.m_averageCount      = 1;
        chs.m_measureSamples    = 1;
        chs.m_lastMeasure       = INVALID_FLOAT;
        chs.m_lastVoltageMeasure= INVALID_FLOAT;
        chs.m_lastCurrentMeasure= INVALID_FLOAT;
        chs.m_measureRange      = VI_RANGE_16V;
        chs.m_currentMeasureRange = VI_RANGE_500UA;
        chs.m_lastMeasureRange  = VI_RANGE_16V;
        chs.m_lastVoltageMeasureRange = VI_RANGE_16V;
        chs.m_lastCurrentMeasureRange = VI_RANGE_500UA;
        chs.m_measureMode	    = VI_MODE_VOLTAGE;
        chs.m_lastMeasureMode   = VI_MODE_VOLTAGE;
        chs.m_clampRange		= VI_RANGE_500UA;
        chs.m_range		        = VI_RANGE_16V;
        chs.m_mode			    = VI_MODE_VOLTAGE;
        chs.m_bandWidth	        = VI_LOBAND;
        chs.m_connection	    = VI_DISCONNECTED;
        chs.m_analogConnection  = VI_DISCONNECTED;
        chs.m_switchMode        = VI_GATE_SWITCH;
        chs.m_measureSetupMode  = VI_INTERNAL;
        chs.m_measureIsSetup    = FALSE;
        chs.m_adjustCurrentClamps= FALSE;
        chs.m_syncbusLine       = SYNCBUS_LINE_1;
        chs.m_modulation	    = OVI_NONE;
        chs.m_gated		        = TRUE;
        chs.m_isGating          = FALSE;
        chs.m_clampAlarms       = VI_ALARM_NONE;
        chs.m_clampAlarmPlus    = FALSE;
        chs.m_clampAlarmMinus   = FALSE;
        chs.m_temperatureAlarms = FALSE;
        chs.m_boardTemperature  = 0.0;
        chs.m_FIFOCount         = 0;
        chs.m_samplesReadFromFIFO= 0;
        for (int j = 0 ; j <= VI_RELAY_ANALOG_SENSE; j++)
            chs.m_relays[j] = VI_RELAY_OPEN;
        chs.m_relays[VI_RELAY_ANALOG_SWITCH] = VI_RELAY_CLOSE;
        chs.m_modeIndex         = VI_MODE_VOLTAGE;
        chs.m_measureModeIndex  = VI_MODE_VOLTAGE;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_forceDac = 0.0;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_clampADac = 0.00005;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_clampBDac = -0.00005;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_range = VI_RANGE_16V;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_clampRange = VI_RANGE_500UA;
        chs.m_modeParms[VI_MODE_VOLTAGE].m_bandWidth = VI_LOBAND;
        chs.m_modeParms[VI_MODE_CURRENT].m_forceDac = 0.0;
        chs.m_modeParms[VI_MODE_CURRENT].m_clampADac = 1.6;
        chs.m_modeParms[VI_MODE_CURRENT].m_clampBDac = -1.6;
        chs.m_modeParms[VI_MODE_CURRENT].m_range = VI_RANGE_500UA;
        chs.m_modeParms[VI_MODE_CURRENT].m_clampRange = VI_RANGE_16V;
        chs.m_modeParms[VI_MODE_CURRENT].m_bandWidth = VI_HIBAND;
        chs.m_measureRanges[VI_MODE_VOLTAGE] = VI_RANGE_16V;
        chs.m_measureRanges[VI_MODE_CURRENT] = VI_RANGE_500UA;
        chs.m_measureRanges[VI_MODE_DIFFERENTIAL] = VI_RANGE_16V;
        chs.m_adjustedFromClampADac  = 0.0;
        chs.m_adjustedFromClampBDac  = 0.0;
        chs.m_adjustedFromClampRange = VI_RANGE_5MA;
        chs.m_localGroundSense = VI_RELAY_OPEN;
        chs.m_pinNumber = 0;
        chs.m_isVi16B = FALSE;
        chs.m_vi16BExtended = FALSE;
        chs.m_analogForceLine = 0;
        chs.m_analogSenseLine = 0;
        if (i == 0)
        {
            chs.m_analogForceLine = 1;
            chs.m_analogSenseLine = 2;
        }
        if (i == 1)
        {
            chs.m_analogForceLine = 3;
            chs.m_analogSenseLine = 4;
        }
    }
}

void StiViShadow::SetTestState (UINT pin, ViChannelState* testState)
{
    m_testState = testState;
}

StiViShadow::StiViShadow (const StiViShadow& source)
{
    *this = source;
}

StiViShadow& StiViShadow::operator = (const StiViShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiViShadow::~StiViShadow ()
{
}

BOOL StiViShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == VI16_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiViShadow::SetRange (UINT pin, VI_RANGES range, VI_RANGES clampOrMeasureRange, VI_CHANNEL_MODE mode)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_range = range;
    chs->m_mode = mode;
    chs->m_modeIndex = mode;
    if (mode == VI_MODE_CURRENT)    // Remove this when SetMeasure activated.
    {
        chs->m_measureRange = clampOrMeasureRange;
        chs->m_clampRange = VI_RANGE_16V;
        if (GetHs()->m_isVi16B)
            chs->m_clampRange = VI_RANGE_44V;
        chs->m_currentMeasureRange = range;
        chs->m_modeParms[VI_MODE_CURRENT].m_range = range;
        chs->m_modeParms[VI_MODE_CURRENT].m_clampRange = clampOrMeasureRange;
    }
    else
    {
        chs->m_clampRange = clampOrMeasureRange;
        chs->m_currentMeasureRange = clampOrMeasureRange;
        chs->m_modeParms[VI_MODE_VOLTAGE].m_range = range;
        chs->m_modeParms[VI_MODE_VOLTAGE].m_clampRange = clampOrMeasureRange;
    }
}

void StiViShadow::SetRelay (UINT pin, VI_RELAY_SET set, VI_RELAY_COMMAND command)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_relays[set] = command;
}

void StiViShadow::SetConnection (UINT pin, VI_CONNECTION_MODE connection, VI_SWITCH_MODE switchMode)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_connection = connection;
    chs->m_switchMode = switchMode;
}

void StiViShadow::SetAnalogConnection (UINT pin, VI_CONNECTION_MODE connection)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_analogConnection = connection;
}

void StiViShadow::SetModulation (UINT pin, OVI_MODULATION modulation)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_modulation = modulation;
}

BOOL StiViShadow::IsStateChanged(UINT pin, VI_CHANNEL_MODE mode, double clampHi, double clampLo, VI_RANGES fRange, VI_RANGES clampRange, VI_CONTROL_MODE bandWidth)
{
    BOOL changed = FALSE;
    ViChannelState* chs = GetChannelPtr(pin);
    if (chs->m_isGating)
        changed = TRUE;
    if (chs->m_mode      != mode)
        changed = TRUE;
    else
    {
        if (chs->m_clampADac != clampHi)
            changed = TRUE;
        if (chs->m_clampBDac != clampLo)
            changed = TRUE;
        if (chs->m_range     != fRange)
            changed = TRUE;
        if (mode == VI_MODE_VOLTAGE)
        {
            if (chs->m_clampRange != clampRange)
                changed = TRUE;
        }
        else
        {
            if (chs->m_measureRange != clampRange)
                changed = TRUE;
        }
        if (chs->m_bandWidth != bandWidth)
            changed = TRUE;
    }
    return changed;
}

void StiViShadow::SetGating(UINT pin, BOOL isGating)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_isGating  = isGating;
}

void StiViShadow::SetChannel(UINT pin, double force, double clampHi, double clampLo, VI_CONTROL_MODE bandWidth)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_forceDac  = force;
    chs->m_clampADac = clampHi;
    chs->m_clampBDac = clampLo;
    chs->m_bandWidth = bandWidth;
    if (chs->m_mode == VI_MODE_CURRENT)    // Remove this when SetMeasure activated.
    {
        chs->m_modeParms[VI_MODE_CURRENT].m_forceDac = force;
        chs->m_modeParms[VI_MODE_CURRENT].m_clampADac = clampHi;
        chs->m_modeParms[VI_MODE_CURRENT].m_clampBDac = clampLo;
        chs->m_modeParms[VI_MODE_CURRENT].m_bandWidth = bandWidth;
    }
    else
    {
        chs->m_modeParms[VI_MODE_VOLTAGE].m_forceDac = force;
        chs->m_modeParms[VI_MODE_VOLTAGE].m_clampADac = clampHi;
        chs->m_modeParms[VI_MODE_VOLTAGE].m_clampBDac = clampLo;
        chs->m_modeParms[VI_MODE_VOLTAGE].m_bandWidth = bandWidth;
    }
}

void StiViShadow::SetMeasure(UINT pin, double measureValue, VI_RANGES range, VI_CHANNEL_MODE mode, int average)
{
    ViChannelState* chs     = GetChannelPtr(pin);
    chs->m_lastMeasure      = measureValue;
    chs->m_lastMeasureRange = range;
    chs->m_measureMode      = mode;     // Should be removed when SetMeasure activated.
    chs->m_lastMeasureMode  = mode;
    chs->m_averageCount     = average;
    chs->m_lastMeasurePeriod = chs->m_measurePeriod;
    chs->m_measureIsSetup   = FALSE;
    if (chs->m_measureMode == VI_MODE_CURRENT)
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

void StiViShadow::SetSetMeasure(UINT pin, VI_CHANNEL_MODE mode, VI_RANGES range)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_measureMode  = mode;
    chs->m_measureRange = range;
}

void StiViShadow::SetAdjustCurrentClamps (UINT pin, BOOL adjustCurrentClamps)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_adjustCurrentClamps   = adjustCurrentClamps;
    if (adjustCurrentClamps != 0)
    {
        chs->m_adjustedFromClampADac  = chs->m_clampADac;
        chs->m_adjustedFromClampBDac  = chs->m_clampBDac;
        chs->m_adjustedFromClampRange = chs->m_clampRange;
    }
}

void StiViShadow::SetMeasureSetup(UINT pin, int measureSamples, double period, VI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_measureSamples   = measureSamples;
    chs->m_measureSetupMode = mode;
    if (period != INVALID_FLOAT)
        chs->m_measurePeriod = period;
    chs->m_syncbusLine      = line;
    chs->m_measureIsSetup   = TRUE;
}

void StiViShadow::SetBoardTemperature (double temperature)
{
    int i;
    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_boardTemperature = temperature;
}

void StiViShadow::SetFIFOCount (int count)
{   // Count comes from FPGA.
    int i;
    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_FIFOCount = count - GetChannelPtr(i)->m_samplesReadFromFIFO;
}

int StiViShadow::GetFIFOCount (UINT chan) const  //SPR114552_DROTH
{   // Count comes from FPGA.
    if ( chan >= VI16_PINS )
    	return -1;
    	
    return GetChannel(chan).m_FIFOCount;	
}

void StiViShadow::IncrementSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_samplesReadFromFIFO++;
}

void StiViShadow::ClearSamplesReadFromFIFO ()
{
    int i;
    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_samplesReadFromFIFO = 0;
}

void StiViShadow::SetClampAlarms (UINT pin, VI_ALARM_STATE alarm)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_clampAlarms  = alarm;
    chs->m_clampAlarmPlus  = FALSE;
    chs->m_clampAlarmMinus = FALSE;
    if (alarm == VI_ALARM_POSITIVE || alarm == VI_ALARM_BOTH)
        chs->m_clampAlarmPlus = TRUE;
    if (alarm == VI_ALARM_NEGATIVE || alarm == VI_ALARM_BOTH)
        chs->m_clampAlarmMinus = TRUE;
}

void StiViShadow::SetTemperatureAlarms (UINT pin, BOOL alarm)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_temperatureAlarms = alarm;
}

void StiViShadow::SetPinNumber (UINT pin, int pinNumber)
{
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_pinNumber = pinNumber;
}

int StiViShadow::GetPinNumber (UINT pin) const
{
    return GetChannel(pin).m_pinNumber;
}

void StiViShadow::SetVi16B (BOOL b)
{
    int i;
    if (m_hs)
        m_hs->m_isVi16B = b;
    else
        m_altHs.m_isVi16B = b;

    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_isVi16B = b;
}

void StiViShadow::SetVi16BExtended (BOOL extended)
{
    int i;
    if (m_hs)
        m_hs->m_vi16BExtended = extended;
    else
        m_altHs.m_vi16BExtended = extended;

    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_vi16BExtended = extended;
}

void StiViShadow::SetGSRelays (STEPREG relays)
{
    int i;
    VI_RELAY_COMMAND relayCommand = VI_RELAY_OPEN;
    if (relays == 0x0000)
        relayCommand = VI_RELAY_CLOSE;
    for (i = 0 ; i < VI16_PINS ; i++)
        GetChannelPtr(i)->m_localGroundSense = relayCommand;
}

void StiViShadow::SetABRelays (STEPREG relays)
{
    ViChannelState* chs = GetChannelPtr(0);
    chs->m_relays[VI_RELAY_ANALOG_FORCE] = VI_RELAY_CLOSE;
    chs->m_relays[VI_RELAY_ANALOG_SENSE] = VI_RELAY_CLOSE;
    if (relays & 0x0001)
        chs->m_relays[VI_RELAY_ANALOG_FORCE] = VI_RELAY_OPEN;
    if (relays & 0x0002)
        chs->m_relays[VI_RELAY_ANALOG_SENSE] = VI_RELAY_OPEN;

    chs = GetChannelPtr(1);
    chs->m_relays[VI_RELAY_ANALOG_FORCE] = VI_RELAY_CLOSE;
    chs->m_relays[VI_RELAY_ANALOG_SENSE] = VI_RELAY_CLOSE;
    if (relays & 0x0004)
        chs->m_relays[VI_RELAY_ANALOG_FORCE] = VI_RELAY_OPEN;
    if (relays & 0x0008)
        chs->m_relays[VI_RELAY_ANALOG_SENSE] = VI_RELAY_OPEN;
}

VI_CONTROL_MODE StiViShadow::GetBandWidth (UINT pin) const
{
    return GetChannel(pin).m_bandWidth;
}

VI_CHANNEL_MODE StiViShadow::GetMode (UINT pin) const 
{
    return GetChannel(pin).m_mode;
}

VI_CHANNEL_MODE StiViShadow::GetMeasureMode (UINT pin) const 
{
    return GetChannel(pin).m_measureMode;
}


BOOL StiViShadow::AreCurrentClampsAdjusted (UINT pin) const
{
    return GetChannel(pin).m_adjustCurrentClamps;
}

VI_SWITCH_MODE StiViShadow::GetSwitchMode (UINT pin) const
{
    return GetChannel(pin).m_switchMode;
}

VI_RANGES StiViShadow::GetMeasureRange (UINT pin) const 
{
    return GetChannel(pin).m_measureRange;
}

VI_RANGES StiViShadow::GetClampRange (UINT pin) const 
{
    return GetChannel(pin).m_clampRange;
}

VI_RANGES StiViShadow::GetAdjustedFromClampRange (UINT pin) const 
{
    return GetChannel(pin).m_adjustedFromClampRange;
}

VI_RANGES StiViShadow::GetRange (UINT pin) const 
{
    return GetChannel(pin).m_range;
}

OVI_MODULATION StiViShadow::GetModulation (UINT pin) const 
{
    return GetChannel(pin).m_modulation;
}

VI_CONNECTION_MODE StiViShadow::GetConnection (UINT pin) const 
{
    return GetChannel(pin).m_connection;
}

double StiViShadow::GetForceDac (UINT pin) const 
{
    return GetChannel(pin).m_forceDac;
}

double StiViShadow::GetClampADac (UINT pin) const 
{
    return GetChannel(pin).m_clampADac;
}

double StiViShadow::GetClampBDac (UINT pin) const 
{
    return GetChannel(pin).m_clampBDac;
}

double StiViShadow::GetAdjustedFromClampADac (UINT pin) const 
{
    return GetChannel(pin).m_adjustedFromClampADac;
}

double StiViShadow::GetAdjustedFromClampBDac (UINT pin) const 
{
    return GetChannel(pin).m_adjustedFromClampBDac;
}



void StiViShadow::SwitchModeIndex(UINT pin)
{
    ViChannelState* chs = GetChannelPtr(pin);
    if (chs->m_mode != chs->m_modeIndex)
    {
        chs->m_forceDac   = chs->m_modeParms[chs->m_mode].m_forceDac;
        chs->m_clampADac  = chs->m_modeParms[chs->m_mode].m_clampADac;
        chs->m_clampBDac  = chs->m_modeParms[chs->m_mode].m_clampBDac;
        chs->m_range      = chs->m_modeParms[chs->m_mode].m_range;
        chs->m_clampRange = chs->m_modeParms[chs->m_mode].m_clampRange;
        chs->m_bandWidth  = chs->m_modeParms[chs->m_mode].m_bandWidth;
        chs->m_modeIndex  = chs->m_mode;
        if (chs->m_mode == VI_MODE_VOLTAGE)
            chs->m_currentMeasureRange = chs->m_clampRange;
        else
            chs->m_currentMeasureRange = chs->m_range;
    }
}

void StiViShadow::SwitchMeasureModeIndex(UINT pin)
{
    ViChannelState* chs = GetChannelPtr(pin);
    if (chs->m_measureMode != chs->m_measureModeIndex)
    {
//        chs->m_measureRanges[chs->m_measureModeIndex] = chs->m_measureRange;
//        chs->m_measureRange = chs->m_measureRanges[chs->m_measureMode];
        chs->m_measureModeIndex  = chs->m_measureMode;
    }
}

BOOL StiViShadow::GetVi16BExtended () const
{
    if (m_hs)
        return m_hs->m_vi16BExtended;
    else
        return m_altHs.m_vi16BExtended;
}

ViHardwareStatus* StiViShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiViShadow::GetGated (UINT pin) const 
{
    return GetChannel(pin).m_gated;
}

void StiViShadow::SetGated (UINT pin, BOOL in) 
{    
    ViChannelState* chs = GetChannelPtr(pin);
    chs->m_gated = in;
}

const ViChannelState& StiViShadow::GetChannel(UINT pin) const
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

ViChannelState* StiViShadow::GetChannelPtr(UINT pin)
{
    ViChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}


ViChannelState* StiViShadow::GetChannelStatePtr(UINT pin)
{
    ViChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

void StiViShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (ViHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//---------------------------------------------------------------------------

StiViCalibration::StiViCalibration() :
	m_iNumUranges(VI_RANGE_1A)
{
	unsigned int i, j, k;
	Point2D	p1( -1.0, -1.0 ),
			p2(  1.0,  1.0 );
	Plot2D std;

	std.push_back( p1 );
	std.push_back( p2 );

	m_CalMode = VI_V_STD_ACCURACY;

	for ( i = 0;  i < VI16_PINS;  i++ )
	{

		SetCMRDac (i, 0x8000);
		for ( j = 0;  j < m_iNumUranges;  j++ )
		{
			AssignUForcePoints( i, j, std );
			AssignUMeasurePoints( i, j, std );
		}
		for ( j = 0;  j < VI_RANGE_MAX;  j++ )
		{
			SetForceGain     (i, j, 1.0);
			SetForceOffset   (i, j, 0.0);
			SetMeasureGain   (i, j, 1.0);
			SetMeasureOffset (i, j, 0.0);

			if (j < VI_RANGE_0V)
			{
				for (k = 0 ; k < VI16_PINS ; k++)
				{
					SetDifferentialGain   (i, k, j, 1.0);
					SetDifferentialOffset (i, k, j, 0.0);
				}
			}
		}
	}
}

StiViCalibration::StiViCalibration (const StiViCalibration& source) :
	m_iNumUranges(VI_RANGE_1A)
{
    *this = source;
}

StiViCalibration& StiViCalibration::operator = (const StiViCalibration& source)
{
	m_CalMode = source.m_CalMode;
	unsigned int i, j, k;

	for (i = 0 ; i < VI16_PINS ; i++)
	{
		SetCMRDac (i, source.GetCMRDac (i));
		for ( j = 0;  j < m_iNumUranges;  j++ )
		{
			AssignUForcePoints( i, j, source.m_UForceCal[i][j] );
			AssignUMeasurePoints( i, j, source.m_UMeasureCal[i][j] );
		}

		for ( j = 0;  j < VI_RANGE_MAX;  j++ )
		{
			SetForceGain     (i, j, source.GetForceGain    (i, j));
			SetForceOffset   (i, j, source.GetForceOffset  (i, j));
			SetMeasureGain   (i, j, source.GetMeasureGain  (i, j));
			SetMeasureOffset (i, j, source.GetMeasureOffset(i, j));

			if (j < VI_RANGE_0V)
			{
				for (k = 0 ; k < VI16_PINS ; k++)
				{
					SetDifferentialGain   (i, k, j, source.GetDifferentialGain  (i, k, j));
					SetDifferentialOffset (i, k, j, source.GetDifferentialOffset(i, k, j));
				}
			}
		}
	}
	return *this;
}

StiViCalibration::~StiViCalibration ()
{
}

//IMPLEMENT_SERIAL (StiViCalibration, CObject, 0x0001)
void StiViCalibration::Serialize( CArchive& ar)
{   // Obsolete
    Serialize (ar, FALSE);
}

void StiViCalibration::Serialize( CArchive& ar, BOOL vi16B)
{
    int i, j, k;
    UINT startRange = VI_RANGE_16V;
	if (vi16B)
		startRange = VI_RANGE_44V;
	if ( ar.IsStoring() )
	{
		if ( m_CalMode == VI_V_HI_ACCURACY )
			ar << OEMTESTER_VERSION + OVI_BOARD_VERSION + OVI_HIGH_ACCURACY;
		else
			ar << OEMTESTER_VERSION + OVI_BOARD_VERSION + OVI_STD_ACCURACY;

		for (i = 0;  i < VI16_PINS;  i++ )
		{
            if (vi16B)
                ar << GetCMRDac (i);
			for ( j = startRange;  j < VI_RANGE_MAX;  j++ )
			{
				ar << GetForceGain    (i, j);
				ar << GetForceOffset  (i, j);
				ar << GetMeasureGain  (i, j);
				ar << GetMeasureOffset(i, j);
			}

			if ( m_CalMode == VI_V_HI_ACCURACY )
			{
				for ( j = startRange;  j < m_iNumUranges;  j++ )
				{
					unsigned int k;

					ar << m_UForceCal[i][j].size();

					for ( k = 0;  k < m_UForceCal[i][j].size();  k++ )
					{
						ar << m_UForceCal[i][j][k].x;
						ar << m_UForceCal[i][j][k].y;
					}

					ar << m_UMeasureCal[i][j].size();

					for ( k = 0;  k < m_UMeasureCal[i][j].size();  k++ )
					{
						ar << m_UMeasureCal[i][j][k].x;
						ar << m_UMeasureCal[i][j][k].y;
					}
				}
			}
		}

        if (vi16B)
        {
    		for ( k = 0;  k < VI_RANGE_0V;  k++ )
            {
                for (i = 0 ; i < VI16_PINS ; i++)
                {
                    for (j = 0 ; j < VI16_PINS ; j++)
                    {
    					ar << GetDifferentialGain  (i, j, k);
	        			ar << GetDifferentialOffset(i, j, k);
                    }
            	}
            }
        }
	} 
    else 
    {
		int version, ver_oem, ver_board, ver_acrcy;
		ar >> version;

		ver_oem =	version & 0x00FF0000;
		ver_acrcy =	version & 0x0000F000;
		ver_board = version & 0x000000FF;

		if ( ver_oem > OEMTESTER_VERSION || ver_board > OVI_BOARD_VERSION )
			MakeFileError ("Ovi Board Calibration", OEMTESTER_VERSION + OVI_BOARD_VERSION, version); 

		if ( ver_acrcy == OVI_HIGH_ACCURACY )
			m_CalMode = VI_V_HI_ACCURACY;
		else
			m_CalMode = VI_V_STD_ACCURACY;

		for (i = 0;  i < VI16_PINS;  i++ )
		{
            if (vi16B)
                ar >> m_cmrDac [i];
			for ( j = startRange;  j < VI_RANGE_MAX;  j++ )
			{
				ar >> m_forceSet  [i][j].gain  ;
				ar >> m_forceSet  [i][j].offset;
				ar >> m_measureSet[i][j].gain  ;
				ar >> m_measureSet[i][j].offset;
			}

			for ( j = startRange;  j < m_iNumUranges;  j++ )
			{
				double x, y;

				m_UForceCal[i][j].clear();
				m_UMeasureCal[i][j].clear();

				if ( ver_acrcy == OVI_HIGH_ACCURACY )
				{
					unsigned int k, sz;

					ar >> sz;

					for ( k = 0;  k < sz;  k++ )
					{
						ar >> x;
						ar >> y;
						m_UForceCal[i][j].push_back( Point2D(x, y) );
					}

					ar >> sz;

					for ( k = 0;  k < sz;  k++ )
					{
						ar >> x;
						ar >> y;
						m_UMeasureCal[i][j].push_back( Point2D(x, y) );
					}
				} else {

					x = -16.0;
					y = m_forceSet[i][j].gain * (x - m_forceSet[i][j].offset);
					m_UForceCal[i][j].push_back( Point2D(x, y) );

					y = m_measureSet[i][j].gain * (x - m_measureSet[i][j].offset);
					m_UMeasureCal[i][j].push_back( Point2D(x, y) );

					
					x = 16.0;
					y = m_forceSet[i][j].gain * (x - m_forceSet[i][j].offset);
					m_UForceCal[i][j].push_back( Point2D(x, y) );
					
					y = m_measureSet[i][j].gain * (x - m_measureSet[i][j].offset);
					m_UMeasureCal[i][j].push_back( Point2D(x, y) );
				}
			}
		}
        if (vi16B)
        {
    		for ( k = 0;  k < VI_RANGE_0V;  k++ )
            {
                for (i = 0 ; i < VI16_PINS ; i++)
                {
                    for (j = 0 ; j < VI16_PINS ; j++)
                    {
				        ar >> m_differentialSet[i][j][k].gain  ;
				        ar >> m_differentialSet[i][j][k].offset;
                    }
            	}
            }
        }
	}
}

static  const char* rangeStrings[] =
{
    "44V",
    "16V",
    "8V",
    "4V",
    "2V",
    "0V",
    "1A",
    "100mA",
    "50mA",
    "5mA",
    "500uA",
    "50uA",
    "5uA"
};

int StiViCalibration::StringToRangeEnum (const char * string)
{
//------------------------------------------------------------------------------
// Search the string table for the given range string.
//------------------------------------------------------------------------------
    int i = 0;
	while (i < VI_RANGE_MAX)
	{
        if (strcmp(rangeStrings[i], string) == 0)
            return i;
		i++;
	}
    return -1;
}

const char strHighAcc[] = "(High Accuracy)";

void StiViCalibration::SerializeTextOut(CStdioFile& outFile)
{
	int i, j, k;
	char tmp[512];
	outFile.WriteString("\n");
	for (i = 0 ; i < VI16_PINS ; i++)
	{
		snprintf (tmp, sizeof(tmp), "CMRDac channel %d 0x%04x\n", i + 1, GetCMRDac(i));
		outFile.WriteString(tmp);
	}
	outFile.WriteString("\n");
	snprintf (tmp, sizeof(tmp), "Chan\tRange\t      Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset" );

	outFile.WriteString( tmp );

	if ( m_CalMode == VI_V_HI_ACCURACY ) {
		snprintf (tmp, sizeof(tmp), "\t%s", strHighAcc );
		outFile.WriteString( tmp );
	}

	outFile.WriteString( "\n" );

	for (i = 0 ; i < VI16_PINS ; i++)
	{
		for ( j = 0;  j < VI_RANGE_MAX;  j++ )
		{
			snprintf (tmp, sizeof(tmp), "% 2d\t%s\t%16.8lf\t%16.10lf\t%16.8lf\t%16.10lf\n",
					i+1,
					rangeStrings    [j],
					GetForceGain    (i, j),
					GetForceOffset  (i, j),
					GetMeasureGain  (i, j),
					GetMeasureOffset(i, j));
			outFile.WriteString(tmp);
		}

		if ( m_CalMode == VI_V_HI_ACCURACY )
		{
			for ( j = 0;  j < m_iNumUranges;  j++ )
			{
				unsigned int k;

				snprintf (tmp, sizeof(tmp), "%s: Force voltage number of calibration points:\n%lu\n\tx\t\t\ty\n", rangeStrings[j], m_UForceCal[i][j].size() );
				outFile.WriteString( tmp );

				for ( k = 0;  k < m_UForceCal[i][j].size();  k++ )
				{
					snprintf (tmp, sizeof(tmp), "%16.10lf\t%16.8lf\n", m_UForceCal[i][j][k].x, m_UForceCal[i][j][k].y );
					outFile.WriteString( tmp );
				}

				snprintf (tmp, sizeof(tmp), "%s: Measure voltage number of calibration points:\n%lu\n\tx\t\t\ty\n", rangeStrings[j], m_UMeasureCal[i][j].size() );
				outFile.WriteString( tmp );

				for ( k = 0;  k < m_UMeasureCal[i][j].size();  k++ )
				{
					snprintf (tmp, sizeof(tmp), "%16.10lf\t%16.8lf\n", m_UMeasureCal[i][j][k].x, m_UMeasureCal[i][j][k].y );
					outFile.WriteString( tmp );
				}
			}
		}
		outFile.WriteString("\n");
    }

	for ( k = 0;  k < VI_RANGE_0V;  k++ )
    {
	    snprintf (tmp, sizeof(tmp), "%s\n", rangeStrings [k]);
 	    outFile.WriteString(tmp);
        for (i = 0 ; i < VI16_PINS ; i++)
        {
		    snprintf (tmp, sizeof(tmp), "% 2d\t",	i+1);
    		outFile.WriteString(tmp);
            for (j = 0 ; j < VI16_PINS ; j++)
            {
    			snprintf (tmp, sizeof(tmp), "%16.8lf\t%16.10lf\t",
	    				GetDifferentialGain  (i, j, k),
		    			GetDifferentialOffset(i, j, k));
    			outFile.WriteString(tmp);
            }
		    outFile.WriteString("\n");
    	}
    }
}

int StiViCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
    char rangeString[64];
    char s1[64], s2[64];
    int i, cmr;
	int ri=0,rj=0;
	double rForceGain=0,rForceOffset=0,rMeasureGain=0,rMeasureOffset=0;

	inFile.ReadString(tmp, 512);
    for (i = 0 ; i < VI16_PINS ; i++)
    {
	    inFile.ReadString(tmp, 512);
		if (sscanf(tmp,"%63s %63s %d 0x%04x",s1, s2, &ri, (unsigned int*)&cmr)!=4)  //SPR 161389
            return 1;
        if ((i+1)!=ri) return 1;
        SetCMRDac(i, cmr);
    }
	inFile.ReadString(tmp, 512);

	inFile.ReadString(tmp, 512);     // Skip column heading.

	if ( strstr(tmp, strHighAcc) )
		m_CalMode = VI_V_HI_ACCURACY;
	else
		m_CalMode = VI_V_STD_ACCURACY;

    for (i = 0 ; i < VI16_PINS ; i++)
	{
		unsigned int j;

		for ( j = 0;  j < VI_RANGE_MAX;  j++ )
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

		for ( j = 0;  j < m_iNumUranges;  j++ )
		{
			double x, y;

			m_UForceCal[i][j].clear();
			m_UMeasureCal[i][j].clear();

			if ( m_CalMode == VI_V_HI_ACCURACY )
			{
				unsigned int k, sz;

				inFile.ReadString(tmp, 512);
				inFile.ReadString(tmp, 512);
				if ( sscanf(tmp,"%u", &sz) != 1 )  //SPR 161389
					return 1;
				inFile.ReadString(tmp, 512);

				for ( k = 0;  k < sz;  k++ )
				{
					inFile.ReadString(tmp, 512);
					if ( sscanf(tmp,"%lf %lf", &x, &y) != 2 )
						return 1;
					m_UForceCal[i][j].push_back( Point2D(x, y) );
				}

				inFile.ReadString(tmp, 512);
				inFile.ReadString(tmp, 512);
				if ( sscanf(tmp,"%u", &sz) != 1 )   //SPR 161389
					return 1;
				inFile.ReadString(tmp, 512);

				for ( k = 0;  k < sz;  k++ )
				{
					inFile.ReadString(tmp, 512);
					if ( sscanf(tmp,"%lf %lf", &x, &y) != 2 )
						return 1;
					m_UMeasureCal[i][j].push_back( Point2D(x, y) );
				}
			} else {

				x = -16.0;
				y = m_forceSet[i][j].gain * (x - m_forceSet[i][j].offset);
				m_UForceCal[i][j].push_back( Point2D(x, y) );

				y = m_measureSet[i][j].gain * (x - m_measureSet[i][j].offset);
				m_UMeasureCal[i][j].push_back( Point2D(x, y) );

				
				x = 16.0;
				y = m_forceSet[i][j].gain * (x - m_forceSet[i][j].offset);
				m_UForceCal[i][j].push_back( Point2D(x, y) );
				
				y = m_measureSet[i][j].gain * (x - m_measureSet[i][j].offset);
				m_UMeasureCal[i][j].push_back( Point2D(x, y) );
			}
		}

	    inFile.ReadString(tmp, 512);	  
	}

    return 0;
}

//---------------------------------------------------------------------------
bool Point2D::AbsLessThan( const Point2D &a, const Point2D &b )
{
	if ( fabs(a.y) < fabs(b.y) )
		return true;
	else
		return false;
}

bool AbsLessThan( double a, double b )
{
	if ( fabs(a) < fabs(b) )
		return true;
	else
		return false;
}

Plot2D::Plot2D( unsigned int sz )
{
	for ( unsigned int i = 0;  i < sz;  i++ )
		push_back( Point2D() );
}

Plot2D::Plot2D( const Plot2D &pl )
{
	*this = pl;
}

Plot2D& Plot2D::operator=( const Plot2D &pl )
{
	vector<Point2D>::operator=( pl );
	return *this;
}

double Plot2D::InterpolateLinear( double x ) const
{
	if ( size() < 2 )
		return x;

	Plot2D::const_iterator a, b = begin();

	for ( ;  b != end() && b->x < x;  b++ );

	if ( b == begin() )
		a = b++;
	else if ( b == end() ) {
		a = --b;
		a--;
	} else {
		a = b;
		a--;
	}

	return a->y + (x - a->x) * (b->y - a->y) / (b->x - a->x);
}

StiViBoard::StiViBoard (UINT numberOfChannels, BOOL isVi16B)
{
    m_numberOfChannels = numberOfChannels;
    m_isVi16B = isVi16B;
    m_shadow.SetVi16B (isVi16B);
	ResetRegisterShadow();
    ResetMeasureTags();
    ResetFifoQueue  ();
    memset (m_measureTags,          0xFF, sizeof(m_measureTags));
    memset (m_fifoQueue,            0xFF, sizeof(m_fifoQueue));
    memset (m_firstSequenceSetFlag, 0x00, sizeof(m_firstSequenceSetFlag));
}

StiViBoard::StiViBoard (const StiViBoard& source)
{
    *this = source;
}

StiViBoard& StiViBoard::operator = (const StiViBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    m_calibrationBExtended = source.m_calibrationBExtended;
    return *this;
}

StiViBoard::~StiViBoard ()
{
}

void StiViBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiViBoard*) source)->m_calibration;
    m_calibrationBExtended = ((StiViBoard*) source)->m_calibrationBExtended;
}

//IMPLEMENT_SERIAL (StiViBoard, CObject, 0x0001)
void StiViBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + OVI_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > OVI_BOARD_VERSION)
            MakeFileError ("Ovi Board", OEMTESTER_VERSION + OVI_BOARD_VERSION, version); 
	}
    SerializeCal (ar);
}

void StiViBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar, m_isVi16B);
    if (m_isVi16B)
        m_calibrationBExtended.Serialize(ar, m_isVi16B);
}

int StiViBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    int status = m_calibration.SerializeTextIn(inFile);
    if (m_isVi16B)
        m_calibrationBExtended.SerializeTextIn(inFile);
    return status;
}

void StiViBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
    if (m_isVi16B)
        m_calibrationBExtended.SerializeTextOut(outFile);
}

void StiViBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

VI_RANGES StiViBoard::RangeFromString (const char* rangeString)
{
    return (VI_RANGES) StiViCalibration::StringToRangeEnum(rangeString);
}

BOOL StiViBoard::AddMeasureTag (UINT sequenceTag)
{   // Translate sequence tag to PPVI tag.
//---------------------------------------------------------------------------
// Sequencer Measure Tag Format:  ssssssss PPPPXXMM RRRRSSSS SSSSSSSS
// s = slot, X = spare, P = pin, M = measure mode, R = measure range, S = sample count.
//---------------------------------------------------------------------------
    UINT pin = (sequenceTag & 0x00F00000) >> 20;
    VI_CHANNEL_MODE mode = (VI_CHANNEL_MODE) ((sequenceTag & 0x00030000) >> 16);
    VI_RANGES range = (VI_RANGES) ((sequenceTag & 0x0000F000) >> 12);
    return AddMeasureTag(pin, 0, mode, range, sequenceTag & 0x00000FFF);
}

UINT StiViBoard::AddToMeasurePointer (UINT pointer, UINT increment)
{
    pointer += increment;
    if (pointer >= VI_FIFO_SIZE)
        pointer -= VI_FIFO_SIZE;
    return pointer;
}

BOOL StiViBoard::AddMeasureTag (UINT pin, UINT diffPin, VI_CHANNEL_MODE mode, VI_RANGES range, int samples)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  DDDDPPPP XXMMRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    int i;
    VI_MEASURE_TAG tag;
    tag = (diffPin << 12) + (pin << 8) + (mode << 4) + range;
    for (i = 0 ; i < samples ; i++)
        if (m_setupSampleCount < VI_FIFO_SIZE)
        {
            m_measureTags[m_measureEnd] = tag;
            m_measureEnd = AddToMeasurePointer (m_measureEnd, 1);
            m_setupSampleCount++;
        }
    return TRUE;
}


void StiViBoard::ResetMeasureTags ()
{
    m_measureStart      = 0;
    m_measureEnd        = 0;
    m_setupSampleCount  = 0;
}

VI_MEASURE_TAG StiViBoard::GetNextMeasureTag ()
{
    VI_MEASURE_TAG tag = VI_INVALID_MEASURE_TAG;
    if (m_setupSampleCount > 0)
    {
        tag = m_measureTags[m_measureStart];
        m_measureTags[m_measureStart] = VI_INVALID_MEASURE_TAG;
        m_measureStart = AddToMeasurePointer (m_measureStart, 1);
        m_setupSampleCount--;
    }
    return tag;
}
void StiViBoard::ResetFifoQueue ()
{
    m_fifoStart = 0;
    m_fifoEnd   = 0;
    m_fifoCount = 0;
}

BOOL StiViBoard::SaveFifoValue (STEPREG value)
{
//---------------------------------------------------------------------------
// 
//---------------------------------------------------------------------------
    if (m_fifoCount < VI_FIFO_SIZE)
    {
        m_fifoQueue [m_fifoEnd] = value;
        m_fifoEnd = AddToMeasurePointer (m_fifoEnd, 1);
        m_fifoCount++;
    }
    return TRUE;
}

STEPREG StiViBoard::GetNextFifoValue ()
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

void StiViBoard::SetFirstSequenceSetFlag(UINT pin, BOOL setInSequence)
{
//---------------------------------------------------------------------------
// These flags are used to optimize the number of register writes for a
// SetVoltage or SetCurrent within a sequence.
// It is a twisted way to enforce register shadow coharency
//---------------------------------------------------------------------------
    m_firstSequenceSetFlag[pin] = setInSequence;
}

BOOL StiViBoard::GetFirstSequenceSetFlag(UINT pin)
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    return m_firstSequenceSetFlag[pin];
}

BOOL StiViBoard::SetupSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    int i;
    for (i = 0 ; i < VI16_PINS ; i++)
        SetFirstSequenceSetFlag (i, FALSE);
    return StiTestHeadBoard::SetupSequenceRegisterShadow();
}

//  Register code N
static UINT t_notLegalMask8  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFF00FC, 0xFFFFFFFC, 0x0000E0FF, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
static UINT t_notLegalMask16 [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFE00FC, 0xFFFFFFFC, 0x0000E0FF, 0xFFF00000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
static UINT t_notLegalMask16B [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFE00FC, 0xFFFFFFFC, 0x000060FF, 0xFFF00000, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiViBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        if (GetNumberOfChannels() == 8)
            return t_notLegalMask8  [regAddress / 32] & registerMask;
        else if (m_isVi16B)
            return t_notLegalMask16B[regAddress / 32] & registerMask;
        else
            return t_notLegalMask16 [regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask8  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFFA6FF, 0xFFFFFFFF, 0x0000E0FF, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
static UINT t_noShadowMask16 [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFFA6FF, 0xFFFFFFFF, 0x0000E0FF, 0xFFF00000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiViBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        if (GetNumberOfChannels() == 8)
            return t_noShadowMask8 [regAddress / 32] & registerMask;
        else
            return t_noShadowMask16[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask8  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0xFF000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};
static UINT t_mustShadowMask16 [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0xFFFF0300, 0x000FFFFF, 0x0000FFFF, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiViBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        if (GetNumberOfChannels() == 8)
          return t_mustShadowMask8 [regAddress / 32] & registerMask;
        else
          return t_mustShadowMask16[regAddress / 32] & registerMask;
    return FALSE;
}

static STEPREG t_resetRegisters8[REGISTER_SIZE] = // OVI only.
{
    0x0089,     //   0 0X0000   S   BOARD_ID
    0x1500,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   N
    0x0000,     //   3 0X0003   N
    0x0000,     //   4 0X0004   N
    0x0000,     //   5 0X0005   N
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   R/W VI_SYNCBUS_CONTROL
    0x2001,     //   9 0X0009   S   VI_CONTROL_STATUS
    0x0000,     //  10 0X000A   S   ALARM_REGISTER
    0x0000,     //  11 0X000B   R/W AVERAGE_DELAY
    0x0000,     //  12 0X000C   R/W AVERAGE_NUMBER
    0x0000,     //  13 0X000D   S   SAMPLE_COUNT
    0x0000,     //  14 0X000E   R/W MUX_CONTROL_REGISTER
    0x0000,     //  15 0X000F   S   TEMPERATURE_REGISTER
    0x0089,     //  16 0X0010   N
    0x1500,     //  17 0X0011   N
    0x0000,     //  18 0X0012   N
    0x0000,     //  19 0X0013   N
    0x0000,     //  20 0X0014   N
    0x0000,     //  21 0X0015   N
    0x0000,     //  22 0X0016   N
    0x0000,     //  23 0X0017   N
    0x0000,     //  24 0X0018   N
    0x2001,     //  25 0X0019   N
    0x0000,     //  26 0X001A   N
    0x0000,     //  27 0X001B   N
    0x0000,     //  28 0X001C   N
    0x0000,     //  29 0X001D   N
    0x0000,     //  30 0X001E   N
    0x0000,     //  31 0X001F   N
    0x0000,     //  32 0X0020   M   DATAFIFO
    0xFFFE,     //  33 0X0021   M   ADC_DIAGNOSTICS
    0xFFFE,     //  34 0X0022   N
    0xFFFE,     //  35 0X0023   N
    0xFFFE,     //  36 0X0024   N
    0xFFFE,     //  37 0X0025   N
    0xFFFE,     //  38 0X0026   N
    0xFFFE,     //  39 0X0027   N
    0xFFFE,     //  40 0X0028   N
    0xFFFE,     //  41 0X0029   N
    0xFFFE,     //  42 0X002A   N
    0xFFFE,     //  43 0X002B   N
    0xFFFE,     //  44 0X002C   N
    0xFFFE,     //  45 0X002D   N
    0xFFFE,     //  46 0X002E   N
    0xFFFE,     //  47 0X002F   N
    0xFFFE,     //  48 0X0030   N
    0xFFFE,     //  49 0X0031   N
    0xFFFE,     //  50 0X0032   N
    0xFFFE,     //  51 0X0033   N
    0xFFFE,     //  52 0X0034   N
    0xFFFE,     //  53 0X0035   N
    0xFFFE,     //  54 0X0036   N
    0xFFFE,     //  55 0X0037   N
    0xFFFE,     //  56 0X0038   N
    0xFFFE,     //  57 0X0039   N
    0xFFFE,     //  58 0X003A   N
    0xFFFE,     //  59 0X003B   N
    0xFFFE,     //  60 0X003C   N
    0xFFFE,     //  61 0X003D   N
    0xFFFE,     //  62 0X003E   N
    0xFFFE,     //  63 0X003F   N
    0x0403,     //  64 0X0040   N
    0x0403,     //  65 0X0041   N
    0x0403,     //  66 0X0042   N
    0x0403,     //  67 0X0043   N
    0x0403,     //  68 0X0044   N
    0x0403,     //  69 0X0045   N
    0x0403,     //  70 0X0046   N
    0x0403,     //  71 0X0047   N
    0xFFFF,     //  72 0X0048   R/W FORCE_RELAYS
    0xFFFF,     //  73 0X0049   R/W SENSE_RELAYS
    0xFFFF,     //  74 0X004A   R/W CALIBRATION_RELAYS
    0x0000,     //  75 0X004B   R/W CBITS
    0x007F,     //  76 0X004C   R/W ANALOG_BUS_RELAYS
    0x007F,     //  77 0X004D   N
    0x007F,     //  78 0X004E   N
    0x007F,     //  79 0X004F   N
    0x39EA,     //  80 0X0050   R/W CHANNEL_CONTROL 1
    0x39EA,     //  81 0X0051   R/W CHANNEL_CONTROL 2
    0x39EA,     //  82 0X0052   R/W CHANNEL_CONTROL 3
    0x39EA,     //  83 0X0053   R/W CHANNEL_CONTROL 4
    0x39EA,     //  84 0X0054   R/W CHANNEL_CONTROL 5
    0x39EA,     //  85 0X0055   R/W CHANNEL_CONTROL 6
    0x39EA,     //  86 0X0056   R/W CHANNEL_CONTROL 7
    0x39EA,     //  87 0X0057   R/W CHANNEL_CONTROL 8
    0x39EA,     //  88 0X0058   W   FORCE_DAC 1
    0x39EA,     //  89 0X0059   W   FORCE_DAC 2
    0x39EA,     //  90 0X005A   W   FORCE_DAC 3
    0x39EA,     //  91 0X005B   W   FORCE_DAC 4
    0x39EA,     //  92 0X005C   W   FORCE_DAC 5
    0x39EA,     //  93 0X005D   W   FORCE_DAC 6
    0x39EA,     //  94 0X005E   W   FORCE_DAC 7
    0x39EA,     //  95 0X005F   W   FORCE_DAC 8
    0x3800,     //  96 0X0060   R/W CLAMPA_DAC 1
    0x3800,     //  97 0X0061   R/W CLAMPB_DAC 1
    0x3800,     //  98 0X0062   R/W CLAMPA_DAC 2
    0x3000,     //  99 0X0063   R/W CLAMPB_DAC 2
    0x3800,     // 100 0X0064   R/W CLAMPA_DAC 3
    0x3800,     // 101 0X0065   R/W CLAMPB_DAC 3
    0x3800,     // 102 0X0066   R/W CLAMPA_DAC 4
    0x3000,     // 103 0X0067   R/W CLAMPB_DAC 4
    0x3800,     // 104 0X0068   R/W CLAMPA_DAC 5
    0x3800,     // 105 0X0069   R/W CLAMPB_DAC 5
    0x3800,     // 106 0X006A   R/W CLAMPA_DAC 6
    0x3000,     // 107 0X006B   R/W CLAMPB_DAC 6
    0x3800,     // 108 0X006C   R/W CLAMPA_DAC 7
    0x3800,     // 109 0X006D   R/W CLAMPB_DAC 7
    0x3800,     // 110 0X006E   R/W CLAMPA_DAC 8
    0x3000,     // 111 0X006F   R/W CLAMPB_DAC 8
    0x3000,     // 112 0X0070   N
    0x3000,     // 113 0X0071   N
    0x3000,     // 114 0X0072   N
    0x3000,     // 115 0X0073   N
    0x3000,     // 116 0X0074   N
    0x3000,     // 117 0X0075   N
    0x3000,     // 118 0X0076   N
    0x3000,     // 119 0X0077   N
    0x3000,     // 120 0X0078   N
    0x3000,     // 121 0X0079   N
    0x3000,     // 122 0X007A   N
    0x3000,     // 123 0X007B   N
    0x3000,     // 124 0X007C   N
    0x3000,     // 125 0X007D   N
    0x3000,     // 126 0X007E   N
    0x3000,     // 127 0X007F   N
    0x3000,     // 128 0X0080   N
    0x3000,     // 129 0X0081   N
    0x3000,     // 130 0X0082   N
    0x3000,     // 131 0X0083   N
    0x3000,     // 132 0X0084   N
    0x3000,     // 133 0X0085   N
    0x3000,     // 134 0X0086   N
    0x3000,     // 135 0X0087   N
    0x3000,     // 136 0X0088   N
    0x3000,     // 137 0X0089   N
    0x3000,     // 138 0X008A   N
    0x3000,     // 139 0X008B   N
    0x3000,     // 140 0X008C   N
    0x3000,     // 141 0X008D   N
    0x3000,     // 142 0X008E   N
    0x3000,     // 143 0X008F   N
    0x3000,     // 144 0X0090   N
    0x3000,     // 145 0X0091   N
    0x3000,     // 146 0X0092   N
    0x3000,     // 147 0X0093   N
    0x3000,     // 148 0X0094   N
    0x3000,     // 149 0X0095   N
    0x3000,     // 150 0X0096   N
    0x3000,     // 151 0X0097   N
    0x3000,     // 152 0X0098   N
    0x3000,     // 153 0X0099   N
    0x3000,     // 154 0X009A   N
    0x3000,     // 155 0X009B   N
    0x3000,     // 156 0X009C   N
    0x3000,     // 157 0X009D   N
    0x3000,     // 158 0X009E   N
    0x3000,     // 159 0X009F   N
    0x3000,     // 160 0X00A0   N
    0x3000,     // 161 0X00A1   N
    0x3000,     // 162 0X00A2   N
    0x3000,     // 163 0X00A3   N
    0x3000,     // 164 0X00A4   N
    0x3000,     // 165 0X00A5   N
    0x3000,     // 166 0X00A6   N
    0x3000,     // 167 0X00A7   N
    0x3000,     // 168 0X00A8   N
    0x3000,     // 169 0X00A9   N
    0x3000,     // 170 0X00AA   N
    0x3000,     // 171 0X00AB   N
    0x3000,     // 172 0X00AC   N
    0x3000,     // 173 0X00AD   N
    0x3000,     // 174 0X00AE   N
    0x3000,     // 175 0X00AF   N
    0x3000,     // 176 0X00B0   N
    0x3000,     // 177 0X00B1   N
    0x3000,     // 178 0X00B2   N
    0x3000,     // 179 0X00B3   N
    0x3000,     // 180 0X00B4   N
    0x3000,     // 181 0X00B5   N
    0x3000,     // 182 0X00B6   N
    0x3000,     // 183 0X00B7   N
    0x3000,     // 184 0X00B8   N
    0x3000,     // 185 0X00B9   N
    0x3000,     // 186 0X00BA   N
    0x3000,     // 187 0X00BB   N
    0x3000,     // 188 0X00BC   N
    0x3000,     // 189 0X00BD   N
    0x3000,     // 190 0X00BE   N
    0x3000,     // 191 0X00BF   N
    0x3000,     // 192 0X00C0   N
    0x3000,     // 193 0X00C1   N
    0x3000,     // 194 0X00C2   N
    0x3000,     // 195 0X00C3   N
    0x3000,     // 196 0X00C4   N
    0x3000,     // 197 0X00C5   N
    0x3000,     // 198 0X00C6   N
    0x3000,     // 199 0X00C7   N
    0x3000,     // 200 0X00C8   N
    0x3000,     // 201 0X00C9   N
    0x3000,     // 202 0X00CA   N
    0x3000,     // 203 0X00CB   N
    0x3000,     // 204 0X00CC   N
    0x3000,     // 205 0X00CD   N
    0x3000,     // 206 0X00CE   N
    0x3000,     // 207 0X00CF   N
    0x3000,     // 208 0X00D0   N
    0x3000,     // 209 0X00D1   N
    0x3000,     // 210 0X00D2   N
    0x3000,     // 211 0X00D3   N
    0x3000,     // 212 0X00D4   N
    0x3000,     // 213 0X00D5   N
    0x3000,     // 214 0X00D6   N
    0x3000,     // 215 0X00D7   N
    0x3000,     // 216 0X00D8   N
    0x3000,     // 217 0X00D9   N
    0x3000,     // 218 0X00DA   N
    0x3000,     // 219 0X00DB   N
    0x3000,     // 220 0X00DC   N
    0x3000,     // 221 0X00DD   N
    0x3000,     // 222 0X00DE   N
    0x3000,     // 223 0X00DF   N
    0x3000,     // 224 0X00E0   N
    0x3000,     // 225 0X00E1   N
    0x3000,     // 226 0X00E2   N
    0x3000,     // 227 0X00E3   N
    0x3000,     // 228 0X00E4   N
    0x3000,     // 229 0X00E5   N
    0x3000,     // 230 0X00E6   N
    0x3000,     // 231 0X00E7   N
    0x3000,     // 232 0X00E8   N
    0x3000,     // 233 0X00E9   N
    0x3000,     // 234 0X00EA   N
    0x3000,     // 235 0X00EB   N
    0x3000,     // 236 0X00EC   N
    0x3000,     // 237 0X00ED   N
    0x3000,     // 238 0X00EE   N
    0x3000,     // 239 0X00EF   N
    0x3000,     // 240 0X00F0   N
    0x3000,     // 241 0X00F1   N
    0x3000,     // 242 0X00F2   N
    0x3000,     // 243 0X00F3   N
    0x3000,     // 244 0X00F4   N
    0x3000,     // 245 0X00F5   N
    0x3000,     // 246 0X00F6   N
    0x3000,     // 247 0X00F7   N
    0x3000,     // 248 0X00F8   N
    0x3000,     // 249 0X00F9   N
    0x3000,     // 250 0X00FA   N
    0x3000,     // 251 0X00FB   N
    0x3000,     // 252 0X00FC   N
    0x3000,     // 253 0X00FD   N
    0x3000,     // 254 0X00FE   N
    0x3000,     // 255 0X00FF   N
    0x3000,     // 256 0X0100   N
    0x3000,     // 257 0X0101   N
    0x3000,     // 258 0X0102   N
    0x3000,     // 259 0X0103   N
    0x3000,     // 260 0X0104   N
    0x3000,     // 261 0X0105   N
    0x3000,     // 262 0X0106   N
    0x3000,     // 263 0X0107   N
    0x3000,     // 264 0X0108   N
    0x3000,     // 265 0X0109   N
    0x3000,     // 266 0X010A   N
    0x3000,     // 267 0X010B   N
    0x3000,     // 268 0X010C   N
    0x3000,     // 269 0X010D   N
    0x3000,     // 270 0X010E   N
    0x3000,     // 271 0X010F   N
    0x3000,     // 272 0X0110   N
    0x3000,     // 273 0X0111   N
    0x3000,     // 274 0X0112   N
    0x3000,     // 275 0X0113   N
    0x3000,     // 276 0X0114   N
    0x3000,     // 277 0X0115   N
    0x3000,     // 278 0X0116   N
    0x3000,     // 279 0X0117   N
    0x3000,     // 280 0X0118   N
    0x3000,     // 281 0X0119   N
    0x3000,     // 282 0X011A   N
    0x3000,     // 283 0X011B   N
    0x3000,     // 284 0X011C   N
    0x3000,     // 285 0X011D   N
    0x3000,     // 286 0X011E   N
    0x3000,     // 287 0X011F   N
    0x3000,     // 288 0X0120   N
    0x3000,     // 289 0X0121   N
    0x3000,     // 290 0X0122   N
    0x3000,     // 291 0X0123   N
    0x3000,     // 292 0X0124   N
    0x3000,     // 293 0X0125   N
    0x3000,     // 294 0X0126   N
    0x3000,     // 295 0X0127   N
    0x3000,     // 296 0X0128   N
    0x3000,     // 297 0X0129   N
    0x3000,     // 298 0X012A   N
    0x3000,     // 299 0X012B   N
    0x3000,     // 300 0X012C   N
    0x3000,     // 301 0X012D   N
    0x3000,     // 302 0X012E   N
    0x3000,     // 303 0X012F   N
    0x3000,     // 304 0X0130   N
    0x3000,     // 305 0X0131   N
    0x3000,     // 306 0X0132   N
    0x3000,     // 307 0X0133   N
    0x3000,     // 308 0X0134   N
    0x3000,     // 309 0X0135   N
    0x3000,     // 310 0X0136   N
    0x3000,     // 311 0X0137   N
    0x3000,     // 312 0X0138   N
    0x3000,     // 313 0X0139   N
    0x3000,     // 314 0X013A   N
    0x3000,     // 315 0X013B   N
    0x3000,     // 316 0X013C   N
    0x3000,     // 317 0X013D   N
    0x3000,     // 318 0X013E   N
    0x3000,     // 319 0X013F   N
    0x3000,     // 320 0X0140   N
    0x3000,     // 321 0X0141   N
    0x3000,     // 322 0X0142   N
    0x3000,     // 323 0X0143   N
    0x3000,     // 324 0X0144   N
    0x3000,     // 325 0X0145   N
    0x3000,     // 326 0X0146   N
    0x3000,     // 327 0X0147   N
    0x3000,     // 328 0X0148   N
    0x3000,     // 329 0X0149   N
    0x3000,     // 330 0X014A   N
    0x3000,     // 331 0X014B   N
    0x3000,     // 332 0X014C   N
    0x3000,     // 333 0X014D   N
    0x3000,     // 334 0X014E   N
    0x3000,     // 335 0X014F   N
    0x3000,     // 336 0X0150   N
    0x3000,     // 337 0X0151   N
    0x3000,     // 338 0X0152   N
    0x3000,     // 339 0X0153   N
    0x3000,     // 340 0X0154   N
    0x3000,     // 341 0X0155   N
    0x3000,     // 342 0X0156   N
    0x3000,     // 343 0X0157   N
    0x3000,     // 344 0X0158   N
    0x3000,     // 345 0X0159   N
    0x3000,     // 346 0X015A   N
    0x3000,     // 347 0X015B   N
    0x3000,     // 348 0X015C   N
    0x3000,     // 349 0X015D   N
    0x3000,     // 350 0X015E   N
    0x3000,     // 351 0X015F   N
    0x3000,     // 352 0X0160   N
    0x3000,     // 353 0X0161   N
    0x3000,     // 354 0X0162   N
    0x3000,     // 355 0X0163   N
    0x3000,     // 356 0X0164   N
    0x3000,     // 357 0X0165   N
    0x3000,     // 358 0X0166   N
    0x3000,     // 359 0X0167   N
    0x3000,     // 360 0X0168   N
    0x3000,     // 361 0X0169   N
    0x3000,     // 362 0X016A   N
    0x3000,     // 363 0X016B   N
    0x3000,     // 364 0X016C   N
    0x3000,     // 365 0X016D   N
    0x3000,     // 366 0X016E   N
    0x3000,     // 367 0X016F   N
    0x3000,     // 368 0X0170   N
    0x3000,     // 369 0X0171   N
    0x3000,     // 370 0X0172   N
    0x3000,     // 371 0X0173   N
    0x3000,     // 372 0X0174   N
    0x3000,     // 373 0X0175   N
    0x3000,     // 374 0X0176   N
    0x3000,     // 375 0X0177   N
    0x3000,     // 376 0X0178   N
    0x3000,     // 377 0X0179   N
    0x3000,     // 378 0X017A   N
    0x3000,     // 379 0X017B   N
    0x3000,     // 380 0X017C   N
    0x3000,     // 381 0X017D   N
    0x3000,     // 382 0X017E   N
    0x3000,     // 383 0X017F   N
    0x3000,     // 384 0X0180   N
    0x3000,     // 385 0X0181   N
    0x3000,     // 386 0X0182   N
    0x3000,     // 387 0X0183   N
    0x3000,     // 388 0X0184   N
    0x3000,     // 389 0X0185   N
    0x3000,     // 390 0X0186   N
    0x3000,     // 391 0X0187   N
    0x3000,     // 392 0X0188   N
    0x3000,     // 393 0X0189   N
    0x3000,     // 394 0X018A   N
    0x3000,     // 395 0X018B   N
    0x3000,     // 396 0X018C   N
    0x3000,     // 397 0X018D   N
    0x3000,     // 398 0X018E   N
    0x3000,     // 399 0X018F   N
    0x3000,     // 400 0X0190   N
    0x3000,     // 401 0X0191   N
    0x3000,     // 402 0X0192   N
    0x3000,     // 403 0X0193   N
    0x3000,     // 404 0X0194   N
    0x3000,     // 405 0X0195   N
    0x3000,     // 406 0X0196   N
    0x3000,     // 407 0X0197   N
    0x3000,     // 408 0X0198   N
    0x3000,     // 409 0X0199   N
    0x3000,     // 410 0X019A   N
    0x3000,     // 411 0X019B   N
    0x3000,     // 412 0X019C   N
    0x3000,     // 413 0X019D   N
    0x3000,     // 414 0X019E   N
    0x3000,     // 415 0X019F   N
    0x3000,     // 416 0X01A0   N
    0x3000,     // 417 0X01A1   N
    0x3000,     // 418 0X01A2   N
    0x3000,     // 419 0X01A3   N
    0x3000,     // 420 0X01A4   N
    0x3000,     // 421 0X01A5   N
    0x3000,     // 422 0X01A6   N
    0x3000,     // 423 0X01A7   N
    0x3000,     // 424 0X01A8   N
    0x3000,     // 425 0X01A9   N
    0x3000,     // 426 0X01AA   N
    0x3000,     // 427 0X01AB   N
    0x3000,     // 428 0X01AC   N
    0x3000,     // 429 0X01AD   N
    0x3000,     // 430 0X01AE   N
    0x3000,     // 431 0X01AF   N
    0x3000,     // 432 0X01B0   N
    0x3000,     // 433 0X01B1   N
    0x3000,     // 434 0X01B2   N
    0x3000,     // 435 0X01B3   N
    0x3000,     // 436 0X01B4   N
    0x3000,     // 437 0X01B5   N
    0x3000,     // 438 0X01B6   N
    0x3000,     // 439 0X01B7   N
    0x3000,     // 440 0X01B8   N
    0x3000,     // 441 0X01B9   N
    0x3000,     // 442 0X01BA   N
    0x3000,     // 443 0X01BB   N
    0x3000,     // 444 0X01BC   N
    0x3000,     // 445 0X01BD   N
    0x3000,     // 446 0X01BE   N
    0x3000,     // 447 0X01BF   N
    0x3000,     // 448 0X01C0   N
    0x3000,     // 449 0X01C1   N
    0x3000,     // 450 0X01C2   N
    0x3000,     // 451 0X01C3   N
    0x3000,     // 452 0X01C4   N
    0x3000,     // 453 0X01C5   N
    0x3000,     // 454 0X01C6   N
    0x3000,     // 455 0X01C7   N
    0x3000,     // 456 0X01C8   N
    0x3000,     // 457 0X01C9   N
    0x3000,     // 458 0X01CA   N
    0x3000,     // 459 0X01CB   N
    0x3000,     // 460 0X01CC   N
    0x3000,     // 461 0X01CD   N
    0x3000,     // 462 0X01CE   N
    0x3000,     // 463 0X01CF   N
    0x3000,     // 464 0X01D0   N
    0x3000,     // 465 0X01D1   N
    0x3000,     // 466 0X01D2   N
    0x3000,     // 467 0X01D3   N
    0x3000,     // 468 0X01D4   N
    0x3000,     // 469 0X01D5   N
    0x3000,     // 470 0X01D6   N
    0x3000,     // 471 0X01D7   N
    0x3000,     // 472 0X01D8   N
    0x3000,     // 473 0X01D9   N
    0x3000,     // 474 0X01DA   N
    0x3000,     // 475 0X01DB   N
    0x3000,     // 476 0X01DC   N
    0x3000,     // 477 0X01DD   N
    0x3000,     // 478 0X01DE   N
    0x3000,     // 479 0X01DF   N
    0x3000,     // 480 0X01E0   N
    0x3000,     // 481 0X01E1   N
    0x3000,     // 482 0X01E2   N
    0x3000,     // 483 0X01E3   N
    0x3000,     // 484 0X01E4   N
    0x3000,     // 485 0X01E5   N
    0x3000,     // 486 0X01E6   N
    0x3000,     // 487 0X01E7   N
    0x3000,     // 488 0X01E8   N
    0x3000,     // 489 0X01E9   N
    0x3000,     // 490 0X01EA   N
    0x3000,     // 491 0X01EB   N
    0x3000,     // 492 0X01EC   N
    0x3000,     // 493 0X01ED   N
    0x3000,     // 494 0X01EE   N
    0x3000,     // 495 0X01EF   N
    0x3000,     // 496 0X01F0   N
    0x3000,     // 497 0X01F1   N
    0x3000,     // 498 0X01F2   N
    0x3000,     // 499 0X01F3   N
    0x3000,     // 500 0X01F4   N
    0x3000,     // 501 0X01F5   N
    0x3000,     // 502 0X01F6   N
    0x3000,     // 503 0X01F7   N
    0x3000,     // 504 0X01F8   N
    0x3000,     // 505 0X01F9   N
    0x3000,     // 506 0X01FA   N
    0x3000,     // 507 0X01FB   N
    0x3000,     // 508 0X01FC   N
    0x3000,     // 509 0X01FD   N
    0x3000,     // 510 0X01FE   N
    0x3000,     // 511 0X01FF   N
};

static STEPREG t_resetRegisters16[REGISTER_SIZE] = // VI16 only.
{
    0x00D7,     //   0 0X0000   S   BOARD_ID
    0x0200,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   N
    0x0000,     //   3 0X0003   N
    0x0000,     //   4 0X0004   N
    0x0000,     //   5 0X0005   N
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   R/W VI_SYNCBUS_CONTROL
    0x2001,     //   9 0X0009   S   VI_CONTROL_STATUS
    0x0000,     //  10 0X000A   S   ALARM_REGISTER
    0x0000,     //  11 0X000B   R/W AVERAGE_DELAY
    0x0000,     //  12 0X000C   R/W AVERAGE_NUMBER
    0x0000,     //  13 0X000D   S   SAMPLE_COUNT
    0x0000,     //  14 0X000E   R/W MUX_CONTROL_REGISTER
    0x0000,     //  15 0X000F   S   TEMPERATURE_REGISTER
    0x0000,     //  16 0X0010   S   ALARM_REGISTER2
    0x00D7,     //  17 0X0011   N
    0x00D7,     //  18 0X0012   N
    0x00D7,     //  19 0X0013   N
    0x00D7,     //  20 0X0014   N
    0x00D7,     //  21 0X0015   N
    0x00D7,     //  22 0X0016   N
    0x00D7,     //  23 0X0017   N
    0x00D7,     //  24 0X0018   N
    0x00D7,     //  25 0X0019   N
    0x00D7,     //  26 0X001A   N
    0x00D7,     //  27 0X001B   N
    0x00D7,     //  28 0X001C   N
    0x00D7,     //  29 0X001D   N
    0x00D7,     //  30 0X001E   N
    0x00D7,     //  31 0X001F   N
    0x0000,     //  32 0X0020   M   DATAFIFO
    0xFFE5,     //  33 0X0021   M   ADC_DIAGNOSTICS
    0xFFE5,     //  34 0X0022   N
    0xFFE5,     //  35 0X0023   N
    0xFFE5,     //  36 0X0024   N
    0xFFE5,     //  37 0X0025   N
    0xFFE5,     //  38 0X0026   N
    0xFFE5,     //  39 0X0027   N
    0xFFE5,     //  40 0X0028   N
    0xFFE5,     //  41 0X0029   N
    0xFFE5,     //  42 0X002A   N
    0xFFE5,     //  43 0X002B   N
    0xFFE5,     //  44 0X002C   N
    0xFFE5,     //  45 0X002D   N
    0xFFE5,     //  46 0X002E   N
    0xFFE5,     //  47 0X002F   N
    0xFFE5,     //  48 0X0030   N
    0xFFE5,     //  49 0X0031   N
    0xFFE5,     //  50 0X0032   N
    0xFFE5,     //  51 0X0033   N
    0xFFE5,     //  52 0X0034   N
    0xFFE5,     //  53 0X0035   N
    0xFFE5,     //  54 0X0036   N
    0xFFE5,     //  55 0X0037   N
    0xFFE5,     //  56 0X0038   N
    0xFFE5,     //  57 0X0039   N
    0xFFE5,     //  58 0X003A   N
    0xFFE5,     //  59 0X003B   N
    0xFFE5,     //  60 0X003C   N
    0xFFE5,     //  61 0X003D   N
    0xFFE5,     //  62 0X003E   N
    0xFFE5,     //  63 0X003F   N
    0x39EA,     //  64 0X0040   N
    0x39EA,     //  65 0X0041   N
    0x39EA,     //  66 0X0042   N
    0x39EA,     //  67 0X0043   N
    0x39EA,     //  68 0X0044   N
    0x39EA,     //  69 0X0045   N
    0x39EA,     //  70 0X0046   N
    0x39EA,     //  71 0X0047   N
    0x39EA,     //  72 0X0048   W   FORCE_RELAYS
    0x39EA,     //  73 0X0049   W   SENSE_RELAYS
    0xFFFF,     //  74 0X004A   R/W CALIBRATION_RELAYS
    0xFFFF,     //  75 0X004B   N        
    0x007F,     //  76 0X004C   R/W ANALOG_BUS_RELAYS
    0x007F,     //  77 0X004D   N
    0x007F,     //  78 0X004E   N
    0x007F,     //  79 0X004F   R/W TMUX_DIAG (B)
    0x007F,     //  80 0X0050   W   CHANNEL_CONTROL 1
    0x007F,     //  81 0X0051   W   CHANNEL_CONTROL 2
    0x007F,     //  82 0X0052   W   CHANNEL_CONTROL 3
    0x007F,     //  83 0X0053   W   CHANNEL_CONTROL 4
    0x007F,     //  84 0X0054   W   CHANNEL_CONTROL 5
    0x007F,     //  85 0X0055   W   CHANNEL_CONTROL 6
    0x007F,     //  86 0X0056   W   CHANNEL_CONTROL 7
    0x007F,     //  87 0X0057   W   CHANNEL_CONTROL 8
    0x007F,     //  88 0X0058   W   CHANNEL_CONTROL 9
    0x007F,     //  89 0X0059   W   CHANNEL_CONTROL 10
    0x007F,     //  90 0X005A   W   CHANNEL_CONTROL 11
    0x007F,     //  91 0X005B   W   CHANNEL_CONTROL 12
    0x007F,     //  92 0X005C   W   CHANNEL_CONTROL 13
    0x007F,     //  93 0X005D   W   CHANNEL_CONTROL 14
    0x007F,     //  94 0X005E   W   CHANNEL_CONTROL 15
    0x007F,     //  95 0X005F   W   CHANNEL_CONTROL 16
    0x007F,     //  96 0X0060   W   FORCE_DAC 1
    0x007F,     //  97 0X0061   W   FORCE_DAC 2
    0x007F,     //  98 0X0062   W   FORCE_DAC 3
    0x007F,     //  99 0X0063   W   FORCE_DAC 4
    0x007F,     // 100 0X0064   W   FORCE_DAC 5
    0x007F,     // 101 0X0065   W   FORCE_DAC 6
    0x007F,     // 102 0X0066   W   FORCE_DAC 7
    0x007F,     // 103 0X0067   W   FORCE_DAC 8
    0x007F,     // 104 0X0068   W   FORCE_DAC 9
    0x007F,     // 105 0X0069   W   FORCE_DAC 10
    0x007F,     // 106 0X006A   W   FORCE_DAC 11
    0x007F,     // 107 0X006B   W   FORCE_DAC 12
    0x007F,     // 108 0X006C   W   FORCE_DAC 13
    0x007F,     // 109 0X006D   W   FORCE_DAC 14
    0x007F,     // 110 0X006E   W   FORCE_DAC 15
    0x007F,     // 111 0X006F   W   FORCE_DAC 16
    0x007F,     // 112 0X0070   W   CLAMP_DAC_BASE  
    0x007F,     // 113 0X0071   W
    0x007F,     // 114 0X0072   W
    0x007F,     // 115 0X0073   W
    0x007F,     // 116 0X0074   N
    0x007F,     // 117 0X0075   N
    0x007F,     // 118 0X0076   N
    0x007F,     // 119 0X0077   N
    0x007F,     // 120 0X0078   N
    0x007F,     // 121 0X0079   N
    0x007F,     // 122 0X007A   N
    0x007F,     // 123 0X007B   N
    0x007F,     // 124 0X007C   N
    0x007F,     // 125 0X007D   N
    0x007F,     // 126 0X007E   N
    0x007F,     // 127 0X007F   N
    0x107F,     // 128 0X0080   W   CMR_DAC_BASE (B)
    0x107F,     // 129 0X0081   W
    0x107F,     // 130 0X0082   W
    0x107F,     // 131 0X0083   W
    0x107F,     // 132 0X0084   W
    0x107F,     // 133 0X0085   W
    0x107F,     // 134 0X0086   W
    0x107F,     // 135 0X0087   W
    0x107F,     // 136 0X0088   W
    0x107F,     // 137 0X0089   W
    0x107F,     // 138 0X008A   W
    0x107F,     // 139 0X008B   W
    0x107F,     // 140 0X008C   W
    0x107F,     // 141 0X008D   W
    0x107F,     // 142 0X008E   W
    0x107F,     // 143 0X008F   W
    0x107F,     // 144 0X0090   N
    0x107F,     // 145 0X0091   N
    0x107F,     // 146 0X0092   N
    0x107F,     // 147 0X0093   N
    0x107F,     // 148 0X0094   N
    0x107F,     // 149 0X0095   N
    0x107F,     // 150 0X0096   N
    0x107F,     // 151 0X0097   N
    0x107F,     // 152 0X0098   N
    0x107F,     // 153 0X0099   N
    0x107F,     // 154 0X009A   N
    0x107F,     // 155 0X009B   N
    0x107F,     // 156 0X009C   N
    0x107F,     // 157 0X009D   N
    0x107F,     // 158 0X009E   N
    0x107F,     // 159 0X009F   N
    0x107F,     // 160 0X00A0   N
    0x107F,     // 161 0X00A1   N
    0x107F,     // 162 0X00A2   N
    0x107F,     // 163 0X00A3   N
    0x107F,     // 164 0X00A4   N
    0x107F,     // 165 0X00A5   N
    0x107F,     // 166 0X00A6   N
    0x107F,     // 167 0X00A7   N
    0x107F,     // 168 0X00A8   N
    0x107F,     // 169 0X00A9   N
    0x107F,     // 170 0X00AA   N
    0x107F,     // 171 0X00AB   N
    0x107F,     // 172 0X00AC   N
    0x107F,     // 173 0X00AD   N
    0x107F,     // 174 0X00AE   N
    0x107F,     // 175 0X00AF   N
    0x107F,     // 176 0X00B0   N
    0x107F,     // 177 0X00B1   N
    0x107F,     // 178 0X00B2   N
    0x107F,     // 179 0X00B3   N
    0x107F,     // 180 0X00B4   N
    0x107F,     // 181 0X00B5   N
    0x107F,     // 182 0X00B6   N
    0x107F,     // 183 0X00B7   N
    0x107F,     // 184 0X00B8   N
    0x107F,     // 185 0X00B9   N
    0x107F,     // 186 0X00BA   N
    0x107F,     // 187 0X00BB   N
    0x107F,     // 188 0X00BC   N
    0x107F,     // 189 0X00BD   N
    0x107F,     // 190 0X00BE   N
    0x107F,     // 191 0X00BF   N
    0x107F,     // 192 0X00C0   N
    0x107F,     // 193 0X00C1   N
    0x107F,     // 194 0X00C2   N
    0x107F,     // 195 0X00C3   N
    0x107F,     // 196 0X00C4   N
    0x107F,     // 197 0X00C5   N
    0x107F,     // 198 0X00C6   N
    0x107F,     // 199 0X00C7   N
    0x107F,     // 200 0X00C8   N
    0x107F,     // 201 0X00C9   N
    0x107F,     // 202 0X00CA   N
    0x107F,     // 203 0X00CB   N
    0x107F,     // 204 0X00CC   N
    0x107F,     // 205 0X00CD   N
    0x107F,     // 206 0X00CE   N
    0x107F,     // 207 0X00CF   N
    0x107F,     // 208 0X00D0   N
    0x107F,     // 209 0X00D1   N
    0x107F,     // 210 0X00D2   N
    0x107F,     // 211 0X00D3   N
    0x107F,     // 212 0X00D4   N
    0x107F,     // 213 0X00D5   N
    0x107F,     // 214 0X00D6   N
    0x107F,     // 215 0X00D7   N
    0x107F,     // 216 0X00D8   N
    0x107F,     // 217 0X00D9   N
    0x107F,     // 218 0X00DA   N
    0x107F,     // 219 0X00DB   N
    0x107F,     // 220 0X00DC   N
    0x107F,     // 221 0X00DD   N
    0x107F,     // 222 0X00DE   N
    0x107F,     // 223 0X00DF   N
    0x107F,     // 224 0X00E0   N
    0x107F,     // 225 0X00E1   N
    0x107F,     // 226 0X00E2   N
    0x107F,     // 227 0X00E3   N
    0x107F,     // 228 0X00E4   N
    0x107F,     // 229 0X00E5   N
    0x107F,     // 230 0X00E6   N
    0x107F,     // 231 0X00E7   N
    0x107F,     // 232 0X00E8   N
    0x107F,     // 233 0X00E9   N
    0x107F,     // 234 0X00EA   N
    0x107F,     // 235 0X00EB   N
    0x107F,     // 236 0X00EC   N
    0x107F,     // 237 0X00ED   N
    0x107F,     // 238 0X00EE   N
    0x107F,     // 239 0X00EF   N
    0x107F,     // 240 0X00F0   N
    0x107F,     // 241 0X00F1   N
    0x107F,     // 242 0X00F2   N
    0x107F,     // 243 0X00F3   N
    0x107F,     // 244 0X00F4   N
    0x107F,     // 245 0X00F5   N
    0x107F,     // 246 0X00F6   N
    0x107F,     // 247 0X00F7   N
    0x107F,     // 248 0X00F8   N
    0x107F,     // 249 0X00F9   N
    0x107F,     // 250 0X00FA   N
    0x107F,     // 251 0X00FB   N
    0x107F,     // 252 0X00FC   N
    0x107F,     // 253 0X00FD   N
    0x107F,     // 254 0X00FE   N
    0x107F,     // 255 0X00FF   N
    0x107F,     // 256 0X0100   N
    0x107F,     // 257 0X0101   N
    0x107F,     // 258 0X0102   N
    0x107F,     // 259 0X0103   N
    0x107F,     // 260 0X0104   N
    0x107F,     // 261 0X0105   N
    0x107F,     // 262 0X0106   N
    0x107F,     // 263 0X0107   N
    0x107F,     // 264 0X0108   N
    0x107F,     // 265 0X0109   N
    0x107F,     // 266 0X010A   N
    0x107F,     // 267 0X010B   N
    0x107F,     // 268 0X010C   N
    0x107F,     // 269 0X010D   N
    0x107F,     // 270 0X010E   N
    0x107F,     // 271 0X010F   N
    0x107F,     // 272 0X0110   N
    0x107F,     // 273 0X0111   N
    0x107F,     // 274 0X0112   N
    0x107F,     // 275 0X0113   N
    0x107F,     // 276 0X0114   N
    0x107F,     // 277 0X0115   N
    0x107F,     // 278 0X0116   N
    0x107F,     // 279 0X0117   N
    0x107F,     // 280 0X0118   N
    0x107F,     // 281 0X0119   N
    0x107F,     // 282 0X011A   N
    0x107F,     // 283 0X011B   N
    0x107F,     // 284 0X011C   N
    0x107F,     // 285 0X011D   N
    0x107F,     // 286 0X011E   N
    0x107F,     // 287 0X011F   N
    0x107F,     // 288 0X0120   N
    0x107F,     // 289 0X0121   N
    0x107F,     // 290 0X0122   N
    0x107F,     // 291 0X0123   N
    0x107F,     // 292 0X0124   N
    0x107F,     // 293 0X0125   N
    0x107F,     // 294 0X0126   N
    0x107F,     // 295 0X0127   N
    0x107F,     // 296 0X0128   N
    0x107F,     // 297 0X0129   N
    0x107F,     // 298 0X012A   N
    0x107F,     // 299 0X012B   N
    0x107F,     // 300 0X012C   N
    0x107F,     // 301 0X012D   N
    0x107F,     // 302 0X012E   N
    0x107F,     // 303 0X012F   N
    0x107F,     // 304 0X0130   N
    0x107F,     // 305 0X0131   N
    0x107F,     // 306 0X0132   N
    0x107F,     // 307 0X0133   N
    0x107F,     // 308 0X0134   N
    0x107F,     // 309 0X0135   N
    0x107F,     // 310 0X0136   N
    0x107F,     // 311 0X0137   N
    0x107F,     // 312 0X0138   N
    0x107F,     // 313 0X0139   N
    0x107F,     // 314 0X013A   N
    0x107F,     // 315 0X013B   N
    0x107F,     // 316 0X013C   N
    0x107F,     // 317 0X013D   N
    0x107F,     // 318 0X013E   N
    0x107F,     // 319 0X013F   N
    0x107F,     // 320 0X0140   N
    0x107F,     // 321 0X0141   N
    0x107F,     // 322 0X0142   N
    0x107F,     // 323 0X0143   N
    0x107F,     // 324 0X0144   N
    0x107F,     // 325 0X0145   N
    0x107F,     // 326 0X0146   N
    0x107F,     // 327 0X0147   N
    0x107F,     // 328 0X0148   N
    0x107F,     // 329 0X0149   N
    0x107F,     // 330 0X014A   N
    0x107F,     // 331 0X014B   N
    0x107F,     // 332 0X014C   N
    0x107F,     // 333 0X014D   N
    0x107F,     // 334 0X014E   N
    0x107F,     // 335 0X014F   N
    0x107F,     // 336 0X0150   N
    0x107F,     // 337 0X0151   N
    0x107F,     // 338 0X0152   N
    0x107F,     // 339 0X0153   N
    0x107F,     // 340 0X0154   N
    0x107F,     // 341 0X0155   N
    0x107F,     // 342 0X0156   N
    0x107F,     // 343 0X0157   N
    0x107F,     // 344 0X0158   N
    0x107F,     // 345 0X0159   N
    0x107F,     // 346 0X015A   N
    0x107F,     // 347 0X015B   N
    0x107F,     // 348 0X015C   N
    0x107F,     // 349 0X015D   N
    0x107F,     // 350 0X015E   N
    0x107F,     // 351 0X015F   N
    0x107F,     // 352 0X0160   N
    0x107F,     // 353 0X0161   N
    0x107F,     // 354 0X0162   N
    0x107F,     // 355 0X0163   N
    0x107F,     // 356 0X0164   N
    0x107F,     // 357 0X0165   N
    0x107F,     // 358 0X0166   N
    0x107F,     // 359 0X0167   N
    0x107F,     // 360 0X0168   N
    0x107F,     // 361 0X0169   N
    0x107F,     // 362 0X016A   N
    0x107F,     // 363 0X016B   N
    0x107F,     // 364 0X016C   N
    0x107F,     // 365 0X016D   N
    0x107F,     // 366 0X016E   N
    0x107F,     // 367 0X016F   N
    0x107F,     // 368 0X0170   N
    0x107F,     // 369 0X0171   N
    0x107F,     // 370 0X0172   N
    0x107F,     // 371 0X0173   N
    0x107F,     // 372 0X0174   N
    0x107F,     // 373 0X0175   N
    0x107F,     // 374 0X0176   N
    0x107F,     // 375 0X0177   N
    0x107F,     // 376 0X0178   N
    0x107F,     // 377 0X0179   N
    0x107F,     // 378 0X017A   N
    0x107F,     // 379 0X017B   N
    0x107F,     // 380 0X017C   N
    0x107F,     // 381 0X017D   N
    0x107F,     // 382 0X017E   N
    0x107F,     // 383 0X017F   N
    0x107F,     // 384 0X0180   N
    0x107F,     // 385 0X0181   N
    0x107F,     // 386 0X0182   N
    0x107F,     // 387 0X0183   N
    0x107F,     // 388 0X0184   N
    0x107F,     // 389 0X0185   N
    0x107F,     // 390 0X0186   N
    0x107F,     // 391 0X0187   N
    0x107F,     // 392 0X0188   N
    0x107F,     // 393 0X0189   N
    0x107F,     // 394 0X018A   N
    0x107F,     // 395 0X018B   N
    0x107F,     // 396 0X018C   N
    0x107F,     // 397 0X018D   N
    0x107F,     // 398 0X018E   N
    0x107F,     // 399 0X018F   N
    0x107F,     // 400 0X0190   N
    0x107F,     // 401 0X0191   N
    0x107F,     // 402 0X0192   N
    0x107F,     // 403 0X0193   N
    0x107F,     // 404 0X0194   N
    0x107F,     // 405 0X0195   N
    0x107F,     // 406 0X0196   N
    0x107F,     // 407 0X0197   N
    0x107F,     // 408 0X0198   N
    0x107F,     // 409 0X0199   N
    0x107F,     // 410 0X019A   N
    0x107F,     // 411 0X019B   N
    0x107F,     // 412 0X019C   N
    0x107F,     // 413 0X019D   N
    0x107F,     // 414 0X019E   N
    0x107F,     // 415 0X019F   N
    0x107F,     // 416 0X01A0   N
    0x107F,     // 417 0X01A1   N
    0x107F,     // 418 0X01A2   N
    0x107F,     // 419 0X01A3   N
    0x107F,     // 420 0X01A4   N
    0x107F,     // 421 0X01A5   N
    0x107F,     // 422 0X01A6   N
    0x107F,     // 423 0X01A7   N
    0x107F,     // 424 0X01A8   N
    0x107F,     // 425 0X01A9   N
    0x107F,     // 426 0X01AA   N
    0x107F,     // 427 0X01AB   N
    0x107F,     // 428 0X01AC   N
    0x107F,     // 429 0X01AD   N
    0x107F,     // 430 0X01AE   N
    0x107F,     // 431 0X01AF   N
    0x107F,     // 432 0X01B0   N
    0x107F,     // 433 0X01B1   N
    0x107F,     // 434 0X01B2   N
    0x107F,     // 435 0X01B3   N
    0x107F,     // 436 0X01B4   N
    0x107F,     // 437 0X01B5   N
    0x107F,     // 438 0X01B6   N
    0x107F,     // 439 0X01B7   N
    0x107F,     // 440 0X01B8   N
    0x107F,     // 441 0X01B9   N
    0x107F,     // 442 0X01BA   N
    0x107F,     // 443 0X01BB   N
    0x107F,     // 444 0X01BC   N
    0x107F,     // 445 0X01BD   N
    0x107F,     // 446 0X01BE   N
    0x107F,     // 447 0X01BF   N
    0x107F,     // 448 0X01C0   N
    0x107F,     // 449 0X01C1   N
    0x107F,     // 450 0X01C2   N
    0x107F,     // 451 0X01C3   N
    0x107F,     // 452 0X01C4   N
    0x107F,     // 453 0X01C5   N
    0x107F,     // 454 0X01C6   N
    0x107F,     // 455 0X01C7   N
    0x107F,     // 456 0X01C8   N
    0x107F,     // 457 0X01C9   N
    0x107F,     // 458 0X01CA   N
    0x107F,     // 459 0X01CB   N
    0x107F,     // 460 0X01CC   N
    0x107F,     // 461 0X01CD   N
    0x107F,     // 462 0X01CE   N
    0x107F,     // 463 0X01CF   N
    0x107F,     // 464 0X01D0   N
    0x107F,     // 465 0X01D1   N
    0x107F,     // 466 0X01D2   N
    0x107F,     // 467 0X01D3   N
    0x107F,     // 468 0X01D4   N
    0x107F,     // 469 0X01D5   N
    0x107F,     // 470 0X01D6   N
    0x107F,     // 471 0X01D7   N
    0x107F,     // 472 0X01D8   N
    0x107F,     // 473 0X01D9   N
    0x107F,     // 474 0X01DA   N
    0x107F,     // 475 0X01DB   N
    0x107F,     // 476 0X01DC   N
    0x107F,     // 477 0X01DD   N
    0x107F,     // 478 0X01DE   N
    0x107F,     // 479 0X01DF   N
    0x107F,     // 480 0X01E0   N
    0x107F,     // 481 0X01E1   N
    0x107F,     // 482 0X01E2   N
    0x107F,     // 483 0X01E3   N
    0x107F,     // 484 0X01E4   N
    0x107F,     // 485 0X01E5   N
    0x107F,     // 486 0X01E6   N
    0x107F,     // 487 0X01E7   N
    0x107F,     // 488 0X01E8   N
    0x107F,     // 489 0X01E9   N
    0x107F,     // 490 0X01EA   N
    0x107F,     // 491 0X01EB   N
    0x107F,     // 492 0X01EC   N
    0x107F,     // 493 0X01ED   N
    0x107F,     // 494 0X01EE   N
    0x107F,     // 495 0X01EF   N
    0x107F,     // 496 0X01F0   N
    0x107F,     // 497 0X01F1   N
    0x107F,     // 498 0X01F2   N
    0x107F,     // 499 0X01F3   N
    0x107F,     // 500 0X01F4   N
    0x107F,     // 501 0X01F5   N
    0x107F,     // 502 0X01F6   N
    0x107F,     // 503 0X01F7   N
    0x107F,     // 504 0X01F8   N
    0x107F,     // 505 0X01F9   N
    0x107F,     // 506 0X01FA   N
    0x107F,     // 507 0X01FB   N
    0x107F,     // 508 0X01FC   N
    0x107F,     // 509 0X01FD   N
    0x107F,     // 510 0X01FE   N
    0x107F,     // 511 0X01FF   N
};

void StiViBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    if (GetNumberOfChannels() == 8)
        memcpy(rs, t_resetRegisters8, REGISTER_SIZE * sizeof(STEPREG));
    else if (GetNumberOfChannels() == 16)
        memcpy(rs, t_resetRegisters16, REGISTER_SIZE * sizeof(STEPREG));
}
