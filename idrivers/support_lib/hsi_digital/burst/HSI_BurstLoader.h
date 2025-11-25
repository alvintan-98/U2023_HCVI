#pragma once
// *****************************************************************************
// GX_BurstLoader.h
// PatternBurst pattern load executive and pattern allocator
// *****************************************************************************
#include <vector>

#include <dev/UTL_ModelSupport.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <HSI_PatternLV.h>
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterItf.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "core/testerbus/resource/Resource.h"
#include "include/dev/UTLPatternSupport.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
//#include "HSI_WFCompiler.h"

//-------------------------------------------------------------------------------------------
//                    HSIPatternAllocator Class 
//-------------------------------------------------------------------------------------------

typedef std::map<int, std::vector<int>> SlotUsage; // segid to slots used

struct HSIPatObjectData {
    HSIPatObjectData(int lvId, int size, int loopCnt): patLVId(lvId), patSize(size), loopCount(loopCnt) {}
    HSIPatObjectData(): patLVId(-1), patSize(0), loopCount(0) {}

    int patLVId;
    int patSize;
    int loopCount;
    std::vector<SlotUsage> subPatUsage; // per subPat slotUsage
};

struct HSISequenceData {
    UTL::StringS segName;
    bool endOfSequence;
};

class HSIPatternAllocator {
 public:
    HSIPatternAllocator();
    ~HSIPatternAllocator();
 
    static HSIPatternAllocator* Instance();
 
    bool PatternAllocated(int pid) const;
    int Allocate(int patlvId, int size, int LoopCount);
    void Deallocate(int pid);
    void ClearSlotsUsed(int pid);
 
    std::vector<int> GetPatSlotsUsed(int pid, int segId, int subPatNum) const;
    HSIPatObjectData& GetPatternInfo(int pid);
    
    static int GetHWType();
    static utl_HWAttr GetHWTypeAttr();
    int GetPatInfo(int pid, int segId, std::map<int,long long>& bitsPerSlot, long long& memUsed);
    void DebugDump(FILE* fp, int indent) const;

 private:
    friend class PDPatLoadDebug;

    std::map<int, HSIPatObjectData> pidToPatInfo;
    
    static int nextPid;
    static std::vector<int> freePidList;

    int AllocPid();
    void FreePid(int pid);

};



// *****************************************************************************
class HSI_BurstLoader {
public:
    HSI_BurstLoader(unsigned int id = UTLBaseWrapper::InvalidID);
    HSI_BurstLoader(const HSI_BurstLoader &);
    ~HSI_BurstLoader();

    HSI_BurstLoader &operator = (const HSI_BurstLoader &);
    bool ExecuteEvent(int event, unsigned int id = -1);
    void DebugDump(FILE* fp, int indent) const;
    static  UTL_PROPERTY_MANAGER *  GetSerderPropertyManager();
private:
    unsigned int m_id;
    bool m_debugPrint;

    void ConfigureBurst();
    bool AllocateBurst();
    bool AllocatePattern(HSI_PatternLV *patLV, UTLBurstLoaderSupport &ldr, UTLSrcPatVarSupport &pat, bool startOfSeq, bool endOfSeq);
    //bool ProcessContigBlock(UTLPatternSupport &pat);
	

    void SubmitPatternInfo() const;
    void SubmitSerdesInfo() const;
    void SubmitSerdesSummary() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary(unsigned int patExecId) const;
    void SubmitPatternFreeInfo() const;
};

