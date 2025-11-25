//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: AllocTrace.cxx
// Created: Jan 25, 2005
// Description:
//   The allocation trace feature provides the ability to produce a set of trace
//   records for all the alloc/realloc/free/etc events of any given EnVision
//   session which can then be replayed in an isolated executable for debug and
//   analysis. The AllocTrace class is the ShmDebugFeature subclass that produces the
//   trace file output when the feature is turned on. The AllocTraceRecord class
//   contains the allocation information for each event. 
//   The AllocTraceRecordBlock and AllocTraceLookupTable classes are used at replay
//   time to read in and preprocess the trace data. The "replay" executable is
//   written as an ART test called AllocateTraceData.as_tool
//

#include "AllocTrace.hxx"
#include "DbgManagers.hxx"


const char *ShmTraceRecord::typeStrings[] =
{
  "Record Has No Type",
  "Malloc",
  "Free",
  "FreeForSplit",
  "ReallocBefore",
  "ReallocAfter",
  "ReallocAfterInPlace",
  "MergePrev",
  "MergeNext"
};

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                            class AllocTrace
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
const char* AllocTrace::commandName = "ShmAllocTrace";


ENVDebugOptionCallback AllocTraceCallback(AllocTrace::CommandName(),
                                          AllocTrace::MakeFeature,
                                          AllocTrace::Parse,
                                          AllocTrace::Execute,
                                          AllocTrace::HelpOptions,
                                          AllocTrace::HelpDescription,
                                          AllocTrace::HelpDetails,
                                          AllocTrace::Status,
                                          AllocTrace::Shutdown,
                                          NULL,
                                          true
                                          );


static AllocTrace *FeatureInstance = NULL;
bool AllocTrace::MakeFeature(ENVDebugOptionData &optionData)
{
  if (FeatureInstance == NULL)
    FeatureInstance = new AllocTrace();

  return FeatureInstance->Parse(optionData, OptionStartup);
}


void AllocTrace::Shutdown()
{
  //
  // I first tried to flush our trace buffer by calling AllocTrace::Execute from
  // here. But this is going to get called by the destructor of the static
  // ENVDebugOptionCallback instance and by then our shared memory is gone
  // So instead, the DbgManagerData class, which contains the trace buffer as a
  // member variable, flushes the buffer when the DbgManagerData is destructed.
  //
  
  if (FeatureInstance) {
    delete FeatureInstance;
    FeatureInstance = NULL;
  }
}



EV_RefString AllocTrace::HelpOptions()
{
  EV_RefString helpStr;
  helpStr.concat("[on | off]");
  return helpStr;
}


EV_RefString AllocTrace::HelpDescription()
{
  EV_RefString helpStr("Turns on trace output of all Shared Memory allocations and frees");
  return helpStr;
}


EV_RefString AllocTrace::HelpDetails()
{
  EV_RefString cmdName(CommandName());
  return ("The allocation trace feature provides the ability to produce a set of "
          "trace records for the allocs/reallocs/frees/etc of any given EnVision "
          "session which can then be replayed in in an isolated executable for debug "
          "and analysis. \n"
          "When this feature is enabled, trace data is stored internally and flushed to "
          "the trace file whenever the internal buffer is full and whenever the test "
          "program is unloaded. The " + cmdName + " command (with no arguments) can "
          "also be executed at any time during the EnVision session and it will flush "
          "the buffer to the trace file. \n"
          "The trace file is written to ShmAllocTrace.log in the user's synchro_sim "
          "log directory. "
          "This file can then be provided as the input file to the 'replay' "
          "executable which is written as an ART test called AllocateTraceData.as_tool "
          "This will reproduce all the allocs/frees/etc. in "
          "the trace file and report on how many events there were and how long it "
          "took to execute them. This feature is useful for comparing shared memory "
          "performance between builds in isolation of other EnVision overhead.\n" +
          ENVDebugOptionCallback::OptLine +
          "off By default, when this feature is enabled in the EnVision setup file "
          "allocation tracing is on. 'off' can be specified in the setup file if  "
          "tracing during startup is not desired. Then the tracing can be turned on  "
          "sometime later with the 'on' option." +
          ENVDebugOptionCallback::OptLine +
          "on As described above, tracing is on when this command has been enabled at "
          "startup time. Use this option to turn it back on if the off option has "
          "been used."
          );
}


bool AllocTrace::Parse(ENVDebugOptionData &optionData,
                       ENVDebugOptionParseMode parseMode)
{
  bool turnOn = false;
  bool turnOff = false;
  
  const char *arg = optionData.GetArg();
  if (arg) {
    if (strcmp(arg, "on") == 0)
      turnOn = true;
    else if (strcmp(arg, "off") == 0)
      turnOff = true;
  }

  if (turnOn || turnOff) {
    if (parseMode == OptionExecute  ||  parseMode == OptionStartup) {
      if (turnOn)
        DbgManagerData::Instance()->SetAllocTraceOn();
      else
        DbgManagerData::Instance()->SetAllocTraceOff();
    }
    // else OptionSyntaxCheck ok

    optionData.IncArg();
  }
  else if (parseMode == OptionStartup) {
    // if there's no arguments at startup, turn tracing on
    DbgManagerData::Instance()->SetAllocTraceOn();
  }
  
  return true;
}

inline bool AllocTrace::TraceOn()
{
  return DbgManagerData::Instance()->AllocTraceIsOn();
}

bool AllocTrace::Status( EV_RefString& status )
{
  bool enabled = ShmDebugFeature::IsEnabled(CommandName(), NULL, NULL);
  if( !enabled ) return false;
  if( !TraceOn() ) status = "off";
  return true;
}

AllocTrace::AllocTrace()
  : reallocReqSize(0), logReallocAfter(true), beforeReallocHeader(NULL)
{
  RegisterAfterAllocate(DBG_AA_ATRACE);
  RegisterBeforeReallocate(DBG_BR_ATRACE);
  RegisterAfterReallocate(DBG_AR_ATRACE);
  RegisterBeforeRelease(DBG_BRL_ATRACE);
}


void AllocTrace::AddTraceData(ShmTraceRecord::RecordType rtype, unsigned32 size,
                              unsigned32 key, unsigned32 offset)
{
  AllocTraceRecord allocRec(rtype, size, key, offset);
  DbgManagerData::Instance()->AddAllocTraceData(allocRec);
}


void AllocTrace::AfterAllocate(ShmHeader *hdr, unsigned32 reqSize)
{
  if (TraceOn()) {
    ShmSegmentOffset offset =
      ShmSegmentManager::Instance()->CalcOffset(hdr->GetKey(), hdr);
    AddTraceData(ShmTraceRecord::MALLOC, reqSize, hdr->GetKey(), offset);
  }
}


void AllocTrace::BeforeReallocate(ShmHeader *hdr, unsigned32 newSize)
{
  if (TraceOn()) {
    // do not log this if the current size is already big enough
    if (hdr->GetBlockSize() < newSize) {
      ShmSegmentOffset offset =
        ShmSegmentManager::Instance()->CalcOffset(hdr->GetKey(), hdr);
      AddTraceData(ShmTraceRecord::REALLOC_BEFORE, hdr->GetBlockSize(),
                   hdr->GetKey(), offset);
      reallocReqSize = newSize;
      beforeReallocHeader = hdr;
    }
    else
      // we are not logging this event - so we do not want to log its corresponding
      // realloc after either
      logReallocAfter = false;
  }
}


void AllocTrace::AfterReallocate(ShmHeader *hdr)
{
  if (TraceOn()) {
    if (logReallocAfter) {
      ShmSegmentOffset offset =
        ShmSegmentManager::Instance()->CalcOffset(hdr->GetKey(), hdr);
      ShmTraceRecord::RecordType recType = ShmTraceRecord::REALLOC_AFTER;
      if (beforeReallocHeader == hdr)
        recType = ShmTraceRecord::REALLOC_AFTER_IN_PLACE;
      AddTraceData(recType, reallocReqSize, hdr->GetKey(), offset);
    }
    else
      // reset this for the next realloc event
      logReallocAfter = true;
  }
}


void AllocTrace::BeforeRelease(ShmHeader* hdr, bool calledForSplit)
{
  if (TraceOn()  &&  !calledForSplit) {
    ShmSegmentOffset offset =
      ShmSegmentManager::Instance()->CalcOffset(hdr->GetKey(), hdr);
    AddTraceData(ShmTraceRecord::FREE, hdr->GetBlockSize(), hdr->GetKey(), offset);

    ShmHeader *prevBlock = hdr->PreviousIfFree();
    if (prevBlock) {
      AddTraceData(ShmTraceRecord::MERGE_PREV, prevBlock->GetBlockSize(),
                   prevBlock->GetKey(), 0);
    }

    ShmHeader *nextBlock = hdr->NextIfFree();
    if (nextBlock) {
      AddTraceData(ShmTraceRecord::MERGE_NEXT, nextBlock->GetBlockSize(),
                   nextBlock->GetKey(), 0);
    }

  }
}


bool AllocTrace::Execute(ENVDebugOptionData &optionData)
{
  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "allocation trace");
  if (!enabled) {
    optionData.AppendError(output);
    return false;
  }

  // Get this before and after we parse so we know if parse changes it
  bool traceWasOn = DbgManagerData::Instance()->AllocTraceIsOn();
  
  // this takes care of processing the on/off arg if it is there
  Parse(optionData, OptionExecute);

  bool traceIsOn  = DbgManagerData::Instance()->AllocTraceIsOn();

  if (traceWasOn != traceIsOn) {
    // our state was toggled - so all we need to do is report it
    if (traceIsOn)
      output.sprintf("\nThe allocation trace feature has been turned on.\n");
    else
      output.sprintf("\nThe allocation trace feature has been turned off.\n");
  }
  else {
    // otherwise flush the buffer
    const char* fileName = DbgManagerData::Instance()->FlushAllocTraceTable();
    if (fileName == NULL)
      output.sprintf("\nThere were no entries in the allocation trace table.\n");
    else 
      output.sprintf("\nThe allocation trace table has been written to:\n%s\n", fileName);
  }
  
  optionData.AppendReport(output);
  
  return true;
}

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                         class AllocTraceLookupTable
//
// This table is used to process the trace data prior to executing it. The malloc
// events are stored and looked up for reference by the realloc and free events.
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


class AllocTraceNode : public ShmptrHashTableNode {
private:
  int index;

public:
  AllocTraceNode() : ShmptrHashTableNode(), index(-1) { }

  int Index() const { return index; }

  void Set(const shmptr &p, unsigned32 i) { ShmptrHashTableNode::Set(p); index = i; }
  void SetEmpty() { ShmptrHashTableNode::SetEmpty(); index = -1; }
};


class AllocTraceLookupTable {
private:

  AllocTraceNode *nodeCache;
  unsigned32 cacheSize;
  int nextCacheIndex;

  ShmptrHashTable allocTable;

public:

  AllocTraceLookupTable(unsigned32 maxSize);

};


AllocTraceLookupTable::AllocTraceLookupTable(unsigned32 maxSize)
  : nextCacheIndex(0), cacheSize(maxSize), allocTable()
{
  nodeCache = new AllocTraceNode[cacheSize];
}



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                         class AllocTraceRecordBlock
//
// This class reads in and stores the allocation records from a trace log file.
// These allocations can then be executed, printed or compared to those in another log.
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
static AllocTraceRecord EmptyAllocTraceRecord;

class AllocTraceRecordBlock : public ShmTraceRecordBlock<AllocTraceRecord> {
private:

  bool dataHasBeenProcessed;
  bool dataHasBeenExecuted;

  
public:
  AllocTraceRecordBlock();
};


AllocTraceRecordBlock::AllocTraceRecordBlock()
  : ShmTraceRecordBlock<AllocTraceRecord>(EmptyAllocTraceRecord),
    dataHasBeenProcessed(false), dataHasBeenExecuted(false)
{
}

