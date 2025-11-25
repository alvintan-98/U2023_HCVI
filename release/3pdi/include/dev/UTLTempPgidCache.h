//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLTempPgidCache.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// This file contains a class to cache pgids for temporary use
// 2012-05-16 par
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#pragma once
#include <map>
#include <iostream>
#include <dev/PinSupport.h>
#include "cosmlib/thread_support/Mutex.h"
//
// This class contains a cache of temporary pgids. Just pass in a std::vector of pgids (must represent
// individual pins) and a pinstd::list will be generated with a new pgid. The class tracks the std::list of
// pins associated with each pgid, so if the same std::list is requested more than once, it will return
// the already made pgid from the cache rather than making a new one. If the cache is full, pgids 
// are recycled using a least recently used priority.
class UTLTempPgidCache
{
public:
    int GetPgid (int *pins, int npins);
    int GetPgid (const std::vector<int> &pins);
    // This is a singleton
    static UTLTempPgidCache *GetInstance();
    static void Init(); // Initialize the cache
    static int GetCacheLimit(); // Returns maximum temp pgid managed, before re-use

private:
    static LTXC::Cosmos::Mutex mtx;
    static const int CACHE_SIZE;
    UTL::PinML GetPinMLToReplace ();// Find the least recently used pgid, delete it from the cache and update the usage
    UTLTempPgidCache() {}; // private constructor is private. Use the GetInstance() function instead.

    static UTLTempPgidCache *utlTempPgidCacheInstancePtr; // pointer to the singleton instance
    std::map<std::vector<int>, UTL::PinML> pinListToPinMLMap; // map from the pin std::list to the pgid assigned
    std::list<UTL::PinML> lastPinMLUsage; // array of pgids in the order in which they were last used
};
