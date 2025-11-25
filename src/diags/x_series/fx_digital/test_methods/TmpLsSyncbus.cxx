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
// Module:  TmpLsSyncbus.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060310  htc  Rev. 1.0  Created 
//          060313  htc  Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "TmpLsSyncbus.hxx"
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
#include "TmpLsSyncbus.mid"
#include "PinToSlot.h"  //for PinToTestHeadSlot

#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup
#include <IDrivers/IDriver.h>
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

# define Upper16PinsSlot 32
static void HVrelaysetup(DiagPinInfo& pinInfo);

static int readstatus(int pec)
{
   unsigned short   val(0);
   int tmpSlot(0); // TMBD pin
   int virt_slot = pec;
   
   if ((virt_slot >= 0) && (virt_slot <= 7)) {  // crate 0
      tmpSlot = 17;
   } 
   else if ((virt_slot >= 8) && (virt_slot <= 15)) {  // crate 1
      tmpSlot = 17 + 32;
   }
   else if ((virt_slot >= 16) && (virt_slot <= 23)) {  // crate 2
      tmpSlot = 17 + 32*2;
   }
   else if ((virt_slot >= 24) && (virt_slot <= 31)) {  // crate 3
      tmpSlot = 17 + 32*3;
   }

   StiIDriver::ReadRegister(tmpSlot, 0x011, &val, false);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   return val;

}

//------------------------------------------------------------------------------
void TmpLsSyncbus::setupTask(evc_Pgid testPins)
{
	    const int max_column = 1;

	    //set up test input parameters


	    //std::string taskName = "Tmp_LsSyncbus";
		XS_VerifyPinGroup (testPins);
		PinUT = testPins;
		bool tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Tmp_LsSyncbus", tmpBool)) TestEnable= tmpBool;
			else	TestEnable= false;
	    PatternFile = NULL;
	    TimingFile  = NULL;
	    tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Clock_Test", tmpBool)) Clock_Test= tmpBool;
			else	Clock_Test= false;
	    tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Trigger_Test", tmpBool)) Trigger_Test= tmpBool;
			else	Trigger_Test= false;

		GenericInt = 0;
		GenericInt_1 =0;
	    GenericFloat =0;
	    DiagSupportAPI::GetTaskParameter("Pin_per_board", Pin_per_board, 0);
	    Channel_cpmhi = TRUE;
	    Syncbus_polarity = FALSE;
	    BoardType = dcv_Boardtype::dcv_PEC;
	    AnalysisSwitch = SWITCH_ON;
	    CharacterizationSwitch = SWITCH_ON;
	    NumberOfTests = 0;
	    NumberOfFails = 0;
	    TotalTests = 0;
	    TotalFails = 0;

}

//------------------------------------------------------------------------------
tm_rslt TmpLsSyncbus::Execute( void )
{
	//EVt_global_result = NO_TEST;
   TotalTests = 0;
   TotalFails = 0;
   NumberOfTests = 0;
   NumberOfFails = 0;
   char                    title[256];
   char                    msgBuff[1024];
   int                     pinNum, i;
   int                     Head    = 0;
   int                     pecSlot = 0;
   int                     pecNum  = 0;
   int                     k;
   int                     pstmux_sp  = 0x9080;
   int                     pstmux_st  = 0x8090;
   int                     pinperpe   = Pin_per_board;
   int                     pstmux_mask = 0xf;
   int                     pstmux_cmp;
   boolean                 polarity; 
   unsigned short          reg_val;
   int32                   expected_value_0;
   int32                   expected_value_1;

   XS_VerifyPinGroup (PinUT);
   dclLevelInit(PinUT);
   DiagPinInfo pinInfo(Head,PinUT);
//     FILE* the_file;
//     the_file= fopen("/u/pyakovle/Dump/ParametersDump.txt","w");
//     DebugDump( the_file,0 );
//     fclose(the_file	);

   sprintf(title,"digital_ck:%s","Tmp_LsSyncbus_Test");//(char*)(EV_NS(evc_RunTime::GetTestObjectName()))
   DiagCriteriaInt Criteria;
   Criteria.set(HexFormat);
   Criteria.setBounds(0, 1024);
   DLog.SetTestTitle(title);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////

  // if (!TestEnable || tr_sp->reset_flag != EVs_RUN_MODE)
  //    EVt_TM_RETURN(EVt_global_result, EVt_result_colors);

   //////////////////////////////////////////////////////////////////
   // Initial the Digital System with clocks, edge delays and formats
   //////////////////////////////////////////////////////////////////
   XS_VerifyPinGroup (PinUT);
   initDigitalSystem(PinUT);
   HVrelaysetup(pinInfo);
   int entries = Entries(pinInfo, BdEnumToBd(BoardType));

   if (Clock_Test)
   {
      Criteria.displaySubTitle("PecFx SyncBus CLOCK Test");
      Criteria.setTestIDIncrement(0);
      pstmux_cmp = Channel_cpmhi ? 1 : 0;
      polarity   = Syncbus_polarity;
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType));
         // Get PEC slot
         pecNum = pinNum / PINS_PER_PE;
         pecSlot = PinToTestHeadSlot (pinNum);

         if ((pinNum % pinperpe) != 0) continue;
         if (!TmpSlotAvailable (pecNum%Upper16PinsSlot)) continue;

         sprintf(msgBuff,"Syncbus initialized.\n");
         initSyncBusSystem();

         BreakInTest::create()->now(msgBuff);

         tr_write_int(CBALL, ~0, 3,0);
         tr_write_int(FAFMTMD, ~0, 0x20,0);
         tr_write_int(CBALL, ~0, 2,0);

         sprintf(msgBuff,"Testing PecFx for slot %d (channels %d -> %d)\n", pecSlot, pecNum * 16, (pecNum * 16) + 15);
         Criteria.dlog_printf(msgBuff);
         for (k = 0; k <= 7; k++) // line counter
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            expected_value_1 = 0x001 << k;
            expected_value_0 = 0x000;

            Criteria.setTarget(expected_value_1);
               
            tr_write_int (PSTMUX, ~pinNum, ((((((pinNum%PINS_PER_PE)% 4) << 2) & pstmux_mask) | pstmux_cmp ) << 8) | pstmux_sp | 0x80, 0); // pin 0 right now. CPMH0
            tr_write_int (TMUSEL, ~pinNum, 0x924, 0);                 // initialize
            tr_write_int (TMUSEL2, ~pinNum, 0x80808080, 0);                 // initialize
            tr_write_int (TMUSEL, ~pinNum, (0x4 | ((pinNum%PINS_PER_PE)/4)), 0);    // TMU stop select
            int pin_sel = (pinNum < 512) ? ((pinNum% PINS_PER_PE)/4) : (((pinNum% PINS_PER_PE)/4) | 0x4);
            tr_write_int (TMUSEL2, ~pinNum, (0x81808080 | (pin_sel)), 0);    // TMU stop select
            tr_write_int (FAFMTMD, ~pinNum, 0x2c,0);
            EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);       // WaitmSec(1000);
          
            TmpsetuptriggerandClk(pecNum%Upper16PinsSlot, true, false, k, 0, polarity, false, 0, 0);
            
            // DRIVE syncbus CLOCK HIGH (syncbus trigger signal is held high)
            tr_write_int(FAFMTMD, ~pinNum, 0x2f,0);
            EVt_delay(40e-6, "Delay added", __FILE__, __LINE__);
         
            // Read back state from BI register
            reg_val = readstatus(pecNum%Upper16PinsSlot) & expected_value_1;
            sprintf(msgBuff,"Syncbus #%d CLOCK - Force 1 - Read = 0x%.8X, Expected = 0x%.8X", k+1, reg_val, expected_value_1);
        
            if (!Criteria.equal(pinNum,(expected_value_1 & reg_val ),msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
               NumberOfFails++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
            }
         
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            Criteria.setTarget(expected_value_0);
            // DRIVE syncbus clock LOW (syncbus trigger signal is held high)
            tr_write_int(FAFMTMD, ~pinNum, 0x2b,0);
            EVt_delay(40e-6, "Delay added", __FILE__, __LINE__);
         
            // Read back state from BI register
            reg_val = readstatus(pecNum%Upper16PinsSlot) & expected_value_1;
         
            sprintf(msgBuff,"Syncbus #%d CLOCK - Force 0 - Read = 0x%.8X, Expected = 0x%.8X", k+1, reg_val, expected_value_0);
         
            if (!Criteria.equal(pinNum,(expected_value_1 & reg_val ),msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
               NumberOfFails++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
            }
         } // for loop end (line counter)
      
         tr_write_int (TMUSEL, ~pinNum, 0x924, 0);                 // initialize
         tr_write_int (TMUSEL2, ~pinNum, 0x80808080, 0);                 // initialize
      } // for loop end (pin counter)

      sprintf(msgBuff,"\n");
      Criteria.dlog_printf(msgBuff);
      Criteria.setTestIDIncrement(1);
   }  //if (Clock_Test)
   
   //-----------------------------------------------------------------------------------    
   // SYNCBUS TRIGGER TEST
   // Tests Syncbus clock signals at backplane LVDS transceivers by forcing Syncbus
   // clock signal in the CT Patgen on board and performing read-back via B/I FPGA
   //-----------------------------------------------------------------------------------

   if (Trigger_Test)
   {
      Criteria.displaySubTitle("PecFx SyncBus TRIGGER Test");
      Criteria.setTestIDIncrement(0);
      pstmux_cmp = Channel_cpmhi ? 1 : 0;
      polarity   = Syncbus_polarity;
   
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         
         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType));

         // Get PEC slot
         pecNum = pinNum / PINS_PER_PE;
         pecSlot = PinToTestHeadSlot (pinNum);

         if ((pinNum % pinperpe) != 0) continue;
         if (!TmpSlotAvailable (pecNum%Upper16PinsSlot)) continue;

         tr_write_int(CBALL, ~0, 3,0);
         tr_write_int(FAFMTMD, ~0, 0x20,0);
         tr_write_int(CBALL, ~0, 2,0);

         sprintf(msgBuff,"Testing PecFx for for slot %d (channels %d -> %d)\n", pecSlot, pecNum * 16, (pecNum * 16) + 15);
         Criteria.dlog_printf(msgBuff);
         for (k = 0; k <= 7; k++) // line counter
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            expected_value_1 = 0x100 << k;
            expected_value_0 = 0x000;
            Criteria.setTarget(expected_value_1);

            tr_write_int (PSTMUX, ~pinNum, (((((pinNum%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((pinNum%PINS_PER_PE) +1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
            tr_write_int (TMUSEL, ~pinNum, 0x924, 0);                                // initialize
            tr_write_int (TMUSEL2, ~pinNum, 0x80808080, 0);                 // initialize
            tr_write_int (FAFMTMD, ~pinNum, 0x20,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);
            tr_write_int (TMUSEL, ~pinNum, 0xa00 | ((0x4 | ((pinNum%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((pinNum%PINS_PER_PE)/4)), 0);  // TMU stop select
            int pin_sel = (pinNum < 512) ? ((pinNum% PINS_PER_PE)/4) : (((pinNum% PINS_PER_PE)/4) | 0x4);
            tr_write_int (TMUSEL2, ~pinNum, (0x81808080 | pin_sel | (pin_sel << 16)), 0);    // TMU stop select
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);

            TmpsetuptriggerandClk(pecNum%Upper16PinsSlot, true, true, k, 0, false, false, 0, 0);

            strcat(msgBuff, " - Halt On Test - After setup!");
            BreakInTest::create()->now(msgBuff);
            
            // DRIVE syncbus TRIGGER HIGH
            tr_write_int (FAFMTMD, ~pinNum, 0x2f,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);

            int Clkpin = ((pinNum%4 == 0) || (pinNum%4 == 1) || (pinNum%4 == 2)) ? ( pinNum + 1) : pinNum - 3;
            tr_write_int (FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);
            tr_write_int (FAFMTMD, ~Clkpin, 0x2f,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);
            tr_write_int (FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);
            tr_write_int (FAFMTMD, ~Clkpin, 0x2f,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);
            tr_write_int (FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);                 // WaitmSec(1000);


            reg_val = readstatus(pecNum%Upper16PinsSlot) & expected_value_1;

            sprintf(msgBuff,"Syncbus# %d TRIGGER - Force 1 - Read = 0x%.8X, Expected = 0x%.8X", k+1, reg_val, expected_value_1);
            if (!Criteria.equal(pinNum, (expected_value_1 & reg_val ), msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               //BreakOnFail::create()->now(msgBuff);
               NumberOfTests++;
               NumberOfFails++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
            }

            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            Criteria.setTarget(expected_value_0);


            // DRIVE syncbus TRIGGER LOW
            tr_write_int(FAFMTMD, ~pinNum, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);


            strcat(msgBuff, " - Halt On Test - After setup!");
            BreakInTest::create()->now(msgBuff);

            tr_write_int(FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);
            tr_write_int(FAFMTMD, ~Clkpin, 0x2f,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);
            tr_write_int(FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);
            tr_write_int(FAFMTMD, ~Clkpin, 0x2f,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);
            tr_write_int (FAFMTMD, ~Clkpin, 0x2b,0);
            EVt_delay(200e-9, "Delay added", __FILE__, __LINE__);               // WaitmSec(1000);

            // Read back state from BI register
            reg_val = readstatus(pecNum%Upper16PinsSlot) & expected_value_1;

            sprintf(msgBuff,"Syncbus# %d TRIGGER  - Force 0 - Read = 0x%.8X, Expected = 0x%.8X", k+1, reg_val, expected_value_0);
            if (!Criteria.equal(pinNum,(expected_value_1 & reg_val ),msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               //BreakOnFail::create()->now(msgBuff);
               NumberOfTests++;
               NumberOfFails++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               BreakInTest::create()->now(msgBuff);
               NumberOfTests++;
            }
         } // for loop end (line counter)
         tr_write_int (TMUSEL, ~pinNum, 0x924, 0);                                // initialize
         tr_write_int (TMUSEL2, ~pinNum, 0x80808080, 0);                 // initialize

      } // for loop end (pin counter)

      sprintf(msgBuff,"\n");
      Criteria.dlog_printf(msgBuff);
      Criteria.setTestIDIncrement(1);
   }  //if (Clock_Test)   

   /////////////////////////////////////////////////////////////////////////////////
   // Clean up and pattern unload
   /////////////////////////////////////////////////////////////////////////////////
   forceIdle();
   disconnectRelays();
   TmpResettriggerandClk();
   /////////////////////////////////////////////////////////////////////////////////
   // DLOG Final Test results
   /////////////////////////////////////////////////////////////////////////////////
   TotalTests += NumberOfTests;
   TotalFails += NumberOfFails;
   //Criteria.displayFailPinList();
   //Criteria.displayTestSummary();

  // EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   tm_rslt testResult = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
   return(testResult);
} // TmpLsSyncbus::Execute */

void HVrelaysetup(DiagPinInfo& pinInfo)
{
   int pin, i;
   for (i = 0; i < pinInfo.noHVEntries; i++)
   {
      pin = pinInfo.availHVPins[i];
      tr_write_int(PERLY, ~pin, 0x3300, 0);
   }
}


//------------------------------------------------------------------------------
void TmpLsSyncbus::MakeReady( EVt_MethodStages  )
{
} // TmpLsSyncbus::MakeReady */

//------------------------------------------------------------------------------
void TmpLsSyncbus::StartUp( void )
{
} // TmpLsSyncbus::StartUp */

//------------------------------------------------------------------------------
boolean TmpLsSyncbus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmpLsSyncbus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmpLsSyncbus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmpLsSyncbus::RTParamCheck */

//------------------------------------------------------------------------------
void TmpLsSyncbus::Reset( void )
{
} // TmpLsSyncbus::Reset */

//------------------------------------------------------------------------------
void TmpLsSyncbus::Release( void )
{
} // TmpLsSyncbus::Release */

//------------------------------------------------------------------------------
void TmpLsSyncbus::Help( void )
{
} // TmpLsSyncbus::Help */

//------------------------------------------------------------------------------
void TmpLsSyncbus::ProgramLoad( void )
{
} // TmpLsSyncbus::ProgramLoad */

//------------------------------------------------------------------------------
void TmpLsSyncbus::ProgramUnLoad( void )
{
} // TmpLsSyncbus::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmpLsSyncbus::ProcessStart( void )
{
} // TmpLsSyncbus::ProcessStart */

//------------------------------------------------------------------------------
void TmpLsSyncbus::ProcessEnd( void )
{
} // TmpLsSyncbus::ProcessEnd */

//------------------------------------------------------------------------------
void TmpLsSyncbus::ResetRecover( void )
{
} // TmpLsSyncbus::ResetRecover */

//------------------------------------------------------------------------------
const char* TmpLsSyncbus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmpLsSyncbus::CompileDate */

