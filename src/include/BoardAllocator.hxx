#ifndef BOARDALLOCATOR_HXX
#define BOARDALLOCATOR_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: BoardAllocator.hxx

	Created: 02-07-30 .Niraj Rangwala.

	Purpose:

	History:

 ***************************************************************************/

#ifndef FLATARRAY_HXX
#include <FlatArray.hxx>
#endif

/* ***************************************************************************** */

typedef struct {
    int32 start_address;
    int32 block_size;
    int32 pattern_id;
    short contig_pattern_id;
    char exec_mode;
    char free_block;
    int32 vseg_id;
    int32 next_block_index;
    int32 prev_block_index;
} BLOCK;

/* ***************************************************************************** */

class BoardAllocator : public BaseSharedObject {
private:
    FlatArray BlocksArray;
    short BoardId;
    short OverflowFlag;
    int32 LargestNextFreeIndex;
    int32 CachedNextFreeIndexBlock;
    int32 CachedMaxSize;
    int32 FirstBlockIndex;
    int32 LastBlockIndex;

    static int32 CurrentPatternId;
    static int32 CurrentContigPatternId;
    static int32 CachedLastUsedBlockIndex;

    BoardAllocator (const BoardAllocator &other);		// Copy constructor (not implemented)
    BoardAllocator &operator= (const BoardAllocator &other);
    void AssignmentExceptBoardId (const BoardAllocator &other);
    int32 GetNextFreeBlockIndex ();
    int32 GetCachedNextFreeIndexBlock () const;
    int32 GetFirstBlockIndex () const;
    int32 GetLastBlockIndex () const;
    void SetBoardId (short board);
    void SetTotalMemorySize (int32 size);
    void SetCachedNextFreeIndexBlock (int32 index);
    void SetFirstBlockIndex (int32 index);
    void SetLastBlockIndex (int32 index);
public:
    BoardAllocator ();
    BoardAllocator (int32 board, int32 total_memory_size);
    ~BoardAllocator ();
    BLOCK *operator[] (int32 index);
    BLOCK *operator[] (int32 index) const;
    short GetBoardId () const;
    short GetOverflowFlag () const;
    int32 GetTotalFreeSpace () const;
    int32 GetLargestFreeSpace () const;
    int32 CheckUnusedMemory (int32 addr, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo, int32 &free_block_index) const;
    int32 AllocatePattern (int32 vsegment_id, int32 addr, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo);
    int32 ForceAddPatternAtEnd (int32 vsegment_id, int32 size, int32 pat_id, short contig_patid, short exec_mode);
    int32 GetPidAddress (int32 pat_id, int32 block_index = -1) const;
    int32 GetPidSize (int32 pat_id, int32 block_index = -1) const;
    int32 GetPidPmid (int32 pat_id, int32 block_index = -1) const;
    int32 GetPidExecMode (int32 pat_id, int32 block_index = -1) const;
    boolean GetPidDetailsFromAddr (int32 vsegment_id, int32 addr, int32 &pat_id, int32 &start_addr, int32 &end_addr, int32 &offset, int32 &exec_mode) const;
    boolean DeletePattern (int32 pat_id);
    boolean DeleteContigPattern (short contig_patid);
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;
    void Zap ();

    static void SetPatternId (int32 pat_id);
    static int32 GetPatternId ();
    static void SetContigPatternId (int32 contig_patid);
    static int32 GetContigPatternId ();
    static int32 GetCachedLastUsedBlockIndex ();

    friend class GlobalAllocator;
};

/* ***************************************************************************** */

#endif
