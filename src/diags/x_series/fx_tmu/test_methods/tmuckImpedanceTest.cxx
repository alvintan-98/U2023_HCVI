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
// Module:  tmuckImpedanceTest.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "tmuckImpedanceTest.hxx"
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
#include "tmuckImpedanceTest.mid"

#include "include/testScape_obj.hxx"
#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;
static TestscapeObjs fx1;

//------------------------------------------------------------------------------

#define TMUCK_DIRECT_IMPEDANCE_TEST_CURRENT_CLAMP                (200.0E-3)
#define TMUCK_DIRECT_IMPEDANCE_VOLTAGE                           (2.0)
#define TMUCK_INDIRECT_IMPEDANCE_TEST_CURRENT_CLAMP              (200.0E-3)
#define TMUCK_INDIRECT_IMPEDANCE_VOLTAGE                         (2.0)
#define TMUCK_25V_IMPEDANCE_TEST_CURRENT_CLAMP           (50.0E-6)
#define TMUCK_25V_IMPEDANCE_VOLTAGE                      (15.0)
#define TMUCK_100V_IMPEDANCE_TEST_CURRENT_CLAMP          (50.0E-6)
#define TMUCK_100V_IMPEDANCE_VOLTAGE                     (15.0)

#define TMUCK_DIRECT_IMPEDANCE_TGT           (52.0)
#define TMUCK_DIRECT_IMPEDANCE_TOLERANCE      (4.0)
#define TMUCK_INDIRECT_IMPEDANCE_TGT         (52.0)
#define TMUCK_INDIRECT_IMPEDANCE_TOLERANCE    (4.0)

// Calpot setting has a small effect on impedance.
// Limits are for calpot settings of 0, Nominal, and 255
// Nominal values are 985K for both ranges, 1.97V/985k = -2ua@0V
#define TMUCK_25V_IMPEDANCE_TGT_0           (960.0E3)
#define TMUCK_25V_IMPEDANCE_TGT_NOM         (985.0E3)
#define TMUCK_25V_IMPEDANCE_TGT_255         (995.0E3)
#define TMUCK_25V_IMPEDANCE_TOLERANCE        (35.0E3)

#define TMUCK_100V_IMPEDANCE_TGT_0          (960.0E3)
#define TMUCK_100V_IMPEDANCE_TGT_NOM        (985.0E3)
#define TMUCK_100V_IMPEDANCE_TGT_255        (995.0E3)
#define TMUCK_100V_IMPEDANCE_TOLERANCE       (35.0E3)

//------------------------------------------------------------------------------


///////////////////////////////////////////////////////////
// This is the class for the Impedance test.

class ImpedanceTest : public TmbdOviTest
{
  public:

    // Constructor
    ImpedanceTest(
      const char      *desc,
      MSD_TMU_PATH    tmuPath,
      MSD_TMU_FILTER  tmuFilter,
      int             tmuCalpot,
      double          tgt,
      double          tolerance,
      double          force,
      double          clamp
    )
      : TmbdOviTest(
         /* desc       */ desc,
         /* units      */ 'O',
         /* tmuPath    */ tmuPath,
         /* tmuFilter  */ tmuFilter,
         /* tmuCalpot  */ tmuCalpot,
         /* minLimit   */ tgt - tolerance,
         /* maxLimit   */ tgt + tolerance,
         /* force      */ force,
         /* clamp      */ clamp,
         /* MeasOffset */ 0.0)
    {
    };

  virtual bool TestPin();
};


///////////////////////////////////////////////////////////
// This is the generic Impedance measurement
// that is common to all four Impedance tests
// (Direct, Indirect, 25V, and 100V)
//
// The minLimit, maxLimit, oviForce, and oviClamp are different;
// they are set in the constructors, above.
//
bool ImpedanceTest::TestPin()
{
  const int oviSlot = GETOVISLOT(m_pin);

  fx1.oviSetVoltage(oviSlot, TMUCK_OVI_CHAN,
     m_oviForce,
     m_oviClamp,
    -m_oviClamp);
  fx1.oviGateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
  double ipos = 0.0;
  fx1.oviMeasureCurrent(oviSlot, TMUCK_OVI_CHAN, &ipos);

  fx1.oviSetVoltage(oviSlot, TMUCK_OVI_CHAN,
    -m_oviForce,
     m_oviClamp,
    -m_oviClamp);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);
  double ineg = 0.0;
  fx1.oviMeasureCurrent(oviSlot, TMUCK_OVI_CHAN, &ineg);

  double impedance = 2 * m_oviForce / (ipos - ineg);

  LogResult(0, impedance);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end ImpedanceTest::TestPin()


///////////////////////////////////////////////////////////
tm_rslt tmuckImpedanceTest::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Impedance Test");

  if (Tmbdfx_DirectPathImpedance_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path Input Impedance Test");

    ImpedanceTest TestDirect(
      /* desc     */ "Direct Path Impedance",
      /* path     */ MSD_TMU_DIRECT_PATH,
      /* filter   */ MSD_TMU_FILTER_NONE,
      /* calpot   */ 0,
      /* target   */ TMUCK_DIRECT_IMPEDANCE_TGT,
      /* tolerance*/ TMUCK_DIRECT_IMPEDANCE_TOLERANCE,
      /* force    */ TMUCK_DIRECT_IMPEDANCE_VOLTAGE,
      /* clamp    */ TMUCK_DIRECT_IMPEDANCE_TEST_CURRENT_CLAMP);

    TestDirect.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_IndirectPathImpedance_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path Input Impedance Test");

    ImpedanceTest TestIndirect(
      /* desc     */ "Indirect Path Impedance",
      /* path     */ MSD_TMU_INDIRECT_PATH,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ 0,
      /* target   */ TMUCK_INDIRECT_IMPEDANCE_TGT,
      /* tolerance*/ TMUCK_INDIRECT_IMPEDANCE_TOLERANCE,
      /* force    */ TMUCK_INDIRECT_IMPEDANCE_VOLTAGE,
      /* clamp    */ TMUCK_INDIRECT_IMPEDANCE_TEST_CURRENT_CLAMP);

    TestIndirect.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_Buffered25VImpedance_Test)
  {
    Logger.displaySubTitle("tmu_ck: 25V Path Input Impedance Test");

    if (Enable_CalpotTests)
    {
      ImpedanceTest Test25V_0 (
        /* desc     */ "25V Path Wiper=0 Input Impedance",
        /* path     */ MSD_TMU_BUFFERED_PATH_25V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 0,
        /* target   */ TMUCK_25V_IMPEDANCE_TGT_0,
        /* tolerance*/ TMUCK_25V_IMPEDANCE_TOLERANCE,
        /* force    */ TMUCK_25V_IMPEDANCE_VOLTAGE,
        /* clamp    */ TMUCK_25V_IMPEDANCE_TEST_CURRENT_CLAMP);

      Test25V_0.TestPinGroup(Test_pins);
    }

    ImpedanceTest Test25V (
      /* desc     */ "25V Path Input Impedance",
      /* path     */ MSD_TMU_BUFFERED_PATH_25V,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ TMP_BUFFERED_PATH_25V_NOM_TRIM,
      /* target   */ TMUCK_25V_IMPEDANCE_TGT_NOM,
      /* tolerance*/ TMUCK_25V_IMPEDANCE_TOLERANCE,
      /* force    */ TMUCK_25V_IMPEDANCE_VOLTAGE,
      /* clamp    */ TMUCK_25V_IMPEDANCE_TEST_CURRENT_CLAMP);

    Test25V.TestPinGroup(Test_pins);

    if (Enable_CalpotTests)
    {
      ImpedanceTest Test25V_255 (
        /* desc     */ "25V Path Wiper=255 Input Impedance",
        /* path     */ MSD_TMU_BUFFERED_PATH_25V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 255,
        /* target   */ TMUCK_25V_IMPEDANCE_TGT_255,
        /* tolerance*/ TMUCK_25V_IMPEDANCE_TOLERANCE,
        /* force    */ TMUCK_25V_IMPEDANCE_VOLTAGE,
        /* clamp    */ TMUCK_25V_IMPEDANCE_TEST_CURRENT_CLAMP);

      Test25V_255.TestPinGroup(Test_pins);
    }

  } // end if (Tmbdfx_Buffered25VImpedance_Test)

  if (Tmbdfx_Buffered100VImpedance_Test)
  {
    Logger.displaySubTitle("tmu_ck: 100V Path Input Impedance Test");

    if (Enable_CalpotTests)
    {
      ImpedanceTest Test100V_0 (
        /* desc     */ "100V Path Wiper=0 Input Impedance",
        /* path     */ MSD_TMU_BUFFERED_PATH_100V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 0,
        /* target   */ TMUCK_100V_IMPEDANCE_TGT_0,
        /* tolerance*/ TMUCK_100V_IMPEDANCE_TOLERANCE,
        /* force    */ TMUCK_100V_IMPEDANCE_VOLTAGE,
        /* clamp    */ TMUCK_100V_IMPEDANCE_TEST_CURRENT_CLAMP);

      Test100V_0.TestPinGroup(Test_pins);
    }

    ImpedanceTest Test100V (
      /* desc     */ "100V Path Input Impedance",
      /* path     */ MSD_TMU_BUFFERED_PATH_100V,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ TMP_BUFFERED_PATH_100V_NOM_TRIM,
      /* target   */ TMUCK_100V_IMPEDANCE_TGT_NOM,
      /* tolerance*/ TMUCK_100V_IMPEDANCE_TOLERANCE,
      /* force    */ TMUCK_100V_IMPEDANCE_VOLTAGE,
      /* clamp    */ TMUCK_100V_IMPEDANCE_TEST_CURRENT_CLAMP);

    Test100V.TestPinGroup(Test_pins);

    if (Enable_CalpotTests)
    {
      ImpedanceTest Test100V_255 (
        /* desc     */ "100V Path Wiper=255 Input Impedance",
        /* path     */ MSD_TMU_BUFFERED_PATH_100V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 255,
        /* target   */ TMUCK_100V_IMPEDANCE_TGT_255,
        /* tolerance*/ TMUCK_100V_IMPEDANCE_TOLERANCE,
        /* force    */ TMUCK_100V_IMPEDANCE_VOLTAGE,
        /* clamp    */ TMUCK_100V_IMPEDANCE_TEST_CURRENT_CLAMP);

      Test100V_255.TestPinGroup(Test_pins);
    }

  } // end if (Tmbdfx_Buffered100VImpedance_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // tmuckImpedanceTest::Execute */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::MakeReady( EVt_MethodStages  )
{
} // tmuckImpedanceTest::MakeReady */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::StartUp( void )
{
} // tmuckImpedanceTest::StartUp */

//------------------------------------------------------------------------------
boolean tmuckImpedanceTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // tmuckImpedanceTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue tmuckImpedanceTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // tmuckImpedanceTest::RTParamCheck */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // tmuckImpedanceTest::Reset */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::Release( void )
{
} // tmuckImpedanceTest::Release */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::Help( void )
{
} // tmuckImpedanceTest::Help */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::ProgramLoad( void )
{
} // tmuckImpedanceTest::ProgramLoad */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::ProgramUnLoad( void )
{
} // tmuckImpedanceTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::ProcessStart( void )
{
} // tmuckImpedanceTest::ProcessStart */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::ProcessEnd( void )
{
} // tmuckImpedanceTest::ProcessEnd */

//------------------------------------------------------------------------------
void tmuckImpedanceTest::ResetRecover( void )
{
} // tmuckImpedanceTest::ResetRecover */

//------------------------------------------------------------------------------
const char* tmuckImpedanceTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // tmuckImpedanceTest::CompileDate */

