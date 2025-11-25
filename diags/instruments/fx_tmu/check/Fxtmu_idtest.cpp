////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  Fxtmu_idtest.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_idtest.hxx"
#include "Fxtmu_idtest.mid"

#include "tmuChecker.h"
#include "Fxtmu_util.h"
#include "TmuUtil.hxx"     // get_tmu_config, check_tmu_config

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------

static bool report_rev(int tst_number, const char *tst_name,
      const EV_Pgid& DiagPin, double result, double hilimit, double lolimit,
      unsigned int tmu_rev,
      bool timeout_status, DiagCriteriaFlt& Logger)
{

   //local       
   ev_multi_float              reading, hi_limit, lo_limit;
   char                        comment[256];
   char                        periodStr[64];

   //body
   Logger.setScale(DLOG_SCALE_KILO);
   Logger.setLower(lolimit);
   Logger.setTarget((lolimit+hilimit)/2.0);
   Logger.setUpper(hilimit);
   Logger.setTestID(tst_number);

   sprintf(comment, "%s Rev %d ", tst_name, tmu_rev);

   if (timeout_status == true) {
      strcat(comment, " -TIMEOUT- ");
   }

   int slot  = GETTMUSLOT(DiagPin);
   //int chan  = ((DiagPin.GetTCNum() - FXTMU1_A) % TMUCK_CHANS_PER_SLOT);
   int chan  = getTmuChannel(DiagPin) - 1;
   bool testStatus = Logger.between(DCV::SlotChannel{slot, chan}, result, comment);

   if (!testStatus) {
      BreakOnFail::create()->now(comment);
   }
   else {
      BreakInTest::create()->now(comment);
   }

   return (testStatus);
}


// Return a tm_rslt, so the test can exit on multiple ports in the FlowTool.
static tm_rslt idtest(const EV_Pgid& TestPins, const EV_Pgid& TmuAPins,
   const int  base_test_id, EV_String PatternFile, EV_String TimingFile,
   EV_String SequenceTableName, BaseSymbol* PreExecMicroFlow, BaseSymbol*
   PostExecMicroFlow)
{
   bool     status;
   tm_rslt  testStatus = PASS;
   int32 errval, *errptr = &errval;
   EV_Pgid         pin;
   MSD_STATUS      msd_status = MSD_OK;
   bool            tmu_installed[MAX_NUM_TMUS];
   //bool            pass = false;
   double          result0;

   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setTestIDIncrement(0);
   //Logger.setErrorPresent();
   Logger.set(EngNotFormat);          // log actuals in engr notation
   Logger.setUnit("");                // go/no-go test, no units
   Logger.setAttributeColumnWidth(0);
   Logger.dlog_printf("\n");


///////////////////////////////////////////////////////////////////////////////
// Stuff from the Cadence on_init
///////////////////////////////////////////////////////////////////////////////

    msd_status = EVm_InitTMU();
    if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FAIL;
    }
 

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FAIL;

///////////////////////////////////////////////////////////////////////////////
// Pattern loading, levels, and other board-wide setups, from the Cadence
// tmu_frequency_test.
///////////////////////////////////////////////////////////////////////////////

   get_tmu_config(tmu_installed);
   bool config_status = check_tmu_config(tmu_installed);
   {
		// If the configuration is incorrect, log a fail for all configured
		// TMU slots.  This is simpler than trying to describe the incorrect
		// configuration in the datalog text.  The TMU "A" inputs occur once
		// per TMU (once per slot / crate), so we will log them.
		Logger.setLower(0.5);
		Logger.setTarget(1);
		Logger.setUpper(1.5);
		Logger.setTestID(100000);

		evPinIterator   pinLoop(TmuAPins);
		pinLoop.Start();
		for (pin = pinLoop.Next(); pinLoop.Done() == false; pin = pinLoop.Next())  {
			int slot  = GETTMUSLOT(pin);
		    Logger.between(DCV::SlotChannel{slot, 0}, config_status, "TMU configuration test");
		}
   }
   if (! config_status) {
		printf("\nInvalid testhead TMU configuration -- skipping digital path tests.\n\n");
		// Return PARAM_FAIL (as opposed to the regular FAIL), so the test
		// will exit on a different port, and the checker will skip subsequent
		// tests.
   		return PARAM_FAIL;
   }

   msd_status = EVm_InitTMU();
   if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FAIL;
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FAIL;

   double hilimit = 1.5;
   double lolimit = 0.5;
   const double fexpect = static_cast<double>(0x3F3);


///////////////////////////////////////////////////////////////////////////////
// Per-channel looping, measurement, and datalogging
///////////////////////////////////////////////////////////////////////////////

   // Iterate over all configuired (i.e. all present) direct path input
   // channels in all testhead crates (12 in a maximum configuration)
   //EV_Pgid         TmuAllPins(EV_Pgid::NameToPin("TmuAllPins"));
   //evPinIterator   pinLoop(TmuAllPins);
   evPinIterator   pinLoop(TestPins);
   pinLoop.Start();

   for (EV_Pgid pin = pinLoop.Next(); pinLoop.Done() == false; pin = pinLoop.Next())  {

      unsigned int crate = GETTMUCRATE(pin);
      unsigned int chan  = pin.GetTCNum();

      if (tmu_installed[crate] == false) {
         continue;
      }

      unsigned int rd_tubdid = tr_read_int(TPA_0, TUBDID, ~crate, errptr);
      if (errval != 0) {
         printf("Fxtmu_idtest: tr_read_int failed, err code = %d\n", errval);
      }

      unsigned int rd_turev  = tr_read_int(TPA_0, TUREV, ~crate, errptr);
      if (errval != 0) {
         printf("Fxtmu_idtest: tr_read_int failed, err code = %d\n", errval);
      }

      rd_tubdid &= 0x3FFF;
      double freading = static_cast<double>(rd_tubdid);
      if ((freading == fexpect) || (! EVt_CONNECTED_TO_TESTER)) {
         //pass = true;
         freading = fexpect;
      }
      /*else {
         pass = false;
      }*/

      const char *tst_name = "TMU ID";

      // TODO:  use test ID numbers from diagRegistry.hxx.
      // Don't include slot or channel number in the test ID; the
      // datalogger will do that automatically, if required.
      unsigned int test_number;
      test_number = base_test_id + 0;
      status = static_cast<boolean>(report_rev(
            test_number, tst_name, pin, freading, fexpect+0.1, fexpect-0.1,
            rd_turev, false /* timeout */, Logger));
      if (status == false) {
         testStatus = FAIL;
      }
      
     
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FAIL;

   }  // for freq_index


    return(testStatus);

} // end Fxtmu_idtest_RegisterTest



//------------------------------------------------------------------------------
tm_rslt Fxtmu_idtest::Execute( void )
{
  DiagCriteriaFlt Logger;
  tm_rslt         result;

  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu ID Test");
  if (Fxtmu_idtest_test)
  {

    result = idtest(TestPins,TmuAPins, base_test_id, PatternFile, TimingFile,
    SequenceTableName, PreExecMicroFlow, PostExecMicroFlow);
  }

  Logger.displayTestSummary();
  //return Logger.getTestResult();
  return result;

} // Fxtmu_idtest::Execute */

//------------------------------------------------------------------------------
void Fxtmu_idtest::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_idtest::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_idtest::StartUp( void )
{
} // Fxtmu_idtest::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_idtest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_idtest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_idtest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_idtest::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_idtest::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_idtest::Reset */

//------------------------------------------------------------------------------
void Fxtmu_idtest::Release( void )
{
} // Fxtmu_idtest::Release */

//------------------------------------------------------------------------------
void Fxtmu_idtest::Help( void )
{
} // Fxtmu_idtest::Help */

//------------------------------------------------------------------------------
void Fxtmu_idtest::ProgramLoad( void )
{
} // Fxtmu_idtest::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_idtest::ProgramUnLoad( void )
{
} // Fxtmu_idtest::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_idtest::ProcessStart( void )
{
} // Fxtmu_idtest::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_idtest::ProcessEnd( void )
{
} // Fxtmu_idtest::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_idtest::ResetRecover( void )
{
} // Fxtmu_idtest::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_idtest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_idtest::CompileDate */

