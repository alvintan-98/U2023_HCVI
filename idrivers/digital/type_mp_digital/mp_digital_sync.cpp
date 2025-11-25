// ***************************************************************************** 
// mp_digital_sync.cpp
// This is the physical driver for the SyncRef syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "mp_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "dev/UTL_ModelSupport.h"  // for UTLRuntimeSupport
#include "UnisonDriver.h"

// ***************************************************************************** 
// general service
using namespace UTL;

namespace {
  UTL_PROPERTY_MANAGER *pMan = NULL;
  bool _debug = false;

class ConcurrentCache
{
public:
    static ConcurrentCache &Instance() { 
       static ConcurrentCache* _concurrentCache = NULL;
       return *(_concurrentCache ? _concurrentCache : (_concurrentCache = new ConcurrentCache()));
    }

    // pattern based connections
    int GetSyncBurstLoaderID();
    void SetSyncBurstLoaderID(int loaderID);

    void DebugDump();

private:
    // Singleton class
    ConcurrentCache();
    // destructor intentionally not implemented

    // wrap UTLRuntimeSupport and manage containers
    unsigned int GetActiveSection();

    // pattern based connections
    typedef std::vector<int> SyncBurstLoaderIDs;
    SyncBurstLoaderIDs syncBurstLoaderIDs;
};

ConcurrentCache::ConcurrentCache()
{
    // Presize vectors for typical usage with default values
    syncBurstLoaderIDs.resize(5, -1);
}

int ConcurrentCache::GetSyncBurstLoaderID()
{
    unsigned int sectionNum(GetActiveSection());
    return syncBurstLoaderIDs[sectionNum];
}

void ConcurrentCache::SetSyncBurstLoaderID(int loaderId)
{
    unsigned int sectionNum(GetActiveSection());
    syncBurstLoaderIDs[sectionNum] = loaderId;
}

void ConcurrentCache::DebugDump()
{
    unsigned int sectionNum(GetActiveSection());
    std::cout << "    Active Section number " << sectionNum << std::endl;
    int syncBurstLoaderID(syncBurstLoaderIDs[sectionNum]);
    std::cout << "    BurstLoaderID " << syncBurstLoaderID << std::endl;
}

// private
unsigned int ConcurrentCache::GetActiveSection()
{
    int sectionNum(UTLRuntimeSupport::GetActiveSection());
    sectionNum = (sectionNum < 0) ? 0 : sectionNum;
    if(sectionNum >= syncBurstLoaderIDs.size()) {
        syncBurstLoaderIDs.resize(sectionNum+1, -1);
    }
    return static_cast<unsigned int>(sectionNum);
}

void debugDumpDigitalSyncConnects()
{
    std::cout << "MP Digital Sync Connections:" << std::endl;
    ConcurrentCache::Instance().DebugDump();
}

bool hasMPPin(const PinM& pin)
{
    utl_IPinML iPins = UTL_GetInternalPinML(pin);
    iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter iPinIter = iPins.Begin();
    if (!iPinIter.End())
        return true;
    return false;
}

bool GetSyncRefPatternTriggerAndSyncLine(const std::string &task, std::vector<UTL_PatternTrigger> &triggers, std::vector<int> &lines, bool debug)
{
    utl_HWAttr hwTypes(MP_DIGITAL_DRIVER::GetHwAttrFilter()); 

    std::vector<std::string> dummy;
    if(!UTL_GetSyncRefPatternTriggerAndSyncLine(hwTypes, triggers, lines, dummy)) {
        std::stringstream detail;
        detail << "Internal error in " << task << ": UTL_GetSyncRefPatternTriggerAndSyncLine failed";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
        return false;
    }

    if(debug) {
        int numLines(lines.size());
        for(int i=0; i < numLines; ++i) {
            UTL_PatternTrigger trigger(triggers[i]);
            int line(lines[i]);
            std::cout << " UTL_GetSyncRefPatternTriggerAndSyncLine"
                      << " trigger.slotId = " << trigger.slotId
                      << " trigger.segmentId = " << trigger.segmentId
                      << " trigger.instance = " << trigger.instance
                      << " line = " << line << std::endl;
        }
    }
    return true;
}

// Enable or disable pattern generation of the sequencer trigger flags
bool SetTriggerEnable(const std::string &task, unsigned int slot, unsigned int triggerNum, bool state)
{
    std::stringstream slotStr;
    slotStr << "Slot" << slot;
    const LTXC::Core::Resource rsrc(slotStr.str());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setResource(rsrc);
    MP_PatSeqHwAccess access;
    try {
        access.setTriggerEnable(reg, triggerNum, state); // writes LTXC::PHX_MP1::SEG1::PAT::TRIG_FLG_EN; throws if invalid
    } 
    catch(LTXC::Cosmos::BaseException &e) {
        std::stringstream detail;
        detail << "Internal error in " << task << ": " << e.getErrorData().getDetail();
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
        return false;
    }
    return true;
}

bool SetTriggers(bool enable)
{
    bool pass(true);

    // Get the current sync ref pattern triggers and lines.
    std::vector<UTL_PatternTrigger> triggers;
    std::vector<int> lines;
    if(!GetSyncRefPatternTriggerAndSyncLine("MP_SB_EXEC::Write() ConnectSyncRefs", triggers, lines, _debug)) // handles error messages
        return pass; // no lines to set

    for(int i=0; i < triggers.size(); ++i) {
        UTL_PatternTrigger trigger(triggers[i]); // mp does not use segmentId or lines
        if(!SetTriggerEnable("MP_SB_EXEC::Write ConnectSyncRefs", trigger.slotId, trigger.instance, enable)) // handles error messages
            pass = false;
    }
    return pass;
}
} // end namespace

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class MP_SB_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    MP_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SB_EXEC, 
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                    UTL_PROPERTY_WITHOUT_READ))
    {
        _debug = (getenv("MP_SB_EXEC_DEBUG") != NULL);
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

bool MP_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);
    bool status = true;

    switch(pValue->Task) {

        case SBTask_ConPinRefTrg:               // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
        {
            if(hasMPPin(pValue->Pin)) {
                std::stringstream detail;
                detail << "MP: Attempt made to perform ConnectSyncRefTrigger function with unsupported MP Pin " << pValue->Pin
                       << ". SyncRef = " << pValue->SyncRef;
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, detail.str().c_str());
                status = false;
            }
            break;
        }
    }
    return status;
}

void MP_SB_EXEC::Write(const UTL_GENERIC_STRUCT & value)
{
    ConcurrentCache &concurrentCache(ConcurrentCache::Instance());
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);

    switch(pValue->Task) {
    
        case SBTask_ConSyncRefs: // ConnectSyncRefs(Burst) and ConnectSyncRefs(Pattern)
        {
            if(_debug) {
                std::cout << "MP_SB_EXEC::Write case SBTask_ConSyncRefs pValue->BurstLoaderID = " 
                          << pValue->BurstLoaderID << std::endl;
            }

            int loaderId(pValue->BurstLoaderID);

            // Check for an existing connection on this Burst.  
            // If one is found then ignore this request entirely.
            int syncBurstLoaderID(concurrentCache.GetSyncBurstLoaderID());
            if(loaderId == syncBurstLoaderID)
                return;
            
            if(SetTriggers(true)) // handles error messages
                concurrentCache.SetSyncBurstLoaderID(loaderId); // save for disconnect
            break;
        }
        case SBTask_DisconnectAll:              // DisconnectSyncRefs()
        {
            if(_debug) {
                std::cout << "MP_SB_EXEC::Write case SBTask_DisconnectAll" << std::endl;
            }
            
            if(concurrentCache.GetSyncBurstLoaderID() == -1)
                return;
            
            if(SetTriggers(false)) // handles error messages
                concurrentCache.SetSyncBurstLoaderID(-1); // save for disconnect
            break;
        }
    }
    if(_debug)
        debugDumpDigitalSyncConnects();
}

// ***************************************************************************** 

void MP_DIGITAL_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();

    RegisterProperty (new MP_SB_EXEC ());
}
