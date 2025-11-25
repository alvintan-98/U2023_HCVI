#include <unistd.h>
#include <sys/time.h>
#include "dpin.h"
#include "timer.h"
#include <iostream>

double cpuFreq;

unsigned long long cpuCnt;
unsigned long long startCnt [TIMER_ARRAY];
unsigned long long stopCnt;
unsigned long long elapsedCnt;
unsigned long long elapsedTime;

static double cpuFreqStatic;
static int firstTime = 1;
static int firstRun = 1;

static double guardBand = 0.0;
static double delay = 0.0;

static double userVihVal = 3.0;
static double userVilVal = 0.0;
static double userPeriodVal = 200.0e-9;
static double userEdgeVal = 100.0e-9;
static double userStbVal = 150.0e-9;

static char	TmpBuffer	[BUFSIZE];

unsigned long sdc_mod[1];
unsigned long sdc_slot[1];

int ExecCmd;
int TimerMode = OFF;

static int apiTest = OFF;
			
static int dcTest = OFF;
static int PPmuTest = OFF; 		
static int FuncTest = OFF;
static int FuncTestLabel = OFF;
static int FuncTestStall = OFF;
static int SleepTest = OFF;
static int SearchEdge = OFF;
static int SearchPeriod = OFF;
static int SearchLevel = OFF;
static int maxSamples = 2;

static char* capiTest = "OFF";
static char* cdcTest = "OFF";
static char* cPPmuTest = "OFF";
static char* cFuncTest = "OFF";
static char* cFuncTestLabel = "OFF";
static char* cFuncTestStall = "OFF";
static char* cSleepTest = "OFF";
static char* cSearchEdge = "OFF";
static char* cSearchPeriod = "OFF";
static char* cSearchLevel = "OFF";
static char* cTimerMode = "OFF";

//
// search parameters
//
static float startPeriod 	= 20.0e-9;
static float endPeriod 	= 200.0e-9;
static float resPeriod 	= 10.0e-9;
static CSCSearchMethod methodPeriod 	= BINARY;
static CSCControlFlags firstPassPeriod 	= FAIL;
static CSCControlFlags lastPassPeriod 	= PASS;

static float startEdge 	= 20.0e-9;
static float endEdge 	= 200.0e-9;
static float resEdge 	= 10.0e-9;
static CSCSearchMethod methodEdge 	= BINARY;
static CSCControlFlags firstPassEdge	= PASS;
static CSCControlFlags lastPassEdge	= FAIL;
static int eventEdge	= 0;

static float startLevel 	= -1;
static float endLevel 	= 4;
static float resLevel 	= .1;
static CSCSearchMethod methodLevel 	= LINEAR;
static CSCControlFlags firstPassLevel	= FAIL;
static CSCControlFlags lastPassLevel	= PASS;
static double rangeLevel	= 8.0;

using namespace std;

//
// funcTestLabel
//
void funcTestLabel() 
{
	setDcLevels("dpinLevels", "ch0_95");
	setTiming();

	cout << "Functional Test using labels" << endl;
	cscTester->Seq()->setStartAddress( "FuncPattern2.PatternPass" );
	cscExec->Test()->func();

	return;
}

//
// funcTestStall()
//
void 
funcTestStall() 
{
	//struct timeval myTime1;
	//struct timeval myTime2;

	setDcLevels( "dpinLevels", "ch0_95" );
	setTiming();

	cout << "FuncPattern2" << endl;
	cscTester->Seq()->setStartAddress( "FuncPattern2" );
	//gettimeofday( &myTime1, 0 );
	cscExec->Test()->func();
	//sleep( 1 );
	//gettimeofday( &myTime2, 0 );
	//cout << "start seconds = " << myTime1.tv_sec << endl;
	//cout << "start useconds = " << myTime1.tv_usec << endl;
	//cout << "start seconds = " << myTime2.tv_sec << endl;
	//cout << "start useconds = " << myTime2.tv_usec << endl;
	
	//
	// wait here till the sequencer stops
	//
	//cout << "ABOUT_TO_STALL" << endl;
	//while( cscTester->Seq()->getRunStatus() == BUSY )
	//{
		//cout << "STALLED" << endl;
	//}
	
	return;
} // end funcTest()

void periodSearchSetup()
{
	printf( "\n\tPeriod Search Setup" );
	//
	// startperiod
	//
	printf( "\n\tEnter Start [in seconds]:\ndmd_start> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		startPeriod = atof( TmpBuffer );
	}
	//
	// endPeriod
	//
	printf( "\n\tEnter End [in seconds]:\ndmd_end> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		endPeriod = atof( TmpBuffer );
	}
	//
	// resPeriod
	//
	printf( "\n\tEnter Resolution [in seconds]:\ndmd_resolution> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		resPeriod = atof( TmpBuffer );
	}
	//
	// methodPeriod
	//
	printf( "\n\tEnter Search Method [ BINARY or LINEAR ]:\ndmd_method> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "BINARY" ) == 0 )
	{
		methodPeriod = BINARY;
	}
	else if( strcmp( TmpBuffer, "LINEAR" ) == 0 )
	{
		methodPeriod = LINEAR;
	}
	//
	// firstPassPeriod
	//
	printf( "\n\tEnter First Pass [ PASS or FAIL ]:\ndmd_1stPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		firstPassPeriod = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		firstPassPeriod = FAIL;
	}
	//
	// lastPassPeriod
	//
	printf( "\n\tEnter Last Pass [ PASS or FAIL ]:\ndmd_lastPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		lastPassPeriod = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		lastPassPeriod = FAIL;
	}
	
	return;
}

void
periodSearch()
{
	CSCWaveformTableInterface *myWft = cscTester->Timing( "grossFuncTiming" )->Wft( "wftStbPass" );

	double result = myWft->search( SRCH_PERIOD, startPeriod, endPeriod, resPeriod, methodPeriod, firstPassPeriod, lastPassPeriod );
	printf( "\nPeriod Search Result = %3.2e\n", result );

	return;
}

void edgeSearchSetup()
{
	printf( "\n\tEdge Search Setup" );
	//
	// startperiod
	//
	printf( "\n\tEnter Start [in seconds]:\ndmd_start> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		startEdge = atof( TmpBuffer );
	}
	//
	// endPeriod
	//
	printf( "\n\tEnter End [in seconds]:\ndmd_end> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		endEdge = atof( TmpBuffer );
	}
	//
	// resPeriod
	//
	printf( "\n\tEnter Resolution [in seconds]:\ndmd_resolution> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		resEdge = atof( TmpBuffer );
	}
	//
	// methodPeriod
	//
	printf( "\n\tEnter Search Method [ BINARY or LINEAR ]:\ndmd_method> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "BINARY" ) == 0 )
	{
		methodEdge = BINARY;
	}
	else if( strcmp( TmpBuffer, "LINEAR" ) == 0 )
	{
		methodEdge = LINEAR;
	}
	//
	// firstPassPeriod
	//
	printf( "\n\tEnter First Pass [ PASS or FAIL ]:\ndmd_1stPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		firstPassEdge = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		firstPassEdge = FAIL;
	}
	//
	// lastPassPeriod
	//
	printf( "\n\tEnter Last Pass [ PASS or FAIL ]:\ndmd_lastPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		lastPassEdge = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		lastPassEdge = FAIL;
	}
	//
	// eventEdge
	//
	printf( "\n\tEnter Event:\ndmd_event> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		eventEdge = atoi( TmpBuffer );
	}
	
	return;
}

void
edgeSearch()
{
	CSCWaveformTableInterface *myWft = cscTester->Timing( "grossFuncTiming" )->Wft( "wftStbPass" );
	myWft->Signal("odds")->Wfc('L')->setTime(0, userStbVal);

	double result = myWft->Signal( "odds" )->Wfc( 'H' )->search( SRCH_TIME, startEdge, endEdge, resEdge, methodEdge, firstPassPeriod, lastPassEdge, eventEdge );
	printf( "\nEdge Search Result = %3.2e\n", result );

	return;
}

void levelSearchSetup()
{
	printf( "\n\tLevel Search Setup" );
	//
	// startperiod
	//
	printf( "\n\tEnter Start [in volts]:\ndmd_start> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		startLevel = atof( TmpBuffer );
	}
	//
	// endPeriod
	//
	printf( "\n\tEnter End [in volts]:\ndmd_end> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		endLevel = atof( TmpBuffer );
	}
	//
	// resPeriod
	//
	printf( "\n\tEnter Resolution [in volts]:\ndmd_resolution> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		resLevel = atof( TmpBuffer );
	}
	//
	// methodPeriod
	//
	printf( "\n\tEnter Search Method [ BINARY or LINEAR ]:\ndmd_method> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "BINARY" ) == 0 )
	{
		methodLevel = BINARY;
	}
	else if( strcmp( TmpBuffer, "LINEAR" ) == 0 )
	{
		methodLevel = LINEAR;
	}
	//
	// firstPassPeriod
	//
	printf( "\n\tEnter First Pass [ PASS or FAIL ]:\ndmd_1stPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		firstPassLevel = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		firstPassLevel = FAIL;
	}
	//
	// lastPassPeriod
	//
	printf( "\n\tEnter Last Pass [ PASS or FAIL ]:\ndmd_lastPass> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "PASS" ) == 0 )
	{
		lastPassLevel = PASS;
	}
	else if( strcmp( TmpBuffer, "FAIL" ) == 0 )
	{
		lastPassLevel = FAIL;
	}
	//
	// eventEdge
	//
	printf( "\n\tEnter Range:\ndmd_range> " );
	fflush( NULL );
	gets( TmpBuffer );
	if( strcmp( TmpBuffer, "\n" ) != 0 && strcmp( TmpBuffer, "\0" ) !=0 )
	{
		rangeLevel = atof( TmpBuffer );
	}
	
	return;
}

void
levelSearch()
{
	double result = cscTester->DCLevels( "dpinLevels" )->Signal( "dp1_ch0" )->search( SRCH_VIH, startLevel, endLevel, resLevel, methodLevel, firstPassLevel, lastPassLevel, rangeLevel );
	printf( "\nLevel Search Result = %4.2f\n", result );

	return;
}

int user_main(void) 
{
	sdc_mod[0]  = cscTester->SignalMap()->Resource( "Dpin96_1" )->getChassisNumber();
	sdc_slot[0] = cscTester->SignalMap()->Resource( "Dpin96_1" )->getSlotNumber();
   
	initialize();
	
	CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels("dpinLevels")->Signal("ch0_95");

	ptrDcPins->setVIH(3.0 V, VR_8);
	ptrDcPins->setVIL(0.0 V, VR_8);
	ptrDcPins->setVOH(2.0 V, VR_8);	
	ptrDcPins->setVOL(1.0 V, VR_8);
	cscUtil->wait(500.0e-6);
	ptrDcPins->enableDriver();       
	ptrDcPins->enableComparator();
	ptrDcPins->setDriveModeHiZ();
	ptrDcPins->setForcePattern();

	// start tester main loop

	while(1) {			// test executive loop

		GetCmd();		// menu entry

		switch(ExecCmd) {

		case QUIT:	return (0);
				break;
		case RUN:	
				// api benchmark tests
				if (apiTest) {
					apiBenchmarkTest();	
				}
				// dc tests
				if (dcTest) {
					dcLevelsTest("dpinLevels", "ch0_95");	
				}
				if (PPmuTest) {
					ppmuTest("dpinLevels", "ch0_95");	
				}
				// functional tests
				if (FuncTest) {
					funcTest();	
				}
				if( FuncTestLabel )
				{
					funcTestLabel();
				}
				if( FuncTestStall )
				{
					funcTestStall();
				}
				if( SleepTest ) 
				{
					sleep( 2 );
				}
				if( SearchPeriod )
				{
					periodSearch();
				}
				if( SearchEdge )
				{
					edgeSearch();
				}
				if( SearchLevel )
				{
					levelSearch();
				}
				
				break; // end of case: RUN
		default:	break;

		} // end switch

	} // end while (1) test executive loop
	
	STOP_FUNC_TIMER("dpin Test Program", 0);

	return(0);

}  // end user_main()



//********************//
//*** initialize() ***//
//********************//

void initialize() {

	if (firstTime) {
	    
		CreateDcLevels("dpinLevels");   // create DCLevel database one time only
		GET_CPU_MHZ(cpuFreqStatic);		// macro that returns CPU frequency for timer macros

		firstTime = 0;
	}

	// cpuFreqStatic retrieved once only and held static    
	// cpuFreq assigned each run, used in all timer macro's

	cpuFreq = cpuFreqStatic;
		
	return;

} // end initialize()


//************************//
//*** CreateDcLevels() ***//
//************************//

void CreateDcLevels(const string& Level) {

	CSCDCLevelsInterface* ptrDcLevels = cscTester->createDCLevels(Level);

	// signals
#if 0
	ptrDcLevels->addSignal("dp1_ch0");
	ptrDcLevels->addSignal("dp1_ch1");
	ptrDcLevels->addSignal("dp1_ch2");
	ptrDcLevels->addSignal("dp1_ch3");
	ptrDcLevels->addSignal("dp1_ch4");
	ptrDcLevels->addSignal("dp1_ch5");
	ptrDcLevels->addSignal("dp1_ch6");
	ptrDcLevels->addSignal("dp1_ch7");
	ptrDcLevels->addSignal("dp1_ch8");
	ptrDcLevels->addSignal("dp1_ch9");
	ptrDcLevels->addSignal("dp1_ch10");
	ptrDcLevels->addSignal("dp1_ch11");
	ptrDcLevels->addSignal("dp1_ch12");
	ptrDcLevels->addSignal("dp1_ch13");
	ptrDcLevels->addSignal("dp1_ch14");
	ptrDcLevels->addSignal("dp1_ch15");
	ptrDcLevels->addSignal("dp1_ch16");
	ptrDcLevels->addSignal("dp1_ch17");
	ptrDcLevels->addSignal("dp1_ch18");
	ptrDcLevels->addSignal("dp1_ch19");
	ptrDcLevels->addSignal("dp1_ch20");
	ptrDcLevels->addSignal("dp1_ch21");
	ptrDcLevels->addSignal("dp1_ch22");
	ptrDcLevels->addSignal("dp1_ch23");
	ptrDcLevels->addSignal("dp1_ch24");
	ptrDcLevels->addSignal("dp1_ch25");
	ptrDcLevels->addSignal("dp1_ch26");
	ptrDcLevels->addSignal("dp1_ch27");
	ptrDcLevels->addSignal("dp1_ch28");
	ptrDcLevels->addSignal("dp1_ch29");
	ptrDcLevels->addSignal("dp1_ch30");
	ptrDcLevels->addSignal("dp1_ch31");
	ptrDcLevels->addSignal("dp1_ch32");
	ptrDcLevels->addSignal("dp1_ch33");
	ptrDcLevels->addSignal("dp1_ch34");
	ptrDcLevels->addSignal("dp1_ch35");
	ptrDcLevels->addSignal("dp1_ch36");
	ptrDcLevels->addSignal("dp1_ch37");
	ptrDcLevels->addSignal("dp1_ch38");
	ptrDcLevels->addSignal("dp1_ch39");
	ptrDcLevels->addSignal("dp1_ch40");
	ptrDcLevels->addSignal("dp1_ch41");
	ptrDcLevels->addSignal("dp1_ch42");
	ptrDcLevels->addSignal("dp1_ch43");
	ptrDcLevels->addSignal("dp1_ch44");
	ptrDcLevels->addSignal("dp1_ch45");
	ptrDcLevels->addSignal("dp1_ch46");
	ptrDcLevels->addSignal("dp1_ch47");
	ptrDcLevels->addSignal("dp1_ch48");
	ptrDcLevels->addSignal("dp1_ch49");
	ptrDcLevels->addSignal("dp1_ch50");
	ptrDcLevels->addSignal("dp1_ch51");
	ptrDcLevels->addSignal("dp1_ch52");
	ptrDcLevels->addSignal("dp1_ch53");
	ptrDcLevels->addSignal("dp1_ch54");
	ptrDcLevels->addSignal("dp1_ch55");
	ptrDcLevels->addSignal("dp1_ch56");
	ptrDcLevels->addSignal("dp1_ch57");
	ptrDcLevels->addSignal("dp1_ch58");
	ptrDcLevels->addSignal("dp1_ch59");
	ptrDcLevels->addSignal("dp1_ch60");
	ptrDcLevels->addSignal("dp1_ch61");
	ptrDcLevels->addSignal("dp1_ch62");
	ptrDcLevels->addSignal("dp1_ch63");
	ptrDcLevels->addSignal("dp1_ch64");
	ptrDcLevels->addSignal("dp1_ch65");
	ptrDcLevels->addSignal("dp1_ch66");
	ptrDcLevels->addSignal("dp1_ch67");
	ptrDcLevels->addSignal("dp1_ch68");
	ptrDcLevels->addSignal("dp1_ch69");
	ptrDcLevels->addSignal("dp1_ch70");
	ptrDcLevels->addSignal("dp1_ch71");
	ptrDcLevels->addSignal("dp1_ch72");
	ptrDcLevels->addSignal("dp1_ch73");
	ptrDcLevels->addSignal("dp1_ch74");
	ptrDcLevels->addSignal("dp1_ch75");
	ptrDcLevels->addSignal("dp1_ch76");
	ptrDcLevels->addSignal("dp1_ch77");
	ptrDcLevels->addSignal("dp1_ch78");
	ptrDcLevels->addSignal("dp1_ch79");
	ptrDcLevels->addSignal("dp1_ch80");
	ptrDcLevels->addSignal("dp1_ch81");
	ptrDcLevels->addSignal("dp1_ch82");
	ptrDcLevels->addSignal("dp1_ch83");
	ptrDcLevels->addSignal("dp1_ch84");
	ptrDcLevels->addSignal("dp1_ch85");
	ptrDcLevels->addSignal("dp1_ch86");
	ptrDcLevels->addSignal("dp1_ch87");
	ptrDcLevels->addSignal("dp1_ch88");
	ptrDcLevels->addSignal("dp1_ch89");
	ptrDcLevels->addSignal("dp1_ch90");
	ptrDcLevels->addSignal("dp1_ch91");
	ptrDcLevels->addSignal("dp1_ch92");
	ptrDcLevels->addSignal("dp1_ch93");
	ptrDcLevels->addSignal("dp1_ch94");
	ptrDcLevels->addSignal("dp1_ch95");
	
   
	// signal groups

	ptrDcLevels->addSignal("ch0_7");
	ptrDcLevels->addSignal("ch0_47");
	ptrDcLevels->addSignal("ch48_95");
	ptrDcLevels->addSignal("ch0_95");
	ptrDcLevels->addSignal("odds");
	ptrDcLevels->addSignal("evens");
#endif
	return;

} // end CreateDcLevels()


//**************************//
//*** apiBenchmarkTest() ***//
//**************************//

void apiBenchmarkTest()	{

	// DCLevels API List
	
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setVIH(0.0, VR_8);;
	STOP_FUNC_TIMER("setVIH", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setVIL(0.0, VR_8);;
	STOP_FUNC_TIMER("setVIL", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setVOH(0.0, VR_8);;
	STOP_FUNC_TIMER("setVOH", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setVOL(0.0, VR_8);;
	STOP_FUNC_TIMER("setVOL", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->enableDriver();;
	STOP_FUNC_TIMER("enableDriver", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->disableDriver();;
	STOP_FUNC_TIMER("disableDriver", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setDriveModeHiZ();;
	STOP_FUNC_TIMER("setDriveModeHiZ", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setForceHi();;
	STOP_FUNC_TIMER("setForceHi", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels("dpinLevels")->Signal("dp1_ch0")->setForceLo();;
	STOP_FUNC_TIMER("setForceLo", 1);
	
	return;

}  // end apiBenchmarkTest()


//**********************//
//*** dcLevelsTest() ***//
//**********************//

void dcLevelsTest(const string& Level, const string& SigGroup) {

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels(Level)->Signal(SigGroup);
vector<string> sigNames;
		
	ptrDcPins->disableDriver();
	 
	cscTester->SignalMap()->Signal(SigGroup)->getMemberNames(sigNames);
	
	cout << endl << "Vih dcLevelsTest - Vil = " << userVilVal << "V" <<  endl;
	
	// set driver level hi on all signals
	ptrDcPins->setForceHi();

	ptrDcPins->setVIL(userVilVal, VR_8);

	vihVilLevelTest ("dpinLevels", sigNames, VIH_TEST);

	cout << endl << endl << "Vil dcLevelsTest - Vih = " << userVihVal << "V" << endl;

	ptrDcPins->setForceLo();

	ptrDcPins->setVIH(userVihVal, VR_8);

	vihVilLevelTest ("dpinLevels", sigNames, VIL_TEST);

} // end dcLevelsTest()


//*************************//
//*** vihVilLevelTest() ***//
//*************************//

void vihVilLevelTest(const string& Level, vector<string> &sigNames, int vihVilTest) {

vector<string>::const_iterator sigItr;
vector<unsigned long int> channelNum;
double vihVilVal;
double result;
char* passFail;
char* vihVilString;
double resultMax = -999.9 , resultMin = 999.9;
int samples;
const unsigned long int siteNum = 0;
const string& resName = "Dpin96_1";

	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector 'channelNum' will have a single element

	for (sigItr = sigNames.begin(); sigItr != sigNames.end(); ++sigItr) {
		// enable driver under test
		cscTester->DCLevels(Level)->Signal(*sigItr)->enableDriver();
		// get channel number for printout
		cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, resName, channelNum);
		// connect ADC to channel under test
		cscTester->ADC()->Signal(*sigItr)->connect();
		// set vih/vil on signal and measure using ADC
		for (vihVilVal = 6.0; vihVilVal >= -1.0; vihVilVal -= 1.0) {
			switch (vihVilTest) { 
			case VIH_TEST: 
				cscTester->DCLevels(Level)->Signal(*sigItr)->setVIH(vihVilVal, VR_8);
				vihVilString = "Vih";
				break;
			case VIL_TEST:
				cscTester->DCLevels(Level)->Signal(*sigItr)->setVIL(vihVilVal, VR_8);
				vihVilString = "Vil";
				break;
			default: break;
			}
			resultMax = -999.9;
			resultMin = 999.9;
			cscUtil->wait(delay);
			for (samples = 0; samples < maxSamples; samples ++) {
				cscTester->ADC()->start();
				result = cscTester->ADC()->get();
				if (result > resultMax) {
					resultMax = result;
				}
				if (result < resultMin) {
					resultMin = result;
				}
			}
			if (result > (vihVilVal + guardBand) || result < (vihVilVal - guardBand)) {
				passFail = "FAIL";
			}
			else {
				passFail = "pass";
			}

			if (passFail == "FAIL") {
				cscExec->Output()->debugprintf("\nSignal: %s\tChannel: %2d\t%sValue = %5.2f Adc Result: Min = %6.3f Max = %6.3f Noise = %6.3f Guardband = %5.3f Delta = %6.3f %s", 
										  (*sigItr).c_str(), channelNum[0], vihVilString, vihVilVal, resultMin, resultMax, (resultMax - resultMin), 
											   guardBand, (vihVilVal - result), passFail);
			}
		}
		// disconnect ADC from channel under test
		cscTester->ADC()->Signal(*sigItr)->disconnect();
		cscTester->DCLevels(Level)->Signal(*sigItr)->disableDriver();
    }

} // end vihVilLevelTest()


//******************//
//*** ppmuTest() ***//
//******************//

void ppmuTest(const string& Level, const string& SigGroup) {

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels(Level)->Signal(SigGroup);
CSCPinPMUInterface* ptrPPmu = cscTester->PinPMU();

vector<string> sigNames;
vector<string>::const_iterator sigItr;
vector<unsigned long int> channelNum;
double forceVoltage;
double result;
char* passFail;
double resultMax = -999.9 , resultMin = 999.9;
int samples;
const unsigned long int siteNum = 0;
const string& resName = "Dpin96_1";

	cout << endl << "Pin Pmu Test" << endl;
	
	// set default levels

	ptrDcPins->disableDriver();
	ptrDcPins->disableComparator();
	ptrDcPins->setVIH(userVihVal, VR_8);
	ptrDcPins->setVIL(userVilVal, VR_8);
		
	// get all members in 'SigGroup'

	cscTester->SignalMap()->Signal(SigGroup)->getMemberNames(sigNames);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element

	for (sigItr = sigNames.begin(); sigItr != sigNames.end(); ++sigItr) {
		// get channel number for printout
		cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, resName, channelNum);
		// connect ADC to channel under test
		// cscTester->ADC()->Signal(*sigItr)->connect();
		// setup ppmu on signal and measure using ADC
		ptrPPmu->Signal(*sigItr)->setForceMode(VFIM);
		ptrPPmu->Signal(*sigItr)->setVForce(5.0, VR_8);                
		//ptrPPmu->Signal(*sigItr)->setILimitHi(1.1e-3, IR_2MA);        
		//ptrPPmu->Signal(*sigItr)->setILimitLo(0.9e-3, IR_2MA);
		ptrPPmu->Signal(*sigItr)->setILimitHi(1e-3, IR_2MA);        
		ptrPPmu->Signal(*sigItr)->setILimitLo(-1e-3, IR_2MA);
		ptrPPmu->Signal(*sigItr)->connect();                                 
		ptrPPmu->Signal(*sigItr)->turnOn();  
		cscUtil->wait(200.0e-6);    
    	cscExec->Test()->setCurrentName("PPmuTest");
		cscExec->Test()->pinPmu(*sigItr, PINPMU_GONOGO);
		// disconnect ADC from channel under test
		ptrPPmu->Signal(*sigItr)->turnOff ();
    	ptrPPmu->Signal(*sigItr)->disconnect ();
    	}

} // end ppmuTest()

//******************//
//*** funcTest() ***//
//******************//

void funcTest() {
	setDcLevels("dpinLevels", "ch0_95");
	setTiming();

	cout << "FuncPattern2" << endl;
	cscTester->Seq()->setStartAddress("FuncPattern2");
	cscExec->Test()->func();

} // end funcTest()


//*********************//
//*** setDcLevels() ***//
//*********************//

void setDcLevels(const string& Level, const string& SigGroup) {

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels(Level)->Signal(SigGroup);
CSCDCLevelsPerSignalInterface* ptrDcOdds = cscTester->DCLevels(Level)->Signal("odds");
CSCDCLevelsPerSignalInterface* ptrDcEvens = cscTester->DCLevels(Level)->Signal("evens");

	ptrDcEvens->setVIH(3.0 V, VR_8);
	ptrDcEvens->setVIL(0.0 V, VR_8);
	ptrDcOdds->setVOH(2.0 V, VR_8);	
	ptrDcOdds->setVOL(1.0 V, VR_8);
	ptrDcEvens->enableDriver();       
	ptrDcOdds->enableComparator();
	ptrDcEvens->setDriveModeHiZ();
	ptrDcPins->setForcePattern();
	cscUtil->wait(delay);
			
	return;

} // end setDcLevels()


//*******************//
//*** setTiming() ***//
//*******************//

void setTiming() {

CSCWaveformTableInterface* myWft = cscTester->Timing("grossFuncTiming")->Wft("wftStbPass");

	// set timing values to user values	
	myWft->setPeriod(userPeriodVal);
	myWft->Signal("evens")->Wfc('0')->setTime(0, userEdgeVal);
	myWft->Signal("odds")->Wfc('L')->setTime(0, userStbVal);
			
	return;

} // end setTiming()


/********************/
/*** RunPattern() ***/
/********************/

void RunPattern(const string& patName, const string& SigGroup) 
{
	
	CSCWaveformTableInterface* myWft = cscTester->Timing("grossFuncTiming")->Wft("wftStbPass");
	CSCControlFlags status;
	CSCControlFlags lastResult;

	vector<string> sigNamesOdds;
	vector<string> sigNamesEvens;
	vector<string>::const_iterator sigItrOdds;
	vector<string>::const_iterator sigItrEvens;
	vector<unsigned long int> channelNumOdds;
	vector<unsigned long int> channelNumEvens;

	const unsigned long int siteNum = 0; 
	const string& resName = "Dpin96_1";

	double drvEdgeSave;
	double stbEdgeSave;
	double stbEdge;

	int firstTime = 1;
	
	// get all members in 'SigGroup'
	cscTester->SignalMap()->Signal("odds")->getMemberNames(sigNamesOdds);
	cscTester->SignalMap()->Signal("evens")->getMemberNames(sigNamesEvens);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// find pass / fail transition points for every channel
	for (sigItrOdds = sigNamesOdds.begin(), sigItrEvens = sigNamesEvens.begin();
	     sigItrOdds != sigNamesOdds.end(); sigItrOdds++, sigItrEvens++) {	     	
		// get channel number for printout
		cscTester->SignalMap()->Signal(*sigItrOdds)->getChannelNumbers(siteNum, resName, channelNumOdds);
		cscTester->SignalMap()->Signal(*sigItrEvens)->getChannelNumbers(siteNum, resName, channelNumEvens);
		// get drv and stb value 	
		drvEdgeSave = myWft->Signal(*sigItrEvens)->Wfc('0')->getTime(0);
		stbEdgeSave = myWft->Signal(*sigItrOdds)->Wfc('L')->getTime(0);	
		// for (stbEdge = 70.0e-9; stbEdge <= 200.0e-9; stbEdge += 1.0e-9) {
		for (stbEdge = 0.0e-9; stbEdge <= userPeriodVal; stbEdge += 1.0e-9) {
			myWft->Signal(*sigItrOdds)->Wfc('L')->setTime(0, stbEdge);
			cscTester->Seq()->start(patName);
			while (cscTester->Seq()->getRunStatus() == BUSY);
			status = cscTester->Seq()->getFailStatus();
			// print out first point tested and assign lastResult
			if (firstTime == 1) {
                if (channelNumEvens.size() > 0)
                {
				    printf("\n\tChannel: %2d\tdrvEdge = %3.0fns", channelNumEvens[0], drvEdgeSave * 1.0e9);
				    fflush( NULL );
                }
                if (channelNumOdds.size() > 0)
                {
				    printf("\t\tChannel: %2d\tstbEdge = %3.0fns : ", channelNumOdds[0], stbEdge * 1.0e9);
				    fflush( NULL );
                }
				status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
				lastResult = status;
				firstTime = 0;
			}
			if (status != lastResult) {
				printf("\tstbEdge = %3.0fns : ", stbEdge * 1.0e9);
				fflush( NULL );
				status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
				lastResult = status;
			}
		}
	firstTime = 1;	
	// restore stbEdge value
	myWft->Signal(*sigItrOdds)->Wfc('L')->setTime(0, stbEdgeSave);
	}

	return;

} // end RunPattern()

/*****************/
/*** GetCmd () ***/
/*****************/

void GetCmd () {

	printf ("\n%s ", CMD_LINE_PROMPT);	// command line prompt
	fflush( NULL );

	gets (TmpBuffer);

	if (strcmp (TmpBuffer, "run") == 0) {
		ExecCmd = RUN;
	}
	else if (strcmp (TmpBuffer, "apitest") == 0) {
		if (apiTest) {
			apiTest = OFF;
			capiTest = "OFF";
		}
		else {
			apiTest = ON;
			capiTest = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "dctest") == 0) {
		if (dcTest) {
			dcTest = OFF;
			cdcTest = "OFF";
		}
		else {
			dcTest = ON;
			cdcTest = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "ppmutest") == 0) {
		if (PPmuTest) {
			PPmuTest = OFF;
			cPPmuTest = "OFF";
		}
		else {
			PPmuTest = ON;
			cPPmuTest = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "functest") == 0) {
		if (FuncTest) {
			FuncTest = OFF;
			cFuncTest = "OFF";
		}
		else {
			FuncTest = ON;
			cFuncTest = "ON";
		}
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "functest_label" ) == 0 )
	{
		if( FuncTestLabel )
		{
			FuncTestLabel = OFF;
			cFuncTestLabel = "OFF";
		}
		else
		{
			FuncTestLabel = ON;
			cFuncTestLabel = "ON";
		}
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "functest_stall" ) == 0 )
	{
		if( FuncTestStall )
		{
			FuncTestStall = OFF;
			cFuncTestStall = "OFF";
		}
		else
		{
			FuncTestStall = ON;
			cFuncTestStall = "ON";
		}
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "sleeptest" ) == 0 )
	{
		if( SleepTest )
		{
			SleepTest = OFF;
			cSleepTest = "OFF";
		}
		else
		{
			SleepTest = ON;
			cSleepTest = "ON";
		}
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "periodSearchTest" ) == 0 )
	{
		if( SearchPeriod == ON )
		{
			SearchPeriod = OFF;
			cSearchPeriod = "OFF";
		}
		else
		{
			SearchPeriod = ON;
			cSearchPeriod = "ON";
		}
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "edgeSearchTest" ) == 0 )
	{
		if( SearchEdge == ON )
		{
			SearchEdge = OFF;
			cSearchEdge = "OFF";
		}
		else
		{
			SearchEdge = ON;
			cSearchEdge = "ON";
		}
	}
	else if( strcmp( TmpBuffer, "levelSearchTest" ) == 0 )
	{
		if( SearchLevel == ON )
		{
			SearchLevel = OFF;
			cSearchLevel = "OFF";
		}
		else
		{
			SearchLevel = ON;
			cSearchLevel = "ON";
		}
	}
	else if (strcmp (TmpBuffer, "guardband") == 0) {
		printf ("\n\t Enter Guardband Value:\ndmd_guardband> " );
		fflush( NULL );
		gets (TmpBuffer);
		guardBand = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "samples") == 0) {
		printf ("\n\t Enter Sample Size:\ndmd_sampleSize> " );
		fflush( NULL );
		gets (TmpBuffer);
		maxSamples = atoi (TmpBuffer);
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "periodSearch" ) == 0 )
	{
		periodSearchSetup();
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "edgeSearch" ) == 0 )
	{
		edgeSearchSetup();
		ExecCmd = NOP;
	}
	else if( strcmp( TmpBuffer, "levelSearch" ) == 0 )
	{
		levelSearchSetup();
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setvih") == 0) {
		printf ("\n\t Enter Vih Value:\ndmd_setvih> " );
		fflush( NULL );
		gets (TmpBuffer);
		userVihVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setvil") == 0) {
	        printf ("\n\t Enter Vil Value:\ndmd_setvil> " );
		fflush( NULL );
		gets (TmpBuffer);
		userVilVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setperiod") == 0) {
		printf ("\n\t Enter Period Value:\ndmd_setperiod> " );
		fflush( NULL );
		gets (TmpBuffer);
		userPeriodVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setedge") == 0) {
	        printf ("\n\t Enter Edge Value:\ndmd_setedge> " );
		fflush( NULL );
		gets (TmpBuffer);
		userEdgeVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setstb") == 0) {
	        printf ("\n\t Enter Stb Value:\ndmd_setstb> " );
		fflush( NULL );
		gets (TmpBuffer);
		userStbVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "firstrun") == 0) {
		printf ("\n\t Enter firstrun Value [0 or 1]:\ndmd_firstrun> " );
		fflush( NULL );
		gets (TmpBuffer);
		firstRun = atoi (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "delay") == 0) {
	        printf ("\n\t Enter Delay Value:\ndmd_dely>" );
		fflush( NULL );
		gets (TmpBuffer);
		delay = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "timer") == 0) {
		if (TimerMode == ON) {
			TimerMode = OFF;
			cTimerMode = "OFF";
		}
		else {
			TimerMode = ON;
			cTimerMode = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "scopetp") == 0) {
		setTestPoint();
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "sweeper") == 0) {
		printf("\nSweeper...\n");
		fflush( NULL );
		sweepPeriod();
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "exit") == 0) {
		ExecCmd = QUIT;
	}
	else {
		ExecCmd = NOP;
		printf ("\nCommand List:\n				\
						\n  run					\
						\n  exit				\
						\n						\
						\n  Test Menu:			\
						\n						\
						\n    apitest\t%s		\
						\n    dctest\t%s		\
						\n    ppmutest\t%s		\
						\n    functest\t%s		\
						\n    functest_label\t%s	\
						\n    functest_stall\t%s	\
						\n    sleeptest\t\%s		\
						\n    edgeSearchTest\t%s		\
						\n    periodSearchTest\t%s		\
						\n    levelSearchTest\t%s		\
						\n						\
						\n  Search Setup:		\
						\n    periodSearch: start=%3.2e end=%3.2e, resolution=%2.1e, method=%d, 1stPassFail=%d, lastPassFail=%d	\
						\n    edgeSearch: start=%3.2e end=%3.2e, resolution=%2.1e, method=%d, 1stPassFail=%d, lastPassFail=%d, event=%d \
						\n    levelSearch: start=%4.2f end=%4.2f, resolution=%2.1f, method=%d, 1stPassFail=%d, lastPassFail=%d, range=%3.2f \
						\n		\
						\n  DC Setup:			\
						\n						\
						\n    setvih\t%4.3fV	\
						\n    setvil\t%4.3fV	\
						\n    guardband\t%4.3fV	\
						\n    samples\t%d		\
						\n 						\
						\n  AC Setup:			\
						\n						\
						\n    setperiod\t%4.1fns	\
						\n    setedge\t%4.1fns	\
						\n    setstb\t%4.1fns	\
						\n 						\
						\n  Utilities:			\
						\n						\
						\n    firstrun\t\%d		\
						\n    delay\t%4.3f		\
						\n    timer\t%s			\
						\n    scopetp			\
						\n						\
						\n\n", 
						capiTest, cdcTest, cPPmuTest, cFuncTest, cFuncTestLabel, cFuncTestStall, cSleepTest, cSearchEdge, cSearchPeriod, cSearchLevel,
						startPeriod, endPeriod, resPeriod, methodPeriod, firstPassPeriod, lastPassPeriod,
						startEdge, endEdge, resEdge, methodEdge, firstPassEdge, lastPassEdge, eventEdge,
						startLevel, endLevel,resLevel, methodLevel, firstPassLevel, lastPassLevel, rangeLevel,
						userVihVal, userVilVal,  
						guardBand, maxSamples,(userPeriodVal*1e9), (userEdgeVal*1e9), (userStbVal*1e9), firstRun, delay, cTimerMode);
						fflush( NULL );
	}

	return;

} // end of GetCmd()


/***********************/
/*** setTestPoint () ***/
/***********************/

void setTestPoint() {

unsigned long currentPage;
unsigned long testPoint;
unsigned long testPointSelection;
unsigned long scopeTp1 = 0xa00070;
unsigned long scopeTp2 = 0xa00078;
unsigned long boc_0 = 0x0;
unsigned long boc_1 = 0x1;
unsigned long scope_sync = 0x4;
unsigned long pg_busy = 0x30;
unsigned long pf = 0x31;
unsigned long sf = 0x32;
unsigned long global_sf = 0x33;
unsigned long global_pf = 0x34;
    	
	printf("\n1) scopeTp1");
	printf("\n2) scopeTp2");
	printf("\n");
	printf("\nEnter Scope Sync Test Point: ");	
	fflush( NULL );
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
	case 1: testPoint = scopeTp1;
			break;
	case 2: testPoint = scopeTp2;
			break;
	default: printf("\nInvalid Selection\n");
	fflush( NULL );
			return;
	}

	printf("\n1) boc_0");
	printf("\n2) boc_1");
	printf("\n3) scope_sync");
	printf("\n4) pg_busy");
	printf("\n5) pf");
	printf("\n6) sf");
	printf("\n7) global_sf");
	printf("\n8) global_pf");
	printf("\n");
	printf("\nEnter Scope Sync Selection: ");	
	fflush( NULL );
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
	case 1: testPointSelection = boc_0;
			break;
	case 2: testPointSelection = boc_1;
			break;
	case 3: testPointSelection = scope_sync;
			break;
	case 4: testPointSelection = pg_busy;
			break;
	case 5: testPointSelection = pf;
			break;
	case 6: testPointSelection = sf;
			break;
	case 7: testPointSelection = global_sf;
			break;
	case 8: testPointSelection = global_pf;
			break;
	default: printf("\nInvalid Selection\n");
			fflush( NULL );
			return;
	}
    
	cscDirect->read  (sdc_mod[0], sdc_slot[0], 0x10, currentPage); 				// save current page
	cscDirect->write (sdc_mod[0], sdc_slot[0], 0x10, 0x4);      				// page register for Instr Ctrl 
	cscDirect->write (sdc_mod[0], sdc_slot[0], testPoint, testPointSelection); 	// set test point 1 pg_busy
	cscDirect->write (sdc_mod[0], sdc_slot[0], 0x10, currentPage); 				// restore page

	ExecCmd = NOP;

} // end of setTestPoint()


/**********************/
/*** sweepPeriod () ***/
/**********************/

void sweepPeriod() {

CSCTimingInterface* myTiming = cscTester->Timing("grossFuncTiming");
CSCWaveformTableInterface* myWft = myTiming->Wft("wftStbPass");
CSCWaveformCharacterInterface* myWfc_0 = myWft->Signal("dp1_ch0")->Wfc('0');
CSCWaveformCharacterInterface* myWfc_1 = myWft->Signal("dp1_ch0")->Wfc('1');
CSCWaveformCharacterInterface* myWfc_Z = myWft->Signal("dp1_ch0")->Wfc('Z');
    
	for (double period = 100.0e-9; period > 20.0e-9; period -= 1.0e-9) {
		printf("\nperiod value = %4.2fns", period*1e9);
		fflush( NULL );
		myWft->setPeriod(period);
		usleep(10000);
		funcTest();
	}

} // end of sweepPeriod() 



