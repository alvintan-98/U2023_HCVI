//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "DpcBoard.h"

#define DPC_BOARD_VERSION 2
//#define DPC_BOARD_VERSION 1
// Revision history.
// 1 = original.
// 2 = added Common Mode Cal. Factors to PMU Measure I

#define DPC_PAGE_REGISTER 0x000F

StiDpcShadow::StiDpcShadow ()
{
    int i, j;
    memset(&m_altHs,     0, sizeof(m_altHs));
    m_hs = NULL;
    m_altHs.m_key = DPC_HS_KEY;
    m_altHs.pmuStatus.m_force   = 0.0;
    m_altHs.pmuStatus.m_measure = INVALID_FLOAT;
    m_altHs.pmuStatus.m_range   = DDP_I_RANGE_10UA;
    m_altHs.pmuStatus.m_measureRange = DDP_I_RANGE_10UA;
    m_altHs.pmuStatus.m_mode    = PMU_MODE_VOLTAGE;
    m_altHs.pmuStatus.m_measureMode = PMU_MODE_CURRENT;

    m_altHs.pmuStatus.m_gated   = TRUE;
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_PMU_BUS_CONNECT ; j ++)
            m_altHs.pinRelays[i][j] = DDP_RELAY_OPEN;
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        m_altHs.boardRelays[i] = DDP_RELAY_OPEN;
}

StiDpcShadow::StiDpcShadow (const StiDpcShadow& source)
{
    *this = source;
}

StiDpcShadow& StiDpcShadow::operator = (const StiDpcShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiDpcShadow::~StiDpcShadow ()
{
}

BOOL StiDpcShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == DPC_HS_KEY)
            valid = TRUE;
    return valid;
}

DpcHardwareStatus* StiDpcShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}


void StiDpcShadow::SetPmuForce (double force, PMU_CHANNEL_MODE mode, DDP_PMU_I_RANGE range) 
{    
    DpcPmuState& hs = GetHs()->pmuStatus;
    hs.m_force = force;
    hs.m_mode  = mode;
    hs.m_range = range;
}

double StiDpcShadow::GetPmuForce () 
{    
    return GetHs()->pmuStatus.m_force;
}

void StiDpcShadow::SetPmuMeasure (double in) 
{    
    DpcPmuState& hs = GetHs()->pmuStatus;
    hs.m_measure = in;
    hs.m_measureMode = PMU_MODE_CURRENT;
    if (hs.m_mode == PMU_MODE_CURRENT)
        hs.m_measureMode = PMU_MODE_VOLTAGE;
    hs.m_measureRange = hs.m_range;
    if (hs.m_mode == PMU_MODE_CURRENT)
        hs.m_measureRange = DDP_I_RANGE_UNDEF; // Measured Volts.
}


void StiDpcShadow::SetPmuChannelRelay (const int pinNum, unsigned short state, unsigned short mask)
{
	unsigned short newState, oldState;
    if (m_hs){
        oldState = m_hs->pmuStatus.m_channel[pinNum];
		newState = (oldState & ~mask) | (state & mask);
		m_hs->pmuStatus.m_channel[pinNum] = newState;
	}
    else{
        oldState = m_altHs.pmuStatus.m_channel[pinNum];
		newState = (oldState & ~mask) | (state & mask);
		m_altHs.pmuStatus.m_channel[pinNum] = newState;
	}
}

void StiDpcShadow::SetPmuBoardRelay (unsigned short state, unsigned short mask)
{
	unsigned short newState, oldState;
    if (m_hs){
        oldState = m_hs->pmuStatus.m_board;
		newState = (oldState & ~mask) | (state & mask);
		m_hs->pmuStatus.m_board = newState;
	}
    else{
        oldState = m_altHs.pmuStatus.m_board;
		newState = (oldState & ~mask) | (state & mask);
		m_altHs.pmuStatus.m_board = newState;
	}
}


void StiDpcShadow::SetComparators (STEPREG comparatorLo, STEPREG comparatorHi)
{
    /*DpcCmpState cmpState = GetHs()->cmpStatus;
    cmpState.m_cmpH = comparatorHi;
    cmpState.m_cmpL = comparatorLo;*/
}


void StiDpcShadow::SetTMUStartEnable (unsigned short mask)
{
   if (m_hs)
        m_hs->tmuStatus.m_enable = mask;
    else
        m_altHs.tmuStatus.m_enable = mask;
}


void StiDpcShadow::SetTMUStartSelect (unsigned short mask)
{
   if (m_hs)
        m_hs->tmuStatus.m_select = mask;
    else
        m_altHs.tmuStatus.m_select = mask;
}


void StiDpcShadow::SetRefValue(int pin, const DDP_REF ref, const double value)
{
	if (m_hs){
		switch (ref){
			case DDP_VIH:
				m_hs->refStatus[pin].m_VIH = value;
				break;
			case DDP_VIL:
				m_hs->refStatus[pin].m_VIL = value;
				break;
			case DDP_VOH:
				m_hs->refStatus[pin].m_VOH = value;
				break;
			case DDP_VOL:
				m_hs->refStatus[pin].m_VOL = value;
				break;
			case DDP_IOH:
				m_hs->refStatus[pin].m_IOH = value;
				break;
			case DDP_IOL:
				m_hs->refStatus[pin].m_IOL = value;
				break;
			case DDP_VC:
				m_hs->refStatus[pin].m_VC = value;
				break;
			case DDP_VS:
				m_hs->refStatus[pin].m_VS = value;
				break;
			case DDP_REFS_PER_PIN2:
				m_hs->refStatus[pin].m_REFS_PER_PIN = value;
				break;

	//dpc2
			case DDP_VTT:
				m_hs->refStatus[pin].m_VTT = value;
				break;
			case DDP_CLH:
				m_hs->refStatus[pin].m_CLH = value;
				break;
			case DDP_CLL:
				m_hs->refStatus[pin].m_CLL = value;
				break;
			case DDP_PPMU_FV_FI:
				m_hs->refStatus[pin].m_PPMU_FV_FI = value;
				break;
			case DDP_PPMU_CLH:
				m_hs->refStatus[pin].m_PPMU_CLH = value;
				break;
			case DDP_PPMU_CLL:
				m_hs->refStatus[pin].m_PPMU_CLL = value;
				break;
			case DDP_PPMU_TH_MAX:
				m_hs->refStatus[pin].m_PPMU_TH_MAX = value;
				break;
			case DDP_PPMU_TH_MIN:
				m_hs->refStatus[pin].m_PPMU_TH_MIN = value;
				break;
			case DDP_PPMU_VIOS:
				m_hs->refStatus[pin].m_PPMU_VIOS = value;
				break;

			default:
				return;
		}
	}
    else{ //m_hs
		switch (ref){
			case DDP_VIH:
				m_altHs.refStatus[pin].m_VIH = value;
				break;
			case DDP_VIL:
				m_altHs.refStatus[pin].m_VIL = value;
				break;
			case DDP_VOH:
				m_altHs.refStatus[pin].m_VOH = value;
				break;
			case DDP_VOL:
				m_altHs.refStatus[pin].m_VOL = value;
				break;
			case DDP_IOH:
				m_altHs.refStatus[pin].m_IOH = value;
				break;
			case DDP_IOL:
				m_altHs.refStatus[pin].m_IOL = value;
				break;
			case DDP_VC:
				m_altHs.refStatus[pin].m_VC = value;
				break;
			case DDP_VS:
				m_altHs.refStatus[pin].m_VS = value;
				break;
			case DDP_REFS_PER_PIN2:
				m_altHs.refStatus[pin].m_REFS_PER_PIN = value;
				break;
	//dpc2
			case DDP_VTT:
				m_altHs.refStatus[pin].m_VTT = value;
				break;
			case DDP_CLH:
				m_altHs.refStatus[pin].m_CLH = value;
				break;
			case DDP_CLL:
				m_altHs.refStatus[pin].m_CLL = value;
				break;
			case DDP_PPMU_FV_FI:
				m_altHs.refStatus[pin].m_PPMU_FV_FI = value;
				break;
			case DDP_PPMU_CLH:
				m_altHs.refStatus[pin].m_PPMU_CLH = value;
				break;
			case DDP_PPMU_CLL:
				m_altHs.refStatus[pin].m_PPMU_CLL = value;
				break;
			case DDP_PPMU_TH_MAX:
				m_altHs.refStatus[pin].m_PPMU_TH_MAX = value;
				break;
			case DDP_PPMU_TH_MIN:
				m_altHs.refStatus[pin].m_PPMU_TH_MIN = value;
				break;
			case DDP_PPMU_VIOS:
				m_altHs.refStatus[pin].m_PPMU_VIOS = value;
				break;

			default:
				return;
		}
	}//m_hs
}


void StiDpcShadow::GetPinTimingValues (int pin, const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
     double * startTime, double * stopTime)
{
    if (m_hs){
        switch (edgeType){
		case DDP_DRIVE:
			*startTime = m_hs->timeStatus[pin].m_time[tsetNum].m_drive.m_startTime;
			*stopTime = m_hs->timeStatus[pin].m_time[tsetNum].m_drive.m_stopTime;
			break;
		case DDP_COMPARE:
			*startTime = m_hs->timeStatus[pin].m_time[tsetNum].m_compare.m_startTime;
			*stopTime = m_hs->timeStatus[pin].m_time[tsetNum].m_compare.m_stopTime;
			break;
		case DDP_HIZ:
			*startTime = m_hs->timeStatus[pin].m_time[tsetNum].m_hiz.m_startTime;
			*stopTime = m_hs->timeStatus[pin].m_time[tsetNum].m_hiz.m_stopTime;
			break;
		default:
			return;
		}
	}
    else{
        switch (edgeType){
		case DDP_DRIVE:
			*startTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_drive.m_startTime;
			*stopTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_drive.m_stopTime;
			break;
		case DDP_COMPARE:
			*startTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_compare.m_startTime;
			*stopTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_compare.m_stopTime;
			break;
		case DDP_HIZ:
			*startTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_hiz.m_startTime;
			*stopTime = m_altHs.timeStatus[pin].m_time[tsetNum].m_hiz.m_stopTime;
			break;
		default:
			return;
		}        
	}
}


void StiDpcShadow::SetPinFormat(int pin, const DDP_FORMAT format)
{
    if (m_hs)
        m_hs->formatStatus[pin].m_format = format;
    else
        m_altHs.formatStatus[pin].m_format = format;
}
void StiDpcShadow::GetPinFormat(int pin, DDP_FORMAT * format)
{
    if (m_hs)
        *format = m_hs->formatStatus[pin].m_format;
    else
        *format = m_altHs.formatStatus[pin].m_format;
}

void StiDpcShadow::SetPinControl(int pin, const DDP_PIN_VALUE pinValue, const int value)
{
    if (m_hs){
		if (value == 0){
			switch (pinValue){
			case DDP_DATA_LOW:
				m_hs->pinStatus[pin].m_dataLow = value;
				break;
			case DDP_DATA_HIGH:
				m_hs->pinStatus[pin].m_dataHigh = value;
				break;
			case DDP_DRIVER_OFF:
				m_hs->pinStatus[pin].m_driverOff = value;
				break;
			case DDP_DRIVER_ON:
				m_hs->pinStatus[pin].m_driverOn = value;
				break;
			case DDP_LOAD_OFF:
				m_hs->pinStatus[pin].m_loadOff = value;
				break;
			case DDP_LOAD_ON:
				m_hs->pinStatus[pin].m_loadOn = value;
				break;
			default:
				return;
			}
		}else{
			switch (pinValue){
			case DDP_DATA_LOW:
				m_hs->pinStatus[pin].m_dataLow = value;
				m_hs->pinStatus[pin].m_dataHigh = 0;
				break;
			case DDP_DATA_HIGH:
				m_hs->pinStatus[pin].m_dataHigh = value;
				m_hs->pinStatus[pin].m_dataLow = 0;
				break;
			case DDP_DRIVER_OFF:
				m_hs->pinStatus[pin].m_driverOff = value;
				m_hs->pinStatus[pin].m_driverOn = 0;
				break;
			case DDP_DRIVER_ON:
				m_hs->pinStatus[pin].m_driverOn = value;
				m_hs->pinStatus[pin].m_driverOff = 0;
				break;
			case DDP_LOAD_OFF:
				m_hs->pinStatus[pin].m_loadOff = value;
				m_hs->pinStatus[pin].m_loadOn = 0;
				break;
			case DDP_LOAD_ON:
				m_hs->pinStatus[pin].m_loadOn = value;
				m_hs->pinStatus[pin].m_loadOff = 0;
				break;
			default:
				return;
			}

		}

	}
    else{
		if (value == 0){
			switch (pinValue){
			case DDP_DATA_LOW:
				m_altHs.pinStatus[pin].m_dataLow = value;
				break;
			case DDP_DATA_HIGH:
				m_altHs.pinStatus[pin].m_dataHigh = value;
				break;
			case DDP_DRIVER_OFF:
				m_altHs.pinStatus[pin].m_driverOff = value;
				break;
			case DDP_DRIVER_ON:
				m_altHs.pinStatus[pin].m_driverOn = value;
				break;
			case DDP_LOAD_OFF:
				m_altHs.pinStatus[pin].m_loadOff = value;
				break;
			case DDP_LOAD_ON:
				m_altHs.pinStatus[pin].m_loadOn = value;
				break;
			default:
				return;
			}
		}else{
			switch (pinValue){
			case DDP_DATA_LOW:
				m_altHs.pinStatus[pin].m_dataLow = value;
				m_altHs.pinStatus[pin].m_dataHigh = 0;
				break;
			case DDP_DATA_HIGH:
				m_altHs.pinStatus[pin].m_dataHigh = value;
				m_altHs.pinStatus[pin].m_dataLow = 0;
				break;
			case DDP_DRIVER_OFF:
				m_altHs.pinStatus[pin].m_driverOff = value;
				m_altHs.pinStatus[pin].m_driverOn = 0;
				break;
			case DDP_DRIVER_ON:
				m_altHs.pinStatus[pin].m_driverOn = value;
				m_altHs.pinStatus[pin].m_driverOff = 0;
				break;
			case DDP_LOAD_OFF:
				m_altHs.pinStatus[pin].m_loadOff = value;
				m_altHs.pinStatus[pin].m_loadOn = 0;
				break;
			case DDP_LOAD_ON:
				m_altHs.pinStatus[pin].m_loadOn = value;
				m_altHs.pinStatus[pin].m_loadOff = 0;
				break;
			default:
				return;
			}
		}
	}
}

void StiDpcShadow::GetPinControl(int pin, DDP_PIN_VALUE pinValue, int *value)
{
    if (m_hs){
		switch (pinValue){
		case DDP_DATA_LOW:
			*value = m_hs->pinStatus[pin].m_dataLow;
			break;
		case DDP_DATA_HIGH:
			*value = m_hs->pinStatus[pin].m_dataHigh;
			break;
		case DDP_DRIVER_OFF:
			*value = m_hs->pinStatus[pin].m_driverOff;
			break;
		case DDP_DRIVER_ON:
			*value = m_hs->pinStatus[pin].m_driverOn;
			break;
		case DDP_LOAD_OFF:
			*value = m_hs->pinStatus[pin].m_loadOff; 
			break;
		case DDP_LOAD_ON:
			*value = m_hs->pinStatus[pin].m_loadOn;
			break;
		default:
			return;
		}
	}
    else{
		switch (pinValue){
		case DDP_DATA_LOW:
			*value = m_altHs.pinStatus[pin].m_dataLow;
			break;
		case DDP_DATA_HIGH:
			*value = m_altHs.pinStatus[pin].m_dataHigh;
			break;
		case DDP_DRIVER_OFF:
			*value = m_altHs.pinStatus[pin].m_driverOff; 
			break;
		case DDP_DRIVER_ON:
			*value = m_altHs.pinStatus[pin].m_driverOn;
			break;
		case DDP_LOAD_OFF:
			*value = m_altHs.pinStatus[pin].m_loadOff;
			break;
		case DDP_LOAD_ON:
			*value = m_altHs.pinStatus[pin].m_loadOn;
			break;
		default:
			return;
		}
	}
}



void StiDpcShadow::SetPinClock(int pin, const DDP_CLOCK_SET clock)
{
    if (m_hs)
        m_hs->clockStatus[pin].m_clock = clock;
    else
        m_altHs.clockStatus[pin].m_clock = clock;
}

void StiDpcShadow::GetPinClock(int pin, DDP_CLOCK_SET * clock)
{
    if (m_hs)
        *clock = m_hs->clockStatus[pin].m_clock;
    else
        *clock = m_altHs.clockStatus[pin].m_clock;
}

void StiDpcShadow::SetPinData(int pin, const DDP_PIN_DATA data)
{
    if (m_hs)
        m_hs->dataStatus[pin].m_data = data;
    else
        m_altHs.dataStatus[pin].m_data = data;
}


void StiDpcShadow::SetPinKa(int pin, const BOOL ka)
{
    if (m_hs)
        m_hs->kaStatus[pin].m_ka = ka;
    else
        m_altHs.kaStatus[pin].m_ka = ka;
}


void StiDpcShadow::GetPinMx(int pin, BOOL * mx)
{
    if (m_hs)
        *mx = m_hs->mxStatus[pin].m_mx;
    else
        *mx = m_altHs.mxStatus[pin].m_mx;
}

void StiDpcShadow::SetPinHv(int pin, const BOOL hv)
{
    if (m_hs)
        m_hs->hvStatus[pin].m_hv = hv;
    else
        m_altHs.hvStatus[pin].m_hv = hv;
}


void StiDpcShadow::SetPinFailMasked(int pin, BOOL masked)
{
    GetHs()->pinFailStatus[pin].m_masked = masked;
}

void StiDpcShadow::SetPinFailCount(int pin, UINT count)
{
    GetHs()->pinFailStatus[pin].m_count = count;
}


void StiDpcShadow::GetPpmuFmode (const int pinNum, PPMU_FORCE_MODE *mode)
{
    if (m_hs)
        *mode = m_hs->ppmuStatus[pinNum].m_fmode;
    else
        *mode = m_altHs.ppmuStatus[pinNum].m_fmode;
}


void StiDpcShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (DpcHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//---------------------------------------------------------------------------

StiDpcCalibration::StiDpcCalibration ()
{
	int i, j;
    m_dsqSlot = 0;
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
        {
            SetReferenceGain     (i, (DDP_REF) j, 1.0);
            SetReferenceOffset   (i, (DDP_REF) j, 0.0);
        }
    for (i = 0 ; i < PMU_RANGE_MAX ; i++)
    {
        SetPmuForceGain     ((DDP_PMU_I_RANGE) i, 1.0);
        SetPmuForceOffset   ((DDP_PMU_I_RANGE) i, 0.0);
        SetPmuMeasureGain   ((DDP_PMU_I_RANGE) i, 1.0);
        SetPmuMeasureOffset ((DDP_PMU_I_RANGE) i, 0.0);

		SetPmuMeasureCMGain  ((DDP_PMU_I_RANGE) i, 0.0);
	  	SetPmuMeasureCMOffset((DDP_PMU_I_RANGE) i, 0.0);
    }
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
            SetPinDelay(i, (DDP_PIN_DELAYS) j, 0.0);
    for (i = 0 ; i < DD_PINS_PER_BOARD / 2; i++)
        for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
            SetMultiplexedPinDelay(i, (DDP_PIN_DELAYS) j, 0.0);
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
            SetTmuDelay(i, (DDP_TMU_DELAYS) j, 0.0);
    for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
        SetTmuBaseDelay((DDP_TMU_DELAYS) j, 0.0);
    for (i = 0 ; i < STRINGSIZE ; i++)
	{
		m_dsqSerialNumber[i] = 0;
		m_sbbSerialNumber[i] = 0;
	}
}

StiDpcCalibration::StiDpcCalibration (const StiDpcCalibration& source)
{
    *this = source;
}

StiDpcCalibration& StiDpcCalibration::operator = (const StiDpcCalibration& source)
{
	int i, j;
    SetDsqSlot (source.GetDsqSlot());
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
        {
            SetReferenceGain     (i, (DDP_REF) j, source.GetReferenceGain    (i, (DDP_REF) j));
            SetReferenceOffset   (i, (DDP_REF) j, source.GetReferenceOffset  (i, (DDP_REF) j));
        }
    for (i = 0 ; i < PMU_RANGE_MAX ; i++)
    {
        SetPmuForceGain     ((DDP_PMU_I_RANGE) i, source.GetPmuForceGain    ((DDP_PMU_I_RANGE) i));
        SetPmuForceOffset   ((DDP_PMU_I_RANGE) i, source.GetPmuForceOffset  ((DDP_PMU_I_RANGE) i));
        SetPmuMeasureGain   ((DDP_PMU_I_RANGE) i, source.GetPmuMeasureGain  ((DDP_PMU_I_RANGE) i));
        SetPmuMeasureOffset ((DDP_PMU_I_RANGE) i, source.GetPmuMeasureOffset((DDP_PMU_I_RANGE) i));

		SetPmuMeasureCMGain   ((DDP_PMU_I_RANGE) i, source.GetPmuMeasureCMGain ((DDP_PMU_I_RANGE) i));
		SetPmuMeasureCMOffset ((DDP_PMU_I_RANGE) i, source.GetPmuMeasureCMOffset((DDP_PMU_I_RANGE) i));
	}
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
            SetPinDelay(i, (DDP_PIN_DELAYS) j, source.GetPinDelay(i, (DDP_PIN_DELAYS) j));
    for (i = 0 ; i < DD_PINS_PER_BOARD / 2; i++)
        for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
            SetMultiplexedPinDelay(i, (DDP_PIN_DELAYS) j, source.GetMultiplexedPinDelay(i, (DDP_PIN_DELAYS) j));
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
        for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
            SetTmuDelay(i, (DDP_TMU_DELAYS) j, source.GetTmuDelay(i, (DDP_TMU_DELAYS) j));
    for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
        SetTmuBaseDelay((DDP_TMU_DELAYS) j, source.GetTmuBaseDelay((DDP_TMU_DELAYS) j));
    for (i = 0 ; i < STRINGSIZE ; i++)
	{
		m_dsqSerialNumber[i] = source.m_dsqSerialNumber[i];
		m_sbbSerialNumber[i] = source.m_sbbSerialNumber[i];
	}

    return *this;
}

StiDpcCalibration::~StiDpcCalibration ()
{
}

//IMPLEMENT_SERIAL (StiDpcCalibration, CObject, 0x0001)
void StiDpcCalibration::Serialize(CArchive& ar)
{
	int i, j, version;
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DPC_BOARD_VERSION;
        ar << GetDsqSlot();
		for (i = 0 ; i < STRINGSIZE ; i ++)
			ar << m_dsqSerialNumber[i];
		for (i = 0 ; i < STRINGSIZE ; i ++)
			ar << m_sbbSerialNumber[i];
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
            {
                ar << GetReferenceGain   (i, (DDP_REF) j);
                ar << GetReferenceOffset (i, (DDP_REF) j);
            }
        for (i = 0 ; i < PMU_RANGE_MAX ; i++)
        {
            ar << GetPmuForceGain     ((DDP_PMU_I_RANGE) i);
            ar << GetPmuForceOffset   ((DDP_PMU_I_RANGE) i);
            ar << GetPmuMeasureGain   ((DDP_PMU_I_RANGE) i);
            ar << GetPmuMeasureOffset ((DDP_PMU_I_RANGE) i);
        }
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
                ar << GetPinDelay(i, (DDP_PIN_DELAYS) j);
        for (i = 0 ; i < DD_PINS_PER_BOARD / 2; i++)
            for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
                ar << GetMultiplexedPinDelay(i, (DDP_PIN_DELAYS) j);
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
                ar << GetTmuDelay(i, (DDP_TMU_DELAYS) j);
        for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
            ar << GetTmuBaseDelay((DDP_TMU_DELAYS) j);

		for (i = 0 ; i < PMU_RANGE_MAX ; i++)
		{
			ar << GetPmuMeasureCMGain   ((DDP_PMU_I_RANGE) i);
			ar << GetPmuMeasureCMOffset ((DDP_PMU_I_RANGE) i);
		}
	}
	else
	{
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DPC_BOARD_VERSION)
            MakeFileError ("Dpc Board Calibration", OEMTESTER_VERSION + DPC_BOARD_VERSION, version); 
        ar >> m_dsqSlot;
		for (i = 0 ; i < STRINGSIZE ; i ++)
			ar >> m_dsqSerialNumber[i];
		for (i = 0 ; i < STRINGSIZE ; i ++)
			ar >> m_sbbSerialNumber[i];
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
            {
                ar >> m_channelReferences [i][j].gain  ;
                ar >> m_channelReferences [i][j].offset;
            }
        for (i = 0 ; i < PMU_RANGE_MAX ; i++)
        {
            ar >> m_pmuForce[i].gain;
            ar >> m_pmuForce[i].offset;
            ar >> m_pmuMeasure[i].gain;
            ar >> m_pmuMeasure[i].offset;
        }
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
                ar >> m_pinDelays[i][j];
        for (i = 0 ; i < DD_PINS_PER_BOARD / 2 ; i++)
            for (j = 0 ; j < DDP_DELAYS_PER_PIN ; j++)
                ar >> m_multiplexedPinDelays[i][j];
        for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
            for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
                ar >> m_tmuDelays[i][j];
        for (j = 0 ; j < DDP_NUM_TMU_DELAYS ; j++)
            ar >> m_tmuBaseDelays[j];
		if ((version & 0x000000FF) > 1) {
			for (i = 0 ; i < PMU_RANGE_MAX ; i++)
			{
				ar >> m_pmuMeasureCM[i].gain;
				ar >> m_pmuMeasureCM[i].offset;
			}
		}
	}
}

#define TEXT_CONVERT 1e9
static  const char* pmuRangeStrings[] =
{   "10uA",
    "100uA",
    "1mA",
    "40mA",
    "7V"
};

static  const char* DDRefStrings[] =
{   "DriverHigh     ",
    "DriverLow      ",
    "ComparatorHigh ",
    "ComparatorLow  ",
    "I/OHigh        ",
    "I/OLow         ",
    "VCommutator    ",
    "VS             ",
};


void StiDpcCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i,j;
	sprintf (tmp, "DSQ Slot number: %d\n", GetDsqSlot());
	outFile.WriteString(tmp);
	sprintf (tmp, "DSQ Serial number: %s\n", GetDsqSerialNumber());
	outFile.WriteString(tmp);
	sprintf (tmp, "SBB Serial number: %s\n", GetSbbSerialNumber());
	outFile.WriteString(tmp);
	outFile.WriteString("Pin\tRef\t\t  Reference Gain\tReference Offset\n");
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
    {
        for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
    	{
	        sprintf (tmp, "%d\t%s\t%16.8lf\t%16.8lf\n",
		     		i+1,
    	  			DDRefStrings       [j],
		  	    	GetReferenceGain   (i, (DDP_REF) j),
		   		    GetReferenceOffset (i, (DDP_REF) j));
    	     outFile.WriteString(tmp);
	    }
        outFile.WriteString("\n");
    }
	outFile.WriteString("Pmu Range     Force Gain\t    Force Offset\t    Measure Gain\t  Measure Offset\t    Measure CM Gain\t  Measure CM Offset\n");
	for (i = 0 ; i < PMU_RANGE_MAX ; i++)
    {
	    sprintf (tmp, "%s\t%16.8lf\t%16.10lf\t%16.8lf\t%16.10lf\t%16.6e\t%16.6e\n",
	  			pmuRangeStrings    [i],
	  			GetPmuForceGain    ((DDP_PMU_I_RANGE) i),
	  			GetPmuForceOffset  ((DDP_PMU_I_RANGE) i),
	  			GetPmuMeasureGain  ((DDP_PMU_I_RANGE) i),
	  			GetPmuMeasureOffset((DDP_PMU_I_RANGE) i),
				GetPmuMeasureCMGain  ((DDP_PMU_I_RANGE) i),
				GetPmuMeasureCMOffset((DDP_PMU_I_RANGE) i));
	    outFile.WriteString(tmp);
    }
	outFile.WriteString("\n");

	outFile.WriteString("Pin Delays    Start Rise\t      Start Fall\t\tEnd Rise\t\tEnd Fall");
	outFile.WriteString("\t\t  Enable\t\t Disable\t   Compare Start\t     Compare End\n");
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
    {
	    sprintf (tmp, "%d\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\n",
	    		i+1,
		  	    GetPinDelay (i, DDP_DRIVE_START_RISE) * TEXT_CONVERT,
		   		GetPinDelay (i, DDP_DRIVE_START_FALL) * TEXT_CONVERT,
		  	    GetPinDelay (i, DDP_DRIVE_END_RISE) * TEXT_CONVERT,
		   		GetPinDelay (i, DDP_DRIVE_END_FALL) * TEXT_CONVERT,
		  	    GetPinDelay (i, DDP_DRIVE_ENABLE) * TEXT_CONVERT,
		   		GetPinDelay (i, DDP_DRIVE_DISABLE) * TEXT_CONVERT,
		  	    GetPinDelay (i, DDP_COMPARE_START) * TEXT_CONVERT,
		   		GetPinDelay (i, DDP_COMPARE_END) * TEXT_CONVERT);
    	outFile.WriteString(tmp);
    }
	outFile.WriteString("\n");

	outFile.WriteString("MPin Delays   Start Rise\t      Start Fall\t\tEnd Rise\t\tEnd Fall");
	outFile.WriteString("\t\t  Enable\t\t Disable\t   Compare Start\t     Compare End\n");
    for (i = 0 ; i < DD_PINS_PER_BOARD / 2 ; i++)
    {
	    sprintf (tmp, "%d\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\n",
	    		i+1,
		  	    GetMultiplexedPinDelay (i, DDP_DRIVE_START_RISE) * TEXT_CONVERT,
		   		GetMultiplexedPinDelay (i, DDP_DRIVE_START_FALL) * TEXT_CONVERT,
		  	    GetMultiplexedPinDelay (i, DDP_DRIVE_END_RISE) * TEXT_CONVERT,
		   		GetMultiplexedPinDelay (i, DDP_DRIVE_END_FALL) * TEXT_CONVERT,
		  	    GetMultiplexedPinDelay (i, DDP_DRIVE_ENABLE) * TEXT_CONVERT,
		   		GetMultiplexedPinDelay (i, DDP_DRIVE_DISABLE) * TEXT_CONVERT,
		  	    GetMultiplexedPinDelay (i, DDP_COMPARE_START) * TEXT_CONVERT,
		   		GetMultiplexedPinDelay (i, DDP_COMPARE_END) * TEXT_CONVERT);
    	outFile.WriteString(tmp);
    }
	outFile.WriteString("\n");

	outFile.WriteString("Tmu Delays\t  Hi Arm\t\t   Lo Arm\t\tHi Start\t\t  Lo End\t\t Hi Stop\t\t Lo Stop\n");
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
    {
	    sprintf (tmp, "%d\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\n",
	    		i+1,
		  	    GetTmuDelay (i,DDP_HI_ARM_DELAY) * TEXT_CONVERT,
		   		GetTmuDelay (i,DDP_LO_ARM_DELAY) * TEXT_CONVERT,
		  	    GetTmuDelay (i,DDP_HI_START_DELAY) * TEXT_CONVERT,
		   		GetTmuDelay (i,DDP_LO_START_DELAY) * TEXT_CONVERT,
		  	    GetTmuDelay (i,DDP_HI_STOP_DELAY) * TEXT_CONVERT,
		   		GetTmuDelay (i,DDP_LO_STOP_DELAY) * TEXT_CONVERT);
    	outFile.WriteString(tmp);
    }
	outFile.WriteString("\n");

	outFile.WriteString("Tmu Base Delays\t  Hi Arm\t\t   Lo Arm\t\tHi Start\t\t  Lo End\t\t Hi Stop\t\t Lo Stop\n");
	sprintf (tmp, "%d\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\t%16.8lf\n",
			0,
	  	    GetTmuBaseDelay (DDP_HI_ARM_DELAY) * TEXT_CONVERT,
	   		GetTmuBaseDelay (DDP_LO_ARM_DELAY) * TEXT_CONVERT,
	  	    GetTmuBaseDelay (DDP_HI_START_DELAY) * TEXT_CONVERT,
	   		GetTmuBaseDelay (DDP_LO_START_DELAY) * TEXT_CONVERT,
	  	    GetTmuBaseDelay (DDP_HI_STOP_DELAY) * TEXT_CONVERT,
	   		GetTmuBaseDelay (DDP_LO_STOP_DELAY) * TEXT_CONVERT);
    outFile.WriteString(tmp);
}

int StiDpcCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
	int i,j;
    char rangeString[64];
	inFile.ReadString(tmp, 512);     // Skip column heading.
	inFile.ReadString(tmp, 512);     // Skip column heading.
	inFile.ReadString(tmp, 512);     // Skip column heading.
	inFile.ReadString(tmp, 512);     // Skip column heading.

	int ri=0;
	double rReferenceGain=0,rReferenceOffset=0;
    for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
    {
        for (j = 0 ; j < DDP_REFS_PER_PIN ; j++)
    	{
	    	inFile.ReadString(tmp, 512);
		    if (sscanf(tmp," %d %63s %lf %lf",&ri,rangeString,&rReferenceGain,&rReferenceOffset)!=4)
    		  return 1;
	    	SetReferenceGain    (i, (DDP_REF) j, rReferenceGain);
		    SetReferenceOffset  (i, (DDP_REF) j, rReferenceOffset);
    	}
        inFile.ReadString(tmp, 512);
   	}
	double rForceGain=0,rForceOffset=0,rMeasureGain=0,rMeasureOffset=0,rMeasureCMGain=0,rMeasureCMOffset=0;
    inFile.ReadString(tmp, 512);
    for (i = 0 ; i < PMU_RANGE_MAX ; i++)
    {
	    inFile.ReadString(tmp, 512);
		if (sscanf(tmp,"%63s %lf %lf %lf %lf %lf %lf",rangeString,&rForceGain,&rForceOffset,&rMeasureGain,&rMeasureOffset,&rMeasureCMGain,&rMeasureCMOffset)<5)
    	    return 1;
	  	SetPmuForceGain    ((DDP_PMU_I_RANGE) i, rForceGain);
	  	SetPmuForceOffset  ((DDP_PMU_I_RANGE) i, rForceOffset);
	  	SetPmuMeasureGain  ((DDP_PMU_I_RANGE) i, rMeasureGain);
	  	SetPmuMeasureOffset((DDP_PMU_I_RANGE) i, rMeasureOffset);

		SetPmuMeasureCMGain  ((DDP_PMU_I_RANGE) i, rMeasureCMGain);
	  	SetPmuMeasureCMOffset((DDP_PMU_I_RANGE) i, rMeasureCMOffset);
   	}

	inFile.ReadString(tmp, 512);
	inFile.ReadString(tmp, 512);
	double delays[DDP_DELAYS_PER_PIN];
	for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
	{
		inFile.ReadString(tmp, 512);
		if (sscanf (tmp, "%d %lf %lf %lf %lf %lf %lf %lf %lf\n",
				&ri,
				&delays [DDP_DRIVE_START_RISE],
				&delays [DDP_DRIVE_START_FALL],
				&delays [DDP_DRIVE_END_RISE], 
				&delays [DDP_DRIVE_END_FALL], 
				&delays [DDP_DRIVE_ENABLE], 
				&delays [DDP_DRIVE_DISABLE], 
				&delays [DDP_COMPARE_START], 
				&delays [DDP_COMPARE_END]) != 9)
			return 1;

		SetPinDelay (i, DDP_DRIVE_START_RISE, delays[DDP_DRIVE_START_RISE] / TEXT_CONVERT);
		SetPinDelay (i, DDP_DRIVE_START_FALL, delays[DDP_DRIVE_START_FALL] /  TEXT_CONVERT);
		SetPinDelay (i, DDP_DRIVE_END_RISE,   delays[DDP_DRIVE_END_RISE]   /  TEXT_CONVERT);
		SetPinDelay (i, DDP_DRIVE_END_FALL,   delays[DDP_DRIVE_END_FALL]   /  TEXT_CONVERT);
		SetPinDelay (i, DDP_DRIVE_ENABLE,     delays[DDP_DRIVE_ENABLE]     /  TEXT_CONVERT);
		SetPinDelay (i, DDP_DRIVE_DISABLE,    delays[DDP_DRIVE_DISABLE]    /  TEXT_CONVERT);
		SetPinDelay (i, DDP_COMPARE_START,    delays[DDP_COMPARE_START]    /  TEXT_CONVERT);
		SetPinDelay (i, DDP_COMPARE_END,      delays[DDP_COMPARE_END]      /  TEXT_CONVERT);
    }

	inFile.ReadString(tmp, 512);
	inFile.ReadString(tmp, 512);
	for (i = 0 ; i < DD_PINS_PER_BOARD / 2 ; i++)
	{
		inFile.ReadString(tmp, 512);
		if (sscanf (tmp, "%d %lf %lf %lf %lf %lf %lf %lf %lf\n",
				&ri,
				&delays [DDP_DRIVE_START_RISE],
				&delays [DDP_DRIVE_START_FALL],
				&delays [DDP_DRIVE_END_RISE], 
				&delays [DDP_DRIVE_END_FALL], 
				&delays [DDP_DRIVE_ENABLE], 
				&delays [DDP_DRIVE_DISABLE], 
				&delays [DDP_COMPARE_START], 
				&delays [DDP_COMPARE_END]) != 9)
			return 1;

		SetMultiplexedPinDelay (i, DDP_DRIVE_START_RISE, delays[DDP_DRIVE_START_RISE] / TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_DRIVE_START_FALL, delays[DDP_DRIVE_START_FALL] /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_DRIVE_END_RISE,   delays[DDP_DRIVE_END_RISE]   /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_DRIVE_END_FALL,   delays[DDP_DRIVE_END_FALL]   /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_DRIVE_ENABLE,     delays[DDP_DRIVE_ENABLE]     /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_DRIVE_DISABLE,    delays[DDP_DRIVE_DISABLE]    /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_COMPARE_START,    delays[DDP_COMPARE_START]    /  TEXT_CONVERT);
		SetMultiplexedPinDelay (i, DDP_COMPARE_END,      delays[DDP_COMPARE_END]      /  TEXT_CONVERT);
    }

	inFile.ReadString(tmp, 512);
	inFile.ReadString(tmp, 512);
	for (i = 0 ; i < DD_PINS_PER_BOARD ; i++)
	{
		inFile.ReadString(tmp, 512);
		if (sscanf (tmp, "%d %lf %lf %lf %lf %lf %lf %lf %lf\n",
				&ri,
				&delays [DDP_HI_ARM_DELAY],
				&delays [DDP_LO_ARM_DELAY],
				&delays [DDP_HI_START_DELAY],
				&delays [DDP_LO_START_DELAY],
				&delays [DDP_HI_STOP_DELAY],
				&delays [DDP_LO_STOP_DELAY]) != 7) 
			return 1;

		SetTmuDelay (i, DDP_HI_ARM_DELAY,   delays[DDP_HI_ARM_DELAY]   / TEXT_CONVERT);
		SetTmuDelay (i, DDP_LO_ARM_DELAY,   delays[DDP_LO_ARM_DELAY]   /  TEXT_CONVERT);
		SetTmuDelay (i, DDP_HI_START_DELAY, delays[DDP_HI_START_DELAY] /  TEXT_CONVERT);
		SetTmuDelay (i, DDP_LO_START_DELAY, delays[DDP_LO_START_DELAY] /  TEXT_CONVERT);
		SetTmuDelay (i, DDP_HI_STOP_DELAY,  delays[DDP_HI_STOP_DELAY]  /  TEXT_CONVERT);
		SetTmuDelay (i, DDP_LO_STOP_DELAY,  delays[DDP_LO_STOP_DELAY]  /  TEXT_CONVERT);
    }

    inFile.ReadString(tmp, 512);
    inFile.ReadString(tmp, 512);
    inFile.ReadString(tmp, 512);
	if (sscanf (tmp, "%d %lf %lf %lf %lf %lf %lf %lf %lf\n",
			&ri,
	  	    &delays [DDP_HI_ARM_DELAY],
	   		&delays [DDP_LO_ARM_DELAY],
	  	    &delays [DDP_HI_START_DELAY],
	   		&delays [DDP_LO_START_DELAY],
	  	    &delays [DDP_HI_STOP_DELAY],
	   		&delays [DDP_LO_STOP_DELAY]) != 7) 
            return 1;

	SetTmuBaseDelay (DDP_HI_ARM_DELAY,   delays[DDP_HI_ARM_DELAY]   / TEXT_CONVERT);
	SetTmuBaseDelay (DDP_LO_ARM_DELAY,   delays[DDP_LO_ARM_DELAY]   /  TEXT_CONVERT);
	SetTmuBaseDelay (DDP_HI_START_DELAY, delays[DDP_HI_START_DELAY] /  TEXT_CONVERT);
	SetTmuBaseDelay (DDP_LO_START_DELAY, delays[DDP_LO_START_DELAY] /  TEXT_CONVERT);
	SetTmuBaseDelay (DDP_HI_STOP_DELAY,  delays[DDP_HI_STOP_DELAY]  /  TEXT_CONVERT);
	SetTmuBaseDelay (DDP_LO_STOP_DELAY,  delays[DDP_LO_STOP_DELAY]  /  TEXT_CONVERT);
    return 0;
}

//---------------------------------------------------------------------------

StiDpcBoard::StiDpcBoard ()
{
    memset(m_registerPages, 0, sizeof(m_registerPages));
    ResetRegisterShadow  ();
}

StiDpcBoard::StiDpcBoard (const StiDpcBoard& source)
{
    *this = source;
}

StiDpcBoard& StiDpcBoard::operator = (const StiDpcBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

//  Register code N
static UINT t_notLegalMask  [DPC_REG_PAGES + 1][DPC_PAGE_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    {0xFFFF1FF0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Base Page
    {0xFFFFFF02, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 1
    {0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 2
    {0xFFFFF002, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 3
    {0xFFFFF000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 4
    {0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 5
    {0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 6
    {0xFFFF8000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 7
    {0xFFFFF800, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 8
    {0xFF80FF80, 0xFF80FF80, 0xFF80FF80, 0xFF80FF80, 0xFF80FF80, 0xFF80FF80, 0xFF80FF80, 0xFE80FF80},   // Page 9
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},   // Page 10
    {0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0},   // Page 11
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 12
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 13
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 14
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}    // Page 15
};

BOOL StiDpcBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < DPC_PAGE_SIZE)
    {
		return t_notLegalMask[0][regAddress / 32] & registerMask;
    }
    else if (regAddress < REGISTER_SIZE)
    {
        UINT page = GetPageNumber();
        regAddress -= DPC_PAGE_SIZE;
    	return t_notLegalMask[page][regAddress / 32] & registerMask;
    }
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [DPC_REG_PAGES + 1][DPC_PAGE_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    {0xFFFF7FFB, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Base Page
    {0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 1
    {0xFFFFFFBC, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 2
    {0xFFFFFDFE, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 3
    {0xFFFFFBE4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 4
    {0xFFFF3FE4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 5
    {0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 6
    {0xFFFF8E0C, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 7
    {0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 8
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFEFFFFFF},   // Page 9
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 10
    {0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0, 0xFFE0FFE0},   // Page 11
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 12
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 13
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},   // Page 14
    {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}    // Page 15
};

BOOL StiDpcBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < DPC_PAGE_SIZE)
    {
		return t_noShadowMask[0][regAddress / 32] & registerMask;
    }
    else if (regAddress < REGISTER_SIZE)
    {
        UINT page = GetPageNumber();
        regAddress -= DPC_PAGE_SIZE;
    	return t_noShadowMask[page][regAddress / 32] & registerMask;
    }
    return FALSE;
}

//  There are none on a DPC.
BOOL StiDpcBoard::IsRegisterMustShadow (UINT regAddress)
{
//    UINT registerMask = 1;
//    registerMask <<= (regAddress % 32);
//    if (regAddress < DPC_PAGE_SIZE)
//    {
//		return m_mustShadowMask[regAddress / 32] & registerMask;
//    }
//    else if (regAddress < REGISTER_SIZE)
//    {
//        UINT page = GetPageNumber();
//        regAddress -= DPC_PAGE_SIZE;
//        return t_pageMustShadowMask[page][regAddress / 32] & registerMask;
//    }
    return FALSE;
}

void StiDpcBoard::SetRegisterShadowAddress(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_rs = (STEPREG *)ptr;
    if (initialize)
    {
        memset(ptr, 0, REGISTER_SHADOW_SIZE);
        memcpy(m_rs, &m_registers, sizeof(m_registers));
        for (int i = 1 ; i <= DPC_REG_PAGES ; i++)
            memcpy(m_rs + (DPC_PAGE_SIZE * i), &m_registerPages[i - 1], sizeof(m_registerPages[i]));
    }
}

BOOL StiDpcBoard::SetupSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    if (m_rs)
    {
        memcpy(&m_registers, m_rs, sizeof(m_registers));
        m_registers[DPC_PAGE_REGISTER] = 0;
        m_recordingSequence = TRUE;
        for (int i = 1 ; i <= DPC_REG_PAGES ; i++)
            memcpy(&m_registerPages[i - 1], m_rs + (DPC_PAGE_SIZE * i), sizeof(m_registerPages[i]));
    }
    return (m_rs != NULL);
}

void StiDpcBoard::ShadowRegister (UINT regAddress, STEPREG data)
{
    if (m_rs && ! m_recordingSequence)
    {
    	if (regAddress < DPC_PAGE_SIZE)
    		m_rs[regAddress] = data;
        else
        {
            int page = m_rs[DPC_PAGE_REGISTER];
            int pageOffset = (page * DPC_PAGE_SIZE) + (regAddress - DPC_PAGE_SIZE);
    		m_rs[pageOffset] = data;
        }
    }
    else
    {
    	if (regAddress < DPC_PAGE_SIZE)
    		m_registers[regAddress] = data;
        else
        {
            int page = m_registers[DPC_PAGE_REGISTER];
    		m_registerPages[page - 1][regAddress - DPC_PAGE_SIZE] = data;
        }
    }
}

STEPREG StiDpcBoard::GetShadowedRegister (UINT regAddress)
{
    if (m_rs && ! m_recordingSequence)
    {
    	if (regAddress < DPC_PAGE_SIZE)
    		return m_rs[regAddress];
        else
        {
            int page = m_rs[DPC_PAGE_REGISTER];
            int pageOffset = (page * DPC_PAGE_SIZE) + (regAddress - DPC_PAGE_SIZE);
    		return m_rs[pageOffset];
        }
    }
    else
    {
    	if (regAddress < DPC_PAGE_SIZE)
    		return m_registers[regAddress];
        else
        {
            int page = m_registers[DPC_PAGE_REGISTER];
    		return m_registerPages[page - 1][regAddress - DPC_PAGE_SIZE];
        }
    }
    return 0;
}

StiDpcBoard::~StiDpcBoard ()
{
}

void StiDpcBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiDpcBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiDpcBoard, CObject, 0x0001)
void StiDpcBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DPC_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DPC_BOARD_VERSION)
            MakeFileError ("Dpc Board", OEMTESTER_VERSION + DPC_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiDpcBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiDpcBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiDpcBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiDpcBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

UINT StiDpcBoard::GetPageNumber ()
{
    UINT page = m_registers[DPC_PAGE_REGISTER];
    if (m_rs && ! m_recordingSequence)
        page = m_rs[DPC_PAGE_REGISTER];
    return page;
}

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[DPC_PAGE_SIZE] = 
{
    0x00C1,     //   0 0X0000 S     BOARD_ID
    0x0200,     //   1 0X0001 S     INVENTORY_EEPROM
    0x0000,     //   2 0X0002 R/W  
    0x0000,     //   3 0X0003 S  
    0x00C1,     //   4 0X0004 N  
    0x00C1,     //   5 0X0005 N  
    0x00C1,     //   6 0X0006 N  
    0x00C1,     //   7 0X0007 N  
    0x00C1,     //   8 0X0008 N  
    0x00C1,     //   9 0X0009 N  
    0x0000,     //  10 0X000A N  
    0x0000,     //  11 0X000B N  
    0x00C1,     //  12 0X000C N  
    0x0100,     //  13 0X000D S  
    0x0080,     //  14 0X000E S  
    0x0000,     //  15 0X000F R/W    
    0x00C1,     //  16 0X0010 N  
    0x00C1,     //  17 0X0011 N  
    0x00C1,     //  18 0X0012 N  
    0x00C1,     //  19 0X0013 N
    0x00C1,     //  20 0X0014 N  
    0x00C1,     //  21 0X0015 N  
    0x00C1,     //  22 0X0016 N  
    0x00C1,     //  23 0X0017 N  
    0x00C1,     //  24 0X0018 N  
    0x00C1,     //  25 0X0019 N  
    0x00C1,     //  26 0X001A N  
    0x00C1,     //  27 0X001B N  
    0x00C1,     //  28 0X001C N  
    0x00C1,     //  29 0X001D N  
    0x00C1,     //  30 0X001E N  
    0x00C1,     //  31 0X001F N  
    0x00C1,     //  32 0X0020 N  
    0x00C1,     //  33 0X0021 N  
    0x00C1,     //  34 0X0022 N  
    0x00C1,     //  35 0X0023 N  
    0x00C1,     //  36 0X0024 N  
    0x00C1,     //  37 0X0025 N  
    0x00C1,     //  38 0X0026 N  
    0x00C1,     //  39 0X0027 N  
    0x00C1,     //  40 0X0028 N
    0x00C1,     //  41 0X0029 N  
    0x00C1,     //  42 0X002A N
    0x00C1,     //  43 0X002B N
    0x00C1,     //  44 0X002C N  
    0x00C1,     //  45 0X002D N  
    0x00C1,     //  46 0X002E N  
    0x00C1,     //  47 0X002F N  
    0x00C1,     //  48 0X0030 N  
    0x00C1,     //  49 0X0031 N  
    0x00C1,     //  50 0X0032 N  
    0x00C1,     //  51 0X0033 N
    0x00C1,     //  52 0X0034 N  
    0x00C1,     //  53 0X0035 N
    0x00C1,     //  54 0X0036 N
    0x00C1,     //  55 0X0037 N
    0x00C1,     //  56 0X0038 N
    0x00C1,     //  57 0X0039 N
    0x00C1,     //  58 0X003A N
    0x00C1,     //  59 0X003B N
    0x00C1,     //  60 0X003C N
    0x00C1,     //  61 0X003D N
    0x00C1,     //  62 0X003E N
    0x00C1,     //  63 0X003F N
    0x00C1,     //  64 0X0040 N
    0x00C1,     //  65 0X0041 N
    0x00C1,     //  66 0X0042 N
    0x00C1,     //  67 0X0043 N
    0x00C1,     //  68 0X0044 N
    0x00C1,     //  69 0X0045 N
    0x00C1,     //  70 0X0046 N
    0x00C1,     //  71 0X0047 N
    0x00C1,     //  72 0X0048 N  
    0x00C1,     //  73 0X0049 N  
    0x00C1,     //  74 0X004A N  
    0x00C1,     //  75 0X004B N  
    0x00C1,     //  76 0X004C N  
    0x00C1,     //  77 0X004D N
    0x00C1,     //  78 0X004E N  
    0x00C1,     //  79 0X004F N
    0x00C1,     //  80 0X0050 N  
    0x00C1,     //  81 0X0051 N  
    0x00C1,     //  82 0X0052 N  
    0x00C1,     //  83 0X0053 N  
    0x00C1,     //  84 0X0054 N  
    0x00C1,     //  85 0X0055 N  
    0x00C1,     //  86 0X0056 N  
    0x00C1,     //  87 0X0057 N  
    0x00C1,     //  88 0X0058 N  
    0x00C1,     //  89 0X0059 N  
    0x00C1,     //  90 0X005A N  
    0x00C1,     //  91 0X005B N  
    0x00C1,     //  92 0X005C N  
    0x00C1,     //  93 0X005D N  
    0x00C1,     //  94 0X005E N  
    0x00C1,     //  95 0X005F N  
    0x00C1,     //  96 0X0060 N  
    0x00C1,     //  97 0X0061 N  
    0x00C1,     //  98 0X0062 N  
    0x00C1,     //  99 0X0063 N  
    0x00C1,     // 100 0X0064 N  
    0x00C1,     // 101 0X0065 N  
    0x00C1,     // 102 0X0066 N  
    0x00C1,     // 103 0X0067 N  
    0x00C1,     // 104 0X0068 N  
    0x00C1,     // 105 0X0069 N  
    0x00C1,     // 106 0X006A N  
    0x00C1,     // 107 0X006B N  
    0x00C1,     // 108 0X006C N  
    0x00C1,     // 109 0X006D N  
    0x00C1,     // 110 0X006E N  
    0x00C1,     // 111 0X006F N  
    0x00C1,     // 112 0X0070 N
    0x00C1,     // 113 0X0071 N
    0x00C1,     // 114 0X0072 N
    0x00C1,     // 115 0X0073 N
    0x00C1,     // 116 0X0074 N
    0x00C1,     // 117 0X0075 N
    0x00C1,     // 118 0X0076 N
    0x00C1,     // 119 0X0077 N
    0x00C1,     // 120 0X0078 N
    0x00C1,     // 121 0X0079 N
    0x00C1,     // 122 0X007A N
    0x00C1,     // 123 0X007B N
    0x00C1,     // 124 0X007C N
    0x00C1,     // 125 0X007D N
    0x00C1,     // 126 0X007E N
    0x00C1,     // 127 0X007F N
    0x00C1,     // 128 0X0080 N
    0x00C1,     // 129 0X0081 N
    0x00C1,     // 130 0X0082 N
    0x00C1,     // 131 0X0083 N
    0x00C1,     // 132 0X0084 N
    0x00C1,     // 133 0X0085 N
    0x00C1,     // 134 0X0086 N
    0x00C1,     // 135 0X0087 N
    0x00C1,     // 136 0X0088 N
    0x00C1,     // 137 0X0089 N
    0x00C1,     // 138 0X008A N
    0x00C1,     // 139 0X008B N
    0x00C1,     // 140 0X008C N
    0x00C1,     // 141 0X008D N
    0x00C1,     // 142 0X008E N
    0x00C1,     // 143 0X008F N
    0x00C1,     // 144 0X0090 N
    0x00C1,     // 145 0X0091 N
    0x00C1,     // 146 0X0092 N
    0x00C1,     // 147 0X0093 N
    0x00C1,     // 148 0X0094 N
    0x00C1,     // 149 0X0095 N
    0x00C1,     // 150 0X0096 N
    0x00C1,     // 151 0X0097 N
    0x00C1,     // 152 0X0098 N
    0x00C1,     // 153 0X0099 N
    0x00C1,     // 154 0X009A N
    0x00C1,     // 155 0X009B N
    0x00C1,     // 156 0X009C N
    0x00C1,     // 157 0X009D N
    0x00C1,     // 158 0X009E N
    0x00C1,     // 159 0X009F N
    0x00C1,     // 160 0X00A0 N
    0x00C1,     // 161 0X00A1 N
    0x00C1,     // 162 0X00A2 N
    0x00C1,     // 163 0X00A3 N
    0x00C1,     // 164 0X00A4 N
    0x00C1,     // 165 0X00A5 N
    0x00C1,     // 166 0X00A6 N
    0x00C1,     // 167 0X00A7 N
    0x00C1,     // 168 0X00A8 N
    0x00C1,     // 169 0X00A9 N
    0x00C1,     // 170 0X00AA N
    0x00C1,     // 171 0X00AB N
    0x00C1,     // 172 0X00AC N
    0x00C1,     // 173 0X00AD N
    0x00C1,     // 174 0X00AE N
    0x00C1,     // 175 0X00AF N
    0x00C1,     // 176 0X00B0 N
    0x00C1,     // 177 0X00B1 N
    0x00C1,     // 178 0X00B2 N
    0x00C1,     // 179 0X00B3 N
    0x00C1,     // 180 0X00B4 N
    0x00C1,     // 181 0X00B5 N
    0x00C1,     // 182 0X00B6 N
    0x00C1,     // 183 0X00B7 N
    0x00C1,     // 184 0X00B8 N
    0x00C1,     // 185 0X00B9 N
    0x00C1,     // 186 0X00BA N
    0x00C1,     // 187 0X00BB N
    0x00C1,     // 188 0X00BC N
    0x00C1,     // 189 0X00BD N
    0x00C1,     // 190 0X00BE N
    0x00C1,     // 191 0X00BF N
    0x00C1,     // 192 0X00C0 N
    0x00C1,     // 193 0X00C1 N
    0x00C1,     // 194 0X00C2 N
    0x00C1,     // 195 0X00C3 N
    0x00C1,     // 196 0X00C4 N
    0x00C1,     // 197 0X00C5 N
    0x00C1,     // 198 0X00C6 N
    0x00C1,     // 199 0X00C7 N
    0x00C1,     // 200 0X00C8 N
    0x00C1,     // 201 0X00C9 N
    0x00C1,     // 202 0X00CA N
    0x00C1,     // 203 0X00CB N
    0x00C1,     // 204 0X00CC N
    0x00C1,     // 205 0X00CD N
    0x00C1,     // 206 0X00CE N
    0x00C1,     // 207 0X00CF N
    0x00C1,     // 208 0X00D0 N
    0x00C1,     // 209 0X00D1 N
    0x00C1,     // 210 0X00D2 N
    0x00C1,     // 211 0X00D3 N
    0x00C1,     // 212 0X00D4 N
    0x00C1,     // 213 0X00D5 N
    0x00C1,     // 214 0X00D6 N
    0x00C1,     // 215 0X00D7 N
    0x00C1,     // 216 0X00D8 N
    0x00C1,     // 217 0X00D9 N
    0x00C1,     // 218 0X00DA N
    0x00C1,     // 219 0X00DB N
    0x00C1,     // 220 0X00DC N
    0x00C1,     // 221 0X00DD N
    0x00C1,     // 222 0X00DE N
    0x00C1,     // 223 0X00DF N
    0x00C1,     // 224 0X00E0 N
    0x00C1,     // 225 0X00E1 N
    0x00C1,     // 226 0X00E2 N
    0x00C1,     // 227 0X00E3 N
    0x00C1,     // 228 0X00E4 N
    0x00C1,     // 229 0X00E5 N
    0x00C1,     // 230 0X00E6 N
    0x00C1,     // 231 0X00E7 N
    0x00C1,     // 232 0X00E8 N
    0x00C1,     // 233 0X00E9 N
    0x00C1,     // 234 0X00EA N
    0x00C1,     // 235 0X00EB N
    0x00C1,     // 236 0X00EC N
    0x00C1,     // 237 0X00ED N
    0x00C1,     // 238 0X00EE N
    0x00C1,     // 239 0X00EF N
    0x00C1,     // 240 0X00F0 N
    0x00C1,     // 241 0X00F1 N
    0x00C1,     // 242 0X00F2 N
    0x00C1,     // 243 0X00F3 N
    0x00C1,     // 244 0X00F4 N
    0x00C1,     // 245 0X00F5 N
    0x00C1,     // 246 0X00F6 N
    0x00C1,     // 247 0X00F7 N
    0x00C1,     // 248 0X00F8 N
    0x00C1,     // 249 0X00F9 N
    0x00C1,     // 250 0X00FA N
    0x00C1,     // 251 0X00FB N
    0x00C1,     // 252 0X00FC N
    0x00C1,     // 253 0X00FD N
    0x00C1,     // 254 0X00FE N
    0x00C1,     // 255 0X00FF N
};

static STEPREG t_resetPages[DPC_REG_PAGES][DPC_PAGE_SIZE] = 
{
    {               // Page 1
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   N
        0xDDC9,     // 258 0X0102   M
        0x2281,     // 259 0X0103   M
        0x4EA3,     // 260 0X0104   M
        0x18BE,     // 261 0X0105   M
        0x283E,     // 262 0X0106   M
        0x0100,     // 263 0X0107   S
        0x0000,     // 264 0X0108   N
        0x0000,     // 265 0X0109   N
        0x0000,     // 266 0X010A   N
        0x0000,     // 267 0X010B   N
        0x0000,     // 268 0X010C   N
        0x0000,     // 269 0X010D   N
        0x0000,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0xDDC9,     // 274 0X0112   N
        0x2281,     // 275 0X0113   N
        0x4EA3,     // 276 0X0114   N
        0x18BE,     // 277 0X0115   N
        0x283E,     // 278 0X0116   N
        0x0100,     // 279 0X0117   N
        0x0000,     // 280 0X0118   N
        0x0000,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0xDDC9,     // 290 0X0122   N
        0x2281,     // 291 0X0123   N
        0x4EA3,     // 292 0X0124   N
        0x18BE,     // 293 0X0125   N
        0x283E,     // 294 0X0126   N
        0x0100,     // 295 0X0127   N
        0x0000,     // 296 0X0128   N
        0x0000,     // 297 0X0129   N
        0x0000,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0xDDC9,     // 306 0X0132   N
        0x2281,     // 307 0X0133   N
        0x4EA3,     // 308 0X0134   N
        0x18BE,     // 309 0X0135   N
        0x283E,     // 310 0X0136   N
        0x0100,     // 311 0X0137   N
        0x0000,     // 312 0X0138   N
        0x0000,     // 313 0X0139   N
        0x0000,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0xDDC9,     // 322 0X0142   N
        0x2281,     // 323 0X0143   N
        0x4EA3,     // 324 0X0144   N
        0x18BE,     // 325 0X0145   N
        0x283E,     // 326 0X0146   N
        0x0100,     // 327 0X0147   N
        0x0000,     // 328 0X0148   N
        0x0000,     // 329 0X0149   N
        0x0000,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0xDDC9,     // 338 0X0152   N
        0x2281,     // 339 0X0153   N
        0x4EA3,     // 340 0X0154   N
        0x18BE,     // 341 0X0155   N
        0x283E,     // 342 0X0156   N
        0x0100,     // 343 0X0157   N
        0x0000,     // 344 0X0158   N
        0x0000,     // 345 0X0159   N
        0x0000,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0xDDC9,     // 354 0X0162   N
        0x2281,     // 355 0X0163   N
        0x4EA3,     // 356 0X0164   N
        0x18BE,     // 357 0X0165   N
        0x283E,     // 358 0X0166   N
        0x0100,     // 359 0X0167   N
        0x0000,     // 360 0X0168   N
        0x0000,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0xDDC9,     // 370 0X0172   N
        0x2281,     // 371 0X0173   N
        0x4EA3,     // 372 0X0174   N
        0x18BE,     // 373 0X0175   N
        0x283E,     // 374 0X0176   N
        0x0100,     // 375 0X0177   N
        0x0000,     // 376 0X0178   N
        0x0000,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0xDDC9,     // 386 0X0182   N
        0x2281,     // 387 0X0183   N
        0x4EA3,     // 388 0X0184   N
        0x18BE,     // 389 0X0185   N
        0x283E,     // 390 0X0186   N
        0x0100,     // 391 0X0187   N
        0x0000,     // 392 0X0188   N
        0x0000,     // 393 0X0189   N
        0x0000,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0xDDC9,     // 402 0X0192   N
        0x2281,     // 403 0X0193   N
        0x4EA3,     // 404 0X0194   N
        0x18BE,     // 405 0X0195   N
        0x283E,     // 406 0X0196   N
        0x0100,     // 407 0X0197   N
        0x0000,     // 408 0X0198   N
        0x0000,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0xDDC9,     // 418 0X01A2   N
        0x2281,     // 419 0X01A3   N
        0x4EA3,     // 420 0X01A4   N
        0x18BE,     // 421 0X01A5   N
        0x283E,     // 422 0X01A6   N
        0x0100,     // 423 0X01A7   N
        0x0000,     // 424 0X01A8   N
        0x0000,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0xDDC9,     // 434 0X01B2   N
        0x2281,     // 435 0X01B3   N
        0x4EA3,     // 436 0X01B4   N
        0x18BE,     // 437 0X01B5   N
        0x283E,     // 438 0X01B6   N
        0x0100,     // 439 0X01B7   N
        0x0000,     // 440 0X01B8   N
        0x0000,     // 441 0X01B9   N
        0x0000,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0xDDC9,     // 450 0X01C2   N
        0x2281,     // 451 0X01C3   N
        0x4EA3,     // 452 0X01C4   N
        0x18BE,     // 453 0X01C5   N
        0x283E,     // 454 0X01C6   N
        0x0100,     // 455 0X01C7   N
        0x0000,     // 456 0X01C8   N
        0x0000,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0xDDC9,     // 466 0X01D2   N
        0x2281,     // 467 0X01D3   N
        0x4EA3,     // 468 0X01D4   N
        0x18BE,     // 469 0X01D5   N
        0x283E,     // 470 0X01D6   N
        0x0100,     // 471 0X01D7   N
        0x0000,     // 472 0X01D8   N
        0x0000,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0xDDC9,     // 482 0X01E2   N
        0x2281,     // 483 0X01E3   N
        0x4EA3,     // 484 0X01E4   N
        0x18BE,     // 485 0X01E5   N
        0x283E,     // 486 0X01E6   N
        0x0100,     // 487 0X01E7   N
        0x0000,     // 488 0X01E8   N
        0x0000,     // 489 0X01E9   N
        0x0000,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0xDDC9,     // 498 0X01F2   N
        0x2281,     // 499 0X01F3   N
        0x4EA3,     // 500 0X01F4   N
        0x18BE,     // 501 0X01F5   N
        0x283E,     // 502 0X01F6   N
        0x0100,     // 503 0X01F7   N
        0x0000,     // 504 0X01F8   N
        0x0000,     // 505 0X01F9   N
        0x0000,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 2
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0x0000,     // 258 0X0102   M
        0x0000,     // 259 0X0103   M
        0x0000,     // 260 0X0104   M
        0x0000,     // 261 0X0105   M
        0x0000,     // 262 0X0106   R/W
        0x0200,     // 263 0X0107   S
        0x0000,     // 264 0X0108   N
        0x0000,     // 265 0X0109   N
        0x0000,     // 266 0X010A   N
        0x0000,     // 267 0X010B   N
        0x0000,     // 268 0X010C   N
        0x0000,     // 269 0X010D   N
        0x0000,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0x0000,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0000,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0000,     // 278 0X0116   N
        0x0200,     // 279 0X0117   N
        0x0000,     // 280 0X0118   N
        0x0000,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0x0000,     // 290 0X0122   N
        0x0000,     // 291 0X0123   N
        0x0000,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x0000,     // 294 0X0126   N
        0x0200,     // 295 0X0127   N
        0x0000,     // 296 0X0128   N
        0x0000,     // 297 0X0129   N
        0x0000,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0x0000,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x0000,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0201,     // 311 0X0137   N
        0x0000,     // 312 0X0138   N
        0x0000,     // 313 0X0139   N
        0x0000,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0x0000,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0000,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0200,     // 327 0X0147   N
        0x0000,     // 328 0X0148   N
        0x0000,     // 329 0X0149   N
        0x0000,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0x0000,     // 338 0X0152   N
        0x0000,     // 339 0X0153   N
        0x0000,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0000,     // 342 0X0156   N
        0x0200,     // 343 0X0157   N
        0x0000,     // 344 0X0158   N
        0x0000,     // 345 0X0159   N
        0x0000,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0x0000,     // 354 0X0162   N
        0x0000,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x0000,     // 358 0X0166   N
        0x0200,     // 359 0X0167   N
        0x0000,     // 360 0X0168   N
        0x0000,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0x0000,     // 370 0X0172   N
        0x0000,     // 371 0X0173   N
        0x0000,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0000,     // 374 0X0176   N
        0x0200,     // 375 0X0177   N
        0x0000,     // 376 0X0178   N
        0x0000,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0x0000,     // 386 0X0182   N
        0x0000,     // 387 0X0183   N
        0x0000,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0000,     // 390 0X0186   N
        0x0200,     // 391 0X0187   N
        0x0000,     // 392 0X0188   N
        0x0000,     // 393 0X0189   N
        0x0000,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0x0000,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0000,     // 404 0X0194   N
        0x0000,     // 405 0X0195   N
        0x0000,     // 406 0X0196   N
        0x0200,     // 407 0X0197   N
        0x0000,     // 408 0X0198   N
        0x0000,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0x0000,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0000,     // 421 0X01A5   N
        0x0000,     // 422 0X01A6   N
        0x0200,     // 423 0X01A7   N
        0x0000,     // 424 0X01A8   N
        0x0000,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0x0000,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0000,     // 437 0X01B5   N
        0x0000,     // 438 0X01B6   N
        0x0200,     // 439 0X01B7   N
        0x0000,     // 440 0X01B8   N
        0x0000,     // 441 0X01B9   N
        0x0000,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0x0000,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0000,     // 452 0X01C4   N
        0x0000,     // 453 0X01C5   N
        0x0000,     // 454 0X01C6   N
        0x0200,     // 455 0X01C7   N
        0x0000,     // 456 0X01C8   N
        0x0000,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0x0000,     // 466 0X01D2   N
        0x0000,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0000,     // 469 0X01D5   N
        0x0000,     // 470 0X01D6   N
        0x0200,     // 471 0X01D7   N
        0x0000,     // 472 0X01D8   N
        0x0000,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0x0000,     // 482 0X01E2   N
        0x0000,     // 483 0X01E3   N
        0x0000,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0200,     // 487 0X01E7   N
        0x0000,     // 488 0X01E8   N
        0x0000,     // 489 0X01E9   N
        0x0000,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0x0000,     // 498 0X01F2   N
        0x0000,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0000,     // 501 0X01F5   N
        0x0000,     // 502 0X01F6   N
        0x0200,     // 503 0X01F7   N
        0x0000,     // 504 0X01F8   N
        0x0000,     // 505 0X01F9   N
        0x0000,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 3
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   N
        0x0000,     // 258 0X0102   M
        0x0000,     // 259 0X0103   M
        0x0000,     // 260 0X0104   M
        0x0000,     // 261 0X0105   M
        0x0000,     // 262 0X0106   S  
        0x0000,     // 263 0X0107   S
        0x0200,     // 264 0X0108   S
        0x0000,     // 265 0X0109   R/W
        0x0000,     // 266 0X010A   S
        0x0000,     // 267 0X010B   S
        0x0000,     // 268 0X010C   N
        0x0000,     // 269 0X010D   N
        0x0000,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0x0000,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0000,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0000,     // 278 0X0116   N
        0x0000,     // 279 0X0117   N
        0x0200,     // 280 0X0118   N
        0x0000,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0x0000,     // 290 0X0122   N
        0x0000,     // 291 0X0123   N
        0x0000,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x0000,     // 294 0X0126   N
        0x0000,     // 295 0X0127   N
        0x0200,     // 296 0X0128   N
        0x0000,     // 297 0X0129   N
        0x0000,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0x0000,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x0000,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0000,     // 311 0X0137   N
        0x0200,     // 312 0X0138   N
        0x0000,     // 313 0X0139   N
        0x0000,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0x0000,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0000,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0000,     // 327 0X0147   N
        0x0200,     // 328 0X0148   N
        0x0000,     // 329 0X0149   N
        0x0000,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0x0000,     // 338 0X0152   N
        0x0000,     // 339 0X0153   N
        0x0000,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0000,     // 342 0X0156   N
        0x0000,     // 343 0X0157   N
        0x0200,     // 344 0X0158   N
        0x0000,     // 345 0X0159   N
        0x0000,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0x0000,     // 354 0X0162   N
        0x0000,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x0000,     // 358 0X0166   N
        0x0000,     // 359 0X0167   N
        0x0200,     // 360 0X0168   N
        0x0000,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0x0000,     // 370 0X0172   N
        0x0000,     // 371 0X0173   N
        0x0000,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0000,     // 374 0X0176   N
        0x0000,     // 375 0X0177   N
        0x0200,     // 376 0X0178   N
        0x0000,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0x0000,     // 386 0X0182   N
        0x0000,     // 387 0X0183   N
        0x0000,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0000,     // 390 0X0186   N
        0x0000,     // 391 0X0187   N
        0x0200,     // 392 0X0188   N
        0x0000,     // 393 0X0189   N
        0x0000,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0x0000,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0000,     // 404 0X0194   N
        0x0000,     // 405 0X0195   N
        0x0000,     // 406 0X0196   N
        0x0000,     // 407 0X0197   N
        0x0200,     // 408 0X0198   N
        0x0000,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0x0000,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0000,     // 421 0X01A5   N
        0x0000,     // 422 0X01A6   N
        0x0000,     // 423 0X01A7   N
        0x0200,     // 424 0X01A8   N
        0x0000,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0x0000,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0000,     // 437 0X01B5   N
        0x0000,     // 438 0X01B6   N
        0x0000,     // 439 0X01B7   N
        0x0200,     // 440 0X01B8   N
        0x0000,     // 441 0X01B9   N
        0x0000,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0x0000,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0000,     // 452 0X01C4   N
        0x0000,     // 453 0X01C5   N
        0x0000,     // 454 0X01C6   N
        0x0000,     // 455 0X01C7   N
        0x0200,     // 456 0X01C8   N
        0x0000,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0x0000,     // 466 0X01D2   N
        0x0000,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0000,     // 469 0X01D5   N
        0x0000,     // 470 0X01D6   N
        0x0000,     // 471 0X01D7   N
        0x0200,     // 472 0X01D8   N
        0x0000,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0x0000,     // 482 0X01E2   N
        0x0000,     // 483 0X01E3   N
        0x0000,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0000,     // 487 0X01E7   N
        0x0200,     // 488 0X01E8   N
        0x0000,     // 489 0X01E9   N
        0x0000,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0x0000,     // 498 0X01F2   N
        0x0000,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0000,     // 501 0X01F5   N
        0x0000,     // 502 0X01F6   N
        0x0000,     // 503 0X01F7   N
        0x0200,     // 504 0X01F8   N
        0x0000,     // 505 0X01F9   N
        0x0000,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 4
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0x0000,     // 258 0X0102   M
        0x0000,     // 259 0X0103   R/W
        0x0000,     // 260 0X0104   R/W
        0x0000,     // 261 0X0105   S
        0x0000,     // 262 0X0106   S
        0x0000,     // 263 0X0107   S
        0x0000,     // 264 0X0108   S
        0x0200,     // 265 0X0109   S
        0x0000,     // 266 0X010A   R/W
        0x0000,     // 267 0X010B   N
        0x0000,     // 268 0X010C   N
        0x0000,     // 269 0X010D   N
        0x0000,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0x0000,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0000,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0000,     // 278 0X0116   N
        0x0000,     // 279 0X0117   N
        0x0000,     // 280 0X0118   N
        0x0200,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0x0000,     // 290 0X0122   N
        0x0000,     // 291 0X0123   N
        0x0000,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x0000,     // 294 0X0126   N
        0x0000,     // 295 0X0127   N
        0x0000,     // 296 0X0128   N
        0x0200,     // 297 0X0129   N
        0x0000,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0x0000,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x0000,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0000,     // 311 0X0137   N
        0x0000,     // 312 0X0138   N
        0x0200,     // 313 0X0139   N
        0x0000,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0x0000,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0000,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0000,     // 327 0X0147   N
        0x0000,     // 328 0X0148   N
        0x0200,     // 329 0X0149   N
        0x0000,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0x0000,     // 338 0X0152   N
        0x0000,     // 339 0X0153   N
        0x0000,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0000,     // 342 0X0156   N
        0x0000,     // 343 0X0157   N
        0x0000,     // 344 0X0158   N
        0x0200,     // 345 0X0159   N
        0x0000,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0x0000,     // 354 0X0162   N
        0x0000,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x0000,     // 358 0X0166   N
        0x0000,     // 359 0X0167   N
        0x0000,     // 360 0X0168   N
        0x0200,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0x0000,     // 370 0X0172   N
        0x0000,     // 371 0X0173   N
        0x0000,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0000,     // 374 0X0176   N
        0x0000,     // 375 0X0177   N
        0x0000,     // 376 0X0178   N
        0x0200,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0x0000,     // 386 0X0182   N
        0x0000,     // 387 0X0183   N
        0x0000,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0000,     // 390 0X0186   N
        0x0000,     // 391 0X0187   N
        0x0000,     // 392 0X0188   N
        0x0200,     // 393 0X0189   N
        0x0000,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0x0000,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0000,     // 404 0X0194   N
        0x0000,     // 405 0X0195   N
        0x0000,     // 406 0X0196   N
        0x0000,     // 407 0X0197   N
        0x0000,     // 408 0X0198   N
        0x0200,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0x0000,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0000,     // 421 0X01A5   N
        0x0000,     // 422 0X01A6   N
        0x0000,     // 423 0X01A7   N
        0x0000,     // 424 0X01A8   N
        0x0200,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0x0000,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0000,     // 437 0X01B5   N
        0x0000,     // 438 0X01B6   N
        0x0000,     // 439 0X01B7   N
        0x0000,     // 440 0X01B8   N
        0x0200,     // 441 0X01B9   N
        0x0000,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0x0000,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0000,     // 452 0X01C4   N
        0x0000,     // 453 0X01C5   N
        0x0000,     // 454 0X01C6   N
        0x0000,     // 455 0X01C7   N
        0x0000,     // 456 0X01C8   N
        0x0200,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0x0000,     // 466 0X01D2   N
        0x0000,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0000,     // 469 0X01D5   N
        0x0000,     // 470 0X01D6   N
        0x0000,     // 471 0X01D7   N
        0x0000,     // 472 0X01D8   N
        0x0200,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0x0000,     // 482 0X01E2   N
        0x0000,     // 483 0X01E3   N
        0x0000,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0000,     // 487 0X01E7   N
        0x0000,     // 488 0X01E8   N
        0x0200,     // 489 0X01E9   N
        0x0000,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0x0000,     // 498 0X01F2   N
        0x0000,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0000,     // 501 0X01F5   N
        0x0000,     // 502 0X01F6   N
        0x0000,     // 503 0X01F7   N
        0x0000,     // 504 0X01F8   N
        0x0200,     // 505 0X01F9   N
        0x0000,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 5
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0xB37E,     // 258 0X0102   M
        0x0000,     // 259 0X0103   R/W
        0x0000,     // 260 0X0104   R/W
        0x0000,     // 261 0X0105   S
        0x0000,     // 262 0X0106   S
        0x0000,     // 263 0X0107   S
        0x0000,     // 264 0X0108   S
        0x0000,     // 265 0X0109   S
        0x0000,     // 266 0X010A   S
        0x0000,     // 267 0X010B   S
        0x0000,     // 268 0X010C   S
        0x0000,     // 269 0X010D   S
        0x0000,     // 270 0X010E   R/W
        0x0000,     // 271 0X010F   R/W
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0xB37E,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0000,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0000,     // 278 0X0116   N
        0x0000,     // 279 0X0117   N
        0x0000,     // 280 0X0118   N
        0x0000,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0xB37E,     // 290 0X0122   N
        0x0000,     // 291 0X0123   N
        0x0000,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x0000,     // 294 0X0126   N
        0x0000,     // 295 0X0127   N
        0x0000,     // 296 0X0128   N
        0x0000,     // 297 0X0129   N
        0x0000,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0xB37E,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x0000,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0000,     // 311 0X0137   N
        0x0000,     // 312 0X0138   N
        0x0000,     // 313 0X0139   N
        0x0000,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0xB37E,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0000,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0000,     // 327 0X0147   N
        0x0000,     // 328 0X0148   N
        0x0000,     // 329 0X0149   N
        0x0000,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0xB37E,     // 338 0X0152   N
        0x0000,     // 339 0X0153   N
        0x0000,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0000,     // 342 0X0156   N
        0x0000,     // 343 0X0157   N
        0x0000,     // 344 0X0158   N
        0x0000,     // 345 0X0159   N
        0x0000,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0xB37E,     // 354 0X0162   N
        0x0000,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x0000,     // 358 0X0166   N
        0x0000,     // 359 0X0167   N
        0x0000,     // 360 0X0168   N
        0x0000,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0xB37E,     // 370 0X0172   N
        0x0000,     // 371 0X0173   N
        0x0000,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0000,     // 374 0X0176   N
        0x0000,     // 375 0X0177   N
        0x0000,     // 376 0X0178   N
        0x0000,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0xB37E,     // 386 0X0182   N
        0x0000,     // 387 0X0183   N
        0x0000,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0000,     // 390 0X0186   N
        0x0000,     // 391 0X0187   N
        0x0000,     // 392 0X0188   N
        0x0000,     // 393 0X0189   N
        0x0000,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0xB37E,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0000,     // 404 0X0194   N
        0x0000,     // 405 0X0195   N
        0x0000,     // 406 0X0196   N
        0x0000,     // 407 0X0197   N
        0x0000,     // 408 0X0198   N
        0x0000,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0xB37E,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0000,     // 421 0X01A5   N
        0x0000,     // 422 0X01A6   N
        0x0000,     // 423 0X01A7   N
        0x0000,     // 424 0X01A8   N
        0x0000,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0xB37E,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0000,     // 437 0X01B5   N
        0x0000,     // 438 0X01B6   N
        0x0000,     // 439 0X01B7   N
        0x0000,     // 440 0X01B8   N
        0x0000,     // 441 0X01B9   N
        0x0000,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0xB37E,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0000,     // 452 0X01C4   N
        0x0000,     // 453 0X01C5   N
        0x0000,     // 454 0X01C6   N
        0x0000,     // 455 0X01C7   N
        0x0000,     // 456 0X01C8   N
        0x0000,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0xB37E,     // 466 0X01D2   N
        0x0000,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0000,     // 469 0X01D5   N
        0x0000,     // 470 0X01D6   N
        0x0000,     // 471 0X01D7   N
        0x0000,     // 472 0X01D8   N
        0x0000,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0xB37E,     // 482 0X01E2   N
        0x0000,     // 483 0X01E3   N
        0x0000,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0000,     // 487 0X01E7   N
        0x0000,     // 488 0X01E8   N
        0x0000,     // 489 0X01E9   N
        0x0000,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0xB37E,     // 498 0X01F2   N
        0x0000,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0000,     // 501 0X01F5   N
        0x0000,     // 502 0X01F6   N
        0x0000,     // 503 0X01F7   N
        0x0000,     // 504 0X01F8   N
        0x0000,     // 505 0X01F9   N
        0x0000,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 6
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0xFFFF,     // 258 0X0102   M
        0x0000,     // 259 0X0103   S
        0x0000,     // 260 0X0104   S
        0x0000,     // 261 0X0105   S
        0x0000,     // 262 0X0106   S
        0x0000,     // 263 0X0107   S
        0x00C1,     // 264 0X0108   N
        0x00C1,     // 265 0X0109   N
        0x00C1,     // 266 0X010A   N
        0x00C1,     // 267 0X010B   N
        0x00C1,     // 268 0X010C   N
        0x00C1,     // 269 0X010D   N
        0x00C1,     // 270 0X010E   N
        0x00C1,     // 271 0X010F   N
        0x00C1,     // 272 0X0110   N
        0x00C1,     // 273 0X0111   N
        0x00C1,     // 274 0X0112   N
        0x00C1,     // 275 0X0113   N
        0x00C1,     // 276 0X0114   N
        0x00C1,     // 277 0X0115   N
        0x00C1,     // 278 0X0116   N
        0x00C1,     // 279 0X0117   N
        0x00C1,     // 280 0X0118   N
        0x00C1,     // 281 0X0119   N
        0x00C1,     // 282 0X011A   N
        0x00C1,     // 283 0X011B   N
        0x00C1,     // 284 0X011C   N
        0x00C1,     // 285 0X011D   N
        0x00C1,     // 286 0X011E   N
        0x00C1,     // 287 0X011F   N
        0x00C1,     // 288 0X0120   N
        0x00C1,     // 289 0X0121   N
        0x00C1,     // 290 0X0122   N
        0x00C1,     // 291 0X0123   N
        0x00C1,     // 292 0X0124   N
        0x00C1,     // 293 0X0125   N
        0x00C1,     // 294 0X0126   N
        0x00C1,     // 295 0X0127   N
        0x00C1,     // 296 0X0128   N
        0x00C1,     // 297 0X0129   N
        0x00C1,     // 298 0X012A   N
        0x00C1,     // 299 0X012B   N
        0x00C1,     // 300 0X012C   N
        0x00C1,     // 301 0X012D   N
        0x00C1,     // 302 0X012E   N
        0x00C1,     // 303 0X012F   N
        0x00C1,     // 304 0X0130   N
        0x00C1,     // 305 0X0131   N
        0x00C1,     // 306 0X0132   N
        0x00C1,     // 307 0X0133   N
        0x00C1,     // 308 0X0134   N
        0x00C1,     // 309 0X0135   N
        0x00C1,     // 310 0X0136   N
        0x00C1,     // 311 0X0137   N
        0x00C1,     // 312 0X0138   N
        0x00C1,     // 313 0X0139   N
        0x00C1,     // 314 0X013A   N
        0x00C1,     // 315 0X013B   N
        0x00C1,     // 316 0X013C   N
        0x00C1,     // 317 0X013D   N
        0x00C1,     // 318 0X013E   N
        0x00C1,     // 319 0X013F   N
        0x00C1,     // 320 0X0140   N
        0x00C1,     // 321 0X0141   N
        0x00C1,     // 322 0X0142   N
        0x00C1,     // 323 0X0143   N
        0x00C1,     // 324 0X0144   N
        0x00C1,     // 325 0X0145   N
        0x00C1,     // 326 0X0146   N
        0x00C1,     // 327 0X0147   N
        0x00C1,     // 328 0X0148   N
        0x00C1,     // 329 0X0149   N
        0x00C1,     // 330 0X014A   N
        0x00C1,     // 331 0X014B   N
        0x00C1,     // 332 0X014C   N
        0x00C1,     // 333 0X014D   N
        0x00C1,     // 334 0X014E   N
        0x00C1,     // 335 0X014F   N
        0x00C1,     // 336 0X0150   N
        0x00C1,     // 337 0X0151   N
        0x00C1,     // 338 0X0152   N
        0x00C1,     // 339 0X0153   N
        0x00C1,     // 340 0X0154   N
        0x00C1,     // 341 0X0155   N
        0x00C1,     // 342 0X0156   N
        0x00C1,     // 343 0X0157   N
        0x00C1,     // 344 0X0158   N
        0x00C1,     // 345 0X0159   N
        0x00C1,     // 346 0X015A   N
        0x00C1,     // 347 0X015B   N
        0x00C1,     // 348 0X015C   N
        0x00C1,     // 349 0X015D   N
        0x00C1,     // 350 0X015E   N
        0x00C1,     // 351 0X015F   N
        0x00C1,     // 352 0X0160   N
        0x00C1,     // 353 0X0161   N
        0x00C1,     // 354 0X0162   N
        0x00C1,     // 355 0X0163   N
        0x00C1,     // 356 0X0164   N
        0x00C1,     // 357 0X0165   N
        0x00C1,     // 358 0X0166   N
        0x00C1,     // 359 0X0167   N
        0x00C1,     // 360 0X0168   N
        0x00C1,     // 361 0X0169   N
        0x00C1,     // 362 0X016A   N
        0x00C1,     // 363 0X016B   N
        0x00C1,     // 364 0X016C   N
        0x00C1,     // 365 0X016D   N
        0x00C1,     // 366 0X016E   N
        0x00C1,     // 367 0X016F   N
        0x00C1,     // 368 0X0170   N
        0x00C1,     // 369 0X0171   N
        0x00C1,     // 370 0X0172   N
        0x00C1,     // 371 0X0173   N
        0x00C1,     // 372 0X0174   N
        0x00C1,     // 373 0X0175   N
        0x00C1,     // 374 0X0176   N
        0x00C1,     // 375 0X0177   N
        0x00C1,     // 376 0X0178   N
        0x00C1,     // 377 0X0179   N
        0x00C1,     // 378 0X017A   N
        0x00C1,     // 379 0X017B   N
        0x00C1,     // 380 0X017C   N
        0x00C1,     // 381 0X017D   N
        0x00C1,     // 382 0X017E   N
        0x00C1,     // 383 0X017F   N
        0x00C1,     // 384 0X0180   N
        0x00C1,     // 385 0X0181   N
        0x00C1,     // 386 0X0182   N
        0x00C1,     // 387 0X0183   N
        0x00C1,     // 388 0X0184   N
        0x00C1,     // 389 0X0185   N
        0x00C1,     // 390 0X0186   N
        0x00C1,     // 391 0X0187   N
        0x00C1,     // 392 0X0188   N
        0x00C1,     // 393 0X0189   N
        0x00C1,     // 394 0X018A   N
        0x00C1,     // 395 0X018B   N
        0x00C1,     // 396 0X018C   N
        0x00C1,     // 397 0X018D   N
        0x00C1,     // 398 0X018E   N
        0x00C1,     // 399 0X018F   N
        0x00C1,     // 400 0X0190   N
        0x00C1,     // 401 0X0191   N
        0x00C1,     // 402 0X0192   N
        0x00C1,     // 403 0X0193   N
        0x00C1,     // 404 0X0194   N
        0x00C1,     // 405 0X0195   N
        0x00C1,     // 406 0X0196   N
        0x00C1,     // 407 0X0197   N
        0x00C1,     // 408 0X0198   N
        0x00C1,     // 409 0X0199   N
        0x00C1,     // 410 0X019A   N
        0x00C1,     // 411 0X019B   N
        0x00C1,     // 412 0X019C   N
        0x00C1,     // 413 0X019D   N
        0x00C1,     // 414 0X019E   N
        0x00C1,     // 415 0X019F   N
        0x00C1,     // 416 0X01A0   N
        0x00C1,     // 417 0X01A1   N
        0x00C1,     // 418 0X01A2   N
        0x00C1,     // 419 0X01A3   N
        0x00C1,     // 420 0X01A4   N
        0x00C1,     // 421 0X01A5   N
        0x00C1,     // 422 0X01A6   N
        0x00C1,     // 423 0X01A7   N
        0x00C1,     // 424 0X01A8   N
        0x00C1,     // 425 0X01A9   N
        0x00C1,     // 426 0X01AA   N
        0x00C1,     // 427 0X01AB   N
        0x00C1,     // 428 0X01AC   N
        0x00C1,     // 429 0X01AD   N
        0x00C1,     // 430 0X01AE   N
        0x00C1,     // 431 0X01AF   N
        0x00C1,     // 432 0X01B0   N
        0x00C1,     // 433 0X01B1   N
        0x00C1,     // 434 0X01B2   N
        0x00C1,     // 435 0X01B3   N
        0x00C1,     // 436 0X01B4   N
        0x00C1,     // 437 0X01B5   N
        0x00C1,     // 438 0X01B6   N
        0x00C1,     // 439 0X01B7   N
        0x00C1,     // 440 0X01B8   N
        0x00C1,     // 441 0X01B9   N
        0x00C1,     // 442 0X01BA   N
        0x00C1,     // 443 0X01BB   N
        0x00C1,     // 444 0X01BC   N
        0x00C1,     // 445 0X01BD   N
        0x00C1,     // 446 0X01BE   N
        0x00C1,     // 447 0X01BF   N
        0x00C1,     // 448 0X01C0   N
        0x00C1,     // 449 0X01C1   N
        0x00C1,     // 450 0X01C2   N
        0x00C1,     // 451 0X01C3   N
        0x00C1,     // 452 0X01C4   N
        0x00C1,     // 453 0X01C5   N
        0x00C1,     // 454 0X01C6   N
        0x00C1,     // 455 0X01C7   N
        0x00C1,     // 456 0X01C8   N
        0x00C1,     // 457 0X01C9   N
        0x00C1,     // 458 0X01CA   N
        0x00C1,     // 459 0X01CB   N
        0x00C1,     // 460 0X01CC   N
        0x00C1,     // 461 0X01CD   N
        0x00C1,     // 462 0X01CE   N
        0x00C1,     // 463 0X01CF   N
        0x00C1,     // 464 0X01D0   N
        0x00C1,     // 465 0X01D1   N
        0x00C1,     // 466 0X01D2   N
        0x00C1,     // 467 0X01D3   N
        0x00C1,     // 468 0X01D4   N
        0x00C1,     // 469 0X01D5   N
        0x00C1,     // 470 0X01D6   N
        0x00C1,     // 471 0X01D7   N
        0x00C1,     // 472 0X01D8   N
        0x00C1,     // 473 0X01D9   N
        0x00C1,     // 474 0X01DA   N
        0x00C1,     // 475 0X01DB   N
        0x00C1,     // 476 0X01DC   N
        0x00C1,     // 477 0X01DD   N
        0x00C1,     // 478 0X01DE   N
        0x00C1,     // 479 0X01DF   N
        0x00C1,     // 480 0X01E0   N
        0x00C1,     // 481 0X01E1   N
        0x00C1,     // 482 0X01E2   N
        0x00C1,     // 483 0X01E3   N
        0x00C1,     // 484 0X01E4   N
        0x00C1,     // 485 0X01E5   N
        0x00C1,     // 486 0X01E6   N
        0x00C1,     // 487 0X01E7   N
        0x00C1,     // 488 0X01E8   N
        0x00C1,     // 489 0X01E9   N
        0x00C1,     // 490 0X01EA   N
        0x00C1,     // 491 0X01EB   N
        0x00C1,     // 492 0X01EC   N
        0x00C1,     // 493 0X01ED   N
        0x00C1,     // 494 0X01EE   N
        0x00C1,     // 495 0X01EF   N
        0x00C1,     // 496 0X01F0   N
        0x00C1,     // 497 0X01F1   N
        0x00C1,     // 498 0X01F2   N
        0x00C1,     // 499 0X01F3   N
        0x00C1,     // 500 0X01F4   N
        0x00C1,     // 501 0X01F5   N
        0x00C1,     // 502 0X01F6   N
        0x00C1,     // 503 0X01F7   N
        0x00C1,     // 504 0X01F8   N
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    },
    {               // Page 7
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0xFFFE,     // 258 0X0102   S
        0x0001,     // 259 0X0103   S
        0x0000,     // 260 0X0104   R/W
        0x0000,     // 261 0X0105   R/W
        0x0000,     // 262 0X0106   R/W
        0x0000,     // 263 0X0107   R/W
        0x0000,     // 264 0X0108   R/W
        0x0000,     // 265 0X0109   S
        0x0001,     // 266 0X010A   S
        0x0000,     // 267 0X010B   S
        0x0000,     // 268 0X010C   R/W
        0x0000,     // 269 0X010D   R/W
        0x0800,     // 270 0X010E   R/W
        0x00C1,     // 271 0X010F   N
        0x00C1,     // 272 0X0110   N
        0x00C1,     // 273 0X0111   N
        0x00C1,     // 274 0X0112   N
        0x00C1,     // 275 0X0113   N
        0x00C1,     // 276 0X0114   N
        0x00C1,     // 277 0X0115   N
        0x00C1,     // 278 0X0116   N
        0x00C1,     // 279 0X0117   N
        0x00C1,     // 280 0X0118   N
        0x00C1,     // 281 0X0119   N
        0x00C1,     // 282 0X011A   N
        0x00C1,     // 283 0X011B   N
        0x00C1,     // 284 0X011C   N
        0x00C1,     // 285 0X011D   N
        0x00C1,     // 286 0X011E   N
        0x00C1,     // 287 0X011F   N
        0x00C1,     // 288 0X0120   N
        0x00C1,     // 289 0X0121   N
        0x00C1,     // 290 0X0122   N
        0x00C1,     // 291 0X0123   N
        0x00C1,     // 292 0X0124   N
        0x00C1,     // 293 0X0125   N
        0x00C1,     // 294 0X0126   N
        0x00C1,     // 295 0X0127   N
        0x00C1,     // 296 0X0128   N
        0x00C1,     // 297 0X0129   N
        0x00C1,     // 298 0X012A   N
        0x00C1,     // 299 0X012B   N
        0x00C1,     // 300 0X012C   N
        0x00C1,     // 301 0X012D   N
        0x00C1,     // 302 0X012E   N
        0x00C1,     // 303 0X012F   N
        0x00C1,     // 304 0X0130   N
        0x00C1,     // 305 0X0131   N
        0x00C1,     // 306 0X0132   N
        0x00C1,     // 307 0X0133   N
        0x00C1,     // 308 0X0134   N
        0x00C1,     // 309 0X0135   N
        0x00C1,     // 310 0X0136   N
        0x00C1,     // 311 0X0137   N
        0x00C1,     // 312 0X0138   N
        0x00C1,     // 313 0X0139   N
        0x00C1,     // 314 0X013A   N
        0x00C1,     // 315 0X013B   N
        0x00C1,     // 316 0X013C   N
        0x00C1,     // 317 0X013D   N
        0x00C1,     // 318 0X013E   N
        0x00C1,     // 319 0X013F   N
        0x00C1,     // 320 0X0140   N
        0x00C1,     // 321 0X0141   N
        0x00C1,     // 322 0X0142   N
        0x00C1,     // 323 0X0143   N
        0x00C1,     // 324 0X0144   N
        0x00C1,     // 325 0X0145   N
        0x00C1,     // 326 0X0146   N
        0x00C1,     // 327 0X0147   N
        0x00C1,     // 328 0X0148   N
        0x00C1,     // 329 0X0149   N
        0x00C1,     // 330 0X014A   N
        0x00C1,     // 331 0X014B   N
        0x00C1,     // 332 0X014C   N
        0x00C1,     // 333 0X014D   N
        0x00C1,     // 334 0X014E   N
        0x00C1,     // 335 0X014F   N
        0x00C1,     // 336 0X0150   N
        0x00C1,     // 337 0X0151   N
        0x00C1,     // 338 0X0152   N
        0x00C1,     // 339 0X0153   N
        0x00C1,     // 340 0X0154   N
        0x00C1,     // 341 0X0155   N
        0x00C1,     // 342 0X0156   N
        0x00C1,     // 343 0X0157   N
        0x00C1,     // 344 0X0158   N
        0x00C1,     // 345 0X0159   N
        0x00C1,     // 346 0X015A   N
        0x00C1,     // 347 0X015B   N
        0x00C1,     // 348 0X015C   N
        0x00C1,     // 349 0X015D   N
        0x00C1,     // 350 0X015E   N
        0x00C1,     // 351 0X015F   N
        0x00C1,     // 352 0X0160   N
        0x00C1,     // 353 0X0161   N
        0x00C1,     // 354 0X0162   N
        0x00C1,     // 355 0X0163   N
        0x00C1,     // 356 0X0164   N
        0x00C1,     // 357 0X0165   N
        0x00C1,     // 358 0X0166   N
        0x00C1,     // 359 0X0167   N
        0x00C1,     // 360 0X0168   N
        0x00C1,     // 361 0X0169   N
        0x00C1,     // 362 0X016A   N
        0x00C1,     // 363 0X016B   N
        0x00C1,     // 364 0X016C   N
        0x00C1,     // 365 0X016D   N
        0x00C1,     // 366 0X016E   N
        0x00C1,     // 367 0X016F   N
        0x00C1,     // 368 0X0170   N
        0x00C1,     // 369 0X0171   N
        0x00C1,     // 370 0X0172   N
        0x00C1,     // 371 0X0173   N
        0x00C1,     // 372 0X0174   N
        0x00C1,     // 373 0X0175   N
        0x00C1,     // 374 0X0176   N
        0x00C1,     // 375 0X0177   N
        0x00C1,     // 376 0X0178   N
        0x00C1,     // 377 0X0179   N
        0x00C1,     // 378 0X017A   N
        0x00C1,     // 379 0X017B   N
        0x00C1,     // 380 0X017C   N
        0x00C1,     // 381 0X017D   N
        0x00C1,     // 382 0X017E   N
        0x00C1,     // 383 0X017F   N
        0x00C1,     // 384 0X0180   N
        0x00C1,     // 385 0X0181   N
        0x00C1,     // 386 0X0182   N
        0x00C1,     // 387 0X0183   N
        0x00C1,     // 388 0X0184   N
        0x00C1,     // 389 0X0185   N
        0x00C1,     // 390 0X0186   N
        0x00C1,     // 391 0X0187   N
        0x00C1,     // 392 0X0188   N
        0x00C1,     // 393 0X0189   N
        0x00C1,     // 394 0X018A   N
        0x00C1,     // 395 0X018B   N
        0x00C1,     // 396 0X018C   N
        0x00C1,     // 397 0X018D   N
        0x00C1,     // 398 0X018E   N
        0x00C1,     // 399 0X018F   N
        0x00C1,     // 400 0X0190   N
        0x00C1,     // 401 0X0191   N
        0x00C1,     // 402 0X0192   N
        0x00C1,     // 403 0X0193   N
        0x00C1,     // 404 0X0194   N
        0x00C1,     // 405 0X0195   N
        0x00C1,     // 406 0X0196   N
        0x00C1,     // 407 0X0197   N
        0x00C1,     // 408 0X0198   N
        0x00C1,     // 409 0X0199   N
        0x00C1,     // 410 0X019A   N
        0x00C1,     // 411 0X019B   N
        0x00C1,     // 412 0X019C   N
        0x00C1,     // 413 0X019D   N
        0x00C1,     // 414 0X019E   N
        0x00C1,     // 415 0X019F   N
        0x00C1,     // 416 0X01A0   N
        0x00C1,     // 417 0X01A1   N
        0x00C1,     // 418 0X01A2   N
        0x00C1,     // 419 0X01A3   N
        0x00C1,     // 420 0X01A4   N
        0x00C1,     // 421 0X01A5   N
        0x00C1,     // 422 0X01A6   N
        0x00C1,     // 423 0X01A7   N
        0x00C1,     // 424 0X01A8   N
        0x00C1,     // 425 0X01A9   N
        0x00C1,     // 426 0X01AA   N
        0x00C1,     // 427 0X01AB   N
        0x00C1,     // 428 0X01AC   N
        0x00C1,     // 429 0X01AD   N
        0x00C1,     // 430 0X01AE   N
        0x00C1,     // 431 0X01AF   N
        0x00C1,     // 432 0X01B0   N
        0x00C1,     // 433 0X01B1   N
        0x00C1,     // 434 0X01B2   N
        0x00C1,     // 435 0X01B3   N
        0x00C1,     // 436 0X01B4   N
        0x00C1,     // 437 0X01B5   N
        0x00C1,     // 438 0X01B6   N
        0x00C1,     // 439 0X01B7   N
        0x00C1,     // 440 0X01B8   N
        0x00C1,     // 441 0X01B9   N
        0x00C1,     // 442 0X01BA   N
        0x00C1,     // 443 0X01BB   N
        0x00C1,     // 444 0X01BC   N
        0x00C1,     // 445 0X01BD   N
        0x00C1,     // 446 0X01BE   N
        0x00C1,     // 447 0X01BF   N
        0x00C1,     // 448 0X01C0   N
        0x00C1,     // 449 0X01C1   N
        0x00C1,     // 450 0X01C2   N
        0x00C1,     // 451 0X01C3   N
        0x00C1,     // 452 0X01C4   N
        0x00C1,     // 453 0X01C5   N
        0x00C1,     // 454 0X01C6   N
        0x00C1,     // 455 0X01C7   N
        0x00C1,     // 456 0X01C8   N
        0x00C1,     // 457 0X01C9   N
        0x00C1,     // 458 0X01CA   N
        0x00C1,     // 459 0X01CB   N
        0x00C1,     // 460 0X01CC   N
        0x00C1,     // 461 0X01CD   N
        0x00C1,     // 462 0X01CE   N
        0x00C1,     // 463 0X01CF   N
        0x00C1,     // 464 0X01D0   N
        0x00C1,     // 465 0X01D1   N
        0x00C1,     // 466 0X01D2   N
        0x00C1,     // 467 0X01D3   N
        0x00C1,     // 468 0X01D4   N
        0x00C1,     // 469 0X01D5   N
        0x00C1,     // 470 0X01D6   N
        0x00C1,     // 471 0X01D7   N
        0x00C1,     // 472 0X01D8   N
        0x00C1,     // 473 0X01D9   N
        0x00C1,     // 474 0X01DA   N
        0x00C1,     // 475 0X01DB   N
        0x00C1,     // 476 0X01DC   N
        0x00C1,     // 477 0X01DD   N
        0x00C1,     // 478 0X01DE   N
        0x00C1,     // 479 0X01DF   N
        0x00C1,     // 480 0X01E0   N
        0x00C1,     // 481 0X01E1   N
        0x00C1,     // 482 0X01E2   N
        0x00C1,     // 483 0X01E3   N
        0x00C1,     // 484 0X01E4   N
        0x00C1,     // 485 0X01E5   N
        0x00C1,     // 486 0X01E6   N
        0x00C1,     // 487 0X01E7   N
        0x00C1,     // 488 0X01E8   N
        0x00C1,     // 489 0X01E9   N
        0x00C1,     // 490 0X01EA   N
        0x00C1,     // 491 0X01EB   N
        0x00C1,     // 492 0X01EC   N
        0x00C1,     // 493 0X01ED   N
        0x00C1,     // 494 0X01EE   N
        0x00C1,     // 495 0X01EF   N
        0x00C1,     // 496 0X01F0   N
        0x00C1,     // 497 0X01F1   N
        0x00C1,     // 498 0X01F2   N
        0x00C1,     // 499 0X01F3   N
        0x00C1,     // 500 0X01F4   N
        0x00C1,     // 501 0X01F5   N
        0x00C1,     // 502 0X01F6   N
        0x00C1,     // 503 0X01F7   N
        0x00C1,     // 504 0X01F8   N
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    },
    {               // Page 8
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0x0000,     // 258 0X0102   R/W
        0x0000,     // 259 0X0103   R/W
        0x0000,     // 260 0X0104   R/W
        0x0000,     // 261 0X0105   R/W
        0x0000,     // 262 0X0106   R/W
        0x0000,     // 263 0X0107   R/W
        0x0080,     // 264 0X0108   S
        0x0007,     // 265 0X0109   S
        0x0100,     // 266 0X010A   S
        0x0000,     // 267 0X010B   N
        0x0000,     // 268 0X010C   N
        0x0000,     // 269 0X010D   N
        0x0000,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0000,     // 273 0X0111   N
        0x0000,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0000,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0000,     // 278 0X0116   N
        0x0000,     // 279 0X0117   N
        0x0080,     // 280 0X0118   N
        0x0007,     // 281 0X0119   N
        0x0100,     // 282 0X011A   N
        0x0000,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0000,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x0000,     // 288 0X0120   N
        0x0000,     // 289 0X0121   N
        0x0000,     // 290 0X0122   N
        0x0000,     // 291 0X0123   N
        0x0000,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x0000,     // 294 0X0126   N
        0x0000,     // 295 0X0127   N
        0x0080,     // 296 0X0128   N
        0x0007,     // 297 0X0129   N
        0x0100,     // 298 0X012A   N
        0x0000,     // 299 0X012B   N
        0x0000,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0000,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x0000,     // 305 0X0131   N
        0x0000,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x0000,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0000,     // 311 0X0137   N
        0x0080,     // 312 0X0138   N
        0x0007,     // 313 0X0139   N
        0x0100,     // 314 0X013A   N
        0x0000,     // 315 0X013B   N
        0x0000,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0000,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0x0000,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0000,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0000,     // 327 0X0147   N
        0x0080,     // 328 0X0148   N
        0x0007,     // 329 0X0149   N
        0x0100,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0000,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0000,     // 336 0X0150   N
        0x0000,     // 337 0X0151   N
        0x0000,     // 338 0X0152   N
        0x0000,     // 339 0X0153   N
        0x0000,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0000,     // 342 0X0156   N
        0x0000,     // 343 0X0157   N
        0x0080,     // 344 0X0158   N
        0x0007,     // 345 0X0159   N
        0x0100,     // 346 0X015A   N
        0x0000,     // 347 0X015B   N
        0x0000,     // 348 0X015C   N
        0x0000,     // 349 0X015D   N
        0x0000,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x0000,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0x0000,     // 354 0X0162   N
        0x0000,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x0000,     // 358 0X0166   N
        0x0000,     // 359 0X0167   N
        0x0080,     // 360 0X0168   N
        0x0007,     // 361 0X0169   N
        0x0100,     // 362 0X016A   N
        0x0000,     // 363 0X016B   N
        0x0000,     // 364 0X016C   N
        0x0000,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x0000,     // 368 0X0170   N
        0x0000,     // 369 0X0171   N
        0x0000,     // 370 0X0172   N
        0x0000,     // 371 0X0173   N
        0x0000,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0000,     // 374 0X0176   N
        0x0000,     // 375 0X0177   N
        0x0080,     // 376 0X0178   N
        0x0007,     // 377 0X0179   N
        0x0100,     // 378 0X017A   N
        0x0000,     // 379 0X017B   N
        0x0000,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x0000,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0000,     // 385 0X0181   N
        0x0000,     // 386 0X0182   N
        0x0000,     // 387 0X0183   N
        0x0000,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0000,     // 390 0X0186   N
        0x0000,     // 391 0X0187   N
        0x0080,     // 392 0X0188   N
        0x0007,     // 393 0X0189   N
        0x0100,     // 394 0X018A   N
        0x0000,     // 395 0X018B   N
        0x0000,     // 396 0X018C   N
        0x0000,     // 397 0X018D   N
        0x0000,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0000,     // 401 0X0191   N
        0x0000,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0000,     // 404 0X0194   N
        0x0000,     // 405 0X0195   N
        0x0000,     // 406 0X0196   N
        0x0000,     // 407 0X0197   N
        0x0080,     // 408 0X0198   N
        0x0007,     // 409 0X0199   N
        0x0100,     // 410 0X019A   N
        0x0000,     // 411 0X019B   N
        0x0000,     // 412 0X019C   N
        0x0000,     // 413 0X019D   N
        0x0000,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   N
        0x0000,     // 417 0X01A1   N
        0x0000,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0000,     // 421 0X01A5   N
        0x0000,     // 422 0X01A6   N
        0x0000,     // 423 0X01A7   N
        0x0080,     // 424 0X01A8   N
        0x0007,     // 425 0X01A9   N
        0x0100,     // 426 0X01AA   N
        0x0000,     // 427 0X01AB   N
        0x0000,     // 428 0X01AC   N
        0x0000,     // 429 0X01AD   N
        0x0000,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x0000,     // 433 0X01B1   N
        0x0000,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0000,     // 437 0X01B5   N
        0x0000,     // 438 0X01B6   N
        0x0000,     // 439 0X01B7   N
        0x0080,     // 440 0X01B8   N
        0x0007,     // 441 0X01B9   N
        0x0100,     // 442 0X01BA   N
        0x0000,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x0000,     // 445 0X01BD   N
        0x0000,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   N
        0x0000,     // 449 0X01C1   N
        0x0000,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0000,     // 452 0X01C4   N
        0x0000,     // 453 0X01C5   N
        0x0000,     // 454 0X01C6   N
        0x0000,     // 455 0X01C7   N
        0x0080,     // 456 0X01C8   N
        0x0007,     // 457 0X01C9   N
        0x0100,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x0000,     // 461 0X01CD   N
        0x0000,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   N
        0x0000,     // 465 0X01D1   N
        0x0000,     // 466 0X01D2   N
        0x0000,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0000,     // 469 0X01D5   N
        0x0000,     // 470 0X01D6   N
        0x0000,     // 471 0X01D7   N
        0x0080,     // 472 0X01D8   N
        0x0007,     // 473 0X01D9   N
        0x0100,     // 474 0X01DA   N
        0x0000,     // 475 0X01DB   N
        0x0000,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0000,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   N
        0x0000,     // 481 0X01E1   N
        0x0000,     // 482 0X01E2   N
        0x0000,     // 483 0X01E3   N
        0x0000,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0000,     // 487 0X01E7   N
        0x0080,     // 488 0X01E8   N
        0x0007,     // 489 0X01E9   N
        0x0100,     // 490 0X01EA   N
        0x0000,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x0000,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   N
        0x0000,     // 497 0X01F1   N
        0x0000,     // 498 0X01F2   N
        0x0000,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0000,     // 501 0X01F5   N
        0x0000,     // 502 0X01F6   N
        0x0000,     // 503 0X01F7   N
        0x0080,     // 504 0X01F8   N
        0x0007,     // 505 0X01F9   N
        0x0100,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x0000,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0000,     // 511 0X01FF   N
    },
    {               // Page 9
        0x065F,     // 256 0X0100   M
        0x0395,     // 257 0X0101   M
        0x05E1,     // 258 0X0102   M
        0x043E,     // 259 0X0103   M
        0x0337,     // 260 0X0104   M
        0x0324,     // 261 0X0105   M
        0x050F,     // 262 0X0106   M
        0x0000,     // 263 0X0107   N
        0x065F,     // 264 0X0108   N
        0x0395,     // 265 0X0109   N
        0x05E1,     // 266 0X010A   N
        0x043E,     // 267 0X010B   N
        0x0337,     // 268 0X010C   N
        0x0324,     // 269 0X010D   N
        0x050F,     // 270 0X010E   N
        0x0000,     // 271 0X010F   N
        0x0660,     // 272 0X0110   M
        0x0396,     // 273 0X0111   M
        0x05E2,     // 274 0X0112   M
        0x043C,     // 275 0X0113   M
        0x0338,     // 276 0X0114   M
        0x0323,     // 277 0X0115   M
        0x0511,     // 278 0X0116   M
        0x0000,     // 279 0X0117   N
        0x0660,     // 280 0X0118   N
        0x0396,     // 281 0X0119   N
        0x05E2,     // 282 0X011A   N
        0x043C,     // 283 0X011B   N
        0x0338,     // 284 0X011C   N
        0x0323,     // 285 0X011D   N
        0x0511,     // 286 0X011E   N
        0x0000,     // 287 0X011F   N
        0x065F,     // 288 0X0120   M
        0x0396,     // 289 0X0121   M
        0x05E1,     // 290 0X0122   M
        0x043E,     // 291 0X0123   M
        0x0339,     // 292 0X0124   M
        0x0320,     // 293 0X0125   M
        0x0510,     // 294 0X0126   M
        0x0000,     // 295 0X0127   N
        0x065F,     // 296 0X0128   N
        0x0396,     // 297 0X0129   N
        0x05E1,     // 298 0X012A   N
        0x043E,     // 299 0X012B   N
        0x0339,     // 300 0X012C   N
        0x0320,     // 301 0X012D   N
        0x0510,     // 302 0X012E   N
        0x0000,     // 303 0X012F   N
        0x065E,     // 304 0X0130   M
        0x0394,     // 305 0X0131   M
        0x05DE,     // 306 0X0132   M
        0x043C,     // 307 0X0133   M
        0x0338,     // 308 0X0134   M
        0x0321,     // 309 0X0135   M
        0x050F,     // 310 0X0136   M
        0x0000,     // 311 0X0137   N
        0x065E,     // 312 0X0138   N
        0x0394,     // 313 0X0139   N
        0x05DE,     // 314 0X013A   N
        0x043C,     // 315 0X013B   N
        0x0338,     // 316 0X013C   N
        0x0321,     // 317 0X013D   N
        0x050F,     // 318 0X013E   N
        0x0000,     // 319 0X013F   N
        0x0661,     // 320 0X0140   M
        0x0397,     // 321 0X0141   M
        0x05E1,     // 322 0X0142   M
        0x043C,     // 323 0X0143   M
        0x0337,     // 324 0X0144   M
        0x0322,     // 325 0X0145   M
        0x050F,     // 326 0X0146   M
        0x0000,     // 327 0X0147   N
        0x0661,     // 328 0X0148   N
        0x0397,     // 329 0X0149   N
        0x05E1,     // 330 0X014A   N
        0x043C,     // 331 0X014B   N
        0x0337,     // 332 0X014C   N
        0x0322,     // 333 0X014D   N
        0x050F,     // 334 0X014E   N
        0x0000,     // 335 0X014F   N
        0x0660,     // 336 0X0150   M
        0x0395,     // 337 0X0151   M
        0x05E1,     // 338 0X0152   M
        0x043C,     // 339 0X0153   M
        0x0336,     // 340 0X0154   M
        0x0323,     // 341 0X0155   M
        0x050F,     // 342 0X0156   M
        0x0000,     // 343 0X0157   N
        0x0660,     // 344 0X0158   N
        0x0395,     // 345 0X0159   N
        0x05E1,     // 346 0X015A   N
        0x043C,     // 347 0X015B   N
        0x0336,     // 348 0X015C   N
        0x0323,     // 349 0X015D   N
        0x050F,     // 350 0X015E   N
        0x0000,     // 351 0X015F   N
        0x065F,     // 352 0X0160   M
        0x0395,     // 353 0X0161   M
        0x05E0,     // 354 0X0162   M
        0x043C,     // 355 0X0163   M
        0x0337,     // 356 0X0164   M
        0x0327,     // 357 0X0165   M
        0x0510,     // 358 0X0166   M
        0x0000,     // 359 0X0167   N
        0x065F,     // 360 0X0168   N
        0x0395,     // 361 0X0169   N
        0x05E0,     // 362 0X016A   N
        0x043C,     // 363 0X016B   N
        0x0337,     // 364 0X016C   N
        0x0327,     // 365 0X016D   N
        0x0510,     // 366 0X016E   N
        0x0000,     // 367 0X016F   N
        0x065F,     // 368 0X0170   M
        0x0397,     // 369 0X0171   M
        0x05E1,     // 370 0X0172   M	
        0x043C,     // 371 0X0173   M
        0x0338,     // 372 0X0174   M
        0x0324,     // 373 0X0175   M
        0x050F,     // 374 0X0176   M
        0x0000,     // 375 0X0177   N
        0x065F,     // 376 0X0178   N
        0x0397,     // 377 0X0179   N
        0x05E1,     // 378 0X017A   N
        0x043C,     // 379 0X017B   N
        0x0338,     // 380 0X017C   N
        0x0324,     // 381 0X017D   N
        0x050F,     // 382 0X017E   N
        0x0000,     // 383 0X017F   N
        0x065E,     // 384 0X0180   M
        0x0396,     // 385 0X0181   M
        0x05DD,     // 386 0X0182   M
        0x043C,     // 387 0X0183   M
        0x033A,     // 388 0X0184   M
        0x0325,     // 389 0X0185   M
        0x050F,     // 390 0X0186   M
        0x0000,     // 391 0X0187   N
        0x065E,     // 392 0X0188   N
        0x0396,     // 393 0X0189   N
        0x05DD,     // 394 0X018A   N
        0x043C,     // 395 0X018B   N
        0x033A,     // 396 0X018C   N
        0x0325,     // 397 0X018D   N
        0x050F,     // 398 0X018E   N
        0x0000,     // 399 0X018F   N
        0x0660,     // 400 0X0190   M
        0x0396,     // 401 0X0191   M
        0x05DD,     // 402 0X0192   M
        0x043E,     // 403 0X0193   M
        0x0337,     // 404 0X0194   M
        0x0327,     // 405 0X0195   M
        0x0510,     // 406 0X0196   M
        0x0000,     // 407 0X0197   N
        0x0660,     // 408 0X0198   N
        0x0396,     // 409 0X0199   N
        0x05DD,     // 410 0X019A   N
        0x043E,     // 411 0X019B   N
        0x0337,     // 412 0X019C   N
        0x0327,     // 413 0X019D   N
        0x0510,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x065F,     // 416 0X01A0   M
        0x0396,     // 417 0X01A1   M
        0x05DE,     // 418 0X01A2   M
        0x043C,     // 419 0X01A3   M
        0x0337,     // 420 0X01A4   M
        0x0323,     // 421 0X01A5   M
        0x0511,     // 422 0X01A6   M
        0x0000,     // 423 0X01A7   N
        0x065F,     // 424 0X01A8   N
        0x0396,     // 425 0X01A9   N
        0x05DE,     // 426 0X01AA   N
        0x043C,     // 427 0X01AB   N
        0x0337,     // 428 0X01AC   N
        0x0323,     // 429 0X01AD   N
        0x0511,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0661,     // 432 0X01B0   M
        0x0397,     // 433 0X01B1   M
        0x05E0,     // 434 0X01B2   M
        0x043E,     // 435 0X01B3   M
        0x0338,     // 436 0X01B4   M
        0x0326,     // 437 0X01B5   M
        0x0510,     // 438 0X01B6   M
        0x0000,     // 439 0X01B7   N
        0x0661,     // 440 0X01B8   N
        0x0397,     // 441 0X01B9   N
        0x05E0,     // 442 0X01BA   N
        0x043E,     // 443 0X01BB   N
        0x0338,     // 444 0X01BC   N
        0x0326,     // 445 0X01BD   N
        0x0510,     // 446 0X01BE   N
        0x0000,     // 447 0X01BF   N
        0x0660,     // 448 0X01C0   M
        0x0397,     // 449 0X01C1   M
        0x05E0,     // 450 0X01C2   M
        0x043E,     // 451 0X01C3   M
        0x0334,     // 452 0X01C4   M
        0x0322,     // 453 0X01C5   M
        0x0511,     // 454 0X01C6   M
        0x0000,     // 455 0X01C7   N
        0x0660,     // 456 0X01C8   N
        0x0397,     // 457 0X01C9   N
        0x05E0,     // 458 0X01CA   N
        0x043E,     // 459 0X01CB   N
        0x0334,     // 460 0X01CC   N
        0x0322,     // 461 0X01CD   N
        0x0511,     // 462 0X01CE   N
        0x0000,     // 463 0X01CF   N
        0x065D,     // 464 0X01D0   M
        0x0396,     // 465 0X01D1   M
        0x05E1,     // 466 0X01D2   M
        0x043C,     // 467 0X01D3   M
        0x0338,     // 468 0X01D4   M
        0x0322,     // 469 0X01D5   M
        0x0510,     // 470 0X01D6   M
        0x0000,     // 471 0X01D7   N
        0x065D,     // 472 0X01D8   N
        0x0396,     // 473 0X01D9   N
        0x05E1,     // 474 0X01DA   N
        0x043C,     // 475 0X01DB   N
        0x0338,     // 476 0X01DC   N
        0x0322,     // 477 0X01DD   N
        0x0510,     // 478 0X01DE   N
        0x0000,     // 479 0X01DF   N
        0x0660,     // 480 0X01E0   M
        0x0397,     // 481 0X01E1   M
        0x05DB,     // 482 0X01E2   M
        0x043C,     // 483 0X01E3   M
        0x0337,     // 484 0X01E4   M
        0x0323,     // 485 0X01E5   M
        0x050F,     // 486 0X01E6   M
        0x0000,     // 487 0X01E7   N
        0x0660,     // 488 0X01E8   N
        0x0397,     // 489 0X01E9   N
        0x05DB,     // 490 0X01EA   N
        0x043C,     // 491 0X01EB   N	
        0x0337,     // 492 0X01EC   N
        0x0323,     // 493 0X01ED   N
        0x050F,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x065F,     // 496 0X01F0   M
        0x0395,     // 497 0X01F1   M
        0x05DD,     // 498 0X01F2   M
        0x043F,     // 499 0X01F3   M
        0x0337,     // 500 0X01F4   M
        0x0323,     // 501 0X01F5   M
        0x0510,     // 502 0X01F6   M
        0x0000,     // 503 0X01F7   N
        0x0000,     // 504 0X01F8   R/W
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    },
    {               // Page 10
        0x0000,     // 256 0X0100   M
        0x0000,     // 257 0X0101   M
        0x0000,     // 258 0X0102   M
        0x0000,     // 259 0X0103   M
        0x0000,     // 260 0X0104   M
        0x0000,     // 261 0X0105   M
        0x0000,     // 262 0X0106   M
        0x0000,     // 263 0X0107   M
        0x0003,     // 264 0X0108   M
        0x0000,     // 265 0X0109   M
        0x0003,     // 266 0X010A   M
        0x0000,     // 267 0X010B   M
        0x0003,     // 268 0X010C   M
        0x0000,     // 269 0X010D   M
        0x0000,     // 270 0X010E   M
        0x0000,     // 271 0X010F   M
        0x0000,     // 272 0X0110   M
        0x0000,     // 273 0X0111   M
        0x0000,     // 274 0X0112   M
        0x0000,     // 275 0X0113   M
        0x0000,     // 276 0X0114   M
        0x0000,     // 277 0X0115   M
        0x0000,     // 278 0X0116   M
        0x0000,     // 279 0X0117   M
        0x0003,     // 280 0X0118   M
        0x0000,     // 281 0X0119   M
        0x0003,     // 282 0X011A   M
        0x0000,     // 283 0X011B   M
        0x0003,     // 284 0X011C   M
        0x0000,     // 285 0X011D   M
        0x0000,     // 286 0X011E   M
        0x0000,     // 287 0X011F   M
        0x0000,     // 288 0X0120   M
        0x0000,     // 289 0X0121   M
        0x0000,     // 290 0X0122   M
        0x0000,     // 291 0X0123   M
        0x0000,     // 292 0X0124   M
        0x0000,     // 293 0X0125   M
        0x0000,     // 294 0X0126   M
        0x0000,     // 295 0X0127   M
        0x0003,     // 296 0X0128   M
        0x0000,     // 297 0X0129   M
        0x0003,     // 298 0X012A   M
        0x0000,     // 299 0X012B   M
        0x0003,     // 300 0X012C   M
        0x0000,     // 301 0X012D   M
        0x0000,     // 302 0X012E   M
        0x0000,     // 303 0X012F   M
        0x0000,     // 304 0X0130   M
        0x0000,     // 305 0X0131   M
        0x0000,     // 306 0X0132   M
        0x0000,     // 307 0X0133   M
        0x0000,     // 308 0X0134   M
        0x0000,     // 309 0X0135   M
        0x0000,     // 310 0X0136   M
        0x0000,     // 311 0X0137   M
        0x0003,     // 312 0X0138   M
        0x0000,     // 313 0X0139   M
        0x0003,     // 314 0X013A   M
        0x0000,     // 315 0X013B   M
        0x0003,     // 316 0X013C   M
        0x0000,     // 317 0X013D   M
        0x0000,     // 318 0X013E   M
        0x0000,     // 319 0X013F   M
        0x0000,     // 320 0X0140   M
        0x0000,     // 321 0X0141   M
        0x0000,     // 322 0X0142   M
        0x0000,     // 323 0X0143   M
        0x0000,     // 324 0X0144   M
        0x0000,     // 325 0X0145   M
        0x0000,     // 326 0X0146   M
        0x0000,     // 327 0X0147   M
        0x0003,     // 328 0X0148   M
        0x0000,     // 329 0X0149   M
        0x0003,     // 330 0X014A   M
        0x0000,     // 331 0X014B   M
        0x0003,     // 332 0X014C   M
        0x0000,     // 333 0X014D   M
        0x0000,     // 334 0X014E   M
        0x0000,     // 335 0X014F   M
        0x0000,     // 336 0X0150   M
        0x0000,     // 337 0X0151   M
        0x0000,     // 338 0X0152   M
        0x0000,     // 339 0X0153   M
        0x0000,     // 340 0X0154   M
        0x0000,     // 341 0X0155   M
        0x0000,     // 342 0X0156   M
        0x0000,     // 343 0X0157   M
        0x0003,     // 344 0X0158   M
        0x0000,     // 345 0X0159   M
        0x0003,     // 346 0X015A   M
        0x0000,     // 347 0X015B   M
        0x0003,     // 348 0X015C   M
        0x0000,     // 349 0X015D   M
        0x0000,     // 350 0X015E   M
        0x0000,     // 351 0X015F   M
        0x0000,     // 352 0X0160   M
        0x0000,     // 353 0X0161   M
        0x0000,     // 354 0X0162   M
        0x0000,     // 355 0X0163   M
        0x0000,     // 356 0X0164   M
        0x0000,     // 357 0X0165   M
        0x0000,     // 358 0X0166   M
        0x0000,     // 359 0X0167   M
        0x0003,     // 360 0X0168   M
        0x0000,     // 361 0X0169   M
        0x0003,     // 362 0X016A   M
        0x0000,     // 363 0X016B   M
        0x0003,     // 364 0X016C   M
        0x0000,     // 365 0X016D   M
        0x0000,     // 366 0X016E   M
        0x0000,     // 367 0X016F   M
        0x0000,     // 368 0X0170   M
        0x0000,     // 369 0X0171   M
        0x0000,     // 370 0X0172   M
        0x0000,     // 371 0X0173   M
        0x0000,     // 372 0X0174   M
        0x0000,     // 373 0X0175   M
        0x0000,     // 374 0X0176   M
        0x0000,     // 375 0X0177   M
        0x0003,     // 376 0X0178   M
        0x0000,     // 377 0X0179   M
        0x0003,     // 378 0X017A   M
        0x0000,     // 379 0X017B   M
        0x0003,     // 380 0X017C   M
        0x0000,     // 381 0X017D   M
        0x0000,     // 382 0X017E   M
        0x0000,     // 383 0X017F   M
        0x0000,     // 384 0X0180   M
        0x0000,     // 385 0X0181   M
        0x0000,     // 386 0X0182   M
        0x0000,     // 387 0X0183   M
        0x0000,     // 388 0X0184   M
        0x0000,     // 389 0X0185   M
        0x0000,     // 390 0X0186   M
        0x0000,     // 391 0X0187   M
        0x0003,     // 392 0X0188   M
        0x0000,     // 393 0X0189   M
        0x0003,     // 394 0X018A   M
        0x0000,     // 395 0X018B   M
        0x0003,     // 396 0X018C   M
        0x0000,     // 397 0X018D   M
        0x0000,     // 398 0X018E   M
        0x0000,     // 399 0X018F   M
        0x0000,     // 400 0X0190   M
        0x0000,     // 401 0X0191   M
        0x0000,     // 402 0X0192   M
        0x0000,     // 403 0X0193   M
        0x0000,     // 404 0X0194   M
        0x0000,     // 405 0X0195   M
        0x0000,     // 406 0X0196   M
        0x0000,     // 407 0X0197   M
        0x0003,     // 408 0X0198   M
        0x0000,     // 409 0X0199   M
        0x0003,     // 410 0X019A   M
        0x0000,     // 411 0X019B   M
        0x0003,     // 412 0X019C   M
        0x0000,     // 413 0X019D   M
        0x0000,     // 414 0X019E   M
        0x0000,     // 415 0X019F   M
        0x0000,     // 416 0X01A0   M
        0x0000,     // 417 0X01A1   M
        0x0000,     // 418 0X01A2   M
        0x0000,     // 419 0X01A3   M
        0x0000,     // 420 0X01A4   M
        0x0000,     // 421 0X01A5   M
        0x0000,     // 422 0X01A6   M
        0x0000,     // 423 0X01A7   M
        0x0003,     // 424 0X01A8   M
        0x0000,     // 425 0X01A9   M
        0x0003,     // 426 0X01AA   M
        0x0000,     // 427 0X01AB   M
        0x0003,     // 428 0X01AC   M
        0x0000,     // 429 0X01AD   M
        0x0000,     // 430 0X01AE   M
        0x0000,     // 431 0X01AF   M
        0x0000,     // 432 0X01B0   M
        0x0000,     // 433 0X01B1   M
        0x0000,     // 434 0X01B2   M
        0x0000,     // 435 0X01B3   M
        0x0000,     // 436 0X01B4   M
        0x0000,     // 437 0X01B5   M
        0x0000,     // 438 0X01B6   M
        0x0000,     // 439 0X01B7   M
        0x0003,     // 440 0X01B8   M
        0x0000,     // 441 0X01B9   M
        0x0003,     // 442 0X01BA   M
        0x0000,     // 443 0X01BB   M
        0x0003,     // 444 0X01BC   M
        0x0000,     // 445 0X01BD   M
        0x0000,     // 446 0X01BE   M
        0x0000,     // 447 0X01BF   M
        0x0000,     // 448 0X01C0   M
        0x0000,     // 449 0X01C1   M
        0x0000,     // 450 0X01C2   M
        0x0000,     // 451 0X01C3   M
        0x0000,     // 452 0X01C4   M
        0x0000,     // 453 0X01C5   M
        0x0000,     // 454 0X01C6   M
        0x0000,     // 455 0X01C7   M
        0x0003,     // 456 0X01C8   M
        0x0000,     // 457 0X01C9   M
        0x0003,     // 458 0X01CA   M
        0x0000,     // 459 0X01CB   M
        0x0003,     // 460 0X01CC   M
        0x0000,     // 461 0X01CD   M
        0x0000,     // 462 0X01CE   M
        0x0000,     // 463 0X01CF   M
        0x0000,     // 464 0X01D0   M
        0x0000,     // 465 0X01D1   M
        0x0000,     // 466 0X01D2   M
        0x0000,     // 467 0X01D3   M
        0x0000,     // 468 0X01D4   M
        0x0000,     // 469 0X01D5   M
        0x0000,     // 470 0X01D6   M
        0x0000,     // 471 0X01D7   M
        0x0003,     // 472 0X01D8   M
        0x0000,     // 473 0X01D9   M
        0x0003,     // 474 0X01DA   M
        0x0000,     // 475 0X01DB   M
        0x0003,     // 476 0X01DC   M
        0x0000,     // 477 0X01DD   M
        0x0000,     // 478 0X01DE   M
        0x0000,     // 479 0X01DF   M
        0x0000,     // 480 0X01E0   M
        0x0000,     // 481 0X01E1   M
        0x0000,     // 482 0X01E2   M
        0x0000,     // 483 0X01E3   M
        0x0000,     // 484 0X01E4   M
        0x0000,     // 485 0X01E5   M
        0x0000,     // 486 0X01E6   M
        0x0000,     // 487 0X01E7   M
        0x0003,     // 488 0X01E8   M
        0x0000,     // 489 0X01E9   M
        0x0003,     // 490 0X01EA   M
        0x0000,     // 491 0X01EB   M
        0x0003,     // 492 0X01EC   M
        0x0000,     // 493 0X01ED   M
        0x0000,     // 494 0X01EE   M
        0x0000,     // 495 0X01EF   M
        0x0000,     // 496 0X01F0   M
        0x0000,     // 497 0X01F1   M
        0x0000,     // 498 0X01F2   M
        0x0000,     // 499 0X01F3   M
        0x0000,     // 500 0X01F4   M
        0x0000,     // 501 0X01F5   M
        0x0000,     // 502 0X01F6   M
        0x0000,     // 503 0X01F7   M
        0x0003,     // 504 0X01F8   M
        0x0000,     // 505 0X01F9   M
        0x0003,     // 506 0X01FA   M
        0x0000,     // 507 0X01FB   M
        0x0003,     // 508 0X01FC   M
        0x0000,     // 509 0X01FD   M
        0x0000,     // 510 0X01FE   M
        0x0000,     // 511 0X01FF   M
    },
    {               // Page 11
        0x0000,     // 256 0X0100   R/W
        0x0000,     // 257 0X0101   R/W
        0x0000,     // 258 0X0102   R/W
        0x0000,     // 259 0X0103   R/W
        0x0000,     // 260 0X0104   R/W
        0xFFFF,     // 261 0X0105   N
        0xFFFF,     // 262 0X0106   N
        0xFFFF,     // 263 0X0107   N
        0xFFFF,     // 264 0X0108   N
        0xFFFF,     // 265 0X0109   N
        0xFFFF,     // 266 0X010A   N
        0xFFFF,     // 267 0X010B   N
        0xFFFF,     // 268 0X010C   N
        0xFFFF,     // 269 0X010D   N
        0xFFFF,     // 270 0X010E   N
        0xFFFF,     // 271 0X010F   N
        0x0000,     // 272 0X0110   R/W
        0x0000,     // 273 0X0111   R/W
        0x0000,     // 274 0X0112   R/W
        0x0000,     // 275 0X0113   R/W
        0x0000,     // 276 0X0114   R/W
        0xFFFF,     // 277 0X0115   N
        0xFFFF,     // 278 0X0116   N
        0xFFFF,     // 279 0X0117   N
        0xFFFF,     // 280 0X0118   N
        0xFFFF,     // 281 0X0119   N
        0xFFFF,     // 282 0X011A   N
        0xFFFF,     // 283 0X011B   N
        0xFFFF,     // 284 0X011C   N
        0xFFFF,     // 285 0X011D   N
        0xFFFF,     // 286 0X011E   N
        0xFFFF,     // 287 0X011F   N
        0x0000,     // 288 0X0120   R/W
        0x0000,     // 289 0X0121   R/W
        0x0000,     // 290 0X0122   R/W
        0x0000,     // 291 0X0123   R/W
        0x0000,     // 292 0X0124   R/W
        0xFFFF,     // 293 0X0125   N
        0xFFFF,     // 294 0X0126   N
        0xFFFF,     // 295 0X0127   N
        0xFFFF,     // 296 0X0128   N
        0xFFFF,     // 297 0X0129   N
        0xFFFF,     // 298 0X012A   N
        0xFFFF,     // 299 0X012B   N
        0xFFFF,     // 300 0X012C   N
        0xFFFF,     // 301 0X012D   N
        0xFFFF,     // 302 0X012E   N
        0xFFFF,     // 303 0X012F   N
        0x0000,     // 304 0X0130   R/W
        0x0000,     // 305 0X0131   R/W
        0x0000,     // 306 0X0132   R/W
        0x0000,     // 307 0X0133   R/W
        0x0000,     // 308 0X0134   R/W
        0xFFFF,     // 309 0X0135   N
        0xFFFF,     // 310 0X0136   N
        0xFFFF,     // 311 0X0137   N
        0xFFFF,     // 312 0X0138   N
        0xFFFF,     // 313 0X0139   N
        0xFFFF,     // 314 0X013A   N
        0xFFFF,     // 315 0X013B   N
        0xFFFF,     // 316 0X013C   N
        0xFFFF,     // 317 0X013D   N
        0xFFFF,     // 318 0X013E   N
        0xFFFF,     // 319 0X013F   N
        0x0000,     // 320 0X0140   R/W
        0x0000,     // 321 0X0141   R/W
        0x0000,     // 322 0X0142   R/W
        0x0000,     // 323 0X0143   R/W
        0x0000,     // 324 0X0144   R/W
        0xFFFF,     // 325 0X0145   N
        0xFFFF,     // 326 0X0146   N
        0xFFFF,     // 327 0X0147   N
        0xFFFF,     // 328 0X0148   N
        0xFFFF,     // 329 0X0149   N
        0xFFFF,     // 330 0X014A   N
        0xFFFF,     // 331 0X014B   N
        0xFFFF,     // 332 0X014C   N
        0xFFFF,     // 333 0X014D   N
        0xFFFF,     // 334 0X014E   N
        0xFFFF,     // 335 0X014F   N
        0x0000,     // 336 0X0150   R/W
        0x0000,     // 337 0X0151   R/W
        0x0000,     // 338 0X0152   R/W
        0x0000,     // 339 0X0153   R/W
        0x0000,     // 340 0X0154   R/W
        0xFFFF,     // 341 0X0155   N
        0xFFFF,     // 342 0X0156   N
        0xFFFF,     // 343 0X0157   N
        0xFFFF,     // 344 0X0158   N
        0xFFFF,     // 345 0X0159   N
        0xFFFF,     // 346 0X015A   N
        0xFFFF,     // 347 0X015B   N
        0xFFFF,     // 348 0X015C   N
        0xFFFF,     // 349 0X015D   N
        0xFFFF,     // 350 0X015E   N
        0xFFFF,     // 351 0X015F   N
        0x0000,     // 352 0X0160   R/W
        0x0000,     // 353 0X0161   R/W
        0x0000,     // 354 0X0162   R/W
        0x0000,     // 355 0X0163   R/W
        0x0000,     // 356 0X0164   R/W
        0xFFFF,     // 357 0X0165   N
        0xFFFF,     // 358 0X0166   N
        0xFFFF,     // 359 0X0167   N
        0xFFFF,     // 360 0X0168   N
        0xFFFF,     // 361 0X0169   N
        0xFFFF,     // 362 0X016A   N
        0xFFFF,     // 363 0X016B   N
        0xFFFF,     // 364 0X016C   N
        0xFFFF,     // 365 0X016D   N
        0xFFFF,     // 366 0X016E   N
        0xFFFF,     // 367 0X016F   N
        0x0000,     // 368 0X0170   R/W
        0x0000,     // 369 0X0171   R/W
        0x0000,     // 370 0X0172   R/W
        0x0000,     // 371 0X0173   R/W
        0x0000,     // 372 0X0174   R/W
        0xFFFF,     // 373 0X0175   N
        0xFFFF,     // 374 0X0176   N
        0xFFFF,     // 375 0X0177   N
        0xFFFF,     // 376 0X0178   N
        0xFFFF,     // 377 0X0179   N
        0xFFFF,     // 378 0X017A   N
        0xFFFF,     // 379 0X017B   N
        0xFFFF,     // 380 0X017C   N
        0xFFFF,     // 381 0X017D   N
        0xFFFF,     // 382 0X017E   N
        0xFFFF,     // 383 0X017F   N
        0x0000,     // 384 0X0180   R/W
        0x0000,     // 385 0X0181   R/W
        0x0000,     // 386 0X0182   R/W
        0x0000,     // 387 0X0183   R/W
        0x0000,     // 388 0X0184   R/W
        0xFFFF,     // 389 0X0185   N
        0xFFFF,     // 390 0X0186   N
        0xFFFF,     // 391 0X0187   N
        0xFFFF,     // 392 0X0188   N
        0xFFFF,     // 393 0X0189   N
        0xFFFF,     // 394 0X018A   N
        0xFFFF,     // 395 0X018B   N
        0xFFFF,     // 396 0X018C   N
        0xFFFF,     // 397 0X018D   N
        0xFFFF,     // 398 0X018E   N
        0xFFFF,     // 399 0X018F   N
        0x0000,     // 400 0X0190   R/W
        0x0000,     // 401 0X0191   R/W
        0x0000,     // 402 0X0192   R/W
        0x0000,     // 403 0X0193   R/W
        0x0000,     // 404 0X0194   R/W
        0xFFFF,     // 405 0X0195   N
        0xFFFF,     // 406 0X0196   N
        0xFFFF,     // 407 0X0197   N
        0xFFFF,     // 408 0X0198   N
        0xFFFF,     // 409 0X0199   N
        0xFFFF,     // 410 0X019A   N
        0xFFFF,     // 411 0X019B   N
        0xFFFF,     // 412 0X019C   N
        0xFFFF,     // 413 0X019D   N
        0xFFFF,     // 414 0X019E   N
        0xFFFF,     // 415 0X019F   N
        0x0000,     // 416 0X01A0   R/W
        0x0000,     // 417 0X01A1   R/W
        0x0000,     // 418 0X01A2   R/W
        0x0000,     // 419 0X01A3   R/W
        0x0000,     // 420 0X01A4   R/W
        0xFFFF,     // 421 0X01A5   N
        0xFFFF,     // 422 0X01A6   N
        0xFFFF,     // 423 0X01A7   N
        0xFFFF,     // 424 0X01A8   N
        0xFFFF,     // 425 0X01A9   N
        0xFFFF,     // 426 0X01AA   N
        0xFFFF,     // 427 0X01AB   N
        0xFFFF,     // 428 0X01AC   N
        0xFFFF,     // 429 0X01AD   N
        0xFFFF,     // 430 0X01AE   N
        0xFFFF,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   R/W
        0x0000,     // 433 0X01B1   R/W
        0x0000,     // 434 0X01B2   R/W
        0x0000,     // 435 0X01B3   R/W
        0x0000,     // 436 0X01B4   R/W
        0xFFFF,     // 437 0X01B5   N
        0xFFFF,     // 438 0X01B6   N
        0xFFFF,     // 439 0X01B7   N
        0xFFFF,     // 440 0X01B8   N
        0xFFFF,     // 441 0X01B9   N
        0xFFFF,     // 442 0X01BA   N
        0xFFFF,     // 443 0X01BB   N
        0xFFFF,     // 444 0X01BC   N
        0xFFFF,     // 445 0X01BD   N
        0xFFFF,     // 446 0X01BE   N
        0xFFFF,     // 447 0X01BF   N
        0x0000,     // 448 0X01C0   R/W
        0x0000,     // 449 0X01C1   R/W
        0x0000,     // 450 0X01C2   R/W
        0x0000,     // 451 0X01C3   R/W
        0x0000,     // 452 0X01C4   R/W
        0xFFFF,     // 453 0X01C5   N
        0xFFFF,     // 454 0X01C6   N
        0xFFFF,     // 455 0X01C7   N
        0xFFFF,     // 456 0X01C8   N
        0xFFFF,     // 457 0X01C9   N
        0xFFFF,     // 458 0X01CA   N
        0xFFFF,     // 459 0X01CB   N
        0xFFFF,     // 460 0X01CC   N
        0xFFFF,     // 461 0X01CD   N
        0xFFFF,     // 462 0X01CE   N
        0xFFFF,     // 463 0X01CF   N
        0x0000,     // 464 0X01D0   R/W
        0x0000,     // 465 0X01D1   R/W
        0x0000,     // 466 0X01D2   R/W
        0x0000,     // 467 0X01D3   R/W
        0x0000,     // 468 0X01D4   R/W
        0xFFFF,     // 469 0X01D5   N
        0xFFFF,     // 470 0X01D6   N
        0xFFFF,     // 471 0X01D7   N
        0xFFFF,     // 472 0X01D8   N
        0xFFFF,     // 473 0X01D9   N
        0xFFFF,     // 474 0X01DA   N
        0xFFFF,     // 475 0X01DB   N
        0xFFFF,     // 476 0X01DC   N
        0xFFFF,     // 477 0X01DD   N
        0xFFFF,     // 478 0X01DE   N
        0xFFFF,     // 479 0X01DF   N
        0x0000,     // 480 0X01E0   R/W
        0x0000,     // 481 0X01E1   R/W
        0x0000,     // 482 0X01E2   R/W
        0x0000,     // 483 0X01E3   R/W
        0x0000,     // 484 0X01E4   R/W
        0xFFFF,     // 485 0X01E5   N
        0xFFFF,     // 486 0X01E6   N
        0xFFFF,     // 487 0X01E7   N
        0xFFFF,     // 488 0X01E8   N
        0xFFFF,     // 489 0X01E9   N
        0xFFFF,     // 490 0X01EA   N
        0xFFFF,     // 491 0X01EB   N
        0xFFFF,     // 492 0X01EC   N
        0xFFFF,     // 493 0X01ED   N
        0xFFFF,     // 494 0X01EE   N
        0xFFFF,     // 495 0X01EF   N
        0x0000,     // 496 0X01F0   R/W
        0x0000,     // 497 0X01F1   R/W
        0x0000,     // 498 0X01F2   R/W
        0x0000,     // 499 0X01F3   R/W
        0x0000,     // 500 0X01F4   R/W
        0xFFFF,     // 501 0X01F5   N
        0xFFFF,     // 502 0X01F6   N
        0xFFFF,     // 503 0X01F7   N
        0xFFFF,     // 504 0X01F8   N
        0xFFFF,     // 505 0X01F9   N
        0xFFFF,     // 506 0X01FA   N
        0xFFFF,     // 507 0X01FB   N
        0xFFFF,     // 508 0X01FC   N
        0xFFFF,     // 509 0X01FD   N
        0xFFFF,     // 510 0X01FE   N
        0xFFFF,     // 511 0X01FF   N
    },
    {               // Page 12
        0x00E6,     // 256 0X0100   N
        0x0800,     // 257 0X0101   N
        0x0800,     // 258 0X0102   N
        0x00E0,     // 259 0X0103   N
        0x0880,     // 260 0X0104   N
        0x00A0,     // 261 0X0105   N
        0x0080,     // 262 0X0106   N
        0x0000,     // 263 0X0107   N
        0x0800,     // 264 0X0108   N
        0x00E0,     // 265 0X0109   N
        0x0880,     // 266 0X010A   N
        0x0000,     // 267 0X010B   N
        0x0800,     // 268 0X010C   N
        0x0880,     // 269 0X010D   N
        0x0002,     // 270 0X010E   N
        0x0880,     // 271 0X010F   N
        0x0000,     // 272 0X0110   N
        0x0800,     // 273 0X0111   N
        0x00E6,     // 274 0X0112   N
        0x0000,     // 275 0X0113   N
        0x0086,     // 276 0X0114   N
        0x0000,     // 277 0X0115   N
        0x0002,     // 278 0X0116   N
        0x0000,     // 279 0X0117   N
        0x00E4,     // 280 0X0118   N
        0x0000,     // 281 0X0119   N
        0x0000,     // 282 0X011A   N
        0x08E0,     // 283 0X011B   N
        0x0000,     // 284 0X011C   N
        0x0000,     // 285 0X011D   N
        0x0080,     // 286 0X011E   N
        0x0880,     // 287 0X011F   N
        0x0086,     // 288 0X0120   N
        0x00E6,     // 289 0X0121   N
        0x00E6,     // 290 0X0122   N
        0x0006,     // 291 0X0123   N
        0x00E0,     // 292 0X0124   N
        0x0000,     // 293 0X0125   N
        0x00A0,     // 294 0X0126   N
        0x0000,     // 295 0X0127   N
        0x0880,     // 296 0X0128   N
        0x0800,     // 297 0X0129   N
        0x00E6,     // 298 0X012A   N
        0x00A6,     // 299 0X012B   N
        0x00E2,     // 300 0X012C   N
        0x0000,     // 301 0X012D   N
        0x0800,     // 302 0X012E   N
        0x0002,     // 303 0X012F   N
        0x0000,     // 304 0X0130   N
        0x00E6,     // 305 0X0131   N
        0x0000,     // 306 0X0132   N
        0x0000,     // 307 0X0133   N
        0x00E6,     // 308 0X0134   N
        0x0000,     // 309 0X0135   N
        0x0000,     // 310 0X0136   N
        0x0800,     // 311 0X0137   N
        0x0800,     // 312 0X0138   N
        0x0880,     // 313 0X0139   N
        0x0800,     // 314 0X013A   N
        0x08A0,     // 315 0X013B   N
        0x00E6,     // 316 0X013C   N
        0x0000,     // 317 0X013D   N
        0x0080,     // 318 0X013E   N
        0x00E6,     // 319 0X013F   N
        0x0000,     // 320 0X0140   N
        0x0000,     // 321 0X0141   N
        0x0880,     // 322 0X0142   N
        0x0000,     // 323 0X0143   N
        0x0080,     // 324 0X0144   N
        0x0000,     // 325 0X0145   N
        0x0000,     // 326 0X0146   N
        0x0080,     // 327 0X0147   N
        0x0000,     // 328 0X0148   N
        0x0800,     // 329 0X0149   N
        0x0080,     // 330 0X014A   N
        0x0000,     // 331 0X014B   N
        0x0000,     // 332 0X014C   N
        0x0000,     // 333 0X014D   N
        0x0880,     // 334 0X014E   N
        0x0800,     // 335 0X014F   N
        0x0080,     // 336 0X0150   N
        0x00E6,     // 337 0X0151   N
        0x0000,     // 338 0X0152   N
        0x0800,     // 339 0X0153   N
        0x00E6,     // 340 0X0154   N
        0x0000,     // 341 0X0155   N
        0x0006,     // 342 0X0156   N
        0x00E6,     // 343 0X0157   N
        0x0000,     // 344 0X0158   N
        0x0800,     // 345 0X0159   N
        0x0880,     // 346 0X015A   N
        0x0880,     // 347 0X015B   N
        0x0800,     // 348 0X015C   N
        0x0026,     // 349 0X015D   N
        0x0800,     // 350 0X015E   N
        0x0066,     // 351 0X015F   N
        0x0880,     // 352 0X0160   N
        0x0000,     // 353 0X0161   N
        0x0080,     // 354 0X0162   N
        0x00E6,     // 355 0X0163   N
        0x0000,     // 356 0X0164   N
        0x0000,     // 357 0X0165   N
        0x00E6,     // 358 0X0166   N
        0x0800,     // 359 0X0167   N
        0x0006,     // 360 0X0168   N
        0x00A2,     // 361 0X0169   N
        0x0000,     // 362 0X016A   N
        0x0080,     // 363 0X016B   N
        0x0880,     // 364 0X016C   N
        0x0800,     // 365 0X016D   N
        0x0000,     // 366 0X016E   N
        0x0880,     // 367 0X016F   N
        0x0800,     // 368 0X0170   N
        0x0080,     // 369 0X0171   N
        0x0000,     // 370 0X0172   N
        0x0022,     // 371 0X0173   N
        0x0080,     // 372 0X0174   N
        0x0000,     // 373 0X0175   N
        0x0880,     // 374 0X0176   N
        0x0000,     // 375 0X0177   N
        0x00E0,     // 376 0X0178   N
        0x0000,     // 377 0X0179   N
        0x0000,     // 378 0X017A   N
        0x08C0,     // 379 0X017B   N
        0x0880,     // 380 0X017C   N
        0x0000,     // 381 0X017D   N
        0x00E6,     // 382 0X017E   N
        0x0880,     // 383 0X017F   N
        0x0000,     // 384 0X0180   N
        0x0880,     // 385 0X0181   N
        0x00E2,     // 386 0X0182   N
        0x0800,     // 387 0X0183   N
        0x0880,     // 388 0X0184   N
        0x0000,     // 389 0X0185   N
        0x0800,     // 390 0X0186   N
        0x0880,     // 391 0X0187   N
        0x0000,     // 392 0X0188   N
        0x0000,     // 393 0X0189   N
        0x08A0,     // 394 0X018A   N
        0x00E6,     // 395 0X018B   N
        0x00A0,     // 396 0X018C   N
        0x0880,     // 397 0X018D   N
        0x0800,     // 398 0X018E   N
        0x0002,     // 399 0X018F   N
        0x0000,     // 400 0X0190   N
        0x0800,     // 401 0X0191   N
        0x0800,     // 402 0X0192   N
        0x0000,     // 403 0X0193   N
        0x0086,     // 404 0X0194   N
        0x0006,     // 405 0X0195   N
        0x08E0,     // 406 0X0196   N
        0x0800,     // 407 0X0197   N
        0x0800,     // 408 0X0198   N
        0x0000,     // 409 0X0199   N
        0x0000,     // 410 0X019A   N
        0x0800,     // 411 0X019B   N
        0x08E0,     // 412 0X019C   N
        0x0800,     // 413 0X019D   N
        0x0800,     // 414 0X019E   N
        0x0000,     // 415 0X019F   N
        0x0880,     // 416 0X01A0   N
        0x00A0,     // 417 0X01A1   N
        0x0000,     // 418 0X01A2   N
        0x0000,     // 419 0X01A3   N
        0x0000,     // 420 0X01A4   N
        0x0880,     // 421 0X01A5   N
        0x0800,     // 422 0X01A6   N
        0x00A6,     // 423 0X01A7   N
        0x08A0,     // 424 0X01A8   N
        0x00E6,     // 425 0X01A9   N
        0x0000,     // 426 0X01AA   N
        0x08E0,     // 427 0X01AB   N
        0x00A2,     // 428 0X01AC   N
        0x00E6,     // 429 0X01AD   N
        0x00E6,     // 430 0X01AE   N
        0x0000,     // 431 0X01AF   N
        0x0000,     // 432 0X01B0   N
        0x00A6,     // 433 0X01B1   N
        0x00A2,     // 434 0X01B2   N
        0x0000,     // 435 0X01B3   N
        0x0000,     // 436 0X01B4   N
        0x0880,     // 437 0X01B5   N
        0x0800,     // 438 0X01B6   N
        0x00A0,     // 439 0X01B7   N
        0x0880,     // 440 0X01B8   N
        0x0000,     // 441 0X01B9   N
        0x0800,     // 442 0X01BA   N
        0x00A6,     // 443 0X01BB   N
        0x0000,     // 444 0X01BC   N
        0x00E6,     // 445 0X01BD   N
        0x0800,     // 446 0X01BE   N
        0x0800,     // 447 0X01BF   N
        0x0080,     // 448 0X01C0   N
        0x00E6,     // 449 0X01C1   N
        0x0000,     // 450 0X01C2   N
        0x0000,     // 451 0X01C3   N
        0x0880,     // 452 0X01C4   N
        0x00A2,     // 453 0X01C5   N
        0x00E6,     // 454 0X01C6   N
        0x00E6,     // 455 0X01C7   N
        0x00E2,     // 456 0X01C8   N
        0x0800,     // 457 0X01C9   N
        0x0000,     // 458 0X01CA   N
        0x0000,     // 459 0X01CB   N
        0x0000,     // 460 0X01CC   N
        0x00E6,     // 461 0X01CD   N
        0x00A0,     // 462 0X01CE   N
        0x0800,     // 463 0X01CF   N
        0x00A6,     // 464 0X01D0   N
        0x0002,     // 465 0X01D1   N
        0x0000,     // 466 0X01D2   N
        0x0800,     // 467 0X01D3   N
        0x0000,     // 468 0X01D4   N
        0x0880,     // 469 0X01D5   N
        0x0880,     // 470 0X01D6   N
        0x0800,     // 471 0X01D7   N
        0x0800,     // 472 0X01D8   N
        0x0000,     // 473 0X01D9   N
        0x0000,     // 474 0X01DA   N
        0x0066,     // 475 0X01DB   N
        0x00A6,     // 476 0X01DC   N
        0x0000,     // 477 0X01DD   N
        0x0080,     // 478 0X01DE   N
        0x00E6,     // 479 0X01DF   N
        0x00E2,     // 480 0X01E0   N
        0x00A0,     // 481 0X01E1   N
        0x0000,     // 482 0X01E2   N
        0x0002,     // 483 0X01E3   N
        0x0880,     // 484 0X01E4   N
        0x0000,     // 485 0X01E5   N
        0x0000,     // 486 0X01E6   N
        0x0080,     // 487 0X01E7   N
        0x0000,     // 488 0X01E8   N
        0x0800,     // 489 0X01E9   N
        0x0080,     // 490 0X01EA   N
        0x00E6,     // 491 0X01EB   N
        0x0000,     // 492 0X01EC   N
        0x0000,     // 493 0X01ED   N
        0x08E0,     // 494 0X01EE   N
        0x0000,     // 495 0X01EF   N
        0x0800,     // 496 0X01F0   N
        0x00A6,     // 497 0X01F1   N
        0x0000,     // 498 0X01F2   N
        0x0800,     // 499 0X01F3   N
        0x0000,     // 500 0X01F4   N
        0x0002,     // 501 0X01F5   N
        0x00E6,     // 502 0X01F6   N
        0x0800,     // 503 0X01F7   N
        0x0002,     // 504 0X01F8   N
        0x00A0,     // 505 0X01F9   N
        0x00E6,     // 506 0X01FA   N
        0x0000,     // 507 0X01FB   N
        0x00A6,     // 508 0X01FC   N
        0x0000,     // 509 0X01FD   N
        0x0000,     // 510 0X01FE   N
        0x0800,     // 511 0X01FF   N
    },
    {               // Page 13
        0x00C1,     // 256 0X0100   N
        0x00C1,     // 257 0X0101   N
        0x00C1,     // 258 0X0102   N
        0x00C1,     // 259 0X0103   N
        0x00C1,     // 260 0X0104   N
        0x00C1,     // 261 0X0105   N
        0x00C1,     // 262 0X0106   N
        0x00C1,     // 263 0X0107   N
        0x00C1,     // 264 0X0108   N
        0x00C1,     // 265 0X0109   N
        0x00C1,     // 266 0X010A   N
        0x00C1,     // 267 0X010B   N
        0x00C1,     // 268 0X010C   N
        0x00C1,     // 269 0X010D   N
        0x00C1,     // 270 0X010E   N
        0x00C1,     // 271 0X010F   N
        0x00C1,     // 272 0X0110   N
        0x00C1,     // 273 0X0111   N
        0x00C1,     // 274 0X0112   N
        0x00C1,     // 275 0X0113   N
        0x00C1,     // 276 0X0114   N
        0x00C1,     // 277 0X0115   N
        0x00C1,     // 278 0X0116   N
        0x00C1,     // 279 0X0117   N
        0x00C1,     // 280 0X0118   N
        0x00C1,     // 281 0X0119   N
        0x00C1,     // 282 0X011A   N
        0x00C1,     // 283 0X011B   N
        0x00C1,     // 284 0X011C   N
        0x00C1,     // 285 0X011D   N
        0x00C1,     // 286 0X011E   N
        0x00C1,     // 287 0X011F   N
        0x00C1,     // 288 0X0120   N
        0x00C1,     // 289 0X0121   N
        0x00C1,     // 290 0X0122   N
        0x00C1,     // 291 0X0123   N
        0x00C1,     // 292 0X0124   N
        0x00C1,     // 293 0X0125   N
        0x00C1,     // 294 0X0126   N
        0x00C1,     // 295 0X0127   N
        0x00C1,     // 296 0X0128   N
        0x00C1,     // 297 0X0129   N
        0x00C1,     // 298 0X012A   N
        0x00C1,     // 299 0X012B   N
        0x00C1,     // 300 0X012C   N
        0x00C1,     // 301 0X012D   N
        0x00C1,     // 302 0X012E   N
        0x00C1,     // 303 0X012F   N
        0x00C1,     // 304 0X0130   N
        0x00C1,     // 305 0X0131   N
        0x00C1,     // 306 0X0132   N
        0x00C1,     // 307 0X0133   N
        0x00C1,     // 308 0X0134   N
        0x00C1,     // 309 0X0135   N
        0x00C1,     // 310 0X0136   N
        0x00C1,     // 311 0X0137   N
        0x00C1,     // 312 0X0138   N
        0x00C1,     // 313 0X0139   N
        0x00C1,     // 314 0X013A   N
        0x00C1,     // 315 0X013B   N
        0x00C1,     // 316 0X013C   N
        0x00C1,     // 317 0X013D   N
        0x00C1,     // 318 0X013E   N
        0x00C1,     // 319 0X013F   N
        0x00C1,     // 320 0X0140   N
        0x00C1,     // 321 0X0141   N
        0x00C1,     // 322 0X0142   N
        0x00C1,     // 323 0X0143   N
        0x00C1,     // 324 0X0144   N
        0x00C1,     // 325 0X0145   N
        0x00C1,     // 326 0X0146   N
        0x00C1,     // 327 0X0147   N
        0x00C1,     // 328 0X0148   N
        0x00C1,     // 329 0X0149   N
        0x00C1,     // 330 0X014A   N
        0x00C1,     // 331 0X014B   N
        0x00C1,     // 332 0X014C   N
        0x00C1,     // 333 0X014D   N
        0x00C1,     // 334 0X014E   N
        0x00C1,     // 335 0X014F   N
        0x00C1,     // 336 0X0150   N
        0x00C1,     // 337 0X0151   N
        0x00C1,     // 338 0X0152   N
        0x00C1,     // 339 0X0153   N
        0x00C1,     // 340 0X0154   N
        0x00C1,     // 341 0X0155   N
        0x00C1,     // 342 0X0156   N
        0x00C1,     // 343 0X0157   N
        0x00C1,     // 344 0X0158   N
        0x00C1,     // 345 0X0159   N
        0x00C1,     // 346 0X015A   N
        0x00C1,     // 347 0X015B   N
        0x00C1,     // 348 0X015C   N
        0x00C1,     // 349 0X015D   N
        0x00C1,     // 350 0X015E   N
        0x00C1,     // 351 0X015F   N
        0x00C1,     // 352 0X0160   N
        0x00C1,     // 353 0X0161   N
        0x00C1,     // 354 0X0162   N
        0x00C1,     // 355 0X0163   N
        0x00C1,     // 356 0X0164   N
        0x00C1,     // 357 0X0165   N
        0x00C1,     // 358 0X0166   N
        0x00C1,     // 359 0X0167   N
        0x00C1,     // 360 0X0168   N
        0x00C1,     // 361 0X0169   N
        0x00C1,     // 362 0X016A   N
        0x00C1,     // 363 0X016B   N
        0x00C1,     // 364 0X016C   N
        0x00C1,     // 365 0X016D   N
        0x00C1,     // 366 0X016E   N
        0x00C1,     // 367 0X016F   N
        0x00C1,     // 368 0X0170   N
        0x00C1,     // 369 0X0171   N
        0x00C1,     // 370 0X0172   N
        0x00C1,     // 371 0X0173   N
        0x00C1,     // 372 0X0174   N
        0x00C1,     // 373 0X0175   N
        0x00C1,     // 374 0X0176   N
        0x00C1,     // 375 0X0177   N
        0x00C1,     // 376 0X0178   N
        0x00C1,     // 377 0X0179   N
        0x00C1,     // 378 0X017A   N
        0x00C1,     // 379 0X017B   N
        0x00C1,     // 380 0X017C   N
        0x00C1,     // 381 0X017D   N
        0x00C1,     // 382 0X017E   N
        0x00C1,     // 383 0X017F   N
        0x00C1,     // 384 0X0180   N
        0x00C1,     // 385 0X0181   N
        0x00C1,     // 386 0X0182   N
        0x00C1,     // 387 0X0183   N
        0x00C1,     // 388 0X0184   N
        0x00C1,     // 389 0X0185   N
        0x00C1,     // 390 0X0186   N
        0x00C1,     // 391 0X0187   N
        0x00C1,     // 392 0X0188   N
        0x00C1,     // 393 0X0189   N
        0x00C1,     // 394 0X018A   N
        0x00C1,     // 395 0X018B   N
        0x00C1,     // 396 0X018C   N
        0x00C1,     // 397 0X018D   N
        0x00C1,     // 398 0X018E   N
        0x00C1,     // 399 0X018F   N
        0x00C1,     // 400 0X0190   N
        0x00C1,     // 401 0X0191   N
        0x00C1,     // 402 0X0192   N
        0x00C1,     // 403 0X0193   N
        0x00C1,     // 404 0X0194   N
        0x00C1,     // 405 0X0195   N
        0x00C1,     // 406 0X0196   N
        0x00C1,     // 407 0X0197   N
        0x00C1,     // 408 0X0198   N
        0x00C1,     // 409 0X0199   N
        0x00C1,     // 410 0X019A   N
        0x00C1,     // 411 0X019B   N
        0x00C1,     // 412 0X019C   N
        0x00C1,     // 413 0X019D   N
        0x00C1,     // 414 0X019E   N
        0x00C1,     // 415 0X019F   N
        0x00C1,     // 416 0X01A0   N
        0x00C1,     // 417 0X01A1   N
        0x00C1,     // 418 0X01A2   N
        0x00C1,     // 419 0X01A3   N
        0x00C1,     // 420 0X01A4   N
        0x00C1,     // 421 0X01A5   N
        0x00C1,     // 422 0X01A6   N
        0x00C1,     // 423 0X01A7   N
        0x00C1,     // 424 0X01A8   N
        0x00C1,     // 425 0X01A9   N
        0x00C1,     // 426 0X01AA   N
        0x00C1,     // 427 0X01AB   N
        0x00C1,     // 428 0X01AC   N
        0x00C1,     // 429 0X01AD   N
        0x00C1,     // 430 0X01AE   N
        0x00C1,     // 431 0X01AF   N
        0x00C1,     // 432 0X01B0   N
        0x00C1,     // 433 0X01B1   N
        0x00C1,     // 434 0X01B2   N
        0x00C1,     // 435 0X01B3   N
        0x00C1,     // 436 0X01B4   N
        0x00C1,     // 437 0X01B5   N
        0x00C1,     // 438 0X01B6   N
        0x00C1,     // 439 0X01B7   N
        0x00C1,     // 440 0X01B8   N
        0x00C1,     // 441 0X01B9   N
        0x00C1,     // 442 0X01BA   N
        0x00C1,     // 443 0X01BB   N
        0x00C1,     // 444 0X01BC   N
        0x00C1,     // 445 0X01BD   N
        0x00C1,     // 446 0X01BE   N
        0x00C1,     // 447 0X01BF   N
        0x00C1,     // 448 0X01C0   N
        0x00C1,     // 449 0X01C1   N
        0x00C1,     // 450 0X01C2   N
        0x00C1,     // 451 0X01C3   N
        0x00C1,     // 452 0X01C4   N
        0x00C1,     // 453 0X01C5   N
        0x00C1,     // 454 0X01C6   N
        0x00C1,     // 455 0X01C7   N
        0x00C1,     // 456 0X01C8   N
        0x00C1,     // 457 0X01C9   N
        0x00C1,     // 458 0X01CA   N
        0x00C1,     // 459 0X01CB   N
        0x00C1,     // 460 0X01CC   N
        0x00C1,     // 461 0X01CD   N
        0x00C1,     // 462 0X01CE   N
        0x00C1,     // 463 0X01CF   N
        0x00C1,     // 464 0X01D0   N
        0x00C1,     // 465 0X01D1   N
        0x00C1,     // 466 0X01D2   N
        0x00C1,     // 467 0X01D3   N
        0x00C1,     // 468 0X01D4   N
        0x00C1,     // 469 0X01D5   N
        0x00C1,     // 470 0X01D6   N
        0x00C1,     // 471 0X01D7   N
        0x00C1,     // 472 0X01D8   N
        0x00C1,     // 473 0X01D9   N
        0x00C1,     // 474 0X01DA   N
        0x00C1,     // 475 0X01DB   N
        0x00C1,     // 476 0X01DC   N
        0x00C1,     // 477 0X01DD   N
        0x00C1,     // 478 0X01DE   N
        0x00C1,     // 479 0X01DF   N
        0x00C1,     // 480 0X01E0   N
        0x00C1,     // 481 0X01E1   N
        0x00C1,     // 482 0X01E2   N
        0x00C1,     // 483 0X01E3   N
        0x00C1,     // 484 0X01E4   N
        0x00C1,     // 485 0X01E5   N
        0x00C1,     // 486 0X01E6   N
        0x00C1,     // 487 0X01E7   N
        0x00C1,     // 488 0X01E8   N
        0x00C1,     // 489 0X01E9   N
        0x00C1,     // 490 0X01EA   N
        0x00C1,     // 491 0X01EB   N
        0x00C1,     // 492 0X01EC   N
        0x00C1,     // 493 0X01ED   N
        0x00C1,     // 494 0X01EE   N
        0x00C1,     // 495 0X01EF   N
        0x00C1,     // 496 0X01F0   N
        0x00C1,     // 497 0X01F1   N
        0x00C1,     // 498 0X01F2   N
        0x00C1,     // 499 0X01F3   N
        0x00C1,     // 500 0X01F4   N
        0x00C1,     // 501 0X01F5   N
        0x00C1,     // 502 0X01F6   N
        0x00C1,     // 503 0X01F7   N
        0x00C1,     // 504 0X01F8   N
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    },
    {               // Page 14
        0x00C1,     // 256 0X0100   N
        0x00C1,     // 257 0X0101   N
        0x00C1,     // 258 0X0102   N
        0x00C1,     // 259 0X0103   N
        0x00C1,     // 260 0X0104   N
        0x00C1,     // 261 0X0105   N
        0x00C1,     // 262 0X0106   N
        0x00C1,     // 263 0X0107   N
        0x00C1,     // 264 0X0108   N
        0x00C1,     // 265 0X0109   N
        0x00C1,     // 266 0X010A   N
        0x00C1,     // 267 0X010B   N
        0x00C1,     // 268 0X010C   N
        0x00C1,     // 269 0X010D   N
        0x00C1,     // 270 0X010E   N
        0x00C1,     // 271 0X010F   N
        0x00C1,     // 272 0X0110   N
        0x00C1,     // 273 0X0111   N
        0x00C1,     // 274 0X0112   N
        0x00C1,     // 275 0X0113   N
        0x00C1,     // 276 0X0114   N
        0x00C1,     // 277 0X0115   N
        0x00C1,     // 278 0X0116   N
        0x00C1,     // 279 0X0117   N
        0x00C1,     // 280 0X0118   N
        0x00C1,     // 281 0X0119   N
        0x00C1,     // 282 0X011A   N
        0x00C1,     // 283 0X011B   N
        0x00C1,     // 284 0X011C   N
        0x00C1,     // 285 0X011D   N
        0x00C1,     // 286 0X011E   N
        0x00C1,     // 287 0X011F   N
        0x00C1,     // 288 0X0120   N
        0x00C1,     // 289 0X0121   N
        0x00C1,     // 290 0X0122   N
        0x00C1,     // 291 0X0123   N
        0x00C1,     // 292 0X0124   N
        0x00C1,     // 293 0X0125   N
        0x00C1,     // 294 0X0126   N
        0x00C1,     // 295 0X0127   N
        0x00C1,     // 296 0X0128   N
        0x00C1,     // 297 0X0129   N
        0x00C1,     // 298 0X012A   N
        0x00C1,     // 299 0X012B   N
        0x00C1,     // 300 0X012C   N
        0x00C1,     // 301 0X012D   N
        0x00C1,     // 302 0X012E   N
        0x00C1,     // 303 0X012F   N
        0x00C1,     // 304 0X0130   N
        0x00C1,     // 305 0X0131   N
        0x00C1,     // 306 0X0132   N
        0x00C1,     // 307 0X0133   N
        0x00C1,     // 308 0X0134   N
        0x00C1,     // 309 0X0135   N
        0x00C1,     // 310 0X0136   N
        0x00C1,     // 311 0X0137   N
        0x00C1,     // 312 0X0138   N
        0x00C1,     // 313 0X0139   N
        0x00C1,     // 314 0X013A   N
        0x00C1,     // 315 0X013B   N
        0x00C1,     // 316 0X013C   N
        0x00C1,     // 317 0X013D   N
        0x00C1,     // 318 0X013E   N
        0x00C1,     // 319 0X013F   N
        0x00C1,     // 320 0X0140   N
        0x00C1,     // 321 0X0141   N
        0x00C1,     // 322 0X0142   N
        0x00C1,     // 323 0X0143   N
        0x00C1,     // 324 0X0144   N
        0x00C1,     // 325 0X0145   N
        0x00C1,     // 326 0X0146   N
        0x00C1,     // 327 0X0147   N
        0x00C1,     // 328 0X0148   N
        0x00C1,     // 329 0X0149   N
        0x00C1,     // 330 0X014A   N
        0x00C1,     // 331 0X014B   N
        0x00C1,     // 332 0X014C   N
        0x00C1,     // 333 0X014D   N
        0x00C1,     // 334 0X014E   N
        0x00C1,     // 335 0X014F   N
        0x00C1,     // 336 0X0150   N
        0x00C1,     // 337 0X0151   N
        0x00C1,     // 338 0X0152   N
        0x00C1,     // 339 0X0153   N
        0x00C1,     // 340 0X0154   N
        0x00C1,     // 341 0X0155   N
        0x00C1,     // 342 0X0156   N
        0x00C1,     // 343 0X0157   N
        0x00C1,     // 344 0X0158   N
        0x00C1,     // 345 0X0159   N
        0x00C1,     // 346 0X015A   N
        0x00C1,     // 347 0X015B   N
        0x00C1,     // 348 0X015C   N
        0x00C1,     // 349 0X015D   N
        0x00C1,     // 350 0X015E   N
        0x00C1,     // 351 0X015F   N
        0x00C1,     // 352 0X0160   N
        0x00C1,     // 353 0X0161   N
        0x00C1,     // 354 0X0162   N
        0x00C1,     // 355 0X0163   N
        0x00C1,     // 356 0X0164   N
        0x00C1,     // 357 0X0165   N
        0x00C1,     // 358 0X0166   N
        0x00C1,     // 359 0X0167   N
        0x00C1,     // 360 0X0168   N
        0x00C1,     // 361 0X0169   N
        0x00C1,     // 362 0X016A   N
        0x00C1,     // 363 0X016B   N
        0x00C1,     // 364 0X016C   N
        0x00C1,     // 365 0X016D   N
        0x00C1,     // 366 0X016E   N
        0x00C1,     // 367 0X016F   N
        0x00C1,     // 368 0X0170   N
        0x00C1,     // 369 0X0171   N
        0x00C1,     // 370 0X0172   N
        0x00C1,     // 371 0X0173   N
        0x00C1,     // 372 0X0174   N
        0x00C1,     // 373 0X0175   N
        0x00C1,     // 374 0X0176   N
        0x00C1,     // 375 0X0177   N
        0x00C1,     // 376 0X0178   N
        0x00C1,     // 377 0X0179   N
        0x00C1,     // 378 0X017A   N
        0x00C1,     // 379 0X017B   N
        0x00C1,     // 380 0X017C   N
        0x00C1,     // 381 0X017D   N
        0x00C1,     // 382 0X017E   N
        0x00C1,     // 383 0X017F   N
        0x00C1,     // 384 0X0180   N
        0x00C1,     // 385 0X0181   N
        0x00C1,     // 386 0X0182   N
        0x00C1,     // 387 0X0183   N
        0x00C1,     // 388 0X0184   N
        0x00C1,     // 389 0X0185   N
        0x00C1,     // 390 0X0186   N
        0x00C1,     // 391 0X0187   N
        0x00C1,     // 392 0X0188   N
        0x00C1,     // 393 0X0189   N
        0x00C1,     // 394 0X018A   N
        0x00C1,     // 395 0X018B   N
        0x00C1,     // 396 0X018C   N
        0x00C1,     // 397 0X018D   N
        0x00C1,     // 398 0X018E   N
        0x00C1,     // 399 0X018F   N
        0x00C1,     // 400 0X0190   N
        0x00C1,     // 401 0X0191   N
        0x00C1,     // 402 0X0192   N
        0x00C1,     // 403 0X0193   N
        0x00C1,     // 404 0X0194   N
        0x00C1,     // 405 0X0195   N
        0x00C1,     // 406 0X0196   N
        0x00C1,     // 407 0X0197   N
        0x00C1,     // 408 0X0198   N
        0x00C1,     // 409 0X0199   N
        0x00C1,     // 410 0X019A   N
        0x00C1,     // 411 0X019B   N
        0x00C1,     // 412 0X019C   N
        0x00C1,     // 413 0X019D   N
        0x00C1,     // 414 0X019E   N
        0x00C1,     // 415 0X019F   N
        0x00C1,     // 416 0X01A0   N
        0x00C1,     // 417 0X01A1   N
        0x00C1,     // 418 0X01A2   N
        0x00C1,     // 419 0X01A3   N
        0x00C1,     // 420 0X01A4   N
        0x00C1,     // 421 0X01A5   N
        0x00C1,     // 422 0X01A6   N
        0x00C1,     // 423 0X01A7   N
        0x00C1,     // 424 0X01A8   N
        0x00C1,     // 425 0X01A9   N
        0x00C1,     // 426 0X01AA   N
        0x00C1,     // 427 0X01AB   N
        0x00C1,     // 428 0X01AC   N
        0x00C1,     // 429 0X01AD   N
        0x00C1,     // 430 0X01AE   N
        0x00C1,     // 431 0X01AF   N
        0x00C1,     // 432 0X01B0   N
        0x00C1,     // 433 0X01B1   N
        0x00C1,     // 434 0X01B2   N
        0x00C1,     // 435 0X01B3   N
        0x00C1,     // 436 0X01B4   N
        0x00C1,     // 437 0X01B5   N
        0x00C1,     // 438 0X01B6   N
        0x00C1,     // 439 0X01B7   N
        0x00C1,     // 440 0X01B8   N
        0x00C1,     // 441 0X01B9   N
        0x00C1,     // 442 0X01BA   N
        0x00C1,     // 443 0X01BB   N
        0x00C1,     // 444 0X01BC   N
        0x00C1,     // 445 0X01BD   N
        0x00C1,     // 446 0X01BE   N
        0x00C1,     // 447 0X01BF   N
        0x00C1,     // 448 0X01C0   N
        0x00C1,     // 449 0X01C1   N
        0x00C1,     // 450 0X01C2   N
        0x00C1,     // 451 0X01C3   N
        0x00C1,     // 452 0X01C4   N
        0x00C1,     // 453 0X01C5   N
        0x00C1,     // 454 0X01C6   N
        0x00C1,     // 455 0X01C7   N
        0x00C1,     // 456 0X01C8   N
        0x00C1,     // 457 0X01C9   N
        0x00C1,     // 458 0X01CA   N
        0x00C1,     // 459 0X01CB   N
        0x00C1,     // 460 0X01CC   N
        0x00C1,     // 461 0X01CD   N
        0x00C1,     // 462 0X01CE   N
        0x00C1,     // 463 0X01CF   N
        0x00C1,     // 464 0X01D0   N
        0x00C1,     // 465 0X01D1   N
        0x00C1,     // 466 0X01D2   N
        0x00C1,     // 467 0X01D3   N
        0x00C1,     // 468 0X01D4   N
        0x00C1,     // 469 0X01D5   N
        0x00C1,     // 470 0X01D6   N
        0x00C1,     // 471 0X01D7   N
        0x00C1,     // 472 0X01D8   N
        0x00C1,     // 473 0X01D9   N
        0x00C1,     // 474 0X01DA   N
        0x00C1,     // 475 0X01DB   N
        0x00C1,     // 476 0X01DC   N
        0x00C1,     // 477 0X01DD   N
        0x00C1,     // 478 0X01DE   N
        0x00C1,     // 479 0X01DF   N
        0x00C1,     // 480 0X01E0   N
        0x00C1,     // 481 0X01E1   N
        0x00C1,     // 482 0X01E2   N
        0x00C1,     // 483 0X01E3   N
        0x00C1,     // 484 0X01E4   N
        0x00C1,     // 485 0X01E5   N
        0x00C1,     // 486 0X01E6   N
        0x00C1,     // 487 0X01E7   N
        0x00C1,     // 488 0X01E8   N
        0x00C1,     // 489 0X01E9   N
        0x00C1,     // 490 0X01EA   N
        0x00C1,     // 491 0X01EB   N
        0x00C1,     // 492 0X01EC   N
        0x00C1,     // 493 0X01ED   N
        0x00C1,     // 494 0X01EE   N
        0x00C1,     // 495 0X01EF   N
        0x00C1,     // 496 0X01F0   N
        0x00C1,     // 497 0X01F1   N
        0x00C1,     // 498 0X01F2   N
        0x00C1,     // 499 0X01F3   N
        0x00C1,     // 500 0X01F4   N
        0x00C1,     // 501 0X01F5   N
        0x00C1,     // 502 0X01F6   N
        0x00C1,     // 503 0X01F7   N
        0x00C1,     // 504 0X01F8   N
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    },
    {               // Page 15
        0x00C1,     // 256 0X0100   N
        0x00C1,     // 257 0X0101   N
        0x00C1,     // 258 0X0102   N
        0x00C1,     // 259 0X0103   N
        0x00C1,     // 260 0X0104   N
        0x00C1,     // 261 0X0105   N
        0x00C1,     // 262 0X0106   N
        0x00C1,     // 263 0X0107   N
        0x00C1,     // 264 0X0108   N
        0x00C1,     // 265 0X0109   N
        0x00C1,     // 266 0X010A   N
        0x00C1,     // 267 0X010B   N
        0x00C1,     // 268 0X010C   N
        0x00C1,     // 269 0X010D   N
        0x00C1,     // 270 0X010E   N
        0x00C1,     // 271 0X010F   N
        0x00C1,     // 272 0X0110   N
        0x00C1,     // 273 0X0111   N
        0x00C1,     // 274 0X0112   N
        0x00C1,     // 275 0X0113   N
        0x00C1,     // 276 0X0114   N
        0x00C1,     // 277 0X0115   N
        0x00C1,     // 278 0X0116   N
        0x00C1,     // 279 0X0117   N
        0x00C1,     // 280 0X0118   N
        0x00C1,     // 281 0X0119   N
        0x00C1,     // 282 0X011A   N
        0x00C1,     // 283 0X011B   N
        0x00C1,     // 284 0X011C   N
        0x00C1,     // 285 0X011D   N
        0x00C1,     // 286 0X011E   N
        0x00C1,     // 287 0X011F   N
        0x00C1,     // 288 0X0120   N
        0x00C1,     // 289 0X0121   N
        0x00C1,     // 290 0X0122   N
        0x00C1,     // 291 0X0123   N
        0x00C1,     // 292 0X0124   N
        0x00C1,     // 293 0X0125   N
        0x00C1,     // 294 0X0126   N
        0x00C1,     // 295 0X0127   N
        0x00C1,     // 296 0X0128   N
        0x00C1,     // 297 0X0129   N
        0x00C1,     // 298 0X012A   N
        0x00C1,     // 299 0X012B   N
        0x00C1,     // 300 0X012C   N
        0x00C1,     // 301 0X012D   N
        0x00C1,     // 302 0X012E   N
        0x00C1,     // 303 0X012F   N
        0x00C1,     // 304 0X0130   N
        0x00C1,     // 305 0X0131   N
        0x00C1,     // 306 0X0132   N
        0x00C1,     // 307 0X0133   N
        0x00C1,     // 308 0X0134   N
        0x00C1,     // 309 0X0135   N
        0x00C1,     // 310 0X0136   N
        0x00C1,     // 311 0X0137   N
        0x00C1,     // 312 0X0138   N
        0x00C1,     // 313 0X0139   N
        0x00C1,     // 314 0X013A   N
        0x00C1,     // 315 0X013B   N
        0x00C1,     // 316 0X013C   N
        0x00C1,     // 317 0X013D   N
        0x00C1,     // 318 0X013E   N
        0x00C1,     // 319 0X013F   N
        0x00C1,     // 320 0X0140   N
        0x00C1,     // 321 0X0141   N
        0x00C1,     // 322 0X0142   N
        0x00C1,     // 323 0X0143   N
        0x00C1,     // 324 0X0144   N
        0x00C1,     // 325 0X0145   N
        0x00C1,     // 326 0X0146   N
        0x00C1,     // 327 0X0147   N
        0x00C1,     // 328 0X0148   N
        0x00C1,     // 329 0X0149   N
        0x00C1,     // 330 0X014A   N
        0x00C1,     // 331 0X014B   N
        0x00C1,     // 332 0X014C   N
        0x00C1,     // 333 0X014D   N
        0x00C1,     // 334 0X014E   N
        0x00C1,     // 335 0X014F   N
        0x00C1,     // 336 0X0150   N
        0x00C1,     // 337 0X0151   N
        0x00C1,     // 338 0X0152   N
        0x00C1,     // 339 0X0153   N
        0x00C1,     // 340 0X0154   N
        0x00C1,     // 341 0X0155   N
        0x00C1,     // 342 0X0156   N
        0x00C1,     // 343 0X0157   N
        0x00C1,     // 344 0X0158   N
        0x00C1,     // 345 0X0159   N
        0x00C1,     // 346 0X015A   N
        0x00C1,     // 347 0X015B   N
        0x00C1,     // 348 0X015C   N
        0x00C1,     // 349 0X015D   N
        0x00C1,     // 350 0X015E   N
        0x00C1,     // 351 0X015F   N
        0x00C1,     // 352 0X0160   N
        0x00C1,     // 353 0X0161   N
        0x00C1,     // 354 0X0162   N
        0x00C1,     // 355 0X0163   N
        0x00C1,     // 356 0X0164   N
        0x00C1,     // 357 0X0165   N
        0x00C1,     // 358 0X0166   N
        0x00C1,     // 359 0X0167   N
        0x00C1,     // 360 0X0168   N
        0x00C1,     // 361 0X0169   N
        0x00C1,     // 362 0X016A   N
        0x00C1,     // 363 0X016B   N
        0x00C1,     // 364 0X016C   N
        0x00C1,     // 365 0X016D   N
        0x00C1,     // 366 0X016E   N
        0x00C1,     // 367 0X016F   N
        0x00C1,     // 368 0X0170   N
        0x00C1,     // 369 0X0171   N
        0x00C1,     // 370 0X0172   N
        0x00C1,     // 371 0X0173   N
        0x00C1,     // 372 0X0174   N
        0x00C1,     // 373 0X0175   N
        0x00C1,     // 374 0X0176   N
        0x00C1,     // 375 0X0177   N
        0x00C1,     // 376 0X0178   N
        0x00C1,     // 377 0X0179   N
        0x00C1,     // 378 0X017A   N
        0x00C1,     // 379 0X017B   N
        0x00C1,     // 380 0X017C   N
        0x00C1,     // 381 0X017D   N
        0x00C1,     // 382 0X017E   N
        0x00C1,     // 383 0X017F   N
        0x00C1,     // 384 0X0180   N
        0x00C1,     // 385 0X0181   N
        0x00C1,     // 386 0X0182   N
        0x00C1,     // 387 0X0183   N
        0x00C1,     // 388 0X0184   N
        0x00C1,     // 389 0X0185   N
        0x00C1,     // 390 0X0186   N
        0x00C1,     // 391 0X0187   N
        0x00C1,     // 392 0X0188   N
        0x00C1,     // 393 0X0189   N
        0x00C1,     // 394 0X018A   N
        0x00C1,     // 395 0X018B   N
        0x00C1,     // 396 0X018C   N
        0x00C1,     // 397 0X018D   N
        0x00C1,     // 398 0X018E   N
        0x00C1,     // 399 0X018F   N
        0x00C1,     // 400 0X0190   N
        0x00C1,     // 401 0X0191   N
        0x00C1,     // 402 0X0192   N
        0x00C1,     // 403 0X0193   N
        0x00C1,     // 404 0X0194   N
        0x00C1,     // 405 0X0195   N
        0x00C1,     // 406 0X0196   N
        0x00C1,     // 407 0X0197   N
        0x00C1,     // 408 0X0198   N
        0x00C1,     // 409 0X0199   N
        0x00C1,     // 410 0X019A   N
        0x00C1,     // 411 0X019B   N
        0x00C1,     // 412 0X019C   N
        0x00C1,     // 413 0X019D   N
        0x00C1,     // 414 0X019E   N
        0x00C1,     // 415 0X019F   N
        0x00C1,     // 416 0X01A0   N
        0x00C1,     // 417 0X01A1   N
        0x00C1,     // 418 0X01A2   N
        0x00C1,     // 419 0X01A3   N
        0x00C1,     // 420 0X01A4   N
        0x00C1,     // 421 0X01A5   N
        0x00C1,     // 422 0X01A6   N
        0x00C1,     // 423 0X01A7   N
        0x00C1,     // 424 0X01A8   N
        0x00C1,     // 425 0X01A9   N
        0x00C1,     // 426 0X01AA   N
        0x00C1,     // 427 0X01AB   N
        0x00C1,     // 428 0X01AC   N
        0x00C1,     // 429 0X01AD   N
        0x00C1,     // 430 0X01AE   N
        0x00C1,     // 431 0X01AF   N
        0x00C1,     // 432 0X01B0   N
        0x00C1,     // 433 0X01B1   N
        0x00C1,     // 434 0X01B2   N
        0x00C1,     // 435 0X01B3   N
        0x00C1,     // 436 0X01B4   N
        0x00C1,     // 437 0X01B5   N
        0x00C1,     // 438 0X01B6   N
        0x00C1,     // 439 0X01B7   N
        0x00C1,     // 440 0X01B8   N
        0x00C1,     // 441 0X01B9   N
        0x00C1,     // 442 0X01BA   N
        0x00C1,     // 443 0X01BB   N
        0x00C1,     // 444 0X01BC   N
        0x00C1,     // 445 0X01BD   N
        0x00C1,     // 446 0X01BE   N
        0x00C1,     // 447 0X01BF   N
        0x00C1,     // 448 0X01C0   N
        0x00C1,     // 449 0X01C1   N
        0x00C1,     // 450 0X01C2   N
        0x00C1,     // 451 0X01C3   N
        0x00C1,     // 452 0X01C4   N
        0x00C1,     // 453 0X01C5   N
        0x00C1,     // 454 0X01C6   N
        0x00C1,     // 455 0X01C7   N
        0x00C1,     // 456 0X01C8   N
        0x00C1,     // 457 0X01C9   N
        0x00C1,     // 458 0X01CA   N
        0x00C1,     // 459 0X01CB   N
        0x00C1,     // 460 0X01CC   N
        0x00C1,     // 461 0X01CD   N
        0x00C1,     // 462 0X01CE   N
        0x00C1,     // 463 0X01CF   N
        0x00C1,     // 464 0X01D0   N
        0x00C1,     // 465 0X01D1   N
        0x00C1,     // 466 0X01D2   N
        0x00C1,     // 467 0X01D3   N
        0x00C1,     // 468 0X01D4   N
        0x00C1,     // 469 0X01D5   N
        0x00C1,     // 470 0X01D6   N
        0x00C1,     // 471 0X01D7   N
        0x00C1,     // 472 0X01D8   N
        0x00C1,     // 473 0X01D9   N
        0x00C1,     // 474 0X01DA   N
        0x00C1,     // 475 0X01DB   N
        0x00C1,     // 476 0X01DC   N
        0x00C1,     // 477 0X01DD   N
        0x00C1,     // 478 0X01DE   N
        0x00C1,     // 479 0X01DF   N
        0x00C1,     // 480 0X01E0   N
        0x00C1,     // 481 0X01E1   N
        0x00C1,     // 482 0X01E2   N
        0x00C1,     // 483 0X01E3   N
        0x00C1,     // 484 0X01E4   N
        0x00C1,     // 485 0X01E5   N
        0x00C1,     // 486 0X01E6   N
        0x00C1,     // 487 0X01E7   N
        0x00C1,     // 488 0X01E8   N
        0x00C1,     // 489 0X01E9   N
        0x00C1,     // 490 0X01EA   N
        0x00C1,     // 491 0X01EB   N
        0x00C1,     // 492 0X01EC   N
        0x00C1,     // 493 0X01ED   N
        0x00C1,     // 494 0X01EE   N
        0x00C1,     // 495 0X01EF   N
        0x00C1,     // 496 0X01F0   N
        0x00C1,     // 497 0X01F1   N
        0x00C1,     // 498 0X01F2   N
        0x00C1,     // 499 0X01F3   N
        0x00C1,     // 500 0X01F4   N
        0x00C1,     // 501 0X01F5   N
        0x00C1,     // 502 0X01F6   N
        0x00C1,     // 503 0X01F7   N
        0x00C1,     // 504 0X01F8   N
        0x00C1,     // 505 0X01F9   N
        0x00C1,     // 506 0X01FA   N
        0x00C1,     // 507 0X01FB   N
        0x00C1,     // 508 0X01FC   N
        0x00C1,     // 509 0X01FD   N
        0x00C1,     // 510 0X01FE   N
        0x00C1,     // 511 0X01FF   N
    } 
};

void StiDpcBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, DPC_PAGE_SIZE * sizeof(STEPREG));

    if (m_rs)
        for (int i = 1 ; i <= DPC_REG_PAGES ; i++)
            memcpy(m_rs + (DPC_PAGE_SIZE * i), t_resetPages[i - 1], sizeof(m_registerPages[i]));
    else
        for (int i = 0 ; i <  DPC_REG_PAGES ; i++)
            memcpy(m_registerPages[i], t_resetPages[i], sizeof(m_registerPages[i]));
}
