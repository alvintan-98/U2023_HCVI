//******************************************************************************
//
//  Module : RunInterlockPat.cxx
//  Purpose: Source file for RunInterlockPat
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "RunInterlockPat.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "RunInterlockPat.mid"
#include <diagLoaders.hxx>  //For DCV pattern loader
#include <diagRunPattern.hxx>  //for DiagNormalRun class
#include <diagTestOpt.hxx>  //for dcvTestOpt class
#include "DCVDatalog/diagCriteria.hxx"

using namespace DCV;
using namespace UTL;

//------------------------------------------------------------------------------
void SetLevels(evc_Pgid Test_pins)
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

tm_rslt RunInterlockPat::Execute( void )
{
   char title[256];  
   char	   msgBuff[1024];
   char	   msgBuff2[1024];
   const char pattern_name[] = "Interlock.pat";

   //boolean HO_Test, HO_Error;

   dcvTestOpt HO_Test_DT ("BreakInTest");
   if( HO_Test_DT.Exist())
      /*HO_Test =*/ HO_Test_DT.Boolean (__FILE__, __LINE__);

   dcvTestOpt HO_Error_DT ("BreakOnFail");
   if( HO_Error_DT.Exist())
      /*HO_Error =*/ HO_Error_DT.Boolean (__FILE__, __LINE__);

   DiagCriteriaInt diagDLog;
#if 0
   sprintf(title,"%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"%s", "Verify_Interlock");
   diagDLog.displayTestTitle(title);

   DiagPinInfo pinInfo(1, Test_pins);
   DiagLoaders loadPat;
   DiagNormalRun runPat(NULL, NULL);

   clearPatternTimingfileNames();

   EV_Pgid tempPin;
   EV_Pgid hvPins = pinInfo.GetValidPinsHV();
   EV_Pgid pecfx2Pins = pinInfo.GetValidPinsFX2();

   int32 i(0), j(0), k(0), t1(0), t2(0), pinIndex(0), pinTC(0), TestCount(0), BoardFailBits(0), RespLogBits0(0), RespLogBits1(0), pin(0), board_count(0), BoardMinPin(0), FailPin(0);
   int32 SQST_data1(0), SQCN_data1(0), SQSA_data(0), SQST_data2(0), SQCN_data2(0);
   int32 TestBoardsPinNum[32]/*, TestBoardsPinNumFX2[32]*/;

   boolean TestCountOK, TestOK;
   boolean TestBoards[32], TestBoardsFX2[32];

   evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalNorm");
   tr_write_int(PSTREV, ~0, 0x80000000, 0);              // Set all boards to 4 channel mode
   allPinWrite();
   tr_write_int(PEBIBBMD, ~0, 0x80000000, 0);              // Set all boards to 4 channel mode
   allPinWriteOff();

   Pattern_name.copy(pattern_name, strlen(pattern_name), 0);

   boolean loadOK = loadPat.both (Pattern_name, &pinInfo, NULL, FALSE, Clk0, 0);

   if (loadOK)
      tr_write_int(TSSMODE, ~0, 0x280, 0);  //Reset ignore shutdown on fail, reset ignore fail bit
   else
     {
       diagDLog.fail(0, " Interlock pattern file failed to load!\n");
       return(( tm_rslt )loadOK ); 
     }
   loadOK = loadPat.setSequence("Interlock_seq");


   for (i=0; i < 32; i++)
     {
       TestBoards[i] = FALSE;
       TestBoardsFX2[i] = FALSE;
     }

   SetLevels(Test_pins);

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
       board_count = 0;
       for (i = 0; i < 32; i++)  // Set up pattern sequence
	 {
	   if (TestBoards[i])
	     {
	       if (board_count == 0)
		 {
		   SQST_data1 = tr_read_int(0, SQST, ~0, NULL) + 4; // add 4 to skip first pattern that all boards run
		   SQST_data2 = SQST_data1 + 4;
		   tr_write_int(DPASTR, ~0, SQST_data1, 0);
		   SQSA_data = tr_read_int(0, SQSA, ~0, NULL);
		   SQCN_data1 = tr_read_int(0, SQCN, ~0, NULL);
		   tr_write_int(DPASTR, ~0, SQST_data2, 0);
		   SQCN_data2 = tr_read_int(0, SQCN, ~0, NULL);
		   board_count++;
		 }
	       else
		 {
		   tr_write_int(DPASTR, ~0, SQST_data1, 0);
		   tr_write_int(_SQCN16, ~TestBoardsPinNum[i], SQCN_data2, 0);
		   for (j = 0; j < 4; j++)
		     {
		       tr_write_int(_SQCN4, ~(TestBoardsPinNum[i] + (j * 4)), SQCN_data2, 0);
		     }
		   tr_write_int(DPASTR, ~0, (SQST_data1 + (board_count * 4)), 0);
		   tr_write_int(_SQCN16, ~TestBoardsPinNum[i], SQCN_data1, 0);
		   for (j = 0; j < 4; j++)
		     {
		       tr_write_int(_SQCN4, ~(TestBoardsPinNum[i] + (j * 4)), SQCN_data1, 0);
		     }
		   board_count++;
		 }
	       tr_write_int(PSCAN0C, ~TestBoardsPinNum[i], 0xD0101910, 0);
	       tr_write_int(PSCAN2C, ~TestBoardsPinNum[i], 0x10141010, 0);
	       tr_write_int(PSCAN0C, ~(TestBoardsPinNum[i] + 4), 0xD0101610, 0);
	       tr_write_int(PSCAN2C, ~(TestBoardsPinNum[i] + 4), 0x10131010, 0);
	       tr_write_int(PSCAN0C, ~(TestBoardsPinNum[i] + 8), 0xD0101310, 0);
	       tr_write_int(PSCAN2C, ~(TestBoardsPinNum[i] + 8), 0x10131010, 0);
	       tr_write_int(PSCAN0C, ~(TestBoardsPinNum[i] + 12), 0xD0101910, 0);
	       tr_write_int(PSCAN2C, ~(TestBoardsPinNum[i] + 12), 0x10171010, 0);
	       tr_write_int(PSCAND, ~(TestBoardsPinNum[i] + 12), 0x10101010, 0);
	     }
	 }
       tr_write_int(DPASTR, ~0, (SQST_data1 + ((board_count - 1) * 4)), 0);
       tr_write_int(SQSA, ~0, (SQSA_data | 0x80000000), 0); // set end bit for pattern sequence     
     }

   allPinWrite();
   tr_write_int(FAPFM, ~0, 0xFFFFFFFF, 0);              // Mask all pin fails
   allPinWriteOff();

   for (i = 0; i < 32; i++)
     {
       if (TestBoards[i])
	 {
	   tr_write_int(FAPFM, ~(TestBoardsPinNum[i]), 0xAAAAAAAA, 0);              // Enable all pin fails on selected boards
	 }
     }

   if (Test_pins.NumPins() > 0)
     {
       if (hvPins.NumPins() > 0)
	 write_int(PERLY, hvPins, 0x0000B300, __FILE__, __LINE__);  //close special PECHV relays

     }

   
   runPat.logMode = DlogD;  // Set logging mode D

   runPat.start(0);



   TestCountOK = TRUE;
   TestOK = TRUE;

   if (Test_pins.NumPins() > 0)
     {

       for (i = 0; i < 32; i++)
	 {
	   if (TestBoards[i]) 
	     {
	       pin = TestBoardsPinNum[i];
	       TestCount = tr_read_int(0, _TSTCA16, ~pin, NULL);
	       BoardFailBits = tr_read_int(0, TSFS, ~pin, NULL);
	       if (((BoardFailBits & 0x20000) == 0x20000) || ((BoardFailBits & 0x10000) == 0x10000))
		 {
		   if ((BoardFailBits & 0x20000) == 0x20000)
		     {
		       t2 = 0;
		       for (t1 = 0; t1 < (((TestCount - 267) - 256) / 266); t1++)
			 {
			   while (!TestBoards[t2]) t2++;
			   t2++;
			 }
		       FailPin = TestBoardsPinNum[t2];
		       sprintf(msgBuff, "        Test Count Error - Missing Global Fail from pin %d  ",FailPin);
		     }
		   else
		     {
		       if (((TestCount - 377) % 266) == 0)
			 {
			   sprintf(msgBuff, "        Test Count Error - Ignore Fail Failure ");
			 }
		       else
			 {
			   tr_write_int(LGPTR, ~0, (TestCount -1), 0);              // Set log pointer to fail location
			   RespLogBits0 = tr_read_int(0, FAILSD8, ~pin, NULL);
			   RespLogBits1 = tr_read_int(0, FAILSD8, ~(pin + 8), NULL);
			   if ((RespLogBits0 != 0) || (RespLogBits1 != 0))
			     {
			       sprintf(msgBuff, "        Test Count Error - ***PIN FAIL ON THIS BOARD*** ");
			     }
			   else
			     {
			       sprintf(msgBuff, "        Test Count Error - Unexpected Global Fail ");
			     }
			 }
		     }
		 }
	       else
		 {
		   sprintf(msgBuff, "        Test Count Error");
		 }

               int32 targVal = (board_count * 266) + 267;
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
                         pin, TestCount, ((board_count * 266) + 267));
#if 0
		 if (HO_Test)
                    EV_BreakPoint(msgBuff2);
#endif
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

   if (Test_pins.NumPins() > 0)
     {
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

   return(( tm_rslt )TestOK );
} // RunInterlockPat::Execute */

//------------------------------------------------------------------------------
void RunInterlockPat::MakeReady( EVt_MethodStages  )
{
} // RunInterlockPat::MakeReady */

//------------------------------------------------------------------------------
void RunInterlockPat::StartUp( void )
{
} // RunInterlockPat::StartUp */

//------------------------------------------------------------------------------
boolean RunInterlockPat::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RunInterlockPat::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RunInterlockPat::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RunInterlockPat::RTParamCheck */

//------------------------------------------------------------------------------
void RunInterlockPat::Reset( void )
{
} // RunInterlockPat::Reset */

//------------------------------------------------------------------------------
void RunInterlockPat::Release( void )
{
} // RunInterlockPat::Release */

//------------------------------------------------------------------------------
void RunInterlockPat::Help( void )
{
} // RunInterlockPat::Help */

//------------------------------------------------------------------------------
void RunInterlockPat::ProgramLoad( void )
{
} // RunInterlockPat::ProgramLoad */

//------------------------------------------------------------------------------
void RunInterlockPat::ProgramUnLoad( void )
{
} // RunInterlockPat::ProgramUnLoad */

//------------------------------------------------------------------------------
void RunInterlockPat::ProcessStart( void )
{
} // RunInterlockPat::ProcessStart */

//------------------------------------------------------------------------------
void RunInterlockPat::ProcessEnd( void )
{
} // RunInterlockPat::ProcessEnd */

//------------------------------------------------------------------------------
void RunInterlockPat::ResetRecover( void )
{
} // RunInterlockPat::ResetRecover */

//------------------------------------------------------------------------------
const char* RunInterlockPat::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RunInterlockPat::CompileDate */

