//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: FreeListTrace.cxx
// Created: Apr 05, 2005
// Description:
//   The freelist trace feature provides the ability to produce a set of trace
//   records that track the sizes of all the free lists at every major shared memory
//   management event such as allocs/reallocs/frees/etc. The idea behind this was to
//   be able to graph and or analyze these free block statistics to aid in massaging
//   the free list structure. Unfortunately, it did not prove as useful as I had hoped.
//
//   The code below produces the trace file output when the feature is turned on. The
//   trace output can then be provided as the input file for analysis to the ART test
//   called AnalyzeFreeTraceData.as_tool which can produce graphable output (although
//   my experience is that it is way too  much data for any of the graphing tools
//   available) or a summary report. 
//

#include "FreeListTrace.hxx"
#include "DbgManagers.hxx"

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                            class FreeListTraceRecord
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
void FreeListTraceRecord::SetFreeListData(const ShmFreeManager *freeManager)
{
  for (int i = 0; i < ShmFreeList::NUM_BLOCK_SIZES; i++)
    numFreeBlocks[i] = freeManager->NumFreeBlocks(i);
}


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                            class FreeListTrace
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

const char* FreeListTrace::commandName = "ShmFreeListTrace";

ENVDebugOptionCallback FreeListTraceCallback(FreeListTrace::CommandName(),
                                             FreeListTrace::MakeFeature,
                                             FreeListTrace::Parse,
                                             FreeListTrace::Execute,
                                             FreeListTrace::HelpOptions,
                                             FreeListTrace::HelpDescription,
                                             FreeListTrace::HelpDetails,
                                             NULL,
                                             FreeListTrace::Shutdown,
                                             NULL,
                                             true
                                             );


static FreeListTrace *FeatureInstance = NULL;
bool FreeListTrace::MakeFeature(ENVDebugOptionData &)
{
  if (FeatureInstance == NULL)
    FeatureInstance = new FreeListTrace();

  return true;
}

void FreeListTrace::Shutdown()
{
  //
  // Note that final buffer flush is handled directly by DbgManagerData when it is
  // destructed. It cannot be done here because this is going to get called by the
  // destructor of the static ENVDebugOptionCallback instance and by then our shared
  // memory is gone.
  //
  
  if (FeatureInstance) {
    delete FeatureInstance;
    FeatureInstance = NULL;
  }
}


// FreeListTrace has no arguments. At present, no functions call this except for
// syntax check. So return false to any callers other than syntax check (if other
// functions think they need to call parse at some point then it probably means this
// function needs to be updated - the false will make sure it is at least looked at).
bool FreeListTrace::Parse( ENVDebugOptionData&, ENVDebugOptionParseMode mode )
{
  return( mode == OptionSyntaxCheck ? true : false );
}


EV_RefString FreeListTrace::HelpOptions()
{
  EV_RefString helpStr;
  return helpStr;
}


EV_RefString FreeListTrace::HelpDescription()
{
  EV_RefString helpStr("Turns on freelist trace output of all Shared Memory allocations and frees");
  return helpStr;
}


EV_RefString FreeListTrace::HelpDetails()
{
  EV_RefString cmdName(CommandName());
  
  return ("The freelist trace feature provides the ability to produce a set of trace "
          "records that track the sizes of all the free lists at every major shared "
          "memory management event such as allocs/reallocs/frees/etc.\n"
          "When this feature is enabled, trace data is stored internally and flushed to "
          "the trace file whenever the internal buffer is full and whenever the test "
          "program is unloaded. The " + cmdName + " command can also be executed "
          "at any time during the EnVision session and it will flush the buffer to "
          "the trace file. \n"
          "The trace file is written to ShmFreeListTrace.log in the user's synchro_sim "
          "log directory. "
          "This file can then be provided as the input file for analysis "
          "to the ART test AnalyzeFreeTraceData.as_tool which can produce either a "
          "summary report or reformat the data into a graphable output file. Note "
          "however that the latter is of limited use due to "
          "the fact that there is way too much data for any of the available graphing "
          "tools to present it in a usable way."
          );
}



FreeListTrace::FreeListTrace()
{
  RegisterAfterAllocate(DBG_AA_FTRACE);
  RegisterBeforeRelease(DBG_BRL_FTRACE);
  RegisterAfterRelease(DBG_ARL_FTRACE);
}


void FreeListTrace::AddTraceData(ShmTraceRecord::RecordType rtype, unsigned32 size)
{
  FreeListTraceRecord record(rtype, size, freeManager);
  DbgManagerData::Instance()->AddFreeListTraceData(record);
}


void FreeListTrace::AfterAllocate(ShmHeader *hdr, unsigned32)
{
  AddTraceData(ShmTraceRecord::MALLOC, hdr->GetFullSize());
}


void FreeListTrace::BeforeRelease(ShmHeader* hdr, bool calledForSplit)
{
  freeSize = hdr->GetFullSize();
  
  if (calledForSplit) {
    freeType = ShmTraceRecord::FREE_FOR_SPLIT;
  }
  else {
    freeType = ShmTraceRecord::FREE;

    ShmHeader *prevBlock = hdr->PreviousIfFree();
    if (prevBlock)
      AddTraceData(ShmTraceRecord::MERGE_PREV, prevBlock->GetFullSize());

    ShmHeader *nextBlock = hdr->NextIfFree();
    if (nextBlock)
      AddTraceData(ShmTraceRecord::MERGE_NEXT, nextBlock->GetFullSize());
  }
}


void FreeListTrace::AfterRelease()
{
  AddTraceData(freeType, freeSize);
}


bool FreeListTrace::Execute(ENVDebugOptionData &optionData)
{
  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "freelist trace");
  if (!enabled) {
    optionData.AppendError(output);
    return false;
  }

  const char* fileName = DbgManagerData::Instance()->FlushFreeListTraceTable();
  if (fileName == NULL)
    output.sprintf("\nThere were no entries in the freelist trace table.\n");
  else 
    output.sprintf("\nThe free list trace table has been written to:\n%s\n", fileName);

  optionData.AppendReport(output);
  
  return true;
}





