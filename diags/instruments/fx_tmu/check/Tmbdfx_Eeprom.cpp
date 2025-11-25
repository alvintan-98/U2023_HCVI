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
// Module:  Tmbdfx_Eeprom.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_Eeprom.hxx"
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
#include "Tmbdfx_Eeprom.mid"

#include "tmuChecker.h"
#include "include/testScape_obj.hxx"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//   Tmbdfx_EepromTest()
// This test returns Pass, Fail, or NO_TEST,
// based on the Eeprom read status and contents.
//   PASS = System contains at least one TMP,
//            Tmbd part numbers = 974-1108 or 974-1110
//   FAIL = Cannot read EEPROM on at least one board
//   NO_TEST = All EEPROM's good, no TMP's in system
// All older TMBD's and TMU's return NO_TEST
//
static void Tmbdfx_EepromTest(const EV_Pgid& pinGroup)
{
  DiagCriteriaInt Logger;
  Logger.setDisplayType(SlotChanDisplay);
  Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
  Logger.setTestIDIncrement(0);
  Logger.setErrorPresent();
  Logger.set(DecimalFormat);
  Logger.setAttributeColumnWidth(0);

#if 0
  // Avoid doing setUnit() for DiagCriteriaInt since it causes the results to
  // be displayed in floating point format rather than integer format.
  Logger.setUnit('\0');
#endif

  EV_Pgid         pin;
  evPinIterator   pinLoop(pinGroup);
  pinLoop.Start();
  for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
  {
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;

    const int cage       = GETTMUCRATE(pin);
    const int slot       = GETTMUSLOT(pin);

    {
      const char *boardName = "TMBD";
      int board_id = TMBD_FX_BOARD_ID;
      int LoLimit = 9741108;
      int HiLimit = 9741110;
      int tgt     = 9741110;
      if (cage != 0)
        tgt       = 9741108;

      // The rest of this { block } of code has modifications
      // for "if (integer_part_number == 9741109)"

      char serial_number[64];  memset(serial_number , 0, sizeof(serial_number));
      char part_number[64];    memset(part_number   , 0, sizeof(part_number));
      char version_number[64]; memset(version_number, 0, sizeof(version_number));
      char board_revision[64]; memset(board_revision, 0, sizeof(board_revision));
      char dmsg[512];

      int readStatus = TS_Objs.readEEPROM(cage, board_id,
        &serial_number[0], &part_number[0], &version_number[0], &board_revision[0]);
      if (!EVt_CONNECTED_TO_TESTER)
      {
        readStatus = 1;
        sprintf(serial_number, "%d", 11111111 * (cage+1));
        if (cage == 0)
          sprintf(part_number, "%s", "974-1110");
        else
          sprintf(part_number, "%s", "974-1108");
      }
      // Logger.printf is disabled when set to Fails-Only.
      // use printf() for serial number to make sure it always prints
      printf("Slot %3d %s Part Number   : %s-%s-%s\n",
        slot, boardName, part_number, version_number, board_revision);
      printf("Slot %3d %s Serial Number : %s\n",
        slot, boardName, serial_number);

      Logger.setTestID(0);
      if (!readStatus)
      {
        Logger.setUpper(FALSE);
        Logger.setLower(FALSE);
        Logger.setTarget(FALSE);

        sprintf(dmsg, "%s Eeprom read failure", boardName);
        Logger.equal(DCV::SlotChannel{slot, 0}, TRUE, dmsg);
      }
      else
      {
        char* l;
        char *boardTypePtr = strtok_r(part_number, "-", &l);
        int integer_part_number = strtol(boardTypePtr, (char **)NULL, 10);
        integer_part_number *= 10000;
        boardTypePtr = strtok_r(NULL, "-", &l);
        if (boardTypePtr)
           integer_part_number += strtol(boardTypePtr, (char **)NULL, 10);

        switch (integer_part_number) {
          case 9741108:
          case 9741110:
            break;    // keep going ...
          default:
            continue; // to next pinLoop
        }

        Logger.setLower(LoLimit);
        Logger.setUpper(HiLimit);
        Logger.setTarget(tgt);

        sprintf(dmsg, "%s part number", boardName);
        Logger.between(DCV::SlotChannel{slot, 0}, integer_part_number, dmsg);
	
        int integer_serial_num = strtol(serial_number, (char **)NULL, 10);

        Logger.setTestID(10);
        Logger.setLower(integer_serial_num);
        Logger.setUpper(integer_serial_num);
        Logger.setTarget(integer_serial_num);

        sprintf(dmsg, "%s serial number", boardName);
        Logger.between(DCV::SlotChannel{slot, 0}, integer_serial_num, dmsg);
      }
    }

    if (tr_sp->reset_flag != EVs_RUN_MODE) return;

  } // end for (pin)

} // Tmbdfx_Eeprom_EepromTest


//------------------------------------------------------------------------------
tm_rslt Tmbdfx_Eeprom::Execute( void )
{
  DiagCriteriaInt Logger;
  Logger.displayTestTitle("tmu_ck: EEPROM Test");

  if (Tmbdfx_EEPROM_Test)
  {
    Tmbdfx_EepromTest(Test_pins);
  }

  return Logger.getTestResult();

} // Tmbdfx_Eeprom::Execute */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_Eeprom::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::StartUp( void )
{
} // Tmbdfx_Eeprom::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_Eeprom::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Tmbdfx_Eeprom::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_Eeprom::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_Eeprom::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_Eeprom::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::Release( void )
{
} // Tmbdfx_Eeprom::Release */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::Help( void )
{
} // Tmbdfx_Eeprom::Help */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::ProgramLoad( void )
{
} // Tmbdfx_Eeprom::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::ProgramUnLoad( void )
{
} // Tmbdfx_Eeprom::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::ProcessStart( void )
{
} // Tmbdfx_Eeprom::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::ProcessEnd( void )
{
} // Tmbdfx_Eeprom::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_Eeprom::ResetRecover( void )
{
} // Tmbdfx_Eeprom::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_Eeprom::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_Eeprom::CompileDate */

