//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_MemoryManager.cxx
//
// Created: May, 2010
//
// Function: This file contains support classes for HSIO Memory Management.
//           1. Sequence memory manager
//           2. Pattern memory manager
//
// History:
//    5/13/10   NMR  Initial version
//
//

#ifndef HSIO_MEMORYMANAGER_HXX
#include <HSIO_MemoryManager.hxx>
#endif

#ifndef EV_HSIOTIMING_HXX
#endif

#ifndef EV_SEGMENT_HXX
#endif

#ifndef EV_ATTR_HXX
#endif

#ifndef TR_ERROR_CODES_H
#endif

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

#ifndef EVHSIOITERATOR_HXX
#include <evHsioIterators.hxx>
#endif
// #ifndef HSIO_ITERATOR_H
// #include <../support_lib/serdes/hsio/HsioIterator.h>
// #endif

// #include <dev/PinSupport.h>

#ifndef PATTERN_LOAD_H
#endif

// ---------------------------------------------------------------------------

EV_HsioMemoryManager *
GetHsioMemoryManagerPtr ()
{
    static EV_HsioMemoryManagerPtr xs_HsioMemoryManagerPtr;
    EV_HsioMemoryManager *HsioMemManagerPtr = xs_HsioMemoryManagerPtr.dref();
    if (HsioMemManagerPtr == NULL) {
        HsioMemManagerPtr = new (BASE_SHARED_SHMINFO) EV_HsioMemoryManager();
        xs_HsioMemoryManagerPtr = *HsioMemManagerPtr;
    }
    return (HsioMemManagerPtr);
}

// ---------------------------------------------------------------------------

const char *
GetHsioMemoryTypeName (const EV_HsioMemoryType memory_type)
{
    const char *return_name = "Unknown";
    switch (memory_type) {
	case EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER: return_name = "TX_SDRAM_PIN"; break;
	case EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER: return_name = "RX_SDRAM_PIN"; break;
        case EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER: return_name = "TX_BRAM_PIN"; break;
        case EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER: return_name = "RX_BRAM_PIN"; break;
	case EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER:  return_name = "TX_SEQUENCE";  break;
	case EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER:  return_name = "RX_SEQUENCE";  break;
    } // switch (memory_type)
    return (return_name);
} // GetHsioMemoryTypeName ()

// ---------------------------------------------------------------------------
// Class : EV_HsioSubMemoryManager
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// static/class members
// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::NewPatternId = 5;
VIntArray EV_HsioSubMemoryManager::PidLastUsedBlockIndexArray (BASE_SHMINFO, -1, 32);
VIntArray EV_HsioSubMemoryManager::PidBoardIdArray (BASE_SHMINFO, -1, 32);
VIntArray EV_HsioSubMemoryManager::ContigPidLastUsedBlockIndexArray (BASE_SHMINFO, -1, 32);
VIntArray EV_HsioSubMemoryManager::ContigPidBoardIdArray (BASE_SHMINFO, -1, 32);
std::vector<int32> EV_HsioSubMemoryManager::PatternIdFreeList;

// ---------------------------------------------------------------------------
// static/class methods
// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
GetNewPatternId ()
{
    int32 ReturnPatternId = -1;

    if(PatternIdFreeList.empty()) {
        ReturnPatternId = EV_HsioSubMemoryManager::NewPatternId++;
        // wrap back to initial value if reach EVe_RTTS_ERRORS which is 100 below INT_MAX
        if (++EV_HsioSubMemoryManager::NewPatternId >= EVe_RTTS_ERRORS )
            EV_HsioSubMemoryManager::NewPatternId = 5;
    }
    else {
        ReturnPatternId = EV_HsioSubMemoryManager::PatternIdFreeList.back();
        EV_HsioSubMemoryManager::PatternIdFreeList.pop_back();
    }

    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Inside HSMM::GetNewPatternId () = %d", ReturnPatternId);
    return (ReturnPatternId);
} // EV_HsioSubMemoryManager::GetNewPatternId ()

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
GetMaxMemoryAllocators (const EV_HsioMemoryType memory_type)
{
    int32 max_memory_allocators = 0;
    switch (memory_type) {
	case EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
	case EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
	    max_memory_allocators = EV_HSIO_MAX_PIN_ALLOCATOR;
	    break;
	case EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER:
	case EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER:
	default:
	    max_memory_allocators = EV_HSIO_MAX_SEQUENCE_ALLOCATOR;
	    break;
    } // switch (memory_type)
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Inside HSMM::GetMaxMemoryAllocators (%d - %s) = %d", memory_type, GetHsioMemoryTypeName (memory_type), max_memory_allocators);
    return (max_memory_allocators);
} // EV_HsioSubMemoryManager::GetMaxMemoryAllocators ()

// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
GetMaxMemorySize (const EV_HsioMemoryType memory_type)
{
    int32 max_memory_size = 0;
    switch (memory_type) {
	case EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
	case EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
	    max_memory_size = EV_MAX_HSIO_SDRAM_PIN_SIZE;
	    break;
        case EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
            max_memory_size = EV_MAX_HSIO_BRAM_PIN_SIZE;
            break;
	case EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER:
	case EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER:
	default:
	    max_memory_size = EV_MAX_HSIO_SEQUENCE_SIZE;
	    break;
    } // switch (memory_type)
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Inside HSMM::GetMaxMemorySize (%d - %s) = %d", memory_type, GetHsioMemoryTypeName (memory_type), max_memory_size);
    return (max_memory_size);
} // EV_HsioSubMemoryManager::GetMaxMemorySize ()

// ---------------------------------------------------------------------------
// Object methods
// ---------------------------------------------------------------------------

EV_HsioSubMemoryManager::
EV_HsioSubMemoryManager (const EV_HsioMemoryType memory_type) :
    MemoryManagerType (memory_type),
    HsioMemoryAllocatorArray (BASE_SHARED_SHMINFO, EV_HsioSubMemoryManager::GetMaxMemoryAllocators (memory_type)),
    NumAllocatorUsageIndex (0),
    AllocatorUsageIndexArray (BASE_SHARED_SHMINFO, EV_HsioSubMemoryManager::GetMaxMemoryAllocators (memory_type))
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Constructing HSMM::HSMM (memory_type = %d - %s)", memory_type, GetHsioMemoryTypeName (memory_type));
    // Intentionally left blank
} // EV_HsioSubMemoryManager::EV_HsioSubMemoryManager ()

// ---------------------------------------------------------------------------

EV_HsioSubMemoryManager::
~EV_HsioSubMemoryManager ()
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Destructing HSMM::~HSMM () : MemoryManagerType = %d - %s", MemoryManagerType, GetHsioMemoryTypeName (MemoryManagerType));
    int32 num_memory_allocators = HsioMemoryAllocatorArray.LargestDefined () + 1;
    for (int32 index = 0; index < num_memory_allocators; index++) {
	BoardAllocator *HsioMemoryAllocatorPtr = HsioMemoryAllocatorArray[index].dref ();
	if (HsioMemoryAllocatorPtr != NULL) {
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "  Inside HSMM::~HSMM () : Deleting Allocator at index = %d", index);
	    delete HsioMemoryAllocatorPtr;
	    HsioMemoryAllocatorPtr = NULL;
	    HsioMemoryAllocatorArray.Zap (index);
	} // if (HsioMemoryAllocatorPtr != NULL)
    } // for (int32 index = 0; ...)
} // EV_HsioSubMemoryManager::~EV_HsioSubMemoryManager ()

// ---------------------------------------------------------------------------

BoardAllocator *EV_HsioSubMemoryManager::
ObtainHsioMemoryAllocator (int32 index)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::ObtainHsioMemoryAllocator (index = %d)", index);
    BoardAllocator *HsioMemoryAllocatorPtr = NULL;
    int32 max_allocators = EV_HsioSubMemoryManager::GetMaxMemoryAllocators (MemoryManagerType);
    if ((index >= 0) && (index < max_allocators)) {
	HsioMemoryAllocatorPtr = HsioMemoryAllocatorArray[index].dref ();
	if (HsioMemoryAllocatorPtr == NULL) {
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "  Inside HSMM::ObtainHsioMemoryAllocator (...) : Creating new Allocator at index = %d ", index);
	    // Allocate new allocator for the given index
	    HsioMemoryAllocatorPtr = new (BASE_SHARED_SHMINFO) BoardAllocator (index, EV_HsioSubMemoryManager::GetMaxMemorySize (MemoryManagerType));
	    // Save the newly allocated sequence allocator
	    HsioMemoryAllocatorArray[index] = (*HsioMemoryAllocatorPtr);
	} // if (HsioMemoryAllocatorPtr == NULL)
    } // if ((index >= 0) && ...)
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::ObtainHsioMemoryAllocator (index = %d) = 0x%08x", index, HsioMemoryAllocatorPtr);
    return (HsioMemoryAllocatorPtr);
} // EV_HsioSubMemoryManager::ObtainHsioMemoryAllocator ()

// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
CheckUnusedMemory (int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 GlobalAddress)
{
    TR_DEBUG5 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::CheckUnusedMemory (size = %d, contig_patid = %d, from_top = %d, modulo = %d, GlobalAddress = %d)", size, contig_patid, from_top, modulo, GlobalAddress);
    if (GlobalAddress == -1) {
        GlobalAddress = ((from_top == TRUE) ? (EV_HsioSubMemoryManager::GetMaxMemorySize (MemoryManagerType) - 1) : 0);
    } // if (GlobalAddress == -1)
    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "  Inside   HSMM::CheckUnusedMemory (...), GlobalAddress = %d", GlobalAddress);
    bool repeat_search_using_GlobalAddress = true;
    while (repeat_search_using_GlobalAddress) {
        repeat_search_using_GlobalAddress = false;
        for (int32 index = 0; index < NumAllocatorUsageIndex; index++) {
            BoardAllocator *HsioMemoryAllocatorPtr = ObtainHsioMemoryAllocator (AllocatorUsageIndexArray[index]);
            if (HsioMemoryAllocatorPtr != NULL) {
                int32 free_block_index = -1;
                int32 board_address = HsioMemoryAllocatorPtr -> CheckUnusedMemory (GlobalAddress, size, contig_patid, EVP_ExecuteNormal, from_top, modulo, free_block_index);
                TR_DEBUG3 (EV_PT_ALLOC, BIT_10, 0, "  Inside   HSMM::CheckUnusedMemory (...), AllocatorUsageIndexArray[%d] = %d, FreeSpaceAddress = %d", index, AllocatorUsageIndexArray[index], board_address);
                if (board_address == EVe_PT_MEM_FULL) {
                    GlobalAddress = EVe_PT_MEM_FULL;
                    break; // out of for (int32 index = 0; ...) loop
                } // if (board_address == EVe_PT_MEM_FULL)

                else {
                    if ((from_top == FALSE) && (board_address > GlobalAddress)) {
                        GlobalAddress = board_address;
                        repeat_search_using_GlobalAddress = true;
                        break; // out of for (int32 index = 0; ...) loop and start again
                        TR_DEBUG2 (EV_PT_ALLOC, BIT_10, 0, "  Inside   HSMM::CheckUnusedMemory (...), Updating GlobalAddress to %d, due to Board %d", GlobalAddress, AllocatorUsageIndexArray[index]);
                    } // if ((from_top == FALSE) && ...)

                    else if ((from_top == TRUE) && (board_address < GlobalAddress)) {
                        GlobalAddress = board_address;
                        repeat_search_using_GlobalAddress = true;
                        break; // out of for (int32 index = 0; ...) loop and start again
                        TR_DEBUG2 (EV_PT_ALLOC, BIT_10, 0, "  Inside   HSMM::CheckUnusedMemory (...), Updating GlobalAddress to %d, due to Board %d", GlobalAddress, AllocatorUsageIndexArray[index]);
                    } // else if ((from_top == TRUE) && ...)
                } // else part of if (board_address == EVe_PT_MEM_FULL)
            } // if (HsioMemoryAllocatorPtr != NULL)
        } // for (int32 index = 0; ...)
    } // while (repeat_search_using_GlobalAddress)
    TR_DEBUG5 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::CheckUnusedMemory (size = %d, contig_patid = %d, from_top = %d, modulo = %d, ...) = %d)", size, contig_patid, from_top, modulo, GlobalAddress);
    return (GlobalAddress);
} // EV_HsioSubMemoryManager::CheckUnusedMemory ()

// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
AllocatePattern (int32 pgid, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address)
{
    TR_DEBUG6 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::AllocatePattern (pgid = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d)", pgid, size, contig_patid, from_top, modulo, start_address);
    int32 return_pid = EVe_PT_MEM_FULL;
    // Step 1 : Update the AllocatorUsageIndexArray based on current pgid
    UpdateAllocatorUsageIndexArray (pgid);
    // Step 2 : Now allocate the pattern across all AllocatorUsageIndexArray
    int32 GlobalAddress = CheckUnusedMemory (size, contig_patid, from_top, modulo, start_address);
    if ((contig_patid == EVr_PT_HSIO_MEM_ADDR) && (GlobalAddress != start_address)) {
        // Could not force/allocate the pattern memory at the specified location
        return_pid = EVe_PT_MEM_FULL;
    } // if ((contig_patid == EVr_PT_HSIO_MEM_ADDR) && ...)

    else if (GlobalAddress != EVe_PT_MEM_FULL) {
        // Step 2a : Increment the PatternId or ContigPatternId counter value
        if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID) {
            return_pid = EV_HsioSubMemoryManager::GetNewPatternId ();
            // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
            BoardAllocator::SetContigPatternId (return_pid);
            BoardAllocator::SetPatternId (-1);
        } // if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)

        else {
            return_pid = EV_HsioSubMemoryManager::GetNewPatternId ();
            // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
            BoardAllocator::SetContigPatternId (contig_patid);
            BoardAllocator::SetPatternId (return_pid);
        } // else part of if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)
        // Step 2b : Allocate the memory across all AllocatorUsageIndexArray starting from GlobalAddress
        int32 SmallestAllocatorBoardId = INT_MAX;
        for (int32 index = 0; index < NumAllocatorUsageIndex; index++) {
            BoardAllocator *HsioMemoryAllocatorPtr = ObtainHsioMemoryAllocator (AllocatorUsageIndexArray[index]);
            if (HsioMemoryAllocatorPtr != NULL) {
                int32 board_pid = HsioMemoryAllocatorPtr -> AllocatePattern (EVr_PT_SINGLE_SEGMENT_VSEGID, GlobalAddress, size, contig_patid, EVP_ExecuteNormal, from_top, modulo);
                if (AllocatorUsageIndexArray[index] < SmallestAllocatorBoardId) {
                    SmallestAllocatorBoardId = AllocatorUsageIndexArray[index];
                } // if (AllocatorUsageIndexArray[index] < SmallestAllocatorBoardId)
            } // if (HsioMemoryAllocatorPtr != NULL)

            else {
                return_pid = EVe_PT_MEM_ERROR;
            } // else part of if (HsioMemoryAllocatorPtr != NULL)
        } // for (int32 index = 0; ...)
        // Step 2c: Update the global Pid/ContigPid BoardIdArray for faster reverse lookup
        if (SmallestAllocatorBoardId != INT_MAX) {
            if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID) {
                EV_HsioSubMemoryManager::ContigPidLastUsedBlockIndexArray [return_pid] = BoardAllocator::GetCachedLastUsedBlockIndex ();
                EV_HsioSubMemoryManager::ContigPidBoardIdArray [return_pid] = SmallestAllocatorBoardId;
            } // if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)

            else {
                EV_HsioSubMemoryManager::PidLastUsedBlockIndexArray [return_pid] = BoardAllocator::GetCachedLastUsedBlockIndex ();
                EV_HsioSubMemoryManager::PidBoardIdArray [return_pid] = SmallestAllocatorBoardId;
            } // else part of if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)
        } // if (SmallestAllocatorBoardId != INT_MAX)
    } // else if (GlobalAddress != EVe_PT_MEM_FULL)
    TR_DEBUG7 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::AllocatePattern (pgid = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d) = %d", pgid, size, contig_patid, from_top, modulo, start_address, return_pid);
    return (return_pid);
} // EV_HsioSubMemoryManager::AllocatePattern ()

// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
AllocatePattern (const UTL::PinML &pins, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address)
{
    TR_DEBUG5 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::AllocatePattern (PinML, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d)", size, contig_patid, from_top, modulo, start_address);
    int32 return_pid = EVe_PT_MEM_FULL;
    // Step 1 : Update the AllocatorUsageIndexArray based on current pgid
    UpdateAllocatorUsageIndexArray (pins);
    // Step 2 : Now allocate the pattern across all AllocatorUsageIndexArray
    int32 GlobalAddress = CheckUnusedMemory (size, contig_patid, from_top, modulo, start_address);
    if ((contig_patid == EVr_PT_HSIO_MEM_ADDR) && (GlobalAddress != start_address)) {
        // Could not force/allocate the pattern memory at the specified location
        return_pid = EVe_PT_MEM_FULL;
    } // if ((contig_patid == EVr_PT_HSIO_MEM_ADDR) && ...)

    else if (GlobalAddress != EVe_PT_MEM_FULL) {
        // Step 2a : Increment the PatternId or ContigPatternId counter value
        if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID) {
            return_pid = EV_HsioSubMemoryManager::GetNewPatternId ();
            // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
            BoardAllocator::SetContigPatternId (return_pid);
            BoardAllocator::SetPatternId (-1);
        } // if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)

        else {
            return_pid = EV_HsioSubMemoryManager::GetNewPatternId ();
            // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
            BoardAllocator::SetContigPatternId (contig_patid);
            BoardAllocator::SetPatternId (return_pid);
        } // else part of if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)
        // Step 2b : Allocate the memory across all AllocatorUsageIndexArray starting from GlobalAddress
        int32 SmallestAllocatorBoardId = INT_MAX;
        for (int32 index = 0; index < NumAllocatorUsageIndex; index++) {
            BoardAllocator *HsioMemoryAllocatorPtr = ObtainHsioMemoryAllocator (AllocatorUsageIndexArray[index]);
            if (HsioMemoryAllocatorPtr != NULL) {
                int32 board_pid = HsioMemoryAllocatorPtr -> AllocatePattern (EVr_PT_SINGLE_SEGMENT_VSEGID, GlobalAddress, size, contig_patid, EVP_ExecuteNormal, from_top, modulo);
                if (AllocatorUsageIndexArray[index] < SmallestAllocatorBoardId) {
                    SmallestAllocatorBoardId = AllocatorUsageIndexArray[index];
                } // if (AllocatorUsageIndexArray[index] < SmallestAllocatorBoardId)
            } // if (HsioMemoryAllocatorPtr != NULL)

            else {
                return_pid = EVe_PT_MEM_ERROR;
            } // else part of if (HsioMemoryAllocatorPtr != NULL)
        } // for (int32 index = 0; ...)
        // Step 2c: Update the global Pid/ContigPid BoardIdArray for faster reverse lookup
        if (SmallestAllocatorBoardId != INT_MAX) {
            if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID) {
                EV_HsioSubMemoryManager::ContigPidLastUsedBlockIndexArray [return_pid] = BoardAllocator::GetCachedLastUsedBlockIndex ();
                EV_HsioSubMemoryManager::ContigPidBoardIdArray [return_pid] = SmallestAllocatorBoardId;
            } // if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)

            else {
                EV_HsioSubMemoryManager::PidLastUsedBlockIndexArray [return_pid] = BoardAllocator::GetCachedLastUsedBlockIndex ();
                EV_HsioSubMemoryManager::PidBoardIdArray [return_pid] = SmallestAllocatorBoardId;
            } // else part of if (contig_patid == EVr_PT_HSIO_ALLOCATE_CONTIG_PATTERN_ID)
        } // if (SmallestAllocatorBoardId != INT_MAX)
    } // else if (GlobalAddress != EVe_PT_MEM_FULL)
    TR_DEBUG6 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::AllocatePattern (PinML, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d) = %d", size, contig_patid, from_top, modulo, start_address, return_pid);
    return (return_pid);
} // EV_HsioSubMemoryManager::AllocatePattern ()

// ---------------------------------------------------------------------------

void EV_HsioSubMemoryManager::
UpdateAllocatorUsageIndexArray (int32 pgid)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::UpdateAllocatorUsageIndexArray (pgid = %d)", pgid);
    // Clear the AllocatorUsageIndexArray before filling it up
    NumAllocatorUsageIndex = 0;
    int32 resolution = 16;
    evHsioIterator::ev_hsio_filter hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_16;
    switch (MemoryManagerType) {
	case EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
	case EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
	    resolution = 4;
	    hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_4;  // fmt016, one allocator per HSIO Lane
	    break;
	case EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER:
	case EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER:
	default:
	    resolution = 16;
	    hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_16;  // fmt016, one allocator per HSIO Lapis
	    break;
    } // switch (MemoryManagerType)
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "  Inside   HSMM::UpdateAllocatorUsageIndexArray (...) : resolution = %d, hsio_iterator_filter = %d", resolution, (int)hsio_iterator_filter);
    ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
    evHsioIterator Loop (pgid, hsio_iterator_filter, &loaded_sites);
    int32 chnl = TR_NULL_PIN;
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	int32 hsio_allocator_usage_index = (HSIO_MAP_TO_NORMAL_CH (chnl) + resolution) / resolution;
	TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "  Inside   HSMM::UpdateAllocatorUsageIndexArray (...) : hsio_allocator_usage_index = %d", hsio_allocator_usage_index);
	AllocatorUsageIndexArray[NumAllocatorUsageIndex++] = hsio_allocator_usage_index;
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::UpdateAllocatorUsageIndexArray (pgid = %d)", pgid);
} // EV_HsioSubMemoryManager::UpdateAllocatorUsageIndexArray ()

// ---------------------------------------------------------------------------

void EV_HsioSubMemoryManager::
UpdateAllocatorUsageIndexArray (const UTL::PinML &pins)
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::UpdateAllocatorUsageIndexArray (PinML)");
    // Clear the AllocatorUsageIndexArray before filling it up
    NumAllocatorUsageIndex = 0;
    int32 resolution = 16;
    evHsioIterator::ev_hsio_filter hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_16;
    switch (MemoryManagerType) {
	case EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
	case EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
        case EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
	    resolution = 4;
	    hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_4;  // fmt016, one allocator per HSIO Lane
	    break;
	case EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER:
	case EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER:
	default:
	    resolution = 16;
	    hsio_iterator_filter = evHsioIterator::ev_hsio_chan_grp_16;  // fmt016, one allocator per HSIO Lapis
	    break;
    } // switch (MemoryManagerType)
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "  Inside   HSMM::UpdateAllocatorUsageIndexArray (...) : resolution = %d, hsio_iterator_filter = %d", resolution, (int)hsio_iterator_filter);
    ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
    evHsioIterator Loop (pins, hsio_iterator_filter, &loaded_sites);
    int32 chnl = TR_NULL_PIN;
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	int32 hsio_allocator_usage_index = (HSIO_MAP_TO_NORMAL_CH (chnl) + resolution) / resolution;
	TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "  Inside   HSMM::UpdateAllocatorUsageIndexArray (...) : hsio_allocator_usage_index = %d", hsio_allocator_usage_index);
	AllocatorUsageIndexArray[NumAllocatorUsageIndex++] = hsio_allocator_usage_index;
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::UpdateAllocatorUsageIndexArray (PinML)");
} // EV_HsioSubMemoryManager::UpdateAllocatorUsageIndexArray ()


// ---------------------------------------------------------------------------

bool EV_HsioSubMemoryManager::
DeletePattern (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::DeletePattern (pat_id = %d)", pat_id);
    // If any of the board has that pat_id, return true, else false
    bool return_status = false;
    if ((pat_id >= 0) && (pat_id < EV_HsioSubMemoryManager::PidBoardIdArray.GetSize ())) {
	int32 start_allocator_index = EV_HsioSubMemoryManager::PidBoardIdArray [pat_id];
	if (start_allocator_index < 0)
	    start_allocator_index = 0;
	int32 num_memory_allocators = HsioMemoryAllocatorArray.LargestDefined () + 1;
	for (int32 index = start_allocator_index; index < num_memory_allocators; index++) {
	    BoardAllocator *HsioMemoryAllocatorPtr = HsioMemoryAllocatorArray[index].dref ();
	    if (HsioMemoryAllocatorPtr != NULL) {
		return_status |= HsioMemoryAllocatorPtr -> DeletePattern (pat_id);
	    } // if (HsioMemoryAllocatorPtr != NULL)
	} // for (int32 index = 0; ...)
	if (return_status) {
	    EV_HsioSubMemoryManager::PidLastUsedBlockIndexArray.Zap (pat_id);	// Zap to default value, as pat_id is no longer valid
            EV_HsioSubMemoryManager::PidBoardIdArray.Zap (pat_id);
            EV_HsioSubMemoryManager::PatternIdFreeList.push_back(pat_id); // return pat_id back to free list to be reuse
	} // if (return_status)
    } // if ((pat_id >= 0) && ...)
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::DeletePattern (pat_id = %d) = %d", pat_id, return_status);
    return (return_status);
} // EV_HsioSubMemoryManager::DeletePattern ()


// ---------------------------------------------------------------------------

int32 EV_HsioSubMemoryManager::
GetPidAddr (int32 pat_id) const
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering HSMM::GetPidAddr (pat_id = %d)", pat_id);
    // If any of the board has that pat_id, return pat_id's address, else -1
    int32 return_addr = -1;
    if ((pat_id >= 0) && (pat_id < EV_HsioSubMemoryManager::PidBoardIdArray.GetSize ())) {
        int32 block_index = EV_HsioSubMemoryManager::PidLastUsedBlockIndexArray [pat_id];
        int32 board_id = EV_HsioSubMemoryManager::PidBoardIdArray [pat_id];
        int32 num_memory_allocators = HsioMemoryAllocatorArray.LargestDefined () + 1;
        if ((board_id >= 0) && (board_id < num_memory_allocators)) {
            // Check in the the 1st board (board_id)
            const BoardAllocator *HsioMemoryAllocatorPtr = HsioMemoryAllocatorArray[board_id].dref ();
            if (HsioMemoryAllocatorPtr != NULL) {
                return_addr = HsioMemoryAllocatorPtr -> GetPidAddress (pat_id, block_index);
            } // if (HsioMemoryAllocatorPtr != NULL)
        } // if ((board_id >= 0) && ...)
    } // if ((pat_id >= 0) && ...)
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HSMM::GetPidAddr (pat_id = %d) = %d", pat_id, return_addr);
    return (return_addr);
} // EV_HsioSubMemoryManager::GetPidAddr ()

// ---------------------------------------------------------------------------

void EV_HsioSubMemoryManager::
DebugDump (FILE *fp, int32 indent) const
{
    if (fp != NULL) {
	fprintf (fp, "%sDebugDump of EV_HsioSubMemoryManager (MemoryManagerType = %d - %s):\n", EV_NS(BaseSharedObject::Indent (indent)), MemoryManagerType, GetHsioMemoryTypeName (MemoryManagerType));
	int32 num_memory_allocators = HsioMemoryAllocatorArray.LargestDefined () + 1;
	for (int32 index = 0; index < num_memory_allocators; index++) {
	    const BoardAllocator *HsioMemoryAllocatorPtr = HsioMemoryAllocatorArray[index].dref ();
	    if (HsioMemoryAllocatorPtr != NULL) {
		HsioMemoryAllocatorPtr -> DebugDump (fp, indent + 1);
	    } // if (HsioMemoryAllocatorPtr != NULL)
	} // for (int32 index = 0; ...)
	bool add_comma = false;
	fprintf (fp, "%sNumAllocatorUsageIndex: %d, AllocatorUsageIndexArray: { ", EV_NS(BaseSharedObject::Indent (indent + 1)), NumAllocatorUsageIndex); //SPR 161389
	for (int32 index = 0; index < NumAllocatorUsageIndex; index++) {
	    if (add_comma) {
		fprintf (fp, ", ");
	    } // if (add_comma)
	    fprintf (fp, "%d", AllocatorUsageIndexArray[index]);
	    add_comma = true;
	} // for (int32 index = 0; ...)
	fprintf (fp, " }\n");
	fprintf (fp, "%sEnd of DebugDump of EV_HsioSubMemoryManager (MemoryManagerType = %d - %s)\n", EV_NS(BaseSharedObject::Indent (indent)), MemoryManagerType, GetHsioMemoryTypeName (MemoryManagerType));
    } // if (fp != NULL)
} // EV_HsioSubMemoryManager::DebugDump ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class : EV_HsioSubMemoryManager
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EV_HsioMemoryManager::
EV_HsioMemoryManager () :
    HsioSubMemoryManagerArray (BASE_SHARED_SHMINFO, 16)
{
    // Intentionally left blank
} // EV_HsioMemoryManager::EV_HsioMemoryManager ()

// ---------------------------------------------------------------------------

EV_HsioMemoryManager::
~EV_HsioMemoryManager ()
{
    for (int index = (int)EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER; index < (int)EV_HSIO_MAX_MEMORY_MANAGER; index++) {
	EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = HsioSubMemoryManagerArray[index].dref ();
	if (HsioSubMemoryManagerPtr != NULL) {
	    delete HsioSubMemoryManagerPtr;
	    HsioSubMemoryManagerPtr = NULL;
	    HsioSubMemoryManagerArray.Zap (index);
	} // if (HsioSubMemoryManagerPtr != NULL)
    } // for (int index = (int)EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER; ...)
} // EV_HsioMemoryManager::~EV_HsioMemoryManager ()

// ---------------------------------------------------------------------------

EV_HsioSubMemoryManager *EV_HsioMemoryManager::
ObtainHsioMemoryManager (const EV_HsioMemoryType memory_type)
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Entering HMM::ObtainHsioMemoryManager (memory_type = %d - %s)", memory_type, GetHsioMemoryTypeName (memory_type));
    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = NULL;
    if ((memory_type >= EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER) && (memory_type < EV_HSIO_MAX_MEMORY_MANAGER)) {
	HsioSubMemoryManagerPtr = HsioSubMemoryManagerArray[(int)memory_type].dref ();
	if (HsioSubMemoryManagerPtr == NULL) {
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "  Inside   HMM::ObtainHsioMemoryManager (...) - Allocating EV_HsioSubMemoryManager for memory_type: %d", memory_type);
	    // Allocate new SubMemory Manager for the given memory_type
	    HsioSubMemoryManagerPtr = new (BASE_SHARED_SHMINFO) EV_HsioSubMemoryManager (memory_type);
	    // Save the newly allocated SubMemory Manager
	    HsioSubMemoryManagerArray[(int)memory_type] = (*HsioSubMemoryManagerPtr);
	} // if (HsioSubMemoryManagerPtr == NULL)
    } // if ((memory_type >= EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER) && ...)
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Exiting  HMM::ObtainHsioMemoryManager (memory_type = %d - %s) = 0x%08x", memory_type, GetHsioMemoryTypeName (memory_type), HsioSubMemoryManagerPtr);
    return (HsioSubMemoryManagerPtr);
} // EV_HsioMemoryManager::ObtainHsioMemoryManager ()

// ---------------------------------------------------------------------------

int32 EV_HsioMemoryManager::
AllocatePattern (const EV_HsioMemoryType memory_type, int32 pgid, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address)
{
    TR_DEBUG8 (EV_PT_ALLOC, BIT_11, 0, "Entering HMM::AllocatePattern (memory_type = %d - %s, pgid = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d)", memory_type, GetHsioMemoryTypeName (memory_type), pgid, size, contig_patid, from_top, modulo, start_address);
    int32 return_pid = EVe_PT_MEM_ERROR;
    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = ObtainHsioMemoryManager (memory_type);
    if (HsioSubMemoryManagerPtr != NULL) {
	return_pid = HsioSubMemoryManagerPtr -> AllocatePattern (pgid, size, contig_patid, from_top, modulo, start_address);
    } // if (HsioSubMemoryManagerPtr != NULL)
    TR_DEBUG9 (EV_PT_ALLOC, BIT_11, 0, "Exiting HMM::AllocatePattern (memory_type = %d - %s, pgid = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d) = %d", memory_type, GetHsioMemoryTypeName (memory_type), pgid, size, contig_patid, from_top, modulo, start_address, return_pid);
    return (return_pid);
} // EV_HsioMemoryManager::AllocatePattern ()

// ---------------------------------------------------------------------------

int32 EV_HsioMemoryManager::
AllocatePattern (const EV_HsioMemoryType memory_type, const UTL::PinML &pins, int32 size, int32 contig_patid, bool from_top, int32 modulo, int32 start_address)
{
    TR_DEBUG7 (EV_PT_ALLOC, BIT_11, 0, "Entering HMM::AllocatePattern (memory_type = %d - %s, PinML, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d)", memory_type, GetHsioMemoryTypeName (memory_type), size, contig_patid, from_top, modulo, start_address);
    int32 return_pid = EVe_PT_MEM_ERROR;
    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = ObtainHsioMemoryManager (memory_type);
    if (HsioSubMemoryManagerPtr != NULL) {
	return_pid = HsioSubMemoryManagerPtr -> AllocatePattern (pins, size, contig_patid, from_top, modulo, start_address);
    } // if (HsioSubMemoryManagerPtr != NULL)
    TR_DEBUG8 (EV_PT_ALLOC, BIT_11, 0, "Exiting HMM::AllocatePattern (memory_type = %d - %s, PinML, size = %d, contig_patid = %d, from_top = %d, modulo = %d, start_address = %d) = %d", memory_type, GetHsioMemoryTypeName (memory_type), size, contig_patid, from_top, modulo, start_address, return_pid);
    return (return_pid);
} // EV_HsioMemoryManager::AllocatePattern ()


// ---------------------------------------------------------------------------

bool EV_HsioMemoryManager::
DeletePattern (const EV_HsioMemoryType memory_type, int32 pat_id)
{
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Entering HMM::DeletePattern (memory_type = %d - %s, pat_id = %d)", memory_type, GetHsioMemoryTypeName (memory_type), pat_id);
    bool return_status = false;
    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = HsioSubMemoryManagerArray[(int)memory_type].dref ();
    if (HsioSubMemoryManagerPtr != NULL) {
	return_status = HsioSubMemoryManagerPtr -> DeletePattern (pat_id);
    } // if (HsioSubMemoryManagerPtr != NULL)
    TR_DEBUG4 (EV_PT_ALLOC, BIT_11, 0, "Exiting HMM::DeletePattern (memory_type = %d - %s, pat_id = %d) = %d", memory_type, GetHsioMemoryTypeName (memory_type), pat_id, return_status);
    return (return_status);
} // EV_HsioMemoryManager::DeletePattern ()


// ---------------------------------------------------------------------------

int32 EV_HsioMemoryManager::
GetPidAddr (const EV_HsioMemoryType memory_type, int32 pat_id) const
{
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Entering HMM::GetPidAddr (memory_type = %d - %s, pat_id = %d)", memory_type, GetHsioMemoryTypeName (memory_type), pat_id);
    int32 return_addr = -1;
    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = HsioSubMemoryManagerArray[(int)memory_type].dref ();
    if (HsioSubMemoryManagerPtr != NULL) {
	return_addr = HsioSubMemoryManagerPtr -> GetPidAddr (pat_id);
    } // if (HsioSubMemoryManagerPtr != NULL)
    TR_DEBUG4 (EV_PT_ALLOC, BIT_11, 0, "Exiting HMM::GetPidAddr (memory_type = %d - %s, pat_id = %d) = %d", memory_type, GetHsioMemoryTypeName (memory_type), pat_id, return_addr);
    return (return_addr);
} // EV_HsioMemoryManager::GetPidAddr ()

// ---------------------------------------------------------------------------

void EV_HsioMemoryManager::
DebugDump (FILE *fp, int32 indent) const
{
    if (fp != NULL) {
	fprintf (fp, "%sDebugDump of EV_HsioMemoryManager:\n", EV_NS(BaseSharedObject::Indent (indent)));
	for (int index = (int)EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER; index < (int)EV_HSIO_MAX_MEMORY_MANAGER; index++) {
	    EV_HsioSubMemoryManager *HsioSubMemoryManagerPtr = HsioSubMemoryManagerArray[index].dref ();
	    if (HsioSubMemoryManagerPtr != NULL) {
		HsioSubMemoryManagerPtr -> DebugDump (fp, indent + 1);
	    } // if (HsioSubMemoryManagerPtr != NULL)
	} // for (int index = (int)EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER; ...)
	fprintf (fp, "%sEnd of DebugDump of EV_HsioMemoryManager\n", EV_NS(BaseSharedObject::Indent (indent)));
    } // if (fp != NULL)
} // EV_HsioMemoryManager::DebugDump ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
