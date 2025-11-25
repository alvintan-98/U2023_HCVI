#pragma once
// *****************************************************************************
// PD_BurstLoader.h
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include <vector>

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterItf.h"
#include "core/testerbus/resource/Resource.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "include/dev/UTL_ModelSupport.h"
#include "include/dev/UTLPatternSupport.h"
//#include "cosmos/cosmlib/string_util/PooledString.h"
#include "PD_PatternLV.h"
//#include "PD_WFCompiler.h"


//-------------------------------------------------------------------------------------------
//                    PD_MTDPatternAllocator Class based on UTL_PatternAllocator
//-------------------------------------------------------------------------------------------

class PD_MTDPatternAllocator : public UTLMTDPatAllocator {
    public:

        // get singleton instance
        static PD_MTDPatternAllocator *Instance();

        using UTLMTDPatAllocator::AllocPattern;
        virtual bool AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int size, int pid, 
                                  int modulo = 1, bool fromTop = false, int pmid = 0);

        bool AllocPattern(const utl_IPinML& pins, unsigned int size, int pid, int modulo, bool fromTop);

        // Get location and length for a specified pattern id (pid).  Also returns the pins supplied
        // when the pattern region was allocated.
        using UTLMTDPatAllocator::GetPatternInfo;
        bool GetPatternInfo(int pid, unsigned int &location, unsigned int &length);

        // Find a pattern id for a given physical location on a given tester channel (pin).
        // Also returns the address offset into the pattern region containing the given location.
        // In an MTD application, the same location address may be contained within more than one memory
        // region.  The tester channel (pin) is required to distinguish between memory regions.
        using UTLMTDPatAllocator::FindPid;
        int FindPid(const utl_PinSRec& pin, unsigned int vec_location, unsigned int &vec_offset) const;

        // allocate a new pid; guarenteed to be unique for this type driver
        int AllocPid();

        // free a pid for reuse
        void FreePid(int pid);

        using UTLMTDPatAllocator::GetLargestFreeSize;
        unsigned int GetLargestFreeSize(const utl_IPinML& pins) const;
//        unsigned int GetUsedSize(unsigned int segmentId) const;

        // returns the largest free block across the segmentIds passed in. This is a block
        // which has the same startAddr and length on all the segments contained in the
        // segmentIds list.
        unsigned int GetLargestFreeBlock(const utl_IPinML& pins, bool fromTop);


        int GetHWType();

        static utl_HWAttr GetHWTypeAttr();

        void DebugDump(FILE* fp, int indent) const;

        void LoadPDSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment);

        bool licenseCheckEnable();

    private:


        // singleton
        PD_MTDPatternAllocator();
        ~PD_MTDPatternAllocator();

        // no copies or assignments
        PD_MTDPatternAllocator(const PD_MTDPatternAllocator &);
        PD_MTDPatternAllocator &operator= (const PD_MTDPatternAllocator &);

        void UpdateUsedSegmentIds(const utl_IPinML& iPins);
        // int GetGlobalSegmentId(unsigned int segId) const;

        static std::vector<int> m_freePidStack;
        static int m_nextFreePid;
        static std::vector<unsigned int > m_UsedSegIds;

        int m_hwType;
};


// *****************************************************************************
class PD_BurstLoader {
public:
    PD_BurstLoader(unsigned int id = UTLBaseWrapper::InvalidID);
    PD_BurstLoader(const PD_BurstLoader &);
    ~PD_BurstLoader();

    PD_BurstLoader &operator = (const PD_BurstLoader &);
    void ExecuteEvent(int event, unsigned int id = -1);
    void DebugDump(FILE* fp, int indent) const;
private:
    unsigned int m_id;
    bool m_debugPrint;

    void AllocateBurst();
    void AllocatePattern(PD_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat);
    //bool ProcessContigBlock(UTLPatternSupport &pat);
	

    void SubmitPatternInfo() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary(unsigned int patExecId) const;
    void SubmitPatternFreeInfo() const;
};

