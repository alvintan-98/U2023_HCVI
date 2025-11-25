//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************
// Dec 11, 2000
//BOOL DPCPinControl::KeepAliveStatus (void)
//const DDP_PIN_DATA DPCPinControl::GetKeepAliveData ()
//BOOL DPCPinControl::GetMultiplexStatus( void );
//const DDP_CLOCK_SET DPCPinControl::GetClock( void )
//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcPinControl.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              
//
// PRECONDITIONS:       
//              
//
// POSTCONDITIONS:      
//              
//
// PURPOSE:
//              
//
//**************************************************************************
#include "DpcPinControl.h"
#include "math.h"
#include "../../Dpc/DpcIDriver.h"
//**************************************************************************
//
// FUNCTION:    
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
//
//**************************************************************************

// General register access


//////////////////////////////////////////////////////////////////////////
// Timing Control
//////////////////////////////////////////////////////////////////////////


const DDP_FORMAT DPCPinControl::GetShadowFormat ( void )
{
	DDP_FORMAT format;
	GetShadowPinFormat(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, &format);
	return format;
}


BOOL DPCPinControl::GetShadowMultiplexStatus( void )
{
    BOOL val;
	GetShadowPinMx(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, &val);
	return val;
}


void DPCPinControl::SetHVDPStatus(BOOL value)
{
	ShadowPinHv(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, value);	
}

/////////////////////////////////////////////////
// Timing Set Programming
/////////////////////////////////////////////////

BOOL DPCPinControl::SetTimingValues (const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
     const double startTime, const double stopTime, const double period, const BOOL calFlag )
{
  
	DDP_TIMING_BITS timingBits;
    DpcPinReg regS, regE;
    double startTimeVal, stopTimeVal;
    double startTimeValF, stopTimeValF;

	if (edgeType == DDP_TERMINATE) {
		SetDCLTmTerm();
	}
    // point timing memory pointer to the requested timing set

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        DPC_TIMING_SET_MEM_ADDR, tsetNum);

    if (calFlag) {
        switch (edgeType) {
        case DDP_DRIVE:
            startTimeVal = startTime + GetCalVal (tsetNum, DDP_DRIVE_START_RISE);
            stopTimeVal  = stopTime  + GetCalVal (tsetNum, DDP_DRIVE_END_RISE);
    // Drive data consists of raising and falling edges
            startTimeValF = startTime + GetCalVal (tsetNum, DDP_DRIVE_START_FALL);
            stopTimeValF  = stopTime  + GetCalVal (tsetNum, DDP_DRIVE_END_FALL);
            break;
        case DDP_COMPARE:
            startTimeVal = startTime + GetCalVal (tsetNum, DDP_COMPARE_START);
            stopTimeVal  = stopTime  + GetCalVal (tsetNum, DDP_COMPARE_END);
            break;
        case DDP_HIZ:
            startTimeVal = startTime + GetCalVal (tsetNum, DDP_DRIVE_ENABLE);
            stopTimeVal  = stopTime  + GetCalVal (tsetNum, DDP_DRIVE_DISABLE);
            break;
		case DDP_TERMINATE:
            startTimeVal = startTime + GetCalVal (tsetNum, DDP_DRIVE_ENABLE);
            stopTimeVal  = stopTime  + GetCalVal (tsetNum, DDP_DRIVE_DISABLE);
			break;
        }
    }
    else {
        // don't apply cals
        startTimeVal = startTimeValF = startTime;
        stopTimeVal  = stopTimeValF  = stopTime;
    }

// get timing register to address

    switch (edgeType) {
        default:
        case DDP_DRIVE:
            regS = DPC_DRV_START_RISING_CNT_DELAY;
            regE = DPC_DRV_END_RISING_CNT_DELAY;
            break;
        case DDP_COMPARE:
            regS = DPC_CMP_START_CNT_DELAY;
            regE = DPC_CMP_END_CNT_DELAY;
            break;
        case DDP_HIZ:
            regS = DPC_DRV_ENABLE_CNT_DELAY;
            regE = DPC_DRV_DISABLE_CNT_DELAY;
            break;
        case DDP_TERMINATE:
            regS = DPC_DRV_ENABLE_CNT_DELAY;
            regE = DPC_DRV_DISABLE_CNT_DELAY;
            break;

    }

	//  check if Time value to be programmed is less then 0
	if ((startTimeVal < 0) || (stopTimeVal < 0))
		return FALSE;
	// Also check for maximum 16 bit values
	if (((int)(floor ((startTimeVal*1e9) / period)) > 0x0000FFFF) || ((int)(floor ((stopTimeVal*1e9) / period)) > 0x0000FFFF))
		return FALSE;

    CvtTimingValueToBits (startTimeVal, period, &timingBits);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        regS, timingBits.count);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regS+1), timingBits.vernier);

    CvtTimingValueToBits (stopTimeVal, period, &timingBits);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        regE, timingBits.count);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regE+1), timingBits.vernier);

    // take care of falling edge for the Drive data

    if (edgeType == DDP_DRIVE) {

    CvtTimingValueToBits (startTimeValF, period, &timingBits);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regS+2), timingBits.count);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regS+3), timingBits.vernier);

    CvtTimingValueToBits (stopTimeValF, period, &timingBits);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regE+2), timingBits.count);

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        (regE+3), timingBits.vernier);
    }
	return TRUE;

}


void DPCPinControl::GetShadowTimingValues (const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
       double * startTime, double *stopTime)
{
	GetShadowPinTimingValues (((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, tsetNum, edgeType, 
		 startTime, stopTime);
}



//
// CvtTimingValueToBits
//
// Args
//  value       timing value in seconds to convert
//  period      master clock period in nsec
//  bitVals     pointer to structure holding calculated count and vernier values
//

void DPCPinControl::CvtTimingValueToBits (const double value, const double periodNsec,
                DDP_TIMING_BITS *bitVals)
{
  int		MaxVernierCount,countBits,vernierBits;
  double	timNsec,CountValue,vernierVal,vernierSteps,Residual,Threshold;

    timNsec = value*1e9;		// Scale to nanoSeconds
	MaxVernierCount = (int) (periodNsec/VERNLSBNSEC);
	// Calculate Count for MCLK Steps
	CountValue = floor (timNsec / periodNsec);
	countBits = (int)(CountValue);
	// Calculate Vernier Steps
	vernierVal = (timNsec + (8.0 / 76.0)) - CountValue*periodNsec;
	vernierSteps = floor(vernierVal / VERNLSBNSEC);
	vernierBits = (int)(vernierSteps);
	Residual = timNsec - CountValue*periodNsec;
	Threshold = (periodNsec + MaxVernierCount*VERNLSBNSEC)/2.0;
	if (vernierBits >= MaxVernierCount) {
		if (Residual < Threshold)
			vernierBits = MaxVernierCount;
		else {
			vernierBits = 0;
			countBits++;
		}
	}
    bitVals->count   = countBits;
    bitVals->vernier = vernierBits;

}




void DPCPinControl::SetTsetNumber (const int tsetNum)
{
     // point timing memory pointer to the requested timing set

    ((DPCBase *)GetBaseBoard())->SetPinReg (m_pinNumber,
        DPC_TIMING_SET_MEM_ADDR, tsetNum);

}

//
// GetCalVal
//
// Returns      timing calibration constants
//

const double DPCPinControl::GetCalVal (const int tsetNum, const DDP_PIN_DELAYS calType)
{
  double data;

    UINT slot = ((DPCBase *)GetBaseBoard())->GetSlotNum();
	if (GetShadowMultiplexStatus() && ((m_pinNumber+1)%2 == 0))	// 0-based ODD Pins ONLY
	// 0 - 1, 1 - 3, 2 - 5 ... 8 mux'ed pins per board
		data = GetMultiplexedPinDelayCal(slot, m_pinNumber/2, calType);
	else
		data = GetPinDelayCal(slot, m_pinNumber, calType);
    return data;
}


const DDP_CLOCK_SET DPCPinControl::GetShadowClock ( void )
{
	DDP_CLOCK_SET clock;
	GetShadowPinClock(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, &clock);
	return clock;
}

void DPCPinControl::KeepAliveData (const DDP_PIN_DATA kaData)
{
    unsigned short kaBits;
    unsigned short val;
    unsigned short mask = DPC_CHAN_CONTROL_KA_MASK;

    if (kaData >= DDP_NUM_KA_TYPES) {
        return;
    }

	ShadowPinData(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, kaData);	

    kaBits = kaData << DPC_CHAN_CONTROL_KA_SHIFT;
    val = kaBits;

	((DPCBase *)GetBaseBoard())->SetMaskedPinReg 
        (m_pinNumber, DPC_CHAN_CONTROL, val, mask);
}


void DPCPinControl::KeepAliveDisable ( void )
{
    unsigned short val  = DPC_CHAN_CONTROL_KA_DISABLE;
    unsigned short mask = DPC_CHAN_CONTROL_KA_ENABLE_MASK;

	ShadowPinKa(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, false);	

	((DPCBase *)GetBaseBoard())->SetMaskedPinReg(m_pinNumber, DPC_CHAN_CONTROL, val, mask);
}

BOOL DPCPinControl::KeepAliveStatus ( void )
{
    unsigned short Val;

	Val = ((DPCBase *)GetBaseBoard())->GetPinReg (m_pinNumber, DPC_CHAN_CONTROL );
	return ((Val & DPC_CHAN_CONTROL_KA_ENABLE) ? true : false);
}


void DPCPinControl::FailureEnable ( void )
{
    unsigned short val  = DPC_CHAN_CONTROL_FAIL_ENABLE;
    unsigned short mask = DPC_CHAN_CONTROL_FAIL_MASK;

	((DPCBase *)GetBaseBoard())->SetMaskedPinReg(m_pinNumber, DPC_CHAN_CONTROL, val, mask);
    ShadowPinFailMasked(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, FALSE);
}

void DPCPinControl::FailureDisable (void)
{
    unsigned short val  = DPC_CHAN_CONTROL_FAIL_DISABLE;
    unsigned short mask = DPC_CHAN_CONTROL_FAIL_MASK;

	((DPCBase *)GetBaseBoard())->SetMaskedPinReg(m_pinNumber, DPC_CHAN_CONTROL, val, mask);
    ShadowPinFailMasked(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, TRUE);
}

void DPCPinControl::SetPinControl ( const DDP_PIN_VALUE pinValue, const int setValue )
{
    unsigned short val;
    unsigned short mask;

	ShadowPinControl(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, pinValue, setValue);
	
	if (setValue == 0)
	{
		// clear only the specified control bit

		val = 0;

	    switch (pinValue) {
	    case DDP_DATA_LOW:
	        mask = DPC_CHAN_DATA_LOW;
	        break;
	    case DDP_DATA_HIGH:
	        mask = DPC_CHAN_DATA_HIGH;
	        break;
	    case DDP_DRIVER_OFF:
	        mask = DPC_CHAN_DRIVER_OFF;
	        break;
	    case DDP_DRIVER_ON:	
	        mask = DPC_CHAN_DRIVER_ON;
			break;
	    case DDP_LOAD_OFF:
		    mask = DPC_CHAN_LOAD_OFF;
			break;
	    case DDP_LOAD_ON:
	        mask = DPC_CHAN_LOAD_ON;
	        break;
		case DDP_DRIVER_TERMINATE:
			mask = DPC_CHAN_LOAD_ON;
			break;
	    default:
	        return;
	    }
	}
	else {
	    switch (pinValue) {
		// set the specified bit and clear the opposite one
		// bit mask should have both, so one bit will set and
		// another cleared
	    case DDP_DATA_LOW:
	        val = DPC_CHAN_DATA_LOW;
	        mask = val  | DPC_CHAN_DATA_HIGH;
	        break;
	    case DDP_DATA_HIGH:
	        val = DPC_CHAN_DATA_HIGH;
	        mask = val | DPC_CHAN_DATA_LOW;
	        break;
	    case DDP_DRIVER_OFF:
	        val = DPC_CHAN_DRIVER_OFF;
	        mask = val | DPC_CHAN_DRIVER_ON;
	        break;
	    case DDP_DRIVER_ON:	
	        val = DPC_CHAN_DRIVER_ON;
	        mask = val | DPC_CHAN_DRIVER_OFF;
			break;
	    case DDP_LOAD_OFF:
	        val = DPC_CHAN_LOAD_OFF;
	        mask = val | DPC_CHAN_LOAD_ON;
			break;
	    case DDP_LOAD_ON:
	        val = DPC_CHAN_LOAD_ON;
	        mask = val | DPC_CHAN_LOAD_OFF;
	        break;
		case DDP_DRIVER_TERMINATE:
	        val = DPC_CHAN_LOAD_ON;
	        mask = val | DPC_CHAN_LOAD_OFF;
	        break;
	    default:
	        return;
	    }
	}

   
	((DPCBase *)GetBaseBoard())->SetMaskedPinReg 
        (m_pinNumber, DPC_CHAN_SCAN, val, mask);

}


const int DPCPinControl::GetShadowPinControl ( const DDP_PIN_VALUE pinValue )
{
	int value;
	GetShadowedPinControl(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, pinValue, &value);
	return value;
}




const unsigned int DPCPinControl::GetFailCounter ( void )
{
    unsigned short regHi= 0;
    unsigned short regLo= 0;
    unsigned int result = 0;

	((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_FCOUNTER_ADDR, m_pinNumber & 0xF);

	regHi = ((DPCBase *)GetBaseBoard())->GetReg(DPC_HRAM_FCOUNTER_HI);
	regLo = ((DPCBase *)GetBaseBoard())->GetReg(DPC_HRAM_FCOUNTER_LO);
	
	result = (regHi << 16) + regLo;
    ShadowPinFailCount(((DPCBase*) GetBaseBoard())->GetSlotNum(), m_pinNumber, result);
	return result;
}
//DPC2
//DPC2
void DPCPinControl::SetDCLTmTerm ()
{
	((DPCBase *)GetBaseBoard())->SetMaskedPinReg(m_pinNumber, DPC2_DCL_CONTROL, DPC2_DCL_CONTROL_TMSEL, DPC2_DCL_CONTROL_TMSEL);
}		

