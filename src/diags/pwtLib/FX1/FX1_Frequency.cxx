//****************************************************************************************************
//
// Copyright (C) LTX 2007 - ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: FX1_Frequency.cxx
// Created: August 22, 2007
// Description:  This module contains the frequency tests
//
//****************************************************************************************************

// NOTE: The following fields of Vx4Diagnostics Test Method are used as indicated:
//
//       1.)  GenericInt - contains the timeout value passed to the pattern execution object
//            Add delay (0x61a80) to GenericInt for 640ms test in Synchronous Counter tests
//       2.)  genericEnum - contains the Frequency Source Select settings
//       3.)  genericEnum1 - contains the GateTime settings
//       4.)  ExpectedCount contains the expected Frequency Count
//       5.)  ExecutionMode - should be either dcv_FreqCounter or dcv_AsyncFreqCounter for
//            these tests.  Any other value will echo an ERROR message in the dataviewer
//       6.)  StopCount and IFMode values moved to pattern file and are 2.5X ExpectedCount values
//            for SyncFreqCount and 1.5X ExpectedCount values for AsyncFreqCount
//       7.)  trigger on count and trigger on address values moved to the sequence table
//
//       Set Jump Address code has been incorporated into Pattern and Sequence Table entries
//



#include "diagFrequency.hxx"
#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"

static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);

void ExecuteFrequencyTest(Vx6DiagContext& ctx)
{
   Frequency freq(ctx);
   freq.ExecuteTest();
}

//---------------------------------------------------------------------------------------------------

void Frequency::ExecuteTest()
{
   int           pin;
   boolean       testpass = FALSE;
   //boolean       SeqLoaded = FALSE;
   DiagLoaders   Load;
   DiagNormalRun PatternStruct(PreExecMicroFlow, PostExecMicroFlow);
   int pinIncr = 4;
   int noPins  = Entries(pinInfo, BdEnumToBd(BdType));

   if ((GenericBoolean_3 == TRUE) && ((GenericInt_6 == 4) || (GenericInt_6 == 1)))
      pinIncr = GenericInt_6;
   initializeNormalRun(dlogModeEnum, PatternStruct);

   switch (genericEnum){
      case Channel_A:
      case Channel_B:
      case Channel_C:
      case Channel_D:
         if (!loadFile(Load, PatternFile, TimingFile, SequenceTableName, pinInfo, NoMarkerCal, clkselEnum, BdType))
            return;
         else
            /*SeqLoaded =*/ Load.setSequence(SequenceTableName);
         break;
      case MemClock:
      case RefClockA:
      case RefClockB:
      case NilGenericEnum:  break;
   }

   if (!CheckSourceGate())
      return;
   if (patternModeEnum == DVM)
   {
      tr_write_int(CBALL, ~0, 0x03, 0);
      tr_write_int(PMDG,  ~0, 0xC0, 0);
      tr_write_int(CBALL, ~0, 0x02, 0);
      tr_write_int(EXECMODE, ~0, 0x11, 0);
   }

   // loop thru all PATI's  // 4 patis per pecvx board
   for (int PinIndex = 0; PinIndex < noPins; PinIndex += pinIncr)
   {
      pin =  pinAvailable(pinInfo, PinIndex, BdEnumToBd(BdType));

      switch (TestExecMode)
      {
	 case dcv_FreqCounter:     { testpass = ExecSyncFreqCounter(PatternStruct, pin); break; }
	 case dcv_AsynFreqCounter: { testpass = ExecAsyncFreqCounter(PatternStruct, pin); break; }
	 default: { Criteria.printf("ERROR: Unsupported Test Execution Mode\n"); }
      } // end switch

      if (!testpass)
         NumberOfFails++;
      NumberOfTests++;
      if (tr_sp->reset_flag != EVs_RUN_MODE)
	 break;
   } // end for
   if (patternModeEnum ==  DVM)
   {
      tr_write_int(CBALL, ~0, 0x03, 0);
      tr_write_int(PMDG,  ~0, 0x80, 0);
      tr_write_int(CBALL, ~0, 0x02, 0);
      tr_write_int(EXECMODE, ~0, 0x10, 0);
   }
} // end Frequency::ExecuteTest()

//---------------------------------------------------------------------------------------------------

// Make all register initializations for FreqCounter tests (For REFCLK and MEMCLK inputs)
boolean Frequency::ExecSyncFreqCounter(DiagNormalRun& patStruct, int Pin)
{
   //boolean ExecStatus = TRUE;
   boolean FreqCounterStatus = TRUE;
   //double  delayvalue = 0;
   int     InputSel(0);
   int     GateTime;

   InitTest(Pin);
   switch (genericEnum){
      case Channel_A: InputSel = 0x60 | 0x10; break;
      case Channel_B: InputSel = 0x60 | 0x11; break;
      case Channel_C: InputSel = 0x60 | 0x12; break;
      case Channel_D: InputSel = 0x60 | 0x13; break;
      case NilGenericEnum: InputSel = 0x70 | (Pin & 3); break;
   }
  // Setup Freq Mode Register with External Trigger Enable, Source Select and GateTime
   tr_write_int(TSFREQM, ~Pin, InputSel | genericEnum1, 0);

   //delayvalue = GenericInt_1 < TR_NO_INT ? GenericInt_1 : 0.1;  //  -jnn- was 0.01 changed to ensure stability

   GateTime = (genericEnum1 == GateTime_Tsfreqg) ? GenericInt_2 :  0;
   tr_write_int(TSFREQG, ~Pin, GateTime & 0xffffff, 0);

   /*ExecStatus = tr_sp->hwp_to_hw ? RunPattern(patStruct) : TRUE;*/
   if (tr_sp->hwp_to_hw)
      RunPattern(patStruct);

   FreqCounterStatus = CheckFreqCounter(Pin);

   tr_write_int(TSFREQM, ~Pin, 0x40, 0);     // Disable TriggerOn Mode

   RestoreValues();

   return (FreqCounterStatus);
}


//---------------------------------------------------------------------------------------------------

// For Channel inputs
boolean Frequency::ExecAsyncFreqCounter(DiagNormalRun& patStruct, int Pin)
{
   boolean ExecStatus = TRUE;
   boolean FreqCounterStatus = TRUE;
   double  delayvalue = 0;
   int     InputSel(0);
   int     GateTime;

   InitTest(Pin);

   switch (genericEnum){
      case MemClock:  InputSel = 0x3000 | 0x14; break;
      case RefClockA:
      case RefClockB: InputSel = 0x3000 | 0x15; break;
      case NilGenericEnum: InputSel = 0x70 | (Pin & 3); break;
   }

   // Setup Freq Mode Register with Enable bit & External Trigger Enable, Source Select and GateTime
   tr_write_int(TSFREQM, ~Pin, InputSel | genericEnum1, 0);

   delayvalue = GenericInt_1 < TR_NO_INT ? GenericInt_1 : .01;

   GateTime = (genericEnum1 == GateTime_Tsfreqg) ? GenericInt_2 :  0;
   tr_write_int(TSFREQG, ~Pin, GateTime & 0xffffff, 0);

   if((genericEnum == RefClockB)||(genericEnum == RefClockA)||(genericEnum == MemClock))
      if (tr_sp->hwp_to_hw)
	 EVt_delay(delayvalue, NULL, __FILE__, __LINE__);

   tr_read_int(TPA_0, TSFREQM, ~Pin, NULL);

   FreqCounterStatus = CheckFreqCounter(Pin);

   RestoreValues();

   return (ExecStatus & FreqCounterStatus);
}


//---------------------------------------------------------------------------------------------------

boolean Frequency::CheckSourceGate()
{
   boolean successChannel = FALSE;
   boolean successGateTime = FALSE;


   // Check for valid Source Select option
   switch (genericEnum)
   {
   case NilGenericEnum:	/* defines select channel based off of pin */
   case Channel_A:
   case Channel_B:
   case Channel_C:
   case Channel_D:
   case MemClock:
   case RefClockA:
   case RefClockB: { successChannel = TRUE; break; }

      // On Error I do not currently load a default setting.  This may be asked for at a later time
   default: { Criteria.printf("\nERROR: Invalid Source Select setting"); }
   }

   // Check for valid GateTime option
   switch (genericEnum1)
   {
   case GateTime_DutGate:
   case GateTime_Tsfreqg:
   case GateTime_6_4us:
   case GateTime_64us:
   case GateTime_640us:
   case GateTime_6_4ms:
   case GateTime_64ms:
   case GateTime_640ms: { successGateTime = TRUE; break; }

      // On Error I do not currently load a default setting.  This may be asked for at a later time
   default: { Criteria.printf("\nERROR: Invalid Gatetime setting"); }
   }

   return (successGateTime & successChannel);
}

void Frequency::InitTest(int Pin)
{
   double  delayvalue = 0;

   allPinWrite();
   tr_write_int(TSFREQM, ~0, 0x80000, 0);   // Reset Frequency Counter
   tr_write_int(SETUP, ~0, 0x12000, 0);     // Must set DMO in Setup to open gate for Channel Inputs

   if (genericEnum == RefClockB)
   {
      tr_write_int(SEGID, ~0, 0x11, 0);       // Set all pins to Segment 1
      tr_write_int(CLKSEL, ~0, 0x11, 0);      // Set RefClk 1 (CLKSEL = 0x1) for all pins
   }

   allPinWriteOff();

   delayvalue = GenericInt_1 < TR_NO_INT ? GenericInt_1 : .01;

   if((genericEnum == RefClockB)||(genericEnum == RefClockA)||(genericEnum == MemClock))
      if (tr_sp->hwp_to_hw)
	 EVt_delay(delayvalue, NULL, __FILE__, __LINE__);
}

#define DUMMY_PATTERN_ADDR 8
void Frequency::RestoreValues()
{
   allPinWrite();
   tr_write_int(SETUP, ~0, 0x10000, 0);     // Restore DMO in Setup

   if (genericEnum == RefClockB)
   {
      tr_write_int(SEGID, ~0, 0x10, 0);       // Restore all pins to Segment 0
      tr_write_int(CLKSEL, ~0, 0x10, 0);      // Restore CLKSEL to RefClk 0 for all pins
   }
   allPinWriteOff();
}

boolean Frequency::RunPattern(DiagNormalRun& patStruct)
{
   int TimeOut = GenericInt < TR_NO_INT ? GenericInt : 0x3000;

   if (!patStruct.start(TimeOut))
   {
      Criteria.printf("Test Timed Out!\n");
      return FALSE;
   }
   return TRUE;
}


boolean Frequency::CheckFreqCounter(int Pin)
{
   int FreqCount;
   boolean TestStatus = FALSE;

   Criteria.set(DecimalFormat);
   Criteria.setTarget(ExpectedCount);
   int lolim = (GenericInt_4 == TR_NO_INT) ? 3 : GenericInt_4;
   int hilim = (GenericInt_5 == TR_NO_INT) ? 3 : GenericInt_5;
   Criteria.setBounds(ExpectedCount - lolim, ExpectedCount + hilim);

   FreqCount = !tr_sp->hwp_to_hw ? ExpectedCount : tr_read_int(TPA_0, TSFREQC, ~Pin, NULL);
   TestStatus = Criteria.between(Pin, FreqCount);

   if(!TestStatus)
   {
      BreakOnFail::create()->now("Halt On Error After Pattern Execution!");
   }

   return TestStatus;
}

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) {
   int32 Err;
   boolean  loaded = FALSE;
   int32 sequenceloadaddress = 0;
   //int32 stpcnt = 0;

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

  if (loaded && *Sequence)
   {
        loaded = load.setSequence(Sequence);
        sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);

        tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

        /*stpcnt    =*/ (((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ||
                     ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x20000000)) ?
                                                        (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
                    ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                        (tr_read_int(TPA_0, SQCN,   ~0, &Err)) :
                    1023;
   }

  return loaded ;
}
