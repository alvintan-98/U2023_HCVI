//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: InternalFrag.cxx
// Created: Dec 13, 2004
// Description:
//   Internal fragmentation is that portion of an allocated block of shared memory
//   that was added to the block's requested size for roundup/alignment purposes. This
//   is memory presumably not being used by the block's allocator, but also not
//   available for any other allocation. In order to get a measure of the internal
//   fragmentation, we must store the requested size with each allocated
//   block. Adding space to store the requested size would skew the results. So
//   whenever there is at least 4 bytes of internal fragmentation, we store the
//   requested size in the last word of the block. Otherwise we do not store it 
//   (presumably in these cases the internal fragmentation is negligible).
//
//   However, if any other debug features are enabled which add a footer to the
//   block, then the RequestedSize/InternalFrag feature also adds space in the
//   footer to store the requested size. It is necessary for RequestedSize to do this
//   when other footers are present in order to be able to coexist with them. Again,
//   this is not the recommended way to use this feature as the data will be skewed.
//   But once any other footer is added the data is already skewed.
//

#include "InternalFrag.hxx"
#include "DbgManagers.hxx"




////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                  class RequestedSize
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


RequestedSize::RequestedSize() : lastReqSize(0), lastReallocHdr(NULL)
{
  RegisterFooter(DBG_FT_RSIZE);
  RegisterBeforeAllocate(DBG_BA_RSIZE);
  RegisterBeforeReallocate(DBG_BR_RSIZE);
  RegisterAfterReallocate(DBG_AR_RSIZE);
  RegisterBeforeRelease(DBG_BRL_RSIZE);
  RegisterBlockSize(DBG_BS_RSIZE);
}


unsigned32 RequestedSize::BlockSize(const ShmHeader *hdr, unsigned32 blockSize) const
{
  unsigned32 size = blockSize;
  if (hdr->HasFooter()  && !DbgManagerData::Instance()->ReqSizeHasRealFooter())
    size -= 4;
  return size;
}


unsigned32 RequestedSize::GetRequestedSize(const ShmHeader *hdr)
{
  unsigned32 reqSize = 0;
  
  if (hdr->HasFooter())
    reqSize =  *(unsigned32 *)ShmDebugFeature::FooterLocate(hdr, DBG_FT_RSIZE);

  return reqSize;
  
}


unsigned32 RequestedSize::FooterSize() const
{
  // The normal way to use this feature is to not combine it with any other features
  // that use footers - otherwise the additional memory needed for the footer
  // will skew the data. So when it is the only footer, there is no memory added for
  // this footer - instead it uses the last 4 bytes of the internal fragmentation.
  // If there isn't at least 4 bytes of internal fragmentation then we don't store
  // the requested size.
  //
  // However, we do not prohibit the combination of this feature with others that use
  // footers - so if there are other footers present, then this feature must always
  // add memory in order to coexist with those features (because it will no longer be
  // able to use the footer bit to determine if it is using part of the internal
  // fragmentation space)
  //
  // Sooooo... I need the very first entry point to figure out if we should use a real
  // footer or not. FooterSize will always be the first entry point because it is
  // used by the free manager to compute the required size - so we will be here for
  // the first required size call of the first allocation
  static bool firstCall = true;
  if (firstCall) {
    if (ShmDebugFeature::NumFooters() > 1)
      DbgManagerData::Instance()->ReqSizeUseRealFooter();
    firstCall = false;
  }

  unsigned32 size = 0;
  if (DbgManagerData::Instance()->ReqSizeHasRealFooter())
    size = 4;
  
  return size;
}


::byte* RequestedSize::FooterInit(::byte *footerEnd, ShmHeader *hdr,
                                const ev_ShmDebugInfo &)
{
  // even when this info is in available space in the existing block, we still want
  // to adjust the return value because other debug info may be there as well
  ::byte *newFooterEnd = footerEnd;

  // if we are not using a real footer, then we put the requested size in
  // the last word of the allocated block only if there's room --
  // footerEnd is always pointing to the correct location regardless of whether this
  // feature is using a real footer, or putting its info in the block
  int blockSize = hdr->GetInternalBlockSize();
  if (DbgManagerData::Instance()->ReqSizeHasRealFooter()  ||
      blockSize >= lastReqSize + 4) {
    ::byte *reqSizePtr = footerEnd - 4;
    *(int*)reqSizePtr = lastReqSize;
    hdr->SetHasFooter();
    newFooterEnd -= 4;
  }

  return newFooterEnd;
}


::byte* RequestedSize::FooterLocate(const ShmHeader *hdr, ::byte *footerEnd) const
{
  // if this block does not have a footer then the requested size was not stored
  // the only reasonable thing to do in that case is return the same end pointer we
  // were given - but that will be wrong if the caller uses it to try and access the
  // requested size value - the only caller also checks the footer bit so for now
  // this should be ok 
  ::byte *myLocation = footerEnd;
  if (hdr->HasFooter()) {
    myLocation -= 4;
  }
  return myLocation;
}


void RequestedSize::BeforeAllocate(shmptr&, unsigned32 reqSize)
{
  lastReqSize = reqSize;
  DbgManagerData::Instance()->TotalRequestedSizePlus(reqSize);
}


void RequestedSize::BeforeReallocate(ShmHeader *hdr, unsigned32 newSize)
{
  // If we do not have a real footer, i.e. we are using space inside the block, then
  // release the footer on all Realloc's - that way we handle the possibility that
  // releasing the footer makes the newSize fit without reallocation. We'll come back
  // through FooterInit after the realloc and reset the requested size if there's
  // still room. Note that for realloc's when a new allocation is still needed, this
  // means we will init the footer twice, once for the alloc and again for the
  // realloc, but I think that's ok
  if (!DbgManagerData::Instance()->ReqSizeHasRealFooter())
    hdr->ResetHasFooter();

  lastReqSize = newSize;
  lastReallocHdr = hdr;
}


void RequestedSize::AfterReallocate(ShmHeader *hdr)
{
  // if realloc-in-place was done, then these headers will be the same
  // in that case Allocate did not get called so we need to add the requested size to
  // the total here
  if (lastReallocHdr == hdr)
    DbgManagerData::Instance()->TotalRequestedSizePlus(lastReqSize);
}


void RequestedSize::BeforeRelease(ShmHeader* hdr, bool calledForSplit)
{
  if (calledForSplit)
    return;

  unsigned32 size;
  if (hdr->HasFooter())
    size = GetRequestedSize(hdr);
  else
    size = hdr->GetBlockSize();

  DbgManagerData::Instance()->TotalRequestedSizeMinus(size);
}




////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                   class InternalFrag
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

const char* InternalFrag::commandName = "ShmInternalFrag";


ENVDebugOptionCallback InternalFragCallback(InternalFrag::CommandName(),
                                            InternalFrag::MakeFeature,
                                            InternalFrag::Parse,
                                            InternalFrag::Report,
                                            InternalFrag::HelpOptions,
                                            InternalFrag::HelpDescription,
                                            InternalFrag::HelpDetails,
                                            NULL,
                                            InternalFrag::Shutdown,
                                            NULL,
                                            true
                                            );



static InternalFrag *FeatureInstance = NULL;
bool InternalFrag::MakeFeature(ENVDebugOptionData &)
{
  if (FeatureInstance == NULL)
    FeatureInstance = new InternalFrag();

  return true;
}


void InternalFrag::Shutdown()
{
  if (FeatureInstance) {
    delete FeatureInstance;
    FeatureInstance = NULL;
  }
}


// InternalFrag has no arguments. At present, no functions call this except for
// syntax check. So return false to any callers other than syntax check (if other
// functions think they need to call parse at some point then it probably means this
// function needs to be updated - the false will make sure it is at least looked at).
bool InternalFrag::Parse( ENVDebugOptionData&, ENVDebugOptionParseMode mode )
{
  return( mode == OptionSyntaxCheck ? true : false );
}


EV_RefString InternalFrag::HelpOptions()
{
  EV_RefString helpStr;
  return helpStr;
}


EV_RefString InternalFrag::HelpDescription()
{
  EV_RefString helpStr("Tracks requested block sizes and reports the amount of internal fragmentation of Shared Memory blocks");
  return helpStr;
}



EV_RefString InternalFrag::HelpDetails()
{
  EV_RefString cmdName(CommandName());
  
  return
    ("When this feature is enabled, information is added to the shared memory blocks "
     "that allows us to compute the amount of internal fragmentation. "
     "Executing the " + cmdName + " command will then print the internal "
     "fragmentation report.\n"
     "Internal fragmentation is that portion of an allocated block of shared memory "
     "that was added to the block's requested size for roundup/alignment purposes. "
     "This is memory presumably not being used by the allocator of the block, "
     "and that is also not available for any other allocation.\n"
     "In order to get a measure of the internal "
     "fragmentation, we must store the requested size with each allocated "
     "block. Adding space to store the requested size would skew the results. So "
     "whenever there is at least 4 bytes of internal fragmentation, we store the "
     "requested size in the last word of the block. Otherwise we do not store it " 
     "(presumably in these cases the internal fragmentation is negligible).\n"
     "However, if any other debug features are enabled which add a footer to the "
     "block, then the " + cmdName + " feature also adds space in the "
     "footer to store the requested size (this is necessary in order for it to "
     "coexist with other footers). Again, "
     "this is not the recommended way to use this feature as the data will be skewed.\n"
     );
}



bool InternalFrag::Report(ENVDebugOptionData &optionData)
{
  unsigned32 numBlocksWithFrag = 0;
  unsigned32 numSmallBlocksWithFrag = 0;
  unsigned32 numLargeBlocksWithFrag = 0;
  unsigned32 numMasterBlocksWithFrag = 0;
  unsigned32 totalFrag = 0;
  unsigned32 smallFrag = 0;
  unsigned32 largeFrag = 0;
  unsigned32 masterFrag = 0;

  unsigned32 largestSmallFrag = 0;
  unsigned32 totalSmallFragGreaterSeven = 0;

  unsigned32 totalBlocks = 0;
  unsigned32 totalBlockSizes = 0;
  unsigned32 totalFullSizes = 0;

  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "internal fragmentation");
  if (!enabled) {
    optionData.AppendError(output);
    return false;
  }


  ShmBlockIterator iter(SegmentManager(), ShmBlockIterator::AllocatedBlocks);
  for (ShmHeader *hdr = iter.Block(); hdr != NULL; ++iter, hdr = iter.Block()) {
    
    totalBlocks++;

    unsigned32 blockSize = hdr->GetInternalBlockSize();
    totalBlockSizes += blockSize;

    unsigned32 fullSize = hdr->GetFullSize();
    totalFullSizes += fullSize;

    if (hdr->HasFooter()) {
      numBlocksWithFrag++;

      unsigned32 reqSize = GetRequestedSize(hdr);
      unsigned32 thisFrag = blockSize - reqSize;
      totalFrag += thisFrag;

      if (fullSize < ShmFreeList::SmallFreeListBoundary()) {
        numSmallBlocksWithFrag++;
        smallFrag += thisFrag;

        /*
          if (thisFrag > 7) {
          totalSmallFragGreaterSeven++;
          if (thisFrag > largestSmallFrag)
          largestSmallFrag = thisFrag;
          }
          */

        if (thisFrag == 15 ) {
          output.concatSprintf
            ("small block with frag of 15: requested size is %u, blocksize is %u\n",
             reqSize, blockSize);
        }
      }
      else if (fullSize < ShmFreeList::LargeFreeListBoundary()) {
        numLargeBlocksWithFrag++;
        largeFrag += thisFrag;
      }
      else {
        numMasterBlocksWithFrag++;
        masterFrag += thisFrag;
      }
    }
  }
  
  // Add averages....
  output.concatSprintf("\ntotal blocks = %u\n", totalBlocks);
  output.concatSprintf("total bytes requested = %u\n", 
                       DbgManagerData::Instance()->TotalRequestedSize());
  output.concatSprintf("total bytes allocated (without header) = %u\n", totalBlockSizes);
  output.concatSprintf("total bytes allocated (with header) = %u\n\n", totalFullSizes);

  output.concatSprintf("total blocks with internal fragmentation = %u\n",
                       numBlocksWithFrag);
  output.concatSprintf("total bytes of internal fragmentation = %u\n", totalFrag);
  output.concatSprintf("%% of internal frag to allocated memory  = %f%%\n",
                       (float)totalFrag/(float)EV_SharedMemory::AllocatedMemorySize() * 100);
  
  output.concatSprintf("\ntotal small blocks with internal fragmentation = %u\n",
                       numSmallBlocksWithFrag);
  output.concatSprintf("total bytes of internal fragmentation in small blocks = %u\n",
                       smallFrag);
  float avg = (float)smallFrag/(float)numSmallBlocksWithFrag;
  output.concatSprintf("avg bytes of internal fragmentation per small block = %f\n\n",
                       avg);
  
  /*
    if (totalSmallFragGreaterSeven > 0)
    output.concatSprintf( "there were %u small blocks with frag greater than 7, largest was %u\n\n",
    totalSmallFragGreaterSeven, largestSmallFrag);
    */
  
  output.concatSprintf("total large blocks with internal fragmentation = %u\n",
                       numLargeBlocksWithFrag);
  output.concatSprintf("total bytes of internal fragmentation in large blocks = %u\n",
                       largeFrag);
  avg = (float)largeFrag/(float)numLargeBlocksWithFrag;
  output.concatSprintf("avg bytes of internal fragmentation per large block = %f\n\n",
                       avg);

  output.concatSprintf("total master blocks with internal fragmentation = %u\n",
                       numMasterBlocksWithFrag);
  output.concatSprintf("total bytes of internal fragmentation in master blocks = %u\n",
                       masterFrag);
  avg = (float)masterFrag/(float)numMasterBlocksWithFrag;
  output.concatSprintf("avg bytes of internal fragmentation per master block = %f\n\n",
                       avg);

  optionData.AppendReport(output);
  
  return true;
}



