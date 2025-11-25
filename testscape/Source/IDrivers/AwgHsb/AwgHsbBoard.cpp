//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage AwgHsb board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "AwgHsbBoard.h"
#include <UTLDriverManager.h>
#include "support_lib/rf_config/RFConfigManager.h"

#define AWGHSB_BOARD_VERSION 0x101
#define P(p)					    AWGHSB_ZERO_BASED_PIN(p)

/*
AWGHSB_WAVEFORM_TYPE::AWGHSB_WAVEFORM_TYPE()
{
    name[0]          ='\0';
    exAddress        = 0;
    inAddress        = 0;
    numPoints        = 0;
    addressReset     = 1;
    repeat           = 0; // play the waveform indefinately
    stopOffset       = 0; //should be equal to numPoints for single waveform
    loopCount        = 1;
    loopBackDma      = 0;
    loopAdress       = 0;
    endTriggered     = FALSE;
    stopImmediate    = FALSE;
    frameFlag        = TRUE;
    stopFlag         = FALSE;
    setFlag          = 0;
    resetFlag        = 0;
    markerEnabled    = FALSE;
    markerSingleShot = FALSE;
    markerAddress    = 0;
    jumpAddress      = 0;   
    syncSlave        = FALSE;
    syncEnabled      = FALSE;
    syncLine         = 0;
}
*/
//---------------------------------------------------------------------------
// Hardware Shadow Member Methods
//---------------------------------------------------------------------------

StiAwgHsbShadow::StiAwgHsbShadow ()
{
    m_hs = NULL;
    m_altHs.m_key = AWGHSB_HS_KEY;
    m_testState = NULL;
    // Initialize hardware status stucture in m_altHs.
    for (int i = 0 ; i < 2 ; i++)
    {
        AwgHsbChannelState& channelState = m_altHs.channelStatus[i];
        channelState.range = 0.0;
        channelState.filter = AWGHSB_FILTER_NONE;
        channelState.gain = 0;
        channelState.patternGain = 1.0;
        channelState.connection = AWGHSB_CONN_NONE;
        channelState.usrCoaxConnected =  FALSE; 
        channelState.sysCoaxConnected = FALSE;
        channelState.calCoaxConnected = FALSE;
	channelState.offset = AWGHSB_OFFSET_NONE;
        channelState.state = AWGHSB_IDLE;
        for(int j = 0; j <= AWGHSB_TRIG_MUX; j++)
            channelState.trigger[j] = AWGHSB_TRIGGER_CPU;
        channelState.loopCount = 0;
        channelState.master = FALSE;
        for(int j = 0; j < AWGHSB_SYNC_TRIGGER; j++)
            channelState.syncCon[j] = SYNCBUS_LINE_DISABLED;
        //SetClockMode(i,FALSE);
        channelState.clockMode = FALSE;
        channelState.sampleRate = AWGHSB_DEFAULT_CLOCK_FREQ;
        channelState.sineFreq = AWGHSB_DEFAULT_CLOCK_FREQ;
        channelState.sinePhase = 0.0;
        channelState.divVal = 1;
        channelState.interpolationRatio = 0;
        channelState.loFrequency = 0.0;
        channelState.DUCFlag = FALSE;
        channelState.seqDualStart = FALSE;
        channelState.seqFlag = 0;
        channelState.holdLastValFlag = FALSE;   
        channelState.dcOnStopVal = 0.0; 
        channelState.staticDc = 0.0; 
        channelState.selectedWaveform = -1;
        channelState.selectedClearMarker = 0;
        channelState.selectedJumpPattern = 0;
        channelState.selectedNumPoints = 0;
        channelState.markerLine = SYNCBUS_LINE_DISABLED;
    }
}

StiAwgHsbShadow::StiAwgHsbShadow (const StiAwgHsbShadow& source)
{
    *this = source;
}

StiAwgHsbShadow& StiAwgHsbShadow::operator = (const StiAwgHsbShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiAwgHsbShadow::~StiAwgHsbShadow ()
{
}

AwgHsbHardwareStatus* StiAwgHsbShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiAwgHsbShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == AWGHSB_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiAwgHsbShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (AwgHsbHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//-------------------------
// "SET" shadow functions
//-------------------------
void StiAwgHsbShadow::SetClockFreq (double freq)
{
/*
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->awgHsbStatus.clockFreq = freq;
 */
    AwgHsbChannelState* chs;
    chs = GetChannelPtr(AWGHSB_CHAN_1);
    chs->clockFreq = freq;
    chs = GetChannelPtr(AWGHSB_CHAN_2);
    chs->clockFreq = freq;
}

void StiAwgHsbShadow::SetExtendedModeFlag (BOOL flag )
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(AWGHSB_CHAN_1)].extendedModeFlag = flag;
    hs->channelStatus[P(AWGHSB_CHAN_2)].extendedModeFlag = flag;

}

void StiAwgHsbShadow::SetSeqStartModeFlag (UINT pin, BOOL flag )
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].seqDualStart = flag;
}
void StiAwgHsbShadow::SetSeqFlag (UINT pin, USHORT flag )
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].seqFlag = flag;
}

void StiAwgHsbShadow::SetSampleRateModeFlag (BOOL flag )
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(AWGHSB_CHAN_1)].sampleRateModeFlag = flag;
    hs->channelStatus[P(AWGHSB_CHAN_2)].sampleRateModeFlag = flag;
}
void StiAwgHsbShadow::SetSampleRate (UINT pin, double sampleRate)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].sampleRate = sampleRate;
}
void StiAwgHsbShadow::SetLoFrequency (UINT pin, double loFreq)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].loFrequency = loFreq;
}
void StiAwgHsbShadow::SetSineFreq (UINT pin, double freq)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].sineFreq = freq;
}
void StiAwgHsbShadow::SetSinePhase (UINT pin, double phase)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].sinePhase = phase;
}
void StiAwgHsbShadow::SetDivVal (UINT pin, UINT divVal)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].divVal = divVal;
}

void StiAwgHsbShadow::SetInterpolationRatio (UINT pin, UINT ratio)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].interpolationRatio = ratio;
}
void StiAwgHsbShadow::SetDUCFlag (UINT pin, BOOL flag)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].DUCFlag = flag;
}
void StiAwgHsbShadow::SetInvertQ (UINT pin, BOOL flag)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].invertQ = flag;
}
void StiAwgHsbShadow::SetHoldLastValFlag (UINT pin, BOOL flag)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].holdLastValFlag = flag;
}
void StiAwgHsbShadow::SetDcOnStop (UINT pin, double val)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].dcOnStopVal = val;
}
void StiAwgHsbShadow::SetStaticDc (UINT pin, double val)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].staticDc = val;
}
void StiAwgHsbShadow::SetMarkerLine (UINT pin, SYNCBUS_LINE line)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[P(pin)].markerLine = line;
}
void StiAwgHsbShadow::SetSelectedClock (AWGHSB_CLKSEL clkSel)
{
/*
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsbStatus.clockSelect = clkSel;
 */
    AwgHsbChannelState* chs;
    chs = GetChannelPtr(AWGHSB_CHAN_1);
    chs->sampleClock = clkSel;
    chs = GetChannelPtr(AWGHSB_CHAN_2);
    chs->sampleClock = clkSel;
}

void StiAwgHsbShadow::SetRange  (UINT pin, double range)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].range = range;
}

void StiAwgHsbShadow::SetConnection (UINT pin, AWGHSB_CONN_TYPE connection)
{
    AwgHsbHardwareStatus* hs = &m_altHs;

    if (m_hs)
        hs = m_hs;

        hs->channelStatus[P(pin)].connection = connection;
}
void StiAwgHsbShadow::SetUserCoax (UINT pin, BOOL userCoax)
{
    AwgHsbHardwareStatus* hs = &m_altHs;

    if (m_hs)
        hs = m_hs;
    
    hs->channelStatus[P(pin)].usrCoaxConnected = userCoax;       
}
void StiAwgHsbShadow::SetSystemCoax (UINT pin, BOOL sysCoax)
{
    AwgHsbHardwareStatus* hs = &m_altHs;

    if (m_hs)
        hs = m_hs;
    
    hs->channelStatus[P(pin)].sysCoaxConnected = sysCoax;       
}
void StiAwgHsbShadow::SetCalCoax (UINT pin, BOOL calCoax)
{
    AwgHsbHardwareStatus* hs = &m_altHs;

    if (m_hs)
        hs = m_hs;
    
    hs->channelStatus[P(pin)].calCoaxConnected = calCoax;       
}
void StiAwgHsbShadow::SetFilter(UINT pin, AWGHSB_FILTER filter)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].filter = filter;
}

void StiAwgHsbShadow::SetMarkerState(UINT pin, BOOL enabled)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].markerEnabled = enabled;
}

void StiAwgHsbShadow::SetTrigger(UINT pin, AWGHSB_TRIGGER_MUX trigMux, AWGHSB_TRIGGER trigger)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[P(pin)].trigger[trigMux] = trigger;
}

void StiAwgHsbShadow::SetReference(UINT pin, AWGHSB_OFFSET_TYPE reference)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].reference = reference;
}



void StiAwgHsbShadow::SetVcoDivider(STEPREG value)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsbStatus.vcoDivider = value;

}

void StiAwgHsbShadow::SetClkDivider(STEPREG value)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsbStatus.clkDivider = value;
}

void StiAwgHsbShadow::SetBoardRev(UINT rev)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsbStatus.boardRev = rev;
}
void StiAwgHsbShadow::SetPatternGain(UINT pin, float gain)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].patternGain = gain;
}
void StiAwgHsbShadow::SetGain(UINT pin, UINT gain)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].gain = gain;
}

void StiAwgHsbShadow::SetOffset(UINT pin, float offset)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].offset = offset;
}

void StiAwgHsbShadow::SetWaveformOffset(UINT pin, UINT offset)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].waveformOffset = offset;
}

void StiAwgHsbShadow::SetSelectedNumPoints(UINT pin, UINT pointCount)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].selectedNumPoints = pointCount;
}
/*
void StiAwgHsbShadow::SetMaxPoint(UINT pin, float maxPoint)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].lastMaxPointEntered = maxPoint;
}

void StiAwgHsbShadow::SetMinPoint(UINT pin, float minPoint)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].lastMinPointEntered = minPoint;
}
*/
void StiAwgHsbShadow::SetSyncLineInUse (SYNCBUS_LINE thisLine, BOOL inUse)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	if (thisLine <= SYNCBUS_LINE_8)
		hs->awgHsbStatus.syncBusLinesInUse[thisLine] = inUse;
}

void StiAwgHsbShadow::SetSyncCon (UINT pin, AWGHSB_SYNC_CONNECT syncConnection, SYNCBUS_LINE syncLine)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
        if(syncConnection == AWGHSB_SYNC_TRIGGER)
        {
            for(int i = 0; i < AWGHSB_SYNC_TRIGGER; i++)
                hs->channelStatus[P(pin)].syncCon[i] = syncLine;
        }
        else
            hs->channelStatus[P(pin)].syncCon[syncConnection] = syncLine;
}


void StiAwgHsbShadow::SetState (UINT pin, AWGHSB_STATE state)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].state = state;
}


void StiAwgHsbShadow::SetLoopCount (UINT pin, USHORT loopCount)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].loopCount = loopCount;
}


void StiAwgHsbShadow::SetSyncbusMasterState   (UINT pin, BOOL state)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].master = state;
}
void StiAwgHsbShadow::SetAttenuation  (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator ,AWGHSB_ATTENUATION_TYPE attenuation)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].atten[attenuator] = attenuation;
}

AWGHSB_ATTENUATION_TYPE StiAwgHsbShadow::GetAttenuation  (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin-1].atten[attenuator]);
}
void StiAwgHsbShadow::SetSelectedWaveform (UINT pin, int idx)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].selectedWaveform = idx;
}
void StiAwgHsbShadow::SetClearMarkerName (UINT pin, const char *name)
{
    if(name != NULL)
    {
        AwgHsbHardwareStatus* hs = &m_altHs;
        if (m_hs)
            hs = m_hs;
    
        strcpy(hs->channelStatus[pin-1].clearMarkerName, name);
    }
}
void StiAwgHsbShadow::SetSelectedClearMarker (UINT pin, UINT idx)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].selectedClearMarker = idx;
}
void StiAwgHsbShadow::SetSelectedJumpPattern (UINT pin, UINT idx)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].selectedJumpPattern = idx;
}
int StiAwgHsbShadow::GetAttenuationVal  (UINT pin, AWGHSB_ATTENUATOR_TYPE attenuator)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    AWGHSB_ATTENUATION_TYPE atten;
    int attenVal = -1;
    atten = hs->channelStatus[pin-1].atten[attenuator];
    if (atten == AWGHSB_ATTEN_0DB)
        attenVal = 0;
    else if(atten == AWGHSB_ATTEN_3DB)
        attenVal = -3;
    else if(atten == AWGHSB_ATTEN_6DB)
        attenVal = -6;
    else if(atten == AWGHSB_ATTEN_9DB)
        attenVal = -9;
    return attenVal;
}

void StiAwgHsbShadow::SetOffsetDac  (UINT pin, float value)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].offsetDac = value;
}

float StiAwgHsbShadow::GetOffsetDac  (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin-1].offsetDac);
}

void StiAwgHsbShadow::SetOffsetDacBits  (UINT pin, UINT bits)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].offsetDacBits = bits;
}

UINT StiAwgHsbShadow::GetOffsetDacBits  (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin-1].offsetDacBits);
}

void StiAwgHsbShadow::SetCompDac  (UINT pin, AWGHSB_COMPDAC_TYPE dac, float value)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].compDac[dac] = value;
}

float StiAwgHsbShadow::GetCompDac  (UINT pin, AWGHSB_COMPDAC_TYPE dac)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin-1].compDac[dac]);
}

void StiAwgHsbShadow::SetCompDacBits  (UINT pin, AWGHSB_COMPDAC_TYPE dac, UINT bits)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin-1].compDacBits[dac] = bits;
}

UINT StiAwgHsbShadow::GetCompDacBits  (UINT pin, AWGHSB_COMPDAC_TYPE dac)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin-1].compDacBits[dac]);
}

void StiAwgHsbShadow::SetPinNumber (UINT pin, int pinNumber)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    hs->channelStatus[P(pin)].pinNumber = pinNumber;
//    ViChannelState* chs = GetChannelPtr(pin);
//    chs->pinNumber = pinNumber;
}
void StiAwgHsbShadow::SetClockMode (UINT pin, BOOL mode)
{
    AwgHsbChannelState* chs = GetChannelPtr(pin);
    chs->clockMode = mode;
}

void StiAwgHsbShadow::SetAllGdtOutputRelays (UINT pin, AWGHSB_RELAY_STATE state)
{
    for(int relay = (int)AWGHSB_DUT_POS_RELAY; relay <= (int)AWGHSB_CAL_COAX_RELAY; relay++)
        SetGdtRelay(pin,(AWGHSB_GDT_RELAY)relay,state);
}
void StiAwgHsbShadow::SetGdtRelay (UINT pin, AWGHSB_GDT_RELAY relay, AWGHSB_RELAY_STATE state)
{
    AwgHsbChannelState* chs = GetChannelPtr(pin);
    chs->gdtRelays[relay] = state;
}
//--------------------------
// "GET" shadow functions
//--------------------------
void StiAwgHsbShadow::SetTestState (UINT pin, AwgHsbChannelState* testState)
{
    m_testState = testState;
}

const AwgHsbChannelState& StiAwgHsbShadow::GetChannel(UINT pin) const
{
    if (m_hs)
    {
        if (m_testState /*&& pin == m_testPin*/)
            return *m_testState;
        else
            return m_hs->channelStatus[pin-1];
    }
    else 
        return m_altHs.channelStatus[pin-1];
}

AwgHsbChannelState* StiAwgHsbShadow::GetChannelPtr(UINT pin)
{
    AwgHsbChannelState* chs = &m_altHs.channelStatus[pin-1];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin-1];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}

const AwgHsbChannelState& StiAwgHsbShadow::GetChannelState(UINT pin)
{
    AwgHsbChannelState* chs = &m_altHs.channelStatus[pin-1];
    if (m_hs)
        chs = &m_hs->channelStatus[pin-1];
    return *chs;
}

AwgHsbChannelState* StiAwgHsbShadow::GetChannelStatePtr(UINT pin)
{
    AwgHsbChannelState* chs = &m_altHs.channelStatus[pin-1];
    if (m_hs)
        chs = &m_hs->channelStatus[pin-1];
    return chs;
}

BOOL StiAwgHsbShadow::GetClockMode (UINT pin)
{
    AwgHsbChannelState* chs = GetChannelPtr(pin);
    return chs->clockMode;
}
AWGHSB_RELAY_STATE StiAwgHsbShadow::GetGdtRelay (UINT pin, AWGHSB_GDT_RELAY relay)
{
    AwgHsbChannelState* chs = GetChannelPtr(pin);
    return chs->gdtRelays[relay];
}
int StiAwgHsbShadow::GetPinNumber (UINT pin)
{
	AwgHsbHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    return hs->channelStatus[P(pin)].pinNumber;
//    return GetChannel(pin).pinNumber;
}

double	StiAwgHsbShadow::GetRange (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

	return hs->channelStatus[P(pin)].range;
}

AWGHSB_CONN_TYPE StiAwgHsbShadow::GetConnection(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
	AWGHSB_CONN_TYPE		retVal;
	if (m_hs)
        hs = m_hs;

	retVal = hs->channelStatus[P(pin)].connection;
	return retVal;
}

BOOL StiAwgHsbShadow::GetUserCoax(UINT pin)
{
      AwgHsbHardwareStatus* hs = &m_altHs;
      if (m_hs)
          hs = m_hs;

      return hs->channelStatus[P(pin)].usrCoaxConnected;
}
BOOL StiAwgHsbShadow::GetSystemCoax(UINT pin)
{
      AwgHsbHardwareStatus* hs = &m_altHs;
      if (m_hs)
          hs = m_hs;

      return hs->channelStatus[P(pin)].sysCoaxConnected;
}
BOOL StiAwgHsbShadow::GetCalCoax(UINT pin)
{
      AwgHsbHardwareStatus* hs = &m_altHs;
      if (m_hs)
          hs = m_hs;

      return hs->channelStatus[P(pin)].calCoaxConnected;
}
AWGHSB_FILTER StiAwgHsbShadow::GetFilter(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].filter;
}

double StiAwgHsbShadow::GetClockFreq(void)
{
/*
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsbStatus.clockFreq;
*/
    return (GetChannelPtr(AWGHSB_CHAN_1)->clockFreq); 
}
BOOL StiAwgHsbShadow::GetExtendedModeFlag(void)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(AWGHSB_CHAN_1)].extendedModeFlag;
}

BOOL StiAwgHsbShadow::GetSeqStartModeFlag(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].seqDualStart;
}

BOOL StiAwgHsbShadow::GetSampleRateModeFlag(void)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(AWGHSB_CHAN_1)].sampleRateModeFlag;
}

double StiAwgHsbShadow::GetSampleRate(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].sampleRate;
}
double StiAwgHsbShadow::GetSineFreq(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].sineFreq;
}
double StiAwgHsbShadow::GetSinePhase(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].sinePhase;
}
UINT StiAwgHsbShadow::GetDivVal(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].divVal;
}
SYNCBUS_LINE StiAwgHsbShadow::GetSyncCon (UINT pin, AWGHSB_SYNC_CONNECT syncConnection)
{
    AwgHsbHardwareStatus  *hs = &m_altHs;
    if(m_hs)
        hs = m_hs;

    return hs->channelStatus[P(pin)].syncCon[syncConnection];
}

UINT StiAwgHsbShadow::GetInterpolationRatio(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].interpolationRatio;
}
double StiAwgHsbShadow::GetLoFrequency(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].loFrequency;
}
BOOL StiAwgHsbShadow::GetDUCFlag(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].DUCFlag;
}
BOOL StiAwgHsbShadow::GetHoldLastValFlag(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].holdLastValFlag;
}
int StiAwgHsbShadow::GetSelectedWaveform(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].selectedWaveform;
}
AWGHSB_CLKSEL StiAwgHsbShadow::GetSelectedClock(void)
{
/*
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsbStatus.clockSelect;
 */
    return (GetChannelPtr(AWGHSB_CHAN_1)->sampleClock);    
}

BOOL StiAwgHsbShadow::GetMarkerState(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].markerEnabled;
}
SYNCBUS_LINE StiAwgHsbShadow::GetMarkerLine(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].markerLine;
}
AWGHSB_TRIGGER StiAwgHsbShadow::GetTrigger(UINT pin, AWGHSB_TRIGGER_MUX trigMux)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return hs->channelStatus[P(pin)].trigger[trigMux];
}

AWGHSB_OFFSET_TYPE StiAwgHsbShadow::GetReference(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].reference;
}

STEPREG StiAwgHsbShadow::GetVcoDivider(void)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsbStatus.vcoDivider;
}

STEPREG StiAwgHsbShadow::GetClkDivider(void)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsbStatus.clkDivider;
}

UINT StiAwgHsbShadow::GetBoardRev(void)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsbStatus.boardRev;
}

UINT StiAwgHsbShadow::GetGain (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].gain;
}
float StiAwgHsbShadow::GetPatternGain (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].patternGain;
}
float StiAwgHsbShadow::GetOffset (UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].offset;
}
/*
ULONG StiAwgHsbShadow::GetAddress(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastStartAddrEntered;
}

ULONG StiAwgHsbShadow::GetNumPoints(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastNumPointsEntered;
}


float StiAwgHsbShadow::GetMaxPoint(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastMaxPointEntered;
}


float StiAwgHsbShadow::GetMinPoint(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastMinPointEntered;
}
*/
BOOL StiAwgHsbShadow::IsSyncBusLineInUse(SYNCBUS_LINE thisLine)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	if (thisLine <= SYNCBUS_LINE_8)
		return hs->awgHsbStatus.syncBusLinesInUse[thisLine];

	return FALSE;
}

AWGHSB_STATE StiAwgHsbShadow::GetState(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].state;
}


USHORT StiAwgHsbShadow::GetLoopCount(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].loopCount;
}


UINT StiAwgHsbShadow::GetSelectedNumPoints(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].selectedNumPoints;
}


BOOL StiAwgHsbShadow::GetSyncbusMasterState(UINT pin)
{
    AwgHsbHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].master;
}

//---------------------------------------------------------------------------
// Calibration Class Member Methods
//---------------------------------------------------------------------------

StiAwgHsbCalibration::StiAwgHsbCalibration ()
{
	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;

	// Initialize the cal factor arrays and the temporary cal factor arrays.  
	// This may be useful diagnosis of bugs in a release build, that prevent the setting of cal factors
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
	    {
		    for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
		    {
                for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
				    for (int calOutputConnectionIndex = 0;calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
				    {
						for (int calPointIndex = 0;calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
						{
    				        SetCalFactorFullScaleVoltage (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
														  calOutputConnectionIndex,calPointIndex, 0.0);
    				        SetTemporaryCalFactorFullScaleVoltage (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
														  calOutputConnectionIndex,calPointIndex, 0.0);
							if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
							{
								SetCalFactorSymmetryCompDacCode (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
																 calOutputConnectionIndex,calPointIndex, 0);
								SetTemporaryCalFactorSymmetryCompDacCode (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
																 calOutputConnectionIndex,calPointIndex, 0);
							}
							if((calFilterIndex == 0) && (calInputAttenuatorIndex == 0)) 
							{
						        SetCalFactorOffsetVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 0.0);
						        SetTemporaryCalFactorOffsetVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 0.0);
								if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
								{
									SetCalFactorDcVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 0.0);
									SetTemporaryCalFactorDcVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 0.0);
								}
							}
						}
				    }
			    }
		    }
		}
	}
	InitializeCalArrays();
	m_RFGenIQLimit1V = false;
    m_RFGenIQOutputAtten = false;
}

StiAwgHsbCalibration::StiAwgHsbCalibration (const StiAwgHsbCalibration& source)
{
    *this = source;
}

StiAwgHsbCalibration& StiAwgHsbCalibration::operator = (const StiAwgHsbCalibration& source)
{

	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;

	// Copy the cal factor arrays from source.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
	    {
		    for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
		    {
                for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
				    for (int calOutputConnectionIndex = 0;calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
				    {
						for (int calPointIndex = 0;calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
						{
    				        SetCalFactorFullScaleVoltage (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
														  calOutputConnectionIndex,calPointIndex, 
														  source.GetCalFactorFullScaleVoltage(calChannelIndex,calFilterIndex,calInputAttenuatorIndex,
																							  calOutputAttenuatorIndex, calOutputConnectionIndex, calPointIndex));
							if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
							{
						        SetCalFactorSymmetryCompDacCode (calChannelIndex,calFilterIndex,calInputAttenuatorIndex,calOutputAttenuatorIndex,
															     calOutputConnectionIndex,calPointIndex, 
															     source.GetCalFactorSymmetryCompDacCode(calChannelIndex,calFilterIndex,calInputAttenuatorIndex,
																									    calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex));
							}
							if((calFilterIndex == 0) && (calInputAttenuatorIndex == 0)) 
							{
						        SetCalFactorOffsetVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 
														   source.GetCalFactorOffsetVoltage(calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,
																							calPointIndex));
								if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
								{
						            SetCalFactorDcVoltage (calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex, 
													       source.GetCalFactorDcVoltage(calChannelIndex,calOutputAttenuatorIndex,calOutputConnectionIndex,calPointIndex));
								}
							}
						}
				    }
			    }
		    }
		}
	}
	InitializeCalArrays();
	m_RFGenIQLimit1V = source.m_RFGenIQLimit1V;
	m_RFGenIQOutputAtten = source.m_RFGenIQOutputAtten;
	return *this;
}

StiAwgHsbCalibration::~StiAwgHsbCalibration ()
{
}

void StiAwgHsbCalibration::InitializeCalArrays(void)
{
	// Initialize the cal enums arrays
	m_calChannelEnums[0] = AWGHSB_CHAN_1;
	m_calChannelEnums[1] = AWGHSB_CHAN_2;
	m_calFilterEnums[0] = AWGHSB_FILTER_50MHZ;
	m_calFilterEnums[1] = AWGHSB_FILTER_70MHZ;  //2/18/08 Chuck Brooks SPR 118851 add support for SWG.  Note SetCalFilterArraysForBoardType function.
	m_calFilterEnums[2] = AWGHSB_FILTER_100MHZ;
	m_calFilterEnums[3] = AWGHSB_FILTER_BYPASS;
	m_calAttenuatorEnums[0] = AWGHSB_ATTEN_0DB;
	m_calAttenuatorEnums[1] = AWGHSB_ATTEN_3DB;
	m_calAttenuatorEnums[2] = AWGHSB_ATTEN_6DB;
	m_calAttenuatorEnums[3] = AWGHSB_ATTEN_9DB;
	m_calConnectionModeEnums[0] = AWGHSB_CONN_CAL_SE_P;
	m_calConnectionModeEnums[1] = AWGHSB_CONN_CAL_SE_N;
	m_calConnectionModeEnums[2] = AWGHSB_CONN_CAL_DIFF;
	m_calConnectionModeEnums[3] = AWGHSB_CONN_COAX_SYS;
	m_calConnectionModeEnums[4] = AWGHSB_CONN_COAX_USER;

	// Initialize the cal enums descriptor arrays
	m_calChannelEnumDescriptors[0] = "CH 1";
	m_calChannelEnumDescriptors[1] = "CH 2";
	m_calFilterEnumDescriptors[0] = "50MHz";
	m_calFilterEnumDescriptors[1] = "70MHz";  //2/18/08 Chuck Brooks SPR 118851 add support for SWG.  Note SetCalFilterArraysForBoardType function.  
	m_calFilterEnumDescriptors[2] = "100MHz";
	m_calFilterEnumDescriptors[3] = "BYPASS";
	m_calAttenuatorEnumDescriptors[0] = "0dB";
	m_calAttenuatorEnumDescriptors[1] = "3dB";
	m_calAttenuatorEnumDescriptors[2] = "6dB";
	m_calAttenuatorEnumDescriptors[3] = "9dB";
	m_calConnectionModeEnumDescriptors[0] = "CAL_SE_P";
	m_calConnectionModeEnumDescriptors[1] = "CAL_SE_N";
	m_calConnectionModeEnumDescriptors[2] = "CAL_DIFF";
	m_calConnectionModeEnumDescriptors[3] = "COAX_SYS";
	m_calConnectionModeEnumDescriptors[4] = "COAX_USER";

	//  Initialize the fixed cal factor arrays
	m_calFactorFullScaleGainDacCode[AWGHSB_CAL_POINT_0] = 0x3C;
	m_calFactorFullScaleGainDacCode[AWGHSB_CAL_POINT_1] = 0x35B; // changed from 0x3AD per SPR162333 to increase output range for compdac algorithm swing

	m_calFactorSymmetryGainDacCode[AWGHSB_CAL_POINT_0] = 0x3C;
	m_calFactorSymmetryGainDacCode[AWGHSB_CAL_POINT_1] = 0x35B; // changed from 0x3AD per SPR162333 to increase output range for compdac algorithm swing

	m_calFactorOffsetOffsetDacCode[AWGHSB_CAL_POINT_0] = 0x48B4;
	m_calFactorOffsetOffsetDacCode[AWGHSB_CAL_POINT_1] = 0xB74C;

	m_calFactorDcCompDacCode[AWGHSB_CAL_POINT_0] = 0x9A9;
	m_calFactorDcCompDacCode[AWGHSB_CAL_POINT_1] = 0xF656;
}

//2/18/08 Chuck Brooks SPR 118851 add support for SWG  Set cal filter arrays for board type  
void StiAwgHsbCalibration::SetCalFilterArraysForBoardType (bool boardIsSwg)
{
	if(boardIsSwg)
	{
		m_calFilterEnums[1] = AWGHSB_FILTER_10MHZ;
		m_calFilterEnumDescriptors[1] = "10MHz";
	}
	else
	{
		m_calFilterEnums[1] = AWGHSB_FILTER_70MHZ;
		m_calFilterEnumDescriptors[1] = "70MHz";
	}
	return;
}

int StiAwgHsbCalibration::GetChannelCalFactorArrayIndex(int chanEnum)
const {
	switch (chanEnum)
	{
	case AWGHSB_CHAN_1:
		return 0;
		break;
	case AWGHSB_CHAN_2:
		return 1;
		break;
	default:
		return 0;
		break;
	}
}

int StiAwgHsbCalibration::GetFilterCalFactorArrayIndex(int filterEnum)
const {
	switch (filterEnum)
	{
	case AWGHSB_FILTER_50MHZ:
		return 0;
		break;
	case AWGHSB_FILTER_10MHZ: // 2/18/08 Chuck Brooks SPR 118851 add support for SWG
	case AWGHSB_FILTER_70MHZ:
		return 1;
		break;
	case AWGHSB_FILTER_100MHZ:
		return 2;
		break;
	case AWGHSB_FILTER_BYPASS:
		return 3;
		break;
	default:
		return 3;
		break;
	}
}

int StiAwgHsbCalibration::GetAttenuatorCalFactorArrayIndex(int attenuatorTypeEnum)
const {
	switch (attenuatorTypeEnum)
	{
	case AWGHSB_ATTEN_0DB:
		return 0;
		break;
	case AWGHSB_ATTEN_3DB:
		return 1;
		break;
	case AWGHSB_ATTEN_6DB:
		return 2;
		break;
	case AWGHSB_ATTEN_9DB:
		return 3;
		break;
	default:
		return 0;
		break;
	}
}

int StiAwgHsbCalibration::GetConnectionCalFactorArrayIndex(int connEnum)
const {
	switch (connEnum)
	{
	case AWGHSB_CONN_CAL_SE_P:
	case AWGHSB_CONN_DUT_SE_P_A:
	case AWGHSB_CONN_DUT_SE_P_B:
	case AWGHSB_CONN_ABUS_SE_P:
	case AWGHSB_CONN_DUT_SE_P_A_ABUS_1:
	case AWGHSB_CONN_DUT_SE_P_B_ABUS_1:
		return 0;
		break;
	case AWGHSB_CONN_CAL_SE_N:
	case AWGHSB_CONN_DUT_SE_N_A:
	case AWGHSB_CONN_DUT_SE_N_B:
	case AWGHSB_CONN_ABUS_SE_N:
	case AWGHSB_CONN_DUT_SE_N_A_ABUS_3:
	case AWGHSB_CONN_DUT_SE_N_B_ABUS_3:
		return 1;
		break;
	case AWGHSB_CONN_CAL_DIFF:
	case AWGHSB_CONN_DUT_DIFF_A:
	case AWGHSB_CONN_DUT_DIFF_B:
	case AWGHSB_CONN_ABUS_DIFF:
	case AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
	case AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
		return 2;
		break;
	case AWGHSB_CONN_COAX_CAL:
	case AWGHSB_CONN_COAX_SYS:
		return 3;
		break;
	case AWGHSB_CONN_COAX_USER:
		return 4;
		break;
	default:
		return 0;
		break;
	}
}

int StiAwgHsbCalibration::GetCalConnectionEnum(int connEnum)
const {
	switch (connEnum)
	{
	case AWGHSB_CONN_CAL_SE_P:
	case AWGHSB_CONN_DUT_SE_P_A:
	case AWGHSB_CONN_DUT_SE_P_B:
	case AWGHSB_CONN_ABUS_SE_P:
	case AWGHSB_CONN_DUT_SE_P_A_ABUS_1:
	case AWGHSB_CONN_DUT_SE_P_B_ABUS_1:
		return AWGHSB_CONN_CAL_SE_P;
		break;
	case AWGHSB_CONN_CAL_SE_N:
	case AWGHSB_CONN_DUT_SE_N_A:
	case AWGHSB_CONN_DUT_SE_N_B:
	case AWGHSB_CONN_ABUS_SE_N:
	case AWGHSB_CONN_DUT_SE_N_A_ABUS_3:
	case AWGHSB_CONN_DUT_SE_N_B_ABUS_3:
		return AWGHSB_CONN_CAL_SE_N;
		break;
	case AWGHSB_CONN_CAL_DIFF:
	case AWGHSB_CONN_DUT_DIFF_A:
	case AWGHSB_CONN_DUT_DIFF_B:
	case AWGHSB_CONN_ABUS_DIFF:
	case AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
	case AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
		return AWGHSB_CONN_CAL_DIFF;
		break;
	case AWGHSB_CONN_COAX_CAL:
	case AWGHSB_CONN_COAX_SYS:
		return AWGHSB_CONN_COAX_SYS;
		break;
	case AWGHSB_CONN_COAX_USER:
		return AWGHSB_CONN_COAX_USER;
		break;
	default:
		return AWGHSB_CONN_NONE;
		break;
	}
}

void StiAwgHsbCalibration::updateCalFactorsFromTemporaryCalFactorArrays(void)
{

	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	int calPointIndex;
	AWGHSB_FILTER filter;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;

	// Copy the temporary cal factors to the cal factor arrays.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
	    {
			filter = (AWGHSB_FILTER)GetCalFilterEnum(calFilterIndex);
		    for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
		    {
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
				    {
						connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
                        if( 
                           !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                      (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                           || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                           )
						{
							m_calFactorCompDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex] =
								m_compDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex];
						}
						for (calPointIndex = 0;calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
						{
    				        m_calFactorFullScaleVoltage
								[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
								[calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex] = 
								m_tempCalFactorFullScaleVoltage
								[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
								[calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
							if(connect != AWGHSB_CONN_CAL_DIFF)
							{
						        m_calFactorSymmetryCompDacCode
									[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
									[calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex] = 
									m_tempCalFactorSymmetryCompDacCode
									[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
									[calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
							}
                            if( 
                               !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                          (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                               || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                               )
							{
						        m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex] = 
									m_tempCalFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex] = 
									m_tempCalFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
							}
						}
				    }
			    }
		    }
		}
	}
}

//IMPLEMENT_SERIAL (StiAwgHsbCalibration, CObject, 0x0001)
void StiAwgHsbCalibration::Serialize(CArchive& ar)
{

	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	int calPointIndex;
	int version;
	AWGHSB_FILTER filter;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWGHSB_BOARD_VERSION;
	}
	else
	{
        ar >> version;
        if (((version & 0x00FF0000) > OEMTESTER_VERSION) || ((version & 0x000000FF) > (AWGHSB_BOARD_VERSION & 0x000000FF)))
		{
            MakeFileError ("AwgHsb Board Calibration", OEMTESTER_VERSION + AWGHSB_BOARD_VERSION, version); 
		}
	}
	// The following loop archives and reads the data associated with AWGHSB_BOARD_VERSION value 0x1 as well as subsequent versions.  
	//    It excludes coax connection data.  This is the only data read by the driver of AWGHSB_BOARD_VERSION value 0x1.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			filter = (AWGHSB_FILTER)GetCalFilterEnum(calFilterIndex);
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
				for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
				{
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING 
					//  AND READING OF THE CAL DATA FOR THE AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT - 2; calOutputConnectionIndex++)
					{
						connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
						for (calPointIndex = 0;calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
						{
							if (ar.IsStoring())
							{
								ar << m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								if(connect != AWGHSB_CONN_CAL_DIFF)
								{
									ar << m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								}
                                if( 
                                   !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                              (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                                   || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                                   )
								{
								    ar << m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									ar << m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								}
							}
							else // Retrieving data from archive
							{
								ar >> m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								if(connect != AWGHSB_CONN_CAL_DIFF)
								{
									ar >> m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								}
                                if( 
                                   !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                              (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                                   || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                                   )
								{
								    ar >> m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									ar >> m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
								}
							}
						}
					}
				}
			}
		}
	}
	// The following loop archives and reads the coax connection data that is not compatible with AWGHSB_BOARD_VERSION 0x1. This data is written by 
	//    the driver of AWGHSB_BOARD_VERSION 0x101 and read only by that driver.
	if((ar.IsStoring()) || ((version & 0x0000FF00) >= 00000100))
	{
		for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
		{
			for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
			{
				filter = (AWGHSB_FILTER)GetCalFilterEnum(calFilterIndex);
				for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
				{
					inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
					for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
					{
						outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
						// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                        if(
                           !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                           || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                           ) 
						{
							continue;
						}
						// NOTE THAT RESTRICTING THE ITERATION TO THE LOWER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" ENABLES ONLY THE ARCHIVING 
						//  AND READING OF THE CAL DATA FOR THE AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
						for (calOutputConnectionIndex = AWGHSB_CAL_CONNECTION_MODE_COUNT - 2; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
						{
							connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
							for (calPointIndex = 0;calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
							{
								if (ar.IsStoring())
								{
									ar << m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									if(connect != AWGHSB_CONN_CAL_DIFF)
									{
										ar << m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																	 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									}
                                    if( 
                                       !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                                  (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                                       || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                                       )
									{
										ar << m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
										ar << m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									}
								}
								else // Retrieving data from archive
								{
									ar >> m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									if(connect != AWGHSB_CONN_CAL_DIFF)
									{
										ar >> m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																	 [calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									}
                                    if( 
                                       !m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
                                                  (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
                                       || m_RFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
                                       )
									{
										ar >> m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
										ar >> m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][calPointIndex];
									}
								}
							}
						}
					}
				}
			}
		}
	}
	// The following loop archives and reads the comp DAC gain data that is not compatible with AWGHSB_BOARD_VERSION 0x1. This data is written by 
	//    the driver of AWGHSB_BOARD_VERSION 0x101 and read only by that driver.
	if((ar.IsStoring()) || ((version & 0x0000FF00) >= 00000100))
	{
		for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
		{
			for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			{
				outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
				for (calOutputConnectionIndex = 0 ; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
				{
					connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
					if(connect != AWGHSB_CONN_CAL_DIFF)
					{
						if (ar.IsStoring())
						{
							ar << m_calFactorCompDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex];
						}
						else
						{
							ar >> m_calFactorCompDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex];
						}
					}
				}
			}
		}
	}
}

void StiAwgHsbCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;

	m_calFilterEnumDescriptors[1] = "10(SWG)/70(AWG)MHz";
	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tComp DAC Gain\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
				if(connect != AWGHSB_CONN_CAL_DIFF)
				{
					sprintf (tmp, "%s\t%s\t%s\t\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_calFactorCompDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tFilter\tInAtt\tOutAtt\tConn\t\t\tFSV Pnt0\tFSV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						sprintf (tmp, "%s\t%s\t%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
								 m_calChannelEnumDescriptors[calChannelIndex],
								 m_calFilterEnumDescriptors[calFilterIndex],
								 m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
								 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
								 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
								 m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][0],
								 m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
						outFile.WriteString(tmp);
					}
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tFilter\tInAtt\tOutAtt\tConn\t\t\tSymCmpDacCdP0\tSymCmpDacCdP1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
						if(connect != AWGHSB_CONN_CAL_DIFF)
						{
							sprintf (tmp, "%s\t%s\t%s\t%s\t%s\t\t%u\t\t%u\n",
									 m_calChannelEnumDescriptors[calChannelIndex],
									 m_calFilterEnumDescriptors[calFilterIndex],
									 m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
									 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
									 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
									 m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][0],
									 m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
							outFile.WriteString(tmp);
						}
					}
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tOffsetV Pnt0\tOffsetV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					sprintf (tmp, "%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0],
							 m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tDCV Pnt0\tDCV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					sprintf (tmp, "%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0],
							 m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
}


// The SerializeTextIn function is incomplete (missing comp DAC gain) and completely untested.
int StiAwgHsbCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
	char channelEnumString[32];
	char filterEnumString[32];
	char inputAttenuatorEnumString[32];
	char outputAttenuatorEnumString[32];
	char outputConnectionEnumString[32];
	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	float fullScaleVoltagePoint0;
	float fullScaleVoltagePoint1;
	int symmetryCompDacCodePoint0;
	int symmetryCompDacCodePoint1;
	float offsetVoltagePoint0;
	float offsetVoltagePoint1;
	float dcVoltagePoint0;
	float dcVoltagePoint1;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;

	inFile.ReadString(tmp, 512);     // Skip column heading.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
						if(connect != AWGHSB_CONN_CAL_DIFF)
						inFile.ReadString(tmp, 512);
						if (sscanf(tmp,
							"%31s %31s %31s %31s %31s %f %f",
							channelEnumString,filterEnumString,inputAttenuatorEnumString,outputAttenuatorEnumString,outputConnectionEnumString,
								   &fullScaleVoltagePoint0, &fullScaleVoltagePoint1)!=7)
						  return 1;

						if (strcmp(channelEnumString, m_calChannelEnumDescriptors[calChannelIndex])) return 2;
						if (strcmp(filterEnumString, m_calFilterEnumDescriptors[calFilterIndex])) return 3;
						if (strcmp(inputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex])) return 4;
						if (strcmp(outputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex])) return 5;
						if (strcmp(outputConnectionEnumString, m_calConnectionModeEnumDescriptors[calOutputConnectionIndex])) return 6;
						m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
															 [calOutputAttenuatorIndex][calOutputConnectionIndex][0] = fullScaleVoltagePoint0;
						m_calFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
															 [calOutputAttenuatorIndex][calOutputConnectionIndex][1] = fullScaleVoltagePoint1;
					}
				}
			}
		}
	}
	inFile.ReadString(tmp, 512);     // Skip \n at the end of the section.
	inFile.ReadString(tmp, 512);     // Skip column heading.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
						{
							connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
							if(connect != AWGHSB_CONN_CAL_DIFF)
							inFile.ReadString(tmp, 512);
							if (sscanf(tmp,
								"%31s %31s %31s %31s %31s %x %x",
								channelEnumString,filterEnumString,inputAttenuatorEnumString,outputAttenuatorEnumString,outputConnectionEnumString,
									   (unsigned int*)&symmetryCompDacCodePoint0, (unsigned int*)&symmetryCompDacCodePoint1)!=7)  //SPR 161389
							  return 11;

							if (strcmp(channelEnumString, m_calChannelEnumDescriptors[calChannelIndex])) return 12;
							if (strcmp(filterEnumString, m_calFilterEnumDescriptors[calFilterIndex])) return 13;
							if (strcmp(inputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex])) return 14;
							if (strcmp(outputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex])) return 15;
							if (strcmp(outputConnectionEnumString, m_calConnectionModeEnumDescriptors[calOutputConnectionIndex])) return 16;
							m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][0] = symmetryCompDacCodePoint0;
							m_calFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][1] = symmetryCompDacCodePoint1;

						}
					}
				}
			}
		}
	}
	inFile.ReadString(tmp, 512);     // Skip \n at the end of the section.
	inFile.ReadString(tmp, 512);     // Skip column heading.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					inFile.ReadString(tmp, 512);
					if (sscanf(tmp,
						"%31s %31s %31s %f %f",
						channelEnumString,outputAttenuatorEnumString,outputConnectionEnumString,
							   &offsetVoltagePoint0, &offsetVoltagePoint1)!=5)
					  return 21;

					if (strcmp(channelEnumString, m_calChannelEnumDescriptors[calChannelIndex])) return 22;
					if (strcmp(outputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex])) return 25;
					if (strcmp(outputConnectionEnumString, m_calConnectionModeEnumDescriptors[calOutputConnectionIndex])) return 26;
					m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0] = offsetVoltagePoint0,
					m_calFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1] = offsetVoltagePoint1;
				}
			}
		}
	}
	inFile.ReadString(tmp, 512);     // Skip \n at the end of the section.
	inFile.ReadString(tmp, 512);     // Skip column heading.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					inFile.ReadString(tmp, 512);
					if (sscanf(tmp,
						"%31s %31s %31s %f %f",
						channelEnumString,outputAttenuatorEnumString,outputConnectionEnumString,
							   &dcVoltagePoint0, &dcVoltagePoint1)!=5)
					  return 31;

					if (strcmp(channelEnumString, m_calChannelEnumDescriptors[calChannelIndex])) return 32;
					if (strcmp(outputAttenuatorEnumString, m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex])) return 35;
					if (strcmp(outputConnectionEnumString, m_calConnectionModeEnumDescriptors[calOutputConnectionIndex])) return 36;
					m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0] = dcVoltagePoint0,
					m_calFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1] = dcVoltagePoint1;
				}
			}
		}
	}
	return 0;
}

void StiAwgHsbCalibration::WriteTempCalFactorTxtFile(CStdioFile& outFile)
{
	char tmp[512];
	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;

	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tComp DAC Gain\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
				if(connect != AWGHSB_CONN_CAL_DIFF)
				{
					sprintf (tmp, "%s\t%s\t%s\t\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_compDacGain[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tFilter\tInAtt\tOutAtt\tConn\t\t\tFSV Pnt0\tFSV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						sprintf (tmp, "%s\t%s\t%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
								 m_calChannelEnumDescriptors[calChannelIndex],
								 m_calFilterEnumDescriptors[calFilterIndex],
								 m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
								 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
								 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
								 m_tempCalFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][0],
								 m_tempCalFactorFullScaleVoltage[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
														     [calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
						outFile.WriteString(tmp);
					}
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tFilter\tInAtt\tOutAtt\tConn\t\t\tSymCmpDacCdP0\tSymCmpDacCdP1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
			{
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calInputAttenuatorIndex);
                for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			    {
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
                    if(
                       !m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
                       || m_RFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
                       ) 
					{
						continue;
					}
					// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
					//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
					// 5/22/06 cjb removed restriction to allow archiving of coax connection data
					for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
					{
						connect = (AWGHSB_CONN_TYPE)GetCalConnectionModeEnum(calOutputConnectionIndex);
						if(connect != AWGHSB_CONN_CAL_DIFF)
						{
							sprintf (tmp, "%s\t%s\t%s\t%s\t%s\t\t%u\t\t%u\n",
									 m_calChannelEnumDescriptors[calChannelIndex],
									 m_calFilterEnumDescriptors[calFilterIndex],
									 m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
									 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
									 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
									 m_tempCalFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][0],
									 m_tempCalFactorSymmetryCompDacCode[calChannelIndex][calFilterIndex][calInputAttenuatorIndex]
																 [calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
							outFile.WriteString(tmp);
						}
					}
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tOffsetV Pnt0\tOffsetV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					sprintf (tmp, "%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_tempCalFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0],
							 m_tempCalFactorOffsetVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
	outFile.WriteString("\n");
	outFile.WriteString(
		"Chan\tOutAtt\tConn\t\t\tDCV Pnt0\tDCV Pnt1\n");
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		for(int calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
		{
			// NOTE THAT RESTRICTING THE ITERATION TO THE UPPER RANGE LIMIT "AWGHSB_CAL_CONNECTION_MODE_COUNT - 2" DISABLES THE ARCHIVING OF THE 
			//  AWGHSB_CONN_COAX_USER AND AWGHSB_CONN_COAX_SYS CONNECTION MODES. 
			// 5/22/06 cjb removed restriction to allow archiving of coax connection data
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				if(calOutputConnectionIndex != GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF))
				{
					sprintf (tmp, "%s\t%s\t%s\t\t%.4f\t\t%.4f\n",
							 m_calChannelEnumDescriptors[calChannelIndex],
							 m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex],
							 m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
							 m_tempCalFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][0],
							 m_tempCalFactorDcVoltage[calChannelIndex][calOutputAttenuatorIndex][calOutputConnectionIndex][1]);
					outFile.WriteString(tmp);
				}
			}
		}
	}
}

void StiAwgHsbCalibration::GetGainAndCompDacCodes(int chanEnum, int filterEnum, int inAttenuatorTypeEnum, int outAttenuatorTypeEnum, int connEnum, 
												  STEPREG *gainDacCode, STEPREG *compDacCodeP, STEPREG *compDacCodeN, float voltage, int slot)
{
	float inputCoefficientPoint0;
	float inputCoefficientPoint1;
	float outputCoefficientPoint0;
	float outputCoefficientPoint1;

	// Convert the connection enum into the equivalent cal connection enum
	connEnum = GetCalConnectionEnum(connEnum);

	// Determine gain DAC code
	outputCoefficientPoint0 = (float)GetCalFactorFullScaleGainDacCode (AWGHSB_CAL_POINT_0, slot);
	outputCoefficientPoint1 = (float)GetCalFactorFullScaleGainDacCode (AWGHSB_CAL_POINT_1, slot);
	inputCoefficientPoint0 = GetCalFactorFullScaleVoltage (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_0);
	inputCoefficientPoint1 = GetCalFactorFullScaleVoltage (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_1);
	// If the connection is single-ended Negative
	if (connEnum == AWGHSB_CONN_CAL_SE_N)
	{
		*gainDacCode = (STEPREG)Interpolate(static_cast<float>(voltage * (-1)), inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
	}
	// If the connection is differential
	else if (connEnum == AWGHSB_CONN_CAL_DIFF)
	{
		*gainDacCode = (STEPREG)Interpolate(static_cast<float>(voltage * 2.0), inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
	}
	// The connection is single-ended positive or a coax connection
	else
	{
		*gainDacCode = (STEPREG)Interpolate(voltage, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
	}
	// Determine comp DAC codes
	inputCoefficientPoint0 = (float)GetCalFactorSymmetryGainDacCode (AWGHSB_CAL_POINT_0, slot);
	inputCoefficientPoint1 = (float)GetCalFactorSymmetryGainDacCode (AWGHSB_CAL_POINT_1, slot);
	// Determine P comp DAC code
	if ((connEnum == AWGHSB_CONN_COAX_USER) || (connEnum == AWGHSB_CONN_COAX_SYS))
	{
		outputCoefficientPoint0 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_0);
		outputCoefficientPoint1 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_1);
	}
	else
	{
		outputCoefficientPoint0 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_0);
		outputCoefficientPoint1 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_1);
	}
	*compDacCodeP = (STEPREG)Interpolate(*gainDacCode, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
	// Determine N comp DAC code
	outputCoefficientPoint0 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_0);
	outputCoefficientPoint1 = (float)GetCalFactorSymmetryCompDacCode (chanEnum, filterEnum, inAttenuatorTypeEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_1);
	*compDacCodeN = (STEPREG)Interpolate(*gainDacCode, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
}

STEPREG StiAwgHsbCalibration::GetOffsetDacCode(int chanEnum, int outAttenuatorTypeEnum, int connEnum, float voltage)
{
	float inputCoefficientPoint0;
	float inputCoefficientPoint1;
	float outputCoefficientPoint0;
	float outputCoefficientPoint1;
	double dacCode;
	double dacCodeP;
	double dacCodeN;


	// Convert the connection enum into the equivalent cal connection enum
	connEnum = GetCalConnectionEnum(connEnum);

	outputCoefficientPoint0 = (float)(GetCalFactorOffsetOffsetDacCode (AWGHSB_CAL_POINT_0) + ((connEnum == AWGHSB_CONN_COAX_SYS && m_RFGenIQLimit1V) ? 0x3000 : 0)); // SPR 169084 - need to match cal points in cal if SGU is installed
	outputCoefficientPoint1 = (float)(GetCalFactorOffsetOffsetDacCode (AWGHSB_CAL_POINT_1) - ((connEnum == AWGHSB_CONN_COAX_SYS && m_RFGenIQLimit1V) ? 0x3000 : 0)); // SPR 169084 - need to match cal points in cal if SGU is installed
//	outputCoefficientPoint0 = (float)GetCalFactorOffsetOffsetDacCode (AWGHSB_CAL_POINT_0);
//	outputCoefficientPoint1 = (float)GetCalFactorOffsetOffsetDacCode (AWGHSB_CAL_POINT_1);
	// If the connection is single-ended
	if ((GetConnectionCalFactorArrayIndex(connEnum)) != (GetConnectionCalFactorArrayIndex(AWGHSB_CONN_CAL_DIFF)))
	{
		inputCoefficientPoint0 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_0);
		inputCoefficientPoint1 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, connEnum, AWGHSB_CAL_POINT_1);
		dacCode = Interpolate(voltage, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
	}
	// If the connection is differential
	else
	{
		inputCoefficientPoint0 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_0);
		inputCoefficientPoint1 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_1);
		dacCodeP = Interpolate(voltage, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
		inputCoefficientPoint0 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_0);
		inputCoefficientPoint1 = GetCalFactorOffsetVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_1);
		dacCodeN = Interpolate(voltage, inputCoefficientPoint0, inputCoefficientPoint1, outputCoefficientPoint0, outputCoefficientPoint1);
		dacCode = (dacCodeP + dacCodeN) / 2.0;
	}
	return (STEPREG)dacCode;
}

void StiAwgHsbCalibration::GetCompDacCodesForDc(int chanEnum, int outAttenuatorTypeEnum, int connEnum, 
												STEPREG *compDacCodeP, STEPREG *compDacCodeN, float voltage)
{
	float inputCoefficientPoint0;
	float inputCoefficientPoint1;
	float outputCoefficientPoint0;
	float outputCoefficientPoint1;
	float positiveVoltage;

	// Convert the connection enum into the equivalent cal connection enum
	connEnum = GetCalConnectionEnum(connEnum);

	outputCoefficientPoint0 = (float)GetCalFactorDcCompDacCode (AWGHSB_CAL_POINT_0);
	outputCoefficientPoint1 = (float)GetCalFactorDcCompDacCode (AWGHSB_CAL_POINT_1);

	// If the connection is single-ended Negative
	if (connEnum == AWGHSB_CONN_CAL_SE_N)
	{
		positiveVoltage = static_cast<float>(voltage * (-1.0));
	}

	// If the connection is differential
	else if (connEnum == AWGHSB_CONN_CAL_DIFF)
	{
		positiveVoltage = static_cast<float>(voltage / 2.0);
	}
	// The connection is single-ended positive or a coax connection
	else
	{
		positiveVoltage = voltage;
	}

	inputCoefficientPoint0 = GetCalFactorDcVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_0);
	inputCoefficientPoint1 = GetCalFactorDcVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_1);
	*compDacCodeP = (STEPREG)(Interpolate(positiveVoltage, inputCoefficientPoint0, inputCoefficientPoint1, 
										  outputCoefficientPoint0, outputCoefficientPoint1) + 0.5);
	inputCoefficientPoint0 = GetCalFactorDcVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_0);
	inputCoefficientPoint1 = GetCalFactorDcVoltage (chanEnum, outAttenuatorTypeEnum, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_1);
	*compDacCodeN = (STEPREG)(Interpolate(-positiveVoltage, inputCoefficientPoint0, inputCoefficientPoint1, 
										  outputCoefficientPoint0, outputCoefficientPoint1) + 0.5);

	return;
}

float StiAwgHsbCalibration::Interpolate(float inval, float inCoef0, float inCoef1, float outCoef0, float outCoef1)
{
	float inOffset = inCoef0;
	float outOffset = outCoef0;
	float inSpan = inCoef1 - inCoef0;
	float outSpan = outCoef1 - outCoef0;
	return outOffset + ((inval - inOffset) * (outSpan / inSpan));
}

//---------------------------------------------------------------------------
// Board Class Member Methods
//---------------------------------------------------------------------------

StiAwgHsbBoard::StiAwgHsbBoard (UINT slot)
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
	int i;

	for (i=AWGHSB_CHAN_1; i<AWGHSB_CHAN_DUAL; i++)
	{
		//m_shadow.SetAddress(i,AWGHSB_MEM_SIZE);
		//m_shadow.SetNumPoints(i,0);
		m_shadow.SetGain(i,0x0);
                m_shadow.SetPatternGain(i,1.0);
		m_shadow.SetConnection(i,AWGHSB_CONN_NONE);
                m_shadow.SetUserCoax(i, FALSE);
                m_shadow.SetSystemCoax(i, FALSE);
                m_shadow.SetCalCoax(i, FALSE);
		m_shadow.SetFilter(i,AWGHSB_FILTER_NONE);
		m_shadow.SetRange(i,AWGHSB_RANGE_NONE);
		m_shadow.SetReference(i,AWGHSB_OFFSET_NONE);
		m_shadow.SetState(i,AWGHSB_IDLE);
                for(int j = 0; j <= AWGHSB_TRIG_MUX; j++)
                    m_shadow.SetTrigger(i,(AWGHSB_TRIGGER_MUX)j,AWGHSB_TRIGGER_CPU);
		m_shadow.SetLoopCount(i,0);
		m_shadow.SetSyncbusMasterState(i,FALSE);
                for(int j = 0; j < AWGHSB_SYNC_TRIGGER; j++)
                    m_shadow.SetSyncCon(i,(AWGHSB_SYNC_CONNECT)j, SYNCBUS_LINE_DISABLED);
                //SetClockMode(i,FALSE);
                m_shadow.SetClockMode(i,FALSE);
                m_shadow.SetSampleRate(i,AWGHSB_DEFAULT_CLOCK_FREQ);
                m_shadow.SetSineFreq(i,AWGHSB_DEFAULT_CLOCK_FREQ);
                m_shadow.SetSinePhase(i,0.0);
                m_shadow.SetDivVal(i, 1);
                m_shadow.SetInterpolationRatio(i,0);
                m_shadow.SetLoFrequency(i,0.0);
                m_shadow.SetDUCFlag(i,FALSE);
                m_shadow.SetSeqStartModeFlag(i,FALSE);
                m_shadow.SetSeqFlag(i,0);
                m_shadow.SetHoldLastValFlag(i,FALSE);   
                m_shadow.SetDcOnStop(i,0.0); 
                m_shadow.SetStaticDc(i,0.0); 
                m_shadow.SetSelectedWaveform(i, -1);
                m_shadow.SetSelectedClearMarker(i, 0);
                m_shadow.SetSelectedJumpPattern(i, 0);
                m_shadow.SetWaveformOffset(i, 0);
                m_shadow.SetSelectedNumPoints(i,  0);
                m_shadow.SetMarkerLine(i, SYNCBUS_LINE_DISABLED);
                for(int j = 0; j < AWGHSB_MAX_DMA; j++)
                    m_dmaTable[P(i)][j] = NULL;
	}
	for(i=0;i<=SYNCBUS_LINE_8;i++)
            m_shadow.SetSyncLineInUse((SYNCBUS_LINE)i,FALSE);
	m_shadow.SetClockFreq(AWGHSB_DEFAULT_CLOCK_FREQ);
	m_shadow.SetSelectedClock(AWGHSB_CLKSEL_NONE);
        m_shadow.SetClkDivider(4);//Default to 4 - sample rate of 75MHz 
        m_shadow.SetExtendedModeFlag(FALSE);
        m_shadow.SetSampleRateModeFlag(FALSE);

    // This finds out if the AWG in the given slot is connected to
    // an RF generator (via the connection map) that has a 1V I/Q
    // level limit. If so, we will drive the coax path on the 0.8V range
    // to prevent generator I/Q input protection tripping
    // Need the resource for channel 1 (I output) - Slot#[0]
    m_RFGenIQLimit1V = false;
    m_RFGenIQOutputAtten = false; //If true, use 9dB output attenuation for the sys coax paths to reduce transients. 
    LTXC::Core::Resource awgRsrc("Slot"+std::to_string(slot)+"[0]");
    LTXC::RFSystem::RfConnectionList genList(
        LTXC::RFSystem::HwConfigTable::get().getAwgGenList(awgRsrc.getFirstResourceItem()));
    if (!genList.empty())    
    {    
        const LTXC::Cosmos::PooledString psGEN1V("RF_GEN_IQ_1V");
        if (!genList[0]->getAttribute(psGEN1V).empty())
            m_RFGenIQLimit1V = true;
            
        const LTXC::Cosmos::PooledString psGENOUTATN("RF_GEN_IQ_OUT_ATN");
        if (!genList[0]->getAttribute(psGENOUTATN).empty())
            m_RFGenIQOutputAtten = true;
          
    }
    m_calibration.SetRFGenIQLimit1V(m_RFGenIQLimit1V);
    m_calibration.SetRFGenIQOutputAtten(m_RFGenIQOutputAtten); 

    AwgHsbLoadSwitchCount(slot);
}


StiAwgHsbBoard::StiAwgHsbBoard (const StiAwgHsbBoard& source)
{
    *this = source;
}

StiAwgHsbBoard& StiAwgHsbBoard::operator = (const StiAwgHsbBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    m_RFGenIQLimit1V = source.m_RFGenIQLimit1V;
    m_RFGenIQOutputAtten = source.m_RFGenIQOutputAtten;
    return *this;
}

StiAwgHsbBoard::~StiAwgHsbBoard ()
{
}

void StiAwgHsbBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiAwgHsbBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiAwgHsbBoard, CObject, 0x0001)
void StiAwgHsbBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWGHSB_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > (AWGHSB_BOARD_VERSION & 0x000000FF))
            MakeFileError ("AwgHsb Board", OEMTESTER_VERSION + AWGHSB_BOARD_VERSION, version); 
		if((version & 0x0000FF00) < 0x00000100)
			SetCalibrated(CCV_NOT_RUN);
	}
    m_calibration.Serialize (ar);
}

void StiAwgHsbBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiAwgHsbBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiAwgHsbBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiAwgHsbBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

// Define a sequence
BOOL StiAwgHsbBoard::DefineSequence(UINT pin, const char *sequence)
{
    AwgHsbSequenceList::iterator   i;
    AWGHSB_SEQUENCE_TYPE           thisSequence;
    AWGHSB_SEQUENCE_TYPE           lastSequence;

    for(i = m_sequenceList[P(pin)].begin(); i != m_sequenceList[P(pin)].end(); i++)
    {
        if(strcmp((*i).name,sequence) == 0) //sequence already exists
				{
          DeleteSequence(pin, sequence);
					break;
				}
        //    return FALSE;   SPR 141422 if the sequence is already defined we overwrite it.
    }

    thisSequence.address = 0;
    if(m_sequenceList[P(pin)].size() > 0)
    {
        i = m_sequenceList[P(pin)].end();
        lastSequence = *(--i);
        thisSequence.address = lastSequence.address + lastSequence.waveletList.size();
    }
    thisSequence.isOpen  = TRUE;
    strcpy(thisSequence.name,sequence);
    m_sequenceList[P(pin)].push_back(thisSequence);

    return TRUE;
}

// Add a wavelet to the list
BOOL StiAwgHsbBoard::AddWaveletToSequence(UINT pin, AWGHSB_WAVEFORM_TYPE &wavelet)
{

    AwgHsbSequenceList::iterator   i;
    BOOL status = FALSE;

    wavelet.inAddress = 0;
    if(m_sequenceList[P(pin)].size() > 0)
    {
        i = m_sequenceList[P(pin)].end();
        AWGHSB_SEQUENCE_TYPE &lastSequence = *(--i);
        wavelet.inAddress = lastSequence.address + lastSequence.waveletList.size(); 
        if(wavelet.inAddress > AWGHSB_MAX_DMA)
            return status;
        lastSequence.waveletList.push_back(wavelet);
        status = TRUE;
    }
    return status;
}

AWGHSB_SEQUENCE_TYPE& StiAwgHsbBoard::EndDefineSequence(UINT pin)
{
    AwgHsbSequenceList::iterator   i;
    
    i = m_sequenceList[P(pin)].end();
    AWGHSB_SEQUENCE_TYPE &lastSequence = *(--i);
    lastSequence.isOpen  = FALSE;
    AwgHsbWaveformList::iterator   j;
    j = lastSequence.waveletList.end();
    AWGHSB_WAVEFORM_TYPE &lastWave = *(--j);
    lastWave.frameFlag = true;
    lastWave.stopFlag  = true;
    return lastSequence;
}

BOOL StiAwgHsbBoard::DeleteSequence(UINT pin, const char *sequenceName)
{
    AwgHsbSequenceList::iterator iSeq, begin, end;
    BOOL                         retVal = false;
    AWGHSB_SEQUENCE_TYPE         sequence;

    begin = m_sequenceList[P(pin)].begin(); 
    end   = m_sequenceList[P(pin)].end();
    for (iSeq = begin; iSeq != end; iSeq++)
    {
      sequence = *iSeq;
      if ( 0 == strcmp(sequence.name, sequenceName) )
      {
        retVal = true;
        m_sequenceList[P(pin)].erase(iSeq);
        break;
      }
    }

    return retVal;
}

void StiAwgHsbBoard::DeleteAllSequences (UINT pin)
{
    AwgHsbSequenceList::iterator   i;
    for(i = m_sequenceList[P(pin)].begin(); i != m_sequenceList[P(pin)].end(); i++)
        (*i).waveletList.clear();
    m_sequenceList[P(pin)].clear();
}

void StiAwgHsbBoard::DumpAllSequences (UINT pin)
{
    AwgHsbSequenceList::iterator   i;
    AwgHsbWaveformList::iterator   j;
    char buff[160];
    char msg[2048];
    for(i = m_sequenceList[P(pin)].begin(); i != m_sequenceList[P(pin)].end(); i++)
    {
        sprintf(msg,"\n");
        sprintf(buff,"Sequence Name    : %s\n", (*i).name);
        strcat(msg,buff);
        sprintf(buff,"Sequence Address : 0x%x(%d)\n",(*i).address,(*i).address);
        strcat(msg,buff);
        for (j = (*i).waveletList.begin(); j != (*i).waveletList.end(); j++)
        {
            sprintf(buff,"\n\n");
            strcat(msg,buff);
            sprintf(buff,"\tWaveform Name     : %s\n", (*j).name);
            strcat(msg,buff);
            sprintf(buff,"\tName in Sequencer : %s\n", (*j).asPattern);
            strcat(msg,buff);
            sprintf(buff,"\tEx-Address        : 0x%X(%u)\n", (*j).exAddress,(*j).exAddress); // 32_to_64_porting
            strcat(msg,buff);
            sprintf(buff,"\tIn-Address        : 0x%X(%u)\n", (*j).inAddress,(*j).inAddress); // 32_to_64_porting
            strcat(msg,buff);
            sprintf(buff,"\tNumPoints         : %u\n", (*j).numPoints); // 32_to_64_porting
            strcat(msg,buff);
            sprintf(buff,"\tStop Offset       : 0x%X(%u)\n", (*j).stopOffset,(*j).stopOffset); // 32_to_64_porting
            strcat(msg,buff);
            sprintf(buff,"\tAddress Reset     : %d\n", (*j).addressReset);
            strcat(msg,buff);
            sprintf(buff,"\tRepeat            : %d\n", (*j).repeat);
            strcat(msg,buff);
            sprintf(buff,"\tLoop Count        : %d\n", (*j).loopCount);
            strcat(msg,buff);
            sprintf(buff,"\tLoop Back DMA     : %d\n", (*j).loopBackDma);
            strcat(msg,buff);
            sprintf(buff,"\tSequence Jump     : %s\n", (*j).seqJump?"TRUE":"FALSE");
            strcat(msg,buff);
            sprintf(buff,"\tEnd Triggered     : %d\n", (*j).endTriggered);
            strcat(msg,buff);
            sprintf(buff,"\tStop Immed        : %d\n", (*j).stopImmediate);
            strcat(msg,buff);
            sprintf(buff,"\tSet Flag          : %d\n", (*j).setFlags);
            strcat(msg,buff);
            sprintf(buff,"\tReSet Flag        : %d\n", (*j).resetFlags);
            strcat(msg,buff);
            sprintf(buff,"\tMarker Enabled    : %d\n", (*j).markerEnabled);
            strcat(msg,buff);
            sprintf(buff,"\tMarker SingleShot : %d\n", (*j).markerSingleShot);
            strcat(msg,buff);
            sprintf(buff,"\tMarker Offset     : %d\n", (*j).markerAddress);
            strcat(msg,buff);
            sprintf(buff,"\tJump Address      : 0x%x(%d)\n", (*j).jumpAddress, (*j).jumpAddress);
            strcat(msg,buff);
            sprintf(buff,"\tSync Slave        : %d\n",  (*j).syncSlave);
            strcat(msg,buff); 
            sprintf(buff,"\tSync Enabled      : %d\n",  (*j).syncEnabled);
            strcat(msg,buff);
#ifndef WIN32
            printf(msg);
#endif
            msg[0]='\0';
        }
    }
}
BOOL StiAwgHsbBoard::AddDmaToTable(UINT pin, const char *name,  int dmaAddr)
{
    /*
    djb2
    this algorithm (k=33) was first reported by dan bernstein many years ago in comp.lang.c. 
    another version of this algorithm (now favored by bernstein) uses xor: hash(i) = hash(i - 1) * 33 ^ str[i]; 
    the magic of number 33 (why it works better than many other constants, prime or not) has never been adequately explained.
    */
    unsigned int hash = 5381;
    int c;
    const char *ptr = name;
    while (c = *ptr++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    ULONG index = hash % AWGHSB_MAX_DMA;
    AwgHsbDma *dma = new AwgHsbDma;
    if(dma == NULL)
        return false;
    strcpy(dma->name, name);
    dma->address = dmaAddr;
    if(m_dmaTable[P(pin)][index] == NULL)
        m_dmaTable[P(pin)][index] = dma;
    else
    {
        AwgHsbDma *tmp = m_dmaTable[P(pin)][index];
        while(tmp->next != NULL)
            tmp = tmp->next;
        tmp->next = dma;
    }
	return TRUE;
}

int StiAwgHsbBoard::GetDmaFromTable(UINT pin, const char *name)
{
    /*
    djb2
    this algorithm (k=33) was first reported by dan bernstein many years ago in comp.lang.c. 
    another version of this algorithm (now favored by bernstein) uses xor: hash(i) = hash(i - 1) * 33 ^ str[i]; 
    the magic of number 33 (why it works better than many other constants, prime or not) has never been adequately explained.
    */
    unsigned int hash = 5381;
    int c;
    const char *ptr = name;
    while (c = *ptr++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    ULONG index = hash % AWGHSB_MAX_DMA;
    
    AwgHsbDma *tmp = m_dmaTable[P(pin)][index];
    while(tmp != NULL)
    {
        if(strcmp(name,tmp->name) == 0)
            return tmp->address;
        tmp = tmp->next;
    }

    return -1; //not wavelet with this name has not been loaded to sequencer
}

void StiAwgHsbBoard::DelAllDmasFromTable(UINT pin)
{   
    for(int i = 0; i < AWGHSB_MAX_DMA;  i++)
    {
        AwgHsbDma *tmp = m_dmaTable[P(pin)][i];
        AwgHsbDma *tmp2;
        while(tmp != NULL)
        {
            tmp2 = tmp;
            tmp = tmp->next;
            delete tmp2;
        }
        m_dmaTable[P(pin)][i] = NULL;
    }
}

AwgHsbDma **StiAwgHsbBoard::GetDmaTable(UINT pin)
{   
    return m_dmaTable[P(pin)];
}
// Add a sequence to the list
BOOL StiAwgHsbBoard::GetSequence(UINT pin, const char* sequence, AWGHSB_SEQUENCE_TYPE &thisSequence)
{
    
    AwgHsbSequenceList::iterator   i;

    for(i = m_sequenceList[P(pin)].begin(); i != m_sequenceList[P(pin)].end(); i++)
    {
        if(strcmp((*i).name, sequence) == 0)
        {
            thisSequence = *i; 
            return true;
        }
    }

    return false;
}

UINT StiAwgHsbBoard::GetSequenceCount(UINT pin)
{
	return m_sequenceList[P(pin)].size();
}


BOOL StiAwgHsbBoard::GetSequence(UINT pin, UINT index, AWGHSB_SEQUENCE_TYPE &wave)
{
	AwgHsbSequenceList::iterator		it;
	BOOL					retVal=FALSE;
	UINT					i;

	if (index < m_sequenceList[P(pin)].size())
	{
            it = m_sequenceList[P(pin)].begin();
            for (i=0; i<index; i++)
                it++;
            wave = *it;			
            retVal = TRUE;
	}
	return retVal;
}

// Add a Waveform to the list
UINT StiAwgHsbBoard::AddWaveform(UINT pin, const char *wave, UINT numPoints, USHORT swIntpRatio, USHORT hwIntpRatio, double dacRate, BOOL complex, double scaleVal)
{
    AwgHsbWaveformList::iterator   iCurr, iNext, iEnd;
    AWGHSB_WAVEFORM_TYPE	   currentWave,nextWave,thisWave;
    UINT			   found, placed;

    found = placed = AWGHSB_MEM_SIZE;

    if (strlen(wave) > 63)
        return placed;

    try
    {
        // if list is empty
        if (m_waveformList[P(pin)].size() == 0)
        {
            thisWave.exAddress = 0;
            thisWave.numPoints = numPoints;
            thisWave.swIntpRatio = swIntpRatio;
            thisWave.hwIntpRatio = hwIntpRatio;
            thisWave.dacRate = dacRate;
            thisWave.complex = complex;
            thisWave.scaleVal = scaleVal;
            strcpy(thisWave.name,wave);
            m_waveformList[P(pin)].push_front(thisWave);
            return thisWave.exAddress;
        }

        iCurr = m_waveformList[P(pin)].begin();
        iEnd = m_waveformList[P(pin)].end();
        while (iCurr != iEnd)
        {
            currentWave = *iCurr;
            // if the waveform already exists
            if (0==strcmp(currentWave.name,wave))
            {
                // test for shorter or identical length
                if (currentWave.numPoints >= numPoints)
                {
                    iCurr->numPoints = numPoints;
                    currentWave.numPoints = numPoints;
                    iCurr->swIntpRatio = swIntpRatio;
                    iCurr->hwIntpRatio = hwIntpRatio;
                    iCurr->dacRate = dacRate;
                    iCurr->complex = complex;
                    iCurr->scaleVal = scaleVal;
                    found = currentWave.exAddress;
                    break;
                }
                else
                {	
                    // delete this waveform
                    m_waveformList[P(pin)].erase(iCurr);
                    break;
                }	
            }
            iCurr++;
        }
        // if wave is unique,(i.e. still MAX) place it
        if (found==AWGHSB_MEM_SIZE)
        {
            thisWave.numPoints = numPoints;
            thisWave.swIntpRatio = swIntpRatio;
            thisWave.hwIntpRatio = hwIntpRatio;
            thisWave.dacRate = dacRate;
            thisWave.complex = complex;
            thisWave.scaleVal = scaleVal;
            strcpy(thisWave.name,wave);
            if (m_waveformList[P(pin)].size() == 0)
            {
                thisWave.exAddress = 0;
                m_waveformList[P(pin)].push_front(thisWave);
                return thisWave.exAddress;
            }
            iCurr = iNext = m_waveformList[P(pin)].begin();
            currentWave = *iCurr;

            // if this waveform cannot fit at the beginning
            if (currentWave.exAddress < thisWave.numPoints)
            {
                iNext++;
                
                // while not placed
                while (iNext != iEnd)
                {
                    nextWave = *iNext;
                    
                    // if there is address space between current and next
                    if (nextWave.exAddress >= (currentWave.exAddress+currentWave.numPoints+thisWave.numPoints))
                        break;
                    iCurr++;
                    iNext++;
                    currentWave = *iCurr;
                }
                thisWave.exAddress = currentWave.exAddress + currentWave.numPoints;
            }
            else
            {
                thisWave.exAddress = currentWave.exAddress - thisWave.numPoints;
            }
            if ((thisWave.exAddress + thisWave.numPoints) <= AWGHSB_MEM_SIZE)
            {
                m_waveformList[P(pin)].insert(iNext,thisWave);
                placed = thisWave.exAddress;
            }
            return placed;
        }
        else
            return found;
    }
    catch (...)
    {
            throw "StiAwgHsbBoard::AddWaveform";
    }
}


//Find a waveform in the list
BOOL StiAwgHsbBoard::GetWaveform(UINT pin, const char *name, AWGHSB_WAVEFORM_TYPE &wave, int *idx)
{
	AwgHsbWaveformList::iterator	index,begin,end;
        BOOL				retVal;
	AWGHSB_WAVEFORM_TYPE		thisWave;

        if(idx)
            *idx = 0;
	retVal = FALSE;
	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	for (index = begin; index != end; index++)
	{
            thisWave = *index;
            if (0==strcmp(thisWave.name,name))
            {
                retVal = TRUE;
                wave = thisWave;
                break;
            }

            if(idx)
                (*idx)++;
	}
	return retVal;
}

//Find a waveform in the list
AWGHSB_WAVEFORM_TYPE *StiAwgHsbBoard::GetWaveform(UINT pin, const char *name)
{
	AwgHsbWaveformList::iterator	index,begin,end;

	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
        
	for (index = begin; index != end; index++)
	{
            if (0==strcmp((*index).name,name))
                return &(*index);
	}
	return NULL;
}

UINT StiAwgHsbBoard::GetWaveformCount(UINT pin)
{
	return m_waveformList[P(pin)].size();
}


BOOL StiAwgHsbBoard::GetWaveform(UINT pin, UINT index, AWGHSB_WAVEFORM_TYPE &wave)
{
	AwgHsbWaveformList::iterator		it;
	BOOL		        		retVal=FALSE;
	UINT					i;

	if (index < m_waveformList[P(pin)].size())
	{
		it = m_waveformList[P(pin)].begin();

		for (i=0; i<index; i++)
		{
			it++;
		}
		wave = *it;			
		retVal = TRUE;
	}
	return retVal;
}



// Delete a waveform from the list
BOOL StiAwgHsbBoard::DeleteWaveform (UINT pin, const char *wave)
{
	AwgHsbWaveformList::iterator		index,
								begin,
								end;
	BOOL						retVal;
	AWGHSB_WAVEFORM_TYPE			thisWave;

	retVal = FALSE;

	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	for (index = begin; index != end; index++)
	{
		thisWave = *index;
		if (0==strcmp(thisWave.name,wave))
		{
			retVal = TRUE;
			m_waveformList[P(pin)].erase(index);
			break;
		}
	}
	return retVal;
}

// Delete all waveforms from list for this pin
void StiAwgHsbBoard::DeleteAllWaveforms (UINT pin)
{

	AwgHsbWaveformList::iterator		first,
								last;

	first = m_waveformList[P(pin)].begin();
	last =  m_waveformList[P(pin)].end();

	m_waveformList[P(pin)].erase(first,last);

}

void StiAwgHsbBoard::ClearAllMarkers (UINT pin)
{
	AwgHsbWaveformList::iterator	index, begin,end;
        
	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	for (index = begin; index != end; index++)
        {
            (*index).markerAddress = 0;	
            (*index).markerEnabled = false;
            (*index).markerSingleShot = false;
        }
}
// Delete a waveform from the list
BOOL StiAwgHsbBoard::ClearMarker (UINT pin, const char *wave)
{
	AwgHsbWaveformList::iterator	index,begin,end;
	BOOL				retVal;

	retVal = FALSE;

	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	for (index = begin; index != end; index++)
	{
            if (0==strcmp((*index).name,wave))
            {
                retVal = TRUE;
                (*index).markerAddress = 0;
                (*index).markerEnabled = false;
                (*index).markerSingleShot = false;
                break;
            }
	}
	return retVal;
}
AwgHsbWaveformList StiAwgHsbBoard::GetWaveformList(UINT pin)
{
	return m_waveformList[P(pin)];
}
void StiAwgHsbBoard::SetChanTimeout(UINT pin, double timeout)
{
	m_chanTimeout[P(pin)] = timeout;
}

double StiAwgHsbBoard::GetChanTimeout(UINT pin)
{
	return m_chanTimeout[P(pin)];
}

BOOL StiAwgHsbBoard::GetTimeOutFlag(UINT pin)
{
  BOOL state;

  state = m_timeOutFlag[pin-1];
  m_timeOutFlag[pin-1] = FALSE;
  return state;
}


void StiAwgHsbBoard::SetTimeOutFlag(UINT pin, BOOL state)
{
  m_timeOutFlag[pin-1] = state;
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiAwgHsbBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return TRUE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFF09FF, 0xFFFFFFFF, 0xFFFFFFF0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFF1FD8F1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFF1FD8FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiAwgHsbBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000100, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiAwgHsbBoard::IsRegisterMustShadow (UINT regAddress)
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
    0x00EF,     //   0 0x0000   S   BOARD_ID
    0x0200,     //   1 0x0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0x0002   S   INTERRUPT_ENABLE
    0x0000,     //   3 0x0003   S   INTERRUPT READBACK REGISTER

    0x0000,     //   4 0x0004   N   RESERVED2
    0x0000,     //   5 0x0005   N   RESERVED3
    0x0000,     //   6 0x0006   N   RESERVED4
    0x0000,     //   7 0x0007   N   RESERVED5
    
	0x0001,     //   8 0x0008   W	_CTRL
    0x0000,     //   9 0x0009   R/W _SYN_DIR
    0x0012,     //  10 0x000A   R/W _CLKGEN_CTRL
    0x0100,     //  11 0x000B   S	_DDS_REF_PLL
    
	0x0065,     //  12 0x000C   R/W _DDS_INST
    0xFFFF,     //  13 0x000D   R/W _DDS_DATA1
    0xFFFF,     //  14 0x000E   R/W _DDS_DATA2
    0x00C3,     //  15 0x000F   R/W _PLL_DIV
    
	0x0100,     //  16 0x0010   S	_ADC_CLK_PLL
    0x0000,     //  17 0x0011   N
    0x0000,     //  18 0x0012   N
    0x0000,     //  19 0x0013   N
    
	0x0000,     //  20 0x0014   N
    0x0000,     //  21 0x0015   N
    0x0000,     //  22 0x0016   N
    0x0000,     //  23 0x0017   N
    
	0x0000,     //  24 0x0018   N 
    0x0000,     //  25 0x0019   N
    0x0000,     //  26 0x001A   N
    0x0000,     //  27 0x001B   N
    
	0x0000,     //  28 0x001C   N
    0x0000,     //  29 0x001D   N
    0x0000,     //  30 0x001E   N
    0x0000,     //  31 0x001F   N
    
	0x0000,     //  32 0x0020   N
    0x0000,     //  33 0x0021   N
    0x0000,     //  34 0x0022   N
    0x0000,     //  35 0x0023   N
    
	0x0000,     //  36 0x0024   N
    0x0000,     //  37 0x0025   N
    0x0000,     //  38 0x0026   N
    0x0000,     //  39 0x0027   N
    
	0x0000,     //  40 0x0028   N
    0x0000,     //  41 0x0029   N
    0x0000,     //  42 0x002A   N
    0x0000,     //  43 0x002B   N
    
	0x0000,     //  44 0x002C   N
    0x0000,     //  45 0x002D   N
    0x0000,     //  46 0x002E   N
    0x0000,     //  47 0x002F   N
    
	0x0000,     //  48 0x0030   N 
    0x0000,     //  49 0x0031   N
    0x0000,     //  50 0x0032   N
    0x0000,     //  51 0x0033   N
    
	0x0000,     //  52 0x0034   N
    0x0000,     //  53 0x0035   N
    0x0000,     //  54 0x0036   N
    0x0000,     //  55 0x0037   N
    
	0x0000,     //  56 0x0038   N
    0x0000,     //  57 0x0039   N
    0x0000,     //  58 0x003A   N
    0x0000,     //  59 0x003B   N
    
	0x0000,     //  60 0x003C   N  
    0x0000,     //  61 0x003D   N  
    0x0000,     //  62 0x003E   N
    0x0000,     //  63 0x003F   N
    
	0x3FFF,     //  64 0x0040   R/W	_DUT_RLY
    0x7FFF,     //  65 0x0041   R/W _ACBUS_RLY
    0xEFFF,     //  66 0x0042   R/W _CH1_RLY
    0xEFFF,     //  67 0x0043   R/W _CH2_RLY
    
	0xEDFF,     //  68 0x0044   N
    0xEDFF,     //  69 0x0045   N
    0xEDFF,     //  70 0x0046   N
    0xEDFF,     //  71 0x0047   N
    
	0xEDFF,     //  72 0x0048   N   
    0xEDFF,     //  73 0x0049   N
    0xEDFF,     //  74 0x004A   N
    0xEDFF,     //  75 0x004B   N
    
	0xEDFF,     //  76 0x004C   N
    0xEDFF,     //  77 0x004D   N
    0xEDFF,     //  78 0x004E   N
    0xEDFF,     //  79 0x004F   N
    
	0xEDFF,     //  80 0x0050   N
    0xEDFF,     //  81 0x0051   N   
    0xEDFF,     //  82 0x0052   N
    0xEDFF,     //  83 0x0053   N
    
	0xEDFF,     //  84 0x0054   N
    0xEDFF,     //  85 0x0055   N
    0xEDFF,     //  86 0x0056   N
    0xEDFF,     //  87 0x0057   N
    
	0xEDFF,     //  88 0x0058   N
    0xEDFF,     //  89 0x0059   N
    0xEDFF,     //  90 0x005A   N
    0xEDFF,     //  91 0x005B   N
    
	0xEDFF,     //  92 0x005C   N
    0xEDFF,     //  93 0x005D   N
    0xEDFF,     //  94 0x005E   N
    0xEDFF,     //  95 0x005F   N
    
	0xEDFF,     //  96 0x0060   N 
    0xEDFF,     //  97 0x0061   N 
    0xEDFF,     //  98 0x0062   N
    0xEDFF,     //  99 0x0063   N
    
	0xEDFF,     // 100 0x0064   N
    0xEDFF,     // 101 0x0065   N
    0xEDFF,     // 102 0x0066   N
    0xEDFF,     // 103 0x0067   N
    
	0xEDFF,     // 104 0x0068   N
    0xEDFF,     // 105 0x0069   N
    0xEDFF,     // 106 0x006A   N
    0xEDFF,     // 107 0x006B   N
    
	0xEDFF,     // 108 0x006C   N
    0xEDFF,     // 109 0x006D   N
    0xEDFF,     // 110 0x006E   N
    0xEDFF,     // 111 0x006F   N
    
	0xEDFF,     // 112 0x0070   N
    0xEDFF,     // 113 0x0071   N
    0xEDFF,     // 114 0x0072   N
    0xEDFF,     // 115 0x0073   N
    
	0xEDFF,     // 116 0x0074   N
    0xEDFF,     // 117 0x0075   N
    0xEDFF,     // 118 0x0076   N
    0xEDFF,     // 119 0x0077   N
    
	0xEDFF,     // 120 0x0078   N
    0xEDFF,     // 121 0x0079   N
    0xEDFF,     // 122 0x007A   N
    0xEDFF,     // 123 0x007B   N
    
	0xEDFF,     // 124 0x007C   N
    0xEDFF,     // 125 0x007D   N
    0xEDFF,     // 126 0x007E   N
    0xEDFF,     // 127 0x007F   N
    
	0x0000,     // 128 0x0080   S
    0x0000,     // 129 0x0081   N
    0x0000,     // 130 0x0082   N
    0x0000,     // 131 0x0083   N
    
	0x0000,     // 132 0x0084   N
    0x0000,     // 133 0x0085   N
    0x0000,     // 134 0x0086   N
    0x0000,     // 135 0x0087   N
    
	0x0000,     // 136 0x0088   N
    0x0000,     // 137 0x0089   N
    0x0000,     // 138 0x008A   N
    0x0000,     // 139 0x008B   N
    
	0x0000,     // 140 0x008C   N
    0x0000,     // 141 0x008D   N
    0x0000,     // 142 0x008E   N
    0x0000,     // 143 0x008F   N
    
	0x0000,     // 144 0x0090   N   
    0x0000,     // 145 0x0091   N
    0x0000,     // 146 0x0092   N
    0x0000,     // 147 0x0093   N
    
	0x0000,     // 148 0x0094   N
    0x0000,     // 149 0x0095   N
    0x0000,     // 150 0x0096   N
    0x0000,     // 151 0x0097   N
    
	0x0000,     // 152 0x0098   N   
    0x0000,     // 153 0x0099   N   
    0x0000,     // 154 0x009A   N
    0x0000,     // 155 0x009B   N
    
	0x0000,     // 156 0x009C   N
    0x0000,     // 157 0x009D   N
    0x0000,     // 158 0x009E   N
    0x0000,     // 159 0x009F   N
    
	0x0000,     // 160 0x00A0   N
    0x0000,     // 161 0x00A1   N
    0x0000,     // 162 0x00A2   N
    0x0000,     // 163 0x00A3   N
    
	0x0000,     // 164 0x00A4   N
    0x0000,     // 165 0x00A5   N
    0x0000,     // 166 0x00A6   N
    0x0000,     // 167 0x00A7   N
    
	0x0000,     // 168 0x00A8   N
    0x0000,     // 169 0x00A9   N
    0x0000,     // 170 0x00AA   N
    0x0000,     // 171 0x00AB   N
    
	0x0000,     // 172 0x00AC   N
    0x0000,     // 173 0x00AD   N
    0x0000,     // 174 0x00AE   N
    0x0000,     // 175 0x00AF   N
    
	0x0000,     // 176 0x00B0   N
    0x0000,     // 177 0x00B1   N
    0x0000,     // 178 0x00B2   N
    0x0000,     // 179 0x00B3   N
    
	0x0000,     // 180 0x00B4   N
    0x0000,     // 181 0x00B5   N
    0x0000,     // 182 0x00B6   N
    0x0000,     // 183 0x00B7   N
    
	0x0000,     // 184 0x00B8   N
    0x0000,     // 185 0x00B9   N
    0x0000,     // 186 0x00BA   N
    0x0000,     // 187 0x00BB   N
    
	0x0000,     // 188 0x00BC   N
    0x0000,     // 189 0x00BD   N
    0x0000,     // 190 0x00BE   N
    0x0000,     // 191 0x00BF   N
    
	0x0000,     // 192 0x00C0   N
    0x0000,     // 193 0x00C1   N
    0x0000,     // 194 0x00C2   N
    0x0000,     // 195 0x00C3   N
    
	0x0000,     // 196 0x00C4   N
    0x0000,     // 197 0x00C5   N
    0x0000,     // 198 0x00C6   N
    0x0000,     // 199 0x00C7   N
    
	0x0000,     // 200 0x00C8   N
    0x0000,     // 201 0x00C9   N
    0x0000,     // 202 0x00CA   N
    0x0000,     // 203 0x00CB   N
    
	0x0000,     // 204 0x00CC   N
    0x0000,     // 205 0x00CD   N
    0x0000,     // 206 0x00CE   N
    0x0000,     // 207 0x00CF   N
    
	0x0000,     // 208 0x00D0   N
    0x0000,     // 209 0x00D1   N
    0x0000,     // 210 0x00D2   N
    0x0000,     // 211 0x00D3   N
    
	0x0000,     // 212 0x00D4   N
    0x0000,     // 213 0x00D5   N
    0x0000,     // 214 0x00D6   N
    0x0000,     // 215 0x00D7   N
    
	0x0000,     // 216 0x00D8   N
    0x0000,     // 217 0x00D9   N
    0x0000,     // 218 0x00DA   N
    0x0000,     // 219 0x00DB   N
    
	0x0000,     // 220 0x00DC   N
    0x0000,     // 221 0x00DD   N
    0x0000,     // 222 0x00DE   N
    0x0000,     // 223 0x00DF   N
    
	0x0000,     // 224 0x00E0   N
    0x0000,     // 225 0x00E1   N
    0x0000,     // 226 0x00E2   N
    0x0000,     // 227 0x00E3   N
    
	0x0000,     // 228 0x00E4   N
    0x0000,     // 229 0x00E5   N
    0x0000,     // 230 0x00E6   N
    0x0000,     // 231 0x00E7   N
    
	0x0000,     // 232 0x00E8   N
    0x0000,     // 233 0x00E9   N
    0x0000,     // 234 0x00EA   N
    0x0000,     // 235 0x00EB   N
    
	0x0000,     // 236 0x00EC   N
    0x0000,     // 237 0x00ED   N
    0x0000,     // 238 0x00EE   N
    0x0000,     // 239 0x00EF   N
    
	0x0000,     // 240 0x00F0   N
    0x0000,     // 241 0x00F1   N
    0x0000,     // 242 0x00F2   N
    0x0000,     // 243 0x00F3   N
    
	0x0000,     // 244 0x00F4   N
    0x0000,     // 245 0x00F5   N
    0x0000,     // 246 0x00F6   N
    0x0000,     // 247 0x00F7   N
    
	0x0000,     // 248 0x00F8   N
    0x0000,     // 249 0x00F9   N
    0x0000,     // 250 0x00FA   N
    0x0000,     // 251 0x00FB   N
    
	0x0000,     // 252 0x00FC   N
    0x0000,     // 253 0x00FD   N
    0x0000,     // 254 0x00FE   N
    0x0000,     // 255 0x00FF   N
    
	0x0003,     // 256 0x0100   S	_WFMC_VER
    0x0000,     // 257 0x0101   R/W _SYN_CTRL
    0x0000,     // 258 0x0102   R/W _SYN_DRV_SEL
    0x0000,     // 259 0x0103   R/W	_SYN_CLK_SEL
    
	0x0000,     // 260 0x0104   N
    0x0000,     // 261 0x0105   N
    0x0000,     // 262 0x0106   N
    0x1100,     // 263 0x0107   S	_WFMC_DCM
    
	0x0000,     // 264 0x0108   R/W	_1_DMA_CTRL
    0x0000,     // 265 0x0109   R/W	_1_DMA_ADDR_L
    0x0000,     // 266 0x010A   R/W	_1_DMA_ADDR_H
    0x0000,     // 267 0x010B   M	_1_DMA_DATA_L
    
	0x0000,     // 268 0x010C   M	_1_DMA_DATA_H
    0x0000,     // 269 0x010D   R/W	_1_WF_CTRL
    0x0000,     // 270 0x010E   M	_1_LIST_CTRL
    0x0000,     // 271 0x010F   M	_1_LIST_ADDR_L
    
	0x0000,     // 272 0x0110   M	_1_LIST_ADDR_H
    0x0000,     // 273 0x0111   M	_1_LIST_LEN_L
    0x0000,     // 274 0x0112   M	_1_LIST_LEN_H
    0x0000,     // 275 0x0113   M	_1_LIST_LOOP
    
	0x0004,     // 276 0x0114   S	_1_STATUS
    0x7FFC,     // 277 0x0115   R/W	_1_FORCE
    0x0F5B,     // 278 0x0116   R/W _1_GAIN
    0x07FF,     // 279 0x0117   R/W	_1_OFFSET
    
	0x0000,     // 280 0x0118   N
    0x0000,     // 281 0x0119   N
    0x0000,     // 282 0x011A   N
    0x0000,     // 283 0x011B   N
    
	0x0000,     // 284 0x011C   N
    0x0000,     // 285 0x011D   N
    0x0000,     // 286 0x011E   N
    0x0000,     // 287 0x011F   N
    
	0x0000,     // 288 0x0120   N
    0x0000,     // 289 0x0121   N
    0x0000,     // 290 0x0122   N
    0x0000,     // 291 0x0123   N
    
	0x0000,     // 292 0x0124   N
    0x0000,     // 293 0x0125   N
    0x0000,     // 294 0x0126   N
    0x0000,     // 295 0x0127   N
    
	0x0000,     // 296 0x0128   N
    0x0000,     // 297 0x0129   N
    0x0000,     // 298 0x012A   N
    0x0000,     // 299 0x012B   N
    
	0x0000,     // 300 0x012C   N
    0x0000,     // 301 0x012D   N
    0x0000,     // 302 0x012E   N
    0x0000,     // 303 0x012F   N
    
	0x0000,     // 304 0x0130   N
    0x0000,     // 305 0x0131   N
    0x0000,     // 306 0x0132   N
    0x0000,     // 307 0x0133   N
    
	0x0000,     // 308 0x0134   N
    0x0000,     // 309 0x0135   N
    0x0000,     // 310 0x0136   N
    0x0000,     // 311 0x0137   N
    
	0x0000,     // 312 0x0138   N
    0x0000,     // 313 0x0139   N
    0x0000,     // 314 0x013A   N
    0x0000,     // 315 0x013B   N
    
	0x0000,     // 316 0x013C   N
    0x0000,     // 317 0x013D   N
    0x0000,     // 318 0x013E   N
    0x0000,     // 319 0x013F   N
    
	0x0000,     // 320 0x0140   N
    0x0000,     // 321 0x0141   N
    0x0000,     // 322 0x0142   N
    0x0000,     // 323 0x0143   N
    
	0x0000,     // 324 0x0144   N
    0x0000,     // 325 0x0145   N
    0x0000,     // 326 0x0146   N
    0x0000,     // 327 0x0147   N
    
	0x0000,     // 328 0x0148   N
    0x0000,     // 329 0x0149   N
    0x0000,     // 330 0x014A   N
    0x0000,     // 331 0x014B   N
    
	0x0000,     // 332 0x014C   N
    0x0000,     // 333 0x014D   N
    0x0000,     // 334 0x014E   N
    0x0000,     // 335 0x014F   N
    
	0x0000,     // 336 0x0150   N
    0x0000,     // 337 0x0151   N
    0x0000,     // 338 0x0152   N
    0x0000,     // 339 0x0153   N
    
	0x0000,     // 340 0x0154   N
    0x0000,     // 341 0x0155   N
    0x0000,     // 342 0x0156   N
    0x0000,     // 343 0x0157   N
    
	0x0000,     // 344 0x0158   N
    0x0000,     // 345 0x0159   N
    0x0000,     // 346 0x015A   N
    0x0000,     // 347 0x015B   N
    
	0x0000,     // 348 0x015C   N
    0x0000,     // 349 0x015D   N
    0x0000,     // 350 0x015E   N
    0x0000,     // 351 0x015F   N
    
	0x0000,     // 352 0x0160   N
    0x0000,     // 353 0x0161   N
    0x0000,     // 354 0x0162   N
    0x0000,     // 355 0x0163   N
    
	0x0000,     // 356 0x0164   N
    0x0000,     // 357 0x0165   N
    0x0000,     // 358 0x0166   N
    0x0000,     // 359 0x0167   N
    
	0x0000,     // 360 0x0168   N
    0x0000,     // 361 0x0169   N
    0x0000,     // 362 0x016A   N
    0x0000,     // 363 0x016B   N
    
	0x0000,     // 364 0x016C   N
    0x0000,     // 365 0x016D   N
    0x0000,     // 366 0x016E   N
    0x0000,     // 367 0x016F   N
    
	0x0000,     // 368 0x0170   N
    0x0000,     // 369 0x0171   N
    0x0000,     // 370 0x0172   N
    0x0000,     // 371 0x0173   N
    
	0x0000,     // 372 0x0174   N
    0x0000,     // 373 0x0175   N
    0x0000,     // 374 0x0176   N
    0x0000,     // 375 0x0177   N
    
	0x0000,     // 376 0x0178   N
    0x0000,     // 377 0x0179   N
    0x0000,     // 378 0x017A   N
    0x0000,     // 379 0x017B   N
    
	0x0000,     // 380 0x017C   N
    0x0000,     // 381 0x017D   N
    0x0000,     // 382 0x017E   N
    0x0000,     // 383 0x017F   N
    
	0x0000,     // 384 0x0180   N
    0x0000,     // 385 0x0181   N
    0x0000,     // 386 0x0182   N
    0x0000,     // 387 0x0183   N
    
	0x0000,     // 388 0x0184   N
    0x0000,     // 389 0x0185   N
    0x0000,     // 390 0x0186   N
    0x0000,     // 391 0x0187   N
    
	0x0000,     // 392 0x0188   R/W	_2_DMA_CTRL
    0x0000,     // 393 0x0189   R/W	_2_DMA_ADDR_L
    0x0000,     // 394 0x018A   R/W	_2_DMA_ADDR_H
    0x0000,     // 395 0x018B   M	_2_DMA_DATA_L
    
	0x0000,     // 396 0x018C   M	_2_DMA_DATA_H
    0x0000,     // 397 0x018D   R/W	_2_WF_CTRL
    0x0000,     // 398 0x018E   R/W	_2_LIST_CTRL
    0x0000,     // 399 0x018F   M	_2_LIST_ADDR_L
    
	0x0000,     // 400 0x0190   M	_2_LIST_ADDR_H
    0x0000,     // 401 0x0191   M	_2_LIST_LEN_L
    0x0000,     // 402 0x0192   M	_2_LIST_LEN_H
    0x0000,     // 403 0x0193   M	_2_LIST_LOOP
    
	0x0004,     // 404 0x0194   S	_2_STATUS
    0x7FFC,     // 405 0x0195   R/W	_2_FORCE
    0x0F5B,     // 406 0x0196   R/W _2_GAIN
    0x07FF,     // 407 0x0197   R/W	_2_OFFSET?
    
	0x0000,     // 408 0x0198   N
    0x0000,     // 409 0x0199   N
    0x0000,     // 410 0x019A   N
    0x0000,     // 411 0x019B   N
    
	0x0000,     // 412 0x019C   N
    0x0000,     // 413 0x019D   N
    0x0000,     // 414 0x019E   N
    0x0000,     // 415 0x019F   N
    
	0x0000,     // 416 0x01A0   N
    0x0000,     // 417 0x01A1   N
    0x0000,     // 418 0x01A2   N
    0x0000,     // 419 0x01A3   N
    
	0x0000,     // 420 0x01A4   N
    0x0000,     // 421 0x01A5   N
    0x0000,     // 422 0x01A6   N
    0x0000,     // 423 0x01A7   N
    
	0x0000,     // 424 0x01A8   N
    0x0000,     // 425 0x01A9   N
    0x0000,     // 426 0x01AA   N
    0x0000,     // 427 0x01AB   N
    
	0x0000,     // 428 0x01AC   N
    0x0000,     // 429 0x01AD   N
    0x0000,     // 430 0x01AE   N
    0x0000,     // 431 0x01AF   N
    
	0x0000,     // 432 0x01B0   N
    0x0000,     // 433 0x01B1   N
    0x0000,     // 434 0x01B2   N
    0x0000,     // 435 0x01B3   N
    
	0x0000,     // 436 0x01B4   N
    0x0000,     // 437 0x01B5   N
    0x0000,     // 438 0x01B6   N
    0x0000,     // 439 0x01B7   N
    
	0x0000,     // 440 0x01B8   N
    0x0000,     // 441 0x01B9   N
    0x0000,     // 442 0x01BA   N
    0x0000,     // 443 0x01BB   N
    
	0x0000,     // 444 0x01BC   N
    0x0000,     // 445 0x01BD   N
    0x0000,     // 446 0x01BE   N
    0x0000,     // 447 0x01BF   N
    
	0x0000,     // 448 0x01C0   N
    0x0000,     // 449 0x01C1   N
    0x0000,     // 450 0x01C2   N
    0x0000,     // 451 0x01C3   N
    
	0x0000,     // 452 0x01C4   N
    0x0000,     // 453 0x01C5   N
    0x0000,     // 454 0x01C6   N
    0x0000,     // 455 0x01C7   N
    
	0x0000,     // 456 0x01C8   N
    0x0000,     // 457 0x01C9   N
    0x0000,     // 458 0x01CA   N
    0x0000,     // 459 0x01CB   N
    
	0x0000,     // 460 0x01CC   N
    0x0000,     // 461 0x01CD   N
    0x0000,     // 462 0x01CE   N
    0x0000,     // 463 0x01CF   N
    
	0x0000,     // 464 0x01D0   N
    0x0000,     // 465 0x01D1   N
    0x0000,     // 466 0x01D2   N
    0x0000,     // 467 0x01D3   N
    
	0x0000,     // 468 0x01D4   N
    0x0000,     // 469 0x01D5   N
    0x0000,     // 470 0x01D6   N
    0x0000,     // 471 0x01D7   N
    
	0x0000,     // 472 0x01D8   N
    0x0000,     // 473 0x01D9   N
    0x0000,     // 474 0x01DA   N
    0x0000,     // 475 0x01DB   N
    
	0x0000,     // 476 0x01DC   N
    0x0000,     // 477 0x01DD   N
    0x0000,     // 478 0x01DE   N
    0x0000,     // 479 0x01DF   N
    
	0x0000,     // 480 0x01E0   N
    0x0000,     // 481 0x01E1   N
    0x0000,     // 482 0x01E2   N
    0x0000,     // 483 0x01E3   N
    
	0x0000,     // 484 0x01E4   N
    0x0000,     // 485 0x01E5   N
    0x0000,     // 486 0x01E6   N
    0x0000,     // 487 0x01E7   N
    
	0x0000,     // 488 0x01E8   N
    0x0000,     // 489 0x01E9   N
    0x0000,     // 490 0x01EA   N
    0x0000,     // 491 0x01EB   N
    
	0x0000,     // 492 0x01EC   N
    0x0000,     // 493 0x01ED   N
    0x0000,     // 494 0x01EE   N
    0x0000,     // 495 0x01EF   N
    
	0x0000,     // 496 0x01F0   N
    0x0000,     // 497 0x01F1   N
    0x0000,     // 498 0x01F2   N
    0x0000,     // 499 0x01F3   N
    
	0x0000,     // 500 0x01F4   N
    0x0000,     // 501 0x01F5   N
    0x0000,     // 502 0x01F6   N
    0x0000,     // 503 0x01F7   N
    
	0x0000,     // 504 0x01F8   N
    0x0000,     // 505 0x01F9   N
    0x0000,     // 506 0x01FA   N
    0x0000,     // 507 0x01FB   N
    
	0x0000,     // 508 0x01FC   N
    0x0000,     // 509 0x01FD   N
    0x0000,     // 510 0x01FE   N
    0x0000      // 511 0x01FF   N
};


void StiAwgHsbBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}

// class AwgHsbState implementation

AwgHsbState::AwgHsbState()
{
    vcoDivider = 0;
}

// class AwgHsbChannelState implementation

AwgHsbChannelState::AwgHsbChannelState()
{
    pinNumber = 0;
}


