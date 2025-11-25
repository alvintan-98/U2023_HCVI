#pragma once
// *****************************************************************************
// GX_BurstLoader.h
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include <vector>

#include <dev/UTL_ModelSupport.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <GX_PatternLV.h>
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterItf.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "core/testerbus/resource/Resource.h"
#include "include/dev/UTLPatternSupport.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "GX_WFCompiler.h"

enum GX_PATTERN_TYPE {
     GX_PAT_PATTERN,        // parallel pattern
     GX_SCAN_PATTERN,       // scan pattern
     GX_DSPG_PATTERN,       // dspg pattern  DN TODO: Should we combine this with SCAN?
     GX_MSPG_PATTERN,       // Multisite pattern
     GX_PAR_SOT_PATTERN,    // Parallel segment order table
     GX_DSPG_SOT_PATTERN,   // DSPG Segment order table
     GX_RSPG_SOT_PATTERN    // RSPG Segment order table
};

//-------------------------------------------------------------------------------------------
//                    GX_MTDPatternAllocator Class based on UTL_PatternAllocator
//-------------------------------------------------------------------------------------------

class GX_MTDPatternAllocator : public UTLMTDPatAllocator {
    public:

        // get singleton instance
        static GX_MTDPatternAllocator *Instance();

        using UTLMTDPatAllocator::AllocPattern;
        virtual bool AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int size, int pid, 
                                  int modulo = 1, bool fromTop = false, int pmid = 0);

        bool AllocPattern(const utl_IPinML& pins, unsigned int size, int pid, int modulo, bool fromTop);

        // returns memory size for scan chain length
        static int calculateScanMemSize(int numDspg, int numDspc, int chainLength);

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

        int GetHWType();

        static utl_HWAttr GetHWTypeAttr();

        void DebugDump(FILE* fp, int indent) const;

        void LoadGXSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment);

        bool licenseCheckEnable();

    private:


        // singleton
        GX_MTDPatternAllocator();
        ~GX_MTDPatternAllocator();

        // no copies or assignments
        GX_MTDPatternAllocator(const GX_MTDPatternAllocator &);
        GX_MTDPatternAllocator &operator= (const GX_MTDPatternAllocator &);

        void GetSegmentIds(const utl_IPinML& iPins);
        // int GetGlobalSegmentId(unsigned int segId) const;

        static std::vector<int> m_freePidStack;
        static int m_nextFreePid;
        static std::vector<unsigned int > m_UsedSegIds;

        int m_hwType;
};

// *****************************************************************************
//GX_ScanConfig class contains all the data required to setup and load Scan data on DPIN
//for one pattern
class GX_ScanConfig {
public:
    GX_ScanConfig(unsigned int id = UTLBaseWrapper::InvalidID);
    ~GX_ScanConfig();
    unsigned int GetID() const;


private:
    unsigned int m_id;


};

// *****************************************************************************
class GX_BurstLoader {
public:
    GX_BurstLoader(unsigned int id = UTLBaseWrapper::InvalidID);
    GX_BurstLoader(const GX_BurstLoader &);
    ~GX_BurstLoader();

    GX_BurstLoader &operator = (const GX_BurstLoader &);
    void ExecuteEvent(int event, unsigned int id = -1);
    void DebugDump(FILE* fp, int indent) const;
private:
    unsigned int m_id;
    bool m_debugPrint;

    void ConfigureBurst();
    void AllocateBurst();
    void AllocatePattern(GX_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat);
    //bool ProcessContigBlock(UTLPatternSupport &pat);
	

    void SubmitPatternInfo() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary(unsigned int patExecId) const;
    void SubmitPatternFreeInfo() const;
};

//===================================================================================
// GX_ScanSupport
// Support class for Scan Pattern load on DMD/DMDx. Contains cached pin direction
// map per loaderid.
//===================================================================================
class GX_ScanSupport {
 public:
    GX_ScanSupport(int ldrid);
    ~GX_ScanSupport();
    void SetScanPgidToPinTypeDitryFlag(bool flag) { m_scanPgidToPinTypeDirty = flag; }
 private:
    unsigned int ID;
    bool    m_scanPgidToPinTypeDirty;
    std::map<int, UTLAliasMapSupport::UTLAliasScanDirection> m_scanPgidToPinType;
};


//===================================================================================
// GX_ScanSupportManager
// Manager to get the GX_ScanSupport class based on the LoaderId of the GX_BurstLoader.
//===================================================================================
class GX_ScanSupportManager{
   public:
        ~GX_ScanSupportManager();


   private:
        GX_ScanSupportManager();

        static GX_ScanSupportManager * m_instance;
        std::vector<GX_ScanSupport*>  m_Array; // Indexed by loaderid
};


