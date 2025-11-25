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
// Module:  SyncBusTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060310  htc  Rev. 1.0  Created 
//          060313  htc  Rev. 1.1  Changed datalogger to global object.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "SyncBusTest.hxx"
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
#include "SyncBusTest.mid"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "Source/IDrivers/IDrivers.h"

using namespace DCV;
// Local Utilities

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace
{
   char SubTitle_arg[2][128]         = {"PEC16_CheckSyncBus", "PECHD_CheckSyncBus"};

   dcv_Boardtype BoardType_arg[2]    = {dcv_PEC16, dcv_PECFX2};

   int NumberOfTests_arg[2]          = {0, 0};
   int NumberOfFails_arg[2]          = {0, 0};
}

tm_rslt SyncBusTest::Execute( void )
{
	DiagCriteriaInt log;
#if 0
   EVt_global_result = NO_TEST;
#endif
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
#if 0
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
#endif
   boolean*                            Clock_Test_arg       = ( boolean* )Clock_Test.GetArray(); 
   boolean*                            Trigger_Test_arg     = ( boolean* )Trigger_Test.GetArray(); 
#if 0
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
#endif
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
   int column = 0;

   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   char                    title[256];
   char                    msgBuff[1024];
   int32                   pinNum(0), i(0);
   int                     Head = 0;
   int                     pecSlot = 0;
   int                     pecNum = 0;
   int                     k(0);
   unsigned short          reg_val(0);
   int32                   enable_value(0);
   int32                   expected_value_0(0);
   int32                   expected_value_1(0);
   DiagPinInfo pinInfo(Head,PinUT);

#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckSyncBus");
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   DLog.SetTestTitle(title);
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   
   for (column = 0; column < number_of_columns; column++){

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////
#if 0
   if (!TestEnable_arg[column] || tr_sp->reset_flag != EVs_RUN_MODE)
      EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Test PatSlaveSyncBus 
   //////////////////////////////////////////////////////////////////////////////////////////////
#if 0
   DLog.DispSubTitle((char*)(EV_NS(evc_RunTime::GetTestColTitle(column))));
#endif
   DLog.DispSubTitle(SubTitle_arg[column]);
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   
   //////////////////////////////////////////////////////////////////
   // Initial the Digital System with clocks, edge delays and formats
   //////////////////////////////////////////////////////////////////
   int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));

   setupHV_Pins(PinUT);

   if (Clock_Test_arg[column])
   {
      DLog.Printf("       Pec SyncBus CLOCK Test\n");
      DLog.setTestIDIncrement(0);

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         // One test per board so skip to every 16th pin
         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         
         if (pinNum%PINS_PER_PE != 0) continue;

         initSyncBusSystem();

         // Get PEC slot
         pecSlot = PinToTestHeadSlot(pinNum);
#if 0
         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            printf("Testing Pec for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
         else
            printf(".");
#endif
         sprintf(msgBuff,"Testing Pec for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
         log.dlog_printf(msgBuff);
         for (k = 0; k <= 7; k++) // line counter
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            if (k==0) // syncbus line 1
            {
               enable_value=0x101;
               expected_value_1=0x101;
               expected_value_0=0x100;
            }
            if (k==1) // syncbus line 2
            {
               enable_value=0x202;
               expected_value_1=0x202;
               expected_value_0=0x200;
            }
            if (k==2) // syncbus line 3
            {
               enable_value=0x404;
               expected_value_1=0x404;
               expected_value_0=0x400;
            }
            if (k==3) 
            {
               enable_value=0x808;
               expected_value_1=0x808;
               expected_value_0=0x800;
            }
            if (k==4) 
            {
               enable_value=0x1010;
               expected_value_1=0x1010;
               expected_value_0=0x1000;
            }
            if (k==5) 
            {
               enable_value=0x2020;
               expected_value_1=0x2020;
               expected_value_0=0x2000;
            }
            if (k==6) 
            {
               enable_value=0x4040;
               expected_value_1=0x4040;
               expected_value_0=0x4000;
            }
            if (k==7) // syncbus line 8
            {
               enable_value=0x8080;
               expected_value_1=0x8080;
               expected_value_0=0x8000;
            }
         
            // Disable syncbus transceivers for all lines first
            StiIDriver::WriteRegister(pecSlot,0x00C,0x0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
         
            // Enable syncbus LVDS transceivers for line to be used in test
            // Drive and receive enable for LINE 'k+1' of syncbus trigger and clock 
            StiIDriver::WriteRegister(pecSlot,0x00C,enable_value);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
         
            // DRIVE syncbus CLOCK HIGH (syncbus trigger signal is held high)
            tr_write_int(FAFMTMDCTC, ~pinNum, 0x2f,0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
         
            // Read back state from BI register
            StiIDriver::ReadRegister(pecSlot, 0x00D, &reg_val, false);
            sprintf(msgBuff,"            Slot %d Syncbus CLOCK - Force 1 - Read= 0x%.8X, Expected= 0x%.8X",pecSlot, reg_val, expected_value_1);
            reg_val = tr_sp->hwp_to_hw ? (expected_value_1 & reg_val ) : expected_value_1;
            if (!DLog.Equal(pinNum,reg_val,expected_value_1,msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            // DRIVE syncbus clock LOW (syncbus trigger signal is held high)
            tr_write_int(FAFMTMDCTC, ~pinNum, 0x2b,0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
         
            // Read back state from BI register
            StiIDriver::ReadRegister(pecSlot, 0x00D, &reg_val, false);
         
            sprintf(msgBuff,"        Slot %d Syncbus CLOCK - Force 0 - Read= 0x%.8X, Expected= 0x%.8X",pecSlot, reg_val, expected_value_0);
            reg_val = tr_sp->hwp_to_hw ? (expected_value_1 & reg_val ) : expected_value_0;
       
            if (!DLog.Equal(pinNum,reg_val,expected_value_0,msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         } // for loop end (line counter)
      
         // Disable syncbus transceivers for all lines
         StiIDriver::WriteRegister(pecSlot,0x00C,0x0);
        
      } // for loop end (pin counter)
     // if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      log.dlog_printf("\n");
      DLog.setTestIDIncrement(1);
   }  //if (Clock_Test_arg[column])
   
   //-----------------------------------------------------------------------------------    
   // SYNCBUS TRIGGER TEST
   // Tests Syncbus clock signals at backplane LVDS transceivers by forcing Syncbus
   // clock signal in the CT Patgen on board and performing read-back via B/I FPGA
   //-----------------------------------------------------------------------------------

   if (Trigger_Test_arg[column])
   {
      DLog.Printf("       Pec SyncBus TRIGGER Test\n");
      DLog.setTestIDIncrement(0);
   
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         // One test per board so skip to every 16th pin
         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         if (pinNum%PINS_PER_PE != 0) continue;

         // Get PEC slot
         pecSlot = PinToTestHeadSlot(pinNum);
#if 0
         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            printf("Testing Pec for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
         else
            printf(".");
#endif
          sprintf(msgBuff,"Testing Pec for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
          log.dlog_printf(msgBuff);
         for (k = 0; k <= 7; k++) // line counter
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            if (k==0) // syncbus line 1
            {
               enable_value=0x101;
               expected_value_1=0x101;
               expected_value_0=0x001;
            }
            if (k==1) // syncbus line 2
            {
               enable_value=0x202;
               expected_value_1=0x202;
               expected_value_0=0x002;
            }
            if (k==2) // syncbus line 3
            {
               enable_value=0x404;
               expected_value_1=0x404;
               expected_value_0=0x004;
            }
            if (k==3) 
            {
               enable_value=0x808;
               expected_value_1=0x808;
               expected_value_0=0x008;
            }
            if (k==4) 
            {
               enable_value=0x1010;
               expected_value_1=0x1010;
               expected_value_0=0x0010;
            }
            if (k==5) 
            {
               enable_value=0x2020;
               expected_value_1=0x2020;
               expected_value_0=0x0020;
            }
            if (k==6) 
            {
               enable_value=0x4040;
               expected_value_1=0x4040;
               expected_value_0=0x0040;
            }
            if (k==7) // syncbus line 8
            {
               enable_value=0x8080;
               expected_value_1=0x8080;
               expected_value_0=0x0080;
            }

            // Disable syncbus transceivers for all lines first
            StiIDriver::WriteRegister(pecSlot, 0x00C, 0x0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);

            // Enable syncbus LVDS transceivers for line to be used in test
            // Drive and receive enable for LINE 'k+1' of syncbus trigger and clock 
            StiIDriver::WriteRegister(pecSlot, 0x00C, enable_value);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);

            // DRIVE syncbus TRIGGER HIGH
            tr_write_int(FAFMTMDCTC, ~pinNum, 0x2f,0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);

            // Read back state from BI register
            StiIDriver::ReadRegister(pecSlot, 0x00D, &reg_val, false);
            sprintf(msgBuff,"        Slot %d Syncbus TRIGGER Error - Force 1 - Read= 0x%.8X, Expected= 0x%.8X",pecSlot, reg_val, expected_value_1);
            reg_val = tr_sp->hwp_to_hw ? (expected_value_1 & reg_val ) : expected_value_1;
            if (!DLog.Equal(pinNum,  reg_val , expected_value_1,msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }

            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            // DRIVE syncbus trigger LOW
            tr_write_int(FAFMTMDCTC, ~pinNum, 0x22,0);
            EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);

            // Read back state from BI register
            StiIDriver::ReadRegister(pecSlot, 0x00D, &reg_val, false);
            sprintf(msgBuff,"        Slot %d Syncbus TRIGGER  - Force 0 - Read= 0x%.8X, Expected= 0x%.8X",pecSlot, reg_val, expected_value_0);
            reg_val = tr_sp->hwp_to_hw ? (expected_value_1 & reg_val ) : expected_value_0;
            if (!DLog.Equal(pinNum, reg_val ,expected_value_0,msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         } // for loop end (line counter)

         // Disable syncbus transceivers for all lines
         StiIDriver::WriteRegister(pecSlot, 0x00C, 0x0);
      } // for loop end (pin counter)
     // if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      log.dlog_printf("\n");
      DLog.setTestIDIncrement(1);
   }  //if (Clock_Test_arg[column])   

   /////////////////////////////////////////////////////////////////////////////////
   // Clean up and pattern unload
   /////////////////////////////////////////////////////////////////////////////////
   forceIdle();
   disconnectRelays();

   /////////////////////////////////////////////////////////////////////////////////
   // DLOG Final Test results
   /////////////////////////////////////////////////////////////////////////////////
   TotalTests += NumberOfTests_arg[column];
   TotalFails += NumberOfFails_arg[column];
#if 0
   DLog.DisplayFailPins();
#endif
   }
#if 0
   DLog.DisplayTestSummary();

   EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;

   EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif

   return ((tm_rslt)FALSE);
} // SyncBusTest::Execute */

//------------------------------------------------------------------------------
void SyncBusTest::MakeReady( EVt_MethodStages  )
{
} // SyncBusTest::MakeReady */

//------------------------------------------------------------------------------
void SyncBusTest::StartUp( void )
{
} // SyncBusTest::StartUp */

//------------------------------------------------------------------------------
boolean SyncBusTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // SyncBusTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue SyncBusTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // SyncBusTest::RTParamCheck */

//------------------------------------------------------------------------------
void SyncBusTest::Reset( void )
{
} // SyncBusTest::Reset */

//------------------------------------------------------------------------------
void SyncBusTest::Release( void )
{
} // SyncBusTest::Release */

//------------------------------------------------------------------------------
void SyncBusTest::Help( void )
{
} // SyncBusTest::Help */

//------------------------------------------------------------------------------
void SyncBusTest::ProgramLoad( void )
{
} // SyncBusTest::ProgramLoad */

//------------------------------------------------------------------------------
void SyncBusTest::ProgramUnLoad( void )
{
} // SyncBusTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void SyncBusTest::ProcessStart( void )
{
} // SyncBusTest::ProcessStart */

//------------------------------------------------------------------------------
void SyncBusTest::ProcessEnd( void )
{
} // SyncBusTest::ProcessEnd */

//------------------------------------------------------------------------------
void SyncBusTest::ResetRecover( void )
{
} // SyncBusTest::ResetRecover */

//------------------------------------------------------------------------------
const char* SyncBusTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // SyncBusTest::CompileDate */

