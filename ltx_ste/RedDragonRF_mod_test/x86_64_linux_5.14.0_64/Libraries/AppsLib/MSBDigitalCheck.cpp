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
#include "InitTester.h"



TMResultS MSBDigitalCheck() // .cpp 
{
	 RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    UnsignedS BRICK 				=  Globals::GetBrick(); //4; // RFDIAG.ProbeTestModule();
	UnsignedS MUX 					=  Globals::GetModule(); // 1;
	
        int 							n;
        UnsignedS 					tReg1, tReg2, tReg3, tReg4,tReg5;
 
       //unsigned short  i ;    
       // unsigned short ii;
       UnsignedS  i,ii;
        i=1;

    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
  
    BoolS           UserQuit = false;
    BoolS           Data;
    BoolS           validBrick= false;
    UnsignedS       TNum = 0;
    
        DLOG.Text("");
        DLOG.Text("Testing MSB Test Registers");
        DLOG.Text("Walking 1's TEST");
        DLOG.Text(""); 
        
       
        
        
        
//static BoolS IsBrickValid (const UnsignedS& Brick);
 
  
	for ( n = 0 ; n < 16; n++)
	{
		ii = ~i;
		
		RFDIAG.WriteRegister(BRICK, 0x20, i);
		RFDIAG.WriteRegister(BRICK, 0x51, i);
		RFDIAG.WriteRegister(BRICK, 0x52, i);
		RFDIAG.WriteRegister(BRICK, 0x54, i);
		RFDIAG.WriteRegister(BRICK, 0x58, i);
                
 
 
	
		tReg1 = RFDIAG.ReadRegister(BRICK, 0x20);
         BoolS Data1 = (i == tReg1);       
         DLOG.Value(IntS(Data1),1,1, "Boolean", "Test Register 1 (0x20) " + i.GetText(), bin, Test_Failed, ++TNum);     
         //DLOG.Value(IntS(Data1),1,1, "Boolean", "Test Register 1 (0x20) ", bin, Test_Failed, TNum++);
		tReg2 = RFDIAG.ReadRegister(BRICK, 0x51);
         BoolS Data2 = (i == tReg2);       
         DLOG.Value(IntS(Data2),1,1, "Boolean", "Test Register 2 (0x51)", bin, Test_Failed, ++TNum);        

		/*tReg3 = RFDIAG.ReadRegister(BRICK, 0x52);
         BoolS Data3 = (i == tReg3);       
         DLOG.Value(IntS(Data3),1,1, "Boolean", "Test Register 3 (0x52)", bin, Test_Failed, ++TNum);       

		tReg4 = RFDIAG.ReadRegister(BRICK, 0x54); 
         BoolS Data4 = (i == tReg4);       
         DLOG.Value(IntS(Data4),1,1, "Boolean", "Test Register 4 (0x54)", bin, Test_Failed, ++TNum);               

		tReg5 = RFDIAG.ReadRegister(BRICK, 0x58);
         BoolS Data5 = (i == tReg5);       
         DLOG.Value(IntS(Data5),1,1, "Boolean", "Test Register 5 (0x58)", bin, Test_Failed, ++TNum);*/            
	
		i = i <<1;
	}
        

         TIME.Wait(0.0);       



        DLOG.Text("");
        DLOG.Text("Testing MSB Test Registers");
        DLOG.Text("Walking 0's TEST");
        DLOG.Text("");    
	
	 i = 1;
	for ( n = 0 ; n < 16; n++)
	{
		ii = (~i & 0x0000FFFF);
               
                
		RFDIAG.WriteRegister(BRICK, 0x20, ii);
		RFDIAG.WriteRegister(BRICK, 0x51, ii);
		RFDIAG.WriteRegister(BRICK, 0x52, ii);
		RFDIAG.WriteRegister(BRICK, 0x54, ii);
		RFDIAG.WriteRegister(BRICK, 0x58, ii);
                
         tReg1 = RFDIAG.ReadRegister(BRICK, 0x20);
         BoolS Data1 = (ii == tReg1);       
         DLOG.Value(IntS(Data1),1,1, "Boolean", "Test Register 1 (0x20)"+ ii.GetText(), bin, Test_Failed, ++TNum);     

		tReg2 = RFDIAG.ReadRegister(BRICK, 0x51);
         BoolS Data2 = (ii == tReg2);       
         DLOG.Value(IntS(Data2),1,1, "Boolean", "Test Register 2 (0x51)", bin, Test_Failed, ++TNum);        

		/*tReg3 = RFDIAG.ReadRegister(BRICK, 0x52);
         BoolS Data3 = (ii == tReg3);       
         DLOG.Value(IntS(Data3),1,1, "Boolean", "Test Register 3 (0x52)", bin, Test_Failed, ++TNum);       

		tReg4 = RFDIAG.ReadRegister(BRICK, 0x54); 
         BoolS Data4 = (ii == tReg4);       
         DLOG.Value(IntS(Data4),1,1, "Boolean", "Test Register 4 (0x54)", bin, Test_Failed, ++TNum);               

		tReg5 = RFDIAG.ReadRegister(BRICK, 0x58);
         BoolS Data5 = (ii == tReg5);       
         DLOG.Value(IntS(Data5),1,1, "Boolean", "Test Register 5 (0x58)", bin, Test_Failed, ++TNum);  */ 
		
	
		i = i <<1;
	}
	
        
   if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of MSB Digital Tests ");
    DLOG.Text(" Result: " + Test_Failed.GetText());
    DLOG.Text("");

    return TestResult;        

}
