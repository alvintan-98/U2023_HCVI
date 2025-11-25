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

extern "C" TESTAPP_API void FunkyLoadTest() 
{
	float	freqLst[] = {1e8,5e8,1e9,1.5e9,2e9,3e9,4e9,5e9,6e9},
			sParam[2];
	const unsigned int	nFreqs = sizeof(freqLst)/sizeof(float);
	char msg[64];

	static unsigned int sPort = 0;

//	for ( unsigned int sPort = 0;  sPort < 8;  sPort++ )
	{
		sprintf( msg, "Connect funky load to port%d.\nPerform measurement on port%d?", sPort+1, sPort+1 );
		int res = tester->PromptBox( msg );
		if ( res == PBR_YES )
		{
			for ( unsigned int nf = 0;  nf < nFreqs;  nf++ )
			{
				rf16->MeasureReturnLossSetup( (RF16_PORT)sPort, 5.0, freqLst[nf] );
				WaitmSec( 100 );
				rf16->MeasureReturnLoss( (RF16_PORT)sPort, RF16_RLDB, sParam );
				sprintf( msg, "Mag@%gGHz", freqLst[nf]/1e9 );
				tester->DLog( AUTONUM, msg, sParam[0], U_dB );
				sprintf( msg, "Phs@%gGHz", freqLst[nf]/1e9 );
				tester->DLog( AUTONUM, msg, sParam[1], U_deg );
			}
		}

		sPort++;
	}
}

