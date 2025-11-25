// *****************************************************************************
// DMD_ResourceAllocator.cpp
// *****************************************************************************

#include "DMD_ResourceAllocator.h"
#include "DMD_WFCSupport.h"
#include "UTLDMDHelpers.h"

#define DMD_UNUSED_VALUE 256 // unused location

// Per WFCompiler Info
PerWFCompilerInfo::PerWFCompilerInfo(int id) : _id(id), _ramUsage(0) {
  _ramHwLocToGwid.resize(DMD_FSET_RAM_SIZE, DMD_UNUSED_VALUE); // 256 tsetfset locations
}

PerWFCompilerInfo::~PerWFCompilerInfo() {
  // clear all data
  _gwids.clear();
  _ramHwLocToGwid.clear();
  _ramGwidToHwLoc.clear();
}

const DMD_GwidSet & PerWFCompilerInfo::GetGwids() const {
  return _gwids;
}

unsigned int PerWFCompilerInfo::GetAvailableLocation() const {
  return _ramUsage;
}

unsigned int PerWFCompilerInfo::GetFirstUnusedLocation() const {
    // it's possible that we have gaps in ram usage
    for (int rIdx = 0; rIdx < DMD_FSET_RAM_SIZE; ++rIdx) {
      if (_ramHwLocToGwid[rIdx] == DMD_UNUSED_VALUE) { // unused slot
        return rIdx;
      } // found unused
    }
    // otherwise - all 256 locations were used
    return DMD_UNUSED_VALUE;
}

unsigned int PerWFCompilerInfo::GetUnusedLocation() const {
  // it's possible that we have gaps in ram usage
  for (int rIdx = _ramUsage; rIdx < DMD_FSET_RAM_SIZE; ++rIdx) {
    if (_ramHwLocToGwid[rIdx] == DMD_UNUSED_VALUE) { // unused slot
      return rIdx;
    } // found unused
  }
  // otherwise - all 256 locations were used
  return DMD_UNUSED_VALUE;
}

void PerWFCompilerInfo::SetHwLocation(unsigned int gwid, unsigned int loc) {
  if (loc < DMD_FSET_RAM_SIZE) {
      // add to gwids list
      _gwids.insert(gwid);
      // keep track of hw assignments
      if (_ramGwidToHwLoc.count(gwid)) {
          // overwrites
          _ramGwidToHwLoc[gwid] = loc;
      }
      else { // make new entry
          _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
      }
      _ramHwLocToGwid[loc] = gwid;
      // set next available slot (High water mark for ramUsage
      if (_ramUsage <= loc)
          _ramUsage = ++loc;
  }
}

unsigned int PerWFCompilerInfo::GetHwLocation(unsigned int gwid) const {
  unsigned int loc(DMD_UNUSED_VALUE);
  DMD_GwidToHwAddrMap::const_iterator foundItr(_ramGwidToHwLoc.find(gwid));
  if (foundItr != _ramGwidToHwLoc.end()) {
    loc = foundItr->second;
  }
  return loc;
}

unsigned int PerWFCompilerInfo::GetGwid(unsigned int loc) const {
  if (loc < DMD_FSET_RAM_SIZE) { // valid entry
    return _ramHwLocToGwid[loc];
  }
  // otherwise
  return DMD_UNUSED_VALUE;
}

bool PerWFCompilerInfo::IsHwLocationUsed(unsigned int loc) const {
  // 256 for unused locations
  return (GetGwid(loc) != DMD_UNUSED_VALUE);
}

// DMD_FsetResourceAllocator
// constructor
DMD_FsetResourceAllocator::DMD_FsetResourceAllocator() {
}

// destructor
DMD_FsetResourceAllocator::~DMD_FsetResourceAllocator() {
}

void DMD_FsetResourceAllocator::Submit(unsigned int gwid, int wfcid) {
  if (IsValidated()) { // already validated (incremental changes)
    ProcessIncrementalGwid(gwid, wfcid);
  } // incremental changes
  else { // pre-pro
    // initial submission
    DMD_ResourceAllocator<DMD_FsetResourceAllocator>::Submit(gwid, wfcid);
  }
}

unsigned int DMD_FsetResourceAllocator::GetHwLocation(unsigned int gwid, int wfcid) {
  return DMD_ResourceAllocator<DMD_FsetResourceAllocator>::GetHwLocation(gwid, wfcid);
}

void DMD_FsetResourceAllocator::ProcessIncrementalGwid(unsigned int gwid, int wfcid) {

//    std::cout << "DMD_FsetResourceAllocator::ProcessIncrementalGwid() - Gwid: " << gwid << ", WfcId: " << wfcid << std::endl;
    // post process incremental gwid - either new or re-submitted
    DMD_GWIDToWFCIDsMap::iterator foundItr(_wfcIdMap.find(gwid));
    if (foundItr != _wfcIdMap.end()) { // found existing gwid (probably with hw assignments)
        // add to map
        foundItr->second.insert(wfcid);
        // get wfcinfo
        PerWFCompilerInfo *wfcInfo = GetWFCompilerInfo(wfcid); // create a new one if isn't found
        // check if gwid is new to wfc
        if (wfcInfo->GetGwids().count(gwid)) { // gwid's currently used
//            std::cout << "  Gwid is currently being used by the WfcId" << std::endl;
            return; // keep current assignment - do nothing ???
        }
        else { // new gwid to this wfc
//            std::cout << "  New Gwid for WfcId" << std::endl;
            // get current assignment
            unsigned int loc(_ramGwidToHwLoc[gwid]); // used by other wfcs
            unsigned int next_loc = wfcInfo->GetUnusedLocation();
//            std::cout << "    Current Hw Loc (used by other wfcs) for this Gwid : " << loc << ", next unused Loc: " << next_loc << std::endl;
            if (next_loc <= loc) { // may skip certain locations
                // compatible with other wfcs - assign it
//                std::cout << "    Hw Loc is compatible with other wfcs - assign it" << std::endl;
                wfcInfo->SetHwLocation(gwid, loc);
                // keep track of which gwids-hwloc assignments
                _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
            } // new gwid fits
            else { // does not fit
                // check if desired location is used
                if (wfcInfo->IsHwLocationUsed(loc)) {
                    unsigned int current_gwid = wfcInfo->GetGwid(loc);
//                    std::cout << "    Desired Hw Location '" << loc << "' is being used by Gwid: " << current_gwid << std::endl;
                    // Now, decide which gwid re-allocation is faster (numbers of associated wfcs)
                    if (current_gwid == GetLesserUsedGwid(current_gwid, gwid)) {
//                        std::cout << "      Swapping Gwids ..." << std::endl;
//                        std::cout << "        Set Gwid " << gwid << " to Hw Loc: " << loc << std::endl;
                        // swap - set new gwid to existing location
                        wfcInfo->SetHwLocation(gwid, loc);
                        // keep track of gwid-hwloc assignments
                        _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
                        // now tell others that it moves
                        DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.find(current_gwid));
                        if (gwidItr != _wfcIdMap.end()) {
                            DMD_WFCIDsSet &wfcIds(gwidItr->second);
                            unsigned int comp_loc = GetCompatibleHwLocation(current_gwid, wfcIds);
//                            std::cout << "        Moving Gwid: " << current_gwid << " to compatible Hw Location of: " << comp_loc << std::endl;
                            for (DMD_WFCIDsSet::iterator wfcIdItr = wfcIds.begin(); wfcIdItr != wfcIds.end(); ++wfcIdItr) {
                                // notify
                                GetWFCompilerInfo(*wfcIdItr)->SetHwLocation(current_gwid, comp_loc);
                            } // all wfcids
                            // overwrites gwid-hwloc assignments
                            _ramGwidToHwLoc[current_gwid] = comp_loc;
                        } // gwidItr
                    }
                    else { // get new assignment for existing gwid
//                        std::cout << "      Get new assignment for existing gwid" << std::endl;
                        // move all in the group
                        DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.find(gwid));
                        if (gwidItr != _wfcIdMap.end()) {
                            DMD_WFCIDsSet &wfcIds(gwidItr->second);
                            unsigned int comp_loc = GetCompatibleHwLocation(gwid, wfcIds);
//                            std::cout << "        Set Gwid: " << gwid << " to compatible Hw Loc: " << comp_loc << std::endl;
                            for (DMD_WFCIDsSet::iterator wfcIdItr = wfcIds.begin(); wfcIdItr != wfcIds.end(); ++wfcIdItr) {
                                // notify
                                GetWFCompilerInfo(*wfcIdItr)->SetHwLocation(gwid, comp_loc);
                            } // all wfcids
                            // overwrites gwid-hwloc assignments
                            _ramGwidToHwLoc[gwid] = comp_loc;
                        } // gwidItr
                    } // new assignment for existing gwid
                }
                else { // found empty slot (gaps)
//                    std::cout << "    Hw Location is unused - assign it." << std::endl;
                    // assign new gwid
                    wfcInfo->SetHwLocation(gwid, loc);
                    // keep track of which gwid-hwloc assignments
                    _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
                }
            } // new gwid does not fit
        } // new gwid assignment
    } // gwid exists
    else { // totally new gwid - insert to map
        DMD_WFCIDsSet &wfcIdArray(_wfcIdMap[gwid]); // auto-insert new entry
        // add to map
        wfcIdArray.insert(wfcid);
        // get wfcinfo
        PerWFCompilerInfo *wfcInfo = GetWFCompilerInfo(wfcid); // create a new one if isn't found
        // new gwids with incremental changes.  Get an unused location - possibly finding an empty slot that got skipped over.
        unsigned int new_loc = wfcInfo->GetFirstUnusedLocation();
//        std::cout << "  Totally new gwid - insert to map.  New Loc: " << new_loc << std::endl;
        // assigned new location
        wfcInfo->SetHwLocation(gwid, new_loc);
        // keep track of which gwid-hwloc assignments
        _ramGwidToHwLoc.insert(std::make_pair(gwid, new_loc));
    } // new gwid
}

void DMD_FsetResourceAllocator::Print() {
  std::cout << "FORMATSET RESOURCE ALLOCATOR" << std::endl;
  DMD_ResourceAllocator<DMD_FsetResourceAllocator>::Print();
}

// DMD_TsetResourceAllocator
// constructor
DMD_TsetResourceAllocator::DMD_TsetResourceAllocator() {
}

// destructor
DMD_TsetResourceAllocator::~DMD_TsetResourceAllocator() {
}

void DMD_TsetResourceAllocator::Submit(unsigned int gwid, int wfcid) {
  if (IsValidated()) { // already validated (incremental changes)
    ProcessIncrementalGwid(gwid, wfcid);
  } // incremental changes
  else { // pre-pro
    // initial submission
    DMD_ResourceAllocator<DMD_TsetResourceAllocator>::Submit(gwid, wfcid);
  }
}

unsigned int DMD_TsetResourceAllocator::GetHwLocation(unsigned int gwid, int wfcid) {
  return DMD_ResourceAllocator<DMD_TsetResourceAllocator>::GetHwLocation(gwid, wfcid);
}

void DMD_TsetResourceAllocator::ProcessIncrementalGwid(unsigned int gwid, int wfcid) {
//    std::cout << "DMD_TsetResourceAllocator::ProcessIncrementalGwid() - Gwid: " << gwid << ", WfcId: " << wfcid << std::endl;
    // post process incremental gwid - either new or re-submitted
    DMD_GWIDToWFCIDsMap::iterator foundItr(_wfcIdMap.find(gwid));
    if (foundItr != _wfcIdMap.end()) { // found existing gwid (probably with hw assignments)
        // add to map
        foundItr->second.insert(wfcid);
        // get wfcinfo
        PerWFCompilerInfo *wfcInfo = GetWFCompilerInfo(wfcid); // create a new one if isn't found
        // check if gwid is new to wfc
        if (wfcInfo->GetGwids().count(gwid)) { // gwid's currently used
            return; // keep current assignment - do nothing ???
        }
        else { // new gwid to this wfc
            // get current assignment
            unsigned int loc(_ramGwidToHwLoc[gwid]); // used by other wfcs
            unsigned int next_loc = wfcInfo->GetUnusedLocation();
            if (next_loc <= loc) { // may skip certain locations
                // compatible with other wfcs - assign it
                wfcInfo->SetHwLocation(gwid, loc);
                // keep track of which gwids-hwloc assignments
                _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
            } // new gwid fits
            else { // does not fit
                // check if desired location is used
                if (wfcInfo->IsHwLocationUsed(loc)) {
                    unsigned int current_gwid = wfcInfo->GetGwid(loc);
                    // Now, decide which gwid re-allocation is faster (numbers of associated wfcs)
                    if (current_gwid == GetLesserUsedGwid(current_gwid, gwid)) {
                        // swap - set new gwid to existing location
                        wfcInfo->SetHwLocation(gwid, loc);
                        // keep track of gwid-hwloc assignments
                        _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
                        // now tell others that it moves
                        DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.find(current_gwid));
                        if (gwidItr != _wfcIdMap.end()) {
                            DMD_WFCIDsSet &wfcIds(gwidItr->second);
                            unsigned int comp_loc = GetCompatibleHwLocation(current_gwid, wfcIds);
                            for (DMD_WFCIDsSet::iterator wfcIdItr = wfcIds.begin(); wfcIdItr != wfcIds.end(); ++wfcIdItr) {
                                // notify
                                GetWFCompilerInfo(*wfcIdItr)->SetHwLocation(current_gwid, comp_loc);
                            } // all wfcids
                            // overwrites gwid-hwloc assignments
                            _ramGwidToHwLoc[current_gwid] = comp_loc;
                        } // gwidItr
                    }
                    else { // get new assignment for existing gwid
                        // move all in the group
                        DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.find(gwid));
                        if (gwidItr != _wfcIdMap.end()) {
                            DMD_WFCIDsSet &wfcIds(gwidItr->second);
                            unsigned int comp_loc = GetCompatibleHwLocation(gwid, wfcIds);
                            for (DMD_WFCIDsSet::iterator wfcIdItr = wfcIds.begin(); wfcIdItr != wfcIds.end(); ++wfcIdItr) {
                                // notify
                                GetWFCompilerInfo(*wfcIdItr)->SetHwLocation(gwid, comp_loc);
                            } // all wfcids
                            // overwrites gwid-hwloc assignments
                            _ramGwidToHwLoc[gwid] = comp_loc;
                        } // gwidItr
                    } // new assignment for existing gwid
                }
                else { // found empty slot (gaps)
                    // assign new gwid
                    wfcInfo->SetHwLocation(gwid, loc);
                    // keep track of which gwid-hwloc assignments
                    _ramGwidToHwLoc.insert(std::make_pair(gwid, loc));
                }
            } // new gwid does not fit
        } // new gwid assignment
    } // gwid exists
    else { // totally new gwid - insert to map
        DMD_WFCIDsSet &wfcIdArray(_wfcIdMap[gwid]); // auto-insert new entry
        // add to map
        wfcIdArray.insert(wfcid);
        // get wfcinfo
        PerWFCompilerInfo *wfcInfo = GetWFCompilerInfo(wfcid); // create a new one if isn't found
        // new gwids with incremental changes.  Get an unused location - possibly finding an empty slot that got skipped over.
        unsigned int new_loc = wfcInfo->GetFirstUnusedLocation();
        // assigned new location
        wfcInfo->SetHwLocation(gwid, new_loc);
        // keep track of which gwid-hwloc assignments
        _ramGwidToHwLoc.insert(std::make_pair(gwid, new_loc));
    } // new gwid
}

void DMD_TsetResourceAllocator::Print() {
  std::cout << "TIMESET RESOURCE ALLOCATOR" << std::endl;
  DMD_ResourceAllocator<DMD_TsetResourceAllocator>::Print();
}
