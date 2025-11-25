//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: SequentialMatch.cxx
// Created: Sept 1, 2005
// Description:  This module contains the sequential match tests
//
//****************************************************************************************************


#include "SequentialMatch.hxx"

enum {NoChannels = 16};

void ExecuteSequentialMatchTest(Vx6DiagContext& ctx)
{
   SequentialMatch sequentialmatch(ctx);
   sequentialmatch.ExecuteTest();
}

void SequentialMatch::ExecuteTest()
{

DiagNormalRun patternRun(PreExecMicroFlow, PostExecMicroFlow);
DiagLoaders load;

   initializeNormalRun(dlogModeEnum,patternRun );
   load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);
   load.setSequence(SequenceTableName);


   // Set sequential match fails register as the fail input to the IGEN.
   tr_write_int(TSSMODE, ~0, 0x180000,   0);
   tr_write_int(CBALL,   ~0, 0x3,        0);
   tr_write_int(CBALL,   ~0, 0x2,        0);
   tr_write_int(TSSMODE, ~0, 0x300,      0);   // Set IgnoreFail ShutDown Only
   int pin;
   for (int i = 0; i < pinInfo.noEntries; i++)
   {
      if (!pinInfo.isAvailable(i)) continue;
      pin = pinInfo.availPins[i];
      tr_write_int(FAPFMSK, ~pin, 0, 0);
   }

   if (TestExecMode == dcv_SeqMatch)
      tr_write_int(TSSEQM, ~0, (SeqMatchMask << 16) | (SeqMatchCode & 0xFFFF), 0);
   if (patternRun.start(GenericInt))
      CheckAddressLog();
   else
      NumberOfFails++;

   // Set default fail input to the IGEN.
   tr_write_int(TSSMODE, ~0, 0x100000,   0);
   tr_write_int(CBALL,   ~0, 0x3,        0);
   tr_write_int(FAPFM,   ~0, 0xFFFFFFFF, 0);   // Disable Fail per Pin Mask
   tr_write_int(CBALL,   ~0, 0x2,        0);
   tr_write_int(TSSMODE, ~0, 0x200,      0);   // Set IgnoreFail ShutDown Only

} // end SequentialMatch::Execute

void SequentialMatch::CheckAddressLog()
{//void SequentialMatch::CheckAddressLog()
   int           pin =0;
   int           v = 0;
   int           cyclecount = 0;
   char          textmsg[128];
   char          AttrHeading[128];

   memset(textmsg, char(0), sizeof(textmsg));
   memset(AttrHeading, char(0), sizeof(AttrHeading));

   sprintf(AttrHeading, "Message\t\t");

//   Criteria.forceHeading();
   Criteria.setAttributeColumnTitle(AttrHeading);

   for (pin = 0; pin < pinInfo.endPin(); pin += NoChannels)
   {
      if (!pinInfo.isAvailable(pin)) continue;
      cyclecount = SimulateMode ? 1000 : tr_read_int(Head, _TSTCA4, ~pin, 0);
//printf("cyclecount = %d\n", cyclecount);
//      if(genericEnum == Vx6Diagnostics::HFM)
//	 cyclecount = cyclecount * 2;
      tr_write_int(LGPTR, ~0, (cyclecount-1)% 1024, 0);
      v = SimulateMode ? ExpectedCount : tr_read_int(Head, CPMALD, ~pin, 0)& 0xFFF;
      sprintf(textmsg, "CPM AddrLog@CPAALP=999");

      if (!Criteria.equal(pin, textmsg, v, ExpectedCount))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for
}//void SequentialMatch::CheckAddressLog()
