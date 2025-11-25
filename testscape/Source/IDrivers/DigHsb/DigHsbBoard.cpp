//
// Copyright (c) 2005 LTX Corp.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// DIGHSB Board Support information.
// This module is used to manage DIGHSB board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "DigHsbBoard.h"

#define DIGHSB_BOARD_VERSION 1

StiDigHsbShadow::StiDigHsbShadow ()
{
    int i, j;
    m_hs = NULL;
    m_testState = NULL;
    m_altHs.m_key = DIGHSB_HS_KEY;
    // Initialize hardware status stucture in m_altHs.
    for (i = 0 ; i < 2 ; i++)
    {
        DigHsbChannelState& channelState = m_altHs.channelStatus[i];
        channelState.gain           = DIGHSB_GAIN_OFF;
        channelState.atten          = DIGHSB_ATTEN_OPEN;
        channelState.offsetDac      = 0.0;
        channelState.offsetDacBits  = 0;
        channelState.compDac[0]     = 0.0;
        channelState.compDacBits[0] = 0;
        channelState.compDac[1]     = 0.0;
        channelState.compDacBits[1] = 0;
          
        channelState.selectedAddress= 0;
        channelState.selectedNumPoints  = 0;
        channelState.selectedLoops      = 1;
        channelState.utpAverage = 1;
        channelState.selectedSixteenBits    = FALSE;
        channelState.lastStartAddress   = 0;

        channelState.range          = DIGHSB_RANGE_NONE;
        channelState.filter         = DIGHSB_FILTER_NONE;
        channelState.trigger[DIGHSB_START_MUX]       = DIGHSB_TRIGGER_CPU;
        channelState.trigger[DIGHSB_STOP_MUX]       = DIGHSB_TRIGGER_CPU;
        channelState.trigger[DIGHSB_TRIG_MUX]       = DIGHSB_TRIGGER_CPU;

        channelState.connection     = DIGHSB_CONN_NONE;
        channelState.reference      = DIGHSB_OFFSET_NONE;
        channelState.markerEnabled  = FALSE;
        channelState.master         = FALSE;
        channelState.line           = SYNCBUS_LINE_1;

        for(j = 0; j < DIGHSB_MAX_NUM_WAVES; j++)
        {
            channelState.waveformList[j].name[0]    = '\0';
            channelState.waveformList[j].address    = 0;
            channelState.waveformList[j].numPoints  = 0;
            channelState.waveformList[j].loops      = 1;
            channelState.waveformList[j].utpAverage = 1;   
            channelState.waveformList[j].complex    = FALSE;
            channelState.waveformList[j].sixteenBits= FALSE;
        }
        channelState.selectedWaveform = 0;
        channelState.curUsedWaveform  = 0;
    }
}

StiDigHsbShadow::StiDigHsbShadow (const StiDigHsbShadow& source)
{
    *this = source;
}

StiDigHsbShadow& StiDigHsbShadow::operator = (const StiDigHsbShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiDigHsbShadow::~StiDigHsbShadow ()
{
}


BOOL StiDigHsbShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == DIGHSB_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiDigHsbShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (DigHsbHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

void StiDigHsbShadow::SetSelectedNumPoints (UINT pin, UINT numPoints)
{
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);
    chanState->selectedNumPoints = numPoints;
}
void StiDigHsbShadow::SetSelectedLoops (UINT pin, UINT loops)
{
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);
    chanState->selectedLoops = loops;
}
void StiDigHsbShadow::SetSelectedAddress (UINT pin, UINT adr)
{
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);
    chanState->selectedAddress = adr;
}
void StiDigHsbShadow::AddWaveform(UINT pin, const char *wave, ULONG startAddress, UINT numPoints, USHORT loops, USHORT utpAverage, BOOL complex, BOOL sixteenBits)
{
    BOOL found = FALSE;
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);
    for(UINT i = 0; i < chanState->curUsedWaveform ; i++)
    {
        if(strcmp(chanState->waveformList[i].name, wave) == 0)
        {
            chanState->waveformList[i].address                 = startAddress;
            chanState->waveformList[i].numPoints               = numPoints;
            chanState->waveformList[i].loops                   = loops;
            chanState->waveformList[i].utpAverage              = utpAverage;
            chanState->waveformList[i].complex                 = complex;
            chanState->waveformList[i].sixteenBits             = sixteenBits;
            chanState->selectedWaveform = i;
            found = TRUE;
            break;
        }
    }
    if(!found)
    {
        strcpy(chanState->waveformList[chanState->curUsedWaveform].name, wave);
        chanState->waveformList[chanState->curUsedWaveform].address     = startAddress;
        chanState->waveformList[chanState->curUsedWaveform].numPoints = numPoints; 
        chanState->waveformList[chanState->curUsedWaveform].loops       = loops;
        chanState->waveformList[chanState->curUsedWaveform].utpAverage  = utpAverage;
        chanState->waveformList[chanState->curUsedWaveform].complex     = complex;
        chanState->waveformList[chanState->curUsedWaveform].sixteenBits = sixteenBits; 
        chanState->selectedWaveform = chanState->curUsedWaveform;
        chanState->curUsedWaveform++;
    }
    chanState->selectedAddress      = startAddress;
    chanState->selectedNumPoints    = numPoints;
    chanState->selectedLoops        = loops;
    chanState->selectedSixteenBits  = sixteenBits;
}


BOOL StiDigHsbShadow::GetWaveform(UINT pin, const char *name, DIGHSB_WAVEFORM &wave)
{
    BOOL found = FALSE;
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);

    for(UINT i = 0; i < chanState->curUsedWaveform; i++)
    {
        if(strcmp(chanState->waveformList[i].name, name) == 0)
        {
            wave.address     = chanState->waveformList[i].address;
            wave.numPoints   = chanState->waveformList[i].numPoints;
            wave.loops       = chanState->waveformList[i].loops;
            wave.complex     = chanState->waveformList[i].complex;
            wave.sixteenBits = chanState->waveformList[i].sixteenBits;
            wave.utpAverage  = chanState->waveformList[i].utpAverage;
            found = TRUE;
            break;
        }
    }

    return found;
}


void StiDigHsbShadow::SetGain  (UINT pin, DIGHSB_GAIN_TYPE gain)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->gain = gain;
}

void StiDigHsbShadow::SetAttenuation  (UINT pin, DIGHSB_ATTEN_TYPE atten)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->atten = atten;
}


void StiDigHsbShadow::SetOffsetDac  (UINT pin, float value)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->offsetDac = value;
}

float StiDigHsbShadow::GetOffsetDac  (UINT pin)
{
    return (GetChannelPtr(pin)->offsetDac);
}

void StiDigHsbShadow::SetOffsetDacBits  (UINT pin, UINT bits)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->offsetDacBits = bits;
}


void StiDigHsbShadow::SetCompDacBits  (UINT pin, DIGHSB_COMPDAC_TYPE dac, UINT bits)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->compDacBits[dac] = bits;
}


void StiDigHsbShadow::SetClockMode (UINT pin, BOOL mode)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->clockMode = mode;
}

BOOL StiDigHsbShadow::GetClockMode (UINT pin)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    return chs->clockMode;
}
void StiDigHsbShadow::SetAllGdtRelays (UINT pin, DIGHSB_RELAY_STATE state)
{
    for(int relay = (int)DIGHSB_DUT_POS_RELAY; relay <= (int)DIGHSB_DUT_COAX_RELAY; relay++)
        SetGdtRelay(pin,(DIGHSB_GDT_RELAY)relay,state);
}
void StiDigHsbShadow::SetGdtRelay (UINT pin, DIGHSB_GDT_RELAY relay, DIGHSB_RELAY_STATE state)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->gdtRelays[relay] = state;
}

void StiDigHsbShadow::SetRange  (UINT pin, DIGHSB_RANGE range)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->range = range;
}
DIGHSB_RANGE StiDigHsbShadow::GetRange (UINT pin)
{
    return (GetChannelPtr(pin)->range);
}
void StiDigHsbShadow::SetLoTuningWord  (UINT pin, unsigned64 tuningWord)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->loTuningWord = tuningWord;
}
void StiDigHsbShadow::SetDecimationRatio  (UINT pin, USHORT decimationRatio)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->decimationRatio = decimationRatio;
}
void StiDigHsbShadow::SetDDCFlag  (UINT pin, BOOL flag)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->DDCFlag = flag;
}
void StiDigHsbShadow::SetBurstFlag  (UINT pin, BOOL flag)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->burstFlag = flag;
}
void StiDigHsbShadow::SetTestModeFlag  (UINT pin, BOOL flag)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->testModeFlag = flag;
}
void StiDigHsbShadow::SetUTPTestModeFlag  (UINT pin, BOOL flag)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->utpTestModeFlag = flag;
}
USHORT StiDigHsbShadow::GetDecimationRatio(UINT pin)
{
    return (GetChannelPtr(pin)->decimationRatio);
}
BOOL StiDigHsbShadow::GetDDCFlag(UINT pin)
{
    return (GetChannelPtr(pin)->DDCFlag);
}
BOOL StiDigHsbShadow::GetBurstFlag(UINT pin)
{
    return (GetChannelPtr(pin)->burstFlag);
}
BOOL StiDigHsbShadow::GetTestModeFlag(UINT pin)
{
    return (GetChannelPtr(pin)->testModeFlag);
}
BOOL StiDigHsbShadow::GetUTPTestModeFlag(UINT pin)
{
    return (GetChannelPtr(pin)->utpTestModeFlag);
}
BOOL StiDigHsbShadow::GetSelectedSixteenBits(UINT pin)
{
    return (GetChannelPtr(pin)->selectedSixteenBits);
}
void StiDigHsbShadow::SetConnection  (UINT pin, DIGHSB_CONN_TYPE connection)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->connection = connection;
}

DIGHSB_CONN_TYPE StiDigHsbShadow::GetConnection (UINT pin)
{
    return (GetChannelPtr(pin)->connection);
}

void StiDigHsbShadow::SetReference(UINT pin, DIGHSB_OFFSET_TYPE reference)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->reference = reference;
}

DIGHSB_OFFSET_TYPE StiDigHsbShadow::GetReference(UINT pin)
{
    return (GetChannelPtr(pin)->reference);
}

void StiDigHsbShadow::SetFilter  (UINT pin, DIGHSB_FILTER filter)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->filter = filter;
}

DIGHSB_FILTER StiDigHsbShadow::GetFilter  (UINT pin)
{
    return (GetChannelPtr(pin)->filter);
}

void StiDigHsbShadow::SetClockFreq (double freq)
{
    DigHsbChannelState* chs;
    chs = GetChannelPtr(DIGHSB_CHAN_1);
    chs->clockFreq = freq;
    chs = GetChannelPtr(DIGHSB_CHAN_2);
    chs->clockFreq = freq;
}

void StiDigHsbShadow::SetSampleRate (UINT pin, DIGHSB_CLKSEL clock, double sampleRate)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->sampleRate = sampleRate;
    chs->sampleClock = clock;
}

void StiDigHsbShadow::SetSelectedWaveform (UINT pin, UINT idx)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->selectedWaveform = idx;
}
void StiDigHsbShadow::SetSelectedSixteenBits (UINT pin, BOOL sixteenBits)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->selectedSixteenBits = sixteenBits;
}

double StiDigHsbShadow::GetSampleRate(UINT pin)
{
    return (GetChannelPtr(pin)->sampleRate);
}
void StiDigHsbShadow::SetLoFrequency(UINT pin, double loFreq)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->loFrequency = loFreq;
}
void StiDigHsbShadow::SetCarrierFrequency(UINT pin, double carrierFreq)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->carrierFrequency = carrierFreq;
}
void StiDigHsbShadow::SetDivVal (UINT pin, USHORT divVal)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->divVal = divVal;
}
USHORT StiDigHsbShadow::GetDivVal(UINT pin)
{
    return (GetChannelPtr(pin)->divVal);
}
void StiDigHsbShadow::SetUtpAverage (UINT pin, UINT utpAvg)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->utpAverage = utpAvg;
}
void StiDigHsbShadow::SetSelectedClock (DIGHSB_CLKSEL clkSel)
{
    DigHsbChannelState* chs;
    chs = GetChannelPtr(DIGHSB_CHAN_1);
    chs->sampleClock = clkSel;
    chs = GetChannelPtr(DIGHSB_CHAN_2);
    chs->sampleClock = clkSel;
}


double StiDigHsbShadow::GetClockFreq(void)
{
    return (GetChannelPtr(DIGHSB_CHAN_1)->clockFreq);    
}


DIGHSB_CLKSEL StiDigHsbShadow::GetSelectedClock(void)
{
    return (GetChannelPtr(DIGHSB_CHAN_1)->sampleClock);    
}
void StiDigHsbShadow::SetState (UINT pin, USHORT state)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->state = state;
}

void StiDigHsbShadow::SetLoopCount (UINT pin, USHORT loopCount)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->loopCount = loopCount;
}
UINT StiDigHsbShadow::GetLastStartAddress (UINT pin)
{
    DigHsbChannelState* chanState = GetChannelStatePtr(pin);
    return chanState->lastStartAddress;
}
void StiDigHsbShadow::SetMarkerState(UINT pin, BOOL enabled)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->markerEnabled = enabled;
}
void StiDigHsbShadow::SetSyncCon (UINT pin, DIGHSB_SYNC_CONNECT syncConnection, SYNCBUS_LINE syncLine)
{
    DigHsbHardwareStatus  *hs = &m_altHs;
    if(m_hs)
        hs = m_hs;
    if(syncConnection == DIGHSB_SYNC_TRIGGER)
    {
        for(int i = 0; i < DIGHSB_SYNC_TRIGGER; i++)
            hs->channelStatus[pin-1].syncCon[i] = syncLine;
    }
    else
        hs->channelStatus[pin-1].syncCon[syncConnection] = syncLine;
}
SYNCBUS_LINE StiDigHsbShadow::GetSyncCon (UINT pin, DIGHSB_SYNC_CONNECT syncConnection)
{
    DigHsbHardwareStatus  *hs = &m_altHs;
    if(m_hs)
        hs = m_hs;

    return hs->channelStatus[pin-1].syncCon[syncConnection];
}
void StiDigHsbShadow::SetTrigger(UINT pin, DIGHSB_TRIGGER_MUX trigMux, DIGHSB_TRIGGER trigger)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->trigger[trigMux] = trigger;
}

DIGHSB_TRIGGER StiDigHsbShadow::GetTrigger(UINT pin, DIGHSB_TRIGGER_MUX trigMux)
{
    return (GetChannelPtr(pin)->trigger[trigMux]);
}

void StiDigHsbShadow::SetClkDivider(STEPREG value)
{
    DigHsbHardwareStatus *hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->digHsbStatus.clkDivider = value;
}

STEPREG StiDigHsbShadow::GetClkDivider(void)
{
    DigHsbHardwareStatus *hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->digHsbStatus.clkDivider);
}
void StiDigHsbShadow::SetVcoDivider(STEPREG value)
{
    DigHsbHardwareStatus *hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->digHsbStatus.vcoDivider = value;
}

STEPREG StiDigHsbShadow::GetVcoDivider(void)
{
    DigHsbHardwareStatus *hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->digHsbStatus.vcoDivider);
}

void StiDigHsbShadow::SetBoardRev(UINT rev)
{
    DigHsbHardwareStatus *hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->digHsbStatus.boardRev = rev;
}


void StiDigHsbShadow::SetPinNumber (UINT pin, int pinNumber)
{
    DigHsbChannelState* chs = GetChannelPtr(pin);
    chs->pinNumber = pinNumber;
}

//--------------------------
// "GET" shadow functions
//--------------------------

int StiDigHsbShadow::GetPinNumber (UINT pin)
{
    return GetChannel(pin).pinNumber;
}


const DigHsbChannelState& StiDigHsbShadow::GetChannel(UINT pin) const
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

DigHsbChannelState* StiDigHsbShadow::GetChannelPtr(UINT pin)
{
    DigHsbChannelState* chs = &m_altHs.channelStatus[pin-1];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin-1];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}


DigHsbChannelState* StiDigHsbShadow::GetChannelStatePtr(UINT pin)
{
    DigHsbChannelState* chs = &m_altHs.channelStatus[pin-1];
    if (m_hs)
        chs = &m_hs->channelStatus[pin-1];
    return chs;
}

//---------------------------------------------------------------------------

StiDigHsbCalibration::StiDigHsbCalibration ()
{
    for (int i=1 ; i <= DIGHSB_PINS; i++)
    {
        for (int j=0;j<DIGHSB_CONNECTIONS;j++)
        {
            for (int k=0;k<DIGHSB_RANGES;k++)
                for (int m=0;m<DIGHSB_FILTERS;m++)
                {
                    SetMeasureGain     (i,j,k,m,1.0f);
                    SetMeasureOffset   (i,j,k,m,0.0f);
                    for(int n=0;n<DIGHSB_COMP_DAC_TYPES;n++)
                        SetCompDacSetting(i,j,k,m,n,0);
                }
        }
        SetOffsetDacGain(i,1.0);
        SetOffsetDacOffset(i,0.0);
    }
}

StiDigHsbCalibration::StiDigHsbCalibration (double (*mGain)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS], 
                                            double (*mOffset)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS], 
                                            UINT (*cDS)[DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS][DIGHSB_COMP_DAC_TYPES],
                                            double *oSDG, double *oSDO)
{
    for (int i=1 ; i <= DIGHSB_PINS; i++)
    {
        for (int j=0;j<DIGHSB_CONNECTIONS;j++)
        {
            for (int k=0;k<DIGHSB_RANGES;k++)
                for (int m=0;m<DIGHSB_FILTERS;m++)
                {
                    SetMeasureGain     (i,j,k,m,mGain[i-1][j][k][m]);
                    SetMeasureOffset   (i,j,k,m,mOffset[i-1][j][k][m]);
                    for(int n=0;n<DIGHSB_COMP_DAC_TYPES;n++)
                        SetCompDacSetting(i,j,k,m,n,cDS[i-1][j][k][m][n]);
                }
        }
        SetOffsetDacGain(i,oSDG[i-1]);
        SetOffsetDacOffset(i,oSDO[i-1]);
    }
}

StiDigHsbCalibration::StiDigHsbCalibration (const StiDigHsbCalibration& source)
{
    *this = source;
}

StiDigHsbCalibration& StiDigHsbCalibration::operator = (const StiDigHsbCalibration& source)
{
    for (int i=1; i<= DIGHSB_PINS; i++)
    {
        for (int j=0;j<DIGHSB_CONNECTIONS;j++)
        {
            for (int k=0;k<DIGHSB_RANGES;k++)
                for (int m=0;m<DIGHSB_FILTERS;m++)
                {
                    SetMeasureGain     (i,j,k,m,source.GetMeasureGain    (i,j,k,m));
                    SetMeasureOffset   (i,j,k,m,source.GetMeasureOffset  (i,j,k,m));
                    for(int n=0;n<DIGHSB_COMP_DAC_TYPES;n++)
                        SetCompDacSetting(i,j,k,m,n,source.GetCompDacSetting(i,j,k,m,n));
                }
        }
        SetOffsetDacGain(i, source.GetOffsetDacGain(i));
        SetOffsetDacOffset(i, source.GetOffsetDacOffset(i));
    }

    return *this;
}

StiDigHsbCalibration::~StiDigHsbCalibration ()
{
}

UINT StiDigHsbCalibration::CalculateOffsetDacCode(UINT pin, float volt)
{
    double offsDacOffset = GetOffsetDacOffset(pin);
    double offsDacGain   = GetOffsetDacGain(pin);

    UINT dacCode = (UINT)((volt - offsDacOffset) /  offsDacGain) ;

    return dacCode;
}

float StiDigHsbCalibration::CalculateMeasuredVal(UINT pin, UINT connection, UINT range, UINT filter, UINT adcMeasCode)
{
    double measOffset = GetMeasureOffset(pin, connection, range, filter);
    double measGain   = GetMeasureGain(pin, connection, range, filter);

    double measVal = measOffset + (measGain * (adcMeasCode ^ 0x2000));

    return static_cast<float>(measVal);
}

//IMPLEMENT_SERIAL (StiDigHsbCalibration, CObject, 0x0001)
void StiDigHsbCalibration::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        ar << OEMTESTER_VERSION + DIGHSB_BOARD_VERSION;
        for (int i=1; i <= DIGHSB_PINS; i++)
        {
            for (int j=0;j<DIGHSB_CONNECTIONS;j++)
            {
                for (int k=0;k<DIGHSB_RANGES;k++)
                    for (int m=0;m<DIGHSB_FILTERS;m++)
                    {
                        ar << GetMeasureGain    (i,j,k,m);
                        ar << GetMeasureOffset  (i,j,k,m);
                        for(int n=0;n<DIGHSB_COMP_DAC_TYPES;n++)
                            ar << GetCompDacSetting(i,j,k,m,n);
                    }
            }
            ar << GetOffsetDacGain(i);
            ar << GetOffsetDacOffset(i);
        }
    }
    else
    {
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHSB_BOARD_VERSION)
            MakeFileError ("DIGHSB Board Calibration", OEMTESTER_VERSION + DIGHSB_BOARD_VERSION, version); 

        for (int i=0; i< DIGHSB_PINS; i++)
        {
            for (int j=0;j<DIGHSB_CONNECTIONS;j++)
            {
                for (int k=0;k<DIGHSB_RANGES;k++)
                    for (int m=0;m<DIGHSB_FILTERS;m++)
                    {
                        ar >> m_gain[i][j][k][m]  ;
                        ar >> m_offset[i][j][k][m];
                        for(int n=0;n<DIGHSB_COMP_DAC_TYPES;n++)
                            ar >> compDacSetting[i][j][k][m][n];
                    }
            }
            ar >> offsetDacGain[i];
            ar >> offsetDacOffset[i];
        }
    }
}

void StiDigHsbCalibration::SerializeTextOut(CStdioFile& outFile)
{
    char tmp[1024];
    int i, j, k, m;
    sprintf (tmp, "Connections:\n1 = Single Ended Plus\n2 = Single Ended Minus\n3 = Balanced\n4 = User Coax\n5 = Sys Coax\n6 = Cal Coax\n\n");
    outFile.WriteString(tmp);
    sprintf(tmp, "Ranges:\n1  = 75mV\n2  = 100mV\n3  = 150mV\n4  = 200mV\n5  = 310mV\n6  = 400mV\n"
            "7  = 625mV\n8  = 875mV\n9  = 1.25V\n10 = 1.75V\n11 = 2.5V\n12 = 3.5V\n13 = 5V\n\n");
    outFile.WriteString(tmp);
    sprintf(tmp, "Filters:\n1 = 40MHz\n2 = 28MHz\n3 = 22MHz\n4 = BYPASS\n\n");
    outFile.WriteString(tmp);
    outFile.WriteString(
        "Pin\t\t\tOffsDacGain\t\t\t\tOffsDacOffs\t\tConnection\tRange\tFilter\t\t\tm_Gain\t\t\t\t\tm_Offset\t\t\tCompDacSetting(+)\tCompDacSetting(-)\n\n");
    for (i = 1; i <= DIGHSB_PINS; i++)
    {
        for (j = 0; j < DIGHSB_CONNECTIONS; j++)
        {
            for (k = 0; k < DIGHSB_RANGES; k++)
            {
                for (m = 0; m < DIGHSB_FILTERS; m++)
                {
                    sprintf (tmp, " %-8d%.16f\t\t%.16f\t\t%-10d%-8d%-6d\t%.16f\t\t%.16f\t\t\t\t%-20d%-20d\n",i, 
                             GetOffsetDacGain(i),GetOffsetDacOffset(i),
                             j+1,k+1,m+1,
                             GetMeasureGain    (i, j, k, m),
                             GetMeasureOffset  (i, j, k, m),
                             GetCompDacSetting(i, j, k, m,DIGHSB_COMPDAC_P),
                             GetCompDacSetting(i, j, k, m,DIGHSB_COMPDAC_M));

                    outFile.WriteString(tmp);
                }
            }
            outFile.WriteString("\n");
        }
    }    
}

int StiDigHsbCalibration::SerializeTextIn(CStdioFile& inFile)
{
    /*
    return values 
    0 - success
    1 - error while reading file
    */
const int MAX_LINE = 1024;

    char tmp[MAX_LINE];
    int ri=0;
    double mGain=0.0,mOffset=0.0,offsDacGain=0.0,offsDacOffs=0.0;
    UINT   compDacSettingP = 0, compDacSettingN = 0;
    int i, j, k, m, n;

    for (n = 0; n < 31; n++)
        inFile.ReadString(tmp, MAX_LINE);     

    for (i = 1 ; i <= DIGHSB_PINS; i++)
    {
      for (j = 0; j < DIGHSB_CONNECTIONS; j++)
      {
        for (k = 0; k < DIGHSB_RANGES; k++)
        {
            for (m = 0; m < DIGHSB_FILTERS; m++)
            {
                inFile.ReadString(tmp, MAX_LINE);
                if (sscanf(tmp,
                    "%d %lf %lf %*d %*d %*d %lf %lf %u %u",  //SPR 161389
                    &ri,&offsDacGain,&offsDacOffs,&mGain,&mOffset,&compDacSettingP,&compDacSettingN)!=7)
                    return 1;
                if (i != ri) return 1;
                SetMeasureGain    (i, j, k, m, mGain);
                SetMeasureOffset  (i, j, k, m, mOffset);
                SetCompDacSetting (i, j, k, m, DIGHSB_COMPDAC_P,compDacSettingP);
                SetCompDacSetting (i, j, k, m, DIGHSB_COMPDAC_M,compDacSettingN);
            }
        }
        inFile.ReadString(tmp, MAX_LINE);
      }
      SetOffsetDacOffset(i, offsDacOffs);
      SetOffsetDacGain(i, offsDacGain);
    }
    return 0;
}

//---------------------------------------------------------------------------
double  n_m_gain[DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS] = 
{
 0.0000027870613850,0.0000027987994050,0.0000028117048074,0.0000027154522975,0.0000039094839516,0.0000039346254854,
0.0000039561634255,0.0000038146653029,0.0000054995168476,0.0000055327919892,0.0000055586346824,0.0000053587367563,
0.0000078066384778,0.0000078515161009,0.0000078852541192,0.0000076017491384,0.0000109456943242,0.0000110047860064,
0.0000110544700236,0.0000106625308908,0.0000153941968889,0.0000154794409636,0.0000155502958973,0.0000149980142359,
0.0000216757975885,0.0000217915094902,0.0000218977012642,0.0000211132234587,0.0000307669278871,0.0000309385407639,
0.0000310820009719,0.0000299745201414,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000629314097178,0.0000632777688488,0.0000635763322430,0.0000613116621743,0.0000885957607949,0.0000890887591389,
0.0000894889961036,0.0000863057253035,0.0001256545121627,0.0001263720896259,0.0001269755907465,0.0001224371322064,
0.0001767982148614,0.0001777760692072,0.0001785923839375,0.0001722287469577,-0.0000027773236874,-0.0000027936337716,
-0.0000028083160528,-0.0000027081226022,-0.0000038995107850,-0.0000039213103757,-0.0000039419904276,-0.0000037990641045,
-0.0000054877281545,-0.0000055168921612,-0.0000055443992497,-0.0000053451217034,-0.0000077699707680,-0.0000078153160779,
-0.0000078509912732,-0.0000075683149946,-0.0000109250301326,-0.0000109857186143,-0.0000110377328625,-0.0000106448010646,
-0.0000153670702603,-0.0000154497798521,-0.0000155210128262,-0.0000149743813993,-0.0000216507331610,-0.0000217702535916,
-0.0000218718847802,-0.0000210802455850,-0.0000306794796475,-0.0000308522576108,-0.0000309961359874,-0.0000298941316199,
-0.0000446166673446,-0.0000448777948246,-0.0000450811006309,-0.0000434756559651,-0.0000627831112020,-0.0000631367388891,
-0.0000634417880234,-0.0000611786108400,-0.0000885511464094,-0.0000890269165212,-0.0000894305862449,-0.0000862596484675,
-0.0001256058849992,-0.0001262824349328,-0.0001268666652898,-0.0001223412177100,-0.0001772013609838,-0.0001782067338153,
-0.0001790370838094,-0.0001726653352747,0.0000027540879057,0.0000027706571585,0.0000027834213863,0.0000026842099900,
0.0000038792462434,0.0000039003938410,0.0000039168905778,0.0000037756873815,0.0000054635666964,0.0000054914352529,
0.0000055182811943,0.0000053219773771,0.0000077583042074,0.0000078028182485,0.0000078379118423,0.0000075560561013,
0.0000108785878680,0.0000109362198386,0.0000109915042459,0.0000105944476937,0.0000153063683568,0.0000153940308003,
0.0000154625592313,0.0000149103680564,0.0000215639342328,0.0000216816254696,0.0000217828508990,0.0000209984029719,
0.0000306226954457,0.0000307875942715,0.0000309284148381,0.0000298192578922,0.0000445030965281,0.0000447510946522,
0.0000449510360093,0.0000433551938168,0.0000626131919666,0.0000629632717505,0.0000632617470128,0.0000610106137371,
0.0000881730748357,0.0000886592093296,0.0000890596085518,0.0000859091715629,0.0001251384983700,0.0001258175666817,
0.0001264210020378,0.0001219129004724,0.0001761629825935,0.0001771495477671,0.0001779839875048,0.0001716284009780,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,
0.0000451806756618,0.0000435912928550,0.0000447384086644,0.0000449814581624,0.0000451806756618,0.0000435912928550,
0.0000027690844108,0.0000027861351563,0.0000027995727677,0.0000026973076529,0.0000038885664809,0.0000039142039868,
0.0000039311569970,0.0000037883698286,0.0000054702626212,0.0000055056200008,0.0000055282439537,0.0000053303884204,
0.0000077447898714,0.0000077969731341,0.0000078317847810,0.0000075489683839,0.0000109956754897,0.0000110627138319,
0.0000111127840619,0.0000107145682957,0.0000154523543021,0.0000155511962041,0.0000156190735998,0.0000150595538666,
0.0000217476255681,0.0000218854512780,0.0000219748962364,0.0000211824707201,0.0000308146228310,0.0000310087776385,
0.0000311467834595,0.0000300309714420,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000631383305221,0.0000635343255159,0.0000637983246726,0.0000615233297921,0.0000889006346310,0.0000894560606370,
0.0000898428322610,0.0000866295082291,0.0001260099408843,0.0001268104707608,0.0001273362974487,0.0001227815016300,
0.0001775198660082,0.0001786167016272,0.0001794067238064,0.0001729515588334,-0.0000027842778638,-0.0000028030716651,
-0.0000028174713137,-0.0000027131267186,-0.0000039114492915,-0.0000039375112269,-0.0000039546489863,-0.0000038113670941,
-0.0000055074884334,-0.0000055418297487,-0.0000055673338129,-0.0000053579880933,-0.0000077941520208,-0.0000078434977077,
-0.0000078779958678,-0.0000075943441168,-0.0000110035002529,-0.0000110722145301,-0.0000111202167689,-0.0000107209755328,
-0.0000154782380448,-0.0000155773506171,-0.0000156426708282,-0.0000150857867584,-0.0000218062842942,-0.0000219440727476,
-0.0000220383670927,-0.0000212426023471,-0.0000308904467700,-0.0000310843722155,-0.0000312144492801,-0.0000300948548011,
-0.0000447607301743,-0.0000450308284570,-0.0000452314236219,-0.0000436098484848,-0.0000629747636334,-0.0000633816310944,
-0.0000636509711656,-0.0000613675453673,-0.0000887289208051,-0.0000892961096069,-0.0000896689181454,-0.0000864628792210,
-0.0001257031890940,-0.0001264812991721,-0.0001270266542559,-0.0001224679762285,-0.0001771980549777,-0.0001783153272358,
-0.0001790898362864,-0.0001726780345228,0.0000027438348463,0.0000027580000419,0.0000027724086424,0.0000026697375089,
0.0000038547644210,0.0000038814899320,0.0000038961101963,0.0000037575933752,0.0000054259350282,0.0000054625327293,
0.0000054870478218,0.0000052915556450,0.0000076946348210,0.0000077466585662,0.0000077794848471,0.0000074939323969,
0.0000109227334861,0.0000109896709342,0.0000110381160362,0.0000106446681815,0.0000153621657725,0.0000154581373824,
0.0000155210937500,0.0000149669227650,0.0000216228469962,0.0000217594480842,0.0000218564399075,0.0000210591488135,
0.0000306479796265,0.0000308397077739,0.0000309697963550,0.0000298601000272,0.0000446684819591,0.0000449514720958,
0.0000451416332077,0.0000435245687174,0.0000628618799918,0.0000632559429608,0.0000635333747283,0.0000612563109896,
0.0000885339033697,0.0000890860936167,0.0000894714486839,0.0000862515618238,0.0001255018459463,0.0001262698977808,
0.0001268321716316,0.0001222832367294,0.0001767939550915,0.0001778867607690,0.0001786817779951,0.0001722519274955,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,
0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,
0.0000453578081682,0.0000437292914988,0.0000448759400651,0.0000451578705611,0.0000453578081682,0.0000437292914988   
};

double  n_m_offset       [DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS] =
{
-0.0912900542402976,-0.0916907060454739,-0.0920806270066604,-0.0895462715001030,-0.1281148561180300,-0.1288904160265760,
-0.1296449098813340,-0.1254055264079910,-0.1801597545773990,-0.1812312079266240,-0.1821293626608900,-0.1762715662917690,
-0.2558336624524310,-0.2572726700740710,-0.2584449762672240,-0.2496049529943430,-0.3585062199206720,-0.3604403718994210,
-0.3619486636947860,-0.3495808775310870,-0.5040160995633950,-0.5068184729328450,-0.5091875453620590,-0.4916411382019110,
-0.7099968822415500,-0.7137118343794100,-0.7171927698308400,-0.6920505054141480,-1.0076296408125200,-1.0132180043958501,
-1.0179768877171700,-0.9822064217952470,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-2.0627750974424699,-2.0736294579279200,-2.0844215726512401,-2.0101222654986501,-2.9037213796219299,-2.9202160354488198,
-2.9326829259634000,-2.8296116721998201,-4.1191773596084200,-4.1416403527118204,-4.1617764079717201,-4.0135817668906002,
-5.7958716152885197,-5.8268219349176400,-5.8527024701443002,-5.6460638790806303,0.0910395161145661,0.0915581541001745,
0.0920911360155632,0.0885315870962419,0.1278270108072050,0.1285796631708410,0.1292631403680650,0.1242510985073330,
0.1799723391768710,0.1809409093155450,0.1817733547935680,0.1750754100369780,0.2547371009301090,0.2562716045618570,
0.2574230116983660,0.2479277757713050,0.3578395195259140,0.3598150785678210,0.3614252335322050,0.3487527879581970,
0.5032308413482800,0.5059198509686510,0.5081996683149050,0.4903660001493170,0.7088638338990740,0.7129049798654660,
0.7163547920183400,0.6897867007840270,1.0045987692824201,1.0101771705817300,1.0151969594581500,0.9786949706619940,
1.4619993722624500,1.4702621651938199,1.4768568120604999,1.4242611609908800,2.0572652603148001,2.0686808499075000,
2.0783705441531901,2.0042738895763201,2.9012435476426002,2.9161693888985800,2.9301403870724401,2.8254099337750400,
4.1153040455831800,4.1376116941408698,4.1570899881862102,4.0083992344480102,5.8057268123679897,5.8390932479327402,
5.8653839460196702,5.6566064942979697,-0.0901711913578956,-0.0907011199777020,-0.0911085557692308,-0.0882813909494793,
-0.1270252560426670,-0.1277198891081840,-0.1282817706627920,-0.1241202210287020,-0.1789559808373660,-0.1798920912890970,
-0.1807663262604650,-0.1748572842287380,-0.2541552260739730,-0.2556790062014810,-0.2568402953596500,-0.2481225254395040,
-0.3563650937378670,-0.3582409274758000,-0.3600300081803480,-0.3473588665262990,-0.5013951298564450,-0.5042610435635310,
-0.5064741700394511,-0.4886178814038000,-0.7063096936986190,-0.7103645394265370,-0.7135209766087220,-0.6882660496610620,
-1.0032527406970000,-1.0085273642390100,-1.0130075324487700,-0.9771175950034000,-1.4582145115683500,-1.4668127162963400,
-1.4730803926608300,-1.4208421134693301,-2.0512435575186099,-2.0625364515183802,-2.0722921803296299,-1.9988416532812801,
-2.8896990220587400,-2.9052914825434000,-2.9183068888778299,-2.8146078527085798,-4.1013727791259198,-4.1227845655918403,
-4.1425466252156200,-3.9952282243677799,-5.7714461316027199,-5.8053949893725303,-5.8331678507515399,-5.6253150598337402,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,
-1.4809698344772899,-1.4290398132982201,-1.4662614212837599,-1.4741629431624299,-1.4809698344772899,-1.4290398132982201,
-0.0907332915799432,-0.0913220370589854,-0.0917360800051013,-0.0888782831759041,-0.1274541537641810,-0.1282798111826230,
-0.1288113644439460,-0.1245125590661240,-0.1792863141008030,-0.1803802671468650,-0.1811074835962150,-0.1751326661612070,
-0.2538002659551900,-0.2555833307735080,-0.2566932182297370,-0.2479415055543590,-0.3603488196414120,-0.3624799629887590,
-0.3641447980629590,-0.3514223097187710,-0.5063122663324890,-0.5096402964901000,-0.5117638381806030,-0.4940831598823480,
-0.7127608292036280,-0.7171767280511180,-0.7201561051711350,-0.6944981928877890,-1.0095519123172401,-1.0158007608997901,
-1.0204802694281501,-0.9840493591810370,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-2.0684116697412298,-2.0816520801846399,-2.0906017033922302,-2.0160988858465800,-2.9130249195681301,-2.9317491108603799,
-2.9437356785726001,-2.8389315690929200,-4.1277312952604799,-4.1545363841771499,-4.1721936832794002,-4.0225006706034101,
-5.8170598021697799,-5.8538561700446001,-5.8778476008693703,-5.6670632197787496,0.0912553493836328,0.0918716067499733,
0.0923333536214477,0.0888696909752517,0.1282049467008810,0.1290789008532420,0.1296208079290980,0.1246911633992610,
0.1805100908116480,0.1816322963114320,0.1824694566411370,0.1753007555782090,0.2554760067411740,0.2571079227775910,
0.2582111370867770,0.2486187223940060,0.3604865661001520,0.3628287237823750,0.3644582385766870,0.3513648242877700,
0.5072401347670730,0.5105722442866020,0.5127865811503730,0.4942510879019770,0.7149661541033800,0.7192375883795840,
0.7222293110200140,0.6962028488574310,1.0124353875628900,1.0190282771891499,1.0229343833868900,0.9860545901743170,
1.4667648074629600,1.4753415944872199,1.4820178974880900,1.4284488363636401,2.0633690564839302,2.0770684008875899,
2.0854941413714498,2.0107840187744799,2.9075077668675999,2.9264690275991900,2.9382606151688599,2.8341315615584799,
4.1201977990952603,4.1447989624500599,4.1634732196111299,4.0138594843410997,5.8079951659105999,5.8441886453882104,
5.8688692123234301,5.6569017485366198,-0.0898968339718497,-0.0903552503194989,-0.0907895774935308,-0.0878988506739637,
-0.1262940801056800,-0.1271740746494470,-0.1276610136410170,-0.1236036523223140,-0.1777152046859830,-0.1789657365072110,
-0.1798145707871500,-0.1739219984302680,-0.2521838020349920,-0.2539803948967190,-0.2548434310777830,-0.2461356614649480,
-0.3578764878884730,-0.3600750112574080,-0.3616850342156580,-0.3490413931520800,-0.5033514593299030,-0.5066161788042400,
-0.5086412140625000,-0.4909485709989970,-0.7085985721811190,-0.7131611914075840,-0.7160473250657950,-0.6905995766394470,
-1.0042538128353100,-1.0107177676501300,-1.0149886254808600,-0.9788539365897330,-1.4639129594849500,-1.4733213786997199,
-1.4794360936438300,-1.4265178636551299,-2.0595042757321300,-2.0730226942466201,-2.0821580874262700,-2.0074881480034299,
-2.9008901047265199,-2.9186490053248502,-2.9316164796306898,-2.8266737200558598,-4.1132705955108504,-4.1385751576787797,
-4.1559442848758401,-4.0072393789024998,-5.7935725852918596,-5.8290050549038703,-5.8549848431155702,-5.6442227918049497,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,
-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,
-1.4860831521682500,-1.4329879012207301,-1.4706254686979301,-1.4794580756776801,-1.4860831521682500,-1.4329879012207301  
};
double  n_offsetDacGain  [DIGHSB_PINS] = {0.0001563665003433, 0.0001566005172808};
double  n_offsetDacOffset[DIGHSB_PINS] = {-5.0743647999999997,-5.1126708000000001};
UINT    n_compDacSetting [DIGHSB_PINS][DIGHSB_CONNECTIONS][DIGHSB_RANGES][DIGHSB_FILTERS][DIGHSB_COMP_DAC_TYPES] =
{
23718,41817,23799,41736,23903,41632,24231,41304,23617,41918,23697,41838,23743,41792,23511,42024,
23519,42016,23551,41984,23673,41862,23561,41974,23495,42040,23615,41920,23713,41822,23161,42374,
39989,25546,39919,25616,39851,25684,40423,25112,40155,25380,40129,25406,40053,25482,40515,25020,
40325,25210,40255,25280,40187,25348,40707,24828,40379,25156,40307,25228,40255,25280,40685,24850,
30223,35312,30297,35238,30305,35230,30202,35333,30305,35230,30237,35298,30337,35198,30181,35354,
30227,35308,30265,35270,30247,35288,30190,35345,30271,35264,30273,35262,30273,35262,30183,35352,
30259,35276,30255,35280,30241,35294,30161,35374,25411,40124,25497,40038,25519,40016,24809,40726,
24826,40709,24879,40656,24961,40574,24263,41272,24521,41014,24577,40958,24567,40968,24291,41244,
24294,41241,24353,41182,24407,41128,23969,41566,40697,24838,40625,24910,40511,25024,41109,24426,
40733,24802,40619,24916,40589,24946,41095,24440,40729,24806,40697,24838,40705,24830,40881,24654,
40710,24825,40631,24904,40641,24894,41007,24528,30113,35422,30081,35454,30099,35436,29951,35584,
30114,35421,30099,35436,30063,35472,29965,35570,30055,35480,30047,35488,30129,35406,29927,35608,
30079,35456,30091,35444,30133,35402,29967,35568,30075,35460,30091,35444,30087,35448,29973,35562,
27675,37860,27729,37806,27761,37774,27775,37760,26809,38726,26811,38724,26841,38694,26643,38892,
26345,39190,26407,39128,26421,39114,26111,39424,25983,39552,26081,39454,26145,39390,25803,39732,
39673,25862,39625,25910,39535,26000,39925,25610,39913,25622,39831,25704,39809,25726,40125,25410,
40002,25533,40001,25534,39887,25648,40321,25214,40069,25466,39975,25560,39929,25606,40337,25198,
30243,35292,30309,35226,30273,35262,30145,35390,30143,35392,30171,35364,30181,35354,30015,35520,
30215,35320,30215,35320,30259,35276,30015,35520,30243,35292,30209,35326,30213,35322,30083,35452,
30130,35405,30213,35322,30211,35324,30081,35454,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
30223,35312,30297,35238,30305,35230,30202,35333,30223,35312,30297,35238,30305,35230,30202,35333,
29363,36172,29425,36110,29461,36074,29547,35988,28967,36568,28959,36576,29057,36478,28811,36724,
28795,36740,28865,36670,28797,36738,28727,36808,28669,36866,28759,36776,28766,36769,28619,36916,
44287,21248,44159,21376,44115,21420,44727,20808,44201,21334,44170,21365,44095,21440,44811,20724,
44289,21246,44193,21342,44129,21406,44686,20849,44259,21276,44130,21405,44097,21438,44575,20960,
45329,20206,45201,20334,45131,20404,45763,19772,45299,20236,45239,20296,45185,20350,45757,19778,
45327,20208,45313,20222,45199,20336,45805,19730,45329,20206,45233,20302,45214,20321,45743,19792,
45377,20158,45313,20222,45182,20353,45827,19708,26175,39360,26305,39230,26337,39198,26113,39422,
26265,39270,26287,39248,26371,39164,25981,39554,26251,39284,26349,39186,26465,39070,26065,39470,
26369,39166,26513,39022,26499,39036,26111,39424,43327,22208,43323,22212,43291,22244,43851,21684,
43501,22034,43475,22060,43419,22116,43871,21664,43649,21886,43525,22010,43439,22096,43951,21584,
43665,21870,43649,21886,43487,22048,44017,21518,45539,19996,45415,20120,45345,20190,45887,19648,
45503,20032,45473,20062,45377,20158,45953,19582,45505,20030,45439,20096,45365,20170,46049,19486,
45569,19966,45439,20096,45407,20128,46003,19532,45593,19942,45511,20024,45399,20136,45887,19648,
28995,36540,29079,36456,29027,36508,29117,36418,28657,36878,28683,36852,28723,36812,28645,36890,
28455,37080,28515,37020,28583,36952,28383,37152,28385,37150,28545,36990,28481,37054,28291,37244,
43553,21982,43485,22050,43433,22102,43939,21596,43651,21884,43617,21918,43515,22020,44169,21366,
43725,21810,43681,21854,43519,22016,44137,21398,43743,21792,43681,21854,43623,21912,44169,21366,
45509,20026,45453,20082,45353,20182,45919,19616,45451,20084,45427,20108,45349,20186,45903,19632,
45463,20072,45386,20149,45313,20222,45919,19616,45537,19998,45450,20085,45310,20225,45915,19620,
45507,20028,45411,20124,45341,20194,45883,19652,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772,
45329,20206,45201,20334,45131,20404,45763,19772,45329,20206,45201,20334,45131,20404,45763,19772    
};

StiDigHsbBoard::StiDigHsbBoard ()
{
    int i;

    m_shadow.SetSelectedClock(DIGHSB_CLKSEL_NONE);
    m_shadow.SetClockFreq(1.0);
    m_shadow.SetClkDivider(4);//default to 4 - sample rate of 75MHz

    for (i=1; i <= 2; i++)
    {
        m_shadow.SetConnection(i,DIGHSB_CONN_NONE);
        m_shadow.SetRange(i,DIGHSB_RANGE_NONE);
        m_shadow.SetLoTuningWord(i,0);
        m_shadow.SetDecimationRatio(i,0);
        m_shadow.SetDDCFlag(i,FALSE);
        m_shadow.SetBurstFlag(i,TRUE);
        m_shadow.SetTestModeFlag(i,FALSE);
        m_shadow.SetUTPTestModeFlag(i,FALSE);
        m_shadow.SetFilter(i,DIGHSB_FILTER_NONE);
        m_shadow.SetReference(i,DIGHSB_OFFSET_NONE);
        m_shadow.SetMarkerState(i,FALSE);
        m_shadow.SetLoopCount(i,0);
        m_shadow.SetState(i,DIGHSB_IDLE);
        m_overRangeWarnFlag[i-1] = FALSE;
        m_calType[i-1] = DIGHSB_ACTUAL_CAL;
        for(int j = 0; j <= DIGHSB_TRIG_MUX; j++)
            m_shadow.SetTrigger(i,(DIGHSB_TRIGGER_MUX)j,DIGHSB_TRIGGER_CPU);
        for(int j = 0; j < DIGHSB_SYNC_TRIGGER; j++)
            m_shadow.SetSyncCon(i,(DIGHSB_SYNC_CONNECT)j, SYNCBUS_LINE_DISABLED);
        m_shadow.SetSampleRate(i,DIGHSB_CLKSEL_DDS,0.0);
        m_shadow.SetLoFrequency(i,0.0);
        m_shadow.SetCarrierFrequency(i,0.0);
        m_shadow.SetDivVal(i, 1);
        m_shadow.SetUtpAverage(i, 1);
        SetOverRangeFlag(i, FALSE);
        SetTimeOutFlag(i, FALSE);
        m_shadow.SetClockMode(i,FALSE);
    }
    
   n_calibration = StiDigHsbCalibration(n_m_gain,n_m_offset,n_compDacSetting,n_offsetDacGain,n_offsetDacOffset);
}


StiDigHsbBoard::StiDigHsbBoard (const StiDigHsbBoard& source)
{
    *this = source;
}

StiDigHsbBoard& StiDigHsbBoard::operator = (const StiDigHsbBoard& source)
{
    m_shadow = source.m_shadow;
    return *this;
}

StiDigHsbBoard::~StiDigHsbBoard ()
{
}

void StiDigHsbBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}


//---------------------------------------------------------------------------
// HSB Digitizer board

BOOL StiDigHsbBoard::GetOverRangeFlag(UINT pin)
{
  BOOL state;

  state = m_overRangeFlag[pin-1];
  m_overRangeFlag[pin-1] = FALSE;
  return state;
}


void StiDigHsbBoard::SetOverRangeFlag(UINT pin, BOOL state)
{
  m_overRangeFlag[pin-1] = state;
}


BOOL StiDigHsbBoard::GetTimeOutFlag(UINT pin)
{
  BOOL state;

  state = m_timeOutFlag[pin-1];
  m_timeOutFlag[pin-1] = FALSE;
  return state;
}


void StiDigHsbBoard::SetTimeOutFlag(UINT pin, BOOL state)
{
  m_timeOutFlag[pin-1] = state;
}

void StiDigHsbBoard::AddWaveform(UINT pin, const char *wave, ULONG startAddress, UINT numPoints, USHORT loops, USHORT utpAverage, BOOL complex, BOOL sixteenBits)
{
    m_shadow.AddWaveform(pin, wave, startAddress, numPoints, loops, utpAverage,complex,sixteenBits);
}


BOOL StiDigHsbBoard::GetWaveform(UINT pin, const char *name, DIGHSB_WAVEFORM &wave)
{
    return m_shadow.GetWaveform (pin, name, wave);
}
void StiDigHsbBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiDigHsbBoard*) source)->m_calibration;
    n_calibration = ((StiDigHsbBoard*) source)->n_calibration;
}

//IMPLEMENT_SERIAL (StiDigHsbBoard, CObject, 0x0001)
void StiDigHsbBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
    if (ar.IsStoring())
    {
        ar << OEMTESTER_VERSION + DIGHSB_BOARD_VERSION;
    }
    else
    {
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHSB_BOARD_VERSION)
            MakeFileError ("DIGHSB Board", OEMTESTER_VERSION + DIGHSB_BOARD_VERSION, version); 
    }
    m_calibration.Serialize (ar);
}

void StiDigHsbBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiDigHsbBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiDigHsbBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

// Register Shadow Support
//
//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiDigHsbBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFF0ECF, 0xFFFFFFFF, 0xFFFFFFC0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFCFC18C1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFCFC18FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
//  Register codes S, M, or N
static UINT t_noShadowMaskNewFW  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFFFFCF, 0xFFFFFFDA, 0xFFFFFFFF, 0xFFFFFFF0, 0xFFFFFFB0, 0xFFFFFFB0, 0xE001E001, 0xFFC1FE00,
    0xFFFFFFCE, 0xFFFFF707, 0xFFFF4706, 0xFFFFF00E, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFF4706, 0xFFFFF80E
};
BOOL StiDigHsbBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    int fpgaRev = GetInterfaceFPGARev();
    BOOL res = FALSE;
    if (regAddress < REGISTER_SIZE)
        if(fpgaRev < 40)
            res = t_noShadowMask[regAddress / 32] & registerMask;
        else
            res = t_noShadowMaskNewFW[regAddress / 32] & registerMask;
    return res;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiDigHsbBoard::IsRegisterMustShadow (UINT regAddress)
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
    0x00E2,  // 0x0000    S     DIGHSB_BD_ID
    0x0400,  // 0x0001    S     DIGHSB_BD_PROM
    0x0000,  // 0x0002    S     DIGHSB_BD_IRQEN
    0x0000,  // 0x0003    S     DIGHSB_BD_IRQ

    0x0000,  // 0x0004    R/W   DIGHSB_BD_BCNT_H    
    0x0000,  // 0x0005    R/W   DIGHSB_BD_BCNT_L
    0x0000,  // 0x0006    N
    0x0000,  // 0x0007    N

    0x0001,  // 0x0008    R/W   DIGHSB_CTRL
    0x0000,  // 0x0009    N
    0x0012,  // 0x000A    N
    0x0100,  // 0x000B    N

    0x0065,  // 0x000C    N
    0xFFFF,  // 0x000D    N
    0xFFFF,  // 0x000E    N
    0x00C3,  // 0x000F    N
    
    0x0100,  // 0x0010    N
    0x0000,  // 0x0011    R/W   DIGHSB_TEST
    0x0000,  // 0x0012    N
    0x0000,  // 0x0013    N
        
    0x0000,  // 0x0014    N
    0x0000,  // 0x0015    N
    0x0000,  // 0x0016    N
    0x0000,  // 0x0017    N
    
    0x0000,  // 0x0018    N
    0x0000,  // 0x0019    N
    0x0000,  // 0x001A    R/W   DIGHSB_SYN_INT_RCV
    0x0000,  // 0x001B    R/W   DIGHSB_SYN_INT_DRV
    
    0x0000,  // 0x001C    R/W   DIGHSB_SYN_EXT_RCV
    0x0000,  // 0x001D    R/W   DIGHSB_SYN_EXT_DRV
    0x0000,  // 0x001E    N
    0x0000,  // 0x001F    N
    
    0x0000,  // 0x0020    M     DIGHSB_DIV_DDS_DATA1
    0x0000,  // 0x0021    M     DIGHSB_DIV_DDS_DATA2
    0x0000,  // 0x0022    M     DIGHSB_DIV_DDS_DATA3
    0x0000,  // 0x0023    M     DIGHSB_DIV_DDS_DATA4
    
    0x0000,  // 0x0024    R/W   DIGHSB_DIV_DDS_INST
    0x0000,  // 0x0025    S     DIGHSB_DIV_DDS_STS
    0x0000,  // 0x0026    R/W   DIGHSB_DIV_DDS_CTRL
    0x0000,  // 0x0027    W     DIGHSB_DIV_DDS_IORST
    
    0x0000,  // 0x0028    W     DIGHSB_DIV_DDS_IOUPD
    0x0000,  // 0x0029    N
    0x0000,  // 0x002A    N
    0x0000,  // 0x002B    N
    
    0x0000,  // 0x002C    N
    0x0000,  // 0x002D    N
    0x0000,  // 0x002E    N
    0x0000,  // 0x002F    N
    
    0x0000,  // 0x0030    N
    0x0000,  // 0x0031    N
    0x0000,  // 0x0032    N
    0x0000,  // 0x0033    N
    
    0x0000,  // 0x0034    N
    0x0000,  // 0x0035    N
    0x0000,  // 0x0036    N
    0x0000,  // 0x0037    N
    
    0x0000,  // 0x0038    N
    0x0000,  // 0x0039    N
    0x0000,  // 0x003A    N
    0x0000,  // 0x003B    N
    
    0x0000,  // 0x003C    N
    0x0000,  // 0x003D    N
    0x0000,  // 0x003E    N
    0x0000,  // 0x003F    N
    
    0x3FFF,  // 0x0040    N
    0xFFFF,  // 0x0041    N
    0xFFFF,  // 0x0042    N
    0x031B,  // 0x0043    N
    
    0xFFFF,  // 0x0044    N
    0x031B,  // 0x0045    N
    0x031B,  // 0x0046    N
    0x031B,  // 0x0047    N
    
    0x031B,  // 0x0048    N
    0x031B,  // 0x0049    N
    0x031B,  // 0x004A    N
    0x031B,  // 0x004B    N
    
    0x031B,  // 0x004C    N
    0x031B,  // 0x004D    N
    0x031B,  // 0x004E    N
    0x031B,  // 0x004F    N
    
    0x031B,  // 0x0050    N
    0x031B,  // 0x0051    N
    0x031B,  // 0x0052    N
    0x031B,  // 0x0053    N
    
    0x031B,  // 0x0054    N
    0x031B,  // 0x0055    N
    0x031B,  // 0x0056    N
    0x031B,  // 0x0057    N
    
    0x031B,  // 0x0058    N
    0x031B,  // 0x0059    N
    0x031B,  // 0x005A    N
    0x031B,  // 0x005B    N
    
    0x031B,  // 0x005C    N
    0x031B,  // 0x005D    N
    0x031B,  // 0x005E    N
    0x031B,  // 0x005F    N
    
    0x031B,  // 0x0060    R/W   DIGHSB_FR_DDS_DATA1
    0x031B,  // 0x0061    R/W   DIGHSB_FR_DDS_DATA2
    0x031B,  // 0x0062    R/W   DIGHSB_FR_DDS_DATA3
    0x031B,  // 0x0063    R/W   DIGHSB_FR_DDS_DATA4
    
    0x031B,  // 0x0064    R/W   DIGHSB_FR_DDS_INST 
    0x031B,  // 0x0065    S     DIGHSB_FR_DDS_STS  
    0x031B,  // 0x0066    R/W   DIGHSB_FR_DDS_CTRL 
    0x031B,  // 0x0067    W     DIGHSB_FR_DDS_IORST
    
    0x031B,  // 0x0068    W     DIGHSB_FR_DDS_IOUPD
    0x031B,  // 0x0069    N
    0x031B,  // 0x006A    N
    0x031B,  // 0x006B    N
    
    0x031B,  // 0x006C    N
    0x031B,  // 0x006D    N
    0x031B,  // 0x006E    N
    0x031B,  // 0x006F    N
    
    0x031B,  // 0x0070    N
    0x031B,  // 0x0071    N
    0x031B,  // 0x0072    N
    0x031B,  // 0x0073    N
    
    0x031B,  // 0x0074    N
    0x031B,  // 0x0075    N
    0x031B,  // 0x0076    N
    0x031B,  // 0x0077    W     DIGHSB_LCL_RST 
    
    0x031B,  // 0x0078    W     DIGHSB_DCM_RST
    0x031B,  // 0x0079    W     DIGHSB_MEM_RST
    0x031B,  // 0x007A    W     DIGHSB_DSP_RST
    0x031B,  // 0x007B    R/W   DIGHSB_CLK_MUX_SEL
    
    0x031B,  // 0x007C    N
    0x031B,  // 0x007D    N
    0x031B,  // 0x007E    N
    0x031B,  // 0x007F    N
    
    0x0000,  // 0x0080    S     DIGHSB_CPLD_STAT
    0x0000,  // 0x0081    R/W   DIGHSB_DUT_RLY        
    0x0000,  // 0x0082    R/W   DIGHSB_ABUS_CAL_RLY   
    0x0000,  // 0x0083    R/W   DIGHSB_MEAS_OFFSET_RLY
    
    0x0000,  // 0x0084    R/W   DIGHSB_ATTEN_GND_RLY
    0x0000,  // 0x0085    R/W   DIGHSB_ATTEN_3A_RLY 
    0x0000,  // 0x0086    R/W   DIGHSB_ATTEN_3B_RLY 
    0x0000,  // 0x0087    R/W   DIGHSB_ATTEN_6C_RLY 
    
    0x0000,  // 0x0088    R/W   DIGHSB_BYPASS_RLY    
    0x0000,  // 0x0089    R/W   DIGHSB_GAIN_IN_RLY   
    0x0000,  // 0x008A    R/W   DIGHSB_AC_SENSE_RLY  
    0x0000,  // 0x008B    R/W   DIGHSB_COMP_DAC_P_REG
    
    0x0000,  // 0x008C    R/W   DIGHSB_COMP_DAC_N_REG
    0x0000,  // 0x008D    N
    0x0000,  // 0x008E    N
    0x0000,  // 0x008F    S     DIGHSB_CPLD1_FW_VER
    
    0x0000,  // 0x0090    N
    0x0000,  // 0x0091    R/W   DIGHSB_DUT_RLY        
    0x0000,  // 0x0092    R/W   DIGHSB_ABUS_CAL_RLY   
    0x0000,  // 0x0093    R/W   DIGHSB_MEAS_OFFSET_RLY
    
    0x0000,  // 0x0094    R/W   DIGHSB_ATTEN_GND_RLY
    0x0000,  // 0x0095    R/W   DIGHSB_ATTEN_3A_RLY 
    0x0000,  // 0x0096    R/W   DIGHSB_ATTEN_3B_RLY 
    0x0000,  // 0x0097    R/W   DIGHSB_ATTEN_6C_RLY 
    
    0x0000,  // 0x0098    R/W   DIGHSB_BYPASS_RLY    
    0x0000,  // 0x0099    R/W   DIGHSB_GAIN_IN_RLY   
    0x0000,  // 0x009A    R/W   DIGHSB_AC_SENSE_RLY  
    0x0000,  // 0x009B    R/W   DIGHSB_COMP_DAC_P_REG
    
    0x0000,  // 0x009C    R/W   DIGHSB_COMP_DAC_N_REG
    0x0000,  // 0x009D    N
    0x0000,  // 0x009E    N
    0x0000,  // 0x009F    N
    
    0x0000,  // 0x00A0    N
    0x0000,  // 0x00A1    R/W   DIGHSB_GAIN_OUT_RLY  
    0x0000,  // 0x00A2    R/W   DIGHSB_FILTER_IN_RLY 
    0x0000,  // 0x00A3    R/W   DIGHSB_FILTER_RLY    
    
    0x0000,  // 0x00A4    R/W   DIGHSB_GATE_ENABLE   
    0x0000,  // 0x00A5    R/W   DIGHSB_OFFSET_DAC_REG
    0x0000,  // 0x00A6    N
    0x0000,  // 0x00A7    N
    
    0x0000,  // 0x00A8    N
    0x0000,  // 0x00A9    N
    0x0000,  // 0x00AA    N
    0x0000,  // 0x00AB    N
    
    0x0000,  // 0x00AC    N
    0x0000,  // 0x00AD    N
    0x0000,  // 0x00AE    N
    0x0000,  // 0x00AF    S     DIGHSB_CPLD2_FW_VER
    
    0x0000,  // 0x00B0    N
    0x0000,  // 0x00B1    N
    0x0000,  // 0x00B2    N
    0x0000,  // 0x00B3    N
    
    0x0000,  // 0x00B4    N
    0x0000,  // 0x00B5    N
    0x0000,  // 0x00B6    N
    0x0000,  // 0x00B7    N
    
    0x0000,  // 0x00B8    N
    0x0000,  // 0x00B9    N
    0x0000,  // 0x00BA    N
    0x0000,  // 0x00BB    N
    
    0x0000,  // 0x00BC    N
    0x0000,  // 0x00BD    N
    0x0000,  // 0x00BE    N
    0x0000,  // 0x00BF    N
    
    0x0000,  // 0x00C0    N
    0x0000,  // 0x00C1    N
    0x0000,  // 0x00C2    N
    0x0000,  // 0x00C3    N
    
    0x0000,  // 0x00C4    N
    0x0000,  // 0x00C5    N
    0x0000,  // 0x00C6    N
    0x0000,  // 0x00C7    N
    
    0x0000,  // 0x00C8    N
    0x0000,  // 0x00C9    N
    0x0000,  // 0x00CA    N
    0x0000,  // 0x00CB    N
    
    0x0000,  // 0x00CC    N
    0x0000,  // 0x00CD    N
    0x0000,  // 0x00CE    N
    0x0000,  // 0x00CF    N
    
    0x0000,  // 0x00D0    N
    0x0000,  // 0x00D1    N
    0x0000,  // 0x00D2    N
    0x0000,  // 0x00D3    N
    
    0x0000,  // 0x00D4    N
    0x0000,  // 0x00D5    N
    0x0000,  // 0x00D6    N
    0x0000,  // 0x00D7    N
    
    0x0000,  // 0x00D8    N
    0x0000,  // 0x00D9    N
    0x0000,  // 0x00DA    N
    0x0000,  // 0x00DB    N
    
    0x0000,  // 0x00DC    N
    0x0000,  // 0x00DD    N
    0x0000,  // 0x00DE    N
    0x0000,  // 0x00DF    N
    
    0x0000,  // 0x00E0    N
    0x0000,  // 0x00E1    N
    0x0000,  // 0x00E2    N
    0x0000,  // 0x00E3    N
    
    0x0000,  // 0x00E4    N
    0x0000,  // 0x00E5    N
    0x0000,  // 0x00E6    N
    0x0000,  // 0x00E7    N
    
    0x0000,  // 0x00E8    N
    0x0000,  // 0x00E9    N
    0x0000,  // 0x00EA    N
    0x0000,  // 0x00EB    N
    
    0x0000,  // 0x00EC    N
    0x0000,  // 0x00ED    N
    0x0000,  // 0x00EE    N
    0x0000,  // 0x00EF    N
    
    0x0000,  // 0x00F0    N
    0x0000,  // 0x00F1    N
    0x0000,  // 0x00F2    N
    0x0000,  // 0x00F3    N
    
    0x0000,  // 0x00F4    N
    0x0000,  // 0x00F5    N
    0x0000,  // 0x00F6    N
    0x0000,  // 0x00F7    N
    
    0x0000,  // 0x00F8    N
    0x0000,  // 0x00F9    N
    0x0000,  // 0x00FA    N
    0x0000,  // 0x00FB    N
    
    0x0000,  // 0x00FC    N
    0x0000,  // 0x00FD    N
    0x0000,  // 0x00FE    N
    0x0000,  // 0x00FF    N
    
    0x0005,  // 0x0100    N
    0x0000,  // 0x0101    N
    0x0000,  // 0x0102    N
    0x0000,  // 0x0103    N
    
    0x0000,  // 0x0104    N
    0x0000,  // 0x0105    N
    0x0000,  // 0x0106    N
    0x0100,  // 0x0107    N
    
    0x0000,  // 0x0108    N
    0x0000,  // 0x0109    N
    0x0000,  // 0x010A    W     DIGHSB_DSP_START
    0x0000,  // 0x010B    W     DIGHSB_DSP_STOP 
    
    0x0000,  // 0x010C    R/W   DIGHSB_DSP_START_MUX 
    0x0000,  // 0x010D    R/W   DIGHSB_DSP_STOP_MUX  
    0x0000,  // 0x010E    N
    0x0000,  // 0x010F    S     DIGHSB_DSP_ADC_DATA
    
    0x0000,  // 0x0110    R/W   DIGHSB_DSP_START_SYNL
    0x0000,  // 0x0111    R/W   DIGHSB_DSP_STOP_SYNL 
    0x0000,  // 0x0112    N
    0x0000,  // 0x0113    N
    
    0x0000,  // 0x0114    N
    0x0000,  // 0x0115    N
    0x0000,  // 0x0116    N
    0x0004,  // 0x0117    N
    
    0x0000,  // 0x0118    N
    0x0000,  // 0x0119    N
    0x0000,  // 0x011A    N
    0x0000,  // 0x011B    N
    
    0x0000,  // 0x011C    N
    0x0000,  // 0x011D    N
    0x0000,  // 0x011E    N
    0x0000,  // 0x011F    N
    
    0x0000,  // 0x0120    N
    0x0000,  // 0x0121    N
    0x0000,  // 0x0122    N
    0x0000,  // 0x0123    N
    
    0x0000,  // 0x0124    N
    0x0000,  // 0x0125    N
    0x0000,  // 0x0126    N
    0x0000,  // 0x0127    N
    
    0x0000,  // 0x0128    N
    0x0000,  // 0x0129    N
    0x0000,  // 0x012A    N
    0x0000,  // 0x012B    N
    
    0x0000,  // 0x012C    N
    0x0000,  // 0x012D    N
    0x0000,  // 0x012E    N
    0x0000,  // 0x012F    N
    
    0x0000,  // 0x0130    N
    0x0000,  // 0x0131    N
    0x0000,  // 0x0132    N
    0x0000,  // 0x0133    N
    
    0x0000,  // 0x0134    N
    0x0000,  // 0x0135    N
    0x0000,  // 0x0136    N
    0x0000,  // 0x0137    N
    
    0x0000,  // 0x0138    N
    0x0000,  // 0x0139    N
    0x0000,  // 0x013A    N
    0x0000,  // 0x013B    N
    
    0x0000,  // 0x013C    N
    0x0000,  // 0x013D    N
    0x0000,  // 0x013E    N
    0x0000,  // 0x013F    N
    
    0x0000,  // 0x0140    N
    0x0000,  // 0x0141    N
    0x0000,  // 0x0142    N
    0x0000,  // 0x0143    N
    
    0x0000,  // 0x0144    N
    0x0000,  // 0x0145    N
    0x0000,  // 0x0146    N
    0x0000,  // 0x0147    N
    
    0x0000,  // 0x0148    N
    0x0000,  // 0x0149    N
    0x0000,  // 0x014A    W     DIGHSB_DSP_START
    0x0000,  // 0x014B    W     DIGHSB_DSP_STOP 
    
    0x0000,  // 0x014C    R/W   DIGHSB_DSP_START_MUX 
    0x0000,  // 0x014D    R/W   DIGHSB_DSP_STOP_MUX  
    0x0000,  // 0x014E    N
    0x0000,  // 0x014F    S     DIGHSB_DSP_ADC_DATA
    
    0x0000,  // 0x0150    R/W   DIGHSB_DSP_START_SYNL
    0x0000,  // 0x0151    R/W   DIGHSB_DSP_STOP_SYNL 
    0x0000,  // 0x0152    N
    0x0000,  // 0x0153    N
    
    0x0000,  // 0x0154    N
    0x0000,  // 0x0155    N
    0x0000,  // 0x0156    N
    0x0000,  // 0x0157    N
    
    0x0000,  // 0x0158    N
    0x0000,  // 0x0159    N
    0x0000,  // 0x015A    N
    0x0000,  // 0x015B    N
    
    0x0000,  // 0x015C    N
    0x0000,  // 0x015D    N
    0x0000,  // 0x015E    N
    0x0000,  // 0x015F    N
    
    0x0000,  // 0x0160    N
    0x0000,  // 0x0161    N
    0x0000,  // 0x0162    N
    0x0000,  // 0x0163    N
    
    0x0000,  // 0x0164    N
    0x0000,  // 0x0165    N
    0x0000,  // 0x0166    N
    0x0000,  // 0x0167    N
    
    0x0000,  // 0x0168    N
    0x0000,  // 0x0169    N
    0x0000,  // 0x016A    N
    0x0000,  // 0x016B    N
    
    0x0000,  // 0x016C    N
    0x0000,  // 0x016D    N
    0x0000,  // 0x016E    N
    0x0000,  // 0x016F    N
    
    0x0000,  // 0x0170    N
    0x0000,  // 0x0171    N
    0x0000,  // 0x0172    N
    0x0000,  // 0x0173    N
    
    0x0000,  // 0x0174    N
    0x0000,  // 0x0175    N
    0x0000,  // 0x0176    N
    0x0000,  // 0x0177    N
    
    0x0000,  // 0x0178    N
    0x0000,  // 0x0179    N
    0x0000,  // 0x017A    N
    0x0000,  // 0x017B    N
    
    0x0000,  // 0x017C    N
    0x0000,  // 0x017D    N
    0x0000,  // 0x017E    N
    0x0000,  // 0x017F    N
    
    0x0000,  // 0x0180    S     DIGHSB_MEM_STATUS 
    0x0000,  // 0x0181    S     DIGHSB_MEM_TEST   
    0x0000,  // 0x0182    R/W   DIGHSB_MEM_ADDR_H 
    0x0000,  // 0x0183    R/W   DIGHSB_MEM_ADDR_L 
    
    0x0000,  // 0x0184    R/W   DIGHSB_MEM_LEN_H  
    0x0000,  // 0x0185    R/W   DIGHSB_MEM_LEN_L  
    0x0000,  // 0x0186    R/W   DIGHSB_MEM_DATA_H 
    0x0000,  // 0x0187    R/W   DIGHSB_MEM_DATA_M 
    
    0x0000,  // 0x0188    R/W   DIGHSB_MEM_DATA_L
    0x0000,  // 0x0189    N
    0x0000,  // 0x018A    W     DIGHSB_MEM_ARM   
    0x0000,  // 0x018B    N
    
    0x0000,  // 0x018C    S     DIGHSB_MEM_ECHO
    0x0000,  // 0x018D    S     DIGHSB_MEM_DELAY
    0x0000,  // 0x018E    N
    0x0000,  // 0x018F    R/W   DIGHSB_MEM_FLOW
    
    0x0000,  // 0x0190    N
    0x0000,  // 0x0191    N
    0x0000,  // 0x0192    N
    0x0000,  // 0x0193    N
    
    0x0000,  // 0x0194    R/W   DIGHSB_MEM_LOOP
    0x0000,  // 0x0195    N
    0x0000,  // 0x0196    N
    0x0004,  // 0x0197    N
    
    0x0000,  // 0x0198    N
    0x0000,  // 0x0199    N
    0x0000,  // 0x019A    N
    0x0000,  // 0x019B    N
    
    0x0000,  // 0x019C    N
    0x0000,  // 0x019D    N 
    0x0000,  // 0x019E    N
    0x0000,  // 0x019F    N
    
    0x0000,  // 0x01A0    N
    0x0000,  // 0x01A1    N
    0x0000,  // 0x01A2    N
    0x0000,  // 0x01A3    N
    
    0x0000,  // 0x01A4    N
    0x0000,  // 0x01A5    N
    0x0000,  // 0x01A6    N
    0x0000,  // 0x01A7    N
    
    0x0000,  // 0x01A8    N
    0x0000,  // 0x01A9    N
    0x0000,  // 0x01AA    N
    0x0000,  // 0x01AB    N
    
    0x0000,  // 0x01AC    N
    0x0000,  // 0x01AD    N
    0x0000,  // 0x01AE    N
    0x0000,  // 0x01AF    N
    
    0x0000,  // 0x01B0    N
    0x0000,  // 0x01B1    N
    0x0000,  // 0x01B2    N
    0x0000,  // 0x01B3    N
    
    0x0000,  // 0x01B4    N
    0x0000,  // 0x01B5    N
    0x0000,  // 0x01B6    N
    0x0000,  // 0x01B7    N
    
    0x0000,  // 0x01B8    N
    0x0000,  // 0x01B9    N
    0x0000,  // 0x01BA    N
    0x0000,  // 0x01BB    N
    
    0x0000,  // 0x01BC    N
    0x0000,  // 0x01BD    N
    0x0000,  // 0x01BE    N
    0x0000,  // 0x01BF    N
    
    0x0000,  // 0x01C0    S     DIGHSB_MEM_STATUS 
    0x0000,  // 0x01C1    S     DIGHSB_MEM_TEST   
    0x0000,  // 0x01C2    R/W   DIGHSB_MEM_ADDR_H 
    0x0000,  // 0x01C3    R/W   DIGHSB_MEM_ADDR_L 
    
    0x0000,  // 0x01C4    R/W   DIGHSB_MEM_LEN_H  
    0x0000,  // 0x01C5    R/W   DIGHSB_MEM_LEN_L  
    0x0000,  // 0x01C6    R/W   DIGHSB_MEM_DATA_H 
    0x0000,  // 0x01C7    R/W   DIGHSB_MEM_DATA_M 
    
    0x0000,  // 0x01C8    R/W   DIGHSB_MEM_DATA_L
    0x0000,  // 0x01C9    N
    0x0000,  // 0x01CA    W     DIGHSB_MEM_ARM   
    0x0000,  // 0x01CB    N
    
    0x0000,  // 0x01CC    S     DIGHSB_MEM_ECHO
    0x0000,  // 0x01CD    S     DIGHSB_MEM_DELAY
    0x0000,  // 0x01CE    N
    0x0000,  // 0x01CF    R/W   DIGHSB_MEM_FLOW
    
    0x0000,  // 0x01D0    N
    0x0000,  // 0x01D1    N
    0x0000,  // 0x01D2    N
    0x0000,  // 0x01D3    N
    
    0x0000,  // 0x01D4    R/W   DIGHSB_MEM_LOOP
    0x0000,  // 0x01D5    N
    0x0000,  // 0x01D6    N
    0x0000,  // 0x01D7    N
    
    0x0000,  // 0x01D8    N
    0x0000,  // 0x01D9    N
    0x0000,  // 0x01DA    N
    0x0000,  // 0x01DB    N
    
    0x0000,  // 0x01DC    N
    0x0000,  // 0x01DD    N
    0x0000,  // 0x01DE    N
    0x0000,  // 0x01DF    N
    
    0x0000,  // 0x01E0    N
    0x0000,  // 0x01E1    N
    0x0000,  // 0x01E2    N
    0x0000,  // 0x01E3    N
    
    0x0000,  // 0x01E4    N
    0x0000,  // 0x01E5    N
    0x0000,  // 0x01E6    N
    0x0000,  // 0x01E7    N
    
    0x0000,  // 0x01E8    N
    0x0000,  // 0x01E9    N
    0x0000,  // 0x01EA    N
    0x0000,  // 0x01EB    N
    
    0x0000,  // 0x01EC    N
    0x0000,  // 0x01ED    N
    0x0000,  // 0x01EE    N
    0x0000,  // 0x01EF    N
    
    0x0000,  // 0x01F0    N
    0x0000,  // 0x01F1    N
    0x0000,  // 0x01F2    N
    0x0000,  // 0x01F3    N
    
    0x0000,  // 0x01F4    N
    0x0000,  // 0x01F5    N
    0x0000,  // 0x01F6    N
    0x0000,  // 0x01F7    N
    
    0x0000,  // 0x01F8    N
    0x0000,  // 0x01F9    N
    0x0000,  // 0x01FA    N
    0x0000,  // 0x01FB    N
    
    0x0000,  // 0x01FC    N
    0x0000,  // 0x01FD    N
    0x0000,  // 0x01FE    N
    0x0000,  // 0x01FF    N
};

static STEPREG t_resetRegistersNewFW[REGISTER_SIZE] = 
{
    0x00E2,  // 0x0000    S     DIGHSB_BD_ID
    0x0400,  // 0x0001    S     DIGHSB_BD_PROM
    0x0000,  // 0x0002    S     DIGHSB_BD_IRQEN
    0x0000,  // 0x0003    S     DIGHSB_BD_IRQ

    0x0000,  // 0x0004    R/W   DIGHSB_BD_BCNT_H    
    0x0000,  // 0x0005    R/W   DIGHSB_BD_BCNT_L
    0x0000,  // 0x0006    N
    0x0000,  // 0x0007    N

    0x0000,  // 0x0008    N     
    0x0000,  // 0x0009    N
    0x0012,  // 0x000A    N
    0x0100,  // 0x000B    N

    0x0065,  // 0x000C    N
    0xFFFF,  // 0x000D    N
    0xFFFF,  // 0x000E    N
    0x00C3,  // 0x000F    N
    
    0x0100,  // 0x0010    N
    0x0000,  // 0x0011    N
    0x0000,  // 0x0012    N
    0x0000,  // 0x0013    N
        
    0x0000,  // 0x0014    N
    0x0000,  // 0x0015    N
    0x0000,  // 0x0016    N
    0x0000,  // 0x0017    N
    
    0x0000,  // 0x0018    N
    0x0000,  // 0x0019    N
    0x0000,  // 0x001A    N
    0x0000,  // 0x001B    N
    
    0x0000,  // 0x001C    N
    0x0000,  // 0x001D    N
    0x0000,  // 0x001E    N
    0x0000,  // 0x001F    N
    ///1//
    0x0000,  // 0x0020    R/W   DIGHSB_DCM_REGTST
    0x0000,  // 0x0021    S     DIGHSB_DCM_STAT   
    0x0001,  // 0x0022    R/W   DIGHSB_DCM_CLKENA     
    0x0000,  // 0x0023    N     
    
    0x0000,  // 0x0024    M     DIGHSB_DCM_QK_CAL
    0x0000,  // 0x0025    R/W   DIGHSB_DCM_IDELAY     
    0x0000,  // 0x0026    M     DIGHSB_QK_OVRRIDE
    0x0000,  // 0x0027    M     DIGHSB_QK_OVRRIDE
    
    0x0000,  // 0x0028    N     
    0x0000,  // 0x0029    N
    0x0000,  // 0x002A    N
    0x0000,  // 0x002B    N
    
    0x0000,  // 0x002C    N
    0x0000,  // 0x002D    N
    0x0000,  // 0x002E    N
    0x0000,  // 0x002F    N
    
    0x0000,  // 0x0030    N
    0x0000,  // 0x0031    N
    0x0000,  // 0x0032    N
    0x0000,  // 0x0033    N
    
    0x0000,  // 0x0034    N
    0x0000,  // 0x0035    N
    0x0000,  // 0x0036    N
    0x0000,  // 0x0037    N
    
    0x0000,  // 0x0038    N
    0x0000,  // 0x0039    N
    0x0000,  // 0x003A    N
    0x0000,  // 0x003B    N
    
    0x0000,  // 0x003C    N
    0x0000,  // 0x003D    N
    0x0000,  // 0x003E    N
    0x0000,  // 0x003F    N
    ///2//
    0x3FFF,  // 0x0040    N
    0xFFFF,  // 0x0041    N
    0xFFFF,  // 0x0042    N
    0x031B,  // 0x0043    N
    
    0xFFFF,  // 0x0044    N
    0x031B,  // 0x0045    N
    0x031B,  // 0x0046    N
    0x031B,  // 0x0047    N
    
    0x031B,  // 0x0048    N
    0x031B,  // 0x0049    N
    0x031B,  // 0x004A    N
    0x031B,  // 0x004B    N
    
    0x031B,  // 0x004C    N
    0x031B,  // 0x004D    N
    0x031B,  // 0x004E    N
    0x031B,  // 0x004F    N
    
    0x031B,  // 0x0050    N
    0x031B,  // 0x0051    N
    0x031B,  // 0x0052    N
    0x031B,  // 0x0053    N
    
    0x031B,  // 0x0054    N
    0x031B,  // 0x0055    N
    0x031B,  // 0x0056    N
    0x031B,  // 0x0057    N
    
    0x031B,  // 0x0058    N
    0x031B,  // 0x0059    N
    0x031B,  // 0x005A    N
    0x031B,  // 0x005B    N
    
    0x031B,  // 0x005C    N
    0x031B,  // 0x005D    N
    0x031B,  // 0x005E    N
    0x031B,  // 0x005F    N
    ///3//
    0x0000,  // 0x0060    R/W      DIGHSB_SYN_INT_RCV 
    0x0000,  // 0x0061    R/W      DIGHSB_SYN_INT_DRV
    0x0000,  // 0x0062    R/W      DIGHSB_SYN_EXT_RCV
    0x0000,  // 0x0063    R/W      DIGHSB_SYN_EXT_DRV
    
    0x031B,  // 0x0064    N    
    0x031B,  // 0x0065    N       
    0x031B,  // 0x0066    N    
    0x031B,  // 0x0067    N     
    
    0x031B,  // 0x0068    N     
    0x031B,  // 0x0069    N
    0x031B,  // 0x006A    N
    0x031B,  // 0x006B    N
    
    0x031B,  // 0x006C    N
    0x031B,  // 0x006D    N
    0x031B,  // 0x006E    N
    0x031B,  // 0x006F    N
    
    0x031B,  // 0x0070    N
    0x031B,  // 0x0071    N
    0x031B,  // 0x0072    N
    0x031B,  // 0x0073    N
    
    0x031B,  // 0x0074    N
    0x031B,  // 0x0075    N
    0x031B,  // 0x0076    N
    0x031B,  // 0x0077    N      
    
    0x031B,  // 0x0078    N     
    0x031B,  // 0x0079    N     
    0x031B,  // 0x007A    N     
    0x031B,  // 0x007B    N   
    
    0x031B,  // 0x007C    N
    0x031B,  // 0x007D    N
    0x031B,  // 0x007E    N
    0x031B,  // 0x007F    N
    ///4//
    0x0000,  // 0x0080    R/W   DIGHSB_DIV_DDS_DATA1     
    0x0000,  // 0x0081    R/W   DIGHSB_DIV_DDS_DATA2        
    0x0000,  // 0x0082    R/W   DIGHSB_DIV_DDS_DATA3   
    0x0000,  // 0x0083    R/W   DIGHSB_DIV_DDS_DATA4
    
    0x0000,  // 0x0084    W     DIGHSB_DIV_DDS_INST
    0x0000,  // 0x0085    S     DIGHSB_DIV_DDS_STS   
    0x0000,  // 0x0086    R/W   DIGHSB_DIV_DDS_CTRL 
    0x0000,  // 0x0087    W     DIGHSB_DIV_DDS_IORST 
    
    0x0000,  // 0x0088    W     DIGHSB_DIV_DDS_IOUPD    
    0x0000,  // 0x0089    N      
    0x0000,  // 0x008A    N     
    0x0000,  // 0x008B    N   
    
    0x0000,  // 0x008C    N   
    0x0000,  // 0x008D    N
    0x0000,  // 0x008E    N
    0x0000,  // 0x008F    N     
    
    0x0000,  // 0x0090    N
    0x0000,  // 0x0091    N           
    0x0000,  // 0x0092    N      
    0x0000,  // 0x0093    N   
    
    0x0000,  // 0x0094    N   
    0x0000,  // 0x0095    N    
    0x0000,  // 0x0096    N    
    0x0000,  // 0x0097    N    
    
    0x0000,  // 0x0098    N       
    0x0000,  // 0x0099    N     
    0x0000,  // 0x009A    N    
    0x0000,  // 0x009B    N  
    
    0x0000,  // 0x009C    N  
    0x0000,  // 0x009D    N
    0x0000,  // 0x009E    N
    0x0000,  // 0x009F    N
    ///5//
    0x0000,  // 0x00A0    R/W    DIGHSB_FR_DDS_DATA1
    0x0000,  // 0x00A1    R/W    DIGHSB_FR_DDS_DATA2
    0x0000,  // 0x00A2    R/W    DIGHSB_FR_DDS_DATA3
    0x0000,  // 0x00A3    R/W    DIGHSB_FR_DDS_DATA4   
    
    0x0000,  // 0x00A4    W      DIGHSB_FR_DDS_INST
    0x0000,  // 0x00A5    S      DIGHSB_FR_DDS_STS
    0x0000,  // 0x00A6    R/W    DIGHSB_FR_DDS_CTRL
    0x0000,  // 0x00A7    W      DIGHSB_FR_DDS_IORST
    
    0x0000,  // 0x00A8    W      DIGHSB_FR_DDS_IOUPD
    0x0000,  // 0x00A9    N
    0x0000,  // 0x00AA    N
    0x0000,  // 0x00AB    N
    
    0x0000,  // 0x00AC    N
    0x0000,  // 0x00AD    N
    0x0000,  // 0x00AE    N
    0x0000,  // 0x00AF    N     
    
    0x0000,  // 0x00B0    N
    0x0000,  // 0x00B1    N
    0x0000,  // 0x00B2    N
    0x0000,  // 0x00B3    N
    
    0x0000,  // 0x00B4    N
    0x0000,  // 0x00B5    N
    0x0000,  // 0x00B6    N
    0x0000,  // 0x00B7    N
    
    0x0000,  // 0x00B8    N
    0x0000,  // 0x00B9    N
    0x0000,  // 0x00BA    N
    0x0000,  // 0x00BB    N
    
    0x0000,  // 0x00BC    N
    0x0000,  // 0x00BD    N
    0x0000,  // 0x00BE    N
    0x0000,  // 0x00BF    N
    ///6//
    0x0000,  // 0x00C0    S      DIGHSB_CPLD_STAT
    0x0000,  // 0x00C1    R/W    DIGHSB_DUT_RLY
    0x0000,  // 0x00C2    R/W    DIGHSB_ABUS_CAL_RLY
    0x0000,  // 0x00C3    R/W    DIGHSB_MEAS_OFFSET_RLY
    
    0x0000,  // 0x00C4    R/W    DIGHSB_ATTEN_GND_RLY
    0x0000,  // 0x00C5    R/W    DIGHSB_ATTEN_3A_RLY
    0x0000,  // 0x00C6    R/W    DIGHSB_ATTEN_3B_RLY
    0x0000,  // 0x00C7    R/W    DIGHSB_ATTEN_6C_RLY
    
    0x0000,  // 0x00C8    R/W    DIGHSB_BYPASS_RLY
    0x0000,  // 0x00C9    R/W    DIGHSB_GAIN_IN_RLY
    0x0000,  // 0x00CA    R/W    DIGHSB_AC_SENSE_RLY
    0x0000,  // 0x00CB    R/W    DIGHSB_COMP_DAC_P_REG
    
    0x0000,  // 0x00CC    R/W    DIGHSB_COMP_DAC_N_REG
    0x0000,  // 0x00CD    N 
    0x0000,  // 0x00CE    N
    0x0000,  // 0x00CF    S      DIGHSB_CPLD1_FW_VER
    
    0x0000,  // 0x00D0    N      
    0x0000,  // 0x00D1    R/W    DIGHSB_DUT_RLY
    0x0000,  // 0x00D2    R/W    DIGHSB_ABUS_CAL_RLY
    0x0000,  // 0x00D3    R/W    DIGHSB_MEAS_OFFSET_RLY
    
    0x0000,  // 0x00D4    R/W    DIGHSB_ATTEN_GND_RLY
    0x0000,  // 0x00D5    R/W    DIGHSB_ATTEN_3A_RLY
    0x0000,  // 0x00D6    R/W    DIGHSB_ATTEN_3B_RLY
    0x0000,  // 0x00D7    R/W    DIGHSB_ATTEN_6C_RLY
    
    0x0000,  // 0x00D8    R/W    DIGHSB_BYPASS_RLY
    0x0000,  // 0x00D9    R/W    DIGHSB_GAIN_IN_RLY
    0x0000,  // 0x00DA    R/W    DIGHSB_AC_SENSE_RLY
    0x0000,  // 0x00DB    R/W    DIGHSB_COMP_DAC_P_REG
    
    0x0000,  // 0x00DC    R/W    DIGHSB_COMP_DAC_N_REG
    0x0000,  // 0x00DD    N    
    0x0000,  // 0x00DE    N
    0x0000,  // 0x00DF    S      DIGHSB_CPLD1_FW_VER
    ///7//
    0x0000,  // 0x00E0    R/W    DIGHSB_CPLD_STAT
    0x0000,  // 0x00E1    R/W    DIGHSB_GAIN_OUT_RLY
    0x0000,  // 0x00E2    R/W    DIGHSB_FILTER_IN_RLY
    0x0000,  // 0x00E3    R/W    DIGHSB_FILTER_RLY
    
    0x0000,  // 0x00E4    R/W    DIGHSB_GATE_ENABLE
    0x0000,  // 0x00E5    R/W    DIGHSB_OFFSET_DAC_REG
    0x0000,  // 0x00E6    R/W    DIGHSB_CLK_SELECT
    0x0000,  // 0x00E7    R/W    DIGHSB_CLK_DIV
    
    0x0000,  // 0x00E8    R/W    DIGHSB_10MHZ_SEL
    0x0000,  // 0x00E9    N
    0x0000,  // 0x00EA    N
    0x0000,  // 0x00EB    N
    
    0x0000,  // 0x00EC    N
    0x0000,  // 0x00ED    N
    0x0000,  // 0x00EE    N
    0x0000,  // 0x00EF    S      DIGHSB_CPLD2_FW_VER
    
    0x0000,  // 0x00F0    N
    0x0000,  // 0x00F1    R/W    DIGHSB_GAIN_OUT_RLY
    0x0000,  // 0x00F2    R/W    DIGHSB_FILTER_IN_RLY
    0x0000,  // 0x00F3    R/W    DIGHSB_FILTER_RLY
    
    0x0000,  // 0x00F4    R/W    DIGHSB_GATE_ENABLE
    0x0000,  // 0x00F5    R/W    DIGHSB_OFFSET_DAC_REG
    0x0000,  // 0x00F6    N      
    0x0000,  // 0x00F7    N      
    
    0x0000,  // 0x00F8    N      
    0x0000,  // 0x00F9    N
    0x0000,  // 0x00FA    N
    0x0000,  // 0x00FB    N
    
    0x0000,  // 0x00FC    N
    0x0000,  // 0x00FD    N
    0x0000,  // 0x00FE    N
    0x0000,  // 0x00FF    N
    ///8//
    0x0005,  // 0x0100    R/W    DIGHSB_MEMPRT_REGTST
    0x0000,  // 0x0101    N
    0x0000,  // 0x0102    N
    0x0000,  // 0x0103    N
    
    0x0000,  // 0x0104    R/W    DIGHSB_MEMPRT_DATA
    0x0000,  // 0x0105    R/W    DIGHSB_MEMPRT_MKR
    0x0000,  // 0x0106    N
    0x0100,  // 0x0107    N
    
    0x0000,  // 0x0108    N
    0x0000,  // 0x0109    N
    0x0000,  // 0x010A    N    
    0x0000,  // 0x010B    N     
    
    0x0000,  // 0x010C    N    
    0x0000,  // 0x010D    N     
    0x0000,  // 0x010E    N
    0x0000,  // 0x010F    N     
    
    0x0000,  // 0x0110    N    
    0x0000,  // 0x0111    N    
    0x0000,  // 0x0112    N
    0x0000,  // 0x0113    N
    
    0x0000,  // 0x0114    N
    0x0000,  // 0x0115    N
    0x0000,  // 0x0116    N
    0x0004,  // 0x0117    N
    
    0x0000,  // 0x0118    N
    0x0000,  // 0x0119    N
    0x0000,  // 0x011A    N
    0x0000,  // 0x011B    N
    
    0x0000,  // 0x011C    N
    0x0000,  // 0x011D    N
    0x0000,  // 0x011E    N
    0x0000,  // 0x011F    N
    ///9//
    0x0000,  // 0x0120    W      DIGHSB_MEMDMA_WR
    0x0000,  // 0x0121    W      DIGHSB_MEMDMA_RD
    0x0000,  // 0x0122    W      DIGHSB_MEMDMA_TEST
    0x0000,  // 0x0123    R/W    DIGHSB_MEMDMA_SRC
    
    0x0000,  // 0x0124    R/W    DIGHSB_MEMDMA_LEN_L
    0x0000,  // 0x0125    R/W    DIGHSB_MEMDMA_LEN_H
    0x0000,  // 0x0126    R/W    DIGHSB_MEMDMA_ADDR_L
    0x0000,  // 0x0127    R/W    DIGHSB_MEMDMA_ADDR_H
    
    0x0000,  // 0x0128    S      DIGHSB_MEMDMA_STAT
    0x0000,  // 0x0129    S      DIGHSB_MEMDMA_DELAY
    0x0000,  // 0x012A    W      DIGHSB_MEMDMA_RST
    0x0000,  // 0x012B    R/W    DIGHSB_MKR_CNT 
    
    0x0000,  // 0x012C    N
    0x0000,  // 0x012D    N
    0x0000,  // 0x012E    N
    0x0000,  // 0x012F    N
    
    0x0000,  // 0x0130    N
    0x0000,  // 0x0131    N
    0x0000,  // 0x0132    N
    0x0000,  // 0x0133    N
    
    0x0000,  // 0x0134    N
    0x0000,  // 0x0135    N
    0x0000,  // 0x0136    N
    0x0000,  // 0x0137    N
    
    0x0000,  // 0x0138    N
    0x0000,  // 0x0139    N
    0x0000,  // 0x013A    N
    0x0000,  // 0x013B    N
    
    0x0000,  // 0x013C    N
    0x0000,  // 0x013D    N
    0x0000,  // 0x013E    N
    0x0000,  // 0x013F    N
    ///10/
    0x0000,  // 0x0140    R/W    DIGHSB_DSPDMA_REGTST
    0x0000,  // 0x0141    S      DIGHSB_DSPDMA_STAT
    0x0000,  // 0x0142    W      DIGHSB_DSPDMA_RST
    0x0000,  // 0x0143    R/W    DIGHSB_DSPDMA_MODE
    
    0x0000,  // 0x0144    R/W    DIGHSB_DSPDMA_SYN_ENA
    0x0000,  // 0x0145    R/W    DIGHSB_DSPDMA_SYN_SEL_ARM
    0x0000,  // 0x0146    R/W    DIGHSB_DSPDMA_SYN_SEL_TRIG
    0x0000,  // 0x0147    R/W    DIGHSB_DSPDMA_SYN_SEL_STOP
    
    0x0000,  // 0x0148    W      DIGHSB_DSPDMA_CPU_ARM
    0x0000,  // 0x0149    W      DIGHSB_DSPDMA_CPU_TRIG
    0x0000,  // 0x014A    W      DIGHSB_DSPDMA_CPU_STOP
    0x0000,  // 0x014B    R/W    DIGHSB_DSPDMA_SMP_LEN_H   
    
    0x0000,  // 0x014C    R/W    DIGHSB_DSPDMA_SMP_LEN_L
    0x0000,  // 0x014D    R/W    DIGHSB_DSPDMA_LOOP_LEN
    0x0000,  // 0x014E    S      DIGHSB_DSPDMA_LOOP_CNT
    0x0000,  // 0x014F    R/W    DIGHSB_DSPDMA_PCD_VAL  
    
    0x0000,  // 0x0150    N   
    0x0000,  // 0x0151    N    
    0x0000,  // 0x0152    N
    0x0000,  // 0x0153    N
    
    0x0000,  // 0x0154    N
    0x0000,  // 0x0155    N
    0x0000,  // 0x0156    N
    0x0000,  // 0x0157    N
    
    0x0000,  // 0x0158    N
    0x0000,  // 0x0159    N
    0x0000,  // 0x015A    N
    0x0000,  // 0x015B    N
    
    0x0000,  // 0x015C    N
    0x0000,  // 0x015D    N
    0x0000,  // 0x015E    N
    0x0000,  // 0x015F    N
    //11//
    0x0000,  // 0x0160    R/W   DIGHSB_DSPDAT_REGTST
    0x0000,  // 0x0161    S     DIGHSB_DSPDAT_STAT
    0x0000,  // 0x0162    W     DIGHSB_DSPDAT_RST
    0x0000,  // 0x0163    S     DIGHSB_DSPDAT_ADC
    
    0x0000,  // 0x0164    R/W   DIGHSB_DSPDAT_TUNE_W0
    0x0000,  // 0x0165    R/W   DIGHSB_DSPDAT_TUNE_W1
    0x0000,  // 0x0166    R/W   DIGHSB_DSPDAT_TUNE_W2
    0x0000,  // 0x0167    R/W   DIGHSB_DSPDAT_MODE
    
    0x0000,  // 0x0168    R/W   DIGHSB_DSPDAT_NUM_AVG
    0x0000,  // 0x0169    R/W   DIGHSB_DSPDAT_UTP_LEN_H
    0x0000,  // 0x016A    R/W   DIGHSB_DSPDAT_UTP_LEN_L
    0x0000,  // 0x016B    R/W   DIGHSB_DSPDAT_UTP_PCD
    
    0x0000,  // 0x016C    N
    0x0000,  // 0x016D    N
    0x0000,  // 0x016E    N
    0x0000,  // 0x016F    N
    
    0x0000,  // 0x0170    N
    0x0000,  // 0x0171    N
    0x0000,  // 0x0172    N
    0x0000,  // 0x0173    N
    
    0x0000,  // 0x0174    N
    0x0000,  // 0x0175    N
    0x0000,  // 0x0176    N
    0x0000,  // 0x0177    N
    
    0x0000,  // 0x0178    N
    0x0000,  // 0x0179    N
    0x0000,  // 0x017A    N
    0x0000,  // 0x017B    N
    
    0x0000,  // 0x017C    N
    0x0000,  // 0x017D    N
    0x0000,  // 0x017E    N
    0x0000,  // 0x017F    N
    //12//
    0x0000,  // 0x0180    N      
    0x0000,  // 0x0181    N        
    0x0000,  // 0x0182    N    
    0x0000,  // 0x0183    N    
    
    0x0000,  // 0x0184    N     
    0x0000,  // 0x0185    N     
    0x0000,  // 0x0186    N    
    0x0000,  // 0x0187    N    
    
    0x0000,  // 0x0188    N   
    0x0000,  // 0x0189    N
    0x0000,  // 0x018A    N        
    0x0000,  // 0x018B    N
    
    0x0000,  // 0x018C    N     
    0x0000,  // 0x018D    N     
    0x0000,  // 0x018E    N
    0x0000,  // 0x018F    N   
    
    0x0000,  // 0x0190    N
    0x0000,  // 0x0191    N
    0x0000,  // 0x0192    N
    0x0000,  // 0x0193    N
    
    0x0000,  // 0x0194    N   
    0x0000,  // 0x0195    N
    0x0000,  // 0x0196    N
    0x0004,  // 0x0197    N
    
    0x0000,  // 0x0198    N
    0x0000,  // 0x0199    N
    0x0000,  // 0x019A    N
    0x0000,  // 0x019B    N
    
    0x0000,  // 0x019C    N
    0x0000,  // 0x019D    N 
    0x0000,  // 0x019E    N
    0x0000,  // 0x019F    N
    //13//
    0x0000,  // 0x01A0    N
    0x0000,  // 0x01A1    N
    0x0000,  // 0x01A2    N
    0x0000,  // 0x01A3    N
    
    0x0000,  // 0x01A4    N
    0x0000,  // 0x01A5    N
    0x0000,  // 0x01A6    N
    0x0000,  // 0x01A7    N
    
    0x0000,  // 0x01A8    N
    0x0000,  // 0x01A9    N
    0x0000,  // 0x01AA    N
    0x0000,  // 0x01AB    N
    
    0x0000,  // 0x01AC    N
    0x0000,  // 0x01AD    N
    0x0000,  // 0x01AE    N
    0x0000,  // 0x01AF    N
    
    0x0000,  // 0x01B0    N
    0x0000,  // 0x01B1    N
    0x0000,  // 0x01B2    N
    0x0000,  // 0x01B3    N
    
    0x0000,  // 0x01B4    N
    0x0000,  // 0x01B5    N
    0x0000,  // 0x01B6    N
    0x0000,  // 0x01B7    N
    
    0x0000,  // 0x01B8    N
    0x0000,  // 0x01B9    N
    0x0000,  // 0x01BA    N
    0x0000,  // 0x01BB    N
    
    0x0000,  // 0x01BC    N
    0x0000,  // 0x01BD    N
    0x0000,  // 0x01BE    N
    0x0000,  // 0x01BF    N
    //14//
    0x0000,  // 0x01C0    R/W    DIGHSB_DSPDMA_REGTST  
    0x0000,  // 0x01C1    S      DIGHSB_DSPDMA_STAT  
    0x0000,  // 0x01C2    W      DIGHSB_DSPDMA_RST
    0x0000,  // 0x01C3    R/W    DIGHSB_DSPDMA_MODE
    
    0x0000,  // 0x01C4    R/W    DIGHSB_DSPDMA_SYN_ENA 
    0x0000,  // 0x01C5    R/W    DIGHSB_DSPDMA_SYN_SEL_ARM 
    0x0000,  // 0x01C6    R/W    DIGHSB_DSPDMA_SYN_SEL_TRIG
    0x0000,  // 0x01C7    R/W    DIGHSB_DSPDMA_SYN_SEL_STOP
    
    0x0000,  // 0x01C8    W      DIGHSB_DSPDMA_CPU_ARM
    0x0000,  // 0x01C9    W      DIGHSB_DSPDMA_CPU_TRIG
    0x0000,  // 0x01CA    W      DIGHSB_DSPDMA_CPU_STOP  
    0x0000,  // 0x01CB    R/W    DIGHSB_DSPDMA_SMP_LEN_H
    
    0x0000,  // 0x01CC    R/W    DIGHSB_DSPDMA_SMP_LEN_L 
    0x0000,  // 0x01CD    R/W    DIGHSB_DSPDMA_LOOP_LEN 
    0x0000,  // 0x01CE    S      DIGHSB_DSPDMA_LOOP_CNT
    0x0000,  // 0x01CF    R/W    DIGHSB_DSPDMA_PCD_VAL
    
    0x0000,  // 0x01D0    N
    0x0000,  // 0x01D1    N
    0x0000,  // 0x01D2    N
    0x0000,  // 0x01D3    N
    
    0x0000,  // 0x01D4    N   
    0x0000,  // 0x01D5    N
    0x0000,  // 0x01D6    N
    0x0000,  // 0x01D7    N
    
    0x0000,  // 0x01D8    N
    0x0000,  // 0x01D9    N
    0x0000,  // 0x01DA    N
    0x0000,  // 0x01DB    N
    
    0x0000,  // 0x01DC    N
    0x0000,  // 0x01DD    N
    0x0000,  // 0x01DE    N
    0x0000,  // 0x01DF    N
    //15//
    0x0000,  // 0x01E0    R/W   DIGHSB_DSPDAT_REGTST 
    0x0000,  // 0x01E1    S     DIGHSB_DSPDAT_STAT
    0x0000,  // 0x01E2    W     DIGHSB_DSPDAT_RST
    0x0000,  // 0x01E3    S     DIGHSB_DSPDAT_ADC
    
    0x0000,  // 0x01E4    R/W   DIGHSB_DSPDAT_TUNE_W0
    0x0000,  // 0x01E5    R/W   DIGHSB_DSPDAT_TUNE_W1
    0x0000,  // 0x01E6    R/W   DIGHSB_DSPDAT_TUNE_W2
    0x0000,  // 0x01E7    R/W   DIGHSB_DSPDAT_MODE
    
    0x0000,  // 0x01E8    R/W   DIGHSB_DSPDAT_NUM_AVG
    0x0000,  // 0x01E9    R/W   DIGHSB_DSPDAT_UTP_LEN_H
    0x0000,  // 0x01EA    R/W   DIGHSB_DSPDAT_UTP_LEN_L
    0x0000,  // 0x01EB    N
    
    0x0000,  // 0x01EC    N
    0x0000,  // 0x01ED    N
    0x0000,  // 0x01EE    N
    0x0000,  // 0x01EF    N
    
    0x0000,  // 0x01F0    N
    0x0000,  // 0x01F1    N
    0x0000,  // 0x01F2    N
    0x0000,  // 0x01F3    N
    
    0x0000,  // 0x01F4    N
    0x0000,  // 0x01F5    N
    0x0000,  // 0x01F6    N
    0x0000,  // 0x01F7    N
    
    0x0000,  // 0x01F8    N
    0x0000,  // 0x01F9    N
    0x0000,  // 0x01FA    N
    0x0000,  // 0x01FB    N
    
    0x0000,  // 0x01FC    N
    0x0000,  // 0x01FD    N
    0x0000,  // 0x01FE    N
    0x0000,  // 0x01FF    N
};

void StiDigHsbBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    int fpgaRev = GetInterfaceFPGARev();
    if(fpgaRev >= 40)
        memcpy(rs, t_resetRegistersNewFW, REGISTER_SIZE * sizeof(STEPREG));
    else
        memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));  
}

// class DigHsbState implementation

DigHsbState::DigHsbState()
{
    vcoDivider = 0;
}

// class DigHsbChannelState implementation

DigHsbChannelState::DigHsbChannelState()
{
    pinNumber = 0;
}

