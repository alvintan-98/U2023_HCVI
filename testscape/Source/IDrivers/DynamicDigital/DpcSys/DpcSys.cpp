//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************
#include "../Include/DpcSys.h"

//**************************************************************************
// PROJECT:     CX
// FILE:		Dpc.cpp
//
// USAGE:		Low level pin card driver    
//              
// PURPOSE:		Board Init (known state), SyncBus control
//**************************************************************************

DpcSys::DpcSys()
{
	int k;

	baseBrd.AssignSlot ( 1 );
	
	_SVM.SetBaseBoard ( &baseBrd );
	_LVM.SetBaseBoard ( &baseBrd );
	_HRAM.SetBaseBoard ( &baseBrd );
	_SRAM.SetBaseBoard ( &baseBrd );
	_RRAM.SetBaseBoard ( &baseBrd );
	_ARAM.SetBaseBoard ( &baseBrd );
	_PEControl.SetBaseBoard ( &baseBrd );
	_PEMeasure.SetBaseBoard ( &baseBrd );
	_ChanRef.SetBaseBoard   ( &baseBrd );

	for (k=0; k<NUM_PINS_PER_BOARD; k++) {
		_Dpin[k].SetBaseBoard ( &baseBrd );
		_Dpin[k].SetPinNumber (k);
	}
}

DpcSys::DpcSys(int slot)
{
	int k;

	baseBrd.AssignSlot (slot);
	
	_SVM.SetBaseBoard ( &baseBrd );
	_LVM.SetBaseBoard ( &baseBrd );
	_HRAM.SetBaseBoard ( &baseBrd );
	_SRAM.SetBaseBoard ( &baseBrd );
	_RRAM.SetBaseBoard ( &baseBrd );
	_ARAM.SetBaseBoard ( &baseBrd );
	_PEControl.SetBaseBoard ( &baseBrd );
	_PEMeasure.SetBaseBoard ( &baseBrd );
	_ChanRef.SetBaseBoard   ( &baseBrd );

	for (k=0; k<NUM_PINS_PER_BOARD; k++) {
		_Dpin[k].SetBaseBoard ( &baseBrd );
		_Dpin[k].SetPinNumber (k);
	}
}

void DpcSys::Init ( void )
{
	unsigned short    i,j;

    // And the rest of initialization
    // Pulse Reset DPC
    DpcReset ();
	//as long as LVM will be reseted - unload all waveforms

	_ARAM.UndefineAllWaveforms();
	_RRAM.UndefineAllWaveforms();
	_SRAM.UndefineAllWaveforms();
	//
	_LVM.Init();
    // Init the DLL's on the fedex gate arrays on all DPC boards

	_ARAM.Reinit();
	_RRAM.Reinit();
	_SRAM.Reinit();
	_SVM.Reinit();
	_LVM.Reinit();


    for (i=0;i<=3;i++) {
        BaseBoard()->SetPinReg( i*4, DPC_DELAY_LOCKED_LOOP_MIN, VERNIER_MIN);
        BaseBoard()->SetPinReg( i*4, DPC_DELAY_LOCKED_LOOP_MAX, VERNIER_MAX);
    }
   // Set up the levels
    for (i=0;i<NUM_CHANNELS;i++) {
        // Set drive and compare reference voltages
	    ChannelRef()->SetValue (i,DDP_VIL,DDP_VIL_DEFAULT, true);
        ChannelRef()->SetValue (i,DDP_VIH,DDP_VIH_DEFAULT, true);
        // Set sink, source, and commutate reference levels
        ChannelRef()->SetValue (i,DDP_VOL, DDP_VOL_DEFAULT, true);
        ChannelRef()->SetValue (i,DDP_VOH, DDP_VOH_DEFAULT, true);
        // Set sink, source, and commutate reference levels
        ChannelRef()->SetValue (i,DDP_IOH,DDP_IOH_DEFAULT, true);
        ChannelRef()->SetValue (i,DDP_IOL,DDP_IOL_DEFAULT, true);
        ChannelRef()->SetValue (i,DDP_VC,DDP_VC_DEFAULT, true);
        // Set slew reference levels
        ChannelRef()->SetValue (i,DDP_VS,DDP_VS_DEFAULT, true);
		//dpc2
		if ( ((DPCBase*)BaseBoard())->IsDPC2() ) {
		//set initial threshold level for DCL voltage clamps. 
		//set clamp voltages to MAX value for High Clamps and LOW value for LOW clamps. (DUT)
			ChannelRef()->SetValue (i,DDP_CLL,DDP_CLL_DEFAULT, true);
			ChannelRef()->SetValue (i,DDP_CLH,DDP_CLH_DEFAULT, true);
		
		//set initial state for PPMU voltage clamps to OFF and set default threshold voltage levels.
			PEMeasure()->SetClEnable(i, FALSE);

			ChannelRef()->SetValue (i,DDP_PPMU_CLL,DDP_PPMU_CLL_DEFAULT, true);
			ChannelRef()->SetValue (i,DDP_PPMU_CLH,DDP_PPMU_CLH_DEFAULT, true);
		
		//set PPMU GO and NOGO comparators OFF and set appropriate Threshold voltage levels to
		//Maximum for High Go/NoGo Comparator and Minimum for Low Go/NoGo comparator.
			PEMeasure()->SetGnGEnable(i, FALSE);
			ChannelRef()->SetValue (i,DDP_PPMU_TH_MIN,DDP_PPMU_TH_MIN_DEFAULT, true);
			ChannelRef()->SetValue (i,DDP_PPMU_TH_MAX,DDP_PPMU_TH_MAX_DEFAULT, true);

		//set Vos to 4.0 V.
			ChannelRef()->SetValue (i,DDP_PPMU_VIOS,DDP_PPMU_VIOS_DEFAULT, true);

		//set dcl Low Leakage Mode to Normal Operation.
			PEControl()->SetDCLLeak(i, DCL_LEAK_NORMAL);

		}



        // Set up timing
        // Driver Enable Window: start = 0ns; width = 30ns; stop = 30ns
        for (j=0;j<NUM_TIMING_SETS;j++) {
            Dpin(i)->SetTimingValues(j,DDP_HIZ,DDP_HIZ_START_DEFAULT,DDP_HIZ_STOP_DEFAULT,DDCLOCKPERIODDEFAULT, true);
            // Drive Data Window: start = 0ns; width = 30ns; stop = 30ns
            Dpin(i)->SetTimingValues(j,DDP_DRIVE,DDP_DRIVE_START_DEFAULT,DDP_DRIVE_STOP_DEFAULT,DDCLOCKPERIODDEFAULT, true);
            // Compare Window: start = 0ns; width = 30ns; stop = 30ns
            Dpin(i)->SetTimingValues(j,DDP_COMPARE,DDP_COMPARE_START_DEFAULT,DDP_COMPARE_START_DEFAULT,DDCLOCKPERIODDEFAULT, true);
            Dpin(i)->SetTsetNumber(j);
        }
        // Disable keepalive
        Dpin(i)->KeepAliveDisable();
        Dpin(i)->KeepAliveData(DDP_P);

		//Sets the driver to Vil
        Dpin(i)->SetPinControl (DDP_DATA_LOW, 1);
        Dpin(i)->SetPinControl (DDP_DATA_LOW, 0);
		//Sets the driver to Hiz
        Dpin(i)->SetPinControl (DDP_DRIVER_OFF, 1);
        Dpin(i)->SetPinControl (DDP_DRIVER_OFF, 0);
		//Sets the load off
        Dpin(i)->SetPinControl (DDP_LOAD_OFF, 1);
        Dpin(i)->SetPinControl (DDP_LOAD_OFF, 0);
	}
	
	PEMeasure()->SetMeasureI (DDP_I_RANGE_10UA, 0.0, true); 
	PEMeasure()->SetMeasureV (DDP_I_RANGE_10UA, 0.0, true); 
}

void DpcSys::DpcReset ( void )
{
	int i;

	BaseBoard()->SetReg( DPC_SBI_CSR, DPC_SBI_CSR_SWRST ); // DPC control and status register
	BaseBoard()->SetReg( DPC_SBI_CSR, 0x0000 );            // DPC control and status register
	//need to update shadow:
	// Opens all relays
	StiDpcBoard* board = DpcGetTestHeadBoard (BaseBoard()->GetSlotNum());
	if (board)
		board->ResetRegisterShadow();

	ShadowPmuBoardRelay (BaseBoard()->GetSlotNum(), 0, 0xffff);
	int pinNum;
	for (pinNum = 0;pinNum < 16; pinNum++){
		ShadowPmuChannelRelay (BaseBoard()->GetSlotNum(), pinNum, 0, 0xffff);
		// KeepAlive = Disabled
		ShadowPinKa(BaseBoard()->GetSlotNum(), pinNum, false);
		// Format = NRZ
		ShadowPinFormat(BaseBoard()->GetSlotNum(), pinNum, DDP_NRZ);
		// KeepAlive Data = Low
		ShadowPinData(BaseBoard()->GetSlotNum(), pinNum, DDP_L);
		// Clock Select = T0
		ShadowPinClock(BaseBoard()->GetSlotNum(), pinNum, DDP_T0);
	}

	// Disables the TMU bus and clears the configuration
	// Clears the SyncBus configuration and disables the SyncBus
	// Disables levels refresh
	// KeepAlive Tset = 0
	// Multiplex = disabled
	// DLL Min and Max value = 0



	//clear AFR
	HRAM()->ClrAFR ();
	
	for (i=0;i<NUM_CHANNELS;i++) {
		// Disable keepalive
        Dpin(i)->KeepAliveDisable();
        Dpin(i)->KeepAliveData(DDP_P);
		//Sets the driver to Vil
	    Dpin(i)->SetPinControl (DDP_DATA_LOW, 1);
	    Dpin(i)->SetPinControl (DDP_DATA_LOW, 0);
		//Sets the driver to Hiz
	    Dpin(i)->SetPinControl (DDP_DRIVER_OFF, 1);
	    Dpin(i)->SetPinControl (DDP_DRIVER_OFF, 0);
		//Sets the load off
	    Dpin(i)->SetPinControl (DDP_LOAD_OFF, 1);
	    Dpin(i)->SetPinControl (DDP_LOAD_OFF, 0);
	}
	PEMeasure()->SetMeasureI (DDP_I_RANGE_10UA, 0.0, true); 
	PEMeasure()->SetMeasureV (DDP_I_RANGE_10UA, 0.0, true); 
    for (i=0;i<=3;i++) {
        BaseBoard()->SetPinReg( i*4, DPC_DELAY_LOCKED_LOOP_MIN, VERNIER_MIN);
        BaseBoard()->SetPinReg( i*4, DPC_DELAY_LOCKED_LOOP_MAX, VERNIER_MAX);
    }
	BaseBoard()->SetPinReg(0,DPC_CHAN_SH_CONTROL, 1);		// Enable Levels Refresh
}

