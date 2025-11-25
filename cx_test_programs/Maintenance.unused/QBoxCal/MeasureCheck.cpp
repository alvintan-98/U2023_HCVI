// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "QBoxCal.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE MeasureCheck() 
{   //Test Program Start 
    // Start writing your test program here.
	int i;
	double qFreq;
	float rfMeas,error,measLevel,srcLevel;
	char tStr[200];
	QBOX_PATH path;
	int p,m;
	char modeStr[5][12] = {"REFL_THRU","PAD_THRU","PAD_AMP","AMP_THRU","AMP_AMP"};
	bool testPassed = true;

	//  RF16_PORT_RANGE1 range1[5]= { RF16_R1_REFL, RF16_R1_PAD, RF16_R1_PAD, RF16_R1_AMP, RF16_R1_AMP};
	//  RF16_PORT_RANGE2 range2[5]= {RF16_R2_PAD, RF16_R2_PAD, RF16_R2_AMP,RF16_R2_PAD,RF16_R2_AMP} ;

	//	RF16_PORTMODE portMode[5] = {REFL_THRU,PAD_THRU,PAD_AMP,AMP_THRU,AMP_AMP};
	//	RF16_PORTMODE mode;
	float filterLevel[5] = {-10.0,-15.0,-31.0, -41.0,-60.0};
	float thruLevel[5] = {11.0,6.0,-10.0, -20.0,-39.0};
	//if ( ! tester->GetUserParmBool("runStatus"))
	if ( runStatus != TRUE)
		return CCV_ABORTED;



	float result[2];
   
	rf16->SetQBoxReflectionMeasureMode(1);
	rf16->MeasureQBoxReturnLossSetup(QBOX_PORT18,-10.0,-10.0,1876e6);
	WaitmSec(100);
	rf16->MeasureQBoxReturnLoss(result);
    
	


	rf16->SetQBoxFrequencyCount(numQBoxFreqs);

	QBOX_PORT qBoxPort = getPort(tester->GetParmInt("qPort"));
	RF16_PORT rfPort = RF16_PORT(tester->GetParmInt("rfPort")-1);
	rf16->MeasureSetup(rfPort,0.0,QBoxFreqs[0],RF16_3KHZ_BW,RF16_SCALAR);
	rf16->ConnectSource(RF16_SOURCE_OFF,RF16_PORT8);
	
	for (p = 0 ; p < 4; p++)
	{
		path = QBOX_PATH(p);
	
		for (m = 0 ; m < 5 ; m++)
		{
	//		mode = portMode[m];
			if (path == QBOX_THRU)
			{
				measLevel = thruLevel[m]; //loss in the Qbox
				srcLevel = measLevel;
			}	
			else
			{
				measLevel = filterLevel[m]; //gain in the Qbox
			
				srcLevel = filterLevel[m];
			}

			for (i = 0 ; i < numQBoxFreqs; i++)
			{
			
				qFreq = QBoxFreqs[i];
				rf16->Source(rfPort,srcLevel,qFreq);
	
				rf16->MeasureQBoxSetup(qBoxPort,path,measLevel,qFreq,RF16_3KHZ_BW);
				WaitmSec(500);
				rfMeas = rf16->MeasureQBox(NULL);
				error = srcLevel - rfMeas;
		
				UINT slot = qBoxPort; // Fake slot/channel for the datalogger
				int  chan = rfPort;
		
				sprintf(tStr,"QBox Port %1s Meas %s %s Error @ %8.3f MHz",qPorts[qBoxPort],qPath[path],modeStr[m],qFreq/1e6);
				testPassed &= tester->DLog(AUTONUM, tStr, error,-1.0,1.0,U_dBm,"",slot,chan);
			}
	
		}
	}
	return testPassed ? CCV_PASSED : CCV_FAILED;

}

