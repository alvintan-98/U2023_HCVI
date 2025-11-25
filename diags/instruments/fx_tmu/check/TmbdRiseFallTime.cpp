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
// Module:  TmbdRiseFallTime.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdRiseFallTime.hxx"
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
#include "TmbdRiseFallTime.mid"

#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//

class TmbdRiseFallTimeTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmbdRiseFallTimeTest(
    const char*               desc,
    MSD_TMU_PATH              tmuPath,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ desc,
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
      /* vtrigHyst     */ vtrigHyst,
		  // SPR 123976:  Do not enable test ID by channel at this time,
		  // because the slight improvement in Cpk does not outweigh the risk
		  // of changing test ID's and behavior of the datalogging.
	  /* testIDbyChannel */ false
    )
    {
      m_ArmType = MSD_TMU_ARM_ON_START;
    };

  virtual bool TestPin();

}; // end class TmbdRiseFallTimeTest


///////////////////////////////////////////////////////////

bool TmbdRiseFallTimeTest::TestPin()
{
  if (IS_TRIGGER(m_pin))
	return (!m_pinPassed);
  int status = 0;
  double sum = 0.0;       // for computing average
  double sum_sq = 0.0;    // for computing std deviation

  // SPR 122997:  Pre-scaler does not apply for single-shot measurements.
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  if (m_startEdge == MSD_TMU_RISING_EDGE) {
    status |= EVm_SetTMURiseTimeMeasure(m_pin, m_CAPTURED_EVENTS);
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_FALLING_EDGE, m_pin);
  } else {
    status |= EVm_SetTMUFallTimeMeasure(m_pin, m_CAPTURED_EVENTS);
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_RISING_EDGE, m_pin);
  }

  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  // SPR 116694 - Repeat test to catch diag escape SN 11380233
  unsigned int NUM_SAMPLES = 10;
  for (int x = 0; x < NUM_SAMPLES; x++)
  {
    status |= EVm_TMUStart();
    EVt_delay(m_testDelay,"",__FILE__,__LINE__);

    // Allow additional time for the TMU to process the data
    status |= EVm_TMUWait(TMUCK_TMU_DELAY);
    ev_multi_float results[1];
    if (EVt_CONNECTED_TO_TESTER) {
      status |= EVm_GetTMUMeasurements(m_pin, results);
    }
    else {
       results[0] = (m_minLimit+m_maxLimit)/2.0;
    }
    sum += results[0];
    sum_sq += (results[0] * results[0]);

    LogResult(status, results[0]);
  }

  // Now that all measurements are complete, calculate the mean and std
  // deviation.  Upper limit for stdev is currently 1.0 nsec.  Typical values
  // observed on 4 TMP boards were 50 - 80 psec.  Note the negative lower
  // limit (rather than the intuitive zero), to achieve high Cpk.
  double mean  = sum / NUM_SAMPLES;
  double sigma = sqrt((sum_sq / NUM_SAMPLES) - (mean * mean));
  if (m_path == MSD_TMU_DIRECT_PATH) {
     LogVariance(sigma, -0.8E-9, 1.0E-9);
  }

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdRiseFallTimeTest::TestPin()


///////////////////////////////////////////////////////////////////////

tm_rslt TmbdRiseFallTime::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: RiseTimeFallTime Test");

  t_testParameters testParams[4] = { RISETIME_TEST_PARAMETERS };

  if (Tmbdfx_DirectPathRiseTime_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path RiseTime Test");

      TmbdRiseFallTimeTest TestDirectRiseTime(
        /* desc       */ "RiseTime",
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* testParams */ testParams,
        /* startEdge  */ MSD_TMU_RISING_EDGE,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

      TestDirectRiseTime.TestPinGroup(Test_pins);

  } // if (Tmbdfx_DirectPathRiseTime_Test)

  if (Tmbdfx_DirectPathFallTime_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path FallTime Test");

      TmbdRiseFallTimeTest TestDirectFallTime(
        /* desc       */ "FallTime",
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* testParams */ testParams,
        /* startEdge  */ MSD_TMU_FALLING_EDGE,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

      TestDirectFallTime.TestPinGroup(Test_pins);

  }

  if (Tmbdfx_IndirectPathRiseTime_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path RiseTime Test");

    TmbdRiseFallTimeTest TestIndirectRiseTime(
      /* desc       */ "RiseTime",
      /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
      /* testParams */ testParams,
      /* startEdge  */ MSD_TMU_RISING_EDGE,
      /* vol        */ TMBD_INDIRECT_VOL,
      /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
      /* voh        */ TMBD_INDIRECT_VOH,
      /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
      /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
      /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

    TestIndirectRiseTime.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_IndirectPathFallTime_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path FallTime Test");

    TmbdRiseFallTimeTest TestIndirectFallTime(
      /* desc       */ "FallTime",
      /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
      /* testParams */ testParams,
      /* startEdge  */ MSD_TMU_FALLING_EDGE,
      /* vol        */ TMBD_INDIRECT_VOL,
      /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
      /* voh        */ TMBD_INDIRECT_VOH,
      /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
      /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
      /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

    TestIndirectFallTime.TestPinGroup(Test_pins);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdRiseFallTime::Execute */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::MakeReady( EVt_MethodStages  )
{
} // TmbdRiseFallTime::MakeReady */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::StartUp( void )
{
} // TmbdRiseFallTime::StartUp */

//------------------------------------------------------------------------------
boolean TmbdRiseFallTime::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdRiseFallTime::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdRiseFallTime::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdRiseFallTime::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdRiseFallTime::Reset */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::Release( void )
{
} // TmbdRiseFallTime::Release */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::Help( void )
{
} // TmbdRiseFallTime::Help */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::ProgramLoad( void )
{
} // TmbdRiseFallTime::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::ProgramUnLoad( void )
{
} // TmbdRiseFallTime::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::ProcessStart( void )
{
} // TmbdRiseFallTime::ProcessStart */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::ProcessEnd( void )
{
} // TmbdRiseFallTime::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdRiseFallTime::ResetRecover( void )
{
} // TmbdRiseFallTime::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdRiseFallTime::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdRiseFallTime::CompileDate */

