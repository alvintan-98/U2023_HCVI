//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: InternalFrag.hxx
// Created: Dec 13, 2004
// Description:
//   Internal fragmentation is that portion of an allocated block of shared memory
//   that was added to the block's requested size for roundup/alignment purposes. This
//   is memory presumably not being used by the block's allocator, but also not
//   available for any other allocation. In order to get a measure of the internal
//   fragmentation, we must store the requested size with each allocated
//   block. Adding space to store the requested size would skew the results. So
//   whenever there is at least 4 bytes of internal fragmentation, we store the
//   requested size in the last word of the block. Otherwise we do not store it 
//   (presumably in these cases the internal fragmentation is negligible).
//
//   However, if any other debug features are enabled which add a footer to the
//   block, then the RequestedSize/InternalFrag feature also adds space in the
//   footer to store the requested size. It is necessary for RequestedSize to do this
//   when other footers are present in order to be able to coexist with them. Again,
//   this is not the recommended way to use this feature as the data will be skewed.
//   But once any other footer is added the data is already skewed.
//

#ifndef INTERNALFRAG_HXX
#define INTERNALFRAG_HXX

#include "ShmDebugFeatures.hxx"

class RequestedSize : public ShmDebugFeature {
private:
  unsigned32 lastReqSize;
  ShmHeader *lastReallocHdr;
public:
  RequestedSize();
  virtual ~RequestedSize() {}
  
  virtual unsigned32 BlockSize(const ShmHeader *hdr, unsigned32 size) const;
  virtual unsigned32 FooterSize() const;

  // the location passed in is where the footer for this feature ends
  // the location where this feature begins (hence the location where the previous
  // feature ends) is returned
  virtual ::byte* FooterInit(::byte *footerEnd, ShmHeader *hdr,
                           const ev_ShmDebugInfo &dbgInfo);

  virtual ::byte* FooterLocate(const ShmHeader *hdr, ::byte *prevEnd) const;

  virtual void BeforeAllocate(shmptr&, unsigned32 reqSize);
  virtual void BeforeReallocate(ShmHeader *hdr, unsigned32 newSize);
  virtual void AfterReallocate(ShmHeader *);
  virtual void BeforeRelease(ShmHeader* hdr, bool calledForSplit);

  static unsigned32 GetRequestedSize(const ShmHeader *hdr);

};


class InternalFrag : public RequestedSize {
private:
  static const char* commandName;
public:
  InternalFrag() {}
  ~InternalFrag() {}

  static const char* CommandName() { return commandName; }

  static bool MakeFeature(ENVDebugOptionData&);
  static bool Report(ENVDebugOptionData&);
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


