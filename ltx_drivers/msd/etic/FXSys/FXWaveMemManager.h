#ifndef FX_WAVEMEM_MANAGER_H
#define FX_WAVEMEM_MANAGER_H

#include <Pgid.hxx>
#include <FXConst.h>
#include <map>
#include "PMM.h"

class FxWaveform;

class FxWaveMemManager {
 public:
    FxWaveMemManager ( void ); // Constructor;
    ~FxWaveMemManager ( void ); // Destructor

    void Init ( unsigned int Size ); // Specifies memory size
    unsigned int alloc ( const EV_Pgid& pins, unsigned int size ); // Allocate area
    unsigned int size ( const EV_Pgid& pins, unsigned int ptr );
    unsigned int modalloc ( const EV_Pgid& pins, unsigned int size, unsigned int module); // Allocate area by module
    unsigned int free ( const EV_Pgid& pins, unsigned int ptr );								// Free area
    unsigned int GetStartAddress ( const EV_Pgid& pins, unsigned int ptr );	// returns start address for the allocated block,


 private:
    PMM _boardMemoryManagers[Num_MSD_PECs];

    // update the content of _usedBoards[Num_MSD_PECs]
    void updateUsedBoardsFromPins (const EV_Pgid &pins);
    boolean _usedBoards[Num_MSD_PECs]; // temp data holder
};

#endif// FX_WAVEMEM_MANAGER_H

