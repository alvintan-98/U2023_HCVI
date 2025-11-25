// ---------------------------------------------------------------------------
// This file contains utility functions / methods used by phx_digital driver.
// ---------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "UTL_ModelSupport.h"
#include "UTLDigitalSupport.h"
// lc-comp/core/testerbus
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteRsrcIter.h"
// lc-comp/cosmos/cosmlib
// idrivers/include/dev
#include "UTL_CosmosExceptions.h"
#include "phx_event_folder_manager.h"
#include "Profiler/Region_Timer.hxx"

using namespace LTXC;

// ---------------------------------------------------------------------------

// Static lookup between Program Section Id to Digital Setup Id.
static std::vector<int> ProgSecIdToDigSetupIdLU (128, -1);

static const char* defaultFolderName = "UTLDigitalDefault";

static bool syncDebug = (getenv("SyncDebug") != NULL);

namespace {
    Cosmos::PooledString psUser("User");
    Cosmos::PooledString psTStrt("TestStart");
    Cosmos::PooledString psTResm("TestResume");
    Cosmos::PooledString psTKill("TestKill");
    Cosmos::PooledString psTDone("TestDone");
    Cosmos::PooledString psPFail("PFailGroup");
    Cosmos::PooledString psSFail("SFailGroup");
    Cosmos::PooledString psPat ("Pattern");
    Cosmos::PooledString psFGrp("FailGroup");
    Cosmos::PooledString psMoonA("MoonAlign");
    Cosmos::PooledString psMFrame("Frame");
    Cosmos::PooledString psMUSeqFrame("USeqFrame");
}

// ---------------------------------------------------------------------------

PhxEventFolderMgr * PhxEventFolderMgr::Instance()
{
    static PhxEventFolderMgr *instance = new PhxEventFolderMgr();

    return instance;
}

// ---------------------------------------------------------------------------

PhxEventFolderMgr::~PhxEventFolderMgr() noexcept(false)
{
    try {
        delete _defaultSysEvtFolder;
        for (int i = 0; i < _sysEvtFoldersByDigSetupId.size(); i++) { 
            for (int z = 0; z < _sysEvtFoldersByDigSetupId[i].first.size(); z++)
                delete _sysEvtFoldersByDigSetupId[i].first[z];
        }
        _sysEvtFolderName.clear();
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ---------------------------------------------------------------------------

Core::EventFolder*
PhxEventFolderMgr::CreateSysEvtFolder(const char* name, const Core::Resource& digRsrcs, EventFolderType type, bool is_mtd)
{
    try {
        // Create a folder with 4 events: TestStart, TestKill, TestResume, and TestDone.
        if (name != NULL) {
            std::string fname(name);
            if (type == GlobalFail)
                fname += "GFail";
            else if (type == PerSiteFail)
                fname += "MSFail";
            Core::EventFolder *evFolder = new Core::EventFolder(fname.c_str());
            if (evFolder != NULL) {

                if ((type == SysDefault) || (type == GlobalEvents)) {
                    //  TestStart = CPU->digital event0 = Start PatGen.
                    //  TestKill  = CPU->digital event2 = Kill PatGen.
                    //  TestResume= CPU->digital event3 = Resume PatGen.
                    //  MoonAlign = CPU->digital Msync event 
                    Core::EventMessage &tstrt(evFolder->createMessage(psTStrt)); // Add the testStart message.
                    tstrt.addIntent(new Core::EventMessage::Intent(psPat, digRsrcs, "=Start"),  true);
                    Core::EventMessage &tkill(evFolder->createMessage(psTKill)); // Add the testKill message.
                    tkill.addIntent(new Core::EventMessage::Intent(psPat, digRsrcs, "=Kill"),   true);
                    Core::EventMessage &tresm(evFolder->createMessage(psTResm)); // Add the testResume message.
                    tresm.addIntent(new Core::EventMessage::Intent(psPat, digRsrcs, is_mtd ? "=MTDResume" : "=Resume"), true);

                    Core::Resource moonRsrcs("UTL_MoonAlign_Needed"); // All pins that participate in Moon Alignment (defined by idriver/config objects).
                    moonRsrcs &= digRsrcs; // Scope the Moon Alignment resources to input digital resources
                    if (moonRsrcs.any()) {
                      Core::EventMessage &tmoon(evFolder->createMessage(psMoonA)); // Add the MoonAlign / Msync message.
                      tmoon.addIntent(new Core::EventMessage::Intent(psPat, moonRsrcs, "=MoonAlign"), true /*isActor*/);
                    }

                    // Fail grouping spans our site-Grouping
                    Core::Resource pFailRsrcs("UTL_PRESENT_FAIL_CAPABLE");    // All resources that participate in Present Cycle Match Fail (defined by idriver/config objects).
                    pFailRsrcs &= digRsrcs; // Scope the present fail resources to input digital resources
                    if (pFailRsrcs.any()) {
                        Core::EventMessage &pfail(evFolder->createMessage(psPFail)); // Add the PresentFail message.
                        pfail.addIntent(new Core::EventMessage::Intent(psFGrp, pFailRsrcs, "=PresentFail"), true);
                    }

                    //  TestDone  = DPin96 sequencer Done -> eventLog = Omni not Busy status.
                    Core::EventMessage &tdone(evFolder->createMessage(psTDone)); // Add the testDone message.
                    tdone.addIntent(new Core::EventMessage::Intent(psPat, digRsrcs, "=Done"), false);
       
                    if (is_mtd == true) {
                        // Frame (needed for MTD cpu / flag based loops, keep alive)
                        Core::Resource pFrameRsrcs("UTL_FRAME_CAPABLE");
                        pFrameRsrcs &= digRsrcs; // Scope the resources to input digital resources
                        if (pFrameRsrcs.any()) {
                            Core::EventMessage &pframe(evFolder->createMessage(psMFrame));
                            pframe.addIntent(new Core::EventMessage::Intent(psPat, pFrameRsrcs, "=Frame"), false);
                        }
                    }
                    else {
                        // Useq Frame (used by Stinger for MSPG)
                        Core::Resource pUSeqFrameRsrcs("UTL_USEQ_CAPABLE");
                        pUSeqFrameRsrcs &= digRsrcs; // Scope the resources to input digital resources
                        if (pUSeqFrameRsrcs.any()) {
                            Core::EventMessage &pframe(evFolder->createMessage(psMUSeqFrame));
                            pframe.addIntent(new Core::EventMessage::Intent(psPat, pUSeqFrameRsrcs, "=USeqFrame"), false);
                        }
                    }
                }
                else if (type == PerSiteFail) {         // Hardware Multisite configuration
                    Core::Resource sFailRsrcs("UTL_SEQUENTIAL_FAIL_CAPABLE"); // All resources that participate in Sequentail Match Fail (defined by idriver/config objects).
                    sFailRsrcs &= digRsrcs; // Scope the sequential fail resources to input digital resources
                    if (sFailRsrcs.any()) {
                        if (type == PerSiteFail) {
                            for (Core::SiteRsrcIter siteItr(sFailRsrcs); !siteItr.atEnd(); ++siteItr) {
                                ostringstream new_name;
                                new_name << psSFail << "_" << (*siteItr).getSiteId();
                                Core::EventMessage &sfail(evFolder->createMessage(Cosmos::PooledString(new_name.str().c_str()))); // Add the SequentialFail message.
                                sfail.addIntent(new Core::EventMessage::Intent(psFGrp, *siteItr, "=SequentialFail"), true);
                            }
                        }
                    }
                }
                else if (type == GlobalFail) {                          // Global fail for all sites
                    Core::Resource sFailRsrcs("UTL_SEQUENTIAL_FAIL_CAPABLE"); // All resources that participate in Sequentail Match Fail (defined by idriver/config objects).
                    sFailRsrcs &= digRsrcs; // Scope the sequential fail resources to input digital resources
                    if (sFailRsrcs.any()) {
                        Core::EventMessage &sfail(evFolder->createMessage(psSFail)); // Add the SequentialFail message.
                        sfail.addIntent(new Core::EventMessage::Intent(psFGrp, sFailRsrcs, "=SequentialFail"), true);
                    }
                }

                // Allocate/validate the setup.
                evFolder->allocateEvents();

                return evFolder;
            }
        }
        return NULL;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return NULL;
} // CreateSysEvtFolder ()

// ---------------------------------------------------------------------------

bool PhxEventFolderMgr::CreateSysEvtFolder(int digSetupId)
{
    try {
        // create system sync folder to start/stop/resume instruments for a given digital setup
        if (digSetupId >= 0) {
            // enforce LoadedSites for the duration of this scope
            SitesContext site_cxt(LOADED_SITES_TYPE); 

            if (digSetupId >= _sysEvtFoldersByDigSetupId.size())
                _sysEvtFoldersByDigSetupId.resize(digSetupId + 1);

            // delete any previous EventFolder for this digital setup; then create a new one
            for (int ii = 0; ii < _sysEvtFoldersByDigSetupId[digSetupId].first.size(); ii++)
                delete _sysEvtFoldersByDigSetupId[digSetupId].first[ii];

            _sysEvtFoldersByDigSetupId[digSetupId].first.clear();
            _sysEvtFoldersByDigSetupId[digSetupId].second = -1;

            // if there are no pins in the DigitalSetup, do nothing, leaving the event folder pointer = NULL
            UTLDigitalSetupSupport digSetup(digSetupId);
            utl_IPinML setupPins = UTL_GetInternalPinML(digSetup.GetPatternPins());
            if (setupPins.GetNumPins() == 0)
                return true;

            StringS digSetupNameVar = digSetup.GetName();
            const char* digSetupName = (const char *) digSetupNameVar;
            if (digSetupName != NULL) {
                Core::Resource digRsrcs;
                int const numPins(setupPins.GetNumPins());
                for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
                    for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {

                        const utl_PinSRec pinSRec = setupPins.GetFilteredPinRec (*siteIter, pinIndex);
                        if (pinSRec.Valid()) {
                            digRsrcs += pinSRec.GetTesterBusResourceItem();
                        }
                    }
                }
                if (digRsrcs.any()) {
                    bool is_hwms = digSetup.HasHardwareMultisite();
                    bool is_mtd = ((digSetup.GetNumDomains() > 1) || (digSetup.GetNumDataRatio(0) > 1)) ? true : false;
                    if (is_hwms) {
                        _sysEvtFoldersByDigSetupId[digSetupId].first.resize(PerSiteFail + 1, NULL);
                        _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalEvents] = CreateSysEvtFolder(digSetupName, digRsrcs, GlobalEvents, is_mtd);
                        _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalFail] = CreateSysEvtFolder(digSetupName, digRsrcs, GlobalFail, is_mtd);
                        _sysEvtFoldersByDigSetupId[digSetupId].first[PerSiteFail] = CreateSysEvtFolder(digSetupName, digRsrcs, PerSiteFail, is_mtd);
                        _sysEvtFoldersByDigSetupId[digSetupId].second = PerSiteFail;            // default fail folder
                        if (syncDebug)
                            printf("Create Sys Event Folders \"%s\" and \"%s\", digSetupId = %d\n", _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalFail]->getName().c_str(), _sysEvtFoldersByDigSetupId[digSetupId].first[PerSiteFail]->getName().c_str(), digSetupId);
                    }
                    else {
                        _sysEvtFoldersByDigSetupId[digSetupId].first.resize(GlobalFail + 1, NULL);
                        _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalEvents] = CreateSysEvtFolder(digSetupName, digRsrcs, GlobalEvents, is_mtd);
                        _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalFail] = CreateSysEvtFolder(digSetupName, digRsrcs, GlobalFail, is_mtd);
                        _sysEvtFoldersByDigSetupId[digSetupId].second = GlobalFail;             // default fail folder
                        if (syncDebug)
                            printf("Create Sys Event Folders \"%s\", digSetupId = %d\n", _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalFail]->getName().c_str(), digSetupId);
                    }
                }
                else {
                    return true;
                }
            }
            else
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Can't find Digital Setup", NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                
            return (_sysEvtFoldersByDigSetupId[digSetupId].first[_sysEvtFoldersByDigSetupId[digSetupId].second] != NULL);
        }
        else {
            // create default system sync folder to start/stop/resume instruments in a non-Concurrent test
            if (_defaultSysEvtFolder == NULL) {
                Core::Resource digRsrcs("UTL_PATBURST_CAPABLE"); // All PatternBurst capable pins (defined by idriver/config objects).
                _defaultSysEvtFolder = CreateSysEvtFolder(defaultFolderName, digRsrcs);
                if (syncDebug)
                    printf("Create Sys Event Folder \"%s\", digSetupId = %d\n", _defaultSysEvtFolder->getName().c_str(), digSetupId);
            }
            return (_defaultSysEvtFolder != NULL);
        }
        return false;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return false;
} // CreateSysEvtFolder ()

// ---------------------------------------------------------------------------

PhxEventFolderMgr::EventFolderStack& PhxEventFolderMgr::GetSectionFolderStack(int sectionNum)
{
    if (sectionNum < 0)
        sectionNum = 0;
    if (sectionNum >= _activeFolderStacks.size())
        _activeFolderStacks.resize(sectionNum + 1, NULL);
    if (_activeFolderStacks[sectionNum] == NULL)
        _activeFolderStacks[sectionNum] = new EventFolderStack;
    return *_activeFolderStacks[sectionNum];
}

// ---------------------------------------------------------------------------

bool PhxEventFolderMgr::RegisterSysEvtFolder(int digSetupId)
{
    try {
        Core::EventFolder* evFolder = NULL;
        if (digSetupId == -1)
            evFolder = _defaultSysEvtFolder;
        else if (digSetupId >= 0 && digSetupId < _sysEvtFoldersByDigSetupId.size())
            evFolder = (_sysEvtFoldersByDigSetupId[digSetupId].first.size() > GlobalEvents) ? _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalEvents] : NULL;
        if (evFolder != NULL) {

            int sectionNum = UTLRuntimeSupport::GetActiveSection();
            if (sectionNum < 0) sectionNum = 0;
            EventFolderStack& folderStack = GetSectionFolderStack(sectionNum);

            if (syncDebug)
                printf("Register Sys Event Folder \"%s\", digSetupId = %d, sectionNum = %d\n", evFolder->getName().c_str(), digSetupId, sectionNum);

            // this effectively clears any resource filtering so that none is applied to the resources in the EventFolder
            Core::HWContext &hwc(evFolder->getThreadInfo().getHWContext());
            Core::Resource allRsrcs("AllSystemResources");
            Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);

            // release previously registered folder if different from the new folder, then register the new folder
            Core::EventFolder* prevFolder = folderStack.empty() ? _defaultSysEvtFolder : folderStack.top().first[MainEvents];
            if (prevFolder != NULL && evFolder != prevFolder) {
                if (prevFolder->isRegistered()) {
                    if (syncDebug)
                        printf("    Unregistering Previous Sys Event Folder \"%s\"\n", prevFolder->getName().c_str());
                    prevFolder -> releaseFolder(hwc);
                    if (prevFolder != _defaultSysEvtFolder) {           // Digital folders have an array of folders
                        std::vector<Core::EventFolder *> &prev_arr = folderStack.top().first;
                        for (int ii = MainEvents + 1; ii < prev_arr.size(); ++ii)
                            if (prev_arr[ii] != NULL)
                                prev_arr[ii] -> releaseFolder(hwc);
                    }
                    _sysEvtFolderName.clear();
                }
            }
            if (!evFolder->isRegistered()) {
                if (syncDebug)
                    printf("    Registering Current Sys Event Folder \"%s\"\n", evFolder->getName().c_str());
                evFolder -> registerFolder(hwc);
                if (evFolder != _defaultSysEvtFolder) {         // Digital folders currently have 2 folders, GlobalEvents and Fails
                   Core::EventFolder *FailFolder = _sysEvtFoldersByDigSetupId[digSetupId].first[_sysEvtFoldersByDigSetupId[digSetupId].second];
                   if (FailFolder != NULL && FailFolder->getMessages().size() > 0) // if the instrument does not support fails the message list will be empty
                       FailFolder -> registerFolder(hwc);
                }
            }

            // always push on stack, even if the folder hasn't changed from the previous,
            // unless it's the initial system default folder, which is hidden.
            if (!folderStack.empty() || evFolder != _defaultSysEvtFolder) {
                std::vector<Core::EventFolder *> arr(NumEventSlots, NULL);
                arr[MainEvents] = evFolder;
                if ((evFolder != _defaultSysEvtFolder) && (_sysEvtFoldersByDigSetupId[digSetupId].second < _sysEvtFoldersByDigSetupId[digSetupId].first.size()))
                    arr[FailEvents] = _sysEvtFoldersByDigSetupId[digSetupId].first[_sysEvtFoldersByDigSetupId[digSetupId].second];
                folderStack.push(std::pair<std::vector<Core::EventFolder *>, int>(arr, digSetupId));
            }
            _sysEvtFolderName = evFolder->getName();
        }
        return true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return false;
}

const char* PhxEventFolderMgr::GetSysEvtFolderName()
{
    // if the name is empty, we need to create/register the default EventFolder
    if (_sysEvtFolderName.empty()) {
        CreateSysEvtFolder(-1);
        RegisterSysEvtFolder(-1);
    }
    return _sysEvtFolderName.c_str();
}


// ---------------------------------------------------------------------------

bool PhxEventFolderMgr::UnregisterSysEvtFolder(int digSetupId)
{
    try {
// BJHRM        TR_DEBUG1 (EV_SID_SPARE8, BIT_18, 0, "Enter UnregisterSysEvtFolder (digSetupId = %d)", digSetupId);
        Core::EventFolder* evFolder = NULL;
        if (digSetupId == -1)
            evFolder = _defaultSysEvtFolder;
        else if (digSetupId >= 0 && digSetupId < _sysEvtFoldersByDigSetupId.size())
            evFolder = (_sysEvtFoldersByDigSetupId[digSetupId].first.size() > GlobalEvents) ? _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalEvents] : NULL;
        if (evFolder != NULL) {
            int sectionNum = UTLRuntimeSupport::GetActiveSection();
            if (sectionNum < 0) sectionNum = 0;
            EventFolderStack& folderStack = GetSectionFolderStack(sectionNum);

            if (syncDebug)
                printf("Unregister Sys Event Folder \"%s\", digSetupId = %d, sectionNum = %d\n", evFolder->getName().c_str(), digSetupId, sectionNum);

            Core::EventFolder* prevFolder = folderStack.empty() ?  _defaultSysEvtFolder : folderStack.top().first[MainEvents];
            int prevDigSetup = folderStack.empty() ? -1 : folderStack.top().second;
            if (prevDigSetup == digSetupId) {
                evFolder = prevFolder;          // stack has the correct folder, evFolder is default folder
                // this effectively clears any resource filtering so that none is applied to the
                // resources in the EventFolders
                Core::HWContext &hwc(evFolder->getThreadInfo().getHWContext());
                Core::Resource allRsrcs("AllSystemResources");
                Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);

                // Need to grab a copy of the current stack before the pop just below
                std::vector<Core::EventFolder *> folder_arr;
                if ((evFolder != _defaultSysEvtFolder) && (folderStack.top().first.size() > 1))
                    folder_arr = folderStack.top().first;
                // if current folder is different from previous folder, unregister current folder and register previous folder
                if (evFolder != _defaultSysEvtFolder) {
                  folderStack.pop();
                }
                prevFolder = folderStack.empty() ? NULL : folderStack.top().first[MainEvents];
                if (evFolder != prevFolder) {
                    if (evFolder->isRegistered()) {
                        if (syncDebug)
                            printf("    Unregistering Current Sys Event Folder \"%s\"\n", evFolder->getName().c_str());
                        evFolder->releaseFolder(hwc);
                        if (evFolder != _defaultSysEvtFolder) {         // Digital folders have an array of folders
                            for (int ii = MainEvents + 1; ii < folder_arr.size(); ++ii)
                                if (folder_arr[ii] != NULL)
                                    folder_arr[ii] -> releaseFolder(hwc);
                        }
                        _sysEvtFolderName.clear();
                    }
                }
                if (prevFolder != NULL) {
                    if (!prevFolder->isRegistered()) {
                        if (syncDebug)
                            printf("    Registering Previous Sys Event Folder \"%s\"\n", prevFolder->getName().c_str());
                        prevFolder -> registerFolder(hwc);
                        if (prevFolder != _defaultSysEvtFolder) {               // Digital folders have an array of folders
                            std::vector<Core::EventFolder *> &arr = folderStack.top().first;
                            for (int ii = MainEvents + 1; ii < arr.size(); ++ii)
                                if (arr[ii] != NULL)
                                    arr[ii] -> registerFolder(hwc);
                        }
                    }
                    _sysEvtFolderName = prevFolder->getName();
                }
            }
            else {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "EventFolder stack corruption has occurred", NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                return false;
            }
        }
        return true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return false;
}

// Register the default event folder (UTLDigitalDefault) used by diags.
// Arg folderName is reserved for future use.
// Returns a pointer to the diag event folder.
LTXC::Core::EventFolder const *
PhxEventFolderMgr::registerDiagEventFolder(const char *folderName)
{
  if (diagEventFolder)
    return diagEventFolder;

  Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
  char const *evtName(GetSysEvtFolderName());
  diagEventFolder = tInfo.findEventFolder(evtName);
  if (!diagEventFolder) {
    CreateSysEvtFolder(-1);
    RegisterSysEvtFolder(-1); // must register to get name back
    evtName = GetSysEvtFolderName();
    diagEventFolder = tInfo.findEventFolder(evtName);
    if (!diagEventFolder)
      COSMOS_THROW(Cosmos::RuntimeError, "Error creating diag Event Folder", std::string("Cannot create Event Folder ") + evtName);
  }
  else if (!diagEventFolder->isRegistered())
    RegisterSysEvtFolder(-1);

  return diagEventFolder;
}

// Unregister diag Event Folder, if any
void PhxEventFolderMgr::unregisterDiagEventFolder()
{
  // Check for null pointer: unload()/abort() may have already unregistered the event folder.
  if (diagEventFolder && diagEventFolder->isRegistered()) {
    //PhxEventFolderMgr *eventFolderMgr = PhxEventFolderMgr::Instance();
    UnregisterSysEvtFolder(-1);
    diagEventFolder = 0;
  }
}

// ---------------------------------------------------------------------------

bool PhxEventFolderMgr::SetFolderFailType(EventFolderType type)
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if (sectionNum < 0) sectionNum = 0;
    EventFolderStack& folderStack = GetSectionFolderStack(sectionNum);
    int digSetupId = folderStack.empty() ? -1 : folderStack.top().second;
    if ((digSetupId >= 0) && (digSetupId < _sysEvtFoldersByDigSetupId.size()) && (type < _sysEvtFoldersByDigSetupId[digSetupId].first.size())) {
        Core::EventFolder* evFolder = folderStack.empty() ? NULL : (folderStack.top().first.size() > FailEvents) ? folderStack.top().first[FailEvents] : NULL;
        Core::EventFolder* newFolder = _sysEvtFoldersByDigSetupId[digSetupId].first[type];
        if ((newFolder != evFolder) && (newFolder != NULL) && (evFolder != NULL)) {
            Core::HWContext &hwc(evFolder->getThreadInfo().getHWContext());
            Core::Resource allRsrcs("AllSystemResources");
            Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);
            if (evFolder->isRegistered()) {
                if (syncDebug)
                    printf("    Unregistering Current Sys Event Fail Folder \"%s\"\n", evFolder->getName().c_str());
                evFolder -> releaseFolder(hwc);
            }
            if (!newFolder -> isRegistered()) {
                if (syncDebug)
                    printf("    Registering Previous Sys Event Fail Folder \"%s\"\n", newFolder->getName().c_str());
                newFolder -> registerFolder(hwc);
            }
            folderStack.top().first[FailEvents] = newFolder;
        }
        return true; 
    }
    return false;
}

// ---------------------------------------------------------------------------

bool PhxEventFolderMgr::EnableSysEvtFolder(int digSetupId)
{
    try {
        Core::EventFolder* evFolder = NULL;
        if (digSetupId == -1)
            evFolder = _defaultSysEvtFolder;
        else if (digSetupId >= 0 && digSetupId < _sysEvtFoldersByDigSetupId.size())
            evFolder = (_sysEvtFoldersByDigSetupId[digSetupId].first.size() > GlobalEvents) ? _sysEvtFoldersByDigSetupId[digSetupId].first[GlobalEvents] : NULL;
        if (evFolder != NULL) {

            int sectionNum = UTLRuntimeSupport::GetActiveSection();
            if (sectionNum < 0) sectionNum = 0;
            EventFolderStack& folderStack = GetSectionFolderStack(sectionNum);

            if (syncDebug)
                printf("Enable Sys Event Folder \"%s\", digSetupId = %d, sectionNum = %d\n", evFolder->getName().c_str(), digSetupId, sectionNum);

            int prevDigSetup = folderStack.empty() ? -1 : folderStack.top().second;
            if (prevDigSetup == digSetupId) {
                evFolder = folderStack.empty() ? NULL : folderStack.top().first[MainEvents];
                _sysEvtFolderName = evFolder->getName();
            }
            else {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "EventFolder stack corruption has occurred", NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                return false;
            }
        }
        return true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return false;
}

// ---------------------------------------------------------------------------

void PhxEventFolderMgr::ClearSysEvtFolderStacks()
{
    try {
        for (int i = 0; i < _activeFolderStacks.size(); i++) {
            EventFolderStack* folderStack = _activeFolderStacks[i];
            if (folderStack != NULL) {
                while (!folderStack->empty()) {
                    Core::EventFolder* evFolder = folderStack->top().first[MainEvents];
                    if (evFolder != NULL && evFolder->isRegistered()) {

                        Core::HWContext &hwc(evFolder->getThreadInfo().getHWContext());
                        Core::Resource allRsrcs("AllSystemResources");
                        Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);
                        std::vector<Core::EventFolder *> &arr = folderStack -> top().first;
                        for (int ii = 0; ii < arr.size(); ++ii)
                            if (arr[ii] != NULL)
                                arr[ii]  -> releaseFolder(hwc);
                    }
                    folderStack->pop();
                }
            }
        }
        _sysEvtFolderName.clear();
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// Un-create the diag event folder.
void PhxEventFolderMgr::ClearDiagEvtFolderStacks()
{
  ClearSysEvtFolderStacks();
}

// This routine will find the specified PropertyManager and then check if it has SelfSufficient
// physical drivers connected to it. If not, the routine will return a NULL pointer.
static UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
{
    if (generic_driver_name != NULL) {
        static UTL_DRIVER_MANAGER *DM = NULL;
        if (DM == NULL)
            DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
            if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
                int ndrivers = DM -> GetDriversNum();
                for (int ii = 0; ii < ndrivers; ii++) {
                    UTL_DRIVER *drv = DM -> GetDriver(ii);
                    if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
                                                (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
                        const char *drv_gen = drv -> GetGenericName();
                        if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
                            if (drv -> ModelSupported(model))
                                return PM;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

bool PhxEventFolderMgr::UnregisterCurrentSyncTableFolder()
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;

    if (PMan == NULL)
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);

    if (PMan != NULL) {
        UTL_SR_TASK_STRUCT st(UTL_SR_SYNCREF_EXECUTE, -1);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        return (bool) st.Result;
    }
    return false;
}

// ---------------------------------------------------------------------------

