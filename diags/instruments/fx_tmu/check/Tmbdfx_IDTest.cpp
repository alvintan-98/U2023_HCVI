////////////////////////////////////////////////////////////////////////////////////
//
//          Confidential and Proprietary.  Copyright 2007 by LTX,
//                         San Jose, California.
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//                         All Rights Reserved.
//
//    LTX reserves all rights, title and interest with respect to copying,
//    modification or the distribution of such software programs and associated
//    documentation.
//
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  Tmbdfx_IDTest.cxx
//
// Purpose: TestMethod file for "TMBDFX DIRECT" checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_IDTest.hxx"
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
#include "Tmbdfx_IDTest.mid"

#include "tmuChecker.h"
#include "include/testScape_obj.hxx"
#include "tmuDefines.h"
#include "InitTester.h"

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------
// This function checks the FPGA versions for the TMBD2 plus FXTMP only.
// All older TMBD's and TMU's return UNTESTED
//---------------------------------------------------------------------
// Valid ID's for TMBD's are:
//
//   TH_TMBDFX_DIR_TMP        974-1108-00
//   TH_TMBDFX_DIR_TMP_REFCLK 974-1110-00
//
//   TH_TMBDFX_DIR            974-1107-00   UNTESTED
//   TH_TMBDFX_DIR_REFCLK     974-1109-00   UNTESTED
//
//   TH_TMBDFX                974-1010-00   UNTESTED
//   TH_TMBDFX_TMU            974-1011-00   UNTESTED
//   TH_TMBDFX_TMU_REFCLK     974-0500-00   UNTESTED
//   TH_TMBDFX_REFCLK         974-1012-00   UNTESTED
//---------------------------------------------------------------------

static void Tmbdfx_IdTest(const EV_Pgid& PinsParam)
{
  // Using "Flt" datalogger to enable STDF output
  DiagCriteriaFlt Logger;
  Logger.setDisplayType(SlotChanDisplay);
  Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
  Logger.setTestIDIncrement(0);
  Logger.setErrorPresent();
  Logger.setAttributeColumnWidth(0);
  Logger.setUnit('\0');
  Logger.set(DecimalFormat); // Also works for double's
  Logger.setScale(DLOG_SCALE_NONE);

  EV_Pgid         pin;
  evPinIterator   pinLoop(PinsParam);
  pinLoop.Start();
  for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
  {
    const int cage = GETTMUCRATE(pin);
    const int slot = GETTMUSLOT(pin);
    int32 fmt128   = cage*128;

    int32 errval = 0;
    USHORT reg_val = TS_Objs.readID_Reg(cage, TMBD_FX_BOARD_ID);
    USHORT tmbd_id = (reg_val & 0x03FFF);
    int32 tmbd_fpga_rev = tr_read_int(TPA_0, TMREV, ~fmt128, &errval);
    int32 tmu_fpga_rev  = tr_read_int(TPA_0, TUREV, ~fmt128, &errval);
    if ( !EVt_CONNECTED_TO_TESTER) {
      tmbd_id = 1010;
      tmbd_fpga_rev = TMBD_DIR_FPGA_MIN_REV;
      tmu_fpga_rev  = FXTMP_FPGA_MIN_REV;
    }
    int32 tmbd_fpga_subrev = (tmbd_fpga_rev >> 8) & 0xff;
    int32 tmu_fpga_subrev  = (tmu_fpga_rev  >> 8) & 0xff;

    Logger.setTestID(10);
    Logger.setLower(1010);
    Logger.setUpper(1010);
    Logger.between(DCV::SlotChannel{slot, 0}, tmbd_id, "Tmbdfx ID");

    char dmsg[128];
    if (tmbd_fpga_subrev != 0)
      sprintf(dmsg, "Tmbdfx FPGA Revision %d.%d",
        (tmbd_fpga_rev & 0xff), tmbd_fpga_subrev);
    else
      sprintf(dmsg, "Tmbdfx FPGA Revision");
    Logger.setTestID(20);
    Logger.setLower(TMBD_DIR_FPGA_MIN_REV);
    Logger.setUpper(TMBD_DIR_FPGA_MAX_REV);
    Logger.between(DCV::SlotChannel{slot, 0}, (tmbd_fpga_rev & 0xff), dmsg);

    if (tmu_fpga_subrev != 0)
      sprintf(dmsg, "FXTMP FPGA Revision %d.%d",
        (tmu_fpga_rev & 0xff), tmu_fpga_subrev);
    else
      sprintf(dmsg, "FXTMP FPGA Revision");
    Logger.setTestID(30);
    Logger.setLower(FXTMP_FPGA_MIN_REV);
    Logger.setUpper(FXTMP_FPGA_MAX_REV);
    Logger.between(DCV::SlotChannel{slot, 0}, (tmu_fpga_rev & 0xff), dmsg);
  }

  return;

} // Tmbdfx_IdTest()


// Check to see if the OVI is calibrated.  Cal valid status is stored on a
// per-tester basis, not per board, so if one OVI is un-calibrated, all OVI's
// are effectively un-calibrated, and will fail this test.
static bool OviTest(const EV_Pgid& pinGroup,
   DiagCriteriaFlt& Logger)
{
  StiViBoard      *oviBoard;
  StiVi           *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  bool test_passed = true;
  const char      *testDescrip = "OVI Calibration Status";

  evPinIterator   pinLoop(pinGroup);
  pinLoop.Start();
  EV_Pgid pin = pinLoop.Next();
  const int oviSlot = GETOVISLOT(pin);

  oviBoard = (StiViBoard*) ovi->GetBoard(oviSlot);
  CCV_STATE  calStatus = oviBoard->GetCalibrated();

  if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

  // Log result
  {
     if ( !EVt_CONNECTED_TO_TESTER) {
       calStatus = CCV_PASSED;
     }

	 if (calStatus != CCV_PASSED) {
	    printf("\nOVI in slot %d is not calibrated.  Exiting!\n",
			oviSlot);
       return(FALSE);
	 }
  }

  if (! test_passed) {
    BreakOnFail::create()->now(testDescrip);
  }
  else {
    BreakInTest::create()->now(testDescrip);
  }

  return (test_passed);

}  // OviTest()


//------------------------------------------------------------------------------
tm_rslt Tmbdfx_IDTest::Execute( void )
{
  DiagCriteriaFlt Logger;
  tm_rslt result = NO_TEST;

  Logger.displayTestTitle("tmu_ck: Board Id Test");

  if (Tmbdfx_Id_Test)
  {
    Tmbdfx_IdTest(Test_pins);
    if ((Logger.getTestResult() == FAIL) || (result == FAIL)) {
       result = FAIL;
    }
    else {
       result = PASS;
    }
  }

  Logger.displayTestSummary();
  Logger.dlog_printf("\n");
  Logger.dlog_printf("tmu_ck: OVI Cal Test");

  if (Ovi_Cal_Test)
  {
    bool oviStatus = OviTest(Test_pins, Logger);
    if ((Logger.getTestResult() == FAIL) || (result == FAIL) ||
          (oviStatus != true)) {
       result = NO_TEST;
    }
    else {
       result = PASS;
    }
  }

  return result;

} // Tmbdfx_IDTest::Execute */


//------------------------------------------------------------------------------
void Tmbdfx_IDTest::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_IDTest::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::StartUp( void )
{
} // Tmbdfx_IDTest::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_IDTest::ParamCheck( void )
{
  if (Test_pins.Valid())
    return(true);

  printf("Invalid Pgid in Tmbdfx_IDTest: Test_pins\n");
  return false;

} // Tmbdfx_IDTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_IDTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_IDTest::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_IDTest::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::Release( void )
{
} // Tmbdfx_IDTest::Release */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::Help( void )
{
} // Tmbdfx_IDTest::Help */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::ProgramLoad( void )
{
} // Tmbdfx_IDTest::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::ProgramUnLoad( void )
{
} // Tmbdfx_IDTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::ProcessStart( void )
{
} // Tmbdfx_IDTest::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::ProcessEnd( void )
{
} // Tmbdfx_IDTest::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_IDTest::ResetRecover( void )
{
} // Tmbdfx_IDTest::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_IDTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_IDTest::CompileDate */

