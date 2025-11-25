/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */
#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
//#include "DPCChecker.h"
//#include "DpcExtern.h"
#include "Digital_crosstalk.h"


#ifndef WIN32

#include "../../Source/IDrivers/Ddp/DdpIDriver.h"
#include "../../Source/IDrivers/Dpc/DpcIDriver.h"
#include "../../Source/IDrivers/Ovi/OviIDriver.h"

#include "TraceMessage.h"
#include "DLog.h"

Ddp*        ddp      = NULL;    // Dynamic Digital API object
Dpc*        dpc      = NULL;    // Dynamic Digital Pin Card object
Dsq*        dsq      = NULL;    // Dynamic Digital Sequencer Card object, includes TMU
Ovi*        ovi      = NULL;    
StiTesterApi* tester = NULL;
#endif


double	MCLK_FREQ;



BOOL CheckDigitalCrossTalk(int slot)
{
	char	buff[128];
	int		driver_status = 0,
			test_status = 1,
			i;
	
	
	ddp->Init();

    // disable calibration factors for Pin Card
//		StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
//		if (&dpcBoard)
//			dpcBoard.SetCalibrated(NOT_RUN);

	tester->DLogMode(DLOG_MODE_IMMEDIATE);

	// assign pin card cage slots to pin card unit numbers and then map pins
		driver_status = ddp->MapPinCard(1, slot);
		if (driver_status) {
			TraceMessage ("DPC MapPinCard FAILED", MESSAGE_TYPE_FATAL);
			return FALSE;
		} // if i_status

		// map pins
			for (i = 0; i < 16;i++){
				driver_status = ddp->MapDUTPin (i+1, slot, i+1);
				if(driver_status) {
					TraceMessage ("DPC MapDUTPin FAILED", MESSAGE_TYPE_FATAL);
					return FALSE;
				} // if i_status
			} // for i

	driver_status = ddp->Reset();
	if (driver_status == STISTATUS_ERROR)
		TraceMessage ("DSQ or DPC boards NOT FOUND", MESSAGE_TYPE_FATAL);


	// "Control Loop"
		MCLK_FREQ = 100*1e6;

		ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);


	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(DIGITAL_CROSSTALK_PATTERN_NAME));
		ddp->PatternLoad (buff,DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();
/*
	ddp->SetUserPinControl ("chan2", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan4", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan6", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan8", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan10", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan12", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan14", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan16", DDP_DATA_LOW);
*/

	ddp->BurstEnableAt("start_all");
	ddp->ForceIdle();

	ddp->BurstEnableAt("start_even");
	ddp->ForceIdle();

	ddp->BurstEnableAt("start_odd");
	ddp->ForceIdle();

	ddp->ClearUserPinControl (ALLPINS);
	
	ddp->SetUserPinControl ("chan1", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan2", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan3", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan4", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan5", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan6", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan7", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan8", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan9", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan10", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan11", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan12", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan13", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan14", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan15", DDP_DATA_LOW);
	ddp->SetUserPinControl ("chan16", DDP_DATA_LOW);

	ddp->SetPatternPinControl ("chan1", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan2", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan3", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan4", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan5", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan6", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan7", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan8", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan9", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan10", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan11", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan12", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan13", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan14", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan15", DDP_DATA_LOW);
	ddp->SetPatternPinControl ("chan16", DDP_DATA_LOW);


	ddp->SetRef ("CHAN7",  DDP_VIH, 6.0, CAL_DC_FLAG);	// driver high level

	return true;
} // CheckDigitalCrossTalk
