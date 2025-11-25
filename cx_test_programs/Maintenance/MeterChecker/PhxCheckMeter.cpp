


#include "TestExecApi.h"
#include "CheckMeter.h"
#include "UnisonDiag.h"

int meterInitialized = 0;
UTL::PinM         dmmPin;
double timeOut = 10;

double GetTimeout()
{
	return timeOut;
}
static void InitializePhxMeter (void)
{
	dmmPin = PinML("ALL_dmm")[0];
	if (dmmPin.Valid())
	{
		DMMDIAG.Initialize(dmmPin);
        if (DMMDIAG.UsingRearTerminals(dmmPin, false)) // check the rear terminal input mode
        	meterInitialized = 1;
        else
        	meterInitialized = -1;
	}
	else
		meterInitialized = 0;
}

CCV_STATE PhxCheckMeter (UINT thctlSlot)
{
	tester->DLogTestMessage(1, "");
	tester->DLogTestTitle("Initialize Meter Check");
	BOOL passFlag = TRUE;
    InitializePhxMeter();
    passFlag &= tester->DLog(AUTONUM, "DMM Initialization", meterInitialized, 1, 1, U_INT, NULL, DMM34401_SLOT_NUM, 0);
	if (!passFlag)
	{
		if (meterInitialized == -1) {
			tester->DLogTestMessage(1, "Check DMM Front Terminal switch");
		}
		tester->DLogTestMessage(1, "DMM Initialization failed; aborting");
		return CCV_ABORTED;
	}

	tester->DLogTestTitle("Meter Checker");
	tester->DLogTestMessage(0, "DMM Self-Test");
	std::string calString;
	std::string response;
	int selfTestPassed = 0;
	double simval = 0;
	timeOut = DMMDIAG.getTimeout(dmmPin, simval);
	const char *strCmd = "*TST?";
	DMMDIAG.setTimeout(dmmPin, 30);
	DMMDIAG.WriteString(dmmPin, strCmd);
	response = DMMDIAG.ReadString(dmmPin, "");
	if(response.c_str()[1] == '0')
		selfTestPassed = 1;

	passFlag &= tester->DLog(AUTONUM, "DMM Self-Test",
		selfTestPassed, 1, 1, U_INT, NULL, DMM34401_SLOT_NUM, 0);
	DMMDIAG.setTimeout(dmmPin, timeOut);
	strCmd = "CAL:STR?";
	DMMDIAG.WriteString(dmmPin, strCmd);
	calString = DMMDIAG.ReadString(dmmPin, "");
	calString.erase(std::remove(calString.begin(), calString.end(), '"'), calString.end());
	tester->DLogTestMessage(1, "");
	tester->DLogTestMessage(1, "DMM Calibration Date: %s", calString.c_str());

	return passFlag ? CCV_PASSED : CCV_FAILED;
}
