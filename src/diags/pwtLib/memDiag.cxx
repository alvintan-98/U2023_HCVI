/*****************************************************************************************

  Module : memDiag.cxx
  Purpose: A Single Memory Diagnostic, does one column -- Part of the memory diagnostics
  Author: Harrison Chu
  Date:  10/19/04

 *****************************************************************************************/



#include "memDiag.hxx"
#include "TesterApi.h" //for tester->DLog



void domemDiag(memDiagContext& Ctx) {memDiag MemDiag(Ctx); MemDiag.execute();}


// Constructor

memDiag::memDiag(memDiagContext& Ctx) : 
        ctx(Ctx), column(ctx.column), testResult(ctx.testResult[column]), 
        noOfMemoriesTested(ctx.noOfMemoriesTested[column]), 
        noOfFailedMemories(ctx.noOfFailedMemories[column]),
        patternSelection( ctx.patternSelection[column]), 
        useAllPinWrite(   ctx.useAllPinWrite[column]),
        present(          ctx.present),
        noDataElements(   ctx.noDataElements[column]),
        data_00(          ctx.data_00[column]),
        addressRegInfo(   ctx.addressRegInfo),
        writeDataRegInfo( ctx.writeDataRegInfo),
        readDataRegInfo(  ctx.readDataRegInfo),
        mask(             ctx.mask),
        pinIncrement(     ctx.pinIncrement),
        criteria(ctx.criteria), args(ctx.args), firstPin(ctx.firstPin),
        simulateErrors(ctx.simulateErrors) {};


// Execute Slow Memory Diagnostic for one column.
// format zero registers act like all pin writes but do not absolutely require the all pin
// write bit.  However, a format zero write data register will cause the all pin write bit
// to be set (simplification of interface only).
extern int UTL_GetFirstHsioResource();

void memDiag::execute() {
int     function;
int     pin;
boolean writeOnce      = useAllPinWrite || !writeDataRegInfo->format;
boolean useUniqueValue = !writeOnce && ctx.uniquePinMemWrite;
boolean tested;
char InfoBuf[256];

  breakOnFail = BreakOnFail::create();
  breakInTest = BreakInTest::create();

  criteria.displaySubTitle(*ctx.columnName);
  sprintf(InfoBuf,"Testing %s . \n", EV_NS(readDataRegInfo->name) );

  args.Sel	           = patternSelection;         
  args.bits.useMode        = memDiagArgsTpa::MemDiag;
  args.bits.allPin         = useAllPinWrite;           
  args.bits.simulateErrors = simulateErrors;
  args.bits.frmt_0         = !writeDataRegInfo->format;
  args.noDataElements      = noDataElements;
    
  criteria.dlog_printf("    %i <= address < %i\n", ctx.firstWordAddress, ctx.endWordAddress);

  displayPatternSelected();

  breakInTest->now(InfoBuf, "Before Loading Memory");

  for (function = ctx.loopStart; function < ctx.endLoop; function++) {

    if (function == ReadOperation) 
        {args.dataRegister = readDataRegInfo->regId; noOfMemoriesTested = 0;}
    else args.dataRegister = writeDataRegInfo->regId;

    args.bits.write = function == WriteOperation;
    
    for (pin = firstPin; pin < ctx.endPin; pin++) if (present[pin]) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (pin != firstPin && function == WriteOperation && writeOnce) break;

      args.bits.pin = pin;  args.uniqueValue   = useUniqueValue ? pin : 0;

	  if (!strcmp(ctx.BdName,"HSIO")){
		  UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
		  int inst = args.bits.pin + UTL_GetFirstHsioResource();
		  int slot, dPin;
		  utl->GetSlotAndChannel(inst, slot, dPin);

		  StiTesterApi* tester;
		  tester->DLog(0 , NULL, 0, 0, 0,  U_HEX32, NULL, slot, dPin+1);// Specify that pin is being tested
	  }
	  else
		  criteria.equal(args.bits.pin, (signed int) 0, (signed int) 0); // Specify that pin is being tested

      if (ctx.sendCommand(tested))
      {
         if(function == WriteOperation) breakInTest->now(InfoBuf, "Break After Write");
         else  breakInTest->now(InfoBuf, "Break After Read");
         noOfMemoriesTested++;
      }
      else if (tested)
      {
         if(function == WriteOperation) breakOnFail->now(InfoBuf, "Break After Write Fail");
         else  breakOnFail->now(InfoBuf, "Break After Read Fail");
         noOfMemoriesTested++;
         noOfFailedMemories++;}
      }
    }
  }



static const char* decompTitle[] = {"A Five",    "Decrement",   "Five A", 
                              "Increment", "Not Prime13", "Prime13"
                              };


void memDiag::displayPatternSelected() {
int i;
  
  switch (patternSelection) {
    
    case 33 :
    case 35 : criteria.dlog_printf("\n    %s Test using Incrementing Pattern.\n", 
                                                              EV_NS(readDataRegInfo->name));
              break;
    
    case 34 :
    case 36 : criteria.dlog_printf("\n    %s Test using Decrementing Pattern.\n", 
                                                              EV_NS(readDataRegInfo->name));
              break;
    
    case 1  : criteria.dlog_printf("\n    %s Test using Solid Pattern of 0x%08X.\n", 
                                              EV_NS(readDataRegInfo->name), data_00 & mask);
              break;
    
    case 2  : criteria.dlog_printf("\n    %s Test using Alternating Pattern of 0x%08X & "
                              "0x%08X.\n", 
                              EV_NS(readDataRegInfo->name), data_00 & mask, data_00 & mask
                              );
              break;

    case 100: case 101: case 102: case 103: case 104: case 105:

              criteria.dlog_printf("\n     %s Decompression Pattern\n", 
                                                       decompTitle[patternSelection % 100]);
              
              if (noDataElements) criteria.dlog_printf("\n");
              break;
    
    default : criteria.dlog_printf("\n    %s Test using %d Sequencing Patterns of:\n\n",
                                            EV_NS(readDataRegInfo->name), patternSelection);
    
              break;
    }
  
  for (i = 0; i < noDataElements; i++) 
                                      criteria.dlog_printf("      0x%08X\n", args.Pat[i] & mask);
  }
