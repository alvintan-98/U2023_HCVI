//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Shmptr.cxx
// Created: May 10, 2004
// Description:
//   Source code for the ShmHeader, shmptr and EV_SharedMemory classes.
//
//   The ShmHeader contains the header information that preceeds all shared memory
//   blocks. Most of its API is inlined in ShmHeader.hxx - those functions that could
//   not be inlined are here.
//
//   The shmptr class (declared in /vobs/src/include/Shmptr.hxx) is the EnVision
//   pointer to objects in shared memory. It provides the API for dref, malloc,
//   realloc and free. 
//
//   The EV_SharedMemory class (also declared in /vobs/src/include/Shmptr.hxx) provides
//   a set of static functions that constitute the public API for mapping and
//   removing shared memory and for accessing shared memory statistics.
//

#include "stdlib.h"
#include "EV_StrBase.hxx"

#include "ShmSegmentManager.hxx"
#include "ShmFreeManager.hxx"



////////////////////////////////////////////////////////////////////////////
//
//                  class ShmHeader
//
//
unsigned32 ShmHeader::GetBlockSize() const
{
  if (HasFooter())
    return BaseFreeManager::Instance()->BlockSize(this);
  else
    return GetInternalBlockSize();
}


ShmHeader* ShmHeader::Split(unsigned32 topSize)
{
  // set up the bottom block's header
  unsigned32 bottomSize = GetFullSize() - topSize;
  ShmHeader *bottomBlock = (ShmHeader *)((::byte*)this + topSize);
  bottomBlock->InitData(Key, bottomSize, topSize, IsLastBlock());

  if (!bottomBlock->IsLastBlock()) {
    ShmHeader *nextBlock = bottomBlock->Next();
    nextBlock->PrevSize = bottomSize;
  }

  // reset my size and last block flag
  Size = topSize;
  LastBlock = 0;
    
  return bottomBlock;
}


void ShmHeader::Merge(ShmHeader &bottom)
{
  // this is only called from the free manager when "bottom" is the next block
  // so I'm not going to do the error checking asserts that the old code had
  // (it made sure Next() was &bottom)

  // add bottom's size to this block
  Size += bottom.Size;

  // if bottom was the last block, then this is the last block now
  LastBlock = bottom.LastBlock;

  // if not the last block, then the next block needs its prev size updated
  if (!IsLastBlock()) {
    ShmHeader *nextBlock = Next();
    nextBlock->PrevSize = Size;
  }
}


void ShmHeader::DebugDump(EV_RefString *output) const
{
  // the input string is optional - if it is null use our own local string
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  out->concatSprintf
    ("ShmHeader::DebugDump: this = %08x, Size = %d, Key = %d, Allocated = %d,\n"
     "LastBlock = %d, Always5 = %d, Mark = %d, PrevSize = %d, Next=%08x\n",
     this, Size, Key, Allocated, LastBlock, AlwaysFive,
     MarkBit, PrevSize, Previous(), Next());

  // if we were not passed an output string then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


bool ShmHeader::Validate()
{
  // diana, 11/29/06
  // I changed this to stop checking the adjacent blocks because where this is called
  // it is iterating the blocks and it has already checked the previous and it will
  // check the next if this one is ok. But I did add a check to make sure the size is
  // not zero.
  return AlwaysFiveOk()  &&   Size != 0;
}




////////////////////////////////////////////////////////////////////////////
//
//                class shmptr
//
//

void shmptr::Set(const char *cmdString)
{
  static const int CMD_NUMBER_FIELD = 2;
  
  short localKey = 0;
  int localOffset = 0;
  if (sscanf(cmdString, "shm:%hd:%d:", &localKey, &localOffset) != CMD_NUMBER_FIELD)  //SPR 161389
    SetNull();
  else 
    Set(localKey, localOffset);
}


unsigned32 shmptr::HeaderSize()
{
  return ShmSegmentManager::ShmHeaderSize();
}


// NOTE: Header() and ConstHeader() return a pointer to the ShmHeader for the block
// of memory pointed to by this shmptr by assuming that this shmptr points to the
// beginning of that block. For cases where the shmptr might be pointing into the
// middle of the block, FindHeader() should be used (the latter should be limited to
// debug situations and should never be called for mainstream code).
const ShmHeader* shmptr::ConstHeader() const
{
  return (IsNull() ? NULL : (ShmHeader*)((::byte*)dref() - HeaderSize()));
}


ShmHeader* shmptr::Header()
{
  return (ShmHeader*)(ConstHeader());
}


ShmHeader* shmptr::FindHeader()
{
  if (IsNull())  return NULL;

  shmptr StartOfSegment;
  StartOfSegment.Set(addr.key, 0);

  void *myPtr = dref();
  ShmHeader *hdrPtr = (ShmHeader *)(StartOfSegment.dref());

  while (hdrPtr) {
    ShmHeader *nextBlock = hdrPtr->Next();
    if (nextBlock != NULL  &&
        myPtr >= hdrPtr  &&  myPtr < nextBlock)
      return hdrPtr;

    hdrPtr = nextBlock;
  }

  return NULL;
}



static const char* CMD_LINE_FORMAT = "%s:%hu:%d:";
static const char* DEFAULT_CMD_LINE_PREFIX = "shm";

char *shmptr::to_cmd_line () const
{
  return to_cmd_line(DEFAULT_CMD_LINE_PREFIX);
}


char *shmptr::to_cmd_line (const char* userPrefix) const
{
  static const int NUM_BUFS = 8;
  
  // diana, This is how the old code was implemented - I'm not wild about this
  // approach but it will do for now - possibly replace it in the future with EV_Buffer
  static char buf[NUM_BUFS][40];
  static int buf_index = 0;

  buf_index = (buf_index + 1) & (NUM_BUFS - 1); /* Circular buffer pointer */
    
  const char *prefix = userPrefix;
  if (prefix == NULL)
    prefix = DEFAULT_CMD_LINE_PREFIX;

  sprintf(buf[buf_index], CMD_LINE_FORMAT, prefix, addr.key, addr.offset);

  return buf[buf_index];
}



shmptr::shmptr(int size, const ev_ShmDebugInfo &debugInfo) : address(0)
{
  malloc(size, debugInfo);
}


shmptr::shmptr(const char *cmdLineArg) : address(0)
{
  Set(cmdLineArg);
}


shmptr::shmptr(const BaseSharedObject &obj) : address(0)
{
  ShmSegmentKey k = 0;
  ShmSegmentOffset off = 0;
  if (BaseSegmentManager::Instance()->Locate(&obj, k, off)) {
    addr.key = k;
    addr.offset = off;
  }
}


shmptr::shmptr(void *ptr) : address(0)
{
  ShmSegmentKey k = 0;
  ShmSegmentOffset off = 0;
  if (BaseSegmentManager::Instance()->Locate(ptr, k, off)) {
    addr.key = k;
    addr.offset = off;
  }
}


void shmptr::malloc(int size, const ev_ShmDebugInfo &debugInfo)
{
  // diana, SPR130415 - moved the size check into the manager because it needs to be
  // done after the size is adjusted to the overall required size

  BaseFreeManager::Instance()->AllocateBlock(*this, size, debugInfo);
}


void shmptr::free()
{
  if (IsNull())
    return;
  
  ShmHeader *header = Header();
  SetNull();
  BaseFreeManager::Instance()->ReleaseBlock(header);
}


void shmptr::realloc(int size, const ev_ShmDebugInfo &debugInfo)
{
  if (IsNull()) 
    malloc(size, debugInfo);
  else {
  
    // diana, SPR130415 - moved the size check into the manager because it needs to be
    // done after the size is adjusted to the overall required size

    // this does the check to do nothing if the block is already big enough
    BaseFreeManager::Instance()->ReallocateBlock(*this, size, debugInfo);
  }
}


void* shmptr::internal_dref() const
{
  // used to check for key == 0, but now the check is inline in shmptr::dref()
  return (BaseSegmentManager::instance->dref(addr.key, addr.offset));
}


int shmptr::get_size() const
{
  return (IsNull() ? 0 : ConstHeader()->GetBlockSize());
}


void shmptr::DebugDump(FILE* fout, unsigned indent) const
{
  const char *myIndent = BaseSharedObject::Indent(indent);
  
  if (IsNull())
    fprintf(fout, "%sshmptr::DebugDump: SHMNULL\n", myIndent);
  else {
    unsigned32 k = addr.key;
    unsigned32 off = addr.offset;
    fprintf(fout,"%sshmptr::DebugDump: key=%u offset=%u this=%tx dref()=%tx size = %d\n",
            myIndent, k, off, (uintptr_t)this, (uintptr_t)dref(), get_size()); // 32_to_64_porting
  }
}


// this is only called from shmem
void shmptr::DumpHeader(unsigned32 &blockSize, unsigned32 &blockOffset,
                        EV_RefString *output)
{
  blockOffset = 0;
  blockSize = 0;

  // the input string is optional - if it is null use our own local string
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  if (IsNull()) 
    out->concat("shmptr::DebugDump: SHMNULL\n");
  else {
    // find our header - this function does not assume that this shmptr points to 
    // the beginning of the block
    ShmHeader *hdr = FindHeader();

    if (hdr) {
      hdr->DebugDump(out);
      
      void *myPtr = dref();
      void *blockPtr = hdr->BlockPtr();
      
      if (myPtr > blockPtr)
        blockOffset = (::byte*)myPtr - (::byte*)blockPtr;
      blockSize = hdr->GetInternalBlockSize();
    }
  }

  // if we were not passed an output string then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


int shmptr::largest_size()
{
  // cache this so we only call it once -- malloc/realloc use to call this but now
  // the shared memory manager does its own check -- so this is only called from
  // other envision objects now -- but go ahead and cache it anyway
  static unsigned32 largest = BaseFreeManager::Instance()->LargestSizeAllocable();
  return largest;
}





/////////////////////////////////////////////////////////////////////
//
//      EV_SharedMemory
//
//
//

// for EV_SharedMemory::PrintStats
#include "ShmDebug/AllocCounters.hxx"

bool EV_SharedMemory::memoryIsMapped = false;

void EV_SharedMemory::MapAll(bool force)
{
  BaseSegmentManager::Instance()->MapAll(force);

  // use this opportunity to make sure the free manager instance is created
  BaseFreeManager::Instance();

  memoryIsMapped = true;
}


void EV_SharedMemory::Destroy(int tcid, int num_exc, int* exc_array)
{
  ShmSegmentData::Instance()->RemoveSharedMemory(tcid, num_exc, exc_array);
  memoryIsMapped = false;
}


unsigned32 EV_SharedMemory::AllocatedMemorySize()
{
  unsigned32 memMapped = BaseSegmentManager::Instance()->TotalMemoryMapped();
  unsigned32 freeBytes = BaseFreeManager::Instance()->TotalFreeBytes();
  
  return (memMapped - freeBytes);
}


unsigned32 EV_SharedMemory::SegmentSize()
{
  return BaseSegmentManager::Instance()->SegmentSize();
}


void EV_SharedMemory::PrintMemoryUsed(EV_RefString *output)
{ 
  // the input string is optional - if it is null use our own local string
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  // Note: this is called from shmem for "shmptr used" which is how both run_prog and
  // Eric's script gather shared memory usage.
  //
  // this use to walk shared memory looking for inconsistencies, e.g. allocated
  // blocks on free lists and free blocks not on any free list, etc.
  // I'm not going to do that for now - revisit as part of debug options
  //
  // Instead I'm going to implement this by calculating allocated memory from the
  // total mapped and the total free (this is how the old GetMemorySize worked)
  unsigned32 memMapped = BaseSegmentManager::Instance()->TotalMemoryMapped();
  unsigned32 freeBytes = BaseFreeManager::Instance()->TotalFreeBytes();

  out->concatSprintf("Total shared memory used = %u bytes. It containes:\n",
                     memMapped);
  out->concatSprintf("allocated memory = %u bytes\n",
                     memMapped - freeBytes);
  out->concatSprintf("memory found on the free lists(free memory) = %u bytes\n",
                     freeBytes);

  // if we were not passed an output string then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


void EV_SharedMemory::PrintStats(EV_RefString *output)
{
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;
  
  // Ask the segment manager for its stats
  BaseSegmentManager::Instance()->PrintStats(out);
  
  // Ask the free manager for its stats
  BaseFreeManager::Instance()->PrintStats(out);

  // if this feature is on it counts drefs, allocations, frees, etc  
  if (ShmDebugFeature::IsEnabled("ShmCounters")) {
    ENVDebugOptionData optionData;
    AllocCounters::Report(optionData);
    out->concat(optionData.GetReport());
  }

  if (output == NULL)
    printf("%s", out->getString());
}



bool EV_SharedMemory::IsMapped()
{
  return memoryIsMapped;
}

