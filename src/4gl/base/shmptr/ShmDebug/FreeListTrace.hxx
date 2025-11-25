//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: FreeListTrace.hxx
// Created: Apr 05, 2005
// Description:
//   The freelist trace feature provides the ability to produce a set of trace
//   records that track the sizes of all the free lists at every major shared memory
//   management event such as allocs/reallocs/frees/etc. The idea behind this was to
//   be able to graph and or analyze these free block statistics to aid in massaging
//   the free list structure. Unfortunately, it did not prove as useful as I had hoped.
//
//   The class declared below is the ShmDebugFeature subclass that produces the trace
//   file output when the feature is turned on. The trace output can then be provided
//   as the input file for analysis to the ART test called AnalyzeFreeTraceData.as_tool
//   which can produce graphable output (although my experience is that it is way too
//   much data for any of the graphing tools available) or a summary report.
//

#ifndef FREELISTTRACE_HXX
#define FREELISTTRACE_HXX

#include "ShmDebugFeatures.hxx"
#include "ShmTraceRecords.hxx"

class FreeListTrace : public ShmDebugFeature {
private:
  static const char* commandName;

  unsigned32 freeSize;
  ShmTraceRecord::RecordType freeType;
  
  void AddTraceData(ShmTraceRecord::RecordType rtype, unsigned32 size);

public:
  FreeListTrace();
  ~FreeListTrace() { }

  virtual void AfterAllocate(ShmHeader *hdr, unsigned32 reqSize);
  virtual void BeforeRelease(ShmHeader* hdr, bool calledForSplit);
  virtual void AfterRelease();

  static const char* CommandName() { return commandName; }
  
  static bool MakeFeature(ENVDebugOptionData&);
  static bool Execute(ENVDebugOptionData&);
  static void Shutdown();
  static bool Parse( ENVDebugOptionData&, ENVDebugOptionParseMode );
  
  // this is the command name followed by its options
  static EV_RefString HelpOptions();

  // this is a brief description of the command 
  static EV_RefString HelpDescription();

  // this is a full man page
  static EV_RefString HelpDetails();
};

#endif



