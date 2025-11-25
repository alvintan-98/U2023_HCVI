//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugFeatures.cxx
// Created: Aug 30, 2004
// Description:
//   The ShmDebugFeature class provides a sophisticated entry point API for inserting
//   debug code before/after all the major shared memory management entry points. In
//   addition, debug features can add footer information as needed to each block of
//   allocated shared memory. The classes in this file provide the underlying debug
//   feature framework. Specific debug features are implemented in their own files as
//   subclasses of ShmDebugFeature.
//
//   See the AddNewShmFeature.README file for instructions on adding and using shared
//   memory debug features. 
//
#include "ShmDebugFeatures.hxx"

#include "../ShmHeader.hxx"



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
// class ShmDebugFeatureNode
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

void ShmDebugFeatureNode::InsertBefore(ShmDebugFeatureNode *node)
{
  if (node == NULL)
    return;
  
  // we are inserting node between my current previous and myself
  // point node's previous to my current previous and node's next to me
  node->previous = previous;  // same assignment if previous is null or not
  node->next = this;
  
  // point my current previous's next to node and point my previous to node
  if (previous != NULL)
    previous->next = node;
  previous = node; 
}

void ShmDebugFeatureNode::InsertAfter(ShmDebugFeatureNode *node)
{
  if (node == NULL)
    return;

  // we are inserting node between myself and my current next
  // point node's next to my current next and node's previous to me
  node->next = next;
  node->previous = this;

  // point my current next's previous to node and point my next to node 
  if (next != NULL)
    next->previous = node;
  next = node;
}


void ShmDebugFeatureNode::Insert(ShmDebugFeatureNode *newNode)
{
  int newPriority = newNode->Priority();
  
  for (ShmDebugFeatureNode *node = this; node != NULL; node = node->next)
    if (newPriority < node->priority) {
      node->InsertBefore(newNode);
      break;
    }
    else if (node->next == NULL) {
      node->InsertAfter(newNode);
      break;
    }
}




////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                           class ShmDebugFeature
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

DbgFreeManager *ShmDebugFeature::freeManager = NULL;
DbgSegmentManager *ShmDebugFeature::segmentManager = NULL;


ShmDebugFeatureNode *ShmDebugFeature::beforeDrefEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::afterDrefEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::beforeAllocateEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::afterAllocateEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::beforeReallocateEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::afterReallocateEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::beforeReleaseEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::afterReleaseEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::blockSizeEntryPoints = NULL;
ShmDebugFeatureNode *ShmDebugFeature::footerEntryPointsHead = NULL;
ShmDebugFeatureNode *ShmDebugFeature::footerEntryPointsTail = NULL;
int ShmDebugFeature::numFooters = 0;


bool ShmDebugFeature::IsEnabled(const char* cmdName, EV_RefString *errMsg,
                                const char *errMsgName)
{
  bool enabled = (segmentManager != NULL) && ENVDebugOptionCallback::IsEnabled(cmdName);

  if (!enabled  &&  (errMsg != NULL)) {
    errMsg->concatSprintf("Sorry - cannot generate %s report.\n",
                          errMsgName == NULL ? cmdName : errMsgName);
    if (segmentManager == NULL) {
      errMsg->concat("There are no shared memory debug features enabled.\n");
      errMsg->concat("Features must be enabled in the envision setup file.\n");
    }
    else {
      errMsg->concat("That shared memory debug feature is not enabled.\n");
      errMsg->concatSprintf("%s must be enabled in the envision setup file.\n", cmdName);
    }
  }
    
  return enabled;
}



//////////////////////////////////////////////////////////////////
//
//  Feature Registration
//

void ShmDebugFeature::RegisterFeature(ShmDebugFeatureNode *&entryPoints,
                                      ShmDebugFeatureNode *newNode)
{
  if (entryPoints == NULL)
    entryPoints = newNode;
  else {
    entryPoints->Insert(newNode);

    // entryPoints is the head of our list - if we inserted before then it will now
    // have a previous and we need to point the head to the newNode
    if (entryPoints->Previous() != NULL)
      entryPoints = newNode;
  }
}

void ShmDebugFeature::RegisterBeforeDref(BeforeDrefPriority priority)
{
  RegisterFeature(beforeDrefEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterBeforeAllocate(BeforeAllocPriority priority)
{
  RegisterFeature(beforeAllocateEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterAfterAllocate(AfterAllocPriority priority)
{
  RegisterFeature(afterAllocateEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterBeforeReallocate(BeforeReallocPriority priority)
{
  RegisterFeature(beforeReallocateEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterAfterReallocate(AfterReallocPriority priority)
{
  RegisterFeature(afterReallocateEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterBeforeRelease( BeforeReleasePriority priority )
{
  RegisterFeature(beforeReleaseEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterAfterRelease( AfterReleasePriority priority )
{
  RegisterFeature(afterReleaseEntryPoints, new ShmDebugFeatureNode(this, priority));
}

void ShmDebugFeature::RegisterFooter(FooterPriority priority)
{
  RegisterFeature(footerEntryPointsHead, new ShmDebugFeatureNode(this, priority));
  numFooters++;
}

void ShmDebugFeature::RegisterBlockSize(BlockSizePriority priority)
{
  RegisterFeature(blockSizeEntryPoints, new ShmDebugFeatureNode(this, priority));
}


inline void ShmDebugFeature::InitFooterTail()
{
  // The assumption is that by the time this is called from either
  // FooterInitEntryPoints or FooterLocate that no more footers will be added
  if (footerEntryPointsTail == NULL  &&  footerEntryPointsHead != NULL) {
    footerEntryPointsTail = footerEntryPointsHead;
    while (footerEntryPointsTail->Next() != NULL)
      footerEntryPointsTail = footerEntryPointsTail->Next();
  }
  
}




//////////////////////////////////////////////////////////////////
//
//  Feature Entry Points
//
void ShmDebugFeature::BeforeDrefEntryPoints(ShmSegmentKey key, ShmSegmentOffset offset)
{
  for (ShmDebugFeatureNode *node = beforeDrefEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->BeforeDref(key, offset);
}

void ShmDebugFeature::AfterDrefEntryPoints(void *ptr)
{
  for (ShmDebugFeatureNode *node = afterDrefEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->AfterDref(ptr);
}

void ShmDebugFeature::FooterInitEntryPoints(ShmHeader *header,
                                            const ev_ShmDebugInfo &dbgInfo)
{
  // Find the tail of the footer entry points list if we haven't already
  InitFooterTail();

  ::byte *locationAfter = (::byte*)header + header->GetFullSize();
  for (ShmDebugFeatureNode *node = footerEntryPointsTail;
       node != NULL; node = node->Previous())
    locationAfter = node->Feature()->FooterInit(locationAfter, header, dbgInfo);
}

unsigned32 ShmDebugFeature::TotalFooterSize()
{
  unsigned32 size = 0;
  for (ShmDebugFeatureNode *node = footerEntryPointsHead;
       node != NULL; node = node->Next())
    size += node->Feature()->FooterSize();
  return size;
}

::byte* ShmDebugFeature::FooterLocate(const ShmHeader *header, FooterPriority priority)
{
  // Find the tail of the footer entry points list if we haven't already
  InitFooterTail();
  
  ::byte* location = NULL;
  ::byte *locationAfter = (::byte*)header + header->GetFullSize();
  for (ShmDebugFeatureNode *node = footerEntryPointsTail;
       node != NULL; node = node->Previous()) {
    location = node->Feature()->FooterLocate(header, locationAfter);

    // we use the footer's priority to identify which footer we are trying to locate
    // this means all footer priorities must be unique
    if (node->Priority() == priority)
      return location;
    else
      locationAfter = location;
  }
  
  // if we are here we did not find a footer with the given priority
  return NULL;
}

void ShmDebugFeature::BeforeAllocateEntryPoints(shmptr &ptr, unsigned32 reqSize)
{
  for (ShmDebugFeatureNode *node = beforeAllocateEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->BeforeAllocate(ptr, reqSize);
}

void ShmDebugFeature::AfterAllocateEntryPoints(ShmHeader *header, 
                                               unsigned32 reqSize)
{
  for (ShmDebugFeatureNode *node = afterAllocateEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->AfterAllocate(header, reqSize);
}

void ShmDebugFeature::BeforeReallocateEntryPoints(ShmHeader *hdr, unsigned32 newSize)
{
  for (ShmDebugFeatureNode *node = beforeReallocateEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->BeforeReallocate(hdr, newSize);
}

void ShmDebugFeature::AfterReallocateEntryPoints(ShmHeader *hdr)
{
  for (ShmDebugFeatureNode *node = afterReallocateEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->AfterReallocate(hdr);
}

void ShmDebugFeature::BeforeReleaseEntryPoints( ShmHeader* hdr, bool calledForSplit )
{
  for (ShmDebugFeatureNode* node = beforeReleaseEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->BeforeRelease(hdr, calledForSplit);
}

void ShmDebugFeature::AfterReleaseEntryPoints()
{
  for (ShmDebugFeatureNode* node = afterReleaseEntryPoints;
       node != NULL; node = node->Next())
    node->Feature()->AfterRelease();
}

unsigned32 ShmDebugFeature::BlockSizeEntryPoints(const ShmHeader *header)
{
  unsigned32 size = header->GetInternalBlockSize();
  for (ShmDebugFeatureNode *node = blockSizeEntryPoints;
       node != NULL; node = node->Next())
    size = node->Feature()->BlockSize(header, size);

  return size;
}


