//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: HwSSTest.cxx
// Created: August 11th, 2005
// Description:  This module contains the hardware stored state feature test.
//
//****************************************************************************************************


#include "HwSSTest.hxx"
#include <breakInTest.hxx>
#include "include/RunTimeData.hxx"

static const int32 DPM_LOADADDRESS  = 128;

void runHwSSTest(Vx6DiagContext& ctx)
{
   HwSS hwStoredState(ctx);
   hwStoredState.ExecuteTest();
}

HwSS::HwSS(Vx6DiagContext& TestCtx) : Vx6DiagTestObjectBase(TestCtx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  sequenceloadaddress(0),
                  stopCount(0),
                  dpmstartAddress(DPM_LOADADDRESS),
                  hwSS(dpmstartAddress)
{
  // Constructor Definition
};



//---------------------------------------------------------------------------------------------------

void HwSS::ExecuteTest()
{

   setupMode(TestExecMode); initializeNormalRun(dlogModeEnum, execPatt);

   Criteria.set(HexFormat);
   Criteria.setAddressPresent();
   if (loadFile(PatternFile,TimingFile, BdEnumToBd(BdType))) {

      BreakInTest::create()->now("Halt On Test Before Upload Markers Data to Store State Memory !!!", 0);

      if(!SimulateMode)
         hwSS.UpdateAllCache();            // Load tg memory to DPM

      BreakInTest::create()->now("Halt On Test After Upload Markers Data to Store State Memory !!!", 0);

      loadFile(PatternFile,TimingFile1, BdEnumToBd(BdType));   // Load another timing set to clear the previous one.

      BreakInTest::create()->now("Halt On Test Before Download from Store State Memory to Maker Memory!!!", 0);

      if(!SimulateMode)
         hwSS.RestoreAllMemory();          // Reload from DPM

      BreakInTest::create()->now("Halt On Test After Download from Store State Memory to Maker Memory!!!", 0);

      tr_write_int(SQST, ~0, sequenceloadaddress, 0);

      execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

      responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                                                   NumberOfTests, NumberOfFails,UseDataLogger, 0, BdEnumToBd(BdType) );
   }
   resetMode(TestExecMode);

} // end HwSS::ExecuteTest()

int HwSS::loadFile(const char* PatFile, const char* TmgFile, int bd) {
  DiagLoaders load;
  int32 Err;
  boolean  loaded = FALSE;

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, bd);

  if (loaded && *SequenceTableName)
     {
       loaded = load.setSequence(SequenceTableName);
       sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
       tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

       stopCount = ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ?
                                                    (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
                    ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                       (tr_read_int(TPA_0, SQCN, ~0, &Err)):
                    0;

     }

  return loaded ;
}


void HwSS::setupMode(dcv_ExecMode mode) {

   int pin;
   for (int i = 0; i < pinInfo.noEntries; i++)
   {
      if (!pinInfo.isAvailable(i)) continue;
      pin = pinInfo.availPins[i];
      tr_write_int(FAPFMSK, ~pin, 0, 0);
   }

    if (mode == dcv_HFM) {
       tr_write_int(CBALL, ~0, 0x03, 0);
       tr_write_int(PMDG,  ~0, 0xC0, 0);
       tr_write_int(CBALL, ~0, 0x02, 0);
    }
  }


void HwSS::resetMode(dcv_ExecMode mode) {

    tr_write_int(CBALL, ~0, 0x03, 0);
    tr_write_int(FAPFM,  ~0, 0xFFFFFFFF, 0);
    tr_write_int(CBALL, ~0, 0x02, 0);

    if (mode == dcv_HFM) {
       tr_write_int(CBALL, ~0, 0x03, 0);
       tr_write_int(PMDG,  ~0, 0x80, 0);
       tr_write_int(CBALL, ~0, 0x02, 0);
  }
}

