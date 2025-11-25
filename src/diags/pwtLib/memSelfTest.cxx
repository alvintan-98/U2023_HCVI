/*****************************************************************************************

  Module : memSelfTest.hxx
  Purpose: Self Test Memory -- Part of the memory diagnostics
  Author: Harrison Chu
  Date:  10/19/04

 *****************************************************************************************/


#include "memSelfTest.hxx"
#include "diagLoaders.hxx"
#include "diagRunPattern.hxx"
#include "diagFindFile.hxx"



void domemSelfTest(memDiagContext& Ctx) 
                                          {memSelfTest memDiag(Ctx); memDiag.execute();}


// Constructor

memSelfTest::memSelfTest(memDiagContext& Ctx) : 

  ctx(Ctx),                 column(ctx.column), head(ctx.head),
  firstPin(ctx.firstPin),   endPin(ctx.endPin), present(ctx.present),
  
  addressRegInfo(  ctx.addressRegInfo),
  writeDataRegInfo(ctx.writeDataRegInfo),
  readDataRegInfo( ctx.readDataRegInfo),

  testResult(ctx.testResult[column]),
  noOfMemoriesTested(ctx.noOfMemoriesTested[column]),     
  noOfFailedMemories(ctx.noOfFailedMemories[column]),
  criteria(ctx.criteria), args(ctx.args),
  endWordAddress(ctx.endWordAddress)
{
  removeQuotes(ctx.PatternFile[column], PatternFile);
  removeQuotes(ctx.TimingFile[column],  TimingFile);
}



// Execute one column of self test

void memSelfTest::execute() {
reg_names targetMemory = writeDataRegInfo->regId;
int       pin;
char InfoBuf[256];

  breakOnFail = BreakOnFail::create();
  breakInTest = BreakInTest::create();

  criteria.displaySubTitle(*ctx.columnName);
  sprintf(InfoBuf,"Selftest. \n");
  criteria.dlog_printf("    %i <= address < %i\n", ctx.firstWordAddress, ctx.endWordAddress);

  displayPatternSelected();

  breakInTest->now(InfoBuf, "Before Loading Memory");

  clearInstMemory();
  loadTargetMemory(targetMemory);

  if (targetMemory == FACPM) loadTargetMemory(FADPM);

  breakInTest->now(InfoBuf, "After Loading Memory");

  if (!loadPattern()) return;

  ctx.findPinsPresent();

  if (args.bits.allPin) oneSelfTest(-1);
  
  else for (pin = firstPin; pin < endPin; pin++) if (present[pin]) oneSelfTest(pin);

  reportFailures();
  }


// Clear instruction memory and set Step Dpm in all of Cpm memory

void memSelfTest::clearInstMemory() {
memDiagTpaPort  memory;
int                noCpmVectors = ev_ts->UserConfig.CPM.max + 1;

  memory.set(0, DPAIM0, 0, endWordAddress);
  memory.set(0, DPAIM1, 0, endWordAddress);
  memory.set(0, IGINS,  0, noCpmVectors);               // Next memories have 1 vector per
  memory.set(0, IGDAT,  0, noCpmVectors);               // word.

//  memory.set(StepDpmInstruction, DPACM, 0, noCpmVectors);
  memory.set(0, DPACM, 0, endWordAddress);
  }



// Load the memory given by its data register name from min to max with the pattern given
// by the Test Object in the eva file.  When the data register name is not the same as the
// last one loaded, then the pointer mask and "protect" (ored into result of mask) is
// chosen from the table (if an entry exists).

typedef struct {
reg_names name;                     // Data Register name
reg_names addr;                     // Address Register name
int32     mask;                     // Mask (& Mask) used with write register data
int32     protectBits;              // Write Protect Bits for register (or into value)
int       type;                     // Board type
memDiagArgsTpa::UseMode   load;     // Load type
} MemoryAttributes;

MemoryAttributes memAttr[] = {{FADPM, DPASTR,    0x3f3f3f3f,          0, 0, memDiagArgsTpa::PatternLoad},
                              {FADPM, DPASTR,    0x3f3f3f3f,          0, 1, memDiagArgsTpa::PatternLoad},
                              {FADPM, DPASTR,    0x3f3f3f3f,          0, 2, memDiagArgsTpa::PatternLoad},
                              {FADPM, DPASTR,    0x3f3f3f3f,          0, 3, memDiagArgsTpa::PatternLoad},
                              {FADPM, DPASTR,    0x3f3f3f3f,          0, 4, memDiagArgsTpa::PatternLoad},
                              {FADPM, DPASTR,    0x77777777,          0, 5, memDiagArgsTpa::PatternLoadHD},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 0, memDiagArgsTpa::PatternLoad},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 1, memDiagArgsTpa::PatternLoad},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 2, memDiagArgsTpa::PatternLoad},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 3, memDiagArgsTpa::PatternLoad},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 4, memDiagArgsTpa::PatternLoad},
                              {FACPM, CPMPTR_D2, 0x3f3f3f3f, 0x40404040, 5, memDiagArgsTpa::PatternLoad}
                              };
#define NUM_MEMATTR  (sizeof(memAttr)/sizeof(memAttr[0])) 

void memSelfTest::loadTargetMemory(reg_names memReg) {
int               i;
MemoryAttributes* p;
boolean           tested;

  if (memReg != args.dataRegister)
    for (i = 0; i < NUM_MEMATTR; i++) 
       if ((memAttr[i].name == memReg) && (memAttr[i].type == whichType(ctx.BdName)))
       {
          p = &memAttr[i]; args.addressRegister = p->addr; args.mask = p->mask; 

          args.writeProtectBits = p->protectBits; args.bits.useMode = p->load;
          
          break;
       }

  args.dataRegister       = memReg;               
  args.Sel	          = ctx.patternSelection[column];
  args.bits.write         = TRUE;       
  args.bits.allPin        = ctx.useAllPinWrite[column];
  args.bits.autoIncrement = ctx.autoIncrement;
  args.noVectPerWord      = ctx.noVectPerWord;
  args.noDataElements     = ctx.noDataElements[column];

  ctx.sendCommand(tested);
  }


// get pattern name from test column title
// returns true if column name is appropriate, else return false

boolean memSelfTest::loadPattern() {
DiagLoaders        load;

 
  if (!load.both(PatternFile, &ctx.pinInfo, TimingFile, whichType(ctx.BdName))) return FALSE;

  return TRUE;
  }



// Do one self test on pin, where -1 means all pins, otherwise pin is the pin number.

void memSelfTest::oneSelfTest(int pin) {
int           allPins = pin < 0;
int           pinNo   = pin < 0 ? 0 : pin;
DiagNormalRun run(ctx.PreExecMicroFlow[column], ctx.PostExecMicroFlow[column]);

  if (allPins) allPinWrite();                                   // All Pin Write on
                          
  PatiSelfTestOn();                                             // PATTI self test mode on

  tr_write_int(FAFMTMD, ~pinNo, ForceOff, 0);                   // Force IO off and data lo

  if (allPins) allPinWriteOff();                                // All Pin Write off

  run.headX= head;
  
  run.start(0x10000);

  if (allPins) allPinWrite();                                   // All Pin Write on
  
  PatiSelfTestOff();
   
  tr_write_int(FAFMTMD, ~pinNo,  ForceNorm, 0);                 // No forcing

  if (allPins) allPinWriteOff();                                // All Pin Write off
  }


// The fail bit is dependent on the bottom 2 bits of the pin address.  Therefore the index
// into the failBit table is the bottom two bits of the pin address and the content is the
// mask that determines if the pin failed.

int failBit[4] = {0x10000, 0x20000, 0x40000, 0x80000};


void memSelfTest::reportFailures() {
int     pin;
int     pstt;
boolean rslt = TRUE;

  criteria.setTarget(0);

  for (pin = firstPin; pin < endPin; pin++) if (present[pin]) {

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    pstt = tr_read_int(head+1, _PSTT4, ~pin, 0);

    if (!criteria.equal(pin, pstt & failBit[pin & 3])) {
      
      BreakOnFail::create()->now("After failure.", "Self Test Memory");
      
      rslt = FALSE; 
      }
    
    noOfMemoriesTested++;     if (!rslt) {noOfFailedMemories++; rslt = TRUE;}
    }
  }

void memSelfTest::displayPatternSelected() {
int i;
  
  switch (ctx.patternSelection[column]) {
    
    case 33 :
    case 35 : criteria.dlog_printf("\n    %s Test using Incrementing Pattern.\n", 
                                                              EV_NS(readDataRegInfo->name));
              break;
    
    case 34 :
    case 36 : criteria.dlog_printf("\n    %s Test using Decrementing Pattern.\n", 
                                                              EV_NS(readDataRegInfo->name));
              break;
    
    case 1  : criteria.dlog_printf("\n    %s Test using Solid Pattern of 0x%08X.\n", 
                                              EV_NS(readDataRegInfo->name), ctx.data_00[column] & ctx.mask);
              break;
    
    case 2  : criteria.dlog_printf("\n    %s Test using Alternating Pattern of 0x%08X & "
                              "0x%08X.\n", 
                              EV_NS(readDataRegInfo->name), ctx.data_00[column] & ctx.mask, ctx.data_00[column] &ctx. mask
                              );
              break;

    
    default : criteria.dlog_printf("\n    %s Test using %d Sequencing Patterns of:\n\n",
                                            EV_NS(readDataRegInfo->name), ctx.patternSelection[column]);
    
              break;
    }
  
  for (i = 0; i < ctx.noDataElements[column]; i++) 
                                      criteria.dlog_printf("      0x%08X\n", args.Pat[i] & ctx.mask);
  }

