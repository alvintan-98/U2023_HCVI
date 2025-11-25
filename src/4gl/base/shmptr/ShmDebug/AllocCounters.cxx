//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: AllocCounters.cxx
// Created: Jan 25, 2005
// Description:
//   This debug feature maintains a count of all shared memory drefs, allocations,
//   reallocations and frees. It also counts the number of free block splits and
//   merges, and the number of free list inserts, removes and maximum entries. Its
//   report feature will also optionally walk shared memory and compare the
//   allocated/free blocks it counts to the counts it maintained.
//

#include "AllocCounters.hxx"
#include "DbgManagers.hxx"


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                            class AllocCounters
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
const char* AllocCounters::commandName = "ShmCounters";


ENVDebugOptionCallback AllocCountersCallback(AllocCounters::CommandName(),
                                             AllocCounters::MakeFeature,
                                             AllocCounters::Parse,
                                             AllocCounters::Report,
                                             AllocCounters::HelpOptions,
                                             AllocCounters::HelpDescription,
                                             AllocCounters::HelpDetails,
                                             NULL,
                                             AllocCounters::Shutdown,
                                             NULL,
                                             true
                                             );


static AllocCounters *FeatureInstance = NULL;
bool AllocCounters::MakeFeature(ENVDebugOptionData&)
{
  if (FeatureInstance == NULL) FeatureInstance = new AllocCounters();
  return true;
}


void AllocCounters::Shutdown()
{
  if (FeatureInstance) {
    delete FeatureInstance;
    FeatureInstance = NULL;
  }
}


EV_RefString AllocCounters::HelpOptions()
{
  return "[SanityCheck]";
}


EV_RefString AllocCounters::HelpDescription()
{
  return "Turns on counting of Shared Memory drefs, allocations, frees, etc.";
}


EV_RefString AllocCounters::HelpDetails()
{
  EV_RefString cmdName(CommandName());
  return ("When this feature is enabled, a count is maintained of all major shared "
          "memory events. This includes a count of the drefs, allocs, reallocs "
          "(including realloc-in-place), frees, splits, merges, freelist "
          "inserts/removes and max/current free list entries.\n"
          "Executing the " + cmdName +
          " command will then print a summary report of each of these counters.\n" +
          ENVDebugOptionCallback::OptLine +
          "SanityCheck Specifying this optional argument when the report is generated "
          "will result walking shared memory, counting all the allocated/free blocks "
          "and checking these values against the allocation counters."
          );
}


AllocCounters::AllocCounters()
  : beforeReallocHeader(NULL), sanityCheck(false), updateFreeCounts(false)
{
  RegisterBeforeDref(DBG_BD_COUNT);
  RegisterBeforeAllocate(DBG_BA_COUNT);
  RegisterAfterAllocate(DBG_AA_COUNT);
  RegisterBeforeReallocate(DBG_BR_COUNT);
  RegisterAfterReallocate(DBG_AR_COUNT);
  RegisterBeforeRelease(DBG_BRL_COUNT);
  RegisterAfterRelease(DBG_ARL_COUNT);
}


void AllocCounters::BeforeDref(ShmSegmentKey, ShmSegmentOffset)
{
  DbgManagerData::Instance()->IncDrefCount();
}


void AllocCounters::BeforeAllocate(shmptr&, unsigned32)
{
  DbgManagerData::Instance()->IncAllocCount();
}


void AllocCounters::AfterAllocate(ShmHeader *, unsigned32)
{
  DbgManagerData::Instance()->UpdateFreeListCounts(freeManager);
}


void AllocCounters::BeforeReallocate(ShmHeader *hdr, unsigned32 newSize)
{
  // do not count this if the current size is already big enough
  if (hdr->GetBlockSize() < newSize) {
    beforeReallocHeader = hdr;
    DbgManagerData::Instance()->IncReallocCount();
  }
  else
    beforeReallocHeader = NULL;
}

void AllocCounters::AfterReallocate(ShmHeader *hdr)
{
  if (beforeReallocHeader == hdr)
    DbgManagerData::Instance()->IncReallocInPlaceCount();
}

void AllocCounters::BeforeRelease(ShmHeader *hdr, bool calledForSplit)
{
  if (calledForSplit)
    DbgManagerData::Instance()->IncSplitCount();
  else if (!hdr->IsAllocated())
    // this is an error condition checked only by the ShmAssert feature
    return;
  else {
    DbgManagerData::Instance()->IncFreeCount();

    // if the adjacent blocks are free, then ReleaseBlock will merge the blocks
    // so increment the merge count
    ShmHeader *nextBlock = hdr->NextIfFree();
    if (nextBlock) DbgManagerData::Instance()->IncMergeCount();     

    ShmHeader *prevBlock = hdr->PreviousIfFree();
    if (prevBlock) DbgManagerData::Instance()->IncMergeCount();

    updateFreeCounts = true;
  }
}


void AllocCounters::AfterRelease()
{
  if (updateFreeCounts) {
    DbgManagerData::Instance()->UpdateFreeListCounts(freeManager);
    updateFreeCounts = false;
  }
}


bool AllocCounters::Parse(ENVDebugOptionData &optionData,
                          ENVDebugOptionParseMode parseMode)
{
  bool status = true;
  const char *arg = optionData.GetArg();
  if (arg && strcmp(arg, "SanityCheck") == 0) {
    if (parseMode == OptionExecute) {
      if (FeatureInstance)
        FeatureInstance->sanityCheck = true;
      else {
        optionData.AppendError("Cannot turn on 'SanityCheck' report option, ");
        optionData.AppendError(" cannot locate the AllocCounters Instance");
        status = false;
      }
    }
    else if (parseMode == OptionStartup) {
      optionData.AppendError("SanityCheck is not a valid Startup option to ");
      optionData.AppendError(CommandName());
      status = false;
    }
    // else OptionSyntaxCheck ok
    
    optionData.IncArg();
  }
  return status;
}


bool AllocCounters::Report(ENVDebugOptionData &optionData)
{
  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "allocation counters");
  
  if (!enabled)
    optionData.AppendError(output);
  else {

    DbgManagerData *data = DbgManagerData::Instance();
    output.concatSprintf("\nNumber of drefs: %u\n", data->DrefCount());
    output.concatSprintf("Number of allocs (includes allocs done for realloc): %u\n", 
                         data->AllocCount());
    output.concatSprintf("Number of reallocs (includes reallocs-in-place): %u\n", 
                         data->ReallocCount());
    output.concatSprintf("Number of reallocs in place: %u\n",
                         data->ReallocInPlaceCount());
    output.concatSprintf("Number of frees: %u\n", data->FreeCount());
    output.concatSprintf("Number of splits: %u\n", data->SplitCount());
    output.concatSprintf("Number of merges: %u\n", data->MergeCount());
    output.concatSprintf("Number of freelist inserts: %u(small), %u(large), %u(master)\n",
                         data->NumFreeListInserts(ShmFreeList::SMALL),
                         data->NumFreeListInserts(ShmFreeList::LARGE),
                         data->NumFreeListInserts(ShmFreeList::MASTER));
    output.concatSprintf("Number of freelist removes: %u(small), %u(large), %u(master)\n",
                         data->NumFreeListRemoves(ShmFreeList::SMALL),
                         data->NumFreeListRemoves(ShmFreeList::LARGE),
                         data->NumFreeListRemoves(ShmFreeList::MASTER));
    output.concatSprintf("Maximum freelist entries: %u(small), %u(large), %u(master)\n",
                         data->MaxFreeListEntries(ShmFreeList::SMALL),
                         data->MaxFreeListEntries(ShmFreeList::LARGE),
                         data->MaxFreeListEntries(ShmFreeList::MASTER));
    output.concatSprintf("Maximum freelist entries: %u(small), %u(large), %u(master)\n",
                         data->MaxFreeListEntries(ShmFreeList::SMALL),
                         data->MaxFreeListEntries(ShmFreeList::LARGE),
                         data->MaxFreeListEntries(ShmFreeList::MASTER));

    DbgFreeManager *freeMgr = ShmDebugFeature::FreeManager();
    output.concatSprintf("Current freelist entries: %u(small), %u(large), %u(master)\n",
                         freeMgr->NumFreeBlocks(ShmFreeList::SMALL),
                         freeMgr->NumFreeBlocks(ShmFreeList::LARGE),
                         freeMgr->NumFreeBlocks(ShmFreeList::MASTER));

    Parse(optionData, OptionExecute);
    if (FeatureInstance  &&  FeatureInstance->sanityCheck) {
      // this is a one time option - turn it off so that if we get called again we
      // won't count the blocks again unless asked to
      FeatureInstance->sanityCheck = false;

      unsigned32 blocksOnFreeList = freeManager->TotalFreeBlocks();

      unsigned32 allocBlocks = 0;
      unsigned32 freeBlocks = 0;
      ShmBlockIterator iter(SegmentManager());
      for (ShmHeader *hdr = iter.Block(); hdr != NULL; ++iter, hdr = iter.Block()) {
        if (hdr->IsAllocated())
          allocBlocks++;
        else
          freeBlocks++;
      }
      
      const char *succeeded = "succeeded";
      const char *failed = "failed";
      const char *equal = "equal";
      const char *notEqual = "not equal";
      bool allocSucceeded = true;
      bool freeSucceeded  = true;
      if (data->AllocCount() - data->FreeCount() != allocBlocks)
        allocSucceeded = false;
      if (freeBlocks != blocksOnFreeList)
        freeSucceeded = false;
      
      output.concatSprintf("\nSanity check %s:\n",
                           allocSucceeded && freeSucceeded ? succeeded : failed);
      output.concatSprintf("Number of allocated blocks: %u\nNumber of free blocks: %u\n",
                           allocBlocks, freeBlocks);
      output.concatSprintf
        ("allocs - frees = %u, this is %s to the count of allocated blocks\n",
         data->AllocCount() - data->FreeCount(), allocSucceeded ? equal : notEqual);

      output.concatSprintf
        ("Blocks on the freelist = %u, is %s to the count of free blocks\n",
         blocksOnFreeList, freeSucceeded ? equal : notEqual);
    }
  
    optionData.AppendReport(output);
  }

  return enabled;
}

