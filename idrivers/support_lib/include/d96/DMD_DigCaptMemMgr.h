#ifndef DMD_DIG_CAPT_MEM_MGR_H
#define DMD_DIG_CAPT_MEM_MGR_H

// ***************************************************************************** 
// DMD_DigCaptMemMgr.h
// ***************************************************************************** 

#include <map>
#include <stdio.h>

// This class implements a singleton memory manager for Diamond DCM Capture Memory.  Memory segments
// can be allocated and deallocated.  The class maintains an allocation list, a free list, and a
// notion of the next available address from the heap.  A deallocated segment is returned to the
// heap if possible, but there is no other attempt to combine freed segments.  Whenever possible,
// an allocation request will select a segment from the free list with the closest possible size
// to that requested.

class DMD_DigCaptMemMgr {
    public:
        ~DMD_DigCaptMemMgr() {}

        // get pointer to singleton
        static DMD_DigCaptMemMgr* getInstance();

        // allocate DCM chunk of size numVecs - returns ptr to starting address
        int allocate(unsigned int numVecs);

        // deallocate DCM chunk starting at address
        bool deallocate(unsigned int address);

        // get next available DCM address. This should only be used by fail capture routines to get a
        //     capture starting address.  The size of the capture is unknown ahead of time as it depends
        //     on the number of DUT failures.  So a DCM chunk cannot be pre-allocated as is done
        //     for capturing timing stored states.
        unsigned int getNextAvailAddr() const { return _nextAvailAddr; }

        // for unit testing
        int getAllocSize() const { return _allocMap.size(); }
        int getFreeSize() const { return _freeMap.size(); }
        void debugDump(FILE* fp) const;

    private:
        // singleton
        DMD_DigCaptMemMgr() : _nextAvailAddr(0) {}

        // no copies allowed
        DMD_DigCaptMemMgr(const DMD_DigCaptMemMgr &);
        DMD_DigCaptMemMgr & operator=(const DMD_DigCaptMemMgr &);

        // map<unsigned int addr, unsigned int size>
        typedef std::map<unsigned int, unsigned int> AllocMap;

        AllocMap _allocMap;             // allocated DCM chunks
        AllocMap _freeMap;              // de-allocated DCM chunks
        unsigned int _nextAvailAddr;    // next available DCM address

        static DMD_DigCaptMemMgr * _instance;
};

#endif // DMD_DIG_CAPT_MEM_MGR_H
