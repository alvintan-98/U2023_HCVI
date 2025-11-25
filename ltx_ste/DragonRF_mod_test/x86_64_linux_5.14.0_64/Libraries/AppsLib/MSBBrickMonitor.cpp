#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>

#include "RF32.h"

#include "IDriver.h"
#include "GpibIDriver.h"
#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"
#include "mathConstants.h"
#include "GNUplotSV.h"
#include "DiagCommonSupport.h"    //New include files from Jim/Aaren
#include <iostream>
#include <iomanip>
#include "TesterApi.h"
#include "StiUnits.h"



TMResultS MSBBrickMonitor() // msb 
{
  UnsignedS BRICK = Globals::GetBrick(); //4;
  UnsignedS MUX = Globals::GetModule(); //1;
  
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS 		bin = "Fail";
    UnsignedS       TNum = TESTNUM_MSB_DIAGNOSTICS;
  
    FloatS MonitorValue;
    
    //RF_ModTest_Reset_RFTester();
     
    DLOG.Text("\nTesting MSB Diagnostic Monitors:");
    MonitorValue = RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P3_3V);
    DLOG.Value(MonitorValue, 3.2, 3.40, "V", "RF_BRICK_P3_3V", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P2_5V_FPGA) ;
    DLOG.Value(MonitorValue, 2.4, 2.6, "V", "RF_BRICK_P2_5V_FPGA", bin, Test_Failed, ++TNum);
    
    MonitorValue = RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P1_2V_FPGA);
    DLOG.Value(MonitorValue, 1.1, 1.3, "V", "RF_BRICK_P1_2V_FPGA", bin, Test_Failed, ++TNum);
    
    //RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_ON | RF_DEBUG_REGISTERS));
    MonitorValue = RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P10V_GALI);
    DLOG.Value(MonitorValue, 0.280, 0.380, "A", "RF_BRICK_P10V_GALI", bin, Test_Failed, ++TNum);
    
  
  // RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_ON | RF_DEBUG_REGISTERS));
  //RFDIAG.ResetBrick(BRICK);
  //cout << "+3.3V = " << (double)RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P3_3V) << endl;
  //cout << "+2.5V = " << (double)RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P2_5V_FPGA) << endl;
 // cout << "+1.2V = " << (double)RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P1_2V_FPGA) << endl;
 //cout << "+10V  = " << (double)RFDIAG.ReadBrickMonitor(BRICK, RF_BRICK_P10V_GALI) << endl;
  
  
  
  RFDIAG.SetDebug(RF_DEBUG_OFF);
      if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;
    
    DLOG.Text("");
    DLOG.Text(" End of MSB Monitor Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
  
}



