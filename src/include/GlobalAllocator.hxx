#ifndef GLOBALALLOCATOR_HXX
#define GLOBALALLOCATOR_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: GlobalAllocator.hxx

	Created: 02-07-30 .Niraj.

	Purpose:

	History:

 ***************************************************************************/

#ifndef BOARDALLOCATOR_HXX
#include <BoardAllocator.hxx>
#endif

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#ifndef STAGE_DEPENDENCIES
#include <stage_dependencies.h>
#endif

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

/* ***************************************************************************** */

#ifndef MAX_DPM_BOARDS
#define MAX_DPM_BOARDS MAX_CPM_BOARDS
#endif

// Following #defines are used for mixing/separating BoardId with/from BlockIndex 
#define EV_PT_BLOCK_INDEX_MASK 0xFFFFFF00
#define EV_PT_BOARDID_MASK     0x000000FF
#define GET_BOARDID(id_with_index)           ((id_with_index) & EV_PT_BOARDID_MASK)
#define GET_BLOCK_INDEX(id_with_index)      (((id_with_index) & EV_PT_BLOCK_INDEX_MASK) >> 8)
#define BUILD_BOARDID_WITH_INDEX(id, index) (((id) & EV_PT_BOARDID_MASK) | (((index) << 8) & EV_PT_BLOCK_INDEX_MASK))

/* ***************************************************************************** */

class GlobalAllocator {
    static BoardAllocatorArray *DpmBoardArray;			// Actual Dpm board allocators
    static BoardAllocator *DummyCpmBoardAllocator;		// Actual Cpm board allocator is on Ev_exec side
    static BoardAllocator *DummyDpmBoardAllocator;		// Dummy  Dpm board allocator when on boards are selected for given segment

    static void CheckPointers();

    GlobalAllocator (const GlobalAllocator& other);		// Copy constructor    (not implemented)
    GlobalAllocator &operator= (const GlobalAllocator &other);	// Assignment operator (not implemented)

    static int32 NewPatternId;
    static int32 NewContigPatternId;
    static VIntArray PidBoardIdArray;
    static VIntArray ContigPidBoardIdArray;
    static ev_SegmentConfig GlobalAllocSegmentConfig;
    static ev_SegmentConfig *CurrentAllocSegmentConfigPtr;
    static ev_SegmentConfig AllBoardSegmentConfig;
    static boolean MultiSegmentAllocator;
    static boolean ContextPidCache;
public:
    // GlobalAllocator ();
    // ~GlobalAllocator ();
    static void SetMaxPatternSize (ev_PT_patt_types pat_type, int32 max_cpm_size);
    static int32 CheckUnusedMemory (ev_PT_patt_types pat_type, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo, int32 start_address);
    static int32 AllocatePattern (int vsegid, ev_PT_patt_types pat_type, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo, int32 start_address = -1);
    static int32 TotalFreeSpace (int32 vsegment_id, ev_PT_patt_types pat_type);
    static int32 LargestContigFreeSpace (int32 vsegment_id, ev_PT_patt_types pat_type);
    static boolean GetPidDetailsFromAddr (int32 vsegment_id, ev_PT_patt_types pat_type, int32 addr, int32 &pat_id, int32 &start_addr, int32 &end_addr, int32 &offset, int32 &exec_mode);
    static boolean DeletePattern (int32 pat_id);
    static int32 GetPidAddr (int32 pat_id);
    static int32 GetPidSize (int32 pat_id);
    static ev_PT_patt_types GetPidType (int32 pat_id);
    static int32 GetPidPmid (int32 pat_id);
    static int32 GetPidExecMode (int32 pat_id);
    static boolean DeleteContigPattern (short contig_patid);
    static void DebugDump (FILE *fp = stdout, int32 indent = 0);

    static int32 GetNewPatternId ();
    static int32 GetNewContigPatternId ();
    static boolean ValidPid (int32 pat_id);
    static void MakeMultiSegmentAllocator ();
    static void DisableContextPidCache() { ContextPidCache = FALSE; }
    static void EnableContextPidCache() { ContextPidCache = TRUE; }
    static boolean IsContextPidCacheEnabled() { return (ContextPidCache); }
    static void InitializeAllBoardSegmentConfig ();
    static ev_SegmentConfig* GetAllBoardSegmentConfig ();
};

/* ***************************************************************************** */

const int ev_NoMoreBoards = ev_MaxSegmentBits + 1;

class ev_BoardsAllocatorIterator		// iterate a ev_SegmentConfig to get the next board for allocation
{
public:
    ev_BoardsAllocatorIterator (ev_SegmentConfig *seg_config_ptr);
    ev_BoardsAllocatorIterator (const ev_SegmentConfig &seg_config);
    ~ev_BoardsAllocatorIterator ();
    int Start ();
    int Next ();
    void SetCurrentIndexAsStartIndex ();
    const int *GetBoardsData (int &num_boards) const;
private:
    bool Valid;
    int StartIndex;
    int CurrentIndex;
    int NumSegmentBits;
    int SegmentBitArray[ev_MaxSegmentBits];
};

/* ***************************************************************************** */

#endif
