//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2005. All rights reserved.
//
//   Module :   normalExecution.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Drive and Strobe test.
//
//################################################################################


#include "normalExecution.hxx"

void runnormalExecution(DiagContext& pwtctx)
                                  {normalExecution normalRun(pwtctx);    normalRun.Execute();}


normalExecution::normalExecution(DiagContext& Pwtctx) : 
                  ObjectBase(Pwtctx), 
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0)
                  {};
   

/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void normalExecution::Execute() {

   int Boardtype = GenericInt_4 >= TR_NO_INT ? 0 : GenericInt_4;
   initializeNormalRun(dlogModeEnum, execPatt);
   if (LogMode == dcv_BIST) clearPatternTimingfileNames();

   if (loadFile(PatternFile,TimingFile)) {
      SetupLog(LogMode,dlogModeEnum,genericEnum,genericEnum1,ExpectedFile,ExpectedFile1,pinInfo,ExpectedCount,ExpectedCount_B,FailCount,stopCount,Boardtype);
      if (PeriodStepEnable)
         for (period = PeriodStart ; period <= PeriodStop; period = period + PeriodStep)
         {
            load.step(TimingFile, clkselEnum, NoMarkerCal, period);
            execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
            CheckLog(LogMode,dlogModeEnum,genericEnum,genericEnum1,ExpectedFile,Head,pinInfo,Criteria,NumberOfTests,NumberOfFails,
                     WfcplogSkip,GenericInt_5,stopCount,ExpectedCount,ExpectedCount_B,FailCount,execPatt,UseDataLogger, Boardtype);
         }
      else
      {
         execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
         CheckLog(LogMode,dlogModeEnum,genericEnum,genericEnum1,ExpectedFile,Head,pinInfo,Criteria,NumberOfTests,NumberOfFails,
                  WfcplogSkip,GenericInt_5,stopCount,ExpectedCount,ExpectedCount_B,FailCount,execPatt,UseDataLogger, Boardtype);
      }
   }
}



//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int normalExecution::loadFile(const char* PatFile, const char* TmgFile) { 
int32 Err;
boolean  loaded = FALSE; 
int32 sequenceloadaddress = 0;
int32 stpcnt = 0;
int Boardtype = GenericInt_4 >= TR_NO_INT ? 0 : GenericInt_4;


  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, Boardtype);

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

