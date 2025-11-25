//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************


//**************************************************************************
// PROJECT:     CX
// FILE:		DPCCRef.cpp
//
// USAGE:       Low level pin card driver
//
// PURPOSE:		Voltage levels
//**************************************************************************
#include "DpcCRef.h"
#include "DpcBase.h"

#include "../../Dpc/DpcIDriver.h"

//**************************************************************************
// FUNCTION:    
//
// PARAMETERS:
//
// RETURN VALUE:
//
// PRECONDITIONS:
//
// POSTCONDITIONS:
//
// PURPOSE:
//
//**************************************************************************

static	DpcPinReg refRegTbl[] = {
		DPC_CHAN_VIH, DPC_CHAN_VIL, DPC_CHAN_VOH, DPC_CHAN_VOL,
		DPC_CHAN_IOH, DPC_CHAN_IOL, DPC_CHAN_VC, 
		DPC_CHAN_VS, DPC_CHAN_SH_CONTROL,
};

static	DpcPinReg refRegTbl2[] = {
		DPC2_CHAN_VIH, DPC2_CHAN_VIL, DPC2_CHAN_VOH, DPC2_CHAN_VOL,
		DPC2_CHAN_IOH, DPC2_CHAN_IOL,DPC2_CHAN_VC, DPC2_CHAN_VS,
		DPC2_CHAN_VTT, DPC2_CHAN_CLH, DPC2_CHAN_CLL, DPC2_CHAN_PPMU_FV_FI,
		DPC2_CHAN_PPMU_CLH, DPC2_CHAN_PPMU_CLL,	
		DPC2_CHAN_PPMU_TH_MAX, DPC2_CHAN_PPMU_TH_MIN, DPC2_CHAN_PPMU_VIOS		
};

// Reference Control

void DPCChanRef::SetBits ( const int pin, const DDP_REF ref, const register_t dacBits )
{
	unsigned short reg;

	if (((DPCBase*) GetBaseBoard())->IsDPC2()) {
		reg = refRegTbl2[ref];
		if (ref == DDP_VS)
			((DPCBase *)GetBaseBoard())->SetPinReg(0, reg, dacBits);//we dont need to make a shift in this case
		else
			((DPCBase *)GetBaseBoard())->SetPinReg(pin, reg, dacBits);

	} else {
		reg = refRegTbl[ref];
	    ((DPCBase *)GetBaseBoard())->SetPinReg(0,DPC_CHAN_SH_CONTROL, 0);
		if (ref == DDP_VS)
			((DPCBase *)GetBaseBoard())->SetPinReg(0, reg, dacBits);//we dont need to make a shift in this case
		else
			((DPCBase *)GetBaseBoard())->SetPinReg(pin, reg, dacBits);

		((DPCBase *)GetBaseBoard())->SetPinReg(0,DPC_CHAN_SH_CONTROL, 1);
	}

}

void DPCChanRef::SetValue ( const int pin, const DDP_REF ref, 
                           const double value, const BOOL calFlag )
{
	ShadowRefValue(((DPCBase*) GetBaseBoard())->GetSlotNum(), pin, ref, value);
	unsigned short dacBits;
    double calVal;
// aplly cal factors first
    if (calFlag && (ref != DDP_VS)) {
        calVal = ApplyCal (pin, ref, value);
    }
    else {
        calVal = value;
    }
// convert reference value to bits

    dacBits = CvtValueToBits (pin, ref, calVal);

// set reference memory

    SetBits (pin, ref, dacBits);
}


const register_t DPCChanRef::CvtValueToBits ( const int pin, const DDP_REF ref, const double value )
{
    unsigned short bits;
	PPMU_FORCE_MODE mode;

	if ( ((DPCBase*) GetBaseBoard())->IsDPC2() ) {
		if ( (ref == DDP_IOH) || (ref == DDP_IOL) ) {
			bits = CvtCurrentToBits2 (value);
		} else if ( (ref == DDP_PPMU_FV_FI) || (ref == DDP_PPMU_TH_MAX) || (ref == DDP_PPMU_TH_MIN) ) {
			GetShadowedPpmuFmode(((DPCBase*) GetBaseBoard())->GetSlotNum(), pin, &mode);
			if ( mode == PPMU_FORCE_VOLTAGE) {
				bits = CvtVoltsToBits2(value);
			} else {
				bits = CvtVoltsToBits2(value*DDP_PPMU_Res);
			}
		} else {
	        bits = CvtVoltsToBits2(value);
		}
	} else {
		if ((ref == DDP_IOH) || (ref == DDP_IOL)) {
			bits = CvtCurrentToBits (value);
		} else {
	        bits = CvtVoltsToBits(value);
		}
	}
    return bits;
}

const unsigned short DPCChanRef::CvtVoltsToBits( const double volts)
{
    double dVal;
    dVal = ((volts + DDP_REFMinV)*DDP_REFNCodes)/DDP_REFRangeV;
	return (unsigned short) dVal;
}


const unsigned short DPCChanRef::CvtCurrentToBits(const double current)
{
    double Res = (6.49*1000), volts;
    unsigned short sBits;

    volts = current * Res / 20;
    sBits = CvtVoltsToBits(volts);

    return sBits;
}

const double DPCChanRef::ApplyCal (const int pin, const DDP_REF ref, const double volts)
{
    return ApplyReferenceCal (((DPCBase*) GetBaseBoard())->GetSlotNum(), pin, ref, volts);
}

//dpc2 bits

const unsigned short DPCChanRef::CvtVoltsToBits2( const double volts)
{
	double dVal;
    dVal = ((volts + DDP_REFMinV2)*DDP_REFNCodes2)/DDP_REFRangeV2;
	return (unsigned short)dVal;
}

const unsigned short DPCChanRef::CvtCurrentToBits2(const double current)
{
	return CvtVoltsToBits2(current * DDP_DCL_Res);
}

