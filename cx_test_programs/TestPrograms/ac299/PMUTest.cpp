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

extern "C" TESTAPP_API void PMUTest() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS status;				
	double	result;
	float forceV;

	forceV = tester->GetParmFloat("Force Voltage");
 
	status = ddp->PMUSetMeasureI( "D0", DDP_I_RANGE_10UA, 0.0 );		// set to 0v before relays close

	status = ddp->PinRelayState( "D0", DDP_IDLE );				// open all relays
	status = ddp->PinRelay( "D0", DDP_BUS_CONNECT, DDP_RELAY_CLOSE );
	status = ddp->PinRelay( "D0", DDP_PMU_CONNECT, DDP_RELAY_CLOSE );
	status = ddp->PinRelay( "D0", DDP_DUT_CONNECT, DDP_RELAY_CLOSE );
	
	status = ddp->PMUSetMeasureI( "D0", DDP_I_RANGE_10UA, forceV );	// below gnd

	tester->WaitmSec( 2 );

	status = ddp->PMUMeasure( "D0", &result );
	tester->DLog("Leakage Current",result);

						//**** cleanup ****
	status = ddp->PMUSetMeasureI( "D0", DDP_I_RANGE_10UA, +0.0 );		// leave @0v
	status = ddp->PinRelayState( "D0", DDP_DRIVE_SENSE );				// open all relays


}

