//******************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Description: See Header file and notes below.
//
// Author:      Harrison Chu
// Module:      PeriodSwitch.cxx
// Created:     03/23/07
//
//******************************************************************************************


#include "PeriodSwitch.hxx"

enum {NoChannels = 4};

// Create diagnostic object and execute the test.
void ExecutePeriodSwitchTest(Vx6DiagContext& ctx)
{
   PeriodSwitch diag(ctx);
   diag.ExecuteTest();
} // end ExecuteMicroInstTest

void PeriodSwitch::ExecuteTest()
{//void PeriodSwitch::ExecuteTest()

   int pin = 0, i;
   DiagLoaders   load;
   DiagNormalRun patternRun(PreExecMicroFlow, PostExecMicroFlow);

   load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);

   initializeNormalRun(dlogModeEnum, patternRun);
   load.setSequence(SequenceTableName);

   for (i = 0; i < Entries(pinInfo, BdType); i++)
   {
      pin = pinAvailable(pinInfo, i, BdType);
      if (pin%NoChannels != 0) continue;
      tr_write_int(CBALL, ~0, 0x3, 0);
      // Reset Frequency Counter
      tr_write_int(TSFREQM, ~0, 0x80000, 0);
      // Must set DMO in Setup to open gate for Channel Inputs
      tr_write_int(SETUP, ~0, 0x12000, 0);
      tr_write_int(CBALL, ~0, 0x2, 0);

      // Setup Freq Mode Register with External Trigger Enable, Source Select and GateTime
      if((genericEnum == MemClock)||(genericEnum == RefClockA))
	 tr_write_int(TSFREQM, ~pin, 0x3000 | genericEnum | genericEnum1, 0);
      else
	 tr_write_int(TSFREQM, ~pin, 0x60 | genericEnum | genericEnum1, 0);

      // Wait 100ms
      EVt_delay( 0.1, NULL, __FILE__, __LINE__);

      if (patternRun.start(GenericInt))
	 CheckFreqCounter(ExpectedCount, pin, BdType);
      else
	 NumberOfFails++;

      //  Disable TriggerOn Mode
      tr_write_int(TSFREQM, ~pin, 0x2040, 0);
   }  //  for (pin = 0; pin < pinInfo.noEntries; pin += NoChannels)
}  //  void PeriodSwitch::ExecuteTest()

void PeriodSwitch::CheckFreqCounter(int expected, int pin, int /*pintype*/)
{//void PeriodSwitch::CheckFreqCounter()void PeriodSwitch::CheckFreqCounter()
   int v =0;
   char attr[100];

   Criteria.set(HexFormat);
   Criteria.setAttributeColumnTitle("TEST INFO");

   v = SimulateMode ? expected : tr_read_int(Head, TSFREQC, ~pin, 0) ;
   if( (v >= expected-3) && (v <= expected+3) )
      v = expected;
   if(genericEnum == MemClock)
      expected = 1000;
   if(genericEnum == RefClockA)
      expected = 250;
   sprintf(attr,"TSFREQC");
   if (!Criteria.equal(pin, attr, v, expected)) NumberOfFails++;
   NumberOfTests++;

}//void PeriodSwitch::CheckFreqCounter()


