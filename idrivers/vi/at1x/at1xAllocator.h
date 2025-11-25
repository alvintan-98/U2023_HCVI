#pragma once
// *****************************************************************************
// at1xAllocator.h
// AT1x sequence command allocator
// *****************************************************************************
#include <vector>
#include "dev/UTLBurstSupport.h"

//-------------------------------------------------------------------------------------------
//                    AT1xAllocator Class based on UTL_PatternAllocator
//-------------------------------------------------------------------------------------------

class AT1xAllocator : public UTLMTDPatAllocator {
    public:

        // get singleton instance
        static AT1xAllocator *Instance();

        bool AllocCommand(const utl_IPinML& pins, int pid, unsigned int numCommands);
        // Get location and length for a specified pattern id (pid).  Also returns the pins supplied
        // when the pattern region was allocated.
        bool GetCommandInfo(int pid, unsigned int &location, unsigned int &length);

        // Find a pattern id for a given physical location on a given tester channel (pin).
        // Also returns the address offset into the pattern region containing the given location.
        // In an MTD application, the same location address may be contained within more than one memory
        // region.  The tester channel (pin) is required to distinguish between memory regions.
        // using UTLMTDPatAllocator::FindPid;
        // int FindPid(const utl_PinSRec& pin, unsigned int location, unsigned int &offset) const;

        // allocate a new pid; guarenteed to be unique for this type driver
        int AllocPid();

        // free a pid for reuse
        void FreePid(int pid);

        // Static API
        // convert between the number of user commands in the memory and the number of memory words 
        // required to store the sequence command in AT1x memory
        static int convertCommandsToMemoryLocations (int commands);
        static int convertMemoryLocationsToCommands (int memoryLocations);

        using UTLMTDPatAllocator::GetLargestFreeSize;
        unsigned int GetLargestFreeSize(const utl_IPinML& pins) const;

        void DebugDump(FILE* fp, int indent) const;

        void LoadAT1xSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment);

    private:

        // singleton
        AT1xAllocator();
        ~AT1xAllocator();

        // no copies or assignments
        AT1xAllocator(const AT1xAllocator &);
        AT1xAllocator &operator= (const AT1xAllocator &);

        void GetSegmentIds(const utl_IPinML& iPins, std::vector<unsigned int>& segmentIds) const;
        // int GetGlobalSegmentId(unsigned int segId) const;

        std::vector<int> m_freePidStack;
        int m_nextFreePid;
        std::vector<unsigned int> m_UsedSegIds;
};

