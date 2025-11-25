//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:        DsqSys.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              
// PRECONDITIONS:       
//              
// POSTCONDITIONS:      
//
// PURPOSE:
//            
//**************************************************************************
#include "DsqSys.h"
#include "../../StepBusIo.h"

DsqSys::DsqSys( )
{
	baseBrd.AssignSlot ( 1 );
	
	SVM()->SetBaseBoard  ( &baseBrd );
	LVM()->SetBaseBoard  ( &baseBrd );
	Control()->SetBaseBoard ( &baseBrd );
	HRAM()->SetBaseBoard ( &baseBrd );
	TMU()->SetBaseBoard  ( &baseBrd );
	SCAN.SetBaseBoard ( &baseBrd );
	WGDG.SetBaseBoard ( &baseBrd );
}

DsqSys::DsqSys(int slot)
{
	baseBrd.AssignSlot ( slot );
	
	SVM()->SetBaseBoard  ( &baseBrd );
	LVM()->SetBaseBoard  ( &baseBrd );
	Control()->SetBaseBoard ( &baseBrd );
	HRAM()->SetBaseBoard ( &baseBrd );
	TMU()->SetBaseBoard  ( &baseBrd );
	SCAN.SetBaseBoard ( &baseBrd );
	WGDG.SetBaseBoard ( &baseBrd );
}

const int DsqSys::Init(void)
{
	_Control.Init();	// init clocks, etc
	_LVM.Reset ();
	_LVM.Init();		// init LVM

	// clear global broadcast regs
	WriteRegister (DDP_GLOB_CTRL_SLOT, DDP_OFFSET_SBI_GLEN_LO, 0);
	WriteRegister (DDP_GLOB_CTRL_SLOT, DDP_OFFSET_SBI_GLEN_LO, 0);

	// Initialize Sync. Bus Controls (not set by hardware reset

	baseBrd.SetReg (DSQ_SBI_SYN_DIR, 0);
	baseBrd.SetReg (DSQ_SBI_SYN_CTRL, 0);
	baseBrd.SetReg (DSQ_SBI_SYN_MST_SEL, 0);
	baseBrd.SetReg (DSQ_SBI_SYN_SLV_SEL, 0);
	baseBrd.SetReg (DSQ_SBI_SYN_TRG_DET, 0);

	//software init, sets memory pointer to 0
	_SVM.Reinit();
	_LVM.Reinit();

    Reset();  //diable breaktraps 

	return 0;
}

// general member functions

void DsqSys::Reset(void)
{
// in case of T0 clock is not running. Also disable break traps and resume
// the free running clock
	baseBrd.SetReg (DSQ_CONTROL_1, (DSQ_CONTROL_1_KA_MODE | DSQ_CONTROL_1_BRKRES));

// Make T0 clock free run with a fast frequency of master clock frequency
// divide by 4
	baseBrd.SetReg (DSQ_CONTROL_2, DSQ_CONTROL_2_FAST_T0);

// isure hardware Reset
	baseBrd.SetReg (DSQ_SBI_CSR, DSQ_SBI_CSR_SWRST);
    baseBrd.SetReg (DSQ_SBI_CSR, 0);
	baseBrd.SetReg(DSQ_CONTROL_1, DSQ_CONTROL_1_KA_EN); //KA is enable
}

//Sync Bus control
