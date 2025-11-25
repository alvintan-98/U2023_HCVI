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
// Module:  TmbdTmuClkCheck.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdTmuClkCheck.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "TmbdTmuClkCheck.mid"

#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;


//------------------------------------------------------------------------------

// 'pin' must specify a TMU direct path input, not a digital pin.
static bool ConnectPin(const EV_Pgid& pin)
{
  int status = 0;
  status |= EVm_StopTMUSelfTestWaveform(pin);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);
  status |= tmuckSetCalpot(pin, MSD_TMU_DIRECT_PATH, 127 /*nominal trim pot*/);
  status |= tmuckConnectPath(pin, MSD_TMU_DIRECT_PATH, MSD_TMU_FILTER_NONE);
  status |= EVm_ConnectTMUCalBusPath(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);

  const int testerChan = pin.GetTCNum();
  switch (testerChan)
  {
    case FXTMU1_A: case FXTMU2_A: case FXTMU3_A: case FXTMU4_A:
    case FXTMU1_B: case FXTMU2_B: case FXTMU3_B: case FXTMU4_B:
      status |= EVm_SetTMUVol            (pin, 0.5);
      status |= EVm_SetTMUVolHyst        (pin, 0.100);
      status |= EVm_SetTMUVoh            (pin, 1.5);
      status |= EVm_SetTMUVohHyst        (pin, 0.099);
      status |= EVm_ApplyTMUSignalLevels (pin);
      break;
    default: // (triggers)
      status |= EVm_SetTMUVtrig          (pin, 1.0);
      status |= EVm_SetTMUVtrigHyst      (pin, 0.099);
      status |= EVm_ApplyTMUTriggerLevels(pin);
      break;
  }

  return (status != 0);

}

static boolean TmbdTmuClkCheckTest(
   EV_Pgid Digital_test_pins,
   EV_Pgid TMU_test_pins)

{
   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(10000);
   Logger.setErrorPresent();
   Logger.set(EngNotFormat);
   Logger.setAttributeColumnWidth(0);
   Logger.setUnit('H');   // Hertz

   boolean testStatus = TRUE;
   int num = 0;
   int32 regWrite32, select_channel = 0;
   // 0x3e0 enables write to QSEL field of TMSTART, etc.  The mask should
   // probably be 0x3c0??
   int32 regMask32 = 0x3e0;
   int32 PecMask32 = 0x22f;

   boolean checkerStatus = TRUE;
   float Freq_standard = 50.0E6, Actual_Freq = 0.0;
   int32 status;
   const int CAPTURED_EVENTS = 100;
   const int MAX_EVENTS = 100000;
   //MSD_TMU_EDGE start_edge = MSD_TMU_RISING_EDGE;
   // For frequency measurement, the results array size is determined by the
   // max pin count, not the number of events captured.
   ev_multi_float* results = new ev_multi_float [1024];
   //start_edge = MSD_TMU_RISING_EDGE;

   if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON) {
   // printf ("Checking Tmbdfx GlobClk Pin %3d\n", fmt128);
   }

   EV_Pgid pgid;
   EV_Pgid DirectPathPgid;

   evPinIterator   DigitalPinLoop(Digital_test_pins);
   DigitalPinLoop.Start();
   pgid = DigitalPinLoop.Next();
   const int cage = GETTMUCRATE(pgid);
   const int slot = GETTMUSLOT(pgid);
   int32 fmt128 = cage * 128;

   evPinIterator   TMUPinLoop(TMU_test_pins);
   TMUPinLoop.Start();
   DirectPathPgid = TMUPinLoop.Next();

   status = EVm_InitTMU();
   status = EVm_SetTMUNominalCalFactors();
   status = MSD_OK;

   // Enable TMU rider bus, disable RefClk rider bus.  Not sure what this
   // really means; it was determined to work empirically.  For Example, the
   // Data Bus test will put the board in a state that causes the RefClk test
   // to fail, and this statement will fix that condition.
   tr_write_int(TMBUSENB, ~0, 0xE, 0);


   // Run the test with successively larger number of samples; expect to see a
   // more stable freq with more samples.
   for (int events = 10; events <= MAX_EVENTS; events = events * 10)
   {
	   // Set Qsel = 0x6, CSEL = don't care, per K. Dowty, 2008-10-02
       regWrite32 = 0x380;
       {

           // We need to select a direct path input range and filter, even if
           // only testing the Refclk.  Otherwise, the driver cannot load cal
           // values properly.
           bool rval = ConnectPin(DirectPathPgid);
		   // Just telling the driver to set up for a digital meas, so we
		   // don't get warning messages about invalid direct path selection.
           MSD_STATUS msd_status = EVm_SetTMUFrequencyMeasure(pgid,
                  MSD_TMU_RISING_EDGE, events);


           EVt_delay(0.05,"Wait for TMMUXSEL", __FILE__, __LINE__);
           Actual_Freq = 0.0;
           status |= EVm_SetTMUMuxMode(FALSE);

		   // The "obvious" arg here, MSD_TMU_REFCLK0_INPUT, does not work.
		   // So, always use MSD_TMU_PIN_INPUT.
           status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);

           // We need to use the pre-scaler, since the Refclk is 50MHz, and
		   // the input bandwidth of the TMU is around 30 MHz.
           status |= EVm_SetTMUClkDiv(4 << 0);
           status |= EVm_SetTMUFrequencyMeasure(DirectPathPgid,
				   MSD_TMU_RISING_EDGE, events);
           status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY,
				   FALSE, MSD_TMU_RISING_EDGE);

		   // Contents of the quadrant select field in TMSTART, TMSTOP, and
		   // TMINSTRIG1.
		   unsigned int qsel = ((regWrite32 >> 6) & 0x7);
           //TODO:  update the driver
           //status |= EVm_TMUStartSelect(qsel);
           status |= EVm_TMUStartRefClk();

           status |= EVm_TMUWait((events * 5.0e-8) + 10e-3);
           status |= EVm_GetTMUMeasurements(DirectPathPgid, results);

           BreakInTest::create()->now("RefClk Test");


           if (!status)
           {
              for (int index = 0; index <1; index++)
              {
                 Actual_Freq = results[index];
              }
           }
           else {
              printf("EVm return status = %d\n", status);
              Actual_Freq = 0.0;
           }
           if (! EVt_CONNECTED_TO_TESTER) {
              Actual_Freq = 50.0E+06;
           }

           if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON) {
              //printf("\nTMU MUX BLOCK STOP --> P_TMBD_IN %d\n", num);
           }

           char comment[128];
           snprintf(comment, sizeof(comment), "RefClk 0, %7d samples", events);
           testStatus = EVc_DataLog_Freq2(Actual_Freq, Freq_standard,
				   events, comment);
           checkerStatus &= testStatus;
           num++;
       }
   } // end for (events)

   delete [] results;
   return(checkerStatus);

} // end TmbdTmuClkCheck_RegisterTest


//------------------------------------------------------------------------------
tm_rslt TmbdTmuClkCheck::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Refclk Frequency Test");

  int32 tmbdnum = 0;

  if (TmbdTmuClkCheck_Test)
  {
    if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
    {
      TmbdTmuClkCheckTest(Digital_test_pins, TMU_test_pins);
    }
  }

  //Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdTmuClkCheck::Execute */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::MakeReady( EVt_MethodStages  )
{
} // TmbdTmuClkCheck::MakeReady */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::StartUp( void )
{
} // TmbdTmuClkCheck::StartUp */

//------------------------------------------------------------------------------
boolean TmbdTmuClkCheck::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdTmuClkCheck::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdTmuClkCheck::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdTmuClkCheck::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdTmuClkCheck::Reset */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::Release( void )
{
} // TmbdTmuClkCheck::Release */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::Help( void )
{
} // TmbdTmuClkCheck::Help */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::ProgramLoad( void )
{
} // TmbdTmuClkCheck::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::ProgramUnLoad( void )
{
} // TmbdTmuClkCheck::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::ProcessStart( void )
{
} // TmbdTmuClkCheck::ProcessStart */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::ProcessEnd( void )
{
} // TmbdTmuClkCheck::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdTmuClkCheck::ResetRecover( void )
{
} // TmbdTmuClkCheck::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdTmuClkCheck::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdTmuClkCheck::CompileDate */

