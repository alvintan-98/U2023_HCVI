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
// Module:  RegBurstTest.cxx
//
// Author:  Bojan Rip 
//
// Purpose: TestMethod file for PECFX checker
//
// Description:	This module verifies the functionality of the SEND Triggering modes (END, IMMEDIATE) of the PEC FX 
//                Register Capture FPGA. The test is performed as multi step process:
//                1) Send Start Parallel test
//                2) Send Trigger Immediate Parallel mode test
//                3) Send Trigger Immediate Serial 64-bit LSBF test
//                4) Send Trigger End Parallel mode test
//                5) Send Trigger End Serial 64-bit LSBF test
//                6) Send Trigger Immediate Serial 48-bit LSBF test
//                7) Send Trigger End Serial 48-bit LSBF test
//                8) Send Trigger Immediate Serial 16-bit LSBF test
//                9) Send Trigger End Serial 16-bit LSBF test
// History:
// 	2/04/2005         1.0    Initial Revision based on v2.8 of Capture test                                      Bojan Rip
//                               includes Send Trigger Immediate parallel test                                          
// 	2/06/2005         1.1    Added Send Trigger Immediate Serial 64 bit test                                     Bojan Rip
// 	2/08/2005         1.2    Added Send Trigger END Parallel and Serial 64 bit tests                             Bojan Rip
// 	2/09/2005         1.3    Added Send Trigger END and Immediate Serial 48 bit tests                            Bojan Rip
// 	2/09/2005         1.4    Added Send Trigger Immediate Serial 16 bit test                                     Bojan Rip
// 	3/21/2006         1.5    Modified all Send Trigger Immediate Serial tests                                    David L Boudreau
// 	3/23/2006         1.6    Added Send Trigger End Serial tests                                                 David L Boudreau
//                               Added Parallel Start Test
// 	3/23/2006         1.7    Modified Parallel Start Test                                                        David L Boudreau
//      2006/06/20  -mpb- 1.8    Ported to enVision test method.  Created from PecFx_PatCpmRegSendTriggerTest.cpp
//      2006/08/08  -mpb- 1.9    SPR 107986 - Reordered some of the register writes in setup section of
//                               all serial tests to fix problems observed when running these tests by
//                               themselves.  Fixed datalogging problems.  Removed usage of pattern burst
//                               timeout as it wasn't used in the original implementation.
//      2007/02/26  -mpb- 2.0    SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "RegSendTrig.hxx"
#include "RegSendTrig.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

// External utilities
//extern "C" TESTAPP_API int PecFx_CpmMemoryDump(const char *filename);
#if 0
extern "C" TESTAPP_API int PecFx_SendMemoryDump(const char *filename);
extern "C" TESTAPP_API int PecFx_CaptureMemoryDump(const char *filename);
#endif


static void simple_busyPoll( int timeout)
{
   int Busy, i;

   Busy = tr_read_int(0, TSBUSY, ~0, 0);

   for ( i = 0; (i <= timeout) && ((Busy & EVr_AC_BUSY_BIT) != 0); i++) 
   {
      Busy = tr_read_int(0, TSBUSY, ~0, 0);
   }
   
   if ( (i > timeout) && ((Busy & EVr_AC_BUSY_BIT) != 0))
   {
      printf( "Pattern Time Out\n");
      tr_write_int(TSSMODE, ~0, 0x0A, 0);
   }
}

static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void BurstAt (DiagNormalRun& ExecPatt,DiagLoaders& load,char* labelName, int timeout = 0);
static void HVrelaysetup(DiagPinInfo& pinInfo);

namespace
{
   char PatternFile_arg[2][128]     = {"'PatCpmRegSendTriggerTest.pat'", "'PatCpmRegSendTriggerTest_HD.pat'"};
   char TimingFile_arg[2][128]      = {"' '", "' '"};

   char SubTitle_arg[2][128]         = {"PEC16_RegSendTrig", "PECHD_RegSendTrig"};

   char SequenceTable_arg[2][128]   = {"'p16_start'",                "'p16_start_hd'"               };
   char SequenceTable_1_arg[2][128] = {"'s16lsb_start'",             "'s16lsb_start_hd'"            };
   char SequenceTable_2_arg[2][128] = {"'p16_trigger_immediate'",    "'p16_trigger_immediate_hd'"   };
   char SequenceTable_3_arg[2][128] = {"'p16_trigger_end'",          "'p16_trigger_end_hd'"         };
   char SequenceTable_4_arg[2][128] = {"'s64lsb_trigger_immediate'", "'s64lsb_trigger_immediate_hd'"};
   char SequenceTable_5_arg[2][128] = {"'s64lsb_trigger_end'",       "'s64lsb_trigger_end_hd'"      };
   char SequenceTable_6_arg[2][128] = {"'s16lsb_trigger_immediate'", "'s16lsb_trigger_immediate_hd'"};
   char SequenceTable_7_arg[2][128] = {"'s16lsb_trigger_end'",       "'s16lsb_trigger_end_hd'"      };
   char SequenceTable_8_arg[2][128] = {"'s48lsb_trigger_immediate'", "'s48lsb_trigger_immediate_hd'"};
   char SequenceTable_9_arg[2][128] = {"'s48lsb_trigger_end'",       "'s48lsb_trigger_end_hd'"      };

   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};

   int NumberOfTests_arg[2]         = {0, 0};
   int NumberOfFails_arg[2]         = {0, 0};
   int GenericInt_arg[2]            = {0x7000, 0x7000};

   boolean Global_Fail_arg[2]       = {FALSE, FALSE};
   boolean Cycle_Count_arg[2]       = {FALSE, FALSE};
   boolean NoMarkerCal_arg[2]       = {TRUE, TRUE};
   boolean Fail_Count_arg[2]        = {TRUE, TRUE};
   boolean FactoryTest_arg[2]       = {FALSE, FALSE};

   dcv_Clksel RefClock_arg[2]       = {Clk0, Clk0};

}
tm_rslt RegSendTrig::Execute( void )
{
   ///////////////////////////////////////////////////////////////////////////
   // DECLARE ALL VARIABLES AND ARRAYS
   ///////////////////////////////////////////////////////////////////////////

   XS_VerifyPinGroup(PinUT);

   #if 0
   EVt_global_result = NO_TEST;
#endif
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
#if 0
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
#endif
   boolean*                            Parallel_Start_arg   = ( boolean* )Parallel_Start.GetArray(); 
   boolean*                            Serial_16_Bit_LSBF_Start_arg = ( boolean* )Serial_16_Bit_LSBF_Start.GetArray(); 
   boolean*                            Parallel_Trigger_Immediate_arg = ( boolean* )Parallel_Trigger_Immediate.GetArray(); 
   boolean*                            Parallel_Trigger_End_arg = ( boolean* )Parallel_Trigger_End.GetArray(); 
   boolean*                            Serial_64_Bit_LSBF_Immediate_arg = ( boolean* )Serial_64_Bit_LSBF_Immediate.GetArray(); 
   boolean*                            Serial_64_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_64_Bit_LSBF_Trig_End.GetArray(); 
   boolean*                            Serial_16_Bit_LSBF_Trig_Immediate_arg = ( boolean* )Serial_16_Bit_LSBF_Trig_Immediate.GetArray(); 
   boolean*                            Serial_16_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_16_Bit_LSBF_Trig_End.GetArray(); 
   boolean*                            Serial_48_Bit_LSBF_Trig_Immediate_arg = ( boolean* )Serial_48_Bit_LSBF_Trig_Immediate.GetArray(); 
   boolean*                            Serial_48_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_48_Bit_LSBF_Trig_End.GetArray(); 
#if 0
   boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); 
   boolean*                            Fail_Count_arg       = ( boolean* )Fail_Count.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray();
   EV_String*                          SequenceTable_2_arg  = ( EV_String* )SequenceTable_2.GetArray();
   EV_String*                          SequenceTable_3_arg  = ( EV_String* )SequenceTable_3.GetArray();
   EV_String*                          SequenceTable_4_arg  = ( EV_String* )SequenceTable_4.GetArray();
   EV_String*                          SequenceTable_5_arg  = ( EV_String* )SequenceTable_5.GetArray();
   EV_String*                          SequenceTable_6_arg  = ( EV_String* )SequenceTable_6.GetArray();
   EV_String*                          SequenceTable_7_arg  = ( EV_String* )SequenceTable_7.GetArray();
   EV_String*                          SequenceTable_8_arg  = ( EV_String* )SequenceTable_8.GetArray();
   EV_String*                          SequenceTable_9_arg  = ( EV_String* )SequenceTable_9.GetArray();
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
#endif
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
#if 0
   boolean*                            FactoryTest_arg      = ( boolean* )FactoryTest.GetArray();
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

   char title[256];
   const int MAX_ERROR_COUNT = 10;   
   char slotNumBuff[1024];
   char msgBuff[1024];
   char	msgBuff2[1024];
   char patternPath[512];
   int  pinNum = 0, i = 0;
   int  pec_slot = 0;
   int  globalFail = 0;
   const int32 globalFailmask = 0x10001;
   int  channelFailed = 0;
   int32 channelFailCnt	= 0;
   int32 cycle_count = 0;
   int  max_errors  = MAX_ERROR_COUNT;
   int  error_count = 0;
   const int32 expected0 = 0;
   const int32 expected1 = 1;
   int  mem_addr;

   int  first_pin = 0;
   boolean first_pin_found = FALSE;


   //-----------------------------------------------------------------------------------

   unsigned short 
      patParallel_Start_Data[100],
      expectedParallel_Start_Data[100],

      patSerial_16lsbf_Start_Data[100],
      expectedPatSerial_16lsbf_Start_Data[100],

      patParallel_TriggerEnd_Data[100],
      patSerial_16lsbf_TriggerEnd_Data[100],
      patSerial_64lsbf_TriggerEnd_Data[100],
      patSerial_48lsbf_TriggerEnd_Data[100],

      patParallel_TriggerImm_Data[100],
      patSerial_16lsbf_TriggerImm_Data[100],
      patSerial_64lsbf_TriggerImm_Data[100],
      patSerial_48lsbf_TriggerImm_Data[100];

		
   ev_multi_int32
      triggerCapData[200],
      flags,
      capturedData;

   int Head = 0;
   DiagNormalRun          execPatt;

   DiagLoaders load;
   NewString   PatFile;
   NewString   TmgFile;
   NewString   SeqTable;
   NewString   SeqTable1;
   NewString   SeqTable2;
   NewString   SeqTable3;
   NewString   SeqTable4;
   NewString   SeqTable5;
   NewString   SeqTable6;
   NewString   SeqTable7;
   NewString   SeqTable8;
   NewString   SeqTable9;
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   HVrelaysetup(pinInfo);
#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckRegSendTrig");
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   DLog.SetTestTitle(title);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   
   for (column = 0; column < number_of_columns; column++){

      //////////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      /////////////////////////////////////////////////////////////////////////////////////////////
      
      if (!TestEnable_arg[column]) continue;
#if 0
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
      
      DLog.DispSubTitle((char*)(EV_NS(evc_RunTime::GetTestColTitle(column))));
#endif
      DLog.DispSubTitle(SubTitle_arg[column]);
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(1, 0, 1024);
      int timeout = GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column];
      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTable);
      removeQuotes(SequenceTable_1_arg[column], SeqTable1);
      removeQuotes(SequenceTable_2_arg[column], SeqTable2);
      removeQuotes(SequenceTable_3_arg[column], SeqTable3);
      removeQuotes(SequenceTable_4_arg[column], SeqTable4);
      removeQuotes(SequenceTable_5_arg[column], SeqTable5);
      removeQuotes(SequenceTable_6_arg[column], SeqTable6);
      removeQuotes(SequenceTable_7_arg[column], SeqTable7);
      removeQuotes(SequenceTable_8_arg[column], SeqTable8);
      removeQuotes(SequenceTable_9_arg[column], SeqTable9);
      
      ///////////////////////////////////////////////////////////////////////////
      // Create data arrays for Register Send Memory	
      /////////////////////////////////////////////////////////////////////////// 
      
      // Parallel Start Send test data
      patParallel_Start_Data[0] = 0x4321; //part 1
      patParallel_Start_Data[1] = 0x8765;
      patParallel_Start_Data[2] = 0xCBA9;
      patParallel_Start_Data[3] = 0x8FED;
      patParallel_Start_Data[4] = 0x5555;
      patParallel_Start_Data[5] = 0xAAAA;
      patParallel_Start_Data[6] = 0xBBBB;
      patParallel_Start_Data[7] = 0xCCCC;
      
      patParallel_Start_Data[8] = 0x8FED; //part 2
      patParallel_Start_Data[9] = 0xCBA9;
      patParallel_Start_Data[10] = 0x8765;
      patParallel_Start_Data[11] = 0x4321;
      
      ////////////////////////////////////////////
      expectedParallel_Start_Data[0] = 0x4321; //part 1
      expectedParallel_Start_Data[1] = 0x8765;
      expectedParallel_Start_Data[2] = 0xCBA9;
      expectedParallel_Start_Data[3] = 0x8FED;
      expectedParallel_Start_Data[4] = 0x8FED; //part 2
      expectedParallel_Start_Data[5] = 0xCBA9;
      expectedParallel_Start_Data[6] = 0x8765;
      expectedParallel_Start_Data[7] = 0x4321;
      
      // Serial 16blsb Start Send test data
      patSerial_16lsbf_Start_Data[0] = 0x4321; //part 1
      patSerial_16lsbf_Start_Data[1] = 0x8765;
      patSerial_16lsbf_Start_Data[2] = 0xCBA9;
      patSerial_16lsbf_Start_Data[3] = 0x8FED;
      patSerial_16lsbf_Start_Data[4] = 0x5555;
      patSerial_16lsbf_Start_Data[5] = 0xAAAA;
      patSerial_16lsbf_Start_Data[6] = 0xBBBB;
      patSerial_16lsbf_Start_Data[7] = 0xCCCC;
      
      patSerial_16lsbf_Start_Data[8] = 0x8FED; //part 2
      patSerial_16lsbf_Start_Data[9] = 0xCBA9;
      patSerial_16lsbf_Start_Data[10] = 0x8765;
      patSerial_16lsbf_Start_Data[11] = 0x4321;
      
      ////////////////////////////////////////////
      expectedPatSerial_16lsbf_Start_Data[0] = 0x4321; //part 1
      expectedPatSerial_16lsbf_Start_Data[1] = 0x8765;
      expectedPatSerial_16lsbf_Start_Data[2] = 0xCBA9;
      expectedPatSerial_16lsbf_Start_Data[3] = 0x8FED;
      expectedPatSerial_16lsbf_Start_Data[4] = 0x8FED; //part 2
      expectedPatSerial_16lsbf_Start_Data[5] = 0xCBA9;
      expectedPatSerial_16lsbf_Start_Data[6] = 0x8765;
      expectedPatSerial_16lsbf_Start_Data[7] = 0x4321;
      
      
      // Trigger Immediate Parallel test data
      patParallel_TriggerImm_Data[0]=0x1FFF; //part 1
      patParallel_TriggerImm_Data[1]=0xF2FF;
      patParallel_TriggerImm_Data[2]=0xFF3F;
      patParallel_TriggerImm_Data[3]=0xFFF4;
      
      patParallel_TriggerImm_Data[4]=0x1101; //part 2
      patParallel_TriggerImm_Data[5]=0x2212;
      patParallel_TriggerImm_Data[6]=0x3303;
      patParallel_TriggerImm_Data[7]=0x4414;
      patParallel_TriggerImm_Data[8]=0x5505;
      patParallel_TriggerImm_Data[9]=0x6616;
      patParallel_TriggerImm_Data[10]=0x7707;
      patParallel_TriggerImm_Data[11]=0x8818;
      patParallel_TriggerImm_Data[12]=0x9909;
      patParallel_TriggerImm_Data[13]=0xaa1a;
      patParallel_TriggerImm_Data[14]=0xbb0b;
      patParallel_TriggerImm_Data[15]=0xcc1c;
      patParallel_TriggerImm_Data[16]=0xdd0d;
      patParallel_TriggerImm_Data[17]=0xee1e;
      patParallel_TriggerImm_Data[18]=0xff0f;
      patParallel_TriggerImm_Data[19]=0xfeed;
      
      // Trigger End Parallel test data
      patParallel_TriggerEnd_Data[0]=0x1FFF; //part 1a
      patParallel_TriggerEnd_Data[1]=0xF2FF;
      patParallel_TriggerEnd_Data[2]=0xFF3F;
      patParallel_TriggerEnd_Data[3]=0xFFF4;
      
      patParallel_TriggerEnd_Data[4]=0x1111; //part 1b
      patParallel_TriggerEnd_Data[5]=0x2222;
      patParallel_TriggerEnd_Data[6]=0x3333;
      patParallel_TriggerEnd_Data[7]=0x4444;
      patParallel_TriggerEnd_Data[8]=0x5555;
      patParallel_TriggerEnd_Data[9]=0x6666;
      patParallel_TriggerEnd_Data[10]=0x7777;
        
      patParallel_TriggerEnd_Data[11]=0x1101; //part 2
      patParallel_TriggerEnd_Data[12]=0x2212;
      patParallel_TriggerEnd_Data[13]=0x3303;
      patParallel_TriggerEnd_Data[14]=0x4414;
      patParallel_TriggerEnd_Data[15]=0x5505;
      patParallel_TriggerEnd_Data[16]=0x6616;
      patParallel_TriggerEnd_Data[17]=0x7707;
      patParallel_TriggerEnd_Data[18]=0x8818;
      patParallel_TriggerEnd_Data[19]=0x9909;
      patParallel_TriggerEnd_Data[20]=0xaa1a;
      patParallel_TriggerEnd_Data[21]=0xbb0b;
      patParallel_TriggerEnd_Data[22]=0xcc1c;
      patParallel_TriggerEnd_Data[23]=0xdd0d;
      patParallel_TriggerEnd_Data[24]=0xee1e;
      patParallel_TriggerEnd_Data[25]=0xff0f;
      patParallel_TriggerEnd_Data[26]=0xfeed;
      
      
      // Trigger Immediate Serial 64bit LSB test data
      patSerial_64lsbf_TriggerImm_Data[0]=0x0001; // part1
      patSerial_64lsbf_TriggerImm_Data[1]=0x0000;
      patSerial_64lsbf_TriggerImm_Data[2]=0x0000;
      patSerial_64lsbf_TriggerImm_Data[3]=0x8000;
      
      patSerial_64lsbf_TriggerImm_Data[4]=0xF001; // part2
      patSerial_64lsbf_TriggerImm_Data[5]=0xF002;
      patSerial_64lsbf_TriggerImm_Data[6]=0xF003;
      patSerial_64lsbf_TriggerImm_Data[7]=0xF004;
      
      // Trigger End Serial 64bit LSB test data
      patSerial_64lsbf_TriggerEnd_Data[0]=0x0001; // part1a
      patSerial_64lsbf_TriggerEnd_Data[1]=0x0000;
      patSerial_64lsbf_TriggerEnd_Data[2]=0x0000;
      patSerial_64lsbf_TriggerEnd_Data[3]=0x8000;
      
      patSerial_64lsbf_TriggerEnd_Data[4]=0x0003; // part1a
      patSerial_64lsbf_TriggerEnd_Data[5]=0x0000;
      patSerial_64lsbf_TriggerEnd_Data[6]=0x0000;
      patSerial_64lsbf_TriggerEnd_Data[7]=0xC000;
      
      patSerial_64lsbf_TriggerEnd_Data[8]=0xE001; // part2
      patSerial_64lsbf_TriggerEnd_Data[9]=0xE002;
      patSerial_64lsbf_TriggerEnd_Data[10]=0xE003;
      patSerial_64lsbf_TriggerEnd_Data[11]=0xE004;
      
      
      // Trigger Immediate Serial 48bit LSB test data
      patSerial_48lsbf_TriggerImm_Data[0]=0x0001; // part1
      patSerial_48lsbf_TriggerImm_Data[1]=0x0000;
      patSerial_48lsbf_TriggerImm_Data[2]=0x8000;
      
      patSerial_48lsbf_TriggerImm_Data[3]=0xD001; // part2
      patSerial_48lsbf_TriggerImm_Data[4]=0xD002;
      patSerial_48lsbf_TriggerImm_Data[5]=0xD003;
      
      // Trigger End Serial 48bit LSB test data
      patSerial_48lsbf_TriggerEnd_Data[0]=0x0001; // part1a
      patSerial_48lsbf_TriggerEnd_Data[1]=0x0000;
      patSerial_48lsbf_TriggerEnd_Data[2]=0x8000;
      
      patSerial_48lsbf_TriggerEnd_Data[3]=0x0003; // part1a
      patSerial_48lsbf_TriggerEnd_Data[4]=0x0000;
      patSerial_48lsbf_TriggerEnd_Data[5]=0xC000;
      
      patSerial_48lsbf_TriggerEnd_Data[6]=0xB001; // part2
      patSerial_48lsbf_TriggerEnd_Data[7]=0xB002;
      patSerial_48lsbf_TriggerEnd_Data[8]=0xB003;
      
      // Trigger Immediate Serial 16bit LSB test data
      patSerial_16lsbf_TriggerImm_Data[0]=0x8001; // part1
      
      patSerial_16lsbf_TriggerImm_Data[1]=0x1234; // part2
      
      // Trigger End Serial 16bit LSB test data
      patSerial_16lsbf_TriggerEnd_Data[0]=0x1234; // part1
      patSerial_16lsbf_TriggerEnd_Data[1]=0x5678;  
      patSerial_16lsbf_TriggerEnd_Data[2]=0x9ABC;  
      patSerial_16lsbf_TriggerEnd_Data[3]=0xDEF8;  
      
      patSerial_16lsbf_TriggerEnd_Data[4]=0x4321; // part2
      patSerial_16lsbf_TriggerEnd_Data[5]=0x8765;  
      patSerial_16lsbf_TriggerEnd_Data[6]=0xCBA9;  
      patSerial_16lsbf_TriggerEnd_Data[7]=0x8FED;  
      patSerial_16lsbf_TriggerEnd_Data[8]=0x8FED;  
      patSerial_16lsbf_TriggerEnd_Data[9]=0xCBA9;  
      patSerial_16lsbf_TriggerEnd_Data[10]=0x8765;
      patSerial_16lsbf_TriggerEnd_Data[11]=0x4321;
      
      ////////////////////////////////////////////////////////////////////////////
      // Perform RESET and LOAD PATTERN
      ///////////////////////////////////////////////////////////////////////////
      
      
      // Mask all PECs on FAC
      tr_write_int(FCMASKA, ~0, 0xffffffff, 0);  
      
      // Load pattern
      loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
   
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));
      
      //Find first pin in the system.  This is used for reading the cycle counter.
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         if ((pinNum % PINS_PER_PE) != 0) continue;
         if (!first_pin_found)
         {
            first_pin_found = TRUE;
            first_pin = pinNum;
         }
         if (first_pin_found)
            break;
      }
      
      
      ///////////////////////////////////////////////////////////////////////////
      // START ALL TESTS
      ///////////////////////////////////////////////////////////////////////////
      
      if (Parallel_Start_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Parallel Send Start Test
         // Captures data sent from a SEND memory array into CAPTURE memory using 2 "START" op-codes 
         // with different send data arrays
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx Parallel Send START Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         for (i = 0; i < entries; i++) {
       // Set ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x3, 0);
         
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDP, ~pinNum, 0x5F4, 0);
            tr_write_int(PMDG, ~pinNum, 0x2300, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
//          // CLEAR F1, F2, F3 Patgen flags
//          tr_write_int(IGTSMD, ~pinNum, 0x2A, 0);
            
            // Program Patgen control register for capture logic
//          tr_write_int(PMDG, ~pinNum, 0x2300, 0);
//          tr_write_int(PMDP, ~pinNum, 0x5F4, 0);
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x100; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (12-1), 0); // 8 (part 1) + 4 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff, 0);
            
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA, 0);
            
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////			
           // CLEAR SEND MEMORY
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            int x1;
            for (x1 = 0; x1 < 100; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0, 0);
            
            // WRITE PART 1, 4 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 8; x1++)   
               tr_write_int(REGDATA, ~pinNum, patParallel_Start_Data[x1], 0);
            
            // WRITE PART 2, 4 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x20, 0);
            for (x1 = 8; x1 < 12; x1++)   
               tr_write_int(REGDATA, ~pinNum, patParallel_Start_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
               
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 8-1, 0);
            
            // Enable parallel data
            tr_write_int(REGSERSEL, ~pinNum, 0xffffffff, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable parallel mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x02AA, 0);
            
            // Trigger and start the parallel register send data and wait for "start" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
            
            // Reset ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x2, 0);
         }
         for (i = 0; i < entries; i++) 
         {
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            tr_write_int(PMDP, ~pinNum, 0x180000 | ((pinNum%4)<<16)| ((pinNum%4)<<11)| 0x4000, 0);
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "p16_start");
         BurstAt(ExecPatt, load, SeqTable, timeout);
         
         ///////////////////////////////////////////////////////////////////
         // Set up Send Controller - PART 2
         ///////////////////////////////////////////////////////////////////
         // Set ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x3, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x20, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger and start the parallel register send data and wait for "start" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
            
            // Reset ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x2, 0);
         }  
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         // Make sure pattern execution is done
         simple_busyPoll(timeout);
         
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : expected1;
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "Parallel Send START Test \nPattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "Parallel Send START Test \nAfter pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : expected0;
         sprintf(msgBuff, "Parallel Send START Test");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "\nGlobal fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "\nGlobal fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed =  tr_sp->hwp_to_hw ? 
                                ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                                expected0;
               channelFailCnt = tr_sp->hwp_to_hw ?  tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("Parallel Send START Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Parallel Send START Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 8; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ?  
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          expectedParallel_Start_Data[mem_addr];                 
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 8 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], expectedParallel_Start_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // Memory loop
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // Parallel Send Start Test
      
//   if (Serial_LSBF_START)
      if (0)
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Serial LSB Send Start Test
         // Captures data sent from a SEND memory array into CAPTURE memory using 2 "START" op-codes 
         // with different send data arrays       
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 16-bit Serial LSBF Send START Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x100; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (8-1), 0); // 4 (part 1) + 4 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ ,~pinNum, (16-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // Reset Send memory
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            // CLEAR SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            int x1;
            for (x1 = 0; x1 < 0x100; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, 8 VECTORs INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum,0x0, 0);
            for (x1 = 0; x1 < 8; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_Start_Data[x1], 0);
            
            // WRITE PART 2, 4 VECTOR INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum,0x20, 0);
            for (x1 = 8; x1 < 12; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_Start_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 8-1, 0);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "s16lsb_start");
         BurstAt(ExecPatt, load, SeqTable1,timeout);
            
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x20, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger immediate register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "16-bit Serial LSBF START Test \nPattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "16-bit Serial LSBF START Test \nAfter pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : 
                      (expected0 + 1);
         sprintf(msgBuff, "16-bit Serial LSBF START Test");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "\nGlobal fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "\nGlobal fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         // Process pin fail counts and flags
         int j;
         if(Fail_Count_arg[column])
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("16-bit Serial LSBF START Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("16-bit Serial LSBF START Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Dump Capture Memory contents into a CSV file if in Factory Test mode
         ///////////////////////////////////////////////////////////////////////////
         if (FactoryTest_arg[column]){ 
//         PecFx_CaptureMemoryDump("CAPTURE_MemoryDump_start_serial_16lsbf.csv");
         }
         
         ///////////////////////////////////////////////////////////////////////////
         // Dump Send Memory contents into a CSV file if in Factory Test mode
         ///////////////////////////////////////////////////////////////////////////
         if (FactoryTest_arg[column]){ 
//         PecFx_SendMemoryDump("SEND_MemoryDump_start_serial_16lsbf.csv");
         }
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 8 ; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          expectedPatSerial_16lsbf_Start_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count =0 ;
            for (j = 0; j < 8; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               if (!DLog.Equal(pinNum, triggerCapData[j], expectedPatSerial_16lsbf_Start_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 16 bit Serial LSB Send Start Test
      
      if (Parallel_Trigger_Immediate_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Parallel Send Trigger Immediate Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx Parallel Send TRIGGER IMMEDIATE Test...\n");
         DLog.setTestIDIncrement(0);

         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
          
         // Set ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x3, 0);
         for (i = 0; i < entries; i++) {
         
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            tr_write_int(PMDG, ~pinNum, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4, 0);

            if ((pinNum % PINS_PER_PE) != 0) continue;
//          // CLEAR F1, F2, F3 Patgen flags
//          tr_write_int(IGTSMD, ~pinNum, 0x2A, 0);
            
            // Program Patgen control register for capture logic
//          tr_write_int(PMDG, ~pinNum, 0x2300, 0);
//          tr_write_int(PMDP, ~pinNum, 0x5F4, 0);
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
         
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (20-1), 0); // 4 (part 1) + 16 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff, 0);
            
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA, 0);
            
            
            ///////////////////////////////////////////////////////////////////
               // Set up Send Controller
               ///////////////////////////////////////////////////////////////////
               // CLEAR SEND MEMORY
               tr_write_int(REGADDR, ~pinNum, 0x0, 0);
               int x1;
               for (x1 = 0; x1 < 100; x1++)
                  tr_write_int(REGDATA, ~pinNum, 0x0, 0);
               
               // WRITE PART 1, FIRST 4 VECTORS INTO SEND MEMORY
               tr_write_int(REGADDR, ~pinNum, 0x0, 0);
               for (x1 = 0; x1 < 4; x1++)
                  tr_write_int(REGDATA, ~pinNum, patParallel_TriggerImm_Data[x1], 0);
               
               // WRITE PART 2, 16 VECTORS INTO SEND MEMORY
               tr_write_int(REGADDR, ~pinNum, 0x10, 0);
               for (x1 = 4; x1 < 20; x1++)
                  tr_write_int(REGDATA, ~pinNum, patParallel_TriggerImm_Data[x1], 0);
               
               ///////////////////////////////////////////////////////////////////
               // Set up Send Controller - PART 1
               ///////////////////////////////////////////////////////////////////
                  
              // Renew Send memory controller
              tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
                  
              // Set starting address of data array to send
              tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
              
              // Set size/length of array in memory (# 16 bit words) -1
              tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
              
              // Enable parallel data
              tr_write_int(REGSERSEL, ~pinNum, 0xffffffff, 0);
              
              // Set total number of bits of one data element -1
              tr_write_int(REGDATSIZ, ~pinNum, (16-1), 0);
              
              // Enable parallel mode of operation
              tr_write_int(REGCNL, ~pinNum, 0x02AA, 0);
              
              // Trigger and start the parallel register send data and wait for "next" micro-code
              tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         // Reset ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x2, 0);
         for (i = 0; i < entries; i++) 
         {
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            tr_write_int(PMDP, ~pinNum, 0x180000 | ((pinNum%4)<<16)| ((pinNum%4)<<11)| 0x4000, 0);
         }
         // Burst Pattern
//          BurstAt(ExecPatt, load, "p16_trigger_immediate");
         BurstAt(ExecPatt, load, SeqTable2, timeout);
         
         // Set ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x3, 0);
         
         ///////////////////////////////////////////////////////////////////
         // Set up Send Controller - PART 2
         ///////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
          if ((pinNum % PINS_PER_PE) != 0) continue;

        // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, 0x10, 0);
         
         // Set size/length of array in memory (# 16 bit words) -1
         tr_write_int(REGNEXTVEC, ~pinNum, 16-1, 0);
         
         // Trigger START IMMEDIATE and wait for "next" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Reset ALLPIN Mode 
//          tr_write_int(CBALL, ~0, 0x2, 0);
         }
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "Parallel Send TRIGGER IMMEDIATE\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "Parallel Send TRIGGER IMMEDIATE\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : 
                      (expected0 + 1);
         sprintf(msgBuff, "Parallel Send TRIGGER IMMEDIATE Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("Parallel Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Parallel Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 20 ; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patParallel_TriggerImm_Data[mem_addr];                 
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 20 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patParallel_TriggerImm_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read  - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read  - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               if (error_count > max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // Parallel Send Trigger Immediate Test
      
      if (Parallel_Trigger_End_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Parallel Send Trigger END Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx Parallel Send TRIGGER END Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            //**** DEBUG ONLY - Clear Capture Memory
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (27-1), 0); // 11 (part 1) + 16 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff, 0);
            
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller 
            ///////////////////////////////////////////////////////////////////
            // CLEAR SEND MEMORY
            tr_write_int(REGADDR, ~pinNum,0x0, 0);
            int x1;
            for (x1 = 0; x1 < 100; x1++)   
               tr_write_int(REGDATA, ~pinNum,0, 0);
            
            // WRITE PART 1, FIRST 11 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum,0x0, 0);
            for (x1 = 0; x1 < 11; x1++)   
               tr_write_int(REGDATA, ~pinNum, patParallel_TriggerEnd_Data[x1], 0);
            
            // WRITE PART 2, VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR ,pinNum,0x100, 0);
            for (x1 = 11 ; x1 < 27; x1++)   
               tr_write_int(REGDATA, ~pinNum, patParallel_TriggerEnd_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART1
            ///////////////////////////////////////////////////////////////////				
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 11-1, 0);
            
            // Enable parallel data
            tr_write_int(REGSERSEL, ~pinNum, 0xffffffff, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum,(16-1), 0);
            
            // Enable parallel mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x02AA, 0);
            
            // Trigger and start the parallel register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
            
         }  // pin loop
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "p16_trigger_end");
         BurstAt(ExecPatt, load, SeqTable3, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x100, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 16-1, 0);
            
            // Trigger START END and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000E, 0);
         }  // pin loop
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         sprintf(msgBuff, "Parallel Send TRIGGER END Test - Gloal Cycle Counter = %d", cycle_count);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "Parallel Send TRIGGER END Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "Parallel Send TRIGGER END Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : 
                      (expected0 + 1);
         sprintf(msgBuff, "Parallel Send TRIGGER END Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("Parallel Send TRIGGER END Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Parallel Send TRIGGER END Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 27; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patParallel_TriggerEnd_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 27; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patParallel_TriggerEnd_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  //  Parallel Send Trigger END Test
      
      if (Serial_64_Bit_LSBF_Immediate_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 64 bit Serial LSB Send Trigger Immediate Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 64-bit Serial LSBF Send TRIGGER IMMEDIATE Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (8-1), 0); // 4 (part 1) + 4 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (64-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // CLEAR SEND MEMORY
            int x1;
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 0x1000; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, FIRST 4 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 4; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_64lsbf_TriggerImm_Data[x1], 0);
            
            // WRITE PART 2, VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x30, 0);
            for (x1 = 4; x1 < 8; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_64lsbf_TriggerImm_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (64-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }  // pin loop
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "s64lsb_trigger_immediate");
         BurstAt(ExecPatt, load, SeqTable4, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x30, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }  // pin loop
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "64-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "64-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : 
                      (expected0 + 1) ;
         sprintf(msgBuff, "Parallel Send TRIGGER END Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("64-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("64-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
        
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = GetSlotNum(pinNum / 16);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 8 ; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_64lsbf_TriggerImm_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 8 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_64lsbf_TriggerImm_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 64 bit Serial LSB Send Trigger Immediate Test
      
      if (Serial_64_Bit_LSBF_Trig_End_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 64 bit Serial LSB Send Trigger End Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 64-bit Serial LSBF Send TRIGGER END Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (12-1), 0); // 8 (part 1) + 4 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (64-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // CLEAR SEND MEMORY
            int x1;
            tr_write_int(REGADDR ,pinNum,0x0, 0);
            for (x1 = 0; x1 < 0x1000; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, FIRST 8 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 8; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_64lsbf_TriggerEnd_Data[x1], 0);
            
            // WRITE PART 2, VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x50, 0);
            for (x1 = 8; x1 < 12; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_64lsbf_TriggerEnd_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ ,~pinNum,(64-1), 0);
            
            // Enable serial LSB 1st mode of operation (SVM)
            tr_write_int(REGCNL ,~pinNum,0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 8-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }

         // Burst Pattern
//          BurstAt(ExecPatt, load, "s64lsb_trigger_end");
         BurstAt(ExecPatt, load, SeqTable5, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x50, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger START END and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000E, 0);
         }
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "64-bit Serial LSBF Send TRIGGER END Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "64-bit Serial LSBF Send TRIGGER END Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : 
                      (expected0 + 1);
         sprintf(msgBuff, "64-bit Serial LSBF Send TRIGGER END  Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : \
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("64-bit Serial LSBF Send TRIGGER END  Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("64-bit Serial LSBF Send TRIGGER END  Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 12; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_64lsbf_TriggerEnd_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 12; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_64lsbf_TriggerEnd_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // For
         }  // pin For
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  //64 bit Serial LSB Send Trigger End Test 
      
      if (Serial_16_Bit_LSBF_Trig_Immediate_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Serial LSB Send Trigger Immediate Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 16-bit Serial LSBF Send TRIGGER IMMEDIATE Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (2-1), 0); // 1 (part 1) + 1 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // Reset Send memory
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            // CLEAR SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            int x1;
            for (x1 = 0; x1 < 0x1000; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, 1 VECTOR INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 1; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_TriggerImm_Data[x1], 0);
            
            // WRITE PART 2, 1 VECTOR INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x20, 0);
            for (x1 = 1; x1 < 2; x1++)
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_TriggerImm_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 1-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "s16lsb_trigger_immediate");
         BurstAt(ExecPatt, load, SeqTable6, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x20, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 1-1, 0);
            
            // Trigger immediate register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }  // pin loop
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : (expected0 + 1);
         sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = tr_sp->hwp_to_hw ? 
                               ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                               expected0;
               channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("16-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("16-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 4 ; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_16lsbf_TriggerImm_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 2 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_16lsbf_TriggerImm_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 16 bit Serial LSB Send Trigger Immediate Test
      
      if (Serial_16_Bit_LSBF_Trig_End_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Serial LSB Send Trigger End Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 16-bit Serial LSBF Send TRIGGER END Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (12-1), 0); // 4 (part 1) + 8 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // Reset Send memory
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            // CLEAR SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            int x1;
            for (x1 = 0; x1 < 0x1000; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, 4 VECTOR INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 4; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_TriggerEnd_Data[x1], 0);
            
            // WRITE PART 2, 8 VECTOR INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x20, 0);
            for (x1 = 4; x1 < 12; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_16lsbf_TriggerEnd_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);

            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0xC, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 4-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "s16lsb_trigger_end");
         BurstAt(ExecPatt, load, SeqTable7, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x20, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 12-1, 0);
            
            // Trigger START END and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000E, 0);
         }
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER END Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER END Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : (expected0 + 1);
         sprintf(msgBuff, "16-bit Serial LSBF Send TRIGGER END Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
               channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("16-bit Serial LSBF Send TRIGGER END Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("16-bit Serial LSBF Send TRIGGER END Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 12; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_16lsbf_TriggerEnd_Data[mem_addr];
            
         // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 12 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_16lsbf_TriggerEnd_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count > max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 16-bit Serial LSBF Send TRIGGER END Test
      
      if (Serial_48_Bit_LSBF_Trig_Immediate_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 48 bit Serial LSB Send Trigger Immediate Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 48-bit Serial LSBF Send TRIGGER IMMEDIATE Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (6-1), 0); // 3 (part 1) + 3 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (48-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // CLEAR SEND MEMORY
            int x1;
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 0x1000; x1++)   
               tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, 3 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 3; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_48lsbf_TriggerImm_Data[x1], 0);
            
            // WRITE PART 2, 3 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x40, 0);
            for (x1 = 3; x1 < 6; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_48lsbf_TriggerImm_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (48-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 3-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt, load, "s48lsb_trigger_immediate");
         BurstAt(ExecPatt, load, SeqTable8, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x40, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 3-1, 0);
            
            // Trigger IMMEDIATE register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }  // pin loop
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0) : (expected0 + 1);
         sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER IMMEDIATE Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
               channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("48-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("48-bit Serial LSBF Send TRIGGER IMMEDIATE Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
        
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 6; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_48lsbf_TriggerImm_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 6; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_48lsbf_TriggerImm_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // For
         }  // pin loop
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 48-bit Serial LSBF Send TRIGGER IMMEDIATE Test
      
      if (Serial_48_Bit_LSBF_Trig_End_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 48 bit Serial LSB Send Trigger End Test
         // Captures data sent from SEND into CAPTURE memory
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      PecFx 48-bit Serial LSBF Send TRIGGER END Test...\n");
         DLog.setTestIDIncrement(0);
         
         // CLEAR F1, F2, F3 Patgen flags
         tr_write_int(IGTSMD, ~0, 0x2A, 0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr++)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (9-1), 0); // 6 (part 1) + 3 (part 2) vectors
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (48-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable serial LSB mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            // CLEAR SEND MEMORY
            int x1;
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 0x1000; x1++)   
            tr_write_int(REGDATA, ~pinNum, 0x0, 0);
            
            // WRITE PART 1, FIRST 6 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x0, 0);
            for (x1 = 0; x1 < 6; x1++)   
               tr_write_int(REGDATA ,~pinNum, patSerial_48lsbf_TriggerEnd_Data[x1], 0);
            
            // WRITE PART 2, 3 VECTORS INTO SEND MEMORY
            tr_write_int(REGADDR, ~pinNum, 0x60, 0);
            for (x1 = 6; x1 < 9; x1++)   
               tr_write_int(REGDATA, ~pinNum, patSerial_48lsbf_TriggerEnd_Data[x1], 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 1
            ///////////////////////////////////////////////////////////////////
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ, ~pinNum, (48-1), 0);
            
            // Enable serial LSB 1st mode of operation (SVM)
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
            
            //??
            // Renew Send memory controller
            tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            //tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 6-1, 0);
            
            // Trigger and start the parallel register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         }
         
         // Burst Pattern
//          BurstAt(ExecPatt,load, "s48lsb_trigger_end");
         BurstAt(ExecPatt,load, SeqTable9, timeout);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Reset Capture memory
            //tr_write_int(CAPMEMRST, ~pinNum, 0x3);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller - PART 2
            ///////////////////////////////////////////////////////////////////
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, 0x60, 0);
            
            // Set size/length of array in memory (# 16 bit words) -1
            tr_write_int(REGNEXTVEC, ~pinNum, 3-1, 0);
            
            // Trigger START END and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000E, 0);
         }  // pin loop
         
         // TRIGGER CPU TO SET F1 flag to true and EXIT INFINITE LOOP
         tr_write_int(IGTSMD, ~0, 0x03, 0);
         
         simple_busyPoll(timeout);
         // Read Cycle Counter
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~first_pin, 0) : (expected1 + 1);
         if (!DLog.Above(first_pin, cycle_count, expected1, msgBuff))
         {
            sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER END Test\n  Pattern did NOT execute.  Cycle Count = %d - Halt On Error!", cycle_count);
            DLog.HaltOnError(msgBuff);
            NumberOfTests_arg[column]++;
            NumberOfFails_arg[column]++;
         }
         else
         {
            sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER END Test\n  After pattern execution.  Cycle Count = %d  - Halt On Test!", cycle_count);
            DLog.HaltOnTest(msgBuff);
            NumberOfTests_arg[column]++;
         }
         
         // Read the global fail, channel fails, and channel fail counters
         globalFail = tr_sp->hwp_to_hw ? ((tr_read_int(TPA_0, TSFS, ~0, 0) & globalFailmask) ? 1 : 0): (expected0 + 1);
         sprintf(msgBuff, "48-bit Serial LSBF Send TRIGGER END Test\n");
         // Process global fail
         if(Global_Fail_arg[column])
            if (!DLog.Above(first_pin, globalFail, expected0, msgBuff))
            {
               strcat(msgBuff, "Global fail found - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, "Global fail check  - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
               
               channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
               channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
               if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                   (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
               {
                  DLog.HaltOnError("48-bit Serial LSBF Send TRIGGER END Test per pin fail count check - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("48-bit Serial LSBF Send TRIGGER END Test per pin fail count check - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to SEND data
         ///////////////////////////////////////////////////////////////////////////
         int j;
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d", pec_slot); 
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 9 ; mem_addr++)
               triggerCapData[mem_addr] = tr_sp->hwp_to_hw ? 
                                          tr_read_int(TPA_0, CAPDATA, ~pinNum, 0) : 
                                          patSerial_48lsbf_TriggerEnd_Data[mem_addr];
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < 9 ; j++)
            {
               sprintf(msgBuff,"Capture Memory Read - Address 0x%X", j);
               //NOTE: This needs to have the address field added
               if (!DLog.Equal(pinNum, triggerCapData[j], patSerial_48lsbf_TriggerEnd_Data[j], msgBuff))
               {
                  error_count++;
                  DLog.HaltOnError("Capture Memory Read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory Read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // For
         }  // pin For
         
#if 0
         DLog.DisplayFailPins();
#endif
         DLog.setTestIDIncrement(1);
      }  // 48-bit Serial LSBF Send TRIGGER END Test
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
   }
#if 0
   DLog.DisplayFailPins();
   DLog.DisplayTestSummary();
   
   EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   
   EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif

   return ((tm_rslt)FALSE);
}  //RegSendTrig::Execute

//////////////////////////////////////
// Local functions                  //
//////////////////////////////////////

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

   return loaded ;
}


void BurstAt (DiagNormalRun& ExecPatt,DiagLoaders& load,char * labelName, int timeout )
{
   int busy, i;  
   load.setSequence(labelName);
   ExecPatt.startContinuous();

   // to be sure busy is on   
   busy  = tr_sp->hwp_to_hw ? tr_read_int(0, TSBUSY, ~0, 0) : 0;
   for ( i = 0; (i <= timeout) && ((busy & EVr_AC_BUSY_BIT) == 0); i++) 
   {
      busy = tr_sp->hwp_to_hw ? tr_read_int(0, TSBUSY, ~0, 0) : EVr_AC_BUSY_BIT;
      tr_write_int(TSSMODE, ~0, 0x3, 0);
   }
   
   if ( (i > timeout) && ((busy & EVr_AC_BUSY_BIT) == 0))
   {
      printf( "Busy does not start!  Kill pattern burst! \n");
      tr_write_int(TSSMODE, ~0, 0x0A, 0);
   }

} // burstHere

void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}
//------------------------------------------------------------------------------
void RegSendTrig::MakeReady( EVt_MethodStages  )
{
} // RegSendTrig::MakeReady */

//------------------------------------------------------------------------------
void RegSendTrig::StartUp( void )
{
} // RegSendTrig::StartUp */

//------------------------------------------------------------------------------
boolean RegSendTrig::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RegSendTrig::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RegSendTrig::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RegSendTrig::RTParamCheck */

//------------------------------------------------------------------------------
void RegSendTrig::Reset( void )
{
} // RegSendTrig::Reset */

//------------------------------------------------------------------------------
void RegSendTrig::Release( void )
{
} // RegSendTrig::Release */

//------------------------------------------------------------------------------
void RegSendTrig::Help( void )
{
} // RegSendTrig::Help */

//------------------------------------------------------------------------------
void RegSendTrig::ProgramLoad( void )
{
} // RegSendTrig::ProgramLoad */

//------------------------------------------------------------------------------
void RegSendTrig::ProgramUnLoad( void )
{
} // RegSendTrig::ProgramUnLoad */

//------------------------------------------------------------------------------
void RegSendTrig::ProcessStart( void )
{
} // RegSendTrig::ProcessStart */

//------------------------------------------------------------------------------
void RegSendTrig::ProcessEnd( void )
{
} // RegSendTrig::ProcessEnd */

//------------------------------------------------------------------------------
void RegSendTrig::ResetRecover( void )
{
} // RegSendTrig::ResetRecover */

//------------------------------------------------------------------------------
const char* RegSendTrig::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RegSendTrig::CompileDate */

