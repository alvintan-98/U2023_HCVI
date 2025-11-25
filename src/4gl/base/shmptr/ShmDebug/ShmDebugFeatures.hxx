//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugFeatures.hxx
// Created: Aug 30, 2004
// Description:
//   The ShmDebugFeature class provides a sophisticated entry point API for inserting
//   debug code before/after all the major shared memory management entry points. In
//   addition, debug features can add footer information as needed to each block of
//   allocated shared memory. A debug feature derives from the ShmDebugFeature class,
//   and registers itself (in its constructor) for all the entry points it cares
//   about. It then overrides all the corresponding virtual functions and implements
//   them to do what it needs done at that specific entry point, e.g. the counter
//   feature registers itself for BeforeDref entry points, and its BeforeDref
//   function increments its dref counter. The DbgSegmentManager::dref() function
//   calls ShmDebugFeature::BeforeDrefEntryPoints(), which calls BeforeDref() for all
//   the features that registered for that entry point. And so on...
//
//   The priority enums below determine the order that each registered feature will
//   have in the associated entry point callback list. Each new feature must add an
//   enum for itself for each entry point it intends to register for. When multiple
//   features register for the same entry point, this will determine the order they
//   are called in.
//
//   See the AddNewShmFeature.README file for instructions on adding and using shared
//   memory debug features. 
//

#ifndef SHMDEBUGFEATURES_HXX
#define SHMDEBUGFEATURES_HXX

#include <stdlib.h>
#include "../ShmTypeDefs.hxx"

#include <envdebug/ENVDebugOption.hxx>  // for convenience for all the subclasses

class ShmHeader;
class DbgFreeManager;
class DbgSegmentManager;


enum BeforeAllocPriority {
  DBG_BA_RSIZE,        // RequestedSize Priority
  DBG_BA_ASSERT,       // Assert Priority
  DBG_BA_COUNT         // AllocCounters Priority
};

enum AfterAllocPriority {
  DBG_AA_ASSERT,      // Assert Priority
  DBG_AA_COUNT,       // AllocCounters Priority
  DBG_AA_ATRACE,      // AllocTrace Priority
  DBG_AA_FTRACE,      // FreeListTrace Priority
  DBG_AA_STRACE       // AllocPStack Priority
};

enum BeforeReallocPriority {
  DBG_BR_RSIZE,       // RequestedSize Priority
  DBG_BR_COUNT,       // AllocCounters Priority
  DBG_BR_ATRACE       // AllocTrace Priority
};

enum AfterReallocPriority {
  DBG_AR_RSIZE,       // RequestedSize Priority
  DBG_AR_COUNT,       // AllocCounters Priority
  DBG_AR_ATRACE       // AllocTrace Priority
};

enum BeforeReleasePriority 
{
  DBG_BRL_RSIZE,      // RequestedSize Priority
  DBG_BRL_ASSERT,     // Assert Priority
  DBG_BRL_COUNT,      // AllocCounters Priority
  DBG_BRL_ATRACE,     // AllocTrace Priority
  DBG_BRL_FTRACE,     // FreeListTrace Priority
  DBG_BRL_STRACE      // AllocPStack Priority
};

enum AfterReleasePriority 
{
  DBG_ARL_COUNT,      // AllocCounters Priority
  DBG_ARL_FTRACE      // FreeListTrace Priority
};

enum BeforeDrefPriority {
  DBG_BD_ASSERT,      // Assert Priority
  DBG_BD_COUNT        // AllocCounters Priority
};

enum AfterDrefPriority {
};

enum BlockSizePriority {
  DBG_BS_RSIZE        // RequestedSize Priority
};

enum FooterPriority {
  DBG_FT_RSIZE,       // RequestedSize Priority
  DBG_FT_DBGINFO      // DebugInfo Priority
};




class ShmDebugFeature;

class ShmDebugFeatureNode {
  ShmDebugFeature *feature;
  int priority;

  ShmDebugFeatureNode *previous;
  ShmDebugFeatureNode *next;
  
  // insert the given debug feature before/after this one
  void InsertBefore(ShmDebugFeatureNode *node);
  void InsertAfter(ShmDebugFeatureNode *node);

public:

  ShmDebugFeatureNode(ShmDebugFeature *f, int p)
    : feature(f), priority(p), previous(NULL), next(NULL) {}

  ShmDebugFeature *Feature() { return feature; }
  int Priority() const { return priority; }
  
  ShmDebugFeatureNode *Previous() { return previous; }
  ShmDebugFeatureNode *Next() { return next; }

  // starting with myself, insert the given debug feature into the list according to
  // its priority 
  void Insert(ShmDebugFeatureNode *);
  
};




class ShmDebugFeature {

protected:
  
  static DbgFreeManager *freeManager;
  static DbgSegmentManager *segmentManager;

  static ShmDebugFeatureNode *beforeDrefEntryPoints;
  static ShmDebugFeatureNode *afterDrefEntryPoints;
  static ShmDebugFeatureNode *beforeAllocateEntryPoints;
  static ShmDebugFeatureNode *afterAllocateEntryPoints;
  static ShmDebugFeatureNode *beforeReallocateEntryPoints;
  static ShmDebugFeatureNode *afterReallocateEntryPoints;
  static ShmDebugFeatureNode *beforeReleaseEntryPoints;
  static ShmDebugFeatureNode *afterReleaseEntryPoints;
  static ShmDebugFeatureNode *blockSizeEntryPoints;
  static ShmDebugFeatureNode *footerEntryPointsHead;
  static ShmDebugFeatureNode *footerEntryPointsTail;
  static int numFooters;
  
  // this is a convenience function for the other register functions to call
  void RegisterFeature(ShmDebugFeatureNode *&entryPoints, ShmDebugFeatureNode *node);

  void RegisterBeforeDref(BeforeDrefPriority);

  void RegisterBeforeAllocate(BeforeAllocPriority priority);
  void RegisterAfterAllocate(AfterAllocPriority priority);

  void RegisterBeforeReallocate(BeforeReallocPriority priority);
  void RegisterAfterReallocate(AfterReallocPriority priority);

  void RegisterBeforeRelease(BeforeReleasePriority priority);
  void RegisterAfterRelease(AfterReleasePriority priority);

  void RegisterFooter(FooterPriority priority);

  void RegisterBlockSize(BlockSizePriority priority);

  static void InitFooterTail();
  
  // if these aren't set, then there are no debug features turned on
  static DbgFreeManager *FreeManager() { return freeManager; }
  static DbgSegmentManager *SegmentManager() { return segmentManager; }
  
public:
  
  ShmDebugFeature() {}
  virtual ~ShmDebugFeature() {}

  // Footer methods
  static int NumFooters() { return numFooters; }
  
  virtual unsigned32 FooterSize() const { return 0; }

  // the location immediately after this footer is passed in, 
  // the location of this footer is returned
  virtual ::byte* FooterInit(::byte *, ShmHeader *, const ev_ShmDebugInfo &) { return NULL; }
  
  virtual ::byte* FooterLocate(const ShmHeader *, ::byte* /*footEnd*/) const { return NULL; }
  
  virtual void BeforeDref(ShmSegmentKey, ShmSegmentOffset) {}
  virtual void AfterDref(void*) {}

  virtual void BeforeAllocate(shmptr&, unsigned32 /*reqSize*/) {}
  virtual void AfterAllocate(ShmHeader*, unsigned32) {}

  virtual void BeforeReallocate(ShmHeader *, unsigned32) {}
  virtual void AfterReallocate(ShmHeader *) {}

  virtual void BeforeRelease( ShmHeader*, bool /*calledForSplit*/ ) {}
  virtual void AfterRelease( ) {}

  virtual unsigned32 BlockSize(const ShmHeader *, unsigned32 size) const
  { return size; }

  // static functions, such as report functions, can call this to make sure their
  // respective feature is enabled. If we were passed an error string, then
  // print our standard error message in it
  static bool IsEnabled(const char* cmdName, EV_RefString *errString = NULL,
                        const char *errMsgName = NULL);

  // These static routines are called by the Debug Managers - they call the
  // corresponding entry points for the features in our lists
  static void BeforeDrefEntryPoints(ShmSegmentKey key, ShmSegmentOffset offset);
  static void AfterDrefEntryPoints(void*);
  
  static unsigned32 TotalFooterSize();
  static void FooterInitEntryPoints(ShmHeader*, const ev_ShmDebugInfo &);

  static ::byte* FooterLocate(const ShmHeader*, FooterPriority);
  
  static void BeforeAllocateEntryPoints(shmptr&, unsigned32 reqSize);
  static void AfterAllocateEntryPoints(ShmHeader*, unsigned32);

  static void BeforeReallocateEntryPoints(ShmHeader *hdr, unsigned32 newSize);
  static void AfterReallocateEntryPoints(ShmHeader *hdr);

  static void BeforeReleaseEntryPoints( ShmHeader* hdr, bool calledForSplit );
  static void AfterReleaseEntryPoints( );

  static unsigned32 BlockSizeEntryPoints(const ShmHeader*);

  // The debug free and segment manager constructors set these
  // If they aren't set, then there are no debug features turned on
  static void SetFreeManager(DbgFreeManager *mgr) { freeManager = mgr; }
  static void SetSegmentManager(DbgSegmentManager *mgr) { segmentManager = mgr; }

};


#endif

