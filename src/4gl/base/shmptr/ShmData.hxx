//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmData.hxx
// Created: Apr 28, 2004
// Description:
//  The shared memory segment and free managers themselves contain data that needs to
//  be shared between all the EnVision processes. The ShmData class creates and
//  manages the shared memory segment that contains all the data for the shared
//  memory managers.
//

#ifndef SHMDATA_HXX
#define SHMDATA_HXX

#include "ShmTypeDefs.hxx"

class ShmSegmentData;
class FreeListSizeData;
class ShmFreeNodeList;
class DbgManagerData;

class ShmData {
private:
  static ::byte *segment;
  static bool makeDebugData;
  
  static void Initialize();
  static ::byte* Segment();

  static unsigned32 SEGMENT_DATA_OFFSET;
  static unsigned32 SMALL_FREE_LIST_SIZE_DATA_OFFSET;
  static unsigned32 SMALL_FREE_LIST_OFFSET;
  static unsigned32 LARGE_FREE_LIST_SIZE_DATA_OFFSET;
  static unsigned32 LARGE_FREE_LIST_OFFSET;
  static unsigned32 MASTER_FREE_LIST_SIZE_DATA_OFFSET;
  static unsigned32 MASTER_FREE_LIST_OFFSET;
  static unsigned32 DEBUG_MANAGER_DATA_OFFSET;
  static unsigned32 TOTAL_SEGMENT_SIZE;
  
public:
  static void DeleteInstance();
  
  static ShmSegmentData* SegmentData();
  static unsigned32 SegmentSize();
  static bool SegmentExists();
  
  static FreeListSizeData* SmallFreeListSizeData();
  static ShmFreeNodeList* SmallFreeList();
  static FreeListSizeData* LargeFreeListSizeData();
  static ShmFreeNodeList* LargeFreeList();
  static FreeListSizeData* MasterFreeListSizeData();
  static ShmFreeNodeList* MasterFreeList();
  static DbgManagerData* DebugManagerData();

  // The C++ arrays of objects allocated with new[] add space for a header when
  // using at least some compilers (discovered it using WS6)
  // This utility will figure out how big this header space is.
  static unsigned32 GetCArrayOverhead();
};

#endif


