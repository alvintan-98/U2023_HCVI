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


#include "HighSpeed.hxx"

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
  int i = 0; 
  initializeNormalRun(dlogModeEnum, execPatt);

  if (loadFile(PatternFile,TimingFile)) {


     execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
     if(genericEnum1 == PatSeq_Tests)
        execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

    if (genericEnum == SSBusSetup)
        responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum, 
                            NumberOfTests, NumberOfFails,UseDataLogger, i); 
    else if (CheckPatternLog)
        PLogCheck(ExpectedPattLog, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                  NumberOfTests, NumberOfFails); 
    else
        responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                         UseDataLogger); 
    }

  resetMode();
  }



//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int HighSpeed::loadFile(const char* PatFile, const char* TmgFile) { 
DiagLoaders load;
int32 Err;
boolean  loaded = FALSE; 
int32 sequenceloadaddress = 0;
int32 stpcnt = 0;
int ssCodeselect = 0;
int i = 0;

    if (genericEnum == SSBusSetup) {
        
        for ( i = 0; i < 1024; i++) {
            ssCodeselect = (!i%2)? ssCodeselectEven : ssCodeselectOdd;
            tr_write_int(PEBIBBCT, ~i,ssCodeselect , 0);   
        }
    }

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum);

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
  
  if (genericEnum == SSBusSetup) {
      tr_write_int(CBALL, ~0, 0x03, 0);
      tr_write_int(PEBIBBCT, ~0, 0x8, 0);              
      tr_write_int(CBALL, ~0, 0x02, 0);
  }

  return loaded ;
}


void HighSpeed::resetMode() {
  
  if (genericEnum == SSBusSetup) 
      loadFile(PatternFile,TimingFile1);    // Load dummy timing to clear memory.
}

