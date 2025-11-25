/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// FIFO Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "Hcovi/HcoviIDriver.h"  //Required for W/R to registers


bool TestFIFO (UINT slot)
{
    //  FIFO readback
    //	(W) FIFO Empty(reset), FIFO Not Empty, FIFO Not Full, FIFO Full
    //	(R) FIFO Not Empty, FIFO Empty

	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
	int i, error_count = 0;
    int channel = 0; // for board test

    tester->DLogTestTitle("hcovi_ck: FIFO");

	hcovi->BoardInit (slot);
	WaitmSec (10);

		// start of pattern readback testing
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x1140);  // reset FIFO 
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		for (i = 0, wdata = 0x0 ; i < 4096 ; i++, wdata++)  // address = data 
		{
			hcovi->WriteRegister (slot, HV_ADC_DIAGNOSTICS, wdata);	
			hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x01C0); // clock fifo
			hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		}

		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0040); // disable diag reg
		hcovi->ClearPipeLine(slot, HV_DATAFIFO);  // First Piped read throw away
		sprintf (comment, "Addr 0x%x, Error", HV_DATAFIFO);

		error_count = 0;

		for (i = 0, wdata = 0x0 ; i < 4095 ; i++, wdata++) 
		{
			hcovi->ReadRegister (slot, HV_DATAFIFO, &rdata, FALSE);
			if ((wdata != rdata) && (error_count < 20))
			{
				error_count++;
				passFlag &= tester->DLog (HCOVICHK_AUTONUM, "FIFO Readback", rdata, wdata, wdata, U_HEX16, comment, slot, channel);          
			}
		}

		if (passFlag)
		{
			tester->DLog (HCOVICHK_AUTONUM, "FIFO 4K Readback", passFlag, TRUE, TRUE, U_BOOL, NULL, slot, channel);
		}


		// Reset FIFO testing
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x1140);  // reset FIFO 
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0040); // disable diag reg
		hcovi->ClearPipeLine(slot, HV_DATAFIFO);  // First Piped read throw away
		sprintf (comment, "Addr 0x%x, Error", HV_DATAFIFO);

		error_count = 0;

		for (i = 0, wdata = 0x0 ; i < 4095 ; i++, wdata++) 
		{
			hcovi->ReadRegister (slot, HV_DATAFIFO, &rdata, FALSE);
			if ((rdata != 0x0000) && (error_count < 20))
			{
				error_count++;
				passFlag &= tester->DLog (HCOVICHK_AUTONUM, "FIFO Reset", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);          
			}
		}

		if (passFlag)
		{
			tester->DLog (HCOVICHK_AUTONUM, "FIFO Reset", passFlag, true, true, U_BOOL, NULL, slot, channel);
		}



		// start of FIFO control testing
		sprintf (comment, "Addr 0x09");	
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x1140);  // reset FIFO 
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);  //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Write FIFO Empty", rdata, 0x2140, 0x2140, U_HEX16, comment, slot, channel);

		hcovi->WriteRegister (slot, HV_ADC_DIAGNOSTICS, 0x0);	
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0000)
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);  //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Write FIFO Not Empty", rdata, 0x0140, 0x0140, U_HEX16, comment, slot, channel);

		for (i = 0; i < 4094; i++)
		{
			hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0001 - 0x4094)
			hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		}
		hcovi->ReadRegister( slot, HCOVI_CONTROL_STATUS, &rdata);  //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Write FIFO Not Full", rdata, 0x0140, 0x0140, U_HEX16, comment, slot, channel);
		
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x4095)
		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0140);
		hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);  //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Write FIFO Full", rdata, 0x1140, 0x1140, U_HEX16, comment, slot, channel);

		hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0040); // disable diag reg
		for (i = 0, wdata = 0x0 ; i < 4095; i++, wdata++) 
		{
			hcovi->ReadRegister(slot, HV_DATAFIFO, &rdata, FALSE);
		}
		hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);  //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Read FIFO Not Empty", rdata, 0x1040, 0x1040, U_HEX16, comment, slot, channel);

		hcovi->ReadRegister (slot, HV_DATAFIFO, &rdata, FALSE);
		hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata); //, FALSE);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Read FIFO Empty", rdata, 0x3040, 0x3040, U_HEX16, comment, slot, channel);


	hcovi->BoardInit (slot);

	g_passFlag &= passFlag;
	return passFlag;
}
