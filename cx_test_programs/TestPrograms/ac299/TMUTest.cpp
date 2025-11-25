// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void TMUTest() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS status;			
  double	result;
  float		result1;
  float		compHi, compLo;

  compHi = 3.0;
  compLo = 2.0;
 
//	status = ddp->SetRef( "IO0", DDP_VOL, (5.0 * 0.40 ) );	// 30% comp low level
//	status = ddp->SetRef( "IO0", DDP_VOH, (5.0 * 0.70 ) );	// 70% comp high level
	status = ddp->SetRef( "IO0", DDP_VOL, compLo );	// 2v comp high level
	status = ddp->SetRef( "IO0", DDP_VOH, compHi );	// 2v comp high level
	status = ddp->SetRef( "CLK", DDP_VOL, compLo );	// 2v comp high level
	status = ddp->SetRef( "CLK", DDP_VOH, compHi );	// 2v comp high level

	/*
	status = ddp->TMUDelay(
						DDTMUPatternArm,				// arm from pattern
						"IO_0",					// Channel 1 to START
						DDTMURising,			// edge start event for the 1st channel
						"IO_1",					// Channel 2 to STOP
						DDTMUFalling,			// edge stop event for the 2nd channel
						DDTMUCompHigh,			// comparator to start measure
						DDTMUCompHigh,			// comparator to stop measure
						0.000000,				// hold off time value
						200.0e-9,				// expected time 100ns originally
						true );					// calflag

	  status = ddp->TMUDelay(
						DDTMUProgArm,				// arm from pattern
						"IO_0",					// Channel 1 to START
						DDTMURising,			// edge start event for the 1st channel
						"IO_1",					// Channel 2 to STOP
						DDTMUFalling,			// edge stop event for the 2nd channel
						DDTMUCompHigh,			// comparator to start measure
						DDTMUCompHigh,			// comparator to stop measure
						0.000000,				// hold off time value
						200.0e-9,				// expected time 100ns originally
						true );					// calflag

*/

	  status = ddp->TMUPulse(
						DDP_TMU_PATTERN_ARM,			// arm from program
						"189",					// channel 13 //channel 1
						DDP_TMU_RISING,			// edge start slope
						DDP_TMU_FALLING,			// edge stop slope
						DDP_TMU_COMP_HIGH,			// comp to start meas
						DDP_TMU_COMP_LOW,			// comp to stop meas
						0.000000,				// hold off 
						200e-9,					// expected time
						true);					// cal flag

/*

	status = ddp->TMURising ( 
					DDP_TMU_PATTERN_ARM,
					"IO0",
					10e-9,
					true);

*/
	status = ddp->SetRef( "IO0", DDP_VC, 2.5 );		// commutate voltage
	Sleep(1);
	status = ddp->BurstEnableAt( "TMU_Rise" );
	if (tester->GetParmBool("View Waveform"))
	{
		DDWAVE
	}
	status = ddp->TMUMeasure( &result, 1.0, true );
	ddp->ForceIdle();


	result1 = float(result);

	tester->DLog("IO0 Pulse Time",result1);
}

