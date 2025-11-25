//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: VirtualManagers.cxx
// Created: Aug 5, 2004
//  
// Description:
//    This file contains the VirtSegmentManager and VirtFreeManager
//

#include "VirtualManagers.hxx"
#include "VMemory.hxx"

/////////////////////////////////////////////////////////////////////////////////////
//
//            VirtSegmentManager
//

void VirtSegmentManager::MapAll(bool)
{
  // nothing to do
}

void* VirtSegmentManager::dref(ShmSegmentKey key, ShmSegmentOffset offset)
{
  return get_VMemory(key, offset);
}

bool VirtSegmentManager::Locate(const void *ptr, ShmSegmentKey &key,
				ShmSegmentOffset &offset) const
{
  // note that it is not possible for this to fail
  VMem::locate(ptr, key, offset);
  
  return true;
}



ShmSegmentOffset VirtSegmentManager::CalcOffset(ShmSegmentKey key, const void *ptr) const
{
  ShmSegmentKey vkey = 0;
  ShmSegmentOffset voffset = 0;

  Locate(ptr, vkey, voffset);

  if (vkey != key) {
    // something is wrong - print an error message
    // am going to go ahead and return whatever offset is cause no matter what I
    // return it is wrong
    printf("VirtSegmentManager::Locate key mismatch!! passed = %d, actual = %d\n",
	   key, vkey);
  }

  return voffset;
}


unsigned32 VirtSegmentManager::BlockHeaderSize() const
{
  return ShmSegmentManager::ShmHeaderSize() + sizeof( VMem );
}


/////////////////////////////////////////////////////////////////////////////////////
//
//            VirtFreeManager
//

void* VirtFreeManager::AllocateBlock(shmptr &ptr, int requestedSize,
                                     const ev_ShmDebugInfo &)
{
  if (requestedSize <= 0)
    return NULL;
  
  unsigned32 requiredSize = requestedSize + sizeof(ShmHeader);
  
  void *vmemPtr = VMem::create(requiredSize);

  unsigned32 key = 0;
  unsigned32 pos = 0;
  void *blockStart = (char*)(vmemPtr) + sizeof(ShmHeader);
  VMem::locate(blockStart, key, pos);

  ShmHeader *header = (ShmHeader *)vmemPtr;
  header->InitData(key, requiredSize, 0, 1);
  header->SetAllocated();
  
  SetShmptr(ptr, key, pos);
  return blockStart;
}


void VirtFreeManager::ReleaseBlock(ShmHeader *ptr, bool)
{
  if (ptr)
    VMem::destroy(ptr);
}

