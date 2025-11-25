//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************
//Dec 7, 2000
//	const DDP_PMU_I_RANGE DPCPEMeasure::GetPMUIRange()


//**************************************************************************
// PROJECT:     CX
// FILE:		DpcPEMeasure.cpp
//
// USAGE:		Low level pin card driver    
//
// PURPOSE:		PMU & PPMU Control
//**************************************************************************
#include "DpcPE.h"
#include "DpcBase.h"

#include "../../Dpc/DpcIDriver.h"
#include "../../IDriver.h"

// PMU measure support
//
// It is user's responsibility to open/close ANY relay.

void DPCPEMeasure::SetMeasureI ( const DDP_PMU_I_RANGE	range,		
    	const double voltage, BOOL calFlag )
{
    unsigned short bits, mask;

	switch (range)
	{
		default:
		case DDP_I_RANGE_UNDEF:
		case DDP_I_RANGE_10UA:
			bits = DPC_PMU_RANGE_10UA;
			break;
		case DDP_I_RANGE_100UA:
			bits = DPC_PMU_RANGE_100UA;
			break;
		case DDP_I_RANGE_1MA:
			bits = DPC_PMU_RANGE_1MA;
			break;
		case DDP_I_RANGE_40MA:
			bits = DPC_PMU_RANGE_40MA;
			break;
	}

    bits = bits | DPC_PMU_FORCE_V | DPC_PMU_ENABLE;
    mask = DPC_PMU_RANGE_MASK | DPC_PMU_FORCE_MASK | DPC_PMU_ENABLE;

    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_PMU_CONTROL, bits, mask);
    ShadowPmuForce  (((DPCBase*) GetBaseBoard())->GetSlotNum(), voltage, PMU_MODE_VOLTAGE, range);
    SetPMUFVValue (voltage, calFlag);
}

void DPCPEMeasure::SetMeasureV ( const DDP_PMU_I_RANGE range,
  const double current, BOOL calFlag 	)
{
    unsigned short bits, mask;

	switch (range)
	{
		default:
		case DDP_I_RANGE_UNDEF:
		case DDP_I_RANGE_10UA:
			bits = DPC_PMU_RANGE_10UA;
			break;
		case DDP_I_RANGE_100UA:
			bits = DPC_PMU_RANGE_100UA;
			break;
		case DDP_I_RANGE_1MA:
			bits = DPC_PMU_RANGE_1MA;
			break;
		case DDP_I_RANGE_40MA:
			bits = DPC_PMU_RANGE_40MA;
			break;
	}
    bits = bits | DPC_PMU_ENABLE | DPC_PMU_FORCE_I;
    mask = DPC_PMU_RANGE_MASK | DPC_PMU_FORCE_MASK | DPC_PMU_ENABLE;

    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_PMU_CONTROL, bits, mask);
    ShadowPmuForce  (((DPCBase*) GetBaseBoard())->GetSlotNum(), current, PMU_MODE_CURRENT, range);
    SetPMUFIValue (range, current, calFlag);
}

const double DPCPEMeasure::Measure (BOOL calFlag, BOOL CM_CalFlag)
{
    DDP_PMU_I_RANGE range;
	unsigned short measureType;
	unsigned int  i;
    double mVal;

    unsigned short cBits = (((DPCBase *)GetBaseBoard())->GetReg(DPC_PMU_CONTROL));
    if( (cBits & DPC_PMU_FORCE_I) == 0) {		// force V, measure I
        measureType = (unsigned short)(cBits & DPC_PMU_RANGE_MASK);
    }
    else {
        measureType = DPC_RANGE_VOLTS;				// force I, measure V
    }
    // start measure
    ((DPCBase *)GetBaseBoard())->SetReg(DPC_PMU_STATUS, DPC_PMU_START_CONVERT);

    // wait for measure, timeout is based on appr. 1 uS per register read, 100 mS overall
	i = 0;
    while ((!(((DPCBase *)GetBaseBoard())->GetReg(DPC_PMU_STATUS) & DPC_PMU_MEASURE_BUSY)) && (i<=100000) && (StiIDriver::IsEmulating() == FALSE))
    {
		i++;
        // usleep (10);
    }
    // read value
    unsigned short adcBits = GetPMUData();
	// Check for time out
	if (i>=100000) {
		perror("DPCPEMeasure::Measure TIMEOUT");
		mVal = 0.0;
        ShadowPmuMeasure(((DPCBase*) GetBaseBoard())->GetSlotNum(), mVal);
		return mVal;
	}
    // convert to voltage or current and apply cals
    if (measureType == DPC_RANGE_VOLTS) {
//TBD        mVal = CvtBitsToVolts (adcBits);
		mVal = ((double(adcBits ^ 0x8000) * 20)/65536) -10;
        if (calFlag) {
            mVal = ApplyCalMeasureVolts (mVal);
        }
    }
    else {
		switch (measureType)
		{
			case DPC_PMU_RANGE_10UA:
				range = DDP_I_RANGE_10UA;
				break;
			case DPC_PMU_RANGE_100UA:
				range = DDP_I_RANGE_100UA;
				break;
			case DPC_PMU_RANGE_1MA:
				range = DDP_I_RANGE_1MA;
				break;
			case DPC_PMU_RANGE_40MA:
				range = DDP_I_RANGE_40MA;
				break;
			default:
				range = DDP_I_RANGE_UNDEF;
		}
        mVal = CvtBitsToCurrent (range, adcBits);
        if (calFlag) {
            mVal = ApplyCalMeasureCurrent (range, mVal);
			if (CM_CalFlag)
				mVal = ApplyCMCalMeasureCurrent (range, mVal, GetShadowPmuForce(((DPCBase*) GetBaseBoard())->GetSlotNum()));
        }
    }
    ShadowPmuMeasure(((DPCBase*) GetBaseBoard())->GetSlotNum(), mVal);
    return mVal;
}


const register_t DPCPEMeasure::GetPMUData ( void )
{
    return(((DPCBase *)GetBaseBoard())->GetReg(DPC_PMU_DATA));
}



void DPCPEMeasure::SetPMUFVBits ( register_t dacBits )
{
    ((DPCBase *)GetBaseBoard())->SetReg(DPC_PMU_FV_LEVEL, dacBits);
}

void DPCPEMeasure::SetPMUFIBits ( register_t dacBits )
{
    ((DPCBase *)GetBaseBoard())->SetReg(DPC_PMU_FI_LEVEL, dacBits);
}

void DPCPEMeasure::SetPMUFVValue ( double	volts, BOOL calFlag)
{
    double calVolts;
    unsigned short dacBits;

    if (calFlag) {
        calVolts = ApplyCalForceVolts (volts);
    }
    else {
        calVolts = volts;
    }
    dacBits = CvtVoltsToBits (calVolts);
    SetPMUFVBits (dacBits);
	return;
}


void DPCPEMeasure::SetPMUFIValue (const DDP_PMU_I_RANGE range, double current, BOOL calFlag )
{
    double calVal;

	if (calFlag)
        calVal = ApplyCalForceCurrent (range, current);
    else
        calVal = current;

    unsigned short bits = CvtCurrentToBits (range, calVal);
    SetPMUFIBits (bits);
}

const double DPCPEMeasure::ApplyCalForceVolts( const double volts )
{
    return ApplyPmuCalForce(((DPCBase*) GetBaseBoard())->GetSlotNum(), DDP_I_RANGE_UNDEF, volts);
}

const double DPCPEMeasure::ApplyCalForceCurrent (const DDP_PMU_I_RANGE range, const double current )
{
    return ApplyPmuCalForce(((DPCBase*) GetBaseBoard())->GetSlotNum(), range, current);
}

const double DPCPEMeasure::ApplyCalMeasureVolts( const double volts )
{
    return ApplyPmuCalMeasure(((DPCBase*) GetBaseBoard())->GetSlotNum(), DDP_I_RANGE_UNDEF, volts);
}

const double DPCPEMeasure::ApplyCalMeasureCurrent (const DDP_PMU_I_RANGE range, const double current )
{
    return ApplyPmuCalMeasure(((DPCBase*) GetBaseBoard())->GetSlotNum(), range, current);
}

const double DPCPEMeasure::ApplyCMCalMeasureCurrent (const DDP_PMU_I_RANGE range, const double current, const double volts )
{
    return ApplyPmuCMCalMeasure(((DPCBase*) GetBaseBoard())->GetSlotNum(), range, current, volts);
}


const unsigned short DPCPEMeasure::CvtVoltsToBits( const double volts)
{
    double dVal;
    unsigned short sVal;

    dVal = ((volts + DDPMUMinV)*DDPMUNCodes)/DDPMURangeV;

    sVal = (unsigned short) dVal;

	return sVal;
}

const unsigned short DPCPEMeasure::CvtCurrentToBits(const DDP_PMU_I_RANGE range, const double current)
{
    double RSense, dValV, dBits;
    unsigned short sBits;

    switch (range) {
    case DDP_I_RANGE_10UA:
        RSense = 200000;
        break;
    case DDP_I_RANGE_100UA:
        RSense = 20000;
        break;
    case DDP_I_RANGE_1MA:
        RSense = 2000;
        break;
    case DDP_I_RANGE_40MA:
        RSense = 49.9;
        break;
    default:
        return 0;
    }

    dValV = current * (4*RSense);
    dBits = ((dValV+DDPMUFIRangeV) * DDPMUNCodes) / (2*DDPMUFIRangeV);
    sBits = (unsigned short)dBits;

    return sBits;
}

const double DPCPEMeasure::CvtBitsToCurrent ( const DDP_PMU_I_RANGE range, 
                                             const unsigned short bits)
{
    double RSense, dValV, dValC;
    switch (range) {
    case DDP_I_RANGE_10UA:
        RSense = 200000;
        break;
    case DDP_I_RANGE_100UA:
        RSense = 20000;
        break;
    case DDP_I_RANGE_1MA:
        RSense = 2000;
        break;
    case DDP_I_RANGE_40MA:
        RSense = 49.9;
        break;
    default:
        return 0;
    }
	dValV = ((double(bits ^ 0x8000) * 20)/65536) -10;

    dValC = dValV/(4*RSense);

    return dValC;
}

//DPC2 PPMU Control
//Page 0x7, Direct Address: 0x1X1, PPMU Control Register

//Bit 00	DISABLE_N   
//DISABLE_N = 0 : Go,NoGos disabled.   
//DISABLE_N = 1 : Go,NoGos enabled.
void DPCPEMeasure::SetGnGEnable (const int pinNum, BOOL val)
{
	if (val)
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_PPMU_C0NTROL, DPC2_PPMU_CONTROL_DISABLE_N, DPC2_PPMU_CONTROL_DISABLE_N);
	else
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_PPMU_C0NTROL, 0, DPC2_PPMU_CONTROL_DISABLE_N);
}		


//Bit 01	HI_ZMSR_N	
//HI_ZMSR_N = 0 : Measure tri-stated.   
//HI_ZMSR_N = 1 : Measure enabled.


//Bit 03	CLenable	
//Clenable = 0 : Disables Force voltage clamps.   
//Clenable = 1 : Enables Force voltage clamps. 
void DPCPEMeasure::SetClEnable (const int pinNum, BOOL val)
{
	if (val)
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_PPMU_C0NTROL, DPC2_PPMU_CONTROL_CLENABLE, DPC2_PPMU_CONTROL_CLENABLE);
	else
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_PPMU_C0NTROL, 0, DPC2_PPMU_CONTROL_CLENABLE);
}		

