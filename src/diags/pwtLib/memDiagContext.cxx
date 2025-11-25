////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Harrison Chu
// Module: memDiagContext.hxx
// Created: October 19, 2004
// Description:
//             friend class of the memory diagnostics. Memory Diagnostic Test Method Context Block
//
// History:
//            10/19/04   -htc- Created.
//            2006/07/27 -mpb- SPR 109245  Fixed problem with findPinsPresent that was causing boards
//                             to be untested if there were gaps in between boards.
//
////////////////////////////////////////////////////////////////////////////////////


#include "memDiagContext.hxx"
#include "diagFindFile.hxx"
#include "TesterApi.h" //for tester->DLog

int whichType( char* board)
{
    int i;
    for (i = 0; i < (sizeof(BdNames)/sizeof(BdNames[0])); i++) {
       if (!strcmp(board,BdNames[i])) return i;
    }
    return 0;

}

memDiagContext::memDiagContext(const char* TestMethodName, VX6MemDiags& MD) :
  DiagContextBase(TestMethodName), md(MD),
  number_of_columns(             md.TestEnabled.GetNumOfElements()),
  head(                          ev_ts->TesterHWConfig.GetTestHead()),
  pinInfo(                       head, md.Pins),
  fullTest(                      md.TestMode == VX6MemDiags::FullReadCompare),
  useAllPinWrite(     (boolean*) md.UseAllPinWrite.GetArray()),
  uniquePinMemWrite(  (boolean*) md.UniquePinMemWrite.GetArray()),
  autoIncrement(                 md.AutoIncrement),
  noVectPerWord(                 md.NoVectPerWord ? md.NoVectPerWord : 1),
  majorCarrySpan(                md.MajorCarrySpan),
  PatternFile(                   md.PatternFile.GetArray()),
  TimingFile(                    md.TimingFile.GetArray()),
  PeriodStepEnable(  ((boolean*) md.PeriodStepEnable.GetArray())),
  PeriodStart(    ((tr_float_t*) md.PeriodStart.GetArray())),
  PeriodStop(     ((tr_float_t*) md.PeriodStop.GetArray())),
  PeriodStep(     ((tr_float_t*) md.PeriodStep.GetArray())),

  patternSelection((int*)        md.PatternSelection.GetArray()),

  noDataElements((int*) md.NoDataElements.GetArray()),

  data_00((int*) md.Data_00.GetArray()),        data_01((int*) md.Data_01.GetArray()),
  data_02((int*) md.Data_02.GetArray()),        data_03((int*) md.Data_03.GetArray()),
  data_04((int*) md.Data_04.GetArray()),        data_05((int*) md.Data_05.GetArray()),
  data_06((int*) md.Data_06.GetArray()),        data_07((int*) md.Data_07.GetArray()),
  data_08((int*) md.Data_08.GetArray()),        data_09((int*) md.Data_09.GetArray()),
  data_10((int*) md.Data_10.GetArray()),        data_11((int*) md.Data_11.GetArray()),
  data_12((int*) md.Data_12.GetArray()),        data_13((int*) md.Data_13.GetArray()),
  data_14((int*) md.Data_14.GetArray()),        data_15((int*) md.Data_15.GetArray()),
  data_16((int*) md.Data_16.GetArray()),        data_17((int*) md.Data_17.GetArray()),
  data_18((int*) md.Data_18.GetArray()),        data_19((int*) md.Data_19.GetArray()),
  data_20((int*) md.Data_20.GetArray()),        data_21((int*) md.Data_21.GetArray()),
  data_22((int*) md.Data_22.GetArray()),        data_23((int*) md.Data_23.GetArray()),
  data_24((int*) md.Data_24.GetArray()),        data_25((int*) md.Data_25.GetArray()),
  data_26((int*) md.Data_26.GetArray()),        data_27((int*) md.Data_27.GetArray()),
  data_28((int*) md.Data_28.GetArray()),        data_29((int*) md.Data_29.GetArray()),
  data_30((int*) md.Data_30.GetArray()),        data_31((int*) md.Data_31.GetArray()),

  testResult((tm_rslt*)           md.TestResult.GetArray()),
  noOfMemoriesTested((int*)       md.NumberOfMemoriesTested.GetArray()),
  noOfFailedMemories((int*)       md.NumberOfFailedMemories.GetArray()),
  firstWordAddress(               md.FirstWordAddress),
  endWordAddress(                 md.EndWordAddress),
  useInstalledForConfig(          md.UseInstalledForConfig),
  addressRegProtectBits(          md.AddressRegProtectBits), 
  writeProtectBits(               md.WriteProtectBits),
  mask(                           md.DataMask),
  pinIncrement(                   md.PinIncrement),
  idReg(                          md.MemBoardIDReg),
  PreExecMicroFlow( (BaseSymbol**) md.PreExecMicroFlow.GetArray()), 
  PostExecMicroFlow((BaseSymbol**) md.PostExecMicroFlow.GetArray()), 
  tpaIntfc(), args(*tpaIntfc.getArgsPtr()) 
{
   if (!findRegInfo(md.AddressRegister,   addressRegInfo))   addressRegInfo   = 0;
   if (!findRegInfo(md.WriteDataRegister, writeDataRegInfo)) writeDataRegInfo = 0;
   if (!findRegInfo(md.ReadDataRegister,  readDataRegInfo))  readDataRegInfo  = 0;
   removeQuotes(md.BoardName, BdName);

}



// Get register enum from name, kludging when the name is undefined to a register that will
// not cause a crash in the tpa server.
// Notify user of problem...

reg_names memDiagContext::findRegId(const char* name) {
reg_names reg = ::findRegId(name);

  if (reg == FIRST_REG) 
                       {reg = _TMTEST1; printf("Unable to translate register: '%s'\n", name);}
  return reg;
  }


// Determine target's memory range, either from the Test Object characteristics or from
// the configuration file.  Stores result in args Min and Max components and sets context
// block values firstWordAddress and endWordAddress.
//  Implicit argument:
//    args.addressRegister - register name that determines memory to be loaded.

void memDiagContext::determineTargetMemoryRange() {

  if (endWordAddress == 0 && firstWordAddress == 0)  {

    if (args.addressRegister == DPASTR) {
      firstWordAddress = ev_ts->UserConfig.DPM.min;  
      endWordAddress = (ev_ts->UserConfig.DPM.max + 1) / noVectPerWord;
      }
    
    else if (args.addressRegister == CPMPTR) {
      firstWordAddress = ev_ts->UserConfig.CPM.min; 
      endWordAddress = (ev_ts->UserConfig.CPM.max + 1) / noVectPerWord;
      }
    }

  args.firstVectorAddress = firstWordAddress * noVectPerWord;
  args.endVectorAddress   =   endWordAddress * noVectPerWord;
  args.noVectPerWord      = noVectPerWord;
  args.bits.autoIncrement = autoIncrement;
  majorCarrySpan          = (majorCarrySpan + 1) / 2; majorCarrySpan *= 2;
  if (!majorCarrySpan) majorCarrySpan = 32;
  args.majorCarrySpan     = majorCarrySpan * noVectPerWord;
  }


// Place true in present array for each pin that is present, false otherwise.
//
// The RdMemRegFmt and IDRegFmt determine the memories that are tested associated with the 
// registers listed in the arguments.
//
// The RdMemRegFmt is the distance in pins between the memories to be tested when non-zero.
// When RdMemRegFmt is zero there is one memory in the system associated with the registers.
//
// The value of IDRegFmt / RdMemRegFmt is the number of memories (pins) per board.  There 
// are two value that are interesting: 1, and any other positive integer.  The value, one,
// indicates that there is one memory associated with the registers.  Other positive values
// gives the number of memories associated with the registers.

void memDiagContext::findPinsPresent() {
reg_names BdIDReg = findRegId(md.MemBoardIDReg);
int type = whichType(BdName);
int i;

  for (i = 0; i < PinsPerTpa; i++) present[i] = FALSE;
  
  if (pinIncrement <= 0) // Only one instance available for S_TPA
  {
     firstPin = 0;
     endPin = 1;
     switch (type) {
        case 2:
           present[0] =  ev_ts->GetBdStatus(EVb_PECFX, ~0, i) == INSTALLED;
           break;
        case 3:
           present[0] =  ev_ts->GetBdStatus(EVb_PECFXHV, ~0, i) == INSTALLED;
           break;
        case 4:
           present[0] =  ev_ts->GetBdStatus(EVb_PECHS, ~0, i) == INSTALLED;
           break;
        case 5:
           present[0] =  ev_ts->GetBdStatus(EVb_PECFX2, ~0, i) == INSTALLED;
           break;  
        default: 
           present[0] = ev_ts->GetUserBdStatus(BdIDReg, head, 0) == INSTALLED;
           break;
     }
  }

  if (!md.UseInstalledForConfig)
  {
     //What we need here is present[x] = 1 for each instance (x) of the pinIncrement,
     //i.e. if there the card for 0 - 15 is installed and pinIncrement = 4 then the
     //values for present[0..3] will all be '1'.  Likewise, if the card for 16 - 31
     //is installed then the values for present[4..7] will all be '1'.
     //This is due to the fact that x is mulitplied by pinIncrement in the place
     //where this array is actually used (the result of the multipication is passed
     //to the datalogger as the tester channel).
     for (i = 0; i < PinsPerTpa; i += pinIncrement)
     {
        switch ( type){
           case 0:
              present[i] =  ( pinInfo.isFXAvailable(i) |
                              pinInfo.isHVAvailable(i) | 
                              pinInfo.isHSAvailable(i) |
                              pinInfo.isFX2Available(i));
              break;
           case 1:
              present[i] =  ( pinInfo.isFXAvailable(i) |
                              pinInfo.isHVAvailable(i) | 
                              pinInfo.isHSAvailable(i));
              break;
           case 2:
              present[i] =  pinInfo.isFXAvailable(i);
              break;
           case 3:
              present[i] =  pinInfo.isHVAvailable(i);
              break;
           case 4:
              present[i] =  pinInfo.isHSAvailable(i);
              break;
           case 5:
              present[i] =  pinInfo.isFX2Available(i);
              break;
           default: 
              present[i] = ev_ts->GetUserBdStatus(BdIDReg, head, 0) == INSTALLED;
              break;
        }     
     }
  }
  else // Use installed configuration
  {
     for (i = 0; i < PinsPerTpa; i += pinIncrement)
        switch ( type){
          case 2:
              present[i / pinIncrement] = (ev_ts->GetBdStatus(EVb_PECFX, ~0, i / PinsPerPex) == INSTALLED);
              break;
          case 3:
              present[i / pinIncrement] = (ev_ts->GetBdStatus(EVb_PECFXHV, ~0, i / PinsPerPex) == INSTALLED);
              break;
          case 4:
              present[i / pinIncrement] = (ev_ts->GetBdStatus(EVb_PECHS, ~0, i / PinsPerPex) == INSTALLED);
              break;
          case 5:
              present[i / pinIncrement] = (ev_ts->GetBdStatus(EVb_PECFX2, ~0, i / PinsPerPex) == INSTALLED);
              break;
          default: 
              present[i / pinIncrement] = (ev_ts->GetUserBdStatus(BdIDReg, head, i / PinsPerPex) == INSTALLED);
              break;    
        }  
  }

  //Calculate firstPin and endPin
  //NOTE: This is actually the first and last instance of whatever format
  //we are testing.  For example, when using testing a format 16 memory
  //the max endPin value will be 31 for a 512 pin system.
  for (i = 0; (i < PinsPerTpa) && !present[i]; i++) ;
  firstPin = i;

  for (i = PinsPerTpa - 1; (i >= 0) && !present[i]; i--) ;
  endPin   = (i + 1);
  }



void memDiagContext::patternToArgs() {
  args.Pat[ 0] = data_00[column];   args.Pat[ 1] = data_01[column];
  args.Pat[ 2] = data_02[column];   args.Pat[ 3] = data_03[column];
  args.Pat[ 4] = data_04[column];   args.Pat[ 5] = data_05[column];
  args.Pat[ 6] = data_06[column];   args.Pat[ 7] = data_07[column];
  args.Pat[ 8] = data_08[column];   args.Pat[ 9] = data_09[column];
  args.Pat[10] = data_10[column];   args.Pat[11] = data_11[column];
  args.Pat[12] = data_12[column];   args.Pat[13] = data_13[column];
  args.Pat[14] = data_14[column];   args.Pat[15] = data_15[column];
  args.Pat[16] = data_16[column];   args.Pat[17] = data_17[column];
  args.Pat[18] = data_18[column];   args.Pat[19] = data_19[column];
  args.Pat[20] = data_20[column];   args.Pat[21] = data_21[column];
  args.Pat[22] = data_22[column];   args.Pat[23] = data_23[column];
  args.Pat[24] = data_24[column];   args.Pat[25] = data_25[column];
  args.Pat[26] = data_26[column];   args.Pat[27] = data_27[column];
  args.Pat[28] = data_28[column];   args.Pat[29] = data_29[column];
  args.Pat[30] = data_30[column];   args.Pat[31] = data_31[column];
  }


extern "C" int32 MemoryDiagInTPA(void* SndMsg, void* RspMsg) ;
// Send Write and Read Commands
// Succeeds if test was performed and test was successful, else fails.  Tested is false when 
// no tests are performed

//   Note:  rpc only returns non-zero on read commands
extern int UTL_GetFirstHsioResource();

boolean memDiagContext::sendCommand(boolean& tested) {
MemoryRslts  res ;
MemoryRslts*  rslts=&res ;
boolean       success = tpaIntfc.rpc(&rslts); 
int           i;
FailDesc*     desc;
unsigned int addr;
 
  tested = rslts->Tests != 0;

  if (!success) {

    for (i = 0; i < rslts->noEntries; i++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
    
      desc = &rslts->desc[i]; addr = desc->failAddr;
	  
	  if (!strcmp(BdName,"HSIO")){
		  char comment[256];
		  sprintf(comment,"Address: 0x%x", addr);

		  UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
		  int inst =  desc->failPin + UTL_GetFirstHsioResource();
		  int slot, dPin;
		  utl->GetSlotAndChannel(inst, slot, dPin);
		  StiTesterApi* tester;
		  tester->DLog(0 , NULL, (int)desc->failValue, (int)desc->expected, (int)desc->expected, U_HEX32, comment, slot, dPin+1);
	  }
	  else
		  criteria.equal(desc->failPin, addr, desc->failValue, desc->expected);
	}
  }
  
  tpaIntfc.releaseRspMsg(); return success;
}

