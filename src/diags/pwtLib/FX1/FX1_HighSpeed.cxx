//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2004. All rights reserved.
//
//   Module :   HighSpeed.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Drive and Strobe test.
//
//################################################################################

#include "PinSupport.h"
#include "HighSpeed.hxx"
#include "UDSDiagSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;

void runHighSpeed(Vx6DiagContext& pwtctx)
                                  {HighSpeed highSpeed(pwtctx);    highSpeed.Execute();}

HighSpeed::HighSpeed(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  ssCodeselectOdd(GenericInt_5 >= TR_NO_INT ? 0x8 : GenericInt_5),
                  ssCodeselectEven(GenericInt_6 >= TR_NO_INT ? 0x8 : GenericInt_6),
                  stopCount(0)
                  {};


/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void HighSpeed::Execute() {
  int i = 0, j = 0;
  int NumOfSeq = (genericEnum1 == MultiPatSeq) ? GenericInt_2 : 0;
  initializeNormalRun(dlogModeEnum, execPatt);

  Criteria.setAddressPresent();

  if (genericEnum1 == MultiPatSeq)
  {
     DiagLoaders load;

     load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal, clkselEnum, BdEnumToBd(BdType));

     for (j = 0; j < NumOfSeq; j++)
     {
        switch(j)
        {
           case 0:
           {
              load.setSequence(SequenceTableName);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 1:
           {
              load.setSequence(SequenceTableName1);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile1, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 2:
           {
              load.setSequence(SequenceTableName2);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile2, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 3:
           {
              load.setSequence(SequenceTableName3);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile3, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 4:
           {
              load.setSequence(SequenceTableName4);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile4, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           default:
           continue;
        }

     }
  }
  else
  {
     if (loadFile(PatternFile,TimingFile,BdEnumToBd(BdType))) {
        execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

        if (genericEnum == MuxDrive)
           responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                               NumberOfTests, NumberOfFails,UseDataLogger, i, BdEnumToBd(BdType));
        else if (CheckPatternLog)
           PLogCheck(ExpectedPattLog, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                     NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
        else
           responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                            UseDataLogger, BdEnumToBd(BdType));
     }
     else {
         // Datalog a fail for each tested slot, so the diag summary will be
         // correct.
         utl_IPinML iPins = DiagSupportLib::GetTaskConfiguredPins();
         Core::Resource rsrc = iPins.GetFilteredTesterBusResource();
         for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
             int slot = sItr.getSlotId();
             DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "Unable to load Pattern", "");
         }
     }
  }

  resetMode();
}


//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int HighSpeed::loadFile(const char* PatFile, const char* TmgFile, int bd) {
DiagLoaders load;
int32 Err;
boolean  loaded = FALSE;
int32 sequenceloadaddress = 0;
int32 stpcnt = 0;
//int ssCodeselect = 0;
int i = 0;

    /*if (genericEnum == SSBusSetup) {

        for ( i = 0; i < 1024; i++) {
            ssCodeselect = (!i%2)? ssCodeselectEven : ssCodeselectOdd;
        }
    }*/

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

    loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, bd);

  if (loaded && *SequenceTableName)
  {
       loaded = load.setSequence(SequenceTableName);
       sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);

       tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

       stpcnt    = (((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ||
                    ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x20000000)) ?
                                                       (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
                   ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                       (tr_read_int(TPA_0, SQCN,   ~0, &Err)) :
                   1023;
  }

  stopCount = ((GenericInt_1 >= TR_NO_INT) || (GenericInt_1 <= 0)) ? stpcnt : GenericInt_1;


  return loaded ;
}


void HighSpeed::resetMode() {

  if (genericEnum == SSBusSetup)
     loadFile(PatternFile,TimingFile1, BdEnumToBd(BdType));    // Load dummy timing to clear memory.
}

