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
// Module:  Tmbdfx_DataBus.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_DataBus.hxx"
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
#include "Tmbdfx_DataBus.mid"

#include "tmuChecker.h"
#include "include/testScape_obj.hxx"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------

boolean SlidingBitTestHugeReg (
  reg_names regName,
  int32     mask32,
  const int slot)
{
   DiagCriteriaInt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(HexFormat);
   Logger.setAttributeColumnWidth(0);

   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32;  //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval;
   int32 errval, *errptr = &errval;
   int j;
   const int cage = slot/32;
   int32 fmt128 = cage*128;

   // WALKING ONES
   regWrite32 = 0x00000000;
   sprintf(dlogStr, "%s Walking 1 Test", EVc_getname_from_regname(regName));
   for (j = 0; j < 32; j++)
   {
      regWrite32 = 1 << j;
      regWriteMask32 = regWrite32; //(regWrite32 & mask32);
      tr_write_int(regName, ~fmt128, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~fmt128, errptr) & mask32;

      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   // WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   sprintf(dlogStr, "%s Walking 0 Test", EVc_getname_from_regname(regName));
   for (j = 0; j < 32; j++)
   {
      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~fmt128, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~fmt128, errptr) & mask32;
      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   tr_write_int(regName, ~fmt128, 0x00000000, 0); //reset register to all zeros
   return(testStatus);

} // end SlidingBitTestHugeReg()


static boolean SlidingBitTestHugeRegFmt0 (reg_names regName,
	int32 mask32,
	const int slot)
{
   DiagCriteriaInt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(HexFormat);
   Logger.setAttributeColumnWidth(0);

   int32 fmt000 = 0;

   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32; //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval;
   int32 errval, *errptr = &errval;
   int j;

   //WALKING ONES
   sprintf(dlogStr, "%s FMT000 Walking 1 Test", EVc_getname_from_regname(regName));
   regWrite32 = 0x00000000;
   for (j = 0; j < 32; j++)
   {
      regWrite32 = 1 << j;
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~fmt000, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~fmt000, errptr) & mask32;
      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
	  // SPR 122365:  log slot as TMBD, not as FAC / backplane.
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   //WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   sprintf(dlogStr, "%s FMT000 Walking 0 Test", EVc_getname_from_regname(regName));
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~fmt000, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~fmt000, errptr) & mask32;
      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   tr_write_int(regName, ~fmt000, 0x00000000, 0); //reset register to all zeros
   return(testStatus);

} // end SlidingBitTestHugeRegFmt0


static boolean SlidingBitTestHugeRegFmt0_tmu(
  reg_names regName,
  int32     mask32,
  const int slot)
{
   DiagCriteriaInt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(HexFormat);
   Logger.setAttributeColumnWidth(0);

   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32; //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval;
   int32 errval, *errptr = &errval;
   int j;
   const int instance = (slot/32) * 128;   // SPR 127145

   //WALKING ONES
   sprintf(dlogStr, "%s FMT000 Walking 1 Test", EVc_getname_from_regname(regName));
   regWrite32 = 0x00000000;
   for (j = 0; j < 32; j++)
   {
      regWrite32 = 1 << j;
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~instance, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~instance, errptr) & mask32;
      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   //WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   sprintf(dlogStr, "%s FMT000 Walking 0 Test", EVc_getname_from_regname(regName));
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
      regWriteMask32 = (regWrite32 & mask32);
      tr_write_int(regName, ~instance, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~instance, errptr) & mask32;
      Logger.setLower (regWriteMask32);
      Logger.setUpper (regWriteMask32);
      Logger.setTarget(regWriteMask32);
      testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, rdval, dlogStr);
   }

   tr_write_int(regName, ~instance, 0x00000000, 0); //reset register to all zeros
   return(testStatus);

} // end SlidingBitTestHugeRegFmt0


static boolean Tmbdfx_DataBusTest(const EV_Pgid& TestPins)
{
   boolean testStatus = TRUE;
   EV_Pgid         pin;
   evPinIterator   pinLoop(TestPins);
   int32 noMask32 = 0xFFFFFFFF;

   pinLoop.Start();
   for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
   {
     const int slot = GETTMUSLOT(pin);
     testStatus &= SlidingBitTestHugeReg(_TMTEST1, noMask32, slot);
   }

   return(testStatus);

} // end Tmbdfx_DataBus_DataBusTes()



static boolean Facfx_DataBusTest(const EV_Pgid& TestPins)
{
   boolean testStatus = TRUE;
   int32 noMask32 = 0xFFFFFFFF;
   unsigned short  noMask16 = 0xFFFF;
   EV_Pgid         pin;
   evPinIterator   pinLoop(TestPins);

   // SPR 122365:  datalog slot as TMBD, not as FAC / backplane.
   pinLoop.Start();
   pin = pinLoop.Next();
   const int slot = GETTMUSLOT(pin);

   testStatus = SlidingBitTestHugeRegFmt0(_FCTEST1, noMask32, slot);

   return(testStatus);

} // end Tmbdfx_DataBus_DataBusTest()


static boolean RefClkfx_DataBusTest(const EV_Pgid& TestPins)
{
   boolean testStatus = TRUE;
   int32 noMask32 = 0xFFFFFFFF;
   int32 fmt000   = 0;
   EV_Pgid         pin;
   evPinIterator   pinLoop(TestPins);

   // SPR 122365:  datalog slot as TMBD, not as FAC / backplane.
   pinLoop.Start();
   pin = pinLoop.Next();
   const int slot = GETTMUSLOT(pin);

   tr_write_int(TMBUSENB, ~fmt000, 0x3, 0);
   testStatus &= SlidingBitTestHugeRegFmt0(RCTEST, noMask32, slot);
   tr_write_int(TMBUSENB, ~fmt000, 0x2, 0);

   return(testStatus);

} // end Tmbdfx_DataBus_DataBusTest()



static boolean Tmufx_DataBusTest(const EV_Pgid& TestPins)
{
   boolean testStatus = TRUE;
   int32 noMask32 = 0xFFFFFFFF;
   EV_Pgid         pin;
   evPinIterator   pinLoop(TestPins);

   pinLoop.Start();
   for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
   {
     const int slot   = GETTMUSLOT(pin);
     const int fmt000 = GETTMUCRATE(pin);

     tr_write_int(TMBUSENB, ~fmt000, 0xC, 0);
     testStatus &= SlidingBitTestHugeRegFmt0_tmu(TUTEST, noMask32, slot);
     tr_write_int(TMBUSENB, ~fmt000, 0x8, 0);
   }
   return(testStatus);

}  // Tmbdfx_DataBusTest


//------------------------------------------------------------------------------
tm_rslt Tmbdfx_DataBus::Execute( void )
{
   int32 boardnum = 0;
   int32 fmt000 = 0;
   DiagCriteriaFlt Logger;
   Logger.displayTestTitle("tmu_ck: DataBus Test");

   if (Tmbdfx_DataBus_Test)
   {
     Logger.displaySubTitle("tmu_ck: Tmbdfx DataBus Test");

     Tmbdfx_DataBusTest(Test_pins);
   }

   if (Facfx_DataBus_Test)
   {
//     if ((ev_ts->GetBdStatus(EVb_FACFX, ~fmt000, boardnum) == INSTALLED))
//     {
       Logger.displaySubTitle("tmu_ck: Facfx DataBus Test");

       Facfx_DataBusTest(Test_pins);
//     }
   }

   if (RefClkfx_DataBus_Test)
   {
//      ((ev_ts->GetBdStatus(EVb_TMBDFX, ~fmt000, boardnum) == INSTALLED))
     if ((ev_ts->GetBdStatus(EVb_TMBDFX_TMBD3_TMP_REFCLK, ~fmt000, boardnum) == INSTALLED) ||
         (ev_ts->GetBdStatus(EVb_TMBDFX_TMBD3_REFCLK,     ~fmt000, boardnum) == INSTALLED)
        )
     {
       Logger.displaySubTitle("tmu_ck: RefClkfx DataBus Test");

       RefClkfx_DataBusTest(Test_pins);
     }
   }

   if (Tmufx_DataBus_Test)
   {
     Logger.displaySubTitle("tmu_ck: Tmu DataBus Test");

     Tmufx_DataBusTest(Test_pins);
   }

   //Logger.displayTestSummary();
   return Logger.getTestResult();

} // Tmbdfx_DataBus::Execute */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_DataBus::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::StartUp( void )
{
} // Tmbdfx_DataBus::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_DataBus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Tmbdfx_DataBus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_DataBus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_DataBus::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_DataBus::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::Release( void )
{
} // Tmbdfx_DataBus::Release */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::Help( void )
{
} // Tmbdfx_DataBus::Help */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::ProgramLoad( void )
{
} // Tmbdfx_DataBus::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::ProgramUnLoad( void )
{
} // Tmbdfx_DataBus::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::ProcessStart( void )
{
} // Tmbdfx_DataBus::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::ProcessEnd( void )
{
} // Tmbdfx_DataBus::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_DataBus::ResetRecover( void )
{
} // Tmbdfx_DataBus::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_DataBus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_DataBus::CompileDate */

