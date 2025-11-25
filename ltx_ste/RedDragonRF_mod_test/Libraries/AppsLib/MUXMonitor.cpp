#include <UnisonDiag.h>

#include "RF32.h"

//#include "mathConstants.h"

#include "DiagCommonSupport.h"    //New include files from Jim/Aaren
//#include <iostream>
//#include <iomanip>
//#include "TesterApi.h"
//#include "StiUnits.h"
#include <iostream>
#include <iomanip>
using namespace std;



TMResultS MUXMonitor(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS 		bin = "Fail";
    UnsignedS       TNum = TESTNUM_MUX_DIAGNOSTICS;
    
    UnsignedS BRICK =  Globals::GetBrick(); //4;
    UnsignedS MUX = Globals::GetModule(); //1;
    RFDIAG.ResetMux (BRICK, MUX);
    
    ModulePartNum = Globals::GetPartNum();
    ModuleVariantNum = Globals::GetBoardVer();
    ModuleBoardRev = Globals::GetBoardRev();
    ModuleSerialNum = Globals::GetSerialNum();
        
    cout<< endl;
    cout << "   Module Part Number: [" << ModulePartNum << "]" << endl;
    cout << "       Module Version: [" << ModuleVariantNum << "]" << endl;
    cout << "      Module Revision: [" << ModuleBoardRev << "]" << endl;
    cout << " Module Serial Number: [" << ModuleSerialNum << "]" << endl;
    cout << endl;
    
//    srcPort1 		= Globals::GetPort("J5"); //RF_PORT2;												
//    srcPort2 		= Globals::GetPort("J8"); //RF_PORT8;
    
    //RFDIAG.ResetMux (BRICK, MUX);
    
    FloatS MonitorValue;
    
    RF_ModTest_Reset_RF32Tester();
    
    RF.SetQuietMode(false);
    
    StringS MUX_Input1 = "J6";
    StringS MUX_Input2 = "J8";
    PinM Source_Port1 = Globals::GetTesterPortPin(MUX_Input1);
    PinM Source_Port2 = Globals::GetTesterPortPin(MUX_Input2);
    
    RF.DeleteSetup("Monitor");
    RF.DefineSetup("Monitor",Source_Port1,RF_SOURCE_CW,RF_DEFAULT_MODE);  
    RF.DefineSetup("Monitor",Source_Port2,RF_SOURCE_CW,RF_DEFAULT_MODE);
    RF.ResolveSetup("Monitor");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
					RF.SelectSetup("Monitor"); 
    
     
    DLOG.Text("\nTesting Diagnostic Monitors:");
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_TEMP_1);
    DLOG.Value(MonitorValue, 15.0, 45.0, "Deg C", "RF_MUX_TEMP_1", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_TEMP_2);
    DLOG.Value(MonitorValue, 15.0, 45.0, "Deg C", "RF_MUX_TEMP_2", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_P10V);
    DLOG.Value(MonitorValue, 0.280, 0.320, "A", "RF_MUX_P10V", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_P3_3V_B1);
    DLOG.Value(MonitorValue, 3.2, 3.40, "V", "RF_MUX_P3_3V_B1", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_P3_3V_B2);
    DLOG.Value(MonitorValue, 3.2, 3.40, "V", "RF_MUX_P3_3V_B2", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_P3_3V_B3);
    DLOG.Value(MonitorValue, 3.2, 3.40, "V", "RF_MUX_P3_3V_B3", bin, Test_Failed, ++TNum);
    
    DLOG.Text("\nTesting Detectors with No RF Power Applied");
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_1);
    DLOG.Value(MonitorValue, 2.0, 2.4, "V", "RF_MUX_DETECTOR_1", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_2);
    DLOG.Value(MonitorValue, 2.0, 2.4, "V", "RF_MUX_DETECTOR_2", bin, Test_Failed, ++TNum);
    
    FloatS Freq = 1000.0e6;
    FloatS Level = -10.0;
    DLOG.Text("\nTesting Detectors with RF Signal of " + (Freq/1.0e6).GetText() + "MHz  @ " + Level.GetText() + "dBm");

    //StringS MUX_Input = "J5";
    //PinM Source_Port1 = Globals::GetTesterPortPin(MUX_Input);
    //RF_PORT Source_Port1 = Globals::GetTesterPort(MUX_Input);
    RFDIAG.SetMuxInput(BRICK, MUX,  RF_MUX_2TONE,0.0); //This Generates a error tool message in U4.1.X but it does not in U3.1.0  
    //RFDIAG.SetMuxInputDSA(BRICK, MUX,RF_MUX_MODE(3),0.0); //Try this to set 2 tone with in dsa set to 0.0dB
    RF.SetSource(Source_Port1, Level, Freq);
//    Rf16SourceA(Source_Port1, Level, Freq); 
    TIME.Wait(25msec);
    
    //RFDIAG.SetMuxInput(4, 1, RF_MUX_ISOLATED,0.0);
    // writes the given value to the mux register.
	  //static void WriteMuxRegister(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value);
    UnsignedS Value   = 0x00CA; 
    UnsignedS Address = 0x0C;
    RFDIAG.WriteMuxRegister(BRICK, MUX, Address,  Value); //close SW111 and SW115 for Dectector path
    Value = RFDIAG.ReadMuxRegister(BRICK, MUX, Address);
    Value = RFDIAG.ReadMuxRegister(BRICK, MUX, Address);
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_1);
    DLOG.Value(MonitorValue, 1.35, 1.5, "V", "RF_MUX_DETECTOR_1, " + Level.GetText() + "dBm @ [" + MUX_Input1 + "]", bin, Test_Failed, ++TNum);

    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_2);
    DLOG.Value(MonitorValue, 1.5, 2.5, "V", "RF_MUX_DETECTOR_2, " + Level.GetText() + "dBm @ [" + MUX_Input1 + "]", bin, Test_Failed, ++TNum);

   // Rf16SourceA(Source_Port1, -100.0, 0.0);
RF.SetSource(Source_Port1,-100.0, 600.0e6);
    //    Rf16ConnectSource(RF16_SOURCEA, srcPort2);
    //MUX_Input = "J8";
    //PinM Source_Port2 = Globals::GetTesterPortPin(MUX_Input);
//    Rf16SourceA(Source_Port2, Level, Freq); 

    RF.SetSource(Source_Port2, Level, Freq);
    
    TIME.Wait(25msec);
    
    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_1);
    DLOG.Value(MonitorValue, 1.5, 2.5, "V", "RF_MUX_DETECTOR_1, " + Level.GetText() + "dBm @ [" + MUX_Input2 + "]", bin, Test_Failed, ++TNum);

    MonitorValue = RFDIAG.ReadMuxMonitor(BRICK, MUX, RF_MUX_DETECTOR_2);
    DLOG.Value(MonitorValue, 1.35, 1.5, "V", "RF_MUX_DETECTOR_2, " + Level.GetText() + "dBm @ [" + MUX_Input2 + "]", bin, Test_Failed, ++TNum);
    
//    Rf16SourceA(Source_Port1, -100.0, 100.0e6);

    RF.SetSource(Source_Port1, -100.0, 600.0e6);
    TIME.Wait(25msec);
    RF.SetSource(Source_Port2, -100.0, 600.0e6);
//    Rf16SourceA(Source_Port2, -100.0, 100.0e6); 
    TIME.Wait(25msec);
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;
    
    DLOG.Text("");
    DLOG.Text(" End of Split/MUX Monitor Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}
