#ifndef DMD_RESOURCE_ALLOCATOR_H
#define DMD_RESOURCE_ALLOCATOR_H

// *****************************************************************************
// DMD_ResourceAllocator.cpp
// *****************************************************************************

#include <set>
#include <vector>
#include <algorithm>
#include <map>
#include "dev/PinSupport.h"

typedef std::set<unsigned int> DMD_GwidSet;
typedef std::vector<unsigned int> DMD_HwAddrVector;
typedef std::map<unsigned int, unsigned int> DMD_GwidToHwAddrMap;
// Per WFCompiler Info
class PerWFCompilerInfo {
 private:
  int _id;
  unsigned int _ramUsage;
  DMD_GwidSet _gwids;
  DMD_HwAddrVector _ramHwLocToGwid;
  DMD_GwidToHwAddrMap _ramGwidToHwLoc;

  PerWFCompilerInfo(const PerWFCompilerInfo &wfcInfo); // not allowed

 public:
  PerWFCompilerInfo(int id);
  ~PerWFCompilerInfo();
  int GetId() { return _id; }
  const DMD_GwidSet &GetGwids() const;
  unsigned int GetAvailableLocation() const;
  unsigned int GetFirstUnusedLocation() const;
  unsigned int GetUnusedLocation() const;
  void SetHwLocation(unsigned int gwid, unsigned int loc);
  unsigned int GetHwLocation(unsigned int gwid) const;
  unsigned int GetGwid(unsigned int loc) const;
  bool IsHwLocationUsed(unsigned int loc) const;
};

typedef std::set<int> DMD_WFCIDsSet;
typedef std::map<unsigned int, DMD_WFCIDsSet> DMD_GWIDToWFCIDsMap;
typedef std::vector<PerWFCompilerInfo *> DMD_WFCompilerInfoVector;
// DMD_ResourceAllocator
template <typename T>
class DMD_ResourceAllocator {
  // derived classes has all access
protected:
  // sort predicate
  struct myResourceAllocatorSort {
    bool operator()(const DMD_GWIDToWFCIDsMap::iterator &itr1, const DMD_GWIDToWFCIDsMap::iterator &itr2) {
      return (itr1->second.size() > itr2->second.size());
    }
  };
  // copy constructor
  DMD_ResourceAllocator(const DMD_ResourceAllocator &ra); // not allowed
  static T * _instance;
  DMD_GWIDToWFCIDsMap _wfcIdMap;
  DMD_GwidToHwAddrMap _ramGwidToHwLoc;
  DMD_WFCompilerInfoVector _perWFCompilerInfoVector;
  utl_IPinML _allDigPins;
  bool _validated;

  PerWFCompilerInfo * GetWFCompilerInfo(int wfcid) {
    if (wfcid >= _perWFCompilerInfoVector.size()) {
      _perWFCompilerInfoVector.resize(wfcid + 1);
      _perWFCompilerInfoVector[wfcid] = new PerWFCompilerInfo(wfcid);
    }
    else if (_perWFCompilerInfoVector[wfcid] == NULL) {
      _perWFCompilerInfoVector[wfcid] = new PerWFCompilerInfo(wfcid);
    }
    return _perWFCompilerInfoVector[wfcid];
  }

  unsigned int GetLesserUsedGwid(unsigned int gwid1, unsigned int gwid2) {
    DMD_GWIDToWFCIDsMap::iterator gwid1Itr(_wfcIdMap.find(gwid1));
    DMD_GWIDToWFCIDsMap::iterator gwid2Itr(_wfcIdMap.find(gwid2));
    // less commonly used gwid (accross all wfcs)
    unsigned int lesser_gwid = (gwid1Itr->second.size() < gwid2Itr->second.size()) ? gwid1 : gwid2;
    // return
    return lesser_gwid;
  }
  virtual void Process() {

//      std::cout << "Process()" << std::endl;
    // prepare all gwids-wfcids info
    std::vector<DMD_GWIDToWFCIDsMap::iterator> myMapItrList;
    for (DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.begin()); gwidItr != _wfcIdMap.end(); ++gwidItr) {
      myMapItrList.push_back(gwidItr);
    }

    // sort by most commonly used gwids, then by gwid index
    std::stable_sort(myMapItrList.begin(), myMapItrList.end(), myResourceAllocatorSort());

    // walk through all gwids submitted
    for (std::vector<DMD_GWIDToWFCIDsMap::iterator>::iterator lItr = myMapItrList.begin(); lItr != myMapItrList.end(); ++lItr) {

        // get wfcIds
      DMD_WFCIDsSet &wfcIdArray((*lItr)->second);
      unsigned int loc = GetCompatibleHwLocation((*lItr)->first, wfcIdArray);
//      std::cout << "  Gwid = " << (*lItr)->first;
//      std::cout << ", Hw Location = " << loc;

      // keep track of which gwids-hwloc assignments
      _ramGwidToHwLoc.insert(std::make_pair((*lItr)->first, loc));

//      std::cout << " (WfcId's: ";
      // set common addr to all wfcs
      for (DMD_WFCIDsSet::iterator wfcItr(wfcIdArray.begin()); wfcItr != wfcIdArray.end(); ++wfcItr) {
//          std::cout << *wfcItr << ", ";
          PerWFCompilerInfo * wfcData = GetWFCompilerInfo(*wfcItr);
          wfcData->SetHwLocation((*lItr)->first, loc);
      } // all wfcIds
//      std::cout << ")" << std::endl;
    } // all gwids
  }

  virtual unsigned int GetCompatibleHwLocation(unsigned int gwid, const DMD_WFCIDsSet &wfcIds) {
      // get next available location - same is going to be used by all wfcs
      unsigned int common_loc(0);
      // go through all wfcs
      for (DMD_WFCIDsSet::const_iterator wfcItr = wfcIds.begin(); wfcItr != wfcIds.end(); ++wfcItr) {
          // get per wfc info - create one if not previously created
          int loc = GetWFCompilerInfo(*wfcItr)->GetAvailableLocation();
          // keep track of the commonly available accross all wfcs, returns the highest location used
          if (common_loc < loc) {
              // this is set once during initial gwids assignment.
              common_loc = loc;
          }
      } // wfcIds
      // return
      return common_loc;
  }

  // constructor
  DMD_ResourceAllocator() : _validated(false) {
    // get active adapter board
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    // get all system resources
    const UTL::PinML &allPins = ab.GetPinList();
    // get all IPinML resources
    _allDigPins = UTL_GetInternalPinML(allPins);
  }
  // destructor
  virtual ~DMD_ResourceAllocator() {
    // clear all info.
    _wfcIdMap.clear();
    for (DMD_WFCompilerInfoVector::iterator wfcItr = _perWFCompilerInfoVector.begin(); wfcItr != _perWFCompilerInfoVector.end(); ++wfcItr) {
      if (*wfcItr != NULL)
          delete *wfcItr;
    }
    _perWFCompilerInfoVector.clear();
  }

 public:
  // instance
  static T * Instance() {
    if (_instance == NULL)
      _instance = new T;
    // return instance
    return _instance;
  }

  bool IsValidated() const { return _validated; }

  void AdapterboardChanged(const utl_IPinML &pins) {
    if (_allDigPins >= pins)
      return; // nothing else to do
    // get active adapter board
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    // get all system resources
    const UTL::PinML &allPins = ab.GetPinList();
    // get all IPinML resources
    _allDigPins = UTL_GetInternalPinML(allPins);
  }

  // public interfaces
  virtual void Submit(unsigned int gwid, int wfcid) {
    DMD_GWIDToWFCIDsMap::iterator foundItr(_wfcIdMap.find(gwid));
    if (foundItr != _wfcIdMap.end()) { // found existing id
      // add to map
      foundItr->second.insert(wfcid);
    }
    else { // insert to map
      DMD_WFCIDsSet &wfcIdArray(_wfcIdMap[gwid]); // auto-insert new entry
      // add to map
      wfcIdArray.insert(wfcid);
    }
  }

  virtual void UnSubmit(unsigned int gwid, int wfcid) {
    DMD_GWIDToWFCIDsMap::iterator foundItr(_wfcIdMap.find(gwid));
    if (foundItr != _wfcIdMap.end()) { // found existing id
      DMD_WFCIDsSet &wfcIdArray(foundItr->second);
      for (DMD_WFCIDsSet::iterator wfcItr(wfcIdArray.begin()); wfcItr != wfcIdArray.end(); ++wfcItr) {
          if (*wfcItr == wfcid) {
              // remove
              foundItr->second.erase(wfcItr);
              wfcItr = wfcIdArray.end(); // exit
          }
      }
      // remove gwid if it's no longer used
      if (foundItr->second.size() == 0) { // last entry removed
          // remove gwid from map
          _wfcIdMap.erase(gwid);
      }
    }
  }

  virtual unsigned int GetHwLocation(unsigned int gwid, int wfcid) {

    // check if data is built
    if (!IsValidated()) { // first time here
      // global assignments
      Process();
      _validated = true;
    }

    // return
    return _ramGwidToHwLoc[gwid];
  }

  virtual const utl_IPinML & GetAllDigitalIPins() const {
    return _allDigPins;
  }

  virtual void Print() {
    for (DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.begin()); gwidItr != _wfcIdMap.end(); ++gwidItr) {
      std::cout << "Gwid ID = " << gwidItr->first << " WFC ID = ";
      DMD_WFCIDsSet &wfcIdArray(gwidItr->second);
      for (DMD_WFCIDsSet::iterator wfcItr(wfcIdArray.begin()); wfcItr != wfcIdArray.end(); ++wfcItr) {
          std::cout << *wfcItr << " ";
      }
      std::cout << std::endl;
    }
    // Print
    std::cout << "Post Processed - Most commonly used gwids first" << std::endl;
    for (DMD_GWIDToWFCIDsMap::iterator gwidItr(_wfcIdMap.begin()); gwidItr != _wfcIdMap.end(); ++gwidItr) {
      std::cout << "Gwid ID = " << gwidItr->first << std::endl;
      DMD_WFCIDsSet &wfcIdArray(gwidItr->second);
      for (DMD_WFCIDsSet::iterator wfcItr(wfcIdArray.begin()); wfcItr != wfcIdArray.end(); ++wfcItr) {
          std::cout << "\tWFC ID = " << *wfcItr;
          PerWFCompilerInfo *wfcInfo = GetWFCompilerInfo(*wfcItr);
          if (wfcInfo)
              std::cout << " Hw Location = " << wfcInfo->GetHwLocation(gwidItr->first) << std::endl;
      }
      std::cout << std::endl;
    }
    std::cout << "Post Proccessed - Per WFCID gwids-hw assignments" << std::endl;
    for (DMD_WFCompilerInfoVector::iterator wfcItr = _perWFCompilerInfoVector.begin(); wfcItr != _perWFCompilerInfoVector.end(); ++wfcItr) {
      if (*wfcItr != NULL) {
        std::cout << "WFC ID = " << (*wfcItr)->GetId() << std::endl;
        const DMD_GwidSet & gwids = (*wfcItr)->GetGwids();
        for (DMD_GwidSet::const_iterator gItr = gwids.begin(); gItr != gwids.end(); ++gItr) {
          std::cout << "\t Gwid = " << *gItr << " Hw Location = " << (*wfcItr)->GetHwLocation(*gItr) << std::endl;
        }
      }
    }
  }
};

// singleton instance
template <typename T> T* DMD_ResourceAllocator<T>::_instance = NULL;

// DMD_FsetResourceAllocator
class DMD_FsetResourceAllocator : public DMD_ResourceAllocator<DMD_FsetResourceAllocator> {

  friend class DMD_ResourceAllocator<DMD_FsetResourceAllocator>;

 private:
  // constructor
  DMD_FsetResourceAllocator();
  // destructor
  ~DMD_FsetResourceAllocator();
  // private routine - handling incremental changes
  void ProcessIncrementalGwid(unsigned int gwid, int wfcid);

 public:
  void Submit(unsigned int gwid, int wfcid);
  unsigned int GetHwLocation(unsigned int gwid, int wfcid);
  void Print();
};

// DMD_TsetResourceAllocator
class DMD_TsetResourceAllocator : public DMD_ResourceAllocator<DMD_TsetResourceAllocator> {

  friend class DMD_ResourceAllocator<DMD_TsetResourceAllocator>;

 private:
  // constructor
  DMD_TsetResourceAllocator();
  // destructor
  ~DMD_TsetResourceAllocator();
  // private routine - handling incremental changes
  void ProcessIncrementalGwid(unsigned int gwid, int wfcid);

 public:
  void Submit(unsigned int gwid, int wfcid);
  unsigned int GetHwLocation(unsigned int gwid, int wfcid);
  void Print();
};

#endif // RESOURCE_ALLOCATOR_H
