//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLTempPgidCacheSUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2012-05-16 par
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxSutMacros.h>
#include "UTLTempPgidCache.h"
#include "TestProg.hxx"
#include <set>

using namespace UTL;
using namespace std;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool Setup(void)
{
    BaseSymbol *lb = (BaseSymbol*)TR_FindSymbol("Adapterboard_6_Sites");
    EV_CURTP->SetActiveLoadboard(lb);

    return true;
}

ostream &operator<< (ostream &out, vector<int> pins)
{
    out << "(";
    for (vector<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); pinsItr++)
        out << *pinsItr << ",";
    out << ")";
    return out;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(UTLTempPgidCache)
{
    int cacheSize = 0;
    UTLTempPgidCache *cache = UTLTempPgidCache::GetInstance();
    PinML allPins("All_Pins"); // this pinlist consists of pins 0-15
    vector<int> pins;
    utl_IPinML mypins = UTL_GetInternalPinML(allPins);
    set<int> originalPinSet;
    set<int> generatedPgids;
    // start with a set to cull duplicates
    for (utl_IPinMLIter pItr = mypins.Begin(); !pItr.End(); ++pItr )
        originalPinSet.insert ((*pItr).GetPgid());
    // use the set to initialize a vector
    vector<int> originalPinList ( originalPinSet.begin(), originalPinSet.end());

    int numPins = originalPinSet.size();
    for (int pin1Idx = 0; pin1Idx < numPins-2; pin1Idx++)
        for (int pin2Idx = pin1Idx+1; pin2Idx < numPins-1; pin2Idx++)
            for (int pin3Idx = pin2Idx+1; pin3Idx < numPins; pin3Idx++)
            {
                vector<int> pinlist;
                pinlist.push_back (originalPinList[pin1Idx]);
                pinlist.push_back (originalPinList[pin2Idx]);
                pinlist.push_back (originalPinList[pin3Idx]);

                // if the cache is not yet full (under 256), we should be getting a fresh pgid
                // otherwise we should be recycling one.
                int pgid = cache->GetPgid (pinlist);
                int expectedCount = (generatedPgids.size() < 256) ? 0 : 1;
                CHECK (generatedPgids.count(pgid) == expectedCount);
                generatedPgids.insert(pgid);

                // this should be a cache hit, and get the same pgid as before
                int pgid2 = cache->GetPgid (pinlist);
                CHECK (pgid2 == pgid);

                // check the generated pgid matches the requested pinlist
                PinML pinml = UTL_GetPinMLFromPgid(pgid);
                for (int ii = 0; ii < pinml.GetNumPins(); ii++)
                {
                    PinM pinm = pinml[ii];
                    CHECK (pinlist[ii] == UTL_GetPgidFromPinM(pinm));
                }
            }
    cache->Init(); // initialize the cache
    generatedPgids.clear();

    // run the test again
    for (int pin1Idx = 0; pin1Idx < numPins-2; pin1Idx++)
        for (int pin2Idx = pin1Idx+1; pin2Idx < numPins-1; pin2Idx++)
            for (int pin3Idx = pin2Idx+1; pin3Idx < numPins; pin3Idx++)
            {
                vector<int> pinlist;
                pinlist.push_back (originalPinList[pin1Idx]);
                pinlist.push_back (originalPinList[pin2Idx]);
                pinlist.push_back (originalPinList[pin3Idx]);

                // if the cache is not yet full (under 256), we should be getting a fresh pgid
                // otherwise we should be recycling one.
                int pgid = cache->GetPgid (pinlist);
                int expectedCount = (generatedPgids.size() < 256) ? 0 : 1;
                CHECK (generatedPgids.count(pgid) == expectedCount);
                generatedPgids.insert(pgid);

                // this should be a cache hit, and get the same pgid as before
                int pgid2 = cache->GetPgid (pinlist);
                CHECK (pgid2 == pgid);

                // check the generated pgid matches the requested pinlist
                PinML pinml = UTL_GetPinMLFromPgid(pgid);
                for (int ii = 0; ii < pinml.GetNumPins(); ii++)
                {
                    PinM pinm = pinml[ii];
                    CHECK (pinlist[ii] == UTL_GetPgidFromPinM(pinm));
                }
            }

}


LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoards.uno", Setup);
