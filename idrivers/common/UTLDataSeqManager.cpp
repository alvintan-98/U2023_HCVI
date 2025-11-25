///////////////////////////////////////////////////////
// Singleton manager of DataSeqCoordinators
///////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include "SequencerMapper.h"
#include "testerbus/eventbus/EventFolder.h"
#include "primitives.h" // for TR_DEBUG_PROD
#include <iomanip>

using namespace LTXC;

namespace {

    class ThrowEnabler
    {
    public:
        ThrowEnabler()  { SequencerMapper::enableThrow(); }
        ~ThrowEnabler() { SequencerMapper::disableThrow(); }
    };

    void HandleError(const char* errstr, const char *file, int line)
    {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                        errstr, NO_SITES, UTL_VOID, file, line);
    }

    void HandleException(const char* func, const char *file, int line)
    {
        std::stringstream errstr;
        try{
            throw;
        }
        catch (Cosmos::BaseException &e) {
            // Cosmos::BaseException is properly formed with function name
            errstr << e.getErrorData().getDetail();
        }
        catch (std::exception &e) { 
            errstr  << func << ": " << e.what();
        }
        catch(const char *e) {
            errstr  << func << ": " << e;
        }
        catch (...) { 
            errstr  << func << ": " << "unknown exception";
        }
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                        errstr.str().c_str(), 
                        NO_SITES, UTL_VOID, file, line);
    }
};

//----------------------------------------
// TR_DEBUG bit assignments
//
// BIT_0  UTL_DataSeqManager::display()
// BIT_1  UTL_DataSeqManager::StartSequenceRecording(const char *name, double timeoutSec)
// BIT_2  UTL_DataSeqManager::EndSequenceRecording()
// BIT_3  UTL_DataSeqManager::ClearSequencer()

// BIT_4  UTL_DataSeqManager::StartSequence(const char *name)
// BIT_5  UTL_DataSeqManager::AbortSequence()
// BIT_6  UTL_DataSeqManager::WaitForSequencer(double timeoutSec)
// BIT_7  UTL_DataSeqManager::StartSequenceTimer(unsigned int timer, double timeSec)

// BIT_8  UTL_DataSeqManager::WaitForSequenceTimer(unsigned int timer)
// BIT_9  UTL_DataSeqManager::SequenceWait(double delay)
// BIT_10 UTL_DataSeqManager::getSequenceNames(std::vector<std::string> &seqNames)
// BIT_11 DEPRECATED

// BIT_12 UTL_DataSeqManager::addSync()
// BIT_13 UTL_DataSeqManager::generateTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg)
// BIT_14 UTL_DataSeqManager::waitForTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg) 
// BIT_15 UTL_DataSeqManager::clearHistory(Core::HWContext &hwc, Core::EventMessage &evtMsg) 

// BIT_16 UTL_DataSeqManager::hasOccured(Core::HWContext &hwc, Core::EventMessage &evtMsg) 
// BIT_17 UTL_DataSeqManager::deleteFolder(Core::HWContext &hwc) 

//----------------------------------------
UTL_DataSeqManager& UTL_DataSeqManager::getInstance()
{
    static UTL_DataSeqManager *instance = new UTL_DataSeqManager();
    return *instance;
}

//----------------------------------------
UTL_DataSeqManager::UTL_DataSeqManager()
{
}

//----------------------------------------
UTL_DataSeqManager::~UTL_DataSeqManager()
{
    ClearSequencer();
}

//----------------------------------------
// Indicates if a sequence is being recorded.
// This API is valid only on Phoenix infrastructure.
// On all other infrastructures (X-Series, DMD, ...) it always return false.
//----------------------------------------
bool UTL_DataSeqManager::IsSeqRecording()
{
    return SequencerMapper::IsSeqRecording();
}

//----------------------------------------
// Indicates if a sequence is running.
// This API is valid only on Phoenix infrastructure.
// On all other infrastructures (X-Series, DMD, ...) it always return false.
//----------------------------------------
bool UTL_DataSeqManager::IsSeqRunning()
{
    return SequencerMapper::IsSeqRunning();
}

//----------------------------------------
void UTL_DataSeqManager::StartSequenceRecording(const char *name, double timeoutSec)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_1, 0))
            std::cout << "Entering UTL_DataSeqManager::StartSequenceRecording(name=" << name << ", timeoutSec=" << timeoutSec << ")" << std::endl;

        SequencerMapper::SeqStartRecording(name, static_cast<unsigned int>(timeoutSec*1e6));

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_1, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_1, 0))
            std::cout << "Exiting  UTL_DataSeqManager::StartSequenceRecording(name=" << name << ", timeoutSec=" << timeoutSec << ")" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::StartSequenceRecording", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::EndSequenceRecording()
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_2, 0))
            std::cout << "Entering UTL_DataSeqManager::EndSequenceRecording()" << std::endl;

        SequencerMapper::SeqEndRecording();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_2, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_2, 0))
            std::cout << "Exiting  UTL_DataSeqManager::EndSequenceRecording()" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::EndSequenceRecording", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::ClearSequencer()
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_3, 0))
            std::cout << "Entering UTL_DataSeqManager::ClearSequencer()" << std::endl;

        SequencerMapper::SeqClear();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_3, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_3, 0))
            std::cout << "Exiting  UTL_DataSeqManager::ClearSequencer()" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::ClearSequencer", __FILE__, __LINE__);
    }
}

//----------------------------------------
bool UTL_DataSeqManager::StartSequence(const char *name)
{
    ThrowEnabler throwEnabler;
    bool ret(false);
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_4, 0))
            std::cout << "Entering UTL_DataSeqManager::StartSequence(name=" << name << ")" << std::endl;

        ret = SequencerMapper::SeqStart(name);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_4, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_4, 0))
            std::cout << "Exiting  UTL_DataSeqManager::StartSequence(name=" << name << ")" 
                      << ", returning " << (ret ? "true" : "false") << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::StartSequence", __FILE__, __LINE__);
    }
    return ret;
}

//----------------------------------------
void UTL_DataSeqManager::AbortSequence()
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_5, 0))
            std::cout << "Entering UTL_DataSeqManager::AbortSequence()" << std::endl;

        if(!SequencerMapper::SeqAbort()) {
            std::stringstream errstr;
            errstr << "UTL_DataSeqManager::AbortSequence: SequencerMapper::SeqAbort failed";
            HandleError(errstr.str().c_str(), __FILE__, __LINE__);
            return;
        }

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_5, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_5, 0))
            std::cout << "Exiting  UTL_DataSeqManager::AbortSequence()" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::AbortSequence", __FILE__, __LINE__);
    }
}

//----------------------------------------
unsigned int UTL_DataSeqManager::WaitForSequencer(double timeoutSec)
{
    ThrowEnabler throwEnabler;
    unsigned int ret(0);
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_6, 0))
            std::cout << "Entering UTL_DataSeqManager::WaitForSequencer(timeoutSec= " << timeoutSec << ")" << std::endl;

        ret = SequencerMapper::SeqWaitFor(timeoutSec);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_6, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_6, 0))
            std::cout << "Exiting  UTL_DataSeqManager::WaitForSequencer(timeoutSec= " << timeoutSec << ")"
                      << ", returning 0x" << std::hex << std::setfill('0') << std::setw(8) << ret << std::dec << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::WaitForSequencer", __FILE__, __LINE__);
    }
    return ret;
}

//----------------------------------------
void UTL_DataSeqManager::StartSequenceTimer(unsigned int timer, double timeSec)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_7, 0))
            std::cout << "Entering UTL_DataSeqManager::StartSequenceTimer(timer=" << timer << ", timeSec=" << timeSec << ")" << std::endl;

        SequencerMapper::SeqStartTimer((SEQUENCER_TIMER)timer, timeSec);    

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_7, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_7, 0))
            std::cout << "Exiting  UTL_DataSeqManager::StartSequenceTimer(timer=" << timer << ", timeSec=" << timeSec << ")" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::StartSequenceTimer", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::WaitForSequenceTimer(unsigned int timer)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_8, 0))
            std::cout << "Entering UTL_DataSeqManager::WaitForSequenceTimer(timer=" << timer << ")" << std::endl;

        SequencerMapper::SeqWaitForTimer((SEQUENCER_TIMER)timer);    

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_8, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_8, 0))
            std::cout << "Exiting  UTL_DataSeqManager::WaitForSequenceTimer(timer=" << timer << ")" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::WaitForSequenceTimer", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::SequenceWait(double delay)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_9, 0))
            std::cout << "Entering UTL_DataSeqManager::SequenceWait(delay=" << delay << ")" << std::endl;

        SequencerMapper::SeqWait(delay);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_9, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_9, 0))
            std::cout << "Exiting  UTL_DataSeqManager::SequenceWait(delay=" << delay << ")" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::SequenceWait", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::getSequenceNames(std::vector<std::string> &seqNames)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_10, 0))
            std::cout << "Entering UTL_DataSeqManager::getSequenceNames(seqNames)" << std::endl;

        SequencerMapper::getSequenceNames(seqNames);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_10, 0))
            std::cout << "Exiting  UTL_DataSeqManager::getSequenceNames(seqNames)" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::getSequenceNames", __FILE__, __LINE__);
    }
}



//----------------------------------------
void UTL_DataSeqManager::addSync()
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_12, 0))
            std::cout << "Entering UTL_DataSeqManager::addSync()" << std::endl;

        SequencerMapper::addSync();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_12, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_12, 0))
            std::cout << "Exiting  UTL_DataSeqManager::addSync()" << std::endl;
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::addSync", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::generateTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg)
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_13, 0)) {
            std::cout << "Entering UTL_DataSeqManager::generateTrigger(hwc, evtMsg)" << std::endl;
            std::cout << "  evtMsg=" << evtMsg << std::endl;
            std::cout << "  evtMsg.getFolder().displayConfig()="; evtMsg.getFolder().displayConfig(std::cout);
        }

        SequencerMapper::generateTrigger(hwc, evtMsg);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_13, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_13, 0)) {
            std::cout << "Exiting  UTL_DataSeqManager::generateTrigger(hwc, evtMsg)" << std::endl;
        }
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::generateTrigger", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::waitForTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg) 
{
    // Replaces WaitForExternalTrigger
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_14, 0)) {
            std::cout << "Entering UTL_DataSeqManager::waitForTrigger(hwc, evtMsg)" << std::endl;
            std::cout << "  evtMsg=" << evtMsg << std::endl;
            std::cout << "  evtMsg.getFolder().displayConfig()="; evtMsg.getFolder().displayConfig(std::cout);
        }

        SequencerMapper::waitForTrigger(hwc, evtMsg);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_14, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_14, 0)) {
            std::cout << "Exiting  UTL_DataSeqManager::waitForTrigger(hwc, evtMsg)" << std::endl;
        }
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::waitForTrigger", __FILE__, __LINE__);
    }
}

//----------------------------------------
void UTL_DataSeqManager::clearHistory(Core::HWContext &hwc, Core::EventMessage &evtMsg) 
{
    ThrowEnabler throwEnabler;
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_15, 0)) {
            std::cout << "Entering UTL_DataSeqManager::clearHistory(hwc, evtMsg)" << std::endl;
            std::cout << "  evtMsg=" << evtMsg << std::endl;
            std::cout << "  evtMsg.getFolder().displayConfig()="; evtMsg.getFolder().displayConfig(std::cout);
        }

        SequencerMapper::clearHistory(hwc, evtMsg);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_15, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_15, 0)) {
            std::cout << "Exiting  UTL_DataSeqManager::clearHistory(hwc, evtMsg)" << std::endl;
        }
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::clearHistory", __FILE__, __LINE__);
    }
}

//----------------------------------------
bool UTL_DataSeqManager::hasOccured(Core::HWContext &hwc, Core::EventMessage &evtMsg) 
{
    ThrowEnabler throwEnabler;
    bool ret(false);
    try {
        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_16, 0)) {
            std::cout << "Entering UTL_DataSeqManager::hasOccured(hwc, evtMsg)" << std::endl;
            std::cout << "  evtMsg=" << evtMsg << std::endl;
            std::cout << "  evtMsg.getFolder().displayConfig()="; evtMsg.getFolder().displayConfig(std::cout);
            std::cout << "  evtMsg.getFolder().displayEvents()="; evtMsg.getFolder().displayEvents(std::cout);
        }

        ret = SequencerMapper::hasOccured(hwc, evtMsg);

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_0, 0) && TR_DEBUG_PROD(DATA_SEQUENCER, BIT_16, 0))
            display();

        if (TR_DEBUG_PROD(DATA_SEQUENCER, BIT_16, 0)) {
            std::cout << "Exiting  UTL_DataSeqManager::hasOccured(hwc, evtMsg)" 
                      << ", returning " << (ret ? "true" : "false") << std::endl;
        }
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::clearHistory", __FILE__, __LINE__);
    }
    return ret;
}

//----------------------------------------
void UTL_DataSeqManager::display() 
{
    ThrowEnabler throwEnabler;
    try {
        SequencerMapper::display();
    }
    catch(...) {
        HandleException("UTL_DataSeqManager::display", __FILE__, __LINE__);
    }
}

//=============================================================================
