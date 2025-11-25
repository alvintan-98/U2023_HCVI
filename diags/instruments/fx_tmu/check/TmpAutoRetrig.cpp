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
// Module:  TmpAutoRetrig.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

//#include <limits>

#include "TmpAutoRetrig.hxx"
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
#include "TmpAutoRetrig.mid"

#include "tmuDatalog.h"
#include <stdio.h>

using namespace DCV;

//---------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//



static t_testParameters autoRetrigPassParams[4] = { AUTO_RETRIGGER_PASS_PARAMETERS };
static t_testParameters autoRetrigFailParams[4] = { AUTO_RETRIGGER_FAIL_PARAMETERS };

class TmpAutoRetrigTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmpAutoRetrigTest(
    MSD_TMU_PATH              tmuPath,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    int                       prescaler,
    int                       numSamples,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ "Period",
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
      m_prescaler  = prescaler;
      m_CAPTURED_EVENTS = numSamples;
      m_skipEvents      = 0;
    }; // end Constructor

  virtual bool TestPin();

}; // end class TmpAutoRetrigTest



///////////////////////////////////////////////////////////

bool TmpAutoRetrigTest::TestPin()
{
  int             status = 0;
  MSD_TMU_EDGE    stopEdge;

#if 0
  // Old-fashioned way to define infinity.  Solaris doesn't like the
  // numeric_limits<> template class.
  double one = 1.0, zero = 0.0;
  double infinity = one / zero;
#else
  double infinity = std::numeric_limits<float>::infinity();
#endif

  if (m_startEdge == MSD_TMU_RISING_EDGE) {
     stopEdge = MSD_TMU_FALLING_EDGE;
  }
  else {
     stopEdge = MSD_TMU_RISING_EDGE;
  }

  // Defend against previous tests which don't clean up after themselves.
  // This runs a single self-test pulse, and leaves the self-test output in a
  // known state (namely, LOW).
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 1);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  // QTMP auto-retrigger test measures pulse width.  FXTMP test (this one)
  // measures period.  Just because.
  status |= EVm_SetTMUPeriodMeasure(m_pin, m_startEdge, m_CAPTURED_EVENTS);
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  status |= EVm_SetTMUArm(m_ArmType, FALSE, stopEdge, m_pin);

  // Start TMU, then start self-test generator, since there are only a small
  // number of pulses being generated, and we don't want the TMU to miss any
  // of them.
  status |= EVm_TMUStart();
  EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // Run for a finite pulse count of 20.  When #samples = 2, this will result
  // in a pulse width measurement.  When #samples = 8, this will result in a
  // timeout.
  const unsigned int numPulses = 5;
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, numPulses);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  // Allow additional time for the TMU to process the data
  status |= EVm_TMUWait(TMUCK_TMU_DELAY);
  ev_multi_float  *results = new ev_multi_float[m_CAPTURED_EVENTS];
  for (unsigned int i=0; i<m_CAPTURED_EVENTS; i++) {
     results[i] = 0.0;
  }

  if (EVt_CONNECTED_TO_TESTER) {
    status |= EVm_GetTMUMeasurements(m_pin, results);
  }

  if (m_CAPTURED_EVENTS > numPulses) {
     // Number of programmed TMU samples is greater than # of Self-test
     // pulses.  We're expecting a timeout.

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
     // Expecting a regular TMU measurement.
     // First arg is test ID offset, to distinguish passing data from
     // timeouts.
     LogDualResult(0, status, results[0]);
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

} // end TmpAutoRetrigTest::TestPin()



///////////////////////////////////////////////////////////////////////

tm_rslt TmpAutoRetrig::Execute( void )
{
  DiagCriteriaFlt Logger;

  if (Tmp_AutoRetrigger_Test)
  {
    Logger.displayTestTitle("tmu_ck: Auto Retrigger Test");

    const unsigned int NUMTESTS = 2;
    unsigned int sampling[NUMTESTS] = {2, 8};
    for (unsigned int i = 0; i < NUMTESTS; i++)
    {
     TmpAutoRetrigTest TestAutoRetrigger(
       /* tmuPath    */ MSD_TMU_DIRECT_PATH,
       /* testParams */ ((i%2) == 0) ? autoRetrigPassParams : autoRetrigFailParams,
       /* startEdge  */ MSD_TMU_RISING_EDGE,
       /* prescaler  */ 0,
       /* #samples   */ sampling[i],
       /* vol        */ TMBD_DIRECT_VOL,
       /* volHyst    */ TMBD_DIRECT_VOL_HYST,
       /* voh        */ TMBD_DIRECT_VOH,
       /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
       /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
       /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

     // Right now, the only thing that varies inside the loop is the number
     // of samples, and the test params.
     TestAutoRetrigger.TestPinGroup(Test_pins);

    } // end for (i)
//  Logger.displayTestSummary();
  } // if (Tmp_AutoRetrigger_Test)


  return Logger.getTestResult();

} // TmpAutoRetrig::Execute */

//------------------------------------------------------------------------------
void TmpAutoRetrig::MakeReady( EVt_MethodStages  )
{
} // TmpAutoRetrig::MakeReady */

//------------------------------------------------------------------------------
void TmpAutoRetrig::StartUp( void )
{
} // TmpAutoRetrig::StartUp */

//------------------------------------------------------------------------------
boolean TmpAutoRetrig::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmpAutoRetrig::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmpAutoRetrig::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmpAutoRetrig::RTParamCheck */

//------------------------------------------------------------------------------
void TmpAutoRetrig::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmpAutoRetrig::Reset */

//------------------------------------------------------------------------------
void TmpAutoRetrig::Release( void )
{
} // TmpAutoRetrig::Release */

//------------------------------------------------------------------------------
void TmpAutoRetrig::Help( void )
{
} // TmpAutoRetrig::Help */

//------------------------------------------------------------------------------
void TmpAutoRetrig::ProgramLoad( void )
{
} // TmpAutoRetrig::ProgramLoad */

//------------------------------------------------------------------------------
void TmpAutoRetrig::ProgramUnLoad( void )
{
} // TmpAutoRetrig::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmpAutoRetrig::ProcessStart( void )
{
} // TmpAutoRetrig::ProcessStart */

//------------------------------------------------------------------------------
void TmpAutoRetrig::ProcessEnd( void )
{
} // TmpAutoRetrig::ProcessEnd */

//------------------------------------------------------------------------------
void TmpAutoRetrig::ResetRecover( void )
{
} // TmpAutoRetrig::ResetRecover */

//------------------------------------------------------------------------------
const char* TmpAutoRetrig::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmpAutoRetrig::CompileDate */

