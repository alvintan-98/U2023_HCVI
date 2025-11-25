//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmHeader.hxx
// Created: May 10, 2004
// Description:
//   The ShmHeader class contains all the shared memory block information that needs
//   to reside with (immediately before) all shared memory blocks. It tracks all the
//   information necessary for each block, e.g. size of the block, if it's allocated
//   or free, etc. It is used as the header both for allocated blocks and for
//   blocks on the free list.
//
//   Most of ShmHeader's methods are inlined below with the class declaration. Those
//   that could not be inlined are located in Shmptr.cxx
//

#ifndef SHMHEADER_HXX
#define SHMHEADER_HXX

#include <stdlib.h>
#include "ShmTypeDefs.hxx"


class ShmHeader
{
private:

  // Should always have the value of 5 - otherwise this object may have
  // been corrupted (used only as an integrity check)
  // diana - moved Always5 (and the other bits) first, steal a bit from it for footer
  unsigned int AlwaysFive:4;

  // 0 if this block is free, 1 if this block has been allocated
  unsigned int Allocated:1;

  // Normally 0, 1 when this block is the last one in the shared memory segment
  unsigned int LastBlock:1;

  // diana - new footer bit
  unsigned int Footer:1;
  
  // General purpose 
  unsigned int MarkBit:1;

  // size of the memory block including the ShmHeader
  unsigned int Size:24;

  // Size of the block before this one
  unsigned int PrevSize:24;

  // Segment key of this block - note this is our internal key which is the index
  // of this block in the segment list. For passing to any shared memory segment
  // system functions, this key must be mapped to its corresponding system key
  unsigned int Key:8;

public:

  ShmSegmentKey GetKey() const { return Key;}

  // Return the size of the shared memory block exclusive of the ShmHeader.
  // This may be adjusted if part of the block is being used for debug information
  unsigned32 GetBlockSize() const;

  // This version is always the size less the size of the header
  unsigned32 GetInternalBlockSize() const { return Size - sizeof(ShmHeader); }

  // Return the size of the shared memory block including the ShmHeader.
  unsigned32 GetFullSize() const { return Size; }
  
  void SetAllocated() { Allocated = 1; }
  void ResetAllocated() { Allocated = 0; }
  bool IsAllocated() const { return Allocated == 1; }

  bool IsLastBlock() const { return LastBlock == 1; }

  void SetHasFooter() { Footer = 1; }
  void ResetHasFooter() { Footer = 0; }
  bool HasFooter() const { return Footer == 1; }
  
  bool AlwaysFiveOk() const { return AlwaysFive == 5; }

  // this checks our AlwaysFive plus the prev and next pointer's AlwaysFive
  // that way we get a pretty good indication that our block size and prev size are
  // also not corrupted
  bool Validate();

  void InitData(ShmSegmentKey key, unsigned32 size, int prevSize = 0,
                bool lastBlock = true)
  {
    Key = key;
    Size = size;
    PrevSize = prevSize;
    LastBlock = lastBlock ? 1 : 0;
    Allocated = 0;
    MarkBit = 0;
    AlwaysFive = 5;
    Footer = 0;
  }

  ShmHeader* Previous() const
  {
    return PrevSize == 0 ? NULL : (ShmHeader *)((::byte *)this - PrevSize);
  }
  
  ShmHeader* Next() const
  {
    return LastBlock ? NULL : (ShmHeader *)((::byte *)this + Size);
  }

  // return previous block if it is free
  ShmHeader* PreviousIfFree() const
  {
    ShmHeader *prevBlock = Previous();
    return (prevBlock  &&  !prevBlock->IsAllocated()) ? prevBlock : NULL;
  }
  
  // return next block if it is free
  ShmHeader* NextIfFree() const
  {
    ShmHeader *nextBlock = Next();
    return (nextBlock  &&  !nextBlock->IsAllocated()) ? nextBlock : NULL;
  }
  
  void* BlockPtr() { return (::byte*)this + sizeof(ShmHeader); }
  
  ShmHeader* Split(unsigned32 topSize);
  void Merge(ShmHeader &bottom);
  
  void DebugDump(EV_RefString *output = NULL) const;
  
  // API for ART test
  void TestPreviousSize( int, int );

  // API for shared memory validation
  unsigned32 GetPrevSize( void ) const   { return PrevSize; }
  unsigned32 GetAlwaysFive( void ) const { return AlwaysFive; }
};

#endif

