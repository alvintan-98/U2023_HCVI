// ***************************************************************************** 
// DMD_DigCaptMemMgr.cpp
// ***************************************************************************** 

#include "DMD_DigCaptMemMgr.h"
#include "UnisonDriver.h"

#define DIG_CAPT_MEM_SIZE 0x1000000	// 16M

DMD_DigCaptMemMgr * DMD_DigCaptMemMgr::_instance = 0;    // static singleton pointer

DMD_DigCaptMemMgr * DMD_DigCaptMemMgr::getInstance()
{
    if (_instance == 0) {
        _instance = new DMD_DigCaptMemMgr();
    }
    return _instance;
}

int DMD_DigCaptMemMgr::allocate(unsigned int numVecs)
{
    int addr;
    unsigned int size;

    // search the free list for a segment that is closest to the requested size, yet large enough
    AllocMap::iterator closest = _freeMap.end();
    for (AllocMap::iterator itr = _freeMap.begin(); itr != _freeMap.end(); itr++) {
        size = itr->second;
        if (numVecs <= size) {
            if (closest == _freeMap.end() || size < closest->second) {
                closest = itr;
            }
        }
    }

    // if found, use it, otherwise allocate from the memory pool
    if (closest != _freeMap.end()) {
        addr = closest->first;
        size = closest->second;
        _freeMap.erase(closest);
    }
    else {

        if (_nextAvailAddr + numVecs > DIG_CAPT_MEM_SIZE) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "DMD_DigCaptMemMgr: Out of capture memory", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return -1;
        }
        addr = _nextAvailAddr;
        size = numVecs;
        _nextAvailAddr += size;
    }
    _allocMap.insert(std::make_pair(addr, size));
    return addr;
}

bool DMD_DigCaptMemMgr::deallocate(unsigned int address)
{
    // find in allocation list
    AllocMap::iterator itr = _allocMap.find(address);
    if (itr == _allocMap.end()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "DMD_DigCaptMemMgr: Attempt to free unallocated capture memory", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    // If found at the last position in the allocation list (a sorted binary tree), then it's the segment with
    // the highest address.  It must lie just below the lowest available location in the memory pool, so
    // reclaim the space by adjusting the lowest available memory pool address rather than putting the
    // segment on the free list.  If this criteria is not met, then add the segment to the free list.
    AllocMap::iterator last = _allocMap.end();
    if (itr == --last) {
        _nextAvailAddr -= itr->second;
    }
    else {
        _freeMap.insert(*itr);
    }

    // Remove segment from the allocation list.  If the allocation list becomes empty, reclaim the entire free list
    _allocMap.erase(itr);
    if (_allocMap.empty()) {
        _freeMap.clear();
        _nextAvailAddr = 0;
    }
    return true;
}

void DMD_DigCaptMemMgr::debugDump(FILE* fp) const
{
    fprintf(fp, "\nNext Available Addr: %d (0x%x)\n", getNextAvailAddr(), getNextAvailAddr());
    fprintf(fp, "Allocated List:\n");
    for (AllocMap::const_iterator itr = _allocMap.begin(); itr != _allocMap.end(); itr++) {
        fprintf(fp, "    Address: %d (0x%x), Size: %d (0x%x)\n", itr->first, itr->first, itr->second, itr->second);
    }
    fprintf(fp, "Free List:\n");
    for (AllocMap::const_iterator itr = _freeMap.begin(); itr != _freeMap.end(); itr++) {
        fprintf(fp, "    Address: %d (0x%x), Size: %d (0x%x)\n", itr->first, itr->first, itr->second, itr->second);
    }
}
