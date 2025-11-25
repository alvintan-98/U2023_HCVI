////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      Assert.cxx
// Created:     Dec 27, 2004
//
// Description:
//   This debug feature turns the Shared Memory Manager's error checking Asserts.
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 12/27/04   jt   Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************


#include "Assert.hxx"
#include "DbgManagers.hxx"


//////////////////////////////////////////////////
//
// This sets up the feature in the debug option table
//
const char* Assert::commandName = "ShmAssert";

ENVDebugOptionCallback AssertCallback( Assert::CommandName(),
                                       Assert::MakeFeature,
                                       Assert::Parse,
                                       Assert::Report,
                                       Assert::HelpOptions,
                                       Assert::HelpDescription,
                                       Assert::HelpDetails,
                                       NULL,
                                       Assert::Shutdown,
                                       NULL,
                                       true
                                       );

static Assert *instance = NULL;
bool Assert::MakeFeature(ENVDebugOptionData&)
{
  if (instance == NULL) instance = new Assert();
  return true;
}


void Assert::Shutdown()
{
  if (instance) {
    delete instance;
    instance = NULL;
  }
}


// Assert has no arguments. At present, no functions call this except for syntax check.
// So return false to any callers other than syntax check (if other functions think
// they need to call parse at some point then it probably means this function needs
// to be updated - the false will make sure it is at least looked at).
bool Assert::Parse(ENVDebugOptionData&, ENVDebugOptionParseMode mode)
{
  return (mode == OptionSyntaxCheck ? true : false);
}


EV_RefString Assert::HelpOptions()
{
  EV_RefString helpStr;
  return helpStr;
}


EV_RefString Assert::HelpDescription()
{
  EV_RefString helpStr("Turns on the Shared Memory Manager's error checking Asserts");
  return helpStr;
}


EV_RefString Assert::HelpDetails()
{
  return ("Enabling this feature adds error checking to the Shared Memory Manager's "
          "main entry points. Note that all failing error checks result in EV_ASSERTs.\n"
          "Here's the list of entry point names followed by a description of the "
          "error checking done at each point:\n" +
          ENVDebugOptionCallback::OptLine +
          "BeforeDref Before all drefs, makes sure the key and offset are within their "
          "valid ranges respectively." +
          ENVDebugOptionCallback::OptLine +
          "BeforeAllocate Before all allocation requests (shmptr::malloc and "
          "shmptr::realloc), makes sure the requested size "
          "is not negative and that the shared memory pointer being allocated is not "
          "already allocated (shmptr::malloc only). " +
          ENVDebugOptionCallback::OptLine +
          "AfterAllocate After all allocation requests, makes sure the allocation "
          "succeeded, that the header is valid and allocated, and that the "
          "block size is greater than or equal to what was requested."  +
          ENVDebugOptionCallback::OptLine +
          "BeforeRelease Before all release block requests (shmptr::free), "
          "makes sure the header being freed is valid and "
          "allocated. If the previous and/or next blocks appear to be free, then make "
          "sure they can be found on the free lists."
          );
}




Assert::Assert()
{
  RegisterBeforeAllocate(DBG_BA_ASSERT);
  RegisterBeforeRelease(DBG_BRL_ASSERT);
  RegisterAfterAllocate(DBG_AA_ASSERT);
  RegisterBeforeDref(DBG_BD_ASSERT);
}


void Assert::BeforeDref(ShmSegmentKey key, ShmSegmentOffset off)
{
  unsigned32 segSize = segmentManager->SegmentSize();
  unsigned32 numKeys = ShmSegmentData::Instance()->NumKeys();
  
  // this is the check that use to be ifdef SAFE_DREF
  EV_ASSERT4(key > 0  &&  key < numKeys  &&  off < segSize,
             "Corrupted key(%d) or offset(%d) valid keys are 1-%d and offsets are 0-%d\n",
             key, off, numKeys - 1, segSize - 1);

  /* diana - I added this to replace an old shmptr debug capability that could be
   * enabled from shmem. Problem is that there are lots of non-allocated blocks that 
   * get dref'd  - namely all the free block pointers. I could user internal_dref for 
   * those which by-passes the dref entry points, but then other features like the
   * dref counting in ShmCounters won't count those drefs anymore. So I'm just going to 
   * comment it out for now
   *
  ShmHeader *hdr =
    (ShmHeader*)((byte*)segmentManager->internal_dref(key, off) - sizeof(ShmHeader));
  EV_ASSERT2(hdr->IsAllocated(),
             "Attempting to dref a non-allocated shmptr at key(%d), offset(%d)\n",
             key, off);
  */
}


void Assert::BeforeAllocate( shmptr &ptr, unsigned32 requestedSize)
{
  EV_ASSERT0(requestedSize >= 0, "Negative allocation request received!!");
  
  EV_ASSERT2(ptr.IsNull(), "Attempting to malloc on non-null shmptr! "
             "(%08x, %s)", ptr.dref(), ptr.to_cmd_line());

}


void Assert::AfterAllocate( ShmHeader* hdr, unsigned32 reqSize )
{
  EV_ASSERT1(hdr, "Allocating a block of size %d, but getting a NULL "
             "pointer back!", reqSize);
  EV_ASSERT2(hdr->Validate(), "Validation failed on allocated pointer "
             "(0x%08x) of size %d", hdr, reqSize);
  EV_ASSERT2(hdr->IsAllocated(),"IsAllocated bit not set on allocated "
             "pointer (0x%08x) of size %d", hdr, reqSize);
  EV_ASSERT2(hdr->GetBlockSize() >= reqSize, "Memory allocated (size=%d) "
             "is smaller than needed! (size=%d)", hdr->GetBlockSize(),
             reqSize);
}


void Assert::BeforeRelease(ShmHeader* hdr, bool calledForSplit)
{
  EV_ASSERT0(hdr, "ReleaseBlock() NULL Pointer!");
  EV_ASSERT1(hdr->Validate(), "ReleaseBlock(%08x) Corrupted", hdr);
  if (! hdr->IsAllocated() && !calledForSplit)
    tr_error_handler(ERR_CONTINUE, SHMPTR, TR, 
                     "SHMEM_FREE_UNALLOCATED_BLOCK", 0, __FILE__, __LINE__,
                     hdr);

  // if the adjacent blocks are free, make sure we can find them
  // don't bother with this if we were called to release the bottom of a split
  if (!calledForSplit) {
    ShmFreeNode *freeNode = (ShmFreeNode *)hdr;
    ShmHeader *prevBlock = hdr->PreviousIfFree();
    if (prevBlock) {
      ShmFreeNode *prevFreeNode = freeManager->FindFreeNode((ShmFreeNode *)prevBlock);

      if (prevFreeNode == NULL)
        tr_error_handler( FATAL, SHMPTR, TR, "SHMEM_FREE_BLOCK_NOT_FOUND", 0,
                          __FILE__, __LINE__ );
    }

    ShmHeader *nextBlock = hdr->NextIfFree();
    if (nextBlock) {
      ShmFreeNode *nextFreeNode = freeManager->FindFreeNode((ShmFreeNode *)nextBlock);

      if (nextFreeNode == NULL)
        tr_error_handler( FATAL, SHMPTR, TR, "SHMEM_FREE_BLOCK_NOT_FOUND", 0,
                          __FILE__, __LINE__ );
    }
  }
   
}


bool Assert::Report(ENVDebugOptionData &optionData)
{
  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "error handling assert");
  
  if (!enabled)
    optionData.AppendError(output);
  else {
    output.sprintf
      ("Shared Memory ASSERTs have been checked at all major entry points.\n");
    optionData.AppendReport(output);
  }
  
  return enabled;
}



