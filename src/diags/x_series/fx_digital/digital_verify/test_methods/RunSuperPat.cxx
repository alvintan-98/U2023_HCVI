//******************************************************************************
//
//  Module : RunSuperPat.cxx
//  Purpose: Source file for RunSuperPat
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "RunSuperPat.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "RunSuperPat.mid"
#include <diagLoaders.hxx>  //For DCV pattern loader
#include <diagRunPattern.hxx>  //for DiagNormalRun class
#include <diagTestOpt.hxx>  //for dcvTestOpt class
#include "xs/XS_Utilities.h"
#include "DCVDatalog/diagCriteria.hxx"

using namespace DCV;
using namespace UTL;

void SetLevels_(evc_Pgid Test_pins)
{
   FloatM Vil = 0.0,
          Vih = 3.0,
          Vol = 2.25,
          Voh = 750.0e-3,
          Iol =  10.0e-3,
          Ioh = -10.0e-3,
          Vref = 1.5,
          VClampLo = Vil - 500.0e-3,
          VClampHi = Vih + 500.0e-3;

   PinML pinList = UTL_GetPinMLFromPgid(Test_pins);
   DIGITAL.SetVihVil(pinList, Vih, Vil);
   DIGITAL.SetVohVol(pinList, Voh, Vol);
   DIGITAL.SetIohIol(pinList, Ioh, Iol, Vref);
   DIGITAL.SetVchVcl(pinList, VClampHi, VClampLo);
}

//------------------------------------------------------------------------------
tm_rslt RunSuperPat::Execute( void )
{
   char title[256];  
   char	   msgBuff[1024];
   char	   msgBuff2[1024];

   //boolean HO_Test, HO_Error;

   dcvTestOpt HO_Test_DT ("BreakInTest");
   if( HO_Test_DT.Exist())
      /*HO_Test =*/ HO_Test_DT.Boolean (__FILE__, __LINE__);

   dcvTestOpt HO_Error_DT ("BreakOnFail");
   if( HO_Error_DT.Exist())
      /*HO_Error =*/ HO_Error_DT.Boolean (__FILE__, __LINE__);

   DiagCriteriaInt diagDLog;
   //sprintf(title,"%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
   sprintf(title,"Verify_PTSA");
   diagDLog.displayTestTitle(title);

   XS_VerifyPinGroup(Test_pins);

   DiagPinInfo pinInfo(1, Test_pins);
   DiagLoaders loadPat;
   DiagNormalRun runPat(NULL, NULL);

   clearPatternTimingfileNames();

   EV_Pgid tempPin;
   EV_Pgid hvPins = pinInfo.GetValidPinsHV();
   XS_VerifyPinGroup(hvPins);
   EV_Pgid pecfx2Pins = pinInfo.GetValidPinsFX2();
   XS_VerifyPinGroup(pecfx2Pins);

   int32 i, j, k, pinIndex, pinTC, TestCount, CaptureData, BoardMinPin, pin;
   int32 ExpectedCapMem[36];
   int32 TestBoardsPinNum[32]/*, TestBoardsPinNumFX2[32]*/;

   boolean TestCountOK, CaptureOK, TestOK;
   boolean TestBoards[32], TestBoardsFX2[32];

   evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalNorm");

   tr_write_int(PSTREV, ~0, 0x80000000, 0);              // Set all boards to 4 channel mode
   allPinWrite();
   tr_write_int(PEBIBBMD, ~0, 0x80000000, 0);              // Set all boards to 4 channel mode
   allPinWriteOff();
   Pattern_name = "PTSACheck.pat";
   boolean loadOK = loadPat.both (Pattern_name, &pinInfo, NULL, FALSE, Clk0, 0);

   if (loadOK)
      tr_write_int(TSSMODE, ~0, 0x280, 0);  //Reset ignore shutdown on fail, reset ignore fail bit
   else
     {
       diagDLog.fail(0, " SuperPattern pattern file failed to load!\n");
       return(( tm_rslt )loadOK ); 
     }
   loadOK = loadPat.setSequence("PTSACheck_seq");

   tr_write_int(PMDG, ~0, 0xC0, 0);              // Set DVM mode
   tr_write_int(EXECMODE, ~0, 0x11, 0);              // Set DVM mode for hardware tool

   for (i=0; i < 32; i++)
     {
       TestBoards[i] = FALSE;
       TestBoardsFX2[i] = FALSE;
     }

   SetLevels_(Test_pins);

   if (Test_pins.NumPins() > 0)
     {
       if (pecfx2Pins.NumPins() > 0)
	 {
	   for (pinIndex = 0; pinIndex < pecfx2Pins.NumPins(); pinIndex++)
	     {
	       tempPin = pecfx2Pins.GetPgid(pinIndex);
	       pinTC = tempPin.GetTCNum();
	       if (pinTC <512)
		 {
		   TestBoardsFX2[pinTC / 16] = TRUE;
		   BoardMinPin = (pinTC / 16) * 16;
		   //TestBoardsPinNumFX2[pinTC / 16] = BoardMinPin;
		 }
	       else
		 {
		   TestBoardsFX2[(pinTC - 512)/ 16] = TRUE;
		   BoardMinPin = ((pinTC - 512) / 16) * 16;
		   //TestBoardsPinNumFX2[(pinTC - 512) / 16] = BoardMinPin;
		 }
	     }
	 }
       for (pinIndex = 0; pinIndex < Test_pins.NumPins(); pinIndex++)
	 {
	   tempPin = Test_pins.GetPgid(pinIndex);
	   pinTC = tempPin.GetTCNum();

	   if (pinTC <512)
	     {
	       TestBoards[pinTC / 16] = TRUE;
	       BoardMinPin = (pinTC / 16) * 16;
	       TestBoardsPinNum[pinTC / 16] = BoardMinPin;
	     }
	   else
	     {
	       TestBoards[(pinTC - 512)/ 16] = TRUE;
	       BoardMinPin = ((pinTC - 512) / 16) * 16;
	       TestBoardsPinNum[(pinTC - 512) / 16] = BoardMinPin;
	     }
	 }
       for (i = 0; i < 32; i++)
	 {
	   if (TestBoards[i])
	     {
	       tr_write_int(REGCNL, ~TestBoardsPinNum[i], 0xC, 0);              // Set Register send DVM mode
	       tr_write_int(CAPCNL, ~TestBoardsPinNum[i], 0xC, 0);              // Set Capture DVM mode
	       tr_write_int(CAPSERSEL, ~TestBoardsPinNum[i], 0xFFFFFFFF, 0);              // Set Parallel capture mode on all pins
	     }
	 }
     }

   allPinWrite();
   tr_write_int(FAPFM, ~0, 0xFFFFFFFF, 0);              // Mask all pin fails
   allPinWriteOff();

   //   EV_BreakPoint("After Masking all fails");
   for (i = 0; i < 32; i++)
     {
       if (TestBoards[i])
	 {
	   tr_write_int(FAPFM, ~(TestBoardsPinNum[i]), 0xAAAAAAAA, 0);              // Enable all pin fails on selected boards
	 }
     }
   //   EV_BreakPoint("After Enabling fails on boards to be tested");

   if (Test_pins.NumPins() > 0)
     {
       if (hvPins.NumPins() > 0)
	 write_int(PERLY, hvPins, 0x3000B300, __FILE__, __LINE__);  //close special PECHV relays

       for (pinIndex = 0; pinIndex < Test_pins.NumPins(); pinIndex++)
	 {
	   tempPin = Test_pins.GetPgid(pinIndex);
	   pinTC = tempPin.GetTCNum();
	   switch(pinTC % 4)
	     {
	     case 0:
	       tr_write_int(PMDP, ~pinTC, 0x180110, 0);              // Set capture port on PATGEN
	       break;
	     case 1:
	       tr_write_int(PMDP, ~pinTC, 0x190110, 0);              // Set capture port on PATGEN
	       break;
	     case 2:
	       tr_write_int(PMDP, ~pinTC, 0x1A0110, 0);              // Set capture port on PATGEN
	       break;
	     case 3:
	       tr_write_int(PMDP, ~pinTC, 0x1B0110, 0);              // Set capture port on PATGEN
	       break;
	     }
	 }
     }


   runPat.logMode = DlogD;  // Set logging mode D

   runPat.start(0);


   ExpectedCapMem[0] = 0x0000;
   ExpectedCapMem[1] = 0x0001;
   ExpectedCapMem[2] = 0x0002;
   ExpectedCapMem[3] = 0x0004;
   ExpectedCapMem[4] = 0x0008;
   ExpectedCapMem[5] = 0x0010;
   ExpectedCapMem[6] = 0x0020;
   ExpectedCapMem[7] = 0x0040;
   ExpectedCapMem[8] = 0x0080;
   ExpectedCapMem[9] = 0x0100;
   ExpectedCapMem[10] = 0x0200;
   ExpectedCapMem[11] = 0x0400;
   ExpectedCapMem[12] = 0x0800;
   ExpectedCapMem[13] = 0x1000;
   ExpectedCapMem[14] = 0x2000;
   ExpectedCapMem[15] = 0x4000;
   ExpectedCapMem[16] = 0x8000;
   ExpectedCapMem[17] = 0x0000;
   ExpectedCapMem[18] = 0x0000;
   ExpectedCapMem[19] = 0x0001;
   ExpectedCapMem[20] = 0x0002;
   ExpectedCapMem[21] = 0x0004;
   ExpectedCapMem[22] = 0x0008;
   ExpectedCapMem[23] = 0x0010;
   ExpectedCapMem[24] = 0x0020;
   ExpectedCapMem[25] = 0x0040;
   ExpectedCapMem[26] = 0x0080;
   ExpectedCapMem[27] = 0x0100;
   ExpectedCapMem[28] = 0x0200;
   ExpectedCapMem[29] = 0x0400;
   ExpectedCapMem[30] = 0x0800;
   ExpectedCapMem[31] = 0x1000;
   ExpectedCapMem[32] = 0x2000;
   ExpectedCapMem[33] = 0x4000;
   ExpectedCapMem[34] = 0x8000;
   ExpectedCapMem[35] = 0x0000;


   TestCountOK = TRUE;
   CaptureOK = TRUE;
   TestOK = TRUE;

   if (Test_pins.NumPins() > 0)
     {
       for (i = 0; i < 32; i++)
	 {
	   if (TestBoards[i]) 
	     {
	       pin = TestBoardsPinNum[i];
	       TestCount = tr_read_int(0, _TSTCA16, ~pin, NULL);

	       if ((tr_read_int(0, TSFS, ~pin, NULL) & 0x1) == 1)
		 {
		   sprintf(msgBuff, "        Test Count Error - TSFS = 0x10001 - ***PIN FAIL ON THIS BOARD*** ");
		 }
	       else
		 {
		   sprintf(msgBuff, "        Test Count Error - TSFS = 0x10000 - Unexpected Global Fail ");
		 }

               int32 targVal = 309;
               diagDLog.setTarget(targVal);
               if (!diagDLog.equal(pin, TestCount, msgBuff))
               {
		 TestCountOK = FALSE;
#if 0
		 if (HO_Error)
                    EV_BreakPoint("Test Count read - Halt On Error!");
#endif
               }
               else
               {
		 sprintf(msgBuff2, "Test Count read - Halt On Test!\n  Pin   %d  Test Count - Actual = %d, Expected= %d     ",
                         pin, TestCount, targVal);
#if 0
		 if (HO_Test)
                    EV_BreakPoint(msgBuff2);
#endif
               }

	     }
	 }
       for (i = 0; i < 32; i++)
	 {
	   if (TestBoards[i]) 
	     {
	       pin = TestBoardsPinNum[i];
	       if (tr_read_int(0, _TSTCA16, ~pin, NULL) >268)
		 {
		   tr_write_int(CAPADDR, ~pin, 0x0, 0);              // Set capture memory read address
		   for (j = 0; j < 36; j++)
		     {
		       CaptureData = tr_read_int(0, CAPDATA, ~pin, NULL);
		       sprintf(msgBuff,"        Capture Memory read from location 0x%.4X Read= 0x%.4X, Expected= 0x%.4X",j, CaptureData, ExpectedCapMem[j]);
                       diagDLog.setTarget(ExpectedCapMem[j]);
		       if (!diagDLog.equal(pin, CaptureData, msgBuff))
			 {
#if 0
                            if (HO_Error)
                            	EV_BreakPoint("Capture Memory read - Halt On Error!");
#endif
                            CaptureOK = FALSE;
			 }
		       else
			 {
			   sprintf(msgBuff2, "Capture Memory read - Halt On Test!\n  Pin   %d    Capture Memory read from location 0x%.4X Read= 0x%.4X, Expected= 0x%.4X   ",
                                   pin ,j, CaptureData, ExpectedCapMem[j]);
#if 0
                           if (HO_Test)
                              EV_BreakPoint(msgBuff2);
#endif
			 }
		     }
		 }
	     }
	 }
     }

   diagDLog.displayFailPinList();
#if 0
   diagDLog.displayTestSummary();
#endif

   //   EV_BreakPoint("After Capture memory read");

   allPinWrite();
   tr_write_int(FAPFM, ~0, 0xFFFFFFFF, 0);              // Mask all pin fails
   tr_write_int(PMDP, ~0, 0x100100, 0);              // Turn capture port on PATGEN off
   allPinWriteOff();
   tr_write_int(PMDG, ~0, 0x80, 0);              // Set SVM mode
   tr_write_int(EXECMODE, ~0, 0x10, 0);              // Set SVM mode for hardware tool

   if (Test_pins.NumPins() > 0)
     {
       for (i = 0; i < 32; i++)
	 {
	   pin = TestBoardsPinNum[i];
	   if (TestBoards[i])
	     {
	       tr_write_int(REGCNL, ~pin, 0x8, 0);              // Set Register send SVM mode
	       tr_write_int(CAPCNL, ~pin, 0x8, 0);              // Set Capture SVM mode
	       tr_write_int(CAPSERSEL, ~pin, 0x0, 0);              // Clear capture mode on all pins
	     }
	 }
       if (hvPins.NumPins() > 0)
	 write_int(PERLY, hvPins, 0x2000A200, __FILE__, __LINE__);  //open special PECHV relays

       if (pecfx2Pins.NumPins() > 0)
	 {
	   for (i = 0; i < 32; i++)
	     {
	       if (TestBoardsFX2[i])
		 {
		   tr_write_int(_PSTREV4, ~(TestBoardsPinNum[i]), 0xC0000000, 0);              // Set PECFX2s into 8 channel mode
		   tr_write_int(_PSTREV4, ~((TestBoardsPinNum[i]) + 4), 0xC0000000, 0);              // Set PECFX2s into 8 channel mode
		   tr_write_int(_PSTREV4, ~((TestBoardsPinNum[i]) + 8), 0xC0000000, 0);              // Set PECFX2s into 8 channel mode
		   tr_write_int(_PSTREV4, ~((TestBoardsPinNum[i]) + 12), 0xC0000000, 0);              // Set PECFX2s into 8 channel mode
		   tr_write_int(PEBIBBMD, ~(TestBoardsPinNum[i]), 0xC0000000, 0);              // Set PECFX2s into 8 channel mode
		   for (j = 0; j < 16; j++)
		     {
		       for (k = 0; k < 4; k++)
			 {
			   tr_write_int(FAFMTMD, ~((TestBoardsPinNum[i]) + j + 512), 0xF00, 0);              // Toggle formatter to unlock PE vernier
			   tr_write_int(FAFMTMD, ~((TestBoardsPinNum[i]) + j + 512), 0xA00, 0);              // Toggle formatter to unlock PE vernier
			 }
		     }
		 }
	     }
	 }
     }




   //   EV_BreakPoint("After State Restore");

   if (!loadOK) TestOK = FALSE;
   if (!TestCountOK) TestOK = FALSE;
   if (!CaptureOK) TestOK =FALSE;

   return(( tm_rslt )TestOK );
} // RunSuperPat::Execute */

//------------------------------------------------------------------------------
void RunSuperPat::MakeReady( EVt_MethodStages  )
{
} // RunSuperPat::MakeReady */

//------------------------------------------------------------------------------
void RunSuperPat::StartUp( void )
{
} // RunSuperPat::StartUp */

//------------------------------------------------------------------------------
boolean RunSuperPat::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RunSuperPat::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RunSuperPat::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RunSuperPat::RTParamCheck */

//------------------------------------------------------------------------------
void RunSuperPat::Reset( void )
{
} // RunSuperPat::Reset */

//------------------------------------------------------------------------------
void RunSuperPat::Release( void )
{
} // RunSuperPat::Release */

//------------------------------------------------------------------------------
void RunSuperPat::Help( void )
{
} // RunSuperPat::Help */

//------------------------------------------------------------------------------
void RunSuperPat::ProgramLoad( void )
{
} // RunSuperPat::ProgramLoad */

//------------------------------------------------------------------------------
void RunSuperPat::ProgramUnLoad( void )
{
} // RunSuperPat::ProgramUnLoad */

//------------------------------------------------------------------------------
void RunSuperPat::ProcessStart( void )
{
} // RunSuperPat::ProcessStart */

//------------------------------------------------------------------------------
void RunSuperPat::ProcessEnd( void )
{
} // RunSuperPat::ProcessEnd */

//------------------------------------------------------------------------------
void RunSuperPat::ResetRecover( void )
{
} // RunSuperPat::ResetRecover */

//------------------------------------------------------------------------------
const char* RunSuperPat::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RunSuperPat::CompileDate */

