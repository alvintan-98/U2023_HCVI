//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: AllocTrace.hxx
// Created: Jan 25, 2005
// Description:
//   The allocation trace feature provides the ability to produce a set of trace
//   records for the allocs/reallocs/frees/etc of any given EnVision session which
//   can then be replayed in in an isolated executable for debug and analysis.
//   The class declared below is the ShmDebugFeature subclass that produces the trace
//   file output when the feature is turned on. The trace output can then be provided
//   as the input file to the "replay" executable which is written as an ART test
//   called AllocateTraceData.as_tool.
//

#ifndef ALLOCTRACE_HXX
#define ALLOCTRACE_HXX

#include "ShmDebugFeatures.hxx"
#include "ShmTraceRecords.hxx"

class AllocTrace : public ShmDebugFeature {
private:
  static const char* commandName;

  unsigned32 reallocReqSize;
  bool logReallocAfter;
  ShmHeader *beforeReallocHeader;

  void AddTraceData(ShmTraceRecord::RecordType rtype, unsigned32 size,
                    unsigned32 key, unsigned32 offset);

public:
  AllocTrace();
  ~AllocTrace() { }

  virtual void AfterAllocate(ShmHeader *hdr, unsigned32 reqSize);
  virtual void BeforeReallocate(ShmHeader *hdr, unsigned32 newSize);
  virtual void AfterReallocate(ShmHeader *hdr);
  virtual void BeforeRelease(ShmHeader* hdr, bool calledForSplit);

  static const char* CommandName() { return commandName; }
  
  static bool MakeFeature(ENVDebugOptionData&);
  static bool Parse(ENVDebugOptionData&, ENVDebugOptionParseMode);
  static bool Execute(ENVDebugOptionData&);
  static void Shutdown();
  static bool Status( EV_RefString& );
  
  // this is the command name followed by its options
  static EV_RefString HelpOptions();

  // this is a brief description of the command 
  static EV_RefString HelpDescription();

  // this is a full man page
  static EV_RefString HelpDetails();

  static bool TraceOn();
};
  

#endif


