// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DcvMeter.h"
#include "AwgHsbCalibration.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WRITE_CAL_FACTOR_TEXT_FILE  "WriteCalFactorTxtFile"
#define OUTPUT_TEMP_CAL_FACTOR_TEXT_FILE  "OutputTempCalFactorTextFile"

extern "C" TESTAPP_API CCV_STATE CleanUpCalibration() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL OutputTempCalFactorTextFile; // From .var file
	StiAwgHsbBoard *board;
	StiAwgHsbCalibration *cal;
	UINT slot;
	CStdioFile file;

    OutputTempCalFactorTextFile = tester->GetModeVarBool (OUTPUT_TEMP_CAL_FACTOR_TEXT_FILE);

	slot = GetSlotNumber();

	board = awghsb->GetBoard(slot);
	cal = board->GetCalibration();

// The below code is intended to be used to verify that cal factors are properly measured and stored in the temporary arrays.
	if(OutputTempCalFactorTextFile)
	{
#ifndef WIN32
		char *homePathName;
		char pathName[128];
		homePathName = getenv("HOME");
		snprintf(pathName, 128, "%s/AwgHsbCalTempFactors.txt", homePathName);
		file.open(pathName, std::ios::out | std::ios::binary);
		cal->WriteTempCalFactorTxtFile(file);
		file.close();
#endif
	}

    if (g_passFlag)
    {
		cal->updateCalFactorsFromTemporaryCalFactorArrays();
// The below commented out code may be used to verify that cal factors are properly stored in the cal factor arrays. Substitute your own file path.
/*
		if(WriteCalFactorTxtFile)
		{
#ifndef WIN32
			file.open("/user/cbrooks/AwgHsbCalFactors.txt", std::ios::out | std::ios::binary);
			cal->SerializeTextOut(file);
			file.close();
#endif
		}
*/
	
        if (! tester->IsSequenceEnabled("Characterize"))
            g_ccvStatus = CCV_INCOMPLETE;
		else
			g_ccvStatus = CCV_PASSED;
    }
	else
		g_ccvStatus = CCV_FAILED;
	
	// reset meter
	g_dcv_meter->meter_reset();
	
	return g_ccvStatus;
}

