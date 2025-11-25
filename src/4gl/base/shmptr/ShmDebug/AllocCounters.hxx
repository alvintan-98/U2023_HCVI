//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: AllocCounters.hxx
// Created: Jan 25, 2005
// Description:
//   This debug feature maintains a count of all shared memory drefs, allocations,
//   reallocations and frees. It also counts the number of free block splits and
//   merges, and the number of free list inserts, removes and maximum entries. Its
//   report feature will also optionally walk shared memory and compare the
//   allocated/free blocks it counts to the counts it maintained.
//

#ifndef ALLOCCOUNTERS_HXX
#define ALLOCCOUNTERS_HXX


#include "ShmDebugFeatures.hxx" 

class AllocCounters : public ShmDebugFeature {
private:
  static const char* commandName;

  ShmHeader *beforeReallocHeader;

  bool sanityCheck;
  bool updateFreeCounts;
  
public:
  AllocCounters();

  ~AllocCounters() { }

  virtual void BeforeDref(ShmSegmentKey, ShmSegmentOffset);
  virtual void BeforeAllocate(shmptr&, unsigned32 reqSize);
  virtual void AfterAllocate(ShmHeader *hdr, unsigned32 reqSize);
  virtual void BeforeReallocate(ShmHeader *hdr, unsigned32 newSize);
  virtual void AfterReallocate(ShmHeader *);
  virtual void BeforeRelease(ShmHeader* hdr, bool calledForSplit);
  virtual void AfterRelease();

  static const char* CommandName() { return commandName; }
  
  static bool MakeFeature(ENVDebugOptionData&);
  static bool Parse(ENVDebugOptionData&, ENVDebugOptionParseMode);
  static bool Report(ENVDebugOptionData&);
  static void Shutdown();

  
  // this is the command name followed by its options
  static EV_RefString HelpOptions();

  // this is a brief description of the command 
  static EV_RefString HelpDescription();

  // this is a full man page
  static EV_RefString HelpDetails();
};

#endif

