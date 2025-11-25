//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: VirtualManagers.hxx
// Created: Aug 5, 2004
//  
// Description:
//    This file contains the VirtualSegmentManager and VirtualFreeManager
//
#include "../ShmSegmentManager.hxx"
#include "../ShmFreeManager.hxx"


class VirtSegmentManager : public BaseSegmentManager {
public:
  VirtSegmentManager() { }
  ~VirtSegmentManager() { }
  
  virtual void MapAll(bool force = false);

  virtual void *dref(ShmSegmentKey key, ShmSegmentOffset offset);
  
  virtual bool Locate(const void *ptr, ShmSegmentKey &key, ShmSegmentOffset &offset) const;

  virtual ShmSegmentOffset CalcOffset(ShmSegmentKey key, const void *ptr) const;

  virtual unsigned32 BlockHeaderSize() const;
};

class VirtFreeManager : public BaseFreeManager {
public:
  VirtFreeManager() { }
  ~VirtFreeManager() { }

  virtual void* AllocateBlock(shmptr&, int requestedSize, const ev_ShmDebugInfo &);
  virtual void ReleaseBlock(ShmHeader*, bool calledForSplit = false);
};
