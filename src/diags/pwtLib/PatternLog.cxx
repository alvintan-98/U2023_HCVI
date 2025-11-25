//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2001. All rights reserved.
//
//   Module :   PatternLog.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for CPM and DPM to log test.
//
//################################################################################


#include "PatternLog.hxx"


enum {FirstBitToTest  = 9,
      FirstAddrToTest = 1 << FirstBitToTest,
      DpmPipeLength   = 64,
      MaxLogLng       = 1024
      };

void runPatternLog(Vx6DiagContext& pwtctx)
                            {PatternLog patternlog(pwtctx);    patternlog.Execute();}


static void wrVectMem(memDiagArgsTpa * mem, int Mask = 0x3F);

PatternLog::PatternLog(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  testFn(Pwtctx.TestFunction), stopCount(0),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow) {};

// Main function

void PatternLog::Execute(){

  preExecute();

  if (loadFile(PatternFile,TimingFile, true, BdEnumToBd(BdType))) {

    LoadMemory(BdType);

    // Checking each data log
    if (dlogModeEnum == DlogB ){
       initializeNormalRun(DlogB,execPatt);
       execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
       patternLogCheck(expLog, Head, pinInfo, stopCount, DlogB, Criteria,
                       NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
    }
    else if (dlogModeEnum == DlogC ){
       initializeNormalRun(DlogC,execPatt);
       execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
       patternLogCheck(expLog, Head, pinInfo, stopCount, DlogC, Criteria,
                       NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
    }
    else if (dlogModeEnum == DlogD ){
       initializeNormalRun(DlogD,execPatt);
       execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
       patternLogCheck(expLog, Head, pinInfo, stopCount, DlogD, Criteria,
                       NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
    }
  }
  else printf("Loading Pattern and Timing failed __ Exit.\n");

  postExecute();
  }


PatternLog::~PatternLog(){};

void PatternLog::preExecute() {

   memset(expLog, 0, sizeof(expLog));
   // **************************************************************************************
   // *   Load the Normal Run Pattern Structure  and Setup Mode
   // **************************************************************************************


  }

void PatternLog::postExecute() {};

  //*********************************************************************************/
  //*********************************Local Function**********************************/
  //*********************************************************************************/


int PatternLog::loadFile(const char* PatFile, const char* TmgFile, bool resetPattern, int bd) {
DiagLoaders load;
int32 Err;
boolean  loaded = FALSE;
int sequenceloadaddress = 0;

  loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, bd);

  if (loaded && *SequenceTableName)
     {
       loaded = load.setSequence(SequenceTableName);
       sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
     }

  tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

  stopCount = ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ?
                                                    (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
              ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                       (tr_read_int(TPA_0, SQCN, ~0, &Err)):
              0;
  if (stopCount == 0) {printf( " Stopcount = %d.  Test will not be executed\n", stopCount);loaded = FALSE;}

  if (resetPattern) load.resetPatternName();

  return loaded;
}


// Load Memory and Expected array
// This function actually does several things.  First it computes a Dpm or Cpm Timeset
// address using one of several algorithms.  It stores the result (except in two cases) in
// the memory data structure mem->Pat.  It sets up the other memory write arguments
// according to the caller given by testFn.  The expected log value for the timeset address
// is copied from the memory arguments (or computed directly in two cases) into the
// ExpectedLog array in the arguments to the pattern execution function.  Finally, the data
// is written to the Dpm or Cpm memory (except in the case of MajorCarry call, the Dpm is
// written only once)

void PatternLog::LoadMemory(dcv_Boardtype Bdtype) {
int32               dataVectorMask;
int32               startAddr        = 0;
boolean             SkipMemoryWrite  = FALSE;
int32               Cntr;
MemoryRslts         res;
MemoryRslts*        rslts = &res;
int                 i, pin;
  mem                        = memory.getArgsPtr();
  mem->bits.write            = TRUE;
  mem->endVectorAddress      = MaxLogLng - 1;
  mem->addressRegProtectBits = 0;
  mem->LoopCount             = 1;
  mem->firstVectorAddress    = 0;

  switch (testFn) {

    case dcv_CPMPatternLog:

      mem->addressRegister       = CPMPTR; mem->dataRegister = FACPM;
      switch (BdType){
         case dcv_PECFX2:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoadHD;
            mem->bits.autoIncrement    = TRUE;
            mem->writeProtectBits      = 0; mem->mask    = 0x07070707; dataVectorMask = 0x7;
            mem->bits.allPin           = FALSE;
            mem->noVectPerWord         = 4;
         }
         break;
         default:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoad;
            mem->bits.autoIncrement    = TRUE;
            mem->writeProtectBits      = 0; mem->mask    = 0x3F3F3F3F; dataVectorMask = 0x3F;
            mem->bits.allPin           = TRUE;
            mem->noVectPerWord         = 4;
         }
         break;
      }
      mem->firstVectorAddress    = 0;
      break;

    case dcv_DPMPatternLog:

      mem->addressRegister       = DPASTR; mem->dataRegister = FADPM;
      mem->bits.autoIncrement    = FALSE;
      switch (BdType){
         case dcv_PECFX2:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoadHD;
            mem->writeProtectBits      = 0; mem->mask = 0x77777777; dataVectorMask = 0x7;
            mem->firstVectorAddress    = 0;
            mem->bits.allPin           = TRUE;
            mem->noVectPerWord         = 8;
         }
         break;
         default:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoad;
            mem->writeProtectBits      = 0; mem->mask = 0x3F3F3F3F; dataVectorMask = 0x3F;
            mem->firstVectorAddress    = 0;
            mem->bits.allPin           = TRUE;
            mem->noVectPerWord         = 4;
         }
         break;
      }
      tr_write_int(CBALL, ~0, 3, 0);
      tr_write_int(CPMPTR, ~0, 0, 0);
      tr_write_int(FACPM, ~0, 0, 0);
      tr_write_int(CBALL, ~0, 2, 0);
      break;

    case dcv_DpmMajorCarry:

      mem->addressRegister       = DPASTR;
      mem->dataRegister          = FADPM;
      mem->bits.autoIncrement    = FALSE;
      mem->writeProtectBits      = 0;
      switch (BdType){
         case dcv_PECFX2:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoadHD;
            mem->writeProtectBits      = 0; mem->mask = 0x77777777; dataVectorMask = 0x7;
            mem->firstVectorAddress    = 0;
            mem->bits.allPin           = TRUE;
            mem->noVectPerWord         = 8;
         }
         break;
         default:
         {
            mem->bits.useMode          = memDiagArgsTpa::PatternLoad;
            mem->writeProtectBits      = 0; mem->mask = 0x3F3F3F3F; dataVectorMask = 0x3F;
            mem->firstVectorAddress    = 0;
            mem->bits.allPin           = TRUE;
            mem->noVectPerWord         = 4;
         }
         break;
      }
      mem->firstVectorAddress    = 0;
      startAddr                  = DpmStartAddr;
      mem->endVectorAddress      = ev_ts->UserConfig.DPM.max;
      SkipMemoryWrite = startAddr > FirstAddrToTest;
      break;

    default:
      mem->bits.useMode          = memDiagArgsTpa::PatternLoad;

      mem->addressRegister  = mem->dataRegister = FIRST_REG;

      mem->bits.allPin           = TRUE;

      mem->noVectPerWord         = 4;

      mem->writeProtectBits = 0; mem->mask = 0x3F3F3F3F; dataVectorMask = 0x3F;

      break;
    }

  switch (genericEnum) {

    case AllOnes:

      mem->Sel = 1; mem->noDataElements = 1; mem->Pat[0] = 0x11111111;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case AllZeros:

      mem->Sel = 1; mem->noDataElements = 1; mem->Pat[0] = 0;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Alternating_0F:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0; mem->Pat[1] = 0xFFFFFFFF;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Alternating_F0:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0xFFFFFFFF; mem->Pat[1] = 0;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Alternating_5A:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0x55555555; mem->Pat[1] = 0xAAAAAAAA;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Alternating_A5:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0xAAAAAAAA; mem->Pat[1] = 0x55555555;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case WalkingOne:

      mem->Sel = 0; mem->noDataElements = 1; mem->Pat[0] = 0x00000000; break;

    case WalkingZero:

      mem->Sel = 0; mem->Pat[0] = 0xFFFFFFFF; break;

    case Prime_13:

      mem->Sel     = 13; mem->noDataElements = 13;
      mem->Pat[ 0] = 0x00000000;  mem->Pat[ 1] = 0x11111111;  mem->Pat[ 2] = 0x22222222;
      mem->Pat[ 3] = 0x33333333;  mem->Pat[ 4] = 0x44444444;  mem->Pat[ 5] = 0x55555555;
      mem->Pat[ 6] = 0x66666666;  mem->Pat[ 7] = 0x77777777;  mem->Pat[ 8] = 0x88888888;
      mem->Pat[ 9] = 0x99999999;  mem->Pat[10] = 0xAAAAAAAA;  mem->Pat[11] = 0xBBBBBBBB;
      mem->Pat[12] = 0xCCCCCCCC;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Prime_13_Not:

      mem->Sel     = 13;  mem->noDataElements = 13;
      mem->Pat[ 0] = 0xFFFFFFFF;  mem->Pat[ 1] = 0xEEEEEEEE;  mem->Pat[ 2] = 0xDDDDDDDD;
      mem->Pat[ 3] = 0xCCCCCCCC;  mem->Pat[ 4] = 0xBBBBBBBB;  mem->Pat[ 5] = 0xAAAAAAAA;
      mem->Pat[ 6] = 0x99999999;  mem->Pat[ 7] = 0x88888888;  mem->Pat[ 8] = 0x77777777;
      mem->Pat[ 9] = 0x66666666;  mem->Pat[10] = 0x55555555;  mem->Pat[11] = 0x44444444;
      mem->Pat[12] = 0x33333333;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Incrementing:
      switch (BdType){
         case dcv_PECFX2:
            mem->Sel = 8;
            break;
         default:
            mem->Sel = 33;
            break;
      }

      if (expLog) {
        for (Cntr = 0; Cntr < stopCount; Cntr++) expLog[Cntr] = Cntr & dataVectorMask;

        expLog[Cntr] = -1;
        }
      break;

    case Decrementing:

      switch (BdType){
         case dcv_PECFX2:
            mem->Sel = 9;
            break;
         default:
            mem->Sel = 34;
            break;
      }

      if (expLog) {
        for (Cntr = 0; Cntr < stopCount; Cntr++) expLog[Cntr] = ~Cntr & dataVectorMask;

        expLog[Cntr] = -1;
        }
      break;

    case Alternating_96:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0x99999999; mem->Pat[1] = 0x66666666;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Alternating_69:

      mem->Sel = 2; mem->noDataElements = 2; mem->Pat[0] = 0x66666666; mem->Pat[1] = 0x99999999;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Prime_3:

      mem->Sel    = 3;  mem->noDataElements = 3;
      mem->Pat[0] = 0x00000000; mem->Pat[1] = 0x11111111; mem->Pat[2] = 0x22222222;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    case Prime_3_Not:

      mem->Sel    = 3;  mem->noDataElements = 3;
      mem->Pat[0] = 0x77777777; mem->Pat[1] = 0x55555555; mem->Pat[2] = 0x33333333;

      copyPat(startAddr, expLog, dataVectorMask, stopCount); break;

    default:
      printf("Undefined pattern in Pattern Log Test\n"); memory.releaseRspMsg(); return;
    }

  if (SkipMemoryWrite) {memory.releaseRspMsg(); return;}

  if (mem->addressRegister == FIRST_REG) {

    printf("Write to Memory for pattern log test failed.  Wrong register names!!!\n");

    memory.releaseRspMsg(); return;
  }

  int entries = Entries( pinInfo, Bdtype);

  for (i = 0; i < entries; i++) {
     if (tr_sp->reset_flag != EVs_RUN_MODE) return;
     pin = pinAvailable(pinInfo, i, Bdtype);
     if (mem->bits.allPin)
     {
        mem->bits.pin = 0;
        //  wrVectMem(mem);
        if (tr_sp->hwp_to_verilog) wrVectMem(mem,dataVectorMask);
        else if (!memory.rpc(&rslts))
           printf("Write to Memory for pattern log test failed.  MemoryDiagInTPA() error!!!\n");
        memory.releaseRspMsg();
        break;
     }
     else
     {
        mem->bits.pin = pin;
     //  wrVectMem(mem);
        if (tr_sp->hwp_to_verilog) wrVectMem(mem,dataVectorMask);
        else if (!memory.rpc(&rslts))
           printf("Write to Memory for pattern log test failed.  MemoryDiagInTPA() error!!!\n");

        memory.releaseRspMsg();
     }
  }
}



// Copy memory pattern to destination
//   srcAddr - value to add to index to compute location in src
//   dstAddr - value to add to index to compute location in destination
//   mod     - modulus to apply to computation of index of source (keeps index within data
//             area of array)
//   dataVectorMask    - dataVectorMask to apply to value found in source
//   n       - number of entities to copy

void PatternLog::copyPat(int32 srcAddr, int32* dst, int32 dataVectorMask, int n) {
int32* src = mem->Pat;
int32  mod = mem->Sel;
int    i;

  if (!dst || !mod || n > MaxLogLng) return;

  for (i = 0; i < n; i++) dst[i] = src[(srcAddr + i) % mod] & dataVectorMask;

  dst[i] = -1;
  }


//
//  -jnn- simulate mode memory filler functions so verilog sim can work with PatternLog diag tests
//


static void wrWalkingOnes(memDiagArgsTpa *)
{
}  //  static void wrWalkingOnes(memDiagArgsTpa *)

static void wrWalkingZeros(memDiagArgsTpa *)
{
}  //  static void wrWalkingZeros(memDiagArgsTpa *)

static void wrOnePat(memDiagArgsTpa * mem)
{
   int32 vAddr;

   if (mem->bits.autoIncrement)
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
	 tr_write_int(mem->dataRegister, ~0, (mem->Pat[0] & mem->mask), 0);
   else
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
      {
	 tr_write_int(mem->addressRegister, ~0, vAddr, 0);
	 tr_write_int(mem->dataRegister, ~0, (mem->Pat[0] & mem->mask), 0);
      }  //  for (vAddr = 0; vAddr < mem->endVectorAddress; vAddr += mem->noVectPerWord)
}  //  static void wrOnePat(memDiagArgsTpa *)

static void wrIncr(memDiagArgsTpa * mem, int Mask)
{
   int32 vAddr;

   if (mem->bits.autoIncrement)
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
	 tr_write_int(mem->dataRegister, ~0,
		      ((((vAddr + 3) & Mask) |
			(((vAddr + 2) & Mask) << 8) |
			(((vAddr + 1) & Mask) << 16) |
			((vAddr & Mask) << 24))
		       & mem->mask),
		      0);
   else
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
      {
	 tr_write_int(mem->addressRegister, ~0, vAddr, 0);
	 tr_write_int(mem->dataRegister, ~0,
		      ((((vAddr + 3) & Mask) |
			(((vAddr + 2) & Mask) << 8) |
			(((vAddr + 1) & Mask) << 16) |
			((vAddr & Mask) << 24))
		       & mem->mask),
		      0);
      }  //  for (vAddr = 0; vAddr < mem->endVectorAddress; vAddr += mem->noVectPerWord)
}  //  static void WrIncr(memDiagArgsTpa *)

static void wrDecr(memDiagArgsTpa * mem, int Mask)
{
   int32 vAddr;

   if (mem->bits.autoIncrement)
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
	 tr_write_int(mem->dataRegister, ~0,
		      ((((~vAddr - 3) & Mask) |
			(((~vAddr - 2) & Mask) << 8) |
			(((~vAddr - 1) & Mask) << 16) |
			((~vAddr & Mask) << 24))
		       & mem->mask),
		      0);
   else
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
      {
	 tr_write_int(mem->addressRegister, ~0, vAddr, 0);
	 tr_write_int(mem->dataRegister, ~0,
		      ((((~vAddr - 3) & Mask) |
			(((~vAddr - 2) & Mask) << 8) |
			(((~vAddr - 1) & Mask) << 16) |
			((~vAddr & Mask) << 24))
		       & mem->mask),
		      0);
      }  //  for (vAddr = 0; vAddr < mem->endVectorAddress; vAddr += mem->noVectPerWord)
}  //  static void wrDecr(memDiagArgsTpa *)

static void wrPatSel(memDiagArgsTpa * mem, int Mask)
{
   int32 vAddr;

   if (mem->bits.autoIncrement)
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
	 tr_write_int(mem->dataRegister, ~0,
		      ((((mem->Pat[(vAddr + 3) % mem->Sel]) & Mask) |
			(((mem->Pat[(vAddr + 2) % mem->Sel]) & Mask) << 8) |
			(((mem->Pat[(vAddr + 1) % mem->Sel]) & Mask) << 16) |
			(((mem->Pat[vAddr % mem->Sel]) & Mask) << 24))
		       & mem->mask),
		      0);
   else
      for (vAddr = mem->firstVectorAddress; vAddr < mem->endVectorAddress + 1; vAddr += mem->noVectPerWord)
      {
	 tr_write_int(mem->addressRegister, ~0, vAddr, 0);
	 tr_write_int(mem->dataRegister, ~0,
		      ((((mem->Pat[(vAddr + 3) % mem->Sel]) & Mask) |
			(((mem->Pat[(vAddr + 2) % mem->Sel]) & Mask) << 8) |
			(((mem->Pat[(vAddr + 1) % mem->Sel]) & Mask) << 16) |
			(((mem->Pat[vAddr % mem->Sel]) & Mask) << 24))
		       & mem->mask),
		      0);
      }  //  for (vAddr = 0; vAddr < mem->endVectorAddress; vAddr += mem->noVectPerWord)
}  //  static void wrPatSel(memDiagArgsTpa *)

static void wrVectMem(memDiagArgsTpa * mem, int Mask)
{
   if (mem->bits.allPin)
      tr_write_int(CBALL, ~0, 3, 0);

   if (mem->bits.autoIncrement)
   {
      tr_write_int(CBALL, ~0, 0xC, 0);
      tr_write_int(mem->addressRegister, ~0, mem->firstVectorAddress, 0);
   }  //  if (mem->bits.autoIncrement)

   switch (mem->Sel)
   {
   case 0:
      if (mem->Pat[0] == 0)
	 wrWalkingOnes(mem);
      else
	 wrWalkingZeros(mem);
      break;

   case 1:
      wrOnePat(mem);
      break;

   case 33:
      wrIncr(mem,Mask);
      break;

   case 34:
      wrDecr(mem,Mask);
      break;

   default:
      wrPatSel(mem,Mask);
      break;
   }  //  switch (mem->Sel)

   if (mem->bits.autoIncrement)
      tr_write_int(CBALL, ~0, 0x8, 0);
   if (mem->bits.allPin)
      tr_write_int(CBALL, ~0, 2,0);
}  //  static void WrVectMem()


