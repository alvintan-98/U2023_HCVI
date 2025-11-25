//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: OverLayTest.cxx
// Created: August 11st, 2005
// Description:  This module contains the overlay feature test.
//
//****************************************************************************************************


#include "OverLayTest.hxx"
#include "diagOverLay.hxx"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#include "breakInTest.hxx"

static const int32 OVERLAY_BLOCK  = 8;
static const int32 DPMOVERLAY_BLOCK  = 128;
static const int32 DPM_LOADADDRESS  = 128;

void runOverLayTest(Vx6DiagContext& ctx)
{
   OverLay overlay(ctx);
   overlay.ExecuteTest();
}

OverLay::OverLay(Vx6DiagContext& TestCtx) : Vx6DiagTestObjectBase(TestCtx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  sequenceloadaddress(0),
                  stopCount(0),
                  startAddress(0),
                  dpmstartAddress(DPM_LOADADDRESS),
                  endAddress(0),
                  dvm_flag(0)
{
   // Constructor Definition
};



//---------------------------------------------------------------------------------------------------

void OverLay::ExecuteTest()
{
  int i, ii, j, jj;
  int32 Err;
  //BreakOnFail* breakOnFail;
  BreakInTest* breakInTest;
  char InfoBuf[256];

  /*breakOnFail =*/ BreakOnFail::create();
  breakInTest = BreakInTest::create();
  sprintf(InfoBuf,"Testing OverLay. \n");

  setupMode(TestExecMode); initializeNormalRun(dlogModeEnum, execPatt);

  Criteria.set(HexFormat);
  Criteria.setAddressPresent();

 if (loadFile(PatternFile,TimingFile,BdEnumToBd(BdType) )) {

      startAddress    =  tr_read_int(TPA_0, SQCN, ~0, &Err)&0xFFFF;
      endAddress      =  ((tr_read_int(TPA_0, SQCN, ~0, &Err)) >> 16)&0xFFFF;

      DiagOverlayDataBlock overlay(startAddress, dpmstartAddress, dvm_flag);
      breakInTest->now(InfoBuf, "Before Saving Memory");

      if(!SimulateMode)
          for ( i = startAddress,j = dpmstartAddress; i < endAddress; i = i + OVERLAY_BLOCK, j = j + DPMOVERLAY_BLOCK) {

              overlay.UpdateLoadAddress(i,j, TRUE);
              overlay.UpdateAllCache(FALSE);
          }

      loadFile(PatternFile1,TimingFile1,BdEnumToBd(BdType));   // Load another pattern to clear the previous pattern.
      breakInTest->now(InfoBuf, "Before Restoring Memory");
//       int32 sqst16, sqst4;
//       for (int sq = 0; sq < 32; sq = sq + 4)
//       {
//          sqst16 = tr_read_int(TPA_0, _SQST16, ~(sq/16), 0);
//          sqst4 = tr_read_int(TPA_0, _SQST16, ~(sq/16), 0);
//          printf("pri _SQST16 pin %d = 0x%8X \n", sq/16, sqst16);
//          printf("pri _SQST4 pin %d = 0x%8X \n", sq, sqst4);
//       }

      // Reload from DPM
      if(!SimulateMode)
          for ( ii = startAddress, jj = dpmstartAddress; ii < endAddress; ii = ii + OVERLAY_BLOCK, jj = jj + DPMOVERLAY_BLOCK) {

              overlay.UpdateLoadAddress(ii,jj, TRUE);
              overlay.RestoreAllMemory(FALSE);
          }

      tr_write_int(SQST, ~0, sequenceloadaddress, 0);
//       int32 sqst16, sqst4;
//       for (int sq = 0; sq < 32; sq = sq + 4)
//       {
//          sqst16 = tr_read_int(TPA_0, _SQST16, ~(sq/16), 0);
//          sqst4 = tr_read_int(TPA_0, _SQST16, ~(sq/16), 0);
//          printf("pos _SQST16 pin %d = 0x%8X \n", sq/16, sqst16);
//          printf("pos _SQST4 pin %d = 0x%8X \n", sq, sqst4);
//       }
      execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

      responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                                                   NumberOfTests, NumberOfFails,UseDataLogger, 0, BdEnumToBd(BdType));
  }
  resetMode(TestExecMode);

} // end OverLay::ExecuteTest()

int OverLay::loadFile(const char* PatFile, const char* TmgFile, int bd) {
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


void OverLay::setupMode(dcv_ExecMode mode) {

   int pin;
   for (int i = 0; i < pinInfo.noEntries; i++)
   {
      if (!pinInfo.isAvailable(i)) continue;
      pin = pinInfo.availPins[i];
      tr_write_int(FAPFMSK, ~pin, 0, 0);
   }
    //APG setup
    tr_write_int(CBALL, ~0, 0x3,0);
    tr_write_int(BTSL, ~0,  GenericInt_1 ,0);
    tr_write_int(APSCM, ~0, GenericInt_2,0);
    tr_write_int(VREGX, ~0, GenericInt_3,0);
    tr_write_int(VREGY, ~0, GenericInt_4,0);
    tr_write_int(VREGZ, ~0, GenericInt_5,0);
    tr_write_int(CBALL, ~0,0x2,0);


  if (mode == dcv_HFM) {
    tr_write_int(CBALL, ~0, 0x03, 0);
    tr_write_int(PMDG,  ~0, 0xC0, 0);
    tr_write_int(CBALL, ~0, 0x02, 0);
    dvm_flag = 1;
    }
  }


void OverLay::resetMode(dcv_ExecMode mode) {

    tr_write_int(CBALL, ~0, 0x03, 0);
    tr_write_int(FAPFM,  ~0, 0xFFFFFFFF, 0);
    tr_write_int(CBALL, ~0, 0x02, 0);
    //APG Setup
    tr_write_int(CBALL, ~0, 0x3,0);
    tr_write_int(BTSL, ~0, 0 ,0);
    tr_write_int(APSCM, ~0, 0,0);
    tr_write_int(VREGX, ~0, 0,0);
    tr_write_int(VREGY, ~0, 0,0);
    tr_write_int(VREGZ, ~0, 0,0);

    tr_write_int(CBALL, ~0,0x2,0);
    if (mode == dcv_HFM) {
    tr_write_int(CBALL, ~0, 0x03, 0);
    tr_write_int(PMDG,  ~0, 0x80, 0);
    tr_write_int(CBALL, ~0, 0x02, 0);
  }
}
