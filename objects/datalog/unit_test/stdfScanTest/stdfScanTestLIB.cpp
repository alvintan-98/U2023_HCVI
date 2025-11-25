
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  DLOGTestEUTLib.cpp
//
////////////////////////////////////////////////////////////////////////////////
#undef TC
#include <boost/filesystem.hpp>
#include "STDFv4Reader.h"

#include <RunTimeData.hxx>
#include <WaferDescriptor.hxx>
#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include <Unison.h>
#include <DatalogMethod.h>
#include "/vobs/objects/include/user/DatalogData.h"
#include <UtlDatalogMethod.h>
#include <UtlDatalogData.h>
#include "UTL_LimitTable.h"
#include <UTL_BaseMid.h>
#include <cmath>
#include <unit_test/LtxUtso.h>
#include <UTL_UTest.h>
#include <UNO_TestGroup.hxx>
#include <etic/EVe_Sites.hxx>
#include <UTLDriverManager.h>
#include <UTL_GenBurstExec.h>
#include <UTLBurstSupport.h>
#include "/vobs/objects/include/user/UnisonObjects.h"
#include "/vobs/vars/include/user/UnisonVars.h"
#include "/vobs/vars/include/dev/PinSupport.h"
#include <UTL_ModelSupport.h>
#include <algorithm>
#include <random>

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

// ***************************************************************************** 
// External references

extern void ev_test_event(const char *name);
extern void ev_end_test_event(const char *name);
extern void ev_update_start_of_lot(bool is_start);
extern void ev_end_of_lot_event();
extern void ev_start_of_wafer_event();
extern void ev_end_of_wafer_event();
extern void initializeTestLimitResults();
extern void NotifyClientsTestResult(EVO_Flow *flow);

// ***************************************************************************** 
// Primitives

static const std::string DLOG_FILES_DIR = "./dlogfiles/";

static char StrBuff[2048];
static int BuffPtr = 0;

struct RangeFields {
    double min;
    double max;
    double multi;
    const char *term;
};

static struct RangeFields ranges[] = {
    { -1e-12, 1e-12, 1e12, "p" },
    { -1e-9, 1e-9, 1e9, "n" },
    { -1e-6, 1e-6, 1e6, "u" },
    { -1e-3, 1e-3, 1e3, "m" },
    { -1.0, 1.0, 1.0, "" },
    { -1e3, 1e3, 1e-3, "K" },
    { -1e6, 1e6, 1e-6, "M" },
    { -1e9, 1e9, 1e-12, "G" },
    { -1e12, 1e12, 1e-12, "T" },
};


using namespace LTXC::STDFv4;

static double local_GetTime ()
{
    struct timeval value;
    double ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return ret;
}

static const char *local_feng (double value)
{
    if (BuffPtr > 1024) BuffPtr = 0;
    for (int ii = 1; ii < (sizeof (ranges) / sizeof (ranges[0])); ii++) {
        if ((value >= ranges[ii].min) && (value <= ranges[ii].max)) {
            double ret = value * ranges[ii - 1].multi;
            sprintf (&StrBuff[BuffPtr], "%f%s", ret, ranges[ii - 1].term);
            int marker = BuffPtr;
            BuffPtr += (strlen (&StrBuff[marker]) + 1);
            return &StrBuff[marker];
        }
    }
    return "??";
}



// ***************************************************************************** 
// Utilities

static const int NumDlogSlots = 4;

// Slot 0 = LTXC_Datalog::ASCII Immediate 
// Slot 1 = LTXC_Datalog::STDFV4 Immediate 
// Slot 2 = LTXC_Datalog::ASCII Buffered 
// Slot 3 = LTXC_Datalog::STDFV4 Buffered 

static bool EnableDlogSlot(int slot, bool is_fail_only, const std::string & cfilename)
{

    const char *pathname = ResolveObjectFile (cfilename.c_str(), "/vobs/objects/datalog/unit_test/stdfScanTest/dlogfiles", false, "./");
    std::string spath(pathname);

    if ((slot >= 0) && (slot < NumDlogSlots)) {
        for (int ii = 0; ii < NumDlogSlots; ++ii)
            EV_CURTP -> SetDLogFilterExpr(ii, "Dlog:FilterOff");
        EV_CURTP -> SetDLogFilterExpr(slot, is_fail_only ? "Dlog:FailOnly" : "Dlog:FilterOn");
        EV_CURTP -> SetFileDestination(slot, (spath.size() > 0 ? spath.c_str() : ""));
        UTLDatalogMethod::SetupDatalogEnables();
        return true;
    }
    return false;
}

static int GX1_HWType = -1;

static void InitializeLotInfo()
{
    static bool InitDone = false;
    if (InitDone)
        return;
    InitDone = true;
    typedef std::tuple<std::string, std::string, bool> lot_info_init;
    std::vector<lot_info_init> lot_info_vals {
        lot_info_init { "TargetName", "CurrentBuild", true },
        lot_info_init { "TesterName", "CurrentNode", true },
        lot_info_init { "TestTemp", "ROOM", false },
        lot_info_init { "TestSpecName", "time_specs", false },
        lot_info_init { "RomCode", "204", false },
        lot_info_init { "AuxDataFile", "DataFile1", false },
        lot_info_init { "ProtectionCode", "X", false },
        lot_info_init { "DateCode", "L", false },
        lot_info_init { "TestSetup", "HandTest", false },
        lot_info_init { "FileNameRev", "12", false },
        lot_info_init { "TestFacility", "Xcerra", false },
        lot_info_init { "TestFloor", "mil", false },
        lot_info_init { "UserText", "Emulation unit test", false },
        lot_info_init { "ExecDescription", "Unison", false },
#if 0
          15: PROT_COD           C*1         " "
          16: BURN_TIM           U*2           0 (0x0000)
          18: CMOD_COD           C*1         " "
          2f: NODE_NAM           C*n          ""
          43: JOB_REV            C*n          ""
          4d: OPER_NAM           C*n          ""
          59: TEST_COD           C*n          ""
          5a: TST_TEMP           C*n          ""
          5b: USER_TXT           C*n          ""
          5c: AUX_FILE           C*n          ""
          5d: PKG_TYP            C*n          ""
          62: DATE_COD           C*n          ""
          63: FACIL_ID           C*n          ""
          64: FLOOR_ID           C*n          ""
          6a: OPER_FRQ           C*n          ""
          6b: SPEC_NAM           C*n          ""
          6c: SPEC_VER           C*n          ""
          76: SETUP_ID           C*n          ""
          77: DSGN_REV           C*n          ""
          78: ENG_ID             C*n          ""
          79: ROM_COD            C*n          ""
          7a: SERL_NUM           C*n          ""
          7b: SUPR_NAM           C*n          ""
#endif
    };
    for (auto it1 = lot_info_vals.begin(); it1 != lot_info_vals.end(); ++it1) {
        StringS val = TestProg.GetLotInfo(std::get<0>(*it1).c_str());
        if (std::get<2>(*it1) || (val.Length() == 0))
            TestProg.SetLotInfo(std::get<0>(*it1).c_str(), std::get<1>(*it1).c_str());
    }
    UTL_DRIVER_MANAGER *drman = UTL_DRIVER_MANAGER::GetDriverManager();
    if (drman != NULL)
        GX1_HWType = drman -> GetHardwareType("GX1");
}

static std::pair<std::string, std::string> SetupDlogConstants(int slot, const char *lotid, const char *sublotid, const char *phid, bool enable_tsr, int num_func_fails, int num_scan_fails, const char *waferid = NULL)
{
    EV_CURTP -> SetLotId(lotid);
    EV_CURTP -> SetSublotId(sublotid);
    EV_CURTP -> SetPHId(phid);
    EV_CURTP -> SetCollectTestSummaryInfo(enable_tsr ? TRUE : FALSE);
    EV_CURTP -> SetDlgFuncFails(num_func_fails);
    EV_CURTP -> SetDlgScanFails(num_scan_fails);
    EV_CURTP -> SetNextWaferId(waferid);
    EV_CURTP -> SetDlgFileFreq(slot, "DlogFreq:Lot");
    BaseSymbol *wafermap = TR_FindSymbol("Wafer1");
    if ((waferid != NULL) && (*waferid != '\0') && (wafermap != NULL)) {
        if ((sublotid != NULL) && (strcmp(sublotid, "Wafer") == 0))
            EV_CURTP -> SetDlgFileFreq(slot, "DlogFreq:Wafer");
        EV_CURTP -> SetActiveWaferMap(wafermap);
        TestProg.SetLotInfo("CardID", "Prober1");
        TestProg.SetLotInfo("CardType", "ProbeCard1");
        TestProg.SetLotInfo("LoadBoardID", "");
        TestProg.SetLotInfo("LoadBoardType", "");
        TestProg.SetLotInfo("TestPhase", "WaferTest");
    }
    else {
        EV_CURTP -> ClearActiveWaferMap();
        TestProg.SetLotInfo("CardID", "");
        TestProg.SetLotInfo("CardType", "");
        TestProg.SetLotInfo("LoadBoardID", "LBID1");
        TestProg.SetLotInfo("LoadBoardType", "LBType1");
        TestProg.SetLotInfo("TestPhase", "FinalTest");
    }

    stringstream ret1, ret2;
    ret1 << "slot" << slot << "_${LotId}_${SublotId}_${PHID}_";
    ret2 << "slot" << slot << "_" << lotid << "_" << sublotid << "_" << phid << "_";
    if (enable_tsr) {
        ret1 << "tsr_";
        ret2 << "tsr_";
    }
    ret1 << num_func_fails << "_" << num_scan_fails;
    ret2 << num_func_fails << "_" << num_scan_fails;
    return std::pair<std::string, std::string>(ret1.str(), ret2.str());
} 

static bool SetAttribute(int slot, const char *attribute, bool enable)
{
    if ((slot >= 0) && (slot < NumDlogSlots) && (attribute != NULL) && (attribute[0] != '\0')) {
        UTL_DatalogMethod *dlmid = NULL;
        SharedMemory::lock shmLock;
        if (!(EV_CURTP->GetUTLDlogImmediate())[slot].IsNull())
            dlmid = (EV_CURTP->GetUTLDlogImmediate())[slot].dref();
        else if (!(EV_CURTP->GetUTLDlogBuffered())[slot].IsNull())
            dlmid = (EV_CURTP->GetUTLDlogBuffered())[slot].dref();
        if (dlmid != NULL) {
            int nattrs = dlmid -> GetNumAttributes();
            for (int ii = 0; ii < nattrs; ++ii) {
                const char *name = dlmid -> GetAttributeName(ii);
                if ((name != NULL) && (strcmp(name, attribute) == 0)) {
                    EV_CURTP -> SetUTLDlogAttribute (slot, ii, enable);
                    return true;
                }
            }
        }
    }
    return false;
}

static std::string SetAttributes(int slot, bool append_pin_name, bool unit_auto_scale, bool per_site_summary, bool enable_verbose, bool enable_scan, bool enhanced_func_chars)
{
    SetAttribute(slot, "AppendPinName", append_pin_name);
    SetAttribute(slot, "UnitAutoscaling", unit_auto_scale);
    SetAttribute(slot, "PerSiteSummary", per_site_summary);
    SetAttribute(slot, "EnableVerbose", enable_verbose);
    SetAttribute(slot, "EnableScan2007", enable_scan);
    SetAttribute(slot, "EnhancedFunctionalChars", enhanced_func_chars);
    std::string ret("_");
    ret += (append_pin_name ? "t" : "f");
    ret += (unit_auto_scale ? "t" : "f");
    ret += (per_site_summary ? "t" : "f");
    ret += (enable_verbose ? "t" : "f");
    ret += (enable_scan ? "t" : "f");
    ret += (enhanced_func_chars ? "t" : "f");
    return ret;
}

static void ExecuteBin(const char *binname)
{
    if ((binname != NULL) && (*binname != '\0')) {
        BaseSymbol *BinObj = TR_FindSymbol(binname, EV_BIN);
        if (BinObj != NULL)
            BinObj -> Execute();
    }
}

extern int64_t utl_partTextTransactionCount;	// Needed to force the reset of the PartText expression

static void DoStartOfTest(int pass_num, bool do_wafer)
{
    set_active_sites(EV_CURTP -> GetSelectedSites());
    EV_CURTP -> SetRunMode(EV_TP_TEST);
    initializeTestLimitResults();
    EV_CURTP -> SetNextSerial(-1);
    EV_CURTP -> UpdateSerial();
    if (do_wafer) {
        int nsites = 0;
        const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
        for (int si = 0; si < nsites; si++)
            EV_CURTP -> SetWaferCoords(pass_num, si, sites[si]);
    }
    EVO_Flow *flow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    if (flow != NULL)
        flow -> BeforeExec();
    TestProg.SetPartText("This should be cleared by ev_test_event");
    Expr &ee = EV_CURTP->GetPartTextExpr();
    utl_partTextTransactionCount = ee.GetTransactionCount().GetInt64();		// this code makes the ev_test_event not see a dirty status of the SetPartText above so it clears the PartText
    ev_test_event("");
}

static void DoEndOfTest()
{
    ExecuteBin("Pass_All");
    ev_end_test_event("");
    EVO_Flow *flow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    if (flow != NULL) {
        NotifyClientsTestResult(flow);
        flow -> AfterExec();
    }
    EV_CURTP -> IncrementRunNumber();
    EV_CURTP -> IncrementNextSerial();
    UTLDatalogMethod::IncEOTTransactionCount();
}


// ***************************************************************************** 
extern void UTL_ResetMinorId();

class utl_TestContext {
    public:
        utl_TestContext(const char *name = NULL);
        ~utl_TestContext();
        bool SetBlock(const char *block_name);
    private:
        static UTL_UTest *current_test;
        static UUT_Block *current_block;
};

UTL_UTest *utl_TestContext::current_test = NULL;
UUT_Block *utl_TestContext::current_block = NULL;

utl_TestContext::utl_TestContext(const char *name)
{
    if (current_block != NULL) {
        ev_RunTime.UnRegisterTestBlock();
        current_block = NULL;
    }
    current_test = NULL;
    UNO_TestGroup *tgroup = (UNO_TestGroup *)TR_FindSymbol(name, EV_TESTGROUP);
    if (tgroup != NULL) {
        current_test = tgroup -> GetTestGroupExecObj();
        if (current_test != NULL) {
            EVO_FlowNode *node = tgroup -> GetFirstFlowNode();
            if (node != NULL) {
                const Expr *ee = node -> GetTestIDExpr();
                if (ee != NULL) {
                    if (ee -> IsIntegerScalar())
                        EV_CURTP -> SetMajorId(ee -> GetIntValue());
                    else
                        EV_CURTP -> SetMajorId(ee -> GetValue(NATURAL_FORMAT));
                }
            }
            UTL_ResetMinorId();
            UTLDatalogMethod::DoCollection("StartTestNode");
        }
    }
}

utl_TestContext::~utl_TestContext()
{
    if (current_block != NULL) {
        ev_RunTime.UnRegisterTestBlock();
        current_block = NULL;
    }
    current_test = NULL;
}

bool utl_TestContext::SetBlock(const char *block_name)
{
    if (current_test != NULL) {
        UUT_Block *block = current_test -> GetBlock(block_name);
        if (block != NULL) {
            if (current_block != NULL)
                ev_RunTime.UnRegisterTestBlock();
            current_block = block;
            ev_RunTime.RegisterTestBlock(block);
            UTLDatalogMethod::DoCollection("StartTestBlock");
            return true;
        }
    }
    return false;
}




class scanBitFailInfo {
public:
    scanBitFailInfo(int BitCell, std::vector<std::string> scanPins);
    ~scanBitFailInfo() {}

    int GetCycle()                   { return 768 + ((GetScanReg()-1)*512) + GetScanBit(); }
    int GetScanBit()                 { return (scanBitCell %256); }
    int GetScanReg()                  { return (scanBitCell / 256); }
    int GetNumFailPins()              { return failingPinNames.size(); }
    std::string GetFailPin(int index) { return failingPinNames[index]; }

private:
    int scanBitCell;
    std::vector<std::string> failingPinNames;
    
};

scanBitFailInfo::
scanBitFailInfo(int bitCell, std::vector<std::string> scanPins):
    scanBitCell(bitCell),
    failingPinNames()
{
    std::vector<std::string> failingScanPins;
    failingScanPins = scanPins;
    //    int numFailingPins = 4;
    int numFailingPins = (rand()%4) +1;
    if (numFailingPins == 0) numFailingPins = 1;
    for (int index = 0; index < numFailingPins; index++) {
        failingPinNames.push_back(failingScanPins[index]);
    }
}
  
class siteFailInfo {
public:
    siteFailInfo(int failSite, int numFailingBits, std::vector<std::string> scanPins);
    ~siteFailInfo() {}

    int GetSiteIndex() { return siteIndex; }
    int GetNumScanBitFails() { return numScanFails; }
    int GetTotalFails();
    std::vector<scanBitFailInfo>& GetScanCellFails() {  return scanCellFails; }

private:
    int siteIndex;
    int numScanFails;
    std::vector<scanBitFailInfo> scanCellFails;
};

siteFailInfo::siteFailInfo(int failSite, int numFailingBits, std::vector<std::string> scanPins): 
                           siteIndex(failSite), numScanFails(numFailingBits), scanCellFails() 
{

    // create list of failing random failing scanBits.
    std::vector<bool> failingScanBitsList(2048-numScanFails);
    for (int i = 0; i < numScanFails; i++)  failingScanBitsList.push_back(1);
//     auto rnd = std::default_random_engine {};
//     std::shuffle(failingScanBitsList.begin(), failingScanBitsList.end(), rnd);
    std::vector<bool>::iterator bitIter;
    int site = 1;
    // add fails for each of the failing scan bits
    int bitNumber = 0;
    for (bitIter = failingScanBitsList.begin(); bitIter != failingScanBitsList.end(); bitIter++) {
        if (*bitIter == true) {
            // scan bit failed, add failing pins
            scanBitFailInfo bitFailData(bitNumber+256, scanPins);
            scanCellFails.push_back(bitFailData);
        }
        bitNumber++;
    }
}


int siteFailInfo::
GetTotalFails()
{
    int totalFails = 0;
    std::vector<scanBitFailInfo>::iterator scanBitIter;
    for (scanBitIter = scanCellFails.begin(); scanBitIter != scanCellFails.end(); scanBitIter++) {
        totalFails += scanBitIter->GetNumFailPins();
    }
    return totalFails;
}

static void GenerateFailData(std::vector <siteFailInfo>& testFails, int numSites, int maxScanFails)
{
    std::string p1("P01");
    std::string p5("P05");
    std::string p13("P13");
    std::string p15("P15");
    std::vector<std::string> scanPins;
    scanPins.push_back(p1);
    scanPins.push_back(p5);
    scanPins.push_back(p13);
    scanPins.push_back(p15);
    int numFailingSites = (rand()%numSites) +1;

    // create random list of random failing sites.
    std::vector<bool> failingSitesList(numSites-numFailingSites);
    for (int i = 0; i < numFailingSites; i++)  failingSitesList.push_back(1);
//     auto rnd = std::default_random_engine {};
//     std::shuffle(failingSitesList.begin(), failingSitesList.end(), rnd);
    
    std::vector<bool>::iterator bitIter;
    int site = 0;
    // add fails for each of the failing sites.
    for (bitIter = failingSitesList.begin(); bitIter != failingSitesList.end(); bitIter++) {
        if (*bitIter == true) {
            // create a failing site record;
            int numScanFails = (rand() % (maxScanFails)) +1;
            siteFailInfo siteFails(site, numScanFails, scanPins);
            testFails.push_back(siteFails);
        }
        site++;
    }
}



static void TestScan(const char *patname, const char *burst_str, int minor_id, const char *fail_bin, std::vector <siteFailInfo>& testFails, int pass)
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    bool scan_mode = UTLTestProgSupport::GetScanDlogEnable();
    int num_scan_fails = EV_CURTP -> GetDlgScanFails();
    int num_bit_fails = num_scan_fails + 2;		// two extra to run over
    int num_fail_vecs = EV_CURTP -> GetDlgFuncFails();
    UTL::Pattern pat(patname);
    if (pat.Valid() && (pat.GetPatternType() == UTL::PATTERN_SCAN)) {
        TMResultM res(TM_PASS);
        UTLBurstExecSupport::ActivateBurst(burst_str != NULL ? burst_str : patname, "emulator", 20, true);
        UTLDigitalScanFailCache *sdlman = UTLDigitalScanFailCache::instance();
        sdlman -> Initialize(num_scan_fails);
        UTLDigitalScanFailSliceCache *sdlcache = sdlman -> GetDriverCache(GX1_HWType, UTLDigitalSlice(0, 1));
        if (sdlcache != NULL) {
            sdlcache -> Initialize();
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            std::vector <siteFailInfo>::iterator siteFailsIter;
            for(siteFailsIter = testFails.begin(); siteFailsIter != testFails.end(); siteFailsIter++) {
                int totalFails = siteFailsIter->GetTotalFails();
                int siteIndex = siteFailsIter->GetSiteIndex();
                SITE site = sites[siteIndex];
                sdlcache -> AddTotalFails(site, totalFails+4);
                
                std::vector<scanBitFailInfo>& scanCellFails = siteFailsIter->GetScanCellFails();
                std::vector<scanBitFailInfo>::iterator scanCellIter;
                for (scanCellIter = scanCellFails.begin(); scanCellIter != scanCellFails.end(); scanCellIter++) {
                    int cycle = scanCellIter->GetCycle();
                    int numFailPins = scanCellIter->GetNumFailPins();
                    for (int pinIndex = 0; pinIndex < numFailPins; pinIndex++) {
                        std::string pinName = scanCellIter->GetFailPin(pinIndex);
                        int pgid = EV_Pgid::NameToPin(pinName.c_str());
                        // std::cout << "addfail pgid = " << pgid << " site = " << site << " cycle = " << cycle << " pass = " << pass << " pinName = " << pinName << std::endl; 
                        status = sdlcache -> AddFail(site, cycle, pgid);
                        CHECK_EQUAL(true, status);
                        if (status == false) {
                            break;
                        }
                    }
                }
                res[sites[siteIndex]] = TM_FAIL;
            }
        }
        DLOG.Functional(pat.GetPatternPins(), res, "ScanPat1 Exec", fail_bin, UTL_VOID, minor_id);
    }
}

// ***************************************************************************** 
// Program emulation
static void DoEmulationRun(int pass_num, std::vector <siteFailInfo>& testFails, bool do_wafer = false)
{
    DoStartOfTest(pass_num, do_wafer);
    int tid = 1;
    // Functional events
    {
        utl_TestContext cxt("ExecPats");
        UnitTestSetupObjects setup("Setup1");

    // Scan events
        cxt.SetBlock("ScanPat1");
        TestScan("ScanPat1", NULL, 2000, "Fail_Scan", testFails, pass_num);
    }
    // Text events
    // Generic events
    DoEndOfTest();
}

// ***************************************************************************** 


static double EmulateWafer(int num_td, std::vector <std::vector<siteFailInfo>>& waferFails)
{
    InitializeLotInfo();
    double start_t = local_GetTime();
    ev_start_of_wafer_event();
    for (int pass = 0; pass < num_td; ++pass) {

        std::vector <siteFailInfo> testFails;
        GenerateFailData(testFails, 128, 100);
        waferFails.push_back(testFails);
        DoEmulationRun(pass, testFails, true);
    }

    ev_end_of_wafer_event();
    return local_GetTime() - start_t;
}


static bool CheckSTDScanFails(const std::string & filename, std::vector <std::vector<siteFailInfo>>& waferFails)
{
 
    IMPORT_UT_CONTEXT();
    namespace fs = boost::filesystem;
    namespace stdf = LTXC::STDFv4;
    std::string fullFileName = filename+".std";

    const char *pathname = ResolveObjectFile (fullFileName.c_str(), "/vobs/objects/datalog/unit_test/stdfScanTest/dlogfiles", false, "./");
    std::cout << "Opening filename: "  << pathname << std::endl;

    fs::path stdfFile = pathname;
    int nsites =0;
    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

    stdf::Reader reader { stdfFile.string() };
    std::map<std::string, int> PinNameToPMRIndex;
    std::vector <std::vector<siteFailInfo>>::iterator testRunIter = waferFails.begin();
    std::vector<siteFailInfo>& siteFails = *testRunIter;
    std::vector<siteFailInfo>::iterator siteFailIter = siteFails.begin();
    int targetSite = siteFailIter->GetSiteIndex() +1;
    int pass = 0;
    bool updatePass = false;
                                            
    
    while(!reader.eof())
    {
        auto recPtr = reader.NextRecord();
        auto & record = *recPtr;
        
        // Certain records have values that change, like times, so we clear them here to ignore them.
        switch (record.Type())
        {
            case stdf::Record::TYPES::PMR:
            {
                auto & rec = record.Get<stdf::PMR_struct>();
                std::string pinName = rec.get_PHY_NAM();
                int pmrIndex = rec.get_PMR_INDX();
                if ( PinNameToPMRIndex.find(pinName) == PinNameToPMRIndex.end())
                    PinNameToPMRIndex[pinName] = pmrIndex;
                break;
            }
            case stdf::Record::TYPES::STR:
            {
                updatePass = true;
                auto & rec = record.Get<stdf::STR_struct>();
                int site = rec.get_SITE_NUM();
                if (site == targetSite) {
                    // verify the failing data for this site

                    int totalNumFails = siteFailIter->GetTotalFails();
                    int totl_cnt = rec.get_TOTL_CNT();
                    //    std::cout << "str rec pass = " << pass << " site = " << site << " totalNumFails = " << totalNumFails << std::endl; 

                    CHECK_EQUAL(totl_cnt,totalNumFails);
                    if (totl_cnt != totalNumFails)
                        std::cout << "Error, unexpected fail error in STR record for Site " << site << " totl_cnt =" << totl_cnt << " totalNumFails = " << totalNumFails << std::endl;

                    std::vector<scanBitFailInfo>& scanCellFails = siteFailIter->GetScanCellFails();
                    std::vector<scanBitFailInfo>::iterator cellIter;
                    
                    std::vector<unsigned long long> cycOffsets = rec.get_CYC_OFST();
                    std::vector<unsigned long long>::iterator recCycOffIter = cycOffsets.begin();

                    std::vector<unsigned short> pmrIndexes = rec.get_PMR_INDX();
                    std::vector<unsigned short>::iterator recPmrIndxIter = pmrIndexes.begin();
                    
                    _dn & recBits = rec.FAL_MAP();
                    _dn targBits;
                    targBits.resize(24*128+1);
                    for (cellIter = scanCellFails.begin(); cellIter != scanCellFails.end(); cellIter++) {
                        int tCycle = cellIter->GetCycle();
                        int numPins = cellIter->GetNumFailPins();
                        for (int pinIndex=0; pinIndex < numPins; pinIndex++) {
                            std::string tPin = cellIter->GetFailPin(pinIndex);
                            int tPinIndex = (site-1)*24 + PinNameToPMRIndex[tPin];
                            targBits.set(tPinIndex-1, true);
                            _u2 recPmrIndex = *recPmrIndxIter;
                            CHECK_EQUAL(tPinIndex, recPmrIndex);
                            int recCycle = (int)*recCycOffIter;
                            CHECK_EQUAL(tCycle, recCycle);
                            recCycOffIter++;
                            recPmrIndxIter++;
                        }
                    }
                    CHECK(recBits==targBits);

                    siteFailIter++;
                    if (siteFailIter == siteFails.end()) {
                        testRunIter++;
                        if (testRunIter == waferFails.end()) {
                            return true;
                        }
                        siteFails = *testRunIter;
                        siteFailIter = siteFails.begin();
                    }
                    targetSite = siteFailIter->GetSiteIndex() +1;
                }
                else {
                    // verify this site has no fails
                    int totalFails = rec.get_TOTF_CNT();
                    int totalFailsLogged = rec.get_TOTL_CNT();
                    if (totalFailsLogged != 0 || totalFails != 0) {
                        // error
                        std::cout << "Error, unexpected fail found in STR record for Site " << site << std::endl;
                        return false;
                    }
                   
                }
                break;

            }

            case stdf::Record::TYPES::PRR:
            {
                auto & rec = record.Get<stdf::PRR_struct>();
                auto pText = rec.get_PART_TXT();
                CHECK(pText=="");
                if (pText!="")
                {
                    std::cout << "Error, PRR Part Text not cleared at run start." << std::endl;
                    std::cout << "Part Text found = [" << pText << "]" << std::endl;
                    return false;
                }
                break;
            }
            default:
                if (updatePass) {
                    pass++;
                    updatePass = false;
                }
                break;

        }

    }
    return true;
}

// ***************************************************************************** 
// STDF Tests
// ***************************************************************************** 
static bool ExecSTDF = true;


TEST(STDFWaferImm_2)
{

    // Scan Test1

    if (ExecSTDF == false) return;
    std::cout << "Start of Test STDFWaferImm_2" << std::endl;
    int slot = 1, num_td = 32;
    //                 lot id, sublot id, phid, enable tsr, num func fails, num scan fails
    std::pair<std::string, std::string> filename = SetupDlogConstants(slot, "STDF", "Wafer", "Imm", true, 3, 100, "1");
    //                 AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, EnhancedFunctionalChars                        
    std::string attrinfo = SetAttributes(slot, true, true, true, true, true, false);
    filename.first += attrinfo;
    filename.second += attrinfo;
    EV_CURTP -> SetNextSerial(1);
    EnableDlogSlot(slot, false, filename.first + ".std");

    std::vector <std::vector<siteFailInfo>> waferFails;
    double run_time = EmulateWafer(num_td, waferFails);
    bool status = CheckSTDScanFails(filename.second, waferFails);
    CHECK_EQUAL(true, status);
    std::cout << "End   of STDFWaferImm_2 - Took " << local_feng(run_time) << "s to run " << num_td << " passes." << std::endl << std::endl;
}



