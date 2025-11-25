#include "TestExecApi.h"
#include "StepDll.h"
#include "Performance.h"
#include "IDrivers.h"
#include <stdio.h>
#include <time.h>


#ifdef DEBUG
#define SPEEDFACTOR 10.0
#else
#define SPEEDFACTOR 1.0
#endif


Dig*    dig;
Ovi*    ovi;
Awg*    awg;
Dsp*    dsp;
Rf*     rf;

AwgBox*   awgBox;
IQBox*    iqBox;
MeterMan* meterMan;
StingRay* stingRay;

Sba*    sba;
Ddp*    ddp;
Dpc*    dpc;
Dsq*    dsq;
StiDeviceTestObject* testExec;
StiTesterApi* tester;



DRIVER_API int PerfomanceTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

	ovi=new Ovi;
	sba=new Sba;
	meterMan=new MeterMan;

	awg=new Awg;
	dig=new Dig;
	dsp=new Dsp;
	rf=new Rf;

	awgBox=new AwgBox;
	iqBox=new IQBox;
	stingRay=new StingRay;
	ddp=new Ddp;
	dpc=new Dpc;
	dsq=new Dsq;
	testExec = new StiDeviceTestObject;
	tester = new StiTesterApi;
	tester->SetTestExec(testExec);	
			

	BOOL result;
	
#ifdef NDEBUG
    tester->DLog(1, "Release Build Performance", NOLIMIT, U_NULL);
#else
    tester->DLog(1, "Debug Build Performance", NOLIMIT, U_NULL);
#endif
//	Wait(1.0);

    MeasureStepDll  ();
	MeasureVCPlusPlus();
//	MeasureTester   (); //not in UNIX
//	if (GetModeVarBool("MeasureMath"))
//	    Math	();
	MeasureVi   ();
	MeasureAwg  ();
	MeasureDig  ();
	MeasureRf   ();
	MeasureRf16 ();
	MeasureDdp  ();

	delete ovi;
	delete sba;
	delete meterMan;
	delete awg;
	delete dig;
	delete dsp;
	delete rf;
	delete awgBox;
	delete iqBox;
	delete stingRay;
	delete ddp;
	delete dpc;
	delete dsq;
	delete tester;
	delete testExec;
	
	return result;
}





