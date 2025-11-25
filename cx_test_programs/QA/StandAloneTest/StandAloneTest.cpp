// StandAloneTest.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "StandAloneTest.h"

#include "StandAlone.h"
#include "InitTester.h"
#include "UserRegistry.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The one and only application object

CWinApp theApp;

using namespace std;

static void RunDemoProgram (const CString& dlogPath)
{
        UINT slot = 2;
    	double volts, voltsMeter;

        StiDeviceTestObject* deviceTestObject = InitializeIDriversStandAlone("");
//        StiDeviceTestObject* deviceTestObject = InitializeIDriversStandAlone("DdpStandAlone.Sti");
        Sba* sba = (Sba*) GetIDriverPointer(TH_SLOT_SBA);
        Ovi* vi  = (Ovi*) GetIDriverPointer(TH_SLOT_OVI);
        Ddp* ddp = (Ddp*) GetIDriverPointer(TH_SLOT_DDP);
        MeterMan* meterMan  = (MeterMan*) GetIDriverPointer(BOX_METERMAN);
    	sba->BoardInit(1);
    	vi->BoardInit(slot);
    	meterMan->BoxInit(22);
        ddp->MasterClock(DDP_INTERNAL_CLOCK, 90000000);
        sba->ConnectDVMVoltage(slot);
        vi->ConnectLocalGroundSense(slot, OVI_RELAY_CLOSE);
        vi->SetRelays(slot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    	sba->WaituSec(1000);
	
    	vi->GateOn(slot, 1);
    	vi->SetVoltage(slot, 1, 3.0, 0.0002, -0.0002, OVI_RANGE_AUTO, VI_RANGE_AUTO, OVI_HIBAND);
    	vi->SetVoltage(slot, 10, 3.0, 0.0002, -0.0002, OVI_RANGE_AUTO, VI_RANGE_AUTO, OVI_HIBAND);
	    sba->WaituSec(10000);
    	vi->MeasureVoltage(slot, 1, &volts, 1, 1);
    	voltsMeter = meterMan->MeasureVoltageDC34401A(22, 100, 0.001);
    	vi->GateOff(slot, 1);
        _tprintf("Measured Volts = %lf\n", volts);
        _tprintf("Metered  Volts = %lf\n", voltsMeter);
        vi->SetRelays(slot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
        sba->DisconnectDVM();
        UnInitializeIDrivers();

	    SaveMessageListText(dlogPath + "xyz.txt");

        deviceTestObject->DLog(1, "Test", volts, U_V, "", 2, 0, SITE1);
        SaveDataLogText(dlogPath + "zyx.txt");
}

int _tmain(int argc, TCHAR* argv[], TCHAR* envp[])
{
	int nRetCode = 0;

	// initialize MFC and print and error on failure
	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
	{
		// TODO: change error code to suit your needs
		cerr << _T("Fatal Error: MFC initialization failed") << endl;
		nRetCode = 1;
	}
	else
	{
        CCV_STATE chkState = (CCV_STATE) RunChecker(2);
        CCV_STATE calState = (CCV_STATE) RunCalibration(2);
        CCV_STATE verState = (CCV_STATE) RunVerify(2);

        StiUserRegistry registry;
        registry.SetupFromRegistry();
        CString stiFile = registry.GetTestProgramPath();
        stiFile += "MultiSiteTest\\";
        stiFile += "MultiSiteTest.sti";
        RunTestProgramStandAlone(stiFile);

		RunDemoProgram(registry.GetDLogPath());
	}

	return nRetCode;
}


