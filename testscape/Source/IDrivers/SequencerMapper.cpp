//---------------------------------------------------------
// Redirect global sequencer methods that were implemented 
// in /vobs/testscape/Source/IDrivers/Sequencer.cpp
//---------------------------------------------------------
#include "SequencerMapper.h"

#ifndef WIN32
//---------------------------------------------------------
// This section is for Phoenix in Linux
//---------------------------------------------------------

#include "Sequencer.h" // for TraceSeqApi
#include "TestHeadBoard.h" // for StiTestHeadBoard

#include "testerbus/hwaccess/DataSequencer.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

// Error Handling Constants (Error Codes)
// copied from Sequencer.cpp
#define STI_SUCCESFULL                  1L
#define STI_NOT_PRESENT                 0x00000000
#define STI_WAIT_BUSY                   0xffffffff
#define STI_IO_WRITE_ERROR              0xfffffffe
#define STI_INT_EVENT_ERROR             0xfffffffd
#define STI_SET_CALLBACK_ERROR          0xfffffffc
#define STI_TMR_WRITE_ERROR             0xfffffffb
#define STI_INT_ENA_ERROR               0xfffffffa
#define STI_WRONG_INTRPT_ERROR          0xfffffff9
#define STI_INT_NOT_SET_ERROR           0xfffffff8
#define STI_SEQ_TIMEOUT                 0xfffffff7
#define STI_SEQ_ACCESS_VIOLATION        0xfffffff6
#define STI_SEQ_TRIGGER_TIMEOUT         0xfffffff5

extern StiTestHeadBoard* GetTestHeadBoard (UINT slot);

using namespace LTXC;

namespace {

    bool g_throw(false); // throw instead of calling TraceSeqApi
    bool g_sequencerRunning(false);
    bool g_sequenceProcessed(false);

    StiTesterIO* g_activeBus(0);
    Core::DataSeqCoordinator* g_dataSeqCoordinator(0);
    Core::DSeqMicroSecDelay * g_microSecDelay(0);

    Core::HWContext::ResourcePusher *g_resourcePusher(0);
    Core::HWContext::RegisterPusher *g_registerPusher(0);
    Core::HWContext::MicroSecDelayPusher *g_microSecDelayPusher(0);

    Core::HwStatus::TagPtr g_timerTag1;
    Core::HwStatus::TagPtr g_timerTag2;

    typedef std::map<std::string, Core::DataSeqCoordinator*, Cosmos::KeyToken::caseLessStrComp> DataSeqCoordNameMap;
    DataSeqCoordNameMap g_dataSeqCoordNameMap;

    typedef std::map<UINT, Core::DataSeqCoordinator*> DataSeqCoordHandleMap;
    DataSeqCoordHandleMap g_dataSeqCoordHandleMap;

    void HandleError(const char *msg)
    {
        if(g_throw)
            throw msg;
        else
            TraceSeqApi(msg); 
    }

    // This method is used to match the behavior of SeqWait and SeqStartTimer in Sequencer.cpp.
    // The behavior is to skip loading a value into the sequencer if it is less than the timing resolution.
    //
    // - X-Series = 120nS.
    // - Phoenix  = 500nS.
    //
    // Internally, we are implementing an interface using "unsigned int uSec" so, 
    // although we can program 500 ns values, the interface will only allow multiples of 1 uSec.
    // For that reason this method rejects values below 1uS.
    // 
    bool IsBelowTimingResolution (double time)
    {
        return (time < 1e-6);
    }

    void HandleException(const char* func)
    {
        std::stringstream summary;
        try{
            throw;
        }
        catch (Cosmos::BaseException &e) {
            // Cosmos::BaseException is properly formed with function name
            summary << e.getErrorData().getDetail();
        }
        catch (std::exception &e) { 
            summary << func << ": " << e.what();
        }
        catch(const char *e) {
            // char *e already has func embedded
            summary << e;
        }
        catch (...) { 
            summary << func << ": unknown exception";
        }
        if(g_throw) {
            COSMOS_THROW(Cosmos::RuntimeError, summary.str(), "");
        }
        else {
            TraceSeqApi(summary.str().c_str());
        }
    }

    class SequenceMeasureTag
    {
    public:

        SequenceMeasureTag(const std::string &name, UINT handle) :
            m_name(name), m_handle(handle), m_nextTagIndex(0)
        {
            memset(m_measureTags,   0, sizeof(m_measureTags));
            memset(m_measureCounts, 0, sizeof(m_measureCounts));
        }

        ~SequenceMeasureTag () {}

        const std::string &GetName()   { return m_name; }
        UINT               GetHandle() { return m_handle; }

        void MakeMeasureTag(UINT slot, UINT tag)
        {
            if (m_nextTagIndex < MAX_MEASURE_TAGS) {
                m_measureTags  [m_nextTagIndex] = (slot << TAG_SLOT_BIT) + tag;
                m_measureCounts[m_nextTagIndex] = tag & 0x00000FFF;
                m_nextTagIndex++;
            }
            else
                HandleError("MakeMeasureTag: To many measure setup APIs for one sequence.");
        }

        void IncrementMeasureTag(UINT slot)
        {
            int slotTagIndex = m_nextTagIndex;
            while (slotTagIndex-- >= 0) {
                // Search for most recent setup for this slot.
                if ((m_measureTags[slotTagIndex] >> TAG_SLOT_BIT) == slot)
                    break;
            }   

            if (slotTagIndex >= 0) {
                UINT samples = (m_measureTags[slotTagIndex] & 0x00000FFF);
                if (samples == 0)
                    samples++;
                m_measureCounts[slotTagIndex] += samples;
            }
            else
                HandleError("IncrementMeasureTag: No corresponding measure setup.");
        }

        void MoveMeasureTags()
        {
            StiTestHeadBoard* testHeadBoard = NULL;
            UINT tagSlot = 0;
            for (UINT i = 0 ; i < m_nextTagIndex ; i++) {
                tagSlot = m_measureTags[i] >> TAG_SLOT_BIT;
                testHeadBoard = GetTestHeadBoard(tagSlot);
                if (testHeadBoard) {
                    if (m_measureCounts[i] > 0x00000FFF)
                        m_measureCounts[i] = 0x00000FFF;
                    testHeadBoard->AddMeasureTag ((m_measureTags[i] & 0xFFFFF000) + m_measureCounts[i]);
                }
            }
        }

    private:
        std::string m_name;
        UINT m_handle;
        UINT m_nextTagIndex;
        UINT m_measureTags  [MAX_MEASURE_TAGS];
        UINT m_measureCounts[MAX_MEASURE_TAGS];
    };

    SequenceMeasureTag *g_sequenceBeingRecorded = NULL;

    class SequenceMeasureTagList
    {
    public:
        void AddSequence (SequenceMeasureTag *sequenceMeasureTag)
        {
            int i;
            for (i = 0 ; m_list[i] != NULL ; i++);
            m_list[i] = sequenceMeasureTag;
        }

        BOOL RemoveSequence (const std::string &name)
        {
            int i = FindSequence (name);
            BOOL removed = FALSE;
            if (i >= 0) {
                delete m_list[i];
                m_list[i] = NULL;
                removed = TRUE;
            }
            return removed;
        }

        void ClearAndDestroy ()
        {
            for (int i = 0 ; m_list[i] != NULL ; i++) {
                if (m_list[i]) {
                    delete m_list[i];
                    m_list[i] = NULL;
                }
            }
        }

        void ClearAndDestroy (UINT handle)
        {
            int i = FindSequence (handle);
            if (i != -1) {
                delete m_list[i];
                m_list[i] = NULL;
            }
        }
        void MoveMeasureTags(UINT handle)
        {
            int i = FindSequence (handle);
            if (i != -1)
                m_list[i]->MoveMeasureTags();        
        }

    private:

        int FindSequence (const std::string &name)
        {
            for (int i = 0 ; i < MAX_SEQUENCES ; i++)
                if (m_list[i])
                    if (m_list[i]->GetName() == name)
                        return i;
            return -1;
        }

        int FindSequence (UINT handle)
        {
            for (int i = 0 ; i < MAX_SEQUENCES ; i++)
                if (m_list[i])
                    if (m_list[i]->GetHandle() == handle)
                        return i;
            return -1;
        }

        SequenceMeasureTag* m_list[MAX_SEQUENCES];
    };

    SequenceMeasureTagList g_sequenceMeasureTagList;

} // end namespace

//----------------------------------------
//----------------------------------------
BOOL SequencerMapper::isPhoenix()
{
    static bool isPHX(!Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
    return isPHX;
}

void SequencerMapper::SetActiveSequencer(CX_BUS_TYPE bus, StiTesterIO* activeBus)
{
    g_activeBus = activeBus;
    if(g_activeBus == NULL) {
        HandleError("SequencerMapper::SetActiveSequencer: called with NULL StiTesterIO*.");
    }
}

BOOL SequencerMapper::IsSeqRecording()
{
    return g_resourcePusher != NULL;
}

BOOL SequencerMapper::IsSeqRunning()
{
    return g_sequencerRunning;
}

BOOL SequencerMapper::IsSeqScratch()
{
    try {
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::IsSeqScratch: called for uninitialized DataSeqCoordinator.");
            return TRUE;
        }

        return (g_dataSeqCoordinator->getName().size() == 0);
    }
    catch(...) {
        HandleException("SequencerMapper::IsSeqScratch");
        return TRUE;
    }
}

void SequencerMapper::SequenceWrite(USHORT box, USHORT, UINT addr, STEPREG data)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SequenceWrite uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(g_activeBus == NULL) {
            HandleError("SequencerMapper::SequenceWrite uninitialized activeBus.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        g_activeBus->WriteRegister(addr, data);
    }
    catch(...) {
        HandleException("SequencerMapper::SequenceWrite");
        return;
    }
}

void SequencerMapper::FaultSequence()
{
    HandleError("SequencerMapper::FaultSequence called.");
}

void SequencerMapper::SeqMakeMeasureTag(UINT slot, UINT tag)
{
    // Used by instrument driver only.
    if(g_sequenceBeingRecorded != NULL)
        g_sequenceBeingRecorded->MakeMeasureTag(slot, tag);
    else
        HandleError("SequencerMapper::SeqMakeMeasureTag called with uninitialized sequence.");
}

void SequencerMapper::SeqIncrementMeasureTag(UINT slot)
{
    // Used by instrument driver only.
    if(g_sequenceBeingRecorded != NULL)
        g_sequenceBeingRecorded->IncrementMeasureTag(slot);
    else
        HandleError("SequencerMapper::SeqIncrementMeasureTag called with uninitialized sequence.");
}

UINT SequencerMapper::SeqCheckMemSize()
{
    HandleError("SequencerMapper::SeqCheckMemSize not implemented yet"); // FIXME
    return STI_NOT_PRESENT;
}

UINT SequencerMapper::SeqGetMemSize()
{
    HandleError("SequencerMapper::SeqGetMemSize not implemented yet"); // FIXME
    return STI_NOT_PRESENT;   
}

void SequencerMapper::SeqStartRecording(const char* name, unsigned int timeoutUsec)
{
    try {
        bool hasErrors(false);
        if(IsSeqRecording()) {
            HandleError("SequencerMapper::SeqStartRecording: sequence is already recording.");
            hasErrors = true;
        }
        if(g_sequenceBeingRecorded != NULL) {
            HandleError("SequencerMapper::SeqStartRecording: sequence is already being recorded.");
            hasErrors = true;
        }
        if(g_resourcePusher != NULL) {
            HandleError("SequencerMapper::SeqStartRecording: resourcePusher already initialized.");
            hasErrors = true;
        }
        if(g_registerPusher != NULL) {
            HandleError("SequencerMapper::SeqStartRecording: registerPusher already initialized.");
            hasErrors = true;
        }
        if(g_microSecDelayPusher != NULL) {
            HandleError("SequencerMapper::SeqStartRecording: microSecDelayPusher already initialized.");
            hasErrors = true;
        }
        if(g_microSecDelay != NULL) {
            HandleError("SequencerMapper::SeqStartRecording: microSecDelay already initialized.");
            hasErrors = true;
        }

        if(hasErrors)
            return;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        hwc.usDelay().wait(); // wait for any outstanding delays
        Core::Resource allSystemResources("AllSystemResources");
        
        if(g_dataSeqCoordinator != NULL)
            g_dataSeqCoordinator->releaseEventFolder(hwc);

        // Delete pre-existing sequences with the same name.
        std::string nameStr;
        if(name)
            nameStr = std::string(name);
        if(nameStr.length() > 0) {
            DataSeqCoordNameMap::iterator itr;
            itr = g_dataSeqCoordNameMap.find(nameStr);
            if(itr != g_dataSeqCoordNameMap.end()) {
                delete itr->second;
                g_dataSeqCoordNameMap.erase(itr);
            }
            g_sequenceMeasureTagList.RemoveSequence(nameStr);
        }
        
        g_resourcePusher     = new Core::HWContext::ResourcePusher(hwc, allSystemResources);
        g_dataSeqCoordinator = new Core::DataSeqCoordinator(nameStr, timeoutUsec); // -1 == use default timeout
        g_registerPusher     = new Core::HWContext::RegisterPusher(hwc, *g_dataSeqCoordinator);
        g_microSecDelay      = new Core::DSeqMicroSecDelay();
        g_microSecDelayPusher= new Core::HWContext::MicroSecDelayPusher(hwc, *g_microSecDelay);
        g_sequenceBeingRecorded = new SequenceMeasureTag(nameStr, g_dataSeqCoordinator->getUid());
    }
    catch(...) {
        HandleException("SequencerMapper::SeqStartRecording");
        return;
    }
}

UINT SequencerMapper::SeqEndRecording()
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqEndRecording uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(g_sequenceBeingRecorded == NULL) {
            HandleError("SequencerMapper::SeqEndRecording uninitialized sequenceBeingRecorded.");
            hasErrors = true;
        }

        // Cache g_dataSeqCoordinator so it's destructor will be called.
        const std::string &name(g_dataSeqCoordinator->getName());
        UINT handle(g_dataSeqCoordinator->getUid()); // guaranteed to be > 0
        
        if(name.length() > 0)
            g_dataSeqCoordNameMap[name] = g_dataSeqCoordinator;
        else
            g_dataSeqCoordHandleMap[handle] = g_dataSeqCoordinator;
        
        if(!IsSeqRecording()) {
            HandleError("SequencerMapper::SeqEndRecording called while not recording.");
            hasErrors = true;
        }
        if(g_sequenceBeingRecorded == NULL) {
            HandleError("SequencerMapper::SeqEndRecording: uninitialized sequenceBeingRecorded.");
            hasErrors = true;
        }
        if(g_resourcePusher == NULL) {
            HandleError("SequencerMapper::SeqEndRecording: uninitialized resourcePusher.");
            hasErrors = true;
        }
        else {
            delete g_resourcePusher;
            g_resourcePusher = NULL;
        }
        if (g_registerPusher == NULL) {
            HandleError("SequencerMapper::SeqEndRecording: uninitialized registerPusher.");
            hasErrors = true;
        }
        else {
            delete g_registerPusher;
            g_registerPusher = NULL;
        }
        if (g_microSecDelayPusher == NULL) {
            HandleError("SequencerMapper::SeqEndRecording: uninitialized microSecDelayPusher.");
            hasErrors = true;
        }
        else {
            delete g_microSecDelayPusher;
            g_microSecDelayPusher = NULL;
        }
        if (g_microSecDelay == NULL) {
            HandleError("SequencerMapper::SeqEndRecording: uninitialized microSecDelay.");
            hasErrors = true;
        }
        else {
            delete g_microSecDelay;
            g_microSecDelay = NULL;
        }
        if(hasErrors) {
            delete g_sequenceBeingRecorded;
            g_sequenceBeingRecorded = NULL;
            return STI_NOT_PRESENT;
        }

        if(IsSeqScratch())
            delete g_sequenceBeingRecorded;
        else
            g_sequenceMeasureTagList.AddSequence(g_sequenceBeingRecorded);

        g_sequenceBeingRecorded = NULL;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        g_dataSeqCoordinator->closeRecording(hwc);
        g_dataSeqCoordinator->loadSequence(hwc);

        return handle; // return handle for users of unnamed sequencers
    }
    catch(...) {
        HandleException("SequencerMapper::SeqEndRecording");
        return STI_NOT_PRESENT;
    }
}

void SequencerMapper::SeqClear ()
{
    try {
        g_sequenceMeasureTagList.ClearAndDestroy();

        DataSeqCoordNameMap::iterator nitr(g_dataSeqCoordNameMap.begin());
        DataSeqCoordNameMap::iterator netr(g_dataSeqCoordNameMap.end());
        for( ; nitr != netr; ++nitr) {
            if (nitr->second != NULL) {
                if(nitr->second == g_dataSeqCoordinator)
                    g_dataSeqCoordinator = NULL;
                delete nitr->second;
            }
        }
        g_dataSeqCoordNameMap.clear();

        DataSeqCoordHandleMap::iterator hitr(g_dataSeqCoordHandleMap.begin());
        DataSeqCoordHandleMap::iterator hetr(g_dataSeqCoordHandleMap.end());
        for( ; hitr != hetr; ++hitr) {
            if(hitr->second != NULL) {
                if(hitr->second == g_dataSeqCoordinator)
                    g_dataSeqCoordinator = NULL;
                delete hitr->second;
            }
        }
        g_dataSeqCoordHandleMap.clear();

        delete g_dataSeqCoordinator;
        g_dataSeqCoordinator = NULL;

        delete g_microSecDelay;
        g_microSecDelay = NULL;

        delete g_registerPusher;
        g_registerPusher = NULL;

        delete g_resourcePusher;
        g_resourcePusher = NULL;

        delete g_microSecDelayPusher;
        g_microSecDelayPusher = NULL;
    }
    catch(...) {
        HandleException("SequencerMapper::SeqClear");
        return;
    }
}

void SequencerMapper::SeqWait(double timeSec)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqWait uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        if(IsBelowTimingResolution(timeSec))
            return;

        // Must wait for queued registerbus/driver delays prior to starting user delays
        Core::HwStatus::TagPtr driverTag(g_dataSeqCoordinator->getTag(0));
        g_dataSeqCoordinator->waitForTag(driverTag);

        Core::HwStatus::TagPtr tag(g_dataSeqCoordinator->getTag(static_cast<unsigned int>(timeSec*1e6)));
        g_dataSeqCoordinator->waitForTag(tag);
    }
    catch(...) {
        HandleException("SequencerMapper::SeqWait");
        return;
    }
}

void SequencerMapper::SeqStartTimer(SEQUENCER_TIMER timer, double timeSec)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqStartTimer uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        if(IsBelowTimingResolution(timeSec))
            return;

        // Must wait for queued registerbus/ driver delays prior to starting user delays
        Core::HwStatus::TagPtr driverTag(g_dataSeqCoordinator->getTag(0));
        g_dataSeqCoordinator->waitForTag(driverTag);

        if(timer == SEQ_TIMER_1) {
            g_timerTag1 = g_dataSeqCoordinator->getTimer(timer, static_cast<unsigned int>(timeSec*1e6));
        }
        else { // timer == SEQ_TIMER_2 reserved for SEQ.QueueDelay
            g_timerTag2 = g_dataSeqCoordinator->getTimer(timer, static_cast<unsigned int>(timeSec*1e6));
        }
    }
    catch(...) {
        HandleException("SequencerMapper::SeqStartTimer");
        return;
    }
}

void SequencerMapper::SeqWaitForTimer(SEQUENCER_TIMER timer)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqWaitForTimer uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        if(timer == SEQ_TIMER_1) {
            g_dataSeqCoordinator->waitForTag(g_timerTag1);
        }
        else { // timer == SEQ_TIMER_2
            g_dataSeqCoordinator->waitForTag(g_timerTag2);
        }
    }
    catch(...) {
        HandleException("SequencerMapper::SeqWaitForTimer");
        return;
    }
}

void SequencerMapper::SeqSetExternalTrigger(SEQUENCER_TRIGGER trigger)
{
    HandleError("SequencerMapper::SeqSetExternalTrigger not implemented yet"); // FIXME
}

void SequencerMapper::SeqResetExternalTrigger(SEQUENCER_TRIGGER trigger)
{
    HandleError("SequencerMapper::SeqResetExternalTrigger not implemented yet"); // FIXME
}

ULONG SequencerMapper::SeqReadExternalTrigger()
{
    HandleError("SequencerMapper::SeqReadExternalTrigger not implemented yet"); // FIXME
    return 0;
}

void SequencerMapper::SeqWaitForExternalTrigger(SEQUENCER_TRIGGER trigger, double timeoutSec)
{
    HandleError("SequencerMapper::SeqWaitForExternalTrigger not implemented yet"); // FIXME
}

void SequencerMapper::SeqStart(Core::HWContext &hwc)
{
    // Called by SeqStartHandle(UINT handle) and SeqStart(const char* name)
    //
    Core::HwStatus::TagPtr activeTag(g_dataSeqCoordinator->startSequence(hwc));
    g_sequencerRunning = true;
    g_sequenceProcessed = false;
    if(!activeTag.get()->isDone()) {
        Cosmos::MicroSecDelay::wait(activeTag.get());
        if (!activeTag->isDone())
            g_sequencerRunning = false;
    }

    UINT handle(g_dataSeqCoordinator->getUid()); // guaranteed to be > 0
    g_sequenceMeasureTagList.MoveMeasureTags(handle);
}

BOOL SequencerMapper::SeqStartHandle(UINT handle)
{
    try {
        bool hasErrors(false);
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        DataSeqCoordHandleMap::iterator itr = g_dataSeqCoordHandleMap.find(handle);
        if(itr == g_dataSeqCoordHandleMap.end()) {
            std::stringstream summary;
            summary << "SequencerMapper::SeqStartHandle called for undefined handle." << handle;
            HandleError(summary.str().c_str());
            hasErrors = true;
        }
        else {
            if((g_dataSeqCoordinator != NULL) && (g_dataSeqCoordinator != itr->second))
                g_dataSeqCoordinator->releaseEventFolder(hwc);

            g_dataSeqCoordinator = itr->second;
            if(g_dataSeqCoordinator == NULL) {
                HandleError("SequencerMapper::SeqStartHandle uninitialized DataSeqCoordinator.");
                hasErrors = true;
            }
        }
        if(hasErrors)
            return FALSE;

        SeqStart(hwc);
        return g_sequencerRunning;
    }
    catch(...) {
        HandleException("SequencerMapper::SeqStartHandle");
        return FALSE;
    }
}

BOOL SequencerMapper::SeqStart(const char* name)
{
    try {
        bool hasErrors(false);
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        std::string n(name);
        DataSeqCoordNameMap::iterator itr = g_dataSeqCoordNameMap.find(n);
        if(itr == g_dataSeqCoordNameMap.end()) {
            std::stringstream summary;
            summary << "SequencerMapper::SeqStart called for undefined sequence " << name;
            HandleError(summary.str().c_str());
            hasErrors = true;
        }
        else {
            if((g_dataSeqCoordinator != NULL) && (g_dataSeqCoordinator != itr->second))
                g_dataSeqCoordinator->releaseEventFolder(hwc);

            g_dataSeqCoordinator = itr->second;
            if(g_dataSeqCoordinator == NULL) {
                HandleError("SequencerMapper::SeqStart uninitialized DataSeqCoordinator.");
                hasErrors = true;
            }
        }
        if(hasErrors)
            return FALSE;

        SeqStart(hwc);
        return g_sequencerRunning;
    }
    catch(...) {
        HandleException("SequencerMapper::SeqStart");
        return FALSE;
    }
}


UINT SequencerMapper::SeqWaitFor(double timeoutSec)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqWaitFor uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return STI_NOT_PRESENT;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HwStatus::TagPtr doneTag(g_dataSeqCoordinator->getSequenceDone(hwc, static_cast<int>(timeoutSec*1e6)));

        if (!doneTag->isDone())
            Cosmos::MicroSecDelay::wait(doneTag.get()); 
        bool done = doneTag->isDone();

        bool busy(false), timedOut(false);
        g_dataSeqCoordinator->checkHwStatus(hwc, busy, timedOut);

        UINT ret(STI_NOT_PRESENT);

        if(LTXC::Core::TesterBusIf().isSimMode()) {
            g_sequencerRunning = false;
            g_sequenceProcessed = true;
            g_dataSeqCoordinator->releaseEventFolder(hwc);
            ret = STI_SUCCESFULL;
        }
        else if(timedOut) {
            ret = STI_SEQ_TIMEOUT; // timed out. Don't care if not done or busy
            g_sequencerRunning = false;
        }
        else if(!done || busy) {
            ret = STI_WAIT_BUSY; // not timed out but not done or busy
        }
        else {
            ret = STI_SUCCESFULL; // not timed out and done and not busy
            g_sequencerRunning = false;
            if(g_sequenceProcessed == false) {
                g_sequenceProcessed = true; // to prevent SeqAbort from trying again
                g_dataSeqCoordinator->processResults(hwc);
            }
            g_dataSeqCoordinator->releaseEventFolder(hwc);
        }
        return ret;
    }
    catch(...) {
        HandleException("SequencerMapper::SeqWaitFor");
        return STI_NOT_PRESENT;
    }
}

UINT SequencerMapper::SeqFastWaitFor(double timeoutSec)
{
    // Phoenix only defines one way to wait for a sequencer
    return SeqWaitFor(timeoutSec);
}

BOOL SequencerMapper::SeqAbort()
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::SeqAbort uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return FALSE;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        // Some users may just call abort without calling wait so call processResults
        // if not already called and if we happen to be done and have not timed out
        // and not running in simulation mode.
        if(LTXC::Core::TesterBusIf().isSimMode())
            g_sequenceProcessed = true;

        if(g_sequenceProcessed == false) {
            Core::HwStatus::TagPtr doneTag(g_dataSeqCoordinator->getSequenceDone(hwc)); // uses default timeout value
            bool done(doneTag->isDone());
            if(done) {
                bool busy(false), timedOut(false);
                g_dataSeqCoordinator->checkHwStatus(hwc, busy, timedOut);
                if (!busy && !timedOut) {
                    g_sequenceProcessed = true;
                    g_dataSeqCoordinator->processResults(hwc);
                }
            }
        }
        g_dataSeqCoordinator->stopSequence(hwc);
        g_sequencerRunning = false;
        g_dataSeqCoordinator->releaseEventFolder(hwc);
        return TRUE;
    }
    catch(...) {
        HandleException("SequencerMapper::SeqAbort");
        return FALSE;
    }
}

void SequencerMapper::SeqDeleteHandle(UINT handle)
{
    try {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        DataSeqCoordHandleMap::iterator itr = g_dataSeqCoordHandleMap.find(handle);
        if(itr == g_dataSeqCoordHandleMap.end()) {
            std::stringstream summary;
            summary << "SequencerMapper::SeqDeleteHandle called for undefined handle " << handle;
            HandleError(summary.str().c_str());
        }
        else {
            g_sequenceMeasureTagList.ClearAndDestroy(handle);

            if(itr->second == g_dataSeqCoordinator)
                g_dataSeqCoordinator = NULL;
            delete itr->second;
            g_dataSeqCoordHandleMap.erase(itr);
        }
    }
    catch(...) {
        HandleException("SequencerMapper::SeqDeleteHandle");
    }
}

void SequencerMapper::getSequenceNames(std::vector<std::string> &seqNames)
{
    try {
        seqNames.clear();
        DataSeqCoordNameMap::iterator itr(g_dataSeqCoordNameMap.begin());
        DataSeqCoordNameMap::iterator etr(g_dataSeqCoordNameMap.end());
        for( ; itr != etr; ++itr)
            seqNames.push_back(itr->first);
    }
    catch(...) {
        HandleException("SequencerMapper::getSequenceNames");
        return;
    }
}


void SequencerMapper::addSync()
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::addSync uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        g_dataSeqCoordinator->addSync();
    }
    catch(...) {
        HandleException("SequencerMapper::addSync");
        return;
    }
}

void SequencerMapper::waitForTrigger(Core::HWContext &hwc, LTXC::Core::EventMessage &evtMsg)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::waitForTrigger uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        g_dataSeqCoordinator->waitForTrigger(hwc, evtMsg);
    }
    catch(...) {
        HandleException("SequencerMapper::waitForTrigger");
        return;
    }
}

void SequencerMapper::generateTrigger(Core::HWContext &hwc, LTXC::Core::EventMessage &evtMsg)
{
    try {
        bool hasErrors(false);
        if(g_dataSeqCoordinator == NULL) {
            HandleError("SequencerMapper::generateTrigger uninitialized DataSeqCoordinator.");
            hasErrors = true;
        }
        if(hasErrors)
            return;

        g_dataSeqCoordinator->generateTrigger(hwc, evtMsg);
    }
    catch(...) {
        HandleException("SequencerMapper::generateTrigger");
        return;
    }
}

void SequencerMapper::clearHistory(Core::HWContext &hwc, LTXC::Core::EventMessage &evtMsg)
{
    try {
        DataSeqCoordNameMap::iterator nitr(g_dataSeqCoordNameMap.begin());
        DataSeqCoordNameMap::iterator netr(g_dataSeqCoordNameMap.end());
        for( ; nitr != netr; ++nitr) {
            if (nitr->second != NULL) {
                nitr->second->clearHistory(hwc, evtMsg); // no-op if not in event folder
            }
        }

        DataSeqCoordHandleMap::iterator hitr(g_dataSeqCoordHandleMap.begin());
        DataSeqCoordHandleMap::iterator hetr(g_dataSeqCoordHandleMap.end());
        for( ; hitr != hetr; ++hitr) {
            if(hitr->second != NULL) {
                hitr->second->clearHistory(hwc, evtMsg); // no-op if not in event folder
            }
        }
    }
    catch(...) {
        HandleException("SequencerMapper::clearHistory");
        return;
    }
}

bool SequencerMapper::hasOccured(Core::HWContext &hwc, LTXC::Core::EventMessage &evtMsg)
{
    try {
        bool hasOccured(false);
        DataSeqCoordNameMap::iterator nitr(g_dataSeqCoordNameMap.begin());
        DataSeqCoordNameMap::iterator netr(g_dataSeqCoordNameMap.end());
        for( ; (nitr != netr) && (!hasOccured); ++nitr) {
            if (nitr->second != NULL) {
                hasOccured |= nitr->second->hasOccured(hwc, evtMsg); // no-op if not in event folder
            }
        }

        DataSeqCoordHandleMap::iterator hitr(g_dataSeqCoordHandleMap.begin());
        DataSeqCoordHandleMap::iterator hetr(g_dataSeqCoordHandleMap.end());
        for( ; (hitr != hetr) && (!hasOccured); ++hitr) {
            if(hitr->second != NULL) {
                hasOccured |= hitr->second->hasOccured(hwc, evtMsg); // no-op if not in event folder
            }
        }
        return hasOccured;
    }
    catch(...) {
        HandleException("SequencerMapper::hasOccured");
        return false;
    }
}

void SequencerMapper::display()
{
    try {
        if(g_dataSeqCoordinator != NULL) {
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            g_dataSeqCoordinator->display(hwc);
        }
    }
    catch(...) {
        HandleException("SequencerMapper::display");
        return;
    }
}

void SequencerMapper::enableThrow()
{
    g_throw = true;
}

void SequencerMapper::disableThrow()
{
    g_throw = false;
}

#else // #ifndef WIN32

//---------------------------------------------------------
// Phoenix data sequencer is not supported in Windows
//---------------------------------------------------------

BOOL SequencerMapper::isPhoenix()
{
    return FALSE;
}

void SequencerMapper::SetActiveSequencer(CX_BUS_TYPE bus, StiTesterIO* activeBus)
{
    throw "SequencerMapper::SetActiveSequencer not supported in Windows";
}

BOOL SequencerMapper::IsSeqRecording()
{
    throw "SequencerMapper::IsSeqRecording not supported in Windows";
    return FALSE;
}

BOOL SequencerMapper::IsSeqRunning()
{
    throw "SequencerMapper::IsSeqRunning not supported in Windows";
    return FALSE;
}

BOOL SequencerMapper::IsSeqScratch()
{
    throw "SequencerMapper::IsSeqScratch not supported in Windows";
    return FALSE;
}

void SequencerMapper::SequenceWrite(USHORT box, USHORT, UINT addr, STEPREG data)
{
    throw "SequencerMapper::SequenceWrite not supported in Windows";
}

void SequencerMapper::FaultSequence()
{
    throw "SequencerMapper::FaultSequence not supported in Windows";
}

void SequencerMapper::SeqMakeMeasureTag(UINT slot, UINT tag)
{
    throw "SequencerMapper::SeqMakeMeasureTag not supported in Windows";
}

void SequencerMapper::SeqIncrementMeasureTag(UINT slot)
{
    throw "SequencerMapper::SeqIncrementMeasureTag not supported in Windows";
}

UINT SequencerMapper::SeqCheckMemSize()
{
    throw "SequencerMapper::SeqCheckMemSize not supported in Windows";
    return 0;
}

UINT SequencerMapper::SeqGetMemSize()
{
    throw "SequencerMapper::SeqGetMemSize not supported in Windows";
    return 0;
}

void SequencerMapper::SeqStartRecording(const char* sequence, unsigned int timeoutUsec)
{
    throw "SequencerMapper::SeqStartRecording not supported in Windows";
}

UINT SequencerMapper::SeqEndRecording()
{
    throw "SequencerMapper::SeqEndRecording not supported in Windows";
    return 0;
}

void SequencerMapper::SeqClear ()
{
    throw "SequencerMapper::SeqClear not supported in Windows";
}

void SequencerMapper::SeqWait(double timeSec)
{
    throw "SequencerMapper::SeqWait not supported in Windows";
}

void SequencerMapper::SeqStartTimer(SEQUENCER_TIMER timer, double timeSec)
{
    throw "SequencerMapper::SeqStartTimer not supported in Windows";
}

void SequencerMapper::SeqWaitForTimer(SEQUENCER_TIMER timer)
{
    throw "SequencerMapper::SeqWaitForTimer not supported in Windows";
}

void SequencerMapper::SeqSetExternalTrigger(SEQUENCER_TRIGGER trigger)
{
    throw "SequencerMapper::SeqSetExternalTrigger not supported in Windows";
}

void SequencerMapper::SeqResetExternalTrigger(SEQUENCER_TRIGGER trigger)
{
    throw "SequencerMapper::SeqResetExternalTrigger not supported in Windows";
}

ULONG SequencerMapper::SeqReadExternalTrigger()
{
    throw "SequencerMapper::SeqReadExternalTrigger not supported in Windows";
    return 0;
}

void SequencerMapper::SeqWaitForExternalTrigger(SEQUENCER_TRIGGER trigger, double timeoutSec)
{
    throw "SequencerMapper::SeqWaitForExternalTrigger not supported in Windows";
}

BOOL SequencerMapper::SeqStartHandle(UINT sequence)
{
    throw "SequencerMapper::SeqStartHandle not supported in Windows";
    return FALSE;
}

BOOL SequencerMapper::SeqStart(const char* sequence)
{
    throw "SequencerMapper::SeqStart not supported in Windows";
    return FALSE;
}


UINT SequencerMapper::SeqWaitFor(double timeoutSec)
{
    throw "SequencerMapper::SeqWaitFor not supported in Windows";
    return 0;
}

UINT SequencerMapper::SeqFastWaitFor(double timeoutSec)
{
    throw "SequencerMapper::SeqFastWaitFor not supported in Windows";
    return 0;
}

BOOL SequencerMapper::SeqAbort()
{
    throw "SequencerMapper::SeqAbort not supported in Windows";
    return FALSE;
}

void SequencerMapper::SeqDeleteHandle(UINT sequence)
{
    throw "SequencerMapper::SeqDeleteHandle not supported in Windows";
}


#endif // #else #ifndef _WINDOWS
