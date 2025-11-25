
#ifndef CSCache_H
#define CSCache_H

/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2001, Credence Systems Corporation                          |
 |  7899 Lexington, Suite 201                                                 |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Credence. No part of this program may be      |
 |  copied, transmitted, or duplicated by any means without prior written     |
 |  approval of Credence.                                                     |
 |                                                                            |
 *============================================================================*/

/*============================================================================*
 | Purpose: This is used to manage a piece of memory used as a cache.
 |          When a caller wishes to put something into the cache, this determines
 |          the address to place it.  This also kicks cache entries out if need be.
 |          It provides the ability to determine if an entry is in cache or has
 |          been kicked out.
 |          Typical use would be to manage an IQ board's on-board memory as
 |          a cache, but other uses may be possible.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"




const CSUInt32 illegalEntryNum = 0;
const CSUInt32 maxCSCacheSize = (CSUInt32)(100e6f);

INTERNAL_USE_FILE




class RFTOOLS_LINKSPEC entryStruct
{
  public:

  CSUInt32 m_entryNum;
  CSUInt32 m_startAddress;
  CSUInt32 m_size;
  entryStruct* m_next;

  void constructorGuts
  (
    CSUInt32 entryNum,
    CSUInt32 startAddress,
    CSUInt32 size,
    entryStruct* next
  );
  entryStruct
  (
    CSUInt32 entryNum,
    CSUInt32 startAddress,
    CSUInt32 size,
    entryStruct* next
  );
  entryStruct();
}; // class entryStruct

typedef entryStruct* entryStructPtr;



class RFTOOLS_LINKSPEC CSCache
{

public:



/*============================================================================*
     Constructor
     Throws CSStatus if size is zero or > maxCSCacheSize
     size is the memory size you want to manage.
     For example, if there are 50 words in your memory, and you
     want to manage it as words, then size = 50.
 *============================================================================*/
CSCache(CSUInt32 size);



/*============================================================================*
    Destructor
    deletes all entries and puts cache into state you'd see
    right after construction.
 *============================================================================*/
~CSCache();



/*============================================================================*
    Call this if you want none of your physical address blocks to
    end with a 0x0e in the ls nibble.
    This is used for IQ boards that have the triggering bug that makes
    them not work if the last address of the waveform being played has
    a 0x0e in the ls nibble.
 *============================================================================*/
void DontEndWith_0x0E();



/*============================================================================*
    This returns true if the entry numbers are getting dangerously
    close to the max.
    Call this and if it returns true, you should clear the cache.
 *============================================================================*/
CSBoolean entryNumsAreGettingStale();



/*============================================================================*
    deletes all cache entries and resets cache to what you'd
    find right after construction.
 *============================================================================*/
void clearCache();


/*============================================================================*
    Prints all cache entries.
 *============================================================================*/
void printCache();



/*============================================================================*
    indicates whether the desired entry will fit in cache.
    Note: this returns false if the requested size is zero because
          addToCache will fail if you attempt to add a zero size entry.
 *============================================================================*/
CSBoolean willFitInCache(CSUInt32 size);



/*============================================================================*
    finds an entry in the cache (or not).
    It returns true if it found the entryNum.
    Also returns the physical address where this entry lives in memory.
 *============================================================================*/
CSBoolean isInCache
(
    CSUInt32 entryNum,
    CSUInt32& physicalAddress
) const;



CSUInt32 GetLength
(
    CSUInt32 entryNum
) const;




/*============================================================================*
    Add an item to the cache.
    Returns the new entry number.
    Attempts to add after the most recently added entry.
    Failing that, it inserts new entry at the beginning of memory
    and kicks entries out until the new entry fits.
    Throws CSStatus if
    1) size is zero or
    2) size requested too large to fit in cache, or
    3) internal pointer failure (should never happen if code is correct).
    The returned parameter physicalAddress is the address where
    the first sample is to be placed in memory.
 *============================================================================*/
CSUInt32 addToCache
(
    CSUInt32 size,
    CSUInt32& physicalAddress
);



// private members ===================================================
// private members ===================================================
// private members ===================================================
// private members ===================================================



private:



CSBoolean addToCache
(
  CSUInt32& entryNum,
  CSUInt32  size,
  CSUInt32  vAddress1,
  CSUInt32  vAddress2,
  CSUInt32  vAddress3,
  CSUInt32& pStartAddress,
  CSUInt32& pAddress1,
  CSUInt32& pAddress2,
  CSUInt32& pAddress3
);
void constructorGuts();
entryStructPtr createEntry
(
    CSUInt32& entryNum,
    CSUInt32 startAddress,
    CSUInt32 size,
    entryStructPtr next
);
entryStructPtr deleteEntry(entryStructPtr ptr);
entryStructPtr findEntry(const CSUInt32 entryNum) const;
CSUInt32 memAfterThisEntryToVeryEnd(entryStructPtr ptr);
CSUInt32 sizeOfEntryPlusUnusedTrailer(entryStructPtr ptr);
CSUInt32 sizeOfUnusedTrailer(entryStructPtr ptr);
entryStructPtr makeRoomStartingHere
(
    entryStructPtr ptr,
    CSUInt32 size
);
entryStructPtr makeRoomAfterThis
(
    entryStructPtr ptr,
    CSUInt32 size
);



// member variables ===================================================
// member variables ===================================================
// member variables ===================================================
// member variables ===================================================
// member variables ===================================================

CSUInt32 m_totalCacheSize, m_nextEntryNum;
entryStructPtr m_entriesPtr, m_mraPtr;
CSBoolean m_dontEndWith_0x0E;



}; // class CSCache



#ifdef CS_CACHE_TEST // being compiled into the test program
void testCSCache(void);
#endif // CS_CACHE_TEST


#endif // CSCache_H
