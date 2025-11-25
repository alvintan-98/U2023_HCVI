
#include "phx_global_digital.h"
#include "UTLPropertyManager.h"
#include "UTLDigitalSupport.h"
#include "mp_digital.h"		// to get MP_TYPE_NAME only (no link dependency)

#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "phx_event_folder_manager.h"
#include "testerbus/manager/InstanceTable.h"
#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cosmlib/autolog/AutoLog.h"

namespace {
    LTXC::Cosmos::PooledString psTStrt("TestStart");
    LTXC::Cosmos::PooledString psTResm("TestResume");
    LTXC::Cosmos::PooledString psTFrame("Frame");
};

using namespace LTXC;

GlobalPhxDigital *GlobalPhxDigital::MyInstance = NULL;
static const int GlobalMoonConfigured = 0x1;
static const int GlobalMoonChanged = 0x2;
static const int GlobalMarkerChanged = 0x4;

GlobalPhxDigital *GlobalPhxDigital::
instance()
{
    if (MyInstance == NULL)
        MyInstance = new GlobalPhxDigital();
    return MyInstance;
}

GlobalPhxDigital::
GlobalPhxDigital() : SetupTypeDrivers(), SetupDigitalTypes(), GlobalMoonFlags(), ActiveSetupId(-1), NeedsRetry(false), RetryCounter(0), SetupSegments(), CurrentSegments(), SpeedLicenseCheck(false)
{
}

GlobalPhxDigital::
~GlobalPhxDigital()
{
}

void GlobalPhxDigital::
ReportProgramPins(const utl_IPinML &pins)
{
    ActiveSetupId = 0;
    Configure(ActiveSetupId, pins);
}

bool GlobalPhxDigital::
Configure(int id, const utl_IPinML &pins)
{
    if (id >= 0) {
        SetupTypeDrivers[id].clear();
        SetupDigitalTypes[id].clear();
        GlobalMoonFlags[id] = 0;
        UTL_DRIVER *gen_driver =  UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver(DIGITAL_NAME);
        if (gen_driver != NULL) {
            UTL_PROPERTY_MANAGER *pman = gen_driver -> GetPropertyManager();
            if (pman != NULL) {
                UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::GetResourceManager();
                int npins = pins.GetNumPins();
                std::set<int> segments;
                for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                    SITE site = *s1;
                    for (int pi = 0; pi < npins; pi++) {
                        utl_PinSRec rec = pins.GetPinRec(site, pi);
                        int res = rec.GetResource();
                        if (res >= 0) {
                            int hwtype = rec.GetHardwareType();
                            SetupDigitalTypes[id].insert(hwtype);
                            segments.insert(rec.GetTesterBusResourceItem().getRegisterBus().getUid());
                        }
                    }
                }
                if (SetupDigitalTypes[id].size() > 0) {
                    bool ret = false;
                    static const char *DDS_DriverNames[] = { MP_TYPE_NAME };
                    std::vector <UTL_DRIVER*> drivers;
                    pman -> GetDrivers(DIGITAL_PR_DT_MOON_ALIGN_EVENT, drivers);
                    for (std::set<int>::iterator it1 = SetupDigitalTypes[id].begin(); it1 != SetupDigitalTypes[id].end(); ++it1) {
                        int hwtype = *it1;
                        UTL_DRIVER *driver = NULL;
                        for (int di = 0; di < drivers.size(); di++) {
                            if (drivers[di] -> GetHWTypeFilter().Contains(hwtype)) {
                                driver = drivers[di];
                                break;
                            }
                        }
                        if (driver != NULL) {
                            if (ret == false)
                                SetupSegments[id] = segments;
                            ret = true;
                            bool found = false;
                            for (int ii = 0; ii < SetupTypeDrivers[id].size(); ii++) {
                                if (SetupTypeDrivers[id][ii] == driver) {
                                    found = true;
                                    break;
                                }
                            }
                            if (found == false) {
                                const char *driver_name = driver -> GetDriverName();
                                if (((GlobalMoonFlags[id] & GlobalMoonConfigured) == 0) && (driver_name != NULL))
                                    GlobalMoonFlags[id] |= GlobalMoonConfigured;
                                SetupTypeDrivers[id].push_back(driver);
                            }
                        }
                    }
                    return ret;
                }
            }
        }
    }
    return false;
}

void GlobalPhxDigital::
ReportSetupPins(unsigned int setup_id)
{
    UTLDigitalSetupSupport setup(setup_id);
    if (setup.Valid()) {
        UTL::PinML pins = setup.GetPins();
        if (pins.GetNumPins() > 0) {
            Configure(setup_id + 1, UTL_GetInternalPinML(pins));	// need to add 1 to make space for default
        }
    }
}

void GlobalPhxDigital::
SetActiveSetup(unsigned int setup_id)
{
    UTLDigitalSetupSupport setup(setup_id);
    if (setup.Valid())
        ActiveSetupId = setup_id + 1;					// need to add 1 to make space for default
    else
        ActiveSetupId = 0;
}

void GlobalPhxDigital::
ResetActiveSetup()
{
    ActiveSetupId = 0;
}

bool GlobalPhxDigital::
GlobalMoonAlignNeeded() const
{
    std::map<int, int>::const_iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if (it1 != GlobalMoonFlags.end()) {
        std::map<int, std::set<int> >::const_iterator it2 = SetupSegments.find(ActiveSetupId);
        if ((it2 != SetupSegments.end()) && (CurrentSegments != it2 -> second)) {
            ((GlobalPhxDigital *)this) -> CurrentSegments = it2 -> second;
            return true;
        }
        return (it1 -> second & GlobalMoonChanged) ? true : false;
    }
    return false;
}

bool GlobalPhxDigital::
MarkerUpdateNeeded() const
{
    std::map<int, int>::const_iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if (it1 != GlobalMoonFlags.end()) {
        std::map<int, std::set<int> >::const_iterator it2 = SetupSegments.find(ActiveSetupId);
        if ((it2 != SetupSegments.end()) && (CurrentSegments != it2 -> second)) {
            ((GlobalPhxDigital *)this) -> CurrentSegments = it2 -> second;
            return true;
        }
        return (it1 -> second & GlobalMarkerChanged) ? true : false;
    }
    return false;
}

std::vector<UTL_DRIVER *> GlobalPhxDigital::
GetTypeDrivers() const
{
    std::map<int, std::vector<UTL_DRIVER *> >::const_iterator it1 = SetupTypeDrivers.find(ActiveSetupId);
    if (it1 != SetupTypeDrivers.end())
        return it1 -> second;
    return std::vector<UTL_DRIVER *>();
}


void GlobalPhxDigital::
SetDDSChangeFlag()
{
    std::map<int, int>::iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if ((it1 != GlobalMoonFlags.end()) && (it1 -> second & GlobalMoonConfigured))
        it1 -> second |= GlobalMoonChanged;
}

void GlobalPhxDigital::
ResetDDSChangeFlag()
{
    std::map<int, int>::iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if (it1 != GlobalMoonFlags.end())
        it1 -> second &= ~GlobalMoonChanged;
}

void GlobalPhxDigital::
SetMarkerChangeFlag()
{
    std::map<int, int>::iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if (it1 != GlobalMoonFlags.end())
        it1 -> second |= GlobalMarkerChanged;
}

void GlobalPhxDigital::
ResetMarkerChangeFlag()
{
    std::map<int, int>::iterator it1 = GlobalMoonFlags.find(ActiveSetupId);
    if (it1 != GlobalMoonFlags.end())
        it1 -> second &= ~GlobalMarkerChanged;
}

void GlobalPhxDigital::
SetNeedsRetry(bool flag)
{
    NeedsRetry = flag;
}

bool GlobalPhxDigital::
GetNeedsRetry() const
{
    return NeedsRetry;
}

void GlobalPhxDigital::
SetRetryCounter(int value)
{
    RetryCounter = value;
}

int GlobalPhxDigital::
GetRetryCounter() const
{
    return RetryCounter;
}

bool GlobalPhxDigital::
NeedSpeedLicenseCheck() const
{
    return SpeedLicenseCheck;
}

void GlobalPhxDigital::
SetSpeedLicenseCheck(bool ena)
{
    SpeedLicenseCheck = ena;
}

// ---------------------------------------------------------------------------

namespace {
    class PhxSrvRoot {
    public:
        Cosmos::Mutex _svrMu; // Lock for the serverCap to assure only 1 thread talks at a given time from this process.
        Cosmos::CapArea::Pointer _svrCap;

        const Cosmos::Token _tPllSyncPath;
        const Cosmos::Token _parseRsrcName;
        const Cosmos::Token _tPllRst;
        const Cosmos::Token _tPllChk;
        std::string  _rsrcResetStr;
        std::string  _rsrcCheckStr;

        static PhxSrvRoot &get() {
            static PhxSrvRoot *self(new PhxSrvRoot); // Compiler assures one time thread-safe instantiation.
            return *self;
        }

        PhxSrvRoot(const PhxSrvRoot&) = delete; // no copies
        PhxSrvRoot &operator=(const PhxSrvRoot&) = delete; // no assignment

    private:
        PhxSrvRoot(): _tPllSyncPath("ITA.hw.Phoenix.PllSync"),
                      _parseRsrcName("CAP.TesterBus.Resource.Parse"),
                      _tPllRst("PllReset"),
                      _tPllChk("PllCheck"),
                      _rsrcResetStr(),
                      _rsrcCheckStr() {
            if (Core::TesterBus::InstanceTable::Reference().isActive()) {      
                // Programs using Instancing
                Cosmos::ThreadTagger()<<_svrCap.get()<<"PhxSvrRoot-Instancing"<<std::endl;
                _svrCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
                _rsrcResetStr = std::string("UTL_REQ_CLKREF50_RST&") + LTXC::Core::TesterBus::AllInstancesResource;
                _rsrcCheckStr = std::string("UTL_REQ_CLKREF50_CHK&") + LTXC::Core::TesterBus::AllInstancesResource;
            }
            else {
                // Programs not using Instancing
                Cosmos::ThreadTagger()<<_svrCap.get()<<"PhxSvrRoot-non-Instancing"<<std::endl;
                _svrCap = Cosmos::CapArea::rootArea("LocalOnly");
                _rsrcResetStr = std::string("UTL_REQ_CLKREF50_RST&") + Core::allPins;
                _rsrcCheckStr = std::string("UTL_REQ_CLKREF50_CHK&") + Core::allPins;
            }
            if (_svrCap.valid())
                _svrCap->setAreaName(_tPllSyncPath);
            
            return;
        }
        ~PhxSrvRoot() {}
    };
}

// ---------------------------------------------------------------------------
// Static method to invoke all digital boards that require reset / training
// after a change in the ClkRef50.
// ---------------------------------------------------------------------------
void GlobalPhxDigital::
SystemResetPll()
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GlobalPhxDigital::SystemResetPll begin"));
    Core::Resource rsrc ("UTL_REQ_CLKREF50_RST");
    rsrc &= Core::Resource(Core::allPins);
    if (rsrc.any()) {
        PhxSrvRoot &phxRt(PhxSrvRoot::get());
        Cosmos::CapArea::Pointer &svrCap(phxRt._svrCap);
        if (svrCap.valid()) {
            Cosmos::Mutex::Lock lock(phxRt._svrMu);
            svrCap->cacheS (phxRt._parseRsrcName, phxRt._rsrcResetStr);
            svrCap->invoke (phxRt._tPllRst);
        }
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GlobalPhxDigital::SystemResetPll end"));
}

bool GlobalPhxDigital::
SystemCheckPll()
{
    bool check = false;
    Core::Resource rsrc ("UTL_REQ_CLKREF50_RST");
    rsrc &= Core::Resource(Core::allPins);
    if (rsrc.any()) {
        PhxSrvRoot &phxRt(PhxSrvRoot::get());
        Cosmos::CapArea::Pointer &svrCap(phxRt._svrCap);
        if (svrCap.valid()) {
            Cosmos::Mutex::Lock lock(phxRt._svrMu);
            svrCap->setS ("CapArea.ReadMode", "OR");
            svrCap->cacheS (phxRt._parseRsrcName, phxRt._rsrcCheckStr);
            svrCap->getB (phxRt._tPllChk, check);
        }
    }
    return check;
}

// ---------------------------------------------------------------------------

namespace LTXC {
void PhxStartResumeBurst(bool executingKAP)
{
    static UTL_DELAY_MANAGER*  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    // wait for any delays requested by other instrument drivers before starting the burst
    delayMgr->WaitForSystem();

    /* Trigger the PG burst. */
    LTXC::Core::TesterBus::ThreadInfo &tInfo(LTXC::Core::TesterBusIf().getThreadInfo());
    const char * evntName = PhxEventFolderMgr::Instance()->GetSysEvtFolderName();
    const LTXC::Core::EventFolder *digEvents = tInfo.findEventFolder(evntName);
    if (digEvents) {
        LTXC::Core::HWContext &hwc(tInfo.getHWContext());
        hwc.usDelay().wait(); // Wait for prior writes.

        if (executingKAP) {
            // Start burst from the keep-alive state.
            UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
            if (ActBurstSupport.GetNumDigitalSlices() > 1)              // In MTD
                digEvents->getMessage(psTFrame).generateEvent(hwc);          // Send Frame Event
            else
                digEvents->getMessage(psTResm).generateEvent(hwc);          // Send Resume Event
            hwc.usDelay().wait();                                       // Wait for bus write.
        }
        else {
            // Start burst from the Idle state.
            digEvents->getMessage(psTStrt).generateEvent(hwc);          // Send Start Event
            hwc.usDelay().wait();                                       // Wait for bus write.
        }
    }
    else {
        char msgBuf[512];
        sprintf(msgBuf,"Trigger Event Folder: \"%s\"is empty. Internal Logic Error.", evntName);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msgBuf, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}
};  // namesapce LTXC
