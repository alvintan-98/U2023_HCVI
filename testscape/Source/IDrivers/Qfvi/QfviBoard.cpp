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

#include "QfviBoard.h"
#include "manager/TesterBusIf.h"

#include <climits>

#define QFVI_BOARD_VERSION 2

using namespace LTXC;
//---------------------------------------------------------------------------

StiQfviBoard::StiQfviBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
	m_QfviPinsCount = (!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) ? QFVIX_PINS : QFVI_PINS;
	int i;
	for (i=0;i<m_QfviPinsCount;i++) {
		ResetMeasureTags(i);
		ResetFifoQueue  (i);
		memset (m_fifo[i].m_measureTags, 0xFF, sizeof(m_fifo[i].m_measureTags));
		memset (m_fifo[i].m_fifoQueue,   0xFF, sizeof(m_fifo[i].m_fifoQueue));
	}
	ResetRegisterShadow  ();
}

StiQfviBoard::StiQfviBoard (const StiQfviBoard& source)
{
    *this = source;
}

StiQfviBoard& StiQfviBoard::operator = (const StiQfviBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    m_QfviPinsCount = source.m_QfviPinsCount;
    return *this;
}

StiQfviBoard::~StiQfviBoard ()
{
}

void StiQfviBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiQfviBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiHcoviBoard, CObject, 0x0001)
void StiQfviBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + QFVI_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > QFVI_BOARD_VERSION)
            MakeFileError ("Qfvi Board", OEMTESTER_VERSION + QFVI_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiQfviBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiQfviBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiQfviBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiQfviBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x000000FC, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiQfviBoard::IsRegisterIllegal (UINT regAddress)
{
	
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_notLegalMask[regAddress / 32] & registerMask;
		
    return FALSE;
}

BOOL StiQfviBoard::IsRegisterNoShadow (UINT regAddress)
{
	return TRUE;
}

BOOL StiQfviBoard::IsRegisterMustShadow (UINT regAddress)
{
    return FALSE;
}

void StiQfviBoard::ResetRegisterShadow()
{
	/*
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
	*/
}

void StiQfviShadow::ResetChannelState(QfviChannelState& chs)
{
	int j;
	chs.m_forceDac		    =  0.0;
	chs.m_clampHiDac	        =  0.00000468;
	chs.m_clampLoDac	        = -0.00000468;
	chs.m_clampVHiDac	        =  25.;
	chs.m_clampVLoDac	        = -25.;
	chs.m_clampIHiDac	        =  0.00000468;
	chs.m_clampILoDac	        = -0.00000468;
/*
	chs.measurePeriod       = SAMPLE_PERIOD_MINIMUM;
	chs.lastMeasurePeriod   = SAMPLE_PERIOD_MINIMUM;
	chs.forceDacParallel    = 0.0;
*/
	chs.m_averageCount        = 1;
	chs.m_measureSamples      = 1;
	chs.m_gated		        = FALSE;
	chs.m_range		        = QFVI_RANGE_60V;
	chs.m_clampRange		= QFVI_RANGE_5UA;
	chs.m_iClampRange          = QFVI_RANGE_5UA;
	chs.m_iClampLastRange          = QFVI_RANGE_5UA;
	chs.m_vClampRange          = QFVI_RANGE_60V;
	chs.m_measureRange 		= QFVI_RANGE_60V;
	chs.m_measureFilter		= FALSE;
	chs.m_lastMeasure	        = INVALID_FLOAT;
	chs.m_lastVoltageMeasure	= INVALID_FLOAT;
	chs.m_lastCurrentMeasure	= INVALID_FLOAT;

	chs.m_lastMeasureRange	        = QFVI_RANGE_NO_CHANGE;
	chs.m_lastVoltageMeasureRange	= QFVI_RANGE_NO_CHANGE;
	chs.m_lastCurrentMeasureRange	= QFVI_RANGE_NO_CHANGE;
	chs.m_lastMeasureMode     = QFVI_MODE_VOLTAGE;
	chs.m_lastMeasurePeriod   = SAMPLE_PERIOD_MINIMUM;
	chs.m_measureMode	        = QFVI_MODE_VOLTAGE;
	chs.m_measurePeriod       = SAMPLE_PERIOD_MINIMUM;
	chs.m_mode		        = QFVI_MODE_VOLTAGE;
	chs.m_gateSource        = QFVI_CPU;
	chs.m_gateOffMode       = QFVI_GATEOFF_LOW_Z;
	chs.m_connection	    = QFVI_DISCONNECTED;
	//chs.m_modulationSource    = QFVI_DISCONNECTED;
	chs.m_switchMode	    = QFVI_GATE_SWITCH;
	chs.m_measureSetupMode  = QFVI_INTERNAL;
	chs.m_measureIsSetup    = FALSE;
	chs.m_measureSyncbusLine = SYNCBUS_LINE_DISABLED;
	chs.m_clampAlarms       = QFVI_CLAMP_ALARM_NONE;
    chs.m_gateAlarms        = QFVI_GATE_ALARM_NONE;
    chs.m_TransientAlarms   = QFVI_TRANSIENT_ALARM_NONE;
    chs.m_TransientVImode   = QFVI_MODE_VOLTAGE;
    chs.m_TransientLimMode  = QFVI_TRANSIENT_TRIP_BOTH;
    chs.m_TransientHighLimit = QFVI_MAX_VOLTAGE;
    chs.m_TransientLowLimit = -QFVI_MAX_VOLTAGE;
    chs.m_TransientEnable   = FALSE;
	chs.m_posRail        	= 1.0;
	chs.m_negRail        	= -1.0;
	chs.m_posRailDac       	= 10.0;
	chs.m_negRailDac       	= -10.0;
	chs.m_railSwitch        = QFVI_RAIL_ZERO;
	chs.m_railAutoMode      = TRUE;
	chs.m_ampMeterCompensation = FALSE;
	chs.m_disableExpertDutyCycle = FALSE;
	chs.m_modulation = FALSE;

	for (j = 0 ; j < QFVI_RELAY_LAST; j++)
		chs.m_relays[j] = QFVI_RELAY_OPEN;

	chs.m_clampAlarmPlus      = FALSE;
	chs.m_clampAlarmMinus      = FALSE;
	chs.m_temperatureAlarm      = FALSE;
	chs.m_dutyAlarm      = FALSE;
	chs.m_TransientAlarmHigh = FALSE;
	chs.m_TransientAlarmLow = FALSE;
	//chs.m_interconnectMode = QFVI_CONNECT_INDEPENDENT;
	strcpy(chs.m_interconnectMode, "d1i1");
	strcpy(chs.m_interconnectText, "Independent");
	chs.m_masterChannel = 0;
	chs.m_interconnectChannelNumber = 0;
	chs.m_iShareMasterChannel = 0;

	chs.gateOnTime = 0;
	chs.gateTriggerMode = QFVI_EDGE;
	chs.gateSyncbusLine = SYNCBUS_LINE_DISABLED;
	chs.m_bandwidth = 5000;
	chs.m_loopGain = 0;

	chs.m_ic_forceDac = 0.0;
	chs.m_ic_clampHiDac = 0.00000468;
	chs.m_ic_clampLoDac = -0.00000468;
    chs.m_ic_clampRange = QFVI_RANGE_5UA;
    chs.m_ic_range = 60.0;
    chs.m_ic_measureRange = 60.0;     // Voltage only.
	chs.m_ic_posRail = 1.0;
	chs.m_ic_negRail = -1.0;
	chs.m_ic_lastVoltageMeasure	= INVALID_FLOAT;
	chs.m_ic_lastCurrentMeasure	= INVALID_FLOAT;
	chs.m_ic_lastMeasureRange	        = QFVI_RANGE_NO_CHANGE;
	chs.m_ic_lastVoltageMeasureRange	        = QFVI_RANGE_NO_CHANGE;
	chs.m_ic_lastCurrentMeasureRange	        = QFVI_RANGE_NO_CHANGE;
}

void StiQfviShadow::SetEmptyChannelState(QfviChannelState& chs)
{
	int j;
	chs.m_forceDac		    =  TR_NO_FLOAT;
	chs.m_clampHiDac	        =  TR_NO_FLOAT;
	chs.m_clampLoDac	        = TR_NO_FLOAT;
	chs.m_clampVHiDac	        =  TR_NO_FLOAT;
	chs.m_clampVLoDac	        = TR_NO_FLOAT;
	chs.m_clampIHiDac	        =  TR_NO_FLOAT;
	chs.m_clampILoDac	        = TR_NO_FLOAT;
	chs.m_averageCount        = TR_NO_INT;
	chs.m_measureSamples      = TR_NO_INT;
	chs.m_gated		        = TR_NO_SHORT;
	chs.m_range		        = QFVI_RANGE_NO_CHANGE;
	chs.m_clampRange		= QFVI_RANGE_NO_CHANGE;
	chs.m_iClampRange          = QFVI_RANGE_NO_CHANGE;
	chs.m_iClampLastRange       = QFVI_RANGE_NO_CHANGE;
	chs.m_vClampRange          = QFVI_RANGE_NO_CHANGE;
	chs.m_measureRange 		= QFVI_RANGE_NO_CHANGE;
	chs.m_measureFilter		= TR_NO_SHORT;
	chs.m_lastMeasure	        = TR_NO_FLOAT;
	chs.m_lastVoltageMeasure	= TR_NO_FLOAT;
	chs.m_lastCurrentMeasure	= TR_NO_FLOAT;

	chs.m_lastMeasureRange	        = QFVI_RANGE_NO_CHANGE;
	chs.m_lastVoltageMeasureRange	= QFVI_RANGE_NO_CHANGE;
	chs.m_lastCurrentMeasureRange	= QFVI_RANGE_NO_CHANGE;
	chs.m_lastMeasureMode     = QFVI_MODE_NO_CHANGE;
	chs.m_lastMeasurePeriod   = TR_NO_FLOAT;
	chs.m_measureMode	        = QFVI_MODE_NO_CHANGE;
	chs.m_measurePeriod       = TR_NO_FLOAT;
	chs.m_mode		        = QFVI_MODE_NO_CHANGE;
	chs.m_gateSource        = QFVI_GATE_SOURCE_NO_CHANGE;
	chs.m_gateOffMode       = QFVI_GATEOFF_MODE_NO_CHANGE;
	chs.m_connection	    = QFVI_CONNECTION_MODE_NO_CHANGE;
	//chs.m_modulationSource    = QFVI_DISCONNECTED;
	chs.m_switchMode	    = QFVI_SWITCH_MODE_NO_CHANGE;
	chs.m_measureSetupMode  = QFVI_MEASURE_MODE_NO_CHANGE;
	chs.m_measureIsSetup    = TR_NO_SHORT;
	chs.m_measureSyncbusLine = SYNCBUS_LINE_DISABLED; // ??
	chs.m_clampAlarms       = QFVI_CLAMP_ALARM_STATE_NO_CHANGE;
    chs.m_gateAlarms        = QFVI_GATE_ALARM_STATE_NO_CHANGE;
    chs.m_TransientAlarms   = QFVI_TRANSIENT_STATE_NO_CHANGE;
    chs.m_TransientVImode   = QFVI_MODE_NO_CHANGE;
    chs.m_TransientLimMode  = QFVI_TRANSIENT_TRIP_NO_CHANGE;
    chs.m_TransientHighLimit = TR_NO_FLOAT;
    chs.m_TransientLowLimit = TR_NO_FLOAT;
    chs.m_TransientEnable   = TR_NO_SHORT;
	chs.m_posRail        	= TR_NO_FLOAT;
	chs.m_negRail        	= TR_NO_FLOAT;
	chs.m_posRailDac        	= TR_NO_FLOAT;
	chs.m_negRailDac        	= TR_NO_FLOAT;
	chs.m_railSwitch        = QFVI_RAIL_LAST;
	chs.m_railAutoMode      = TR_NO_SHORT;
	chs.m_ampMeterCompensation = TR_NO_SHORT;
	chs.m_disableExpertDutyCycle = TR_NO_SHORT;
	chs.m_modulation = TR_NO_SHORT;

	for (j = 0 ; j < QFVI_RELAY_LAST; j++)
		chs.m_relays[j] = QFVI_RELAY_NO_CHANGE;

	chs.m_clampAlarmPlus      = TR_NO_SHORT;
	chs.m_clampAlarmMinus      = TR_NO_SHORT;
	chs.m_temperatureAlarm      = TR_NO_SHORT;
	chs.m_dutyAlarm      = TR_NO_SHORT;
	chs.m_TransientAlarmHigh = TR_NO_SHORT;
	chs.m_TransientAlarmLow = TR_NO_SHORT;
	//chs.m_interconnectMode = QFVI_INTERCONNECT_MODE_NO_CHANGE;
	// We will not update any changes in interconnect mode
	strcpy(chs.m_interconnectMode, "d1i1");
	strcpy(chs.m_interconnectText, "Independent");
	chs.m_masterChannel = 0;
	chs.m_interconnectChannelNumber = 0;
	chs.m_iShareMasterChannel = 0;

	chs.gateOnTime = TR_NO_INT;
	chs.gateTriggerMode = QFVI_GATE_TRIG_MODE_NO_CHANGE;
	chs.gateSyncbusLine = SYNCBUS_LINE_DISABLED; // ??
	chs.m_bandwidth = TR_NO_FLOAT;
	chs.m_loopGain = TR_NO_FLOAT;

	chs.m_ic_forceDac = TR_NO_FLOAT;
	chs.m_ic_clampHiDac = TR_NO_FLOAT;
	chs.m_ic_clampLoDac = TR_NO_FLOAT;
    chs.m_ic_clampRange = QFVI_RANGE_NO_CHANGE;
    chs.m_ic_range = TR_NO_FLOAT;
    chs.m_ic_measureRange = TR_NO_FLOAT;     // Voltage only.
	chs.m_ic_posRail = TR_NO_FLOAT;
	chs.m_ic_negRail = TR_NO_FLOAT;
	chs.m_ic_lastVoltageMeasure	= TR_NO_FLOAT;
	chs.m_ic_lastCurrentMeasure	= TR_NO_FLOAT;
	chs.m_ic_lastMeasureRange = QFVI_RANGE_NO_CHANGE;     
	chs.m_ic_lastVoltageMeasureRange = QFVI_RANGE_NO_CHANGE;
	chs.m_ic_lastCurrentMeasureRange = QFVI_RANGE_NO_CHANGE;

}

#define UPDATE_CHANNEL(AA,VAL) 	if (chs.AA != (VAL)) m_hs->channelStatus[pin].AA = chs.AA;

void StiQfviShadow::UpdateChannelState(UINT pin, QfviChannelState& chs)
{	
	int j;
	if (!m_hs)
		return;
	UPDATE_CHANNEL(m_forceDac,TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampHiDac	        ,  TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampLoDac	        , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampVHiDac	        ,  TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampVLoDac	        , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampIHiDac	        ,  TR_NO_FLOAT)
	UPDATE_CHANNEL(m_clampILoDac	        , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_averageCount        , TR_NO_INT)
	UPDATE_CHANNEL(m_measureSamples      , TR_NO_INT)
	UPDATE_CHANNEL(m_gated		        , TR_NO_SHORT)
	UPDATE_CHANNEL(m_range		        , QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_clampRange		, QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_iClampRange          , QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_iClampLastRange          , QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_vClampRange          , QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_measureRange 		, QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_measureFilter		, TR_NO_SHORT)
	UPDATE_CHANNEL(m_lastMeasure	        , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_lastVoltageMeasure	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_lastCurrentMeasure	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_lastMeasureRange	        , QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_lastVoltageMeasureRange	, QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_lastCurrentMeasureRange	, QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_lastMeasureMode     , QFVI_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_lastMeasurePeriod   , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_measureMode	        , QFVI_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_measurePeriod       , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_mode		        , QFVI_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_gateSource        , QFVI_GATE_SOURCE_NO_CHANGE)
	UPDATE_CHANNEL(m_gateOffMode       , QFVI_GATEOFF_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_connection	    , QFVI_CONNECTION_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_switchMode	    , QFVI_SWITCH_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_measureSetupMode  , QFVI_MEASURE_MODE_NO_CHANGE)
	UPDATE_CHANNEL(m_measureIsSetup    , TR_NO_SHORT)
	UPDATE_CHANNEL(m_measureSyncbusLine , SYNCBUS_LINE_DISABLED) // ??
	UPDATE_CHANNEL(m_clampAlarms       , QFVI_CLAMP_ALARM_STATE_NO_CHANGE)
    UPDATE_CHANNEL(m_gateAlarms        , QFVI_GATE_ALARM_STATE_NO_CHANGE)
    UPDATE_CHANNEL(m_TransientAlarms   , QFVI_TRANSIENT_STATE_NO_CHANGE)
    UPDATE_CHANNEL(m_TransientVImode   , QFVI_MODE_NO_CHANGE)
    UPDATE_CHANNEL(m_TransientLimMode  , QFVI_TRANSIENT_TRIP_NO_CHANGE)
    UPDATE_CHANNEL(m_TransientHighLimit, TR_NO_FLOAT)
    UPDATE_CHANNEL(m_TransientLowLimit , TR_NO_FLOAT)
    UPDATE_CHANNEL(m_TransientEnable   , TR_NO_SHORT)
	UPDATE_CHANNEL(m_posRail        	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_negRail        	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_posRailDac        	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_negRailDac        	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_railSwitch        , QFVI_RAIL_LAST)
	UPDATE_CHANNEL(m_railAutoMode      , TR_NO_SHORT)
	UPDATE_CHANNEL(m_ampMeterCompensation , TR_NO_SHORT)
	UPDATE_CHANNEL(m_disableExpertDutyCycle , TR_NO_SHORT)
	UPDATE_CHANNEL(m_modulation , TR_NO_SHORT)

	for (j = 0; j < QFVI_RELAY_LAST; j++)
		UPDATE_CHANNEL(m_relays[j] , QFVI_RELAY_NO_CHANGE)

	UPDATE_CHANNEL(m_clampAlarmPlus      , TR_NO_SHORT)
	UPDATE_CHANNEL(m_clampAlarmMinus      , TR_NO_SHORT)
	UPDATE_CHANNEL(m_temperatureAlarm      , TR_NO_SHORT)
	UPDATE_CHANNEL(m_dutyAlarm      , TR_NO_SHORT)
	UPDATE_CHANNEL(m_TransientAlarmHigh, TR_NO_SHORT);
	UPDATE_CHANNEL(m_TransientAlarmLow, TR_NO_SHORT);
	//UPDATE_CHANNEL(m_interconnectMode , QFVI_INTERCONNECT_MODE_NO_CHANGE)
	// We will not update any changes in interconnect mode
	UPDATE_CHANNEL(gateOnTime , TR_NO_INT)
	UPDATE_CHANNEL(gateTriggerMode , QFVI_GATE_TRIG_MODE_NO_CHANGE)
	UPDATE_CHANNEL(gateSyncbusLine , SYNCBUS_LINE_DISABLED) 
	UPDATE_CHANNEL(m_bandwidth , TR_NO_FLOAT) 
	UPDATE_CHANNEL(m_loopGain , TR_NO_FLOAT) 

	UPDATE_CHANNEL(m_ic_forceDac , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_clampHiDac , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_clampLoDac , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_clampRange , +QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_ic_range , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_measureRange , TR_NO_FLOAT)    
	UPDATE_CHANNEL(m_ic_posRail , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_negRail , TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_lastVoltageMeasure	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_lastCurrentMeasure	, TR_NO_FLOAT)
	UPDATE_CHANNEL(m_ic_lastMeasureRange , +QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_ic_lastVoltageMeasureRange , +QFVI_RANGE_NO_CHANGE)
	UPDATE_CHANNEL(m_ic_lastCurrentMeasureRange , +QFVI_RANGE_NO_CHANGE)
}

void StiQfviShadow::UpdateShadow(QfviHardwareStatus* hs)
{
	if (!hs)
		return;
	if (hs->m_key != QFVI_HS_KEY) 
		return;
	int i;
	for (i = 0 ; i < m_QfviPinsCount ; i++)
	{
		UpdateChannelState(i,hs->channelStatus[i]);
	}
}

StiQfviShadow::StiQfviShadow ()
{     
    int i;
	m_QfviPinsCount = (!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) ? QFVIX_PINS : QFVI_PINS;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = QFVI_HS_KEY;
	m_recordingSequence = FALSE;
	m_seqHsSentToSequence = FALSE;
	m_sequenceHs = NULL;
    for (i = 0 ; i < m_QfviPinsCount ; i++)
    {
		QfviChannelState& chs  = m_altHs.channelStatus[i];
        ResetChannelState(chs);
    }
}

StiQfviShadow::StiQfviShadow (const StiQfviShadow& source)
{
    *this = source;
}

StiQfviShadow& StiQfviShadow::operator = (const StiQfviShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    m_QfviPinsCount = source.m_QfviPinsCount;
    return *this;
}

StiQfviShadow::~StiQfviShadow ()
{
}
QfviHardwareStatus* StiQfviShadow::GetHs (void) 
{    
	if (m_recordingSequence && m_sequenceHs) 
		return m_sequenceHs;
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiQfviShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == QFVI_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiQfviShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (QfviHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

const QfviChannelState& StiQfviShadow::GetHwChannel(UINT pin) const
{
	if (m_hs)
	{
		return m_hs->channelStatus[pin];
	}
	else 
		return m_altHs.channelStatus[pin];
}

const QfviChannelState& StiQfviShadow::GetChannel(UINT pin) const
{
	if (m_recordingSequence && m_sequenceHs) 
		return m_sequenceHs->channelStatus[pin];

    if (m_hs)
    {
        if (m_testState)
            return *m_testState;
        else
            return m_hs->channelStatus[pin];
    }
    else 
        return m_altHs.channelStatus[pin];
}

QfviChannelState* StiQfviShadow::GetChannelPtr(UINT pin)
{
    QfviChannelState* chs = &m_altHs.channelStatus[pin];
	if (m_recordingSequence && m_sequenceHs) 
		return &m_sequenceHs->channelStatus[pin];

    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
		
        if (m_testState)
            chs = m_testState;
    }
    return chs;
}
QfviChannelState* StiQfviShadow::GetChannelStatePtr(UINT pin)
{
    QfviChannelState* chs = &m_altHs.channelStatus[pin];
	if (m_recordingSequence && m_sequenceHs) 
		chs =  &m_sequenceHs->channelStatus[pin];
	else if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

////////////////////////////////////////////////////////////////////////////

bool StiQfviCalibration::isPHXTester()
{
	return (!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
}

StiQfviCalibration::StiQfviCalibration ()
{
	m_QfviPinsCount = isPHXTester() ? QFVIX_PINS : QFVI_PINS;
	int i,j;
    for (i = 0 ; i < m_QfviPinsCount ; i++)
    {
        for (j = 0 ; j < QFVI_RANGE_MAX ; j++)
        {
            SetForceGain                (i, j, 1.0);
            SetForceOffset              (i, j, 0.0);
            SetMeasureGain              (i, j, 1.0);
            SetMeasureOffset            (i, j, 0.0);
            if (isPHXTester())
            {
            	SetTransientDetectHighGain  (i, j, 1.0);
            	SetTransientDetectHighOffset(i, j, 0.0);
            	SetTransientDetectLowGain   (i, j, 1.0);
            	SetTransientDetectLowOffset (i, j, 0.0);
            }
			SetLowZOffset 	            (i, j, 0x8000);
			SetHighZOffset 	            (i, j, 0x8000);
        }
		for (j=0; j < QFVI_RAIL_MAX; j++) {
			SetPowerSupplyGain  (i, j, 1.0);
			SetPowerSupplyOffset(i, j, 0.0);
		}
    }
}

StiQfviCalibration::StiQfviCalibration (const StiQfviCalibration& source)
{
    *this = source;
}

StiQfviCalibration& StiQfviCalibration::operator = (const StiQfviCalibration& source)
{
	m_QfviPinsCount = source.m_QfviPinsCount;
	int i,j;
    for (i = 0 ; i < m_QfviPinsCount ; i++)
    {
        for (j = 0 ; j < QFVI_RANGE_MAX ; j++)
        {
            SetForceGain                (i, j, source.GetForceGain            (i, j));
            SetForceOffset              (i, j, source.GetForceOffset          (i, j));
            SetMeasureGain              (i, j, source.GetMeasureGain          (i, j));
            SetMeasureOffset            (i, j, source.GetMeasureOffset        (i, j));
            if (isPHXTester())
            {
            	SetTransientDetectHighGain  (i, j, source.GetTransientDetectHighGain  (i, j));
            	SetTransientDetectHighOffset(i, j, source.GetTransientDetectHighOffset(i, j));
            	SetTransientDetectLowGain   (i, j, source.GetTransientDetectLowGain   (i, j));
            	SetTransientDetectLowOffset (i, j, source.GetTransientDetectLowOffset (i, j));
            }
        }
		for (j = 0 ; j < QFVI_RAIL_MAX ; j++)
		{
			SetPowerSupplyGain  (i, j, source.GetPowerSupplyGain(i,j));
			SetPowerSupplyOffset(i, j, source.GetPowerSupplyOffset(i,j));
		}
    }
    return *this;
}

StiQfviCalibration::~StiQfviCalibration ()
{
}

void StiQfviCalibration::Serialize(CArchive& ar)
{
	int i,j;
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + QFVI_BOARD_VERSION;

		for (i = 0 ; i < m_QfviPinsCount ; i++)
        {
            for (j = 0 ; j < QFVI_RANGE_MAX ; j++)
            {
                ar << GetForceGain            (i, j);
                ar << GetForceOffset          (i, j);
                ar << GetMeasureGain          (i, j);
                ar << GetMeasureOffset        (i, j);
                if (isPHXTester() && ((j == QFVI_RANGE_60V) || (j >= QFVI_RANGE_5A)))
                {
                	ar << GetTransientDetectHighGain  (i, j);
                	ar << GetTransientDetectHighOffset(i, j);
                	ar << GetTransientDetectLowGain   (i, j);
                	ar << GetTransientDetectLowOffset (i, j);
                }
            }
			for (j = 0 ; j < QFVI_RAIL_MAX ; j++)
			{
				ar << GetPowerSupplyGain    (i, j);
				ar << GetPowerSupplyOffset  (i, j);
			}
        }
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > QFVI_BOARD_VERSION)
            MakeFileError ("Qfvi Board Calibration", OEMTESTER_VERSION + QFVI_BOARD_VERSION, version); 

		for (i = 0 ; i < m_QfviPinsCount ; i++)
        {
            for (j = 0 ; j < QFVI_RANGE_MAX ; j++)
            {
                ar >> m_forceSet          [i][j].gain  ;
                ar >> m_forceSet          [i][j].offset;
                ar >> m_measureSet        [i][j].gain  ;
                ar >> m_measureSet        [i][j].offset;
                if (isPHXTester() && ((j == QFVI_RANGE_60V) || (j >= QFVI_RANGE_5A)))
                {
                	ar >> m_transientDetectHighSet[i][j].gain  ;
                	ar >> m_transientDetectHighSet[i][j].offset;
                	ar >> m_transientDetectLowSet[i][j].gain  ;
                	ar >> m_transientDetectLowSet[i][j].offset;
                }
            }
			for (j = 0 ; j < QFVI_RAIL_MAX ; j++)
			{
				ar >> m_powerSupplySet[i][j].gain;
				ar >> m_powerSupplySet[i][j].offset;
			}
        }
	}
}
/*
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
*/
void StiQfviCalibration::SerializeTextOut(CStdioFile& outFile)
{
	/*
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
	*/
	outFile.WriteString("No calibrtation implemented yet.\n");
}

int StiQfviCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/
/*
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
			if (sscanf(tmp," %d %s %lf %lf %lf %lf",&ri,rangeString,&rForceGain,&rForceOffset,&rMeasureGain,&rMeasureOffset)!=6)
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
		    	if (sscanf(tmp," %d %s %lf %lf",&ri,rangeString,&rMeasureGain,&rMeasureOffset)!=4)
			        return 1;
                rj = StringToRangeEnum(rangeString);
                if (((i+1)!=ri) || (j!=rj)) return 1;
		    	SetParallelMeasureGain  (i, j, k, rMeasureGain);
			    SetParallelMeasureOffset(i, j, k, rMeasureOffset);
            }
		}
	    inFile.ReadString(tmp, 512);	  
	}
	*/
    return 0;
}

void StiQfviShadow::SetIClamps (UINT pin, double iClampHi, double iClampLo, QFVI_RANGES iClampRange) 
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_clampIHiDac = iClampHi;
    chs->m_clampILoDac = iClampLo;
	if (chs->m_mode == QFVI_MODE_VOLTAGE) {
		chs->m_clampHiDac = iClampHi;
		chs->m_clampLoDac = iClampLo;
		chs->m_ic_clampHiDac = iClampHi;
		chs->m_ic_clampLoDac = iClampLo;
	}

    if (iClampRange != QFVI_RANGE_NO_CHANGE)
	{
        chs->m_iClampRange  = iClampRange;
		chs->m_iClampLastRange  = iClampRange;
		if (chs->m_mode == QFVI_MODE_VOLTAGE)
		{
			chs->m_clampRange  = iClampRange;
			chs->m_ic_clampRange  = iClampRange;
		}
		if (chs->m_mode == QFVI_MODE_CURRENT)
		{
			chs->m_range = iClampRange;
		}
	}
}

void StiQfviShadow::SetVClamps (UINT pin, double vClampHi, double vClampLo, QFVI_RANGES vClampRange) 
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_clampVHiDac = vClampHi;
    chs->m_clampVLoDac = vClampLo;
	if (chs->m_mode == QFVI_MODE_CURRENT) 
	{
		chs->m_clampHiDac = vClampHi;
		chs->m_clampLoDac = vClampLo;
		chs->m_ic_clampHiDac = vClampHi;
		chs->m_ic_clampLoDac = vClampLo;
	}
	if (vClampRange != QFVI_RANGE_NO_CHANGE)
	{
		chs->m_vClampRange  = vClampRange;
		if (chs->m_mode == QFVI_MODE_CURRENT) 
		{
			chs->m_clampRange  = vClampRange;
			chs->m_ic_clampRange  = vClampRange;
		}
	}
}

void StiQfviShadow::SetRelay (UINT pin, QFVI_RELAY_SET set, QFVI_RELAY_COMMAND command)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_relays[set] = command;
}

QFVI_RELAY_COMMAND StiQfviShadow::GetRelay (UINT pin, QFVI_RELAY_SET set) const
{
    return GetChannel(pin).m_relays[set];
}

void StiQfviShadow::SetConnection (UINT pin, QFVI_CONNECTION_MODE connection, QFVI_SWITCH_MODE switchMode)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_connection = connection;
    chs->m_switchMode = switchMode;
}

QFVI_SWITCH_MODE StiQfviShadow::GetSwitchMode (UINT pin) const
{
    return GetChannel(pin).m_switchMode;
}

QFVI_GATEOFF_MODE StiQfviShadow::GetGateOffMode (UINT pin) const
{
    return GetChannel(pin).m_gateOffMode;
}

double StiQfviShadow::GetMeasurePeriod (UINT pin) const
{
    return GetChannel(pin).m_measurePeriod;
}

SYNCBUS_LINE StiQfviShadow::GetMeasureSyncbusLine(UINT pin) const
{
    return GetChannel(pin).m_measureSyncbusLine;
}

void StiQfviShadow::SetMeasureSetup(UINT pin, int measureSamples, QFVI_MEASURE_MODE mode, SYNCBUS_LINE line, double period)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_measureSamples   = measureSamples;
    if (period != INVALID_FLOAT)
        chs->m_measurePeriod = period;
    chs->m_measureSetupMode = mode;
    chs->m_measureSyncbusLine = line;
    chs->m_measureIsSetup   = TRUE;
}

void StiQfviShadow::SetSetMeasure(UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, BOOL filter)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_measureMode = mode;
    chs->m_measureRange = range;
    chs->m_measureFilter = filter;
}

BOOL StiQfviBoard::AddMeasureTag (UINT sequenceTag)
{   // Translate sequence tag to PPVI tag.
//---------------------------------------------------------------------------
// Sequencer Measure Tag Format:  ssssssss XPPPMMMR RRRRSSSS SSSSSSSS
// s = slot, X = spare, P = pin, D = diff pin, M = measure mode, R = measure range, S = sample count.
//---------------------------------------------------------------------------
    UINT pinmask(m_QfviPinsCount == QFVIX_PINS ? 0x00700000 : 0x00300000);
    UINT pin = (sequenceTag & pinmask) >> 20;
    QFVI_CHANNEL_MODE mode = (QFVI_CHANNEL_MODE) ((sequenceTag & 0x000E0000) >> 17);
    QFVI_RANGES range = (QFVI_RANGES) ((sequenceTag & 0x0001F000) >> 12);
	if (mode == QFVI_MODE_NO_CHANGE) // sequence was executed, lets substitute with real setup
	{
		mode = m_shadow.GetHwChannel(pin).m_measureMode;
		if (mode != QFVI_MODE_CURRENT)
			range = m_shadow.GetHwChannel(pin).m_measureRange;
	}
	
	if (range == QFVI_RANGE_NO_CHANGE || range == QFVI_RANGE_AUTO && mode == QFVI_MODE_CURRENT)
		range = m_shadow.GetHwChannel(pin).m_iClampRange; // should be equal to current measure range		

    return AddMeasureTag(pin, mode, range, sequenceTag & 0x00000FFF);
}

UINT StiQfviBoard::AddToMeasurePointer (UINT pointer, UINT increment)
{
    pointer += increment;
    if (pointer >= QFVI_FIFO_SIZE)
        pointer -= QFVI_FIFO_SIZE;
    return pointer;
}

BOOL StiQfviBoard::AddMeasureTag (UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, int samples)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XXXXXXXX MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    QFVI_MEASURE_TAG tag;
    tag = /*(pin << 8) + */(mode << 5) + range;
    for (int i = 0 ; i < samples ; i++)
        if (m_fifo[pin].m_setupSampleCount < QFVI_FIFO_SIZE)
        {
            m_fifo[pin].m_measureTags[m_fifo[pin].m_measureEnd] = tag;
            m_fifo[pin].m_measureEnd = AddToMeasurePointer (m_fifo[pin].m_measureEnd, 1);
            m_fifo[pin].m_setupSampleCount++;
        }
    return TRUE;
}
void StiQfviBoard::ResetMeasureTags (UINT pin)
{
    m_fifo[pin].m_measureStart      = 0;
    m_fifo[pin].m_measureEnd        = 0;
    m_fifo[pin].m_setupSampleCount  = 0;
}

QFVI_MEASURE_TAG StiQfviBoard::GetNextMeasureTag (UINT pin)
{
    QFVI_MEASURE_TAG tag = QFVI_INVALID_MEASURE_TAG;
    if (m_fifo[pin].m_setupSampleCount > 0)
    {
        tag = m_fifo[pin].m_measureTags[m_fifo[pin].m_measureStart];
        m_fifo[pin].m_measureTags[m_fifo[pin].m_measureStart] = QFVI_INVALID_MEASURE_TAG;
        m_fifo[pin].m_measureStart = AddToMeasurePointer (m_fifo[pin].m_measureStart, 1);
        m_fifo[pin].m_setupSampleCount--;
    }
    return tag;
}

BOOL StiQfviBoard::SetFifoCount(UINT pin, int numberFifoSamples, int samples, BOOL waitForFifo_en) //SPR160038
{
    m_numberFifoSamples[pin] = numberFifoSamples;
    m_waitForFifo_en[pin] = waitForFifo_en;
    m_samples[pin] = samples;
    return TRUE;
}

void StiQfviBoard::ResetFifoQueue (UINT pin)
{
    m_fifo[pin].m_fifoStart = 0;
    m_fifo[pin].m_fifoEnd   = 0;
    m_fifo[pin].m_fifoCount = 0;
}
QFVI_RANGES StiQfviShadow::GetMeasureRange (UINT pin) const 
{
    return GetChannel(pin).m_measureRange;
}

QFVI_CHANNEL_MODE StiQfviShadow::GetMeasureMode (UINT pin) const 
{
    return GetChannel(pin).m_measureMode;
}

QFVI_RANGES StiQfviShadow::GetIClampRange (UINT pin) const 
{
    return GetChannel(pin).m_iClampRange;
}

QFVI_RANGES StiQfviShadow::GetIClampLastRange (UINT pin) const 
{
    return GetChannel(pin).m_iClampLastRange;
}

QFVI_RANGES StiQfviShadow::GetVClampRange (UINT pin) const 
{
    return GetChannel(pin).m_vClampRange;
}

QFVI_RANGES StiQfviShadow::GetRange (UINT pin) const 
{
    return GetChannel(pin).m_range;
}

QFVI_CHANNEL_MODE StiQfviShadow::GetMode (UINT pin) const 
{
    return GetChannel(pin).m_mode;
}
void StiQfviShadow::SetGateControl (UINT pin, QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    QfviChannelState* chs = GetChannelPtr(pin);
//    chs->gateSource      = source;
    chs->gateTriggerMode = mode;
    chs->gateSyncbusLine = line;
}

void StiQfviShadow::SetGateTime (UINT pin, double onTime)
{
	QfviChannelState* chs = GetChannelPtr(pin);
	chs->gateOnTime = onTime;
}

void StiQfviShadow::SetPowerRails (UINT pin, double posRail, double negRail, double posRailDac, double negRailDac, QFVI_POWER_RAIL switch_status)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_posRail = posRail;
    chs->m_negRail = negRail;
	chs->m_ic_posRail = posRail;
	chs->m_ic_negRail = negRail;
	chs->m_posRailDac = posRailDac;
	chs->m_negRailDac = negRailDac;
	chs->m_railSwitch = switch_status;

#if 0
	printf( "\t\t\t\t                StiQfviShadow::SetPowerRails ( pin %3d, negRail %8.3f, posRail %8.3f, negRailDac %8.3f, posRailDac %8.3f ) switch_status %3d\n", 
			pin, negRail, posRail, negRailDac, posRailDac, switch_status );
#endif

}

void StiQfviShadow::SetPowerRailsMode (UINT pin, int automatic)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_railAutoMode = automatic;
}

int StiQfviShadow::GetPowerRailsMode (UINT pin)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    return chs->m_railAutoMode;
}

void StiQfviShadow::SetDutyCycleModeOverride (UINT pin, int override) 
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_disableExpertDutyCycle = override;
}

int StiQfviShadow::GetDutyCycleModeOverride (UINT pin) const 
{
    return GetChannel(pin).m_disableExpertDutyCycle;
}

QFVI_POWER_RAIL StiQfviShadow::GetPowerRailSwitch (UINT pin) const
{
	return GetChannel(pin).m_railSwitch;
}

double StiQfviShadow::GetPowerRail(UINT pin, BOOL pos) const
{
	if (pos) 
		return GetChannel(pin).m_posRail;
	else
		return GetChannel(pin).m_negRail;
}

double StiQfviShadow::GetPowerRailDac(UINT pin, BOOL pos) const
{
	if (pos) 
		return GetChannel(pin).m_posRailDac;
	else
		return GetChannel(pin).m_negRailDac;
}
void StiQfviShadow::SetAmpMeterComp (UINT pin, int comp)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_ampMeterCompensation = comp;
}

void StiQfviShadow::SetForce(UINT pin, double force)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_forceDac    = force;
    chs->m_ic_forceDac    = force;
/*
	if (chs->m_mode == QFVI_MODE_CURRENT)
    {
        chs->m_modeParms[QFVI_MODE_CURRENT].m_forceDac = force;
        chs->m_modeParms[PPVI_MODE_CURRENT].m_maxPulsePeriod = MaxPulsePeriod (force);
        chs->m_maxPulsePeriod = chs->m_modeParms[PPVI_MODE_CURRENT].m_maxPulsePeriod;
    }
    else
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_forceDac = force;
*/
}

void StiQfviShadow::SetCalBusGroundDisabled(BOOL in)
{
	m_disableCalBusGround = in;
}

BOOL StiQfviShadow::GetCalBusGroundDisabled()
{
	return m_disableCalBusGround;
}


void StiQfviShadow::SetBandWidth(UINT pin, double bw)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_bandwidth    = bw;
}

void StiQfviShadow::SetLoopGain(UINT pin, double bw)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_loopGain    = bw;
}

int StiQfviShadow::GetGated (UINT pin) const 
{
    return GetChannel(pin).m_gated;
}

void StiQfviShadow::SetModulation  (UINT pin, int mode)
{
	QfviChannelState* chs = GetChannelPtr(pin);
	chs->m_modulation = mode;
}

void StiQfviShadow::SetGated (UINT pin, int in) 
{    
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_gated = in;
}

void StiQfviShadow::SetRange (UINT pin, QFVI_RANGES range, QFVI_CHANNEL_MODE mode)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_range = range;
	if (mode == QFVI_MODE_CURRENT)
	{
		chs->m_iClampRange = range;
		chs->m_clampRange = chs->m_vClampRange;
        chs->m_clampHiDac = chs->m_clampVHiDac;
		chs->m_clampLoDac = chs->m_clampVLoDac;
		chs->m_ic_clampRange = chs->m_vClampRange;
		chs->m_ic_clampHiDac = chs->m_clampVHiDac;
		chs->m_ic_clampLoDac = chs->m_clampVLoDac;

	}
	else if (mode == QFVI_MODE_VOLTAGE)
	{
		chs->m_clampRange = chs->m_iClampRange;
		chs->m_clampHiDac = chs->m_clampIHiDac;
		chs->m_clampLoDac = chs->m_clampILoDac;

		chs->m_ic_clampRange = chs->m_iClampRange;
		chs->m_ic_clampHiDac = chs->m_clampIHiDac;
		chs->m_ic_clampLoDac = chs->m_clampILoDac;
	}

    chs->m_mode = mode;
/*
	chs->m_modeIndex = mode;
    if (mode == PPVI_MODE_CURRENT)
        chs->m_modeParms[PPVI_MODE_CURRENT].m_range = range;
    else
        chs->m_modeParms[PPVI_MODE_VOLTAGE].m_range = range;
*/
}

void StiQfviShadow::SetGateOffMode (UINT pin, QFVI_GATEOFF_MODE mode)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_gateOffMode = mode;
}

void StiQfviShadow::UpdateMeasureValue     (UINT pin, double measuredValue)
{
    QfviChannelState* chs   = GetChannelPtr(pin);
    chs->m_lastMeasure      = measuredValue;    
    if (chs->m_measureMode == QFVI_MODE_CURRENT)
        chs->m_lastCurrentMeasure = measuredValue;       
    else
        chs->m_lastVoltageMeasure = measuredValue;
}


void StiQfviShadow::SetMeasure(UINT pin, double measureValue, QFVI_RANGES range, QFVI_CHANNEL_MODE mode, int average)
{
    QfviChannelState* chs   = GetChannelPtr(pin);
    chs->m_lastMeasure      = measureValue;
    chs->m_lastMeasureRange = range;
	// should be updated on the higher level
	//chs->m_ic_lastMeasureRange = range;
    chs->m_lastMeasureMode  = mode;
    chs->m_averageCount     = average;
    chs->m_lastMeasurePeriod = chs->m_measurePeriod;
    chs->m_measureIsSetup   = FALSE;
    if (chs->m_measureMode == QFVI_MODE_CURRENT)
    {
        chs->m_lastCurrentMeasure = measureValue;
        chs->m_ic_lastCurrentMeasure = measureValue;
        chs->m_lastCurrentMeasureRange = range;
    }
    else
    {
        chs->m_lastVoltageMeasure = measureValue;
        chs->m_ic_lastVoltageMeasure = measureValue;
        chs->m_lastVoltageMeasureRange = range;
    }
 }

QFVI_MEASURE_MODE StiQfviShadow::GetMeasureSetupMode(UINT pin) const
{
	return GetChannel(pin).m_measureSetupMode;
}

void StiQfviShadow::SetClampAlarms (UINT pin, QFVI_CLAMP_ALARM_STATE alarm)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_clampAlarmPlus    = (alarm == QFVI_ALARM_POSITIVE || alarm == QFVI_CLAMP_ALARM_BOTH);
	chs->m_clampAlarmMinus    = (alarm == QFVI_ALARM_NEGATIVE || alarm == QFVI_CLAMP_ALARM_BOTH);
}

void StiQfviShadow::SetGateAlarms (UINT pin, QFVI_GATE_ALARM_STATE alarm)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    chs->m_gateAlarms     = alarm;
	chs->m_temperatureAlarm = (alarm != QFVI_GATE_ALARM_NONE);
	chs->m_dutyAlarm = (alarm == QFVI_ALARM_DUTY || alarm == QFVI_GATE_ALARM_BOTH);
}

// Set Transient Detect alarm flags by mask
void StiQfviShadow::SetTransientDetectAlarms (UINT pin, QFVI_TRANSIENT_ALARM_STATE alarm, QFVI_TRANSIENT_ALARM_STATE mask)
{
    QfviChannelState* chs = GetChannelPtr(pin);
    if (mask & QFVI_ALARM_TRANSIENT_HIGHLIMIT || chs->m_TransientAlarmHigh == TR_NO_SHORT)
        chs->m_TransientAlarmHigh = (alarm & QFVI_ALARM_TRANSIENT_HIGHLIMIT == QFVI_ALARM_TRANSIENT_HIGHLIMIT);
    if (mask & QFVI_ALARM_TRANSIENT_LOWLIMIT || chs->m_TransientAlarmLow == TR_NO_SHORT)
        chs->m_TransientAlarmLow = (alarm & QFVI_ALARM_TRANSIENT_LOWLIMIT == QFVI_ALARM_TRANSIENT_LOWLIMIT);
    if (chs->m_TransientAlarmHigh == FALSE)
    	if (chs->m_TransientAlarmLow == FALSE)
    		chs->m_TransientAlarms = QFVI_TRANSIENT_ALARM_NONE;
    	else
    		chs->m_TransientAlarms = QFVI_ALARM_TRANSIENT_LOWLIMIT;
    else
    	if (chs->m_TransientAlarmLow == FALSE)
    		chs->m_TransientAlarms = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
    	else
    		chs->m_TransientAlarms = QFVI_TRANSIENT_ALARM_BOTH;
}

double  StiQfviShadow::GetForce(UINT pin) const
{
    return GetChannel(pin).m_forceDac;
}
double StiQfviShadow::GetVClampHi          (UINT pin) const
{
    return GetChannel(pin).m_clampVHiDac;
//	return 0;
}

double StiQfviShadow::GetVClampLo          (UINT pin) const
{
    return GetChannel(pin).m_clampVLoDac;
//	return 0;
}

double StiQfviShadow::GetIClampHi          (UINT pin) const
{
    return GetChannel(pin).m_clampIHiDac;
//	return 0;
}

double StiQfviShadow::GetIClampLo          (UINT pin) const
{
    return GetChannel(pin).m_clampILoDac;
//	return 0;
}


void StiQfviShadow::SetInterconnectMode  (UINT pin, const char* mode, int masterChannel, int iShareMaster, int intChanNum)
{
	QfviChannelState* chs = GetChannelPtr(pin);
	if (strlen(mode)<40)
		strcpy(chs->m_interconnectMode, mode);
	else
	{
		ASSERT(0);
		return;
	}
	chs->m_masterChannel=masterChannel;
	chs->m_iShareMasterChannel=iShareMaster;
	chs->m_interconnectChannelNumber=intChanNum;

	// m_interconnectText is limited to 128 symbols !
	strcpy(chs->m_interconnectText, "Unknown");
	if (!strcmp(mode, "d1i1"))
		strcpy(chs->m_interconnectText, "Independent");
	else if (!strcmp(mode, "d1p2i1"))
		strcpy(chs->m_interconnectText, "Parallel 2 channels");
	else if (!strcmp(mode, "d1p3i1"))
		strcpy(chs->m_interconnectText, "Parallel 3 channels");
	else if (!strcmp(mode, "d1p4i1"))
		strcpy(chs->m_interconnectText, "Parallel 4 channels");
	else if (!strcmp(mode, "d1s2i1"))
		strcpy(chs->m_interconnectText, "Serial 2 channels");
	else if (!strcmp(mode, "d1s3i1"))
		strcpy(chs->m_interconnectText, "Serial 3 channels");
	else if (!strcmp(mode, "d1s4i1"))
		strcpy(chs->m_interconnectText, "Serial 4 channels");
	else if (!strcmp(mode, "d1s2p2i1"))
		strcpy(chs->m_interconnectText, "Parallel/Serial 4 channels");
	else if (!strcmp(mode, "d2i1"))
		strcpy(chs->m_interconnectText, "Independent");
	else if (!strcmp(mode, "d2p2i1"))
		strcpy(chs->m_interconnectText, "Parallel 2 channels");
	else if (!strcmp(mode, "d2p3i1"))
		strcpy(chs->m_interconnectText, "Parallel 3 channels");
	else if (!strcmp(mode, "d2p4i1"))
		strcpy(chs->m_interconnectText, "Parallel 4 channels");
	else if (!strcmp(mode, "d2s2i1"))
		strcpy(chs->m_interconnectText, "Serial 2 channels");
	else if (!strcmp(mode, "d2s3i1"))
		strcpy(chs->m_interconnectText, "Serial 3 channels");
	else if (!strcmp(mode, "d2s4i1"))
		strcpy(chs->m_interconnectText, "Serial 4 channels");
	else if (!strcmp(mode, "d2s2p2i1"))
		strcpy(chs->m_interconnectText, "Parallel/Serial 4 channels");

}

const char* StiQfviShadow::GetInterconnectMode (UINT pin) const
{
   return GetChannel(pin).m_interconnectMode;
}
int StiQfviShadow::GetIShareMasterChannel (UINT pin) const
{
	return GetChannel(pin).m_iShareMasterChannel;
}

BOOL StiQfviBoard::SetupSequenceRegisterShadow ()
{
	m_shadow.SetupSequenceShadow();
	return StiTestHeadBoard::SetupSequenceRegisterShadow();
}

void StiQfviBoard::RemoveSequenceRegisterShadow ()
{
	m_shadow.RemoveSequenceShadow();
	return StiTestHeadBoard::RemoveSequenceRegisterShadow();
}

BOOL StiQfviShadow::SetupSequenceShadow()
{
	if (m_hs == NULL)
		return FALSE;
	m_recordingSequence = TRUE;
	if (m_sequenceHs && !m_seqHsSentToSequence)
		delete m_sequenceHs; //shouldn't happen

	int size = sizeof(QfviHardwareStatus)/sizeof(char) + 1;
	m_sequenceHs = (QfviHardwareStatus*)new char[size];
    m_seqHsSentToSequence = FALSE;

	if (!m_sequenceHs) 
		return FALSE; // memory allocation failed

	memset(m_sequenceHs, 0, sizeof(char)*size);

	m_sequenceHs->m_key=QFVI_HS_KEY;
	int i;
	for (i = 0 ; i < m_QfviPinsCount ; i++)
	{
		QfviChannelState& chs  = m_sequenceHs -> channelStatus[i];
		SetEmptyChannelState(chs);
		// We preserve interconnect mode in the sequence
		strcpy(chs.m_interconnectMode, m_hs->channelStatus[i].m_interconnectMode);
		// Preserve force mode in the sequence
		chs.m_mode = m_hs->channelStatus[i].m_mode;
	}
	return TRUE;
}

char* StiQfviShadow::GetSequenceHs()
{
	if (m_sequenceHs) 
		m_seqHsSentToSequence = TRUE;
    return (char*)m_sequenceHs;
}

void StiQfviShadow::RemoveSequenceShadow()
{
	m_recordingSequence = FALSE;
	if (m_sequenceHs && !m_seqHsSentToSequence)
		delete[] m_sequenceHs; //shouldn't happen
	m_sequenceHs = NULL; // If m_seqHsSentToSequence is TRUE the responsibility to free the memory now lies with the Sequencer object
}

// Transient Detect section
void StiQfviShadow::SetTransientDetect (UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode, double highlimit, double lowlimit, int enable)
{
	QfviChannelState* chs = GetChannelPtr(pin);
	chs->m_TransientVImode = VImode;
	chs->m_TransientLimMode = limMode;
	chs->m_TransientHighLimit = highlimit;
	chs->m_TransientLowLimit = lowlimit;
	chs->m_TransientEnable = enable;
}

void StiQfviShadow::SetTransientDetectEnable (UINT pin, int enable)
{
	QfviChannelState* chs = GetChannelPtr(pin);
	chs->m_TransientEnable = enable;
}
QFVI_TRANSIENT_STATUS StiQfviShadow::GetTransientLimMode (UINT pin) const
{
	return GetChannel(pin).m_TransientLimMode;
}

double StiQfviShadow::GetTransientHighLimit (UINT pin) const
{
	return GetChannel(pin).m_TransientHighLimit;
}

double StiQfviShadow::GetTransientLowLimit (UINT pin) const
{
	return GetChannel(pin).m_TransientLowLimit;
}

int StiQfviShadow::GetTransientEnable (UINT pin) const
{
	return GetChannel(pin).m_TransientEnable;
}

// End of Transient Detect section
