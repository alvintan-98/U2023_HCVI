////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      Assert.hxx
// Created:     Dec 27, 2004
//
// Description:
//   This debug feature turns the Shared Memory Manager's error checking Asserts.
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 12/27/04   jt   Initial implementation by juliet
//
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/base/newShmptr/DebugFeatures/Assert.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ASSERT_HXX)
#define ASSERT_HXX

#include "ShmDebugFeatures.hxx"


class Assert : public ShmDebugFeature 
{
public:
  Assert();
  virtual ~Assert() {}
      
  virtual void BeforeDref(ShmSegmentKey, ShmSegmentOffset);
  virtual void BeforeAllocate(shmptr &ptr, unsigned32 reqSize);
  virtual void AfterAllocate(ShmHeader* hdr, unsigned32 reqSize);
  virtual void BeforeRelease(ShmHeader* hdr, bool calledForSplit);

  static const char* CommandName() { return commandName; }

  static bool MakeFeature(ENVDebugOptionData&);
  static bool Report(ENVDebugOptionData&);
  static void Shutdown();
  static bool Parse(ENVDebugOptionData&, ENVDebugOptionParseMode);

  // this is the command name followed by its options
  static EV_RefString HelpOptions();

  // this is a brief description of the command 
  static EV_RefString HelpDescription();

  // this is a full man page
  static EV_RefString HelpDetails();
  
private:
  static const char* commandName;
};



#endif // ASSERT_HXX

