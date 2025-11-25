//
//
//
//************************************************//
//************************************************//
//************************************************//
//   prog:			Syscal (AC Calibration)       //
//   author: 		Jim Atkinson                  //
//   date:   		8/20/04                       //
//                                                //
//************************************************//
//************************************************//
//************************************************//
//
//
//

#include <unistd.h>
#include <ctype.h>
#include <iostream>
#include <string>
#include <stdio.h>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <bitset>
#include "gpib_wrapper.h"
#include <cmath>
#include "CscDmd.h"
#include "syscal.h"

#include "timer.h"
#include "CSCHP34401AMeter.h"

#include "CSCInterSlotAcCalInterface.h"

#include "LoadBoardAccalEeprom.h"
#include "SysCalNvram.h"
#include <string>
#include <iostream>
#include <cstdlib>

using namespace CSC::DMD;

// timer variables

int TimerMode = ON;        

// hack
double DH_drive;
double DL_drive;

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
static double delay = 1.0e-3;

static double userVihVal = 3.0;
static double userVilVal = 0.0;
static double userPeriodVal = 200.0e-9;
static double userEdgeVal = 100.0e-9;
static double userStbVal = 150.0e-9;

static double userDpsIlimitHi = 100.0 MA;
static double userDpsIlimitLo = -100.0 MA;
static double userDpsIrange = IR_200MA;
static double userDpsVforce = 1.0;

static char* cUserDpsChannel = "dps4_ch0";
static char* cDpsLoad = " ";
static float RTDFail = 6.0e-9;

static char	TmpBuffer	[BUFSIZE];

unsigned long module[10];
unsigned long slot[10];

// static int		nFirstTime = 1;		// used for pattern load on first run only

// mode variables

int ExecCmd;

static int apiTest = OFF;
			
static int dcTest = OFF;
static int PPmuTest = OFF;
static int DpsTest = OFF;
static int Pattern1 = OFF;
static int Pattern2 = OFF;
static int Pattern3 = OFF;
static int Pattern4 = OFF;
static int Pattern5 = OFF;
static int SearchTest = OFF;
static int SearchPeriod = OFF;
static int Sweep = OFF;
static int Cal = OFF;
static int mCal = OFF;
static int Loop = OFF;
static int maxSamples = 2;

static int Verncal = OFF;

static char* capiTest = "OFF";
static char* cdcTest = "OFF";
static char* cPPmuTest = "OFF";
static char* cDpsTest = "OFF";
static char* cPattern1 = "OFF";
static char* cPattern2 = "OFF";
static char* cPattern3 = "OFF";
static char* cPattern4 = "OFF";
static char* cPattern5 = "OFF";
static char* cSearchTest = "OFF";
static char* cSearchPeriod = "OFF";
static char* cSweep = "OFF";
static char* cCal = "OFF";
static char* cmCal = "OFF";
static char* cTimerMode = "OFF";

static vector <unsigned int> chnls;
static bool oldcal = FALSE;
using namespace std;

void test()
{
    Calibrate Cal;
    Cal.data_init("all_pins");
    boardAlign("all_boards", Cal);
}

void test_id()
{
    write_ldbd_id();
    read_ldbd_id();
}
	   
void DIBUtest ()
{
// power-up 5v on DIBU
    cout << "turn On P5V supplies" << endl; 
    cscTester->DIBU()->Signal("P5V")->turnOnSupply(KEEP_ON);
    gets (TmpBuffer); // wait for key

    cscTester->DIBU()->Signal("CBit_00")->turnOnCBits();
    cout << "Turn on all CBit 00 => " << endl;
    gets (TmpBuffer); // wait for key
    cscTester->DIBU()->Signal("CBit_00")->turnOffCBits();
    cout << "Turn off all CBit 00 => " << endl;
    gets (TmpBuffer); // wait for key

    cscTester->DIBU()->Signal("CBit_01")->turnOnCBits();
    cout << "Turn on all CBit 01 => " << endl;
    gets (TmpBuffer); // wait for key
    cscTester->DIBU()->Signal("CBit_01")->turnOffCBits();
    cout << "Turn off all CBit 01 => " << endl;
    gets (TmpBuffer); // wait for key

    cout << "turn OFF P5V supplies" << endl; 
    cscTester->DIBU()->Signal("P5V")->turnOffSupply();

}


void vern_cal()
{
    CalVernier Vcal;
    vector<VernierData>::iterator vcal_itr;
    vector<PicoData>::iterator pcal_itr;
    vector<NanoData>::iterator ncal_itr;
    const string sigSlot[10] = {"dp0_ch0_95","dp1_ch0_95","dp2_ch0_95",
                                "dp3_ch0_95","dp4_ch0_95","dp5_ch0_95",
                                "dp6_ch0_95","dp7_ch0_95","dp8_ch0_95",
                                "dp9_ch0_95"};
    int i, slot;
    string s1;
    unsigned long int module, board, currentPage;
    string sigGroup;

    std::string chnlList = cscExec->UserFlag()->getString("VernCalChnlList");
    if ( chnlList == "" ){
	oldcal = TRUE;
    }

    module = 0;
    initCalRam ("all_pins");
    vern_get_chnls( chnlList );
    Vcal.data_init("all_pins");
/*
    for (vcal_itr = Vcal.data.begin(), i=0; vcal_itr != Vcal.data.end(); ++vcal_itr, i++) {
        for (pcal_itr = (*vcal_itr).pdata.begin(); 
             pcal_itr != (*vcal_itr).pdata.end(); ++pcal_itr) {

            cout << "OMNI " << i << ":" 
                 << "pico codes: 0x" << hex << (*pcal_itr).vernier_code 
                 << " pico value = " << dec 
                 << (*pcal_itr).vernier_value * 1e12
                 << endl;
        }

        for (ncal_itr = (*vcal_itr).ndata.begin(); 
            ncal_itr != (*vcal_itr).ndata.end(); ++ncal_itr) {

            cout << "OMNI " << i << ":" 
                 << "nano codes: 0x" << hex << (*ncal_itr).vernier_code
                 << " nano value = " << dec 
                 << (*ncal_itr).vernier_value * 1e12
                 << endl;
        }
    }
*/
    do {
        cout << "Enter which DPIN96 Slot(0-9) you want to Vernier Calibrate: ";
        cout << endl;
        // TODO:  Don't use a hard-coded resource name.  
        //           2005-11-18,  BJW.
        // OK: We do this and use dp0_ch0_95/Dpin96_0, select by res file
        // Later...  2005-12-20 JMA

        slot  = cscTester->SignalMap()->
                Resource("Dpin96_0")->getSlotNumber();
        cout << "You entered " << slot << endl;
    } while (slot > 9);

    // save current page
	cscDirect->read  (module, slot, 0x10, currentPage); 	
    // page register for OMNI 0 
	cscDirect->write (module, slot, 0x10, 0x0);      
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // write channel 0 reg 
	cscDirect->write (module, slot,0x800004,(board * 96));
    // restore page
	cscDirect->write (module, slot, 0x10, currentPage); 		

    sigGroup = "dp0_ch0_95"; // select slot by res file
    
    cout << "Vernier Calibration - Slot: " << slot << " " << sigGroup << endl;


    isWaveThere();
    Vcal.ldbd.ldbdPwr( AccalLDBD::RLY_LDBD_ON );
    vern_meas(TG2,"Timing","wft","syschkPat3",sigGroup,'1', Vcal );
    Vcal.ldbd.ldbdPwr( AccalLDBD::RLY_LDBD_OFF );
    vern_calc(Vcal);
    write_ver_file(sigGroup,Vcal); 
    return;
}


void testVernier()
{
    unsigned long currentPage;
    unsigned long channel;
    unsigned long vern_val;
    unsigned long module;
    unsigned long slot, board;

    channel = 0; 

    write_vernier ("Dpin96_1",channel,0x123);
    
    cout << "testVernier" << endl;

    module = cscTester->SignalMap()->Resource("Dpin96_1")->getChassisNumber();
	slot = cscTester->SignalMap()->Resource("Dpin96_1")->getSlotNumber();
    // save current page
	cscDirect->read  (module, slot, 0x10, currentPage); 	
    // page register for OMNI 
	cscDirect->write (module, slot, 0x10, 0x0);      
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // write channel reg 
	cscDirect->write (module, slot,0x800004,(board * 96) + channel);
    // read
	cscDirect->read  (module, slot, 0xC04800, vern_val); 	
    cout << "vernier value = " << hex << vern_val << endl;
    // restore page
	cscDirect->write (module, slot, 0x10, currentPage); 		
}

void testMeter()
{

    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);
    char strRst[100];
    int imax = 100;
    double Vres;
    double voltage;
    char *idn = "HEWLETT-PACKARD,34401A,0,10-5-2";

    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

    HP_Meter.getMeterID(strRst,imax);

    cout << "DMM_ID= " << strRst << endl;
/*
    if (strncmp(idn,strRst,30) == 0)
      cout << " HP34401A meter ***PASS***\n";
    else {
      cout << " HP34401A meter ***FAIL***\n";
	  gets (TmpBuffer);
    }
*/
} 

void
displayOneModuleInterSlotCal ( int moduleNumber,
			      const CSCInterSlotAcCalInterface::InterSlotCalValuesMap&
			       oneModuleInterSlotCal  )
{
    CSCInterSlotAcCalInterface::InterSlotCalValuesMap::const_iterator perSlotItor = 
	oneModuleInterSlotCal.begin ( );

    for ( ; perSlotItor != oneModuleInterSlotCal.end ( ); ++perSlotItor ) {
	int slot = perSlotItor->first;
	double calValue = perSlotItor->second;
	cout << setw ( 4 ) << moduleNumber
	     << setw ( 5 ) << slot 
	     << setw ( 12 ) << calValue <<
	    endl;
    }
}

void
displayInterSlotCal ( )
{
    static bool done = true;

    CSCInterSlotAcCalInterface::AllModuleInterSlotCalMap allModulesInterSlotCal;
    
    cscDirect->InterSlotAcCal ( )->
	getAllInterSlotCalValues ( allModulesInterSlotCal );

    CSCInterSlotAcCalInterface::AllModuleInterSlotCalMap::const_iterator itor = 
	allModulesInterSlotCal.begin ( );

    for ( ; itor != allModulesInterSlotCal.end ( ); ++itor ) {

	displayOneModuleInterSlotCal ( itor->first, itor->second );
    }

    if ( done ) exit ( 0 );
}

//*******************//
//*** user_main() ***//
//*******************//

int user_main(void)
{

    double measValue;
    START_FUNC_TIMER(0);		// user_main() func timer

 	initialize();
        cscExec->UserFlag()->setInt("ACCalStatusCode", 0);  // PASS

    cscExec->Datalog()->RealTime()->setMode(ALL);  // set datalog 
    cscExec->Datalog()->disableQueue();  // set datalog 
    cscExec->Datalog()->setCount(10);  // set log count
    cscExec->Override()->setMode(ALL); // override any fails.

    system_test(); 
}

FILE *fpSystemTest;

void open_input_file(void)
{
   string filename;
   filename = cscExec->UserFlag()->getString("ACCalSystemCmdsFile");
   fpSystemTest = fopen(filename.c_str(), "r");
   if (fpSystemTest == 0)  {
      cerr << "Could not open file " << filename.c_str() << " !" << endl;
      cerr << "at file " << __FILE__ << ", line " << __LINE__ << endl;
      throw;
   }
}

void close_input_file(void)
{
   (void) fclose(fpSystemTest);
}

//*******************//
//*** system_test ***//
//*******************//

int system_test(void)
{

    double measValue;

	START_FUNC_TIMER(0);		// user_main() func timer

        open_input_file();

	// start tester main loop

	while(1) {			// test executive loop

		GetCmd();		// menu entry

		switch(ExecCmd) {


		case QUIT:
                                close_input_file();
                                return (0);
				break;
		case RUN:	
				if (mCal) {
                   accal("all_pins");   // calTest
				}
				// dc tests
				if (dcTest) {
					dcLevelsTest("dpinLevels", "all_pins");	
				}
				if (PPmuTest) {
                    contTest("all_pins", "all_pins");

                    //ppmuTest("dpinLevels", "sigGroupB", "sigGroupA", IFVM);	
    				// cmrrChar("dpinLevels", "dp0_ch0_single", "dp2_ch0_single", VFIM);	
				}
				// functional tests
				if (Pattern1 | Pattern2 | Pattern3 | Pattern4 | Pattern5) {
               //         while (1){   // }
                        funcTest();
                        cout << "Burst" << endl;
                        cout.flush();
              //          getTemp("dp2_temp",measValue);
				}
				if (SearchTest) {
                    Calibrate Cal;
                    Cal.data_init("all_pins");
                    pulseAlign("all_boards", Cal); 
				}
				if (SearchPeriod) { // test
                    test();
				}
				if (Sweep) {    // AKA verify
                 //   rtdTest("dp1_ch0_95");
                    if (Loop){
                        while (Loop) 
                            rtdTest("all_pins");
                    }else
                        rtdTest("all_pins");
                    Sweep = OFF;
				}
				if (Cal) {
                   //calTest("all_pins");   // calTest
                   accal("all_pins");   // calTest
                   // init_eeprom();
                    Cal = OFF;
				}
                if (Verncal) {
					vern_cal();	
                    Verncal = OFF;
				}
				break; // end of case: RUN
		default:	break;

		} // end switch

	} // end while (1) test executive loop
	
        close_input_file();

	STOP_FUNC_TIMER("dpin Test Program", 0);

	return(0);

}  // end user_main()



//********************//
//*** initialize() ***//
//********************//

void initialize()
{

	if (firstTime) {
	    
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

void CreateDcLevels(const string& Level)
{

	// CSCDCLevelsInterface* ptrDcLevels = cscTester->createDCLevels();

	// signals

    return;

} // end CreateDcLevels()

//**********************//
//*** dcLevelsTest() ***//
//**********************//

void dcLevelsTest(const string& Level, const string& SigGroup)
{

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels()->Signal(SigGroup);
vector<string> sigNames;
		
	ptrDcPins->disableDriver();

    // set meas voltage mode for adc connection path
    
    cscTester->PinPMU()->Signal(SigGroup)->setForceMode(IFVM);
    cscTester->SignalMap()->Signal(SigGroup)->getMemberNames(sigNames);
	
    // Vih Test

	cout << endl << "Vih dcLevelsTest - Vil = " << userVilVal << "V" <<  endl;
	ptrDcPins->setForceHi();
    ptrDcPins->setVIL(userVilVal, VR_8);
    vihVilLevelTest ("dpinLevels", sigNames, VIH_TEST);

    // Vil Test

	cout << endl << endl << "Vil dcLevelsTest - Vih = " << userVihVal << "V" << endl;
    ptrDcPins->setForceLo();
    ptrDcPins->setVIH(userVihVal, VR_8);
    vihVilLevelTest ("dpinLevels", sigNames, VIL_TEST);

} // end dcLevelsTest()


//*************************//
//*** vihVilLevelTest() ***//
//*************************//

void vihVilLevelTest(const string& Level, vector<string> &sigNames, int vihVilTest)
{

vector<string>::const_iterator sigItr;
vector<string> sigResourceName;
vector<unsigned long int> channelNum;
double resultMax = -999.9 , resultMin = 999.9;
double vihVilVal;
double getVihVilVal;
double result;
char* passFail;
char* vihVilString;
int samples;
const unsigned long int siteNum = 0;


	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector 'channelNum' will have a single element

	for (sigItr = sigNames.begin(); sigItr != sigNames.end(); ++sigItr) {
		cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNum);
		cscTester->ADC()->Signal(*sigItr)->connect();
		// set vih/vil on signal and measure using ADC
		for (vihVilVal = 6.0; vihVilVal >= -1.0; vihVilVal -= 1.0) {
			switch (vihVilTest) { 
			case VIH_TEST: 
				cscTester->DCLevels()->Signal(*sigItr)->setVIH(vihVilVal, VR_8);
				vihVilString = "Vih";
                getVihVilVal = cscTester->DCLevels()->Signal(*sigItr)->getVIH();
				break;
			case VIL_TEST:
				cscTester->DCLevels()->Signal(*sigItr)->setVIL(vihVilVal, VR_8);
				vihVilString = "Vil";
				getVihVilVal = cscTester->DCLevels()->Signal(*sigItr)->getVIL();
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
                                cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
			}
			else {
				passFail = "pass";
			}

			if (passFail == "FAIL") {
// obsolete                cscExec->Output()->debugprintf("\nSignal: %s \tChannel: %2d\t%sValue = %5.2f Adc Result: Min = %6.3f Max = %6.3f Noise = %6.3f Guardband = %5.3f Delta = %6.3f %s", (*sigItr).c_str(), channelNum[0], vihVilString, getVihVilVal, resultMin, resultMax, (resultMax - resultMin), guardBand, (vihVilVal - result), passFail);
			}
		}
		// disconnect ADC from channel under test
		cscTester->ADC()->Signal(*sigItr)->disconnect();
		cscTester->DCLevels()->Signal(*sigItr)->disableDriver();
    }

} // end vihVilLevelTest()


//******************//
//*** ppmuChar() ***//
//******************//

void ppmuChar(const string& Level, const string& SigGroup)
{

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels()->Signal(SigGroup);
CSCDCLevelsPerSignalInterface* ptrEvens = cscTester->DCLevels()->Signal("all_evens");
CSCDCLevelsPerSignalInterface* ptrOdds = cscTester->DCLevels()->Signal("all_odds");
CSCDCLevelsPerSignalInterface* ptrAll = cscTester->DCLevels()->Signal("all_pins");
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
	ptrAll->setVIH(0.0, VR_8);
	ptrAll->setVIL(0.0, VR_8);

  //  VIL applied as static drive low during pattern execution, overriding the pattern data. Also, enable the driver on enable side.
  //  If given signal or signal group is assigned to channel driver,
  //  this API applies VIL as static drive low during pattern execution, overriding the pattern data.

    ptrAll->setForceLo();
	cout << endl << "dc levels set" << endl;

	ptrPPmu->Signal("all_pins")->setForceMode(VFIM);
	ptrPPmu->Signal("all_pins")->setVForce(1.0, VR_8);                
	ptrPPmu->Signal("all_pins")->setILimitHi(25.0e-3, IR_32MA);        
	ptrPPmu->Signal("all_pins")->setILimitLo(15.0e-3, IR_32MA);
	ptrPPmu->Signal("all_pins")->connect();                                 
	ptrPPmu->Signal("all_pins")->turnOn();
	cscExec->Test()->setCurrentName("PPmuChar");
	cscUtil->wait(200.0e-6);   

	cout << endl << "ppmu set" << endl;
   		
	// get all members in 'SigGroup'

	cscTester->SignalMap()->Signal("all_pins")->getMemberNames(sigNames);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element

	// for (sigItr = sigNames.begin(); sigItr != sigNames.end(); ++sigItr) {
		// cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, resName, channelNum);
		// cscExec->Output()->debugprintf("\nSignal: %s\tChannel: %2d", (*sigItr).c_str(), channelNum[0]);
		// cscExec->Test()->pinPmu(*sigItr, PINPMU_GONOGO);
    cscExec->Test()->pinPmu("all_pins", PINPMU_GONOGO);

#if 0
		cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, resName, channelNum);
		for (forceVoltage = 6.0; forceVoltage >= -1.0; forceVoltage -= 1.0) {
			ptrPPmu->Signal(*sigItr)->setVForce(forceVoltage, VR_8);
			resultMax = -999.9;
			resultMin = 999.9;
			cscUtil->wait(500.0e-6);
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
			if (result > (forceVoltage + guardBand) || result < (forceVoltage - guardBand)) {
				passFail = "FAIL";
			}
			else {
				passFail = "pass";
			}

			if (passFail == "FAIL") {
				cscExec->Output()->debugprintf("\nSignal: %s\tChannel: %2d\t%sValue = %5.2f Adc Result: Min = %6.3f Max = %6.3f Noise = %6.3f Guardband = %5.3f Delta = %6.3f %s", 
										  (*sigItr).c_str(), channelNum[0], "VForce ", forceVoltage, resultMin, resultMax, (resultMax - resultMin), 
											   guardBand, (forceVoltage - result), passFail);
			}
		}
#endif
		// disconnect ADC from channel under test
		// cscTester->ADC()->Signal(*sigItr)->disconnect();  
    // }

	ptrPPmu->Signal("all_pins")->turnOff ();
	ptrPPmu->Signal("all_pins")->disconnect ();
	ptrDcPins->enableDriver();
    ptrAll->setForcePattern();

} // end ppmuChar()


//******************//
//*** ppmuTest() ***//
//******************//

void ppmuTest(const string& Level, 
    const string& sigGroupA, 
    const string& sigGroupB,
    const enum CSCForceMode fMode)
{

CSCDCLevelsPerSignalInterface* ptrGroupA = cscTester->DCLevels()->Signal(sigGroupA); // force/measure 
CSCDCLevelsPerSignalInterface* ptrGroupB = cscTester->DCLevels()->Signal(sigGroupB); // measure/force
CSCDCLevelsPerSignalInterface* ptrAllPins = cscTester->DCLevels()->Signal("all_pins"); // all_pins
CSCPinPMUInterface* ptrPPmu = cscTester->PinPMU();

vector<string> sigNames;
vector<string> failSigNames;
vector<string>::const_iterator sigItr;
vector<unsigned long int> channelNum;
double forceVoltage = 1.0;
double forceCurrent = 1.0e-3;
double result;
char* passFail;
double resultMax = -999.9 , resultMin = 999.9;
int samples;
const unsigned long int siteNum = 0;
const string& all_pins = "all_pins";

	cout << endl << "Pin Pmu Test" << endl;

	ptrAllPins->disableDriver();    //all
        
	ptrPPmu->Signal(sigGroupA)->setForceMode(fMode); // either VFIM or IFVM

    // if NOT all_pins set groupB to load groupA
    if (sigGroupA != all_pins) { 
        ptrGroupB->setVIH(0.0, VR_8);
        ptrGroupB->setVIL(0.0, VR_8);
        ptrGroupB->setForceLo();
    }

	switch (fMode) {
	case VFIM:
        // force GroupA force Voltage into GroupB ~50 Ohm driver and measure I
        // 1V -> ~20MA
        // or if all_pins force all pins in some load
	    cscExec->Test()->setCurrentName("PPmuTest_VFIM");
	    ptrPPmu->Signal(sigGroupA)->setVForce(forceVoltage, VR_8);                
	    ptrPPmu->Signal(sigGroupA)->setILimitHi(32.0e-3, IR_32MA);        
	    ptrPPmu->Signal(sigGroupA)->setILimitLo(10.0e-3, IR_32MA);
	    break;
	case IFVM:
        // force GroupA force Current into GroupB ~50 Ohm driver and measure V
        // 1MA -> 50mV
        // or if all_pins force all pins in some load
	    cscExec->Test()->setCurrentName("PPmuTest_IFVM");
        ptrPPmu->Signal(sigGroupA)->setIForce(forceCurrent, IR_32MA);                
        // TEMP TEST measuring VIH @ 3.0v <<---------
	    ptrPPmu->Signal(sigGroupA)->setVLimitHi(3.1, VR_8);        
	    ptrPPmu->Signal(sigGroupA)->setVLimitLo(2.9, VR_8);
        ptrGroupB->setVIH(3.0, VR_8);
        ptrGroupB->setVIL(0.0, VR_8);
        ptrGroupB->setForceHi();
	    break;
	default: printf("\n ***** Invalid PPMU TEST MODE ****\n");
		return;
    }
	ptrPPmu->Signal(sigGroupA)->connect();                                 
	ptrPPmu->Signal(sigGroupA)->turnOn();

	cscUtil->wait(200.0e-6);   

	// get all members in 'SigGroup'

	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNames);
    // set datalog
    cscExec->Datalog()->RealTime()->setMode(ALL);  // set datalog to log adc result
    cscExec->Override()->setMode(ALL); // override any fails.
    // test
    cscExec->Test()->pinPmu(sigGroupA, PINPMU_GONOGO);

    // need to do something here >>>>>   PinnPMUGetFailSignals 
	// ptrAllPins->GetFailSignals(failSigNames);

	// disconnect ADC from channel under test
	// cscTester->ADC()->Signal(*sigItr)->disconnect();  

	ptrPPmu->Signal(sigGroupA)->turnOff();
	ptrPPmu->Signal(sigGroupA)->disconnect();
	ptrAllPins->enableDriver();
    ptrGroupB->setForcePattern();

} // end ppmuTest()


//******************//
//*** cmrrCharTest() ***//
//******************//

void cmrrChar(const string& Level, 
    const string& sigGroupA, 
    const string& sigGroupB,
    const enum CSCForceMode fMode)
{

CSCDCLevelsPerSignalInterface* ptrGroupA = cscTester->DCLevels()->Signal(sigGroupA); // force/measure 
CSCDCLevelsPerSignalInterface* ptrGroupB = cscTester->DCLevels()->Signal(sigGroupB); // measure/force
CSCDCLevelsPerSignalInterface* ptrAllPins = cscTester->DCLevels()->Signal("all_pins"); // all_pins
CSCPinPMUInterface* ptrPPmu = cscTester->PinPMU();

vector<string> sigNames;
vector<string>::const_iterator sigItr;
vector<unsigned long int> channelNum;
double forceVoltage = 1.0;
double forceCurrent = -100.0e-6;
double eLimit = 0.0;
double hiTol = 30.0e-6;
double loTol = -30.0e-6;
double result;
char* passFail;
double resultMax = -999.9 , resultMin = 999.9;
int samples;
const unsigned long int siteNum = 0;
const string& all_pins = "all_pins";

	cout << endl << "CMRR Char" << endl;
	cscExec->Test()->setCurrentName("CMRR");

	ptrAllPins->disableDriver();    //all
        
	ptrPPmu->Signal(sigGroupA)->setForceMode(VFIM); // either VFIM or IFVM
	ptrPPmu->Signal(sigGroupB)->setForceMode(IFVM); // either VFIM or IFVM


//    for (forceVoltage = 6.0; forceVoltage >= -1.0; forceVoltage -= 1.0) { // }
    for (eLimit = -forceCurrent/2; eLimit <= -forceCurrent*2; eLimit += 1.0e-6) {

        // VFIM
	    ptrPPmu->Signal(sigGroupA)->setVForce(forceVoltage, VR_8);                
	    ptrPPmu->Signal(sigGroupA)->setILimitHi(eLimit+hiTol, IR_512UA);        
	    ptrPPmu->Signal(sigGroupA)->setILimitLo(eLimit+loTol, IR_512UA);

        // IFVM
        // IFVM
        ptrPPmu->Signal(sigGroupB)->setIForce(forceCurrent, IR_512UA);                
	    ptrPPmu->Signal(sigGroupB)->setVLimitHi(100e-3, VR_8);        
	    ptrPPmu->Signal(sigGroupB)->setVLimitLo(25e-3, VR_8);

	    ptrPPmu->Signal(sigGroupA)->connect();                                 
	    ptrPPmu->Signal(sigGroupA)->turnOn();
	    ptrPPmu->Signal(sigGroupB)->connect();                                 
	    ptrPPmu->Signal(sigGroupB)->turnOn();

	    cscUtil->wait(100.0e-3);   

	    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNames);
        cscExec->Test()->pinPmu(sigGroupA, PINPMU_GONOGO);

	    ptrPPmu->Signal(sigGroupA)->turnOff();
	    ptrPPmu->Signal(sigGroupA)->disconnect();
	    ptrPPmu->Signal(sigGroupB)->turnOff();
	    ptrPPmu->Signal(sigGroupB)->disconnect();
    }
	ptrAllPins->enableDriver();
    ptrGroupB->setForcePattern();

} // end cmmrCharTest()


//****************//
//***dpsTest() ***//
//****************//

void dpsTest() {

const double FLT_80us = 80.0e-6;
double sampleInterval = 10.0e-6;
unsigned long numOfSamples = 1;
int index = 0;
double delay = 1.0e-3;

    CSCDPSPerSignalInterface* ptrDPS = cscTester->DPS()->Signal(cUserDpsChannel);         

	cout << endl << "PwrSupplyShortsTest" << endl << endl;

	// setup of all dps signals in parallel - then call test function

    ptrDPS->connect();
	ptrDPS->setIClamp(2.0, IR_2A);	        // set dps clamp to 10mA - default???
	ptrDPS->setIRange(userDpsIrange);		    // set irange to 200mA
	ptrDPS->setMeasFilter(FLT_80us);	    // set filter settle time
	ptrDPS->setMeasParam(index, delay, sampleInterval, numOfSamples);
	ptrDPS->setILimitHi(userDpsIlimitHi);	    // set hi limit 
	ptrDPS->setILimitLo(userDpsIlimitLo);		// set lo limit 

	cscExec->Test()->setCurrentName("Power Supply Shorts - VDD Test");	// test name for datalog
    
    ptrDPS->setVForce(userDpsVforce, VR_6);		        // set dps to 50mV
    cscExec->Test()->dps(cUserDpsChannel, index);    // measure Idps and compare against limits
	ptrDPS->setVForce(0.0, VR_6);		            // set dps to 0V
    ptrDPS->disconnect();

    
}  // end dpsTest()


//*******************//
//***slewRateTest() ***//
//*******************//

void slewRateTest() {

    pSlewResults slewData = (SlewResults *) malloc(sizeof (SlewResults));
    char tmpBuf[80];

	// drvSlewRate("grossFuncTiming", "wftRpass", "syschkPat1", "all_pins", "all_pins", '1', 22.0e-9, BINARY, slewData);	

	drvSlewRate("grossFuncTiming", "wftRpass", "syschkPat1", "xbrd_dp0_drv", "xbrd_dp0_drv", '1', 22.0e-9, BINARY, slewData);	

    cout 
        << endl
        << "Please install interconnect (load) board" << endl;

	gets (tmpBuf);

	drvSlewRate("grossFuncTiming", "wftRpass", "syschkPat1", "xbrd_dp0_drv", "xbrd_dp0_drv", '1', 22.0e-9, BINARY, slewData);	

    // x-board
	// drvSlewRate("grossFuncTiming", "wftRpass", "syschkPat1", "xbrd_dp0_drv", "xbrd_dp2_1_cmp", '1', 22.0e-9, BINARY, slewData);	
    // odd-even
	// drvSlewRate("grossFuncTiming", "wftRpass", "syschkPat1", "xbrd_dp0_drv", "odd_even_dp0_cmp", '1', 22.0e-9, BINARY, slewData);	


	
} // end slewRateTest()


//*******************//
//***rtdTest() ***//
//*******************//

void rtdTest( const string& sigGroup ) {

    TestData _TestData;
    double limit = 1.4e-9;
    double highGuardBand = 0.0;
    double lowGuardBand = 0.0;
    double hiLimit = 0.0;

    highGuardBand = cscExec->UserFlag()->getDouble("ACVerHighGuardBand");
    lowGuardBand  = cscExec->UserFlag()->getDouble("ACVerLowGuardBand");

    if ( highGuardBand <= lowGuardBand ){//apply the tighter guardband
      hiLimit = ( highGuardBand/100.0 ) * limit ;
    }else{
      hiLimit = ( lowGuardBand/100.0  ) * limit;
    }

    _TestData.min = 100e-9;
    _TestData.max = -100e-9;

    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();
    cscTester->DCLevels()->Signal("all_pins")->enableComparator();
    cscTester->DCLevels()->Signal("all_pins")->enableDriver();

    //                                     VIH,VIL,VOH,VOL
	//setDpinLevels("dpinLevels", "all_pins",3.0,0.0,1.5,1.5);
	setDpinLevels("dpinLevels", "all_pins",3.0,0.0,.75,.75); // VOL @ 25%

    //leading rising 
	roundTrip("FuncTiming", "wft", "syschkRZ", sigGroup, sigGroup, '1', 10.0e-9, LINEAR, _TestData, hiLimit );	
    //trailing falling
	roundTrip("FuncTiming", "wft", "syschkRZL", sigGroup, sigGroup, '3', 50.0e-9, LINEAR, _TestData, hiLimit );	
    //leading falling
	roundTrip("FuncTiming", "wft", "syschkRTO", sigGroup, sigGroup, '0', 10.0e-9, BINARY, _TestData, hiLimit );	
    //trailing rising
	roundTrip("FuncTiming", "wft", "syschkRTOH", sigGroup, sigGroup, '2', 50.0e-9, BINARY, _TestData, hiLimit );	


    cout << endl << "Final Summary: Roundtrip search test: ";

    if (fabs(_TestData.max - _TestData.min) > hiLimit) {
    	cout << "RTD Spread Too Large: Limit = " << hiLimit << endl;
        cout << "Spread RTD = " << abs(_TestData.max - _TestData.min) * 1.0e9 << "NS"
             << endl;
        _TestData.failFlag = FAIL;
        cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }
    _TestData.failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;

    if (_TestData.failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

    cout << _TestData.msg.str() << endl;

    cout << "\tMin RTD = " << _TestData.min * 1.0e9 << "NS"
        << "\tMax RTD = " << _TestData.max * 1.0e9 << "NS"
        << "\tSpread RTD = " << abs(_TestData.max - _TestData.min) * 1.0e9 << "NS"
        << endl; 

    cout << _TestData.minMsg.str();
    cout << _TestData.maxMsg.str();

    // search the other direction
	// roundTrip("FuncPattern2.SearchReverse", "sigGroupB", "sigGroupA", 'L', LINEAR);	Can't do this yet
	
} // end rtdTest()


//*******************//
//***pulseAlign() ***//
//*******************//

void pulseAlign( const string& sigGroup, Calibrate &Cal) {


    vector<string> sigNames;
    vector<string> cbitNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<string>::const_iterator cbitItr;
    vector<double>::iterator itr;
    vector<CalData>::iterator cal_itr;

    // only do this once
    // Cal.data_init("all_pins");

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

	for (sigItr=sigNames.begin(); sigItr != sigNames.end(); sigItr++){
        cout << "Pulse width alignment for " << (*sigItr) << endl;
        pulse_cal(TG1, CAL_DH,"syschkPat3","Timing", "wft",(*sigItr),'1', 10.0e-9, LINEAR, Cal);	
    }
    return;
}


//*******************//
//***boardAlign() ***//
//*******************//

void boardAlign( const string& sigGroup, Calibrate &Cal) 
{

    vector<string> sigNames;
    vector<string> cbitNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<double>::iterator itr;
    vector<CalData>::iterator cal_itr;

    // only do this once
 //   Cal.data_init("all_pins");

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

	for (sigItr=sigNames.begin(); sigItr != sigNames.end(); sigItr++) {
        cout << "Board alignment for " << (*sigItr) << endl;
        brd2brd_cal(TG1, CAL_DH,"syschkPat3","Timing", "wft",(*sigItr),'1', 10.0e-9, LINEAR, Cal);	
    }
    return;
}


//*******************************//
//*** init_eeprom() for accal 3 *//
//*******************************//

void init_eeprom() 
{
    Calibrate Cal;
    unsigned long slotNum;
    unsigned long siteNum=0;
    vector<string> sigResourceName;
    LdbdEeprom ldbd_eeprom;
    LdbdEeprom rb_ldbd_eeprom;
    LoadBoardAccalEeprom AE;
    string date_str;
    ostringstream ostr;
    string str;

    if (Cal.ldbd.isAccal3Ldbd()!=true){
        cout << "Initializing EEPROM" << endl;
        AE.initEepromData(LoadBoardAccalEeprom::All);
        return;
    }else{

        cout << "Already Initialized EEPROM!" << endl;
        AE.read_Accal_Eeprom(LoadBoardAccalEeprom::RevDate, rb_ldbd_eeprom);
        AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, rb_ldbd_eeprom);

        getCalDate(rb_ldbd_eeprom.calDate, date_str);
        cout << "Eeprom Date = " << date_str << endl;
        cout << "Eeprom Revision = " << rb_ldbd_eeprom.revision << endl;

        // AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PwTargets, rb_ldbd_eeprom);

        ostr << rb_ldbd_eeprom.partNumber; //convert to char stream
        str = ostr.str();                  // covert to string
        ostr.str(""); //clear

        if (str.size() != 9)
            cout << "part number needs to be 9 numbers" << endl;
        else{
            str.insert(3, "-"); 
            str.insert(8, "-"); 
        }
        cout << "part number = " << str << endl;
        cout << "brd rev = " << char(rb_ldbd_eeprom.brdRev) << endl;
        cout << "serial number = " << dec << rb_ldbd_eeprom.serialNumber << endl;
          
    }
}


//*******************//
//***accal() for accal 3***//
//*******************//

void accal( const string& sigGroup ) 
{
    pCalmeas cal_data = (Calmeas *) malloc(sizeof (Calmeas));
    pResults data = (Results *) malloc(sizeof (Results));
    Calibrate Cal;
    vector<CalData>::iterator cal_itr;
    int pin,i,j; 
    int slowest_DH_pin, fastest_DH_pin;
    int slowest_DL_pin, fastest_DL_pin;
    unsigned long slotNum;
    unsigned long siteNum=0;
    vector<string> sigResourceName;
    double measValue;
    string s1,s;
    string s2("y");
    CSCControlFlags failFlag = PASS;
    LdbdEeprom ldbd_eeprom;
    LdbdEeprom rb_ldbd_eeprom;
    LoadBoardAccalEeprom AE;
    string date_str;
    ostringstream ostr;
    string str;
    AccalLDBD Ldbd;
    AccalLDBD::Accal3Type type;


//    Cal.wrAccalType(AccalLDBD::Native);
//    Cal.rdAccalType(s);
//    cout <<  "Interface = " << s << endl;

    // initialize CALRAM
    initCalRam (sigGroup);

    // only do this once should put it in xtor
    Cal.data_init(sigGroup);

#if 0
    if (Cal.ldbd.isAccal3Ldbd()!=true){
        cout << "Initializing EEPROM" << endl;
        AE.initEepromData(LoadBoardAccalEeprom::All);
        return;
    }else{

        AE.read_Accal_Eeprom(LoadBoardAccalEeprom::RevDate, rb_ldbd_eeprom);
        AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, rb_ldbd_eeprom);

        getCalDate(rb_ldbd_eeprom.calDate, date_str);
        cout << "Eeprom Date = " << date_str << endl;
        cout << "Eeprom Revision = " << rb_ldbd_eeprom.revision << endl;

        // AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PwTargets, rb_ldbd_eeprom);

        ostr << rb_ldbd_eeprom.partNumber; //convert to char stream
        str = ostr.str();                  // covert to string
        ostr.str(""); //clear

        if (str.size() != 9)
            cout << "part number needs to be 9 numbers" << endl;
        else{
            str.insert(3, "-"); 
            str.insert(8, "-"); 
        }
        cout << "part number = " << str << endl;
        cout << "brd rev = " << char(rb_ldbd_eeprom.brdRev) << endl;
        cout << "serial number = " << dec << rb_ldbd_eeprom.serialNumber << endl;
          
}
#endif

        // which one??
    if (Cal.ldbd.isAccal3Ldbd()== true){
        Cal.isAccal2 = false;
        Cal.accal3Type = Ldbd.whatAccal3Ldbd();

        // turn on pwr for cal ldbd
        Cal.ldbd.dibu(AccalLDBD::PWR,AccalLDBD::SW_ON);

        // set up ldbd node connection for EdgeCAL
        Cal.ldbd.dibu(AccalLDBD::EdgeCal);

    }else{
        Cal.accal3Type = AccalLDBD::Native; // accal2
        Cal.isAccal2 = true;
    }

    // write interface type file
    Cal.wrAccalType(Cal.accal3Type);
    Cal.rdAccalType(s);
    cout <<  "Interface = " << s << endl;

#if 1
    // EdgeCAL
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();
    cscTester->DCLevels()->Signal("all_pins")->enableComparator();
    cscTester->DCLevels()->Signal("all_pins")->enableDriver();

    // cal cmp
    cmp_cal(TG4, CAL_CH, "FuncTiming", "wft", "syschkRZ", sigGroup,'1', 10.0e-9, BINARY, Cal);
    cmp_cal(TG4, CAL_CL, "FuncTiming", "wft", "syschkRTO", sigGroup,'0', 10.0e-9, BINARY, Cal);	
    //cmp_cal(TG4, CAL_CL, "FuncTiming", "wft", "syschkRZ", sigGroup,'0', 10.0e-9, BINARY, Cal);	

   // uses values from cmp_meas done in cmp_cal
    drv_cal(TG2,CAL_DH, "FuncTiming", "wft", "syschkRZ", sigGroup,'1', 10.0e-9, LINEAR, Cal);	
    drv_cal(TG3,CAL_DH, "FuncTiming", "wft", "syschkRTOH", sigGroup,'2', 10.0e-9, LINEAR, Cal);	
    drv_cal(TG2,CAL_DL, "FuncTiming", "wft", "syschkRTO", sigGroup, '0', 10.0e-9, LINEAR, Cal);	
    drv_cal(TG3,CAL_DL, "FuncTiming", "wft", "syschkRZL", sigGroup, '3', 10.0e-9, LINEAR, Cal);	

#endif

#if 0
    // PulseCAL
    // set up calbrd for Pulse width cal
    Cal.ldbd.dibu(AccalLDBD::PulseCal);
    //
    // set up for pulse/slot cal
    Cal.patName = "syschkPat3";
    Cal.timName = "Timing";
    Cal.wftName = "wft";
    Cal.sigGroup = sigGroup;
    Cal.edgeChar = '1';

    Cal.pulseCal();

#endif

#if 1
    // set up for slot cal
    Cal.patName = "syschkPat3";
    Cal.timName = "Timing";
    Cal.wftName = "wft";
    Cal.sigGroup = sigGroup;
    Cal.edgeChar = '1';

    // SlotCAL only for D40 for now
    // set up calbrd for slot cal
    if (Cal.accal3Type == AccalLDBD::D40){  
    Cal.ldbd.dibu(AccalLDBD::SlotCal);
    Cal.slotCal();
    }else{

        // try it  - not yet 10-25-06 !!!
        //if (Cal.ldbd.isAccal3Ldbd()== true){
            //Cal.ldbd.dibu(AccalLDBD::SlotCal);
            //Cal.slotCal();
            ;
        //}
    }

#endif

    saveAcCalData ( sigGroup, Cal);

    cout << endl << "  ******************** Finished  ************************** " << endl << endl;

} // end 

//*******************//
//***calTest() ***//
//*******************//

void calTest( const string& sigGroup ) 
{

    pCalmeas cal_data = (Calmeas *) malloc(sizeof (Calmeas));
    pResults data = (Results *) malloc(sizeof (Results));
    Calibrate Cal;
    vector<CalData>::iterator cal_itr;
    int pin, j; 
    int slowest_DH_pin, fastest_DH_pin;
    int slowest_DL_pin, fastest_DL_pin;
    unsigned long slotNum;
    unsigned long siteNum=0;
    vector<string> sigResourceName;
    double measValue;
    string s1;
    string s2("y");
    CSCControlFlags failFlag = PASS;

    // initialize CALRAM
    initCalRam (sigGroup);

    // only do this once
    Cal.data_init(sigGroup);

    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();
    cscTester->DCLevels()->Signal("all_pins")->enableComparator();
    cscTester->DCLevels()->Signal("all_pins")->enableDriver();

    // cal cmp
    cmp_cal(TG4, CAL_CH, "FuncTiming", "wft", "syschkRZ", sigGroup,'1', 10.0e-9, BINARY, Cal);
    cmp_cal(TG4, CAL_CL, "FuncTiming", "wft", "syschkRTO", sigGroup,'0', 10.0e-9, BINARY, Cal);	

   // uses values from cmp_meas done in cmp_cal
    drv_cal(TG2,CAL_DH, "FuncTiming", "wft", "syschkRZ", sigGroup,'1', 10.0e-9, LINEAR, Cal);	
    drv_cal(TG3,CAL_DH, "FuncTiming", "wft", "syschkRTOH", sigGroup,'2', 10.0e-9, LINEAR, Cal);	
	drv_cal(TG2,CAL_DL, "FuncTiming", "wft", "syschkRTO", sigGroup, '0', 10.0e-9, LINEAR, Cal);	
	drv_cal(TG3,CAL_DL, "FuncTiming", "wft", "syschkRZL", sigGroup, '3', 10.0e-9, LINEAR, Cal);	


    saveAcCalData ( sigGroup, Cal);

   cout << endl << "  ******************** Finished  ************************** " << endl << endl;

} // end 

void
saveAcCalData ( const string& sigGroup,
		Calibrate&    Cal)
{
    char  calDate[ 100 ];
    time_t t; 
    time(&t); 
    char tb[32];
    strcpy(&calDate[0], ctime_r(&t, tb));
    calDate[ strlen( calDate ) - 1 ] = 0; // get rid of new line

   calc_caldata(sigGroup, Cal);
   write_cal_file(sigGroup, Cal, calDate);
   write_cal_to_eeprom ( sigGroup, Cal, t );
}

//**********************//
//*** searchPeriod() ***//
//**********************//

void searchPeriod() {
	
	setDcLevels("dpinLevels", "all_pins");
	setTiming();
	PeriodSearch("FuncPattern2", "all_pins");	
	
} // end searchPeriod()


//******************//
//*** funcTest() ***//
//******************//

void funcTest() {
	   
	setDcLevels("dpinLevels", "all_pins");
    
    // setTiming();

	if (Pattern1) {
		cout << "syschkRZ" << endl;
		cscTester->Seq()->setStartAddress("syschkRZ");
		cscExec->Test()->func();
	}
	if (Pattern2) {
		cout << "syschkRTO" << endl;
		cscTester->Seq()->setStartAddress("syschkRTO");
		cscExec->Test()->func();
	}
	if (Pattern3) {
		cout << "syschkPat3" << endl;
		cscTester->Seq()->setStartAddress("syschkPat3");
		cscExec->Test()->func();
	}
	if (Pattern4) {
		cout << "FuncPattern4" << endl;
		cscTester->Seq()->setStartAddress("FuncPattern4");
		cscExec->Test()->func();
    }	
    /*
    if (Pattern5) {
		cout << "FuncPattern5" << endl;
        cscTester->DCLevels()->Signal("all_pins")->disableComparator();
		cscTester->DCLevels()->Signal("dp0_ch0")->enableComparator();
        cscTester->DCLevels()->Signal("dp2_ch0")->enableComparator();
        cscTester->Seq()->setStartAddress("FuncPattern5");
		cscExec->Test()->func();
	}
    */


} // end funcTest()


//*********************//
//*** setDpinLevels() ***//
//*********************//

void setDpinLevels(
    // name of levels 
    const string& Level, 
    // name of signal group
    const string& SigGroup,
    double VIH, double VIL,
    double VOH, double VOL) {

    CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels()->Signal(SigGroup);

    // drive
	ptrDcPins->setVIHH(0.0, VR_8);
	ptrDcPins->setVIH(VIH, VR_8);
	ptrDcPins->setVIL(VIL, VR_8);
    ptrDcPins->setDriveModeHiZ();
    // compare
    ptrDcPins->setVOH(VOH, VR_8);	
	ptrDcPins->setVOL(VOL, VR_8);

    cscUtil->wait(delay);
			
	return;

} // end setDpinLevels()

//*********************//
//*** setDcLevels() ***//
//*********************//

void setDcLevels(const string& Level, const string& SigGroup) {

CSCDCLevelsPerSignalInterface* ptrDcPins = cscTester->DCLevels()->Signal(SigGroup);

	ptrDcPins->setVIH(3.0 V, VR_8);
	ptrDcPins->setVIL(0.0 V, VR_8);
    ptrDcPins->setDriveModeHiZ();
	ptrDcPins->setForcePattern();
    ptrDcPins->setVOH(1.5 V, VR_8);	
	ptrDcPins->setVOL(1.5 V, VR_8);
	ptrDcPins->enableComparator();
	ptrDcPins->enableDriver();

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
	myWft->Signal("all_evens")->Wfc('0')->setTime(0, userEdgeVal);
	myWft->Signal("all_odds")->Wfc('L')->setTime(0, userStbVal);
			
	return;

} // end setTiming()


/********************************/
/*   RTD                        */
/*	roundTrip()	            	*/
/*  Determine Roundtrip         */
//   (Drvr/Cmpr skew)           */ 
//	i.e. roundTrip("grossFuncTiming", "wftStbPass", "FuncPattern2", "sigGroupA", "sigGroupB", 'L', 0.0, LINEAR, hiLimit);	
/********************************/
void roundTrip(
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Drive/Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupA,
    // Description: string name of the other of the two signal groups used for Drive/Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupB,
    // Description: string name of waveforn char. of stb search. Usually
    // representing either high cmpr or low cpmr used in search
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // next cycle 
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    TestData &_TestData,
    // Description: guardband percentage of limit used to test ACVerify to a tighter spec
    // Direction: Pass In
    double hiLimit ) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesAll;
vector<string> sigNamesCmpr;
vector<string> sigNamesDrive;
vector<string> sigResourceNameAll;
vector<string> sigResourceNameDrive;
vector<string> sigResourceNameCmpr;
vector<string>::const_iterator sigItrCmpr;
vector<string>::const_iterator sigItrDrive;
vector<string>::const_iterator sigItrAll;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary
ostringstream maxMsg; // used to direct to stdout or fail summary
ostringstream minMsg; // used to direct to stdout or fail summary

vector<unsigned long int> channelNumCmpr;
vector<unsigned long int> channelNumDrive;
vector<unsigned long int> channelNumAll;
unsigned long int siteNum = 0; 
unsigned long int drvSlotnum; 
unsigned long int cmpSlotnum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeSave;
double drvEdgeLowSave;
double stbEdgeSave;
double stbEdge;
double stbStart, stbEnd;
double periodValue;
double rtd, avgRtd, meanRtd;
double minRtd = 100e9;
double maxRtd = -100e-9;
double searchRes;
double tdr;
int pin;
string s;
Calibrate Cal;
	
    cout.precision(5);
    cout.setf(ios::showpoint);
    cout.width(5);
    failMsg.precision(5);
    failMsg.setf(ios::showpoint);
    failMsg.width(5);
    logMsg.precision(5);
    logMsg.setf(ios::showpoint);
    logMsg.width(5);


    tdr = AccalTdr;

    Cal.rdAccalType(s);
    cout <<  "Interface = " << s << endl;

    if (s == "FT")
        tdr = FT_Tdr + AccalFTtdr;
    else if (s == "Probe")
            tdr = P_Tdr + AccalPtdr;
    else if (s == "Dash20")
	tdr = AccalDash20Tdr;
    else // Native
        tdr = AccalTdr; 

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
    cout << "\t ----> EDGE SEARCH TEST \t Period set to: "
        << periodValue * 1.0e9 << "nS" << endl;
    cout << "Driving "<< sigGroupA << " to " << sigGroupB << endl;

    if ((stbChar == '1' || stbChar == '2')){
    	cout << "Searching for RISING EDGE" << endl;
	    setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.75,0.5); // 
    }else{	// '0' or '3'
    	cout << "Searching for FALLING EDGE" << endl;
	    setDpinLevels("dpinLevels", "all_pins",3.0,0.0,2.5,2.25); //
    }
    cout.flush();
	siteNum = 0; // for now

    if (sigGroupA != sigGroupB)  // if not loopback
 	    cscTester->SignalMap()->Signal("all_drv_cmp")->getMemberNames(sigNamesAll);
    else
 	    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesAll);

	// cscTester->SignalMap()->Signal("sigGroupA")->getMemberNames(sigNamesDrive);
	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
	// cscTester->SignalMap()->Signal("sigGroupB")->getMemberNames(sigNamesCmpr);
	cscTester->SignalMap()->Signal(sigGroupB)->getMemberNames(sigNamesCmpr);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    cscTester->DCLevels()->Signal("all_pins")->disableDriver();

    stbStart = stbTime; // start

    // get all edges out of the way
	for (sigItrDrive = sigNamesDrive.begin(); sigItrDrive != sigNamesDrive.end(); sigItrDrive++) {
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);
	    if (stbTime < periodValue/2.0){ // looking for leading edge put everything else out of the way
       		_Wfc->setTime(0, 80e-9);  // 
        	_Wfc->setTime(1, 95e-9);  // 
        	_Wfc->setTime(2, 90e-9);  // 
	    } else {
       		_Wfc->setTime(0, 5e-9);  // 
        	_Wfc->setTime(1, 15e-9);  // 
        	_Wfc->setTime(2, 10e-9);  // 
	    }
    }
	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), sigItrAll = sigNamesAll.begin();
	     sigItrDrive != sigNamesDrive.end(); sigItrDrive++, sigItrCmpr++) {
//	     sigItrDrive != sigNamesDrive.end();) {  // }

// gets (TmpBuffer); // wait for key

        stbTime = stbStart; // start

        // first get resource name
        cscTester->SignalMap()->Signal(*sigItrAll)->getResourceNames(siteNum, sigResourceNameAll);
        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
        cscTester->SignalMap()->Signal(*sigItrCmpr)->getResourceNames(siteNum, sigResourceNameCmpr);
        // get channel number for printout **** note sigResourceName index is
        // hard coded to zero
        cscTester->SignalMap()->Signal(*sigItrAll)->getChannelNumbers(siteNum, sigResourceNameAll[0], channelNumAll);
        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        cscTester->SignalMap()->Signal(*sigItrCmpr)->getChannelNumbers(siteNum, sigResourceNameCmpr[0], channelNumCmpr);
        // get slot number for drv and cmp
        drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
        cmpSlotnum = cscTester->SignalMap()->Resource(sigResourceNameCmpr[0])->getSlotNumber();

        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);
//        _Wfc->setTime(0, 25e-9 + (Channel_delay[channelNumDrive[0]] * .5e-12));  // 
//        _Wfc->setTime(0, 25e-9 + (Channel_delay[channelNumDrive[0]] * 1.0e-12) + tdr);  // DPIN96 trace delays 
// (*cal_itr).DH_meas - (Channel_delay[channelNum] * 1.0e-12) - tdr;  // DPIN96 trace delays
        _Wfc->setTime(0, 25e-9);  //
        _Wfc->setTime(1, 75e-9);  // 

	    // save get drv high and stb high 
        if (stbTime < periodValue/2.0){
	        drvEdgeSave = _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(0);
        }else{
	        drvEdgeSave = _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(1);
        }

	    stbEdgeSave = _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(2);	

		 // enable cmpr
        // cscTester->DCLevels()->Signal(*sigItrCmpr)->enableComparator();
        cscTester->DCLevels()->Signal(*sigItrDrive)->enableComparator();

// cscTester->DCLevels()->Signal(*sigItrDrive)->enableDriver();
// cscTester->DCLevels()->Signal(*sigItrCmpr)->disableDriver();

        if (sigGroupA != sigGroupB)  // if not loopback
            cscTester->DCLevels()->Signal(*sigItrCmpr)->disableDriver();
        else
            cscTester->DCLevels()->Signal(*sigItrDrive)->setForcePattern(); 

        // ???? _Wfc = _Wft->Signal(*sigItrCmpr)->Wfc(stbChar);
        //search

	if (stbTime < periodValue/2.0)
        	stbEdge = periodValue/2.0; //end
	else
        	stbEdge = periodValue; //end


        // doit first at 10 * VernRes
        sResult = searchTime(_Wft, _Wfc, patName, 2, &stbTime, &stbEdge, (VernRes*10), &status, BINARY);
        if (sResult == NO_EDGE_FOUND)
            stbTime = stbStart; // start


//cout << " 1st Strobe = " << stbEdge * 1.0e9 << " NS"; 

	// determine if its leading or trailing edge and search in the correct direction
	if (stbTime < periodValue/2.0)
		searchRes  = VernRes;
	else
		searchRes  = -VernRes;

       	stbTime = stbEdge - (15 * searchRes);
        stbEdge = periodValue/2.0; // set pass

//cout << " start Strobe = " << stbTime * 1.0e9 << " NS" << endl;
//cout.flush();

        if (sResult == EDGE_FOUND)
            sResult = searchTime(_Wft, _Wfc, patName, 2, &stbTime, &stbEdge, searchRes, &status, LINEAR);

        if (sResult == NO_EDGE_FOUND)
            stbTime = stbStart; // start

        // Add channel delays to fix rtd
//        cout << " search Strobe = " <<  stbEdge * 1.0e9 << " nS" << endl;
//        cout << "Channel_delay = " << Channel_delay[channelNumDrive[0]] << " pS" 
//        << " AccalTdr_delay = " << tdr  * 1.0e9 << " nS" 
//             << endl;
//        cout.flush();

        if (sigGroupA == sigGroupB)  // if  loopback
	    stbEdge += ((Channel_delay[channelNumDrive[0]] * 1e-12) + tdr);  // DPIN96 trace delays
	//            stbEdge += (Channel_delay[channelNumDrive[0]] * .5e-12);  // DPIN96 trace delays
	
	// log out first point tested 
        logMsg << patName
               << ": Slot:" << dec << drvSlotnum
               << " Ch:" << channelNumDrive[0]
               << " Drive = " << drvEdgeSave * 1.0e9 << "nS"
               << " Slot:" << dec << cmpSlotnum
               << " Ch:" << channelNumCmpr[0] 
               << " Strobe = " << stbEdge * 1.0e9 << " nS"; 

	    if (sResult == NO_EDGE_FOUND) { 
            logMsg  << " Drive edge NOT found. ****FAILED****" << endl;
            failMsg << logMsg.str();  // store log to fail log
            cout << endl << logMsg.str();
            failFlag = FAIL;
            cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
        } else {        
            if ((fabs (rtd = stbEdge - drvEdgeSave)) > 4.00e-09) {
                logMsg << " RTD = " << rtd * 1.0e9 << " Too Large" << endl;
                failMsg << logMsg.str();  // store log to fail log
                cout << endl << logMsg.str();
                failFlag = FAIL;
                cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
            }else{
                logMsg << " Drive Edge Found. RTD = " << rtd * 1.0e9 << endl;
//                logMsg << "Channel_delay = " << Channel_delay[channelNumDrive[0]] << " pS" << endl;
                cout << logMsg.str(); // cout log

                if (rtd <_TestData.min){
                    _TestData.min = rtd;
                    _TestData.minMsg.str(""); // clear 
                    _TestData.minMsg << logMsg.str(); 
                }
                if (rtd >_TestData.max){
                    _TestData.max = rtd;
                    _TestData.maxMsg.str(""); // clear 
                    _TestData.maxMsg << logMsg.str(); 
                }
                if (rtd < minRtd){
                    minRtd = rtd;
                    minMsg.str(""); // clear 
                    minMsg << logMsg.str(); 
                }
                if (rtd > maxRtd){
                    maxRtd = rtd;
                    maxMsg.str(""); // clear 
                    maxMsg << logMsg.str(); 
                } 
            }
		}
//        cscTester->DCLevels()->Signal(*sigItrCmpr)->disableComparator();
//        cscTester->DCLevels()->Signal(*sigItrCmpr)->enableDriver();
        cscTester->DCLevels()->Signal(*sigItrDrive)->disableComparator();
        cscTester->DCLevels()->Signal(*sigItrDrive)->disableDriver();
        failMsg.str(""); // clear fail log for now >> later will control log info
        logMsg.str(""); // clear log for now >> later will control log info

        // put it back out of the way
        _Wfc->setTime(0, 80e-9);  // 
        _Wfc->setTime(1, 95e-9);  // 
        _Wfc->setTime(2, 90e-9);  // 

    } // end of sigItr
    cout << " Min RTD = " << minRtd * 1.0e9 << "nS"
        << " Max RTD = " << maxRtd * 1.0e9 << "nS"
        << " RTD Spread = " << fabs(maxRtd - minRtd) * 1.0e9 << "nS"
        << endl;

    cout << "MIN => " << minMsg.str() << endl;
    cout << "MAX => " << maxMsg.str() << endl;

    if ( fabs( maxRtd - minRtd ) > hiLimit ) {
    	logMsg << " RTD Spread = " << rtd * 1.0e9 << " Too Large" << endl;
        failFlag = FAIL;
        cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

    cout << "Summary: Roundtrip search test: ";
    if (failFlag == PASS)
        cout << "PASS" << endl; 
    else{
        cout << "*** FAIL ***" << endl;
        _TestData.failFlag = failFlag;
        cout << failMsg.str();
        _TestData.msg << failMsg.str(); // pass back
        cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

	return;

} // end roundTrip()

/********************************/
/*   Driver Slew Rate                  */
/*	drvSlewRate()	            	*/
/*  Determine slew rate of drvrs         */
//   (Drvr)           */ 
/********************************/
void drvSlewRate(
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Drive/Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupA,
    // Description: string name of the other of the two signal groups used for Drive/Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupB,
    // Description: string name of waveforn char. of stb search. Usually
    // representing either high cmpr or low cpmr used in search
    // next cycle doesn't really matter since we program both L and H at the
    // same time remember to specify timing event #
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    const double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    pSlewResults slewData) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesAll;
vector<string> sigNamesCmpr;
vector<string> sigNamesDrive;
vector<string> sigResourceNameAll;
vector<string> sigResourceNameDrive;
vector<string> sigResourceNameCmpr;
vector<string>::const_iterator sigItrCmpr;
vector<string>::const_iterator sigItrDrive;
vector<string>::const_iterator sigItrAll;
vector<double>::iterator slewItr;
vector<double> vSlewRate;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary

vector<unsigned long int> channelNumCmpr;
vector<unsigned long int> channelNumDrive;
vector<unsigned long int> channelNumAll;
unsigned long int siteNum =0; 
unsigned long int drvSlotnum; 
unsigned long int cmpSlotnum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeLowSave;
double stbEdgeSave;
double stbEdgeI; // incident low threshold
double stbEdgeR; // reflected high threshold on pos pulse
double periodValue;
double slewRate;
int channelNum;

    // set cout format
    cout.precision(3);
    cout.setf(ios::showpoint);
    cout.width(4);

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
    cout << "\t ----> EDGE SEARCH TEST \t Period set to: "
        << periodValue * 1.0e9 << "NS" << endl;
    cout << "Driving "<< sigGroupA << " to " << sigGroupB << endl;
    cout.flush();

	// cscTester->SignalMap()->Signal("sigGroupA")->getMemberNames(sigNamesDrive);
	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
	// cscTester->SignalMap()->Signal("sigGroupB")->getMemberNames(sigNamesCmpr);
	cscTester->SignalMap()->Signal(sigGroupB)->getMemberNames(sigNamesCmpr);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern(); // set drive to pattern

	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(),sigItrCmpr = sigNamesCmpr.begin(),slewItr = slewData->data.begin();
	    sigItrDrive != sigNamesDrive.end(); sigItrDrive++, sigItrCmpr++) {

        // first get resource name
        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
        cscTester->SignalMap()->Signal(*sigItrCmpr)->getResourceNames(siteNum, sigResourceNameCmpr);
        // get channel number for printout **** note sigResourceName index is
        // hard coded to zero
        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        cscTester->SignalMap()->Signal(*sigItrCmpr)->getChannelNumbers(siteNum, sigResourceNameCmpr[0], channelNumCmpr);
        // get slot number for drv and cmp
        drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
        cmpSlotnum = cscTester->SignalMap()->Resource(sigResourceNameCmpr[0])->getSlotNumber();

	    // save get drv high and stb high 
	    drvEdgeHighSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(0);
	    // save get drv low and stb low value 	
	    drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
	    stbEdgeSave = _Wft->Signal(*sigItrCmpr)->Wfc(stbChar)->getTime(2);	// 3rd event

        // used for stop in searchTime ... 2nd tvalue for binary search
        stbEdgeI = stbEdgeSave;
        stbEdgeR = stbEdgeSave;

		 // enable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->enableComparator(); // if loopback

        if (sigGroupA != sigGroupB) {  
            // load with driver on connect ch
            cscTester->DCLevels()->Signal(*sigItrCmpr)->setForceLo(); // if interconnect brd
        }
        // get wfc
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

        if (sigGroupA != sigGroupB)  
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.75,0.75); // VOL @ 25%
        else
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.75,0.75); // VOL @ 25%

        // ADDED EVENT PARAM
        // ********************<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
        sResult = searchTime(_Wft, _Wfc, patName, 2, &stbTime, &stbEdgeI, 0.10e-9, &status, searchMethod); 

        if (sigGroupA != sigGroupB)  
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,1.125,1.125); // VOH @ 75% with drv term 1.5 swing
        else
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,2.25,2.25); // VOH @ 75%

        sResult = searchTime(_Wft, _Wfc, patName, 2, &stbTime, &stbEdgeR, 0.10e-9, &status, searchMethod);
       // **********************<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< 
		// print out first point tested 
        logMsg << "Slot:" << dec << drvSlotnum
               << " Drv Channel:" << channelNumDrive[0]
               << " Drive Edge = " << drvEdgeLowSave * 1.0e9 << "NS"
               << " Slot:" << dec << cmpSlotnum
               << " Stb Channel:" << channelNumCmpr[0] 
               << " Stb = " << stbEdgeI * 1.0e9 << "," << stbEdgeR * 1.0e9 << " NS"; 
        cout << logMsg.str(); // cout log

	    if (sResult == NO_EDGE_FOUND) { 
            failMsg << logMsg.str();  // store log to fail log
            failMsg << " Drive edge NOT found. ****FAILED****" << endl;
            cout << failMsg.str();
            failFlag = FAIL;
            slewRate = -99.9e-9; // 99.9 NS is a ERROR
            cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
        } else {        
            if (sigGroupA != sigGroupB)
                slewRate =  (stbEdgeR - stbEdgeI) * 2.0;
            else
                slewRate =  stbEdgeR - stbEdgeI;

            if (slewRate > 5.0e-9) {
                failMsg << logMsg.str();  // store log to fail log
                failMsg << " ** FAILED ** = " << slewRate * 1.0e9
                << " TOO LARGE"
                << endl;
                cout << failMsg.str();
                failFlag = FAIL;
                cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
            }else{
                cout << "\t Edge Time = " << slewRate * 1.0e9 << " nS"
                    << endl;
            }
            vSlewRate.push_back(slewRate); 
		}

        // restore stbEdge value
        _Wfc->setTime(2,stbEdgeSave);

		 // disable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->disableComparator();

        // enable force pattern driver on connect ch
        if (sigGroupA != sigGroupB) {  
        // cscTester->DCLevels()->Signal(*sigItrCmpr)->enableDriver(); // for interconnect brd
            cscTester->DCLevels()->Signal(*sigItrCmpr)->setForcePattern();
        }
	failMsg.str(""); // clear fail log for now >> later will control log info
        logMsg.str(""); // clear log for now >> later will control log info

    } // end of sigItr

    cscTester->DCLevels()->Signal("all_pins")->enableComparator();


    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

    for (slewItr = vSlewRate.begin(), channelNum = 0; 
        slewItr != vSlewRate.end(); slewItr++, channelNum++)
    {
       cout << "Channel " 
            << dec << channelNum << ": "
            << (*slewItr) * 1.0e9 << " nS"
            << endl;
    }

    
	return;

} // 


/********************************/
/*   pulse_cal                 */
/*	pulse_cal() 	            */
/*                              */
/********************************/

void pulse_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Direction: Pass In
    const string& patName, 
    // Direction: Pass In
    const string& timName, 
    // Direction: Pass In
    const string& wftName, 
    // Direction: Pass In
    const string& sigGroupA,
    // Direction: Pass In
    const char& stbChar,
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 

{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
     CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNamesAll;
    vector<string> sigNamesCmpr;
    vector<string> sigNamesDrive;
    vector<string> sigResourceNameAll;
    vector<string> sigResourceNameDrive;
    vector<string> sigResourceNameCmpr;
    vector<string>::const_iterator sigItrCmpr;
    vector<string>::const_iterator sigItrDrive;
    vector<string>::const_iterator sigItrAll;
    vector<double>::iterator slewItr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<double> vSlewRate;
    vector<double> vCmprSkew;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    string s2("x");
    string s3("z");
    
    vector<unsigned long int> channelNumCmpr;
    vector<unsigned long int> channelNumDrive;
    vector<unsigned long int> channelNumAll;
    unsigned long int siteNum=0; 
    unsigned long int module = 0; 
    unsigned long int board; 
    unsigned long int drvSlotnum; 
    unsigned long int cmpSlotnum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdgeT; // 
    double stbEdgeI; // incident low threshold
    double stbEdgeR; // reflected high threshold on pos pulse
    double periodValue;
    double slewRate;
    double fastestCmp; //largest meas
    double slowestCmp; //smallest meas
    int fastestPin;
    int slowestPin;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    double init_drv_offset = -0.5e-9;
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double cmp_time;
    double voltage=0.0;
    double max_voltage;
                          //    gain        target
    double pw_DIB_cal [3][2] = {3.2010,  1.689480,  3.2200,  1.652500, 3.2280, 1.650762};
    double gain;
    double static pw_target_v[9] = {1.925,1.924,1.922,1.924,1.924,1.924,1.925,1.924,1.922};
//    double static pw_target_v[3] = {1.953, 1.954, 1.951};
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);

    int dts;
    const int max_char_from_dts = 130;
    char buf[20];
    char read[max_char_from_dts];
    char spr;      // serial poll response
    double temp_double;
    

    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

    // GET TARGETS from EEPROM <<<<<<<<<<<<<<<

    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution

    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> Duty cycle calibration "
        << endl;

    cout << "Pulse Cal. for "<< sigGroupA << endl;
    cout.flush();
       
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();

    setDpinLevels("dpinLevels", "all_pins",3.0,1.0,0.25,0.25);

    //  get slot
    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
    cscTester->SignalMap()->Signal(sigGroupA)->getResourceNames(siteNum, sigResourceNameDrive);
    drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

    cout << "==>  All K switches should be OFF !!!!! <==" 
        << endl; 

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOnCBits();
    cout << "Turn on " << CbitSigSlot[drvSlotnum] << endl;

    drv_offset = init_drv_offset;
	for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
        cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	    sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);
    
        drv_time = (*cal_itr).DH_comp - 25.0e-9;
        drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;
    
        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

    }
    getBrdNum(module, drvSlotnum, board);
    cout << "Target = " << pw_target_v[board] << " V" << endl;

    // do dummy reads
    for (i=0; i<2; i++){
	   cscTester->Seq()->start(patName);
	   cscUtil->wait(100.0e-3); 
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
//       cout << "HP Meter read["
//       << i << "]x: " << voltage << endl;
//       cout.flush();
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

	cscTester->Seq()->start(patName);
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << endl;
    cout.flush();


    for (search_mult = 1; pw_target_v[board] - voltage >= 0.002; search_mult++){
	// find pass / fail transition points for every channel
        if ((pw_target_v[board] - voltage) > 0.015) 
//            drv_step = 4 * VernRes;
            drv_step = 8 * VernRes;
        else
            drv_step = VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
        cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	    sigItrDrive != sigNamesDrive.end(); 
            sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

            // Need to make this signal based
            cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
            cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
            drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

// STAND ALone
// drv_time = 25.0e-9;
// drv_time2 = 75.0e-9 + drv_offset;

            drv_time = (*cal_itr).DH_comp - 25.0e-9;
            drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

		    // print out first point tested 
//            logMsg << "Slot:" << dec << drvSlotnum
               //<< " Drv Channel:" << channelNumDrive[0]
               //<< " Drive Rise = " << drv_time * 1.0e9 << "nS"
               //<< " Drive Fall = " << drv_time2 * 1.0e9 << "nS"
               //<< endl; 
            //cout << logMsg.str(); // cout log

//            cout.flush();
            //logMsg.str(""); // clear log for now >> later will control log info

        } // end of sigItr

        cout << "Driver Step = " << drv_step * 1e9 << "nS" << endl;
        cout << "Driver Offset = " << drv_offset * 1e9 << "nS" << endl;

        for (i=0; i<2; i++){
	        cscTester->Seq()->start(patName);
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
//            cout << "HP Meter read["
//                << i << "]x: " << voltage << endl;
//            cout.flush();
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }

	    cscTester->Seq()->start(patName);
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;
    }
    // store it for all pins in that board
	for (sigItrDrive = sigNamesDrive.begin(), itr = Cal.DHLpulse_offset.begin(); sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, itr++){
        (*itr) = drv_offset;
    }
cout << "Next Slot" << endl; // cout log
cout.flush();
// gets (TmpBuffer); // wait for key


    logMsg << "Pulse calibration = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOffCBits();
    cout << "Turn Off" << CbitSigSlot[drvSlotnum] << endl;

	return;

} // end 


/********************************/
/*   ACCAL2 phase detector cal  */
/*	ldbd_pulse_cal              */
/*                              */
/********************************/

void ldbd_pulse_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Direction: Pass In
    const string& patName, 
    // Direction: Pass In
    const string& timName, 
    // Direction: Pass In
    const string& wftName, 
    // Direction: Pass In
    const string& sigGroupA,
    // Direction: Pass In
    const char& stbChar,
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 
{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
     CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNamesAll;
    vector<string> sigNamesCmpr;
    vector<string> sigNamesDrive;
    vector<string> sigResourceNameAll;
    vector<string> sigResourceNameDrive;
    vector<string> sigResourceNameCmpr;
    vector<string>::const_iterator sigItrCmpr;
    vector<string>::const_iterator sigItrDrive;
    vector<string>::const_iterator sigItrAll;
    vector<double>::iterator slewItr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<double> vSlewRate;
    vector<double> vCmprSkew;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    string s2("x");
    string s3("z");
    
    vector<unsigned long int> channelNumCmpr;
    vector<unsigned long int> channelNumDrive;
    vector<unsigned long int> channelNumAll;
    unsigned long int siteNum = 0; 
    unsigned long int module = 0; 
    unsigned long int board; 
    unsigned long int drvSlotnum; 
    unsigned long int cmpSlotnum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdgeT; // 
    double stbEdgeI; // incident low threshold
    double stbEdgeR; // reflected high threshold on pos pulse
    double periodValue;
    double slewRate;
    double fastestCmp; //largest meas
    double slowestCmp; //smallest meas
    int fastestPin;
    int slowestPin;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    const double init_drv_offset = -0.5e-9;  // initial pulse offset
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double cmp_time;
    double voltage=0.0;
    double max_voltage;
                          //    gain        target
    double pw_DIB_cal [3][2] = {3.2010,  1.689480,  3.2200,  1.652500, 3.2280, 1.650762};
    double gain;
    double target_v;
    double static pw_target_v[9] = {1.925,1.924,1.922,1.924,1.924,1.924,1.925,1.924,1.922};
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);

    int dts;
    const int max_char_from_dts = 130;
    char buf[20];
    char read[max_char_from_dts];
    char spr;      // serial poll response
    double temp_double;
    

    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

    if ((dts = ibdev(0,22,0,13,1,0x4A)) < 0){ 
        cout << "No more Wave device " << endl;
        return;
    }

    ibwrt(dts,strcpy(buf,"*CLS"),4); // ok clear
    ibwrt(dts,strcpy(buf,":ACQ:FUNC PW+"),13); // set to period
    ibwrt(dts,strcpy(buf,":ACQ:COUN 10000"),15); // set to period

    ibwrt(dts,strcpy(buf,":SYST:HEAD OFF"),14); 


    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution

    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> Driver duty cycle calibration "
        << endl;
    // cout << "Driving "<< sigGroupA << " to " << sigGroupB << endl;
    cout << "ACCAL DIB Pulse Cal. for "<< sigGroupA << endl;
    cout.flush();
       
    // disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();


    setDpinLevels("dpinLevels", "all_pins",3.0,1.0,0.25,0.25);

    //  get slot
    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
    cscTester->SignalMap()->Signal(sigGroupA)->getResourceNames(siteNum, sigResourceNameDrive);
    drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

    cout << "==>  All K switches should be OFF !!!!! <==" 
        << endl; 

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOnCBits();
    cout << "Turn on " << CbitSigSlot[drvSlotnum] << endl;

    getBrdNum(module, drvSlotnum, board);
    cout << "Target = " << pw_target_v[board] << " V" << endl;

    drv_offset = init_drv_offset;
	for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
        cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	    sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);
    
        drv_time = (*cal_itr).DH_comp - 25.0e-9;
        drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;
    
        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

    }


    // do dummy reads
    for (i=0; i<2; i++){
	   cscTester->Seq()->start(patName);
	   cscUtil->wait(100.0e-3); 
ibwrt(dts,strcpy(buf,":ACQ:LEV"),8); // Pulse Find
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
//       cout << "HP Meter read["
//       << i << "]x: " << voltage << endl;
//       cout.flush();
ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
            
cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured Pulse width = " << temp_double * 1e9 
     << " nS" << endl;

	cscTester->Seq()->start(patName);
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << endl;
    cout.flush();

    for (search_mult = 1; pw_target_v[board] - voltage >= 0.002; search_mult++){
	// find pass / fail transition points for every channel
        if ((pw_target_v[board] - voltage) > 0.015) 
//            drv_step = 4 * VernRes;
            drv_step = 8 * VernRes;
        else
            drv_step = VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
            cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	        sigItrDrive != sigNamesDrive.end(); 
            sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

            // Need to make this signal based
            cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
            cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
            drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

            drv_time = (*cal_itr).DH_comp - 25.0e-9;
            drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

        } // end of sigItr
        cout << "Driver lead = " << drv_time  * 1e9 << "nS" << endl;
        cout << "Driver trail = " << drv_time2   * 1e9 << "nS" << endl;

        cout << "Driver Step = " << drv_step * 1e9 << "nS" << endl;
        cout << "Driver Offset = " << drv_offset * 1e9 << "nS" << endl;

        for (i=0; i<2; i++){
	        cscTester->Seq()->start(patName);
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
//            cout << "HP Meter read["
//                << i << "]x: " << voltage << endl;
//            cout.flush();
ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }

if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();

cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait
if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured Pulse width = " << temp_double * 1e9 
     << " nS" << endl;

	    cscTester->Seq()->start(patName);
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;
    }
    // store it for all pins in that board
	for (sigItrDrive = sigNamesDrive.begin(), itr = Cal.DHLpulse_offset.begin(); sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, itr++){
        (*itr) = drv_offset;
    }

cout << "Next Slot" << endl; // cout log
cout.flush();
gets (TmpBuffer); // wait for key


    logMsg << "Pulse calibration = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOffCBits();
    cout << "Turn Off " << CbitSigSlot[drvSlotnum] << endl;

	return;

} // end 


/********************************/
/*   brd2brd_cal                 */
/*	brd2brd_cal() 	            */
/*                              */
/********************************/

void brd2brd_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Direction: Pass In
    const string& patName, 
    // Direction: Pass In
    const string& timName, 
    // Direction: Pass In
    const string& wftName, 
    // Direction: Pass In
    const string& sigGroupA,
    // Direction: Pass In
    const char& stbChar,
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 

{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
     CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNamesAll;
    vector<string> sigNamesCmpr;
    vector<string> sigNamesDrive;
    vector<string> sigResourceNameAll;
    vector<string> sigResourceNameDrive;
    vector<string> sigResourceNameCmpr;
    vector<string>::const_iterator sigItrCmpr;
    vector<string>::const_iterator sigItrDrive;
    vector<string>::const_iterator sigItrAll;
    vector<double>::iterator slewItr;
    vector<double>::iterator p_itr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<double> vSlewRate;
    vector<double> vCmprSkew;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    string s2("x");
    string s3("z");
    
    vector<unsigned long int> channelNumCmpr;
    vector<unsigned long int> channelNumDrive;
    vector<unsigned long int> channelNumAll;
    unsigned long int siteNum=0; 
    unsigned long int module = 0; 
    unsigned long int board; 
    unsigned long int drvSlotnum; 
    unsigned long int cmpSlotnum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdgeT; // 
    double stbEdgeI; // incident low threshold
    double stbEdgeR; // reflected high threshold on pos pulse
    double periodValue;
    double slewRate;
    double fastestCmp; //largest meas
    double slowestCmp; //smallest meas
    int fastestPin;
    int slowestPin;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    const double init_drv_offset = 5.0e-9;  // initial pulse offset
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double cmp_time;
    double voltage=0.0;
    double start_voltage=0.0;
    double max_voltage;
                          //    gain        target
    double pw_DIB_cal [3][2] = {3.2010,  1.689480,  3.2200,  1.652500, 3.2280, 1.650762};
    double gain;
    double static pw_target_v[9] = {1.9295, 1.9290, 1.9290,1.929,1.929,1.929,1.929,1.929,1.929};

    int slot;
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);

    int dts;
    const int max_char_from_dts = 130;
    char buf[20];
    char read[max_char_from_dts];
    char spr;      // serial poll response
    double temp_double;
    

    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

/*
    if ((dts = ibdev(0,22,0,13,1,0x4A)) < 0){ 
        cout << "No Wave PAC1A device " << endl;
        return;
    }

    ibwrt(dts,strcpy(buf,"*CLS"),4); // ok clear
    ibwrt(dts,strcpy(buf,":ACQ:FUNC TPD++"),15); // set to period
    ibwrt(dts,strcpy(buf,":ACQ:COUN 10000"),15); // set to period

    ibwrt(dts,strcpy(buf,":SYST:HEAD OFF"),14); 
*/

    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution

    //  get sigs
    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
    cscTester->SignalMap()->Signal(sigGroupA)->getResourceNames(siteNum, sigResourceNameDrive);
    drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> DPIN Board Alignment Calibration "
        << endl;
    cout << "Board Cal. for " << sigGroupA << endl;

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOnCBits();
    cout << "Turn on " << CbitSigSlot[drvSlotnum] << endl;

    // if first DPIN you're done - set CBIT and return
    if (sigGroupA == "dp0_ch0_95")
        return;

    cout << "==>  All K switches should be OFF !!!!! <==" 
        << endl; 

    cout.flush();

    // disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();


    setDpinLevels("dpinLevels", "all_pins",3.0,1.0,0.25,0.25);


    // bias brd under cal
	for (sigItrDrive = sigNamesDrive.begin(), p_itr = Cal.DHLpulse_offset.begin(),
        cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	    sigItrDrive != sigNamesDrive.end(); sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

// STAND ALone
//drv_time = 25.0e-9 + init_drv_offset;
//drv_time2 = 75.0e-9 + init_drv_offset;

        drv_time = (*cal_itr).DH_comp - 25.0e-9 + init_drv_offset;
        drv_time2 = (*cal_itr2).DL_comp + (*p_itr) + 25.0e-9 + init_drv_offset;

        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

    } // end of sigItr


    getBrdNum(module, drvSlotnum, board);
    cout << "Target = " << pw_target_v[board] << " V" << endl;

    // do dummy reads
    for (i=0; i<2; i++){
	   cscTester->Seq()->start(patName);
	   cscUtil->wait(100.0e-3); 
//ibwrt(dts,strcpy(buf,":ACQ:LEV"),8); // Pulse Find
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
//       cout << "HP Meter read["
//       << i << "]x: " << voltage << endl;
//       cout.flush();
//ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }
/*
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
            
cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured TPD = " << temp_double * 1e9 
     << " nS" << endl;
*/
	cscTester->Seq()->start(patName);
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << " V (start)" <<endl;
    cout.flush();

    drv_offset = init_drv_offset;

    // for this search with brd under cal will either give you a decrease or
    // increase voltage when you increase time (parabolic curve). The target should be reached
    // when you are on a positive slope (pos. T  = pos. V.) 
    // So lets make the brd under cal later by 5ns and move from the other
    // direction
    for (search_mult = 1; voltage - pw_target_v[board] >= 0.002; search_mult++){
	// find pass / fail transition points for every channel
        if ((voltage - pw_target_v[board]) > 0.025) {
                //  drv_step = -(4 * VernRes);
                drv_step = -(8 * VernRes);
            if ((voltage - pw_target_v[board]) > 0.200) 
                drv_step = -(100 * VernRes);
        }else
            drv_step = -VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
            p_itr = Cal.DHLpulse_offset.begin(), 
            cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	        sigItrDrive != sigNamesDrive.end(); sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

            cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
            cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
            drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

// STAND ALone
//drv_time = 25.0e-9 + drv_offset;
//drv_time2 = 75.0e-9 + drv_offset;

            drv_time = (*cal_itr).DH_comp - 25.0e-9 + drv_offset;
            drv_time2 = (*cal_itr2).DL_comp + (*p_itr) + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

        } // end of sigItr
        for (i=0; i<2; i++){
	        cscTester->Seq()->start(patName);
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
//            cout << "HP Meter read["
//                << i << "]x: " << voltage << endl;
//            cout.flush();
// ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }
/*
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();

cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait
if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured TPD = " << temp_double * 1e9 
     << " nS" << endl;
*/
	    cscTester->Seq()->start(patName);
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;

        logMsg << "Slot:" << dec << drvSlotnum << " "
                << "Driver Step = " << drv_step * 1e9 << "nS" << " "
                << "Driver Offset = " << drv_offset * 1e9 << "nS" << " "
                << "Target delta = " << (voltage - pw_target_v[board])
                << endl;
        cout << logMsg.str(); // cout log
        cout.flush();
        logMsg.str(""); // clear log for now >> later will control log info


    }//end of search loop


    logMsg << "DPin96 Board Alignment = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    // store it for all pins in that board
	for (sigItrDrive = sigNamesDrive.begin(), itr = Cal.brd2brd_offset.begin(); sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, itr++){
        (*itr) = drv_offset;
    }

cout << "Next Slot" << endl; // cout log
//cout << "Next Slot - Move CH2 Input cable to next TPCX SBC" << endl; // cout log
cout.flush();
//gets (TmpBuffer); // wait for key

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOffCBits();
    cout << "Turn Off " << CbitSigSlot[drvSlotnum] << endl;

	return;

}

 // end 


/********************************/
/*    loadboard brd2brd_cal */
/*	ldbd_brd2brd_cal() 	    */
/*                          */
/********************************/

void ldbd_brd2brd_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Direction: Pass In
    const string& patName, 
    // Direction: Pass In
    const string& timName, 
    // Direction: Pass In
    const string& wftName, 
    // Direction: Pass In
    const string& sigGroupA,
    // Direction: Pass In
    const char& stbChar,
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 

{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
    CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNamesAll;
    vector<string> sigNamesCmpr;
    vector<string> sigNamesDrive;
    vector<string> sigResourceNameAll;
    vector<string> sigResourceNameDrive;
    vector<string> sigResourceNameCmpr;
    vector<string>::const_iterator sigItrCmpr;
    vector<string>::const_iterator sigItrDrive;
    vector<string>::const_iterator sigItrAll;
    vector<double>::iterator slewItr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<double> vSlewRate;
    vector<double> vCmprSkew;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    string s2("x");
    string s3("z");
    
    vector<unsigned long int> channelNumCmpr;
    vector<unsigned long int> channelNumDrive;
    vector<unsigned long int> channelNumAll;
    unsigned long int siteNum = 0; 
    unsigned long int module = 0; 
    unsigned long int board; 
    unsigned long int drvSlotnum; 
    unsigned long int cmpSlotnum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdgeT; // 
    double stbEdgeI; // incident low threshold
    double stbEdgeR; // reflected high threshold on pos pulse
    double periodValue;
    double slewRate;
    double fastestCmp; //largest meas
    double slowestCmp; //smallest meas
    int fastestPin;
    int slowestPin;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    const double init_drv_offset = 5.0e-9;  // initial pulse offset
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double cmp_time;
    double voltage=0.0;
    double start_voltage=0.0;
    double max_voltage;
                          //    gain        target
    double pw_DIB_cal [3][2] = {3.2010,  1.689480,  3.2200,  1.652500, 3.2280, 1.650762};
    double gain;
    double static pw_target_v[9] = {1.9295, 1.9290, 1.9290,1.929,1.929,1.929,1.929,1.929,1.929};
    int slot;
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);

    int dts;
    const int max_char_from_dts = 130;
    char buf[20];
    char read[max_char_from_dts];
    char spr;      // serial poll response
    double temp_double;

    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));


    if ((dts = ibdev(0,22,0,13,1,0x4A)) < 0){ 
        cout << "No Wave PAC1A device " << endl;
        return;
    }

    ibwrt(dts,strcpy(buf,"*CLS"),4); // ok clear
    ibwrt(dts,strcpy(buf,":ACQ:FUNC TPD++"),15); // set to period
    ibwrt(dts,strcpy(buf,":ACQ:COUN 10000"),15); // set to period
    ibwrt(dts,strcpy(buf,":SYST:HEAD OFF"),14); 

    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution

    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> DPIN Board Alignment Calibration "
        << endl;
    cout << "Board Alignment Cal. for "<< sigGroupA << endl;

    //  get sigs
    cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
    cscTester->SignalMap()->Signal(sigGroupA)->getResourceNames(siteNum, sigResourceNameDrive);
    drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOnCBits();
    cout << "Turn on " << CbitSigSlot[drvSlotnum] << endl;

    // if first DPIN you're done - set CBIT and return
    if (sigGroupA == "dp0_ch0_95")
        return;

    cout << "==>  All K switches should be OFF !!!!! <==" 
        << endl; 

    cout.flush();

    // disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();

    setDpinLevels("dpinLevels", "all_pins",3.0,1.0,0.25,0.25);


    // bias brd under cal
	for (sigItrDrive = sigNamesDrive.begin(), cal_itr = Cal.data[TG2].begin(), 
         cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	     sigItrDrive != sigNamesDrive.end(); 
         sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

// STAND ALone
// drv_time = 25.0e-9 + init_drv_offset;
// drv_time2 = 75.0e-9 + init_drv_offset;

         drv_time = (*cal_itr).DH_comp - 25.0e-9 + init_drv_offset;
         drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + init_drv_offset;

         _Wfc->setTime(0, drv_time); 
         _Wfc->setTime(1, drv_time2); 

    } // end of sigItr

   cout << "Driver lead = " <<  drv_time * 1e9 << "nS" << " "
        << "Driver trail = " << drv_time2 * 1e9 << "nS" << " "
        << endl;


    getBrdNum(module, drvSlotnum, board);
    cout << "Target = " << pw_target_v[board] << " V" << endl;

    // do dummy reads
    for (i=0; i<2; i++){
	   cscTester->Seq()->start(patName);
	   cscUtil->wait(100.0e-3); 
ibwrt(dts,strcpy(buf,":ACQ:LEV"),8); // Pulse Find
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
//       cout << "HP Meter read["
//       << i << "]x: " << voltage << endl;
//       cout.flush();
ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
            
cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured TPD = " << temp_double * 1e9 
     << " nS" << endl;

	cscTester->Seq()->start(patName);
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << " V (start)" <<endl;
    cout.flush();

    drv_offset = init_drv_offset;

    // for this search with brd under cal will either give you a decrease or
    // increase voltage when you increase time (parabolic curve). The target should be reached
    // when you are on a positive slope (pos. T  = pos. V.) 
    // So lets make the brd under cal later by 5ns and move from the other
    // direction
    for (search_mult = 1; voltage - pw_target_v[board] >= 0.002; search_mult++){
	// find pass / fail transition points for every channel
        if ((voltage - pw_target_v[board]) > 0.025) {
                //  drv_step = -(4 * VernRes);
                drv_step = -(8 * VernRes);
            if ((voltage - pw_target_v[board]) > 0.200) 
                drv_step = -(100 * VernRes);
        }else
            drv_step = -VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItrDrive = sigNamesDrive.begin(), sigItrCmpr = sigNamesCmpr.begin(), 
            cal_itr = Cal.data[TG2].begin(), cal_itr2 = Cal.data[TG3].begin(), pin = 0; 
	        sigItrDrive != sigNamesDrive.end(); sigItrDrive++, cal_itr++, cal_itr2++, pin++) {

            cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
            cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
            drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

// STAND ALone
// drv_time = 25.0e-9 + drv_offset;
// drv_time2 = 75.0e-9 + drv_offset;

            drv_time = (*cal_itr).DH_comp - 25.0e-9 + drv_offset;
            drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

        } // end of sigItr

   cout << "Driver lead = " <<  drv_time * 1e9 << "nS" << " "
        << "Driver trail = " << drv_time2 * 1e9 << "nS" << " "
        << endl;

        for (i=0; i<2; i++){
	        cscTester->Seq()->start(patName);
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
//            cout << "HP Meter read["
//                << i << "]x: " << voltage << endl;
//            cout.flush();
ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }

if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();

cscTester->Seq()->start(patName);
while (cscTester->Seq()->getRunStatus() == BUSY); // wait

cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
if (ibsta & ERR) 
cout << "ibwrt ERROR " << buf << endl; cout.flush();
while (cscTester->Seq()->getRunStatus() == BUSY); // wait
if (ibrsp (dts, &spr) & ERR)
cout << "ibrsp ERROR" << endl; cout.flush();

if (ibrd(dts,read,max_char_from_dts-1) & ERR)
cout << "ibrd ERROR" << endl; cout.flush();
    
sscanf (read, "%lf", &temp_double );
cout << "Wave measured TPD = " << temp_double * 1e9 
     << " nS" << endl;

	    cscTester->Seq()->start(patName);
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;

        logMsg << "Slot:" << dec << drvSlotnum << " "
                << "Driver Step = " << drv_step * 1e9 << "nS" << " "
                << "Driver Offset = " << drv_offset * 1e9 << "nS" << " "
                << "Target delta = " << (voltage - pw_target_v[board])
                << endl;
        cout << logMsg.str(); // cout log
        cout.flush();
        logMsg.str(""); // clear log for now >> later will control log info


    }//end of search loop


    logMsg << "DPin96 Board Alignment = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    // store it for all pins in that board
	for (sigItrDrive = sigNamesDrive.begin(), itr = Cal.brd2brd_offset.begin(); sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, itr++){
        (*itr) = drv_offset;
    }

cout << "Next Slot - Move CH2 Input cable to next TPCX SBC" << endl; // cout log
cout.flush();
gets (TmpBuffer); // wait for key

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

    cscTester->DIBU()->Signal(CbitSigSlot[drvSlotnum])->turnOffCBits();
    cout << "Turn Off " << CbitSigSlot[drvSlotnum] << endl;

	return;
}

 // end 


/********************************/
/*             test code                 */
/********************************/
void vernier_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Driver connected pins
    // Direction: Pass In
    const string& sigGroupA,
    // Description: string name of the other of the two signal groups used for Cmpr connected pins
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNames;
vector<string> sigResourceName;
vector<string>::const_iterator sigItr;
vector<double>::iterator itr;
vector<double>::iterator itr2;
vector<CalData>::iterator cal_itr;
vector<CalData>::iterator cal_itr2;
vector<double> vSlewRate;
vector<double> vCmprSkew;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary

string s1;
string s2("x");
string s3("z");

vector<unsigned long int> channelNum;
unsigned long int siteNum = 0; 
unsigned long int slotNum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeLowSave;
double stbEdgeSave;
double stbEdgeT; // 
double stbEdgeI; // incident low threshold
double stbEdgeR; // reflected high threshold on pos pulse
double periodValue;
double slewRate;
double fastestCmp; //largest meas
double slowestCmp; //smallest meas
int fastestPin;
int slowestPin;
int pin, i;
double drv_offset;
double drv_time;
double drv_time2;
double cmp_time;
double voltage;
double max_voltage;
int sw;
static ePort portSel = port0;
static CSCHP34401AMeter HP_Meter(portSel);
unsigned long currentPage;
unsigned long vrn_val;

/*
    module[DPIN96_2]  = cscTester->SignalMap()->Resource("Dpin96_2")->getChassisNumber();
	slot[DPIN96_2] = cscTester->SignalMap()->Resource("Dpin96_2")->getSlotNumber();
    // save current page
	cscDirect->read  (module[DPIN96_2], slot[DPIN96_2], 0x10, currentPage); 	
    // page register for Instr Ctrl 
	cscDirect->write (module[DPIN96_2], slot[DPIN96_2], 0x10, 0x4);      
    // set test point 1 pg_busy
	cscDirect->write (module[DPIN96_2], slot[DPIN96_2], 0x101100, 0x55);
	cscDirect->read  (module[DPIN96_2], slot[DPIN96_2], 0x10, vrn_val); 	
    cout << "vernier value = " << hex << vrn_val << endl;
    // restore page
	cscDirect->write (module[DPIN96_2], slot[DPIN96_2], 0x10, currentPage); 		
*/
    
    // set cout format
    cout.precision(4);
    cout.setf(ios::showpoint);
    cout.width(4);

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
	_Wft->setPeriod(800e-9);
	periodValue = _Wft->getPeriod();
    cout << "Period = " << periodValue * 1e9 << " nS";
    cout << "\t ----> Vernier calibration "
         << endl;
    cout << "Driving "<< sigGroupA << endl;
    cout.flush();

	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNames);
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal(sigGroupA)->disableDriver();

	// find pass / fail transition points for every channel


//	for (sigItr = sigNames.begin(), pin = 0; sigItr != sigNames.end(); 
//        sigItr++ ) {

        sigItr = sigNames.begin();
        pin = 0; 

        // first get resource name
        cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
        // get channel number for printout **** note sigResourceName index is
        // hard coded to zero
        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNum);
        // get slot number for drv and cmp
        slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();

        // force pattern 
        cscTester->DCLevels()->Signal(*sigItr)->setForcePattern(); // set drive pattern
        // get wfc
        _Wfc = _Wft->Signal(*sigItr)->Wfc(stbChar);

        drv_time =  110.100e-9;
        drv_time2 = 600.0e-9;

        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

		// print out first point tested 
        logMsg << "Slot:" << dec << slotNum
               << " Drv Channel:" << channelNum[0]
               << " Drive Rise = " << drv_time * 1.0e9 << "nS"
               << " Drive Fall = " << drv_time2 * 1.0e9 << "nS" << endl;
        cout << logMsg.str(); // cout log

        cout.flush();
        logMsg.str(""); // clear log for now >> later will control log info

 //   } // end of sigItr

	setDpinLevels("dpinLevels", "all_pins",6.0,2.0,0.25,0.25); // cmp 50%

    /*
	HP_Meter.setVoltRes(.000001);        // set voltage resolution


	HP_Meter.readMeter(voltage);                 // read back meter value	

*/
    cout.precision(7);
    cout.setf(ios::showpoint);
    cout.width(8);

while (1){
    // measure 3 times before reading
    for (i=0; i<3; i++){
	    cscTester->Seq()->start(patName);
	    cscUtil->wait(MeterWait); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
        cout << "**HP Meter read: " << voltage << endl;
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

        cout << " ... burst " << endl; cout << flush;
	    cscTester->Seq()->start(patName);
        cscUtil->wait(MeterWait); 
     
        cout << "HP Meter read: " << voltage << endl;
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
   
	    drvEdgeLowSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(1);
	    drvEdgeHighSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(0);
        cout << "Slot:" << dec << slotNum
               << " Drv Channel:" << channelNum[0]
               << " Rise Edge = " << drvEdgeHighSave * 1.0e9 << " nS "
               << " Fall Edge = " << drvEdgeLowSave * 1.0e9 << " nS"
               << endl; 

        cin >> s1;

        if (s1 == s2)  // inc
            drv_offset = 39.0625e-12;
        else if (s1 == s3)   // dec
            drv_offset = -39.0625e-12;
        else
            drv_offset = 0.0;

//        drvEdgeHighSave += drv_offset
        drvEdgeLowSave += drv_offset;
        _Wft->Signal(*sigItr)->Wfc('1')->setTime(0, drvEdgeHighSave); 
        _Wft->Signal(*sigItr)->Wfc('1')->setTime(1, drvEdgeLowSave); 
    }

    cscTester->DCLevels()->Signal("all_pins")->enableComparator();

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }


	return;

} // end 


/* check drivers with cal       */
/********************************/
void pulse_cal_chk(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Driver connected pins
    // Direction: Pass In
    const string& sigGroupA,
    // Description: string name of the other of the two signal groups used for Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupB,
    // Description: string name of waveforn char. of stb search. Usually
    // representing either high cmpr or low cpmr used in search
    // next cycle doesn't really matter since we program both L and H at the
    // same time remember to specify timing event #
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesAll;
vector<string> sigNamesCmpr;
vector<string> sigNames;
vector<string> sigNamesDrive;
vector<string> sigResourceNameAll;
vector<string> sigResourceNameDrive;
vector<string> sigResourceNameCmpr;
vector<string>::const_iterator sigItr;
vector<string>::const_iterator sigItrCmpr;
vector<string>::const_iterator sigItrDrive;
vector<string>::const_iterator sigItrAll;
vector<double>::iterator slewItr;
vector<double>::iterator itr;
vector<double>::iterator itr2;
vector<CalData>::iterator cal_itr;
vector<CalData>::iterator cal_itr2;
vector<double> vSlewRate;
vector<double> vCmprSkew;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary

static ePort portSel = port0;
static CSCHP34401AMeter HP_Meter(portSel);

string s1;
string sx("x");
string sz("z");
string sm("m");
string sn("n");
string sa("a");
string ss("s");
string sexit("exit");

vector<unsigned long int> channelNumCmpr;
vector<unsigned long int> channelNumDrive;
vector<unsigned long int> channelNumAll;
unsigned long int siteNum = 0; 
unsigned long int drvSlotnum; 
unsigned long int cmpSlotnum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeLowSave;
double p0_drvEdgeLowSave;
double stbEdgeSave;
double stbEdgeT; // 
double stbEdgeI; // incident low threshold
double stbEdgeR; // reflected high threshold on pos pulse
double periodValue;
double slewRate;
double fastestCmp; //largest meas
double slowestCmp; //smallest meas
int fastestPin;
int slowestPin;
int channelNum;
int pin, i;
double drv_offset = 0.0;
double p0_fedge_offset = 0.0;
double drv_time;
double drv_time2;
double cmp_time;
double voltage;
double max_voltage;
double measValue;


    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

    // set cout format
    cout.precision(4);
    cout.setf(ios::showpoint);
    cout.width(4);

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
    cout << "\t ----> Pulse cal check"
         << endl;
    cout << "Driving "<< sigGroupA << endl;
    cout.flush();

	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
	cscTester->SignalMap()->Signal(sigGroupB)->getMemberNames(sigNamesCmpr);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern(); // set drive pattern
    // cscTester->DCLevels()->Signal(sigGroupA)->disableDriver();

    // getTemp("dp2_ch0",measValue);
	setDpinLevels("dpinLevels", "all_pins",3.0,1.0,0.0,0.0); // Vil set force lo 1.5v

	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(); sigItrDrive != sigNamesDrive.end(); sigItrDrive++){

        	_Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

        	_Wfc->setTime(0, 25e-9); 
        	_Wfc->setTime(1, 75e-9); 
        	_Wfc->setTime(2, 50e-9); 
    }


	while (1) {

    // measure 3 times before reading
    	for (i=0; i<3; i++){
	    	cscTester->Seq()->start(patName);
	    	cscUtil->wait(MeterWait); 
	    	HP_Meter.readMeter(voltage);                 // read back meter value	
        	cout << "**HP Meter read: " << voltage << endl;
        	while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    	}

        cout << " ... burst " << endl; cout << flush;
	    cscTester->Seq()->start(patName);
        cscUtil->wait(MeterWait); 
     
        cout << "HP Meter read: " << voltage << endl;
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait

    	cin >> s1;
	
    	cout << " ... after input " << endl; cout << flush;
	
	//drv_offset = 39.0625e-12;
	//
	
	// z and x moves brd 1,2 and m and n changes brd 0 falling edge
    	if (s1 == sx){  // inc both edges
			drv_offset = VernRes;
			p0_fedge_offset = 0.0;
		} else if (s1 == sz){   // dec both edges
			drv_offset = -VernRes;
			p0_fedge_offset = 0.0;
		} else if (s1 == sm){   // inc falling edge
			p0_fedge_offset = VernRes;
    		drv_offset = 0.0;
    	} else if (s1 == sn){   // dec falling edge
			p0_fedge_offset = -VernRes;
    		drv_offset = 0.0;
    	} else if (s1 == sexit){   // 
            return;
    	} else{
    		drv_offset = 0.0;
			p0_fedge_offset = 0.0;
    	}

   	// offset all drivers
		for (sigItr = sigNamesDrive.begin(); sigItr != sigNamesDrive.end(); sigItr++){
			p0_drvEdgeLowSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(1);
			p0_drvEdgeLowSave += p0_fedge_offset;
			_Wft->Signal(*sigItr)->Wfc('1')->setTime(1, p0_drvEdgeLowSave); 
		
			drvEdgeHighSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(0);
			drvEdgeLowSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(1);
			drvEdgeHighSave += drv_offset;
			drvEdgeLowSave += drv_offset;
			_Wft->Signal(*sigItr)->Wfc('1')->setTime(0, drvEdgeHighSave); 
			_Wft->Signal(*sigItr)->Wfc('1')->setTime(1, drvEdgeLowSave); 
		}

//        cout << "Slot:" << dec << slotNum
 //              << " Drv Channel:" << channelNum[0]
          cout << " Rise Edge = " << drvEdgeHighSave * 1.0e9 << " nS "
               << " Fall Edge = " << drvEdgeLowSave * 1.0e9 << " nS"
               << endl; 
 	}


    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    // cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

	return;

} // end pulse_cal_chk()


/********************************/
/*   drv_cal_chk                 */
/*	drv_cal_chk()	            */
/* check drivers with cal       */
/********************************/
void drv_cal_chk(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Cmp high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Driver connected pins
    // Direction: Pass In
    const string& sigGroupA,
    // Description: string name of the other of the two signal groups used for Cmpr connected pins
    // Direction: Pass In
    const string& sigGroupB,
    // Description: string name of waveforn char. of stb search. Usually
    // representing either high cmpr or low cpmr used in search
    // next cycle doesn't really matter since we program both L and H at the
    // same time remember to specify timing event #
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesAll;
vector<string> sigNamesCmpr;
vector<string> sigNames;
vector<string> sigNamesDrive;
vector<string> sigResourceNameAll;
vector<string> sigResourceNameDrive;
vector<string> sigResourceNameCmpr;
vector<string>::const_iterator sigItr;
vector<string>::const_iterator sigItrCmpr;
vector<string>::const_iterator sigItrDrive;
vector<string>::const_iterator sigItrAll;
vector<double>::iterator slewItr;
vector<double>::iterator itr;
vector<double>::iterator itr2;
vector<CalData>::iterator cal_itr;
vector<CalData>::iterator cal_itr2;
vector<double> vSlewRate;
vector<double> vCmprSkew;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary

string s1;
string sx("x");
string sz("z");
string sm("m");
string sn("n");
string sa("a");
string ss("s");
string sexit("exit");

vector<unsigned long int> channelNumCmpr;
vector<unsigned long int> channelNumDrive;
vector<unsigned long int> channelNumAll;
unsigned long int siteNum = 0; 
unsigned long int drvSlotnum; 
unsigned long int cmpSlotnum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeLowSave;
double p0_drvEdgeLowSave;
double stbEdgeSave;
double stbEdgeT; // 
double stbEdgeI; // incident low threshold
double stbEdgeR; // reflected high threshold on pos pulse
double periodValue;
double slewRate;
double fastestCmp; //largest meas
double slowestCmp; //smallest meas
int fastestPin;
int slowestPin;
int channelNum;
int pin, i;
double drv_offset = 0.0;
double p0_fedge_offset = 0.0;
double drv_time;
double drv_time2;
double cmp_time;
double voltage;
double max_voltage;
double measValue;
static ePort portSel = port0;
static CSCHP34401AMeter HP_Meter(portSel);


    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

    // set cout format
    cout.precision(4);
    cout.setf(ios::showpoint);
    cout.width(4);

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
    cout << "\t ----> Programming Driver values for ???????????"
         << endl;
    cout << "Driving "<< sigGroupA << endl;
    cout.flush();

	cscTester->SignalMap()->Signal(sigGroupA)->getMemberNames(sigNamesDrive);
	cscTester->SignalMap()->Signal(sigGroupB)->getMemberNames(sigNamesCmpr);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // all drvrs
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern(); // set drive pattern
    // cscTester->DCLevels()->Signal(sigGroupA)->disableDriver();

    // getTemp("dp2_ch0",measValue);
	setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.0,0.0); // Vil set force lo 1.5v

	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(); sigItrDrive != sigNamesDrive.end(); sigItrDrive++){

        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

        _Wfc->setTime(0, 80e-9); 
        _Wfc->setTime(1, 90e-9); 
        _Wfc->setTime(2, 85e-9); 
    } // end of sigItr

/*
     // offset all drivers ----------pulse width-hack
	for (sigItrDrive = sigNamesDrive.begin(), pin = 0; sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, cal_itr2++, pin++) {
        if  (pin < 96){
	        drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
            cout << "Pin:" << dec << pin
               << " Drive Edge = " << drvEdgeLowSave * 1.0e9 << "nS"; 
            drvEdgeLowSave -= 311.0e-12;
	        _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
        }
        else if ((pin > 95) && (pin < 192)){
	        drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
            cout << "Pin:" << dec << pin
               << " Drive Edge = " << drvEdgeLowSave * 1.0e9 << "nS"; 
            drvEdgeLowSave += 313.0e-12;
	        _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
        }
        else if (pin >= 192){
	        drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
            cout << "Pin:" << dec << pin
               << " Drive Edge = " << drvEdgeLowSave * 1.0e9 << "nS"; 
            drvEdgeLowSave += 142.0e-12;
	        _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
        }
            cout << "Pin:" << dec << pin
               << " Offset Drive Edge = " << drvEdgeLowSave * 1.0e9 << "nS"
               << endl; 
    }
        // offset all drivers -- instrument align hack
	    for (sigItrDrive = sigNamesDrive.begin(), pin = 0; sigItrDrive != sigNamesDrive.end(); 
            sigItrDrive++, cal_itr2++, pin++ ) {
	            drvEdgeHighSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(0);
	            drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
            if ((pin > 95) && (pin < 192)){
                drvEdgeHighSave += 310e-12;
                drvEdgeLowSave += 178e-12;
	            _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(0, drvEdgeHighSave); 
	            _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
            }
            if (pin >= 192){
                drvEdgeHighSave -= 50e-12; // DO BOTH edges
                drvEdgeLowSave -= 240e-12;
	            _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(0, drvEdgeHighSave); 
	            _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
            }
        }
*/

	HP_Meter.setVoltRes(.000001);        // set voltage resolution

    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

    cscTester->DCLevels()->Signal(sigGroupA)->disableDriver();

    sigItr = sigNamesDrive.begin();
    cal_itr = Cal.data[TG2].begin(); 
    cal_itr2 = Cal.data[TG3].begin(); 
    pin = 0; 

    drvEdgeHighSave = (*cal_itr).DH_comp - 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    drvEdgeLowSave = (*cal_itr2).DL_comp + 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    _Wfc = _Wft->Signal(*sigItr)->Wfc(stbChar);
    _Wfc->setTime(0, drvEdgeHighSave); 
    _Wfc->setTime(1, drvEdgeLowSave); 
    cscTester->DCLevels()->Signal(*sigItr)->setForcePattern(); // set ch0 on

    pin = 1;
    sigItr++; cal_itr++; cal_itr2++; // start on ch1

    drvEdgeHighSave = (*cal_itr).DH_comp - 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    drvEdgeLowSave = (*cal_itr2).DL_comp + 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    _Wfc = _Wft->Signal(*sigItr)->Wfc(stbChar);
    _Wfc->setTime(0, drvEdgeHighSave); 
    _Wfc->setTime(1, drvEdgeLowSave); 

while (sigItr != sigNamesDrive.end()) {


    cscTester->DCLevels()->Signal(*sigItr)->setForcePattern(); // set drive pattern

    cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceNameDrive);
    cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
    drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();
/*
    // measure 3 times before reading
    for (i=0; i<3; i++){
        usleep (1000);
	    cscTester->Seq()->start(patName);
	    cscUtil->wait(MeterWait); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
        cout << "**HP Meter read: " << voltage << endl;
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        usleep (1000);
    }
*/

        usleep (1000);
        cout << " ... burst " << endl; cout << flush;
	    cscTester->Seq()->start(patName);
/*
        cscUtil->wait(MeterWait); 
     
        cout << "HP Meter read: " << voltage << endl;
*/
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
   
cout << "cal drive =" << (*cal_itr).DH_comp * 1e9 
     << "scope jack =" << Scope_jack_delay[pin] << endl;

        cout << "Slot:" << dec << drvSlotnum
               << "Ch:" <<  channelNumDrive[0] 
               << " Drive High Edge = " << drvEdgeHighSave * 1.0e9 << "nS"
               << " Drive Low Edge = " << drvEdgeLowSave * 1.0e9 << "nS"
               << endl; 

        cin >> s1;

        cout << " ... after input " << endl; cout << flush;

//drv_offset = 39.0625e-12;
//

// z and x moves brd 1,2 and m and n changes brd 0 falling edge
        if (s1 == sx){  // inc
	    	drv_offset = 39.0625e-12;
	    	p0_fedge_offset = 0.0;
	    } else if (s1 == sz){   // dec
			drv_offset = -39.0625e-12;
	    	p0_fedge_offset = 0.0;
		} else if (s1 == sm){   // inc
	    	p0_fedge_offset = 39.0625e-12;
            drv_offset = 0.0;
        } else if (s1 == sn){   // dec
	    	p0_fedge_offset = -39.0625e-12;
            drv_offset = 0.0;
        } else if (s1 == ss){   // inc pin
            if (sigItr != sigNamesDrive.begin()) 
                cscTester->DCLevels()->Signal(*sigItr)->disableDriver();
            if (sigItr != sigNamesDrive.end()) {
           		_Wft->Signal(*sigItr)->Wfc('1')->setTime(0, 80e-9); 
           		_Wft->Signal(*sigItr)->Wfc('1')->setTime(1, 90e-9); 
                sigItr++; cal_itr++; cal_itr2++; // 
                pin++;
    			drvEdgeHighSave = (*cal_itr).DH_comp - 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    			drvEdgeLowSave = (*cal_itr2).DL_comp + 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    			_Wfc = _Wft->Signal(*sigItr)->Wfc(stbChar);
    			_Wfc->setTime(0, drvEdgeHighSave); 
    			_Wfc->setTime(1, drvEdgeLowSave); 
            }else        
                sigItr = sigNamesDrive.begin();
            drv_offset = 0.0;
	        p0_fedge_offset = 0.0;
        } else if (s1 == sa){   // dec pin
            if (sigItr != sigNamesDrive.begin()){
                cscTester->DCLevels()->Signal(*sigItr)->disableDriver();
           		_Wft->Signal(*sigItr)->Wfc('1')->setTime(0, 80e-9); 
           		_Wft->Signal(*sigItr)->Wfc('1')->setTime(1, 90e-9); 
                sigItr--; pin--;
                cal_itr--; cal_itr2--; 
    			drvEdgeHighSave = (*cal_itr).DH_comp - 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    			drvEdgeLowSave = (*cal_itr2).DL_comp + 25.0e-9 - (Scope_jack_delay[pin] * 1.0e-12);
    			_Wfc = _Wft->Signal(*sigItr)->Wfc(stbChar);
    			_Wfc->setTime(0, drvEdgeHighSave); 
    			_Wfc->setTime(1, drvEdgeLowSave); 
            }else
                sigItr = sigNamesDrive.end();
            drv_offset = 0.0;
	        p0_fedge_offset = 0.0;
        } else if (s1 == sexit){   // exit
            return;
        } else{
            drv_offset = 0.0;
	        p0_fedge_offset = 0.0;
	    }
/*
        // offset all drivers
	    for (sigItrDrive = sigNamesDrive.begin(), pin = 0; sigItrDrive != sigNamesDrive.end(); 
            sigItrDrive++, cal_itr2++, pin++ ) {
 //       	if  (pin < 96)  // brd 0
            if (pin >= 192){  // brd 2
	            p0_drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
				p0_drvEdgeLowSave += p0_fedge_offset;
                _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, p0_drvEdgeLowSave); 
			}
//            if (pin > 95) // brd 1,2
            if (pin >= 192){  // brd 2
	            drvEdgeHighSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(0);
	            drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);
                drvEdgeHighSave += drv_offset;
                drvEdgeLowSave += drv_offset;
               _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(0, drvEdgeHighSave); 
               _Wft->Signal(*sigItrDrive)->Wfc('1')->setTime(1, drvEdgeLowSave); 
            }
         }

*/
        // offset all drivers
	       p0_drvEdgeLowSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(1);
		   p0_drvEdgeLowSave += p0_fedge_offset;
           _Wft->Signal(*sigItr)->Wfc('1')->setTime(1, p0_drvEdgeLowSave); 

	       drvEdgeHighSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(0);
	       drvEdgeLowSave = _Wft->Signal(*sigItr)->Wfc('1')->getTime(1);
           drvEdgeHighSave += drv_offset;
           drvEdgeLowSave += drv_offset;
           _Wft->Signal(*sigItr)->Wfc('1')->setTime(0, drvEdgeHighSave); 
           _Wft->Signal(*sigItr)->Wfc('1')->setTime(1, drvEdgeLowSave); 


    }

    cscTester->DCLevels()->Signal("all_pins")->enableComparator();


    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

	return;

} // end drv_cal_chk()

/********************************/
/*   Cmp CAl                 */
/*	cmp_cal()	            	*/
//   drive into shorted node and search with cmp */ 
/********************************/
void cmp_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Drv high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of signal groups used 
    // Direction: Pass In
    const string& sigGroup,
    // Description: string name of the other of the two signal groups used for Cmpr connected pins
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: Rtd data return
    // Direction: Pass Back
    Calibrate &Cal) 
{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
    CSCControlFlags status;
    CSCControlFlags lastResult;
    
    vector<string> sigNamesAll;
    vector<string> sigNamesDrive;
    vector<string> sigResourceNameAll;
    vector<string> sigResourceNameDrive;
    vector<string>::const_iterator sigItr;
    vector<string>::const_iterator sigItrDrive;
    vector<string>::const_iterator sigItrAll;
    vector<double>::iterator itr;
    vector<double>::iterator itr1;
    vector<double>::iterator itr2;
    vector<CalData>::iterator lin_cal_itr1;
    vector<CalData>::iterator lin_cal_itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<CalData>::iterator cal_itr3;
    vector<double> vSlewRate;
    vector<double> vCmprSkew;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    vector<unsigned long int> channelNumCmpr;
    vector<unsigned long int> channelNumDrive;
    vector<unsigned long int> channelNumAll;
    unsigned long int siteNum = 0; 
    unsigned long int drvSlotnum; 
    unsigned long int cmpSlotnum; 
    unsigned long int value; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double driveTime;
    double stbEdgeSave;
    double stbEdge;  // 
    double stbEdge2;  // 
    double stbEdgeP;  // 
    double stbEdgePB;  // 
    double stbEdgeF; // 
    double stbEdgeLeft; // 
    double stbEdgeRight; // 
    double stbEdgeLeft2; // 
    double stbEdgeRight2; // 
    double periodValue;
    double slewRate;
    double fastestCmp; //largest meas
    double slowestCmp; //smallest meas
    double lvalue[3];
    double rvalue[3];
    double avalue;
    int fastestPin;
    int slowestPin;
    int i;

    int channelNum;

    pCalmeas calMeas = (Calmeas *) malloc(sizeof (Calmeas));

    // set cout format
    cout.precision(5);
    cout.setf(ios::showpoint);
    cout.width(5);
    failMsg.precision(5);
    failMsg.setf(ios::showpoint);
    failMsg.width(5);
    logMsg.precision(5);
    logMsg.setf(ios::showpoint);
    logMsg.width(5);

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();

    if (cal_type == CAL_CH) {
        cout << "\t ----> Search for Composite drv edge with HIGH cmp \t Period set to: "
            << periodValue * 1.0e9 << "NS" << endl;
    } else {
        cout << "\t ----> Search for Composite drv edge with LOW cmp \t Period set to: "
            << periodValue * 1.0e9 << "NS" << endl;
    }
    cout << "Calibrating "<< sigGroup << endl;
    cout.flush();

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNamesDrive);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // force pattern 
    cscTester->DCLevels()->Signal("all_pins")->enableDriver(); // set drive to pattern

	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(), 
        cal_itr = Cal.data[tg].begin(),
        cal_itr2 = Cal.data[TG2].begin(), cal_itr3 = Cal.data[TG3].begin();
	    sigItrDrive != sigNamesDrive.end(); sigItrDrive++,
        cal_itr++, cal_itr2++, cal_itr3++) {

        // first get resource name
        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);

        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        // get slot number for drv and cmp
        drvSlotnum = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

	    stbEdgeSave = _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(2);	// 3rd event

		 // enable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->enableComparator(); 
         // set driver to force low
        cscTester->DCLevels()->Signal(*sigItrDrive)->setForceLo(); 

        // get wfc
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);
	    for (sigItr = sigNamesDrive.begin(), 
           lin_cal_itr1 = Cal.data[TG2].begin(), lin_cal_itr2 = Cal.data[TG3].begin();
	       sigItr != sigNamesDrive.end(); sigItr++, lin_cal_itr1++,
           lin_cal_itr2++) {
           if (cal_type == CAL_CH) {
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(0, ((*lin_cal_itr1).DH_comp));
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(1, 75e-9);
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(2, 90e-9);
           } else {
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(0, ((*lin_cal_itr1).DL_comp));
//               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(0, ((*lin_cal_itr1).DH_comp));
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(1, 75e-9);
               _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(2, 90e-9);
           }
        }

        if (cal_type == CAL_CH) {
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,1.5,1.0); // voh 50%
            stbEdgeP = 1.25 * (*cal_itr2).DH_comp;// pass 62.5 @ 50ns
            stbEdgeF = 0.75 * (*cal_itr2).DH_comp;// fail 37.5 @ 50ns
//            stbEdgeP = 50e-9;
//            stbEdgeF = 20e-9;
        } else {
	        setDpinLevels("dpinLevels", "all_pins",3.0,0.0,2.0,1.5); // vol 50%
            stbEdgeP = 1.25 * (*cal_itr3).DL_comp;// pass 62.5 @ 50ns
            stbEdgeF = 0.75 * (*cal_itr3).DL_comp;// fail 37.5 @ 50ns
//            stbEdgeP = 50e-9;
//            stbEdgeF = 20e-9;
        } 

        if ((sResult = searchTime(_Wft, _Wfc, patName, 2,
            &stbEdgeF, &stbEdgeP, VernRes, &status, searchMethod)) ==
NO_EDGE_FOUND) {
            if (cal_type == CAL_CH)
                stbEdgeP == (*cal_itr2).DH_comp;             
            else
                stbEdgeP == (*cal_itr3).DL_comp;  //

            logMsg << " Set Edge Time = " << stbEdgeP * 1.0e9 << " nS" <<
endl;
        }

        stbEdgePB = stbEdgeP;
// linear from the left  fail to pass
        stbEdgeF = stbEdgePB - 300e-12; // fail
        stbEdgeP = stbEdgePB + 900e-12; // pass

        for (i=0, avalue = 0.0; i < 3; i++){ //           start       stop
            searchTime(_Wft, _Wfc, patName, 2, &stbEdgeF, &stbEdgeP, VernRes, &status, LINEAR); 
            lvalue[i] = stbEdgeP;
            avalue += stbEdgeP;
            stbEdgeP = stbEdgePB + 900e-12; // pass
        }
        stbEdgeLeft = avalue/3.0;
// linear from the right  pass to fail
        stbEdgeP = stbEdgePB + 300e-12; // pass
        stbEdgeF = stbEdgePB - 900e-12; // fail

        for (i=0, avalue = 0.0; i < 3; i++){     //       start      stop
            searchTime(_Wft, _Wfc, patName, 2, &stbEdgeP, &stbEdgeF, -VernRes, &status, LINEAR); 
            rvalue[i] = stbEdgeF;
            avalue += stbEdgeF;
            stbEdgeF = stbEdgePB - 900e-12; // fail
        }
        stbEdgeRight = avalue/3.0;

       
       stbEdge = (stbEdgeRight + stbEdgeLeft)/2.0; // average left and right

		// print out first point tested 
        if (cal_type == CAL_CH) 
            driveTime = (*cal_itr2).DH_comp;
        else
            driveTime = (*cal_itr3).DL_comp;
        logMsg << "Cmp "
               << CalName[cal_type] 
               << " TG" << tg+1  
               << " Slot:" << dec << drvSlotnum
               << " Ch:" << channelNumDrive[0]
               << " Drive = " << driveTime * 1.0e9 << "nS";

	    if (sResult == NO_EDGE_FOUND) { 
            failMsg << logMsg.str();  // store log to fail log
            failMsg << " Drive edge NOT found. ****FAILED****" << endl;
            cout << failMsg.str();
            failFlag = FAIL;
            if (failFlag != PASS)  {
               cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
            }
            cout << " Found Edge Time = " << stbEdge * 1.0e9 << " nS"
                    << endl;
cout << _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(0) * 1e9 << endl;
cout << _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(1) * 1e9 << endl;
cout << _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(2) * 1e9 << endl;
            vCmprSkew.push_back(stbEdge); 
        } else {        
            logMsg << " Found Edge Time = " << stbEdge * 1.0e9 << " nS"
                   << endl;
/*
            logMsg << " Found from left Edge Time = " << stbEdgeLeft * 1.0e9 << " nS"
                   << " (" << (lvalue[1]-lvalue[0]) * 1e9 
                   << "," << (lvalue[2]-lvalue[0]) * 1e9
                   << ")"
                   << endl;
            logMsg << " Found from right Edge Time = " << stbEdgeRight * 1.0e9 << " nS"
                   << " (" << (rvalue[1]-rvalue[0]) * 1e9 
                   << "," << (rvalue[2]-rvalue[0]) * 1e9
                   << ")"
                   << endl;
            logMsg << " Uncertainty Band " << (stbEdgeRight - stbEdgeLeft) * 1.0e9 << " nS"
                  << endl;
*/
            // LINEARITY CHECK
            // change program timing for composite edge
            // get wfc
                // offset set drv to value +  5 * VernRes
/*
	        for (sigItr = sigNamesDrive.begin(), 
                lin_cal_itr1 = Cal.data[TG2].begin(), lin_cal_itr2 = Cal.data[TG3].begin();
	            sigItr != sigNamesDrive.end(); sigItr++, lin_cal_itr1++,
                lin_cal_itr2++) {
                    if (cal_type == CAL_CH) {
                        _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(0, ((*lin_cal_itr1).DH_comp + (25 * VernRes)));
                        _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(1, 75e-9);
                    } else {
                        _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(0, ((*lin_cal_itr1).DL_comp + (25 * VernRes)));
                        _Wft->Signal(*sigItr)->Wfc(stbChar)->setTime(1, 75e-9);
                    }
            }

// linear from the left  fail to pass
             stbEdgeF = stbEdgePB - 300e-12 + (25 * VernRes); // fail
             stbEdgeP = stbEdgePB + 900e-12 + (25 * VernRes); // pass

             for (i=0, avalue = 0.0; i < 3; i++){ //           start       stop
                searchTime(_Wft, _Wfc, patName, 2, &stbEdgeF, &stbEdgeP, VernRes, &status, LINEAR); 
                lvalue[i] = stbEdgeP;
                avalue += stbEdgeP;
                stbEdgeP = stbEdgePB + 900e-12 + (25 * VernRes); // pass
             }
             stbEdgeLeft = avalue/3.0;
// linear from the right  pass to fail
             stbEdgeP = stbEdgePB + 300e-12 + (25 * VernRes); // pass
             stbEdgeF = stbEdgePB - 900e-12 + (25 * VernRes); // fail

             for (i=0, avalue = 0.0; i < 3; i++){     //       start      stop
                searchTime(_Wft, _Wfc, patName, 2, &stbEdgeP, &stbEdgeF, -VernRes, &status, LINEAR); 
                rvalue[i] = stbEdgeF;
                avalue += stbEdgeF;
                stbEdgeF = stbEdgePB - 900e-12 + (25 * VernRes); // fail
             }
             stbEdgeRight = avalue/3.0;

             stbEdge2 = (stbEdgeRight + stbEdgeLeft)/2.0; // average left and right

             logMsg << " Target Edge Time = " << (stbEdge * 1.0e9) + (25e9 * VernRes) 
                << " nS"
                << endl;
             logMsg << " Found from left Edge Time = " << stbEdgeLeft * 1.0e9 << " nS"
                   << " (" << (lvalue[1]-lvalue[0]) * 1e9 
                   << "," << (lvalue[2]-lvalue[0]) * 1e9
                   << ")"
                   << endl;
             logMsg << " Found from right Edge Time = " << stbEdgeRight * 1.0e9 << " nS"
                   << " (" << (rvalue[1]-rvalue[0]) * 1e9 
                   << "," << (rvalue[2]-rvalue[0]) * 1e9
                   << ")"
                   << endl;
             logMsg << " Uncertainty Band " << (stbEdgeRight - stbEdgeLeft) * 1.0e9 << " nS"
                   << " Linearity Edge Time = " << stbEdge2 * 1.0e9 << " nS"
                  << endl;

             if (fabs( (VernRes * 25) - (stbEdge2 - stbEdge)) > (VernRes * 5))
                logMsg << "*** Linearity Error ***" << endl;
*/
             vCmprSkew.push_back(stbEdge); 
		}

        cout << logMsg.str(); // cout log
        cout.flush();

        // restore Edge values
        _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->setTime(2, 90e-9);

		 // disable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->disableComparator();
        // set drive back to pattern 
        cscTester->DCLevels()->Signal(*sigItrDrive)->setForcePattern();  

	failMsg.str(""); // clear fail log for now >> later will control log info
        logMsg.str(""); // clear log for now >> later will control log info

    } // end of sigItr

    cscTester->DCLevels()->Signal("all_pins")->enableComparator();


    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

    fastestCmp = slowestCmp = vCmprSkew[0]; // init with first value
    fastestPin = slowestPin = 0;

    for (itr = vCmprSkew.begin(), cal_itr = Cal.data[tg].begin(), channelNum = 0; 
        itr != vCmprSkew.end(); itr++, cal_itr++, channelNum++) {

        if (cal_type == CAL_CH)
            (*cal_itr).CH_meas = *itr;  // store in Calibrate object
        else
            (*cal_itr).CL_meas = *itr;  // store in Calibrate object
       
        if (*itr < slowestCmp) { 
            slowestCmp = *itr;
            slowestPin = channelNum;
        }
        if (*itr > fastestCmp) { 
            fastestCmp = *itr;
            fastestPin = channelNum;
        }
    }
    cout << "Fastest Cmp Pin = "
        << dec << fastestPin << " "
        << fastestCmp * 1.0e9 << " nS" 
        << endl;
    cout << "Slowest (ref)Cmp Pin = "
        << dec << slowestPin << " "
        << slowestCmp * 1.0e9 << " nS" 
        << endl;

    // store in cal object
    if (cal_type == CAL_CH){
        Cal.fastest_CH[tg] = fastestCmp;
        Cal.slowest_CH[tg] = slowestCmp;
    } else {
        Cal.fastest_CL[tg] = fastestCmp;
        Cal.slowest_CL[tg] = slowestCmp;
    }
	return;

} // end cal_cmp()

// setCompDriveTiming(FuncTest,wft,"all_pins",'1',25e-9,75e-9)
void setCompDriveTiming(
    const string& timName, 
    const string& wftName, 
    const string& sigGroup,
    const char& timeChar, 
    double event0Time, 
    double event1Time) 
{
CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
vector<string> sigNames;
vector<string>::const_iterator sigItr;

	_Wft = cscTester->Timing(timName)->Wft(wftName);
	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

    // program timing for composite edge
	for (sigItr= sigNames.begin(); sigItr != sigNames.end(); sigItr++) {

        // get wfc
        _Wfc = _Wft->Signal(*sigItr)->Wfc(timeChar);

        // set drv to value found during drv cal (next pass)
        _Wfc->setTime(0, event0Time);  // stored in drv Cal data TG2 RZ
        _Wfc->setTime(1, event1Time);
    }
}




/********************************/
/*   drv CAl                 */
/*	drv_cal()	            	*/
/********************************/
void drv_cal(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    // Description: Enum which calibration to perform (Drv high, Low, etc)
    // Direction: Pass In
    CalType cal_type,
    // Description: string name of Timing name used during seach
    // Direction: Pass In
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Driver connected pins
    // Direction: Pass In
    const string& sigGroup,
    // Description: string name of the other of the two signal groups used for Cmpr connected pins
    // Direction: Pass In
    const char& stbChar, 
    // Description: Inital fail strobe timing for LINEAR search searching to
    // Direction: Pass In
    double stbTime, 
    // Description: Enum representing either BINARY or LINEAR search BIN = 0.0
    // Direction: Pass In
    CSCSearchMethod searchMethod, 
    // Description: cal data 
    // Direction: Pass in/out
    Calibrate &Cal) 
{

CSCWaveformTableInterface* _Wft; 
CSCWaveformCharacterInterface* _Wfc;
CSCControlFlags initialStatus;
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesAll;
vector<string> sigNamesDrive;
vector<string> sigResourceNameAll;
vector<string> sigResourceNameDrive;
vector<string>::const_iterator sigItrDrive;
vector<double>::iterator itr;
vector<CalData>::iterator cal_itr;
vector<CalData>::iterator cmp_itr;
vector<double> vSlewRate;
vector<double> vCmprSkew;

ostringstream failMsg;  // used to strore fail log to cout as a fail summary
ostringstream logMsg; // used to direct to stdout or fail summary

vector<unsigned long int> channelNumCmpr;
vector<unsigned long int> channelNumDrive;
vector<unsigned long int> channelNumAll;
unsigned long int siteNum = 0; 
unsigned long int drvSlotnum; 
unsigned long int cmpSlotnum; 

searchResult sResult;

CSCControlFlags failFlag = PASS;
double drvEdgeHighSave;
double drvEdgeLowSave;
double stbEdgeSave;
double stbEdgeI; // incident low threshold
double stbEdgeR; // reflected high threshold on pos pulse
double periodValue;
double slewRate;
int channelNum;
double first_drv;
double fastestDrv; //largest meas
double slowestDrv; //smallest meas
double tvalue[3];
double avalue;
double tdr;
int fastestPin;
int slowestPin;
int cnt = 0;
string s;

    // set cout format
    cout.precision(5);
    cout.setf(ios::showpoint);
    cout.width(5);
    failMsg.precision(5);
    failMsg.setf(ios::showpoint);
    failMsg.width(5);
    logMsg.precision(5);
    logMsg.setf(ios::showpoint);
    logMsg.width(5);


	switch(Cal.accal3Type) 
    {
	    case AccalLDBD::Native:
            tdr = AccalTdr;
        break;
	    case AccalLDBD::FT:
            tdr = FT_Tdr + AccalFTtdr;
        break;
	    case AccalLDBD::Probe:
            tdr = P_Tdr + AccalPtdr;
        break;
	    case AccalLDBD::D40:
            tdr = D40_Tdr + AccalD40tdr;
	break;
            case AccalLDBD::Dash20:
            tdr = AccalDash20Tdr;
	break;
        default: //Native
            tdr = AccalTdr;
        break;
    }
/*
    if (Cal.accal3Type == AccalLDBD::Native)
        tdr = AccalTdr;
    else
        tdr = FT_Tdr + AccalFTtdr; // interface+calbrd */

	// access timing node
	_Wft = cscTester->Timing(timName)->Wft(wftName);
	periodValue = _Wft->getPeriod();
    if (cal_type == CAL_DH) {
        cout << "\t ----> Calibrating Rising driver edge \t Period set to: "
            << periodValue * 1.0e9 << "NS" << endl;
    } else {
        cout << "\t ----> Calibrating Falling driver edge \t Period set to: "
            << periodValue * 1.0e9 << "NS" << endl;
    }
    cout << "Calibrating "<< sigGroup << endl;
    cout.flush();

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNamesDrive);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
	// disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // set all drives to low - cal drive
    cscTester->DCLevels()->Signal("all_pins")->setForceLo();

    // put other drv edges out of the way
	for (sigItrDrive = sigNamesDrive.begin(), cal_itr = Cal.data[tg].begin();
	    sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, cal_itr++) {
        // get wfc
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

            _Wfc->setTime(0, 10e-9);  // 
            _Wfc->setTime(1, 95e-9);  // 
            _Wfc->setTime(2, 90e-9);  // 
    }


	// find pass / fail transition points for every channel
	for (sigItrDrive = sigNamesDrive.begin(),
        cal_itr = Cal.data[tg].begin(), cmp_itr = Cal.data[TG4].begin();
	    sigItrDrive != sigNamesDrive.end(); 
        sigItrDrive++, cal_itr++, cmp_itr++) {

	    setDpinLevels("dpinLevels", "all_pins",3.0,1.5,0.0,0.0); // Vil set force lo 1.5v

        // first get resource name
        cscTester->SignalMap()->Signal(*sigItrDrive)->getResourceNames(siteNum, sigResourceNameDrive);
        // get channel number for printout **** note sigResourceName index is
        // hard coded to zero
        cscTester->SignalMap()->Signal(*sigItrDrive)->getChannelNumbers(siteNum, sigResourceNameDrive[0], channelNumDrive);
        // get slot number for drv and cmp
        drvSlotnum   = cscTester->SignalMap()->Resource(sigResourceNameDrive[0])->getSlotNumber();

	    // save get drv high and stb high 
	    drvEdgeHighSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(0);
	    // save get drv low and stb low value 	
	    drvEdgeLowSave = _Wft->Signal(*sigItrDrive)->Wfc('1')->getTime(1);

		 // enable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->enableComparator(); 
        // set driver to pattern
        cscTester->DCLevels()->Signal(*sigItrDrive)->setForcePattern(); 
        // get wfc
        _Wfc = _Wft->Signal(*sigItrDrive)->Wfc(stbChar);

        _Wfc->setTime(0, 25e-9); // rising edge
        _Wfc->setTime(1, 75e-9); // falling edge

        // drive cal
        if (cal_type == CAL_DH) {
                // set cmp to value found during cmp cal
                _Wfc->setTime(2, (*cmp_itr).CH_meas);  // stored in cmp Cal data
	            setDpinLevels("dpinLevels", *sigItrDrive,3.0,0.0,1.954,1.7); // VOH 
                // used for stop in searchTime ... 2nd tvalue for binary search
                stbEdgeI = 1.35 * (*cmp_itr).CH_meas;   // start
//                stbEdgeI = 60e-9;   // start
                stbEdgeR = 5.0e-9;  // end
        } else {
                _Wfc->setTime(2, (*cmp_itr).CL_meas);  // stored in cmp Cal data
                setDpinLevels("dpinLevels", *sigItrDrive,3.0,0.0,1.2,1.0);// VOL 
                // used for stop in searchTime ... 2nd tvalue for binary search
                stbEdgeI = 1.35 * (*cmp_itr).CL_meas;   // start
//                stbEdgeI = 60e-9;   // start
                stbEdgeR = 5.0e-9;  // end
        } 
	    stbEdgeSave = _Wft->Signal(*sigItrDrive)->Wfc(stbChar)->getTime(2);	// 3rd event - cmp time value

    //  sResult = searchTime(_Wft, _Wfc, patName, 0, start, end, step, &status, searchMethod); 
    //   stbEdge is really the driver edge
        if (cal_type == CAL_DH) {
            if (tg == TG2)
                sResult = searchTime(_Wft, _Wfc, patName, 0, &stbEdgeI, &stbEdgeR,-(VernRes*8),&status,searchMethod); 
            else if (tg == TG3)
                sResult = searchTime(_Wft, _Wfc, patName, 1, &stbEdgeI, &stbEdgeR,-(VernRes*8),&status,searchMethod); 
            else
                cout << "Error can't search with these parameters" << endl;
        } else {  // CAL_DL
            if (tg == TG2)
                sResult = searchTime(_Wft, _Wfc, patName, 0, &stbEdgeI, &stbEdgeR,-(VernRes*8),&status,searchMethod); 
            else if (tg == TG3)
                sResult = searchTime(_Wft, _Wfc, patName, 1, &stbEdgeI, &stbEdgeR,-(VernRes*8),&status,searchMethod); 
            else
                cout << "Error can't search with these parameters" << endl;
        }

        // check first search with second see if there is a large difference
        for (cnt=0,avalue=0.0; cnt<3; cnt++){   
            stbEdgeI = stbEdgeR + 0.400e-9;   // start
            stbEdgeR = 5.0e-9;  // end

            if (cal_type == CAL_DH) {
                if (tg == TG2)
                    sResult = searchTime(_Wft, _Wfc, patName, 0, &stbEdgeI, &stbEdgeR, -(VernRes),&status,searchMethod); 
                else if (tg == TG3)
                    sResult = searchTime(_Wft, _Wfc, patName, 1, &stbEdgeI, &stbEdgeR, -(VernRes),&status,searchMethod); 
            } else {
                if (tg == TG2)
                    sResult = searchTime(_Wft, _Wfc, patName, 0, &stbEdgeI, &stbEdgeR, -(VernRes),&status,searchMethod); 
                else if (tg == TG3)
                    sResult = searchTime(_Wft, _Wfc, patName, 1, &stbEdgeI, &stbEdgeR, -(VernRes),&status,searchMethod); 
            }
        tvalue[cnt] = stbEdgeR;
        avalue += stbEdgeR;
        } 

        stbEdgeR = avalue/3.0;

		// print out first point tested 
        logMsg << "Drv "
               << CalName[cal_type] 
               << " TG" << tg+1  
               << " Slot:" << dec << drvSlotnum
               << " Ch:" << channelNumDrive[0]
               << " Strobe = " <<   stbEdgeSave * 1.0e9
               << " nS"; 

	    if (sResult == NO_EDGE_FOUND) { 
            failMsg << logMsg.str();  // store log to fail log
            failMsg << " Drive edge NOT found. ****FAILED****" << endl;
            cout << failMsg.str();
            failFlag = FAIL;
            cout << " Drive edge NOT found. ****FAILED****" << endl;
            // if fail put something that is doesn't create negative numbers
            vCmprSkew.push_back(stbEdgeSave);  // set to stb edge
            if (failFlag != PASS)  {
               cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
            }
        } else {        
            logMsg << " Found Edge Time = " << stbEdgeR * 1.0e9 << " nS"
                   << " (" << (tvalue[1]-tvalue[0]) * 1.0e9 
                   << "," << (tvalue[2]-tvalue[0]) * 1.0e9
                   << ")"
                   << endl;
            vCmprSkew.push_back(stbEdgeR); 
		}

        cout << logMsg.str(); // cout log

        cout.flush();
        // put driver & cmprs back out of the way
        _Wfc->setTime(0, 80e-9); 
        _Wfc->setTime(1, 95e-9); 
        _Wfc->setTime(2, 90e-9);

        setDpinLevels("dpinLevels", *sigItrDrive,3.0,1.5,0.0,0.0);

		 // disable driver's cmpr  
        cscTester->DCLevels()->Signal(*sigItrDrive)->disableComparator();
        // set drive low 
        cscTester->DCLevels()->Signal(*sigItrDrive)->setForceLo();

	failMsg.str(""); // clear fail log for now >> later will control log info
        logMsg.str(""); // clear log for now >> later will control log info

    } // end of sigItr

    cscTester->DCLevels()->Signal("all_pins")->enableComparator();


    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();
    if (failFlag != PASS)  {
       cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
    }

    fastestDrv = slowestDrv = vCmprSkew[0]; // init with first value
    fastestPin = slowestPin = 0;

    // get measured value and put into caldata
    for (itr = vCmprSkew.begin(), cal_itr = Cal.data[tg].begin(), channelNum = 0; 
        itr != vCmprSkew.end(); itr++, channelNum++, cal_itr++) {

        channelNum = channelNum % 96;

        if (cal_type == CAL_DH){
            (*cal_itr).DH_meas = *itr;  // store in Calibrate object	    
		(*cal_itr).DH_comp = 
		    (*cal_itr).DH_meas - (Channel_delay[channelNum] * 1.0e-12) - tdr;  // DPIN96 trace delays
		//        cout << "Ch:" << channelNum 	    
		//<< " Dpin96 delay = " << (Channel_delay[channelNum] * 1e-3) + (tdr * 1e9)
		//<< " " << (*cal_itr).DH_comp * 1e9 
		//<< " nS" << endl;
        } else {
            (*cal_itr).DL_meas = *itr;  // store in Calibrate object
            (*cal_itr).DL_comp = 
                (*cal_itr).DL_meas - (Channel_delay[channelNum] * 1.0e-12) - tdr;  // DPIN96 trace delays
	    //        cout << "Ch:" << channelNum 	    
             //<< " Dpin96 delay = " << Channel_delay[channelNum] * 1e-3 + (tdr * 1e9)
             //<< " " << (*cal_itr).DL_comp * 1e9 
             //<< " nS" << endl;
        }
       
        if (*itr >= slowestDrv) { 
            slowestDrv = *itr;
            slowestPin = channelNum;
        }
        if (*itr <= fastestDrv) { 
            fastestDrv = *itr;
            fastestPin = channelNum;
        }
    }
    cout << "Fastest (ref)DRV Pin = "
        << dec << fastestPin << " "
        << fastestDrv * 1.0e9 << " nS" 
        << endl;
    cout << "Slowest (ref)Cmp Pin = "
        << dec << slowestPin << " "
        << slowestDrv * 1.0e9 << " nS" 
        << endl;
    cout << "DL Pin Spread = "
        << abs(fastestDrv - slowestDrv) * 1.0e9 << " nS"
        << endl;

    // store in cal object
    if (cal_type == CAL_DH){
        Cal.fastest_DH[tg] = fastestDrv;
        Cal.slowest_DH[tg] = slowestDrv;
    } else {
        Cal.fastest_DL[tg] = fastestDrv;
        Cal.slowest_DL[tg] = slowestDrv;
    }

	return;
} // end drv_cal()


/****************
//
// sweep cmpr/drvr and report time 
//
****************/
searchResult searchTime(
    CSCWaveformTableInterface* _Wft, 
    CSCWaveformCharacterInterface* _Wfc,
    const string& patName, 
    const int eventNum,
    const double* start, // start on linear, fail on binary
    double* end,   // end on linear, pass on binary - also contains the final value for the Stbedge
    double stepSize, // stepsize or resolution
    CSCControlFlags* pStatus,
    CSCSearchMethod searchMethod 
    )
{
    double period = _Wft->getPeriod();
    double stbEdge,tPass,tFail;
    searchResult sResult = NO_EDGE_FOUND;
    CSCControlFlags startStatus;
       
    // test start
    _Wfc->setTime(eventNum,*start);

//	cscTester->Seq()->setStartAddress(patName);
//	cscExec->Test()->func();

	cscUtil->wait(1.0e-3);  // 1mS
	cscTester->Seq()->start(patName);
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    startStatus = cscTester->Seq()->getFailStatus();
    cout.precision(4);
    cout.setf(ios::showpoint);
    cout.width(6);

	switch(searchMethod) 
    {
	    case LINEAR:
        // sweep cmpr from Fail to Pass; if pass break else go to end of period; 
        // new --- from start to end
        //if stepsize is negative it will substract
        for (stbEdge = *start; fabs(stbEdge - *end) >= fabs(stepSize); stbEdge += stepSize) {
            // set edge time
            _Wfc->setTime(eventNum,stbEdge);
			cscUtil->wait(2.0e-3);  // 1mS
//            usleep(1000);
            // start pattern
	        cscTester->Seq()->start(patName);
	        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
                // get pass/fail status and test -if state change then stop
            if ((*pStatus = cscTester->Seq()->getFailStatus()) != startStatus){
                sResult = EDGE_FOUND;
                break; // stop
            }
        }
	    break;
		case BINARY:	
            // test end and make sure it isn't the same state as start
            _Wfc->setTime(eventNum,*end);
			cscUtil->wait(2.0e-3);  // 1mS
 //           usleep(1000);

//	cscTester->Seq()->setStartAddress(patName);
//	cscExec->Test()->func();

	        cscTester->Seq()->start(patName);
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
            *pStatus = cscTester->Seq()->getFailStatus();
            if ((*pStatus = cscTester->Seq()->getFailStatus()) == startStatus){ // if the same
                cout << "Binary search failed: All ";
                startStatus == PASS ? cout << "PASS->" : cout << "FAIL->";
                cout << *start * 1e9 << " nS" << ":" << *end * 1e9 << " nS" << endl;
                cout.flush();
                sResult = NO_EDGE_FOUND;
                if (startStatus != PASS)  {
                   cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
                }
                return (sResult);  // default is NO_EDGE_FOUND
                break; //stop
            }
            tPass = *end;   // known pass
            tFail = *start; // known fail
            while ((fabs(tPass - tFail)) > stepSize) {
                stbEdge = (tPass + tFail)/2.0;
                // set stb time
                _Wfc->setTime(eventNum,stbEdge);
                // start pattern
	            cscTester->Seq()->start(patName);
	            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
                if ((*pStatus = cscTester->Seq()->getFailStatus()) == PASS){
                    tPass = stbEdge;
                }else{
                    tFail = stbEdge;
                }
            //    cout << "STBEDGE = " << stbEdge * 1.0e9 << " NS" << endl;
                sResult = EDGE_FOUND;
            }
        break;
        default:
        break;
    }
    *end = stbEdge; // pass back timevalue in "end" param
    return (sResult);  // default is NO_EDGE_FOUND
}


void Calibrate::data_init(const string& sigGroup)
{
    vector<string>::const_iterator itr;
    vector<string> sigNames;
    CalData default_data[Num_TGS];
    int pin;
    int tg;
    vector<string> sigResourceName;
    unsigned long rdata;
    unsigned int  major_rev;
    unsigned long int module;
    unsigned long int slot;
    const unsigned long int siteNum = 0;
    // int correction and measured values
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
    cscTester->SignalMap()->Signal(sigGroup)->getResourceNames(siteNum, sigResourceName);
    module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
    slot = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    cscDirect->read  (module, slot, 0x0004, rdata);
    major_rev = (rdata >> 16) & 0xff;
    // build array of channels to be cal'd
	for (itr = sigNames.begin(); itr != sigNames.end(); itr++) {
        for (tg = TG1; tg < Num_TGS; tg++){
            default_data[tg].DH = 0.0; default_data[tg].DL = 0.0;
            default_data[tg].CH = 0.0; default_data[tg].CL = 0.0;
     
            fastest_DH[tg] = 0.0; slowest_DH[tg] = 0.0;
            fastest_DL[tg] = 0.0; slowest_DL[tg] = 0.0;
            fastest_CH[tg] = 0.0; slowest_CH[tg] = 0.0;
            fastest_CL[tg] = 0.0; slowest_CL[tg] = 0.0;
     
            // comp drv edge for first cmp cal
            switch (tg) {
            case TG1:
                default_data[tg].DH_comp = 50.0e-9;
                default_data[tg].DL_comp = 50.0e-9; 
                default_data[tg].CH_meas = 50.0e-9;
                default_data[tg].CL_meas = 50.0e-9; 
                break;
            case TG2:
                default_data[tg].DH_comp = 50.0e-9;
                default_data[tg].DL_comp = 50.0e-9; 
                default_data[tg].CH_meas = 50.0e-9;
                default_data[tg].CL_meas = 50.0e-9; 
                break;
            case TG3: 
                default_data[tg].DH_comp = 50.0e-9;
                default_data[tg].DL_comp = 50.0e-9; 
                default_data[tg].CH_meas = 50.0e-9;
                default_data[tg].CL_meas = 50.0e-9; 
                break;
            case TG4:
                default_data[tg].DH_comp = 50.0e-9;
                default_data[tg].DL_comp = 50.0e-9; 
                default_data[tg].CH_meas = 50.0e-9;
                default_data[tg].CL_meas = 50.0e-9; 
                break;
            default: 
                cout << " tg error in data_init !!!!!" << endl;
                break;
            }

            data[tg].push_back(default_data[tg]);
        } // tg
	if ( major_rev == 3 ){//DD1096-16
	    DHLpulse_offset.push_back(0.0);
	}else if ( major_rev > 3 ){//DD1096-32	    
	    DHLpulse_offset.push_back(0.500e-9);
	}
        brd2brd_offset.push_back(0.0);
    }// sigs
    
    // isAccal3();
    accal3 = 1; // force yes

    return;
}




// Read cal data from cal RAM and load and load into Calibrate
/*
void Calibrate::caldata_load(const string& sigGroup){
{
    unsigned long currentPage;
    unsigned long module;
    unsigned long slot;
    unsigned long channel;
    unsigned long drive, expect;
    unsigned long siteNum = 0;
    unsigned long ram_addr, ram_offset;
    unsigned long ram_index;
    unsigned long pe_id_value;
    unsigned long pe0_id_value;
    unsigned long ram_value[4];
    unsigned long block, tg, board;
    string pe_id_str;

    vector<unsigned long int> channelNum;
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

	for (sigItr=sigNames.begin(); sigItr != sigNames.end(); sigItr++) {
        cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(0, sigResourceName);
        module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
	    slot = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();

        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNum);
        // save current page
	    cscDirect->read  (module, slot, 0x10, currentPage); 	

        ram_value[0] = drive; //block 0
        ram_value[1] = expect;
        ram_value[2] = drive;
        ram_value[3] = expect;
            
        // page register for OMNI 
        if (channelNum[0] < 48)
	        cscDirect->write (module, slot, 0x10, 0x0);      
        else
	        cscDirect->write (module, slot, 0x10, 0x1);      

        // read BI_DPIN96_ID
	    cscDirect->read  (module, slot, 0x0190, board); 	
        // write channel reg 
	    cscDirect->write (module, slot,0x800004,(board * 96) + channelNum[0]);
//        cout << "Channel = " << dec << (board * 96) + channelNum[0] << endl;

        ram_addr = CalRam; // 0xC01800
        for (ram_offset = 0, tg = 0; tg < Num_TGS; tg++){ //all 4 tgs
            for (block = 0; block < 4; block++){ // drv 1/0 cmp 1/0
                for (ram_index = 0; ram_index < 32; ram_index++){ 
                    // write TG_CAL_RAM
	                // cscDirect->write (module, slot, 0xC01800, value);
//                    cout << "CalRam Addr = 0x" << hex << ram_addr
                    //<< " CalRam Offset = 0x" << hex << ram_offset
                    //<< " Value = 0x" << hex << ram_value[block]
                    //<< endl;
	                cscDirect->write (module, slot, ram_addr, ram_value[block]);
                    ram_addr = CalRam + ((++ram_offset) << 2); 
                    // restore page
                 }
            }
        } 
	cscDirect->write (module, slot, 0x10, currentPage);
    }
}
*/
// This should replace function calc_caldata
void Calibrate::create_caldata()
{

    vector <CalData>:: iterator cal_itr;
         
    return;
}
// put it here

void Calibrate::pulseCal()
{
    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
    CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<unsigned long int> channelNums;
    vector<string>::const_iterator sigItr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    
    unsigned long int siteNum = 0; 
    unsigned long int board; 
    unsigned long int module, slotNum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdge; // 
    double periodValue;
    double slewRate;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    double init_drv_offset = -0.4e-9;
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double cmp_time;
    double voltage=0.0;
    double max_voltage;
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);
                          //    gain        target
    double static pw_target_v[9] = {
    1.910,1.910,1.910,1.910,1.910,1.910,1.910,1.910,1.910};


    // GET TARGETS from EEPROM <<<<<<<<<<<<<<<

    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution
    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> Duty cycle calibration "
        << endl;
    cout.flush();
       
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();

    setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.25,0.25);

    //  get slot
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
    cscTester->SignalMap()->Signal(sigGroup)->getResourceNames(siteNum, sigResourceName);
    slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();

        
    drv_offset = init_drv_offset;
	for (sigItr= sigNames.begin(), cal_itr = data[TG2].begin(), cal_itr2 = data[TG3].begin(), pin = 0; 
	    sigItr != sigNames.end(); 
        sigItr++, cal_itr++, cal_itr2++, pin++) {

        _Wfc = _Wft->Signal(*sigItr)->Wfc(edgeChar);
    
        drv_time = (*cal_itr).DH_comp - 25.0e-9;
        drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;
    
        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

    }

    getBrdNum(module, slotNum, board);
    cout << "Target = " << pw_target_v[board] << " V" << endl;

    // do dummy reads
    for (i=0; i<2; i++){
	   // cscTester->Seq()->start(patName);
       runPatt(patName); //sync burst
	   cscUtil->wait(100.0e-3); 
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
    //   cout << "HP Meter read["
    //        << i << "]x: " << voltage << endl;
    //   cout.flush();
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

	// cscTester->Seq()->start(patName);
    runPatt(patName); //sync burst
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << endl;
    cout.flush();


    for (search_mult = 1; pw_target_v[board] - voltage >= 0.0005; search_mult++){
        if ((pw_target_v[board] - voltage) > 0.010) 
            drv_step = 5 * VernRes;
//            drv_step = 8 * VernRes;
        else
            drv_step = VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItr= sigNames.begin(), 
            cal_itr = data[TG2].begin(), cal_itr2 = data[TG3].begin(), pin = 0; 
	        sigItr != sigNames.end(); 
            sigItr++, cal_itr++, cal_itr2++, pin++) {

            // Need to make this signal based
            cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
            cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNums);
            slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItr)->Wfc(edgeChar);


            drv_time = (*cal_itr).DH_comp - 25.0e-9;
            drv_time2 = (*cal_itr2).DL_comp + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

        } // end of sigItr

        cout << "Driver Step = " << drv_step * 1e9 << "nS" << endl;
        cout << "Driver Offset = " << drv_offset * 1e9 << "nS" << endl;

        for (i=0; i<2; i++){
	        // cscTester->Seq()->start(patName);
            runPatt(patName); //sync burst
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }

	    //cscTester->Seq()->start(patName);
        runPatt(patName); //sync burst
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;
    }
    // store it for all pins in that board
	for (sigItr= sigNames.begin(), itr = DHLpulse_offset.begin(); sigItr != sigNames.end(); 
        sigItr++, itr++){
        (*itr) = drv_offset;
    }
cout << "Next Slot" << endl; // cout log
cout.flush();
// gets (TmpBuffer); // wait for key


    logMsg << "Pulse calibration = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

	return;

} // end 


void Calibrate::slotCal()
{
    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
    CSCControlFlags status;
    CSCControlFlags lastResult;

    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<unsigned long int> channelNums;
    vector<string>::const_iterator sigItr;
    vector<double>::iterator itr;
    vector<double>::iterator itr2;
    vector<CalData>::iterator cal_itr;
    vector<CalData>::iterator cal_itr2;
    vector<double>::iterator cal_itr3; // pw offset
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    string s1;
    
    unsigned long int siteNum = 0; 
    unsigned long int board; 
    unsigned long int module, slotNum; 
    
    searchResult sResult;
    
    CSCControlFlags failFlag = PASS;
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double stbEdge; 
    double periodValue;
    double slewRate;
    int channelNum;
    int pin, i;
    int sw, search_mult;
    double drv_step;
    double drv_offset = 0.0;
    double drv_time;
    double drv_time2;
    double finalDrvOffset;
    double targetVoltage;
    double cmp_time;
    double voltage=0.0;
    double max_voltage;
    double target_v;
    static ePort portSel = port0;
    static CSCHP34401AMeter HP_Meter(portSel);
                          //    gain        target
//    double static brd_target_v[9] = {
    //3.300,3.300,3.300,3.300,3.300,3.300,3.300,3.300,3.300};
    //D40
    double static brd_target_v[9] = {
    2.600,2.600,2.600,2.600,2.600,2.600,2.600,2.600,2.600};
    
    // to put the composite so the ph. det. has 
    // a wide enough pulse for target
    double init_drv_offset;


    // GET TARGETS from EEPROM <<<<<<<<<<<<<<<

    // set cout format
    cout.precision(6);
    cout.setf(ios::showpoint);
    cout.width(8);

	HP_Meter.setVoltRes(.000001);        // set voltage resolution
    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> Slot calibration "
        << endl;

    cout << "Slot Cal. for "<< sigGroup << endl;
    cout.flush();
       
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    cscTester->DCLevels()->Signal("all_pins")->setForcePattern();

    setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.25,0.25);

    //  get slot
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
    cscTester->SignalMap()->Signal(sigGroup)->getResourceNames(siteNum, sigResourceName);
    slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();

        
    switch (accal3Type) {
        case AccalLDBD::Native:
            init_drv_offset = 30e-9;
            targetVoltage = 3.0;
        break;
        case AccalLDBD::FT:
            init_drv_offset = 30e-9;
            targetVoltage = 2.1;
        break;
        case AccalLDBD::Probe:
            init_drv_offset = 30e-9;
            targetVoltage = 2.6;
        break;
        case AccalLDBD::D40:
            init_drv_offset = 30e-9;
            targetVoltage = 2.6;
        break;
        default:
        break;
    }
        
    drv_offset = init_drv_offset;
	for (sigItr= sigNames.begin(),
        cal_itr = data[TG2].begin(),cal_itr2 = data[TG3].begin(),cal_itr3 = DHLpulse_offset.begin(),
        pin = 0; 
	    sigItr != sigNames.end(); 
        sigItr++, cal_itr++, cal_itr2++, cal_itr3++, pin++) {

        _Wfc = _Wft->Signal(*sigItr)->Wfc(edgeChar);
    
        drv_time = (*cal_itr).DH_comp - 25.0e-9 + drv_offset;
        drv_time2 = (*cal_itr2).DL_comp + (*cal_itr3) + 25.0e-9 + drv_offset;
    
        _Wfc->setTime(0, drv_time); 
        _Wfc->setTime(1, drv_time2); 

    }

// SLOTCAL
    // do dummy reads
    for (i=0; i<2; i++){
	//   cscTester->Seq()->start(patName);
       runPatt(patName); //sync burst

	   cscUtil->wait(100.0e-3); 
	   HP_Meter.readMeter(voltage);                 // read back meter value	
	   cscUtil->wait(10.0e-3); 
    //   cout << "HP Meter read["
    //        << i << "]x: " << voltage << endl;
    //   cout.flush();
       while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    }

	//cscTester->Seq()->start(patName);
    runPatt(patName); //sync burst
	cscUtil->wait(100.0e-3); 
	HP_Meter.readMeter(voltage);                 // read back meter value	
	cscUtil->wait(10.0e-3); 
    while (cscTester->Seq()->getRunStatus() == BUSY); // wait
    cout << "HP Meter read: " << voltage << endl;
    cout.flush();

    // This is a work around for the DIBU trigger 
    // When it shifts by 10ns D40 only numbers
    getBrdNum(module, slotNum, board);
    if (voltage > 3.1)
        target_v = brd_target_v[board] + 0.806;
    else
        target_v = brd_target_v[board];
        
    cout << "Target = " << target_v << " V" << endl;

    for (search_mult = 1; voltage - target_v >= 0.0005; search_mult++){
        if ((voltage - target_v) > 0.020) 
            drv_step = 10 * VernRes;
        else if ((voltage - target_v) > 0.010) 
            drv_step = 3 * VernRes;
        else
            drv_step = VernRes;

        drv_offset = drv_offset + drv_step;

	    for (sigItr= sigNames.begin(),
            cal_itr = data[TG2].begin(),cal_itr2 = data[TG3].begin(),cal_itr3 = DHLpulse_offset.begin(),
            pin = 0; 
	        sigItr != sigNames.end(); 
            sigItr++, cal_itr++, cal_itr2++, cal_itr3++, pin++) {

            // Need to make this signal based
            cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
            cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNums);
            slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    
            _Wfc = _Wft->Signal(*sigItr)->Wfc(edgeChar);


            drv_time = (*cal_itr).DH_comp - 25.0e-9 + drv_offset;
            drv_time2 = (*cal_itr2).DL_comp + (*cal_itr3) + 25.0e-9 + drv_offset;

            _Wfc->setTime(0, drv_time); 
            _Wfc->setTime(1, drv_time2); 

        } // end of sigItr

        cout << "Driver Step = " << drv_step * 1e9 << "nS" << endl;
        cout << "Driver Offset = " << drv_offset * 1e9 << "nS" << endl;

        for (i=0; i<2; i++){
	        //cscTester->Seq()->start(patName);
            runPatt(patName); //sync burst
	        cscUtil->wait(100.0e-3); 
	        HP_Meter.readMeter(voltage);                 // read back meter value	
	        cscUtil->wait(10.0e-3); 
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        }

	    // cscTester->Seq()->start(patName);
        runPatt(patName); //sync burst
	    cscUtil->wait(100.0e-3); 
	    HP_Meter.readMeter(voltage);                 // read back meter value	
	    cscUtil->wait(10.0e-3); 
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
        cout << "HP Meter read: " << voltage << endl;
    }
    cout << "Target found" << endl; // cout log
    finalDrvOffset = drv_offset - init_drv_offset;
    cout << "Final Driver Offset = " << finalDrvOffset * 1e9 << "nS" << endl;
    // D40 specific for now
    if (finalDrvOffset > 4.0e-9){
        cout << "Final Driver Offset = " << finalDrvOffset * 1e9 << "nS" 
             << " Too large *** FAIL **" << endl;
        failFlag = FAIL;
        finalDrvOffset = 0.0;
    }
    cout.flush();

    // store it for all pins in that board
	for (sigItr= sigNames.begin(), itr = brd2brd_offset.begin(); sigItr != sigNames.end(); 
        sigItr++, itr++){
        (*itr) = finalDrvOffset;
    }

    logMsg << "Slot calibration = " << voltage << " V"<< endl;
    cout << logMsg.str(); // cout log
    cout.flush();

    cout << "\tSummary: test: ";
    failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
    cout << failMsg.str();

	return;

} // end 

void Calibrate::runPatt(const string& patName)
{
        ldbd.refClkSync(AccalLDBD::SW_ON);
	    cscTester->Seq()->start(patName);
}

void getTimingOffsets ( const std::string& signalName,
			double&            hiz_offset,
			double&            drv_offset,
			double&            cmp_offset )
{
    vector<string> sigResourceName;
    vector<unsigned long int> channelNum;

    cscTester->SignalMap()->Signal(signalName)->getResourceNames(0, sigResourceName);
    cscTester->SignalMap()->Signal(signalName)->getChannelNumbers(0, sigResourceName[0], channelNum);

    unsigned long int pe_id_value;   // PATE DIE_ID
    read_pe_id(sigResourceName[0], channelNum[0], pe_id_value);

    switch (pe_id_value){

    case 0x647:	 //v1
    case 0x463:	
	hiz_offset = -32e-9; // offset from 50e-9
	drv_offset = -30e-9; // offset from 50e-9
	cmp_offset = 10e-9; // offset from 50e-9
	break;

    case 0x661:	// v2 rc1
	hiz_offset = -32e-9; // offset from 50e-9
	drv_offset = -30e-9; // offset from 50e-9
	cmp_offset = -5e-9; // offset from 50e-9
	break;

    case 0x663:	 // v2
    case 0x443:	
	hiz_offset = -32e-9; // offset from 50e-9
	drv_offset = -30e-9; // offset from 50e-9
	cmp_offset = -10e-9; // offset from 50e-9
	break;

    default:
	if (pe_id_value < 0x660){
	    hiz_offset = -32e-9; // offset from 50e-9
	    drv_offset = -30e-9; // offset from 50e-9
	    cmp_offset = 10e-9; // offset from 50e-9
	} else { // same as 0x663
	    hiz_offset = -32e-9; // offset from 50e-9
	    drv_offset = -30e-9; // offset from 50e-9
	    cmp_offset = -10e-9; // offset from 50e-9
	}
	break;
    }

}

void calc_caldata(const string& sigGroup, Calibrate &Cal)
{
    vector<double>::iterator p_itr;
    vector<double>::iterator brd_itr;
    vector<CalData>::iterator cal_itr1;
    vector<CalData>::iterator cal_itr2;
    vector<CalData>::iterator cal_itr3;
    vector<CalData>::iterator cal_itr4;
    vector<string> sigNames;
    vector<string>::const_iterator sigItr;

    
	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
// For each board creat cal file
	for (sigItr = sigNames.begin(),
        cal_itr1 = Cal.data[TG1].begin(), cal_itr2 = Cal.data[TG2].begin(), 
        cal_itr3 = Cal.data[TG3].begin(), cal_itr4 = Cal.data[TG4].begin(), 
        p_itr = Cal.DHLpulse_offset.begin(), brd_itr = Cal.brd2brd_offset.begin();
	    sigItr != sigNames.end(); 
        sigItr++,cal_itr1++,cal_itr2++,cal_itr3++,cal_itr4++, p_itr, brd_itr){

	double            hiz_offset;
	double            drv_offset;
	double            cmp_offset;

	getTimingOffsets ( *sigItr, hiz_offset,
			   drv_offset, cmp_offset );


        (*cal_itr1).DHIZ =(*cal_itr1).DH_comp+(*brd_itr) + hiz_offset;
        (*cal_itr2).DHIZ =(*cal_itr2).DH_comp+(*brd_itr) + hiz_offset;
        (*cal_itr3).DHIZ =(*cal_itr3).DH_comp+(*brd_itr) + hiz_offset;
        (*cal_itr4).DHIZ =(*cal_itr4).DH_comp+(*brd_itr) + hiz_offset;

        (*cal_itr1).DHIZ = (*cal_itr2).DHIZ; // UNTIL EACH TG IS CALIBRATED
        (*cal_itr4).DHIZ = (*cal_itr2).DHIZ; // UNTIL EACH TG IS CALIBRATED

        (*cal_itr1).DH =  (*cal_itr1).DH_comp+(*brd_itr) + drv_offset;
        (*cal_itr2).DH =  (*cal_itr2).DH_comp+(*brd_itr) + drv_offset;
        (*cal_itr3).DH =  (*cal_itr3).DH_comp+(*brd_itr) + drv_offset;
        (*cal_itr4).DH =  (*cal_itr4).DH_comp+(*brd_itr) + drv_offset;

        (*cal_itr1).DH = (*cal_itr2).DH; // UNTIL EACH TG IS CALIBRATED
        (*cal_itr4).DH = (*cal_itr2).DH; // UNTIL EACH TG IS CALIBRATED

        (*cal_itr1).DL =  (*cal_itr1).DL_comp+(*p_itr)+(*brd_itr) + drv_offset;
        (*cal_itr2).DL =  (*cal_itr2).DL_comp+(*p_itr)+(*brd_itr) + drv_offset;
        (*cal_itr3).DL =  (*cal_itr3).DL_comp+(*p_itr)+(*brd_itr) + drv_offset;
        (*cal_itr4).DL =  (*cal_itr4).DL_comp+(*p_itr)+(*brd_itr) + drv_offset;

        (*cal_itr1).DL = (*cal_itr2).DL; // UNTIL EACH TG IS CALIBRATED
        (*cal_itr4).DL = (*cal_itr2).DL; // UNTIL EACH TG IS CALIBRATED

        (*cal_itr1).DHL =  ((*cal_itr1).DH + (*cal_itr1).DL ) / 2; // NEW  FORMAT
        (*cal_itr2).DHL =  ((*cal_itr2).DH + (*cal_itr2).DL ) / 2; // NEW  FORMAT
        (*cal_itr3).DHL =  ((*cal_itr3).DH + (*cal_itr3).DL ) / 2; // NEW  FORMAT
        (*cal_itr4).DHL =  ((*cal_itr4).DH + (*cal_itr4).DL ) / 2; // NEW  FORMAT

        (*cal_itr1).DHL = (*cal_itr2).DHL; // UNTIL EACH TG IS CALIBRATED
        (*cal_itr4).DHL = (*cal_itr2).DHL; // UNTIL EACH TG IS CALIBRATED

        (*cal_itr1).CH =  (*cal_itr1).CH_meas+(*brd_itr) + cmp_offset;
        (*cal_itr2).CH =  (*cal_itr2).CH_meas+(*brd_itr) + cmp_offset;
        (*cal_itr3).CH =  (*cal_itr3).CH_meas+(*brd_itr) + cmp_offset;
        (*cal_itr4).CH =  (*cal_itr4).CH_meas+(*brd_itr) + cmp_offset;

	(*cal_itr1).CH =  (*cal_itr4).CH; // UNTIL EACH TG IS CALIBRATED
	(*cal_itr2).CH =  (*cal_itr4).CH; // UNTIL EACH TG IS CALIBRATED
	(*cal_itr3).CH =  (*cal_itr4).CH; // UNTIL EACH TG IS CALIBRATED
	

        (*cal_itr1).CL =  (*cal_itr1).CL_meas+(*p_itr)+(*brd_itr) + cmp_offset;
        (*cal_itr2).CL =  (*cal_itr2).CL_meas+(*p_itr)+(*brd_itr) + cmp_offset;
        (*cal_itr3).CL =  (*cal_itr3).CL_meas+(*p_itr)+(*brd_itr) + cmp_offset;
        (*cal_itr4).CL =  (*cal_itr4).CL_meas+(*p_itr)+(*brd_itr) + cmp_offset;
	
	(*cal_itr1).CL =  (*cal_itr4).CL; // UNTIL EACH TG IS CALIBRATED
	(*cal_itr2).CL =  (*cal_itr4).CL; // UNTIL EACH TG IS CALIBRATED
	(*cal_itr3).CL =  (*cal_itr4).CL; // UNTIL EACH TG IS CALIBRATED

	(*cal_itr1).StrbZ =  (*cal_itr1).CL;  // NEW FORMAT
        (*cal_itr2).StrbZ =  (*cal_itr2).CL;  // NEW FORMAT
        (*cal_itr3).StrbZ =  (*cal_itr3).CL;  // NEW FORMAT
        (*cal_itr4).StrbZ =  (*cal_itr4).CL;  // NEW FORMAT

        (*cal_itr1).StrbHZ =  (*cal_itr1).CH; // NEW FORMAT
        (*cal_itr2).StrbHZ =  (*cal_itr2).CH; // NEW FORMAT
        (*cal_itr3).StrbHZ =  (*cal_itr3).CH; // NEW FORMAT
        (*cal_itr4).StrbHZ =  (*cal_itr4).CH; // NEW FORMAT

        (*cal_itr1).StrbV =  (*cal_itr1).CL; // NEW FORMAT
        (*cal_itr2).StrbV =  (*cal_itr2).CL; // NEW FORMAT
        (*cal_itr3).StrbV =  (*cal_itr3).CL; // NEW FORMAT
        (*cal_itr4).StrbV =  (*cal_itr4).CL; // NEW FORMAT

        (*cal_itr1).StrbHV =  (*cal_itr1).CH; // NEW FORMAT
        (*cal_itr2).StrbHV =  (*cal_itr2).CH; // NEW FORMAT
        (*cal_itr3).StrbHV =  (*cal_itr3).CH; // NEW FORMAT
        (*cal_itr4).StrbHV =  (*cal_itr4).CH; // NEW FORMAT

        (*cal_itr1).StrbLZ =  (*cal_itr1).CL;  // NEW FORMAT
        (*cal_itr2).StrbLZ =  (*cal_itr2).CL;  // NEW FORMAT
        (*cal_itr3).StrbLZ =  (*cal_itr3).CL;  // NEW FORMAT
        (*cal_itr4).StrbLZ =  (*cal_itr4).CL;  // NEW FORMAT

        (*cal_itr1).StrbLV =  (*cal_itr1).CL;  // NEW FORMAT
        (*cal_itr2).StrbLV =  (*cal_itr2).CL;  // NEW FORMAT
        (*cal_itr3).StrbLV =  (*cal_itr3).CL;  // NEW FORMAT
        (*cal_itr4).StrbLV =  (*cal_itr4).CL;  // NEW FORMAT

        (*cal_itr1).OPENW =  (*cal_itr1).CH; // NEW FORMAT
        (*cal_itr2).OPENW =  (*cal_itr2).CH; // NEW FORMAT
        (*cal_itr3).OPENW =  (*cal_itr3).CH; // NEW FORMAT
        (*cal_itr4).OPENW =  (*cal_itr4).CH; // NEW FORMAT

    }
}

/********************/
/*** RunPattern() ***/
/********************/

void RunPattern(const string& patName, const string& SigGroup) {
	
CSCWaveformTableInterface* myWft = cscTester->Timing("grossFuncTiming")->Wft("wftStbPass");
CSCControlFlags status;
CSCControlFlags lastResult;

vector<string> sigNamesOdds;
vector<string> sigNamesEvens;
vector<string> sigResourceName;
vector<string>::const_iterator sigItrOdds;
vector<string>::const_iterator sigItrEvens;


vector<unsigned long int> channelNumOdds;
vector<unsigned long int> channelNumEvens;

const unsigned long int siteNum = 0; 
const string& resName = "Dpin96_0";

double drvEdgeSave;
double stbEdgeSave;
double stbEdge;

int firstTime = 1;
	
	// get all members in 'SigGroup'
	cscTester->SignalMap()->Signal("all_odds")->getMemberNames(sigNamesOdds);
	cscTester->SignalMap()->Signal("all_evens")->getMemberNames(sigNamesEvens);
	
	// for this code segment, it is required that the "sigNames" Signal Group contain no member
	// Signal Groups... therefore the vector array 'channelNum' will have a single element
	
    cscTester->DCLevels()->Signal("all_odds")->disableComparator();

	// find pass / fail transition points for every channel
	for (sigItrOdds = sigNamesOdds.begin(), sigItrEvens = sigNamesEvens.begin();
	     sigItrOdds != sigNamesOdds.end(); sigItrOdds++, sigItrEvens++) {
        // get channel number for printout
        // first get resource name
        cscTester->SignalMap()->Signal(*sigItrOdds)->getResourceNames(siteNum, sigResourceName);
		cscTester->SignalMap()->Signal(*sigItrOdds)->getChannelNumbers(siteNum, sigResourceName[0], channelNumOdds);
		cscTester->SignalMap()->Signal(*sigItrEvens)->getChannelNumbers(siteNum, sigResourceName[0], channelNumEvens);
		// get drv and stb value 	
		drvEdgeSave = myWft->Signal(*sigItrEvens)->Wfc('0')->getTime(0);
		stbEdgeSave = myWft->Signal(*sigItrOdds)->Wfc('L')->getTime(0);	
		// for (stbEdge = 0.0e-9; stbEdge <= 50.0e-9; stbEdge += 1.0e-9) 
        cscTester->DCLevels()->Signal(*sigItrOdds)->enableComparator();
		for (stbEdge = 0.0; stbEdge <= userPeriodVal; stbEdge += 1.0e-9) {
			myWft->Signal(*sigItrOdds)->Wfc('L')->setTime(0, stbEdge);
			cscTester->Seq()->start(patName);
			while (cscTester->Seq()->getRunStatus() == BUSY);
			status = cscTester->Seq()->getFailStatus();
			// print out first point tested and assign lastResult
			if (firstTime == 1) {
				printf("\n\tChannel: %2d\tdrvEdge = %3.0fns", channelNumEvens[0], drvEdgeSave * 1.0e9);
				printf("\t\tChannel: %2d\tstbEdge = %3.0fns : ", channelNumOdds[0], stbEdge * 1.0e9);
				status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
                                if (status != PASS)  {
                                   cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
                                }
				lastResult = status;
				firstTime = 0;
			}
			if (status != lastResult) {
				printf("\tstbEdge = %3.0fns : ", stbEdge * 1.0e9);
				status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
                                if (status != PASS)  {
                                   cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
                                }
				lastResult = status;
                // gets (TmpBuffer);
			}
            // restore stbEdge value
            myWft->Signal(*sigItrOdds)->Wfc('L')->setTime(0, stbEdgeSave);	
		}
        firstTime = 1;
        cscTester->DCLevels()->Signal(*sigItrOdds)->disableComparator();
    }
    cscTester->DCLevels()->Signal("all_odds")->enableComparator();
	return;

} // end RunPattern()


/**********************/
/*** PeriodSearch() ***/
/**********************/

void PeriodSearch(const string& patName, const string& SigGroup) {
	
CSCWaveformTableInterface* myWft = cscTester->Timing("grossFuncTiming")->Wft("wftStbPass");
CSCControlFlags status;
CSCControlFlags lastResult;

double drvEdgeSave;
double stbEdgeSave;
double periodValueSave;
double periodValue;

int firstTime = 1;

	printf("\nPeriod Search\n");
	// get drv and stb value 	
	drvEdgeSave = myWft->Signal("all_evens")->Wfc('0')->getTime(0);
	stbEdgeSave = myWft->Signal("all_odds")->Wfc('L')->getTime(0);	
	periodValueSave = myWft->getPeriod();
	
	for (periodValue = 400.0e-9; periodValue > 10.0e-9; periodValue -= 1.0e-9) {
		myWft->setPeriod(periodValue);
		myWft->Signal("all_odds")->Wfc('L')->setTime(0, periodValue*0.75 + 30.0e-9);
		myWft->Signal("all_evens")->Wfc('0')->setTime(0, periodValue*0.25);
		cscTester->Seq()->start(patName);
		while (cscTester->Seq()->getRunStatus() == BUSY);
		status = cscTester->Seq()->getFailStatus();
		// print out first point tested and assign lastResult
		if (firstTime == 1) {
			printf("\nPeriod = %3.0fns ", periodValue * 1.0e9);
			status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
			lastResult = status;
			firstTime = 0;
                        if (status != PASS)  {
                           cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
                        }
		}
		if (status != lastResult) {
			printf("\nPeriod = %3.0fns ", periodValue * 1.0e9);
			status == PASS ? cout << "PASS\t" << endl : cout << "FAIL\t";
			lastResult = status;
                        if (status != PASS)  {
                           cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
                        }
		}
	}
	// restore values
	myWft->setPeriod(periodValueSave);
	myWft->Signal("all_odds")->Wfc('L')->setTime(0, stbEdgeSave);
	myWft->Signal("all_evens")->Wfc('0')->setTime(0, drvEdgeSave);

	return;

} // end PeriodSearch()


/*****************/
/*** sysChkMain ()/
******************/

void sysChkMain ()
{
    cout << "\t\t ********** SYSTEM CONFIDENCE CHECK ***********"
        << endl;
    ppmuTest("dpinLevels", "sigGroupA", "sigGroupB", VFIM);	
	ppmuTest("dpinLevels", "sigGroupB", "sigGroupA", VFIM);	
    // dcLevelsTest("dpinLevels", "all_pins");	
 	initialize();
//    rtdTest();
}




/*****************/
/*** GetCmd () ***/
/*****************/

void GetCmd ()
{

	printf ("\n%s ", SYSTEM_TEST_PROMPT);	// command line prompt
    cout.flush();

	fgets (TmpBuffer, BUFSIZE, fpSystemTest);
        // Delete newlines, whitespace, etc., if any at the end
        // of the input string, and convert to lower case.
        for (unsigned int i=0; i<strlen(TmpBuffer); i++)  {
           TmpBuffer[i] = tolower(TmpBuffer[i]);
           if (TmpBuffer[i] == '\n')  {
              TmpBuffer[i] = '\0';   // NULL string terminator
              break;
           }
           if (TmpBuffer[i] == ' ')  {   // blank space
              TmpBuffer[i] = '\0';
              break;
           }
           if (TmpBuffer[i] == '\t')  {
              TmpBuffer[i] = '\0';
              break;
           }
        }

        printf("Received system test command:  %s\n", TmpBuffer);

	if (strcmp (TmpBuffer, "run") == 0) {
		ExecCmd = RUN;
	}
	else if (strcmp (TmpBuffer, "mcal") == 0) {
		if (mCal) {
			mCal = OFF;
			cmCal = "OFF";
		}
		else {
			mCal = ON;
			cmCal = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "dc") == 0) {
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
	else if (strcmp (TmpBuffer, "cont") == 0) {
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
    else if (strcmp (TmpBuffer, "verncal") == 0) {
		if (Verncal) {
			Verncal = OFF;
            cout << "verncal is OFF" << endl;
		}
		else {
			Verncal = ON;
            cout << "verncal is ON" << endl;
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "pat1") == 0) {
		if (Pattern1) {
			Pattern1 = OFF;
			cPattern1 = "OFF";
		}
		else {
			Pattern1 = ON;
			cPattern1 = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "pat2") == 0) {
		if (Pattern2) {
			Pattern2 = OFF;
			cPattern2 = "OFF";
		}
		else {
			Pattern2 = ON;
			cPattern2 = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "pat3") == 0) {
		if (Pattern3) {
			Pattern3 = OFF;
			cPattern3 = "OFF";
		}
		else {
			Pattern3 = ON;
			cPattern3 = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "pat4") == 0) {
		if (Pattern4) {
			Pattern4 = OFF;
			cPattern4 = "OFF";
		}
		else {
			Pattern4 = ON;
			cPattern4 = "ON";
		}
		ExecCmd = NOP;
	}
    else if (strcmp (TmpBuffer, "pat5") == 0) {
		if (Pattern4) {
			Pattern5 = OFF;
			cPattern5 = "OFF";
		}
		else {
			Pattern5 = ON;
			cPattern5 = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "pulsecal") == 0) {
		if (SearchTest) {
			SearchTest = OFF;
            cout << "pulsecal is OFF" << endl;
		}
		else {
			SearchTest = ON;
            cout << "pulsecal is ON" << endl;
		}
		ExecCmd = NOP;
	}	
	else if (strcmp (TmpBuffer, "cal") == 0) {
		if (Cal) {
			Cal = OFF;
            cout << "cal is OFF" << endl;
		}
		else {
			Cal = ON;
            cout << "cal is ON" << endl;

		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "loop") == 0) {
		if (Loop) {
			Loop = OFF;
            cout << "loop is OFF" << endl;
		}
		else {
			Loop = ON;
            cout << "loop is ON" << endl;
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "verify") == 0) {
		if (Sweep) {
			Sweep = OFF;
            cout << "verify is OFF" << endl;
		}
		else {
			Sweep = ON;
            cout << "verify is ON" << endl;
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "test") == 0) {
		if (SearchPeriod) {
			SearchPeriod = OFF;
			cSearchPeriod = "OFF";
		}
		else {
			SearchPeriod = ON;
			cSearchPeriod = "ON";
		}
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "guardband") == 0) {
		printf ("\nEnter Guardband Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		guardBand = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "samples") == 0) {
		printf ("\nEnter Sample Size: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		maxSamples = atoi (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setvih") == 0) {
		printf ("\nEnter Vih Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		userVihVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setvil") == 0) {
	        printf ("\nEnter Vil Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		userVilVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setperiod") == 0) {
		printf ("\nEnter Period Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		userPeriodVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setedge") == 0) {
	        printf ("\nEnter Edge Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		userEdgeVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "setstb") == 0) {
	        printf ("\nEnter Stb Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		userStbVal = atof (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "firstrun") == 0) {
		printf ("\nEnter firstrun Value [0 or 1]: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
		firstRun = atoi (TmpBuffer);
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "delay") == 0) {
	        printf ("\nEnter Delay Value: ");
                fgets (TmpBuffer, BUFSIZE, fpSystemTest);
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
    else if (strcmp (TmpBuffer, "patd") == 0) {
		patData();
		ExecCmd = NOP;
	}
    else if (strcmp (TmpBuffer, "setdps") == 0) {
		setDpsLoad();
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "sweeper") == 0) {
		printf("\nSweeper...\n");
		sweepPeriod();
		ExecCmd = NOP;
    }
	else if (strcmp (TmpBuffer, "sysck") == 0) {
		printf("\nSystem Confidence Check...\n");
        sysChkMain();
		ExecCmd = NOP;
	}
	else if (strcmp (TmpBuffer, "exit") == 0) {
		ExecCmd = QUIT;
	}
	else {
    }
/*
		ExecCmd = NOP;
		printf ("\nCommand List:                \
                        \n                      \
						\n  run					\
						\n  exit				\
						\n						\
						\n  Test Menu:			\
						\n						\
						\n    api  \t%s		    \
						\n    dc   \t%s		    \
						\n    ppmu \t%s		    \
                        \n    dps  \t%s         \
						\n    pat1 \t%s		    \
						\n    pat2 \t%s		    \
						\n    pat3 \t%s		    \
						\n    pat4 \t%s		    \
                        \n    pat5 \t%s		    \
						\n						\
						\n  Search Menu:		\
						\n						\
						\n    search\t%s		\
						\n    period\t%s		\
						\n    sweeper			\
						\n						\
						\n  DC Setup:			\
						\n						    \
						\n    setvih\t%4.3fV	    \
						\n    setvil\t%4.3fV	    \
						\n    guardband\t%4.3fV	    \
						\n    samples\t%d		    \
						\n 						    \
						\n  AC Setup:			    \
						\n						    \
						\n    setperiod\t%4.1fns	\
						\n    setedge\t%4.1fns	    \
						\n    setstb\t%4.1fns	    \
						\n 						    \
                        \n  Dps Setup:              \
                        \n 						    \
                        \n    setdps  				\
                        \n    \tchannel \t%s        \
                        \n    \tvforce  \t%5.3fV	\
						\n    \tilimithi\t%5.3fmA   \
						\n    \tilimitlo\t%5.3fmA	\
						\n    \tirange  \t%5.3fmA	\
                        \n    \tload    \t%s        \
						\n 						\
                        \n  Utilities:			\
						\n						\
						\n    firstrun\t\%d		\
						\n    delay\t%4.1fus	\
						\n    timer\t%s			\
						\n    scopetp			\
                        \n    patd			    \
                        \n    sysck 		    \
                        \n						\
						\n\n", 
						capiTest, cdcTest, cPPmuTest, cDpsTest, cPattern1, cPattern2, cPattern3, cPattern4, cPattern5, cSearchTest, cSearchPeriod, userVihVal, userVilVal,  
						guardBand, maxSamples,(userPeriodVal*1e9), (userEdgeVal*1e9), (userStbVal*1e9), 
                        cUserDpsChannel, userDpsVforce, (userDpsIlimitHi*1e3), (userDpsIlimitLo*1e3), 
                        (userDpsIrange*1e3), cDpsLoad, 
                        firstRun, (delay*1e6), cTimerMode);
*/
	return;

} // end of GetCmd()


/***********************/
/*** setTestPoint () ***/
/***********************/

void setTestPoint()
{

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
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
	case 1: testPoint = scopeTp1;
			break;
	case 2: testPoint = scopeTp2;
			break;
	default: printf("\nInvalid Selection\n");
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
			return;
	}
    
	cscDirect->read  (module[DPIN96_1], slot[DPIN96_1], 0x10, currentPage); 				// save current page
	cscDirect->write (module[DPIN96_1], slot[DPIN96_1], 0x10, 0x4);      				    // page register for Instr Ctrl 
	cscDirect->write (module[DPIN96_1], slot[DPIN96_1], testPoint, testPointSelection); 	// set test point 1 pg_busy
	cscDirect->write (module[DPIN96_1], slot[DPIN96_1], 0x10, currentPage); 				// restore page

	cscDirect->read  (module[DPIN96_1], slot[DPIN96_2], 0x10, currentPage); 				// save current page
	cscDirect->write (module[DPIN96_1], slot[DPIN96_2], 0x10, 0x4);      				    // page register for Instr Ctrl 
	cscDirect->write (module[DPIN96_1], slot[DPIN96_2], testPoint, testPointSelection); 	// set test point 1 pg_busy
	cscDirect->write (module[DPIN96_1], slot[DPIN96_2], 0x10, currentPage); 				// restore page
	ExecCmd = NOP;

} // end of setTestPoint()


/**********************/
/*** sweepPeriod () ***/
/**********************/

void sweepPeriod()
{

CSCTimingInterface* myTiming = cscTester->Timing("grossFuncTiming");
CSCWaveformTableInterface* myWft = myTiming->Wft("wftStbPass");
CSCWaveformCharacterInterface* myWfc_0 = myWft->Signal("dp1_ch0")->Wfc('0');
CSCWaveformCharacterInterface* myWfc_1 = myWft->Signal("dp1_ch0")->Wfc('1');
CSCWaveformCharacterInterface* myWfc_Z = myWft->Signal("dp1_ch0")->Wfc('Z');
    
	for (double period = 100.0e-9; period > 20.0e-9; period -= 1.0e-9) {
		printf("\nperiod value = %4.2fns", period*1e9);
		myWft->setPeriod(period);
		usleep(10000);
		funcTest();
	}

} // end of sweepPeriod()


/******************/
/*** patData () ***/
/******************/

void patData()
{
    
    //  print pattern names and labels
    vector<string> nameList, labelList;
    vector<string>::iterator iterPat, iterLabel;
    cscTester->PatternMemory()->getPatternNames(nameList);
    for (iterPat = nameList.begin(); iterPat != nameList.end(); ++iterPat)
    {
        cout << "Pattern " << *iterPat << endl;
        cout << "\tStarts at " << dec << cscTester->PatternMemory()->getStartVmemAddress(*iterPat) << endl;
        cout << "\tSize " << cscTester->PatternMemory()->getSize(*iterPat) << endl;
        cscTester->PatternMemory()->getLabels(*iterPat, labelList);
        for (iterLabel = labelList.begin(); iterLabel != labelList.end(); ++iterLabel)
        {
            cout << "\tLabel " << *iterLabel << endl;
        }
    }

#if 0
    //  show pattern at a range of addresses
    unsigned long long vmemAddress, addr;
    vector<unsigned long long> cycleCountList;
    vector<unsigned long long>::iterator iterCycle;
    for (vmemAddress = 0; vmemAddress < 11; ++vmemAddress)
    {
        cout << "#R# Address " << vmemAddress << " occupied by "
             << cscTester->PatternMemory()->getPatternNameAtAddress(vmemAddress) << endl;
        cscTester->PatternMemory()->getCycleCounts(0, vmemAddress, cycleCountList);
        for (iterCycle = cycleCountList.begin(); iterCycle != cycleCountList.end(); ++iterCycle)
        {
            cout << "#R# Cycle count of address " << vmemAddress << " is "
                 << *iterCycle << endl;
            addr = cscTester->PatternMemory()->getVmemAddressAtCycle(0, *iterCycle);
            if (addr == vmemAddress)
            {
                cout << "#R# Address of cycle count " << *iterCycle << " is "
                     << addr << endl;
            }
            else
            {
                cout << "Address - Cycle count conversion failed!" << endl;
                return 1;
            }
        }
    } 

#endif

} // end of patData()


#if 0

void sweepWfc() {

CSCTimingInterface* myTiming = cscTester->Timing("grossFuncTiming");
CSCWaveformTableInterface* myWft = myTiming->Wft("wftStbPass");
CSCWaveformCharacterInterface* myWfc_0 = myWft->Signal("dp1_ch0")->Wfc('0');
CSCWaveformCharacterInterface* myWfc_1 = myWft->Signal("dp1_ch0")->Wfc('1');
CSCWaveformCharacterInterface* myWfc_Z = myWft->Signal("dp1_ch0")->Wfc('Z');

    // Setting Period value
    unsigned int period_in_nano_second = 100; // Has to be matehced with STIL side
    double period = period_in_nano_second * 1.0e-9;
    myWft->setPeriod(period); // No need for DPIN96 case
        //
    // Moving edges
    //
    int leadingEdge;
    int trailingEdge;
    int sleepTime = 10000;


    for (double period = 100.0; period < 10.0; period--) {
		  		  
		// Sweeping Leading ecge towards end of period
		  for (leadingEdge=0; leadingEdge < period_in_nano_second; ++leadingEdge) {
			  double lEdge = leadingEdge * 1.0e-9;
			  double tEdge = period;
	
			  cout << "Placing leading edge @ " << lEdge << "S" << endl;
			  //cout << "."; cout.flush();
	
			  myWfc_1->setTime( 1, lEdge );
			  myWfc_1->setTime( 2, tEdge );
			  //dpin128Timing->setDriveTime( 0, lEdge );
			  //dpin128Timing->setDriveTime( 1, tEdge );
			  runPattern();

} // end of sweepWfc()

#endif


/*********************/
/*** setDpsLoad () ***/
/*********************/
     
void setDpsLoad(){

unsigned long dpsLoad;
unsigned long dpsChannel;
  
    printf("\nEnter Dps Channel [0-15]: "); 	
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
    case 0: dpsChannel = 0x1;
            cUserDpsChannel = "dps4_ch0";
			break;
    case 1: dpsChannel = 0x2;
            cUserDpsChannel = "dps4_ch1";
			break;
    case 2: dpsChannel = 0x4;
            cUserDpsChannel = "dps4_ch2";
            break;
	case 3: dpsChannel = 0x8;
            cUserDpsChannel = "dps4_ch3";
            break;
    case 4: dpsChannel = 0x10;
            cUserDpsChannel = "dps4_ch4";
            break;
	case 5: dpsChannel = 0x20;
            cUserDpsChannel = "dps4_ch5";
            break;
    case 6: dpsChannel = 0x40;
            cUserDpsChannel = "dps4_ch6";
            break;
	case 7: dpsChannel = 0x80;
            cUserDpsChannel = "dps4_ch7";
            break;
    case 8: dpsChannel = 0x100;
            cUserDpsChannel = "dps4_ch8";
            break;
	case 9: dpsChannel = 0x200;
            cUserDpsChannel = "dps4_ch9";
            break;
    case 10: dpsChannel = 0x400;
            cUserDpsChannel = "dps4_ch10";
            break;
	case 11: dpsChannel = 0x800;
            cUserDpsChannel = "dps4_ch11";
            break;
    case 12: dpsChannel = 0x1000;
            cUserDpsChannel = "dps4_ch12";
            break;
	case 13: dpsChannel = 0x2000;
            cUserDpsChannel = "dps4_ch13";
            break;
    case 14: dpsChannel = 0x4000;
            cUserDpsChannel = "dps4_ch14";
            break;
	case 15: dpsChannel = 0x8000;
            cUserDpsChannel = "dps4_ch15";
            break;
	default: printf("\nInvalid Selection\n");
			return;
	}

	printf("\nEnter Dps Force Value: ");	
	gets (TmpBuffer);
	userDpsVforce = atof(TmpBuffer);

    printf("\nEnter Dps ILimitHi Value: ");	
	gets (TmpBuffer);
	userDpsIlimitHi = atof(TmpBuffer);

    printf("\nEnter Dps ILimitLo Value: ");	
	gets (TmpBuffer);
	userDpsIlimitLo = atof(TmpBuffer);

    printf("\nEnter Dps Irange:"); 
    printf("\n\t1) 200UA");
	printf("\n\t2) 2MA");
    printf("\n\t3) 200MA");
	printf("\n\t4) 2A");
	printf("\n");
	printf("\nEnter Range: ");	
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
	case 1: userDpsIrange = IR_200UA;
			break;
	case 2: userDpsIrange = IR_2MA;
			break;
    case 3: userDpsIrange = IR_200MA;
			break;
	case 4: userDpsIrange = IR_2A;
			break;
	default: printf("\nInvalid Selection\n");
			return;
	}

    printf("\nEnter Dps Load:"); 
    printf("\n\t1) 3 ohm");
	printf("\n\t2) 30 ohm");
    printf("\n\t3) 3k ohm");
	printf("\n\t4) 30k ohm");
	printf("\n");
	printf("\nEnter load selection: ");	
	gets (TmpBuffer);

	switch (atoi (TmpBuffer)) {
    case 1: dpsLoad = LOAD_3_OHM;
            cDpsLoad = "3 Ohm";
			break;
    case 2: dpsLoad = LOAD_30_OHM;
            cDpsLoad = "30 Ohm";
			break;
    case 3: dpsLoad = LOAD_3K_OHM;
            cDpsLoad = "3k Ohm";
			break;
    case 4: dpsLoad = LOAD_30K_OHM;
            cDpsLoad = "30k Ohm";
			break;
	default: printf("\nInvalid Selection\n");
			return;
	}

    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x3000f);         // set active DPS configuration to 1 channel
    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);     
    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, dpsChannel);      // dps channel select
        
    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x30011);         // select load resistor
    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);
    cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, dpsLoad);         

    // if 3 ohm or 30 ohm load - select hi current path 

    if (dpsLoad == LOAD_3_OHM || dpsLoad == LOAD_30_OHM) {

        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x30012);     
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, dpsChannel);  // dps channel select
    
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x30013);     
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x0);
    }
    else {
    
        // if 3k ohm or 30k ohm load - select lo current path 

        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x30012);     
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x0);
    
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x30013);     
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, 0x2000001);
        cscDirect->write (module[DPS16_4], slot[DPS16_4], 0x2000, dpsChannel);  // dps channel select
    }

   	ExecCmd = NOP;

} // end of setDpsLoad()


//**************************//
//*** apiBenchmarkTest() ***//
//**************************//

void apiBenchmarkTest()	{

	// DCLevels API List
	
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->setVIH(0.0, VR_8);
	STOP_FUNC_TIMER("setVIH - alldp", 1);
	START_FUNC_TIMER(1);START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("dp0_ch0_95")->setVIH(0.0, VR_8);
	STOP_FUNC_TIMER("setVIH - dp0", 1);
    START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("dp1_ch0_95")->setVIH(0.0, VR_8);
	STOP_FUNC_TIMER("setVIH - dp1", 1);
    START_FUNC_TIMER(1);
	// cscTester->DCLevels()->Signal("dp2_ch0_95")->setVIH(0.0, VR_8);
//	STOP_FUNC_TIMER("setVIH - dp2", 1);   
	cscTester->DCLevels()->Signal("all_pins")->setVIL(0.0, VR_8);
	STOP_FUNC_TIMER("setVIL", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->setVOL(0.0, VR_8);
	STOP_FUNC_TIMER("setVOL", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->enableDriver();
	STOP_FUNC_TIMER("enableDriver", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->disableDriver();
	STOP_FUNC_TIMER("disableDriver", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->setDriveModeHiZ();
	STOP_FUNC_TIMER("setDriveModeHiZ", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->setForceHi();
	STOP_FUNC_TIMER("setForceHi", 1);
	START_FUNC_TIMER(1);
	cscTester->DCLevels()->Signal("all_pins")->setForceLo();
	STOP_FUNC_TIMER("setForceLo", 1);

vector<string> sigNames;

    START_FUNC_TIMER(1);
    cscTester->SignalMap()->Signal("all_pins")->getMemberNames(sigNames);
    STOP_FUNC_TIMER("getMemberNames", 1);
	
	return;

}  // end apiBenchmarkTest()

void
read_pe_id( const string& signalName,
	    unsigned long& value)
{
    vector<unsigned long int> channelNum;
    vector<string> sigResourceName;
    cscTester->SignalMap()->Signal(signalName)->getResourceNames(0, sigResourceName);
    cscTester->SignalMap()->Signal( signalName )->getChannelNumbers(0, sigResourceName[0], channelNum);
    read_pe_id(sigResourceName[0], channelNum[0], value);
}

void read_pe_id(string resName, unsigned long channel,unsigned long & value)
{
    unsigned long currentPage;
    unsigned long module;
    unsigned long slot;
    unsigned long board;

    // cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
    module  = cscTester->SignalMap()->Resource(resName)->getChassisNumber();
	slot = cscTester->SignalMap()->Resource(resName)->getSlotNumber();

    // save current page
	cscDirect->read  (module, slot, 0x10, currentPage); 	
    // page register for PATE
	cscDirect->write (module, slot, 0x10, 0x4);      
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // write channel reg 
	cscDirect->write (module, slot,0x800004,(board * 96) + channel);
    // pe_id   BI_DPIN96_ID 0x0190
	cscDirect->read (module, slot, 0xC001FC, value);

// cout << resName << " Board " << dec << board << endl;

// cout << resName << " Board " << dec << board << endl;
// cout << resName << " Board = 0x" << hex << value << endl;

    // restore page
	cscDirect->write (module, slot, 0x10, currentPage); 		
}


void read_ldbd_id()
{
    unsigned long currentPage;
    const unsigned long module = 0;
    const unsigned long slot = 9;
    unsigned long value;
    unsigned long status = 0;
    const unsigned long wr_data = 0x10;      //write data reg contents to slave device
    const unsigned long wr_data_stop = 0x50; //write data reg contents to slave device & issue a stop
    int i;
/*
// Sequential reads of 6 bytes of data from device address 1010b for AC CAL board.
wl 0x1c0260	0x1		//turn on the I2C IDPROM power
rl 0x1c0260 0x1			//check for power fault: 3=flt; 1= on, no flt
wl 0x1c0248	0x80		//enable the I2C core

wl 0x1c024c	0xA0		//load data reg w/ dev sel & wr cmd
wl 0x1c0250	0x90		//issue a start & write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete

wl 0x1c024c	0x0		//load data reg w/ start address
wl 0x1c0250	0x10		//write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete

wl 0x1c024c	0xA1		//load data reg w/ dev sel & rd cmd
wl 0x1c0250	0x90		//issue a start & write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete

wl 0x1c0250	0x20		//read data1 from slave at start address+0 & provide an ACK requesting more data
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0x11		//read data reg s.b. 0x11

wl 0x1c0250	0x20		//read data2 from slave at start address+1 & provide an ACK requesting more data
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0x22		//read data reg s.b. 0x22

wl 0x1c0250	0x20		//read data3 from slave at start address+2 & provide an ACK requesting more data
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0x33		//read data reg s.b. 0x33

wl 0x1c0250	0x20		//read data4 from slave at start address+3 & provide an ACK requesting more data
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0x44		//read data reg s.b. 0x44

wl 0x1c0250	0x20		//read data5 from slave at start address+4 & provide an ACK requesting more data
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0x44		//read data reg s.b. 0xFF

wl 0x1c0250	0x28		//read data6 from slave at start address+5 & provide a NACK indicating the last piece of data
rl 0x1c0250 0xC1		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
rl 0x1c024c 0xFF		//read data reg s.b. 0xFF

wl 0x1c0250	0x50		//issue a stop
rl 0x1c0250 0x81		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
*/

    write_DIBU(0x1c0260,0x1);		//turn on the I2C IDPROM power
    cscDirect->read (module, slot,0x1c0260, value); //check for power fault: 3=flt; 1= on, no flt
	cscUtil->wait(1.0e-3);    // 1ms
    if (value == 0x3) cout << "ACCALDIB2 IDPROM POWER FAULT" << endl;
    write_DIBU(0x1c0248,0x80);		//enable the I2C core
    write_DIBU(0x1c024c,0xA0);		//load data reg w/ dev sel & wr cmd
    write_DIBU(0x1c0250,0x90);		//issue a start & write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0); //load data reg w/ start address
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0xA1); //load data reg w/ dev sel & rd cmd
    write_DIBU(0x1c0250,0x90); //issue a start & write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c0250,0x20); //read data1 from slave at start addr+0 & provide an ACK requesting more data
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    for (i=0; i < 16; i++){
    read_DIBU(0x1c024c,value); //read data reg s.b. 0x11
    cout << "value = 0x" << hex << value << endl;

    write_DIBU(0x1c0250,0x20); //read data2 from slave at start addr+1 & provide an ACK requesting more data
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);
    }

    write_DIBU(0x1c0250,0x50);//write data reg contents to slave device & issue a stop
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x81);
}


void write_ldbd_id()
{
    unsigned long currentPage;
    const unsigned long module = 0;
    const unsigned long slot = 9;
    unsigned long value;
    unsigned long status = 0;
    const unsigned long wr_data = 0x10; //write data reg contents to slave device
    const unsigned long wr_data_stop = 0x50; //write data reg contents to slave device & issue a stop


// Page writes 4 bytes of data to device address 1010b for AC CAL board.
/*
wl 0x1c0260	0x1		//turn on the I2C IDPROM power
rl 0x1c0260 0x1			//check for power fault: 3=flt; 1= on, no flt
wl 0x1c0248	0x80		//enable the I2C core
wl 0x1c024c	0xA0		//load data reg w/ dev sel & wr cmd
wl 0x1c0250	0x90		//issue a start & write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
wl 0x1c024c	0x0		//load data reg w/ start address
wl 0x1c0250	0x10		//write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete

wl 0x1c024c	0x11		//load data reg w/ DATA1
wl 0x1c0250	0x10		//write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
wl 0x1c024c	0x22		//load data reg w/ DATA2
wl 0x1c0250	0x10		//write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
wl 0x1c024c	0x33		//load data reg w/ DATA3
wl 0x1c0250	0x10		//write data reg contents to slave device
rl 0x1c0250 0x41		//STATUS: IF bit 2 =1 still xfer; =0 xfer complete
wl 0x1c024c	0x44		//load data reg w/ DATA4
wl 0x1c0250	0x50		//write data reg contents to slave device & issue a stop
rl 0x1c0250 0x1		//STATUS: 1= normal operation, 3= xfer not complete, 0x41= bus busy
*/

    write_DIBU(0x1c0260,0x1);		//turn on the I2C IDPROM power
    cscDirect->read (module, slot,0x1c0260, value); //check for power fault: 3=flt; 1= on, no flt
	cscUtil->wait(1.0e-3);    // 1ms
    if (value == 0x3) cout << "ACCALDIB2 IDPROM POWER FAULT" << endl;
    write_DIBU(0x1c0248,0x80);		//enable the I2C core

    write_DIBU(0x1c024c,0xA0);		//load data reg w/ dev sel & wr cmd
    write_DIBU(0x1c0250,0x90);		//issue a start & write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0);	//load data reg w/ start address
    write_DIBU(0x1c0250,0x10);		//write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x01); //load data reg w/ DATA0
    write_DIBU(0x1c0250,0x10);//write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x01); //load data reg w/ DATA1
    write_DIBU(0x1c0250,0x10);//write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x02); //load data reg w/ DATA2
    write_DIBU(0x1c0250,0x10);//write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x03); //load data reg w/ DATA3
    write_DIBU(0x1c0250,0x10);//write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x04); //load data reg w/ DATA4
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device 
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x05); //load data reg w/ DATA5
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device 
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x06); //load data reg w/ DATA6
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device 
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x07); //load data reg w/ DATA7
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device 
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x08); //load data reg w/ DATA8
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x09); //load data reg w/ DATA9
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0A); //load data reg w/ DATAA
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0B); //load data reg w/ DATAB
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0C); //load data reg w/ DATAC
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0D); //load data reg w/ DATAD
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0E); //load data reg w/ DATAE
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x0F); //load data reg w/ DATAF
    write_DIBU(0x1c0250,0x10); //write data reg contents to slave device
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x41);

    write_DIBU(0x1c024c,0x10); //load data reg w/ DATA10
    write_DIBU(0x1c0250,0x50); //write data reg contents to slave device & issue a stop
    do { cscDirect->read (module,slot,0x1c0250,status); //STATUS: IF bit 2 =1 still xfer; =0 xfer complete
    } while (status != 0x1);
}


void read_DIBU(unsigned long address, unsigned long &data)
{
    const unsigned long module = 0;
    const unsigned long slot = 9;

	cscDirect->read(module, slot, address, data); 
//    cout << "read: add = 0x" << hex << address
//         << " data = 0x" << hex << data
//         << endl;

	cscUtil->wait(1.0e-3);    // 1ms
}
void write_DIBU(unsigned long address, unsigned long data)
{
    const unsigned long module = 0;
    const unsigned long slot = 9;

	cscDirect->write (module, slot, address, data);

	cscUtil->wait(1.0e-3);    // 1ms
}

static const string& tag_DrvH         = "DrvH";
static const string& tag_DrvL         = "DrvL";
static const string& tag_DrvHL        = "DrvHL";  // NEW FORMAT
static const string& tag_DrvHiz       = "DrvHiz";
static const string& tag_StrbH        = "StrbH";
static const string& tag_StrbL        = "StrbL";
static const string& tag_StrbZ        = "StrbZ";  // NEW FORMAT
static const string& tag_StrbLZ       = "StrbLZ"; // NEW FORMAT
static const string& tag_StrbLV       = "StrbLV"; // NEW FORMAT
static const string& tag_StrbV        = "StrbV";  // NEW FORMAT
static const string& tag_StrbHZ       = "StrbHZ"; // NEW FORMAT
static const string& tag_StrbHV       = "StrbHV"; // NEW FORMAT
static const string& tag_OPENW        = "OpenW";  // NEW FORMAT
static const int     g_numOfEdgeTypes = 13;

void 
transferAccalToDpin96 ( SysCalNvram&  sysCalNvram,
			const string& sigGroup,
			Calibrate&    Cal )
{
    vector<string> sigNames;
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

    std::vector< std::vector<unsigned int> > acCal ( sigNames.size ( ) );

    size_t chnl;
    for ( size_t chnl = 0; chnl < sigNames.size( ); ++chnl ) {
 	acCal[ chnl ].resize( TG4 - TG1 + 1 );
    }

    for ( int edgeTypeNumber = 0 ; edgeTypeNumber < g_numOfEdgeTypes; ++edgeTypeNumber ) {

	const string* edgeName;

    	chnl = 0;
    	vector<string>::const_iterator sigItr;
    	for ( sigItr = sigNames.begin(); sigItr != sigNames.end(); ++sigItr, ++chnl ) {
    	    double calVal;
    	    for  ( int tg = TG1 - TG1; tg < Num_TGS; ++tg ) {
    		switch ( edgeTypeNumber ) {
    		case  0 : calVal = Cal.data[tg][chnl].DL;     edgeName = &tag_DrvL; break;
    		case  1 : calVal = Cal.data[tg][chnl].DH;     edgeName = &tag_DrvH; break;
    		case  2 : calVal = Cal.data[tg][chnl].DHL;    edgeName = &tag_DrvHL; break;
    		case  3 : calVal = Cal.data[tg][chnl].DHIZ;   edgeName = &tag_DrvHiz; break;

    		case  4 : calVal = Cal.data[tg][chnl].CL;     edgeName = &tag_StrbL; break;
    		case  5 : calVal = Cal.data[tg][chnl].StrbLZ; edgeName = &tag_StrbLZ; break;
    		case  6 : calVal = Cal.data[tg][chnl].StrbLV; edgeName = &tag_StrbLV; break;

    		case  7 : calVal = Cal.data[tg][chnl].CH;     edgeName = &tag_StrbH; break;
    		case  8 : calVal = Cal.data[tg][chnl].StrbHZ; edgeName = &tag_StrbHZ; break;
    		case  9 : calVal = Cal.data[tg][chnl].StrbHV; edgeName = &tag_StrbHV; break;
    		case 10 : calVal = Cal.data[tg][chnl].StrbV;  edgeName = &tag_StrbV; break;

    		case 11 : calVal = Cal.data[tg][chnl].StrbZ;  edgeName = &tag_StrbZ; break;
    		case 12 : calVal = Cal.data[tg][chnl].OPENW;  edgeName = &tag_OPENW; break;
    		}

    		acCal[ chnl ][ tg ] = static_cast<unsigned int>(calVal * 1.0e12);
    	    }
    	}

    	sysCalNvram.setOneTgEdgeTypeCalibrationData ( *edgeName, acCal );
    }

}

void
write_cal_to_eeprom ( const string& sigGroup,
		      Calibrate&    Cal,
		      time_t        calDate )
{
    vector<string> sigNames;
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

    SysCalNvram sysCalNvram ( sigNames[ 0 ] );

    sysCalNvram.setCalibrationDate ( calDate );

    sysCalNvram.setAcCalRevLevel ( 1, 0 );

    sysCalNvram.setAcCalTimeScale ( 1e-12 );

    unsigned long pe_id_value;
    read_pe_id( sigNames[0], pe_id_value );
    sysCalNvram.setAcCalVenusType ( pe_id_value );
    sysCalNvram.setAcCalTypeLegacyCommonNode  ( );
    transferAccalToDpin96 ( sysCalNvram, sigGroup, Cal );

    sysCalNvram.setCalibratedState ( true );
    sysCalNvram.saveCalibrationData ( );

}

static
void writeOutOneEdgeTypeCalValues ( ofstream& fout,
			const string& tg_tag_Name,
				    double tgCalValue )
{
    const string& indent = "  ";
    const string& tag_begin = "<";
    const string& tag_end = "</";

    fout << indent << indent << indent << indent
	 << tag_begin
	 << tg_tag_Name
	 << ">"
	 << tgCalValue * 1.0e12
	 << tag_end
	 << tg_tag_Name
	 << ">" << endl;
}

static
void writeOutOneChnlTgCal ( ofstream&                  fout,
			    int                        tgNum,
			    vector<CalData>::iterator& cal_itr,
			    vector<CalData>::iterator& cal_itr2 )
{		   
    const string& indent       = "  ";
    const string& tag_begin    = "<";
    const string& tag_end      = "</";
    const string& attr_number  = " number=\"";

    const string& tag_Tg       = "Tg";

    // Tg begin
    fout << indent << indent << indent
	 << tag_begin
	 << tag_Tg
	 << attr_number << tgNum - 1
	 << "\">"
	 << endl;

    writeOutOneEdgeTypeCalValues ( fout, tag_DrvHiz, (*cal_itr2).DHIZ ); // for now use TG2

    writeOutOneEdgeTypeCalValues ( fout, tag_DrvH, (*cal_itr2).DH ); // TG2 for now

    writeOutOneEdgeTypeCalValues ( fout, tag_DrvL, (*cal_itr2).DL ); // TG2 for now

    writeOutOneEdgeTypeCalValues ( fout, tag_StrbH, (*cal_itr).CH );

    writeOutOneEdgeTypeCalValues ( fout, tag_StrbL, (*cal_itr).CL );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_DrvHL, (*cal_itr2).DHL ); // average DL and DH

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbZ, (*cal_itr).StrbZ );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbHZ, (*cal_itr).StrbHZ );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbLZ, (*cal_itr).StrbLZ );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbV, (*cal_itr).StrbV );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbHV, (*cal_itr).StrbHV );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbLV, (*cal_itr).StrbLV );

    // NEW FORMAT
    writeOutOneEdgeTypeCalValues ( fout, tag_OPENW, (*cal_itr).OPENW );

    // Tg end
    fout << indent << indent << indent
	 << tag_end
	 << tag_Tg
	 << ">" << endl;
}


void write_cal_file(
        // Description: string name of one of the signal group (brd) used start from 
        // Direction: Pass In
        const string& sigGroup,
        Calibrate&    Cal,
	const string& calDate
	)
{
    ofstream fout;
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<string>::const_iterator slotItr;
    vector<CalData>::iterator cal_itr1;
    vector<CalData>::iterator cal_itr2;
    vector<CalData>::iterator cal_itr3;
    vector<CalData>::iterator cal_itr4;
    vector<unsigned long int> channelNum;
    vector<unsigned long int> fileSlotNum;
    unsigned long int siteNum = 0; 
    unsigned long int num; 
    unsigned long int module; 
    long int slotNum = -1; 

    const string& header = "<?xml version=\"1.0\" ?>";
    const string& head_comment = "<!-- This is the cal file for a Dpin96 Instrument -->";
    const string& stylesheet = "<?xml-stylesheet type=\"text/css\" href=\"Dpin96Cal.css\"?>";

    const string& cal_comment = "<!-- The cal values are in pico seconds -->";
    const string& tag_Dpin96Cal = "Dpin96Cal";
    const string& tag_Timing   = "TimingAcCal";
    const string& tag_Channel  = "Channel";
    const string& tag_Tg       = "Tg";
    const string& tag_calDate  = "calDate";
    const string& tag_channel  = "calDate";

    const string& attr_serial  = " serialNumber=\"";
    const string& attr_calDate = " calDate=\"";
    const string& attr_cal_rev = " Rev=\"";
    const string& attr_number  = " number=\"";
    const string& attr_slot    = " slotNumber=\"";
    const string& attr_module  = " moduleNumber=\"";
    const string& indent = "  ";

    const string& tag_begin = "<";
    const string& tag_end = "</";
    // const string& file = "/usr/local/home/field/calibration/Dpin96AcCal";
    const string& file = "/Dpin96AcCal";
    const string& local_file = "./Dpin96AcCal";
    const string& tmp_file = "/tmp/Dpin96AcCal";
    const string& file_ext = ".xml";

    const string& rev_num = "0.01";


    static int channel_num = 0;
    static int tg_num = 0;

    static int drive = 0x400;
    static int strobe = 0xc00;
    static double vres = 19.53125;
    int tg;
    unsigned long int pin;   //system wide pin number i.e. slot * 96
    unsigned long int pe_id_value;   // PATE DIE_ID
    string filename;
    string filedir;
    ostringstream slot_s;  
    ostringstream module_s;  

    fout.precision(5);
    fout.width(5);


	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
	SysCalNvram lsysCalNvram ( sigNames[ 0 ] );
	const std::string& serial_num = lsysCalNvram.getAcCalSerialNum();
// For each board creat cal file
	for (sigItr = sigNames.begin(), pin = 0,
        cal_itr1 = Cal.data[TG1].begin(), cal_itr2 = Cal.data[TG2].begin(), 
        cal_itr3 = Cal.data[TG3].begin(), cal_itr4 = Cal.data[TG4].begin(); 
	    sigItr != sigNames.end(); 
        sigItr++,cal_itr1++,cal_itr2++,cal_itr3++,cal_itr4++, pin++) {

        cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(0, sigResourceName);
        module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
        num = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(0, sigResourceName[0], channelNum);
        
        if (slotNum != num){ // iterate thru sig names get no of file
            slotNum = num;

            if (fout.is_open()){ // if its open then you must be done
                // TimingAcCal end
                fout << indent
                    << tag_end
                    << tag_Timing
                    << ">" << endl;
    
                // Dpin96Cal end
                fout << tag_end 
                    << tag_Dpin96Cal
                    << ">" << endl;
                fout.close();
            }

            slot_s << num;
            module_s << module;
            getCalDir(filedir);
            filename = filedir + file + "_M_" + module_s.str() + "_S_" + slot_s.str() + file_ext;
            if (!fout.is_open()) {
                cout << "Saving file: " << filename << endl;
                fout.open(filename.data());

                // save in cal dir if can't then local dir
                if (!fout.is_open()){
                    cout << "Couldn't open file: " << filename << endl;
                    fout.close();
                    filename = tmp_file + "_M_0" + "_S_" + slot_s.str() + file_ext;
                    fout.open(filename.data());
                    if (!fout.is_open()){
                        fout.close();
                        cout << "Couldn't open file: " << filename << endl;
                    }
                    cout << "Saving file in /tmp: " << filename << endl;
                }
            }
            slot_s.str(""); // clear 
            module_s.str(""); // clear 

            fout << header << endl;
            fout << head_comment << endl;
            fout << stylesheet << endl;

            // Dpin96Cal begin
            fout << tag_begin 
                << tag_Dpin96Cal
                << attr_serial << serial_num
                << "\""
		 << attr_slot << num
		 << "\""
		 << attr_module << module
		 << "\""
                << attr_calDate << calDate
                << "\">"
                << endl;
    
                // TimingAcCal begin
            fout << indent
                << tag_begin
                << tag_Timing
                << attr_cal_rev << rev_num
                << "\">"
                << endl;
    
            fout << indent << indent
                << cal_comment << endl;
        }

        // Channel begin
        fout << indent << indent
           << tag_begin
           << tag_Channel
           << attr_number << channelNum[0]
           << "\">"
           << endl;
     
	// Tg 1
	writeOutOneChnlTgCal ( fout, 1,
			       cal_itr1, cal_itr2 );

	// Tg 2
	writeOutOneChnlTgCal ( fout, 2,
			       cal_itr2, cal_itr2 );

	// Tg 3
	writeOutOneChnlTgCal ( fout, 3,
			       cal_itr3, cal_itr3 );

	// Tg 3
	writeOutOneChnlTgCal ( fout, 4,
			       cal_itr4, cal_itr2 );


            // Channel end
        fout << indent << indent
            << tag_end
            << tag_Channel
            << ">" << endl;
	} 

        // TimingAcCal end
        fout << indent
            << tag_end
            << tag_Timing
            << ">" << endl;
    
        // Dpin96Cal end
        fout << tag_end 
            << tag_Dpin96Cal
            << ">" << endl;
    
        fout.close();
}

void getTemp(const string& sigGroup,double &measValue)
{
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<unsigned long int> channelNum;
    unsigned long module[10];
    unsigned long slot[10];
    unsigned long currentPage;
    double resultA;
    double avg_resultA;
    double resultB;
    double avg_resultB;
    double avg_measValue;
    int i;
    unsigned long int slotNum;
    unsigned long int chassisNum;
    unsigned long int siteNum = 0;
    unsigned long int ic_pe_grp_sel;

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

	// find pass / fail transition points for every channel
	for (sigItr = sigNames.begin(); sigItr != sigNames.end(); sigItr++) {
        // first get resource name
        cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
        // get channel number for printout **** note sigResourceName index is
        // hard coded to zero
        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum,sigResourceName[0],channelNum);
        // get slot number
        chassisNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
        slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();

		cscTester->ADC()->Signal(*sigItr)->connect();

        ic_pe_grp_sel = 0x1 << (int)(channelNum[0]/24);

        for (i = 0, avg_measValue = 0.0; i < 10; i++){
            usleep (5000);
            // save current page
	        cscDirect->read  (chassisNum,slotNum, 0x10, currentPage); 	
            // page register for Instr Ctrl 
	        cscDirect->write (chassisNum,slotNum, 0x10, 0x4);      
     
	        cscDirect->write (chassisNum,slotNum, 0xc0018c, 0xc0); //sel MU diag
	        cscDirect->write (chassisNum,slotNum, 0xc00180, 0x80); //sel MU
	        cscDirect->write (chassisNum,slotNum, 0xc001c0, 0x3);  //mon OE
	        cscDirect->write (chassisNum,slotNum, 0x800094, ic_pe_grp_sel); //sel bank 0 
	        cscDirect->write (chassisNum,slotNum, 0xc0018c, 0x16); //sel temp a
    
            // restore page
	        cscDirect->write (chassisNum,slotNum, 0x10, currentPage); 		
    
            usleep (5000);
    
            cscTester->ADC()->start();          // WL 0x800044 0x1  //start conversion
            resultA = cscTester->ADC()->get();   // RL 0x800040 0x7727         //read adc
    
            // save current page
	        cscDirect->read  (chassisNum,slotNum, 0x10, currentPage); 	
            // page register for Instr Ctrl 
	        cscDirect->write (chassisNum,slotNum, 0x10, 0x4);      
     
	        cscDirect->write (chassisNum,slotNum, 0xc0018c, 0xc0); //sel MU diag
	        cscDirect->write (chassisNum,slotNum, 0xc00180, 0x80); //sel MU
	        cscDirect->write (chassisNum,slotNum, 0xc001c0, 0x3);  //mon OE
	        cscDirect->write (chassisNum,slotNum, 0x800094, ic_pe_grp_sel); //sel bank 0 
	        cscDirect->write (chassisNum,slotNum, 0xc0018c, 0x17); //sel temp b
    
            // restore page
	        cscDirect->write (chassisNum,slotNum, 0x10, currentPage); 		
    
            usleep (5000);
    
            cscTester->ADC()->start();          // WL 0x800044 0x1  //start conversion
            resultB = cscTester->ADC()->get();   // RL 0x800040 0x7727         //read adc
            measValue = ( ( resultA - resultB ) * 1637 ) - 221;
            avg_measValue += measValue;
//            avg_resultA += resultA;
//            avg_resultB += resultB;
//            cout << "ResultA = " << resultA << endl;
//            cout << "ResultB = " << resultB << endl;
//            cout << "Temperature = " << measValue << " C." << endl;
        }
     
        //convert voltages to temperature in degrees C
        measValue = avg_measValue / 10.0;
        cout << endl << "CH:" << channelNum[0] << " Avg. Temperature = " << measValue << " C." << endl;
        // save current page
	    cscDirect->read  (chassisNum,slotNum, 0x10, currentPage); 	
        // page register for Instr Ctrl 
	    cscDirect->write (chassisNum,slotNum, 0x10, 0x4);      
	    cscDirect->write (chassisNum,slotNum, 0xc001c0, 0x2); //disable mon OE
        // restore page
	    cscDirect->write (chassisNum,slotNum, 0x10, currentPage); 		
    
		cscTester->ADC()->Signal(*sigItr)->disconnect();
    
        cout.flush();
    }
}


void write_vernier (const string & sigGroup, unsigned long channel,unsigned long value)
{
    unsigned long currentPage;
    unsigned long module;
    unsigned long slot;
    unsigned long vern_val, board;
    vector<string> sigResourceName;

    cscTester->SignalMap()->Signal(sigGroup)->getResourceNames(0, sigResourceName);
    module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
	slot = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    // save current page
	cscDirect->read  (module, slot, 0x10, currentPage); 	
    // page register for OMNI 
    if (channel < 48)
	cscDirect->write (module, slot, 0x10, 0x0);      
    else
	cscDirect->write (module, slot, 0x10, 0x1);      
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // write channel reg 
	cscDirect->write (module, slot,0x800004,(board * 96) + channel);
    // write vernier 0th location in TG_C_DRV_VRN_CAL_RAM
	cscDirect->write (module, slot, 0xC04800, value);
    // restore page
	cscDirect->write (module, slot, 0x10, currentPage); 		
}


/********************************/
/*	   vern_meas()	            	*/
/********************************/
void vern_meas(
    // Description: Enum which tg to perform (Cmp high, Low, etc)
    // Direction: Pass In
    TG_Num tg,
    const string& timName, 
    // Description: string name of used wft during search
    // Direction: Pass In
    const string& wftName, 
    // Description: string name of pattern burst used during seach
    // Direction: Pass In
    const string& patName, 
    // Description: string name of one of the two signal groups used for Driver connected pins
    // Direction: Pass In
    const string& sigGroup,
    // Description: string name of STIL char used
    // Direction: Pass In
    const char& stilChar,
    // Description: cal data 
    // Direction: Pass in/out
    CalVernier &Vcal ) 
{

    CSCWaveformTableInterface* _Wft; 
    CSCWaveformCharacterInterface* _Wfc;
    CSCControlFlags initialStatus;
    CSCControlFlags status;
    CSCControlFlags lastResult;
    
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<double>::iterator itr;
    
    ostringstream failMsg;  // used to strore fail log to cout as a fail summary
    ostringstream logMsg; // used to direct to stdout or fail summary
    
    vector<unsigned long int> channelNum;
    unsigned long int siteNum = 0; 
    unsigned long int slotNum; 
    
    double drvEdgeHighSave;
    double drvEdgeLowSave;
    double stbEdgeSave;
    double periodValue;
    unsigned int pin;
    static int vern_cal_loc[] = {0x0, 0x8, 0x20,0x2a0};
    int dts;
    const int max_char_from_dts = 130;
    char buf[20];
    char read[max_char_from_dts];
    char spr;      // serial poll response
    double temp_double;
    double zero_ref;
    vector<VernierData>::iterator vcal_itr;
    vector<PicoData>::iterator p_itr;
    vector<NanoData>::iterator n_itr;
    int omni_num;
    vector <unsigned int>::iterator chnl_itr;
    // set cout format
    cout.precision(5);
    cout.setf(ios::showpoint);
    cout.width(5);

    // access timing node
    _Wft = cscTester->Timing(timName)->Wft(wftName);
    periodValue = _Wft->getPeriod();
    cout << "\t ----> Calibrating Vernier \t Period set to: "
         << periodValue * 1e9 << " nS" << endl;
    cout << "Calibrating "<< sigGroup << endl;
    cout.flush();
    
    cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);	
    // disable all cmprs 
    cscTester->DCLevels()->Signal("all_pins")->disableComparator();
    // set all drives to low - cal drive
    cscTester->DCLevels()->Signal("all_pins")->setForceLo();
    
 
    
    setDpinLevels("dpinLevels", "all_pins",3.0,0.0,0.0,0.0);
    
    if ((dts = ibdev(0,22,0,13,1,0x4A)) < 0){ 
        cout << "No more Wave device " << endl;
        cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
        return;
    }

    ibwrt(dts,strcpy(buf,"*CLS"),4); // ok clear
    ibwrt(dts,strcpy(buf,":ACQ:FUNC PW+"),13); // set to period
    ibwrt(dts,strcpy(buf,":ACQ:COUN 10000"),15); // set to period
    
    ibwrt(dts,strcpy(buf,":SYST:HEAD OFF"),14); 
    ibwrt(dts,strcpy(buf,":SYST:CHAN1"),11); 

    for (vcal_itr = Vcal.data.begin(), chnl_itr = chnls.begin();
	 vcal_itr != Vcal.data.end();
	 ++vcal_itr, chnl_itr++ ) {

   // put other drv edges out of the way
	for (sigItr = sigNames.begin(), pin = 0;
	     sigItr != sigNames.end(); sigItr++, pin++) {
	    // get wfc
	    _Wfc = _Wft->Signal(*sigItr)->Wfc(stilChar);
	    if ( pin == *chnl_itr ){
		cscTester->DCLevels()->Signal(*sigItr)->setForcePattern(); 
		_Wfc->setTime(0, 25e-9);  // 
		_Wfc->setTime(1, 75e-9);  // 
		_Wfc->setTime(2, 50e-9);  // 
	    }else{
		_Wfc->setTime(0, 10e-9);  // 
		_Wfc->setTime(1, 95e-9);  // 
		_Wfc->setTime(2, 90e-9);  // 
	    }
	}


	vern_write_cbits( *chnl_itr );
	if ( oldcal ){
	    if ( *chnl_itr == 10 ){
		ibwrt(dts,strcpy(buf,":SYST:CHAN1"),11);
	    }else{
		ibwrt(dts,strcpy(buf,":SYST:CHAN2"),11);
	    }
	}else{
	    ibwrt(dts,strcpy(buf,":SYST:CHAN1"),11); 
	}
	cscUtil->wait(500.0e-3);   
	// start burst for pulse find
	cscTester->Seq()->start(patName);
        ibwrt(dts,strcpy(buf,":ACQ:LEV"),8); // Pulse Find
	cscUtil->wait(250.0e-3);   
        while (cscTester->Seq()->getRunStatus() == BUSY); // wait
	
	// Do Pico
        for (p_itr = (*vcal_itr).pdata.begin(); 
             p_itr != (*vcal_itr).pdata.end(); ++p_itr) {
	    
	    write_vernier (sigGroup, *chnl_itr, (*p_itr).vernier_code);
            ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
            if (ibsta & ERR) 
                cout << "ibwrt ERROR " << buf << endl; cout.flush();
            
	    cscTester->Seq()->start(patName);
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
	    
            cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
            ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
            if (ibsta & ERR) 
                cout << "ibwrt ERROR " << buf << endl; cout.flush();
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait
	    
            if (ibrsp (dts, &spr) & ERR)
                cout << "ibrsp ERROR" << endl; cout.flush();
	    
            if (ibrd(dts,read,max_char_from_dts-1) & ERR)
                cout << "ibrd ERROR" << endl; cout.flush();
	    
            sscanf (read, "%lf", &temp_double ); //absolute measurement
            cout << "Wave measured Pulse width = " << temp_double * 1e9 << " nS ";
	    
            if ((*p_itr).vernier_code == 0x0)
                zero_ref = temp_double;   //reference;
	    
            (*p_itr).vernier_meas = temp_double - zero_ref; 
	    
            cout << "Channel " << *chnl_itr << " Pico codes: 0x" 
                 << hex << (*p_itr).vernier_code 
                 << " = " << dec << (*p_itr).vernier_meas * 1e12
                 << " pS" << endl;
	    
            if ((*p_itr).vernier_code == 0x1){ // hard code nominal for now
                (*p_itr).vernier_meas = (*p_itr).vernier_value;
                // (*p_itr).vernier_meas = 8e-12;
                cout << " Set Channel " << *chnl_itr << " Pico codes: 0x" 
		     << hex << (*p_itr).vernier_code 
		     << " = " << dec << (*p_itr).vernier_meas * 1e12
		     << " pS" << endl;
            }
            if ((*p_itr).vernier_code == 0x2){ // hard code nominal for now
                (*p_itr).vernier_meas = (*p_itr).vernier_value;
                // (*p_itr).vernier_meas = 16e-12;
                cout << " Set Channel " << *chnl_itr << " Pico codes: 0x" 
		     << hex << (*p_itr).vernier_code 
		     << " = " << dec << (*p_itr).vernier_meas * 1e12
		     << " pS" << endl;
            }
        }


        // Do Nano
        for (n_itr = (*vcal_itr).ndata.begin(); 
            n_itr != (*vcal_itr).ndata.end(); ++n_itr) {

	    write_vernier (sigGroup, *chnl_itr, (*n_itr).vernier_code);
            ibwrt(dts,strcpy(buf,"*TRG"),4); //do a meas
            if (ibsta & ERR) 
                cout << "ibwrt ERROR " << buf << endl; cout.flush();
            
	        cscTester->Seq()->start(patName);
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait

            cscTester->Seq()->start(patName); // NOT SURE WHAT i'M DOING HERE 
            ibwrt(dts,strcpy(buf,":MEAS:AVER?"),11); // 
            if (ibsta & ERR) 
                cout << "ibwrt ERROR " << buf << endl; cout.flush();
            while (cscTester->Seq()->getRunStatus() == BUSY); // wait

            if (ibrsp (dts, &spr) & ERR)
                cout << "ibrsp ERROR" << endl; cout.flush();

            if (ibrd(dts,read,max_char_from_dts-1) & ERR)
                cout << "ibrd ERROR" << endl; cout.flush();
    
            sscanf (read, "%lf", &temp_double );
            cout << "Wave measured Pulse width = " << temp_double * 1e9 << " nS ";

            (*n_itr).vernier_meas = temp_double - zero_ref; //reference
            cout << " - Channel " << *chnl_itr 
                 << " - Nano codes: 0x" << hex << (*n_itr).vernier_code 
                 << " = " << dec << (*n_itr).vernier_meas  * 1e9 
                 << " nS" << endl;
        }// nano
    }
    return;
} 

void isWaveThere()
{
    int dts;
    int pad = 22;
    int sad = 0;
    int maxchar = 10;
    char read[maxchar];
    char CLS[]="*CLS";
    char IDN[]="*IDN?";
    char buf[10];


    if ((dts = ibdev(0,22,0,13,1,0x4A)) < 0){ 
        cout << "No Wave device available" << endl;
        cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
        return;
    }

//    ibclr(dts);         // clear
//    ibwrt(dts,strcpy(buf,"*CLS"),4); // ok clear

    ibwrt(dts,CLS,4); // ok clear
    ibwrt(dts,IDN,5); // get ID
    ibrd(dts,read,6);
    read[7] = '\0';

    cout << "Connected to: " << read << endl;
    cout.flush();

    ibwrt(dts,strcpy(buf,":ACQ:FUNC PW+"),13); // set to period

    ibonl(dts,0); // go offline
}

void CalVernier::data_init(const string& sigGroup)
{
    PicoData initial_pdata;
    NanoData initial_ndata;
    VernierData initial_data;
    vector<PicoData>::iterator p_itr;
    vector<NanoData>::iterator n_itr;
    vector<string>::const_iterator itr;
    vector <unsigned int>::iterator chnl_itr;
    vector<string> sigNames;
    int i,j;
    
	// cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);
	// for (itr = sigNames.begin(); itr != sigNames.end(); itr++)
        // build array of channels to be cal'd

    for (i = 0; i < NumPicoCodes; i++ ){
        initial_pdata.vernier_code = 0x10 >> (NumPicoBits - i);  
        initial_pdata.vernier_value = (0xf8 & (0x80 >> (NumPicoBits - i))) * 1e-12;  
        initial_pdata.vernier_meas = (0xf8 & (0x80 >> (NumPicoBits - i))) * 1e-12;
        initial_data.pdata.push_back(initial_pdata);
    } 
    
    for (i = 0; i < NumNanoCodes; i++ ){
        initial_ndata.vernier_code = 0x20 * (i + 1);  
        initial_ndata.vernier_value = 100e-12 * (i + 1);  
        initial_ndata.vernier_meas = 100e-12 * (i + 1);  
        initial_data.ndata.push_back(initial_ndata);
    } 

    for ( chnl_itr = chnls.begin(); chnl_itr != chnls.end() ; chnl_itr++ ) {
        data.push_back(initial_data);
        for (j = 0; j < NumVernCalTaps; j++) {
            vdata[*chnl_itr][j].target = j * VernRes;
        } 
    }
    return;
}

void vern_calc(CalVernier &Vcal) 
{
    static unsigned long vern_cal_ram[NumVernCalTaps];
    double target;
    int omni_num, i;
    double remainder;
    unsigned long nano; // bit code
    unsigned long pico; // bit code
    unsigned long v_code; // nano | pico
    vector<VernierData>::iterator vcal_itr;
    vector<PicoData>::reverse_iterator p_itr;
    vector<NanoData>::reverse_iterator n_itr;
    vector <unsigned int>::iterator chnl_itr;
    
    for (vcal_itr = Vcal.data.begin(), chnl_itr = chnls.begin();
	 vcal_itr != Vcal.data.end();
	 vcal_itr++, chnl_itr++ ){

        for (i = 0; i < NumVernCalTaps; i++) { // taps
            target = Vcal.vdata[*chnl_itr][i].target;

            for (n_itr = (*vcal_itr).ndata.rbegin(), nano = 0x0; 
                n_itr != (*vcal_itr).ndata.rend(); ++n_itr) {
                // zero or positive
                if ((remainder = target - (*n_itr).vernier_meas) >= 0){		    
		    // found nano
                    nano = (*n_itr).vernier_code;
                    break; // break from nano loop
                }
            }
            if (nano == 0x0)  // less than any nano tap
                remainder = target;
            // picos 
            for (p_itr = (*vcal_itr).pdata.rbegin(), pico = 0x0; 
		 p_itr != (*vcal_itr).pdata.rend(); ++p_itr) {
		// zero or positive
                if ((remainder - (*p_itr).vernier_meas) >= 0){
		    // found a pico code and "OR" in bits
                    pico |= (*p_itr).vernier_code;
                    remainder = remainder - (*p_itr).vernier_meas; // new rem
                }
                if ((*p_itr).vernier_meas == 0.0) // probably should be < 8ps or so
                    break;
            } // pico
            Vcal.vdata[*chnl_itr][i].vCalRam = nano | pico; // store vernier_cal_ram data
	    cout << "Channel " << *chnl_itr
		 << " Cal Ram address = 0x" << hex << i 
		 << " Data = 0x" << Vcal.vdata[*chnl_itr][i].vCalRam << endl;
        } // taps
    } // chnl_itr
}

void vern_get_chnls( std::string chnlList ){

    unsigned int k = 0;
    unsigned int y = 0;
    unsigned int i;
    unsigned int kcomma = 0;
    std::string rem_chnlList, tmp_chnlList;
    std::string default_chnlList("10,52");
    string::iterator p;
    unsigned int schn_size = chnlList.size();
    unsigned int selected_chnl, last_chnl;
    char * pEnd;
    
    
    tmp_chnlList = chnlList;
    p = chnlList.begin();
    
    //add for default
    if ( oldcal ){
	chnlList = default_chnlList;
	cout <<"Using ScopeJack Load Board."
	     <<" Calibrating Ch10 and Ch52"
	     <<endl;
    } else{
	cout <<"Using Relay Load Board."
	     <<endl;
    }
    
    while ( p != chnlList.end() )
	{
	    k = chnlList.find( "," );
	    y = chnlList.find( ":" );

	    if ( y != string::npos ){
		 selected_chnl = static_cast<unsigned int>( strtol( chnlList.c_str(), &pEnd, 10 ) );
		 rem_chnlList.assign( chnlList, y+1, chnlList.size() );
		 chnlList = rem_chnlList;
		 last_chnl = static_cast<unsigned int>( strtol( chnlList.c_str(), &pEnd, 10 ) );
		 for ( i =  selected_chnl; i <= last_chnl; i++ ){
		     chnls.push_back(i);
		 }
		 p = chnlList.end();
	    }	    
	    else if ( k != string::npos ){
		selected_chnl = static_cast<unsigned int>( strtol( chnlList.c_str(), &pEnd, 10 ) );
		chnls.push_back(selected_chnl);
		rem_chnlList.assign( chnlList, k+1, chnlList.size() );
		chnlList = rem_chnlList;
		pEnd++;	    
	    } 
	    else{//last number in rem_chnlList
		if ( schn_size == 1 ){
		    selected_chnl = static_cast<unsigned int>( strtol( chnlList.c_str(), NULL, 10 ) );
		}else{
		    selected_chnl = static_cast<unsigned int>( strtol( pEnd, NULL, 10 ) );
		}
		chnls.push_back(selected_chnl);
		p = chnlList.end();
	    } 
	}//while ( p != chnlList.end() )    
}

void vern_write_cbits( unsigned int chnl )
{
    unsigned int icbits = 0;
    unsigned int num = 0;

    icbits = ~chnl;
    
    for (unsigned int i = 0; i < 7; i++ ){
	if ( icbits & 1 ){
	    cscTester->DIBU()->Signal(Cbit[i])->turnOffCBits();
	}else{
	    cscTester->DIBU()->Signal(Cbit[i])->turnOnCBits();
	}
	icbits = icbits >> 1;
    }
}

//******************//
//*** contTest() ***//
//******************//

CSCControlFlags contTest(const string& sigGroupA, const string& sigGroupB) 
{

  CSCDCLevelsPerSignalInterface* ptrGroupA = cscTester->DCLevels()->Signal(sigGroupA); // force/measure 
  CSCDCLevelsPerSignalInterface* ptrGroupB = cscTester->DCLevels()->Signal(sigGroupB); // measure/force
  CSCDCLevelsPerSignalInterface* ptrAllPins = cscTester->DCLevels()->Signal("all_pins"); // all_pins
  CSCPinPMUInterface* ptrPPmu = cscTester->PinPMU();
  
  vector<string> sigNames;
  vector<string> sigResourceName;
  vector<string>::const_iterator sigItr;
  vector<unsigned long int> channelNum;
  
  ostringstream failMsg;  // used to strore fail log to cout as a fail summary
  ostringstream logMsg; // used to direct to stdout or fail summary
  
  double forceVoltage = 1.0;
  double forceCurrent = 10.0e-3;
  double result;
  char* passFail;
  double resultMax = -999.9 , resultMin = 999.9;
  int samples;
  const unsigned long int siteNum = 0;
  unsigned long int slot_num;
  CSCControlFlags failFlag = PASS;
  AccalLDBD Ldbd;
  double limit;
  Calibrate Cal;
  double highGuardBand = 0.0;
  double lowGuardBand = 0.0;
  double hiLimit = 0.0;
  // set cout format
  cout.precision(4);
  cout.setf(ios::showpoint);
  cout.width(4);
  failMsg.precision(2);
  failMsg.setf(ios::showpoint);
  failMsg.width(4);
  logMsg.precision(2);
  logMsg.setf(ios::showpoint);
  logMsg.width(4);
  
  
  cout << endl << " **** ACCAL Continuity Test ****" << endl;

  limit = 200e-3;
  highGuardBand = cscExec->UserFlag()->getDouble("ACContHighGuardBand");
  lowGuardBand = cscExec->UserFlag()->getDouble("ACContLowGuardBand");
  if ( highGuardBand <= lowGuardBand ){//apply the tighter guardband
    hiLimit = ( highGuardBand/100.0 ) * limit ;
  }else{
    hiLimit = ( lowGuardBand/100.0  ) * limit;
  }
    cout << "Limit = "<<hiLimit
       << " V" <<endl;
    //set driver ON forcing VIL = 0V for all pins
  ptrAllPins->setVIH(0.0, VR_8);
  ptrAllPins->setVIL(0.0, VR_8);
  ptrAllPins->setForceLo();
  
  cscTester->SignalMap()->Signal("all_pins")->getMemberNames(sigNames);  
  for (sigItr = sigNames.begin(); sigItr != sigNames.end(); sigItr++) {
    
    // first get resource name
    cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(siteNum, sigResourceName);
    cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNum);
    // get slot number for drv and cmp
    slot_num = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();

    cscTester->DCLevels()->Signal(*sigItr)->disableDriver(); 
    ptrPPmu->Signal(*sigItr)->setForceMode(IFVM);    
    cscExec->Test()->setCurrentName("ContTest_IFVM");    
    ptrPPmu->Signal(*sigItr)->setIForce(forceCurrent, IR_32MA);                    
    ptrPPmu->Signal(*sigItr)->setVLimitHi(0.31, VR_8);        
    ptrPPmu->Signal(*sigItr)->setVLimitLo(0.29, VR_8);    
    ptrPPmu->Signal(*sigItr)->connect();                                 
    ptrPPmu->Signal(*sigItr)->turnOn();
    
    cscTester->ADC()->Signal(*sigItr)->connect();    
    cscUtil->wait(200.0e-6);    

    // set datalog
    cscExec->Datalog()->RealTime()->setMode(ALL);  // set datalog to log adc result
    cscExec->Override()->setMode(ALL); // override any fails.
    // test
    cscTester->ADC()->start();
    result = cscTester->ADC()->get();
    if ( result > hiLimit ){
      logMsg << "Slot:" << dec << slot_num
	      << " Ch:" << channelNum[0]
	      << " ADC measured: "
	      << result << " V"
	      << " channel resistance = "
	      << fabs(result/forceCurrent) << " Ohms"
	      << " **** FAIL ****"
	      << endl << "Should be less than "
	      << hiLimit <<" V" <<endl;
      failMsg << logMsg.str();  // store log to fail log
      failFlag = FAIL;
    }else {
      logMsg << "Slot:" << dec << slot_num
	     << " Ch:" << channelNum[0]
	     << " ADC measured: "
	     << result << " V"
	     << " channel resistance = "
	     << fabs(result/forceCurrent) << " Ohms"
	     << endl;
    }
    
    cout << logMsg.str();
    failMsg.str(""); // clear fail log for now >> later will control log info
    logMsg.str(""); // clear log for now >> later will control log info
    
    cscTester->ADC()->Signal(*sigItr)->disconnect();  
    
    ptrPPmu->Signal(*sigItr)->turnOff();
    ptrPPmu->Signal(*sigItr)->disconnect();
    
    cscTester->DCLevels()->Signal(*sigItr)->setForcePattern();
    cscTester->DCLevels()->Signal(*sigItr)->setForceLo();
  }
  
  cout << endl << "\tSummary: Continuity test: ";
  cout << failMsg.str();
  failFlag == PASS ? cout << "PASS" << endl : cout << "*** FAIL ***" << endl;
  if (failFlag != PASS)  {
    cscExec->UserFlag()->setInt("ACCalStatusCode", 1);
  }
  return (failFlag);
  
} // end 


void write_ver_file(const string& sigGroup, CalVernier &Vcal) 
{
    ofstream fout;
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;
    vector<string>::const_iterator slotItr;
    vector<double>::iterator itr;
//    vector<CalData>::iterator cal_itr1;
//    vector<CalData>::iterator cal_itr2;
//    vector<CalData>::iterator cal_itr3;
//    vector<CalData>::iterator cal_itr4;
    vector<unsigned long int> channelNum;
    vector<unsigned long int> fileSlotNum;
    unsigned long int siteNum = 0; 
    unsigned long int num; 
    long int slotNum = -1; 
    long int moduleNum = -1; 

    const string& header = "<?xml version=\"1.0\" ?>";
    const string& head_comment = "<!-- This is the vernier cal file for a Dpin96 Instrument -->";
    const string& stylesheet = "<?xml-stylesheet type=\"text/css\" href=\"Dpin96VerCal.css\"?>";

    const string& cal_comment = "<!-- The 128 vernier cal values -->";
    const string& tag_Dpin96VerCal = "Dpin96VerCal";
    const string& tag_VerCal = "VerCal";
    const string& tag_Channel = "Channel";
    const string& tag_Tg = "Tg";
    const string& tag_Drv = "Drive";
    const string& tag_Exp = "Expect";
    const string& tag_DrvHiz = "DrvHiz";

    const string& attr_serial = " serialNumber=\"";
    const string& attr_calDate = " calDate=\"";
    const string& attr_cal_rev = " Rev=\"";
    const string& attr_number = " number=\"";

    const string& indent = "  ";

    const string& tag_begin = "<";
    const string& tag_end = "</";
//    const string& file = "/usr/local/home/field/Dpin96VerCal";
    const string& file = "./Dpin96VerCal";
    const string& file_ext = ".xml";

    const string& rev_num = "0.01";
    const string& calDate = "05-16-2005";

    static int serial_num = 0;
    static int channel_num = 0;
    static int tg_num = 0;
    static double vres = 19.53125;
    int tg, i, ch;
    string filename;
    vector <unsigned int>::iterator chnl_itr;
    unsigned int size = 0;

    ostringstream slot_s;  
    ostringstream module_s;  

    fout.precision(5);
    fout.width(5);

	// cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

    cscTester->SignalMap()->Signal(sigGroup)->getResourceNames(0, sigResourceName);
    slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    moduleNum  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
        
    slot_s << slotNum;
    module_s << moduleNum;
    filename = file+"_M_"+module_s.str()+"_S_"+slot_s.str()+file_ext;
    slot_s.str(""); // clear 
    module_s.str(""); // clear 
    if (!fout.is_open()) {
        cout << "Saving file: " << filename << endl;
        fout.open(filename.data());
        if (!fout.is_open()){ 
            cout << "Couldn't open file: " << filename << endl;
	}
    }

    fout << header << endl;
    fout << head_comment << endl;
    fout << stylesheet << endl;

    // Dpin96 begin
    fout << tag_begin 
         << tag_Dpin96VerCal
         << attr_serial << serial_num
         << "\""
         << attr_calDate << calDate
         << "\">"
         << endl;
    
    // VerCal begin
    fout << indent
         << tag_begin
         << tag_VerCal
         << attr_cal_rev << rev_num
         << "\">"
         << endl;
    
    fout << indent << indent
         << cal_comment << endl;

        // Channel begin
    for ( chnl_itr = chnls.begin(); chnl_itr != chnls.end(); chnl_itr++ ){//mk		
	if ( oldcal ){
	    for ( ch = (*chnl_itr/48)*48; ch < (*chnl_itr/48)*48+48; ch++ ){
		fout << indent << indent
		     << tag_begin
		     << tag_Channel
		     << attr_number << dec << ch
		     << "\">"
		     << endl;
		
		// Tg  begin
		for (tg=0; tg<4; tg++){
		    fout << indent << indent << indent
			 << tag_begin
			 << tag_Tg
			 << attr_number << dec << tg
			 << "\">"
			 << endl;
		    // DrvH t
		    fout << indent << indent << indent << indent
			 << tag_begin
			 << tag_Drv
			 << ">";
		    // 
		    for (i =0; i < NumVernCalTaps; i++){
			if (i%8 == 0)
			    fout << endl << indent << indent << indent << indent;
			fout << "0x" << hex << Vcal.vdata[*chnl_itr][i].vCalRam << " "; 
		    }
		    fout << endl;
		    fout << indent << indent << indent << indent;
		    fout << tag_end
			 << tag_Drv
			 << ">" << endl;
		    fout << indent << indent << indent << indent
			 << tag_begin
			 << tag_Exp
			 << ">";
		    // 
		    for (i =0; i < NumVernCalTaps; i++){
			if (i%8 == 0)
			    fout << endl << indent << indent << indent << indent;
			fout << "0x" << hex << Vcal.vdata[*chnl_itr][i].vCalRam << " "; 
		    }
		    fout << endl;
		    fout << indent << indent << indent << indent;
		    fout << tag_end
			 << tag_Exp
			 << ">" << endl;
		    
		    // Tg end
		    fout << indent << indent << indent
			 << tag_end
			 << tag_Tg
			 << ">" << endl;
		}//for (tg=0; tg<4; tg++){
		
		// Channel end
		fout << indent << indent
		     << tag_end
		     << tag_Channel
		     << ">" << endl;
		
	    }//for ( ch = (*chnl_itr/48)*48; ch < (*chnl_itr/48)*48+48; ch++ ){
	}//if (oldcal)
	else{//new cal

	    fout << indent << indent
		 << tag_begin
		 << tag_Channel
		 << attr_number << dec << *chnl_itr
		 << "\">"
		 << endl;
	    
	    // Tg  begin
	    for (tg=0; tg<4; tg++){
		fout << indent << indent << indent
		     << tag_begin
		     << tag_Tg
		     << attr_number << dec << tg
		     << "\">"
		     << endl;
		// DrvH t
		fout << indent << indent << indent << indent
		     << tag_begin
		     << tag_Drv
		     << ">";
		// 
		for (i =0; i < NumVernCalTaps; i++){
		    if (i%8 == 0)
			fout << endl << indent << indent << indent << indent;
		    fout << "0x" << hex << Vcal.vdata[*chnl_itr][i].vCalRam << " "; 
		}
		fout << endl;
		fout << indent << indent << indent << indent;
		fout << tag_end
		     << tag_Drv
		     << ">" << endl;
		fout << indent << indent << indent << indent
		     << tag_begin
		     << tag_Exp
		     << ">";
		// 
		for (i =0; i < NumVernCalTaps; i++){
		    if (i%8 == 0)
			fout << endl << indent << indent << indent << indent;
		    fout << "0x" << hex << Vcal.vdata[*chnl_itr][i].vCalRam << " "; 
		}
		fout << endl;
		fout << indent << indent << indent << indent;
		fout << tag_end
		     << tag_Exp
		     << ">" << endl;
		
		// Tg end
		fout << indent << indent << indent
		     << tag_end
		     << tag_Tg
		     << ">" << endl;
	    }//for (tg=0; tg<4; tg++){
	    
            // Channel end
	    fout << indent << indent
		 << tag_end
		 << tag_Channel
		 << ">" << endl;
	}//new cal
    }//for ( chnl_itr = chnls.begin(); chnl_itr != chnls.end(); chnl_itr++ ){
    
    // VerCal end
    fout << indent
	 << tag_end
	 << tag_VerCal
	 << ">" << endl;
    
    // Dpin96VerCal end
    fout << tag_end 
	 << tag_Dpin96VerCal
	 << ">" << endl;
    
    fout.close();
}


void initCalRam (const string& sigGroup)
{
    unsigned long currentPage;
    unsigned long module;
    unsigned long slot;
    unsigned long channel;
    unsigned long drive, expect;
    unsigned long siteNum = 0;
    unsigned long ram_addr, ram_offset;
    unsigned long ram_index;
    unsigned long pe_id_value;
    unsigned long pe0_id_value;
    unsigned long ram_value[4];
    unsigned long block, tg, board;
    string pe_id_str;

    vector<unsigned long int> channelNum;
    vector<string> sigNames;
    vector<string> sigResourceName;
    vector<string>::const_iterator sigItr;

	cscTester->SignalMap()->Signal(sigGroup)->getMemberNames(sigNames);

	for (sigItr=sigNames.begin(); sigItr != sigNames.end(); sigItr++) {
        cscTester->SignalMap()->Signal(*sigItr)->getResourceNames(0, sigResourceName);
        module  = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
	    slot = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();

        cscTester->SignalMap()->Signal(*sigItr)->getChannelNumbers(siteNum, sigResourceName[0], channelNum);
        // save current page
	    cscDirect->read  (module, slot, 0x10, currentPage); 	

        read_pe_id(sigResourceName[0], channelNum[0], pe_id_value);

        switch (pe_id_value){

		    case 0x647:	//v1
                drive = 0x400; 
                expect = 0xc00; 
                pe_id_str = "V 1";
				break;
		    case 0x661:	//v2 rc1
                drive = 0x400; 
                expect = 0x900; 
                pe_id_str = "V 2 RC1";
				break;
		    case 0x663:	//v2
                drive = 0x400; 
                expect = 0x800; 
                pe_id_str = "V 2";
				break;
            default:
                if (pe_id_value < 0x660){ // before v1?
                    drive = 0x400; 
                    expect = 0xc00; 
                    pe_id_str = "V 1";
                } else { // same as 0x663 // after v2?
                    drive = 0x400; 
                    expect = 0x800; 
                    pe_id_str = "V 2";
                }
				break;
        }

        if (channelNum[0] == 0){
            pe0_id_value = pe_id_value;
            cout << "Init Res:" << sigResourceName[0] 
                 << " PE ID = 0x" << hex << pe0_id_value
                 << " Venus type = " << pe_id_str
                 << endl;
        }
        if (pe_id_value != pe0_id_value){
            cout << "Warning PE ID inconsistentcy -"
                 << " Res:" << sigResourceName[0] 
                 << " Ch:" << dec << channelNum[0] 
                 << " PE ID = 0x" << hex << pe_id_value
                 << " Venus type = " << pe_id_str
                 << endl;
        }
        ram_value[0] = drive; //block 0
        ram_value[1] = expect;
        ram_value[2] = drive;
        ram_value[3] = expect;
            
        // page register for OMNI 
        if (channelNum[0] < 48)
	        cscDirect->write (module, slot, 0x10, 0x0);      
        else
	        cscDirect->write (module, slot, 0x10, 0x1);      

        // read BI_DPIN96_ID
	    cscDirect->read  (module, slot, 0x0190, board); 	
        // write channel reg 
	    cscDirect->write (module, slot,0x800004,(board * 96) + channelNum[0]);
//        cout << "Channel = " << dec << (board * 96) + channelNum[0] << endl;

        ram_addr = CalRam; // 0xC01800
        for (ram_offset = 0, tg = 0; tg < Num_TGS; tg++){ //all 4 tgs
            for (block = 0; block < 4; block++){ // drv 1/0 cmp 1/0
                for (ram_index = 0; ram_index < 32; ram_index++){ 
                    // write TG_CAL_RAM
	                // cscDirect->write (module, slot, 0xC01800, value);
//                    cout << "CalRam Addr = 0x" << hex << ram_addr
                    //<< " CalRam Offset = 0x" << hex << ram_offset
                    //<< " Value = 0x" << hex << ram_value[block]
                    //<< endl;
	                cscDirect->write (module, slot, ram_addr, ram_value[block]);
                    ram_addr = CalRam + ((++ram_offset) << 2); 
                    // restore page
                 }
            }
        } 
	cscDirect->write (module, slot, 0x10, currentPage);
    }
}

void getBrdNum(unsigned long module, unsigned long slot, unsigned long &board)
{
    unsigned long currentPage;

    // save current page
	cscDirect->read  (module, slot, 0x10, currentPage); 	
    // page register for OMNI 
	cscDirect->write (module, slot, 0x10, 0x0);      
    // read BI_DPIN96_ID
	cscDirect->read  (module, slot, 0x0190, board); 	
    // restore page
	cscDirect->write (module, slot, 0x10, currentPage); 		
}


void getCalDir(string &dir_str)
{

    ostringstream str;
    const int STRLEN = 255;
    char host[STRLEN] = "";
    if (gethostname(host, STRLEN) !=0) strcpy (host, "unknownhost");
    if (getenv("DMD") == 0) {
        str << "/usr/dmd/current/system";
    } else {
        str << getenv("DMD");
    }
    str << "/cal";
    str << "/" << host;
    dir_str = str.str();
}

// get date str, if date = 0 then current date
void getCalDate(long int date, string &date_str)
{

    ostringstream str;
    struct timeval tv;
    char time_string[40];
    long int long_date;

    /* Obtain the time of day, and convert it to a tm struct. */

    if (date == 0)
    time(&long_date);
    else
        long_date = date;
    struct tm tmBuf;
    struct tm* ptm = localtime_r(&long_date, &tmBuf);
    /* Format the date and time in date(1) format. (TZ) */
    strftime (time_string, sizeof (time_string), "%a %b %e %H:%M:%S %Z %Y", ptm);

    str << time_string;
    date_str = str.str();
}
void AccalLDBD::dibu(AccalFunc func)
{
    switch (func) {
        case EdgeCal:
            ldbdS_Node(AccalLDBD::SW_ON); // close slot comp relay
            // dont really need the next 2 lines for this
            ldbdMux(AccalLDBD::SW_ON); // Phase det. mux 
            ldbdCalBus(AccalLDBD::SW_ON); // connec cal bus
            break;
        case PulseCal:
            ldbdS_Node(AccalLDBD::SW_ON); // close slot comp relay
            ldbdMux(AccalLDBD::SW_ON); // Phase det. mux
            ldbdCalBus(AccalLDBD::SW_ON); // connec cal bus
            break;
        case SlotCal:
            ldbdRefClk(AccalLDBD::SW_ON); // turn on refClk
            ldbdS_Node(AccalLDBD::SW_ON); // close slot comp relay
            ldbdMux(AccalLDBD::SW_ON); // Phase det. mux
            ldbdCalBus(AccalLDBD::SW_ON); // connec cal bus
            break;
    }
}

void AccalLDBD::dibu(AccalConx mode, AccalSw sel)
{

    // CSCDIBUPerSignalInterface* pCbit = cscTester->DIBU()->Signal(Cbit[10+slotNum]);

    switch (mode) {
        case PWR:
            ldbdPwr(sel);
            break;
        case S_NODE:
            ldbdS_Node(sel);
            break;
        case REFCLK:
            ldbdRefClk(sel);
            break;
        case CALBUS:
            ldbdCalBus(sel);
            break;
        case MUX:
            ldbdMux(sel);
            break;
        default:
            break;
    }
}
    
void AccalLDBD::ldbdPwr(AccalSw sel)
{
    switch (sel) {
        case SW_OFF:
            cout << "turn OFF P5V supplies" << endl; 
            cscTester->DIBU()->Signal("P5V")->turnOffSupply();
            cout << "turn OFF R5V supplies" << endl; 
            cscTester->DIBU()->Signal("R5V")->turnOffSupply();
            break;
        case SW_ON:
            cout << "turn On P5V supplies" << endl; 
            cscTester->DIBU()->Signal("P5V")->turnOnSupply(AUTO_OFF);
            cout << "turn On R5V supplies" << endl; 
            cscTester->DIBU()->Signal("R5V")->turnOnSupply(AUTO_OFF);
            break;
	case RLY_LDBD_ON:
            cout << "turn On 12V supplies" << endl; 
            cscTester->DIBU()->Signal("P12V")->turnOnSupply(AUTO_OFF);
            break;    
	case RLY_LDBD_OFF:
            cout << "turn Off 12V supplies" << endl; 
            cscTester->DIBU()->Signal("P12V")->turnOffSupply();
            break;    
        default:
            cout << "AccalLDBD::ldbdPWR error:" 
                 << sel
                 << endl; 
    }
}


void AccalLDBD::ldbdS_Node(AccalSw sel)
{
    vector<string> sigResourceName;
    unsigned long siteNum = 0;

    cscTester->SignalMap()->Signal("dp0_ch0_95")->getResourceNames(siteNum, sigResourceName);
    unsigned long slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    unsigned long moduleNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();

    //cbit N = module*10 + slot
    switch (sel) {
        case SW_OFF:
            cscTester->DIBU()->Signal(Cbit[10+slotNum+(10*moduleNum)])->turnOffCBits(); //node relay
            cout << "S-Node DISCONNECT " << dec 
                 << slotNum + (10*moduleNum)<< endl;
            cout << "Turn off " << Cbit[10+slotNum+(10*moduleNum)] << endl;
            break;
        case SW_ON:
            cscTester->DIBU()->Signal(Cbit[10+slotNum+(10*moduleNum)])->turnOnCBits(); //node relay
            cout << "S-Node CONNECT " << dec 
                 << slotNum + (10*moduleNum) << endl;
            cout << "Turn on " << Cbit[10+slotNum+(10*moduleNum)] << endl;
            break;
        default:
            break;
   }
}

void AccalLDBD::ldbdRefClk(AccalSw sel)
{
    switch (sel) {
        case SW_OFF:
            write_DIBU(0x1c0070,0x2);	
            cout << "Turn off DIBU CalRefClk" << endl;
            cscTester->DIBU()->Signal(Cbit[5])->turnOffCBits();
            cout << "Disable ref clk " << Cbit[5] << endl;
            break;
        case SW_ON:
            write_DIBU(0x1c0070,0x3);	
            cout << "Turn on DIBU CalRefClk" << endl;
            cscTester->DIBU()->Signal(Cbit[5])->turnOnCBits();
            cout << "Enable ref clk " << Cbit[5] << endl;
            break;
        default:
            break;
   }
}

void AccalLDBD::ldbdCalBus(AccalSw sel)
{
    vector<string> sigResourceName;
    unsigned long siteNum = 0;

    cscTester->SignalMap()->Signal("dp0_ch0_95")->getResourceNames(siteNum, sigResourceName);
    unsigned long slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    unsigned long moduleNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();

    unsigned long cbitSelect[4] = {8,9,62,63}; //cal connect cbits

    switch (sel) {
        case SW_OFF:
            cscTester->DIBU()->Signal("CAL_RELAY")->disconnect();
            cout << "Turn off DIBU CAL_RELAY" << endl; 
            cscTester->DIBU()->Signal(Cbit[cbitSelect[moduleNum]])->turnOffCBits();
            cout << "CAL BUS CONNECT " << Cbit[cbitSelect[moduleNum]] << endl;
            break;
        case SW_ON:
            cout << "Turn On DIBU CAL_RELAY" << endl; 
            cscTester->DIBU()->Signal("CAL_RELAY")->connect();
            cscTester->DIBU()->Signal(Cbit[cbitSelect[moduleNum]])->turnOnCBits();
               cout << "CAL BUS CONNECT " << Cbit[cbitSelect[moduleNum]]<< endl;
               break;
           default:
               break;
   }
}

void AccalLDBD::ldbdMux(AccalSw sel)
{
    vector<string> sigResourceName;
    unsigned long siteNum = 0;

    cscTester->SignalMap()->Signal("dp0_ch0_95")->getResourceNames(siteNum, sigResourceName);
    unsigned long slotNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getSlotNumber();
    unsigned long moduleNum = cscTester->SignalMap()->Resource(sigResourceName[0])->getChassisNumber();
    int j;
    unsigned long cbitOffset[4] = {0,50,54,58};

    // Phase det. mux
    switch (sel) {
        case SW_OFF:
        for (j =0; j < 4; j++){ //shift out the 4  bits
            cout << "Turn off " << Cbit[j+cbitOffset[moduleNum]] << endl;
            cscTester->DIBU()->Signal(Cbit[j+cbitOffset[moduleNum]])->turnOnCBits();
            }
            break;
        case SW_ON:
            for (j =0; j < 4; j++){ //shift out the 4  bits
                if ((slotNum >> j) & 0x1){ //test each bit
                    cscTester->DIBU()->Signal(Cbit[j+cbitOffset[moduleNum]])->turnOffCBits();
                    cout << "Turn on " << Cbit[j+cbitOffset[moduleNum]] << endl;
                }else{    
                    cout << "Turn off " << Cbit[j+cbitOffset[moduleNum]] << endl;
                    cscTester->DIBU()->Signal(Cbit[j+cbitOffset[moduleNum]])->turnOnCBits();
                }
            }
            break;
        default:
            break;
   }
}

bool AccalLDBD::isAccal3Ldbd()
{
    LdbdEeprom ldbd_eeprom;
    LoadBoardAccalEeprom AE;

    AE.read_Accal_Eeprom(LoadBoardAccalEeprom::RevDate, ldbd_eeprom);
    if (ldbd_eeprom.revision == 0x01){
        cout << "Calibration board: Accal3" << endl;
        return true;
    }else
        return false;
}

AccalLDBD::Accal3Type AccalLDBD::whatAccal3Ldbd()
{
    LdbdEeprom ldbd_eeprom;
    LoadBoardAccalEeprom AE;
    Accal3Type type;

    AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, ldbd_eeprom);
    switch (ldbd_eeprom.partNumber){
        case Accal3PnNative:
            type = Native;
            cout << "Calibration board: Accal3 : Native" << endl;
            break;
        case Accal3PnFT:
            type = FT;
            cout << "Calibration board: Accal3 : FT" << endl;
            break;
        case Accal3PnProbe:
            type = Probe;
            cout << "Calibration board: Accal3 : Probe" << endl;
            break;
        case Accal3PnD40:
            type = D40;
            cout << "Calibration board: Accal3 : D40" << endl;
            break;
        case Accal3PnDash20:
	    type = Dash20;
	    cout << "Calibration board: Accal3 : Dash20" << endl;
	    break;
        default:
            cout << "Calibration board: UNKNOWN" << endl;
        break;
    }
    return (type);
}

// enables synchronization the pattern start trigg and DIBU ref clk
// must be set BEFORE the patt burst to sync
void AccalLDBD::refClkSync(AccalSw sel)
{
    
    unsigned long value;
    bool oldDIBU_BI;

    // read DIBU BI version
    read_DIBU(0x4,value);

    if (value < 0x10500)
        oldDIBU_BI = true;
    else
        oldDIBU_BI = false;

    switch (sel) {
        case SW_OFF:
            cout << "dont know how to turn off refClkSync!!!!!!" << endl;
            break;
        case SW_ON:
            // dibu_trig0_to_stp0
            write_DIBU(0x1c0060,0xA1);	//set initial state of stp[0] high, leaving stp[1] low
         
            //first command to execute upon receiving trig[0]
            write_DIBU(0x800,0xC0070018); //load trig[0] addr reg with address of stp register
            //load trig[0] data reg to set stp[1:0] = 2'b10
            if (oldDIBU_BI == true)
                write_DIBU(0x400,0xA2);	 // old DIBU firmware
            else
                write_DIBU(0x1000,0xA2); // new DIBU firmware

            //second command to execute after completing the 1st command
            write_DIBU(0x804,0x40070018);	//load trig[0] addr reg with address of stp register
            //load trig[0] data reg to set stp[1:0] = 2'01
            if (oldDIBU_BI == true)
                write_DIBU(0x404,0xA1);	 // old DIBU firmware
            else
                write_DIBU(0x1004,0xA1); // new DIBU firmware
         
            write_DIBU(0xA0,0x11);	//arm on trigger 1

            break;
    }
}

void Calibrate::wrAccalType(AccalLDBD::Accal3Type type)
{

    const string& file = "/AccalInterfaceType";
    const string& file_ext = ".txt";
    string filename;
    string filedir;
    ofstream fout;

    getCalDir(filedir);

    filename = filedir + file + file_ext;

    fout.open(filename.data());
    if (!fout.is_open() ){
        cout << "Couldn't open file: " << filename << endl;
        fout.close();
    }else{
        fout << AccalTypeName[type] << endl;
        cout << "Saving file: " << filename << endl;
        fout.close();
    }
}

void Calibrate::rdAccalType(string& s)
{

    const string& file = "/AccalInterfaceType";
    const string& file_ext = ".txt";
    string filename;
    string filedir;
    ifstream fin;

    getCalDir(filedir);

    filename = filedir + file + file_ext;

    fin.open(filename.data());
    if (!fin.is_open() ){
        cout << "Couldn't open file: " << filename << endl;
        fin.close();
    }else{
        cout << "Reading file: " << filename << endl;
        fin >> s;
        fin.close();
    }
}

 bool valid_vcal_data( CalVernier &Vcal ){

   int omni_num, i;
   unsigned long prev,afta;
   vector <unsigned int>::iterator chnl_itr;

   //check for garbage data values
   for ( chnl_itr = chnls.begin(); chnl_itr != chnls.end(); chnl_itr++ ){//mk		
     for (i = 1; i < ( NumVernCalTaps - 1 ); i++ ) {
	 prev = Vcal.vdata[*chnl_itr][i-1].vCalRam;
	 afta = Vcal.vdata[*chnl_itr][i+1].vCalRam;
	 if ( ( prev == Vcal.vdata[*chnl_itr][i].vCalRam ) && ( afta == Vcal.vdata[*chnl_itr][i].vCalRam ) ){
	   cout << "Detected Corrupt Values" << endl;
	   return false;
	 }
     }
   }
   return true;
}
