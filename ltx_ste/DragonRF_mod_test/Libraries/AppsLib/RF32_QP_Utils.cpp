#include <UnisonDiag.h>
#include "TesterApi.h"
#include "StiUnits.h"
#include "DiagCommonSupport.h"
#include "RF32.h"
#include <iostream>
#include <iomanip>
using namespace std;
static BoolS  PowerOn = false;

static BoolS  QP_Receive_Tests_Debug = false;

TMResultS powerUp(BoolS ForcePowerUp, BoolS PauseForCPLD)
{
    TMResultS       TestResult        = TM_PASS;
        if(!PowerOn  || ForcePowerUp)
        {
                RFDIAG.SetIFMatrix	(4,1,1,0,1);     //Power for +11.5V, +5V, & -7.5V
                RFDIAG.SetIFMatrix	(4,2,2,0,1);    // 
                RFDIAG.SetIFMatrix	(4,3,3,0,1);   //
                TIME.Wait(1sec);
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                if(PauseForCPLD)
                {
                        cout << "Power Turned on to Allow Programming of CPLD and ewrite" << endl;
                        StringS OperatorString = "Please Program The Module CPLD\n -- When Programming is Complete, Hit Enter to Continue";
                        BoolS PrevQuit = false;
                        if(ContinueMessagePrompt(OperatorString, false, PrevQuit))
                        {
                                cout << "Powering Down to Hardware Reset CPLD" << endl;
                                RFDIAG.DisconnectIFMatrixOutput (4, 1);   //Power Down MSB Fixture
                                RFDIAG.DisconnectIFMatrixOutput (4, 2);
                                RFDIAG.DisconnectIFMatrixOutput (4, 3);  
                                TIME.Wait(1sec);
                                cout << "Powering Up to Hardware Reset CPLD" << endl;
                                RFDIAG.SetIFMatrix	(4,1,1,0,1);     //Power for +11.5V, +5V, & -7.5V
                                RFDIAG.SetIFMatrix	(4,2,2,0,1);    // 
                                RFDIAG.SetIFMatrix	(4,3,3,0,1);   //
                                TIME.Wait(1sec);
                        }
                }
               // RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_REGISTERS|RF_DEBUG_TRACE|RF_DEBUG_INFO));
                UnsignedS BrickNum = RFDIAG.ProbeTestModule ();  // Is module present?
                RFDIAG.SetDebug(RF_DEBUG_OFF);
                
                if (BrickNum != 0)
                        {
                        
                        cout << "DUT Power turned ON ", cout << endl;
                        PowerOn = true;
                        
                       if (PauseForCPLD) {
                        // cout << "Enabling DUT Power --  Wait 30 seconds for Warmup", cout << endl;

                        TIME.Wait(1.0sec); }
		 				     else {
                        cout << "Enabling DUT Power --  Wait 30 seconds for Warmup", cout << endl;
                        TIME.Wait(30.0sec);}
                        }
                
                else {
                        RFDIAG.DisconnectIFMatrixOutput (4, 1);   //Power Down MSB Fixture
                        RFDIAG.DisconnectIFMatrixOutput (4, 2);
                        RFDIAG.DisconnectIFMatrixOutput (4, 3); 
                        cout << "RF Module Not Found", cout << endl;
                        cout << "DUT Power turned OFF ( from powerUp function)", cout << endl;
                        TestResult        = TM_FAIL;
                        }
         }
         else
         {
                       cout << "DUT Power Already ON", cout << endl;
         }
 return TestResult;              
}

UnsignedS GetUserInputPowerdown(StringS OperatorString)
// Returns 0 when Continue with Power On
// Returns 1 when Power Off & Quit
// Returns 2 when Quit & Leave Power On
{
	StringS 	MyReturnString;
	UnsignedS	ContinueStatus = 0;
        
	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	cout << endl << OperatorString << endl;
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		cout<<"Program Quit by Operator";
		ContinueStatus = 1;
	}
	
	if(MyReturnString == "c" || MyReturnString == "C")
	{
		ContinueStatus = 2;
	}
   	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	return ContinueStatus;
}


TMResultS ContinueTests_or_PowerDown()
{
	TMResultS Test_Result = TM_FAIL;

	StringS CommandString = "Hit Enter to Continue with ModTest Program \nHit 'C' to Leave Power ON and Exit Program or,\nHit 'Q' To Turn off Power and Exit";
	TMResultS           tst_rslt        = TM_FAIL;

	UnsignedS PowerDownUserInput = GetUserInputPowerdown(CommandString);
	if (!PowerDownUserInput)
	{
		tst_rslt = TM_PASS;
		cout << endl;
		cout << "Continuing with DUT Power ON", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 1)
	{
		tst_rslt = TM_FAIL;
		RFDIAG.DisconnectIFMatrixOutput (4, 1);   //Power Down MSB Fixture
		RFDIAG.DisconnectIFMatrixOutput (4, 2);
		RFDIAG.DisconnectIFMatrixOutput (4, 3);  
		PowerOn = false;
		cout << endl;
		cout << "DUT Power turned OFF", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 2)
	{
		tst_rslt = TM_FAIL;
		cout << endl;
		cout << "Return Fail & Leaving Power On", cout << endl;
		cout << endl;
	}
                        
	TIME.Wait(100msec);  
	return tst_rslt;              
}

void QP_Get_LO_Settings(
        FloatS 	RF_Freq, 
        FloatS 	IF_Freq, 
        FloatS 	&LO_Freq,
        FloatS 	&LO_Level,
		BoolS  	&LOLowFreq
		)
{
	FloatS LOLowFreqMode_MaxFreq = 4.0e9;
	FloatS GenMaxFreq = 6.0e9;
	FloatS MaxRF_Freq_For_HighSideLO = GenMaxFreq - 100e6;

	LO_Freq = 0.0;
	LO_Level = -1.0;   // -1.0dBm for 10MHz to < 200MHz
	BoolS  HighSideLO = true;  
	BoolS LOLowFreqMode = true;

	LO_Freq = RF_Freq + IF_Freq;

	if (RF_Freq > MaxRF_Freq_For_HighSideLO)
	{
		HighSideLO = false;
		LO_Freq = RF_Freq - IF_Freq;
	}
	if(LO_Freq < LOLowFreqMode_MaxFreq)
        LOLowFreqMode = true;
	else
		LOLowFreqMode = false;

	if (LO_Freq >= 200.0e6)
	{
		LO_Level = -10.0;
	}
	if (LO_Freq >= 500.0e6)
	{
		LO_Level = -15.0;
	}
	if (LO_Freq >= 2000.0e6)
	{
		LO_Level = -12.0;
	}
	if (LO_Freq >= 3000.0e6)
	{
		LO_Level = -7.0;
	}
	if (LO_Freq >= 4400.0e6)
	{
		LO_Level = -10.0;
	}
	if (LO_Freq >= 6000.0e6)
	{
		LO_Level = -5.0;
	}
	if (LO_Freq >= 7000.0e6)
	{
		LO_Level = 0.0;
	}

	LOLowFreq = LOLowFreqMode;

//	if(IntS LO_DebugLevel = 0)    HAVING THIS LINE OF CODE IN UNCOMMENTED PREVENTS ALL FUNCTIONS IN THIS FILE FROM BEING LOADED IN THE TESTTOOL
	if(QP_Receive_Tests_Debug)
	{
		cout << "       IF Freq = " << IF_Freq << endl;
		cout << "       LO Freq = " << LO_Freq << endl;
		cout << "      LO Level = " << LO_Level << endl;
		cout << " LOLowFreqMode = " << LOLowFreq << endl;
		cout << "    HighSideLO = " << HighSideLO << endl;
	}

	return ;
}


TMResultS QPMonitor(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum, BoolS Eeprom)
{
	UnsignedS TNum = TESTNUM_QP_DIAGNOSTICS;
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = ""; 
    
	BoolS		DiagBIN = true;
	StringS		TestString = "";
	FloatS		LowLim = -1000.0;
	FloatS		HighLim = 1000.0;
  StringS   NewPAString = "30";
  
    
   
    UnsignedS BRICK, PORT;
    BRICK = Globals::GetBrick();
    PORT = Globals::GetModule();

	RF_ModTest_Reset_RF32Tester();
	TIME.Wait(100msec);

        ModulePartNum = Globals::GetPartNum();
        ModuleVariantNum = Globals::GetBoardVer();
        ModuleBoardRev = Globals::GetBoardRev();
        ModuleSerialNum = Globals::GetSerialNum();
        FloatS Variation = CONV.StringToFloat(ModuleVariantNum);

	cout << endl;
	cout << "   Module Part Number: [" << ModulePartNum << "]" << endl;
	cout << "       Module Version: [" << ModuleVariantNum << "]" << endl;
	cout << "      Module Revision: [" << ModuleBoardRev << "]" << endl;
	cout << " Module Serial Number: [" << ModuleSerialNum << "]" << endl;
	cout << endl;
if(Eeprom)
    return UTL_VOID;
    
    
 	FloatS Freq = 1.0e9;
	FloatS PowerLevel = -100.0;
	StringS	ModulePort = "";
	UnsignedS RFSrcPortNum = 0; 
	PinML RFSrcPort;   
    
    RFSrcPort = Globals::GetTesterPortPin("J7");
 
 
 
    RF.DefineSetup("QPMonitor",RFSrcPort, RF_SOURCE_CW,RF_DEFAULT_MODE); //RF_GEN_SPLIT
    RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
                
            }
    RF.SetSource(RFSrcPort, PowerLevel, Freq);  //Changed 3/2/12 bring
    TIME.Wait(25msec);         

	FloatS MeasValue = 0.0;
	cout << "Testing Detectors with No RF Power Applied:" << endl;

	LowLim = 2.0;
	HighLim = 2.25;
    MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_1);
	TestString = "   SRC INPUT A    RF_PORT_DETECTOR_1";
    	//TestString = "   PA OUT         RF_PORT_DETECTOR_3";

  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
    
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "SRC INPUT A", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_2);
	TestString = "   SRC INPUT B    RF_PORT_DETECTOR_2";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "SRC INPUT B", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_3);
	TestString = "   PA OUT         RF_PORT_DETECTOR_3";
   DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum); 
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "PA OUT", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_4);
	TestString = "   LO INPUT       RF_PORT_DETECTOR_4";
   DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "LO INPUT", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_5);
	TestString = "   IF             RF_PORT_DETECTOR_5";
   DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "IF", 0, 1, SITE1);

	LowLim = 15.0;
	HighLim = 40.0;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_TEMP_1);
	TestString = "   TEMP @ DET_1  RF_PORT_TEMP_1";
   DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);   
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "TEMP @ DET_1", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_TEMP_2);
	TestString = "   TEMP @ DET_2   RF_PORT_TEMP_2";
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "TEMP @ DET_2", 0, 1, SITE1);
 DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);
 
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_TEMP_3);
	TestString = "   TEMP @ DET_3   RF_PORT_TEMP_3";
   DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum); 
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "TEMP @ DET_3", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_TEMP_4);
	TestString = "   TEMP @ DET_4   RF_PORT_TEMP_4";
  DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "TEMP @ DET_4", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_TEMP_5);
	TestString = "   TEMP @ DET_5   RF_PORT_TEMP_5";
	DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);
    //DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "TEMP @ DET_5", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_ANA_TEMP_LNA);
	TestString = "   RF_PORT_ANA_TEMP_LNA                              ";
  DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_deg_C, "", 0, 1, SITE1);
  
  if (Variation >= 30.0){
   // if (ModuleVariantNum == NewPAString){
	    LowLim = 0.265;
	    HighLim = 0.295;} 
    else{
      LowLim = 0.170;
	    HighLim = 0.190; }
        
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_VDD_PA_I);
	TestString = "   SRC PA(U24) DRAIN CURRENT       RF_PORT_VDD_PA_I";
   DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "SRC PA(U24) DRAIN CURRENT", 0, 1, SITE1);
//***************************
StringS1D       Headers(1);
    Headers[0]      = "Bias Current";
FloatS2D PaBias(1,1,0);
 PaBias = MeasValue ;
StringS OutputFileName = Globals::GetSavePath()+ "QPPaBias" +  "_" + Globals::GetSerialNum()+ ".txt";
WriteSVArray(PaBias, Headers, OutputFileName);
//***************************
	LowLim = 0.08;
	HighLim = 0.100; //Changed limits. We are setting digipot to get ~90mA
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_VDD_LO);
	TestString = "   HIGH BAND LO AMP(U1000) DRAIN CURRENT    RF_PORT_VDD_LO";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);    
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "HIGH BAND LO AMP(U1000) DRAIN CURRENT", 0, 1, SITE1);

	LowLim = 0.300;
	HighLim = 0.400;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P10V_LNA);
	TestString = "   NBB-400's in RF PATH -  BIAS CURRENT     RF_PORT_P10V_LNA";
  DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "NBB-400's in RF PATH -  BIAS CURRENT", 0, 1, SITE1);

	LowLim = 0.100;
	HighLim = 0.200;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P10V_IF);
	TestString = "   GALI-74's in IF PATH -  BIAS CURRENT     RF_PORT_P10V_IF";
  DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "GALI-74's in IF PATH -  BIAS CURRENT", 0, 1, SITE1);

	LowLim = 0.100;
	HighLim = 0.200;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P10V_LO);
	TestString = "   NBB-400's in LO PATH -  BIAS CURRENT     RF_PORT_P10V_LO";
  DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "NBB-400's in LO PATH -  BIAS CURRENT", 0, 1, SITE1);

	LowLim = 2.5;
	HighLim = 2.9;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P2_75V);
	TestString = "                          RF_PORT_P2_75V";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);    
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_A, "", 0, 1, SITE1);

	LowLim = 4.9;
	HighLim = 5.1;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P5V);
	TestString = "   VOLTAGE REGULATOR       RF_PORT_P5V";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "VOLTAGE REGULATOR", 0, 1, SITE1);

	LowLim = 3.2;
	HighLim = 3.4;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P3_3V_B2);
	TestString = "   3.3V VOLTAGE REGULATOR - BANK 2   RF_PORT_P3_3V_B2";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);   
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "3.3V VOLTAGE REGULATOR - BANK 2", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P3_3V_B3);
	TestString = "   3.3V VOLTAGE REGULATOR - BANK 3   RF_PORT_P3_3V_B3";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "3.3V VOLTAGE REGULATOR - BANK 3", 0, 1, SITE1);

	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_P3_3V_B4);
	TestString = "   3.3V VOLTAGE REGULATOR - BANK 4   RF_PORT_P3_3V_B4";
   DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);   
	//DiagBIN &= StiTesterApi::DLog(TNum++, TestString, MeasValue, LowLim, HighLim, U_V, "3.3V VOLTAGE REGULATOR - BANK 4", 0, 1, SITE1);

/**************************
	FloatS Freq = 1.0e9;
	FloatS PowerLevel = -10.0;
	StringS	ModulePort = "";
	UnsignedS RFSrcPortNum = 0; 
	PinML RFSrcPort;
***************************/
	Freq = 1.0e9;
	PowerLevel = -10.0;

	cout << StringS("Testing Detectors @ " + FloatS(Freq/1.0e6).GetText() + "MHz, " + PowerLevel.GetText() + "dBm") << endl <<endl;

	ModulePort = "J7";
	LowLim = 2.0;
	HighLim = 2.25;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_1);
	TestString = "   RF_PORT_DETECTOR_1, SRC A INPUT POWER OFF";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  

  /******************************************************
  RFSrcPort = Globals::GetTesterPortPin("J7");
 
 
 
    RF.DefineSetup("QPMonitor",RFSrcPort, RF_SOURCE_CW,RF_DEFAULT_MODE); //RF_GEN_SPLIT
    RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
************************************************/
    RF.SetSource(RFSrcPort, PowerLevel, Freq);  //Changed 3/2/12 bring
    TIME.Wait(25msec);
        

	RFDIAG.SetPortSrcInput(
		BRICK,
		PORT,
		RF_PORT_SRC_MODE_ISOLATED,         // Source Input Mode
		0.0, 						// Input DSA
		false);                   	// Pre-Amp Gain

	LowLim = 0.9;
	HighLim = 1.1;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_1);
	TestString = "   RF_PORT_DETECTOR_1, SRC INPUT A @ " + Freq.GetText() + " RF POWER APPLIED";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);   

    RFDIAG.ResetPort(BRICK, PORT);


	ModulePort = "J8";
	LowLim = 2.0;
	HighLim = 2.25;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_2);
	TestString = "   RF_PORT_DETECTOR_2, SRC B INPUT POWER OFF";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);   

    RFSrcPort = Globals::GetTesterPortPin(ModulePort);
    RF.DeleteSetup("QPMonitor");
    RF.DefineSetup("QPMonitor",RFSrcPort, RF_SOURCE_CW,RF_DEFAULT_MODE);
    RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
    RF.SelectSetup("QPMonitor");
    RF.SetSource(RFSrcPort, PowerLevel, Freq);  

    TIME.Wait(25msec);


	RFDIAG.SetPortSrcInput(
		BRICK,
		PORT,
		RF_PORT_SRC_MODE_ISOLATED,         // Source Input Mode
		0.0, 						// Input DSA
		false);                   	// Pre-Amp Ga

	LowLim = 0.9;
	HighLim = 1.1;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_2);
	TestString = "   RF_PORT_DETECTOR_2, SRC B INPUT @ " + Freq.GetText() +" RF POWER APPLIED";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);     

	RFDIAG.ResetPort(BRICK, PORT);


	ModulePort = "J7";
	LowLim = 2.0;
	HighLim = 2.25;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_3);
	TestString = "   RF_PORT_DETECTOR_3, SRC B INPUT POWER OFF  - PA DETECTOR,  NO POWER ";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);      

    RFSrcPort = Globals::GetTesterPortPin(ModulePort);
    RF.DeleteSetup("QPMonitor");
    RF.DefineSetup("QPMonitor",RFSrcPort, RF_SOURCE_CW,RF_DEFAULT_MODE);  //RF_DEFAULT_MODE
    RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
    RF.SelectSetup("QPMonitor");
 
    RF.SetSource(RFSrcPort, PowerLevel, Freq); 



    TIME.Wait(25msec);

	RFDIAG.SetPortSrcInput(
		BRICK,
		PORT,
		RF_PORT_SRC_MODE_A,         // Source Input Mode
		0.0, 						// Input DSA
		false);                   	// Pre-Amp Gain

	//LowLim = 1.1;
	LowLim = 0.9;  // change for new PA
	HighLim = 1.2;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_3);
	TestString = "   RF_PORT_DETECTOR_3, SRC A INPUT @ " + Freq.GetText() +" PA DETECTOR, RF POWER APPLIED" ;
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);    

	RFDIAG.ResetPort(BRICK, PORT);

	ModulePort = "J6";
	LowLim = 2.0;
	HighLim = 2.25;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_4);
	TestString = "   RF_PORT_DETECTOR_4, LO INPUT POWER OFF";
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);    

    RFSrcPort = Globals::GetTesterPortPin(ModulePort);
    RF.DeleteSetup("QPMonitor");
    RF.DefineSetup("QPMonitor",RFSrcPort, RF_SOURCE_CW,RF_DEFAULT_MODE);  //RF_DEFAULT_MODE
    RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
    RF.SelectSetup("QPMonitor");
    RF.SetSource(RFSrcPort, PowerLevel, Freq); 


	TIME.Wait(25msec);

	LowLim = 0.9;
	HighLim = 1.2;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_4);
	TestString = "   RF_PORT_DETECTOR_4, LO INPUT POWER @ " + Freq.GetText()+ " RF POWER APPLIED" ;
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  

	RF_ModTest_Reset_RF32Tester();
	RFDIAG.ResetPort(BRICK, PORT);

	TIME.Wait(25msec);

	ModulePort = "J1";
	LowLim = 2.0;
	HighLim = 2.25;
	MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_5);
	TestString = "   RF_PORT_DETECTOR_5, RF POWER OFF - IF DET, NO POWER @ " + ModulePort;
  DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);  
	

	FloatS	LO_Level = -200.0;
	FloatS  LO_Freq = 0.0;
	BoolS	LOLowFreq = true;
	QP_Get_LO_Settings(Freq, 1.101e6, LO_Freq, LO_Level, LOLowFreq);

	PinM LOPort;
  PinML RFSrcPorts;
	LOPort = Globals::GetTesterPortPin("J6");
  RFSrcPorts =Globals::GetTesterPortPins("J1,J2,J3,J4");
    
        RF.DeleteSetup("QPMonitor");
        RF.DefineSetup("QPMonitor",RFSrcPorts,RF_SOURCE_CW,RF_GEN_SPLIT);
        RF.DefineSetup("QPMonitor",LOPort, RF_SOURCE_CW,RF_DEFAULT_MODE);
      
        RF.ResolveSetup("QPMonitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
	RF.SelectSetup("QPMonitor");
 
	TIME.Wait(25msec); 
    
    
    RF.SetSource(LOPort, LO_Level, LO_Freq);

  
   
	StringS1D ModulePortMap(4,"");
	ModulePortMap[0] = "J1";
	ModulePortMap[1] = "J4";
	ModulePortMap[2] = "J2";
	ModulePortMap[3] = "J3";
   


	for (UnsignedS ModulePortNum = 1; ModulePortNum <=4; ++ModulePortNum)
    
	{
		ModulePort = ModulePortMap[ModulePortNum-1];
	
		RFSrcPort = Globals::GetTesterPortPin(ModulePort);

		PowerLevel = 18.0;   //  40.0;
       

	RF.SetSource(RFSrcPort,PowerLevel , Freq);
		RFDIAG.SetPortRcv (
										BRICK,
										PORT,
										ModulePortNum,                              		// RF DUT Port
										RF_PORT_RCV_MODE(RF_PORT_RCV_MODE_SCALAR) ,       // Scalar or Vector
										0.0,                                // Output DSA
										true,                                  // LNA1                    
										true,                                  // LNA2
										RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
										false,                                  // LNA3
										false,                                  // LOTerminated
										LOLowFreq,                              // LOFrequency
										RF_PORT_DIPLEXER_7MHZ,                  // IFDiplexer    
										0.0,                                    // IFDSA
										RF_PORT_FILTER_BP_1MHZ);                // IFFilter

		TIME.Wait(50msec);
	
		LowLim = 0.60;
		HighLim = 0.90;
		MeasValue = RFDIAG.ReadPortMonitor(BRICK, PORT, RF_PORT_DETECTOR_5);
		TestString = "   RF_PORT_DETECTOR_5, RF POWER ON - IF DET, RF POWER ON " + ModulePort;
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum); 
    

	}
    
  RF.SetSource(LOPort, -100.0, LO_Freq);
	RFDIAG.ResetPort (BRICK,  PORT);

	RF_ModTest_Reset_RF32Tester();

	TIME.Wait(100msec);

    TMResultS           tst_rslt        = TM_FAIL;

	        
        
   if (Test_Failed == true)
        tst_rslt= TM_FAIL;    
    else
        tst_rslt= TM_PASS;      
        
        

	return tst_rslt;
}
//TMResultS QPCalPA(BoolS DebugMode, BoolS PA, BoolS LOAmp, BoolS newPA)
TMResultS QPCalPA(BoolS DebugMode, BoolS PA, BoolS LOAmp)
//void QPCalPA(BoolS DebugMode, BoolS PA, BoolS LOAmp)
{
// Debug Mode should normally always be true, otherwise it is not known if PA is calbrated
// Need to add pass/fail logic here to determine if PA is calibrated
    UnsignedS TNum = TESTNUM_QP_AMP_CAL;
    
    BoolS		                DiagBIN = true;
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = ""; 
    FloatS                  LowLim;
    FloatS                  HighLim;
    StringS                 NewPAString ="30";

    UnsignedS Brick, Module;
    Brick = Globals::GetBrick();
    Module = Globals::GetModule();
    StringS ModuleVariantNum = Globals::GetBoardVer();
    FloatS Variation = CONV.StringToFloat(ModuleVariantNum);
    
    if (Variation >= 30.0){
    // if (ModuleVariantNum == NewPAString){
	    LowLim = 0.265;
	    HighLim = 0.295;} 
    else{
      LowLim = 0.170;
	    HighLim = 0.190; }

  //  DLOG.Text("");
   // if(!newPA){
   //     LowLim = 0.170;
   //     HighLim = 0.190;}
 //   else{
  //      LowLim = 0.265;   // limits for -30 port module new PA
  //      HighLim = 0.295;}
    
    FloatS MeasValue = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_PA_I);
    StringS TestString = "                                     RF_PORT_VDD_PA_I";
    //StiTesterApi::DLog(0, TestString, MeasValue, LowLim, HighLim, U_A, "SRC PA(U24) DRAIN CURRENT", 0, 1, SITE1);
    //DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, TNum++); 
    
    DLOG.Text("");
    DLOG.Text("");


    //StringS OperatorString  = "\n\nReady to Calibrate Quad-Port PA Bias Current\nHit Enter to Continue Calibration, or \n Hit Q to Skip";

    StringS OperatorString  = "\n\nReady to Calibrate Quad-Port PA Bias Current and LO Amp Drain Current (U1000)\nHit Enter to Continue Calibration, or \n Hit Q to Skip";
    BoolS UserQuit = false;
    if(ContinueMessagePrompt(OperatorString, false, UserQuit))
    {
    if (PA) {
    
        if(DebugMode)	RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_REGISTERS|RF_DEBUG_INFO|RF_DEBUG_TRACE));
	        //Calibrate Triquint PA
	        RFDIAG.CalibratePA(Brick, Module,RF_PORT_DIG_POT_1_CH_1);
            //RFDIAG.CalibratePA(Brick, Module); 
        if(DebugMode)	RFDIAG.SetDebug(RF_DEBUG_OFF);
        }
    if (LOAmp) {
   
        if(DebugMode)	RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_REGISTERS|RF_DEBUG_INFO|RF_DEBUG_TRACE));
	        //Calibrate LO Amp U1000
	        RFDIAG.CalibratePA(Brick, Module,RF_PORT_DIG_POT_2_CH_1);
        if(DebugMode)	RFDIAG.SetDebug(RF_DEBUG_OFF);
        }   
    }

    DLOG.Text("");
    MeasValue = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_PA_I);
    //StiTesterApi::DLog(0, TestString, MeasValue, LowLim, HighLim, U_A, "SRC PA(U24) DRAIN CURRENT", 0, 1, SITE1);
    TestString = "   Power AMP(U24) DRAIN CURRENT  RF_PORT_VDD_PA_I ";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum); 
    MeasValue = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_LO);
	  TestString = "   HIGH BAND LO AMP(U1000) DRAIN CURRENT    RF_PORT_VDD_LO";
    DLOG.Value(MeasValue, 0.08, 0.10, " A", TestString, bin, Test_Failed, ++TNum); 
    
        TMResultS           tst_rslt        = TM_FAIL;

	
        
  if (Test_Failed == true)
        tst_rslt= TM_FAIL;    
    else
        tst_rslt= TM_PASS;        
        

	return tst_rslt;
    
    //return;
}


TMResultS QPCalPA_byModule(FloatS& Drain_Current, UnsignedS Brick, UnsignedS Module, BoolS DebugMode)
{
// Debug Mode should normally always be true, otherwise it is not known if PA is calbrated
// Need to add pass/fail logic here to determine if PA is calibrated

    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";

    if(DebugMode)	RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_REGISTERS|RF_DEBUG_INFO));
	 RFDIAG.CalibratePA(Brick, Module);
	 if(DebugMode)	RFDIAG.SetDebug(RF_DEBUG_OFF);

    Drain_Current = 0.0;

	FloatS LLIM = 0.175;
	FloatS HLIM = 0.185;
	Drain_Current = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_PA_I);

    DLOG.Value(Drain_Current, LLIM, HLIM, "A", "SRC PA(U24) DRAIN CURRENT", bin, Test_Failed);

    TMResultS           tst_rslt        = TM_FAIL;

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port PA Bias Calibration ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");

    return TestResult;
}


BoolS QPBenchDiagnostics(FloatS OutputDSA) 
/*
AEL:  This function is intended to be used with the debugger
        while using manual bench equipment to test a quad port module
        set a breakpoint at the beginning of the function and then move
        the execution pointer to the mode you want to enable on the module
*/
{
        TIME.Wait(0.0);
        UnsignedS Brick, Module;
        Brick = Globals::GetBrick();
        Module = Globals::GetModule();
        
        UnsignedS       RecvPort = 0;
        RecvPort = 1;
        
        FloatS IF_DSA;  //, OutputDSA;
        IF_DSA = 0.0;       //IF DSA, for QP module this is DSA_7 (U86)
        OutputDSA = 0.0;    //Output DSA, for QP module this is DSA_1-4 depending on RecvPort

		RFPortRcvModeS		QPRecvMode;
		QPRecvMode = RF_PORT_RCV_MODE_ISOLATED;
		QPRecvMode = RF_PORT_RCV_MODE_SCALAR;
		QPRecvMode = RF_PORT_RCV_MODE_INCIDENT;
		QPRecvMode = RF_PORT_RCV_MODE_REFLECTED;
		QPRecvMode = RF_PORT_RCV_MODE_SOURCE;

		QPRecvMode = RF_PORT_RCV_MODE_SCALAR;

		BoolS Gain1,Gain2,Gain3;
        Gain1 = false;    //  Receiver LNA 1 gain state(on or bypass) U41, U47, U51, U4 depending on RecvPort
        Gain2 = false;    //  Receiver LNA 2 gain state(on or bypass) U56
        Gain3 = false;    //  Receiver LNA 1 gain state(on or bypass) U72

        RFPortDiscriminatorS  QPDiscrim;
		QPDiscrim =  RF_PORT_DISCRIMINATOR_3_2GHZ;
		QPDiscrim =  RF_PORT_DISCRIMINATOR_1_6GHZ;
		QPDiscrim =  RF_PORT_DISCRIMINATOR_BYPASS;

		BoolS	QPLOTerm = false;

		BoolS	QPLOLowFreq;
		QPLOLowFreq = false;
		QPLOLowFreq = true;

		RFPortDiplexerS		QPDiplexer;

		QPDiplexer = RF_PORT_DIPLEXER_7MHZ;
		QPDiplexer = RF_PORT_DIPLEXER_50MHZ;
		QPDiplexer = RF_PORT_DIPLEXER_200MHZ;
		QPDiplexer = RF_PORT_DIPLEXER_BYPASS;

		RFPortFilterS		QPIF_Filter;

		QPIF_Filter = RF_PORT_FILTER_BP_1MHZ;
		QPIF_Filter = RF_PORT_FILTER_LP_25MHZ;
		QPIF_Filter = RF_PORT_FILTER_LP_50MHZ;
		QPIF_Filter = RF_PORT_FILTER_LP_100MHZ;
		QPIF_Filter = RF_PORT_FILTER_LP_200MHZ;
		
        RFDIAG.SetPortRcv (
                Brick,
                Module,
                RecvPort,                               // RFDUTPORT
                QPRecvMode,								// Scalar or Vector
                OutputDSA,                              // Output DSA
                Gain1,                                  // LNA1                    
                Gain2,                                  // LNA2
                QPDiscrim,           					// Discriminator    
                Gain3,                                  // LNA3
                QPLOTerm,                               // LOTerminated
                QPLOLowFreq,                            // LOFrequency
                QPDiplexer,                  			// IFDiplexer    
                IF_DSA,                                 // IFDSA
                QPIF_Filter								// IFFilter
				);                
                
		FloatS InputDSA;
		InputDSA = 0.0;       //Source Input DSA, for QP module this is DSA_5(U3) or DSA_6 (U9) depending on Source A or B selected
		OutputDSA = 0.0;

        RFPortSrcModeS QPSourceInputMode;
		QPSourceInputMode = RF_PORT_SRC_MODE_ISOLATED;
		QPSourceInputMode = RF_PORT_SRC_MODE_A;
		QPSourceInputMode = RF_PORT_SRC_MODE_B;

		Gain1 = false;

		UnsignedS QPSourcePort;
		QPSourcePort = 1;

		RFDIAG.SetPortSrc(
			Brick,
			Module,
			QPSourceInputMode,
			InputDSA,
			Gain1,
			QPSourcePort,
			OutputDSA
			);

		TIME.Wait(0.0);

		RFDIAG.ResetPort (Brick, Module);

		TIME.Wait(0.0);

		return false;
}

