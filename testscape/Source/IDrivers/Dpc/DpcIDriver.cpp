/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "../DynamicDigital/Include/DpcSys.h"

#include "TraceMessage.h"

//-----------------------------------------------------------------------------
// Dpc primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DPC);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_DDP, STITRACE_STATUS_ERROR );
#endif
}

StiDpcBoard* DpcGetTestHeadBoard (UINT slot)
{
	if ( StiGetBoardType(slot) == TH_SLOT_DPC2 )
		return (StiDpcBoard*) GetTestHeadBoard (slot, TH_SLOT_DPC2);
	else
		return (StiDpcBoard*) GetTestHeadBoard (slot, TH_SLOT_DPC);
}
	
StiDsqBoard* GetDpcDsqBoard (UINT slot)
{
    StiDsqBoard* dsqBoard = NULL;
    StiDpcBoard* testHeadBoard = DpcGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        UINT dsqSlot = testHeadBoard->GetCalibration ()->GetDsqSlot();
        dsqBoard = (StiDsqBoard*) GetTestHeadBoard(dsqSlot, TH_SLOT_DSQ);
    }
    return dsqBoard;
}

static StiDpcCalibration* GetCalibration (UINT slot)
{
    StiDpcCalibration* calibration = NULL;
    StiDpcBoard* testHeadBoard = DpcGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

static CCV_STATE GetCalibrationState (UINT slot)
{
    CCV_STATE state = CCV_NOT_RUN;
    StiTestHeadBoard* dsqBoard = GetDpcDsqBoard(slot);
    if (dsqBoard)
        state = dsqBoard->GetCalibrated();
    return state;
}

static int ValidDpcSlot (UINT slot)
{
    if (! DpcGetTestHeadBoard (slot))
    {
        char message[512];
		if ( StiGetBoardType(slot) == TH_SLOT_DPC2 )
			sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "DPC2");
		else
			sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "DPC");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }
    return slot;
}

static int ValidDpcPin (int pin)
{
//    if (pin <= 0 || pin > DD_PINS_PER_BOARD)
    if (pin >= DD_PINS_PER_BOARD)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DPCDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
//    return pin - 1;
    return pin;     // Low level check;
}


double ApplyPmuCalForce (UINT slot, DDP_PMU_I_RANGE range, double mag)
{
    double caledMag = mag;
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT && range < PMU_RANGE_MAX)
    {
        if (DpcGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            StiDpcCalibration* calibration = GetCalibration (slot);
            if (calibration)
            {
    	    	caledMag = mag * calibration->GetPmuForceGain  (range);
	    	    caledMag = caledMag + calibration->GetPmuForceOffset(range);
            }
	    }
    }
	return caledMag;
}

double ApplyPmuCalMeasure (UINT slot, DDP_PMU_I_RANGE range, double mag)
{
    double caledMag = mag;
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT && range < PMU_RANGE_MAX)
    {
        if (DpcGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            StiDpcCalibration* calibration = GetCalibration (slot);
            if (calibration)
            {
				caledMag = mag + calibration->GetPmuMeasureOffset(range);
        		caledMag = caledMag * calibration->GetPmuMeasureGain(range);
            }
	    }
    }
	return caledMag;
}

double ApplyPmuCMCalMeasure (UINT slot, DDP_PMU_I_RANGE range, double mag, double volts)
{
    double caledMag = mag;
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT && range < PMU_RANGE_MAX)
    {
        if (DpcGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            StiDpcCalibration* calibration = GetCalibration (slot);
            if (calibration)
            {
				caledMag = caledMag - calibration->GetPmuMeasureCMGain(range)*volts;
            }
	    }
    }
	return caledMag;
}


double ApplyReferenceCal (UINT slot, UINT pin, DDP_REF ref, double mag)
{
    double caledMag = mag;
    slot = ValidDpcSlot (slot);
    pin  = ValidDpcPin  (pin);
    if (pin != INVALIDPIN && slot != INVALIDSLOT && ref < DDP_REFS_MAX)
    {
        if (DpcGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            StiDpcCalibration* calibration = GetCalibration (slot);
            if (calibration)
            {
                double offset = calibration->GetReferenceOffset(pin, ref);
                double gain   = calibration->GetReferenceGain  (pin, ref);
                caledMag = mag*gain + offset;
            }
	    }
    }
	return caledMag;
}


double GetPinDelayCal (UINT slot, UINT pin, DDP_PIN_DELAYS delay)   // Must use Dsq board
{
    double delayTime = 0.0;
    slot = ValidDpcSlot (slot);
    pin  = ValidDpcPin  (pin);
    if (pin != INVALIDPIN && slot != INVALIDSLOT && delay < DDP_DELAYS_PER_PIN)
    {
        StiDpcCalibration* calibration = GetCalibration (slot);
        if (calibration)
            if (GetCalibrationState(slot) == CCV_PASSED)
                delayTime = calibration->GetPinDelay(pin, delay);
	}
	return delayTime;
}

double GetMultiplexedPinDelayCal (UINT slot, UINT pin, DDP_PIN_DELAYS delay)   // Must use Dsq board
{
    double delayTime = 0.0;
    slot = ValidDpcSlot (slot);
    pin  = ValidDpcPin  (pin);
    if (pin != INVALIDPIN && slot != INVALIDSLOT && delay < DDP_DELAYS_PER_PIN)
    {	// 0-based ODD pins ONLY, 0 - 1, 1 - 3, 2 - 5 ... 8 mux'ed pins per board
        StiDpcCalibration* calibration = GetCalibration (slot);
        if (calibration)
            if (GetCalibrationState(slot) == CCV_PASSED)
                delayTime = calibration->GetMultiplexedPinDelay(pin, delay);
	}
	return delayTime;
}

double GetTmuDelayCal (UINT slot, UINT pin, DDP_TMU_DELAYS delay)
{
    double delayTime = 0.0;
    slot = ValidDpcSlot (slot);
    pin  = ValidDpcPin  (pin);
    if (pin != INVALIDPIN && slot != INVALIDSLOT && delay < DDP_NUM_TMU_DELAYS)
    {
        StiDpcCalibration* calibration = GetCalibration (slot);
        if (calibration)
            if (GetCalibrationState(slot) == CCV_PASSED)
                delayTime = calibration->GetTmuDelay(pin, delay);
    }
	return delayTime;
}

double GetTmuBaseDelayCal (UINT slot, DDP_TMU_DELAYS delay)
{
    double delayTime = 0.0;
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT && delay < DDP_NUM_TMU_DELAYS)
    {
        StiDpcCalibration* calibration = GetCalibration (slot);
        if (calibration)
            if (GetCalibrationState(slot) == CCV_PASSED)
                delayTime = calibration->GetTmuBaseDelay(delay);
    }
	return delayTime;
}

void ShadowPmuForce (UINT slot, double value, PMU_CHANNEL_MODE mode, DDP_PMU_I_RANGE currentRange)
{
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT)
    {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPmuForce(value, mode, currentRange);
	}
}

void ShadowPmuMeasure (UINT slot, double value)
{
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT)
    {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPmuMeasure(value);
	}
}


double GetShadowPmuForce  (UINT slot)
{
	double val = 0;
    slot = ValidDpcSlot (slot);
    if (slot != INVALIDSLOT)
    {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
        {
            val = board->GetShadowPmuForce();
        }
	}
    return val;

}


void ShadowPmuChannelRelay (UINT slot, const int pinNum,unsigned short state, unsigned short mask)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPmuChannelRelay(pinNum, state, mask);
	}
}


void ShadowPmuBoardRelay (UINT slot, unsigned short state, unsigned short mask)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPmuBoardRelay(state, mask);
	}
}


void ShadowComparators (UINT slot, STEPREG comparatorLo, STEPREG comparatorHi)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowComparators (comparatorLo, comparatorHi);
	}
}


void ShadowTMUStartEnable(UINT slot, unsigned short mask)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUStartEnable (mask);
	}
}


void ShadowTMUStartSelect(UINT slot, unsigned short mask)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUStartSelect (mask);
	}
}


void ShadowRefValue(UINT slot, int pin, const DDP_REF ref, const double value)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowRefValue (pin, ref, value);
	}
}


void  GetShadowPinTimingValues (UINT slot, int pin, const int tsetNum, const DDP_TIMING_EDGE edgeType, 
     double * startTime, double * stopTime)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPinTimingValues(pin, tsetNum, edgeType, startTime, stopTime);
	}
}

void ShadowPinFormat(UINT slot, int pin, const DDP_FORMAT format)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinFormat(pin, format);
	}
}

void GetShadowPinFormat(UINT slot, int pin, DDP_FORMAT * format)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPinFormat(pin, format);
	}
}


void ShadowPinControl(UINT slot, int pin, const DDP_PIN_VALUE pinValue, const int value)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinControl (pin, pinValue, value);
	}
}

void GetShadowedPinControl(UINT slot, int pin, const DDP_PIN_VALUE pinValue, int * value)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPinControl (pin, pinValue, value);
	}
}


void ShadowPinClock(UINT slot, int pin, const DDP_CLOCK_SET clock)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinClock(pin, clock);
	}
}

void GetShadowPinClock(UINT slot, int pin, DDP_CLOCK_SET * clock)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPinClock(pin, clock);
	}
}

void ShadowPinData(UINT slot, int pin, const DDP_PIN_DATA data)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinData(pin, data);
	}
}


void ShadowPinKa(UINT slot, int pin, const BOOL ka)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinKa(pin, ka);
	}
}


void GetShadowPinMx(UINT slot, int pin, BOOL * mx)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPinMx(pin, mx);
	}
}

void ShadowPinHv(UINT slot, int pin, const BOOL hv)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinHv(pin, hv);
	}
}


void ShadowPinFailMasked(UINT slot, int pin, BOOL masked)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinFailMasked(pin, masked);
	}
}

void ShadowPinFailCount(UINT slot, int pin, UINT count)
{
	slot = ValidDpcSlot(slot);
	pin = ValidDpcPin(pin);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->ShadowPinFailCount(pin, count);
	}
}

BOOL DpcSyncShadow (UINT slot)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) 
    {
        for (int i = 0 ; i < DD_PINS ; i++)
    		dpcInstance[slot]->Dpin(i)->GetFailCounter();
        STEPREG comparatorsHi = (dpcInstance[slot]->BaseBoard()->GetReg(DPC_PE_COMPARATOR_HI));
        STEPREG comparatorsLo = (dpcInstance[slot]->BaseBoard()->GetReg(DPC_PE_COMPARATOR_LO));
		StiDpcBoard* testHeadBoard = DpcGetTestHeadBoard(slot);
        if (testHeadBoard)
        {
            ShadowComparators(slot, comparatorsLo, comparatorsHi);
        }
        return TRUE;
    }
    return FALSE;
}


void GetShadowedPpmuFmode (UINT slot,const int pinNum, PPMU_FORCE_MODE *mode)
{
	slot = ValidDpcSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDpcBoard* board = DpcGetTestHeadBoard(slot);
        if (board)
            board->GetShadowPpmuFmode (pinNum, mode);
	}
}

