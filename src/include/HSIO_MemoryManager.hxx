#ifndef HSIO_MEMORYMANAGER_HXX
#define HSIO_MEMORYMANAGER_HXX

//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_MemoryManager.hxx
//
// Created: May, 2010
//
// Function: This file contains support classes for HSIO Memory Management.
//           1. Hsio memory manager (generic memory manager class hsio)
//           2. Hsio system memory manager (wrapper for Tx Sequence allocator,
//                                                      Rx Sequence allocator,
//                                                      Tx Pin/Lane allocator,
//                                                  and Rx Pin/Lane allocator).
//
// History:
//    5/23/10   NMR  Initial version
//
//

#ifndef BOARDALLOCATOR_HXX
#include <BoardAllocator.hxx>
#endif

#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif

#ifndef ARRAY_TYPEDEFS_HXX
#include <array_typedefs.hxx>
#endif

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif

// #include <utl_PinML.h>

// Need to move to common hsio include file
const int32 EV_MAX_HSIO_SEQUENCE_SIZE = 1024;
const int32 EV_MAX_HSIO_SDRAM_PIN_SIZE = (128 / 2) * 1024 * 1024;  // Each address contains two symbols, hence its 64M symbols
const int32 EV_MAX_HSIO_BRAM_PIN_SIZE = ( 16 / 2) * 1024;  // Each address contains two symbols, hence its 8K symbols
const int32 EV_HSIO_MAX_SEQUENCE_ALLOCATOR = EV_HSIO_MAX_SD_NUM;  // One per SD/Lapis
const int32 EV_HSIO_MAX_PIN_ALLOCATOR = (EV_HSIO_MAX_CHANNEL / EV_HSIO_CHANNELS_PER_LANE);  // One per Lane
#define EVr_PT_HSIO_MEM_ADDR EVr_PT_DPM_MEM_ADDR
#define EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID EVr_PT_ALLOCATE_CONTIG_PATTERN_ID
#define EVe_PT_MEM_ERROR EVe_PT_BAD_ID

// Following #defines are used for mixing/separating BoardId with/from BlockIndex 
#define EV_PT_BLOCK_INDEX_MASK 0xFFFFFF00
#define EV_PT_BOARDID_MASK     0x000000FF
#define GET_BOARDID(id_with_index)           ((id_with_index) & EV_PT_BOARDID_MASK)
#define GET_BLOCK_INDEX(id_with_index)      (((id_with_index) & EV_PT_BLOCK_INDEX_MASK) >> 8)
#define BUILD_BOARDID_WITH_INDEX(id, index) (((id) & EV_PT_BOARDID_MASK) | (((index) << 8) & EV_PT_BLOCK_INDEX_MASK))

// Public enumerations
enum EV_HsioMemoryType {
    EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER,
    EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER,
    EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER,
    EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER,
    EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER,
    EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER,
    EV_HSIO_MAX_MEMORY_MANAGER
}; // enum EV_HsioMemoryType

const char *GetHsioMemoryTypeName (const EV_HsioMemoryType memory_type);

// ---------------------------------------------------------------------------

class EV_HsioSubMemoryManager : public BaseSharedObject {
public:
    // Public methods
    EV_HsioSubMemoryManager (const EV_HsioMemoryType memory_type);
    ~EV_HsioSubMemoryManager ();

    // APIs for the sequence memory manager
    int32 AllocatePattern (int32 pgid, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address = -1);
    int32 AllocatePattern (const UTL::PinML &pins, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address = -1);
    int32 TotalFreeSpace (int32 pgid) const;
    int32 TotalFreeSpace (const UTL::PinML &pins) const;


    bool DeletePattern (int32 pat_id);


    int32 GetPidAddr (int32 pat_id) const;

    // API for debugging the object
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;

private:
    // Private data members
    EV_HsioMemoryType MemoryManagerType;  // Type of the hsio memory manager
    BoardAllocatorArray HsioMemoryAllocatorArray;  // array of hsio memory allocators
    int32 NumAllocatorUsageIndex;  // # of allocator usage for given Pgid/PinML in AllocatorUsageIndexArray
    IntArray AllocatorUsageIndexArray;  // array containing allocator usage index information for given Pgid/PinML

    // Private methods
    EV_HsioSubMemoryManager (const EV_HsioSubMemoryManager &other); // Copy constructor (not implemented)
    EV_HsioSubMemoryManager &operator= (const EV_HsioSubMemoryManager &other); // Assignment operator (not implemented)
    BoardAllocator *ObtainHsioMemoryAllocator (int32 hsio_allocator_index);
    int32 CheckUnusedMemory (int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address);
    void UpdateAllocatorUsageIndexArray (int32 pgid);
    void UpdateAllocatorUsageIndexArray (const UTL::PinML &pins);

    // Private static/class data members
    static int32 NewPatternId;
    static VIntArray PidLastUsedBlockIndexArray;
    static VIntArray PidBoardIdArray;
    static VIntArray ContigPidLastUsedBlockIndexArray;
    static VIntArray ContigPidBoardIdArray;
    static std::vector<int32> PatternIdFreeList;

    // Private staic/class data methods
    static int32 GetNewPatternId ();
    static int32 GetMaxMemoryAllocators (const EV_HsioMemoryType memory_type);
    static int32 GetMaxMemorySize (const EV_HsioMemoryType memory_type);
}; // class EV_HsioSubMemoryManager

// ---------------------------------------------------------------------------

class EV_HsioMemoryManager : public BaseSharedObject {
public:
    // Public methods
    EV_HsioMemoryManager ();
    ~EV_HsioMemoryManager ();

    int32 AllocatePattern (const EV_HsioMemoryType memory_type, int32 pgid, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address = -1);
    int32 AllocatePattern (const EV_HsioMemoryType memory_type, const UTL::PinML &pins, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address = -1);


    bool DeletePattern (const EV_HsioMemoryType memory_type, int32 pat_id);


    int32 GetPidAddr (const EV_HsioMemoryType memory_type, int32 pat_id) const;

    // API for debugging the object
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;

private:
    // Private data members
    EV_HsioSubMemoryManagerArray HsioSubMemoryManagerArray;

    // Private methods
    EV_HsioMemoryManager (const EV_HsioMemoryManager &other); // Copy constructor (not implemented)
    EV_HsioMemoryManager &operator= (const EV_HsioMemoryManager &other); // Assignment operator (not implemented)
    EV_HsioSubMemoryManager *ObtainHsioMemoryManager (const EV_HsioMemoryType memory_type);
}; // class EV_HsioMemoryManager

// ---------------------------------------------------------------------------

#endif
