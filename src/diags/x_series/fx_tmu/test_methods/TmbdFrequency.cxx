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
// Module:  TmbdFrequency.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdFrequency.hxx"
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
#include "TmbdFrequency.mid"

#include "tmuDatalog.h"

using namespace DCV;

//---------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//

static t_testParameters testParams[4] = { FREQUENCY_TEST_PARAMETERS };

class TmbdFrequencyTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmbdFrequencyTest(
    MSD_TMU_PATH              tmuPath,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    int                       prescaler,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ "Frequency",
      /* units         */ 'H',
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
      m_prescaler = prescaler;
    }; // end Constructor

  virtual bool TestPin();

}; // end class TmbdFrequencyTest


///////////////////////////////////////////////////////////

bool TmbdFrequencyTest::TestPin()
{
  int status = 0;
  status |= EVm_SetTMUFrequencyMeasure(m_pin, m_startEdge, m_CAPTURED_EVENTS);
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  status |= EVm_SetTMUArm(m_ArmType, FALSE, m_startEdge, m_pin);

  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  status |= EVm_TMUStart();
  EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // Allow additional time for the TMU to process the data
  status |= EVm_TMUWait(TMUCK_TMU_DELAY);
  ev_multi_float results[1];
  if (EVt_CONNECTED_TO_TESTER) {
    status |= EVm_GetTMUMeasurements(m_pin, results);
  }

  LogResult(status, results[0]);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdFrequencyTest::TestPin()


///////////////////////////////////////////////////////////////////////

tm_rslt TmbdFrequency::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Frequency Test");

  if (Tmbdfx_DirectPathFrequency_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path Frequency Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
     for (int prescaler = 0; prescaler <= 4; prescaler++)
     {
      TmbdFrequencyTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* testParams */ testParams,
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* prescaler  */ prescaler,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

      TestDirect.TestPinGroup(Test_pins);

     } // end for (prescaler)
    } // for (edge)
  } // if (Tmbdfx_DirectPathFrequency_Test)

  if (Tmbdfx_IndirectPathFrequency_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path Frequency Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdFrequencyTest TestIndirect(
        /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
        /* testParams */ testParams,
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* prescaler  */ 0,
        /* vol        */ TMBD_INDIRECT_VOL,
        /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
        /* voh        */ TMBD_INDIRECT_VOH,
        /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

      TestIndirect.TestPinGroup(Test_pins);

    } // for (edge)
  } // if (Tmbdfx_IndirectPathFrequency_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdFrequency::Execute */

//------------------------------------------------------------------------------
void TmbdFrequency::MakeReady( EVt_MethodStages  )
{
} // TmbdFrequency::MakeReady */

//------------------------------------------------------------------------------
void TmbdFrequency::StartUp( void )
{
} // TmbdFrequency::StartUp */

//------------------------------------------------------------------------------
boolean TmbdFrequency::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdFrequency::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdFrequency::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdFrequency::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdFrequency::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdFrequency::Reset */

//------------------------------------------------------------------------------
void TmbdFrequency::Release( void )
{
} // TmbdFrequency::Release */

//------------------------------------------------------------------------------
void TmbdFrequency::Help( void )
{
} // TmbdFrequency::Help */

//------------------------------------------------------------------------------
void TmbdFrequency::ProgramLoad( void )
{
} // TmbdFrequency::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdFrequency::ProgramUnLoad( void )
{
} // TmbdFrequency::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdFrequency::ProcessStart( void )
{
} // TmbdFrequency::ProcessStart */

//------------------------------------------------------------------------------
void TmbdFrequency::ProcessEnd( void )
{
} // TmbdFrequency::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdFrequency::ResetRecover( void )
{
} // TmbdFrequency::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdFrequency::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdFrequency::CompileDate */

