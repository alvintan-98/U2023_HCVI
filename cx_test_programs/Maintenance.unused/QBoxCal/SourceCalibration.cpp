// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "QBoxCal.h"

#include "Rf16/Rf16IDriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SRC_LEVEL -16.0

extern "C" TESTAPP_API CCV_STATE SourceCalibration() 
{   //Test Program Start 
    // Start writing your test program here.

//	if ( ! tester->GetUserParmBool("runStatus"))
	if ( runStatus != TRUE)
		return CCV_ABORTED;
	
	QBOX_PORT qBoxPort = getPort(tester->GetParmInt("qPort"));
	RF16_PORT rfPort = RF16_PORT(tester->GetParmInt("rfPort")-1);
	return SourceCalibrationParams(qBoxPort, rfPort); 

}

extern "C" TESTAPP_API CCV_STATE SourceCalibrationParams(QBOX_PORT qBoxPort,RF16_PORT rfPort) 
{   //Test Program Start 
    // Start writing your test program here.
	int i;
	double qFreq;
	float rfMeas,calFactor;
	char tStr[200];


//	if ( ! tester->GetUserParmBool("runStatus"))
	if ( runStatus != TRUE)
		return CCV_ABORTED;

	
	RF16_PORT qBox = RF16_PORT8;

	UINT slot = qBoxPort; // Fake numbers for the datalogger
	int  chan = rfPort;
	bool testPassed = true;
	for (i = 0 ; i < numQBoxFreqs; i++)
	{
		qFreq = QBoxFreqs[i];

		rf16->SetQBoxSourceFactor ( qBoxPort, SRCA, qFreq, 0.0);
		rf16->SetQBoxSourceFactor ( qBoxPort, SRCB, qFreq, 0.0);

		rf16->SourceQBox(qBoxPort,SRC_LEVEL,qFreq);
	
		rf16->MeasureSetup(rfPort,SRC_LEVEL+20.0,qFreq,RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		rfMeas = rf16->Measure(rfPort);
		calFactor = SRC_LEVEL - rfMeas;

		rf16->SetQBoxSourceFactor ( qBoxPort, SRCA, qFreq, calFactor);	
	

		sprintf(tStr,"QBox Port %1s Src Cal Factor @ %8.3f MHz",qPorts[qBoxPort],qFreq/1e6);
		testPassed &= tester->DLog(AUTONUM, tStr, calFactor,U_dB,"",slot,chan);

	}
	rf16->ConnectSource(RF16_SOURCE_OFF,qBox);

	return testPassed ? CCV_PASSED : CCV_FAILED;
}

