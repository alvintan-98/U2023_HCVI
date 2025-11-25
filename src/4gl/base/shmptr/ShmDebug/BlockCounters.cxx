//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: BlockCounters.cxx
// Created: Feb 15, 2005
// Description:
//   This debug feature walks shared memory collecting and reporting on the total
//   number of allocated and free shared memory blocks. It also correlates these
//   results with the shared memory free lists, i.e. it does sanity checks.
//


#include <envdebug/ENVDebugOption.hxx>

#include "../ShmFreeManager.hxx"
#include "../ShmSegmentManager.hxx"

const int SmallListSize = 128;
const int LargeListSize = 128;
// worst case 16MB segment 16777216 - 33792/256=65404
// size 33792 should be in index 1
const int MasterListSize = 66000;

class BlockCounter {

private:

  unsigned32 smallCount[SmallListSize];
  unsigned32 largeCount[LargeListSize];
  unsigned32 masterCount[MasterListSize];
  
  unsigned32 smallAlign;
  unsigned32 largeAlign;
  unsigned32 masterAlign;

  unsigned32 smallBoundary;
  unsigned32 largeBoundary;

  unsigned32 totalSmallBytes;
  unsigned32 totalSmallBlocks;
  unsigned32 totalLargeBytes;
  unsigned32 totalLargeBlocks;
  unsigned32 totalMasterBytes;
  unsigned32 totalMasterBlocks;
  
  unsigned32 totalAllocatedBytes;
  unsigned32 totalUnallocatedBytes;
  unsigned32 totalAllocatedBlocks;
  unsigned32 totalUnallocatedBlocks;

  static bool verboseMode;
  
  void PrintList(EV_RefString&, unsigned32 *list, int listLen,
                 int smallestBlock, int align);
  
public:
  BlockCounter();

  void ResetCounts();
  void CountBlocks();
  
  void PrintReport(EV_RefString&);
  
  static bool Report(ENVDebugOptionData &);
  static bool Parse( ENVDebugOptionData&, ENVDebugOptionParseMode );

  // this is the command name followed by its options
  static EV_RefString HelpOptions();

  // this is a brief description of the command 
  static EV_RefString HelpDescription();

  // this is a full man page
  static EV_RefString HelpDetails();
};


bool BlockCounter::verboseMode = false;


// this is not a feature that needs to be created or do anything at runtime
// so there's just an execute function that counts the blocks and prints the report
// but there is no need for either a startup or shutdown function
static const char *CommandName = "ShmCountBlocks";
ENVDebugOptionCallback BlockCounterCallback(CommandName,
                                            NULL,
                                            BlockCounter::Parse,
                                            BlockCounter::Report,
                                            BlockCounter::HelpOptions,
                                            BlockCounter::HelpDescription,
                                            BlockCounter::HelpDetails,
                                            NULL,
                                            NULL
                                            );


EV_RefString BlockCounter::HelpOptions()
{
  return "[verbose]";
}


EV_RefString BlockCounter::HelpDescription()
{
  return "Walks Shared Memory and counts the number of each allocated block size";
}


EV_RefString BlockCounter::HelpDetails()
{
  EV_RefString cmdName(CommandName);
  
  return ("This debug feature does not need to be enabled - it can be executed at "
          "anytime during the EnVision session.\n"
          "When the " + cmdName + " command is executed, it walks shared memory "
          "collecting and reporting on the total number of allocated and free shared "
          "memory blocks. It also does sanity checks that correlate these results "
          "with the shared memory free lists.\n" +
          ENVDebugOptionCallback::OptLine +
          "verbose If the verbose option is given, then the report will also include "
          "the count of each allocated block size, and the address and "
          "size of each free block."
          );
}


bool BlockCounter::Parse(ENVDebugOptionData &optionData, ENVDebugOptionParseMode mode)
{
  const char *arg = optionData.GetArg();
  if (arg  &&  strcmp(arg, "verbose") == 0) {
    optionData.IncArg();

    if (mode != OptionSyntaxCheck)
      verboseMode = true;
  }
  
  return true;
}


BlockCounter::BlockCounter()
{
  smallAlign = ShmFreeList::SmallFreeListAlignment();
  largeAlign = ShmFreeList::LargeFreeListAlignment();
  masterAlign = ShmFreeList::MasterFreeListAlignment();

  smallBoundary = ShmFreeList::SmallFreeListBoundary();
  largeBoundary = ShmFreeList::LargeFreeListBoundary();

  ResetCounts();
}


void BlockCounter::ResetCounts()
{
  totalSmallBytes = 0;
  totalSmallBlocks = 0;
  totalLargeBytes = 0;
  totalLargeBlocks = 0;
  totalMasterBytes = 0;
  totalMasterBlocks = 0;
  
  totalAllocatedBytes = 0;
  totalUnallocatedBytes = 0;
  totalAllocatedBlocks = 0;
  totalUnallocatedBlocks = 0;
  
  memset(smallCount, 0, sizeof(smallCount));
  memset(largeCount, 0, sizeof(largeCount));
  memset(masterCount, 0, sizeof(masterCount));
}


void BlockCounter::CountBlocks()
{
  ResetCounts();
  
  ShmBlockIterator iter((ShmSegmentManager*)BaseSegmentManager::Instance());
  for (ShmHeader *hdr = iter.Block(); hdr != NULL; ++iter, hdr = iter.Block()) {

    // make sure the header is valid, otherwise stop iterating
    if (!hdr->Validate()) {
      EV_RefString msg;
      hdr->DebugDump(&msg);
      printf("\n\nFailure: found invalid header in segment %d...,\n %s\n",
             iter.GetSegmentNumber(), msg.getSafeString());
      break;
    }
    
    unsigned32 size = hdr->GetFullSize();
    if (hdr->IsAllocated()) {
      totalAllocatedBlocks++;
      totalAllocatedBytes += size;

      if (size < smallBoundary) {
        int index = size/smallAlign;
        if (index < SmallListSize) {
          smallCount[index]++;
          totalSmallBytes += size;
          totalSmallBlocks++;
        }
        else
          printf("Failure: index %d into small list for size %u is too big\n",
                 index, size);
      }
      else if (size < largeBoundary) {
        int index = (size - smallBoundary)/largeAlign;
        if (index < LargeListSize) {
          largeCount[index]++;
          totalLargeBytes += size;
          totalLargeBlocks++;
        }
        else
          printf("Failure: index %d into large list for size %u is too big\n",
                 index, size);
      }
      else {
        int index = (size - largeBoundary)/masterAlign;
        if (index < MasterListSize) {
          masterCount[index]++;
          totalMasterBytes += size;
          totalMasterBlocks++;
        }
        else
          printf("Failure: index %d into master list for size %u is too big\n",
                 index, size);
      }
    }
    else {
      totalUnallocatedBlocks++;
      totalUnallocatedBytes += size;
    }
  }
}


void BlockCounter::PrintList(EV_RefString &out, unsigned32 *list, int listLen,
                             int smallestBlock, int align)
{
  bool first = true;
  for (int i = 1; i < listLen; i++) {
    if (list[i] > 0) {
      if (first) {
        out.concatSprintf("  Block Size     Number of Blocks\n");
        first = false;
      }
      int size = smallestBlock + (i * align);
      out.concatSprintf("%10d%20d\n", size, list[i]);
    }
  }
}


void BlockCounter::PrintReport(EV_RefString &out)
{
  // first print the allocated blocks by size (small, large, master)
  // only print list details in verbose mode
  out.concatSprintf("\nSmall Block Allocations: Num Blocks = %u, Num Bytes = %u\n",
                    totalSmallBlocks, totalSmallBytes);
  if (verboseMode) PrintList(out, smallCount, SmallListSize, 0, smallAlign);

  
  out.concatSprintf("%sLarge Block Allocations: Num Blocks = %u, Num Bytes = %u\n",
                    verboseMode ? "\n\n" : "",
                    totalLargeBlocks, totalLargeBytes);
  if (verboseMode) PrintList(out, largeCount, LargeListSize, smallBoundary, largeAlign);

  
  out.concatSprintf("%sMaster Block Allocations: Num Blocks = %u, Num Bytes = %u\n",
                    verboseMode ? "\n\n" : "",
                    totalMasterBlocks, totalMasterBytes);
  if (verboseMode) PrintList(out, masterCount, MasterListSize, largeBoundary, masterAlign);

  // print the number and size of the free blocks
  // again, only print list details in verbose mode
  if (verboseMode) {
    out.concatSprintf("\n\n");
    BaseFreeManager::Instance()->PrintFreeBlocks(&out);
    out.concatSprintf("\n\n");
  }
  BaseFreeManager::Instance()->PrintStats(&out);

  out.concatSprintf("\nTotal Allocated: Num Blocks = %u, Num Bytes = %u\n",
                    totalAllocatedBlocks, totalAllocatedBytes);

  out.concatSprintf("Total Free: Num Blocks = %u, Num Bytes = %u\n\n",
                    totalUnallocatedBlocks, totalUnallocatedBytes);

  
  // all of the rest of this is sanity checks
  bool sanityOK = true;

  // I don't see how this can ever fail but I'm checking it anyway
  unsigned32 allocatedBytesInLists =
    totalSmallBytes + totalLargeBytes + totalMasterBytes;
  if (allocatedBytesInLists != totalAllocatedBytes) {
    out.concatSprintf("Sanity Check Failure: \nTotal bytes counted in lists"
                      "by size (%u) does not match total counted overall (%u)\n",
                      allocatedBytesInLists, totalAllocatedBytes);
    sanityOK = false;
  }


  // make sure the allocated count matches the difference between mapped memory and
  // the count in the free lists
  unsigned32 memMapped = BaseSegmentManager::Instance()->TotalMemoryMapped();
  unsigned32 bytesInFreeLists = BaseFreeManager::Instance()->TotalFreeBytes();
  unsigned32 totalBytesComputed = memMapped - bytesInFreeLists;
  
  if (totalAllocatedBytes != totalBytesComputed) {
    out.concatSprintf("Sanity Check Failure: \nTotal Allocated Bytes counted (%u)"
                      "does not match total computed (%u)\n",
                      totalAllocatedBytes, totalBytesComputed);
    sanityOK = false;
  }

  // make sure the total free bytes counted matches what is in the free lists
  if (totalUnallocatedBytes != bytesInFreeLists) {
    out.concatSprintf("Sanity Check Failure: \nTotal Free Bytes counted (%u)"
                      "does not match total in free lists (%u)\n",
                      totalUnallocatedBytes, bytesInFreeLists);
    sanityOK = false;
  }

  if (sanityOK)
    out.concatSprintf("Sanity Checks All Succeeded!!\n\n");
}


bool BlockCounter::Report(ENVDebugOptionData &optionData)
{
  BlockCounter counter;
  counter.CountBlocks();

  Parse(optionData, OptionExecute);

  EV_RefString output;
  counter.PrintReport(output);

  // verbose is a one time option - reset it for the next call
  verboseMode = false;
  
  optionData.AppendReport(output);

  return true;
}

