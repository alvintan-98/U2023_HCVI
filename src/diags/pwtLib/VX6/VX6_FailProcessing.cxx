//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2005. All rights reserved.
//
//   Module :   FailProcessing.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Fail processing and cycle counter check.
//
//################################################################################


#include "FailProcessing.hxx"


void runFailPerPin(Vx6DiagContext& pwtctx)
                            {FailProcessing failperpin(pwtctx);   failperpin.Execute();}

void runFailPerBoard(Vx6DiagContext& pwtctx)
                            {FailProcessing failperpin(pwtctx);   failperpin.PerBoardExecute();}


FailProcessing::FailProcessing(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0),loadOK(FALSE), Cpm(TRUE), fcmaska(0), fcmaskb(0), fcmaskc(0), fcmaskd(0)
                  {memset(FullMaskTestFailed, 0, sizeof(FullMaskTestFailed));
                   memset(CycleCounterFailed, 0, sizeof(CycleCounterFailed));
                   memset(NoMaskTestFailed, 0, sizeof(NoMaskTestFailed));}

struct FACBmask
{
   int    pecnumber;
   int32  fcmaska;
   int32  fcmaskb;
   int32  fcmaskc;
   int32  fcmaskd;
};
   
struct FACBmask fcmask[] ={{0, 0xfffffffe, 0xffffffff, 0xffffffff,0xffffffff},{1, 0xffffffef, 0xffffffff, 0xffffffff,0xffffffff},{2, 0xfffffeff, 0xffffffff, 0xffffffff,0xffffffff},{3, 0xffffefff, 0xffffffff, 0xffffffff,0xffffffff},
                           {4, 0xfffeffff, 0xffffffff, 0xffffffff,0xffffffff},{5, 0xffefffff, 0xffffffff, 0xffffffff,0xffffffff},{6, 0xfeffffff, 0xffffffff, 0xffffffff,0xffffffff},{7, 0xefffffff, 0xffffffff, 0xffffffff,0xffffffff},
                           {8, 0xffffffff, 0xfffffffe, 0xffffffff,0xffffffff},{9, 0xffffffff, 0xffffffef, 0xffffffff,0xffffffff},{10,0xffffffff, 0xfffffeff, 0xffffffff,0xffffffff},{11,0xffffffff, 0xffffefff, 0xffffffff,0xffffffff},
                           {12,0xffffffff, 0xfffeffff, 0xffffffff,0xffffffff},{13,0xffffffff, 0xffefffff, 0xffffffff,0xffffffff},{14,0xffffffff, 0xfeffffff, 0xffffffff,0xffffffff},{15,0xffffffff, 0xefffffff, 0xffffffff,0xffffffff},
                           {16,0xfffffffb, 0xffffffff, 0xffffffff,0xffffffff},{17,0xffffffbf, 0xffffffff, 0xffffffff,0xffffffff},{18,0xfffffbff, 0xffffffff, 0xffffffff,0xffffffff},{19,0xffffbfff, 0xffffffff, 0xffffffff,0xffffffff},
                           {20,0xfffbffff, 0xffffffff, 0xffffffff,0xffffffff},{21,0xffbfffff, 0xffffffff, 0xffffffff,0xffffffff},{22,0xfbffffff, 0xffffffff, 0xffffffff,0xffffffff},{23,0xbfffffff, 0xffffffff, 0xffffffff,0xffffffff},
                           {24,0xffffffff, 0xfffffffb, 0xffffffff,0xffffffff},{25,0xffffffff, 0xffffffbf, 0xffffffff,0xffffffff},{26,0xffffffff, 0xfffffbff, 0xffffffff,0xffffffff},{27,0xffffffff, 0xffffbfff, 0xffffffff,0xffffffff},
                           {28,0xffffffff, 0xfffbffff, 0xffffffff,0xffffffff},{29,0xffffffff, 0xffbfffff, 0xffffffff,0xffffffff},{30,0xffffffff, 0xfbffffff, 0xffffffff,0xffffffff},{31,0xffffffff, 0xbfffffff, 0xffffffff,0xffffffff},
                           {32,0xfffffffd, 0xffffffff, 0xffffffff,0xffffffff},{33,0xffffffdf, 0xffffffff, 0xffffffff,0xffffffff},{34,0xfffffdff, 0xffffffff, 0xffffffff,0xffffffff},{35,0xffffdfff, 0xffffffff, 0xffffffff,0xffffffff},
                           {36,0xfffdffff, 0xffffffff, 0xffffffff,0xffffffff},{37,0xffdfffff, 0xffffffff, 0xffffffff,0xffffffff},{38,0xfdffffff, 0xffffffff, 0xffffffff,0xffffffff},{39,0xdfffffff, 0xffffffff, 0xffffffff,0xffffffff},
                           {40,0xffffffff, 0xfffffffd, 0xffffffff,0xffffffff},{41,0xffffffff, 0xffffffdf, 0xffffffff,0xffffffff},{42,0xffffffff, 0xfffffdff, 0xffffffff,0xffffffff},{43,0xffffffff, 0xffffdfff, 0xffffffff,0xffffffff},
                           {44,0xffffffff, 0xfffdffff, 0xffffffff,0xffffffff},{45,0xffffffff, 0xffdfffff, 0xffffffff,0xffffffff},{46,0xffffffff, 0xfdffffff, 0xffffffff,0xffffffff},{47,0xffffffff, 0xdfffffff, 0xffffffff,0xffffffff},
                           {48,0xfffffff7, 0xffffffff, 0xffffffff,0xffffffff},{49,0xffffff7f, 0xffffffff, 0xffffffff,0xffffffff},{50,0xfffff7ff, 0xffffffff, 0xffffffff,0xffffffff},{51,0xffff7fff, 0xffffffff, 0xffffffff,0xffffffff},
                           {52,0xfff7ffff, 0xffffffff, 0xffffffff,0xffffffff},{53,0xff7fffff, 0xffffffff, 0xffffffff,0xffffffff},{54,0xf7ffffff, 0xffffffff, 0xffffffff,0xffffffff},{55,0x7fffffff, 0xffffffff, 0xffffffff,0xffffffff},
                           {56,0xffffffff, 0xfffffff7, 0xffffffff,0xffffffff},{57,0xffffffff, 0xffffff7f, 0xffffffff,0xffffffff},{58,0xffffffff, 0xfffff7ff, 0xffffffff,0xffffffff},{59,0xffffffff, 0xffff7fff, 0xffffffff,0xffffffff},
                           {60,0xffffffff, 0xfff7ffff, 0xffffffff,0xffffffff},{61,0xffffffff, 0xff7fffff, 0xffffffff,0xffffffff},{62,0xffffffff, 0xf7ffffff, 0xffffffff,0xffffffff},{63,0xffffffff, 0x7fffffff, 0xffffffff,0xffffffff}
                           };

   /////////////////////////////////////////////////////////////////////////////////////////
   //                 Main function
   /////////////////////////////////////////////////////////////////////////////////////////
   
void FailProcessing::Execute(){

  preExecute();

  if (loadFile(PatternFile, TimingFile)){
    
    if (!maskAllcheck())
    {
        checkTSFSFunctFailBit();
        checkOnlyLocalTSFS();
    }
    else
    {
        checkFACBslot();
    }

  } 
  else printf("Loading Pattern and Timing failed __ Exit.\n");

  postExecute();
}

void FailProcessing::PerBoardExecute(){

  preExecute();
  if (loadFile(PatternFile, TimingFile)){
    
    if (!maskAllcheck())
    {
        checkTSFSFunctFailBit();
    }
    else
    {
        checkFACBslot();   
    }

  } 
  else printf("Loading Pattern and Timing failed __ Exit.\n");

  postExecute();
  }

FailProcessing::~FailProcessing(){};

void FailProcessing::preExecute() { 
  int32 Err;

  RdResult = 0;
  TSFSrdMask = 0x0001000F;
  fcmaska = tr_read_int(TPA_0, FCMASKA, ~0, &Err);
  fcmaskb = tr_read_int(TPA_0, FCMASKB, ~0, &Err);
  fcmaskc = tr_read_int(TPA_0, FCMASKC, ~0, &Err);
  fcmaskd = tr_read_int(TPA_0, FCMASKD, ~0, &Err);

  //*********************************************************//
  //            Setup for out put                            //
  //*********************************************************//
  Criteria.set(HexFormat);
  Criteria.setAttributeColumnTitle("FaiPerPin","Check TSFS, _TSTCA16 and _TSTCB16");
  Criteria.setAttributeColumnWidth(20);

  
   // **************************************************************************************
   // *   Load the Normal Run Pattern Structure  and Setup Mode
   // **************************************************************************************
   
   initializeNormalRun(dlogModeEnum, execPatt);
  }

void FailProcessing::postExecute() { 
    
    resetMask();

}

  //*********************************************************************************/
  //*********************************Local Function**********************************/
  //*********************************************************************************/

int FailProcessing::loadFile(const char* PatFile, const char* TmgFile) { 
DiagLoaders load;
int32 Err;
int sequenceloadaddress = 0;

  // **************************************************************************************
  // *  Load the Pattern and Timing Objects
  // **************************************************************************************
  loadOK = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal);

  if (loadOK && *SequenceTableName) {

         loadOK = load.setSequence(SequenceTableName);
         sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
      }
  
  tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);
  
  stopCount = ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ?
                                                    (tr_read_int(TPA_0, CPASOC, ~0, &Err)) : 
              ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                       ((Cpm = FALSE), tr_read_int(TPA_0, SQCN, ~0, &Err)) :
              0;
  
  
  load.resetPatternName(); return loadOK ;
}

int FailProcessing::maskAllcheck()
{   
    int32 Err;
    int32 TSFSexpected = (GenericInt_4 >= TR_NO_INT ? 0x0 : GenericInt_4);
    boolean globalyFail = TRUE;
    int PECVXIndex;

    setupMask();  
    
    execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
    for ( PECVXIndex = 0; PECVXIndex < MaxPEC; PECVXIndex++ )
     {    
        if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, PECVXIndex) != INSTALLED)) ||
           (!pinInfo.isAvailable(PECVXIndex*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
        {
            FullMaskTestFailed[PECVXIndex] = FALSE;
            continue;
        }

       RdResult = (!SimulateMode) ? 
                   (tr_read_int(TPA_0, TSFS, ~(PECVXIndex*PINS_PER_PE), &Err) & TSFSrdMask) : 
                                                                               TSFSexpected;
       char OutP[256];
       sprintf(OutP, "MaskAllPin Rd TSFS PECVX %1d", PECVXIndex*PINS_PER_PE);

       if (Criteria.equal(PECVXIndex*PINS_PER_PE,OutP, RdResult,TSFSexpected))
       {
            NumberOfTests++;
            FullMaskTestFailed[PECVXIndex] = FALSE;
       }
       else
          {
           BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
           NumberOfFails++;
           NumberOfTests++;
           FullMaskTestFailed[PECVXIndex] = TRUE;
          }

     } 

    for ( PECVXIndex = 0; PECVXIndex < MaxPEC; PECVXIndex++ )
    {
        if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, PECVXIndex) != INSTALLED)) ||
           (!pinInfo.isAvailable(PECVXIndex*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
           continue; 
        // Global fail flag is set only when all boards are failing
        globalyFail = globalyFail & FullMaskTestFailed[PECVXIndex];
    }

   resetMask();

   return globalyFail;
}

void FailProcessing::checkFACBslot()
{
    int32 Err;
    int32 PECVXIndex2, PECVXIndex;
    int i;
    int32 TSFSexpected = 0;
    int32 FailTSFSexpected  = (GenericInt_3>= TR_NO_INT) ? 0x10000 : GenericInt_3;
    int32 localTSFSrdMask   = (GenericInt_3>= TR_NO_INT) ? 0x10000 : GenericInt_3;
    int32 localfcmaska = fcmaska;
    int32 localfcmaskb = fcmaskb;
    int32 localfcmaskc = fcmaskc;
    int32 localfcmaskd = fcmaskd;
    boolean boardnotfound = TRUE;

    setupMask();

  for ( PECVXIndex2 = 0; (PECVXIndex2 < MaxPEC)&& boardnotfound ; PECVXIndex2++ )
    {
       if (((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, PECVXIndex2) != INSTALLED)) ||
           (!pinInfo.isAvailable(PECVXIndex2*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))    
        continue;

       for ( i = 0; i < MaxPEC; i++)
       {
          if (PECVXIndex2 == fcmask[i].pecnumber) { 
             localfcmaska = localfcmaska | ~fcmask[i].fcmaska;
             localfcmaskb = localfcmaskb | ~fcmask[i].fcmaskb;
             localfcmaskc = localfcmaskc | ~fcmask[i].fcmaskc;
             localfcmaskd = localfcmaskd | ~fcmask[i].fcmaskd;
             tr_write_int(FCMASKA, ~0, localfcmaska, 0);  
             tr_write_int(FCMASKB, ~0, localfcmaskb, 0);  
             tr_write_int(FCMASKC, ~0, localfcmaskc, 0);  
             tr_write_int(FCMASKD, ~0, localfcmaskd, 0);  
             break;
          }
       }

    execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

    for (PECVXIndex = 0; PECVXIndex < MaxPEC; PECVXIndex++ )
     {
        if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, PECVXIndex) != INSTALLED))||
           (!pinInfo.isAvailable(PECVXIndex*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
           continue;

       RdResult = (!SimulateMode) ? 
                   (tr_read_int(TPA_0, TSFS, ~PECVXIndex*PINS_PER_PE, &Err) & localTSFSrdMask) : 
                                                                                   TSFSexpected;
       
       char OutP[256];
       sprintf(OutP, "MaskAllPin rd TSFS PECVX %1d", PECVXIndex*PINS_PER_PE);
       char OutF[256];
       sprintf(OutF, "Slot causes MaskAllPin to fail %1d", PECVXIndex2*PINS_PER_PE);

       if (RdResult == TSFSexpected) {
           Criteria.equal(PECVXIndex*PINS_PER_PE,OutP, RdResult,TSFSexpected);

           if (boardnotfound != FALSE) {
               Criteria.equal(PECVXIndex2*PINS_PER_PE,OutF,FailTSFSexpected, RdResult);
               boardnotfound = FALSE;
               NumberOfTests++;
           }
       }

     } 

    }
  resetMask();

}
void FailProcessing::checkTSFSFunctFailBit(){
    int32 PECVXIndex2;
    int32 Err;
    int i;  
    char OutP2[256];
    char Outcc[256];
    char OutccB[256];

    int32 TSFSexpectedNM = (GenericInt_2>= TR_NO_INT) ? 0x00010001 : GenericInt_2;

    resetMask(); 
    
    for ( PECVXIndex2 = 0; PECVXIndex2 < MaxPEC; PECVXIndex2++ )
    {
       if (((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, PECVXIndex2) != INSTALLED)) ||
           (!pinInfo.isAvailable(PECVXIndex2*PINS_PER_PE)) ||(FullMaskTestFailed[PECVXIndex2]) ||
           (tr_sp->reset_flag != EVs_RUN_MODE))   
          continue;

       for ( i = 0; i < MaxPEC; i++) {
          {
             if (PECVXIndex2 == fcmask[i].pecnumber) { 
                tr_write_int(FCMASKA, ~0, fcmask[i].fcmaska, 0);  
                tr_write_int(FCMASKB, ~0, fcmask[i].fcmaskb, 0);  
                tr_write_int(FCMASKC, ~0, fcmask[i].fcmaskc, 0);  
                tr_write_int(FCMASKD, ~0, fcmask[i].fcmaskd, 0);  
                break;
             }
          }
       }

       execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

       RdResult = (!SimulateMode) ? 
          (tr_read_int(TPA_0, TSFS, ~PECVXIndex2*PINS_PER_PE, &Err) & TSFSrdMask) : 
                                                                                TSFSexpectedNM;

       RdResultCounter   = (!SimulateMode) ? 
          tr_read_int(TPA_0, _TSTCA16, ~PECVXIndex2*PINS_PER_PE, &Err) :
                                                                                  ExpectedCount;

       RdResultCounter_B = (!SimulateMode) ? 
          tr_read_int(TPA_0, _TSTCB16, ~PECVXIndex2*PINS_PER_PE, &Err) : 
                                                                                ExpectedCount_B;

       sprintf(Outcc, "Cyclecounter A: Read _TSTCA16"); 
       sprintf(OutccB, "Cyclecounter B:  Read _TSTCB16");     
       sprintf(OutP2, "NoPinMask rd TSFS PECVX %1d", PECVXIndex2*PINS_PER_PE);

       if (Criteria.equal(PECVXIndex2*PINS_PER_PE,OutP2, RdResult,TSFSexpectedNM))
       {
          NumberOfTests++;
          
          if ((RdResultCounter == ExpectedCount) && (RdResultCounter_B == ExpectedCount_B))
          {
             if (Criteria.equal(PECVXIndex2*PINS_PER_PE, Outcc, RdResultCounter, ExpectedCount))
                NumberOfTests++;

             if (Criteria.equal(PECVXIndex2*PINS_PER_PE, OutccB, RdResultCounter_B, ExpectedCount_B))
                NumberOfTests++;
          }
          else if (!FailCounterEnable)
          {
             if (Criteria.equal(PECVXIndex2*PINS_PER_PE, Outcc, RdResultCounter, ExpectedCount))
                NumberOfTests++;
             else
             {
                BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
                NumberOfFails++;
                NumberOfTests++;
             }
             if (Criteria.equal(PECVXIndex2*PINS_PER_PE, OutccB, RdResultCounter_B, ExpectedCount_B))
                NumberOfTests++;
             else
             {
                BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
                NumberOfFails++;
                NumberOfTests++;
             }
          }
          else
          {
             checkcyclecounterfailedboard(PECVXIndex2);
          }

       }
       else
       {
          BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
          NumberOfFails++;
          NumberOfTests++;
          NoMaskTestFailed[PECVXIndex2] = TRUE;
       }
          
    }
}

void FailProcessing::checkcyclecounterfailedboard(int Pecfailed){
    int32 Err;
    int pin  ;
    char Outcc[256];
    char OutccB[256];

    sprintf(Outcc, "Cyclecounter A: Read _TSTCA16"); 
    sprintf(OutccB, "Cyclecounter B:  Read _TSTCB16");     

    for ( pin = Pecfailed*PINS_PER_PE; (pin < (Pecfailed+1)*PINS_PER_PE); pin++)
    {
       if ((tr_sp->reset_flag != EVs_RUN_MODE)|| (!pinInfo.isAvailable(pin)))continue;

       tr_write_int(FAPFM, ~Pecfailed, 0x2 << (pin%PINS_PER_PE)*2,0);

       execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

       RdResultCounter   = (!SimulateMode) ? 
                            tr_read_int(TPA_0, _TSTCA16, ~(pin/PINS_PER_PE)*PINS_PER_PE, &Err) :
                                                                                  ExpectedCount;

       RdResultCounter_B = (!SimulateMode) ? 
                            tr_read_int(TPA_0, _TSTCB16, ~(pin/PINS_PER_PE)*PINS_PER_PE, &Err) : 
                                                                                ExpectedCount_B;

       if (Criteria.equal(pin, Outcc, RdResultCounter, ExpectedCount))
           NumberOfTests++;
       else
       {
           BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
           NumberOfFails++;
           NumberOfTests++;
           CycleCounterFailed[pin] = TRUE;
       }
           
       if (Criteria.equal(pin, OutccB, RdResultCounter_B, ExpectedCount_B))
           NumberOfTests++;
       else
       {
           BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
           NumberOfFails++;
           NumberOfTests++;
           CycleCounterFailed[pin] = TRUE;
       }
  
    }
}     

// Check local fuctional fail bit per board

void FailProcessing::checkOnlyLocalTSFS(){

  int32 Err;
  int32 PinIndex;
  int32 checkPinIndex;
  int32 TSFSexpected = 0;
  char Outw[256];

  // Mask fail to FACB
  tr_write_int(FCMASKA, ~0, 0xFFFFFFFF, 0);  
  tr_write_int(FCMASKB, ~0, 0xFFFFFFFF, 0);  
  tr_write_int(FCMASKC, ~0, 0xFFFFFFFF, 0);  
  tr_write_int(FCMASKD, ~0, 0xFFFFFFFF, 0);  

  sprintf(Outw, "TSFS @ stopcount %1d", stopCount);     

  for ( PinIndex = 0; PinIndex < PINS_PER_PE; PinIndex ++)
  {
    TSFSexpected = (GenericInt_1>= TR_NO_INT) ? 0x00000001 : GenericInt_1;
    
    if ((tr_sp->reset_flag != EVs_RUN_MODE)|| (!pinInfo.isAvailable(PinIndex))) continue;

    tr_write_int(CBALL, ~0, 0x3, 0); 

    tr_write_int(FAPFM, ~0, 0x2 << (PinIndex%PINS_PER_PE)*2,0);

    tr_write_int(CBALL, ~0, 0x2, 0);

    execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

    for ( checkPinIndex = PinIndex; (checkPinIndex < MaxPEC*PINS_PER_PE); checkPinIndex = checkPinIndex + PINS_PER_PE)
    {  
        if  (((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, checkPinIndex/PINS_PER_PE) != INSTALLED)) ||
             (FullMaskTestFailed[checkPinIndex/PINS_PER_PE]) || (NoMaskTestFailed[checkPinIndex/PINS_PER_PE]) ||
             (!pinInfo.isAvailable(checkPinIndex)) || (CycleCounterFailed[checkPinIndex/PINS_PER_PE]))
           continue;

        RdResult = (!SimulateMode) ? (tr_read_int(TPA_0, TSFS, ~(checkPinIndex/PINS_PER_PE)*PINS_PER_PE, &Err) & TSFSrdMask) :
                                                                                                                 TSFSexpected;

        if (Criteria.equal(checkPinIndex, Outw, RdResult, TSFSexpected))
            NumberOfTests++;
        else
        {
            BreakOnFail::create()->now("Halt On Error After Pattern Execution!"); 
            NumberOfFails++;
            NumberOfTests++;
        } 
    }

    if (Cpm && (stopCount != 0))
        tr_write_int(CPASOC, ~0, stopCount, 0);  
    else if (!Cpm && (stopCount != 0)) 
        tr_write_int(SQCN, ~0, stopCount, 0);  

    tr_write_int(CBALL, ~0, 0x2, 0);
    tr_write_int(FAPFM,~0, 0x3 << PinIndex*2,0);
    tr_write_int(CBALL, ~0, 0x2, 0); 

  }
}

void FailProcessing::setupMask() { 
       
    tr_write_int(CBALL,~0,0x3,0);
    tr_write_int(FAPFM,~0,0xffffffff,0);  // mask fail on all pins
    tr_write_int(CBALL,~0,0x2,0);
}

void FailProcessing::resetMask() { 
   
    tr_write_int(CBALL,~0,0x3,0);
    tr_write_int(FAPFM,   ~0,   0xAAAAAAAA, 0);  // unmask fail on all pins
    tr_write_int(CBALL,~0,0x2,0);

    tr_write_int(FCMASKA, ~0, fcmaska , 0);  
    tr_write_int(FCMASKB, ~0, fcmaskb , 0);  
    tr_write_int(FCMASKC, ~0, fcmaskc , 0);  
    tr_write_int(FCMASKD, ~0, fcmaskd , 0);  
}

