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
// Module:  TmpEventSkip.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

//#include <limits>

#include "TmpEventSkip.hxx"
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
#include "TmpEventSkip.mid"

#include "tmuDatalog.h"
#include <stdio.h>

using namespace DCV;

//---------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//

#if 0
enum TmpTrigger_test_IDs {
   TEST_ID_AUTO_RETRIGGER_VALID    = 10000,
   TEST_ID_AUTO_RETRIGGER_TIMEOUT  = 20000,
   TEST_ID_EVENT_SKIP_VALID        = 30000,
   TEST_ID_EVENT_SKIP_TIMEOUT      = 40000
};
#endif


static t_testParameters autoRetrigPassParams[4] = { AUTO_RETRIGGER_PASS_PARAMETERS };
static t_testParameters autoRetrigFailParams[4] = { AUTO_RETRIGGER_FAIL_PARAMETERS };
static t_testParameters eventSkipPassParams[4]  = { EVENT_SKIP_PASS_PARAMETERS };
static t_testParameters eventSkipFailParams[4]  = { EVENT_SKIP_FAIL_PARAMETERS };


class TmpEventSkipTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmpEventSkipTest(
    MSD_TMU_PATH              tmuPath,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    int                       prescaler,
    int                       numSamples,
    int                       numSkipEvents,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ "TED",
      /* units         */ 'S',
      /* tmuPath       */ tmuPath,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ false,
      /* testParams[4] */ testParams,
      /* startEdge     */ startEdge,
      /* vol           */ vol,
      /* volHyst       */ volHyst,
      /* voh           */ voh,
      /* vohHyst       */ vohHyst,
      /* vtrig         */ vtrig,
      /* vtrigHyst     */ vtrigHyst
    )
    {
      m_prescaler       = prescaler;
      m_CAPTURED_EVENTS = numSamples;
      m_skipEvents      = numSkipEvents;
    }; // end Constructor

  virtual bool TestPin();

};   // end class TmpEventSkipTest


///////////////////////////////////////////////////////////


bool TmpEventSkipTest::TestPin()
{
  int             status = 0;
  //MSD_TMU_EDGE    stopEdge;
  double          infinity = std::numeric_limits<float>::infinity();

  /*if (m_startEdge == MSD_TMU_RISING_EDGE) {
     stopEdge = MSD_TMU_FALLING_EDGE;
  }
  else {
     stopEdge = MSD_TMU_RISING_EDGE;
  }*/

  // Defend against previous tests which don't clean up after themselves.
  // This runs a single self-test pulse, and leaves the self-test output in a
  // known state (namely, LOW).
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 1);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  // Capture 1000 events in all cases.  
  status |= EVm_SetTMUDigitizedMeasure(m_pin, m_startEdge, m_CAPTURED_EVENTS, MSD_TMU_RELATIVE );

  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  if (m_startEdge == MSD_TMU_RISING_EDGE) {
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_FALLING_EDGE,
          m_pin, 0.0, m_skipEvents);
  }
  else {
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_RISING_EDGE,
          m_pin, 0.0, m_skipEvents);
  }

  // Start TMU first, then start self-test generator, since there are only a
  // small number of pulses being generated, and we don't want the TMU to miss
  // any of them.
  status |= EVm_TMUStart();
  //EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // Run self-test generator for a finite pulse count of 1000.  When TMU skip
  // count = 500, this will result in a pulse width measurement.  When skip
  // count = 1001, this will result in a timeout.  Remember, 1 pulse = 2 TMU
  // events (edges).
  const unsigned int numPulses = 1000;
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, numPulses);
  const double waveform_delay =
     ((m_selfTestPeriod+1) * 30.0E-9 * numPulses * 1.2);
  EVt_delay(waveform_delay, "",__FILE__,__LINE__);

  // Allow additional time for the TMU to process the data
  status |= EVm_TMUWait(TMUCK_TMU_DELAY);
  ev_multi_float  *results = new ev_multi_float[m_CAPTURED_EVENTS];
  for (unsigned int i=0; i<m_CAPTURED_EVENTS; i++) {
     results[i] = 0.0;
  }

  if (EVt_CONNECTED_TO_TESTER) {
    status |= EVm_GetTMUMeasurements(m_pin, results);
  }

  if ((m_skipEvents + m_CAPTURED_EVENTS) > (numPulses*2)) {
     // # of programmed TMU samples + # of skip events is greater than # of
     // Self-test pulses.  We're expecting a timeout.

     // To be compatible with the "LogResult" utility function, change any flag
     // values (e.g. TR_NO_FLOAT) to 0, and log against limits of 0 ... +1.
     // This assumes we WANT a timeout to be a pass.
     if (static_cast<float>(results[0]) == infinity) {
        results[0] = 0.0;
     }

     // If we are expecting a timeout, then pass status == "okay" to the
     // logger, so a timeout doesn't get datalogged as a test failure.
     // First arg is test ID offset, to distinguish passing data from
     // timeouts.
     LogDualResult(1, 0, results[0]);
  }
  else {
     // Expecting a regular TMU measurement.  Skip the first two "results"
     // array elements; they apparently represent the time elapsed during the
     // skipped events.
     // First arg is test ID offset, to distinguish passing data from
     // timeouts.
     LogDualResult(0, status, results[m_CAPTURED_EVENTS - 1]);
  }


  if (!m_pinPassed) {
//  BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  if (results != 0) {
     delete [] results;
  }
  return (!m_pinPassed);

}   // end TmpEventSkipTest::TestPin()

///////////////////////////////////////////////////////////////////////

tm_rslt TmpEventSkip::Execute( void )
{
  tm_rslt overall_result = NO_TEST;
  DiagCriteriaFlt Logger;


  if (Tmp_EventSkip_Test)
  {
    Logger.displayTestTitle("tmu_ck: Event Skip Test");

    const unsigned int NUMTESTS = 2;
    // In this test, #events skipped varies.  The #Samples captured is
    // hard-coded to 1000.
    unsigned int skipping[NUMTESTS] = {500, 1001};
    for (unsigned int i = 0; i < NUMTESTS; i++)
    {
      TmpEventSkipTest TestEventSkip(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* testParams */ ((i%2) == 0) ? eventSkipPassParams : eventSkipFailParams,
        /* startEdge  */ MSD_TMU_RISING_EDGE,
        /* prescaler  */ 0,
        /* #samples   */ 1000,
        /* #skipped   */ skipping[i],
        /* vol        */ TMBD_INDIRECT_VOL,
        /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
        /* voh        */ TMBD_INDIRECT_VOH,
        /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

      TestEventSkip.TestPinGroup(Test_pins);

    } // for (edge)
//  Logger.displayTestSummary();
    if ((overall_result != FAIL) && (Logger.getTestResult() == PASS)) {
       overall_result = PASS;
    }
    else {
       overall_result = FAIL;
    }
  } // if (Tmp_EventSkip_Test)

  return Logger.getTestResult();

} // TmpEventSkip::Execute */

//------------------------------------------------------------------------------
void TmpEventSkip::MakeReady( EVt_MethodStages  )
{
} // TmpEventSkip::MakeReady */

//------------------------------------------------------------------------------
void TmpEventSkip::StartUp( void )
{
} // TmpEventSkip::StartUp */

//------------------------------------------------------------------------------
boolean TmpEventSkip::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmpEventSkip::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmpEventSkip::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmpEventSkip::RTParamCheck */

//------------------------------------------------------------------------------
void TmpEventSkip::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmpEventSkip::Reset */

//------------------------------------------------------------------------------
void TmpEventSkip::Release( void )
{
} // TmpEventSkip::Release */

//------------------------------------------------------------------------------
void TmpEventSkip::Help( void )
{
} // TmpEventSkip::Help */

//------------------------------------------------------------------------------
void TmpEventSkip::ProgramLoad( void )
{
} // TmpEventSkip::ProgramLoad */

//------------------------------------------------------------------------------
void TmpEventSkip::ProgramUnLoad( void )
{
} // TmpEventSkip::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmpEventSkip::ProcessStart( void )
{
} // TmpEventSkip::ProcessStart */

//------------------------------------------------------------------------------
void TmpEventSkip::ProcessEnd( void )
{
} // TmpEventSkip::ProcessEnd */

//------------------------------------------------------------------------------
void TmpEventSkip::ResetRecover( void )
{
} // TmpEventSkip::ResetRecover */

//------------------------------------------------------------------------------
const char* TmpEventSkip::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmpEventSkip::CompileDate */

