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
// Module:  MatchTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060210  htc  Rev. 1.0  Created from PecFx_MatchTest.cpp
//          060213 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060309 -mpb- Rev. 1.2  SPR 105949 - Added StopOnCount to make test faster.
//          060314 -mpb- Rev. 1.3  SPR 105949 - Changed RZ format to NRZ.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//          110517 -mpb- Rev. 2.1  SPR 135178 - Fixed issues with segment isolation test.
//                                              It was not running at all and it had issues
//                                              with PEC-HD cards.
//
////////////////////////////////////////////////////////////////////////////////////

#include "MatchTest.hxx"
#include "MatchTest.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>

#define NUM_SEGMENTS_TO_USE 8
#define SEGEN_WP 0x10000
#define XSEGF_WP 0x10000

#include "fxdig_check_wrappers.h"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup
#include "include/dev/UTLWaveformSupport.h"
#include "include/user/UnisonInclude.h"

#include "TesterApi.h"

using namespace LTXC;
using namespace DCVAPI;

//#define DEBUG_PRINT 1

// Local Utilities

enum SEG_XTALK		// levels DAC mode
{
   SEG_XTALK_ALL,		
   SEG_XTALK_SELF,		
   SEG_XTALK_NUM
};

struct FCmask
{
   int      pecnumber;
   uint32_t fcmaska;
};
struct FCmask  fcmaska[] ={{0, 0xfffffffe},{1, 0xfffffffd},{2, 0xfffffffb},{3, 0xfffffff7},
                           {4, 0xffffffef},{5, 0xffffffdf},{6, 0xffffffbf},{7, 0xffffff7f},
                           {8, 0xfffffeff},{9, 0xfffffdff},{10,0xfffffbff},{11,0xfffff7ff},
                           {12,0xffffefff},{13,0xffffdfff},{14,0xffffbfff},{15,0xffff7fff},
                           {16,0xfffeffff},{17,0xfffdffff},{18,0xfffbffff},{19,0xfff7ffff},
                           {20,0xffefffff},{21,0xffdfffff},{22,0xffbfffff},{23,0xff7fffff},
                           {24,0xfeffffff},{25,0xfdffffff},{26,0xfbffffff},{27,0xf7ffffff},
                           {28,0xefffffff},{29,0xdfffffff},{30,0xbfffffff},{31,0x7fffffff},
                           {32,0xfffffffe},{33,0xfffffffd},{34,0xfffffffb},{35,0xfffffff7},// These are
                           {36,0xffffffef},{37,0xffffffdf},{37,0xffffffbf},{39,0xffffff7f},// for the
                           {40,0xfffffeff},{41,0xfffffdff},{42,0xfffffbff},{43,0xfffff7ff},// upper 512
                           {44,0xffffefff},{45,0xffffdfff},{46,0xffffbfff},{47,0xffff7fff},// of HD
                           {48,0xfffeffff},{49,0xfffdffff},{50,0xfffbffff},{51,0xfff7ffff},//
                           {52,0xffefffff},{53,0xffdfffff},{54,0xffbfffff},{55,0xff7fffff},//
                           {56,0xfeffffff},{57,0xfdffffff},{57,0xfbffffff},{59,0xf7ffffff},//
                           {60,0xefffffff},{61,0xdfffffff},{62,0xbfffffff},{63,0x7fffffff} //
                           };

//---------------------------------------------//
static void assignSegments(const int firstCard,DiagPinInfo& pinInfo, int bd);
static void checkResults(DiagPinInfo& pinInfo, int bd, int &NumTests, int &NumFails,
                         const int expected_fail_pec = -1,
                         const int firstCard = 0,
                         const bool chck_slice_only = false);
static void setSegXtalk (const SEG_XTALK xtalk,DiagPinInfo& pinInfo, int bd);
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout);
static void unmaskAllTestedPins(DiagPinInfo& pinInfo, int bd);
static void unmaskPins(int pin);
//---------------------------------------------//
namespace
{
   char PatternFile_arg[2][128] = {"'PatMatchTest.pat'", "'PatMatchTest_HD.pat'"};
   char TimingFile_arg[2][128] = {"''", "''"};
   char SequenceTable_arg[2][128] = {"'LoopFail'", "'LoopFail'"};
   char SequenceTable_1_arg[2][128] = {"'FlagClear'", "'FlagClear'"};
   char SequenceTable_2_arg[2][128] = {"'LoopTrueMixed'", "'LoopTrueMixed'" };
   char SequenceTable_3_arg[2][128] = {"'PipelineFail'", "'PipelineFail'" };
   char SequenceTable_4_arg[2][128] = {"'LoopFailMixed'", "'LoopFailMixed'" };
   char SequenceTable_5_arg[2][128] = {"'LoopFailMixed'", "'LoopFailMixed'" };

   dcv_Boardtype BoardType_arg[2] = {dcv_PEC16, dcv_PECFX2 };
   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};

   boolean Fail_Check_arg[2] = {FALSE, FALSE};
   boolean Fail_Clear_arg[2] = {FALSE, FALSE};
   boolean Pass_After_Fail_arg[2] = {FALSE, FALSE};
   boolean Fail_Pipeline_145_arg[2] = {FALSE, FALSE};
   boolean Loop_Fail_Mixed_arg[2] = {FALSE, FALSE};
   boolean Segment_Isolation_arg[2] = {FALSE, FALSE};

    //boolean Global_Fail_arg[2] = {FALSE, FALSE};
    //boolean Cycle_Count_arg[2] = {FALSE, FALSE};
    boolean NoMarkerCal_arg[2] = {TRUE, TRUE};
    dcv_Clksel RefClock_arg[2] = {Clk0, Clk0};
    int GenericInt_arg[2] = {0, 0}; //???

    int boardType = -1;
    const char *subTstTitle[] = {"PEC16_CheckMatch", "PECHD_CheckMatch"};
};
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

tm_rslt MatchTest::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

   StiTesterApi* tester;
   int                                NumberOfTests_arg[2] = {0, 0};  //  = ( int* )NumberOfTests.GetArray();
   int                                NumberOfFails_arg[2] = {0, 0};  //  = ( int* )NumberOfFails.GetArray();
   int                                number_of_columns    = 2;       //TestEnable.GetNumOfElements();
   int column = 0;
   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   char    title[256];
   int	   pec_slot = 0;
   int	   i;
   int	   Head = 0;
   int	   timeout = 0;
   boolean CLOSE = TRUE/*, OPEN  = FALSE*/;
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;
   NewString     PatFile;
   NewString     TmgFile;
   NewString     SeqTbleName;
   NewString     SeqTbleName1;
   NewString     SeqTbleName2;
   NewString     SeqTbleName3;
   NewString     SeqTbleName4;
   NewString     SeqTbleName5;
   sprintf(title,"digital_ck:CheckMatch");
   DLog.SetFormat(HexFormat);
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (boardType == dcv_PEC16) ? 0 : 1;
   //for (column = 0; column < number_of_columns; column++)
   {

      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column], SeqTbleName1);
      removeQuotes(SequenceTable_2_arg[column], SeqTbleName2);
      removeQuotes(SequenceTable_3_arg[column], SeqTbleName3);
      removeQuotes(SequenceTable_4_arg[column], SeqTbleName4);
      removeQuotes(SequenceTable_5_arg[column], SeqTbleName5);
 
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////

   DLog.DispSubTitle(subTstTitle[column]);
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   
   timeout = GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column];
   int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));

#ifdef DEBUG_PRINT
   printf("pinInfo entries = %d\n", entries);
   printf("boardType = %d\n", boardType);  //BoardType_arg[column]);
   for (int tmpPin = 0; tmpPin < pinInfo.endPin(); tmpPin++)
   {
       printf("%d is ", tmpPin);
       if (IsAvailable(pinInfo, tmpPin, boardType))
	   printf("AVAILABLE");
       else
	   printf("---------");
       printf("\n");
   }
#endif

   tr_write_int(SEGEN, ~0, 0xffffffff, 0);

   loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Test PatMatch Test 
   /////////////////////////////////////////////////////////////////////////////////////////////
   
   tr_write_int(TSSMODE, ~0, 0x80, 0);  //Reset mask all fails bit.

   // Initial the Digital System with clocks, edge delays and formats
   dclPpmuLevelInit(PinUT);

   // Enable all channel failures
   unmaskAllTestedPins(pinInfo, BdEnumToBd(BoardType_arg[column]));        
   firstFail(MSD_FIRST_FAIL_CONTINUE);	//Equivilant to w TSSMODE 0x300
   disconnectRelays();
   EVt_delay(0.002, "Delay added", __FILE__, __LINE__);    //   WaitmSec(2);
  
   for (i = 0; i < pinInfo.endPin(); i++)
   {
	  if (!IsAvailable(pinInfo, i, BoardType_arg[column])) continue;

      EV_Pgid ch_pin = TCH(i);
      
      if ((i % PINS_PER_PE) == 0)
      { //Compare channel
         setPinState(ch_pin, MSD_ZERO);
         setPinRelay(ch_pin, FX1_BUS, CLOSE, -1);
         setPinRelay(ch_pin, FX1_MEAS, CLOSE, -1);
         setPinRelay(ch_pin, FX1_PE, CLOSE, -1);
         EVt_delay(0.005, "Delay added", __FILE__, __LINE__);    //   WaitmSec(5);
         
      }
      else if ((i % PINS_PER_PE) == 1)
      {//Drive	
         setPinRelay(ch_pin, FX1_BUS, CLOSE, -1);
         setPinRelay(ch_pin, FX1_MEAS, CLOSE, -1);
         setPinRelay(ch_pin, FX1_PE, CLOSE, -1);
         EVt_delay(0.005, "Delay added", __FILE__, __LINE__);    //   WaitmSec(5);
         
      }

      // Initialize all channels DCL Levels
      write_float(PECVH,  ch_pin, 0.9, 0);  //1.1
      write_float(PECVL,  ch_pin, 0.5, 0);  //0.8
      write_float(PEDVH,  ch_pin, 2.8, 0);
      write_float(PEDVL,  ch_pin, 0.0, 0);
      write_float(PEVREF, ch_pin, 0.9, 0);
   }

   tr_write_int(CPATM1, ~0, 0xA, 0);   //Set StopOnCount mode
   tr_write_int(CPASOC, ~0, 1000, 0);  //Set stop count

   if (Fail_Check_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Check for fail\n");

      safeBurst(ExecPatt, load, SeqTbleName, timeout);

      checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column]);

      DLog.setTestIDIncrement(1);
   }

   if (Fail_Clear_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Check for FAIL clear\n");

      safeBurst(ExecPatt, load, SeqTbleName1, timeout);

      checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column]);

      DLog.setTestIDIncrement(1);
   }
   
   if (Pass_After_Fail_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Check for pass after fail\n");

      safeBurst(ExecPatt, load, SeqTbleName2, timeout);

      checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column]);

      DLog.setTestIDIncrement(1);
   }

   if (Fail_Pipeline_145_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Check fail at pipeline 145\n");

      safeBurst(ExecPatt, load, SeqTbleName3, timeout);

      checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column]);

      DLog.setTestIDIncrement(1);
   }

   if (Loop_Fail_Mixed_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       LoopFailMixed\n");

      safeBurst(ExecPatt, load, SeqTbleName4, timeout);

      checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column]);

      DLog.setTestIDIncrement(1);
   }

/////////////////////////////////////////////////////
// Segment Isolation Test
/////////////////////////////////////////////////////

   // Mask global fails on all pins
   tr_write_int(FCMASKA, ~0, 0xffffffff, 0);

   if (Segment_Isolation_arg[column])
   {
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Check for segment isolation and fail receiving\n");
      int pec_number = 0;
      pec_slot = 0;
      int no_pec = 0;
      int first_card_in_slice = 0;

      //
      //Outer loop - iterate over all pins.
      //
      for (i = 0; i < pinInfo.endPin(); i++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         if ((i % PINS_PER_PE) != 0) continue;

         if (!IsAvailable(pinInfo, i, BoardType_arg[column]))
         {
            pec_number++;
            continue;
         }

         //SPR 135178 - Don't test pins above 511.  It's all
         //internal to the PATGEN at this point and we're already
         //checking the segment isolation/connection with the lower
         //512 pins.
         if (i > 511)
            continue;

         pec_slot = PinToTestHeadSlot(i);

         tester->DLogTestMessage(0, "    Test cables for PecFx in slot %d ...", pec_slot); //will print only when Dataviewer is On

	 //Assign cards to segments
	 assignSegments(pec_number, pinInfo, BdEnumToBd(BoardType_arg[column]));
	 first_card_in_slice = pec_number;

         //Make each segment listen to itself only
         setSegXtalk(SEG_XTALK_SELF, pinInfo, BdEnumToBd(BoardType_arg[column]));

         const int32 fcmaskALL = 0xFFFFFFFF;
         // Mask global fails on all pins
         tr_write_int(FCMASKA, ~0, fcmaskALL, 0);

         int32 fcmskVal = fcmaskALL;  //Start with everyone masked

	 //
	 //Inner loop
         //Enable fails everywhere exept at selected pincard
         //Also mask out invalid / uninstalled cards
	 //
         no_pec = 0;
         for (int32 pinNum = 0; pinNum < pinInfo.endPin(); pinNum++)
         {
            EV_Pgid ch_pin = TCH(pinNum);
            int32 tChan = ch_pin.GetTCNum();
            int32 brdNum = tChan / PINS_PER_PE;
            int32 fcmskBit;

            //SPR 135178 - don't count pins above 511 as another board.
            //This also prevents wrongly enabling the board for fails
            //via FCMASKA
            if (tChan > 511)
               continue;

            fcmskBit = 1 << brdNum;

            if (!IsAvailable(pinInfo, pinNum, BoardType_arg[column])) continue;

            if ((pinNum % PINS_PER_PE) == 0) no_pec++;

            if ((pinNum > ((PINS_PER_PE * (pec_number + 1)) - 1)) || (pinNum < (PINS_PER_PE * pec_number)))
            {
               unmaskPins(pinNum);

               //SPR 135178
               //If the FCMASKA bit isn't already clear, clear it to
               //enable fails on this board
               if ((fcmskVal & fcmskBit) != 0)
	       {
#ifdef DEBUG_PRINT
               printf("unmasking pins - pin group instance %d, tester channel %d, brd num %d\n", pinNum, tChan, brdNum);
#endif
                  fcmskVal -= fcmskBit;
	       }
            }
         }  //inner pin loop

         //SPR 135178
         //Write FCMASKA to correct value to mask ONLY card
         //being tested.  The local implemntation of unmaskPins
         //does NOT do this correctly.
#ifdef DEBUG_PRINT
	 printf("writing FCMASKA to 0x%X\n", fcmskVal);
#endif
	 tr_write_int(FCMASKA, ~0, fcmskVal, 0);

         tr_write_int(SEGEN, ~0, 0xffffffff, 0);

	 //
	 //Segment isolation check
	 //
         tester->DLogTestMessage(0, "        Check for segment isolation...");

         safeBurst(ExecPatt, load, SeqTbleName5, timeout);

         checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]),
		      NumberOfTests_arg[column], NumberOfFails_arg[column],
		      pec_number,
		      first_card_in_slice,
		      true);

	 //
         //Make each segment listen to all segments
	 //
         if (no_pec >= 2)  //Need at least two pec to check
         {
            setSegXtalk(SEG_XTALK_ALL, pinInfo, BdEnumToBd(BoardType_arg[column]));
            
            tester->DLogTestMessage(0, "        Check for getting fails");

            safeBurst(ExecPatt, load, SeqTbleName5, timeout);

            checkResults(pinInfo, BdEnumToBd(BoardType_arg[column]),
			 NumberOfTests_arg[column], NumberOfFails_arg[column],
			 -1,
			 first_card_in_slice,
			 true);
         }
         else
         {
	     tester->DLogTestMessage(0, "        Check for getting fails");
	     printf("Note: Need minimum two pincards to check for cross segment fail receiving - Skip.\n");
         }

         pec_number++;
      }

      tr_write_int(SEGEN, ~0, 0xffffffff, 0);
      unmaskAllTestedPins(pinInfo, BdEnumToBd(BoardType_arg[column]));        
      write_int(FAPFM, PinUT, 0xFFFFFFFF, __FILE__, __LINE__);

      /////////////////////////////////////////////////////////
      // Clean up
      forceIdle();
      disconnectRelays();
      DLog.setTestIDIncrement(1);

   }  //Segment_Isolation

   /////////////////////////////////////////////////////////////////////////////////
   // Clean up and pattern unload
   /////////////////////////////////////////////////////////////////////////////////
   tr_write_int(CPATM1, ~0, 0x8, 0);  //Reset StopOnCount mode
   tr_write_int(CPASOC, ~0, 0, 0);    //Reset stop count

   /////////////////////////////////////////////////////////////////////////////////
   // DLOG Final Test results
   /////////////////////////////////////////////////////////////////////////////////
   TotalTests += NumberOfTests_arg[column];
   TotalFails += NumberOfFails_arg[column];
   }

   return((tm_rslt)FALSE);
}  // MatchTest::Execute

void MatchTest::setupTask(evc_Pgid testPins)
{
    PinUT = testPins;
}
void MsdMatchChk::TaskSetup(const utl_IPinML&)
{
    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("Fail_Check", tmpBool))
    { Fail_Check_arg[0] = Fail_Check_arg[1] = tmpBool; }
    else
    { Fail_Check_arg[0] = Fail_Check_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("Fail_Clear", tmpBool))
    { Fail_Clear_arg[0] = Fail_Clear_arg[1] = tmpBool; }
    else
    { Fail_Clear_arg[0] = Fail_Clear_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("Pass_After_Fail", tmpBool))
    { Pass_After_Fail_arg[0] = Pass_After_Fail_arg[1] = tmpBool; }
    else
    { Pass_After_Fail_arg[0] = Pass_After_Fail_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("Fail_Pipeline_145", tmpBool))
    { Fail_Pipeline_145_arg[0] = Fail_Pipeline_145_arg[1] = tmpBool; }
    else
    { Fail_Pipeline_145_arg[0] = Fail_Pipeline_145_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("Loop_Fail_Mixed", tmpBool))
    { Loop_Fail_Mixed_arg[0] = Loop_Fail_Mixed_arg[1] = tmpBool; }
    else
    { Loop_Fail_Mixed_arg[0] = Loop_Fail_Mixed_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("Segment_Isolation", tmpBool))
    { Segment_Isolation_arg[0] = Segment_Isolation_arg[1] = tmpBool; }
    else
    { Segment_Isolation_arg[0] = Segment_Isolation_arg[1] = false; }
};

void MsdMatchChk::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<MatchTest> inst(new MatchTest);

   inst->setupTask(iPins.GetPgid());
   inst->Reset();
}
//////////////////////////////////////
// Local functions                  //
//////////////////////////////////////

static void assignSegments(const int firstCard, DiagPinInfo& pinInfo, int bd)
{
   //For every 7 PECS starting with 'firstCard' do the segment assignment of 0 - 6
   //All others get segment #7
   //Assign card a segment 
   int pinNum = 0;
   int cardNum = 0;
   int segNum = 0;
   int wrval = 0;
   int entries = Entries(pinInfo, bd);
   tr_write_int(SEGEN, ~0, 0xffffffff, 0);
   for (pinNum = 0; pinNum < pinInfo.endPin(); pinNum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if ((pinNum % PINS_PER_PE) != 0) continue;  //Look only at the first pin on each card

      if (((cardNum >= firstCard) && (cardNum < ((firstCard + NUM_SEGMENTS_TO_USE) - 1))) && (IsAvailable(pinInfo, pinNum, bd)))
      {
#ifdef DEBUG_PRINT
	  printf("assignSegments : pin %d = segment %d\n", pinNum, segNum);
#endif
	  wrval = segNum | 0x10;
	  segNum++;
      }
      else if (IsAvailable(pinInfo, pinNum, dcv_PEC16) || IsAvailable(pinInfo, pinNum, dcv_PECFX2))
      {
#ifdef DEBUG_PRINT
	  printf("assignSegments : pin %d = segment 7\n", pinNum);
#endif
	  wrval = ( NUM_SEGMENTS_TO_USE - 1) | 0x10;
      }

      //Don't overwrite upper cards SEGID if we're starting
      //from the lower half
      if ((firstCard < 32) && (pinNum > 511))
         return;

      if (IsAvailable(pinInfo, pinNum, dcv_PEC16) || IsAvailable(pinInfo, pinNum, dcv_PECFX2))
	   tr_write_int(SEGID, ~pinNum, wrval, 0);

      cardNum++;
   }
}  //assignSegments


static void setSegXtalk(const SEG_XTALK xtalk, DiagPinInfo& pinInfo, int bd)
{
   int pinNum = 0/*, boardNum = 0*/;
   int segNum = 0;
   int segMask = 0;
   int numEntries = Entries(pinInfo, bd);

#ifdef DEBUG_PRINT
   printf("setSegXtalk : pinInfo entries = %d, xtalk type = ", numEntries);
   if (xtalk == SEG_XTALK_SELF)
   { printf("SEG_XTALK_SELF\n"); }
   else if (xtalk == SEG_XTALK_ALL)
   { printf("SEG_XTALK_ALL\n"); }
#endif

   for (int i = 0; i < numEntries; i++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      pinNum = pinAvailable(pinInfo, i, bd);
      //boardNum = pinNum / PINS_PER_PE;
#ifdef DEBUG_PRINT
      printf ("setSegXtalk : pinNum = %d, boardNum = %d\n", pinNum, boardNum);
#endif

      if ((pinNum % PINS_PER_PE) != 0) continue;  //need to do setup once per PEC

      switch(xtalk)
      {
         case SEG_XTALK_ALL:
         segMask = 0xFF;
         break;
         case SEG_XTALK_SELF:
	     segMask = 1 << segNum;
         break;
         default:
         segMask = 0x0;
         break;
      };

#ifdef DEBUG_PRINT
      printf ("setSegXtalk : pinNum = %d, xtalk = %d, bd = %d, segMask = 0x%X\n", pinNum, xtalk, bd, segMask);
#endif
      if (segNum < (NUM_SEGMENTS_TO_USE - 1))
      {
#ifdef DEBUG_PRINT
	  printf ("setSegXtalk : segNum = 0x%X, writing SEGEN to 0x%X\n", segNum, 1 << segNum);
#endif
         //Assign card a segment 
         tr_write_int(SEGEN, ~0, (1 << segNum) | SEGEN_WP, 0);
         tr_write_int(XSEGF, ~0, segMask | XSEGF_WP, 0);

         segNum++;
      }
   }

   //Program segment 7 to listen to all segments
   tr_write_int(SEGEN, ~0, (1 << (NUM_SEGMENTS_TO_USE - 1)) | SEGEN_WP, 0);
   tr_write_int(XSEGF, ~0, 0xFF | XSEGF_WP, 0);

   tr_write_int(SEGEN, ~0, 0xffff | SEGEN_WP, 0);
}  //setSegXtalk


static void checkResults(DiagPinInfo& pinInfo, int bd,
			 int &NumTests, int &NumFails,
			 const int expected_fail_pec,
			 const int firstCard,
			 const bool chck_slice_only)
{
   const int PASS_VALUE = 100;
   const int FAIL_VALUE = 1;
   //boolean testFailed = FALSE;
   int32 cycle_count;
   char buff[110];
   int pec_slot = 0;
   int pinNum = 0;
   int32 reg_value;
   int pec_number = 0;
   int expected_value = PASS_VALUE;
  
   int slice_cntr = 0;

#ifdef DEBUG_PRINT
   printf ("checkResults expected_fail_pec = %d, firstCard = %d\n", expected_fail_pec, firstCard);   
#endif

   for (pinNum = 0; pinNum < pinInfo.endPin(); pinNum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pinNum % PINS_PER_PE != 0) continue;

      if (!(pinInfo.isAvailable(pinNum)))
      {
         if (pec_number >= firstCard)
            slice_cntr++;         
         pec_number++;
         continue;
      }

      //If this is the wrong card type, increment pec_number and
      //continue to next.
      if (!IsAvailable(pinInfo, pinNum, bd))
      {
         pec_number++;
         continue;
      }

      if (((pinNum % PINS_PER_PE) == 0) && (pec_number >= firstCard))
      {
         pec_slot = PinToTestHeadSlot(pinNum);
         
         if (chck_slice_only && ((slice_cntr >= (NUM_SEGMENTS_TO_USE - 1)) || (pec_number < firstCard)) && (expected_fail_pec > 0))
         {
            TR_DEBUG2(TIMING_CAL, BIT_30, FALSE, "        PecFx in SLOT %d is out of the %d segment slice - skipping", pec_slot, NUM_SEGMENTS_TO_USE - 1);
         }
         else
         {

            if ((pinNum > 511) && (expected_fail_pec < 32))
            {
               //If were above 511 then don't test as the fail connection
               //has already been tested on the lower pin.
               if (((pinNum - 512) / PINS_PER_PE) == expected_fail_pec)
                  expected_value = FAIL_VALUE;
               else
                  expected_value = PASS_VALUE;
            }
            else if (pec_number == expected_fail_pec)
               expected_value = FAIL_VALUE;
            else
               expected_value = PASS_VALUE;

            reg_value = tr_sp->hwp_to_hw ? tr_read_int(TPA_0,_IGCNT116, ~pinNum, 0): expected_value;
            cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pinNum, 0);

            sprintf (buff, "        PecFx in SLOT %d, cycle count = %d", pec_slot, cycle_count);
            
            if (!DLog.Equal(pinNum, reg_value, expected_value, buff))
            {
               DLog.HaltOnError("Loop counter - Halt On Error!");
               NumTests++;
               NumFails++;
            }
            else
            {
               DLog.HaltOnTest("Loop counter - Halt On Test!");
               NumTests++;
            }
         }
         
         if (pec_number >= firstCard)
            slice_cntr++;         

      }
      pec_number++;
   }
}  //checkResults


//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

static int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, Bdtype);

   return loaded ;
}
static void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout)
{
  
   load.setSequence(labelName);
   ExecPatt.start(timeout);
} // burstHere

static void unmaskAllTestedPins(DiagPinInfo& pinInfo, int bd)
{
   int i, pin;  
   int32 localfcmaska = 0; 
   int entries = Entries(pinInfo, bd);
 
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
   write_int(FAPFM, getValidPins(pinInfo, bd), 0xAAAAAAAA,0);

    for ( i = 0; i < entries; i++ )
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE)  continue;
       
       pin = pinAvailable(pinInfo, i, bd);    
       if (pin%PINS_PER_PE != 0) continue;          

       localfcmaska = localfcmaska | ~fcmaska[pin/PINS_PER_PE].fcmaska;
       
    }
    tr_write_int(FCMASKA, ~0, ~localfcmaska, 0);  
}

static void unmaskPins(int pin)
{
   int chn = (pin/PINS_PER_PE)*PINS_PER_PE;

#ifdef DEBUG_PRINT
   printf("unmaskPins : writing FAPFM to 0x%X\n", 1 << ((pin % PINS_PER_PE) * 2) + 1);
#endif
   tr_write_int(FAPFM, ~chn, (1 << ((pin % PINS_PER_PE) * 2) + 1), 0);
}


//------------------------------------------------------------------------------
void MatchTest::MakeReady( EVt_MethodStages  )
{
} // MatchTest::MakeReady */

//------------------------------------------------------------------------------
void MatchTest::StartUp( void )
{
} // MatchTest::StartUp */

//------------------------------------------------------------------------------
boolean MatchTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // MatchTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue MatchTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // MatchTest::RTParamCheck */

//------------------------------------------------------------------------------
void MatchTest::Reset( void )
{
} // MatchTest::Reset */

//------------------------------------------------------------------------------
void MatchTest::Release( void )
{
} // MatchTest::Release */

//------------------------------------------------------------------------------
void MatchTest::Help( void )
{
} // MatchTest::Help */

//------------------------------------------------------------------------------
void MatchTest::ProgramLoad( void )
{
} // MatchTest::ProgramLoad */

//------------------------------------------------------------------------------
void MatchTest::ProgramUnLoad( void )
{
} // MatchTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void MatchTest::ProcessStart( void )
{
} // MatchTest::ProcessStart */

//------------------------------------------------------------------------------
void MatchTest::ProcessEnd( void )
{
} // MatchTest::ProcessEnd */

//------------------------------------------------------------------------------
void MatchTest::ResetRecover( void )
{
} // MatchTest::ResetRecover */

//------------------------------------------------------------------------------
const char* MatchTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // MatchTest::CompileDate */
