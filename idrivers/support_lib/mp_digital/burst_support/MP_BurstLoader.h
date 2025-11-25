# pragma once
// ***************************************************************************** 
// MP_BurstLoader.h
// PatternBurst pattern load executive and pattern allocator
// ***************************************************************************** 
#include <set>
#include <vector>
#include "dev/UTLBurstSupport.h"

class utl_PinSRec;
namespace UTL {
  class PinML;
}

//
//  MP_MTDPatternAllocator Class based on UTL_PatternAllocator
//
class MP_MTDPatternAllocator : public UTLMTDPatAllocator {
    public:

    ~MP_MTDPatternAllocator() {}  // keep public so unit tests can run the destructor for code coverage

    // get singleton instance
    static MP_MTDPatternAllocator *Instance();

    // Get location and length for a specified pattern id (pid).  Also returns the pins supplied
    // when the pattern region was allocated.
    bool GetPatternInfo(int pid, unsigned int &location, unsigned int &length) const;

    // Find a pattern id for a given physical location on a given tester channel (pin).
    // Also returns the address offset into the pattern region containing the given location.
    // In an MTD application, the same location address may be contained within more than one memory
    // region.  The tester channel (pin) is required to distinguish between memory regions.
    int FindPid(const utl_PinSRec& pin, unsigned int location, unsigned int &offset) const;

    // get total number of free vectors across segments
    unsigned int GetLargestFreeSize(const utl_IPinML& pins) const;

    // get largest contiguous block of vectors; used to give max available size during error reporting
    virtual unsigned int GetUsedSize(unsigned int segmentId) const;

    // allocate a new pid, guarenteed to be unique for this type driver
    int AllocPid();

    // free a pid for reuse
    void FreePid(int pid);

    // convert between the number of user vectors in the pattern and the number of memory words 
    // required to store the pattern in MP pattern memory
    int convertVectorsToMemoryLocations (int vectors) const;
    int convertMemoryLocationsToVectors (int memoryLocations) const;

    /// Convert allocated size to vectors (default: return value = size)
    virtual unsigned int ConvertAllocatedSizeToVectors(unsigned int size) const;

    virtual bool licenseCheckEnable();

    void LoadMPSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment);

    int GetNumWordsPer32Vectors() const;

    void DebugDump(FILE* fp, int indent) const;

private:

    // singleton
    MP_MTDPatternAllocator();

    // no copies or assignments
    MP_MTDPatternAllocator(const MP_MTDPatternAllocator &);
    MP_MTDPatternAllocator &operator= (const MP_MTDPatternAllocator &);

    // number of memory words required to store a block of 32 user vectors of pattern data
    int wordsPer32Vectors; 
    static std::vector<int> _freePidStack;
    static int _nextFreePid;
};

// ***************************************************************************** 

class AllocRecord {
    public:
        AllocRecord() {}
    ~AllocRecord() {}

    std::set<unsigned int>  _boardIdSet;    // board set for a slice or a slice pair
    UTLDigitalSlice     _slice;
    UTLDigitalSlice     _slaveSlice;
};
typedef std::vector<AllocRecord *>  AllocRecordList;

// ***************************************************************************** 

class MP_BurstLoader {
public:
    MP_BurstLoader(unsigned int id = UTLBaseWrapper::InvalidID);
    ~MP_BurstLoader() {}

    MP_BurstLoader(const MP_BurstLoader &ot) : m_id(ot.m_id) {}
    MP_BurstLoader &operator = (const MP_BurstLoader &ot)	{ m_id = ot.m_id; return *this; }
    unsigned int GetID() const { return m_id; }

    void ExecuteEvent(int event, unsigned int id = -1);
    void DebugDump(FILE* fp, int indent) const;

private:
    void GetBoardSet(const UTL::PinML& pins, std::set<unsigned int>& boardSet);
    void GetBoardIds(const std::set<unsigned int>& boardSet, std::vector<unsigned int>& boardIds);
    void GetMergedBoardSets(const UTLPatternSupport& patSupport,
                AllocRecordList& parAllocList, AllocRecordList& scanAllocList);
    void ConfigureBurst();
    void AllocateBurst();
    bool AllocatePattern(const std::vector<unsigned int>& parBoardIds,
             const UTLDigitalSlice& slice,
             const UTLDigitalSlice& slaveSlice,
             const UTLPatternSupport& patSupport);
    bool AllocateScanPattern(const utl_IPinML& mpScanPins,
                             const std::vector<unsigned int>& scanBoardIds,
                 const UTLDigitalSlice& slice,
                 const UTLDigitalSlice& slaveSlice,
                 const UTLPatternSupport& patSupport);
    void SubmitPatternInfo() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary(unsigned int patExecId) const;
    void SubmitPatternFreeInfo() const;

    unsigned int        m_id;
    static bool         _debugPrint;
    static bool         _firstTime;
};
