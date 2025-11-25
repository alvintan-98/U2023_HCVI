/*
The actual test progression
*/

#include "MSVSDefs.h"
#include "StdAfx.h"
#include "TestExecApi.h"
#include "DPCLinear.h"
//#include <stdio.h>
//#include <sys/timeb.h>
//#include <time.h>

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif

void main_perform_testing(void)
{
	testparams *tp;
	tp = new testparams;


	
	char charbuf [128];	
	char timeStr[64];
	time_t ltime; 
	time( &ltime );
	sprintf (timeStr, "%d", ltime);

	UINT slot= DPCSLOT;
	UINT box = 27;
	char serialStr[32];

	StiFlashHeader	bi_eeprom;
	ddp->ReadEEPromHeader(DPCSLOT, bi_eeprom); 
	sprintf(serialStr,"%s",  bi_eeprom.GetSerialNumber());
	tp->serialNumString = serialStr;
	////////////////////////////////////////////////////////////////////////////////////////////////////////		
	ddp->PatternLoad (DPC_VERNIER_LINEAR_PATTERN);
	ddp->PatternCurrent (DPC_VERNIER_LINEAR_PATTERN);
	dd_init();

	tp->slot = slot;
	SETDSQREG( dsq, DSQSLOT, DSQ_SBI_CSR, 0x4 );	// Enable T0, A0, & A1 clocks at DUT site (Slot is overiden for Sequencer Register writes
	tp->vih =  2.4 * 0.65;	// For the Wavetek MAX +/-1.3V on any input... 50 ohm Z /_\ 2V p.p  0V DC offset.
	tp->vil = 0;
	tp->voh = 1;
	tp->vol = 1;
	tp->ioh = .020;
	tp->iol = .020;
	tp->vc = 0.0;
	tp->ACCal = false;
	tp->DCCal = true;
	
	// Initial setup for all measurements
	tp->mclock_freq = 100* 1e6;
	tp->mclk_period = 1/tp->mclock_freq;
	tp->t0_divider[0] = 5;
	tp->c0_divider[0] = 5;
	tp->c0_period = tp->mclk_period * tp->c0_divider[0];
	tp->t0_period = tp->c0_period   * tp->t0_divider[0];
	tp->clock_set = DDP_T0;
	/////////////////////////////////////////////////////	
	tp->DrvStart = (4 * tp->mclk_period);
	tp->DrvEnd =	( 16 * tp->mclk_period); 
	tp->DrvEnabStart = (2 *	tp->mclk_period);
	tp->DrvEnabEnd = (24 * tp->mclk_period);
	tp->CmpStart = 0;
	tp->CmpEnd = 0;
	/////////////////////////////////////////////////////
	tp->incremental = 160* 1e-12;
	tp->stationaryEdge = (16 * tp->mclk_period);
	tp->sweep_start_val = (4 * tp->mclk_period);
	tp->sweep_end_val = (7 * tp->mclk_period);
	/////////////////////////////////////////////////////
	tp->format = DDP_RZ;
	tp->BurstAt = "drive_vernier_high";
	tp->VernierSelected = DRV_START_RISING_VER;
	tp->waveCrestMeasureType = ":ACQ:FUNCTPD++";
	/////////////////////////////////////////////////////	
	char say_it[256];
	int edge_type, channel;
	for (channel =0; channel <=15; channel ++)
	{	sprintf (say_it, "Move To Channel %i", channel);
		tester->PromptBox(say_it,PB_OK);
		tp->channel = channel;
		for (edge_type = DRV_START_RISING_VER ; edge_type <= DRV_DISABLE_VER; edge_type++)
		{		tp->VernierSelected =  (VERNIER_TYPE)edge_type;
				switch  (tp->VernierSelected)
				{
					case 	DRV_START_RISING_VER:
							////////////////////////////////////////////////////////
							// START RISING DELAY VERNIER LINEAR TEST 
							// (Drive enable is always activated for entire span)
							// RZ format, absolute time is in reference to T0 on the backplane.
							//
							//^						   ^   ( ^=T0 boundry )
							//_____|````````````|_______
							//	   ^start       ^end	(end edge is zeroed for full iteration)
							//     |||||| > moving start edge 
							// 
							/////////////////////////////////////////////////////
							
							//tp->format = DDP_RZ;
							tp->format = DDP_CLKE;
							tp->stationaryEdge = (16 * tp->mclk_period);
							tp->sweep_start_val = (4 * tp->mclk_period);
							tp->sweep_end_val = (7 * tp->mclk_period);
							/////////////////////////////////////////////////////
							tp->VernierSelected = DRV_START_RISING_VER;
							tp->trial_description = "DRV_START_RISING_VER";
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD++";
						break;
					case 	DRV_START_FALLING_VER:
							//////////////////////////////////////////////////////////////
							// START FALLING DELAY VERNIER LINEAR TEST (Drive enable is 
							// always activated for entire span)
							//  
							//	RZC format 
							//
							//^							^   ( ^=T0 boundry )
							//````````|__________|````````
							//		  ^start     ^end	    (end edge vernier is zeroed for full iteration)
							//		  ||||||| > moving start edge from 0 to 80 lsb's of vernier 	
							// For each iteration measure from low going edge to high going edge with pulse meter
							/////////////////////////////////////////////////////
							tp->format = DDP_CLKEC;
							//tp->format = DDP_RZC;
							tp->stationaryEdge = (16 * tp->mclk_period);
							tp->sweep_start_val = (4 * tp->mclk_period);
							tp->sweep_end_val = (7 * tp->mclk_period);
							/////////////////////////////////////////////////////	
							tp->format = DDP_RZC;
							tp->VernierSelected = DRV_START_FALLING_VER;
							tp->trial_description = "DRV_START_FALLING_VER";
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD+-";
						break;
					case 	DRV_END_RISING_VER:
							////////////////////////////////////////////////////////////
							// END RISING DELAY VERNIER LINEAR TEST  (Drive enable is always activated for entire span)
							// RZC format 
							//
							//^							^   ( ^=T0 boundry )
							//````````|__________|`````````
							//		  ^start     ^end	    (start edge vernier is zeroed for full iteration)
							//					 ||||||| > moving end edge from 0 to 80 lsb's of vernier 	
							// For each iteration measure from low going edge to high going edge with pulse meter
							/////////////////////////////////////////////////////
							tp->format = DDP_RZC;
							tp->stationaryEdge = (4 * tp->mclk_period);
							tp->sweep_start_val = (16 * tp->mclk_period);
							tp->sweep_end_val = (19 * tp->mclk_period);
							/////////////////////////////////////////////////////	
							tp->format = DDP_RZC;
							tp->VernierSelected = DRV_END_RISING_VER;
							tp->trial_description = "DRV_END_RISING_VER";
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD++";
							/////////////////////////////////////////////////////
						break;
					case 	DRV_END_FALLING_VER:
							//////////////////////////////////////////////////////////
							// END FALLING DELAY VERNIER LINEAR TEST 
							// (Drive enable is always activated for entire span)
							// RZ format, absolute time is in reference to T0 on the backplane.
							//
							//^						^   ( ^=T0 boundry )
							//_____|````````|______
							//	   ^start   ^end		(start edge is zeroed for full iteration)
							//				||||||| > moving end edge 
							// 
							/////////////////////////////////////////////////////
							tp->format = DDP_RZ;
							tp->stationaryEdge = (4 * tp->mclk_period);
							tp->sweep_start_val = (16 * tp->mclk_period);
							tp->sweep_end_val = (19 * tp->mclk_period);
							/////////////////////////////////////////////////////
							tp->format = DDP_RZ;
							tp->VernierSelected = DRV_END_FALLING_VER;
							tp->trial_description = "DRV_END_FALLING_VER";
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD+-";
							break;
					case 	DRV_ENABLE_VER:
							//////////////////////////////////////////////////////////////////////////////////////////////////////////
							// enable Delay vernier Linear test ( Drive start already enabled )
							// CLKE format
							//^										^	( ^=T0 boundry )
							//________________/`````````|________________
							//	     ^start  ^enable    ^drive end    ^disable     (drive end vernier is zeroed for full iteration)
							//				  |||||| > moving enable edge from 0 to 80 lsb's of vernier		
							// For each iteration measure from high going edge to low going edge
							tp->DrvStart = (2 * tp->mclk_period);
							tp->DrvEnd =	( 16 * tp->mclk_period); 
							tp->DrvEnabStart = (7 *	tp->mclk_period);
							tp->DrvEnabEnd = (24 * tp->mclk_period);
							tp->CmpStart = 0;
							tp->CmpEnd = 0;
							///////////////////////////////////////////////////////
							tp->format = DDP_CLKE;
							tp->stationaryEdge = (4 * tp->mclk_period);
							tp->sweep_start_val = (16 * tp->mclk_period);
							tp->sweep_end_val = (19 * tp->mclk_period);
							///////////////////////////////////////////////////////
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD++";
							tp->trial_description = "DRV_ENABLE_VER";
							tp->VernierSelected = DRV_ENABLE_VER; 
						break;
					case 	DRV_DISABLE_VER:
							//////////////////////////////////////////////////////////////////////////////////////////////////////////
							// enable Delay vernier Linear test ( Drive start already enabled )
							// CLKE format
							//^										^	( ^=T0 boundry )
							//___________|`````````\_______________
							//	^enable  ^start    ^disable    ^drive end     (drive end vernier is zeroed for full iteration)
							//				        |||||| > moving disable edge from 0 to 80 lsb's of vernier		
							// For each iteration measure from high going edge to low going edge
							// Current Source is activated - 20 mA at VC equal to Drive low voltage to produce falling edge certainty
							tp->DrvStart = (7 * tp->mclk_period);
							tp->DrvEnd =	( 24 * tp->mclk_period); 
							tp->DrvEnabStart = (2 *	tp->mclk_period);
							tp->DrvEnabEnd = (16 * tp->mclk_period);
							tp->CmpStart = 0;
							tp->CmpEnd = 0;
							///////////////////////////////////////////////////////
							tp->format = DDP_CLKE;
							tp->stationaryEdge = (4 * tp->mclk_period);
							tp->sweep_start_val = (16 * tp->mclk_period);
							tp->sweep_end_val = (19 * tp->mclk_period);
							////////////////////////////////////////////////////////
							tp->waveCrestMeasureType = ":ACQ:FUNCTPD+-";
							tp->trial_description = "DRV_DISABLE_VER";
							tp->VernierSelected = DRV_DISABLE_VER;
						break;
					// rest Not implemented 
					case 	DRV_END_CMP_VER:
						break;
					case 	DRV_START_CMP_VER:
						break;
				}	// vernier (edge)	
				//sprintf (say_it, "Done with edge.... Waiting for you....", channel);
				//tester->PromptBox(say_it,PB_OK);
				//TakeTemperatureRelatedData (tp);
				TakeDriverVernierReadings (tp);
				sprintf (charbuf, "%s", tp->trial_description);
				tester->DLog(AUTONUM, charbuf);
		} // edge select
		// dump data to channel file
		DumpEdgeVernierReadings (tp);
	}	// Channel select 
	DumpBoardSummary (tp);
delete tp;
}