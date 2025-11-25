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
// Module:  RegSendTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History after conversion to TM:
//          060228  htc  Rev. 1.0  Created from file PecFx_PatCpmRegSendTest.cpp
//          060301 -mpb- Rev. 1.1  Changed datalogger to global object.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "RegSendTest.hxx"
#include "RegSendTest.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

// Local Utilities
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout);

//------------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////////////////////
// Test PatCpmRegSend 
//////////////////////////////////////////////////////////////////////////////////////////////
namespace
{
   char PatternFile_arg[2][128]      = {"'PatCpmRegSendTest.pat'", "'PatCpmRegSendTest_HD.pat'"};
   char TimingFile_arg[2][128]       = {"''", "''"};

   char SubTitle_arg[2][128]         = {"PEC16_RegSend", "PECHD_RegSend"};

   char SequenceTable_arg[2][128]    = {"'p16_start00'",        "'p16_start00_hd'"       };
   char SequenceTable_1_arg[2][128]  = {"'p16_start1'",         "'p16_start1_hd'"        };
   char SequenceTable_2_arg[2][128]  = {"'p16_start2'",         "'p16_start2_hd'"        };
   char SequenceTable_3_arg[2][128]  = {"'S8lsb_start'",        "'S8lsb_start_hd'"       };
   char SequenceTable_4_arg[2][128]  = {"'S12lsb_start_quick'", "'S12lsb_start_quick_hd'"};
   char SequenceTable_5_arg[2][128]  = {"'S12lsb_start'",       "'S12lsb_start_hd'"      };
   char SequenceTable_6_arg[2][128]  = {"'S12msb_start'",       "'S12msb_start_hd'"      };
   char SequenceTable_7_arg[2][128]  = {"'S16lsb_start'",       "'S16lsb_start_hd'"      };
   char SequenceTable_8_arg[2][128]  = {"'S16msb_start'",       "'S16msb_start_hd'"      };
   char SequenceTable_9_arg[2][128]  = {"'S20lsb_start'",       "'S20lsb_start_hd'"      };
   char SequenceTable_10_arg[2][128] = {"'S20msb_start'",       "'S20msb_start_hd'"      };

   BaseSymbol* PreMicroflow_arg[2]   = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2]  = {NULL, NULL};

   boolean Global_Fail_arg[2]        = {FALSE, FALSE};
   boolean Cycle_Count_arg[2]        = {FALSE, FALSE};
   boolean NoMarkerCal_arg[2]        = {TRUE, TRUE};
   boolean Fail_Count_arg[2]         = {TRUE, TRUE};
   int NumberOfTests_arg[2]          = {0, 0};
   int NumberOfFails_arg[2]          = {0, 0};
   int GenericInt_arg[2]             = {0, 0};

   dcv_Clksel RefClock_arg[2]        = {Clk0, Clk0};

}


tm_rslt RegSendTest::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

#if 0
   EVt_global_result = NO_TEST;
#endif
	boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray();
#if 0
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
#endif
   boolean*                            Parallel_Mixed_arg   = ( boolean* )Parallel_Mixed.GetArray(); 
   boolean*                            Parallel_Quick_arg   = ( boolean* )Parallel_Quick.GetArray(); 
   boolean*                            Parallel_Long_arg    = ( boolean* )Parallel_Long.GetArray(); 
   boolean*                            Serial_8_LSBF_arg    = ( boolean* )Serial_8_LSBF.GetArray(); 
   boolean*                            Serial_12_LSBF_Quick_arg = ( boolean* )Serial_12_LSBF_Quick.GetArray(); 
   boolean*                            Serial_12_LSBF_arg   = ( boolean* )Serial_12_LSBF.GetArray(); 
   boolean*                            Serial_12_MSBF_arg   = ( boolean* )Serial_12_MSBF.GetArray(); 
   boolean*                            Serial_16_LSBF_arg   = ( boolean* )Serial_16_LSBF.GetArray(); 
   boolean*                            Serial_16_MSBF_arg   = ( boolean* )Serial_16_MSBF.GetArray(); 
   boolean*                            Serial_20_LSBF_arg   = ( boolean* )Serial_20_LSBF.GetArray(); 
   boolean*                            Serial_20_MSBF_arg   = ( boolean* )Serial_20_MSBF.GetArray(); 
#if 0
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
   EV_String*                          SequenceTable_10_arg = ( EV_String* )SequenceTable_10.GetArray();
   boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); 
   boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); 
   boolean*                            Fail_Count_arg       = ( boolean* )Fail_Count.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
#endif
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
#if 0
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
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
   char title[256];
   int channelFailed = 0;
   boolean patternFailed = FALSE;
   char    slotNumBuff[1024];
   char	   msgBuff[1024];
   char	   msgBuff2[1024];
   char    patternPath[512];
   int	   channel 		= 0;
   int	   pec_slot		= 0;
   int	   channelFailCnt	= 0;
   int	   pinNum, pin;
   int	   Head = 0;
   unsigned short	index;
   int32   cycle_count;
   double  patternBurstTimeOut=0.2;  // 200ms seconds
   int     globalFail = 0;
   int32   globalFailmask = 0x10001;
   int     globalCount = 0;
   int32 expected0 = 0;
   const int P_SR_SIZE = 256;		// 16 different data elements * 16 copies
   const int S8_SR_SIZE = 64;		// 8 different data elements * 8 copies		
   const int S12_SR_SIZE = 144;		// 12 different data elements * 12 copies		
   const int S16_SR_SIZE = 256;		// 16 different data elements * 16 copies
   const int S20_SR_SIZE = 800;     // 20 different data elements * 2 memory locations per element * 20 copies 
   //-----------------------------------------------------------------------------------
   // DEBUG ONLY - GET MODE SWITCHES
   bool parallel_mixed = true;
   bool parallel_quick = true;
   bool parallel_long = true;
   bool serial_8_lsbf = true;
   bool serial_12_lsbf_quick = true;
   bool serial_12_lsbf = true;
   bool serial_12_msbf = true;
   bool serial_16_lsbf = true;
   bool serial_16_msbf = true;
   bool serial_20_lsbf = true;
   bool serial_20_msbf = true;
   //-----------------------------------------------------------------------------------

   unsigned short patRegPdata[16],
      patRegPdata1[16], //debug only array
      patRegS8Data[8],
      patRegS12Data[12],
      patRegS16Data[16],
      patRegS20LsbData[40],	// takes two words for every data point
      patRegS20MsbData[40],	// takes two words for every data point
      
      parallelRegData[P_SR_SIZE], parallelRegData1[P_SR_SIZE], 
      serial8RegData[S8_SR_SIZE],
      serial12RegData[S12_SR_SIZE],
      serial16RegData[S16_SR_SIZE], 
      serial20LsbRegData[S20_SR_SIZE],		// takes two words for every data point 
      serial20MsbRegData[S20_SR_SIZE];		// takes two words for every data point
   
   int start_address,j,i;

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
   NewString   SeqTable10;
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////
#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckRegSend");
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   DLog.SetTestTitle(title);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   
   for (column = 0; column < number_of_columns; column++){


      if (!TestEnable_arg[column]) continue;
#if 0
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif
      
   ////////////////////////////////////////////////////////////////
   // Print out test name and check if test should run
   ////////////////////////////////////////////////////////////////

   //EXIT TEST IF ALL BOARDS DO NOT MEET ABOVE CRITERIA per section above
   if (ev_ts->TesterHWConfig.GetBaseline() < 1) //exit if baseline <1
   {
      DLog.Printf("PecFx Board baseline is 0\n");
      DLog.Printf("PecFx_PatCpmRegCaptureTest SKIPPED\n");
#if 0
      EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif
   }
#if 0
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
   removeQuotes(SequenceTable_10_arg[column], SeqTable10);

   ///////////////////////////////////////////////////////////////////////////
   // Create basic data arrays for each test
   ///////////////////////////////////////////////////////////////////////////
   // DEBUG ONLY - Create parallel 16 bit register data
   patRegPdata1[0] 	= 0xFFFF;
   patRegPdata1[1] 	= 0x0000;
   patRegPdata1[2] 	= 0xFFFF;
   patRegPdata1[3] 	= 0x0000;
   patRegPdata1[4] 	= 0xffff;
   patRegPdata1[5] 	= 0x0000;
   patRegPdata1[6] 	= 0xFFFF;
   patRegPdata1[7] 	= 0x0000;
   patRegPdata1[8] 	= 0xFFFF;
   patRegPdata1[9] 	= 0x0000;
   patRegPdata1[10]	= 0xFFFF;
   patRegPdata1[11]	= 0x0000;
   patRegPdata1[12]	= 0xFFFF;
   patRegPdata1[13]	= 0x0000;
   patRegPdata1[14]	= 0xFFFF;
   patRegPdata1[15]	= 0x0000;
   
   // Create parallel 16 bit register data
   patRegPdata[0] 	= 0xFFFF; //1111111111111111
   patRegPdata[1] 	= 0x7FFF; //0111111111111111
   patRegPdata[2] 	= 0x3FFF; //0011111111111111
   patRegPdata[3] 	= 0x1FFF; //0001111111111111
   patRegPdata[4] 	= 0x0FFF; //0000111111111111
   patRegPdata[5] 	= 0x07FF; //0000011111111111
   patRegPdata[6] 	= 0x03FF; //0000001111111111
   patRegPdata[7] 	= 0x01FF; //0000000111111111
   patRegPdata[8] 	= 0x00FF; //0000000011111111
   patRegPdata[9] 	= 0x007F; //0000000001111111
   patRegPdata[10]	= 0x003F; //0000000000111111
   patRegPdata[11]	= 0x001F; //0000000000011111
   patRegPdata[12]	= 0x000F; //0000000000001111
   patRegPdata[13]	= 0x0007; //0000000000000111
   patRegPdata[14]	= 0x0003; //0000000000000011
   patRegPdata[15]	= 0x0001; //0000000000000001
   
   // DEBUG ONLY
   /*    for (int xxx=0;xxx<16;xxx++){
         patRegPdata[xxx] 	= 0xFFFF; //1111111111111111
         }
         */
   
   // Create 8-bit serial register data
   patRegS8Data[0] 	= 0x01;
   patRegS8Data[1] 	= 0x02;
   patRegS8Data[2] 	= 0x04;
   patRegS8Data[3] 	= 0x08;
   patRegS8Data[4] 	= 0x10;
   patRegS8Data[5] 	= 0x20;
   patRegS8Data[6] 	= 0x40;
   patRegS8Data[7] 	= 0x80;
   
   
   // Create serial 12 bit register data
   patRegS12Data[0] 	= 0x001;
   patRegS12Data[1] 	= 0x002;
   patRegS12Data[2] 	= 0x004;
   patRegS12Data[3] 	= 0x008;
   patRegS12Data[4] 	= 0x010;
   patRegS12Data[5] 	= 0x020;
   patRegS12Data[6] 	= 0x040;
   patRegS12Data[7] 	= 0x080;
   patRegS12Data[8] 	= 0x100;
   patRegS12Data[9] 	= 0x200;
   patRegS12Data[10]	= 0x400;
   patRegS12Data[11]	= 0x800;
   
   // Create serial 16 bit register data
   patRegS16Data[0] 	= 0x0001;
   patRegS16Data[1] 	= 0x0002;
   patRegS16Data[2] 	= 0x0004;
   patRegS16Data[3] 	= 0x0008;
   patRegS16Data[4] 	= 0x0010;
   patRegS16Data[5] 	= 0x0020;
   patRegS16Data[6] 	= 0x0040;
   patRegS16Data[7] 	= 0x0080;
   patRegS16Data[8] 	= 0x0100;
   patRegS16Data[9] 	= 0x0200;
   patRegS16Data[10]	= 0x0400;
   patRegS16Data[11]	= 0x0800;
   patRegS16Data[12]	= 0x1000;
   patRegS16Data[13]	= 0x2000;
   patRegS16Data[14]	= 0x4000;
   patRegS16Data[15]	= 0x8000;
   
   // Create serial 20 bit LSB register data
   patRegS20LsbData[0] 	= 0x0001;
   patRegS20LsbData[1] 	= 0x0000;
   patRegS20LsbData[2] 	= 0x0002;
   patRegS20LsbData[3] 	= 0x0000;
   patRegS20LsbData[4] 	= 0x0004;
   patRegS20LsbData[5] 	= 0x0000;
   patRegS20LsbData[6] 	= 0x0008;
   patRegS20LsbData[7] 	= 0x0000;
   patRegS20LsbData[8] 	= 0x0010;
   patRegS20LsbData[9] 	= 0x0000;
   patRegS20LsbData[10] = 0x0020;
   patRegS20LsbData[11] = 0x0000;
   patRegS20LsbData[12] = 0x0040;
   patRegS20LsbData[13] = 0x0000;
   patRegS20LsbData[14] = 0x0080;
   patRegS20LsbData[15] = 0x0000;
   patRegS20LsbData[16] = 0x0100;
   patRegS20LsbData[17] = 0x0000;
   patRegS20LsbData[18] = 0x0200;
   patRegS20LsbData[19] = 0x0000;
   patRegS20LsbData[20]	= 0x0400;
   patRegS20LsbData[21] = 0x0000;
   patRegS20LsbData[22]	= 0x0800;
   patRegS20LsbData[23] = 0x0000;
   patRegS20LsbData[24]	= 0x1000;
   patRegS20LsbData[25] = 0x0000;
   patRegS20LsbData[26]	= 0x2000;
   patRegS20LsbData[27] = 0x0000;
   patRegS20LsbData[28]	= 0x4000;
   patRegS20LsbData[29] = 0x0000;
   patRegS20LsbData[30]	= 0x8000;
   patRegS20LsbData[31]	= 0x0000;
   patRegS20LsbData[32] = 0x0000;
   patRegS20LsbData[33]	= 0x0001;
   patRegS20LsbData[34] = 0x0000;
   patRegS20LsbData[35]	= 0x0002;
   patRegS20LsbData[36] = 0x0000;
   patRegS20LsbData[37]	= 0x0004;
   patRegS20LsbData[38] = 0x0000;
   patRegS20LsbData[39]	= 0x0008;
   
   // Create serial 20 bit MSB register data
   patRegS20MsbData[0] 	= 0x0000;
   patRegS20MsbData[1] 	= 0x0001;
   patRegS20MsbData[2] 	= 0x0000;
   patRegS20MsbData[3] 	= 0x0002;
   patRegS20MsbData[4] 	= 0x0000;
   patRegS20MsbData[5] 	= 0x0004;
   patRegS20MsbData[6] 	= 0x0000;
   patRegS20MsbData[7] 	= 0x0008;
   patRegS20MsbData[8] 	= 0x0000;
   patRegS20MsbData[9] 	= 0x0010;
   patRegS20MsbData[10] = 0x0000;
   patRegS20MsbData[11] = 0x0020;
   patRegS20MsbData[12] = 0x0000;
   patRegS20MsbData[13] = 0x0040;
   patRegS20MsbData[14] = 0x0000;
   patRegS20MsbData[15] = 0x0080;
   patRegS20MsbData[16] = 0x0000;
   patRegS20MsbData[17] = 0x0100;
   patRegS20MsbData[18] = 0x0000;
   patRegS20MsbData[19] = 0x0200;
   patRegS20MsbData[20]	= 0x0000;
   patRegS20MsbData[21] = 0x0400;
   patRegS20MsbData[22]	= 0x0000;
   patRegS20MsbData[23] = 0x0800;
   patRegS20MsbData[24]	= 0x0000;
   patRegS20MsbData[25] = 0x1000;
   patRegS20MsbData[26]	= 0x0000;
   patRegS20MsbData[27] = 0x2000;
   patRegS20MsbData[28]	= 0x0000;
   patRegS20MsbData[29] = 0x4000;
   patRegS20MsbData[30]	= 0x0000;
   patRegS20MsbData[31] = 0x8000;
   patRegS20MsbData[32]	= 0x0001;
   patRegS20MsbData[33] = 0x0000;
   patRegS20MsbData[34]	= 0x0002;
   patRegS20MsbData[35] = 0x0000;
   patRegS20MsbData[36]	= 0x0004;
   patRegS20MsbData[37] = 0x0000;
   patRegS20MsbData[38]	= 0x0008;
   patRegS20MsbData[39]	= 0x0000;
   ///////////////////////////////////////////////////////////////////////////
   // Create full data arrays for each test
   ///////////////////////////////////////////////////////////////////////////
   // DEBUG ONLY - Create parallel 16 bit register send data
   for (index=0; index < P_SR_SIZE; index++)
      parallelRegData1[index] = patRegPdata1[index%16];

   // Create parallel 16 bit register send data
   for (index=0; index < P_SR_SIZE; index++)
      parallelRegData[index] = patRegPdata[index%16];
   
   // Create serial 8 bit register send data
   for (index=0; index < S8_SR_SIZE; index++)
      serial8RegData[index] = patRegS8Data[index%8];
   
   // Create serial 12 bit register send data
   for (index=0; index < S12_SR_SIZE; index++)
      serial12RegData[index] = patRegS12Data[index%12];
   
   // Create serial 16 bit register send data
   for (index=0; index < S16_SR_SIZE; index++)
      serial16RegData[index] = patRegS16Data[index%16];
   
   // Create serial 20 bit LSB register send data
   for (index=0; index < S20_SR_SIZE; index++)
      serial20LsbRegData[index] = patRegS20LsbData[index%40];
   
   // Create serial 20 bit MSB register send data
   for (index=0; index < S20_SR_SIZE; index++)
      serial20MsbRegData[index] = patRegS20MsbData[index%40];

   ///////////////////////////////////////////////////////////////////////////
   // Perform RESET and LOAD PATTERN
   ///////////////////////////////////////////////////////////////////////////
   tr_write_int(FCMASKA, ~0, 0xffffffff, 0);
   loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
   int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));

   ///////////////////////////////////////////////////////////////////////////
   // Write data into Register Send Memory
   ///////////////////////////////////////////////////////////////////////////
//    tr_write_int(CBALL, ~0, 0x3, 0);
    ///////////////////////////////////////////////////////////////
    // LOAD PARALLEL DATA into register send memory
    ///////////////////////////////////////////////////////////////			
    for (i = 0; i < entries; i++) 
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

       pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
       if ((pinNum % PINS_PER_PE) != 0) continue;
       
       tr_write_int(REGMEMRST, ~pinNum, 0x3, 0);
    
       //  Set starting address for register send parallel data
       start_address = 0;
       tr_write_int(REGADDR, ~pinNum, start_address, 0);
       // Write parallel data into register send memory
       for (j = 0; j < P_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, parallelRegData1[j], 0);
       }

       // Set starting address for register send parallel data
       start_address = start_address + P_SR_SIZE;
       tr_write_int(REGADDR ,~pinNum,start_address,0);
       // Write parallel data into register send memory
       for (j = 0; j < P_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, parallelRegData[j], 0);
       }
    
       ///////////////////////////////////////////////////////////////
       // LOAD SERIAL DATA into register send memory
       ///////////////////////////////////////////////////////////////			

       // Serial 8-bit data loading into register send memory
       // Set starting address for register send serial 12 bit data after parallel data
       start_address = start_address + P_SR_SIZE;
       tr_write_int(REGADDR, ~pinNum, start_address, 0);
       // Write serial 12 data into register send memory
       for (j = 0; j < S8_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, serial8RegData[j], 0);
       }

       // Serial 12 bit data loading into register send memory
       // Set starting address for register send serial 12 bit data after parallel data
       //start_address = 0;
       start_address = start_address + S8_SR_SIZE;
       tr_write_int(REGADDR, ~pinNum, start_address, 0);
       // Write serial 12 data into register send memory
       for (j = 0; j < S12_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, serial12RegData[j], 0);
       }
    
       // Serial 16 bit data loading into register send memory
       // Set starting address for register send serial 16 bit data after serial 12 bit data
       start_address = start_address + S12_SR_SIZE;
       tr_write_int(REGADDR, ~pinNum, start_address, 0);
       // Write serial 12 data into register send memory
       for (j = 0; j < S16_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum,serial16RegData[j],0);
       }
    
       // Serial 20 LSB bit data loading into register send memory
       // Set starting address for register send serial 20 bit LSB data after 16 bit serial data
       start_address = start_address + S16_SR_SIZE;
       tr_write_int(REGADDR, ~pinNum, start_address, 0);
       // Write serial 12 data into register send memory
       for (j = 0; j < S20_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, serial20LsbRegData[j], 0);
       }
    
       // Serial 20 MSB bit data loading into register send memory
       // Set starting address for register send serial 20 bit MSB data after 20 bit LSB serial data
       start_address = start_address + S20_SR_SIZE;
       tr_write_int(REGADDR ,~pinNum,start_address,0);
       // Write serial 12 data into register send memory
       for (j = 0; j < S20_SR_SIZE; j++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
          tr_write_int(REGDATA, ~pinNum, serial20MsbRegData[j], 0);
       }
    }//for(i.Start()....
//    tr_write_int(CBALL, ~0, 0x2, 0);

   ///////////////////////////////////////////////////////////////////////////
   // START ALL TESTS
   ///////////////////////////////////////////////////////////////////////////
   ///*Mixed Parallel Send/Cpm*/
   if (Parallel_Mixed_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Mixed CPM/REG SEND 16 bit Parallel Test
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      PecFx CPM RegSend Parallel Mixed CPM/SEND Test\n");
      DLog.setTestIDIncrement(0);
      

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, 0x0, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, P_SR_SIZE-1, 0);
         
         // Trigger and start the parallel register send data and wait for "start" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Enable parallel data
         tr_write_int(REGSERSEL, ~pinNum, 0xffffffff, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,(16-1), 0);
         
         // Enable parallel mode of operation
         tr_write_int(REGCNL, ~pinNum, 0x02AA, 0);
         
      } // for
      
      //Write file with CPM contents
      //PecFx_CpmMemoryDump();
      
      // Burst Pattern
//       safeBurst(ExecPatt, load, "p16_start00", timeout);
      safeBurst(ExecPatt, load, SeqTable, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "      Pattern Test. Cycle Count: %d", cycle_count);
         for (i = 0; i < pinInfo.endPin(); i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            if (i%PINS_PER_PE != 0) continue;
            if (!pinInfo.isAvailable(i)) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~i, 0);
            if (!DLog.Above(i, cycle_count, 1, msgBuff) )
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
         }
      }
      
      // read the global fail, channel fails, and channel fail counters
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test. Global Fail ");
         for (i = 0; i < pinInfo.endPin(); i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            if (i%PINS_PER_PE != 0) continue;
            if (!pinInfo.isAvailable(i)) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~i, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(i, globalFail, expected0, msgBuff ))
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
         }
      }

      if(Fail_Count_arg[column])
         // Process pin fail counts and flags
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            sprintf(msgBuff, "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Parallel_Mixed
   
   ///*Quick Parallel*/
   if (Parallel_Quick_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Register Send 16 bit Parallel Test - Quick Test
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend Parallel Quick Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)           continue;    	        
         // Set up Register Capture FPGA
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD,~pinNum, P_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC,~pinNum, P_SR_SIZE-1, 0);
         
         // Trigger and start the parallel register send data and wait for "start" micro-code
         tr_write_int(REGTRGCNL,~pinNum, 0x000B, 0);
         
         // Enable parallel data
         tr_write_int(REGSERSEL,~pinNum, 0xffffffff, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,(16-1), 0);
         
         // Enable parallel mode of operation
         tr_write_int(REGCNL,~pinNum, 0x02AA, 0);
      }
      
      // Burst Pattern
//       safeBurst(ExecPatt, load, "p16_start1", timeout);
      safeBurst(ExecPatt, load, SeqTable1, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Cycle Count ");
         
         for (i = 0; i < pinInfo.endPin(); i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            if (i%PINS_PER_PE != 0) continue;
            if (!pinInfo.isAvailable(i)) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~i, 0);
            if (!DLog.Above(i, cycle_count, 1, msgBuff) )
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
         }
      }

      // read the global fail, channel fails, and channel fail counters
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Global Fail ");
         for (i = 0; i < pinInfo.endPin(); i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            if (i%PINS_PER_PE != 0) continue;
            if (!pinInfo.isAvailable(i)) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~i, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(i, globalFail, expected0, msgBuff))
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
         }
      }

      if(Fail_Count_arg[column])
         // Process pin fail counts and flags
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff, "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Parallel_Quick
   
;
   ///*Long Parallel*/
   if (Parallel_Long_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Register Send 16 bit Parallel Test - Long Test
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend Parallel Long Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //fx1->WriteInt32Register(REGMEMRST, ~pinNum,0xFFF);

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, P_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, P_SR_SIZE-1, 0);
         
         // Trigger and start the parallel register send data and wait for "start" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Enable parallel data
         tr_write_int(REGSERSEL, ~pinNum, 0xffffffff, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,((16)-1), 0);
         
         // Enable parallel mode of operation
         tr_write_int(REGCNL, ~pinNum, 0x02AA, 0);
      }
      
      // Burst Pattern
//          safeBurst(ExecPatt, load, "p16_start2", timeout);
         safeBurst(ExecPatt, load, SeqTable2, timeout);

      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < pinInfo.endPin(); i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            if (i%PINS_PER_PE != 0) continue;
            if (!pinInfo.isAvailable(i)) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~i, 0);
            
            if (!DLog.Above(i, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }

      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Parallel_Long

   ///*8-bit Serial LSB */
   if (Serial_8_LSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 8 bit serial Least Significant Bit First (LSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend S8Bit LSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum, 0xFFF);

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, P_SR_SIZE*2, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S8_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL, ~pinNum, 0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits of one data element -1
         tr_write_int(REGDATSIZ ,~pinNum, 7, 0);
         
         // Enable serial LSB 1st mode of operation
         tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
      }
      
      // Burst pattern
//          safeBurst(ExecPatt, load, "S8lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable3, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }

      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }

      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_8_LSBF
   
   ///*Quick 12-bit Serial LSB */
   if (Serial_12_LSBF_Quick_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Quick 12 bit serial Least Significant Bit First (LSBF) - no loop counters:
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      RegSend S12Bit LSBF Quick Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum, 0xFFF);
      
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)         continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S12_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL, ~pinNum, 0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits of one data element -1
         tr_write_int(REGDATSIZ ,~pinNum, 11, 0);
         
         // Enable serial LSB 1st mode of operation
         tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
      }
      
      // Burst pattern
//          safeBurst(ExecPatt, load, "S12lsb_start_quick", timeout);
         safeBurst(ExecPatt, load, SeqTable4, timeout);

      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff, "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Loop Counter Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Loop Counter Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_12_LSBF_Quick
   

   ///*12-bit Serial LSB */
   if (Serial_12_LSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 12 bit serial Least Significant Bit First (LSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend S12Bit LSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum, 0xFFF, 0);
      
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)      continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S12_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL, ~pinNum, 0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits of one data element -1
         tr_write_int(REGDATSIZ ,~pinNum, 11, 0);
         
         // Enable serial LSB 1st mode of operation
         tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
      }
      
      // Burst pattern
//          safeBurst(ExecPatt, load, "S12lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable5, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Loop Counter Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Loop Counter Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_12_LSBF

   ///*12-bit Serial MSB */
   if (Serial_12_MSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////	
      // 12 bit serial Most Significant Bit First (MSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend S12Bit MSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S12_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,11, 0);
         
         // Enable serial MSB 1st mode of operation
         tr_write_int(REGCNL ,~pinNum,0x03AA, 0);
      }
      
      // Pattern Burst!
//          safeBurst(ExecPatt, load, "S12msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable6, timeout);
      
			    // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff, "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Loop Counter Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Loop Counter Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_12_MSBF

   ///*16-bit Serial LSB */
   if (Serial_16_LSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 16 bit serial Least Significant Bit First (LSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend S16Bit LSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);

      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE+S12_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S16_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL ,~pinNum,0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum, 15, 0);
         
         // Enable serial LSB 1st mode of operation
         tr_write_int(REGCNL ,~pinNum, 0x03BA, 0);
      }
      
      // Pattern Burst!
//          safeBurst(ExecPatt, load, "S16lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable7, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_16_LSBF
   
   ///*16-bit Serial MSB */
   if (Serial_16_MSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 16 bit serial Most Significant Bit First (MSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      RegSend S16Bit MSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
      
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE+S12_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S16_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,15, 0);
         
                    // Enable serial MSB 1st mode of operation
         tr_write_int(REGCNL ,~pinNum,0x03AA, 0);
      }
      
      // Pattern Burst!
//          safeBurst(ExecPatt, load, "S16msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable8, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_16_MSBF
   
   ///*20-bit Serial LSB */
   if (Serial_20_LSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 20 bit serial Least Significant Bit First (LSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("      CPM RegSend S20Bit LSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE+S12_SR_SIZE+S16_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S20_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL ,~pinNum,0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,19, 0);
         
         // Enable serial LSB 1st mode of operation
         tr_write_int(REGCNL ,~pinNum,0x03BA, 0);
      }		
      
      // Pattern Burst!
//          safeBurst(ExecPatt, load, "S20lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable9, timeout);
      
      // Read Cycle Counter
      cycle_count=0;
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_20_LSBF
   
   ///*20-bit Serial MSB */
   if (Serial_20_MSBF_arg[column])
   {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 20 bit serial Most Significant Bit First (MSBF):
      //////////////////////////////////////////////////////////////////////////////////////////////
      
      DLog.Printf("      CPM RegSend S20Bit MSBF Test\n");
      DLog.setTestIDIncrement(0);

      //Reset R/C FPGA
      //tr_write_int(REGMEMRST, ~pinNum, 0xFFF, 0);
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         tr_write_int(PMDG, ~0, 0x2300, 0);
         tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16))| ((pinNum%4)<<11)| 0x4000, 0);
         if ((pinNum % PINS_PER_PE) != 0)            continue;
         
         // Set up Register Capture FPGA - needs to be DEBUGGED
         // Set starting address of data array to send
         tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE*2)+S8_SR_SIZE+S12_SR_SIZE+S16_SR_SIZE+S20_SR_SIZE, 0);
         
         // Set size/length of array in memory
         tr_write_int(REGNEXTVEC, ~pinNum, S20_SR_SIZE-1, 0);
         
         // Trigger and start the serial register send data and wait for "next" micro-code
         tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
         
         // Trigger and start the serial register send data and wait for "start" micro-code
         //tr_write_int(REGTRGCNL ,~pinNum,0x000A, 0);
         
         // Enable serial data
         tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
         
         // Set total number of bits to be output
         tr_write_int(REGDATSIZ ,~pinNum,19, 0);
         
         // Enable serial MSB 1st mode of operation
         tr_write_int(REGCNL ,~pinNum,0x03AA, 0);
      }
      
      // Pattern Burst!
//          safeBurst(ExecPatt, load, "S20msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable10, timeout);
      
      // Read Cycle Counter
      if(Cycle_Count_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
            
            if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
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
         }
      }
      if(Global_Fail_arg[column])
      {
         sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if (pin%PINS_PER_PE != 0) continue;
            
            globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
            if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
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
         }
      }
      if(Fail_Count_arg[column])
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pinNum, 0);
            
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
      DLog.setTestIDIncrement(1);
   }  //Serial_20_MSBF
   
  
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
} // RegSendTest::Execute */

//////////////////////////////////////
// Local functions                  //
//----------------------------------//
int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

   return loaded ;
}

void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout)
{
  
   load.setSequence(labelName);
   ExecPatt.start(timeout);
} // burstHere

#if 0
void DclPpmuLevelInit_rc (evc_Pgid PinUT)
{
   BOOL CLOSE = TRUE, OPEN  = FALSE;
   
   // Initialize all channels DCL Levels to ZERO first
   fx1->SetLevels (PinUT, MSD_VOH, (float)0.00);	
   fx1->SetLevels (PinUT, MSD_VOL, (float)0.00);
   fx1->SetLevels (PinUT, MSD_VIH, (float)0.00);	 
   fx1->SetLevels (PinUT, MSD_VIL, (float)0.00);	 
   fx1->SetLevels (PinUT, MSD_VREF,(float)0.00);	
   fx1->SetLevels (PinUT, MSD_IOH, (float)0.00);	
   fx1->SetLevels (PinUT, MSD_IOL, (float)0.00);	 
   fx1->SetLevels (PinUT, MSD_VT,  (float)0.00);	 
   fx1->SetLevels (PinUT, MSD_TCH, (float)0.00);
   fx1->SetLevels (PinUT, MSD_TCL, (float)0.00);
   
   // Open all relays
   fx1->SetPinRelay (PinUT, FX1_CALBUSHI, OPEN, -1); 
   fx1->SetPinRelay (PinUT, FX1_CALBUSLO, OPEN, -1); 
   fx1->SetPinRelay (PinUT, FX1_PE, OPEN, -1);	
   fx1->SetPinRelay (PinUT, FX1_MEAS, OPEN, -1);
   fx1->SetPinRelay (PinUT, FX1_BUS, OPEN, -1);
   
   // Initialize all channels DCL Levels
   fx1->SetLevels (PinUT, MSD_VOH, (float)2.4);	
   fx1->SetLevels (PinUT, MSD_VOL, (float)0.8);
   fx1->SetLevels (PinUT, MSD_VIH, (float)2.8);	 
   fx1->SetLevels (PinUT, MSD_VIL, (float)0.4);	 
   fx1->SetLevels (PinUT, MSD_VREF,(float)1.6);	
   fx1->SetLevels (PinUT, MSD_IOH, (float)0.010);	
   fx1->SetLevels (PinUT, MSD_IOL, (float)0.010);	 
   fx1->SetLevels (PinUT, MSD_VT,  (float)3.00);	 
   fx1->SetLevels (PinUT, MSD_TCH, (float)4.00);
   fx1->SetLevels (PinUT, MSD_TCL, (float)-1.00);
   
   // Open PE relay to DUT
   fx1->SetPinRelay(PinUT, FX1_PE, OPEN, -1);
} // DclPpmuLevelInit_rc
#endif

//------------------------------------------------------------------------------
void RegSendTest::MakeReady( EVt_MethodStages  )
{
} // RegSendTest::MakeReady */

//------------------------------------------------------------------------------
void RegSendTest::StartUp( void )
{
} // RegSendTest::StartUp */

//------------------------------------------------------------------------------
boolean RegSendTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RegSendTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RegSendTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RegSendTest::RTParamCheck */

//------------------------------------------------------------------------------
void RegSendTest::Reset( void )
{
} // RegSendTest::Reset */

//------------------------------------------------------------------------------
void RegSendTest::Release( void )
{
} // RegSendTest::Release */

//------------------------------------------------------------------------------
void RegSendTest::Help( void )
{
} // RegSendTest::Help */

//------------------------------------------------------------------------------
void RegSendTest::ProgramLoad( void )
{
} // RegSendTest::ProgramLoad */

//------------------------------------------------------------------------------
void RegSendTest::ProgramUnLoad( void )
{
} // RegSendTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void RegSendTest::ProcessStart( void )
{
} // RegSendTest::ProcessStart */

//------------------------------------------------------------------------------
void RegSendTest::ProcessEnd( void )
{
} // RegSendTest::ProcessEnd */

//------------------------------------------------------------------------------
void RegSendTest::ResetRecover( void )
{
} // RegSendTest::ResetRecover */

//------------------------------------------------------------------------------
const char* RegSendTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RegSendTest::CompileDate */

