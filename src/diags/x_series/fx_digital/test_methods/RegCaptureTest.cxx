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
// Module:  RegCaptureTest.cxx (was PecFx_PatCpmRegSendTest.cpp)
//
// Purpose: TestMethod file for PECFX checker
//
// | Authors:   	Bojan Rip, Dave Boudreau
// |
// | Description:	This module verifies the functionality of the Register Send Memory.
// |				The test is performed as an 11 step process:
// |					1) 16 bit parallel mixed CPM/SEND test
// |					2) 16 bit parallel quick test without loops
// |                                    3) 16 bit parallel long test with loops
// |					4) 8 bit serial Least Significant Bit First (LSBF)
// |					5) 12 bit Quck serial Least Significant Bit First (LSBF) without loops
// |					6) 12 bit serial Least Significant Bit First (LSBF) with loops
// |					7) 12 bit serial Most Significant Bit First (MSBF) with loops
// |					8) 16 bit serial Least Significant Bit First (LSBF) with loops
// |					9) 16 bit serial Most Significant Bit First (MSBF) with loops
// |					10) 20 bit serial Least Significant Bit First (LSBF) with loops
// |					11) 20 bit serial Most Significant Bit First (MSBF) with loops
// |
// |				Each test utilizies the Register send memory as the source of data 
// |				and compared to pattern data.  The outline for each test follows:
// |					* Load the register send memory with the data arrays 
// |					* Configure the mode of operation for the register send memory
// |					* Burst a pattern that sources data from the register send memory and compares with pattern data
// |
// |
// | CURRENT VERSION    2.7
// |
// | --------------------------------------------------------------------------------------------------------------------------
// | Revision History
// | 
// |    04/04/2005      1.0     Initial revision											        David L. Boudreau
// |    04/18/2005      1.1     Added 12, 16, and 20 bit serial tests								David L. Boudreau
// |    04/20/2005      1.2     Added debug test													Bojan Rip
// |	05/11/2005		1.3		Changed from debug to simple CPM driven compare test				Bojan Rip
// |	05/17/2005		1.4		Debugged parallel tests - quick and long added                      Bojan Rip
// |	05/25/2005		1.5		Added serial 12 bit LSFB Quick and Long Loop tests                  Bojan Rip
// |	05/27/2005		1.6		Enhanced serial 12 bit tests                                        Bojan Rip
// |	05/31/2005		1.7		Added serial 16 and 20 bit LSFB and MSFB Loop tests                 Bojan Rip
// |	05/31/2005		1.8		Consolidated code                                                   Bojan Rip
// |	06/03/2005		1.9		Changed to DCV_SS mode of tr_system_reset                           Bojan Rip
// |	06/06/2005		2.0		Added 20-bit MSB test and cleanup +back to old tr_system_reset      Bojan Rip
// |	06/15/2005		2.1		Added PecFx_Initialize to the end of test                           Bojan Rip
// |	06/30/2005		2.2		Removed manual setting of virtual address                           Bojan Rip
// |	06/30/2005		2.3		Enabled test for >1 board                                           Bojan Rip
// |	07/01/2005		2.4		Added factoryTest mode switch to enable send memory dump            Bojan Rip
// |	07/05/2005		2.5		Updated DLOGs for factory test mode                                 Bojan Rip
// |	08/02/2005		2.6		Added routine to skip test if all boards are not rev "MA"           Bojan Rip
// |	11/23/2005      2.7     Skip test if all boards are not 974-1008-variant 01                 Bojan Rip
// |
// | --------------------------------------------------------------------------------------------------------------------------
//
// History after conversion to TM:
//          060228  htc  Rev. 1.0  Created from PecFx_PatCpmRegSendTest.cpp
//          060301 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060524 -htc- Rev. 1.2  SPR 108212 - Disable global fail and cycle counter check.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "RegCaptureTest.hxx"
#include "RegCaptureTest.mid"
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
static void HVrelaysetup(DiagPinInfo& pinInfo);

//------------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////////////////////
// Test PatCpmRegCapture 
//////////////////////////////////////////////////////////////////////////////////////////////

namespace
{
   char PatternFile_arg[2][128]      = {"'PatCpmRegCaptureTest.pat'", "'PatCpmRegCaptureTest_HD.pat'"};
   char TimingFile_arg[2][128]       = {"''", "''"};

   char SubTitle_arg[2][128]         = {"PEC16_CheckRegCapt", "PECHD_CheckRegCapt"};

   char SequenceTable_arg[2][128]    = {"'p16_cpmstart1a'", "'p16_cpmstart1a_hd'"};
   char SequenceTable_1_arg[2][128]  = {"'p16_cpmstart1b'", "'p16_cpmstart1b_hd'"};
   char SequenceTable_2_arg[2][128]  = {"'p16_cpmstart1x'", "'p16_cpmstart1x_hd'"};
   char SequenceTable_3_arg[2][128]  = {"'p16_cpmstart1y'", "'p16_cpmstart1y_hd'"};
   char SequenceTable_4_arg[2][128]  = {"'S4lsb_start'",    "'S4lsb_start_hd'"   };
   char SequenceTable_5_arg[2][128]  = {"'S8lsb_start'",    "'S8lsb_start_hd'"   };
   char SequenceTable_6_arg[2][128]  = {"'S8msb_start'",    "'S8msb_start_hd'"   };
   char SequenceTable_7_arg[2][128]  = {"'S12lsb_start'",   "'S12lsb_start_hd'"  };
   char SequenceTable_8_arg[2][128]  = {"'S12msb_start'",   "'S12msb_start_hd'"  };
   char SequenceTable_9_arg[2][128]  = {"'S16lsb_start'",   "'S16lsb_start_hd'"  };
   char SequenceTable_10_arg[2][128] = {"'S16msb_start'",   "'S16msb_start_hd'"  };
   char SequenceTable_11_arg[2][128] = {"'S20lsb_start'",   "'S20lsb_start_hd'"  };
   char SequenceTable_12_arg[2][128] = {"'S20msb_start'",   "'S20msb_start_hd'"  };

   BaseSymbol* PreMicroflow_arg[2]   = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2]  = {NULL, NULL};

   boolean Global_Fail_arg[2]        = {FALSE, FALSE};
   boolean Cycle_Count_arg[2]        = {FALSE, FALSE};
   boolean NoMarkerCal_arg[2]        = {TRUE, TRUE};
   boolean Fail_Count_arg[2]         = {FALSE, FALSE};
   int NumberOfTests_arg[2]          = {0, 0};
   int NumberOfFails_arg[2]          = {0, 0};
   int GenericInt_arg[2]             = {0, 0};

   dcv_Clksel RefClock_arg[2]        = {Clk0, Clk0};

}

tm_rslt RegCaptureTest::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

#if 0
   EVt_global_result = NO_TEST;
#endif
	int*                            TestEnable_arg       = ( int* )TestEnable.GetArray();
#if 0
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
#endif
   int*                            Parallel_Mixed_1A_arg = ( int* )Parallel_Mixed_1A.GetArray();
   int*                            Parallel_Mixed_1B_arg = ( int* )Parallel_Mixed_1B.GetArray();
   int*                            Parallel_Mixed_1X_arg = ( int* )Parallel_Mixed_1X.GetArray();
   int*                            Parallel_Mixed_1Y_arg = ( int* )Parallel_Mixed_1Y.GetArray();
   int*                            Serial_4_LSBF_arg    = ( int* )Serial_4_LSBF.GetArray();
   int*                            Serial_8_LSBF_arg    = ( int* )Serial_8_LSBF.GetArray();
   int*                            Serial_8_MSBF_arg    = ( int* )Serial_8_MSBF.GetArray();
   int*                            Serial_12_LSBF_arg   = ( int* )Serial_12_LSBF.GetArray();
   int*                            Serial_12_MSBF_arg   = ( int* )Serial_12_MSBF.GetArray();
   int*                            Serial_16_LSBF_arg   = ( int* )Serial_16_LSBF.GetArray();
   int*                            Serial_16_MSBF_arg   = ( int* )Serial_16_MSBF.GetArray();
   int*                            Serial_20_LSBF_arg   = ( int* )Serial_20_LSBF.GetArray();
   int*                            Serial_20_MSBF_arg   = ( int* )Serial_20_MSBF.GetArray();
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
   EV_String*                          SequenceTable_11_arg = ( EV_String* )SequenceTable_11.GetArray();
   EV_String*                          SequenceTable_12_arg = ( EV_String* )SequenceTable_12.GetArray();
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
   const int MAX_ERROR_COUNT = 10;   
   const int  P_SR_SIZE      = 256;		// 16 different data elements * 16 copies
   const int  S4_SR_SIZE     = 16;		// 4 different data elements * 4 copies
   const int  S8_SR_SIZE     = 64;		// 8 different data elements * 8 copies		
   const int  S12_SR_SIZE    = 144;	        // 12 different data elements * 12 copies		
   const int  S16_SR_SIZE    = 256;	        // 16 different data elements * 16 copies
   const int  S20_SR_SIZE    = 800;             // 20 different data elements * 2 memory locations per element * 20 copies 
   const int  CAPTEST1       = 16*20;	        // 16 different data112   elements * 20 copies
 
   int     channelFailed = 0;
   boolean patternFailed = FALSE;
   char    slotNumBuff[1024];
   char	   msgBuff[1024];
   char	   msgBuff2[1024];
   char    patternPath[512];
   int	   pec_slot		= 0;
   int	   channelFailCnt	= 0;
   int	   Head                 = 0;
   int32   cycle_count          = 0;
   int     max_errors           = MAX_ERROR_COUNT;
   int     error_count          = 0;
   int     mem_addr;
   unsigned short	index;
   int     globalFail           = 0;
   int32   globalFailmask       = 0x10001;
   int     globalCount          = 0;
   int32   expected0            = 0;
   int32   pinNum, i, pin;
   //-----------------------------------------------------------------------------------
   // DEBUG ONLY - GET MODE SWITCHES
   
   boolean parallel_mixed = true;
   boolean serial_4_lsbf  = true;
   boolean serial_8_lsbf  = true;
   boolean serial_8_msbf  = true;
   boolean serial_12_lsbf = true;
   boolean serial_12_msbf = true;
   boolean serial_16_lsbf = true;
   boolean serial_16_msbf = true;
   boolean serial_20_lsbf = true;
   boolean serial_20_msbf = true;
   boolean parallel_mixed_1x = true;
   boolean parallel_mixed_1y = true;


   //-----------------------------------------------------------------------------------
   //-----------------------------------------------------------------------------------
   int32 
      patCPMPdata1a[16],
      patCPMPdata1b[16],
      //patRegPdata[16],
      //patRegPdata1[16], //debug only array
      patS4Data[4],
      patRegS8Data[8],
      patRegS12Data[12],
      patRegS16Data[16],
      patRegS20LsbData[40],	// takes two words for every data point
      patRegS20MsbData[40];	// takes two words for every data point
      
      //parallelRegData[P_SR_SIZE], 
      //serial8RegData[S8_SR_SIZE],
      //serial12RegData[S12_SR_SIZE],
      //serial16RegData[S16_SR_SIZE], 
      //serial20LsbRegData[S20_SR_SIZE],		// takes two words for every data point 
      //serial20MsbRegData[S20_SR_SIZE];		// takes two words for every data point
   
   
   int32
      parallelCapData1[CAPTEST1],
      s4CapData[S4_SR_SIZE],
      s8CapData[S8_SR_SIZE],
      s12CapData[S12_SR_SIZE],
      s16CapData[S16_SR_SIZE],
      s20CapData[S20_SR_SIZE],
      capturedData;
   
   int32 
      capturedData16,
      sentData;
   
   int start_address,j;
   char title[256];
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
   NewString   SeqTable11;
   NewString   SeqTable12;
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   HVrelaysetup(pinInfo);

#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckRegCapt");
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);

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
#endif
      
      // Determine whether this test should be run by looking up 974 variant and Baseline info
      // Look up part numbers from board EEPROM.
      
      if (ev_ts->TesterHWConfig.GetBaseline() < 1) //exit if baseline <1
      {
         DLog.Printf ("PecFx Board baseline is 0\n");
         //EXIT TEST IF ALL BOARDS DO NOT MEET ABOVE CRITERIA per section above
         DLog.Printf ("PecFx_PatCpmRegCaptureTest SKIPPED\n");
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
      removeQuotes(SequenceTable_11_arg[column], SeqTable11);
      removeQuotes(SequenceTable_12_arg[column], SeqTable12);
    
      ///////////////////////////////////////////////////////////////////////////
      // Create data arrays for Register Send Memory	
      /////////////////////////////////////////////////////////////////////////// 
      // Test1a data:  Create parallel 16 bit CPM data to match CpmRegCaptureTest.ds CPM parallel data at label p16_cpmstart1a
      patCPMPdata1a[0] 	= 0xFFFF;
      patCPMPdata1a[1] 	= 0x0000;
      patCPMPdata1a[2] 	= 0xFFFF;
      patCPMPdata1a[3] 	= 0x0000;
      patCPMPdata1a[4] 	= 0xffff;
      patCPMPdata1a[5] 	= 0x0000;
      patCPMPdata1a[6] 	= 0xFFFF;
      patCPMPdata1a[7] 	= 0x0000;
      patCPMPdata1a[8] 	= 0xFFFF;
      patCPMPdata1a[9] 	= 0x0000;
      patCPMPdata1a[10]	= 0xFFFF;
      patCPMPdata1a[11]	= 0x0000;
      patCPMPdata1a[12]	= 0xFFFF;
      patCPMPdata1a[13]	= 0x0000;
      patCPMPdata1a[14]	= 0xFFFF;
      patCPMPdata1a[15]	= 0x0000;
      
      // Test1b data:  Create parallel 16 bit CPM data to match CpmRegCaptureTest.ds CPM parallel data at label p16_cpmstart1b
      patCPMPdata1b[0] 	= 0x0001;
      patCPMPdata1b[1] 	= 0x0002;
      patCPMPdata1b[2] 	= 0x0004;
      patCPMPdata1b[3] 	= 0x0008;
      patCPMPdata1b[4] 	= 0x0010;
      patCPMPdata1b[5] 	= 0x0020;
      patCPMPdata1b[6] 	= 0x0040;
      patCPMPdata1b[7] 	= 0x0080;
      patCPMPdata1b[8] 	= 0x0100;
      patCPMPdata1b[9] 	= 0x0200;
      patCPMPdata1b[10]	= 0x0400;
      patCPMPdata1b[11]	= 0x0800;
      patCPMPdata1b[12]	= 0x1000;
      patCPMPdata1b[13]	= 0x2000;
      patCPMPdata1b[14]	= 0x4000;
      patCPMPdata1b[15]	= 0x8000;
      
      ///////////////////////////////////////////////////////////////////////////
      // Create basic data arrays for each test
      ///////////////////////////////////////////////////////////////////////////
      // Create parallel 16 bit register data
      /*patRegPdata[0] 	= 0xFFFF; //1111111111111111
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
      patRegPdata[15]	= 0x0001; //0000000000000001*/
      
      // Create 4-bit serial register data
      patS4Data[0] 	= 0x01;
      patS4Data[1] 	= 0x02;
      patS4Data[2] 	= 0x04;
      patS4Data[3] 	= 0x08;
      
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
      patRegS20LsbData[0] = 0x0001;
      patRegS20LsbData[1] = 0x0000;
      patRegS20LsbData[2] = 0x0002;
      patRegS20LsbData[3] = 0x0000;
      patRegS20LsbData[4] = 0x0004;
      patRegS20LsbData[5] = 0x0000;
      patRegS20LsbData[6] = 0x0008;
      patRegS20LsbData[7] = 0x0000;
      patRegS20LsbData[8] = 0x0010;
      patRegS20LsbData[9] = 0x0000;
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
      patRegS20LsbData[20] = 0x0400;
      patRegS20LsbData[21] = 0x0000;
      patRegS20LsbData[22] = 0x0800;
      patRegS20LsbData[23] = 0x0000;
      patRegS20LsbData[24] = 0x1000;
      patRegS20LsbData[25] = 0x0000;
      patRegS20LsbData[26] = 0x2000;
      patRegS20LsbData[27] = 0x0000;
      patRegS20LsbData[28] = 0x4000;
      patRegS20LsbData[29] = 0x0000;
      patRegS20LsbData[30] = 0x8000;
      patRegS20LsbData[31] = 0x0000;
      patRegS20LsbData[32] = 0x0000;
      patRegS20LsbData[33] = 0x0001;
      patRegS20LsbData[34] = 0x0000;
      patRegS20LsbData[35] = 0x0002;
      patRegS20LsbData[36] = 0x0000;
      patRegS20LsbData[37] = 0x0004;
      patRegS20LsbData[38] = 0x0000;
      patRegS20LsbData[39] = 0x0008;
      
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
   
      // Create parallel 16 bit register send data
      /*for (index=0; index < P_SR_SIZE; index++)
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
         serial20MsbRegData[index] = patRegS20MsbData[index%40];*/
      
      ////////////////////////////////////////////////////////////////////////////
      // Perform RESET and LOAD PATTERN
      ///////////////////////////////////////////////////////////////////////////
   
      // Mask all PECs on FAC
      tr_write_int(FCMASKA,~0, 0xffffffff, 0);  
      
      // Load pattern
      loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));
      
      ///////////////////////////////////////////////////////////////////////////
      // Write data into Register Send Memory
      ///////////////////////////////////////////////////////////////////////////
         
//       for (i = 0; i < entries; i++) 
//       {
//          if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
//          pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
//          if ((pinNum % PINS_PER_PE) != 0) continue;
         
//          ///////////////////////////////////////////////////////////////
//          // LOAD PARALLEL DATA into register send memory
//          ///////////////////////////////////////////////////////////////			
            
//          // Set starting address for register send parallel data
//          start_address = 0;
//          tr_write_int(REGADDR ,~pinNum,start_address, 0);
//          // Write parallel data into register send memory
//          for (j = 0; j < P_SR_SIZE; j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA, ~pinNum, parallelRegData[j], 0);
//          }
         
//          ///////////////////////////////////////////////////////////////
//          // LOAD SERIAL DATA into register send memory
//          ///////////////////////////////////////////////////////////////			
      
//          // Serial 8-bit data loading into register send memory
//          // Set starting address for register send serial 12 bit data after parallel data
//          start_address = start_address + P_SR_SIZE;
//          tr_write_int(REGADDR, ~pinNum, start_address, 0);
//          // Write serial 12 data into register send memory
//          for (j = 0; j < S8_SR_SIZE; j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA ,~pinNum,serial8RegData[j],0);
//          }
         
//          // Serial 12 bit data loading into register send memory
//          // Set starting address for register send serial 12 bit data after parallel data
//          start_address = start_address + S8_SR_SIZE;
//          tr_write_int(REGADDR, ~pinNum, start_address,0);
//          // Write serial 12 data into register send memory
//          for (j = 0; j < S12_SR_SIZE; j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA, ~pinNum, serial12RegData[j], 0);
//          }
         
//          // Serial 16 bit data loading into register send memory
//          // Set starting address for register send serial 16 bit data after serial 12 bit data
//          start_address = start_address + S12_SR_SIZE;
//          tr_write_int(REGADDR, ~pinNum, start_address, 0);
//          // Write serial 12 data into register send memory
//          for (j = 0; j < S16_SR_SIZE; j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA, ~pinNum, serial16RegData[j], 0);
//          }
         
//          // Serial 20 LSB bit data loading into register send memory
//          // Set starting address for register send serial 20 bit LSB data after 16 bit serial data
//          start_address = start_address + S16_SR_SIZE;
//          tr_write_int(REGADDR, ~pinNum, start_address, 0);
//          // Write serial 12 data into register send memory
//          for (j = 0; j < S20_SR_SIZE; j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA, ~pinNum, serial20LsbRegData[j], 0);
//          }
         
//          // Serial 20 MSB bit data loading into register send memory
//          // Set starting address for register send serial 20 bit MSB data after 20 bit LSB serial data
//          start_address = start_address + S20_SR_SIZE;
//          tr_write_int(REGADDR, ~pinNum, start_address, 0);
//          // Write serial 12 data into register send memory
//          for (j=0;j<S20_SR_SIZE;j++)
//          {
//             if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
//             tr_write_int(REGDATA, ~pinNum, serial20MsbRegData[j], 0);
//          }
//       } //for(i.Start()....
      
      ///////////////////////////////////////////////////////////////////////////
      // START ALL TESTS
      ///////////////////////////////////////////////////////////////////////////
      ///*16 bit Parallel Test #1a */ 
      if (Parallel_Mixed_1A_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Parallel Test #1a - PecFx Parallel CPM send CAPTURE Test
         // Will send and capture 16 data elements on all 16 channels 20 times
         // Captures data sent from CPM into CAPTURE memory
         // Data used are FFFF, 0000 patterns
         //////////////////////////////////////////////////////////////////////////////////////////////
         
         DLog.Printf("      Parallel CPM send CAPTURE Test #1A\n");
         DLog.setTestIDIncrement(0);
       
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Reset Capture memory
            tr_write_int(CAPMEMRST, ~pinNum, 0x3,0);
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr = mem_addr + 1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (20*16)-1,0); 

            // Set number of bits in data element
            tr_write_int(CAPDATSIZ ,~pinNum, (16-1),0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x02AE);
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA,0);
         }  //pin loop
         
         // Burst Pattern
//          safeBurst(ExecPatt, load, "p16_cpmstart1a", timeout);
         safeBurst(ExecPatt, load, SeqTable, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "      Pattern execute.  Cycle Count = %d", cycle_count);
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
               if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
               {
                  sprintf(msgBuff, "Pattern did NOT execute. Cycle Count - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - HaltOnTest!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         // Read the global fail, channel fails, and channel fail counters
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
            // Process pin fail counts and flags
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
            }  //pin loop
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to CPM data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0)  continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < CAPTEST1 ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               parallelCapData1[mem_addr] = tr_read_int (TPA_0,CAPDATA,~pinNum,0); 
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < CAPTEST1 ; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? parallelCapData1[j] : patCPMPdata1a[j % 16];
               capturedData16 = capturedData;
               sentData = patCPMPdata1a[j % 16];
               pec_slot = GetSlotNum(pinNum / PINS_PER_PE);
               sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("PecFx Parallel CPM send CAPTURE Test - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("PecFx Parallel CPM send CAPTURE Test - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Parallel_Mixed_1A
      
      //   /*16 bit Parallel Test #1b */ 
      if (Parallel_Mixed_1B_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Parallel Test #1b - PecFx Parallel CPM send CAPTURE Test
         // Will send and capture 16 data elements on all 16 channels, 20 times
         // Captures data sent from CPM into CAPTURE memory
         // Data used is a walking one through the pin field
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Parallel CPM send CAPTURE Test #1B\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr=mem_addr + 1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (20*16) -1, 0);

            // Set number of bits in data element
            tr_write_int(CAPDATSIZ, ~pinNum, (16-1), 0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x02AE);
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA,0);
         }
         
         // Burst Pattern
//          safeBurst(ExecPatt, load, "p16_cpmstart1b", timeout);
         safeBurst(ExecPatt, load, SeqTable1, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "      Pattern execute.  Cycle Count = %d", cycle_count);
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
               if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
               {
                  sprintf(msgBuff, "Pattern did NOT execute. Cycle Count - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - HaltOnTest!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
      // Read the global fail, channel fails, and channel fail counters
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
                   (!DLog.Equal(pinNum, channelFailed,  expected0, msgBuff2)))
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
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to CPM data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
         // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < CAPTEST1 ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               parallelCapData1[mem_addr] = tr_read_int (TPA_0, CAPDATA,~pinNum,0);
            }
         
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < CAPTEST1 ; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? parallelCapData1[j] : patCPMPdata1b[j%16];
               capturedData16 = capturedData;
               sentData = patCPMPdata1b[j%16];
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Parallel_Mixed_1B
      
      if (Parallel_Mixed_1X_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit Parallel Quick Test #1x - PecFx Quick Parallel CPM send CAPTURE Test
         // Will send and capture 16 data elements on all 16 channels, 1 time
         // Captures data sent from CPM into CAPTURE memory
         // Data used is a walking one through the pin field
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      PecFx Parallel Quick CPM send CAPTURE Test #1X\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr = mem_addr + 1)// why is it?-htc-
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
         
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (3*16)-1,0);
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ ,~pinNum, (16-1),0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x02AE);
            // Enable parallel mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x02AA,0);
            
         }
         
         // Burst Pattern
//             safeBurst(ExecPatt, load, "p16_cpmstart1x", timeout);
            safeBurst(ExecPatt, load, SeqTable2, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "      Pattern  execute.  Cycle Count = %d", cycle_count);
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
         // Read the global fail, channel fails, and channel fail counters
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test.  Global Fail ");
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
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to CPM data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < CAPTEST1 ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               parallelCapData1[mem_addr] = tr_read_int (TPA_0,CAPDATA,~pinNum,0);
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < 3 * 16; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? parallelCapData1[j] : patCPMPdata1b[j%16];
               capturedData16 = capturedData;
               sentData = patCPMPdata1b[j%16];
               pec_slot = PinToTestHeadSlot(pinNum);
               sprintf(msgBuff,"        Capture Memory read ERROR from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Parallel_Mixed_1X
      
      if (Parallel_Mixed_1Y_arg[column])
      {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 16 bit Parallel Quick Test #1y - PecFx Quick Parallel CPM send CAPTURE Test
      // Will send and capture 16 data elements on all 16 channels, 1 time, with 1 extra nop in front
      // Captures data sent from CPM into CAPTURE memory
      // Data used is a walking one through the pin field
      //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Parallel Quick CPM send CAPTURE Test #1Y\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
         
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (3*16)-1,0);
            
            // Set number of bits in data element
            tr_write_int(CAPDATSIZ ,~pinNum, (16-1),0);
            
            // Enable parallel input channel map
            tr_write_int(CAPSERSEL, ~pinNum, 0xffffffff,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x02AE);
            // Enable parallel mode of operation (SVM)
         tr_write_int(CAPCNL, ~pinNum, 0x02AA,0);
         
         }
         
         // Burst Pattern
//             safeBurst(ExecPatt, load, "p16_cpmstart1y", timeout);
            safeBurst(ExecPatt, load, SeqTable3, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // Read the global fail, channel fails, and channel fail counters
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
            }  // For
         
      ///////////////////////////////////////////////////////////////////////////
      // Read and compare capture memory data to CPM data
      ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < CAPTEST1 ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               parallelCapData1[mem_addr] = tr_read_int (TPA_0,CAPDATA,~pinNum,0);
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for ( j = 0; j < 3*16 ; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? parallelCapData1[j] : patCPMPdata1b[j%16];
               capturedData16 = capturedData;
               sentData = patCPMPdata1b[j%16];
               pec_slot = GetSlotNum(pinNum / PINS_PER_PE);
               sprintf(msgBuff,"        Capture Memory read ERROR from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Parallel_Mixed_1Y
      
      if (Serial_4_LSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 4 bit serial Least Significant Bit First (LSBF):
         // Will send data from CPM and capture 4 bit LSBF data elements on all 16 channels 8 times
         // Captured data compared to patRegS4Data 
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      CPM Reg CAPTURE S4Bit LSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x100 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (4*4)-1,0);
            
            // Set number of bits in data eement
            tr_write_int(CAPDATSIZ ,~pinNum, (4-1),0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA,0);
         }
         
         // Burst Pattern
//             safeBurst(ExecPatt, load, "S4lsb_start", timeout);
            safeBurst(ExecPatt, load, SeqTable4, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
               
               if (!DLog.Above(pin, cycle_count, 1, msgBuff) )
               {
                  DLog.HaltOnError("Pattern Test Cycle Count - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Pattern Test Cycle Count - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         // Read the global fail, channel fails, and channel fail counters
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
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = GetSlotNum(pinNum / PINS_PER_PE);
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
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data to CPM data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S4_SR_SIZE ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s4CapData[mem_addr] = tr_read_int (TPA_0,CAPDATA,~pinNum,0);
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count = 0;
            for (j = 0; j < S4_SR_SIZE; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s4CapData[j] : patS4Data[j%4];
               capturedData16 = capturedData;
               sentData = patS4Data[j%4];
               // per pin - exit loop if too many errors
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Serial_4_LSBF
      
      ///*8-bit Serial LSB */
      if (Serial_8_LSBF_arg[column])
      {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 8 bit serial Least Significant Bit First (LSBF):
      // Will send data from the register send memory and capture 8 bit LSBF data elements on all 16 channels 8 times
      // Register send data = patRegS8Data
      // Captured data compared to patRegS8Data 
      //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      PecFx Reg Send, Reg CAPTURE S8Bit LSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            tr_write_int(CAPMEMRST, ~pinNum, 0xFFF,0);
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (8*8)-1,0);
         
            // Set total number of bits to be output
            tr_write_int(CAPDATSIZ ,~pinNum, (8-1),0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA,0);
            
            //////////////////////////////////////////////////////////////
            // Set up Register Send Controller
            //////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum, 0xFFF,0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, P_SR_SIZE,0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S8_SR_SIZE-1,0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B,0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL, ~pinNum, 0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555,0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ ,~pinNum, (8-1),0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA,0);
         }
         
         // Burst Pattern
//             safeBurst(ExecPatt, load, "S8lsb_start", timeout);
            safeBurst(ExecPatt, load, SeqTable5, timeout);
         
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
         // Read the global fail, channel fails, and channel fail counters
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
                  DLog.HaltOnError("Drive/Compare - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < (S8_SR_SIZE) ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s8CapData[mem_addr] = tr_read_int (TPA_0,CAPDATA,~pinNum,0);
            }
            
            // Compare sent data from SEND data array to capture memory data array
            error_count = 0;
            for (j = 0; j < (S8_SR_SIZE); j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s8CapData[j] : patRegS8Data[j%8];
               capturedData16 = capturedData;
               sentData = patRegS8Data[j%8];
               // per pin - exit loop if too many errors
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  error_count++;
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  // Serial_8_LSBF
      
      ///*8-bit Serial MSB */
      if (Serial_8_MSBF_arg[column])
      {
      //////////////////////////////////////////////////////////////////////////////////////////////
      // 8 bit serial Most Significant Bit First (MSBF):
      // Will send data from the register send memory and capture 8 bit MSBF data elements on all 16 channels 8 times
      // Register send data = patRegS8Data
      // Captured data compared to patRegS8Data 
      //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S8Bit MSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300,0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000; mem_addr = mem_addr + 1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF,0);
            }
            // Reset ALLPIN Mode 
            //    tr_write_int(CBALL,0x2);
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (8*8)-1,0);
            
            // Set total number of bits to be output
            tr_write_int(CAPDATSIZ ,~pinNum, (8-1),0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1,0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03AA,0);
            
            //////////////////////////////////////////////////////////////
            // Set up Register Send Controller
            //////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum, 0xFFF,0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, P_SR_SIZE,0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S8_SR_SIZE-1,0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B,0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL, ~pinNum, 0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555,0);
            
            // Set total number of bits of one data element -1
            tr_write_int(REGDATSIZ ,~pinNum, 7,0);
            
            // Enable serial MSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03AA,0);
         }
         
         // Burst Pattern
//             safeBurst(ExecPatt, load, "S8msb_start", timeout);
            safeBurst(ExecPatt, load, SeqTable6, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // Read the global fail, channel fails, and channel fail counters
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
               
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S8_SR_SIZE; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s8CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA, ~pinNum, 0);
            }
            
            // Compare sent data from SEND data array to capture memory data array
            error_count = 0;
            for (j = 0; j < S8_SR_SIZE ; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s8CapData[j] : patRegS8Data[j%8];
               capturedData16 = capturedData;
               sentData = patRegS8Data[j%8];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Serial_8_MSBF
      
      // /*12-bit Serial LSB */
      if (Serial_12_LSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 12 bit serial Least Significant Bit First (LSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S12Bit LSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)), 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0,0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            
            //////////////////////////////////////////////////////////////
            // Set up Capture Controller
            //////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (12*12)-1, 0);
            
            // Set data element size
            tr_write_int(CAPDATSIZ ,~pinNum, (12-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
         
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            //////////////////////////////////////////////////////////////
            // Set up Register Send Controller
            //////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum, 0xFFF, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S12_SR_SIZE-1, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL, ~pinNum, 0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ ,~pinNum, (12-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03BA, 0);
         }
         
         // Burst pattern
//             safeBurst(ExecPatt, load, "S12lsb_start", timeout);
            safeBurst(ExecPatt, load, SeqTable7, timeout);
         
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
         // Read the global fail, channel fails, and channel fail counters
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
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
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
            }  // For
         
      
      ///////////////////////////////////////////////////////////////////////////
      // Read and compare capture memory data
      ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S12_SR_SIZE ; mem_addr++)
               s12CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA,~pinNum, 0); 
            
            // Compare sent data from SEND data array to capture memory data array
            error_count=0;
            for ( j = 0; j < S12_SR_SIZE ; j++)
            {
               capturedData = tr_sp->hwp_to_hw ? s12CapData[j] : patRegS12Data[j%12];
               capturedData16 = capturedData;
               sentData = patRegS12Data[j%12];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  // Serial_12_LSBF
      
      // /*12-bit Serial MSB */
      if (Serial_12_MSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////	
         // 12 bit serial Most Significant Bit First (MSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S12Bit MSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)), 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr = mem_addr + 1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            }
         
            ///////////////////////////////////////////////////////////////
            // Set up Capture Memory Controller
            ///////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
         
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (12*12)-1, 0);
            
            // Set data element size
            tr_write_int(CAPDATSIZ ,~pinNum, (12-1), 0);
            
            // Enable serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03AA, 0);
            
            ///////////////////////////////////////////////////////////////
            // Set up Register Send controller
            ///////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
               
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S12_SR_SIZE-1, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ ,~pinNum,(12-1), 0);
            
            // Enable serial MSB 1st mode of operation
            tr_write_int(REGCNL ,~pinNum,0x03AA, 0);
            
         }
         
         // Pattern Burst!
//          safeBurst(ExecPatt, load, "S12msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable8, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // read the global fail, channel fails, and channel fail counters
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Global Fail ");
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
         // Process global fail
     
         if(Fail_Count_arg[column])
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = GetSlotNum(pinNum / PINS_PER_PE);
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
            }  // For
         
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S12_SR_SIZE ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s12CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA,~pinNum, 0); 
            }
            
            // Compare sent data from SEND data array to capture memory data array
            error_count=0;
            for (j = 0; j < S12_SR_SIZE; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s12CapData[j] : patRegS12Data[j%12];
               capturedData16 = capturedData;
               sentData = patRegS12Data[j%12];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  // Serial_12_MSBF
      
      ///*16-bit Serial LSB */ 
      if (Serial_16_LSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit serial Least Significant Bit First (LSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S16Bit LSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)), 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            }
            
            /////////////////////////////////////////////////////////////
            // Set up Capture Memory Controller
            /////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (16*16)-1, 0);
            
            // Set data element size
            tr_write_int(CAPDATSIZ ,~pinNum, (16-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            /////////////////////////////////////////////////////////////
            // Set up Register Send Controller
            /////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE + S12_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S16_SR_SIZE-1, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ ,~pinNum,(16-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL ,~pinNum,0x03BA, 0);
         }
         
         // Pattern Burst!
//          safeBurst(ExecPatt, load, "S16lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable9, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // read the global fail, channel fails, and channel fail counters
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
            // Process pin fail counts and flags
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               
               pec_slot = GetSlotNum(pinNum / PINS_PER_PE);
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
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < (S16_SR_SIZE) ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s16CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA, ~pinNum, 0);
            }
            
            // Compare sent data from SEND data array to capture memory data array
            error_count=0;
            for ( j = 0; j < (S16_SR_SIZE) ; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s16CapData[j] : patRegS16Data[j%16];
               capturedData16 = capturedData;
               sentData = patRegS16Data[j%16];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  // Serial_16_LSBF
      
      ///*16-bit Serial MSB */ 
      if (Serial_16_MSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 16 bit serial Most Significant Bit First (MSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S16Bit MSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0,0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)), 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0);
            }
            
            ///////////////////////////////////////////////////////////////
            // Set up Capture Memory Controller
            ///////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, (16*16)-1, 0);
            
            // Set data element size         tr_write_int(CAPDATSIZ ,~pinNum, (16-1), 0);
            
            // Enable serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03AA, 0);
            
            
            ///////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE + S12_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S16_SR_SIZE-1, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ ,~pinNum,(16-1), 0);
            
            // Enable serial MSB 1st mode of operation
            tr_write_int(REGCNL ,~pinNum,0x03AA, 0);
         }
         
         // Pattern Burst!
//          safeBurst(ExecPatt, load, "S16msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable10, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // read the global fail, channel fails, and channel fail counters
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
            // Process pin fail counts and flags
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
                  DLog.HaltOnError("Drive/Compare - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  // For
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < (S16_SR_SIZE) ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s16CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA, ~pinNum, 0);
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < (S16_SR_SIZE); j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s16CapData[j] : patRegS16Data[j%16];
               capturedData16 = capturedData;
               sentData = patRegS16Data[j%16];
               sprintf(msgBuff, "        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  // Serial_16_MSBF
      
      ///*20-bit Serial LSB */ 
      if (Serial_20_LSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 20 bit serial Least Significant Bit First (LSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S20Bit LSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)),  0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            }
            
            /////////////////////////////////////////////////////////////////////
            // Set up Capture Memory Controller
            /////////////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, S20_SR_SIZE-1, 0);
            
            // Set data element size
            tr_write_int(CAPDATSIZ, ~pinNum, (20-1), 0);
            
            // Enable Serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03BA, 0);
            
            ///////////////////////////////////////////////////////////////////////
            // Set up  Send Controller
            ///////////////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum,0xFFF, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE + S12_SR_SIZE + S16_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S20_SR_SIZE-1, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL ,~pinNum,0x000B, 0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ ,~pinNum,(20-1), 0);
            
            // Enable serial LSB 1st mode of operation
            tr_write_int(REGCNL ,~pinNum,0x03BA, 0);
         }
         
         // Pattern Burst!
//          safeBurst(ExecPatt, load, "S20lsb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable11, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Cycle Count ");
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
         // read the global fail, channel fails, and channel fail counters
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test. Global Fail ");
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
                  DLog.HaltOnError("Drive/Compare - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  // For
         
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S20_SR_SIZE ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s20CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA, ~pinNum, 0); 
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < S20_SR_SIZE; j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               capturedData = tr_sp->hwp_to_hw ? s20CapData[j] : patRegS20LsbData[j%40];
               capturedData16 = capturedData;
               sentData = patRegS20LsbData[j%40];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      }  //Serial_20_LSBF
      
      ///*20-bit Serial MSB */ 
      if (Serial_20_MSBF_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // 20 bit serial Most Significant Bit First (MSBF):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Reg Send, Reg CAPTURE S20Bit MSBF Test\n");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            // Program Patgen control register for capture logic
            tr_write_int(PMDG, ~0, 0x2300, 0);
            tr_write_int(PMDP, ~pinNum, 0x5F4 | (0x180000 | ((pinNum%4)<< 16)), 0);
            
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Clear the Capture memory 
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < 0x1000 ; mem_addr=mem_addr+1)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               tr_write_int(CAPDATA, ~pinNum, 0xBEEF, 0); 
            }
            
            ///////////////////////////////////////////////////////////////////
            // Set up Capture Memory Controller
            ///////////////////////////////////////////////////////////////////
            // Set starting address for capture
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            
            // Set length of capture data (total)
            tr_write_int(CAPSTOPVEC, ~pinNum, S20_SR_SIZE-1, 0);
            
            // Set data element size
            tr_write_int(CAPDATSIZ, ~pinNum, (20-1), 0);
            
            // Enable serial input channel[0]
            tr_write_int(CAPSERSEL, ~pinNum, 0x1, 0);
            
            // Enable parallel mode of operation (DVM)
            //tr_write_int(CAPCNL, ~pinNum, 0x03AE);
            // Enable serial mode of operation (SVM)
            tr_write_int(CAPCNL, ~pinNum, 0x03AA, 0);
            
            ///////////////////////////////////////////////////////////////////
            // Set up Send Controller
            ///////////////////////////////////////////////////////////////////
            //Reset R/C FPGA
            tr_write_int(REGMEMRST, ~pinNum, 0xFFF, 0);
            
            // Set starting address of data array to send
            tr_write_int(REGNEXTADD, ~pinNum, (P_SR_SIZE + S8_SR_SIZE + S12_SR_SIZE + S16_SR_SIZE + S20_SR_SIZE), 0);
            
            // Set size/length of array in memory
            tr_write_int(REGNEXTVEC, ~pinNum, S20_SR_SIZE, 0);
            
            // Trigger and start the serial register send data and wait for "next" micro-code
            tr_write_int(REGTRGCNL, ~pinNum, 0x000B, 0);
            
            // Trigger and start the serial register send data and wait for "start" micro-code
            //tr_write_int(REGTRGCNL ,~pinNum,0x000A);
            
            // Enable serial data
            tr_write_int(REGSERSEL, ~pinNum, 0x55555555, 0);
            
            // Set number of bits in data element
            tr_write_int(REGDATSIZ, ~pinNum, (20-1), 0);
            
            // Enable serial MSB 1st mode of operation
            tr_write_int(REGCNL, ~pinNum, 0x03AA, 0);
         }
         
         // Pattern Burst!
//          safeBurst(ExecPatt, load, "S20msb_start", timeout);
         safeBurst(ExecPatt, load, SeqTable12, timeout);
      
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
         // read the global fail, channel fails, and channel fail counters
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
                  DLog.HaltOnError("Drive/Compare: No Fails Test #2 - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare: No Fails Test #2 - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }  // For
         
         
         ///////////////////////////////////////////////////////////////////////////
         // Read and compare capture memory data
         ///////////////////////////////////////////////////////////////////////////
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            // Read data from capture memory
            tr_write_int(CAPADDR, ~pinNum, 0x0, 0);
            for (mem_addr = 0; mem_addr < S20_SR_SIZE ; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               s20CapData[mem_addr] = tr_read_int (TPA_0, CAPDATA, ~pinNum, 0); 
            }
            
            // Compare sent data from CPM data array to capture memory data array
            error_count=0;
            for (j = 0; j < (S20_SR_SIZE); j++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

               capturedData = tr_sp->hwp_to_hw ? s20CapData[j] : patRegS20MsbData[j%40];
               capturedData16 = capturedData;
               sentData = patRegS20MsbData[j%40];
               sprintf(msgBuff,"        Capture Memory read from 0x%.8X Read= 0x%.4X, Expected= 0x%.4X",j, capturedData16, sentData);
               if (!DLog.Equal(pinNum, capturedData16, sentData, msgBuff))
               {
                  DLog.HaltOnError("Capture Memory read - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
                  error_count++;
               }
               else
               {
                  DLog.HaltOnTest("Capture Memory read - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }

               // per pin - exit loop if too many errors
               if (error_count>max_errors) break;
            }  // read memory loop
         }  // pin loop
         DLog.setTestIDIncrement(1);
      } // Serial_20_MSBF
      
     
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
} // RegCaptureTest::Execute */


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

void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}


//------------------------------------------------------------------------------
void RegCaptureTest::MakeReady( EVt_MethodStages  )
{
} // RegCaptureTest::MakeReady */

//------------------------------------------------------------------------------
void RegCaptureTest::StartUp( void )
{
} // RegCaptureTest::StartUp */

//------------------------------------------------------------------------------
boolean RegCaptureTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RegCaptureTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RegCaptureTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RegCaptureTest::RTParamCheck */

//------------------------------------------------------------------------------
void RegCaptureTest::Reset( void )
{
} // RegCaptureTest::Reset */

//------------------------------------------------------------------------------
void RegCaptureTest::Release( void )
{
} // RegCaptureTest::Release */

//------------------------------------------------------------------------------
void RegCaptureTest::Help( void )
{
} // RegCaptureTest::Help */

//------------------------------------------------------------------------------
void RegCaptureTest::ProgramLoad( void )
{
} // RegCaptureTest::ProgramLoad */

//------------------------------------------------------------------------------
void RegCaptureTest::ProgramUnLoad( void )
{
} // RegCaptureTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void RegCaptureTest::ProcessStart( void )
{
} // RegCaptureTest::ProcessStart */

//------------------------------------------------------------------------------
void RegCaptureTest::ProcessEnd( void )
{
} // RegCaptureTest::ProcessEnd */

//------------------------------------------------------------------------------
void RegCaptureTest::ResetRecover( void )
{
} // RegCaptureTest::ResetRecover */

//------------------------------------------------------------------------------
const char* RegCaptureTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RegCaptureTest::CompileDate */

