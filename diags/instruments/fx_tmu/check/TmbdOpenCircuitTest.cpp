////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007-2011 by LTX,            //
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
// Module:  TmbdOpenCircuitTest.cxx
//
// Purpose: TestMethod file for FXTMP checker
//
// History:
//   20070509 -Lew- Original work by Hoai Vo.
//   20070515 -Lew- Rewrote for maintainability.
//   20111007 -Lew- SPR138213 25V/100V termination failures after adding 4 QFVI's.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdOpenCircuitTest.hxx"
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
#include "TmbdOpenCircuitTest.mid"

#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------
// The 50 ohm inputs are tested by forcing 0 current and expecting 0V

#define TMBD_DIRECT_OPEN_CIRCUIT_TEST_CURRENT               (0.0)
#define TMBD_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP              (0.5)
#define TMBD_INDIRECT_OPEN_CIRCUIT_TEST_CURRENT             (0.0)
#define TMBD_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP            (0.5)

#define TMBD_CHECKER_DIRECT_OPEN_VOLTAGE_TOLERANCE         (0.040)
#define TMBD_CHECKER_INDIRECT_OPEN_VOLTAGE_TOLERANCE       (0.040)
#define TMBD_CHECKER_25V_OPEN_VOLTAGE_TOLERANCE            (0.300)
#define TMBD_CHECKER_100V_OPEN_VOLTAGE_TOLERANCE           (0.300)

#define TMBD_CHECKER_TGT_DIRECT_OPEN_VOLTAGE               (0.000)
#define TMBD_CHECKER_TGT_INDIRECT_OPEN_VOLTAGE             (0.000)

#define TMBD_CHECKER_MAX_DIRECT_OPEN_VOLTAGE   \
       (TMBD_CHECKER_TGT_DIRECT_OPEN_VOLTAGE+TMBD_CHECKER_DIRECT_OPEN_VOLTAGE_TOLERANCE)
#define TMBD_CHECKER_MIN_DIRECT_OPEN_VOLTAGE   \
       (TMBD_CHECKER_TGT_DIRECT_OPEN_VOLTAGE-TMBD_CHECKER_DIRECT_OPEN_VOLTAGE_TOLERANCE)

#define TMBD_CHECKER_MAX_INDIRECT_OPEN_VOLTAGE   \
       (TMBD_CHECKER_TGT_INDIRECT_OPEN_VOLTAGE+TMBD_CHECKER_INDIRECT_OPEN_VOLTAGE_TOLERANCE)
#define TMBD_CHECKER_MIN_INDIRECT_OPEN_VOLTAGE   \
       (TMBD_CHECKER_TGT_INDIRECT_OPEN_VOLTAGE-TMBD_CHECKER_INDIRECT_OPEN_VOLTAGE_TOLERANCE)

//------------------------------------------------------------------------------
// The 1 MegOhm inputs are tested by forcing 0V and expecting about 2uA

#define TMBD_25V_TERMINATION_TEST_VOLTAGE                 (0.0)
#define TMBD_25V_TERMINATION_CURRENT_CLAMP                (5.0e-6)
#define TMBD_25V_TERMINATION_CURRENT_TOLERANCE            (0.260e-6)

// Calpot setting has a small effect on termination current.
// Limits are for calpot settings of 0, Nominal, and 255
// Nominal values are -1.97V for both ranges, 1.97/985k = -2ua@0V

#define TMBD_25V_IMPEDANCE_TGT_0                          (960.0E3)
#define TMBD_25V_IMPEDANCE_TGT_NOM                        (985.0E3)
#define TMBD_25V_IMPEDANCE_TGT_255                        (995.0E3)

#define TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_0          (1.465)
#define TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_NOM        (1.810)
#define TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_255        (2.040)

#define TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_0          (TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_0   / TMBD_25V_IMPEDANCE_TGT_0)
#define TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_NOM        (TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_NOM / TMBD_25V_IMPEDANCE_TGT_NOM)
#define TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_255        (TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_255 / TMBD_25V_IMPEDANCE_TGT_255)

#define TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_0          \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_0   + TMBD_25V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_NOM        \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_NOM + TMBD_25V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_255        \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_255 + TMBD_25V_TERMINATION_CURRENT_TOLERANCE)

#define TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_0          \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_0   - TMBD_25V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_NOM        \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_NOM - TMBD_25V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_255        \
       (TMBD_25V_TERMINATION_TGT_CURRENT_WIPER_255 - TMBD_25V_TERMINATION_CURRENT_TOLERANCE)

//------------------------------------------------------------------------------

#define TMBD_100V_TERMINATION_TEST_VOLTAGE                (0.0)
#define TMBD_100V_TERMINATION_CURRENT_CLAMP               (5.0e-6)
#define TMBD_100V_TERMINATION_CURRENT_TOLERANCE           (0.290e-6)

#define TMBD_100V_IMPEDANCE_TGT_0                         (960.0E3)
#define TMBD_100V_IMPEDANCE_TGT_NOM                       (985.0E3)
#define TMBD_100V_IMPEDANCE_TGT_255                       (995.0E3)

#define TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_0         (1.54)
#define TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_NOM       (1.945)
#define TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_255       (2.195)

#define TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_0         (TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_0   / TMBD_100V_IMPEDANCE_TGT_0)
#define TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_NOM       (TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_NOM / TMBD_100V_IMPEDANCE_TGT_NOM)
#define TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_255       (TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_255 / TMBD_100V_IMPEDANCE_TGT_255)

#define TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_0          \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_0   + TMBD_100V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_NOM        \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_NOM + TMBD_100V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_255        \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_255 + TMBD_100V_TERMINATION_CURRENT_TOLERANCE)

#define TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_0          \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_0   - TMBD_100V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_NOM        \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_NOM - TMBD_100V_TERMINATION_CURRENT_TOLERANCE)
#define TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_255        \
       (TMBD_100V_TERMINATION_TGT_CURRENT_WIPER_255 - TMBD_100V_TERMINATION_CURRENT_TOLERANCE)

//------------------------------------------------------------------------------

//---------------------------------------------------------------------
tm_rslt TmbdOpenCircuitTest::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  Logger.displayTestTitle("tmu_ck: Open Circuit Termination Test");

  if (Tmbdfx_DirectPathOpenCircuit_Test)
  {
    Logger.dlog_printf("\n");
    Logger.displaySubTitle("tmu_ck: Direct Path Termination Test");

    TmbdOviForceIMeasureV TestDirect(
      /* desc     */ "Vterm Direct 50 Ohm Path",
      /* path     */ MSD_TMU_DIRECT_PATH,
      /* filter   */ MSD_TMU_FILTER_NONE,
      /* calpot   */ 0,
      /* minLimit */ TMBD_CHECKER_MIN_DIRECT_OPEN_VOLTAGE,
      /* maxLimit */ TMBD_CHECKER_MAX_DIRECT_OPEN_VOLTAGE,
      /* force    */ TMBD_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
      /* clamp    */ TMBD_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP);

    TestDirect.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_IndirectPathOpenCircuit_Test)
  {
    Logger.dlog_printf("\n");
    Logger.displaySubTitle("tmu_ck: Indirect Path Termination Test");

    TmbdOviForceIMeasureV TestIndirect(
      /* desc     */ "Vterm Indirect 50 Ohm Path",
      /* path     */ MSD_TMU_INDIRECT_PATH,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ 0,
      /* minLimit */ TMBD_CHECKER_MIN_INDIRECT_OPEN_VOLTAGE,
      /* maxLimit */ TMBD_CHECKER_MAX_INDIRECT_OPEN_VOLTAGE,
      /* force    */ TMBD_INDIRECT_OPEN_CIRCUIT_TEST_CURRENT,
      /* clamp    */ TMBD_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP);

    TestIndirect.TestPinGroup(Test_pins);
  }

  // SPR138213
  char desc[100];

  if (Tmbdfx_Buffered25VOpenCircuit_Test)
  {
    Logger.dlog_printf("\n");
    Logger.displaySubTitle("tmu_ck: 25V Path Termination Test");

    if (Tmbdfx_Buffered25VOpenCircuitWiper_Test)
    {
      snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 25V Path Wiper=0",
        TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_0, TMBD_25V_IMPEDANCE_TGT_0/1000);
      TmbdOviFVMI Test25VWiper0(
        /* desc     */ desc,
        /* path     */ MSD_TMU_BUFFERED_PATH_25V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 0,
        /* minLimit */ TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_0,
        /* maxLimit */ TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_0,
        /* force    */ TMBD_25V_TERMINATION_TEST_VOLTAGE,
        /* clamp    */ TMBD_25V_TERMINATION_CURRENT_CLAMP);

      Test25VWiper0.TestPinGroup(Test_pins);
    }

    snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 25V Path",
      TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_NOM, TMBD_25V_IMPEDANCE_TGT_NOM/1000);
    TmbdOviFVMI Test25V(
      /* desc     */ desc,
      /* path     */ MSD_TMU_BUFFERED_PATH_25V,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ TMP_BUFFERED_PATH_25V_NOM_TRIM,
      /* minLimit */ TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_NOM,
      /* maxLimit */ TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_NOM,
      /* force    */ TMBD_25V_TERMINATION_TEST_VOLTAGE,
      /* clamp    */ TMBD_25V_TERMINATION_CURRENT_CLAMP);

    Test25V.TestPinGroup(Test_pins);

    if (Tmbdfx_Buffered25VOpenCircuitWiper_Test)
    {
      snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 25V Path Wiper=255",
        TMBD_25V_TERMINATION_TGT_VOLTAGE_WIPER_255, TMBD_25V_IMPEDANCE_TGT_255/1000);
      TmbdOviFVMI Test25VWiper255(
        /* desc     */ desc,
        /* path     */ MSD_TMU_BUFFERED_PATH_25V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 255,
        /* minLimit */ TMBD_25V_TERMINATION_MIN_CURRENT_WIPER_255,
        /* maxLimit */ TMBD_25V_TERMINATION_MAX_CURRENT_WIPER_255,
        /* force    */ TMBD_25V_TERMINATION_TEST_VOLTAGE,
        /* clamp    */ TMBD_25V_TERMINATION_CURRENT_CLAMP);

      Test25VWiper255.TestPinGroup(Test_pins);
    }
  } // end if (Tmbdfx_Buffered25VOpenCircuit_Test)

  if (Tmbdfx_Buffered100VOpenCircuit_Test)
  {
    Logger.dlog_printf("\n");
    Logger.displaySubTitle("tmu_ck: 100V Path Termination Test");

    if (Tmbdfx_Buffered100VOpenCircuitWiper_Test)
    {
      snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 100V Path Wiper=0",
        TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_0, TMBD_100V_IMPEDANCE_TGT_0/1000);
      TmbdOviFVMI Test100VWiper0(
        /* desc     */ desc,
        /* path     */ MSD_TMU_BUFFERED_PATH_100V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 0,
        /* minLimit */ TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_0,
        /* maxLimit */ TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_0,
        /* force    */ TMBD_100V_TERMINATION_TEST_VOLTAGE,
        /* clamp    */ TMBD_100V_TERMINATION_CURRENT_CLAMP);

      Test100VWiper0.TestPinGroup(Test_pins);
    }

    snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 100V Path",
      TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_NOM, TMBD_100V_IMPEDANCE_TGT_NOM/1000);
    TmbdOviFVMI Test100V(
      /* desc     */ desc,
      /* path     */ MSD_TMU_BUFFERED_PATH_100V,
      /* filter   */ MSD_TMU_FILTER_100KHZ,
      /* calpot   */ TMP_BUFFERED_PATH_100V_NOM_TRIM,
      /* minLimit */ TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_NOM,
      /* maxLimit */ TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_NOM,
      /* force    */ TMBD_100V_TERMINATION_TEST_VOLTAGE,
      /* clamp    */ TMBD_100V_TERMINATION_CURRENT_CLAMP);

    Test100V.TestPinGroup(Test_pins);

    if (Tmbdfx_Buffered100VOpenCircuitWiper_Test)
    {
      snprintf(desc, sizeof(desc), "Ibias @ 0V (%4.2fV/%3.0fK) 100V Path Wiper=255",
        TMBD_100V_TERMINATION_TGT_VOLTAGE_WIPER_255, TMBD_100V_IMPEDANCE_TGT_255/1000);
      TmbdOviFVMI Test100VWiper255(
        /* desc     */ desc,
        /* path     */ MSD_TMU_BUFFERED_PATH_100V,
        /* filter   */ MSD_TMU_FILTER_100KHZ,
        /* calpot   */ 255,
        /* minLimit */ TMBD_100V_TERMINATION_MIN_CURRENT_WIPER_255,
        /* maxLimit */ TMBD_100V_TERMINATION_MAX_CURRENT_WIPER_255,
        /* force    */ TMBD_100V_TERMINATION_TEST_VOLTAGE,
        /* clamp    */ TMBD_100V_TERMINATION_CURRENT_CLAMP);

      Test100VWiper255.TestPinGroup(Test_pins);
    }
  } // end if (Tmbdfx_Buffered100VOpenCircuit_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdOpenCircuitTest::Execute */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::MakeReady( EVt_MethodStages  )
{
} // TmbdOpenCircuitTest::MakeReady */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::StartUp( void )
{
} // TmbdOpenCircuitTest::StartUp */

//------------------------------------------------------------------------------
boolean TmbdOpenCircuitTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdOpenCircuitTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdOpenCircuitTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdOpenCircuitTest::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdOpenCircuitTest::Reset */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::Release( void )
{
} // TmbdOpenCircuitTest::Release */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::Help( void )
{
} // TmbdOpenCircuitTest::Help */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::ProgramLoad( void )
{
} // TmbdOpenCircuitTest::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::ProgramUnLoad( void )
{
} // TmbdOpenCircuitTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::ProcessStart( void )
{
} // TmbdOpenCircuitTest::ProcessStart */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::ProcessEnd( void )
{
} // TmbdOpenCircuitTest::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdOpenCircuitTest::ResetRecover( void )
{
} // TmbdOpenCircuitTest::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdOpenCircuitTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdOpenCircuitTest::CompileDate */

