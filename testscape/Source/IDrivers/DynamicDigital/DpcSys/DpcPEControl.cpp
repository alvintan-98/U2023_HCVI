//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************

//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcPEControl.cpp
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
#include "DpcPE.h"
#include "DpcBase.h"
#include "../../StepBusIo.h"

//**************************************************************************
//
// FUNCTION:    DPCPEControl::OpenAllRelays
//
// DATE:        
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              Open all pin card relays.
//
//**************************************************************************

// Pin Electronics and Relay Control


void DPCPEControl::SetTMUStartEnable ( unsigned short mask )
{
	((DPCBase *)GetBaseBoard())->SetReg(DPC_TMU_ENABLE, mask);
	ShadowTMUStartEnable(((DPCBase*) GetBaseBoard())->GetSlotNum(), mask);
}

BOOL DPCPEControl::GetTMUStartEnable ( void )
{
	register_t val;
	val = ((DPCBase *)GetBaseBoard())->GetReg(DPC_TMU_ENABLE);
	return ((val & DPC_TMU_START_ENABLE) ? true : false);
}

void DPCPEControl::SetTMUStartSelect ( unsigned short mask )
{
	((DPCBase *)GetBaseBoard())->SetReg(DPC_TMU_SELECT, mask);
	ShadowTMUStartSelect(((DPCBase*) GetBaseBoard())->GetSlotNum(), mask);
}


//DPC2
void DPCPEControl::SetDCLLeak (const int pinNum, DCL_LEAK_MODE val)
{
	if (val == DCL_LEAK_NORMAL)
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_DCL_CONTROL, 0, DPC2_DCL_CONTROL_LLEAK);
	else
		((DPCBase *)GetBaseBoard())->SetMaskedPinReg(pinNum, DPC2_DCL_CONTROL, DPC2_DCL_CONTROL_LLEAK, DPC2_DCL_CONTROL_LLEAK);
}		

