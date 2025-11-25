#include "ProgramEvents.h"
#include "ProgramEventsPublisherImpl.h"
#include "RunTimeData.hxx"
#include "WaferDescriptor.hxx"
#include "UTL_BaseMid.h"
#include "stgcore/licensing/client/Licensing.h"
#include <math.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <net/if.h>

using namespace std;
using namespace LTXC;
using namespace UTL;

namespace
{
    // Time of the last end of test, used for the start of test event index time
    LTXC::Uxi::TimeVal lastEndOfTestTime {};
}

//-----------------------------------------------------------------------------
//
// Converts wafer direction from a structured variable to the equivalent Uii
// enum
//
//-----------------------------------------------------------------------------

static Uxi::WaferDirection convertWaferDirection(const WaferDirectionS &direction)
{
    switch(direction)
    {
        case WAFER_DIR_TOP:     return Uxi::WaferDirection::Top;
        case WAFER_DIR_BOTTOM:  return Uxi::WaferDirection::Bottom;
        case WAFER_DIR_LEFT:    return Uxi::WaferDirection::Left;
        case WAFER_DIR_RIGHT:   return Uxi::WaferDirection::Right;
        case WAFER_DIR_NONE:    return Uxi::WaferDirection::NoDirection;
    }

    return Uxi::WaferDirection::NoDirection;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static Uxi::UserMode convertOperationModeToUserMode(const EVX_OPERATION_MODE &op_mode)
{
    switch (op_mode)
    {
    case EVX_ENGINEERING_MODE:
        return Uxi::UserMode::Engineering;
    case EVX_PRODUCTION_MODE:
        return Uxi::UserMode::Production;
    default:
        return Uxi::UserMode::Maintenance;
    }
}


/**
 * Gather and publish the tester os data
 *
 * @param eventType The event that caused this function call.
 */
static void testerOs(Uxi::TesterEventType eventType)
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::TesterOs))
        return;

    Uxi::TesterOsData data;

    data.startEnd   = Uxi::StartEnd::Start;
    data.eventType  = eventType;
    data.onlineMode = (tr_sp->hwp_to_hw ? Uxi::OnlineMode::Online : Uxi::OnlineMode::Simulation);
    data.userMode   = convertOperationModeToUserMode(EV_CURTP->getUserMode());
    data.softwareId = TestProg.GetLotInfo("TargetName");
    data.eventTime  = Uxi::getCurrentTime();

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testerOs, Uxi::ProgramEventType::TesterOs, data);
}

// check if an error occurred
static bool nonAdvisoryErrorOccurred() {
    auto it = trErrorCnts.find(UTL_ERR_WARNING);
    if ((it != trErrorCnts.end()) && (it->second > 0))
        return true;
    it = trErrorCnts.find(UTL_ERR_CRITICAL);
    if ((it != trErrorCnts.end()) && (it->second > 0))
        return true;
    it = trErrorCnts.find(UTL_ERR_FATAL);
    if ((it != trErrorCnts.end()) && (it->second > 0))
        return true;
    return false;
}

/**
 * Basic string check to see if fullStr ends with ending
 *
 * @param fullStr The larger string to check if it ends with ending
 * @param ending The string to check if fullStr ends with
 * @return true if fullStr ends with ending, false otherwise
 */
static bool endsWith(string const & fullStr, string const & ending)
{
    if (ending.length() > fullStr.length())
        return false;

    return (0 == fullStr.compare(fullStr.length() - ending.length(), ending.length(), ending));
}

namespace LTXC
{
namespace Uxi
{

//-----------------------------------------------------------------------------
//
// Collect lot start data and push the event to all subscribed clients
//
//-----------------------------------------------------------------------------

void lotStartProgramEvent()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::LotStart))
        return;

    Uxi::LotStartData data;
    data.eventTime = getCurrentTime();

    const char *waferId = EV_CURTP->GetWaferId();
    EVO_WaferDescriptor *waferMap = static_cast<EVO_WaferDescriptor *>(EV_CURTP->GetActiveWaferMap());

    if (waferMap && waferId && (waferId[0] != '\0'))
    {
        if (waferMap -> IsWaferSubstrate())
            data.runType = LTXC::Uxi::RunType::Wafer;
        else
            data.runType = LTXC::Uxi::RunType::Strip;
    }
    else
        data.runType = LTXC::Uxi::RunType::Unit;

    data.lotInfo.lotId = TestProg.GetLotInfo("LotId");

    //LOT_INFO.RETEST_CODE
    StringS lotStatusString = TestProg.GetLotInfo("LotStatusTest");
    data.lotInfo.lotStatusTest = (lotStatusString.Length() >= 1) ? lotStatusString[0] : '\0';

    //TEST_PASS_NAME
    data.lotInfo.testPassName = TestProg.GetLotInfo("TestPhase");
    ExecutionModeS LotType = RunTime.GetCurrentExecutionMode();
    if ((data.lotInfo.testPassName.length() == 0) || (data.lotInfo.testPassName[0] == ' '))
        data.lotInfo.testPassName = (LotType == ILQA_EXECUTION ? "Q" : "P");
    
    data.lotInfo.productId          = (EV_CURTP->GetDevice() != NULL) ? EV_CURTP->GetDevice() : "";
    data.lotInfo.operatorId         = TestProg.GetLotInfo("Operator");
    data.lotInfo.testFacilityId     = TestProg.GetLotInfo("TestFacility");
    data.lotInfo.testFloorId        = TestProg.GetLotInfo("TestFloor");
    data.lotInfo.operationFrequency = EV_CURTP->get_expr_string("TestProgData.OperFreq");
    data.lotInfo.engineeringLotId   = TestProg.GetLotInfo("EngrLotId");
    data.lotInfo.supervisorId       = TestProg.GetLotInfo("Supervisor");

    StringS testModeString          = TestProg.GetLotInfo("TestMode");
    data.lotInfo.testModeCode       = (testModeString.Length() >= 1) ? testModeString[0] : '\0';

    data.lotInfo.burninTime         = atoi(TestProg.GetLotInfo("BurnInTime"));
    data.lotInfo.packageType        = TestProg.GetLotInfo("Package");
    data.lotInfo.commandModeCode    = TestProg.GetLotInfo("CommandMode");
    data.lotInfo.testTemperature    = TestProg.GetLotInfo("TestTemp");
    data.lotInfo.userText           = TestProg.GetLotInfo("UserText");
    data.lotInfo.auxDataFile        = TestProg.GetLotInfo("AuxDataFile");
    data.lotInfo.productFamilyId    = TestProg.GetLotInfo("ProdId");
    data.lotInfo.dateCode           = TestProg.GetLotInfo("DateCode");
    data.lotInfo.fabProcessId       = TestProg.GetLotInfo("FabId");
    data.lotInfo.testSpecName       = TestProg.GetLotInfo("TestSpecName");
    data.lotInfo.testSpecVersion    = TestProg.GetLotInfo("TestSpecRev");
    data.lotInfo.flowId             = TestProg.GetLotInfo("ActiveFlowName");
    data.lotInfo.designVersion      = TestProg.GetLotInfo("DesignRev");
    data.lotInfo.romCode            = TestProg.GetLotInfo("ROMCode");

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::lotStart, Uxi::ProgramEventType::LotStart, data);
}


//-----------------------------------------------------------------------------
//
// Collect run start data and push the event to all subscribed clients
//
//-----------------------------------------------------------------------------

void runStartProgramEvent()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::RunStart))
        return;

    Uxi::RunStartData data;

    // Set default value -1
    // It needs because legal range is in 0..359
    data.substrateOrientation = -1;

    WaferMap WMap = TestProg.GetActiveWaferMap();

    if(WMap != UTL_VOID) {
        StringS size_units = "";

        FloatS w_height = WMap.GetDieHeight();
        FloatS w_width = WMap.GetDieWidth();

        WaferDirectionS inc_x = WMap.GetXDirection();
        WaferDirectionS inc_y = WMap.GetYDirection();

        data.substrateType = WMap.GetSubstrateType();

        EVO_WaferDescriptor *wafeDesc = (EVO_WaferDescriptor *)EV_CURTP->GetActiveWaferMap();

        if (wafeDesc->IsWaferSubstrate()) {
            data.runType = LTXC::Uxi::RunType::Wafer;
        }
        else 
        {
            data.runType = LTXC::Uxi::RunType::Strip;
        }
        FloatS w_size = WMap.GetWaferSize();

        data.xAxisOrientation = convertWaferDirection(inc_x);
        data.yAxisOrientation = convertWaferDirection(inc_y);

        if ((w_size != UTL_VOID) && (w_size > 0.0)) {
            data.waferDiam = w_size;
            size_units = w_size.GetUnits();
        }

        if ((w_height != UTL_VOID) && (w_height > 0.0)) {
            data.dieSizeY = w_height;

            if (size_units.Length() == 0)
                size_units = w_height.GetUnits();
        }
            
        if ((w_width != UTL_VOID) && (w_width > 0.0)) {
            data.dieSizeX = w_width;
                
            if (size_units.Length() == 0)
                size_units = w_width.GetUnits();
        }

        data.substrateUnits = size_units;

        IntS first_x = WMap.GetFirstDieXCoord();
        if (first_x != UTL_VOID)
            data.referenceDieX = first_x;
        
        IntS first_y = WMap.GetFirstDieYCoord();
        if (first_y != UTL_VOID)
            data.referenceDieY = first_y;

        data.originLocation = WMap.GetOriginLocation();
        data.substrateId = EV_CURTP->GetWaferId();
        data.frameId = TestProg.GetLotInfo("FabId");
        data.maskId = TestProg.GetLotInfo("WaferMask");
        data.numXPoints = WMap.GetNumberDieX();
        data.numYPoints = WMap.GetNumberDieY();

    }

    data.eventTime = getCurrentTime();

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::runStart, Uxi::ProgramEventType::RunStart, data);
}

/**
 * Gather and publish the run summary data and publish. This could be a full run summary (ie run end) or 
 * a partial run summary (ie middle of a run)
 */
void runSummaryProgramEvent()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::RunSummary))
        return;

    Uxi::RunSummaryData data;
    BinInfoArrayStruct BinInfo;
    HWBinInfoArrayStruct HWBinInfo;
    BinCountStruct Passes;
    BinCountStruct Fails;

    data.isPartialRunSummary = !(EV_CURTP->GetUpdateFinal());

    RunTime.GetBinInfo(BinInfo, Passes, Fails);
    int softBinSize = BinInfo.NumBins;
    data.softBinInfo.resize(softBinSize);

    // Get max number of sites from loaded sites
    ev_SiteInfo &loadedSites = EV_CURTP -> GetLoadedSites ();
    ev_SiteNumber siteSize = loadedSites.GetMaxSite() + 1;
    data.siteSummary.resize(siteSize);
    
    for(ev_SiteNumber site = 1; site < siteSize; ++site) 
    {
        data.siteSummary[site].siteId = site;
        data.siteSummary[site].partCount = EV_CURTP->GetTotalPass(site) + EV_CURTP->GetTotalFail(site);
        data.siteSummary[site].totalPass = EV_CURTP->GetTotalPass(site);
    }

    for(int i = 0; i < softBinSize; ++i) 
    {
        data.softBinInfo[i].id = BinInfo.SWBinNumber[i];
        data.softBinInfo[i].name = BinInfo.BinName[i];
        data.softBinInfo[i].passFail = (BinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail);
        data.softBinInfo[i].totals.resize(siteSize, 0);
        data.softBinInfo[i].totals[0] = BinInfo.Count[i]; // all sites total
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) 
        {
            int siteInt = (int)si.GetValue();
            data.softBinInfo[i].totals[siteInt] = BinInfo.SiteCount[si.GetValue()][i];
        }
    }

    RunTime.GetBinInfo(HWBinInfo);
    int hardBinSize = HWBinInfo.NumBins;
    data.hardBinInfo.resize(hardBinSize);

    for(int i = 0; i < hardBinSize; ++i) {
        data.hardBinInfo[i].id = HWBinInfo.BinNumber[i];
        data.hardBinInfo[i].name = HWBinInfo.BinName[i];
        data.hardBinInfo[i].passFail = (HWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail);
        data.hardBinInfo[i].totals.resize(siteSize, 0);
        data.hardBinInfo[i].totals[0] = HWBinInfo.Count[i]; // all sites total
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) 
        {
            int siteInt = (int)si.GetValue();
            data.hardBinInfo[i].totals[siteInt] = HWBinInfo.SiteCount[si.GetValue()][i];
        }
    }

    data.totalPartsTested = Passes.Count + Fails.Count;
    data.totalPartsPassed = Passes.Count;

    data.eventTime = getCurrentTime();
        
    data.waferUserDesc = TestProg.GetLotInfo("WaferUserDesc");
    data.execDesc = TestProg.GetLotInfo("ExecDescription");

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::runSummary, Uxi::ProgramEventType::RunSummary, data);
}

namespace
{
    /**
     * Get the difference between 2 TimeVals
     *
     * @param startTime The starting time
     * @param endTime The ending time
     * @return endTime - startTime represented in double seconds.
     */
    double diffTimeVal(const LTXC::Uxi::TimeVal& startTime, const LTXC::Uxi::TimeVal& endTime)
    {
        unsigned long sec = endTime.seconds - startTime.seconds;
        double uSec = double(endTime.uSeconds) - double(startTime.uSeconds); // convert to double first so value can be negative
        return (double(sec) + (uSec * 1e-6));
    }
}

/**
 * Gather and publish the start of test program execution data
 */
void startOfTestProgramEvent()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::StartOfTest))
        return;

    Uxi::StartOfTestData data;
    
    // Get Site information
    ev_SiteInfo &loadedSites = EV_CURTP -> GetLoadedSites ();
    ev_SiteInfo &selectedSites = EV_CURTP -> GetSelectedSites ();
    ev_SiteInfo &activeSites = EV_CURTP -> GetActiveSites ();
    
    // Get max number of sites from active adapterboard
    Loadboard *aboard = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    int maxSite = aboard ? aboard->GetMaxSite() : loadedSites.GetMaxSite();

    // array sizes are one larger than maxSite to allow for empty [0]
    int arrSize = maxSite+1;
    data.isSiteLoaded.resize(arrSize, false);
    data.isSiteActive.resize(arrSize, false);
    data.isSiteSelected.resize(arrSize, false);

    // get wafer information
    const char *waferId = EV_CURTP->GetWaferId();
    bool getCoords = false;

    if (EV_CURTP->GetActiveWaferMap() != NULL && waferId && waferId[0] != '\0') {
        getCoords = true;
        data.xCoords.resize(arrSize, ev_NoWaferCoord);
        data.yCoords.resize(arrSize, ev_NoWaferCoord);
    }

    // sites start at 1
    for (int site = 1; site < arrSize; ++site) {
        data.isSiteLoaded[site] = loadedSites.IsSiteSet(site);
        data.isSiteSelected[site] = selectedSites.IsSiteSet(site);
        // bit different for active in that we have to get X/Y
        if (activeSites.IsSiteSet(site)) {
            data.isSiteActive[site] = true;
            if (getCoords) {
                data.xCoords[site] = EV_CURTP->GetWaferXCoord(site);
                data.yCoords[site] = EV_CURTP->GetWaferYCoord(site);
            }
        }
    }
    
    // get event time
    data.eventTime = getCurrentTime();
    if (lastEndOfTestTime.seconds != 0)
        data.unitIndexTime = diffTimeVal(lastEndOfTestTime, data.eventTime);
    else
        data.unitIndexTime = 0;
    
    if  (EV_CURTP->GetRunMode() == EV_TP_RETEST)
        data.retestCode = "retest";

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::startOfTest, Uxi::ProgramEventType::StartOfTest, data);
}

/**
 * Gather and publish the end of test program execution data. 
 *
 * @param array_size The size of arrays passed in
 * @param sites Array of site numbers
 * @param serial Array of part serial numbers
 * @param sw_bin The final SW bin for the associated site
 * @param hw_bin The final HW bin for the associated site
 * @param pass Array of PF results for the associated site: -1 means untested, 0 is fail, 1 is pass
 */
void endOfTestProgramEvent(int array_size, int *sites, int *serial,
                           int *sw_bin, int *hw_bin, int *pass)
{
    lastEndOfTestTime = getCurrentTime();
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::EndOfTest))
        return;

    Uxi::EndOfTestData data;

    data.siteResults.resize(array_size);

    for (int i = 1; i < array_size; ++i) {
        data.siteResults[i].site = sites[i];
        data.siteResults[i].serial = serial[i];
        data.siteResults[i].softBin = sw_bin[i];
        data.siteResults[i].hardBin = hw_bin[i];
        data.siteResults[i].pass = pass[i];
    }

    data.eventTime = lastEndOfTestTime;
    data.overallTestTime = EV_CURTP->evExecuteTime(TRUE);

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::endOfTest, Uxi::ProgramEventType::EndOfTest, data);
}

/**
 * Gather and publish test program load information.
 *
 * @param isLoad Is the program being loaded or unloaded. True for load(ing), false for unload(ing)
 * @param isStart Are we starting (un)load or is this the end of (un)load? True for start, false for end
 */
void testProgramLoadEvent(bool isLoad, bool isStart)
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::TestProgramLoad))
        return;

    Uxi::TestProgramLoadData data;
    data.softwareId =       TestProg.GetLotInfo("TargetName");
    data.testProgramFile =  (tr_sp ? tr_sp->envif_filename : "");
    data.startEnd =         (isStart ? Uxi::StartEnd::Start : Uxi::StartEnd::End);
    data.loadEvent =        (isLoad ? Uxi::LoadEvent::Load : Uxi::LoadEvent::Unload);
    data.loadStatus =       (isLoad ? (nonAdvisoryErrorOccurred() ? Uxi::LoadStatus::LoadError : Uxi::LoadStatus::LoadSuccess) : Uxi::LoadStatus::LoadSuccess);
    //data is not attainable for Program Load/Start and Program Unload/End
    if((isLoad && isStart) || (!isLoad && !isStart))
    {
        data.jobName = "";
        data.jobVersion = "";
        data.testSpecificationName = "";
        data.testSpecificationVersion = "";
    }
    else
    {
        data.jobName = TestProg.GetLotInfo("ProgramName");
        data.jobVersion = TestProg.GetLotInfo("FileNameRev");
        data.testSpecificationName = TestProg.GetLotInfo("TestSpecName");
        data.testSpecificationVersion = TestProg.GetLotInfo("TestSpecRev");
    }
    
    data.eventTime = getCurrentTime();

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testProgramLoad, Uxi::ProgramEventType::TestProgramLoad, data);
}

/**
 * Gather and publish tester os information. This function should only be called when the user mode changes.
 */
void testerOsProgramEvent()
{
    testerOs(Uxi::TesterEventType::ModeChange);
}

static Uxi::FileEvent convertFileChangeToFileEvent(Uxi::FileChangeType changeType)
{
    switch (changeType)
    {
    case Uxi::FileChangeType::Opened:
        return Uxi::FileEvent::Opened;
    case Uxi::FileChangeType::Modified:
        return Uxi::FileEvent::Modified;
    case Uxi::FileChangeType::Closed:
        return Uxi::FileEvent::Closed;
    case Uxi::FileChangeType::Renamed:
        return Uxi::FileEvent::Renamed;
    case Uxi::FileChangeType::ClosedAndRenamed:
        return Uxi::FileEvent::ClosedAndRenamed;
    }
    return Uxi::FileEvent::Unknown;
}

/**
 * Gather and publish datalog file change information
 *
 * @param changeType What kind of change prompted this event
 * @param dlogSlot The dlog slot that is associated with this file, negative if there is no known dlog slot.
 * @param filename The file name (with path) In the event of rename or move, this is the original file name.
 * @param newFileName New file name and path - may be empty string. Only really used for rename/move.
 */
void fileChangeEvent(FileChangeType changeType, int dlogSlot, const string & filename, const string & newFilename)
{

    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if (!publisher->isSubscribed(Uxi::ProgramEventType::FileChange))
        return;

    LTXC::Uxi::FileChangeData data;
    data.filepath = filename;
    data.newFilepath = newFilename;
    data.fileFormat = "UNKNOWN";
    data.fileType = "UNKNOWN";
    data.specVersion = "";

    data.event = convertFileChangeToFileEvent(changeType);

    data.eventTime = getCurrentTime();

    if (dlogSlot >= 0) // allow for renames on files without dlog info
    {
        //int maxDlogSlot = -1;
        int maxMidSlot = -1;
    
        data.fileType = "DATALOG"; // have a dlog slot - assume datalog until proven otherwise.
    
        UTL_DLMethod1D& dlMethods = EV_CURTP->GetUTLDlogImmediate();
        maxMidSlot = dlMethods.LargestDefined();
        //maxDlogSlot = maxMidSlot;
        UTL_DatalogMethod *theMid = (dlogSlot <= maxMidSlot) ? dlMethods[dlogSlot].dref() : NULL;
        if (theMid == NULL)
        {
            dlMethods = EV_CURTP->GetUTLDlogBuffered();
            maxMidSlot = dlMethods.LargestDefined();
        //    if (maxMidSlot > maxDlogSlot)
        //        maxDlogSlot = maxMidSlot;
            theMid = (dlogSlot <= maxMidSlot) ? dlMethods[dlogSlot].dref() : NULL;
        }
        
        //if (dlogSlot <= maxDlogSlot)
        if (dlogSlot <= (EV_CURTP->GetUTLDlogFormatNames()).LargestDefined()) {
            data.fileFormat = (EV_CURTP->GetUTLDlogFormatNames())[dlogSlot].dref();
            data.specVersion = ((data.fileFormat == "STDFV4") ? "STDFv4" : "");
        }
        else
            data.fileFormat = "UNKNOWN";
    
        // special case for RITDB. More than dlog or summary
        // Refactor if we ever get a DatalogMethod property or attribute to distinguish ritdb instead
        // of relying on file names....
        if (endsWith(filename, ".ritdb") || endsWith(filename, ".ritdb_open") || endsWith(newFilename, ".ritdb"))
        {
            data.fileFormat = "RITDB";
            data.specVersion = "P008";
        }
        else
        {
            if (theMid != NULL)
            {
                for (int i = 0; i < theMid->GetNumAttributes(); ++i) {
                    if (strcmp(theMid->GetAttributeName(i), "ASCIISummaryOnly") == 0)
                    {
                        if (EV_CURTP->GetUTLDlogAttribute(dlogSlot, i))
                            data.fileType =  "SUMMARY";
                    }
                }
            }
        }
    }
    
    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::fileChange, Uxi::ProgramEventType::FileChange, data);
}

/**
 * Get IP address on local Linux PC.
 * This function is duplicate the same in EmulateUtlrt.cpp
 * TODO: move it to some external library
 */
static string getIpAddress()
{
    struct ifaddrs *ifaddr, *ifa;
    int s;
    char host[NI_MAXHOST];
 
    if (getifaddrs(&ifaddr))
    {
         return "";
    }

    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
    {
        if (ifa->ifa_addr == NULL)
            continue;

        s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

        if ((strcmp(ifa->ifa_name, "lo") != 0) &&(ifa->ifa_addr->sa_family==AF_INET))
        {
            freeifaddrs(ifaddr);
            return (s != 0) ? "" : host;
        }
    }
    freeifaddrs(ifaddr);
    return "";
}

/**
 * Get MAC address on local Linux PC.
 * This function is duplicate the same in EmulateUtlrt.cpp
 * TODO: move it to some external library
 */
static string getMacAddress()
{
    char macAddress[24];
    struct ifconf ifc;
    struct ifreq ifr;
    int sockfd;
    u_char mac[6];
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
         return "";
    }
    ifc.ifc_len = sizeof(buf);
    ifc.ifc_buf = buf;
    if (ioctl(sockfd, SIOCGIFCONF, &ifc) == -1)
    {
         close(sockfd);
         return "";
    }

    struct ifreq* it = ifc.ifc_req;
    const struct ifreq* const end = it + (ifc.ifc_len / sizeof(struct ifreq));

    for (;it != end; ++it)
    {
        strcpy(ifr.ifr_name, it->ifr_name);
        if ((ioctl(sockfd, SIOCGIFFLAGS, &ifr) == 0) &&
            !(ifr.ifr_flags & IFF_LOOPBACK))
        {
            if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == 0)
            {
                memcpy(mac, ifr.ifr_hwaddr.sa_data, 6);
                sprintf(macAddress,"%02X:%02X:%02X:%02X:%02X:%02X",
                        mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
                break;
            }
        }
    }
    close(sockfd);

    return macAddress;
}
/**
 * Gather and publish testcell configuration data.
 */
void configurationEvent()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    if(!publisher->isSubscribed(Uxi::ProgramEventType::Configuration))
        return;

    LTXC::Uxi::ConfigurationData data;

    string tester_name = (const char *)TestProg.GetLotInfo("TesterName");
    string cell_name = tester_name;
    if (TestProg.GetLotInfo("TestFacility").Length() > 0) {
        cell_name += "_";
        cell_name += (const char *)TestProg.GetLotInfo("TestFacility");
    }
    if (TestProg.GetLotInfo("TestFloor").Length() > 0) {
        cell_name += "_";
        cell_name += (const char *)TestProg.GetLotInfo("TestFloor");
    }

    data.cellId = cell_name;
    data.cellName = "";
    data.cellType = "TEST_CELL";
    data.cellConfiguration.resize(3);
    
    data.cellConfiguration[0].id = cell_name;
    data.cellConfiguration[0].hostname = "";
    data.cellConfiguration[0].ipAddress = getIpAddress();
    data.cellConfiguration[0].macAddress.resize(1);
    data.cellConfiguration[0].macAddress[0] = getMacAddress();
    data.cellConfiguration[0].partNumber = "";
    data.cellConfiguration[0].idClass = LTXC::Uxi::HwIdClass::Tester;
    data.cellConfiguration[0].invType = TestProg.GetLotInfo("TesterType");
    data.cellConfiguration[0].serialId = "";

    data.cellConfiguration[1].id = TestProg.GetLotInfo("PHID");
    data.cellConfiguration[1].hostname = "";
    data.cellConfiguration[1].ipAddress = "";
    data.cellConfiguration[1].macAddress.resize(0);
    data.cellConfiguration[1].partNumber = "";
    data.cellConfiguration[1].idClass = LTXC::Uxi::HwIdClass::Handler;
    data.cellConfiguration[1].invType = TestProg.GetLotInfo("HandlerType");
    data.cellConfiguration[1].serialId = "";

    data.cellConfiguration[2].id = TestProg.GetLotInfo("ActiveLoadBoard");
    data.cellConfiguration[2].hostname = "";
    data.cellConfiguration[2].ipAddress = "";
    data.cellConfiguration[2].macAddress.resize(0);
    data.cellConfiguration[2].partNumber = "";
    data.cellConfiguration[2].idClass = LTXC::Uxi::HwIdClass::DIB;
    data.cellConfiguration[2].invType = TestProg.GetLotInfo("DIBType");
    data.cellConfiguration[2].serialId = "";

    data.softwareConfiguration.resize(1);
    data.softwareConfiguration[0].softwares.resize(1);

    data.softwareConfiguration[0].softwares[0].softwareId = TestProg.GetLotInfo("TargetName");
    data.softwareConfiguration[0].softwares[0].name = TestProg.GetLotInfo("SystemName");
    data.softwareConfiguration[0].softwares[0].swClass = LTXC::Uxi::SoftwareClass::TESTER_EXEC;

    auto licenseInfo = stgcore::Licensing::GetLicenseInfo();
    int licenseInfoSize = licenseInfo.size();
    data.licenseInfo.resize(licenseInfoSize);

    for(int i = 0; i < licenseInfoSize; ++i)
    {
        data.licenseInfo[i].licenseId = licenseInfo[i].name;
        data.licenseInfo[i].licenseName = licenseInfo[i].name;
        data.licenseInfo[i].licenseUsed = licenseInfo[i].used;
        data.licenseInfo[i].licenseAvailable = (licenseInfo[i].available == numeric_limits<size_t>::max() ? numeric_limits<int32_t>::max() : licenseInfo[i].available);
        data.licenseInfo[i].licenseExpType = (licenseInfo[i].available == numeric_limits<size_t>::max() ? Uxi::LicenseExpirationType::Perm : Uxi::LicenseExpirationType::Temp);

        //save expiration data into stand alone ints so that code is more readable
        int month = 1 + licenseInfo[i].expiration.tm_mon;
        int day = licenseInfo[i].expiration.tm_mday;
        int hour = licenseInfo[i].expiration.tm_hour;
        int minutes = licenseInfo[i].expiration.tm_min;
        int seconds = licenseInfo[i].expiration.tm_sec;
        data.licenseInfo[i].expirationDate = to_string(1900 + licenseInfo[i].expiration.tm_year) + "-";
        data.licenseInfo[i].expirationDate += (month < 10 ? "0" + to_string(month) : to_string(month)) + "-";
        data.licenseInfo[i].expirationDate += (day < 10 ? "0" + to_string(day) : to_string(day)) + "T";
        data.licenseInfo[i].expirationDate += (hour < 10 ? "0" + to_string(hour) : to_string(hour)) + ":";
        data.licenseInfo[i].expirationDate += (minutes < 10 ? "0" + to_string(minutes) : to_string(minutes)) + ":";
        data.licenseInfo[i].expirationDate += (seconds < 10 ? "0" + to_string(seconds) : to_string(seconds)) + ".";
        data.licenseInfo[i].expirationDate += "000";
    }

    data.eventTime = getCurrentTime();

    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::configuration, Uxi::ProgramEventType::Configuration, data);
}

}
}
