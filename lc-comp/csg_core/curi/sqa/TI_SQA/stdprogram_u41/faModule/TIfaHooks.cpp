#include "TIfaHooks.h"
#include <sstream>
#include <math.h>

// TWAC Interface includes
#include "TWAC.hxx"
#include <TestWare.hxx>
#include <TIFileIO.hxx>
#include "TITypeLists.hxx"
#include <numtoa.hxx>
#include <VarIterator.hxx>

#include <evxa/EVX_Types.hxx>

// #include <DataCheck.hxx>

// #include "UserInterfaceUtilities.hxx"

#ifndef ERROR_BUF_SIZE
    #define ERROR_BUF_SIZE 8192
#endif

#ifndef DATETIME_BUF_SIZE
    #define DATETIME_BUF_SIZE 128
#endif

// This is taken from TWAC.cxx, it should be in a header, so
// just duplicating for now.
#ifndef STR_REV_NUM
    #define STR_REV_NUM "1.00"
#endif

#define HANDLER_POLL 1
#define HEARTBEAT_POLL 2

// These use to be in TIHandler.hxx but moved them to here so avoid compile errors.
const evo_flow_entry_point MINIDIAGS_FLOW   = EVOF_USR_DEF_9;
const int             MAX_HANDLER_BIN = 99;
const int             PENDING_MSGS_WARN_SIZE = 2048;
const int             PENDING_MSGS_MAX_SIZE = 2 * PENDING_MSGS_WARN_SIZE;
const int             PENDING_OEE_MSGS_WARN_SIZE = 768;
const int             PENDING_OEE_MSGS_MAX_SIZE  = 960;

const char            STR_ERROR_BANNER[]            = "ERROR:";
zstr                  PendingOEEMessages(PENDING_MSGS_MAX_SIZE);
zstr                  PendingTestWarePMessages(PENDING_MSGS_MAX_SIZE);



// Globals from TIHandler

// TW Pipe error control
bool twpipemsg = FALSE;
bool HandlerMessageWaiting = FALSE;
bool HandlerCommLogEnable = false;
bool RetractState = FALSE;


const int EMPTY_STR_OK    = 1;    // Used in HandlerQuery with "CE"
const int MIN_TEST_CYCLES_BETWEEN_HEARTBEAT = 5;
const int P849_EMPTY_RESPONSE_DELAY = 2000;   // milliseconds

// XYMode control
bool XYMode = false;

// SVCMODE control
bool SVCMODE = false;

// Configuration defaults and strings

#define TWAC_ACK                      0x06
#define TWAC_NACK                     0x15


// General defaults and operational values
const long  DFLT_TESTSTART_TIMEOUT         = 20000;               // ms - max time to wait for TestStart to happen
const long  DFLT_HNDLR_TIMEOUT             = 2000;                // ms - max time waiting for a part
const long  DFLT_PRBR_TIMEOUT              = 1000;                // ms - max time waiting for a part
const long  DFLT_AUTOZ_TIMEOUT             = 100000;              // ms - max time waiting for next AutoZ "Z" message from TWAC
const long  DFLT_POLLING_INTERVAL          = 20;                  // ms - normal polling interval
const long  DFLT_SLOWPOLLING_INTERVAL      = 1000;                // ms - slow polling interval (after handler timeout)
const long  DFLT_POST_BIN_POLL_DELAY       = 300;                 // ms - delay after binning until next poll
const long  DFLT_SER_MSG_TOTAL_TIMEOUT     = 5000;                // ms
const long  RETRY_DELAY_CA                 = 200;                 // ms - base delay after a CA that returns an "unsuccessful" code
const long  CHECKLINK_DELAY                = 1000;                // ms - poll interval when waiting for connection
const long  BINCOMMSERR_DELAY              = 1000;                // ms - recovery periodic delay after a comms error interrupts binning
const long  LOOPBACK_CYCLE_TIME            = 3000;                // ms - loopback test cycle time between sends
const long  LOOPBACK_SLEEP_TIME            = 20;                  // ms - loopback test loop sleep time
const long  TestWareMaxLength         = 4096;
const int   DFLT_DUMP_BIN                  = MAX_HANDLER_BIN;     // bin used to dump parts
const int   DFLT_EXCEED_BIN                = MAX_HANDLER_BIN;     // bin used if max bin number is exceeded
const int   NO_REPROBE_BIN                 = -99;                 // means no reprobe bin was set
const int   MAX_TRIES_CA                   = 5;                   // max number of tries sending a CA looking for success
const int   FTINDEXMIN                = 400;  // Minimum expected index time at FT in ms
const int   PROBEINDEXMIN             = 200;  // Minimum expected index time at Probe in ms
const int   ZHTSize           = 1028;
const int   TYPSTRLEN                 = 256;  // Length of a typical string for names of things
// const int       HANDLERSTRSIZE       = 256;  // Length of a typical string for names of things
const int       MAXPROGNAME       = 8192;  // Length of a typical string for names of things
const int       TestWareCheckLength = TestWareMaxLength-10;
const int       MAXINSERTIONS   = 2;    // Maximum number of insertions for immediate retest (1 is no reinsert)
const char      *TWPDLRecordName = "TWPDLData";
const char      *PinRecordName = "PinData";
const char      *TWPDLPRecordName = "TWPDLPMsgData";

const size_t    DFLT_BUF_SIZE             = 256;

const long      HEARTBEATPERIOD         = 300000;   // ms

char LoadBoardID[TYPSTRLEN];
char TITestArea[TYPSTRLEN];
char TWProg[TYPSTRLEN];
char WaferID[TYPSTRLEN];
char TWMaxX[TYPSTRLEN];
char TWMaxY[TYPSTRLEN];
char ESDAWaferID[TYPSTRLEN];
long WaferRotation=0;
int  TWStepNum = 0;

static bool IgnoreAllTests = false;
static bool resetfirsttouchdone = false;
static int current_poll_interval = 0;
static int gotfirsttouch = 0;
static int firsttouchzht = 0;
static int  TotalPins[LARGE_SITE_COUNT+1];
static int  TotalPinsAllSites = 0;
static char FirstTouch[20];
static char AllTouch[20];
static char FinalSetting[20];
static char overtravel[10];
static char AbsFirstTouch[20];
static char AbsAllTouch[20];
static char AbsFinalTouch[20];
// jimp static TITestTimeRecord TITestTimeProfile[MAX_HANDLER_BIN+1]; // moved from TIhndler.hxx


int zero_round(float val)
{
    return(int) (val > 0 ? val+0.5 : val-0.5);
}


CFaTIHooks::CFaTIHooks(CfaModuleInterface& cCtrl, std::string& errStr, long& errCode,
                       const std::string& name,
                       const std::string& versionStr, long versionNum) : 
CFaModule(cCtrl, errStr, errCode, name, versionStr, versionNum), STR_EVXA_FAIL("EVXA FAILURE!!")
{
    m_firstIndex = true;
    m_maxSites = 1;
    m_maxSiteTested = 0;
    m_avgSites = 0.0;
    m_groupStartCount = 0;
    m_eou = false;
    m_manualStart = true;
    m_twHeaderDone = false;
    m_userReset = false;
    m_time_for_heartbeat = false;
    m_needGroupIdx = true;
    m_needStoppedTime = false;
    m_started_DL_timer = false;
    m_started_stopped_timer = false;
    
    m_TITestType = ("(Null)");
    m_ProgramName = ("(Null)");
    m_DeviceProgram = ("(Null)");
    m_TITestType = ("(Null)");
    m_TISMS370Lot = ("(Null)");
    m_TWCurrentSMS370Lot = ("(Null)");
    m_TWProg = ("(Null)");

    m_handlerType = "Manual";
    m_handlerID = "Manual";
    m_handlerSwRev = "0.0";

    m_overrideStatus = false;
    m_needOverrideFlag = true;
    m_binMsgDone = true;
// Timers
    TestStartTimeout_ms     = DFLT_TESTSTART_TIMEOUT;
    HandlerTimeout_ms       = DFLT_HNDLR_TIMEOUT;
    PollingInterval_ms      = DFLT_POLLING_INTERVAL;
    SlowPollingInterval_ms  = DFLT_SLOWPOLLING_INTERVAL;
    PostBinDelay_ms         = DFLT_POST_BIN_POLL_DELAY;

// TWAC Interface Additons
    TestWareIO      = NULL;
    // TWACProber      = NULL;
    TWACInFile      = "";
    TWACOutFile     = "";
    TesterName      = ctrl().testerName(); // getenv("LTX_TESTER");
    HandlerTypeStr  = "";

    *EndOfUnitString    = '\0';
    *EndOfUnitBuffer    = '\0';

    DumpBin         = DFLT_DUMP_BIN;
    MaxBin      = MAX_HANDLER_BIN;
    ExceedBin       = DFLT_EXCEED_BIN;
    Head        = 0;
    orloc       = 0;
    StartOfStrip    = 0;
    EndOfStrip      = 0;
    current_insertion   = 0;
    HandlerTimeout_ms   = 0L;
    TestWareInitialized = false;
    WaitingResponse     = false;
    VerifyCommandAction = true;
    VerifyCommandString = true;
    HandlerTimeoutEvent = false;
    DataProcessingEvent = false;
    UnitWaitAfterMenu   = false;
    ProductionMenuEvent = false;
    ProgramLoadComplete = false;
    TestProgramLoaded   = false;
    LinkEstablished     = false;
    IsStripHandler  = false;
    BinningIncomplete   = false;
    WaitingTestStart    = false;
    Polling     = false;
    TestWareDMessageState = false;
    EndOfUnitStringReady  = false;
    ProgramInitiatedStart = false;
    Error         = false;
//    PollingEnabled    = false;
    HandlerType       = HandTest;
    CurrentTestWareState  = NoMessage;

    NumLoadedSites  = 0;
    NumSitesTested  = 0;
    full_sites      = NULL;
    reinsert_sites  = NULL;
    loaded_sites    = NULL;
    tested_sites    = NULL;
    selected_sites  = NULL;
    TIChuckID       = NULL;
    ZHtArray        = NULL;
    xcoords         = NULL;
    ycoords         = NULL;
    xoffset_from_site1  = NULL;
    yoffset_from_site1  = NULL;
    TWxoffset_from_site1 = NULL;
    TWyoffset_from_site1 = NULL;
    SaveReprobeBin  = NULL;

//    UnitStartTime = time(NULL);
    IntToAscii = new numtoa;

    std::string num_sites_str = ctrl().get("Current Equipment:Sites Supported");
    max_handler_site    = atoi(num_sites_str.c_str());

#if 0

    TWACValidRequests[0] = "SETUP"; TWACRespFunctions[0] = &CFaTIHooks::TWACSendInfo;
    TWACValidRequests[1] = "TS";    TWACRespFunctions[1] = &CFaTIHooks::TWACTestStart;
    TWACValidRequests[2] = "BOW";   TWACRespFunctions[2] = &CFaTIHooks::TWACStartOfWafer;
    TWACValidRequests[3] = "EOW";   TWACRespFunctions[3] = &CFaTIHooks::TWACEndOfWafer;
    TWACValidRequests[4] = "ZSETUP";TWACRespFunctions[4] = &CFaTIHooks::TWACZSetup;
    TWACValidRequests[5] = "ZTEST"; TWACRespFunctions[5] = &CFaTIHooks::TWACZTest;
    TWACValidRequests[6] = "ZPINS"; TWACRespFunctions[6] = &CFaTIHooks::TWACZPins;
    TWACValidRequests[7] = "ZDONE"; TWACRespFunctions[7] = &CFaTIHooks::TWACZDone;
#endif

    TestHeadConn = NULL;
    cCtrl.invoke("enable event",  "group|state change|poll|on_command|user_errors|validate equipment name|exit events|alarms|log communications");


  // This creates a Poll Timeout counter indexed as HANDLER_POLL, named "Handler Timeout" with timeout of DFLT
    cCtrl.createPoll("Handler Timeout", "TI Handler", HANDLER_POLL, DFLT_HNDLR_TIMEOUT);

  // This creates a Poll Timeout counter indexed as HEARTBEAT, named "HeartBeat" with timeout of HEARTBEATPERIOD
    cCtrl.createPoll("HeartBeat", "OEE HeartBeat", HEARTBEAT_POLL, HEARTBEATPERIOD);

    m_thread.setCallback(getThreadCB());
}

CFaTIHooks::~CFaTIHooks()
{
// TWAC Interface Additons
    if (TestWareIO) delete TestWareIO;
    // if (TWACProber) delete TWACProber;
    if (full_sites != NULL) {
        delete []full_sites;
        full_sites = NULL;
    }
    if (reinsert_sites != NULL) {
        delete []reinsert_sites;
        reinsert_sites = NULL;
    }
    if (tested_sites != NULL) {
        delete []tested_sites;
        tested_sites = NULL;
    }
    if (selected_sites != NULL) {
        delete []selected_sites;
        selected_sites = NULL;
    }
    if (TIChuckID != NULL) {
        for (int ii=0; ii<NumLoadedSites; ii++)
            delete []TIChuckID[ii];
        delete []TIChuckID;
        TIChuckID = NULL;
    }
    if (ZHtArray != NULL) {
        for (int ii=0; ii<ZHTSize; ii++) {
            for (int jj=0; jj<NumLoadedSites; jj++) {
                delete []ZHtArray[ii][jj];
            }
            delete []ZHtArray[ii];
        }
        delete []ZHtArray;
        ZHtArray = NULL;
    }
    if (xcoords != NULL) {
        delete []xcoords;
        xcoords = NULL;
    }
    if (ycoords != NULL) {
        delete []ycoords;
        ycoords = NULL;
    }
    if (xoffset_from_site1 != NULL) {
        delete []xoffset_from_site1;
        xoffset_from_site1 = NULL;
    }
    if (yoffset_from_site1 != NULL) {
        delete []yoffset_from_site1;
        yoffset_from_site1 = NULL;
    }
    if (TWxoffset_from_site1 != NULL) {
        delete []TWxoffset_from_site1;
        TWxoffset_from_site1 = NULL;
    }
    if (TWyoffset_from_site1 != NULL) {
        delete []TWyoffset_from_site1;
        TWyoffset_from_site1 = NULL;
    }
    if (SaveReprobeBin != NULL) {
        delete []SaveReprobeBin;
        SaveReprobeBin = NULL;
    }

    if (IntToAscii != NULL) {
        delete IntToAscii;
        IntToAscii = NULL;
    }
}


bool CFaTIHooks::EVXA_ChkError(EVXAStatus status, const std::string& context)
{
    if (EVXA::OK == status) return false;

    std::string statBuffer("No Program Control");

    ctrl().getEvxaStatusBuffer(statBuffer);

    LogMsg("%s: %s, code=%d - %s", STR_EVXA_FAIL.c_str(), statBuffer.c_str(), status, context.c_str());
    ctrl().clearEvxaStatus();

    return true;
}

void CFaTIHooks::LogMsg(const char *fmt, ...)
{
    char MsgBuf[ERROR_BUF_SIZE];
    std::string dateStr("");
    DateTimeString(dateStr);

    int len = snprintf(MsgBuf, ERROR_BUF_SIZE, "%22s %6s %17s %5s %8s %d: %s  ",
                       dateStr.c_str(), STR_REV_NUM,
                       m_handlerType.c_str(),
                       m_handlerID.c_str(),
                       m_handlerSwRev.c_str(),
                       ((Head > 0) ? Head : 0), STR_REV_NUM);
    if (len < 0 || len > ERROR_BUF_SIZE) {
        len = 0;
    }

    va_list argp;
    va_start(argp, fmt);
    vsnprintf(&MsgBuf[len], ERROR_BUF_SIZE-len, fmt, argp);
    va_end(argp);

    char outfilestr[MAX_PATH];
    BuildFileNameString(outfilestr, HandlerCommFailFile, TesterName.c_str(), Head);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
}

bool CFaTIHooks::GetTestProgramExpression(const std::string& token, std::string& value, EVX_EXPR_DISPLAY_MODE vtype)
{
    bool ok = ctrl().getEvxaExpression(token, value, vtype);
    if (!ok) {
        _SLEEP_MSEC_(10);
        ok = ctrl().getEvxaExpression(token, value, vtype);
    }
    if (!ok) {
        std::string errStr("FAILed SECOND TRY: "); errStr += token;
        EVXA_ChkError(ctrl().getEvxaStatus(), errStr);
    }

    if (vtype == EVX_SHOW_EXPRESSION) {
        size_t startVal = std::string::npos;
        if ((startVal = value.find("value")) != std::string::npos) {
            startVal += strlen("value");
            if ((startVal = value.find_first_of(":", startVal)) != std::string::npos) {
                startVal++;
                size_t endVal = value.find_first_of(")");
                if (std::string::npos != endVal) value = value.substr(startVal, (endVal - startVal));
            }
        }
    }

    return(value.length() > 0);
}

bool CFaTIHooks::validateEqupmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    ctrl().debugStream("UserHooks: validateEqupmentName: ") << equipmentName << std::endl;
    fprintf(stderr, "validateEqupmentName name=%s\n", equipmentName.c_str());
    if (equipmentName.compare("TIHandler") == 0) {
        std::string obj_name = ctrl().programCtrl().getActiveExtInterfaceObject();
        if (obj_name.length() > 0) {
            fprintf(stderr, "validateEqupmentName new_name=%s\n", obj_name.c_str());
            equipmentName = obj_name;
        }
    }
    return true;
}

bool CFaTIHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
// ctrl().debugStream("UserHooks: equipmentStatusChange", true);
    std::string num_sites_str = ctrl().get("Current Equipment:Sites Supported");
    max_handler_site = atoi(num_sites_str.c_str());
    fprintf(stderr, "equipmentStatusChange (%d): %s max_handler_site=%d\n",loadStatus, ctrl().get("Current Equipment").c_str(), max_handler_site);
    if (loadStatus) {
        // m_manualStart = false;
    }
    else {
        m_manualStart = true;
        m_handlerType = "Manual";
        m_handlerID = "Manual";
        m_handlerSwRev = "0.0";
    }
    
    // init to defautl any time the equipment changes
    // init to defautl any time the equipment changes
    if (loadStatus) { // make sure we are not being called during shutdown,
                                                  // will casue seg fault to call setExpression if no program
       if (ctrl().setEvxaExpression("BinMsgDone.Typ.TIGlobalTypes", "TRUE") != EVXA::OK) { // Clear BinMsgDone so EVXA
            LogMsg("FAILED to set BinMsgDone");                                                      // EOT will wait until TW BINning is complete
       }
    }
    m_binMsgDone = true;
    m_profileData.active(false);
    m_firstIndex = true;
    m_profileData.reset(); 
    //if (loadStatus) ctrl().invoke("Current Equipment:RS232:Direct", "Enable Wait On Write");
    return true;
}

bool CFaTIHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: lotStart", true);
    m_firstIndex = true;

    m_profileData.active(true);
    TestWareDMessageState = FALSE;
    InitTestWareVariables();

    return true;
} 

bool CFaTIHooks::InitTestWareVariables(void)
{
    GetTestProgramExpression("TIProgramName.Typ.TIGlobalTypes", m_ProgramName, EVX_SHOW_VALUE);
    GetTestProgramExpression("TIDeviceProgram.Typ.TIGlobalTypes", m_DeviceProgram, EVX_SHOW_VALUE);
    GetTestProgramExpression("TITestType.Typ.TIGlobalTypes", m_TITestType, EVX_SHOW_VALUE);
    GetTestProgramExpression("TISMS370Lot.Typ.TIGlobalTypes", m_TISMS370Lot, EVX_SHOW_VALUE);
    m_TWCurrentSMS370Lot = "";
    GetTestProgramExpression("TWPROGNAME.Typ.TIGlobalTypes", m_TWProg, EVX_SHOW_VALUE);

    size_t l_ext = m_TWProg.find_last_of(".");
    if (std::string::npos != l_ext) m_TWProg[l_ext] = '\0';
    
    GetTestProgramExpression("TWNUMCARDSITES.Typ.TIGlobalTypes", m_TWNumCardSites, EVX_SHOW_VALUE);
    if ((strlen(m_TWNumCardSites.c_str()) > 0) && !IsBlankStr(m_TWNumCardSites.c_str()))
    {
      TWNumCardSitesVal = atoi(m_TWNumCardSites.c_str());
    }
    else
    {
      TWNumCardSitesVal = NumLoadedSites - 1;
    }

#if 0
    ctrl().debugStream("TIProgramName.Typ.TIGlobalTypes:   ") << m_ProgramName << std::endl;
    ctrl().debugStream("TIDeviceProgram.Typ.TIGlobalTypes: " )<< m_DeviceProgram << std::endl;
    ctrl().debugStream("TITestType.Typ.TIGlobalTypes:      ") << m_TITestType << std::endl;
    ctrl().debugStream("TISMS370Lot.Typ.TIGlobalTypes:     ") << m_TISMS370Lot << std::endl;
    ctrl().debugStream("m_TWCurrentSMS370Lot:              ") << m_TWCurrentSMS370Lot << std::endl;
    ctrl().debugStream("TWPROGNAME.Typ.TIGlobalTypes:      ") << m_TWProg << std::endl;
#endif

    return true;
}

bool CFaTIHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: subLotStart", true);
    return true;
}

bool CFaTIHooks::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: mapStart", true);
    m_firstIndex = true;
// if twac & have wafer id, mapID = waferid

    strcpy(WaferID, mapID.c_str());
    ConvertWaferID(WaferID, ESDAWaferID);

// Set the TIWaferID
    char tmpstr[50];
    strcpy(tmpstr, "'");
    strcat(tmpstr, ESDAWaferID);
    strcat(tmpstr, "'");
    if (ctrl().setEvxaExpression("TIWaferID.Typ.TIGlobalTypes", tmpstr) != EVXA::OK)
        LogMsg("FAILed to set TIWaferID");

    TestWareNewSegment();
    return true;
}

bool CFaTIHooks::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: mapEnd", true);
    TestWareEndSegment("", "");
    m_firstIndex = true;
    return true;
}

bool CFaTIHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: subLotEnd", true);
    return true;
}

bool CFaTIHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: lotEnd", true);
    ctrl().debugStream("UserHooks: lotEnd2", true);
    return true;
}


bool CFaTIHooks::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: deviceStart: ") << site << std::endl;
    if (!m_profileData.active()) return true;
    if (isRetest) m_profileData.retest().setEventTime(startTime, site);
    else           m_profileData.test().setEventTime(startTime, site);

    if (m_firstIndex) {
        return true;
    }

    m_profileData.index().inc(true, runTime, site);

    return true;
}

bool CFaTIHooks::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: deviceEnd: ") << currentBinInfo.siteNumber << std::endl;
    if (m_profileData.active()) {
        double l_curTT = tvToDouble(runTime);
        if (l_curTT > m_groupTestTime) m_groupTestTime = l_curTT;
        bool l_goodDut = (TEST_PASS == currentBinInfo.status);
        long l_site = currentBinInfo.siteNumber;

        if (currentBinInfo.retest) m_profileData.retest().inc(l_goodDut, l_curTT, l_site);
        else m_profileData.test().inc(l_goodDut, l_curTT, l_site);

        char l_endUnit[4096];

        char l_dataBin[128];
        sprintf(l_dataBin, "%ld", currentBinInfo.softBin);

        sprintf(l_endUnit, "UTT#=%5ld Site=%2ld Bin= BIN%02ld DataBin= %20.20s Type= %10.10s Avg BIN%02ld TT= %#4.1f IT= %#4.1fs Avg IT= %#4.1f.",
                deviceNumber, (l_site+1), currentBinInfo.hardBin, l_dataBin, m_TITestType.c_str(), (long) currentBinInfo.hardBin,
                l_curTT, m_profileData.index().lastTime(0.0, l_site), m_profileData.index().avgTime(0.0, l_site));

#ifdef USE_EOUS_PER_SITE
        m_eous_PerSite[l_site+1] = std::string(l_endUnit);
#else
        m_eouPerSite.push(l_endUnit);
#endif

        ctrl().debugStream(l_endUnit, true);
        // ctrl().debugStream("EndDevice, missing Testware comms", true);
    }

// create Testware Bin string per device
    std::string twbinstr("");
    TestWareBinDeviceString(twbinstr, deviceNumber, currentBinInfo);
    m_twBinData.push(twbinstr.c_str());

    std::string twunitStr("");
    MakeTWEndOfUnitData(twunitStr, deviceNumber, currentBinInfo);
    m_twBinPerSite.push(twunitStr.c_str());

    SendTWPDLUnitData((currentBinInfo.siteNumber+1), deviceNumber);

// Check if site needs to be marked for retest
    CheckAndMarkForRetest(deviceNumber, currentBinInfo);    

    return true;
}

bool CFaTIHooks::onLogCommunications(long cmdType, long errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    if (HandlerCommLogEnable) {
        char MsgBuf[ERROR_BUF_SIZE] = {'\0'};
	std::string dtStr("");
	std::string toFromStr("");
	bool isDataIn = true;
	if (curi::plugins::types::COMM_READ_COMMAND == cmdType) {
	    toFromStr = "Handler to Tester";
	    isDataIn = false;
	}
	else if (curi::plugins::types::COMM_WRITE_COMMAND == cmdType) {
	    //m_profileData.comms().inc(!errorCode, runTime);
	    toFromStr = "Tester to Handler";
	    if (_STRNICMP_("BA", logData[2].c_str()) == 0) m_profileData.comms().inc(!errorCode, runTime);
	}
	else if (curi::plugins::types::COMM_QUERY_COMMAND == cmdType) {
	    if (logData[3].length()) {
	        // This may not be needed, trying to ttrack down errant times
//	        if ((_STRNICMP_("CE", logData[2].c_str()) == 0) || (_STRNICMP_("BA", logData[2].c_str()) == 0)) m_profileData.comms().inc(!errorCode, runTime);
// per doc in IC, turns out to be jsut binning, so...
	        //if ((_STRNICMP_("CE", logData[2].c_str()) == 0) || (_STRNICMP_("TE(", logData[2].c_str()) == 0)) m_profileData.comms().inc(!errorCode, runTime);
		if (_STRNICMP_("TE(", logData[2].c_str()) == 0) m_profileData.comms().inc(!errorCode, runTime);

            }
            if (logData[2].compare("CE") == 0) {
	        //fprintf(stderr, "Received a CE\n");
	        m_lastCEresponse = logData[3];
		if (m_lastCEresponse.length() > 0) {
		//fprintf(stderr, "Parts Ready from CE\n");
#if 0
		    _TIMEVAL_ endCommsTime;
		    endCommsTime.tv_sec = markTime.tv_sec + runTime.tv_sec;
		    endCommsTime.tv_usec = markTime.tv_usec + runTime.tv_usec;
		    long overflow = (long)(endCommsTime.tv_usec/1000000);
		    if (overflow) {
		        endCommsTime.tv_sec += overflow;
		        endCommsTime.tv_usec %= 1000000;
		    }
		    m_profileData.dlTimer().seed(endCommsTime);  // take the exact time the comms ended
		    m_started_DL_timer = true;
#endif
		    m_units_ready = true;
		}
	    }
	    toFromStr = "Tester to Handler";
	}
	// Query does not fall into the TI logging method, need to review furhter.

	if (toFromStr.length()) {
            sprintf(MsgBuf," %28s %4s %20s : %s", DateTimeString(markTime, dtStr).c_str(), STR_REV_NUM, 
                toFromStr.c_str(), (isDataIn ? logData[2].c_str() : logData[3].c_str()));

            char outfilestr[MAX_PATH+1];
            BuildFileNameString(outfilestr, HandlerCommLogFile, TesterName.c_str(), Head);
            WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
	    // As stated above, need to review query again
	    if (curi::plugins::types::COMM_QUERY_COMMAND == cmdType) {
                sprintf(MsgBuf," %28s %4s %20s : %s", DateTimeString(markTime, dtStr).c_str(), STR_REV_NUM, 
                "Handler to Tester", logData[3].c_str());
                WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
	    }
	}
    }
    return true;
}

void CFaTIHooks::TestWareBinDeviceString(std::string &twStr, const long &deviceNumber, const binInfo &currentBinInfo)
{
// int currentinsert = current_insertion;
    int swbin = currentBinInfo.softBin;
    int hwbin = currentBinInfo.hardBin;
// int serial = currentBinInfo.serial;
    int serial = deviceNumber;
// int pass = (TEST_PASS == currentBinInfo.status) ? 1 : 0;
    int site_num = currentBinInfo.siteNumber + 1;
    int bin = (hwbin <= MaxBin) ? hwbin : ExceedBin;

// Now create testware string
    char twbinstring[LARGE_SITE_COUNT*60]="";
// if (TestWareCheck())
    {
        if (!m_twHeaderDone) { 
            MakeTWEndOfUnitHeader(twbinstring, site_num, serial);  // First unit - put in header data
            sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin);
            m_twHeaderDone = TRUE;

        }
        else {
            SerializeTWEndOfUnitHeader(twbinstring, site_num, serial); // Other units - add serialization
            sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin);
        }
        if (IsStripHandler) {
            AddStripGTRData(StripID, site_num, serial, bin);
        }
        twStr = twbinstring;
    }

}

void CFaTIHooks::CheckAndMarkForRetest(const long &serialNumber, binInfo &currentBinInfo)
{
// char handlerstring[DFLT_BUF_SIZE] = {'\0'};
    int currinsert = current_insertion;
    int swbin = currentBinInfo.softBin;
    int hwbin = currentBinInfo.hardBin;
//  int serial = serialNumber;
    int pass = (TEST_PASS == currentBinInfo.status) ? 1 : 0;
    int site_num = currentBinInfo.siteNumber + 1;
    int bin = DumpBin;
    bool allsitesOK = TRUE;
    bool anysiteOK = FALSE;
    bool l_doRetest = false;
// jimp TesterProfile(HANDLER_COMM_BEGIN, "BINning units", array_size, pass);
    if (full_sites[site_num]) {    // this site had a part that was not tested in a previous insertion, bin it - dump if untested
        // jimp if (site_num > array_size || !site[site_num]) // NOTE short circuit eval prevents bounds error
        if (0) {
            bin = DumpBin; //!!! note: this will need to be a new SPC rule failure when that has been defined
            if (!tested_sites[site_num]) {
                // jimp LogMsg("WARNING: DumpBin (rescreen) untested part in site %d of %d sites enabled", site_num, array_size-1);
            }
            else {
                // jimp LogMsg("WARNING: DumpBin (rescreen) previously tested part in site %d...HOW?", site_num);
            }
        }
        else if (site_num > NumLoadedSites) {
            bin = DumpBin;
            LogMsg("WARNING: Attempt to test a site (%d) that is > than test program MAXSITE (%d)", site_num, NumLoadedSites);
        }
        else if (!selected_sites[site_num]) {
            bin = DumpBin;
            LogError("DumpBin - Handler selected site %d but site was not selected for test", site_num);
        }
        else {
            bin = (hwbin <= MaxBin) ? hwbin : ExceedBin;
            tested_sites[site_num] = 1;
        }
        if (CheckForReprobe(swbin, bin, pass, site_num, currinsert)) {
            reinsert_sites[site_num] = 1;
            allsitesOK = FALSE;
            l_doRetest = true;  
            if (!HandlerReprobe(site_num)) {
                reinsert_sites[site_num] = 0; 
                if (HandlerReprobeCapability()) {
                    LogMsg("HandlerReprobe FAILED for site %d", site_num);
                }
            }
        }
        else {
            reinsert_sites[site_num] = 0;                         // Initialize reinsert for this unit
            // HandlerBinStringCat(handlerstring, site_num, bin, serial);
            anysiteOK = TRUE;
        }
    }

    if (!HandlerReprobeCapability() && !allsitesOK) {                  // If no reprobe capability and any site
        // needs reprobe, then they are all going
        for (site_num=1; site_num <= max_handler_site; site_num++) {     // to have to be set for reprobe in enVision
            // and no BIN message will be sent
            reinsert_sites[site_num] = 1;
            l_doRetest = true;
            SaveReprobeBin[site_num] = -6;
            anysiteOK = FALSE;
        }
    }
#if defined(NEVER)       
    else if (anysiteOK) {                                              // Send the BIN message if there is one
        if (!HandlerBin(handlerstring)) {
            LogMsg("WARNING: Communications error while binning.");
            BinningIncomplete = TRUE;
        }
    }
#endif

// jimp TesterProfile(HANDLER_COMM_END, "BIN msg send", array_size, pass);
// First insertion or reinsert
// jimp TesterProfile(((currinsert==1) ? HANDLER_INDEX_BEGIN : HANDLER_REINSERT_BEGIN), "BINning units", array_size, pass);


#if defined(NEVER)  
    if (anysiteOK && !m_manualStart) {       // Check validity of BIN string sent. If handler complains, must retest but not reinsert.
        if (!HandlerVerify(handlerstring, POSTCMDWAIT)) {
            for (site_num=1; site_num <= max_handler_site; site_num++) {     // Set all units for reprobe in enVision
                reinsert_sites[site_num] = 1;
                SaveReprobeBin[site_num] = -5;
                allsitesOK = FALSE;
                anysiteOK = FALSE;
            }
        }
    }
#endif
    if (l_doRetest) currentBinInfo.status = TEST_REINSERT_NOBIN;
}


bool CFaTIHooks::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
//	ctrl().debugStream("UserHooks: modifySitesReady", true);
// After "TS", before EVXA::start()
    m_profileData.overheadTimer().reStart();
    m_started_oh_timer = true;

    ctrl().invoke("clear poll", "Handler Timeout");
    /*if (m_started_DL_timer) {
        m_profileData.dlTimer().mark();
    //std::cerr << "Triggered DL Timer: " << m_profileData.dlTimer().getTimeStr(false);
    //std::cerr << " | " << m_profileData.dlTimer().getTimeStr(true) << std::endl;
        m_profileData.datalog().inc(false, m_profileData.dlTimer().getRunTime());
    }*/

    if (ctrl().setEvxaExpression("BinMsgDone.Typ.TIGlobalTypes", "FALSE") != EVXA::OK) { // Clear BinMsgDone so EVXA
        LogMsg("FAILED to set BinMsgDone");                                                      // EOT will wait until TW BINning is complete
    }
    m_binMsgDone = false;
    
    int rsize = siteReadyList.size();
    m_maxSiteTested = siteReadyList[rsize-1]+1;

    NumSitesTested = 0;
    for (int ii=0; ii<NumLoadedSites; ii++) {
        full_sites[ii] = 0;
        reinsert_sites[ii] = 0;
        tested_sites[ii] = 0;
        selected_sites[ii] = 0;
    }

    for (int jj=0; jj<rsize; jj++) {
        full_sites[siteReadyList[jj]+1] = 1;
    }
    for (int ii=1; ii<NumLoadedSites; ii++) {
        if (full_sites[ii] && loaded_sites[ii]) {
            selected_sites[ii] = 1;
	    NumSitesTested++;
        }
    }
    
    if (ctrl().isMappingEquipment()) SetProgramXYVariables(selected_sites, xcoords, ycoords);

    return true;
}

bool CFaTIHooks::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
    ctrl().debugStream("UserHooks: syncGroupStart", true);
    m_overrideStatus = false;
    m_needOverrideFlag = true;
    m_eou = false;
    m_twHeaderDone = false;  // reset Header flag for DeviceEnd;
    if (m_profileData.active()) {
        //m_firstIndex = false;
	m_profileData.index().triggerStepGroup();
	m_profileData.retestIndex().triggerStepGroup();
        if (0 == m_groupStartCount) { // first, so set the avgSites directly.
            m_avgSites = (float) syncSites.size();
            m_groupStartCount = 1;
        }
        else {
            m_groupStartCount++;
            m_avgSites += ((float)syncSites.size() - m_avgSites)/m_groupStartCount;
        }
    }

    std::string l_cID = ctrl().get("Current Equipment:Chuck ID");
    if (l_cID.length() > 0) {
        ctrl().invoke("Current Equipment:RS232:Query", l_cID);
        size_t cLen = ctrl().get("Current Equipment:RS232:Query").length();
        if ((cLen > 0) && (_STRNICMP_("FAIL", ctrl().get("Current Equipment:RS232:Query").c_str()) != 0)) {
            char buf[cLen+2];
            strcpy(buf, ctrl().get("Current Equipment:RS232:Query").c_str());
            BuildChuckIDList(HandlerType, buf);
        }
    }
    
    if (HandlerTimeoutEvent)
    {    // we have recovered from a handler timeout
        ClearStopReasons();
        HandlerTimeoutEvent = FALSE;
        TesterProfile(HANDLER_RESTART, m_lastCEresponse + " RestartQuerySites", 0, 0);
        TesterProfile(TESTING_BEGIN, "Start after HandlerRestart", 0, 0);
        ctrl().invoke("start poll", "HeartBeat");
    }
    else if (DataProcessingEvent)
    {                                           // we have started after a stop for Data Processing
        ClearStopReasons();
        TesterProfile(TESTING_BEGIN, "Start after Data Processing", 0, 0);
        ctrl().invoke("start poll", "HeartBeat");
    }
    else if (ProductionMenuEvent)
    {                                           // we have started after a stop for ProductionMenu
        ClearStopReasons();
        TesterProfile(TESTING_BEGIN, "Start after OperatorMenu", 0, 0);
        ctrl().invoke("start poll", "HeartBeat");
    }
    else if (ProgramLoadComplete)              // we have started after initial Program Load
    {
        ClearStopReasons();
        TesterProfile(TESTING_BEGIN, "Start after ProgramLoad", 0, 0);
        ctrl().invoke("start poll", "HeartBeat");
    }
    else                                      // If no TESTING_BEGIN for other reasons, check to see if heartbeat needed
    {
      if (!m_userReset)
        TestingHeartBeat();                  // Check and log TESTING_END/TESTING_BEGIN heartbeat if needed
    }

    TWStepNum++;

    m_userReset = FALSE;    

    if (m_started_oh_timer) {
       m_profileData.overheadTimer().mark();
       //std::cerr << "Triggered DL Timer: " << m_profileData.dlTimer().getTimeStr(false);
       //std::cerr << " | " << m_profileData.dlTimer().getTimeStr(true) << std::endl;
       m_profileData.overhead().inc(false, m_profileData.overheadTimer().getRunTime());
       m_started_oh_timer = false;
    }	  

    return true;
}

bool CFaTIHooks::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
    ctrl().invoke("Test Start", "Disable");
    ctrl().debugStream("UserHooks: syncGroupEnd", true);
    m_eou = true;
    if (m_profileData.active()) {
        m_firstIndex = false;
	m_profileData.test().triggerStepGroup();
	m_profileData.retest().triggerStepGroup();
    }
    HandlerTimeoutEvent = FALSE;
    ctrl().invoke("start poll", "Handler Timeout");
    

// Send tw bin info
    if (m_twHeaderDone) {
	m_thread.start();
	// DoTestwareBinning();
        TestWareDMessageState = TRUE;
    }
    
    // after "TE" binning sent.
    if (ctrl().setEvxaExpression("BinMsgDone.Typ.TIGlobalTypes", "TRUE") != EVXA::OK) { // Set TRUE for EVXA EOT wait
        LogMsg("FAILED to set BinMsgDone");
    }
    m_binMsgDone = true;
    m_needGroupIdx = true;
    m_started_DL_timer = false;
    m_units_ready = false;
    
    // ctrl().invoke("Test Start", "Enable");
    
    m_profileData.stoppedTimer().reStart();
    m_started_stopped_timer = true;

    return true;
}

void CFaTIHooks::DoTestwareBinning()
{
// Send Testware the bin data
    if (m_twHeaderDone) {
        std::string lData(""), lDataReply("");
        while (m_twBinData.pop(lData, 1)) {
            // fprintf(stderr, "DoTestwareBinning ldata: %s\n", lData.c_str());
            lDataReply += lData;	    
        }
	PutTWData(lDataReply.c_str());

	while (!stopRequested() && m_twBinPerSite.pop(lData, 1)) {
            // fprintf(stderr, "DoTestwareBinning ldata: %s\n", lData.c_str());
	    // Start the DL timer if units are ready and there's testware data to send
            if (m_units_ready){	        
		//std::cerr << "Started DL Timer: " << std::endl;
	        m_profileData.dlTimer().reStart();
		m_started_DL_timer = true;
	    }	
            	    
            PutTWData(lData.c_str());
	    // Stop the DL Timer once done
	    if (m_started_DL_timer) {
	        m_profileData.dlTimer().mark();
	        //std::cerr << "Triggered DL Timer: " << m_profileData.dlTimer().getTimeStr(false);
                //std::cerr << " | " << m_profileData.dlTimer().getTimeStr(true) << std::endl;
	        m_profileData.datalog().inc(false, m_profileData.dlTimer().getRunTime());
	        m_started_DL_timer = false;
	    }     

        }        
    }
}

bool CFaTIHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
    ctrl().debugStream("UserHooks: onAlarm", true);

    if (alarmStr.compare("ZSETUP") == 0) {
std::cout << "Processing ZSetup" << std::endl;
        TWACZSetup();
        alarmReply = "clear";
    }
    else if (alarmStr.compare("ZTEST") == 0) {
std::cout << "Processing ZTEST" << std::endl;
        TWACZTest("ZHEIGHT=-200"); // Hard codind to debug ztest logic
        // TWACZTest(alarmStr.substr(alarmStr.find_first_of(" ") + 1));
        alarmReply = "clear";
    }
    else if (alarmStr.compare("ZPINS") == 0) {
std::cout << "Processing ZPINS" << std::endl;
        TWACZPins();
        alarmReply = "clear";
    }
    else if (alarmStr.compare("ZDONE") == 0) {
std::cout << "Processing ZDONE" << std::endl;
        TWACZDone(alarmStr.substr(alarmStr.find_first_of(" ") + 1));
        alarmReply = "clear";
    }

    return true;
}

bool CFaTIHooks::clearAlarm(const std::string& alarmReference)
{
    ctrl().debugStream("UserHooks: clearAlarm", true);
    return true;
}

bool CFaTIHooks::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
    ctrl().debugStream("UserHooks: datalogUpdate", true);
    return true;
}

bool CFaTIHooks::onRobotCondition(const std::string& condition)
{
    ctrl().debugStream("UserHooks: onRobotCondition", true);
    return true;
}

bool CFaTIHooks::
stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, long stateMajorKey,long stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
//	ctrl().debugStream("UserHooks: stateChange", true);
    switch (stateMajorKey) {
    case EVX_PROGRAM_CHANGE:
        {
            // Create a TestHeadConn here since we will now have a valid ProgramControl.
            if (NULL == TestHeadConn) {
                TestHeadConn = ctrl().programCtrl().getTestheadConnection();
		Head = TestHeadConn->getHead();
            }

            switch (stateMinorKey) {
            case EVX_PROGRAM_LOADED:
                handleProgramLoaded();
                break;
            case  EVX_PROGRAM_BEGIN_CALIBRATION:
                handleBeforeCalibration();
                break;
            case EVX_PROGRAM_CALIBRATING_DONE:
                handleAfterCalibration();
                break;
            case EVX_PROGRAM_ROBOT_CHANGE:
                handleRobotChange();
                break;
            case EVX_PROGRAM_RESET:
                handleProgramReset(stateInfo);
                break;
            default:
                break;
            }
        }
    default:
        break;
    }

    return true;
}

bool CFaTIHooks::onPoll(const std::string& pollReference, const std::string& pollStr, long pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    bool rearmPoll = false;
    ctrl().debugStream("UserHooks: onPoll", true);


   // Check is the polling timer that popped is the HANDLER_POLL timer
    if (pollID == HANDLER_POLL)
    { 
        HandlerTimeoutEvent = TRUE;
        //SetPollingTimer(SlowPollingInterval_ms); // don't eat up CPU waiting for parts
        if (DataProcessingEvent)
        {                                           // we have started after a stop for DataProcessing
          ClearStopReasons();
          TesterProfile(TESTING_BEGIN, "Start for timeout Data Processing", 0, 0);
	  m_firstIndex = false; // Somewhere in here this is needed, not sure of exact location, but I think the TESTING_BEGIN will clear the index and set thsi to true when it really needs to be false so we capture the index time for the first part after restart
	  
        }
        else if (ProductionMenuEvent)
        {                                           // we have started after a stop for ProductionMenu
          ClearStopReasons();
          TesterProfile(TESTING_BEGIN, "Start for timeout OperatorMenu", 0, 0);
        }
        else if (ProgramLoadComplete)              // we have started after initial Program Load
        {
          ClearStopReasons();
          TesterProfile(TESTING_BEGIN, "Start for timeout ProgramLoad", 0, 0);
        }
        //ctrl().invoke("clear poll", "HeartBeat");
        TesterProfile(TESTING_END, "Stop for HandlerTimeout", 0, 0);
        TesterProfile(HANDLER_TIMEOUT, "Handler Timeout", 0, 0);
    }
    else if (pollID == HEARTBEAT_POLL)
    { 
      m_time_for_heartbeat = TRUE;
      rearmPoll = true;
    }

    return rearmPoll;
#if 0
    if (pollID == TimerIdPoll) {
        if (IgnoreAllTests) {
            return result;
        }
        // check for connection
        if (!LinkEstablished) {
            LogMsg("Bad handler link, trying to reestablish. pollID %d", pollID);
            if (CheckHandlerLink()) {    // stop the poll timer to do other checks. It restarts below.
                LogMsg("Handler link OK, set polling off.");
                SetPollingTimer(0);
            }
            else {
                LogMsg("ExtIntfTimeExpire CheckHandlerLink FAIL. Polling set to %d", CHECKLINK_DELAY);
                SetPollingTimer(CHECKLINK_DELAY); // keep trying with long time between tries
                return result;
            }
        }

        // there was an error during the binning process; attempt to complete it now
        if (BinningIncomplete) {
            LogMsg("Timer %d expired with Binning Incomplete. Polling set to OFF", pollID);
            BinningIncomplete = FALSE;   //  Force it back on
            SetPollingTimer(0);
        }

        // if there is a handler timeout and we haven't already logged it then do so
        if (!HandlerTimeoutEvent && (HandlerTimeout_ms > 0) && HandlerTimer.done()) {
            HandlerTimeoutEvent = TRUE;
            SetPollingTimer(SlowPollingInterval_ms); // don't eat up CPU waiting for parts
            if (DataProcessingEvent) {                                           // we have started after a stop for DataProcessing
                ClearStopReasons();
                TesterProfile(TESTING_BEGIN, "Start for timeout Data Processing", 0, 0);
            }
            else if (ProductionMenuEvent) {                                           // we have started after a stop for ProductionMenu
                ClearStopReasons();
                TesterProfile(TESTING_BEGIN, "Start for timeout OperatorMenu", 0, 0);
            }
            else if (ProgramLoadComplete) {              // we have started after initial Program Load
                ClearStopReasons();
                TesterProfile(TESTING_BEGIN, "Start for timeout ProgramLoad", 0, 0);
            }
            TesterProfile(TESTING_END, "Stop for HandlerTimeout", 0, 0);
            TesterProfile(HANDLER_TIMEOUT, "Handler Timeout", 0, 0);
        }

        // if we get here, start polling at normal intervals if polling not already started
        PollSites();

    }
    else if (pollID == TimerIdTestStart) {
        LogMsg("Test did not start within timeout. Trying again...");
        TIStartTest();
    }
// Any other timer should not be in use
    else {
        LogMsg("WRONG timer, value %d", pollID);
    }
    return result;

#endif
}

bool CFaTIHooks::onCommand(const std::string& command, const std::string& param1, unsigned long param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    bool ok = true;
    bool isProcessed = false;


    if (_STRNICMP_("@CHL", command.c_str()) == 0) { // Need to see when this is called, we cannot have a handler link without a lot start, so the conditions should be handled in lotStart()
        m_firstIndex = true;
        if (ctrl().get("Current Equipment").length() > 0) m_manualStart = false;
        // agilliga Why with TSK? else m_manualStart = true;
        else m_manualStart = false;
        if (!TestProgramLoaded) {
            SetUpHandler();
        }   // No CAL was done, so handler did not get set up
        boolean twmsg = FALSE;
        while (!TestWareCheck(TRUE)) {
            if (!twmsg) {
                LogTestWareError("TestWare Initialization FAILED", "", 0);
            }
            NotifyUser("TestWare not ready. Be sure Tdcode is running");
            twmsg = TRUE;
            ms_sleep(DFLT_SER_MSG_TOTAL_TIMEOUT);
        }
        if (twmsg) {
            LogTestWareError("TestWare Initialization COMPLETE", "", 0);
        }
        InitTestWareVariables();                 // Initialize TestWare variables
        InitSiteVariables();                     // Initialize multisite control variables
        GetReprobeInhibitList();
        if (CheckHandlerLink()) {
            LogMsg("Test for initial handler link PASSED.");
            m_oeeData.clear();                // Make sure OEE message string is blank to start
            TesterProfileClearAll();
            m_profileData.active(true);
            ctrl().set(param1, "HANDLERREADY");
        }
        else {
            LogMsg("Test for initial handler link FAILED.");
            ctrl().set(param1, "HANDLERNOTREADY");
        }
    }
    else if (_STRNICMP_("@DETW", command.c_str()) == 0) {
        //ctrl().invoke("Test Start", "Enable");
        // This command was to prevent a race condition with EIM's
        // EIM's are gone now.
    }
    else if (_STRNICMP_("@ENDBINNING", command.c_str()) == 0) {
        ctrl().set(param1, (m_binMsgDone ? "true" : "false"));
    }
    else if (_STRNICMP_("@ENDLOT", command.c_str()) == 0) {
        // Review how the end lot should happen
        // ctrl().invoke("End Lot"); // End now, send untested parts to the error bin
        // ctrl().invoke("End Lot", "wait_end_DUT_test"); // End at the end of test, waits in this loop, not so good.
        ctrl().invoke("Next Condition", "End Lot"); // End at the end of test, returns directly
    }
    else if (_STRNICMP_("@EOU", command.c_str()) == 0) {
        if (m_manualStart) ctrl().set(param1, "MANUAL START TEST");
        else if (m_eou) {
            // Not to self, Should look into char stack instead...
#ifdef USE_EOUS_PER_SITE
            // If we populate the EOU string with > 1024 chars, LoadFusion segv's due to outbuf size
            // instead of increasing the size, we are adding another command, EOUS for per-site query
            // This means we will not overflow the outbuf. Network overhead should not have an adverse effect
            ctrl().set(param1, "EOU PER SITE");
#else
            std::string lData(""), lDataReply("");
            while (m_eouPerSite.pop(lData, 1)) {
                if (lDataReply.length() > 0) lDataReply += "\n";
                lDataReply += lData;
            }
	   //fprintf(stderr, "JIM - IDataReply size = %d\n", lDataReply.size());
            ctrl().set(param1, lDataReply);
#endif
        }
        else {
            ctrl().set(param1, "EOU NOT READY");
        }
    }
#ifdef USE_EOUS_PER_SITE
    // EOUS is sent if EOU replies with EOU PER SITE, not performing manual/not ready checks
    // as EOU has already performed these.
    else if (_STRNICMP_("@EOUS", command.c_str()) == 0) {
        int whichSite = 0;
        bool perSiteSent = false;
        if (1 == sscanf(command.substr(5).c_str(), "%d", &whichSite)) {
            std::map<int, std::string>::iterator findEou =  m_eous_PerSite.find(whichSite);
            if (m_eous_PerSite.end() != findEou) {
                ctrl().set(param1, findEou->second);
                findEou->second = ""; // Clear it for next round.
                perSiteSent = true;
            }
        }
        if (!perSiteSent) ctrl().set(param1, "");
    }
#endif
     else if (_STRNICMP_("@ETW", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Disable faproc (EIM) from processing Test Start/End", true);
        // jimp ctrl().invoke("suspend");
    }
    else if (_STRNICMP_("@FP", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Force handler polling to start again", true);
    }
    else if (_STRNICMP_("@HANDLERAUTOZ", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Run the auto Z test, different from ZTST", true);
        TWACZTest("ZHEIGHT=-200");
    }
    else if (_STRNICMP_("@HCL", command.c_str()) == 0) {
        m_firstIndex = true;
	HandlerCommLogEnable = true;
        ctrl().debugStream("Enable faproc (EIM) to process Test Start/End", true);
    }
    else if (_STRNICMP_("@HT", command.c_str()) == 0) {
        m_firstIndex = true;
        HandlerTimeoutEvent = TRUE;
        ctrl().debugStream("Force Handler Timeout", true);
    }
    else if (_STRNICMP_("@NEWLOT", command.c_str()) == 0) {
        ctrl().debugStream("Handled in LotStart", true);
    }
    else if (_STRNICMP_("@OEE", command.c_str()) == 0) {
        std::string lData(""), lDataReply("");
        while (m_oeeData.pop(lData, 1)) {
            if (lData.length() > 0) lData += "\n";
            lDataReply += lData;
        }
        ctrl().set(param1, lDataReply);
        isProcessed = true;
    }
    else if (_STRNICMP_("@PL", command.c_str()) == 0) {
        ProgramLoadComplete = TRUE;
    }
    else if (_STRNICMP_("@PR", command.c_str()) == 0) {
        size_t prPos = command.find_first_of(":");
        LogMsg(std::string::npos == prPos ? "" : command.substr(prPos).c_str());
        ctrl().debugStream("Print message", true);
    }
    else if (_STRNICMP_("@RPH", command.c_str()) == 0) {
        ctrl().debugStream("Set Reprobe Inhibit list", true);
    }
    else if (_STRNICMP_("@SLI", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Start after data processing", true);
        HandlerTimeoutEvent = FALSE;
        TesterProfile(TESTING_BEGIN, "Start after segment", 0, 0);
        ClearStopReasons();
        ctrl().invoke("Test Start", "Enable");
    }
    else if (_STRNICMP_("@SPC", command.c_str()) == 0) {
        ctrl().debugStream("Start after HandlerSPC fail", true);
        HandlerTimeoutEvent = TRUE;
        ctrl().invoke("Test Start", "Enable");
        ctrl().invoke("start poll", "Handler Timeout");
    }
    else if (_STRNICMP_("@SPD", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Stop for data processing", true);
        if (HandlerTimeoutEvent)
        {  // we have interrupted a HandlerTimeout event with a Data Processing event
          TesterProfile(HANDLER_RESTART, "Restart for Data during Timeout", 0, 0);
          TesterProfile(TESTING_BEGIN, "Start code for following stop code", 0, 0);
        }
        else if (DataProcessingEvent)
        {
          UnitWaitAfterMenu = FALSE;
          TesterProfile(TESTING_BEGIN, "Start waiting for DataProcessing start", 0, 0);
        }
        ctrl().invoke("Test Start", "Disable");
        if (HandlerTimeoutEvent)
        {
          HandlerTimeoutEvent = FALSE;
          ctrl().invoke("start poll", "Handler Timeout");
        }
        else
        {  // we have interrupted polling for some data processing event
          DataProcessingEvent = TRUE;
        }
    }
    else if (_STRNICMP_("@SPOEE", command.c_str()) == 0) {
        ctrl().debugStream("Request for OEE stop", true);
        ctrl().invoke("clear poll", "Handler Timeout");
        ctrl().invoke("Test Start", "Disable");
    }
    else if (_STRNICMP_("@SP", command.c_str()) == 0) {
        if (HandlerTimeoutEvent)
        {  // we have interrupted a HandlerTimeout event with OperatorMenu
          HandlerTimeoutEvent = FALSE;
          TesterProfile(HANDLER_RESTART, "Restart for Menu during Timeout", 0, 0);
          TesterProfile(TESTING_BEGIN, "Start code for following stop code", 0, 0);
        }
        else if (UnitWaitAfterMenu)
        { // we have interrupted a WaitForUnits after previous menu
          UnitWaitAfterMenu = FALSE;
          TesterProfile(TESTING_BEGIN, "Start code for 2nd ProdMenu", 0, 0);
        }
        else if (DataProcessingEvent)
        { // we have interrupted interrupted immediately after data processing
          DataProcessingEvent = FALSE;
          TesterProfile(TESTING_BEGIN, "Start code for post-DataProcessing", 0, 0);
        }
        HandlerTimeoutEvent = FALSE;
        ClearStopReasons();
        ctrl().invoke("Test Start", "Disable");
        //ctrl().invoke("start poll", "Handler Timeout");
     }
    else if (_STRNICMP_("@STD", command.c_str()) == 0) {
        ctrl().debugStream("Start afer a data processing event", true);
        ctrl().invoke("start poll", "Handler Timeout");
        ctrl().invoke("Test Start", "Enable");
    }
    else if (_STRNICMP_("@STOEE", command.c_str()) == 0) {
        ctrl().debugStream("Start after OEE stop", true);
        ctrl().invoke("start poll", "Handler Timeout");
        ctrl().invoke("Test Start", "Enable");
    }
    else if (_STRNICMP_("@ST", command.c_str()) == 0) {
        m_firstIndex = true;
        fprintf(stderr, "@ST: Equiment=%s\n", ctrl().get("Current Equipment").c_str());
        m_handlerID = GetTestProgramExpression(&ctrl().programCtrl(), "TIHandlerID.Typ.TIGlobalTypes", EVX_SHOW_VALUE);
        m_handlerSwRev = GetTestProgramExpression(&ctrl().programCtrl(), "TIHandlerSWRev.Typ.TIGlobalTypes", EVX_SHOW_VALUE);
        HandlerTimeoutEvent = FALSE;
        UnitWaitAfterMenu = TRUE;
        ctrl().invoke("start");
	ctrl().invoke("start poll", "Handler Timeout");
    }
    else if (_STRNICMP_("@SVCE", command.c_str()) == 0) {
        ctrl().debugStream("SVC mode is on, maxsite = 1", true);
        SVCMODE = TRUE;
    }
    else if (_STRNICMP_("@SVC mode is off", command.c_str()) == 0) {
        ctrl().debugStream("", true);
        SVCMODE = FALSE;
    }
    else if (_STRNICMP_("@TE", command.c_str()) == 0) {
        m_firstIndex = true;
        ctrl().debugStream("Test End, can use other functions for this.", true);
        char stopstr[50];
        if      (ProductionMenuEvent) strcpy(stopstr, "Stop for ProductionMenu");
        else if (DataProcessingEvent) strcpy(stopstr, "Stop for Event Processing");
        else strcpy(stopstr, "ERR : Stop for Unknown Reason");
        if (!UnitWaitAfterMenu)
        {
           ctrl().invoke("clear poll", "HeartBeat");
           TesterProfile(TESTING_END, stopstr, 0, 0);
        }

    }
    else if (_STRNICMP_("@TL", command.c_str()) == 0) {
        ctrl().debugStream("Test Link", true);
    }
    else if (_STRNICMP_("@TWES", command.c_str()) == 0) {
        ctrl().debugStream("Testware End Segment", true);
        std::string eStr("");
        if (command.length() > 5) eStr = command.substr(6, std::string::npos);
        if (TestWareCheck()) {
          TestWareEndSegment(eStr.c_str(), "");
        }
    }
    else if (_STRNICMP_("@TWNS", command.c_str()) == 0) {
        if (IsStripHandler) {
            HandlerNewLot();
        }
        if (TestWareCheck()) {
            TestWareNewSegment();
        }
    }
    else if (_STRNICMP_("@TWPI", command.c_str()) == 0) {
        ctrl().debugStream("Send an immediate P message", true);
    }
    else if (_STRNICMP_("@TWP", command.c_str()) == 0) {
        ctrl().debugStream("New TestWare P message", true);
    }
    else if (_STRNICMP_("@ZTST", command.c_str()) == 0) {
        TWACZTest("ZHEIGHT=-60");
    }
    else if (_STRNICMP_("@", command.c_str()) == 0) {
        ctrl().debugStream("Unrecognised command", true);
    }
    else {
        size_t l_firstCharPos = 0;
        if ('^' == param1[0]) l_firstCharPos = 1;
        if (!param3) ctrl().invoke("Current Equipment:RS232:Write", param1.substr(l_firstCharPos));
        else {
            ctrl().invoke("Current Equipment:RS232:Query", param1.substr(l_firstCharPos));
            std::string result = ctrl().get("Current Equipment:RS232:Query");
            ctrl().set(param1, result);
        }
    }    

    if (!isProcessed) {
        ctrl().debugStream("UserHooks: onCommand: ") << command;
        ctrl().debugStream(" : ") << param1;
        ctrl().debugStream(" : ") << param2;
        ctrl().debugStream((param3 ? " : TRUE" : " : false"), true);
    }

    return ok;
}


bool CFaTIHooks::onUserError(long errorKey, const std::string& errMsg, long code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    ctrl().debugStream("UserHooks: onUserError ") << errMsg << std::endl;
    for (size_t idx = 0; idx < options.size(); idx++) {
        ctrl().debugStream("                ") << idx << ". " <<options[idx] << std::endl;
    }
    return true;
}

bool CFaTIHooks::onUserErrorResponse(long errorKey, const std::vector<long>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    ctrl().debugStream("UserHooks: onUserErrorResponse ") << vVals[0] << std::endl;
    return true;
}


bool CFaTIHooks::evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg)
{
    ctrl().debugStream("UserHooks: evxioMessage", true);
    return true;
}


void CFaTIHooks::handleProgramLoaded()
{
// Once the program is loaded then we can determine the site resources for the program.
    NumLoadedSites = ctrl().programCtrl().getNumberOfLoadedSites();
    loaded_sites   = ctrl().programCtrl().getLoadedSites();

    if (TIChuckID == NULL) {
        TIChuckID = new char*[NumLoadedSites];
        for (int ii=0; ii<NumLoadedSites; ii++) {
            TIChuckID[ii] = new char[20];
            strcpy(TIChuckID[ii], "");
        }
    }
    if (ZHtArray == NULL) {
        ZHtArray = new char**[ZHTSize];
        for (int ii=0; ii<ZHTSize; ii++) {
            ZHtArray[ii] = new char*[NumLoadedSites];
            for (int jj=0; jj<NumLoadedSites; jj++) {
                ZHtArray[ii][jj] = new char[5];
            }
        }
    }
    if (full_sites == NULL) {
        full_sites = new int[NumLoadedSites];
    }
    if (reinsert_sites == NULL) {
        reinsert_sites = new int[NumLoadedSites];
    }
    if (tested_sites == NULL) {
        tested_sites = new int[NumLoadedSites];
    }
    if (selected_sites == NULL) {
        selected_sites = new int[NumLoadedSites];
    }
    if (xcoords == NULL) {
        xcoords = new int[NumLoadedSites];
    }
    if (ycoords == NULL) {
        ycoords = new int[NumLoadedSites];
    }
    if (xoffset_from_site1 == NULL) {
        xoffset_from_site1 = new float[NumLoadedSites];
    }
    if (yoffset_from_site1 == NULL) {
        yoffset_from_site1 = new float[NumLoadedSites];
    }
    if (TWxoffset_from_site1 == NULL) {
        TWxoffset_from_site1 = new int[NumLoadedSites];
    }
    if (TWyoffset_from_site1 == NULL) {
        TWyoffset_from_site1 = new int[NumLoadedSites];
    }
    if (SaveReprobeBin == NULL) {
        SaveReprobeBin = new int[NumLoadedSites];
    }
}

void CFaTIHooks::handleBeforeCalibration()
{
    char response[HANDLERSTRSIZE];
    char command[HANDLERSTRSIZE];
    LogMsg("handleBeforeCalibration starting wait");
    SetUpHandler();                       
    if (HandlerCommClass == RS232Handler) {
        strcpy(command, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady));
        HandlerQuery(command, response, EMPTY_STR_OK);
        if (isdigit(*response) && (response[0] != '0')) {
            HandlerRetractAllDevices();
            RetractState = TRUE;
        }
        else {
            RetractState = FALSE;
        }
    }
    else {
        RetractState = FALSE; 
    }
    HandlerSetIntocontactor(TRUE, Verify);
    LogMsg("handleBeforeCalibration complete");
}

void CFaTIHooks::handleAfterCalibration()
{
    LogMsg("handleAfterCalibration starting wait");
    HandlerSetIntocontactor(FALSE, Verify);
    if (RetractState) {
        HandlerInsertAllDevices(); 
        RetractState = FALSE;
    }
    LogMsg("handleAfterCalibration complete");
}

void CFaTIHooks::handleRobotChange()
{
    std::string num_sites_str = ctrl().get("Current Equipment:Sites Supported");
    max_handler_site = atoi(num_sites_str.c_str());
    fprintf(stderr, "handleRobotChange max_handler_site=%d\n", max_handler_site);
}

void CFaTIHooks::handleProgramReset(const std::string &stateInfo)
{
    LogMsg("Resetting : %s", stateInfo.c_str());
    if (HandlerCommClass != UNSUPPORTEDHandler) {
        ctrl().invoke("start poll", "Handler Timeout"); // agilliga mdua, VERIFY correct replacement of timer.
       //  BinningTimer.start();              // Ensure no bogus OEE data : Verify what this does, is it a timeout (poll) or collection of time data (onLogCommunications)
       //  ReprobeTimer.start();              // Reset reprobe timer
    }

    m_userReset = true;
    ProgramInitiatedStart = FALSE;
    Error = FALSE;
    switch (HandlerCommClass) {
    case RS232Handler :
        ctrl().invoke("Current Equipment:clearComms");  
        break;
    case TWACHandler :
        // agilliga - do more here: TWACProber->ClrError();  // keep going
        ctrl().invoke("Current Equipment:clearComms");
        break;
    default : break;
    }
}


/*****************************************************************************
* HandlerNewLot 
*
* PARAMETERS
*
*******************************************************************************/
void CFaTIHooks::HandlerNewLot()
{
    HandlerGetSiteOffsets();
    HandlerGetRowsCols();
    HandlerGetMediaOrientation();
    HandlerGetOriginLocation();
    HandlerGetStripID(StripID);
    char  tmpstr[HANDLERSTRSIZE] = "";
// DEBUG sprintf(tmpstr, " %s, %s, %d, %d, %s",TWMaxX, TWMaxY, WaferRotation, orloc, StripID );
    LogMsg(tmpstr);
}

/*****************************************************************************
* *** HandlerGetRowsCols  ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::HandlerGetRowsCols()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRowsCols));

    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
    }
//    sscanf(response,"%c,%c",&sRows[0], &sCols[0]);
    char *tokptr = strtok(response,",");
    if (tokptr) {
        strcpy(TWMaxX, tokptr);
    }
    tokptr = strtok(NULL,",");
    if (tokptr) {
        strcpy(TWMaxY, tokptr);
    }

/*
    sscanf(response,"%s, %s",TWMaxX, TWMaxY);
    sscanf(response,"%d,%d",&RowsI, &ColsI);
    sRows = IntToAscii->itoa(tmpx);
    sCols = IntToAscii->itoa(tmpy);
*/
}


/*****************************************************************************
* *** HandlerGetStripID   ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::HandlerGetStripID(char *s_StripID)
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerStripID));
    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
    }
    strcpy(s_StripID,response);
}


/*****************************************************************************
*  HandlerGetMediaOrientation
*
* PARAMETERS
*******************************************************************************/
void CFaTIHooks::HandlerGetMediaOrientation()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRotation));
    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
    }
    WaferRotation = atoi(response);
}

/*****************************************************************************
*  HandlerGetOriginLocation
*
* PARAMETERS
*******************************************************************************/
void CFaTIHooks::HandlerGetOriginLocation()
{
    char  response[HANDLERSTRSIZE] = "";
    char  inquiry[HANDLERSTRSIZE] = "";

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerOrLoc));
    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
    }
    orloc = atoi(response);
}


/*****************************************************************************
* *** HandlerGetSiteOffsets  ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::HandlerGetSiteOffsets()
{
    char  inquiry[HANDLERSTRSIZE] = "";
    char  response[HANDLERSTRSIZE] = "";


// int index = 0;
/* Since size of array is unknow, initialize needs to be done by calling procedure
    for (index = 0; index <= ev_MaxSite; index++)
    {
      SiteXOffset[index] = 0;
      SiteYOffset[index] = 0;
    }
*/
    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerXYoffset));
    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
    }
    char *tokptr = strtok(response, ":,;");
    while (tokptr) {
        int sitenum;
        sitenum = atoi(tokptr);                              // Convert the integer
        tokptr = strtok(NULL, ":,;");                        // Get second part of first bin data
        if (tokptr) {
            xoffset_from_site1[sitenum] = atoi(tokptr);                            // Convert the integer
            tokptr = strtok(NULL, ":,;");                       // Set ptr to next bin data
            if (tokptr) {
                yoffset_from_site1[sitenum] = atoi(tokptr);                            // Convert the integer
                tokptr = strtok(NULL, ":,;");                       // Set ptr to next bin data
            }
            else {
                LogError("Corrupt YOffsetString : %s", response);
            }
        }
        else {
            LogError("Corrupt XOffsetString : %s", response);
        }
    } // while
}


/*****************************************************************************
*  HandlerGetXY
* Reads the X and Y position from the srip handlers. The start of Strip and
* End of Strip
*
*
* PARAMETERS
*   Xpos    : Handler site 1 X position
*   Ypos    : Handler site 1 Y position
*   SOStrip : Start of Strip flag
*   EOStrip : End of Strip flag
*******************************************************************************/
void CFaTIHooks::HandlerGetXY()
{
    char response[HANDLERSTRSIZE];
    char inquiry[HANDLERSTRSIZE];
    int XPos;
    int YPos;
    int site;

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerXY));
    if (strlen(inquiry) > 0) {
        HandlerQuery(inquiry, response);
        sscanf(response,"%d,%d,%d,%d",&StartOfStrip, &EndOfStrip, &XPos, &YPos);
    }
    char  tmpstr[HANDLERSTRSIZE] = "";
// DEBUG sprintf(tmpstr, " %d, %d, %f, %f",XPos, YPos, xoffset_from_site1[2], yoffset_from_site1[2] );
    LogMsg(tmpstr);

    for (NumSitesTested = 0, site=1; site < NumLoadedSites; site++) {    // go through the loaded sites
        if (site <= max_handler_site) { // Make sure the handler can support this site
            if (loaded_sites[site]) {
                NumSitesTested++;
            }
            xcoords[site] = XPos + (int) xoffset_from_site1[site];
            ycoords[site] = YPos + (int) yoffset_from_site1[site];
        }
    }
}


bool CFaTIHooks::AddOEECode(const int event, const std::string& comment, const _TIMEVAL_& markTime)
{
// The origional code had some logic to flush the Pending messages, however as we are
// using a fifo stack, we can grow eaier, do we still want do flush? If so, do so base
// on the number of elements in the fifo.

    if (m_oeeData.size() > 10) { // Flush if more than 10 elems?
        // ignoring for now.
    }

    std::string dateStr("");

    std::stringstream l_oeeEvent;

    l_oeeEvent << DateTimeString(markTime, dateStr) << " /" << event << "/" << comment << std::endl;

    m_oeeData.push(l_oeeEvent.str());
    ctrl().debugStream("UserHooks: oeeCode: ", true) << l_oeeEvent.str() << std::endl;

    return true;
}

bool CFaTIHooks::AddOEECode19(const _TIMEVAL_& markTime)
{

  int maxsites;

  if (SVCMODE)  maxsites = (int) (m_avgSites + 0.5); // Add 0.5 to get round rather than trunc
  else          maxsites = GetMaxSiteCount(); 

  char code19str[8192];
  if (m_started_stopped_timer) {
      m_profileData.stoppedTimer().mark();  // Lets just filter the timer data into stopped()
      m_profileData.stopped().inc(false, m_profileData.stoppedTimer().getRunTime());
      m_started_stopped_timer = false;
  }

    sprintf(code19str, "TP=%7.1f RP=%7.1f GP=%7.1f GRP=%7.1f TMn/TMx=%5.1f / %5.1f U/RU/GU/GRU=%5ld / %5ld / %5ld / %5ld IP/RIP/IC/IS=%7.1f / %7.1f / %6.1f / %6.1f IMn/IMx=%5.1f / %5.1f DL= %7.1f OH= %7.1f MxS=%2d AvS=%3.1f PgS=%2d Cy=%4ld",
            m_profileData.test().totalTime()+m_profileData.retest().totalTime(),
            m_profileData.retest().totalTime(),
            m_profileData.test().totalGoodTime(),
            m_profileData.retest().totalGoodTime(),
            m_profileData.test().minTime(),
            m_profileData.test().maxTime(),
            m_profileData.test().count(0, false), // get totals, not insertions
            m_profileData.retest().count(0, false),
            m_profileData.test().goodCount(0, false),
            m_profileData.retest().goodCount(0, false),
            m_profileData.index().totalTime()+m_profileData.retestIndex().totalTime(),
            m_profileData.retestIndex().totalTime(),
            m_profileData.comms().totalTime(),
            m_profileData.stopped().totalTime(),
            m_profileData.index().minTime(),
            m_profileData.index().maxTime(),
            m_profileData.datalog().totalTime(),
	    m_profileData.overhead().totalTime(),
            maxsites, 
            m_avgSites,
            NumLoadedSites-1,
            m_profileData.index().count());

    std::string l_codeString(code19str);

    for (long idx = 0; idx < NumLoadedSites; idx++) {
        char l_yldStr[256];
        sprintf(l_yldStr, " S%1ldY=%4.2f", idx+1, 1.0*m_profileData.test().goodCount(0, idx)/m_profileData.test().count(1, idx));
        l_codeString += l_yldStr;
    }


     m_profileData.reset(); // This calls the following resets.
     // m_profileData.test().reset();
     // m_profileData.retest().reset();
     // m_profileData.index().reset();
     // m_profileData.retestIndex().reset();
     // m_profileData.comms().reset();
     // m_profileData.stopped().reset();
     // m_profileData.datalog().reset();
     //m_firstIndex = true;



    return AddOEECode(TESTING_END, l_codeString, markTime);
}

bool CFaTIHooks::TesterProfile(const int event, const std::string& comment, const _TIMEVAL_& markTime)
{
    bool l_profileHandled = true;

    switch (event) {
    case HANDLER_TEST_BEGIN:
    case HANDLER_TEST_END:
    case HANDLER_TIMEOUT:
    case HANDLER_RESTART            : AddOEECode(event, comment, markTime);
        break;
    case TESTING_BEGIN              : AddOEECode(event, comment, markTime);
        TesterProfileClearAll();
        break;
    case TESTING_END                :  // Is this the lotEnd event? could put there instead.
        AddOEECode19(markTime);
        TesterProfileClearAll();
        ctrl().invoke("start poll", "HeartBeat");
        break;
#if 0
    case TEST_IN_PROGRESS_BEGIN     : OperationalTimer.start(); // start timing
        ProfileTest.ProfileCountingEnabled = true;
        break;
    case TEST_IN_PROGRESS_END       : rawtesttime = OperationalTimer.elapsed_s();
        TesterProfileUpdate(ProfileTest, rawtesttime, binArray);
        ProfileYieldUpdate(binArray, profileevent);
        break;
    case HANDLER_INDEX_BEGIN        : BinningTimer.start();
        ProfileIndex.ProfileCountingEnabled = true;
        TesterProfileClearCurrent(ProfileDatalog);
        break;
    case HANDLER_INDEX_END          : rawtesttime = BinningTimer.elapsed_s() - ProfileDatalog.ProfileTime;
        TesterProfileUpdate(ProfileIndex, rawtesttime, NULL);
        break;
    case HANDLER_COMM_BEGIN         : CommTimer.start();
        ProfileComm.ProfileCountingEnabled = true;
        break;
    case HANDLER_COMM_END           : rawtesttime = CommTimer.elapsed_s();
        TesterProfileUpdate(ProfileComm, rawtesttime, NULL);
        break;
    case REINSERT_IN_PROGRESS_BEGIN : OperationalTimer.start(); // start timing
        ProfileReprobeTest.ProfileCountingEnabled = true;
        break;
    case REINSERT_IN_PROGRESS_END   : rawtesttime = OperationalTimer.elapsed_s();
        TesterProfileUpdate(ProfileReprobeTest, rawtesttime, binArray);
        ProfileYieldUpdate(binArray, profileevent);
        break;
    case HANDLER_REINSERT_BEGIN     : ReprobeTimer.start();
        BinningTimer.start();
        ProfileReprobeIndex.ProfileCountingEnabled = true;
        TesterProfileClearCurrent(ProfileDatalog);
        break;
    case HANDLER_REINSERT_END       : rawtesttime = ReprobeTimer.elapsed_s() - ProfileDatalog.ProfileTime;
        TesterProfileUpdate(ProfileReprobeIndex, rawtesttime, NULL);
        break;
    case DATA_LOG_BEGIN             : DatalogTimer.start();
        ProfileDatalog.ProfileCountingEnabled = true;
        break;
    case DATA_LOG_END               : if (ProfileDatalog.ProfileCountingEnabled)
            rawtesttime = DatalogTimer.elapsed_s();
        else
            rawtesttime = 0;
        TesterProfileUpdate(ProfileDatalog, rawtesttime, NULL);
        ProfileDatalog.ProfileCountingEnabled = false;
        break;
#endif
    default:
        AddOEECode(event, comment, markTime);
        l_profileHandled = false;
    }

    return l_profileHandled;
}

void CFaTIHooks::TestTimeProfile(double testtime, int hardbin)
{
#if defined(JIMP)
    TITestTimeProfile[hardbin].averagetesttime = 
    ((TITestTimeProfile[hardbin].averagetesttime*TITestTimeProfile[hardbin].unitstested) + testtime) / (TITestTimeProfile[hardbin].unitstested +1);
    TITestTimeProfile[hardbin].unitstested++;
    if (TITestTimeProfile[hardbin].unitstested > 1) {
        TITestTimeProfile[hardbin].maxtesttime = (testtime > TITestTimeProfile[hardbin].maxtesttime) ? testtime : TITestTimeProfile[hardbin].maxtesttime;    
        TITestTimeProfile[hardbin].mintesttime = (testtime < TITestTimeProfile[hardbin].mintesttime) ? testtime : TITestTimeProfile[hardbin].mintesttime;    
    }
    else
        TITestTimeProfile[hardbin].maxtesttime = testtime;
    TITestTimeProfile[hardbin].mintesttime = testtime;
#endif
}


/*****************************************************************************
* *** HandlerSet ***
*
*  DESCRIPTION:
*    Sends a "set" type command to the handler. These are non-query commands.
*    Successful completion of the command is verified via HandlerVerify.
*****************************************************************************/
bool CFaTIHooks::HandlerSet(const char* cmd, VerifyHandlerMessage verify)
{
    HandlerMessageWaiting = FALSE;
    switch (HandlerCommClass) {
    case RS232Handler : 
        LogHandlerComm(1, cmd);
        if (!ctrl().invoke(std::string("Current Equipment:RS232:Write:") + cmd))
        {   LogMsg("HandlerSet Communication Failed %s", cmd);
            return FALSE;
        }
        break;
    case TWACHandler :
        {
        std::string lookAt(cmd);
        if (!ctrl().invoke(std::string("Current Equipment:RS232:Write"), cmd))
            {
                //LogMsg("HandlerSet Failed %s %s", cmd, TWACProber->GetErrorMsg());
                LogMsg("HandlerSet Failed %s", cmd);
                return FALSE;
            }
        }
        break;
    default : 
        std::string hname = ctrl().get("Current Equipment");
        LogMsg("1. Unsupported Handler Type %s in HandlerSet. Command %s", hname.c_str(), cmd);
        return FALSE;
    }
    if (verify == Verify) {
        HandlerVerify(cmd);
    }
    return TRUE;
}



/*****************************************************************************
* *** HandlerQuery ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::HandlerQuery(const char* cmd, char* response, int responseNeeded)
{
    const int MAXTRIES = 2;
    const int P849_RESPONSE_REQ_TRIES = 5;
    const int P849MAXTRIES = 2;
    // const long RETRY_DELAY_ms = 5;
    // const int USER_LOG_INTERVAL = 1000;   // Number of RETRY_DELAYs to wait between user notifications
    // int usernotify = 0;
    ms_timer response_time;
    // int rtnval;
    // boolean is_wait = FALSE;
    boolean recvok;
    boolean cmdok = FALSE;
    int ii;
    int resp_req_tries;
    strcpy(response, "");
    std::string reply("");

    HandlerMessageWaiting = FALSE;
    if (responseNeeded == 1) {
        resp_req_tries = 1;
    }
    else {
        resp_req_tries = P849_RESPONSE_REQ_TRIES;
    }
    for (ii=1; ii<= MAXTRIES; ii++) {
        switch (HandlerCommClass) {
        case RS232Handler : 
            for (int jj=1; jj<= resp_req_tries; jj++) {
                for (int kk=1; kk<=P849MAXTRIES; kk++) {
                    LogHandlerComm(1, cmd);
                    if ((recvok = ctrl().invoke("Current Equipment:RS232:Query", cmd)) == true) {
                        break;
                    }
                    else {
                        HandleP849Error();
                    }
                }
                if (recvok) {
                    reply = ctrl().get("Current Equipment:RS232:Query");
                    strcpy(response, reply.c_str()); 
                    LogHandlerComm(0, response);
                }
                else {
                    LogError("HandlerQuery Failed Send %s", cmd);
                    strcpy(response, "");
                    LogHandlerComm(0, "RESPONSEFAIL");
                }
                if ((*response != '\0') || (responseNeeded == 1)) {
                    break;
                }
                ms_sleep(P849_EMPTY_RESPONSE_DELAY);
            }
            break;
        case TWACHandler :
#if 1
                // if ((recvok = ctrl().invoke("Current Equipment:TWAC:Query", cmd)) == true) 
                //     reply = ctrl().get("Current Equipment:TWAC:Query");
                if ((recvok = ctrl().invoke("Current Equipment:RS232:Query", cmd)) == true) {
                    reply = ctrl().get("Current Equipment:RS232:Query");
                    strcpy(response, reply.c_str()); 
                    LogHandlerComm(0, response);
                }

#else
            WaitingResponse = TRUE;
            rtnval = TWACProber->SendAndRecv(cmd);
            response_time.start();
            while ((rtnval == 2)) {
                ms_sleep(RETRY_DELAY_ms);
                rtnval = TWACProber->Recv();
                usernotify++;
                if ((usernotify % USER_LOG_INTERVAL) == 0) {
                    if (!is_wait) { // log only once
                        LogTestWareError("Waiting on TWAC response", cmd, rtnval);
                        is_wait = TRUE;
                    }
                    NotifyUser("Waiting on TWAC response"); // keep bugging user till they fix it (no other way out of this loop!)
                }
            }
            if (is_wait) { // log the recovery
                zstr recmsg;
                recmsg << "TWAC responded after " << response_time.elapsed() << " milliseconds";
                LogTestWareError(recmsg, cmd, rtnval);
            }
            WaitingResponse = FALSE; // make sure this is after the recovery log
            if (rtnval == 0) {
                LogError("HandlerQuery Failed Send : %s", cmd);
                return FALSE;
            }
            else if (rtnval == 1) {
                strcpy(response, TWACProber->GetRecvMsg());
            }
#endif
            break;

        default : 
            std::string hname = ctrl().get("Current Equipment");
            LogMsg("2. Unsupported Handler Type %s in HandlerQuery. Command %s", hname.c_str(), cmd);
            return FALSE;
        } // switch

        if (HandlerVerify(cmd)) {
            if (ii > 1) {
                LogMsg("Command %s took %d tries to complete", cmd, ii);
            }
            cmdok = TRUE;
            break;
        }
        else {
            ms_sleep(BINCOMMSERR_DELAY); 
        }
    } // for
    if (!cmdok) {
        LogMsg("Command %s failed after %d tries", cmd, ii-1);
    }  // -1 because for loop increments an extra time to determine fail
    return TRUE;
}

/*****************************************************************************
* *** HandlerVerify ***
*
*  DESCRIPTION:
*    Checks to see tha the last command (string should be passed in cmd)
*    executed properly. Verifies both that the last command was successful
*    and that the last command the handler received matches the one sent.
*    This routine also collects the handler communications time. If the
*    CA gets a non-success code then the time will reflect the extra delay
*    required to wait for a good response.
*****************************************************************************/
bool CFaTIHooks::HandlerVerify(const char* cmd, int mswait)
{
    const int CV_RETRIES = 2;
    boolean cvstatus;
    std::string checkerr = ctrl().get("Current Equipment:HandlerCheckError");
    std::string echocmd = ctrl().get("Current Equipment:HandlerEchoCmd");
    std::string reply("");

    HandlerMessageWaiting = FALSE;
    if (strlen(checkerr.c_str()) > 0) {
        if (VerifyCommandAction) {
            int CAStatus = 0;
            int count;
            ms_sleep(mswait);
            for (count = 0; count < MAX_TRIES_CA; count++) {
                LogHandlerComm(1, checkerr.c_str());
                if (!ctrl().invoke("Current Equipment:RS232:Query", checkerr)) {
                    LogError("SendAndRecv failed doing CA after msg %s", cmd);
                    LogHandlerComm(0, "CA_FAIL");
                    return FALSE;
                }
                reply = ctrl().get("Current Equipment:RS232:Query");
                sscanf(reply.c_str(), "%d", &CAStatus);
                LogHandlerComm(0, reply.c_str());
                if ((CAStatus == 0) || (CAStatus == 1) || (CAStatus == 2) ||
                    (CAStatus == 3) || (CAStatus == 4) || (CAStatus == 5)) {
                    break;
                }
                ms_sleep(RETRY_DELAY_CA * count);
            }
            if (CAStatus != 0) {
                for (int ii=1; ii<=CV_RETRIES; ii++) {
                    LogHandlerComm(1, echocmd.c_str());
                    if ((cvstatus = ctrl().invoke("Current Equipment:RS232:Query", echocmd)) == true)
                        break;
                    else {
                        HandleP849Error();
                    }
                }
                if (!cvstatus) {
                    LogError("SendAndRecv failed doing CV after msg %s", cmd);
                    LogHandlerComm(0, "CV_FAIL");
                    return FALSE;
                }
                reply = ctrl().get("Current Equipment:RS232:Query");
                LogHandlerComm(0, reply.c_str());
                HandlerErrorClear();

                LogMsg("Command verify failed: CAStatus = %d: sent: \"%s\"; read: \"%s\"", CAStatus, cmd, reply.c_str());
                return FALSE;
            }

            if (count > 0) {
                LogMsg("SendAndRecv CA took %d tries", count);
            }
            // verify before reporting command failure in case it was badly communicated
            if ((CAStatus == 0) && VerifyCommandString) {
                for (int ii=1; ii<=CV_RETRIES; ii++) {
                    LogHandlerComm(1, echocmd.c_str());
                    if ((cvstatus = ctrl().invoke("Current Equipment:RS232:Query", echocmd)) == true)
                        break;
                    else {
                        HandleP849Error();
                    }
                }
                if (!cvstatus) {
                    LogError("SendAndRecv failed doing CV verifying message %s", cmd);
                    LogHandlerComm(0, "CV_FAIL");
                    return FALSE;
                }
                reply = ctrl().get("Current Equipment:RS232:Query");
                LogHandlerComm(0, reply.c_str());
                if (strcmp(cmd, reply.c_str()) != 0) {
                    LogMsg("Command verify string failed: CAStatus = %d: sent: \"%s\"; read: \"%s\"", CAStatus, cmd, reply.c_str());
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

/*****************************************************************************
* *** LogHandlerComm ***
*
*  DESCRIPTION:
*    Logs messages to Handler Communication Trace file. 
*          tofrom = 0   Handler to Tester
*          tofrom = 1   Tester to Handler
*****************************************************************************/

void  CFaTIHooks::LogHandlerComm(int tofrom, const char* commstr)
{
    return; // See onLogCommunciations(), this has access to all comm logs
    if (HandlerCommLogEnable) {
        char MsgBuf[ERROR_BUF_SIZE] = {'\0'};
        char DateTime[DATETIME_BUF_SIZE] = {'\0'};
        BuildDateTimeString(time(0), DateTime, TRUE);
        sprintf(MsgBuf," %28s %4s %20s : %s", DateTime, STR_REV_NUM, 
                (tofrom ? "Tester to Handler " : "Handler to Tester"), commstr);

        char outfilestr[MAX_PATH+1];
        BuildFileNameString(outfilestr, HandlerCommLogFile, TesterName.c_str(), Head);
        WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
    }
}

void CFaTIHooks::HandleP849Error()
{
    ms_sleep(P849_EMPTY_RESPONSE_DELAY);
    ctrl().invoke("Current Equipment:clearComms");  
}


void CFaTIHooks::HandlerErrorClear()
{
    char cmd[HANDLERSTRSIZE];
    HandlerMessageWaiting = FALSE;
    strcpy(cmd, GetHandlerCommandStrings(HandlerType, HandlerClearError));
    if (strlen(cmd) > 0) {
        ctrl().invoke("Current Equipment:RS232:Write", cmd);
    }
}


void CFaTIHooks::ClearStopReasons()
{
    DataProcessingEvent = FALSE;
    ProductionMenuEvent = FALSE;
    ProgramLoadComplete = FALSE;
    UnitWaitAfterMenu    = FALSE;
}

/*****************************************************************************
* *** SetPollingTimer ***
*
*  DESCRIPTION:
*    Sets up periodic timer to poll at intervals. Specifying a polling interval
*    of 0 will disable the poll timer. If the timer is already running it will
*    be stopped and restarted with the new polling interval.
*****************************************************************************/
bool CFaTIHooks::SetPollingTimer(long poll_interval)
{
    static std::string timerName("");
    static std::string pollStr("");
    if (0 == timerName.size()) {
        char temp[20] = "";  // 20 digit number
        sprintf(temp, "%d", TimerIdPoll);
        timerName.append("PollTimer");
        timerName.append(temp);
        pollStr.append("PollTimerString");  
    }

// !!! a failure here is fatal
    if (Polling) {
        // andrew stopUserPoll(TimerIdPoll);
        Polling = FALSE;
    }
    if (poll_interval <= 0) {
        return true;
    }

// start PERIODIC poll timer
    if (!PeriodicTimer_ms(timerName, pollStr, TimerIdPoll, poll_interval)) {
        LogMsg("FATAL: SetPollingTimer CreateTimer error.");
        return false;
    }
    Polling = true;
    return true;
}


/*****************************************************************************
* *** SetTestStartTimer ***
*
*  DESCRIPTION:
*    Sets up periodic timer to monitor for TestStart. 
*    of 0 will disable the poll timer. If the timer is already running it will
*    be stopped and restarted with the new polling interval.
*****************************************************************************/
bool CFaTIHooks::SetTestStartTimer(long poll_interval)
{
    static std::string timerName("");
    static std::string pollStr("");
    if (0 == timerName.size()) {
        char temp[20] = "";  // 20 digit number
        sprintf(temp, "%d", TimerIdTestStart);
        timerName.append("TestStartTimer");
        timerName.append(temp);
        pollStr.append("TestStartTimerString");  
    }
// !!! a failure here is fatal
    if (poll_interval == 0) {
        if (WaitingTestStart) {
            LogMsg("Test has started");
            WaitingTestStart = false;
        }
        if (current_poll_interval != 0) {
            // andrew stopUserPoll(TimerIdTestStart);
        }
        current_poll_interval = poll_interval;
        return true;
    }
    else if (poll_interval < 0) {
        LogError("SetTestStartTimer < 0");
        return true;
    }

// start PERIODIC poll timer
    else if (!PeriodicTimer_ms(timerName, pollStr, TimerIdTestStart, poll_interval)) {
        LogMsg("FATAL: SetTestStartTimer CreateTimer error.");
        return false;
    }
    WaitingTestStart = TRUE;
    current_poll_interval = poll_interval;
    return true;
}


bool CFaTIHooks::PeriodicTimer_ms(const std::string &timerName, const std::string &pollStr, const long timerId, const long timer_msec)
{
#if defined(ANDREW)
    if (timer_msec <= 0) {
        return FALSE;
    }
    ldiv_t rslt = ldiv(timer_msec, MSEC_TO_SEC_DENOM);
    return CreateTimer(timerId, Head, rslt.quot, rslt.rem * MSEC_TO_NSEC_MULT, TRUE);
#endif
    return true;
}

int CFaTIHooks::GetMaxSiteCount()
{
  int maxsites;

  if  (MaxSitesByHandler[HandlerType] < (NumLoadedSites - 1))       // Then look for possible overrides
  {
     maxsites = MaxSitesByHandler[HandlerType];                 // Handler Type limitation
  }
  else if (TWNumCardSitesVal < NumLoadedSites - 1)
  {
    maxsites = TWNumCardSitesVal;
  }
  else
  {
    maxsites = NumLoadedSites - 1;                                  // Initialize maxsites
  }
  return maxsites;
}

/*****************************************************************************
* *** TestingHeartBeat ***
*
*  DESCRIPTION:
*    Checks timer for TESTING_BEGIN/END heartbeat, and logs OEE events
*****************************************************************************/
bool CFaTIHooks::TestingHeartBeat()
{
//    if (HeartBeatTimer.done() && (ProfileIndex.ProfileInsertions >= MIN_TEST_CYCLES_BETWEEN_HEARTBEAT)) {
     if (m_time_for_heartbeat) {
        TesterProfile(TESTING_END, "Stop for Heartbeat", 0, 0);
        TesterProfile(TESTING_BEGIN, "Start after Heartbeat", 0, 0);
        m_time_for_heartbeat = false;
	m_firstIndex = false;
        return TRUE;
    }
    return FALSE;
}

/*****************************************************************************
* *** CheckHandlerLink ***
*
*  DESCRIPTION:
*    If the communications link is not flagged as being up, this routine
*    will test for a connection with the handler and set the LinkEstablished
*    flag accordingly.
*****************************************************************************/
bool CFaTIHooks::CheckHandlerLink()
{
    const int MAXTRIES = 2;
    boolean failmsg = FALSE;
    ms_timer linktimer;

    if (LinkEstablished) {
        LogMsg("Link already OK");
        return TRUE;
    }
    if (_STRNICMP_("true", ctrl().get("Current Equipment:Bypass CheckHandlerLink").c_str()) == 0) {
        LinkEstablished = true;
        return TRUE;
    }
    for (int ii=1; ii<=MAXTRIES; ii++) {
        switch (HandlerCommClass) {
        case RS232Handler :
            ctrl().invoke("Current Equipment:RS232:Write", "");
            if (ctrl().get("Current Equipment:RS232:Write").compare("FAIL") == 0) {
                if (!failmsg) {
                    LogError("P849 ERROR Establishing Link. Continue trying... ");
                    linktimer.start();
                    failmsg = TRUE;
                    if (linktimer.elapsed() > TestStartTimeout_ms) {
                        ms_sleep(SlowPollingInterval_ms);
                    }
                }
                NotifyUser("Handler Link not established. Be sure Handler RS232 is connected");
            }
            else {
                LinkEstablished = TRUE;
                if (failmsg) {
                    LogError("P849 Link established %d s", linktimer.elapsed()/1000);
                }
            }
            break;
        case TWACHandler :
#if 1
            // ctrl().invoke("Current Equipment:TWAC:init", "");
            ctrl().invoke("Current Equipment:RS232:init", "");
            //if (ctrl().get("Current Equipment:TWAC:init").compare("FAIL") == 0) 
            if (ctrl().get("Current Equipment:RS232:init").compare("FAIL") == 0) {
            }
            else LinkEstablished = TRUE;
#else
            if (!TWACProber->Open(TWACInFile.c_str(), TWACOutFile.c_str())) {
                if (!failmsg) {
                    LogError("TWAC ERROR Establishing Link. Continue trying... ");
                    linktimer.start();
                    failmsg = TRUE;
                }
                NotifyUser("TWAC Link not established. Be sure tsk_control is running");
                ms_sleep(DFLT_SER_MSG_TOTAL_TIMEOUT);
            }
            else {
                LinkEstablished = TRUE;
                if (failmsg) {
                    LogError("TWAC Link established %d s", linktimer.elapsed()/1000);
                }
            }
#endif
            break;
        case HandTestHandler :
            LinkEstablished = TRUE;
            break;
        default : 
            LogMsg("HandlerType = %d", HandlerType); 
            LogMsg("4. Unsupported Handler Type %d in CheckHandlerLink.", HandlerType);
            LinkEstablished = TRUE;
            break;
        }
        if (LinkEstablished) {
            break;
        }
    }
    if (LinkEstablished) {
        LogMsg("Link made successfully");
        return TRUE;
    }
    else {
        LogError("Handler Link FAILED");
        return FALSE;
    }
    return true;
}


/*****************************************************************************
*  ****  TWAC Interface funcitons  ****
*
*  DESCRIPTION: These functions are called to build the correct response 
*               strings to TWAC requests and send them. The will also send
*               some messages to TestWare (maybe). 
/ *****************************************************************************/

int  CFaTIHooks::TWACProcessRequest(char *reqstr)
{
    boolean validmessage = FALSE;
    char *twacreq = strtok(reqstr, "(");
    char *datastr = strtok(NULL, ")");
    for (unsigned int i = 0; i < (sizeof(TWACValidRequests) / sizeof(char*)); i++) {
        if (strcmp(twacreq, TWACValidRequests[i]) == 0) {
            (this->*TWACRespFunctions[i])(datastr);
            validmessage = TRUE;
            break;
        }
    }
    if (!validmessage) {
        LogMsg("Bad TWAC Message : %s : %s", EV_NS(twacreq), EV_NS(datastr));
    }
    if (twacreq != NULL) {
        if (strcmp(twacreq, "TS") == 0) {
            return 1;
        }
        if (strcmp(twacreq, "ZDONE") == 0) {
            return 1;
        }
        if (*twacreq == 'Z') {
            return -1;
        }
    }
    return 0;
}

void CFaTIHooks::TestWareBinAllUnits(const int *fullsites, const int *reinsertsites, const int *hwbin, const int *swbin, const int *serial)
{
    char twbinstring[LARGE_SITE_COUNT*60]="";
    boolean headerdone;
    if (TestWareCheck()) {
        headerdone = FALSE;
        for (int site_num=1; site_num <= max_handler_site; site_num++) {
            if (fullsites[site_num] && !reinsertsites[site_num]) {             // Send BIN data in a single D message
                int bin = (hwbin[site_num] <= MaxBin) ? hwbin[site_num] : ExceedBin;
                if (!headerdone) {
                    MakeTWEndOfUnitHeader(twbinstring, site_num, serial[site_num]);  // First unit - put in header data
                    sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin[site_num]);
                    headerdone = TRUE;
                }
                else {
                    SerializeTWEndOfUnitHeader(twbinstring, site_num, serial[site_num]); // Other units - add serialization
                    sprintf(twbinstring, "%s BIN=%d SOFTBIN=%d", twbinstring, bin, swbin[site_num]);
                }
                if (IsStripHandler) {
                    AddStripGTRData(StripID, site_num, serial[site_num], bin);
                }
            }
        }
        if (headerdone) {                     // Only send to TestWare if there is data for at least one unit
            PutTWData(twbinstring);
        }
    }
}
bool CFaTIHooks::TestWareEndUnit(const int site, const int bin, char* softbinname, 
                                 const int swbin, const int passunit, const int serial, const int currentinsert, 
                                 const double indextime, boolean dlogstart)
{
#if 0
    char endofunitdata[TestWareMaxLength]="";
    long timetounitready=0;
    MakeTWEndOfUnitData(endofunitdata, site, bin, softbinname, swbin, passunit, serial, currentinsert, indextime);
    PutTWData(endofunitdata);
    if (IsTWDataLogTimerNeeded()) {
        timetounitready = BinningTimer.elapsed_ms() - DatalogTimer.elapsed_ms();
        LogMsg("DATALOG TOO LONG: Unit Ready after %5dms. TW Data Site %d, DMsg# %d, MsgLen %d, MSG %20.20s : ", timetounitready, site, 0, strlen(endofunitdata), endofunitdata);
        dlogstart = TRUE; 
    }
    if (SendTWPDLUnitData(site, serial)) {
        dlogstart = TRUE;
    }
    TestWareDMessageState = TRUE;
    return(dlogstart);
#else
    return false;
#endif
}

void CFaTIHooks::TestWareEndLot()
{
    char eoldata[TestWareMaxLength]="";
    if (PendingTestWarePMessages.size())
        SendPendingTestWarePMessages(PendingTestWarePMessages);
    MakeTWEndOfLotData(eoldata);
    PutTWData(eoldata);
    MakeTWEndOfLotLMessage(eoldata);
    PutTWData(eoldata);
//     SendTWPDLPMessageData(program);                      { Comment out for now, talk to Holman }
}

bool CFaTIHooks::TestWareCheck(bool init)          // init variable means we intend to initialize TestWare
{
    if (DUMP_TESTWARE_TO_SCREEN) {
        TestWareInitialized = TRUE; return true;
    }
    if (TestWareInitialized) {                              // If init already done, then check pipes and return immediately
        if (!(access(TestWareInput, R_OK) ==0) && (access(TestWareOutput, W_OK) == 0)) {
            LogError("TestWare Pipes removed during program run");
        }
        return TRUE;
    }

    if (EnvironmentCompare("NO_TESTWARE", "1")) {
        TestWareInitialized = FALSE;
        if (init) {
            return TRUE;
        }                // In case where we intend to init TestWareCheck return TRUE
        else {
            return TestWareInitialized;
        }
    }


    if ((access(TestWareInput, R_OK) ==0) && (access(TestWareOutput, W_OK) == 0)) {
        TestWareIO = new TWAC(TestWareInput, TestWareOutput);
        TestWareInitialized = TRUE;
    }
    else {
        if (!twpipemsg) {
            LogTestWareError("Pipes do not exist", "", 1);
            twpipemsg = TRUE;
        }
        TestWareInitialized = FALSE;
    }
    twpipemsg = FALSE;

    char twresponse[20];
    if (init) {                                 // If this call is the initialization call, do all checking
        if (!DUMP_TESTWARE_TO_SCREEN && TestWareInitialized) {
            int tdcodestatus = CheckTdcodeStatus();
            if (!((tdcodestatus == ACK0) || (tdcodestatus == ACK1))) {
                LogTestWareError("TestWare error check FAILED.", "Q", tdcodestatus);
                TestWareInitialized = FALSE;
            }

            if ((HandlerCommClass == RS232Prober) || (HandlerCommClass == TWACHandler)) {
                if (!TestWareComm("O PROBER=1 OPTION=XYMODE", twresponse)) {
                    LogTestWareError("TestWare Mode Switch (O) failed", "O", (int) twresponse);
                    TestWareInitialized = FALSE;
                }
                XYMode = true;
            }
            else {
                if (!TestWareComm("O PROBER=1 OPTION=ATMODE", twresponse)) {
                    LogTestWareError("TestWare Mode Switch (O) failed", "O", (int) twresponse);
                    TestWareInitialized = FALSE;
                }
                XYMode = false;
            }
        }
        if (TestWareInitialized) {
            LogTestWareError("TestWare initialization complete", "", 1);
        }
    }
    return(TestWareInitialized);
}

bool CFaTIHooks::TestWareCheckState(const char* sendstr, TestWareState &nextstate)
{
    char propnextstate = sendstr[0];
    char currentstate;
    switch (propnextstate) {
    case 'Q' : nextstate = QMessage; break;
    case 'O' : nextstate = OMessage; break;
    case 'S' : nextstate = SMessage; break;
    case 'D' : nextstate = DMessage; break;
    case 'P' : nextstate = PMessage; break;
    case 'E' : nextstate = EMessage; break;
    case 'L' : nextstate = LMessage; break;
    default  : nextstate = BADState;
    }
    switch (CurrentTestWareState) {
    case NoMessage: currentstate = 'U';
        if (propnextstate == 'Q') return TRUE;
        break;
    case QMessage : currentstate = 'Q';
        return TRUE;
        break;
    case OMessage : currentstate = 'O';
        if (propnextstate == 'S') return TRUE;
        break;
    case SMessage : currentstate = 'S';
        if ( (propnextstate == 'S') ||
             (propnextstate == 'D') ||
             (propnextstate == 'P') ) return TRUE;
        break;
    case DMessage : currentstate = 'D';
        if ( (propnextstate == 'S') ||
             (propnextstate == 'D') ||
             (propnextstate == 'P') ||
             (propnextstate == 'L') ||
             (propnextstate == 'E') ) return TRUE;
        break;
    case PMessage : currentstate = 'P';
        if ( (propnextstate == 'S') ||
             (propnextstate == 'D') ||
             (propnextstate == 'P') ||
             (propnextstate == 'L') ||
             (propnextstate == 'E') ) return TRUE;
        break;
    case LMessage : currentstate = 'L';
        if ( (propnextstate == 'E') ||
             (propnextstate == 'P') ) return TRUE;
        break;
    case EMessage : currentstate = 'E';
        if ( (propnextstate == 'S') ||
             (propnextstate == 'O') ) return TRUE;
        break;
    case BADState : currentstate = 'B';
        if ( (propnextstate == 'S') ) return TRUE;
        break;
    default       : LogTestWareError("Got Unknown TestWare Next State ", sendstr, nextstate);
    }
    char twlog[ERROR_BUF_SIZE];
    sprintf(twlog, "Bad Transition, Current TW state = %c, next state proposed %d (message %s)", 
            currentstate, nextstate, sendstr);
    LogTestWareError(twlog, "", 0);
    return FALSE;
}

bool CFaTIHooks::TestWareClearPipe()
{
    char rcvstr[5];
    char errstr[50];
    int pipestat = TestWareIO->Recv();
    switch (pipestat) {
    case 1: strcpy(rcvstr, TestWareIO->GetRecvMsg());           // Unexpecte data, read it so pipe is clean
        sprintf(errstr, "Clearing unexpected data on TestWare pipe 0x%d 0x%d", rcvstr[0], rcvstr[1]);
        LogTestWareError(errstr, "", 0);
        return TRUE;                
    case 2: return TRUE;               //   Pipe can be read, and no data sitting on it. Everything OK.
    default: LogTestWareError("Read pipe FAILED in TestWareClearPipe", "", 0);
        return FALSE;
    }
}

#if 0
bool CFaTIHooks::TWACSendInfo (const char * /*datastr*/)
{
    zstr sendstr = "INFO(PROBER=1 NUM_SITES=";
    sendstr << NumLoadedSites << " SEND_DATA=MAX_XY SEND_DATA=SOFFSET SEND_DATA=REF_VECTOR SEND_DATA=NORMALIZED_XY)";  
    HandlerSet(sendstr);
    return TRUE;
}
#endif

#if 0
bool CFaTIHooks::TWACTestStart (const char *datastr)
{
    char datastrcpy[256]={'\0'};
    strcpy(datastrcpy,datastr);      //need a copy, the original gets destroyed.
    char *nexttok = strtok(datastrcpy, " ");
    char activedie[80];

    if (strstr(nexttok, "PROBER=1")) {
        nexttok = strtok(NULL, "=");
        if (strstr(nexttok, "X")) {
            strcpy(Xcoordinate, strtok(NULL, " "));
        }
        else {
            LogMsg("NACK : Bad X coordinate");
            TWACProber->SendNACK();
            return FALSE;
        }

        nexttok = strtok(NULL, "=");
        if (strstr(nexttok, "Y")) {
            strcpy(Ycoordinate, strtok(NULL, " "));
        }
        else {
            LogMsg("NACK : Bad Y coordinate");
            TWACProber->SendNACK();
            return FALSE;
        }

        nexttok = strtok(NULL, "=");
        if (strstr(nexttok, "ACT"))
            strcpy(activedie, strtok(NULL, " ;"));
        else {
            LogMsg("NACK : Bad ActiveDie");
            TWACProber->SendNACK();
            return FALSE;
        }

        if (strstr(datastr, "TW_X")) {
            nexttok = strtok(NULL, "=");
            if (strstr(nexttok, "TW_X")) {
                strcpy(TWXcoordinate, strtok(NULL, " "));    
            }
            else {
                LogMsg("NACK : Bad TW_X coordinate");
                TWACProber->SendNACK();
                return FALSE;
            }

            nexttok = strtok(NULL, "=");
            if (strstr(nexttok, "TW_Y")) {
                strcpy(TWYcoordinate, strtok(NULL, ";"));
            }
            else {
                LogMsg("NACK : Bad TW_Y coordinate");
                TWACProber->SendNACK();
                return FALSE;
            }
        }
    }
    else {
        LogMsg("NACK : Bad PROBER=");
        TWACProber->SendNACK();
        return FALSE;
    }
    TWACProber->SendACK();              // OK, the string we got looks OK, time to figure out die to test


// Determine which sites are full (have parts loaded)
// parse a comma separated list of sites
    int site;
    for (site = 0; site <= max_handler_site; site++)
        full_sites[site] = 0;


    int probesites = (int) strtol(activedie, (char **)NULL, 16);
    for (site = 1; site <= max_handler_site; site++) {
        full_sites[site] = probesites & (1<<(site-1)) ? 1 : 0;
    }
// Determine which sites to be selected based on loaded sites and full sites

    for (NumSitesTested = 0, site=1; site < NumLoadedSites; site++) {    // go through the loaded sites
        if (site <= max_handler_site) { // Make sure the handler can support this site
            selected_sites[site] = (full_sites[site] && loaded_sites[site]) ? 1 : 0;
            if (selected_sites[site]) {
                NumSitesTested++;
            }
            xcoords[site] = atoi(Xcoordinate) + (int) xoffset_from_site1[site];
            ycoords[site] = atoi(Ycoordinate) + (int) yoffset_from_site1[site];
        }
        else {
            selected_sites[site] = 0;
        }
    }
    if (ctrl().programCtrl().setWaferCoords(max_handler_site+1, selected_sites, xcoords, ycoords) != EVXA::OK) {
        LogMsg("FAILed to set X/Y coordinate array");
    }
    SetProgramXYVariables(selected_sites, xcoords, ycoords);

    CheckValidSites(selected_sites, "");
    EVXAStatus   evxstat = ctrl().programCtrl().setSelectedSites(max_handler_site+1, selected_sites);
    if (EVXA_ChkError(evxstat, "setSelectedSites")) {
        return FALSE;
    }
    return TRUE;
}
#endif

/*****************************************************************************
* *** CheckValidSites ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::CheckValidSites(const int *handler_selected_sites, const char* hstr)
{
    boolean result = FALSE;
    int *program_selected_sites;
    program_selected_sites = ctrl().programCtrl().getSelectedSites();
    if (EVXA_ChkError(ctrl().getEvxaStatus(), "getSelectedSites in CheckValidSites")) {
        return result;
    }
    for (int ii=1; ii < NumLoadedSites; ii++) {
        if (handler_selected_sites[ii]) {
            if (!program_selected_sites[ii]) {
                LogMsg("WARNING : HandlerString /%s/ attempted test in site %d not enabled in test program", hstr, ii);
                result = FALSE;
            }
        }
    }
    return result;
}

#if 0
bool CFaTIHooks::TWACStartOfWafer (const char *datastr)
{
#if defined(ANDREW)
    char tmpstr[50];
    int done=0;
    char *identifier, *param;
    char datastrcpy[256]={'\0'};
    strcpy(datastrcpy,datastr);      //need a copy for strtok
    identifier = strtok(datastrcpy," ");  //skip PROBER=1

    while (!done) {
        if ((identifier = strtok(NULL,"=")) != NULL) {                 // If there is a tag
            if ((param = strtok(NULL," )")) != NULL) {                   // If there is a value
                if (!strcmp(identifier,"PROG"))                            // Process tag/value pair
                    strcpy(TWProg,param);
                if (!strcmp(identifier,"ROT")) {
                    char tempstr[10];
                    strcpy(tempstr, param);
                    WaferRotation=atoi(tempstr);
                }
                if (!strcmp(identifier,"WAFID"))
                    strcpy(WaferID,param);
                if (!strcmp(identifier,"MAXX"))
                    strcpy(TWMaxX,param);
                if (!strcmp(identifier,"MAXY"))
                    strcpy(TWMaxY,param);
                if (!strcmp(identifier,"XREF_VECTOR_MEAS"))
                    strcpy(TWXRef,param);
                if (!strcmp(identifier,"YREF_VECTOR_MEAS"))
                    strcpy(TWYRef,param);
                if (!strcmp(identifier,"WAF_DIAM_MEAS"))
                    strcpy(TWWafDiam,param);
                if (!strcmp(identifier,"SOFFSET")) {
                    strcpy(DieOffset,param);
                }
            }
            else
                done=1;
        }
        else
            done=1;
    }

    done = 0;
    int site = 0;
    param = strtok(DieOffset, ",");
    while (!done) {
        site++;
        if (param != NULL) {
            xoffset_from_site1[site] = atof(param);
            if ((param = strtok(NULL, "| ")) != NULL) {
                yoffset_from_site1[site] = atof(param);
                CalculateTWOffsets(site);
                param = strtok(NULL, ",");         // Get next X offset
            }
            else {
                done=1;
            }
        }
        else {
            done = 1;
        }
    }

    ConvertWaferID(WaferID, ESDAWaferID);
    ctrl().programCtrl().setStartOfWafer(WaferID);
    EVXA_ChkError("FAILed to set enVision setStartOfWafer");
    strcpy(tmpstr, "'");
    strcat(tmpstr, ESDAWaferID);
    strcat(tmpstr, "'");
    if (ctrl().setEvxaExpression("TIWaferID.Typ.TIGlobalTypes", tmpstr) != EVXA::OK)
        LogMsg("FAILed to set TIWaferID");
    if (strlen(WaferID) < 3) {
        LogMsg("NACK : Bad WAFID");
        TWACProber->SendNACK();
        return FALSE;
    }
    TestWareNewSegment();
    TWACProber->SendACK();
    if (HandlerTimeoutEvent) {
        TesterProfile(HANDLER_RESTART, "Change timeout code", 0, 0);
    }
    else {
        ctrl().invoke("clear poll", "HeartBeat");
        TesterProfile(TESTING_END, "Stop for NeedleSoak", 0, 0);
    }
    TesterProfile(HANDLER_TIMEOUT, "NeedleSoak", 0, 0);
    TesterProfile(HANDLER_SOAK_EVENT, "NeedleSoak", 0, 0);
    ms_sleep(GetWaferSoakTime() * 1000);
    TesterProfile(HANDLER_RESTART, "Restart after NeedleSoak", 0, 0);
    if (HandlerTimeoutEvent) {
        TesterProfile(HANDLER_TIMEOUT, "NeedleSoak interrupted Timeout", 0, 0);
    }
    else {
        TesterProfile(TESTING_BEGIN, "Restart after NeedleSoak", 0, 0);
    }
#endif
    return TRUE;
}

bool CFaTIHooks::TWACEndOfWafer (const char * /*datastr*/)
{
#if defined(ANDREW)
    TWACProber->SendACK();
    TestWareEndSegment("", "");
    ctrl().programCtrl().->setEndOfWafer();
    EVXA_ChkError("FAILed to set enVision setEndOfWafer");
#endif
    return TRUE;
}

#endif

bool CFaTIHooks::TWACZSetup (void)
{
    char tempstr[TYPSTRLEN];

    if (HandlerTimeoutEvent) {    // we have recovered from a handler timeout
        ClearStopReasons();
        HandlerTimeoutEvent = FALSE;
        TesterProfile(HANDLER_RESTART, "Handler Restart TWACZSetup", 0, 0);
    }
    TesterProfile(HANDLER_TEST_BEGIN, "AutoZ Begin", 0, 0);
    ctrl().programCtrl().executeFlow(EVOF_ON_POWERDOWN, EVXA::WAIT);
    ms_sleep(100);
    char sendstr[200] = "ZINFO(PROBER=1 NUM_SITES=";
    const char* sitestr= IntToAscii->itoa(NumLoadedSites-1);
    strcat(sendstr, sitestr);
    strcpy(tempstr, " CARD_TYPE=");
    strcat(sendstr, tempstr);
    gotfirsttouch = 0;
    strcpy(tempstr, GetTestProgramExpression(&ctrl().programCtrl(),"TICardType.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    strcat(sendstr, tempstr);

    strcpy(overtravel, GetTestProgramExpression(&ctrl().programCtrl(),"TIOvertravel.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
// initialize the z height pin array2170
    for (int j=0; j<NumLoadedSites; j++)
        for (int i=0;i<=1027;i++)
            strcpy(ZHtArray[i][j],"999");
    resetfirsttouchdone=FALSE; 
    if (atoi(overtravel) > 0) {
        strcat(sendstr, " OVERTRAVEL=");
        strcat(sendstr, overtravel);
    }
    strcpy(tempstr, GetTestProgramExpression(&ctrl().programCtrl(), "TIProbeCard.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    if (strlen(tempstr) > 0) {
        strcat(sendstr, " CARD_ID=");
        strcat(sendstr, tempstr);
    }

    strcat(sendstr, ")");
    HandlerSet(sendstr);
    strcpy(AbsFirstTouch,"0");
    strcpy(AbsAllTouch,"0");
    strcpy(AbsFinalTouch,"0");
    if (ctrl().setEvxaExpression("TIZSetupPassNumPins", "0") != EVXA::OK)
        EVXA_ChkError(ctrl().getEvxaStatus(), "FAILED to set TIZSetupPassNumPins");
    if (ctrl().setEvxaExpression("TIZSetupFailNumPins", "0") != EVXA::OK)
        EVXA_ChkError(ctrl().getEvxaStatus(), "FAILED to set TIZSetupFailNumPins");
    return TRUE;
}


bool CFaTIHooks::TWACZTest (const std::string& seed)
{
    int       totalpasspins;
    char*     zheightstr;
    char      zhtstr[80]={'\0'};
    char      tmpstr[80],tempstr[80];
    char      locdatastr[80];
    char      *param;
    int       site;
    char*      sendstr = new char[200*(NumLoadedSites)];
    char      *PinName = NULL;
    char      *TCNum = NULL;
    char      *PinNum = NULL;
    char      *PFflag = NULL;

    strcpy(locdatastr,seed.c_str());
    zheightstr=strrchr(locdatastr, '=')+1;
    strcpy(zhtstr,zheightstr);

    memset(sendstr, 0, (200*NumLoadedSites));
    totalpasspins = AutoZTest(zhtstr, sendstr);     // Perform AutoZ test, build response string. Return -1 if fail.
    if (totalpasspins >= 0) {

        //the next few lines will determine if the z height has been backed up after first touch and reset
        int curzht=atoi(zhtstr);
        if ((curzht < firsttouchzht) && (resetfirsttouchdone==FALSE)
            && (gotfirsttouch==2)) {
            for (int j=0; j<NumLoadedSites; j++)
                for (int i=0;i<=1027;i++)
                    strcpy(ZHtArray[i][j],"999");
            resetfirsttouchdone=TRUE;
        }
        // get the absolute value of z for first pin touch 
        if (gotfirsttouch == 1) {
            sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
            HandlerQuery(tmpstr,tempstr);
            if (strlen(tempstr) >= 1) {
                param=strrchr(tempstr, 'i')+1;
                strcpy(AbsFirstTouch,param);
                strcpy(AbsFirstTouch+(strlen(AbsFirstTouch)-3),"\0");
            }
            firsttouchzht= atoi(zhtstr); 
            gotfirsttouch=2;
        }
        // get the absolute value of z for all pins touching
        if ((totalpasspins == TotalPinsAllSites) && (TotalPinsAllSites >= 1 )) {
            sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
            HandlerQuery(tmpstr,tempstr);
            if (strlen(tempstr) >= 1) {
                param=strrchr(tempstr, 'i')+1;
                strcpy(AbsAllTouch,param);
                strcpy(AbsAllTouch+(strlen(AbsAllTouch)-3),"\0");
            }
        }
        HandlerSet(sendstr);
        VarIterator Iter (&ctrl().programCtrl(), PinRecordName);
        for (site = 1; site < NumLoadedSites; site++)
            for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ()) {
                if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                    if (strcmp(PFflag,"PASS") == 0) {
                        //set the z height for the pins that passed
                        int zhtint=atoi(TCNum);
                        if (strcmp(ZHtArray[zhtint][site],"999")==0)
                            strcpy(ZHtArray[zhtint][site],zhtstr);
                    }
                }
            }

    }
    delete []sendstr;
    return TRUE;
}

bool CFaTIHooks::TWACZListACK(char* sendstr)
{
    bool rtnval = false;
    char twacresp[20];
    if (rtnval = HandlerQuery(sendstr, twacresp)) {
        if (!(rtnval = (int(twacresp[0]) == TWAC_ACK)))
            LogMsg("ZLIST message %S did not receive ACK. Rtn val : %s", sendstr, (int(twacresp[0] == TWAC_NACK) ? "NACK" : twacresp));
    }
    else LogMsg("TWACZListACK Query FAILED");
    return rtnval;
}


bool CFaTIHooks::TWACZPins (void)
{
    char passstr[4096]={'\0'},failstr[4096]={'\0'},sendstr[4096]={'\0'};

    char *PinName = NULL;
    char *TCNum = NULL;
    char *PinNum = NULL;
    char *PFflag = NULL;

    VarIterator Iter (&ctrl().programCtrl(), PinRecordName);
    for (int site = 1; site < NumLoadedSites; site++) {
        sprintf(passstr," ");
        sprintf(failstr," ");
        for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ()) {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                //          LogMsg("PinName=%s:TCNum=%s:PinNum=%s:PFflag=%s:site=%d", 
                //               PinName,TCNum,PinNum,PFflag,site);
                if ((strlen(PinName) > 0) && (strlen(TCNum) > 0)
                    && (strlen(PinNum) > 0)) {
                    if (strcmp(PFflag,"PASS") == 0) {
                        strcat(passstr, PinNum);
                        strcat(passstr,",");
                        strcat(passstr, TCNum);
                        strcat(passstr,";");
                        if (strlen(passstr)>=4000) {
                            sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d PASS=",site);
                            strcat(sendstr,passstr);
                            strcat(sendstr,")");
                            TWACZListACK(sendstr);
                            sprintf(passstr," ");
                        }
                    }
                    else
                        if (strcmp(PFflag,"FAIL") == 0) {
                        strcat(failstr, PinNum);
                        strcat(failstr,",");
                        strcat(failstr, TCNum);
                        strcat(failstr,";");
                        if (strlen(failstr)>=4000) {
                            sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d FAIL=",site);
                            strcat(sendstr,failstr);
                            strcat(sendstr,")");
                            TWACZListACK(sendstr);
                            sprintf(failstr," ");
                        }
                    }
                }
            }
        }
        sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d ",site);
        if (strlen(passstr) <= 1 )
            strcat(sendstr," PASS=NONE");
        else {
            strcat(sendstr,"PASS=");
            strcat(sendstr,passstr);
        }
        strcat(sendstr,")");
        TWACZListACK(sendstr);
        sprintf(sendstr,"ZLIST(PROBER=1 SITE=%d ",site);
        if (strlen(failstr) <= 1 )
            strcat(sendstr,"FAIL=NONE");
        else {
            strcat(sendstr,"FAIL=");
            strcat(sendstr,failstr);
        }
        strcat(sendstr,")");
        TWACZListACK(sendstr);
    }  //end of getting the pass/fail pin information for each site
    sprintf(sendstr,"ZLIST(PROBER=1");
    strcat(sendstr," SITE=END)");
    HandlerSet(sendstr); 
    return TRUE;
}


bool CFaTIHooks::TWACZDone (const std::string& seed)
{
    int  failcnt;
    char result[10]={'\0'};
    char tempstr[80],tmpstr[80];
    char outstr[80]={'\0'};
    char outstr1[80]={'\0'};
    char *param;
    char locdatastr[80];

    strcpy(locdatastr,seed.c_str()); 
// get the absolute value of z for final touch, this should include the overdrive
// response is EQM(PROBER=1 MSG="i24" RESP="i62218")
    if (TotalPinsAllSites >= 1) {
        sprintf(tmpstr,"EQM(PROBER=1 MSG=\"i24\" TIMO=500 TYPE=TEXT LENGTH=8)");
        HandlerQuery(tmpstr,tempstr);
        if (strlen(tempstr) >= 1) {
            param=strrchr(tempstr, 'i')+1;
            strcpy(AbsFinalTouch,param);
            strcpy(AbsFinalTouch+(strlen(AbsFinalTouch)-3),"\0");
        }
    }
    failcnt=0;
    char *PinName = NULL;
    char *TCNum = NULL;
    char *PinNum = NULL;
    char *PFflag = NULL;

    VarIterator Iter (&ctrl().programCtrl(), PinRecordName);
    for (int site = 1; site < NumLoadedSites; site++) {
        for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ()) {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                if ((strlen(PinName) >=1) && (strlen(TCNum) >=1)
                    && (strlen(PinNum) >=1)) {
                    if (strcmp(PFflag,"FAIL") == 0) {
                        if (failcnt == 0) {
                            sprintf(outstr,"\nPinNumber:TesterChannel:Site\n");
                            TestHeadConn->writeln(EV_DLOG, outstr);
                        }
                        strcat(outstr1, PinNum);
                        strcat(outstr1, "   :   ");
                        strcat(outstr1, TCNum);
                        strcat(outstr1, "   :   ");
                        strcat(outstr1, IntToAscii->itoa(site));
                        strcat(outstr1,"\n");
                        if (strlen(outstr1) >=60) {
                            TestHeadConn->writeln(EV_DLOG, outstr1);
                            sprintf(outstr1," ");
                        }
                        failcnt++;
                    }
                }
            }
        }
    }         //end of getting the pass/fail pin information
    if (failcnt >= 1)
        TestHeadConn->writeln(EV_DLOG, outstr1);
    strcpy(result,strtok(NULL," "));
    strcpy(FirstTouch,strtok(NULL," "));
    strcpy(AllTouch,strtok(NULL," "));
    strcpy(FinalSetting,strtok(NULL," "));
    sprintf(outstr, "ZSetup %s %s  %s  %s\n", result, FirstTouch, AllTouch, FinalSetting);
    strcpy(FirstTouch,strchr(FirstTouch,'=')+1);
    strcpy(AllTouch,strchr(AllTouch,'=')+1);
    strcpy(FinalSetting,strchr(FinalSetting,'=')+1);
    TestHeadConn->writeln(EV_DLOG, outstr);
// send the 3d information
    TWACAutoZLog();   

    // TWACProber->SendACK();              // OK, the string we got looks OK, time to figure out die to test

    ctrl().invoke("On EquipmentS:SendACK", "SendACK");

    TesterProfile(HANDLER_TEST_END, outstr, 0, 0);
    TesterProfile(TESTING_BEGIN, "Restart after AutoZ", 0, 0);
    ctrl().invoke("start poll", "Handler Timeout");
//    HandlerTimer.start(HandlerTimeout_ms);                    // Restart handler timeout timer
//    BinningTimer.start();                                     // Restart binning timer  : agilliga, mdua, verify what this does.
//    ReprobeTimer.start();                                     // Reset reprobe timer 
    return TRUE;
}

int CFaTIHooks::AutoZTest(const char* zheightstr, char* sendstr)
{
    std::string      passpins;
    std::string      failpins;
    int       totalpasspins;
    int       totalfailpins;
    char      sitestr[200];
    int       site;

    if (ctrl().setEvxaExpression("TIExecMiniDiags.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)
        LogMsg("FAILed to set TIExecMiniDiags");
    if (ctrl().setEvxaExpression("TIExecZTest.Typ.TIGlobalTypes", "TRUE") != EVXA::OK)
        LogMsg("FAILed to set TIExecZTest");
    ctrl().programCtrl().executeFlow(MINIDIAGS_FLOW, EVXA::WAIT);
    if (!EVXA_ChkError(ctrl().getEvxaStatus(), "FAILED to Execute ZSetupOpens")) {
        GetTestProgramExpression("TIZSetupPassNumPins.Meas", passpins, EVX_SHOW_MULTI_VALUE);
        GetTestProgramExpression("TIZSetupFailNumPins.Meas", failpins, EVX_SHOW_MULTI_VALUE);
        site=1;
std::cout << "passpins: " << passpins << std::endl;
std::cout << "failpins: " << failpins << std::endl;
       //  currpinstr = strtok(passpins.c_str(), ",");
       size_t curPos = 0, nextPos = std::string::npos;
       std::vector<int> l_sitePassPins;
       std::vector<int> l_siteFailPins;

       do {
            nextPos = passpins.find_first_of(",", curPos);
            size_t len = std::string::npos;
            if (std::string::npos != nextPos) {
                len = nextPos - curPos;
            }
            int val = 999;
            if (1 == sscanf(passpins.substr(curPos, len).c_str(), "%d", &val)) l_sitePassPins.push_back(val);
            else l_sitePassPins.push_back(999);
            curPos = nextPos+1;
        } while (std::string::npos != nextPos);

       do {
            nextPos =failpins.find_first_of(",", curPos);
            size_t len = std::string::npos;
            if (std::string::npos != nextPos) {
                len = nextPos - curPos;
            }
            int val = 999;
            if (1 == sscanf(failpins.substr(curPos, len).c_str(), "%d", &val)) l_siteFailPins.push_back(val);
            else l_siteFailPins.push_back(999);
            curPos = nextPos+1;
        } while (std::string::npos != nextPos);
        
        TotalPinsAllSites = 0;
        totalpasspins = 0;
        totalfailpins = 0;
        strcpy(sendstr, "ZRESULT(PROBER=1");
        strcpy(sitestr, "\0");
        for (site = 1; site < NumLoadedSites; site++) {
            totalpasspins += l_sitePassPins[site-1];
            if ((l_sitePassPins[site-1] >=1) && (gotfirsttouch == 0))
                gotfirsttouch = 1;
            totalfailpins += l_siteFailPins[site-1];
            TotalPins[site] = l_sitePassPins[site-1] + l_siteFailPins[site-1];
            TotalPinsAllSites+=TotalPins[site];
            sprintf(sitestr, " SITE=%d TOTAL=%d PASS=%d FAIL=%d;", site, TotalPins[site],l_sitePassPins[site-1], l_siteFailPins[site-1]);
            strcat(sendstr, sitestr);           
        }
        strcat(sendstr, ")");

        if (TotalPinsAllSites > 0) {
            const int starstrlen = 50;
            char  starstr[starstrlen];
            char  outstr[TYPSTRLEN];
            int ii;
            for ( ii=0; ii < ((starstrlen*totalpasspins)/TotalPinsAllSites); ii++) {
                starstr[ii] = '*';
            }
            for ( ii = ii; ii < starstrlen; ii++) {
                starstr[ii] = ' ';
            }
            starstr[starstrlen-1] = '|';
            sprintf(outstr, "Z=%4s   F=%4d   P=%4d   %50s\n", zheightstr, totalfailpins, totalpasspins, starstr);
            TestHeadConn->writeln(EV_DLOG, outstr);
        }
        return totalpasspins;
    }
    else {
        return -1;
    }
    if (ctrl().setEvxaExpression("TIExecZTest.Typ.TIGlobalTypes", "FALSE") != EVXA::OK)
        LogMsg("FAILed to reset TIExecZTest");
    return 0; // jimp
}

bool CFaTIHooks::HandlerAutoZWaitForUnits()
{
#if defined(ANDREW)
    boolean commOK;
    char recvstr[HANDLERSTRSIZE];
    char *siteptr;
    int sitecntr=0;
    do {
        if (CheckForUnitsP849()) {
            strcpy(recvstr, P849.GetRecvMsg());
            LogHandlerComm(0, P849.GetRecvMsg());
            siteptr = strtok(recvstr, ",;");
            while (siteptr) {
                sitecntr++;
                siteptr = strtok(NULL, ",;");
            }
            if (sitecntr == num_loaded_sites) {
                return TRUE;
            }
            else if (sitecntr > 0) {
                LogError("HandlerAutoZ requires all sites populated, only %d sites are populated", sitecntr);
                return FALSE;
            }
        }
        else {
            LogError("HandlerAutoZ communication error");
            return FALSE; 
        }
        ms_sleep(25);    
    } while (sitecntr == 0);
#endif
    return true;  // jimp
}

/*****************************************************************************
  TWACAutoZLog will do the logging of the TWAC AutoZ.  The format is 5 lines 
  per record : 
  line 1 : #<date>,<time>,<tester>,<progname>,<card_type>,<num_site>,
           <num_pins>,<overtravel>,<stdprog_ver>,<probecardid>
  line 2 : <first touch>,<all touch>, <final setting>, <Abs FirstTouch>, 
           <Abs AllTouch>, <Abs Final Setting>
  line 3 : <DutPin>,<DutPin>,...<DutPin>
  line 4 : <chan1>,<chan2>...<chanN>
  line 5 : <chan1-Zht>,<chan2-Zht>,...<ChanN-ZHt>   

******************************************************************************/

void CFaTIHooks::TWACAutoZLog()
{
    char passpinlst[4096] = {'\0'};
    char passtcpinlst[4096] = {'\0'};
    char zhtbuf[4096] = {'\0'};
    char numsites[TYPSTRLEN] = {'\0'};
    char tempstr[TYPSTRLEN] = {'\0'};
    char loadboardid[TYPSTRLEN] = {'\0'};
    char MsgBuf[4096] = {'\0'};
    char DateTime[DATETIME_BUF_SIZE] = {'\0'};
    struct timeval tp;
    struct timezone *tzp = NULL;

// Build file name and check access to directory 
    boolean stop = FALSE;
    char outfilestr[MAX_PATH+1];
    strcpy(outfilestr, FusionAppsPath);
    strcat(outfilestr, TesterName.c_str());
    strcat(outfilestr, "/TI_apps/");
    mode_t saveumask = umask(0);
    if (!(access(outfilestr, W_OK) == 0)) {
        if (!(mkdir(outfilestr, S_IRWXU | S_IRWXG | S_IROTH | S_IWOTH | S_IXOTH) == 0)) {
            fprintf(stderr, "Could not make directory %s\n", outfilestr);
            stop = TRUE;
        }
    }
    umask(saveumask);
    if (!stop) {
        strcat(outfilestr, TWACAutoZLogFile);
    }
    ProgramControl* program = &ctrl().programCtrl();
    gettimeofday(&tp,tzp);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y,%H:%M:%S ", localtime(&tp.tv_sec));
    strcpy(tempstr, GetTestProgramExpression(program, "TICardType.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    strcpy(loadboardid,GetTestProgramExpression(program, "TIProbeCard.Typ.TIGlobalTypes",EVX_SHOW_VALUE));
    char *PinName = NULL;
    char *TCNum = NULL;
    char *PinNum = NULL;
    char *PFflag = NULL;
    if (strlen(loadboardid) < 1) {
        sprintf(loadboardid,"\"");
    }
    strcpy(numsites, IntToAscii->itoa(NumLoadedSites));
    sprintf(MsgBuf,"#%s,%s,%s,%s,%s,%d,%s,%s,%s", DateTime, TesterName.c_str(), m_DeviceProgram.c_str(), tempstr, 
            numsites, TotalPinsAllSites, overtravel, STR_REV_NUM,loadboardid);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);      //line 1
    sprintf(MsgBuf,"%s,%s,%s,%s,%s,%s", FirstTouch, AllTouch, FinalSetting, 
            AbsFirstTouch, AbsAllTouch, AbsFinalTouch);
    WriteTIFile(outfilestr, "a", MsgBuf, NOROLLOVER);      //line 2

    VarIterator Iter (program, PinRecordName);
    for (int site =1;site<=NumLoadedSites;site++) {
        passpinlst[0] = '\0';
        for (Iter.PinStart(site); !Iter.PinDone (); Iter.PinNext ()) {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                if (strlen(PinNum) > 0) {
                    strcat(passpinlst, PinNum);
                    strcat(passpinlst,",");
                    if ( strlen(passpinlst) >=3000) {
                        sprintf(MsgBuf,"%s", passpinlst);
                        WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 3
                        passpinlst[0] = '\0';
                    }
                }
            }
        }
        if (strlen(passpinlst) >=3) {
            sprintf(MsgBuf,"%s", passpinlst);
            WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);        //finish up line 3
        }
    }

    for ( int site1 =1;site1<=NumLoadedSites;site1++) {
        passtcpinlst[0] = '\0';
        for (int jj = Iter.PinStart(site1); !Iter.PinDone (); jj = Iter.PinNext ()) {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                if (strlen(TCNum) > 0) {
                    strcat(passtcpinlst, TCNum);
                    strcat(passtcpinlst,",");
                    if ( strlen(passtcpinlst) >=3000) {
                        sprintf(MsgBuf,"%s", passtcpinlst);
                        WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 4
                        passtcpinlst[0] = '\0';
                    }
                }
            }
        }
        if (strlen(passtcpinlst) >= 3) {
            sprintf(MsgBuf,"%s", passtcpinlst);
            WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //finsh up line 4
        }
    }

    for ( int site2 =1;site2<=NumLoadedSites;site2++) {
        zhtbuf[0] = '\0';
        for (int kk = Iter.PinStart(site2);!Iter.PinDone (); kk = Iter.PinNext ()) {
            if (Iter.PinGetVariables (PinName, PinNum, TCNum, PFflag)) {
                if (strlen(TCNum) > 0) {
                    int zhtint=atoi(TCNum);
                    strcat(zhtbuf,ZHtArray[zhtint][site2]);          
                    strcat(zhtbuf,",");
                    if ( strlen(zhtbuf) >=3000) {
                        sprintf(MsgBuf,"%s",zhtbuf);
                        WriteTIFile(outfilestr, "a", MsgBuf, FALSE, NOROLLOVER);      //line 5
                        zhtbuf[0] = '\0';
                    }
                }
            }
        }
        if (strlen(zhtbuf) >=3) {
            sprintf(MsgBuf,"%s",zhtbuf);
            WriteTIFile(outfilestr, "a", MsgBuf, NOROLLOVER);      //finish up line 5
        }
    }
}


void CFaTIHooks::PutTWData(const char *datastr, const boolean wait)
{
    if (DUMP_TESTWARE_TO_SCREEN) {
        ctrl().debugStream("TestWareComm: ") << datastr << std::endl;
    }
    else {
        char recvstr[5];
        TestWareComm(datastr, recvstr, wait);
    }
}

bool CFaTIHooks::TestWareComm(const char* sendstr, char *recvstr, const bool wait)
{
    //DBG_VAL(sendstr);
    //DBG_VAL(CurrentTestWareState);
    TestWareState currstate = CurrentTestWareState;
    if (TestWareCheckState(sendstr, currstate)) {
        CurrentTestWareState = currstate;
        //    char  statechar = sendstr[0];
        if (!TestWareCheck()) {
            LogTestWareError("TestWare not ready", "", 0);
            return FALSE;
        }
        int rtnval;
        if ((rtnval = TestWareIO->SendAndRecv(sendstr)) == 1) {
            strcpy(recvstr, TestWareIO->GetRecvMsg());
            return TRUE;
        }
        else if (2 == rtnval) {
            if (wait) {
                TestWareRead(sendstr, recvstr);
            }
            return TRUE;
        }
        else {
            LogTestWareError("TW SendAndRecv FAILED", sendstr, 0);
            return FALSE;
        }
    }
    return FALSE;
}


int CFaTIHooks::CheckDataCheckTestSPCRules()
{
#if defined (JIMP)
    char *datacheckstring = '\0';
    return ReadTdcodeStatusString(datacheckstring);      // 0 means Tdcode = OK; 1 means nonTestSPC DataCheck
#endif
    return 0;
}


int CFaTIHooks::CheckTdcodeStatus()
{
    int tdcodestatus = TDCODE_UNKNOWN;
    char twresponse[10];
    if (TestWareClearPipe()) {
        if (TestWareComm("Q", twresponse)) {
            if (twresponse[0] == TWAC_ACK) {
                switch (twresponse[1]) {
                case '0' : tdcodestatus = ACK0;
                case '1' : tdcodestatus = ACK1;
                case '3' : tdcodestatus = ACK3;
                case '4' : tdcodestatus = ACK4;
                default  : tdcodestatus = TDCODE_UNKNOWN;
                }
            }
            else if (twresponse[0] == TWAC_NACK) {
                switch (twresponse[1]) {
                case '2' : tdcodestatus = NAK2;
                case '3' : tdcodestatus = NAK3;
                default  : tdcodestatus = TDCODE_UNKNOWN;
                }
            }
            else {
                tdcodestatus = TDCODE_UNKNOWN;

            }
        }
        else {
            tdcodestatus = TDCODE_COMMERR;
        }
    }
    else {
        tdcodestatus = TDCODE_COMMERR;
    }
    return tdcodestatus;
}

bool CFaTIHooks::TestWareRead(const char* sendstr, char* recvstr)
{
    int rtnval;
    bool is_wait = FALSE;
    const long RETRY_DELAY_ms = 7;
    const int USER_LOG_INTERVAL = 10000;   // Number of RETRY_DELAYs to wait between user notifications
    int usernotify = 0;
    ms_timer response_time;
    bool OEETestEndSent = FALSE;
    const long TESTWARE_OEE_TIMEOUT = 2500; // Timeout in ms until a TestWare stop OEE message is sent

    response_time.start();
    WaitingResponse = TRUE;
    while ((rtnval = TestWareIO->Recv()) == 2) {
        ms_sleep(RETRY_DELAY_ms);
        usernotify++;
        if (response_time.elapsed_ms() > TESTWARE_OEE_TIMEOUT) {
            if ((sendstr[0] == 'D') && !OEETestEndSent) {
                OEETestEndSent=true;
                // jimp  ctrl().invoke("Suspend");  // Force bin of devices.
                ctrl().invoke("EndActiveTests", "ErrorBin");  // Force bin of devices.
                ctrl().invoke("clear poll", "HeartBeat");
                TesterProfile(TESTING_END, "Stop for TestWare timeout", 0, 0);
                char tdcodestr[20];
                TesterProfile(HANDLER_TIMEOUT, "TestWare timeout", 0, 0);
                HandlerRedLight(TRUE);
                if (ctrl().setEvxaExpression("TdcodeWait.Typ.TIGlobalTypes", "TRUE") != EVXA::OK) {
                    std::string errStr("FAILED to set TdcodeWait");
                    EVXA_ChkError(ctrl().getEvxaStatus(), errStr);
                }
                int twstatus = CheckDataCheckTestSPCRules();
                if (twstatus > 1) {
                    sprintf(tdcodestr, "TestSPC DataCheck %d", twstatus);
                    TesterProfile(DATACHECK_EVENT, tdcodestr, 0, 0);
                }
                else if (twstatus == 1) {
                    TesterProfile(DATACHECK_EVENT, "NonTestSPC DataCheck", 0, 0);
                }
                else {
                    TesterProfile(DATACHECK_EVENT, "Tdcode UNKNOWN STOP", 0, 0);
                }
            }
        }
        if ((usernotify % USER_LOG_INTERVAL) == 0) {
            if (!is_wait) { // log once
                LogTestWareError("Waiting on TestWare response", sendstr, rtnval);
                is_wait = TRUE;
            }
            // keep bugging user till they fix it (no other way out of this loop!)
            NotifyUser("Waiting on TestWare response for %7d seconds. Please check TestWare tool bar for errors.", response_time.elapsed()/1000);
        }
    }
    if (OEETestEndSent) {
        if (ctrl().setEvxaExpression("TdcodeWait.Typ.TIGlobalTypes", "FALSE") != EVXA::OK) {
            std::string errStr("FAILED to clear TdcodeWait");
            EVXA_ChkError(ctrl().getEvxaStatus(), errStr);
        }
        HandlerRedLight(FALSE);
        TesterProfile(HANDLER_RESTART, "Restart after TestWare response", 0, 0);
        TesterProfile(TESTING_BEGIN, "Wait for StartTest after TestWare timeout", 0, 0);
    }
    if (is_wait) { // log the recovery
        zstr recmsg;
        recmsg << "TestWare responded after " << response_time.elapsed() << " milliseconds";
        LogTestWareError(recmsg.c_str(), sendstr, rtnval);
    }

    WaitingResponse = FALSE; // make sure this is after the recovery log
    if (rtnval == 1) {
        strcpy(recvstr, TestWareIO->GetRecvMsg());
        return TRUE;
    }
    else {
        LogTestWareError("Got error waiting for TestWare response", sendstr, rtnval);
        return FALSE;
    }
    return FALSE;  // added so shouldn't get here.
}


void CFaTIHooks::HandlerRedLight(boolean onoff)
{
    char command[HANDLERSTRSIZE];
    if (onoff) {
        strcpy(command, GetHandlerCommandStrings(HandlerType, HandlerRedLightOn));
    }
    else {
        strcpy(command, GetHandlerCommandStrings(HandlerType, HandlerRedLightOff));
    }
    if (strlen(command) > 0) {
        HandlerSet(command);
    }
}


bool CFaTIHooks::HandlerSetIntocontactor(bool disable, VerifyHandlerMessage verify)
{
    bool result = true;
    char inquiry[HANDLERSTRSIZE];

    if (disable) {
        strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerDisableContactor));
    }
    else {
        strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerEnableContactor)); 
    }

    if (strlen(inquiry)>0)
        HandlerSet(inquiry);

    return result;
}

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::HandlerRetractAllDevices()
{
    char inquiry[HANDLERSTRSIZE] = "";
    char inquiry1[HANDLERSTRSIZE] = "";
    long insertwait = HANDLERINSERTWAIT;

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerRetractAll));
    if (strlen(inquiry)>0)
        HandlerSet(inquiry);
//
//  Special case handlers - Still need to figure out how to remove from here
//
    switch (HandlerType) {
    case Yokogawa_HS2040_RS232  : 
    case Advantest_LH4_RS232  : 
        {
            HandlerSetIntocontactor(TRUE, Verify);
            strcpy(inquiry, "AE retract");
            HandlerSet(inquiry);
        }
    case MultiTest9308_RS232:
    case MultiTest9918_RS232:
        {
            for (int site=1;site<NumLoadedSites; site++) {
                sprintf(inquiry1,"BB%d",site);
                HandlerSet(inquiry1);
                ms_sleep(insertwait);
            }
        }
        break;
    default:;
    }
}

/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::HandlerInsertAllDevices()
{
    char inquiry[HANDLERSTRSIZE]= "";
    char inquiry1[HANDLERSTRSIZE]= "";
    long insertwait = HANDLERINSERTWAIT;
    char response[HANDLERSTRSIZE]= "";
    char waiting_inquiry[HANDLERSTRSIZE];
    strcpy(waiting_inquiry, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady));

    strcpy(inquiry, GetHandlerCommandStrings(HandlerType, HandlerInsertAll));
    if (strlen(inquiry)>0)
        HandlerSet(inquiry);

//
//  Special case handlers - Still need to figure out how to remove from here
//

    switch (HandlerType) {
    case Yokogawa_HS2040_RS232:
    case Advantest_LH4_RS232  : 
        {
            HandlerSetIntocontactor(TRUE, Verify);
            HandlerSet("AE contact");
            HandlerSetIntocontactor(FALSE, Verify);
        }
    case MultiTest9308_RS232:
    case MultiTest9918_RS232:
        {
            for (int site=1;site<NumLoadedSites; site++) {
                sprintf(inquiry1,"BC%d",site);
                HandlerSet(inquiry1);
                ms_sleep(insertwait);
            }
        }
        break;
    default: ;
    }

// Log results 

    HandlerQuery(waiting_inquiry, response, EMPTY_STR_OK);
    LogMsg("Reinserting devices after cal, handler response is %s", response);
}



/*****************************************************************************
* *** HandlerReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::HandlerReprobe(int site)
{
    bool HandlerReprobe_result = true;
    const int OFFSET_A = 96;                // Offset from ASCII NULL (0) to 'a' (97)
    char inquiry[HANDLERSTRSIZE] = {'\0'};

    ms_sleep(200);
    switch (HandlerType) {
    case DeltaFlexRS232: 
    case DeltaRFSRS232: 
    case DeltaCastleRS232: 
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case Advantest_LH4_RS232:
    case Yokogawa_HS2040_RS232:
    case KuwanoRS232: {
            if (HandlerType==Yokogawa_HS2040_RS232)
                HandlerSetIntocontactor(TRUE, NoVerify);
            sprintf(inquiry, "AE %c reprobe", (char) (site+OFFSET_A));  // Offset from '1' to 'a'
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
            if (HandlerType==Yokogawa_HS2040_RS232)
                HandlerSetIntocontactor(FALSE, NoVerify);
            ms_sleep(200);
        }
        break;
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
    case DeltaSummitRS232: {
            sprintf(inquiry, "AE reprobe %1d", site);
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
        }
        break;
    case Delta1688RS232: {
            HandlerReprobe_result = HandlerSet("AE reprobe", NoVerify);

        }
        break;
    case MultiTestRS232: {
            HandlerSet("BB1", NoVerify);
            ms_sleep(400);
            HandlerReprobe_result = HandlerSet("BB1", NoVerify);
        }
        break;
    case MultiTest9308_RS232:
    case MultiTest9918_RS232:
        {
            sprintf(inquiry,"BC%d",site);
            HandlerReprobe_result = HandlerSet(inquiry, NoVerify);
            ms_sleep(400);
        }
        break;
    case Yokogawa_LT935_RS232: break;
    case SymTekKPRS232: break;
    case Rasco_SO3000_RS232: break;
    case Tesec_4380_RS232: break;
    default: return FALSE;
    }

    return HandlerReprobe_result;
}


/*****************************************************************************
* *** NotifyUser ***
*
*  DESCRIPTION:
*    Sends a message to the TI tester control interface (LoadFusion) to be
*    displayed to the user.
*****************************************************************************/
void CFaTIHooks::NotifyUser(const char* fmt, ...)
{
    zstr msg;
    va_list argp;
    va_start(argp, fmt);
    vsprintf(msg.tail(), fmt, argp);
    va_end(argp);
    msg.adjust();
    msg << "\n";
    TestHeadConn->writeln(EV_DLOG, msg); // for now write to dataviewer
}

/*****************************************************************************
* *** EnvironmentCompare ***
*
*  DESCRIPTION:
*    Reads an Environmental variable, compares to a string, returns result
*       TRUE if they match, FALSE if they do not
*****************************************************************************/
bool CFaTIHooks::EnvironmentCompare(const char* envvar, const char* comparestr)
{
    const char* environmentstring = getenv(envvar);
    if (environmentstring == NULL) return FALSE;
    if (strcmp(environmentstring, comparestr) == 0) return TRUE;
    else return FALSE;
}


/*****************************************************************************
* *** CheckForHandlerMessages ***
*
*  DESCRIPTION:
*    Checks Handling equipment to see if a new message is ready. 
*         If an existing message is already waiting, returns FALSE
*         If Polling has been turned off, returns FALSE
*         If no message is waiting, returns FALSE
*         If a new message is waiting, returns TRUE
*****************************************************************************/

// agilliga, mdua: Need to update this to use variables set in onLogCommunciations, 
// that will tell us when CE replied with a string > ""


bool CFaTIHooks::CheckForHandlerMessage()
{
    bool newmessage = FALSE;
    if (!HandlerMessageWaiting) {
        switch (HandlerCommClass) {
        case RS232Handler :
#if defined(ANDREW)
            if (BinningTimer.elapsed() > FTINDEXMIN) {  // It looks like this can be combined 
                //into an "&&"-ed if, but we need to be sure
                if (CheckForUnitsP849()) {                // the time has elapsed BEFORE doing the "CE"
                    if (atoi(P849.GetRecvMsg()) != 0) {    // not 0 means handler has parts
                        HandlerMessageWaiting = TRUE;
                        newmessage = TRUE;
                        LogMsg("RS232 HandlerMessageWaiting = %s", P849.GetRecvMsg());
                    }
                }
            }
#endif
            break;
        case TWACHandler : 
#if 0
            if (BinningTimer.elapsed() > PROBEINDEXMIN) { // It looks like this can be combined        
                //into an "&&"-ed if, but we need to be sure 
                if (TWACProber->Recv() == 1) {          // the time has elapsed BEFORE reading message
                    // 1 means TWAC has a message
                    HandlerMessageWaiting = TRUE;
                    newmessage = TRUE;
                    LogMsg("TWAC HandlerMessageWaiting = %s", TWACProber->GetRecvMsg());
                }
            }
#endif
            break;
        default :
            LogMsg("HandlerType = %d", HandlerType); 
            LogMsg("5. Unsupported Handler Type %d in CheckForHandlerMessage.", HandlerType);
            break;
        }
    }
    return newmessage;
}

/*****************************************************************************
* *** TIStartTest ***
*
*  DESCRIPTION:
*    Starts or restarts with all control handled
*****************************************************************************/
void CFaTIHooks::TIStartTest()
{
#if defined(JIMP)
    char starttype[20];
    EVXAStatus evxstat;
    m_userReset = false;
    HandlerGetDeviceID(program);
    UnitStartTime = time(NULL);
    if (current_insertion == 1) {
        LogHandlerComm(1, "STARTTEST INITIATED");
        evxstat = program->start(EVXA::NO_WAIT);
        strcpy(starttype, "start");
    }
    else {
        LogHandlerComm(1, "RESTARTTEST INITIATED");
        evxstat = program->restart(EVXA::NO_WAIT);
        strcpy(starttype, "restart");
    }
    if (!CheckProgramStart(program, evxstat, starttype)) {
        SetTestStartTimer(TestStartTimeout_ms);
    }
    TestInProgress = TRUE;                      // Set TestInProgress flag, test has been initiated
    HandlerGetChuckID();                        // Save the ChuckID of this part if available
    if (IsStripHandler) {
        TIStripHandlerStartTest();
    }
#endif
}

void CFaTIHooks::TIStripHandlerStartTest()
{
    HandlerGetXY();
    if (StartOfStrip) {
        HandlerGetStripID(StripID);
        //currhandler->HandlerCheckStripOutputReader();
    }
}


/*****************************************************************************
* *** PollSites ***
*
*  DESCRIPTION:
*    Calls QuerySites(). If no sites are ready the polling timer is started so
*    that QuerySites() is called at intervals until the handler responds
*    with message that parts are ready or a timeout occurs. If parts are ready
*    then QuerySites() will start the test program.
*    Returns true if there was no error.
*****************************************************************************/
bool CFaTIHooks::PollSites()
{
#if defined(JIMP)
    if (PollingEnabled && !TestInProgress) {
        // if no link then use a slower poll interval and look for a response
        if (!LinkEstablished) {
            if (CheckHandlerLink()) {
                LogMsg("Test for connection to handler passed. Polling set to OFF");
                SetPollingTimer(0);
            }
            else {
                LogMsg("Test for connection to handler passed. Polling set to %d", CHECKLINK_DELAY);
                return SetPollingTimer(CHECKLINK_DELAY);
            }
        }
        // if QuerySites finds parts ready then return (Test will have been executed, polling to 0)
        if (QuerySites(program)) {
            return TRUE;
        }

        // if no parts, no error and already have polling timer running then return
        if (Polling) {
            return TRUE;
        }

        // start PERIODIC poll timer
        return SetPollingTimer(PollingInterval_ms);
    }
    else {
        if (TestInProgress) {
            LogMsg("ERROR : Attempt to PollSites while testing. Setting Poll time to 0.");
        }
        return SetPollingTimer(0);
    }
#endif
    return true;
}

/*****************************************************************************
* *** SetProgramXYVariables ***
*
*  DESCRIPTION: Calculates X, Y, TW_X, and TW_Y, formats to send the program, 
*               and sends them with setExpression
*****************************************************************************/
void CFaTIHooks::SetProgramXYVariables(int* sitevals, int* xvals, int* yvals)
{
    char AllX[4096] = "Site(";
    char AllY[4096] = "Site(";
    char AllTWX[4096] = "Site(";
    char AllTWY[4096] = "Site(";
    int site;

    for (site=1; site < NumLoadedSites; site++) {
    long l_x = 0, l_y = 0, l_z = 0;
    if (ctrl().isMappingEquipment()) ctrl().getMapCoOrdinates(site-1, l_x, l_y, l_z);
        if (sitevals[site]) {
            strcat(AllX, IntToAscii->itoa(l_x));
            strcat(AllY, IntToAscii->itoa(l_y));
            strcat(AllTWX, ctrl().get("Current Equipment:TW_X", (site-1)).c_str());
            strcat(AllTWY, ctrl().get("Current Equipment:TW_Y", (site-1)).c_str());
        }
        else {
            strcat(AllX, "0");
            strcat(AllY, "0");
            strcat(AllTWX, "0");
            strcat(AllTWY, "0");
        }
        if (site == NumLoadedSites-1) {
            strcat(AllX, ")");
            strcat(AllY, ")");
            strcat(AllTWX, ")");
            strcat(AllTWY, ")");
        }
        else {
            strcat(AllX, ", ");
            strcat(AllY, ", ");
            strcat(AllTWX, ", ");
            strcat(AllTWY, ", ");
        }
    }

    //ProgramControl* program = &ctrl().programCtrl();
    if (ctrl().setEvxaExpression("TIXcoordinate.Typ.TIGlobalTypes", AllX) != EVXA::OK)
        LogMsg("FAILed to set TIXcoordinate");
    if (ctrl().setEvxaExpression("TIYcoordinate.Typ.TIGlobalTypes", AllY) != EVXA::OK)
        LogMsg("FAILed to set TIYcoordinate");
    if (ctrl().setEvxaExpression("STPTWX.Typ.TIGlobalTypes", AllTWX) != EVXA::OK)
        LogMsg("FAILed to set TWXcoordinate");
    if (ctrl().setEvxaExpression("STPTWY.Typ.TIGlobalTypes", AllTWY) != EVXA::OK)
        LogMsg("FAILed to set TIYcoordinate");

}




/*****************************************************************************
* *** LogTestWareError ***
*
*  DESCRIPTION:
*    Logs message to testwareerrorlog file
*****************************************************************************/

void CFaTIHooks::LogTestWareError(const char* errstr, const char* sendstr, int status)
{
    char MsgBuf[ERROR_BUF_SIZE] = {'\0'};
    char DateTime[DATETIME_BUF_SIZE] = {'\0'};
    BuildDateTimeString(time(0), DateTime);
    sprintf(MsgBuf," %24s %4s %40s Status=%3d %s", DateTime, STR_REV_NUM, errstr, status, sendstr);

    char outfilestr[MAX_PATH+1];
    BuildFileNameString(outfilestr, TestWareErrorFile, TesterName.c_str(), Head);
    WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
}

void CFaTIHooks::TestWareAddPMessage(const char* pmessage)
{
    if ((int)PendingTestWarePMessages.size() > PENDING_MSGS_WARN_SIZE) {
        LogMsg("Pending TW P messages buffer size %d exceeds limit of %d - Attempting TWSend", PendingTestWarePMessages.size(), PENDING_MSGS_WARN_SIZE);
        SendPendingTestWarePMessages(PendingTestWarePMessages);
    }
    PendingTestWarePMessages << pmessage << ",";                // Add the new P message
}

void CFaTIHooks::SendPendingTestWarePMessages(zstr pmessages)
{
    char* pendingmsg = strtok(pmessages.ptr(), ",");
    while (pendingmsg != NULL) {
        PutTWData(pendingmsg);
        pendingmsg = strtok(NULL, ",");
    }
    PendingTestWarePMessages.reset();
}

void CFaTIHooks::TestWareNewSegment(void)
{
    ctrl().debugStream("Testware New Segment creation", true);
    char l_dataStr[8192];    

    MakeTWSegmentData(l_dataStr);
    PutTWData(l_dataStr);
    if (PendingTestWarePMessages.size())
        SendPendingTestWarePMessages(PendingTestWarePMessages);
    if (m_TISMS370Lot.compare(m_TWCurrentSMS370Lot) != 0) {
        m_TWCurrentSMS370Lot = m_TISMS370Lot;
        SendTWNewLotData();
    }
    TWStepNum = 0;
    TestWareDMessageState = FALSE;
}

void CFaTIHooks::TestWareEndSegment(const char* lcestr, const char* badexitstr, boolean EMsgOnly)
{
    char estring[20];
    char eosdata[TestWareMaxLength]="";
    boolean TWwait = WAIT;

    if (TestWareDMessageState) {
        strcpy(estring, lcestr); 
    }
    else {
        TestWareAddPMessage("P HANDLER=1 EVENT=[ABORT:NO_D_MSG;]");
        SendPendingTestWarePMessages(PendingTestWarePMessages);
        strcpy(estring, "ABORT"); 
    }

    if (EMsgOnly) {
        TWwait = NOWAIT;
    }
    else {
        if (!XYMode) {
            SendTWEndOfSegmentPMessage();
        }
    }

    MakeTWEndOfSegmentData(eosdata, estring, badexitstr, EMsgOnly);
    PutTWData(eosdata, TWwait);
}

char* CFaTIHooks::FindNumberInResponse(char *respstr)
{
    char* newstart;
    char* response;
    size_t newlen=0;
    response = strstr(respstr, "RESP=");
    if (response != NULL) {
        newstart = response + strcspn(response, "0123456789");
        newlen = strspn(newstart, "0123456789.");
        newstart[newlen]= '\0';
    }
    else {
        LogError("Bad message format : %s", respstr);
        newstart = respstr;
        newstart[0] = '\0';
    }
    return newstart;
}

void CFaTIHooks::SerializeTWEndOfUnitHeader(char *datastr, int site, int serial)
{
    long l_x, l_y, l_z;
    l_x = l_y = l_z = 0;
    if (XYMode) ctrl().getMapCoOrdinates(site-1, l_x, l_y, l_z);
    if (HandlerCommClass == TWACHandler) {
        // sprintf(datastr, "%s X=%s Y=%s", datastr, Xcoordinate, Ycoordinate);   // For TWAC, send X/Y or Site1 for all sites
        if (XYMode) ctrl().getMapCoOrdinates(0, l_x, l_y, l_z); // From handler.cxx, look like this should be the reference cor-ords
        sprintf(datastr, "%s X=%02ld Y=%02ld", datastr, l_x, l_y);   // For TWAC, send X/Y or Site1 for all sites
    }
    else if (HandlerCommClass == RS232Prober) {
        // sprintf(datastr, "%s X=%d Y=%d", datastr, xcoords[site], ycoords[site]);
        sprintf(datastr, "%s X=%ld Y=%ld", datastr, l_x, l_y);
    }
    else {
        sprintf(datastr, "%s UNIT=%d", datastr, serial);
        if (IsStripHandler) {
            // sprintf(datastr, "%s X=%d Y=%d", datastr, xcoords[site], ycoords[site]);
            sprintf(datastr, "%s X=%ld Y=%ld", datastr, l_x, l_y);
        }
    }
    sprintf(datastr, "%s SITE=%d", datastr, site);
}

void CFaTIHooks::MakeTWEndOfUnitHeader(char *datastr, int site, int serial)
{
    if (HandlerCommClass == TWACHandler) {
        strcpy(datastr, "D PROBER=1");
    }
    else if (HandlerCommClass == RS232Prober) {
        strcpy(datastr, "D PROBER=1");
    }
    else {
        strcpy(datastr, "D HANDLER=1");
    }
    SerializeTWEndOfUnitHeader(datastr, site, serial);
}

// void CFaTIHooks::MakeTWEndOfUnitData(char *datastr, int site, int bin, const char* softbinname, 
void CFaTIHooks::MakeTWEndOfUnitData(std::string &twStr, const long &deviceNumber, const binInfo &currentBinInfo)
{
    int site = (currentBinInfo.siteNumber+1);
    char datastr[4096];
    memset(datastr, 0, sizeof(datastr));
    const int MAXDATETIME = 40;
    MakeTWEndOfUnitHeader(datastr, site, deviceNumber);
    long l_x = 0, l_y = 0, l_z = 0;
    if (ctrl().isMappingEquipment()) ctrl().getMapCoOrdinates(site-1, l_x, l_y, l_z);
    if (IsStripHandler) {
        sprintf(datastr, "%s LDFX=%ld LDFY=%ld", datastr, l_x, l_y);
        sprintf(datastr, "%s LDFSTRIP=\"%s\"", datastr, StripID);
    }
    strcat(datastr, " UNIT_START_TIME=");
    char timestr[MAXDATETIME];
    long lTime = 0;
    if (currentBinInfo.retest) lTime = m_profileData.retest().eventTime(site-1).tv_sec;
    else lTime = m_profileData.test().eventTime(site-1).tv_sec;
    strftime(timestr, MAXDATETIME, "\"%m/%d/%Y %T\"", localtime(&lTime));
    strcat(datastr, timestr);
    strcat(datastr, " STEPNUM=");
    strcat(datastr, IntToAscii->itoa(TWStepNum));
    strcat(datastr, " TW_HANDLER_BIN=");
    strcat(datastr, IntToAscii->itoa(currentBinInfo.hardBin));

    if (currentBinInfo.softBinID.length() > 1) {
        strcat(datastr, " SBINNAME=");
        strcat(datastr, "\"");
        strcat(datastr, currentBinInfo.softBinID.c_str());
        strcat(datastr, "\"");
    }
// sprintf(datastr, "%s %02ld", datastr, currentBinInfo.softBin);

    if (strlen(TIChuckID[site]) > 0) {
        strcat(datastr, " CHUCKID=");
        strcat(datastr, "\"");
        strcat(datastr, TIChuckID[site]);
        strcat(datastr, "\"");
    }


    strcat(datastr, " TESTTIME=");
// Site -1 as above when grabbing from currentBinInfo we did site+1
    sprintf(datastr+strlen(datastr),"%f",(currentBinInfo.retest ? (MILLION*m_profileData.retest().lastTime(0.0, site-1)) : (MILLION*m_profileData.test().lastTime(0.0, site-1))));

    if (m_profileData.index().lastTime (0.0, site-1) > 0) {
        sprintf(datastr, "%s UNIT_INDEX_TIME=%d", datastr, (int)(MILLION*m_profileData.index().lastTime(0.0, site-1)));
        // strcat(datastr, " UNIT_INDEX_TIME=");
        // strcat(datastr, IntToAscii->itoa((int) (indextime*MILLION)));
    }

//  if (currentinsert != 1) {
//    strcat(datastr, " RETEST_FLG=");
//    strcat(datastr, IntToAscii->itoa(SaveReprobeBin[site]));
//  }

    if (currentBinInfo.retest) {
        strcat(datastr, " RETEST_FLG=");
        strcat(datastr, IntToAscii->itoa(SaveReprobeBin[site]));
    }

    strcat(datastr, " CLASS=");
    strcat(datastr, IntToAscii->itoa(currentBinInfo.softBin));

//strcat(datastr, "\n");
    twStr = datastr;
}

void CFaTIHooks::MakeTWEndOfSegmentData(char *datastr, const char *lcestr, const char *badexitstr, bool EMsgOnly)
{
    char autoadjqty[20];
    if (XYMode) {
        sprintf(datastr, "E PROBER=1 %s", badexitstr);
    }
    else {
        sprintf(datastr, "E HANDLER=1 LOT_CLOSE=%s", lcestr);
    }
    if (!EMsgOnly) {
        AddTWProgramExpression(&ctrl().programCtrl(), " SPC_STATUS=", "SPC_STATUS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        strcpy(autoadjqty, GetTestProgramExpression(&ctrl().programCtrl(), "RETEST_AUTOADJUST.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
        if (strcmp(autoadjqty, "0") != 0) {
            AddTWProgramExpression(&ctrl().programCtrl(), " UPDATE_SQTY=", "RETEST_AUTOADJUST.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        }
    }
    strcat(datastr, "\n");
}

void CFaTIHooks::MakeTWEndOfLotData(char* datastr)
{
    if (XYMode)
        strcpy(datastr, "P PROBER=1");
    else
        strcpy(datastr, "P HANDLER=1");

    char deviceprogram[512];
    char pgmbase[512];
    char pgmrev[5];
    strcpy(deviceprogram, GetTestProgramExpression(&ctrl().programCtrl(), "TIDeviceProgram.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    if (strlen(deviceprogram) > 0) {
        cpystr(pgmbase, deviceprogram, strlen(deviceprogram)-2);
        pgmbase[strlen(deviceprogram)-2] = '\0';
        cpystr(pgmrev, deviceprogram+strlen(deviceprogram)-2, 2);
        strcat(datastr, " LOTINFO=[PGMBASE:");
        strcat(datastr, pgmbase);
        strcat(datastr, ";");
        strcat(datastr, "PGMREV:");
        strcat(datastr, pgmrev);
        strcat(datastr, ";]");
    }
    strcat(datastr, "\n");
}

void CFaTIHooks::MakeTWEndOfLotLMessage(char* datastr)
{
    if (XYMode)
        strcpy(datastr, "L PROBER=1");
    else {
        ProgramControl* program = &ctrl().programCtrl();
        strcpy(datastr, "L HANDLER=1");
        AddTWProgramExpression(program, " RESCREEN_BINS=", "RESCREEN_BINS.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " SPCSTS=", "SPC_STATUS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " SPCFLG=", "SPCFLG.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " SPCRULE=", "SPCRULE.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " SPC_DTTM=", "SPC_DTTM.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " UTT_MATCH_FIRST_PASS=", "UTT_MATCH_FIRST_PASS.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " RETEST_ATTEMPT=", "RETEST_ATTEMPT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " RETEST_UTT=", "RETEST_UTT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " FINAL_HANDLER_COUNT=", "FINAL_HANDLER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TOTAL_PARTS_TESTED=", "TOTAL_PARTS_TESTED.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_CHUCKS_ENABLED_START=", "HNDLR_CHUCKS_ENABLED_START.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_CHUCKS_ENABLED_STOP=", "HNDLR_CHUCKS_ENABLED_STOP.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_TIMEOUT_COUNT=", "HNDLR_TIMEOUT_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_MENU_ENTERED=", "HNDLR_MENU_ENTERED.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_DIAGNOSTICS_COUNT=", "HNDLR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " MOTOR_DIAGNOSTICS_COUNT=", "MOTOR_DIAGNOSTICS_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " HNDLR_JAM_CODE=", "HNDLR_JAM_CODE.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " FIRST_GOOD_TESTER_COUNT=", "FIRST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " RETEST_GOOD_TESTER_COUNT=", "RETEST_GOOD_TESTER_COUNT.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN1=", "TESTER_GOOD_BIN1.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN1=", "OPER_GOOD_BIN1.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN2=", "TESTER_GOOD_BIN2.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN2=", "OPER_GOOD_BIN2.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN3=", "TESTER_GOOD_BIN3.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN3=", "OPER_GOOD_BIN3.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN4=", "TESTER_GOOD_BIN4.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN4=", "OPER_GOOD_BIN4.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN5=", "TESTER_GOOD_BIN5.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN5=", "OPER_GOOD_BIN5.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " TESTER_GOOD_BIN6=", "TESTER_GOOD_BIN6.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " OPER_GOOD_BIN6=", "OPER_GOOD_BIN6.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " LBID_STOP=", "LBID_STOP.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
        AddTWProgramExpression(program, " SEG_END_REASON=", "SEG_END_REASON.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    }
    strcat(datastr, "\n");
}

// SendTWPDLUnitData returns TRUE if DATA_LOG_START event occurred, FALSE if it did not
bool CFaTIHooks::SendTWPDLUnitData(int site, int serial)
{
    std::string headerStr("");
    std::string pdldata("");

    char headerBuf[256];
    memset(headerBuf, 0, sizeof(headerBuf));
    MakeTWEndOfUnitHeader(headerBuf, site, serial);
    headerStr = pdldata = headerBuf;
    bool varAdded = false;

    VarIterator Iter (&ctrl().programCtrl(), TWPDLRecordName);
    for (Iter.Start (site); !Iter.Done ();Iter.Next ()) {
        char *name = NULL;
        char *data = NULL;
        char *units = NULL;
        if (Iter.GetVariables (name, data, units)) {
            if (!IsBlankStr(name) && !IsBlankStr(data)) {
                size_t nameVarLen = strlen(name) + strlen(data);
                if ((varAdded) && ((int)(pdldata.length() + nameVarLen) > TestWareCheckLength)) {
                    m_twBinPerSite.push(pdldata.c_str());
                    pdldata = headerStr;
                    varAdded = false;
                }
                pdldata += " " + std::string(name) + "=" + std::string(data);
                varAdded = true;
            }
        }
    }
    if (varAdded) m_twBinPerSite.push(pdldata.c_str());
    return true;
}

void CFaTIHooks::SendTWEndOfSegmentPMessage()
{
    char headerstr[20];
    char datastr[TestWareMaxLength];
    ProgramControl* program = &ctrl().programCtrl();
    if (XYMode)
        strcpy(headerstr, "P PROBER=1");
    else
        strcpy(headerstr, "P HANDLER=1");
    program->clearStatus();
    int numbins = program->GetMaxBinObjects();
    EVXA_ChkError("GetMaxBinObjects");
    struct ProgramControlBinInfoStruct *binPtr = NULL;
    program->clearStatus();
    if (!EVXA_ChkError(program->GetBinInfo(binPtr), "GetBinInfo")) {
        int maxhbin;
        int maxsbin;
        int ii;
        int jj;
        int totalcount;
        int goodunits=0;
        int badunits=0;
        char addstr[512];
        char varnamestr[20];
        GetMaxBinNumbers(binPtr, numbins, maxhbin, maxsbin);

        strcpy(datastr, headerstr);
        strcpy(varnamestr, " CLSSUM=[");
        strcat(datastr, varnamestr);
        for (jj=0; jj<numbins; jj++) {
            if (strcmp(binPtr->d_bin_type[jj], "PASS")==0)
                goodunits+= binPtr->d_bin_count[jj];
            else
                badunits+= binPtr->d_bin_count[jj];
        }
        strcat(datastr, "0:");
        strcat(datastr, IntToAscii->itoa(badunits));
        strcat(datastr, ";1:");
        strcat(datastr, IntToAscii->itoa(goodunits));
        strcat(datastr, ";]");
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " BINSUM=[");
        strcat(datastr, varnamestr);
        for (ii=1; ii<= maxhbin; ii++) {
            totalcount = 0;
            for (jj=0; jj<numbins; jj++)
                if (binPtr->d_hwbin[jj] == ii)
                    totalcount+= binPtr->d_bin_count[jj];

            for (jj=0; jj<numbins; jj++)                // Send only used bins
                if (binPtr->d_hwbin[jj] == ii) {
                    strcpy(addstr, IntToAscii->itoa(ii));
                    strcat(addstr, ":");
                    strcat(addstr, IntToAscii->itoa(totalcount));
                    strcat(addstr, ";");
                    if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                        strcat(datastr, "]");
                        PutTWData(datastr);
                        strcpy(datastr, headerstr);
                        strcat(datastr, varnamestr);
                    }
                    strcat(datastr, addstr);
                    break;
                }
        }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " CATSUM=[");
        strcat(datastr, varnamestr);
        for (ii=1; ii<= maxsbin; ii++) {
            totalcount = 0;
            for (jj=0; jj<numbins; jj++)
                if (binPtr->d_swbin[jj] == ii)
                    totalcount+= binPtr->d_bin_count[jj];

            for (jj=0; jj<numbins; jj++)                // Send only used bins
                if (binPtr->d_swbin[jj] == ii) {
                    strcpy(addstr, IntToAscii->itoa(ii));
                    strcat(addstr, ":");
                    strcat(addstr, IntToAscii->itoa(totalcount));
                    strcat(addstr, ";");
                    if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                        strcat(datastr, "]");
                        PutTWData(datastr);
                        strcpy(datastr, headerstr);
                        strcat(datastr, varnamestr);
                    }
                    strcat(datastr, addstr);
                    break;
                }
        }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);
    }
    else
        LogMsg("Failed GetBinInfo in SendTWEndOfSegmentPMsg");
}

void CFaTIHooks::SendTWNewLotData()
{
    char headerstr[20];
    char varnamestr[20];
    char datastr[TestWareMaxLength];
    char addstr[512] = "";
    ProgramControl* program = &ctrl().programCtrl();
    if (XYMode)
        strcpy(headerstr, "P PROBER=1");
    else
        strcpy(headerstr, "P HANDLER=1");
    program->clearStatus();
    int numbins = program->GetMaxBinObjects();
    EVXA_ChkError("GetMaxBinObjects");
    struct ProgramControlBinInfoStruct *binPtr = NULL;
    program->clearStatus();
    if (!EVXA_ChkError(program->GetBinInfo(binPtr), "GetBinInfo")) {
        int maxhbin;
        int maxsbin;
        int ii;
        int jj;
        GetMaxBinNumbers(binPtr, numbins, maxhbin, maxsbin);

        strcpy(datastr, headerstr);
        strcat(datastr, " CLSLST=[FailBin:0;GoodBin:1]");
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " BINLST=[");
        strcat(datastr, varnamestr);
        for (ii=1; ii<= maxhbin; ii++)
            for (jj=0; jj<numbins; jj++) {
                if (binPtr->d_hwbin[jj] == ii) {
                    strcpy(addstr, IntToAscii->itoa(ii));
                    strcat(addstr, ":");
                    strcat(addstr, IntToAscii->itoa(ii));
                    strcat(addstr, ";");
                    if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                        strcat(datastr, "]");
                        PutTWData(datastr);
                        strcpy(datastr, headerstr);
                        strcat(datastr, varnamestr);
                    }
                    strcat(datastr, addstr);
                    break;
                }
            }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " BIN_PF_LST=[");
        strcat(datastr, varnamestr);
        for (ii=1; ii<= maxhbin; ii++)
            for (jj=0; jj<numbins; jj++)
                if (binPtr->d_hwbin[jj] == ii) {
                    strcpy(addstr, IntToAscii->itoa(ii));
                    strcat(addstr, ":");
                    if (strcmp(binPtr->d_bin_type[jj], "PASS")==0)
                        strcat(addstr, "P");
                    else
                        strcat(addstr, "F");
                    strcat(addstr, ";");
                    if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                        strcat(datastr, "]");
                        PutTWData(datastr);
                        strcpy(datastr, headerstr);
                        strcat(datastr, varnamestr);
                    }
                    strcat(datastr, addstr);
                    break;
                }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " CAT_PF_LST=[");
        strcat(datastr, varnamestr);
        for (ii=0; ii< numbins; ii++) {
            strcpy(addstr, IntToAscii->itoa(binPtr->d_swbin[ii]));
            strcat(addstr, ":");
            if (strcmp(binPtr->d_bin_type[ii], "PASS")==0)
                strcat(addstr, "P");
            else
                strcat(addstr, "F");
            strcat(addstr, ";");
            if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                strcat(datastr, "]");
                PutTWData(datastr);
                strcpy(datastr, headerstr);
                strcat(datastr, varnamestr);
            }
            strcat(datastr, addstr);
        }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);

        strcpy(addstr, "");
        strcpy(datastr, headerstr);
        strcpy(varnamestr, " CATLST=[");
        strcat(datastr, varnamestr);
        for (ii=1; ii<= maxsbin; ii++)
            for (jj=0; jj<numbins; jj++)
                if (binPtr->d_swbin[jj] == ii) {
                    strcpy(addstr, binPtr->d_bin_name[jj]);
                    strcat(addstr, ":");
                    strcat(addstr, IntToAscii->itoa(binPtr->d_swbin[jj]));
                    strcat(addstr, ";");
                    if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
                        strcat(datastr, "]");
                        PutTWData(datastr);
                        strcpy(datastr, headerstr);
                        strcat(datastr, varnamestr);
                    }
                    strcat(datastr, addstr);
                }
        strcpy(addstr, "]");
        strcat(datastr, addstr);
        PutTWData(datastr);
    }
    else
        LogMsg("Failed GetBinInfo in SendTWNewLotData");

    *addstr='\0';
    strcpy(varnamestr, " PATLST=[");
    sprintf(datastr,"%s %s",headerstr, varnamestr);
    int numpats = program->GetNumLoadedPatterns();
    const char ** pat_list = program->GetLoadedPatterns();
    for (int ii=0; ii< numpats; ii++) {
        if ((!pat_list[ii]) || (*pat_list[ii] == '\0')) {
            continue;
        }
        DBG_VAL(pat_list[ii]);
        sprintf(addstr,"%s:%d;",pat_list[ii],ii);
        if (((int)strlen(datastr) + (int)strlen(addstr)) >= TestWareCheckLength) {
            strcat(datastr, "]");
            PutTWData(datastr);
            sprintf(datastr,"%s %s",headerstr, varnamestr);
        }
        strcat(datastr, addstr);
    }
    strcat(datastr, "]");
    PutTWData(datastr);
}

bool CFaTIHooks::IsTWDataLogTimerNeeded()
{
    if ((HandlerCommClass != HandTestHandler) && CheckForHandlerMessage()) {
        TesterProfile(DATA_LOG_BEGIN, "Datalog > Index", 0, 0);
        return TRUE;
    }
    else {
        return FALSE; 
    }
}

void CFaTIHooks::MakeTWSegmentData(char *datastr)
{
    char tmpstr[TYPSTRLEN];
    char respstr[HANDLERSTRSIZE];
    char * numstr;

    ProgramControl* program = &ctrl().programCtrl();
    sprintf(LoadBoardID, "\"%s\"", GetTestProgramExpression(program, "TILoadBoardID.Meas", EVX_SHOW_VALUE));  // Save current LoadBoardID for Code19 log
    strcpy(TITestArea,  GetTestProgramExpression(program, "TITestAreaString.Typ.TIGlobalTypes", EVX_SHOW_VALUE));  // Save current TestArea for Code19 log
    strcpy(datastr, "S");
    if (XYMode) {
        strcat(datastr, " PROBER=1");
    }
    else
        strcat(datastr, " HANDLER=1");

    strcat(datastr, " PROG=");
    if (m_TWProg.size() > 0) {
        strcat(datastr, m_TWProg.c_str());
    }
    else if (m_DeviceProgram.size() > 0) {
        strncat(datastr, m_DeviceProgram.c_str(), MAXPROGNAME);
    }
    else {
        strcat(datastr, "unknown");
    }

    strcat(datastr, " TEST_PROGRAM=");
    strcat(datastr, m_DeviceProgram.c_str());

    strcat(datastr, " LOT=");
    char lotid[20];
    GetTesterSublot(program, lotid);
    strcat(datastr, lotid);

    if (XYMode) {
        strcat(datastr, " SLID=");
        strcat(datastr, WaferID);
        strcat(datastr, " ESDA_ID=");
        strcat(datastr, ESDAWaferID);
        strcat(datastr, " ROT=");
	
        // strcat(datastr, IntToAscii->itoa(WaferRotation));
        strcat(datastr, ctrl().get("Current Equipment:BOW:ROT").c_str());
        AddTWProgramExpression(program, " PROBERDEVICENAME=", "TIProberDeviceFile.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    }
    else {
        if (IsStripHandler) {
            strcat(datastr, " LDF_MAX_ROWS=");
            // strcat(datastr, TWMaxX);
            strcat(datastr, TWMaxX);
            strcat(datastr, " LDF_MAX_COLS=");
            // strcat(datastr, TWMaxY);
            strcat(datastr, TWMaxY);
            strcat(datastr, " ROT=");
           // strcat(datastr, IntToAscii->itoa(WaferRotation));
            strcat(datastr, ctrl().get("Current Equipment:BOW:ROT").c_str());
            strcat(datastr, " LDF_ORIGIN=");
            strcat(datastr, IntToAscii->itoa(orloc));
            InitStripGTRDataFile();
        }
        strcat(datastr, " SEG=01");
        AddTWProgramExpression(program, " SCREEN_TYPE=", "TIScreenType.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
        AddTWProgramExpression(program, " PINPKG=", "TIPINPKG.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    }

    if (HandlerCommClass == TWACHandler) {
        sprintf(tmpstr,"EQM(PROBER=1 MSG=\"ur0004\" TIMO=500 TYPE=TEXT LENGTH=40)");
        HandlerQuery(tmpstr,respstr);
        numstr = FindNumberInResponse(respstr);
        if (strlen(numstr) > 0) {
            strcat(datastr, " X_STEPSIZE=");
            strcat(datastr, numstr);
        }
        sprintf(tmpstr,"EQM(PROBER=1 MSG=\"ur0005\" TIMO=500 TYPE=TEXT LENGTH=40)");
        HandlerQuery(tmpstr,respstr);
        numstr = FindNumberInResponse(respstr);
        if (strlen(numstr) > 0) {
            strcat(datastr, " Y_STEPSIZE=");
            strcat(datastr, numstr);
        }


        if (ctrl().get("Current Equipment:BOW:XREF_VECTOR_MEAS").length()) {
            strcat(datastr, " XREF_VECTOR_MEAS=");
            // strcat(datastr, TWXRef);
            strcat(datastr, ctrl().get("Current Equipment:BOW:XREF_VECTOR_MEAS").c_str());
        }
        if (ctrl().get("Current Equipment:BOW:YREF_VECTOR_MEAS").length()) {
            strcat(datastr, " YREF_VECTOR_MEAS=");
            // strcat(datastr, TWYRef);
            strcat(datastr, ctrl().get("Current Equipment:BOW:YREF_VECTOR_MEAS").c_str());
        }
        if (ctrl().get("Current Equipment:BOW:WAF_DIAM_MEAS").length()) {
            strcat(datastr, " WAF_DIAM_MEAS=");
            // strcat(datastr, TWWafDiam);
            strcat(datastr, ctrl().get("Current Equipment:BOW:WAF_DIAM_MEAS").c_str());
        }
    }

    strcpy(tmpstr, IntToAscii->itoa(NumLoadedSites-1));
    strcat(datastr, " SITE=");
    strcat(datastr, tmpstr);
    strcat(datastr, " NUMSITE=");
    strcat(datastr, tmpstr);

    AddTWProgramExpression(program, " FABLOT=",        "TIFELot.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTTYPE=",      "TITestType.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " PROGRAM_MODE=",  "TILot.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " SRCFAB=",        "TIFabSite.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " LBID=",          "TILoadBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " LOADBD_EID=",    "TILoadBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " FAMILYBD_EID=",  "TIFamilyBoardID.Meas", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " AUTOGEN_REV=",   "TIAutogenRev.Meas", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " LOGP=",          "TIWorkCenter.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " OPN=",           "TIOperation.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    strcat(datastr, " HSTNM=");
    strcat(datastr, ctrl().get("Hostname").c_str());
    strcat(datastr, " TSTHD=");
    strcat(datastr, IntToAscii->itoa(Head));
    strcat(datastr, " HANDLER_TYPE=");
    strcat(datastr, ctrl().get("Current Equipment").c_str()); // HandlerTypeStr);
    AddTWProgramExpression(program, " HDLRID=", "TIHandlerID.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " HANDLERSW_REV=", "TIHandlerSWRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TSTSW=", "TITesterSWRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    strcat(datastr, " USPSW=");
    strcat(datastr, STR_REV_NUM);
    AddTWProgramExpression(program, " SQTY=",     "TICurrPassUTT.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " DEVICEALIAS=", "TIDeviceType.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " SMSDEV=", "TISMSDeviceName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    strcpy(tmpstr,  EV_NS(program->getLotInformation(EVX_LotOperator)));
    if (!EVXA_ChkError(/* program, */ "getLotOperator") && (strlen(tmpstr) > 0)) {
        strcat(datastr, " OPER=");
        strcat(datastr, tmpstr);
    }
    AddTWProgramExpression(program, " TTYPE=", "TITestAreaString.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTER_TYPE=", "TITesterType.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " PGMPATH=", "TIProgramName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TEMP_TYPE=", "TITestTemp.Typ.TIGlobalTypes", datastr, TRUE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " TEMP=", "TITestTempValue.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TESTSITE=", "TITestSite.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_EXPRESSION);
    AddTWProgramExpression(program, " ROMCODE=", "TIROMCode.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " DIENAME=", "TIDieName.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " DESIGNREV=", "TIDesignRev.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " TWLOTDEF=", "TWLOTDEF.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " LC_MODE=", "TWLCMODE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

    AddTWProgramExpression(program, " MATERIAL_TYPE=", "TWMATERIALTYPE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SHIPLOT=", "TW_SHIPLOT.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " NUMCARDSITES=", "TWNUMCARDSITES.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SAPBATCHNO=", "TWSAPBATCHNO.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " S_LOTCONTROL_EVENT=", "TWLOTCONTROLEVENTTyp.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

    AddTWProgramExpression(program, " SMSALIAS=", "TISMSAlias.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SMS_FcILITY=", "FACILITY.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SWRFLAG=", "TISWRFlag.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

    AddTWProgramExpression(program, " HANDLERSOAKTIME=", "TIHandlerSoakTime.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);


    AddTWProgramExpression(program, " ENTITY_GROUP=", "ENTITY_GROUP.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " QUERIED_OPER=", "OPER_QUERIED.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " RESCREEN_BINS=", "RESCREEN_BINS.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " SPC_ENABLE=", "TISPCEnable.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " BURNIN_TYPE=", "TWBURNINTYPE.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);
    AddTWProgramExpression(program, " FORCE_SPCFAIL=", "TWFORCESPCFAIL.Typ.TIGlobalTypes", datastr, FALSE, EVX_SHOW_VALUE);

    strcat(datastr, "\n");

}


/*****************************************************************************
* *** CalculateTWOffsets ***
*
*  DESCRIPTION: Calculates the TestWare rotated offsets based on offset for
*               each unit and wafer rotation to get the "flat down" offset.
*               Uses global Wafer variables, sets global offset variables.
*****************************************************************************/
void CFaTIHooks::CalculateTWOffsets(int site)
{
    const float pi = M_PI;
    float flat_radians, XY_radians, totalradians;
    int signs;
// jp int Xo, Yo;

    if (site == 1) {
        TWxoffset_from_site1[site] = 0;
        TWyoffset_from_site1[site] = 0;
    }
    else {
        flat_radians = -1 * WaferRotation * (pi/2);
        if (xoffset_from_site1[site] == 0) {
            if (yoffset_from_site1[site] >= 0) {
                signs = 1;
            }
            else {
                signs = -1;
            }
            XY_radians = (pi/2) * signs;
        }
        else {
            if (xoffset_from_site1[site] > 0) {
                signs = 1;
            }
            else {
                signs = -1;
            }
            XY_radians = atan(yoffset_from_site1[site] / xoffset_from_site1[site]) + ((pi/2) * (signs-1));
        }
        totalradians = flat_radians + XY_radians;

        TWxoffset_from_site1[site] = zero_round(cos(totalradians) * 
                                                sqrt(pow(xoffset_from_site1[site], 2) + pow(yoffset_from_site1[site],2)));
        TWyoffset_from_site1[site] = zero_round(sin(totalradians) * 
                                                sqrt(pow(xoffset_from_site1[site],2) + pow(yoffset_from_site1[site],2)));
    }
}

/*****************************************************************************
* *** CheckForUnitsP849 ***
*
*  DESCRIPTION:
*    Polls the handler with "CE"
*    Returns false if SendAndRecv error
*    Returns true is valid characters
*    Handles potential handler-specific idiosyncracies
*****************************************************************************/
bool CFaTIHooks::CheckForUnitsP849()
{
    char command[HANDLERSTRSIZE];
    strcpy(command, GetHandlerCommandStrings(HandlerType, HandlerCheckDUTReady));
    LogHandlerComm(1, command);
//if (!P849.SendAndRecv(command)) { return FALSE; }
    ctrl().invoke("Current Equipment:RS232:Query", command);
    std::string result =  ctrl().get("Current Equipment:RS232:Query");
    fprintf(stderr, "HELP! CheckForUnitsP849 result=%s\n", result.c_str());
    if (!result.compare("FAIL")) return false;
    else if (HandlerCommClass == RS232Handler) {
        return TRUE;
    }
    else {
        LogError("Bad HandlerType in CheckForUnitsP849: %d", HandlerType);
        return FALSE;
    }
}

char*  CFaTIHooks::ConvertUMCChar(char inchr)
{
  static char outstr[10];
  switch (inchr)
  {
    case '0': strcpy(outstr, "00"); break;
    case '1': strcpy(outstr, "01"); break;
    case '2': strcpy(outstr, "02"); break;
    case '3': strcpy(outstr, "03"); break;
    case '4': strcpy(outstr, "04"); break;
    case '5': strcpy(outstr, "05"); break;
    case '6': strcpy(outstr, "06"); break;
    case '7': strcpy(outstr, "07"); break;
    case '8': strcpy(outstr, "08"); break;
    case '9': strcpy(outstr, "09"); break;
    case 'A':
    case 'a': strcpy(outstr, "10"); break;
    case 'B':
    case 'b': strcpy(outstr, "11"); break;
    case 'C':
    case 'c': strcpy(outstr, "12"); break;
    case 'D':
    case 'd': strcpy(outstr, "13"); break;
    case 'E':
    case 'e': strcpy(outstr, "14"); break;
    case 'F':
    case 'f': strcpy(outstr, "15"); break;
    case 'G':
    case 'g': strcpy(outstr, "16"); break;
    case 'H':
    case 'h': strcpy(outstr, "17"); break;
    case 'I':
    case 'i': strcpy(outstr, "18"); break;
    case 'J':
    case 'j': strcpy(outstr, "19"); break;
    case 'K':
    case 'k': strcpy(outstr, "20"); break;
    case 'L':
    case 'l': strcpy(outstr, "21"); break;
    case 'M':
    case 'm': strcpy(outstr, "22"); break;
    case 'N':
    case 'n': strcpy(outstr, "23"); break;
    case 'O':
    case 'o': strcpy(outstr, "24"); break;
    case 'P':
    case 'p': strcpy(outstr, "25"); break;
    case 'Q':
    case 'q': strcpy(outstr, "26"); break;
    case 'R':
    case 'r': strcpy(outstr, "27"); break;
    case 'S':
    case 's': strcpy(outstr, "28"); break;
    case 'T':
    case 't': strcpy(outstr, "29"); break;
    case 'U':
    case 'u': strcpy(outstr, "30"); break;
    case 'V':
    case 'v': strcpy(outstr, "31"); break;
    case 'W':
    case 'w': strcpy(outstr, "32"); break;
    case 'X':
    case 'x': strcpy(outstr, "33"); break;
    case 'Y':
    case 'y': strcpy(outstr, "34"); break;
    case 'Z':
    case 'z': strcpy(outstr, "35"); break;
    default : strcpy(outstr, "xx"); break;
  }
  return outstr;
}

/*****************************************************************************
* *** ConvertUMCWaferNumber
*
*  DESCRIPTION: Converts alphanumeric UMC 4-character WaferNumber to
*               7-digit TI wafer number
*****************************************************************************/

char*  CFaTIHooks::ConvertUMCWaferNumber(const char* wafid)
{
  static char outstr[10];
  char tstr[10];
  int num1 = atoi(ConvertUMCChar(wafid[1])) + 36;
  int num2 = atoi(ConvertUMCChar(wafid[2]))*36*36 + atoi(ConvertUMCChar(wafid[3]))*36 + atoi(ConvertUMCChar(wafid[4]));
  strncpy(tstr, IntToAscii->itoa(num2),sizeof(tstr)-1);

  strncpy(outstr, IntToAscii->itoa(num1),sizeof(outstr)-1);   // First two characters of converted lot number
  for (size_t ii=1; ii<=(5-strlen(tstr)); ii++)      // If conversion of chars 2-4 is <5 char result, pad with "0"
  {
    strcat(outstr, "0");
  }
  strcat(outstr, tstr);                           // Conversion result of UMC WafNum characters 2-4
  return outstr;

}

char*  CFaTIHooks::ConvertCharteredYear(const char year)
{
  static char yearstr[10]= "99";
  switch (year)
  {
    case 'A':
    case 'a': strcpy(yearstr, "04"); break;
    case 'B':
    case 'b': strcpy(yearstr, "05"); break;
    case 'C':
    case 'c': strcpy(yearstr, "06"); break;
    case 'D':
    case 'd': strcpy(yearstr, "07"); break;
    case 'E':
    case 'e': strcpy(yearstr, "08"); break;
    case 'F':
    case 'f': strcpy(yearstr, "09"); break;
    case 'G':
    case 'g': strcpy(yearstr, "10"); break;
    case 'H':
    case 'h': strcpy(yearstr, "11"); break;
    case 'I':
    case 'i': strcpy(yearstr, "12"); break;
    case 'J':
    case 'j': strcpy(yearstr, "13"); break;
    case 'K':
    case 'k': strcpy(yearstr, "14"); break;
    case 'L':
    case 'l': strcpy(yearstr, "15"); break;
    case 'M':
    case 'm': strcpy(yearstr, "16"); break;
    case 'N':
    case 'n': strcpy(yearstr, "17"); break;
    case 'O':
    case 'o': strcpy(yearstr, "18"); break;
    case 'P':
    case 'p': strcpy(yearstr, "19"); break;
    case 'Q':
    case 'q': strcpy(yearstr, "20"); break;
    case 'R':
    case 'r': strcpy(yearstr, "21"); break;
    case 'S':
    case 's': strcpy(yearstr, "22"); break;
    case 'T':
    case 't': strcpy(yearstr, "23"); break;
    case 'U':
    case 'u': strcpy(yearstr, "24"); break;
    case 'V':
    case 'v': strcpy(yearstr, "25"); break;
    case 'W':
    case 'w': strcpy(yearstr, "26"); break;
    case 'X':
    case 'x': strcpy(yearstr, "27"); break;
    case 'Y':
    case 'y': strcpy(yearstr, "28"); break;
    case 'Z':
    case 'z': strcpy(yearstr, "29"); break;
    default : strcpy(yearstr, "99"); break;
  }
  return yearstr;
}


/*****************************************************************************
* *** ConvertWaferID
*
*  DESCRIPTION: Takes the WaferID as read by TWAC, and, if it is a UMC or
*               TSMC format, converts it to TI standard WaferID format using
*               the rules spelled out in lot_info_spec_xxx.xls. Then truncates
*               checksum characters of WaferID
*****************************************************************************/
void CFaTIHooks::ConvertWaferID(char* wafid, char* newwafid)
{
    *newwafid = '\0';
// #if defined(JIMP)
    enum WafIDFormat {
        UnknownWaferIDFormat, TIWaferIDFormat, TSMCWaferIDFormat, 
        UMCWaferIDFormat, CHARTEREDWaferIDFormat
    };
    WafIDFormat wafidtype;

    char* dashpos;
    char* dotpos;

    dashpos = strchr(wafid, (int) '-');
    dotpos = strchr(wafid, (int) '.');
    if (dashpos != NULL) {
        switch (dashpos - wafid) {
        case 1 : wafidtype = TIWaferIDFormat; 
            if (strlen(wafid) > 13) {
                strcpy(wafid+(strlen(wafid)-3), "\0");   // Put back in TEMPORARILY for SPARC
                strcpy(newwafid, wafid);
            }
            else {
                LogError("Bad TI WaferIDFormat string: %s", wafid);
            }
            break;
        case 6 : wafidtype =  TSMCWaferIDFormat;              // Also for SMIC Wafers
            if (strlen(wafid) > 9) {
                if ((wafid[1] >= '0') && (wafid[1] <= '9')) {
                    sprintf(newwafid, "%c-00%s", wafid[0], wafid+1);
                }
                else if ((wafid[2] >= '0') && (wafid[2] <= '9')) {
                    sprintf(newwafid, "%c-0%2.2s%s", wafid[0], ConvertUMCChar(wafid[1]), wafid+2);
                }
                else {
                    sprintf(newwafid, "%c-%2.2s%2.2s%s", wafid[0], ConvertUMCChar(wafid[1]), ConvertUMCChar(wafid[2]), wafid+3);
                }
            }
            else {
                LogError("Bad TSMC WaferIDFormat string: %s", wafid);
            }
            break;
        case 7 : wafidtype = UMCWaferIDFormat; 
            if (strlen(wafid) > 9) {
                if ((wafid[0] == 'B') && (wafid[1] == 'J')) {             //  UMC8J
                    sprintf(newwafid, "%2.2s00%5.5s-%2.2s", wafid, wafid+2, wafid+8);
                }
                else {
                    sprintf(newwafid, "%c-%7.7s-%5.5s", wafid[0],  ConvertUMCWaferNumber(wafid), wafid+5);
                }
            }
            else {
                LogError("Bad UMC WaferIDFormat string: %s", wafid);
            }
            break;
        case 9 : wafidtype = CHARTEREDWaferIDFormat;  // CSM2 format
            if (strlen(wafid) > 11) {
                sprintf(newwafid, "%c-%2.2s%s", wafid[0], ConvertCharteredYear(wafid[3]), wafid+4);
            }
            else {
                LogError("Bad CHARTERED WaferIDFormat string: %s", wafid);
            }
            break;
        default : wafidtype = UnknownWaferIDFormat; 
            strcpy(newwafid, wafid);
            break;
        }
    }
    else if ((dotpos - wafid) == 9) {
        wafidtype = CHARTEREDWaferIDFormat;      // CSM7 format
        if (strlen(wafid) > 11) {
            sprintf(newwafid, "%c-%2.2s%5.5s-%2.2s-%2.2s", wafid[0], ConvertCharteredYear(wafid[3]), wafid+4, wafid+10, wafid+12);
        }
        else {
            LogError("Bad CHARTERED WaferIDFormat string: %s", wafid);
        }
    }
    else {
        LogError("Bad WaferIDFormat string: %s", wafid);
    }
// #endif
}

/*****************************************************************************
* *** GetWaferSoakTime ***
*
*  DESCRIPTION: Determines correct wafer soak time for needle soak
*****************************************************************************/
int CFaTIHooks::GetWaferSoakTime()
{
#if defined(JIMP)
    strcpy(TITestTemp,  GetTestProgramExpression(program, "TITestTemp.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    strcpy(TINeedleSoakTime,  GetTestProgramExpression(program, "TINeedleSoakTime.Typ.TIGlobalTypes", EVX_SHOW_VALUE));
    TITestTempVal = atoi(TITestTemp);
    TINeedleSoakTimeVal = atoi(TINeedleSoakTime);
    if (TINeedleSoakTimeVal > 0)
        return TINeedleSoakTimeVal;
    else
        return(TITestTempVal > 30 ? (TITestTempVal - 30) * 2 : 0);
#endif
    return 0; // jimp
}

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/*** ALL Handler Dependent code is down here now to simplify adding new   ***/
/*** handlers and maintaining handlers.                                   ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/***                                                                      ***/
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/

bool CFaTIHooks::buildDefaultCommandsIfMissing(void)
{
    static bool first = true;
    bool didBuild = first;
    if (first) {
        setCuriVarIfMissing("SymTekKP:Retract", "BB");
        setCuriVarIfMissing("SymTekKP:Insert", "BC");

        setCuriVarIfMissing("DeltaFlexRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaFlexRS232:Check Error", "CA");
        setCuriVarIfMissing("DeltaFlexRS232:Echo Command", "CV");
        setCuriVarIfMissing("DeltaFlexRS232:Contactor OFF", "AE intocontactor 1");
        setCuriVarIfMissing("DeltaFlexRS232:Contactor ON", "AE intocontactor 0");
        setCuriVarIfMissing("DeltaFlexRS232:Retract", "AE retract 15");
        setCuriVarIfMissing("DeltaFlexRS232:Insert", "AE retract 0");

        setCuriVarIfMissing("MultiTestRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("MultiTestRS232:Contactor OFF", "EC1");
        setCuriVarIfMissing("MultiTestRS232:Contactor ON", "EC0");
        setCuriVarIfMissing("MultiTestRS232:Retract", "BB");
        setCuriVarIfMissing("MultiTestRS232:Insert", "BC");

        setCuriVarIfMissing("SymTekKPRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("SymTekKPRS232:Retract", "BB");
        setCuriVarIfMissing("SymTekKPRS232:Insert", "BC");

        setCuriVarIfMissing("DeltaRFSRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaRFSRS232:Check Error", "CA");
        setCuriVarIfMissing("DeltaRFSRS232:Echo Command", "CV");
        setCuriVarIfMissing("DeltaRFSRS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("DeltaRFSRS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("DeltaRFSRS232:Retract", "AE retract 15");
        setCuriVarIfMissing("DeltaRFSRS232:Insert", "AE retract 0");

        setCuriVarIfMissing("Delta1688RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Delta1688RS232:Check Error", "CA");
        setCuriVarIfMissing("Delta1688RS232:Echo Command", "CV");
        setCuriVarIfMissing("Delta1688RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Delta1688RS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("Delta1688RS232:Retract", "AE retract 15");
        setCuriVarIfMissing("Delta1688RS232:Insert", "AE retract 0");

        setCuriVarIfMissing("KuwanoRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("KuwanoRS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("KuwanoRS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("KuwanoRS232:Retract", "AE retract");
        setCuriVarIfMissing("KuwanoRS232:Insert", "AE contact");

        setCuriVarIfMissing("DeltaCastleRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaCastleRS232:Check Error", "CA");
        setCuriVarIfMissing("DeltaCastleRS232:Echo Command", "CV");
        setCuriVarIfMissing("DeltaCastleRS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("DeltaCastleRS232:Clear Error", "AE errorclear");
        setCuriVarIfMissing("DeltaCastleRS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("DeltaCastleRS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("DeltaCastleRS232:Retract", "AE retract");
        setCuriVarIfMissing("DeltaCastleRS232:Insert", "AE contact");
        setCuriVarIfMissing("DeltaCastleRS232:Red Light ON", "AE red manlightenable on");
        setCuriVarIfMissing("DeltaCastleRS232:Red Light OFF", "AE red manlightenable off");

        setCuriVarIfMissing("DeltaEdgeRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaEdgeRS232:Check Error", "CA");
        setCuriVarIfMissing("DeltaEdgeRS232:Echo Command", "CV");
        setCuriVarIfMissing("DeltaEdgeRS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("DeltaEdgeRS232:Clear Error", "AE errorclear");
        setCuriVarIfMissing("DeltaEdgeRS232:Contactor OFF", "AE intocontactor 1");
        setCuriVarIfMissing("DeltaEdgeRS232:Contactor ON", "AE intocontactor 0");
        setCuriVarIfMissing("DeltaEdgeRS232:Retract", "AE retract");
        setCuriVarIfMissing("DeltaEdgeRS232:Insert", "AE contact");
        setCuriVarIfMissing("DeltaEdgeRS232:Red Light ON", "AE red manlightenable on");
        setCuriVarIfMissing("DeltaEdgeRS232:Red Light OFF", "AE red manlightenable off");

        setCuriVarIfMissing("DeltaMatrixRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaMatrixRS232:Check Error", "CA");
        setCuriVarIfMissing("DeltaMatrixRS232:Echo Command", "CV");
        setCuriVarIfMissing("DeltaMatrixRS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("DeltaMatrixRS232:Clear Error", "AE errorclear");
        setCuriVarIfMissing("DeltaMatrixRS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("DeltaMatrixRS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("DeltaMatrixRS232:Retract", "AE retract");
        setCuriVarIfMissing("DeltaMatrixRS232:Insert", "AE contact");
        setCuriVarIfMissing("DeltaMatrixRS232:Red Light ON", "AE red manlightenable on");
        setCuriVarIfMissing("DeltaMatrixRS232:Red Light OFF", "AE red manlightenable off");

        setCuriVarIfMissing("DeltaSummitRS232:Poll For Parts", "CE");
        setCuriVarIfMissing("DeltaSummitRS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("DeltaSummitRS232:Device ID", "CZ mid?");
        setCuriVarIfMissing("DeltaSummitRS232:Clear Error", "AE errorclear");
        setCuriVarIfMissing("DeltaSummitRS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("DeltaSummitRS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("DeltaSummitRS232:Retract", "AE retract");
        setCuriVarIfMissing("DeltaSummitRS232:Insert", "AE contact");

        setCuriVarIfMissing("Rasco_SO3000_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Contactor OFF", "BB");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Contactor ON", "BC");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Retract", "BB");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Insert", "BC");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Get CoOrdinates", "CG");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Get Site Offsets", "CZ offsets?");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Get Row Columns", "CZ lo?");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Get Origin Location", "CZ OriginLocations?");
        setCuriVarIfMissing("Rasco_SO3000_RS232:Strip ID", "CU");

        setCuriVarIfMissing("Tesec_4380_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Tesec_4380_RS232:Check Error", "CA");
        setCuriVarIfMissing("Tesec_4380_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Tesec_4380_RS232:Contactor OFF", "AE retract");
        setCuriVarIfMissing("Tesec_4380_RS232:Contactor ON", "AE contact");
        setCuriVarIfMissing("Tesec_4380_RS232:Retract", "AE retract");
        setCuriVarIfMissing("Tesec_4380_RS232:Insert", "AE contact");
        setCuriVarIfMissing("Tesec_4380_RS232:Get CoOrdinates", "CG");
        setCuriVarIfMissing("Tesec_4380_RS232:Get Site Offsets", "CZ offsets?");
        setCuriVarIfMissing("Tesec_4380_RS232:Get Row Columns", "CZ maxrowscols?");
        setCuriVarIfMissing("Tesec_4380_RS232:Get Origin Location", "CZ OriginLocations?");
        setCuriVarIfMissing("Tesec_4380_RS232:Get Orientation", "CZ orientation?");
        setCuriVarIfMissing("Tesec_4380_RS232:Strip ID", "CU");

        setCuriVarIfMissing("MultiTest9308_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("MultiTest9308_RS232:Check Error", "CAS");
        setCuriVarIfMissing("MultiTest9308_RS232:Echo Command", "CVC");
        setCuriVarIfMissing("MultiTest9308_RS232:Red Light ON", "ASTC3,0,0,0");
        setCuriVarIfMissing("MultiTest9308_RS232:Red Light OFF", "ASTC0,0,0,0");

        setCuriVarIfMissing("MultiTest9918_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("MultiTest9918_RS232:Check Error", "CAS");
        setCuriVarIfMissing("MultiTest9918_RS232:Echo Command", "CVC");
        setCuriVarIfMissing("MultiTest9918_RS232:Red Light ON", "ASTC3,0,0,0");
        setCuriVarIfMissing("MultiTest9918_RS232:Red Light OFF", "ASTC0,0,0,0");

        setCuriVarIfMissing("Yokogawa_LT935_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Yokogawa_LT935_RS232:Check Error", "CA");
        setCuriVarIfMissing("Yokogawa_LT935_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Yokogawa_LT935_RS232:Red Light ON", "AE red light on");
        setCuriVarIfMissing("Yokogawa_LT935_RS232:Red Light OFF", "AE red light off");

        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Check Error", "CA");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Retract", "AE retract");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Insert", "AE contact");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Red Light ON", "AE red light on");
        setCuriVarIfMissing("Yokogawa_LT9730_RS232:Red Light OFF", "AE red light off");

        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Check Error", "CA");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Retract", "AE retract");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Insert", "AE contact");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Red Light ON", "AE red light on");
        setCuriVarIfMissing("Yokogawa_LT9900_RS232:Red Light OFF", "AE red light off");

        setCuriVarIfMissing("Aetrium_55V8_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Check Error", "CA");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Retract", "AE retract");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Insert", "AE contact");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Red Light ON", "AE red light on");
        setCuriVarIfMissing("Aetrium_55V8_RS232:Red Light OFF", "AE red light off");

        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Check Error", "CA");
        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Yokogawa_HS2040_RS232:Contactor ON", "AE intocontactor off");

        setCuriVarIfMissing("Advantest_LH4_RS232:Poll For Parts", "CE");
        setCuriVarIfMissing("Advantest_LH4_RS232:Check Error", "CA");
        setCuriVarIfMissing("Advantest_LH4_RS232:Echo Command", "CV");
        setCuriVarIfMissing("Advantest_LH4_RS232:Chuck ID", "CZ chuckid?");
        setCuriVarIfMissing("Advantest_LH4_RS232:Contactor OFF", "AE intocontactor on");
        setCuriVarIfMissing("Advantest_LH4_RS232:Contactor ON", "AE intocontactor off");
        setCuriVarIfMissing("Advantest_LH4_RS232:Red Light ON", "AE red light on");
        setCuriVarIfMissing("Advantest_LH4_RS232:Red Light OFF", "AE red light off");

        setCuriVarIfMissing("EvaluationHandler:Poll For Parts", "CE");

        setCuriVarIfMissing("EG2001RS232:Poll For Parts", "CE");

        setCuriVarIfMissing("TSKAPM90:Poll For Parts", "CE");

        setCuriVarIfMissing("EG4080:Poll For Parts", "CE");

        first = false;
    }
    return didBuild;
}


/*****************************************************************************
* *** SetHandlerCommandStrings ***
*
*  DESCRIPTION:
*    Sets up the HandlerCommandStrings for each handler type for
*    HandlerCommands used in the TIHandler EIM
*****************************************************************************/

char* CFaTIHooks::GetHandlerCommandStrings(TIHandlerType htype, HandlerCommand hcmd)
{ // Not thread safe
    static char hcmdstr[HANDLERSTRSIZE]="";
    static char enabledsites[HANDLERSTRSIZE]= "";

    hcmdstr[0] = '\0';
    buildDefaultCommandsIfMissing();

#if 1
// Keep all the commands in sync, local overrides can cause issues.
    std::string l_lookupCommand("");
    switch (hcmd) {
    case HandlerCheckDUTReady:       l_lookupCommand = "Current Equipment:Poll For Parts"; break;
    case HandlerCheckError:          l_lookupCommand = "Current Equipment:Check Error"; break;
    case HandlerEchoCmd:             l_lookupCommand = "Current Equipment:Echo Command"; break;
    case HandlerChuckID:             l_lookupCommand = "Current Equipment:Chuck ID"; break;
    case HandlerDeviceID:            l_lookupCommand = "Current Equipment:Device ID"; break;
    case HandlerClearError:          l_lookupCommand = "Current Equipment:Clear Error"; break;
    case HandlerDisableContactor:    l_lookupCommand = "Current Equipment:Contactor OFF"; break;
    case HandlerEnableContactor:     l_lookupCommand = "Current Equipment:Contactor ON"; break;
    case HandlerRetractAll:          l_lookupCommand = "Current Equipment:Retract"; break;
    case HandlerInsertAll:           l_lookupCommand = "Current Equipment:Insert"; break;
    case HandlerReprobeDUT:          l_lookupCommand = "Current Equipment:Reprobe DUT"; break;
    case HandlerRedLightOn:          l_lookupCommand = "Current Equipment:Red Light ON"; break;
    case HandlerRedLightOff:         l_lookupCommand = "Current Equipment:Red Light OFF"; break;
    case HandlerXY:                  l_lookupCommand = "Current Equipment:Get CoOrdinates"; break;
    case HandlerXYoffset:            l_lookupCommand = "Current Equipment:Get Site Offsets"; break;
    case HandlerRowsCols:            l_lookupCommand = "Current Equipment:Get Row Columns"; break;
    case HandlerOrLoc:               l_lookupCommand = "Current Equipment:Get Origin Location"; break;
    case HandlerRotation:            l_lookupCommand = "Current Equipment:Get Orientation"; break;
    case HandlerStripID:             l_lookupCommand = "Current Equipment:Strip ID"; break;
    default:                         break;
    }

// It would be better to send this down to the p849 driver with the invoke("Equipment Command"...)
    if (((HandlerDisableContactor == hcmd) || (HandlerEnableContactor == hcmd)) &&
        ((MultiTest9308_RS232 == htype) || (MultiTest9918_RS232 == htype))) {
        hcmdstr[0] = '\0'; // clear any lookup that may have happened.
        if (HandlerDisableContactor == hcmd) {
            HandlerQuery("CN", enabledsites);
            if (_STRNICMP_("FAIL", enabledsites) == 0) enabledsites[0] = 0;
            else {
                if (strlen(enabledsites) > 0) sprintf(hcmdstr, "AQD%s", enabledsites);
            }
        }
        else {
            if (strlen(enabledsites) > 0) sprintf(hcmdstr, "AQE%s", enabledsites);
            enabledsites[0] = '\0';
        }
    }

    if (l_lookupCommand.length() != 0) {
        size_t l = 0;
        if ((l = ctrl().get(l_lookupCommand).length()) > 0) {
            if (l < (HANDLERSTRSIZE-1)) strcpy(hcmdstr, ctrl().get(l_lookupCommand).c_str());
        }
    }

#else

    switch (htype) {
    case SymTek7936:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case SymTekKP:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case HandTest:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaFlexRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract 15"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE retract 0"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case MultiTestRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "EC1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "EC0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case SymTekKPRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaRFSRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Delta1688RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case KuwanoRS232:            break;
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaCastleRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaEdgeRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaMatrixRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red manlightenable on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red manlightenable off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case DeltaSummitRS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, "CZ mid?"); break;
        case HandlerClearError:          strcpy(hcmdstr, "AE errorclear"); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor 1"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor 0"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Rasco_SO3000_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "BB"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "BC"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "BB"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "BC"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, "CG"); break;
        case HandlerXYoffset:            strcpy(hcmdstr, "CZ offsets?"); break;
        case HandlerRowsCols:            strcpy(hcmdstr, "CZ lo?"); break;
        case HandlerOrLoc:               strcpy(hcmdstr, "CZ OriginLocations?"); break;
        case HandlerRotation:            strcpy(hcmdstr, ""); break;
        case HandlerStripID:             strcpy(hcmdstr, "CU"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Tesec_4380_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE retract"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE contact"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        case HandlerXY:                  strcpy(hcmdstr, "CG"); break;
        case HandlerXYoffset:            strcpy(hcmdstr, "CZ offsets?"); break;
        case HandlerRowsCols:            strcpy(hcmdstr, "CZ maxrowscols?"); break;
        case HandlerOrLoc:               strcpy(hcmdstr, "CZ originlocation?"); break;
        case HandlerRotation:            strcpy(hcmdstr, "CZ orientation?"); break;
        case HandlerStripID:             strcpy(hcmdstr, "CU"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case MultiTest9308_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CAS"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CVC"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    HandlerQuery("CN", enabledsites);
            if (strlen(enabledsites) > 0) {
                sprintf(hcmdstr, "AQD%s", enabledsites);
            }
            else {
                strcpy(hcmdstr, "");
            }
        case HandlerEnableContactor:     if (strlen(enabledsites) > 0) {
                sprintf(hcmdstr, "AQE%s", enabledsites);
            }
            else {
                strcpy(hcmdstr, "");
            }
            break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "ASTC3,0,0,0"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "ASTC0,0,0,0"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case MultiTest9918_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CAS"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CVC"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    HandlerQuery("CN", enabledsites);
            if (strlen(enabledsites) > 0) {
                sprintf(hcmdstr, "AQD%s", enabledsites);
            }
            else {
                strcpy(hcmdstr, "");
            }
        case HandlerEnableContactor:     if (strlen(enabledsites) > 0) {
                sprintf(hcmdstr, "AQE%s", enabledsites);
            }
            else {
                strcpy(hcmdstr, "");
            }
            break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "ASTC3,0,0,0"); break;
        default:                         strcpy(hcmdstr, "ASTC0,0,0,0"); break;
        }
        break;
    case Yokogawa_LT935_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Aetrium_55V8_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, "AE retract"); break;
        case HandlerInsertAll:           strcpy(hcmdstr, "AE contact"); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Yokogawa_HS2040_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case Advantest_LH4_RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, "CA"); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, "CV"); break;
        case HandlerChuckID:             strcpy(hcmdstr, "CZ chuckid?"); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, "AE intocontactor on"); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, "AE intocontactor off"); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, "AE red light on"); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, "AE red light off"); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EvaluationHandler:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EG2001RS232:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case TSKAPM90:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EG4080:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, "CE"); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EGMSP:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case IPSTIJ:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case TSKActiveController:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EG2001ActiveController:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    case EG4080ActiveController: 
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        break;
    default:
        switch (hcmd) {
        case HandlerCheckDUTReady:       strcpy(hcmdstr, ""); break;
        case HandlerCheckError:          strcpy(hcmdstr, ""); break;
        case HandlerEchoCmd:             strcpy(hcmdstr, ""); break;
        case HandlerChuckID:             strcpy(hcmdstr, ""); break;
        case HandlerDeviceID:            strcpy(hcmdstr, ""); break;
        case HandlerClearError:          strcpy(hcmdstr, ""); break;
        case HandlerDisableContactor:    strcpy(hcmdstr, ""); break;
        case HandlerEnableContactor:     strcpy(hcmdstr, ""); break;
        case HandlerRetractAll:          strcpy(hcmdstr, ""); break;
        case HandlerInsertAll:           strcpy(hcmdstr, ""); break;
        case HandlerReprobeDUT:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOn:          strcpy(hcmdstr, ""); break;
        case HandlerRedLightOff:         strcpy(hcmdstr, ""); break;
        default:                         strcpy(hcmdstr, ""); break;
        }
        LogMsg("Handler type %s is an UNKNOWN Handler type. HELP!", HandlerTypeStr.c_str());
        break;
    }
#endif
    return hcmdstr;
}

void CFaTIHooks::BuildChuckIDList(TIHandlerType htype, char* hstr)
{
    char* idptr;
    int site = 1;

    switch (htype) {
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case Yokogawa_HS2040_RS232:
    case Advantest_LH4_RS232:
    case Rasco_SO3000_RS232:
    case Tesec_4380_RS232:
    case DeltaSummitRS232:
        site = 1;
        idptr = strtok(hstr, ";,");
        while ((idptr != NULL)  && (site < NumLoadedSites)) {      // This will loop through all the returned ChuckIDs and 
            // put the chuckID into the next populated site position
            if (full_sites[site]) {                                     // NOTE: This assumes CZ chuckid? returns the chucks in the 
                //       order of logical, populated sites. That is, if 
                strcpy(TIChuckID[site], idptr);                       //       CE returns 1,2,3,4 then CZ chuckid? will return 
                idptr = strtok(NULL, ";,");                             //       the chuckid for site 1,2,3,4. Unpopulated sites
            }                                                         //       will also get an unpopulated (missing) chuckid string
            else {
                strcpy(TIChuckID[site], "NOCHUCKID");                 // Copy error value, just in case something is wrong
            }
            site++;
        }
        break;

    case DeltaCastleRS232:
    case DeltaFlexRS232:
    case DeltaRFSRS232:
    case Delta1688RS232:
        for (site=1; site<NumLoadedSites; site++) {
            if (full_sites[site]) {                                     // NOTE: This assumes CZ chuckid? returns a single ChuckID
                //       that applies to all sites
                strcpy(TIChuckID[site], hstr);
            }
            else {
                strcpy(TIChuckID[site], "NOCHUCKID");                 // Copy error value, just in case something is wrong
            }
        }
        break;

    case KuwanoRS232:
    case MultiTest9918_RS232:
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
    case SymTek7936:
    case SymTekKP:
    case HandTest:
    case MultiTestRS232:
    case SymTekKPRS232:
    case MultiTest9308_RS232:
    case Yokogawa_LT935_RS232:
    case EvaluationHandler:
    case EG2001RS232:
    case TSKAPM90:
    case EG4080:
    case EGMSP:
    case IPSTIJ:
    case TSKActiveController:
    case EG2001ActiveController:
    case EG4080ActiveController:
    default:
        for (site=1; site<NumLoadedSites; site++) {
            if (full_sites[site]) {                                     // NOTE: This assumes CZ chuckid? returns a single ChuckID
                strcpy(TIChuckID[site], "");                          // Copy empty value for handlers without ChuckID
            }
        }
        break;
    }
}



/*****************************************************************************
* *** CheckForReprobe ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::CheckForReprobe(int swbin, int hwbin, int pass, int site, int currinsert)
{
    bool reinsertunit = false;

    if (currinsert== 1) {                             // Reinit the saved bin for first insertion only
        SaveReprobeBin[site] = NO_REPROBE_BIN;
    }

    if (HandlerCommClass == HandTestHandler) {
        return FALSE;
    }

    if (m_userReset) {
        SaveReprobeBin[site] = -3;
        LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to TESTER RESET", site, swbin, hwbin);
        return TRUE;
    }

    if (m_manualStart) {
        SaveReprobeBin[site] = -2; 
        return TRUE;
    }

    if (hwbin <= 0) {
        SaveReprobeBin[site] = hwbin; 
        LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to BAD HWBIN", site, swbin, hwbin);
        return TRUE;
    }

    if (m_needOverrideFlag) {
//std::cerr << "Checking override flag" << std::endl;
        m_overrideStatus = ( ctrl().programCtrl().getOverride() != EVX_FilterOff);
        m_needOverrideFlag = false;
    }

    // if ( ctrl().programCtrl().getOverride() != EVX_FilterOff)
    if ( m_overrideStatus ) {
        NotifyUser("ERROR : Override must be turned off when binning parts. Reprobing parts.");   
        SaveReprobeBin[site] = -4;
        LogError("REPROBE: SITE = %d : SWBIN = %d : HWBIN = %d due to OVERRIDE ON", site, swbin, hwbin);
        return TRUE;
    }

    if (currinsert >= MAXINSERTIONS || !HandlerReprobeCapability()) {
        return FALSE;
    }

    if (pass == 1)               reinsertunit = FALSE;
    else if (swbin <= 0)              reinsertunit = TRUE;
    else if (ReprobeInhibited(hwbin)) reinsertunit = FALSE;
    else                              reinsertunit = TRUE;

    if (reinsertunit) {
        SaveReprobeBin[site] = hwbin;
    }
    return reinsertunit;
}


/*****************************************************************************
* *** HandlerReprobeCapability ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::HandlerReprobeCapability()
{
    switch (HandlerType) {
    case DeltaFlexRS232:
    case DeltaRFSRS232:
    case Delta1688RS232:
    case KuwanoRS232:
    case DeltaCastleRS232:
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case DeltaSummitRS232:
    case Advantest_LH4_RS232:
    case Yokogawa_HS2040_RS232:
    case MultiTest9918_RS232:
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
        return TRUE;

    case SymTek7936:
    case SymTekKP:
    case HandTest:
    case MultiTestRS232:
    case SymTekKPRS232:
    case MultiTest9308_RS232:
    case Yokogawa_LT935_RS232:
    case Rasco_SO3000_RS232:
    case Tesec_4380_RS232:
    case EvaluationHandler:
        return FALSE;

    case EG2001RS232:
    case TSKAPM90:
    case EG4080:
    case EGMSP:
    case IPSTIJ:
    case TSKActiveController:
    case EG2001ActiveController:
    case EG4080ActiveController:
        return FALSE;

    default:
        return FALSE;
    }
    return FALSE;
}

/*****************************************************************************
* *** ReprobeInhibited ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::ReprobeInhibited(int hwbin)
{
    if ((hwbin > 0) && (hwbin <= MAXHARDBIN)) {
        if (ReprobeInhibitedList[hwbin]) return TRUE;
    }
    else
        LogMsg("ERROR : Illegal hwbin in ReprobeInhibited %d", hwbin);
    return false;
}

/*****************************************************************************
* *** HandlerManageReprobeSites ***
*
*  DESCRIPTION:
*****************************************************************************/
bool CFaTIHooks::HandlerManageReprobeSites()
{
    switch (HandlerType) {
    case DeltaFlexRS232:
    case DeltaRFSRS232:
    case Delta1688RS232:
    case DeltaCastleRS232:
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case DeltaSummitRS232:
    case Advantest_LH4_RS232:
    case MultiTest9918_RS232:
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
        return TRUE;

    case SymTek7936:
    case SymTekKP:
    case HandTest:
    case MultiTestRS232:
    case SymTekKPRS232:
    case MultiTest9308_RS232:
    case Yokogawa_LT935_RS232:
    case KuwanoRS232:
    case Rasco_SO3000_RS232:
    case Tesec_4380_RS232:
    case Yokogawa_HS2040_RS232:
    case EvaluationHandler:
        return FALSE;

    case EG2001RS232:
    case TSKAPM90:
    case EG4080:
    case EGMSP:
    case IPSTIJ:
    case TSKActiveController:
    case EG2001ActiveController:
    case EG4080ActiveController:
        return FALSE;

    default:
        return FALSE;
    }
    return FALSE;
}



void CFaTIHooks::GetSoftBinName(int swbin, char* softbinname)
{
    ProgramControl* program = &ctrl().programCtrl();
    cpystr(softbinname, (swbin ? EV_NS(program->GetBinName(swbin)) : "SBIN0"), TYPSTRLEN);
    if (EVXA_ChkError("GetBinName . Trying again")) {
        cpystr(softbinname, EV_NS(program->GetBinName(swbin)), TYPSTRLEN);
        if (EVXA_ChkError("GetBinName FAILED second try."))
            strcpy(softbinname, IntToAscii->itoa(swbin));
    }
/* This works around the apparent LTX "hard code" of extra information into some SoftBins */
    char tempstr[TYPSTRLEN];
    if (strchr(softbinname, ';')) {
        if (swbin == 1) {
            char *ptr = strtok(softbinname, ";");
            if (ptr)
                strcpy(softbinname, ptr);
        }
        if ((swbin == 10) || (swbin == 20)) {
            char *ptr = strchr(softbinname, ';');
            if (ptr) {
                strcpy(tempstr, ptr+2);
                strcpy(softbinname, tempstr);
            }
        }
    }
/* Finally, to be sure we never return a NULL string, if it is NULL, use the int value */
    if (!softbinname) {
        strcpy(softbinname, IntToAscii->itoa(swbin));
    }
    else if (strlen(softbinname) == 0) {
        strcpy(softbinname, IntToAscii->itoa(swbin));
    }
}

/*****************************************************************************
* *** SetUpHandler
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::SetUpHandler()
{
    if (!TestProgramLoaded) {
        TestProgramLoaded = TRUE;
    }

// Get Handler type from Test Program (TIHandlerType)

    HandlerType = (TIHandlerType) (atoi(GetTestProgramExpression(&ctrl().programCtrl(), "TIHandlerType.Typ.TIGlobalTypes", EVX_SHOW_VALUE)));
    HandlerTypeStr = EnumStr(TIHandlerTypeStrList, HandlerType, 0, last_TIHandlerType);
//strcpy(HandlerTypeStr, EnumStr(TIHandlerTypeStrList, HandlerType, 0, last_TIHandlerType));
    fprintf(stderr, "HandlerTypeStr=%s HandlerType=%d\n", HandlerTypeStr.c_str(), HandlerType);
// ctrl().invoke("setEquipment", HandlerTypeStr);


   m_maxSites = NumLoadedSites;  // This needs to have the HandlerTypeLimit check put on it later


#if defined(JIMP)
    HandlerTypeStr = ctrl().get("Current Equipment").c_str();
    if (m_manualStart == true)
        HandlerType = HandTest;
    else {
        long templ;
        sscanf(ctrl().get("Current Equipment:TIHandlerTypeID").c_str(), "%ld", &templ);
        HandlerType = (TIHandlerType)templ;
    }
#endif

    switch (HandlerType) {
    case SymTek7936:
    case SymTekKP:               HandlerCommClass = DUMBPARALLELHandler; HandlerTimeout_ms = DFLT_HNDLR_TIMEOUT; break;
    case HandTest:               HandlerCommClass = HandTestHandler; HandlerTimeout_ms = DFLT_HNDLR_TIMEOUT; break;
    case DeltaFlexRS232:
    case MultiTestRS232:
    case SymTekKPRS232:
    case DeltaRFSRS232:
    case Delta1688RS232:
    case KuwanoRS232:
    case DeltaCastleRS232:
    case DeltaEdgeRS232:
    case DeltaMatrixRS232:
    case DeltaSummitRS232:
    case Advantest_LH4_RS232:
    case MultiTest9308_RS232:
    case MultiTest9918_RS232:
    case Yokogawa_LT935_RS232:
    case Yokogawa_LT9730_RS232:
    case Yokogawa_LT9900_RS232:
    case Aetrium_55V8_RS232:
    case EvaluationHandler:
    case Yokogawa_HS2040_RS232:  HandlerCommClass = RS232Handler; HandlerTimeout_ms = DFLT_HNDLR_TIMEOUT; break;
    case Rasco_SO3000_RS232:
    case Tesec_4380_RS232:       HandlerCommClass = RS232Handler; HandlerTimeout_ms = DFLT_HNDLR_TIMEOUT; 
        IsStripHandler   =  TRUE; break;
    case EG2001RS232:
    case TSKAPM90:
    case EG4080:                 HandlerCommClass = RS232Prober; HandlerTimeout_ms = DFLT_PRBR_TIMEOUT; break;
    case EGMSP:
    case IPSTIJ:                 HandlerCommClass = UNSUPPORTEDHandler; break;
    case TSKActiveController:
    case EG2001ActiveController:
    case EG4080ActiveController: HandlerCommClass = TWACHandler; HandlerTimeout_ms = DFLT_PRBR_TIMEOUT; break;
    default:                     HandlerCommClass = UNSUPPORTEDHandler;
        LogMsg("Handler type %s is an UNKNOWN Handler type. HELP!", HandlerTypeStr.c_str());
        break;
    }
#if defined(JIMP)
    if (HandlerCommClass == RS232Handler) {
        P849.lout(lout());
    }
#endif   
// configure the serial comms
    if (HandlerCommClass == RS232Handler) {
#if defined(JIMP)
        if (!P849.ConfigComm(STR_DFLT_COMMS_CFG, STR_DFLT_COMMS_BUS, Head)) {
            LogError("Error configuring P849 -" );
            return;
        }
        // Note: negative timeouts will result in 0ms timeouts.
        P849.SetHandshakeTimeout(   DFLT_SER_HNDSHK_TIMEOUT);
        P849.SetMessageCharTimeout( DFLT_SER_MSG_CHAR_TIMEOUT);
        P849.SetMessageTotalTimeout(DFLT_SER_MSG_TOTAL_TIMEOUT);
        P849.SetRetryDelay(         DFLT_SER_RETRY_DELAY);
        P849.SetMaxRetries(         DFLT_SER_MAX_RETRIES);
        P849.SetMaxRecoveries(      DFLT_SER_MAX_RECOVERIES);
        P849.DoRetryOnHandshakeFail(TRUE);
        P849.EnableLogIO(DFLT_ENABLELOGIO);
#endif

    }
#if 0
// agilliga - send this info down to twacComms
    else if (HandlerCommClass == TWACHandler) {
        TWACInFile = TWACInput;
        TWACOutFile = TWACOutput;
        TWACProber = new TWAC(TWACInFile.c_str(), TWACOutFile.c_str());

    }
#endif
}

/*****************************************************************************
* *** GetMaxBinNumbers ***
*
*  DESCRIPTION: Looks through a BinInfo record and finds the largest HardBin
*               and SoftBin number
*****************************************************************************/
void CFaTIHooks::GetMaxBinNumbers(ProgramControlBinInfoStruct *binptr, int totalbins, int &hbin, int &sbin)
{
    hbin = -1; sbin= -1;
    if (binptr != NULL)
        for (int ii=0; ii<totalbins; ii++) {
            if (binptr->d_hwbin[ii] > hbin)
                hbin = binptr->d_hwbin[ii];
            if (binptr->d_swbin[ii] > sbin)
                sbin = binptr->d_swbin[ii];
        }
}


/*****************************************************************************
* *** InitSiteVariables ***
*
*  DESCRIPTION:
*    Initializes the variables that control management of multisite testing
*****************************************************************************/
void CFaTIHooks::InitSiteVariables()
{
#if defined (NEVER)
    ASSERT(max_handler_site <= ev_MaxSite);
// get loaded site information before polling handler
    num_loaded_sites = program->getNumberOfLoadedSites()-1;       //  enVision is ALWAYS high by 1,
                                                                  //  because of 0 vs. 1 array indexing
    if (EVXA_ChkError(program, "getNumberOfLoadedSites")) {
        num_loaded_sites = 0;
    }
    loaded_sites = program->getLoadedSites();
    if (EVXA_ChkError(program, "getLoadedSites")) {
        loaded_sites = 0;
    }
#endif
    current_insertion = 0;
    for (int i=0; i < NumLoadedSites; i++) {
        full_sites[i] = 0;
        reinsert_sites[i] = 0;
        tested_sites[i] = 0;
        selected_sites[i] = 0;
        xcoords[i] = 0;
        ycoords[i] = 0;
        StartOfStrip = 0;
        EndOfStrip   = 0;
        orloc        = 0;
        switch (i) {
        case 0 :
        case 1 :
            xoffset_from_site1[i] = 0;        // Reported by TWAC
            yoffset_from_site1[i] = 0;        // Reported by TWAC
            TWxoffset_from_site1[i] = 0;        // Reported by TWAC
            TWyoffset_from_site1[i] = 0;        // Reported by TWAC
            break;
        default:
            xoffset_from_site1[i] = i*1;      // For diagonal probe cards,
            yoffset_from_site1[i] = i*1;      // up and to the right. 
            TWxoffset_from_site1[i] = i*1;      // For diagonal probe cards,
            TWyoffset_from_site1[i] = i*1;      // up and to the right. 
            break;
        }
        SaveReprobeBin[i] = NO_REPROBE_BIN;
    }

} // TIHandler::InitSiteVariables


/*****************************************************************************
* *** GetReprobeInhibitList ***
*
*  DESCRIPTION:
*****************************************************************************/
void CFaTIHooks::GetReprobeInhibitList()
{
    char tempstr[DFLT_BUF_SIZE];
    char *binnumstr;
    int  ii;
    int  binnum;

    ProgramControl* program = &ctrl().programCtrl();
    for (ii=0;ii<=MAXHARDBIN;ii++)              // Initial condition, all inhibited
        ReprobeInhibitedList[ii] = TRUE;
    strcpy(tempstr, GetTestProgramExpression(program, "TIReinsertBinList.Meas", EVX_SHOW_VALUE));
    if (strlen(tempstr) > 0) {
        if ((binnumstr = strtok(tempstr, ":,")) != NULL)
            do {
                binnum = atoi(binnumstr);
                if ((binnum > 0) && (binnum <= MAXHARDBIN))
                    ReprobeInhibitedList[atoi(binnumstr)] = FALSE;
                else
                    LogMsg("ERROR : Bad BIN number in TIReinsertBinList : %s", binnumstr);
            } while ((binnumstr = strtok(NULL, ":,")) != NULL);
    }
    else {
        strcpy(tempstr, GetTestProgramExpression(program, "TINoReinsertBinList.Meas", EVX_SHOW_VALUE));
        if (strlen(tempstr) > 0) {
            for (ii=0;ii<=MAXHARDBIN;ii++)
                ReprobeInhibitedList[ii] = FALSE;
            if ((binnumstr = strtok(tempstr, ":,")) != NULL)
                do {
                    binnum = atoi(binnumstr);
                    if ((binnum > 0) && (binnum <= MAXHARDBIN))
                        ReprobeInhibitedList[atoi(binnumstr)] = TRUE;
                    else
                        LogMsg("ERROR : Bad BIN number in TINoReinsertBinList : %s", binnumstr);
                } while ((binnumstr = strtok(NULL, ":,")) != NULL);
        }
    }
}


/**************************************************************************
*
* InitStripGTRDataFile
*
* This routine is called at segment start to gets the StripGTRfile ready
* to store data. The file is overritten if it alread exits;
*
* PARAMETERS:
*   NONE
***************************************************************************/
void  CFaTIHooks::InitStripGTRDataFile()
{
    WriteTIFile("/tmp/USP_StripGTRFile","w","",NOROLLOVER);
}

/**************************************************************************
*  AddStripGTRData
*
* This routine is called when we build the bin data to go to the handler.
*
* It add data for a units tested on a GTR enabled Strip handler to a file.
* This data is used if a tested strip goes to retest after testing has started
* on the strip.
*
* Any unit data left in this file at end of sequence will have the
* bins changed to retest. Data is removed when the the strip passes the
* output reader.
*
* The fomat for the file is 1 unit of data per line;
* line format:
*  <strip ID>, <site>,<unit Number>,<Bin>
*
* PARAMETERS:
*   StripID  : Current Strip ID
*   site_num : Site number tested
*   unit_num : Unit Number
*   bin_num  : Bin Number
*
***************************************************************************/
void  CFaTIHooks::AddStripGTRData(const char *s_StripID, int site_num, int unit_num, int bin_num)
{
    char outstr[40];
    sprintf(outstr,"%s %d %d %d",s_StripID, site_num,unit_num,bin_num);
    WriteTIFile("/tmp/USP_StripGTRFile","a",outstr,NOROLLOVER);
}


bool CFaTIHooks::run(void)
{
     if (m_twHeaderDone) {
        DoTestwareBinning();
	//        TestWareDMessageState = TRUE;
    }
    
    // after "TE" binning sent.

    ctrl().invoke("Test Start", "Enable");
    
    //          while (!stopRequested()) {

    //       }
	   
            return true;


}



/*****************************************************************************
* *** TestOEE Interface functions. 
*
*  DESCRIPTION: These functions are called to build the correct packets to 
*               send to TesterProfile for TestOEE. TesterProfile is actually
                handled by the EVXA program, these format data for it. 
*****************************************************************************/
// replaced with CTIProfiler & m_profileData.reset();
#if 0
void TITesterProfileRecord::clear()
{
    ProfileTested         = 0;
    ProfileTestedGood     = 0;
    ProfileTime           = 0;
    ProfileCumulTime      = 0;
    ProfileCumulTimeGood  = 0;
    ProfileMinTime        = 0;
    ProfileMaxTime        = 0;
    ProfileCountingEnabled= FALSE;
    ProfileSitesTested    = 0;
    ProfileInsertions     = 0;
}
#endif

