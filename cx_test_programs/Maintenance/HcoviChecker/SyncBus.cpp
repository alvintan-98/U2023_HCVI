/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// SyncBus Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_SyncBus( UINT slot)
{
	// =========================================================================
	// This test will set the voltage and trigger the measurement using the SYNC
	// Bus trigger lines. All 8 lines will be tested and Modes 2 and 3 will be 
	// tested.
	// ========================================================================= 
	char comment[512];
	BOOL passFlag = TRUE;
	double measured1;
	int i, j;
	double f_val, exp_val;
	int fv_chan = HCOVI_CHAN1;
	int samples;
	double results[64];
	UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("hcovi_ck: Sync Bus");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		hcovi->SetCompensation( slot, fv_chan, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		hcovi->SetVoltage (slot, fv_chan, 0.0, 0.0025, -0.0025, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
		hcovi->GateOn(slot, fv_chan);
		WaitmSec (3);
		hcovi->SetMeasure( slot, fv_chan, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_8V);

		hcovi->MeasureSetup(slot, fv_chan,HCOVI_ASYNC_TRIGGER,1,5.04e-6,(SYNCBUS_LINE)(0),TRUE);
		tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (0));
		hcovi->WaituSec(100);

		for (i = 1, f_val = -2.0 ; i <= 8 ; i++, f_val = f_val + 1.4)
		{
			hcovi->SetVoltage( slot, fv_chan, f_val, 0.0025, -0.0025, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
			WaitmSec (3);

			hcovi->MeasureSetup(slot,fv_chan,HCOVI_ASYNC_TRIGGER,1,5.04e-6,(SYNCBUS_LINE)(i-1),TRUE);

			// Pulse appropriate CPU Trigger Register Bit
            tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));

			hcovi->WaituSec(100);

			hcovi->ReadMeasured( slot, &measured1, 1);

			exp_val = f_val;
			sprintf(comment,"SyncBus Line %d", i);
			passFlag &= tester->DLog( HCOVICHK_AUTONUM,"SyncBus Mode 2",measured1,exp_val-0.5,exp_val+0.5,U_V,comment, slot, fv_chan);
        }

		for (i = 1, f_val = 8.0 ; i <= 8 ; i++, f_val = f_val - 1.4)
		{
			hcovi->SetVoltage( slot, fv_chan, f_val, 0.0025, -0.0025, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
			WaitmSec (3);

			samples = 5;
			hcovi->MeasureSetup(slot,fv_chan,HCOVI_SYNC,samples,5.04e-6,(SYNCBUS_LINE)(i-1),TRUE);

			// Pulse appropriate CPU Trigger Register Bit
			for (j = 1 ; j <= samples ; j++) 
            {
                tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));
				hcovi->WaituSec(100);
			}

			hcovi->ReadMeasured( slot, results, samples);

			exp_val = f_val;
			sprintf(comment,"SyncBus Line %d", i);
			passFlag &= tester->DLog( HCOVICHK_AUTONUM,"SyncBus Mode 3",results[0],exp_val-0.5,exp_val+0.5,U_V,comment, slot, fv_chan);


		}		

		hcovi->SetVoltage( slot, fv_chan, 0.0, 0.0025, -0.0025, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
		hcovi->GateOff(slot, fv_chan);
		hcovi->WaituSec (200);

	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}

