//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: DebugInfo.hxx
// Created: Dec 16, 2004
// Description:
//    The DebugInfo feature adds a ShmDebugInfoStorage record to the footer of all
//    allocated shared memory blocks. This information tells us exactly where the
//    respective block was allocated from. In addition, setting the DebugInfo "mark"
//    increments the global debug counter which is used to set the DebugCounter in
//    newly allocated blocks. Setting the mark (from either shmem or cex) can be used
//    to determine what new blocks were allocated for a specific Envision event, such
//    as for a single run. The main purpose of the DebugInfo feature is to use it to
//    help find memory leaks. 
//

#ifndef DEBUGINFO_HXX
#define DEBUGINFO_HXX

#include "ShmDebugFeatures.hxx" 
#include <sm_chrptr.hxx>


class ShmDebugInfoStorage
{
private:
  int FileNameIndex;    // index in the file name hash table
  int Line;
  sm_chrptr ObjectName;
  ev_type ObjectType;
  int DebugCounter;

  void InitializeDebugCounter();
  
public:
  enum ShmDebugInfoConstants { MaxFileName = 50 };
  
  ~ShmDebugInfoStorage() {};

  ShmDebugInfoStorage()
    : FileNameIndex(-1), Line(-1), ObjectType(EV_NOTHING), ObjectName()
  { }
  
  ShmDebugInfoStorage(const ev_ShmDebugInfo&);
  ShmDebugInfoStorage(const ShmDebugInfoStorage&);

  ShmDebugInfoStorage& operator=(const ev_ShmDebugInfo&);
  ShmDebugInfoStorage& operator=(const ShmDebugInfoStorage&);
  
  const char* GetFileName() const;
  int GetLineNumber() const { return Line; }
  const char* GetObjectName() const { return ObjectName.GetString(); }
  ev_type GetObjectType() const { return ObjectType; }

  ev_ShmDebugInfo MakeDebugInfo() const
  {
    return ev_ShmDebugInfo(GetFileName(), Line, ObjectType, ObjectName.GetString());
  }
  
  int  GetDebugCounter() { return DebugCounter; };
};




class DebugInfo : public ShmDebugFeature {
private:
  static const char* commandName;

  bool incrMark;
  int markToReport;
  
  bool sortByBlockSize; // false by default, sorts by fullsize unless blocksize arg given
  
public:
  DebugInfo();

  ~DebugInfo() { }

  virtual unsigned32 FooterSize() const;
  virtual ::byte* FooterInit(::byte *prevEnd, ShmHeader *hdr,
                           const ev_ShmDebugInfo &dbgInfo);

  virtual ::byte* FooterLocate(const ShmHeader *hdr, ::byte *prevEnd) const;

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

  static bool Status( EV_RefString& t_status );

};



#endif


