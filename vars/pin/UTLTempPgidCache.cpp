#include <iostream>
#include <UTLTempPgidCache.h>
#include <stdexcept>

using namespace std;
//
// helper stream insertion operators for debug output
ostream &operator<< (ostream &out, set<int> pins)
{
    out << "(";
    for (set<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); pinsItr++)
        out << *pinsItr << ",";
    out << ")";
    return out;
}
ostream &operator<< (ostream &out, vector<int> pins)
{
    out << "(";
    for (vector<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); pinsItr++)
        out << *pinsItr << ",";
    out << ")";
    return out;
}
//
// This class contains a cache of temporary pgids. Just pass in a vector of pgids (must represent
// individual pins) and a pinlist will be generated with a new pgid. The class tracks the list of
// pins associated with each pgid, so if the same list is requested more than once, it will return
// the already made pgid from the cache rather than making a new one. If the cache is full, pgids 
// are recycled using a least recently used priority.
int UTLTempPgidCache::
GetPgid (int *pins, int npins) 
{
    vector<int> pinsVec(pins, pins+npins); return GetPgid (pinsVec); 
}

int UTLTempPgidCache::
GetPgid (const vector<int> &pins)
{
    LTXC::Cosmos::Mutex::Lock lockit(mtx);
    int pgid = -1;
    if (pins.size() == 1)
    {
        // only one pin, just return it as the pgid
        pgid = pins.at(0);
    }
    else
    {
        UTL::PinML pinml;
        // search the cache for the requested pin list
        map<vector<int>, UTL::PinML>::iterator lb = pinListToPinMLMap.lower_bound(pins);
        // found the requested pin list already in the cache
        if (lb != pinListToPinMLMap.end() && pins == lb->first)
        {
            pinml = lb->second;
            lastPinMLUsage.remove(pinml);  // update usage
            lastPinMLUsage.push_front(pinml);
        }
        // did not find the requested list in the cache 
        else
        {
            pinml = GetPinMLToReplace();
            for (std::vector<int>::const_iterator pinsItr = pins.begin(); pinsItr != pins.end(); pinsItr++)
                pinml += UTL_GetPinMFromPgid(*pinsItr);
            pinListToPinMLMap.insert (make_pair (pins, pinml));
            lastPinMLUsage.push_front(pinml); // update usage
        }
        pgid = UTL_GetPgidFromPinML(pinml);
    }
    return pgid;
}

//
// return the least recently used pgid and update the usage
UTL::PinML UTLTempPgidCache::
GetPinMLToReplace ()
{
    UTL::PinML pinml; // if the map is not full, we will just return this new, empty

    if (pinListToPinMLMap.size() >= CACHE_SIZE)
    {
        // get the least recently used entry in the cache
        pinml = lastPinMLUsage.back();
        // update the usage
        lastPinMLUsage.pop_back();
        // now find the cache entry that goes with it and delete it
        for (std::map<std::vector<int>, UTL::PinML>::iterator pinListToPinMLMapItr = pinListToPinMLMap.begin(); 
            pinListToPinMLMapItr != pinListToPinMLMap.end(); )
            if (pinListToPinMLMapItr->second == pinml)
                pinListToPinMLMap.erase (pinListToPinMLMapItr++);
            else
                ++pinListToPinMLMapItr;
        //
        // This should wipe out the old contents of the PinML without deallocating the pgid
        while (pinml.GetNumPins() > 0)
            pinml.Erase(0);
    }
    return pinml;
}

// This is a singleton
UTLTempPgidCache *UTLTempPgidCache::
GetInstance()
{
    LTXC::Cosmos::Mutex::Lock lockit(mtx);
    if (!utlTempPgidCacheInstancePtr)
        utlTempPgidCacheInstancePtr = new UTLTempPgidCache();
    return utlTempPgidCacheInstancePtr;
}

// Initialize the cache
void UTLTempPgidCache::
Init()
{
    LTXC::Cosmos::Mutex::Lock lockit(mtx);
    utlTempPgidCacheInstancePtr->pinListToPinMLMap.clear(); // Clearing the map will destroy the PinMLs and deallocate all of the pin lists
    utlTempPgidCacheInstancePtr->lastPinMLUsage.clear();    // clear the usage
}

// Returns maximum temp pgid managed, before re-use
int UTLTempPgidCache::
GetCacheLimit()
{
    return UTLTempPgidCache::CACHE_SIZE;
}

const int UTLTempPgidCache::CACHE_SIZE = 256; // size of the pgid cache
UTLTempPgidCache *UTLTempPgidCache::utlTempPgidCacheInstancePtr = NULL; // pointer to the cache singleton obect
LTXC::Cosmos::Mutex UTLTempPgidCache::mtx;
