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
// Module:  Tmbdfx_Register.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_Register.hxx"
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
#include "Tmbdfx_Register.mid"

#include "tmuChecker.h"
#include "include/testScape_obj.hxx"

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------


static boolean Tmbdfx_RegisterTest(const EV_Pgid& TestPins)
{
   boolean  testStatus = TRUE;
   int32 noMask32 = 0xFFFFFFFF;
   int32 reg_value       = 0x0;
   int32 reg_write       = 0x0;
   int32 reg_expected    = 0x0;
   int32 reg_return_mod  = 0x0;
   int32 reg_return      = 0x0;
   int32 errval, *errptr = &errval;
   int AddShift = 15;
   int AddMask           = 0x000001ff;
   int j;
   int index;
   char dlogStr[128];
   EV_Pgid         pin;
   evPinIterator   pinLoop(TestPins);

   DiagCriteriaInt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(HexFormat);
//   Logger.setUnit('\0');
   Logger.setAttributeColumnWidth(0);
   Logger.displaySubTitle("tmu_ck: Tmbdfx Register Test");

   // Array of Tmbdfx_Register Format128 registers to test
   reg_names TmbdFormat128RegArray[] =
   {
      _TMTEST1,   // FMT128-104        RW E0340200 TMBD TEST REGISTER
      TMBUSENB,   // FMT128-022        RW E00B0200 TMBD BUS ENABLE REGISTER
      TMINSTRIG1, // FMT128-106        RW E0350200 TMU TRIGGER SELECT REGISTER
      TMSTART,    // FMT128-108        RW E0360200 TMU START SELECT REGISTER
      TMSTOP,     // FMT128-109        RW E0368200 TMU STOP SELECT REGISTER
      //TUBDCTL,    // FMT128-220        RW E06E0200 TMU BOARD CONTROL REGISTER
      TUCH0CTRL,  // FMT128-115        RW E0398200 TMU Ch0 CONTROL REGISTER
      LAST_REG
   };


   // Array of FacFx Format000 registers to test
   reg_names FacFormat000RegArray[] =
   {
      _FCTEST1,   // FMT000-396        RW E0C64000 FAC TEST REGISTER
      FCJTAG,     // FMT000-466        RW E0E84000 FAC JTAG PROM REGISTER
      LAST_REG
   };

   // Array of RefClkFx Format000 registers to test
   reg_names RefClkFormat000RegArray[] =
   {
      RCJTAG,      // FMT000-014       RW E0074000 REFCLK JTAG PROM REGISTER
      RCTEST,      // FMT000-015       RW E007C000 REFCLK TEST REGISTER
      LAST_REG
   };

   //Array of TmuFx Format000 registers to test
   reg_names TmuFormat128RegArray[] =
   {
       TUTEST,   //FMT128-104   RW E0340200      Test Register 1
       LAST_REG
   };

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// TmbdFormat128RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    pinLoop.Start();
    for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
    {
        const int slot = GETTMUSLOT(pin);
        int32 fmt000   = GETTMUCRATE(pin);
        int32 fmt128   = fmt000 * 128;

        for (j = 0; TmbdFormat128RegArray[j] != LAST_REG; j++)
        {
            for (index = 0; index < DiagInfoSize; index++)
                if (DiagInfo[index].index == TmbdFormat128RegArray[j])
                    break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** Tmbdfx Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits;

            tr_write_int(reg_name, ~fmt128, reg_write, 0);

        } // end TmbdFormat128RegArray write loop

        // Read data = address from all Format128registers of TMBD-FX
        for (j = 0; TmbdFormat128RegArray[j] != LAST_REG; j++)
        {
            for (index=0; index < DiagInfoSize;index++)
                if (DiagInfo[index].index == TmbdFormat128RegArray[j])
                    break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** Tmbdfx_Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);
            reg_return = tr_read_int(TPA_0, reg_name, ~fmt128, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

            sprintf(dlogStr, EVc_getname_from_regname(reg_name));
            Logger.setLower (reg_expected);
            Logger.setTarget(reg_expected);
            Logger.setUpper (reg_expected);
            testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, reg_return_mod, dlogStr );

        } // end for (j)
   } // end for (pin)


    // TMU Register Test
    Logger.displaySubTitle("tmu_ck: Tmu Register Test");
    pinLoop.Start();
    for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
    {
       const int slot = GETTMUSLOT(pin);
       int32 fmt000   = GETTMUCRATE(pin);
       int32 fmt128   = fmt000 * 128;

       for (j = 0; TmuFormat128RegArray[j] != LAST_REG; j++)
       {
           for (index = 0; index < DiagInfoSize; index++)
               if (DiagInfo[index].index == TmuFormat128RegArray[j])
                   break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** Tmufx Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits;

            tr_write_int(reg_name, ~fmt128, reg_write, 0);

        } // end TmuFormat128RegArray write loop

        //Read data = address from all Format128registers of TMU-FX
        for (j = 0; TmuFormat128RegArray[j] != LAST_REG; j++)
        {

            for (index=0; index < DiagInfoSize;index++)
                if (DiagInfo[index].index == TmuFormat128RegArray[j])
                    break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** Tmufx_Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);
            reg_return = tr_read_int(TPA_0, reg_name, ~fmt128, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

            sprintf(dlogStr, EVc_getname_from_regname(reg_name));
            Logger.setLower (reg_expected);
            Logger.setTarget(reg_expected);
            Logger.setUpper (reg_expected);
            testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, reg_return_mod, dlogStr);
        }
    }

    // FAC Register Test

    int32 fmt000 = 0; // Remainder of this function is "One board per system"

//    if ((ev_ts->GetBdStatus(EVb_FACFX, ~fmt000, 0) == INSTALLED))
    {
        Logger.displaySubTitle("tmu_ck: Fac Register Test");

        for (j = 0; FacFormat000RegArray[j] != LAST_REG; j++)
        {
            for (index = 0; index < DiagInfoSize; index++)
                if (DiagInfo[index].index == FacFormat000RegArray[j])
                    break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** Facfx Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits;

            tr_write_int(reg_name, ~fmt000, reg_write, 0);

        }  //FacFormat000RegArray write loop

        //Read data = address from all Format128registers of TMU-FX
        for (j = 0; FacFormat000RegArray[j] != LAST_REG; j++)
        {
			pinLoop.Start();
			pin = pinLoop.Next();
		    const int slot = GETTMUSLOT(pin);

            for (index=0; index < DiagInfoSize;index++)
                if (DiagInfo[index].index == FacFormat000RegArray[j])
                    break;

                // Check for valid register name
                if (index >= DiagInfoSize)
                {
                    printf("*** Facfx_Register Format128 Register Test found incorrect register index of %d\n", index);
                    testStatus = FALSE;
                    continue;
                }

            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);
            reg_return = tr_read_int(TPA_0, reg_name, ~fmt000, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

            sprintf(dlogStr, EVc_getname_from_regname(reg_name));
            Logger.setLower (reg_expected);
            Logger.setTarget(reg_expected);
            Logger.setUpper (reg_expected);
			// SPR 122365:  datalog as TMBD slot, not as FAC / SBB
            testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, reg_return_mod, dlogStr);
        }   // for j
    }   // if ((ev_ts->GetBdStatus()

    tr_write_int(TMBUSENB, ~fmt000, 0x2, 0); //Disable Refclk bus in TMBDs
    tr_write_int(TMBUSENB, ~fmt000, 0x3, 0); //Enable Refclk bus in TMBDs

    if (TS_Objs.boardPresent(REFCLK_FX_BOARD_ID))
    {
        Logger.displaySubTitle("tmu_ck: Refclk Register Test");

        for (j = 0; RefClkFormat000RegArray[j] != LAST_REG; j++)
        {
            for (index = 0; index < DiagInfoSize; index++)
                if (DiagInfo[index].index == RefClkFormat000RegArray[j])
                    break;

            // Check for valid register name
            if (index >= DiagInfoSize)
            {
                printf("*** RefClkfx Register Format128 Register Test found incorrect register index of %d\n", index);
                testStatus = FALSE;
                continue;
            }

            // Get the register address, appropriate channel number, and write data = address
            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            // Get base address and shift to LSB's
            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits;

            tr_write_int(reg_name, ~fmt000, reg_write, 0);
        } //FacFormat000RegArray write loop

        //Read data = address from all Format128registers of TMU-FX
        for (j = 0; RefClkFormat000RegArray[j] != LAST_REG; j++)
        {
			pinLoop.Start();
			pin = pinLoop.Next();
		    const int slot = GETTMUSLOT(pin);

            for (index=0; index < DiagInfoSize;index++)
                if (DiagInfo[index].index == RefClkFormat000RegArray[j])
                    break;

                // Check for valid register name
                if (index >= DiagInfoSize)
                {
                    printf("*** RefClkfx_Register Format128 Register Test found incorrect register index of %d\n", index);
                    testStatus = FALSE;
                    continue;
                }

            reg_names reg_name = (reg_names)(DiagInfo[index].index);

            reg_value = (DiagInfo[index].base >> AddShift) & AddMask;
            reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);
            reg_return = tr_read_int(TPA_0, reg_name, ~fmt000, errptr);
            reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

            sprintf(dlogStr, EVc_getname_from_regname(reg_name));
            Logger.setLower (reg_expected);
            Logger.setTarget(reg_expected);
            Logger.setUpper (reg_expected);
			// SPR 122365:  datalog as TMBD slot, not as FAC / SBB
            testStatus &= Logger.equal(DCV::SlotChannel{slot, 0}, reg_return_mod, dlogStr);
        }
    }
    tr_write_int(TMBUSENB, ~fmt000, 0x2, 0); //Disable Refclk bus in TMBDs

    return(testStatus);

} // end Tmbdfx_Register_RegisterTest



//------------------------------------------------------------------------------
tm_rslt Tmbdfx_Register::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Register Test");
  if (Tmbdfx_Register_Test)
  {
    Tmbdfx_RegisterTest(Test_pins);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Tmbdfx_Register::Execute */

//------------------------------------------------------------------------------
void Tmbdfx_Register::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_Register::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_Register::StartUp( void )
{
} // Tmbdfx_Register::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_Register::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Tmbdfx_Register::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_Register::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_Register::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_Register::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_Register::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_Register::Release( void )
{
} // Tmbdfx_Register::Release */

//------------------------------------------------------------------------------
void Tmbdfx_Register::Help( void )
{
} // Tmbdfx_Register::Help */

//------------------------------------------------------------------------------
void Tmbdfx_Register::ProgramLoad( void )
{
} // Tmbdfx_Register::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Register::ProgramUnLoad( void )
{
} // Tmbdfx_Register::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Register::ProcessStart( void )
{
} // Tmbdfx_Register::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_Register::ProcessEnd( void )
{
} // Tmbdfx_Register::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_Register::ResetRecover( void )
{
} // Tmbdfx_Register::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_Register::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_Register::CompileDate */

