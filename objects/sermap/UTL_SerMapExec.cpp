#include <unordered_map>
#include "UTL_SerMap.h"
#include "utl_SerMap.h"
#include "UTL_SerMapStruct.h"
#include "UnisonVars.h"

using namespace std;

// DN void UTL_SerMap::BuildLoopInfo(LoopSet &retLoopSet)                                
void UTL_SerMap::BuildLoopInfo(LoopSet &loopSet)
{
#ifdef PHASE_EXEC_LIB
    if (IsDirty()) {
        loopSet.clear();
        iteratorData.clear();
        switch (serMapType) {
            case SITES_ONLY:
            {
                unordered_map<int, set<int>> siteMap;

                // First collect all the loop numbers
                for (int si = 0; si < numSites; si++) {
                    const UTL_MapRowSite *mrs = GetMapRowSite(si);
                    if (mrs != NULL) {
                        set<int> vals;
                        int numOfInts = mrs->NumOfInts();
                        for (int valIdx = 0; valIdx < numOfInts; valIdx++)  {
                            int loopVal = mrs->GetValueAt(valIdx);
                            vals.insert(loopVal);
                            loopSet.insert(loopVal);
                        }
                        siteMap[si] = vals;
                    }
                }
                // Then build the iteratorData for each loop number
                LoopSet::iterator it;
                for (it = loopSet.begin(); it != loopSet.end(); it++) {
                    int loopIdx = (*it);
                    LoopDataPtr newLoop(new LoopDataStruct);
                    for (int site = 0; site < numSites; site++) {
                        auto itr = siteMap.find(site);
                        if (itr != siteMap.end() && itr->second.count(loopIdx) > 0)
                            newLoop->ActiveSites += (UTL::SITE)(site+1);
                    }
                    iteratorData.push_back(newLoop);
                }
            }
            break;
            case PINS_AND_SITES:
            {
                int numPinGrpMap = NumOfPinGroupMaps();

                for (int grpIdx = 0; grpIdx < numPinGrpMap; grpIdx++)              // grp loop
                {
                    UTL_PinGroupMap *pgm = GetPinGroupMap(grpIdx);
                    if (pgm) 
                    {
                        const Expr *pg = pgm->GetPinGroupExpr();
                        if (pg) {
                            int numPinMapRow = pgm->NumPinMapRows();
                            for (int pinIdx = 0; pinIdx < numPinMapRow; pinIdx++)          // pin loop for group
                            {
                                UTL_PinMapRow *pmr = pgm->GetPinMapRow(pinIdx);
                                const UTL_MapRow *mr = pmr->GetMapRow();
                                for (int si = 0; si < numSites; si++) {        // site loop for pin
                                    const UTL_MapRowSite *mrs = mr->GetMapRowSite(si);
                                    if (mrs != NULL) {
                                        int numOfInts = mrs->NumOfInts();
                                        for (int valIdx = 0; valIdx < numOfInts; valIdx++) {  // loop info for pin on the site
                                            int loopVal = mrs->GetValueAt(valIdx);
                                            loopSet.insert(loopVal);
                                        }
                                     }
                                 }
                             }
                         }
                     }
                 }
                 // Build the struct loop Data
                 LoopSet::iterator it;
                 for (it = loopSet.begin(); it != loopSet.end(); it++) {
                     int loopVal = (*it);
                     LoopDataPtr loopData(new LoopDataStruct);
                     int numOfPinGroupMaps = NumOfPinGroupMaps();
                     for (int pg = 0; pg < numOfPinGroupMaps; pg++) {
                         UTL_PinGroupMap *pgm = GetPinGroupMap(pg);
                         // Traverse through the pins to collect all pins that have attribute match the current loop
                         int numPinMapRows = pgm->NumPinMapRows();
                         for (int p = 0; p < numPinMapRows; p++) {
                             const UTL_PinMapRow *pmr = pgm->GetPinMapRow(p);
                             for (int s = 0 ; s < numSites; s++) {
                                 const UTL_MapRowSite *mrs = pmr->GetMapRowSite(s);
                                 if (mrs != NULL) {
                                     int numOfInts = mrs->NumOfInts();
                                     for (int i = 0; i < numOfInts; i++) {
                                         if (mrs->GetValueAt(i) == loopVal) {
                                             loopData->ActiveGroupIndices.push_back(pg);
                                             loopData->ActivePinIndices.push_back(p);
                                             loopData->ActivePins += UTL::PinM(pmr->GetPinName());
                                             loopData->ActiveSites += (UTL::SITE)(s + 1);
                                         }
                                     }
                                 }
                             }
                         }
                     }
                     loopData->PinFilter = UTL_GetInternalPinML(loopData->ActivePins);
                     iteratorData.push_back(loopData);
                 }

             }
             break;
         }
         if (ValidateSerMap() == false) {
             loopSet.clear();
             iteratorData.clear();
         } else
             dirty = false;
     }
#endif
}


bool UTL_SerMap::ValidateSerMap()
{
#ifdef PHASE_EXEC_LIB
    EV_String msg("Error in ValidateSerMap()\n");
    int prevLoopVal = 0;
    LoopSet::iterator loopIter;
    for (loopIter = loopSet.begin(), prevLoopVal = (*loopIter)-1; loopIter != loopSet.end(); loopIter++) {
        // if loopIter is less than 1 and not consecutive
        if ((*loopIter < 1) ||  (*loopIter != prevLoopVal + 1))
        {
            if (*loopIter < 1)
                msg.concatSprintf("Loop index %d is less than 1 in the serialization map %s\n", *loopIter, GetName());
            else
                msg.concatSprintf("Loop index %d is not consecutive in the serialization map %s\n", *loopIter, GetName());
            tr_error_handler (ERR_EVERROR, DEVICE_SUPPORT, ERR_TR,
                                "ERROR_1_STR",
                                0, __FILE__, __LINE__, msg.getString());
            return false;
        } else {
            LoopDataPtr loopData = iteratorData.at((*loopIter) -1);
            IndexArray grpIndices = loopData->ActiveGroupIndices;
            IndexArray pinIndices = loopData->ActivePinIndices;
            // Traverse through the ActivePinlist
            int grpIndicesSize = grpIndices.size();
            for (int index = 0; index < grpIndicesSize; index++) {
                int pg = grpIndices[index];
                int p = pinIndices[index];
                // Traverse through the sites for that pin
                for (int s = 0 ; s < numSites; s++) {
                    IntArray *loopValue = const_cast<IntArray *>(GetPinMapRowSiteValues(pg, p, s));
                    // check if the current loop is in in the list
                    bool foundLoop = false;
                    if (loopValue != NULL) 
                    {
                        int loopValueSize = loopValue->GetSize();
                        for (int cnt = 0; !foundLoop && (cnt < loopValueSize); cnt++) {
                            if ((*loopValue)[cnt] == *loopIter)
                                foundLoop = true;
                        }
                    } else {
                        EV_String msg("Error in ValidateSerMap()\n");
                        msg.concatSprintf("Missing loop values defined for site %d in the serialization map %s\n", s+1, GetName());
                        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                                            "ERROR_1_STR",
                                            0, __FILE__, __LINE__, msg.getString());
                        return false;
                    }
                    // loop is not found, now see if the site is belonging to the ActiveSites list
                    bool foundSite = false;
                    if (!foundLoop) {
                        UTL::Sites sites = loopData->ActiveSites;
                        for (UTL::SiteIter s1 = sites.Begin(); !foundSite && !s1.End(); ++s1)
                            if ((*s1) == (UTL::SITE)(s + 1))
                                foundSite = true;
                    }
                    if (!foundLoop && foundSite)  // Error 
                    {
                        EV_String msg("Error in ValidateSerMap()\n");
                        msg.concatSprintf("Ambiguous valid pins and site for loop index %d in the serialization map %s\n", (*loopIter), GetName());
                        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                                            "ERROR_1_STR",
                                            0, __FILE__, __LINE__, msg.getString());
                        return false;
                    }
                }
            }
        }
        prevLoopVal = *loopIter;
    }                                        
#endif
    return true;
}
