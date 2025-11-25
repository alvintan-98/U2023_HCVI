#include "EVm_Iterator.h"
#include "FXWaveMem.h"

FxWaveMemManager::FxWaveMemManager()
{
    // empty
}

FxWaveMemManager::~FxWaveMemManager()
{
    // empty
}

void FxWaveMemManager::updateUsedBoardsFromPins (const EV_Pgid &pins)
{
    // mark the used boards in the array of booleans
    for(int i = 0; i < Num_MSD_PECs; i++) {
	_usedBoards[i] = false;
    }
    MsdChannelIterator i(pins, MSD_LOADED_SITES);
    for (i.Start(); !i.Done(); i.Next()) {
	_usedBoards[PEC_IDX_FROM_CHAN(i.Channel())] = true;
    }
}

void FxWaveMemManager::Init ( unsigned int Size )
{
    for(int i = 0; i < Num_MSD_PECs; i++) {
	_boardMemoryManagers[i].Init(Size);
    }
}

unsigned int FxWaveMemManager::alloc ( const EV_Pgid& pins, unsigned int size )
{
    unsigned int module = 1;
    return modalloc(pins, size, module);
}

unsigned int FxWaveMemManager::size ( const EV_Pgid& pins, unsigned int ptr )
{
    unsigned int size = 0, prev_size = 0;

    updateUsedBoardsFromPins(pins);

    // make sure that the PMM.size() call returns the same value across all used boards, otherwise, return 0
    for(int i = 0; i < Num_MSD_PECs; i++) {
	if(_usedBoards[i]) {
	    size = _boardMemoryManagers[i].size(ptr);
	    if(size == 0) {
		return 0; // Give up
	    }
	    else {
		if(prev_size == 0) {
		    prev_size = size;
		}
		else {
		    if(size != prev_size) {
			return 0;
		    }
		}
	    }
	}
    }
    return size;
}

unsigned int FxWaveMemManager::modalloc ( const EV_Pgid& pins, unsigned int size, unsigned int module)
{
    unsigned int prev_mem_loc = PMMADDRNOTVALID, avail_mem_loc = PMMADDRNOTVALID;

    updateUsedBoardsFromPins(pins);

    // find the first available memory location on first board that is used
    for(int i = 0; i < Num_MSD_PECs; i++) {
	if(_usedBoards[i]) {
	    avail_mem_loc = _boardMemoryManagers[i].find_free_mem_at_or_beyound(0,size,module);
	    if(avail_mem_loc == PMMADDRNOTVALID) {
		return avail_mem_loc; // couldn't find any free memory of this "size" on this board. Give up
	    }
	    break; // found the avail_mem_loc
	}
    }

    // make sure that the same memory location works for all other used boards. Otherwise,
    // find a new available location to try again, untill going off the end of the memory
    while(prev_mem_loc != avail_mem_loc) {
	prev_mem_loc = avail_mem_loc;
	for(int i = 0; i < Num_MSD_PECs; i++) {
	    if(_usedBoards[i]) {
		bool ret_avail = _boardMemoryManagers[i].is_mem_free_at(avail_mem_loc, size);
		// if this avail_mem_loc doesn't work for this board, we'll try to find a new location
		if(ret_avail == false) {
		    avail_mem_loc = _boardMemoryManagers[i].find_free_mem_at_or_beyound(prev_mem_loc, size, module);
		    if(avail_mem_loc == PMMADDRNOTVALID) {
			return avail_mem_loc; // Give up
		    }
		    break; // found a new avail_mem_loc
		}
	    }
	}
    }

    // actually allocate memory
    for(int i = 0; i < Num_MSD_PECs; i++) {
	if(_usedBoards[i]) {
	    avail_mem_loc = _boardMemoryManagers[i].alloc_at(avail_mem_loc, size);
	    if(avail_mem_loc == PMMADDRNOTVALID) {
		return avail_mem_loc; // Give up
	    }
	}
    }

    return avail_mem_loc;
}

unsigned int FxWaveMemManager::free ( const EV_Pgid& pins, unsigned int ptr )
{
    unsigned int start_addr = GetStartAddress(pins, ptr);
    if((size(pins, ptr) == 0) || start_addr == PMMADDRNOTVALID) {
	return PMMADDRNOTVALID;
    }
    for(int i = 0; i < Num_MSD_PECs; i++) {
	if(_usedBoards[i]) {
	    _boardMemoryManagers[i].free(ptr);
	}
    }
    return start_addr;
}

unsigned int FxWaveMemManager::GetStartAddress ( const EV_Pgid& pins, unsigned int ptr )
{
    unsigned int start_addr = PMMADDRNOTVALID, prev_start_addr = PMMADDRNOTVALID;

    updateUsedBoardsFromPins(pins);

    // make sure that the PMM.start_addr() call returns the same value across all used boards, otherwise, return 0
    for(int i = 0; i < Num_MSD_PECs; i++) {
	if(_usedBoards[i]) {
	    start_addr = _boardMemoryManagers[i].GetStartAddress(ptr);
	    if(start_addr == PMMADDRNOTVALID) {
		return start_addr; // Give up
	    }
	    else {
		if(prev_start_addr == PMMADDRNOTVALID) {
		    prev_start_addr = start_addr;
		}
		else {
		    if(start_addr != prev_start_addr) {
			return PMMADDRNOTVALID;
		    }
		}
	    }
	}
    }
    return start_addr;
}
