////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  
// Module: 
//
////////////////////////////////////////////////////////////////////////////////
#undef TC
#include <boost/filesystem.hpp>

#include <RunTimeData.hxx>
#include <WaferDescriptor.hxx>
#include <UTL_UTest.h>
#include <UtlDatalogMethod.h>
#include <UTL_BaseMid.h>
#include <cmath>
#include <UNO_TestGroup.hxx>
#include <etic/EVe_Sites.hxx>
#include <UTLDriverManager.h>
#include "cosmlib/string_util/EnvAccess.h"
#include "UserTests.h"
#include "EmulateUtlrtUtils.h"

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

// ***************************************************************************** 
// External references

extern void ev_summary_event(ev_summary_param1 summary_opt, bool unload);
extern void ev_test_event(const char *name);
extern void ev_tems_test_event(const char *name);
extern void ev_end_test_event(const char *name);
extern void ev_update_start_of_lot(bool is_start);
extern void ev_end_of_lot_event();
extern void ev_start_of_wafer_event();
extern void ev_end_of_wafer_event();
extern void ev_program_load_event(bool doModeCheck, bool isLoad = false, bool isStart = false);
extern void initializeTestLimitResults();
extern void NotifyClientsTestResult(EVO_Flow *flow);
    
// ***************************************************************************** 
// Primitives

static const std::string ARCH_NAME = getenv("ARCH_NAME") ? : "x86_64_linux_unknown";
static const std::string UT_DIR = "../";
static const std::string UT_ARCH_DIR = UT_DIR + ARCH_NAME + "_64/";
static const std::string DFLT_FILES_DIR = UT_ARCH_DIR + "dlogfiles/";
static const std::string DLOG_FILES_DIR = LTXC::Cosmos::EnvAccess::getStr("ExecEmulateLogDir", DFLT_FILES_DIR.c_str());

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

static double local_GetTime ()
{
    struct timeval value;
    double ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return ret;
}

/**
 * Get the best range for the value (autorange). Uses 'ranges' struct above to calculate ranges.
 *
 * @param value The value you wish to autorange
 * @return unit prefix corresponding to the best range for value (ie "m" for a value in the  milliamp range, for example)
 */
const char *local_feng (double value)
{
    if (BuffPtr > 1024) BuffPtr = 0;
    for (int ii = 1; ii < (sizeof (::ranges) / sizeof (::ranges[0])); ii++) {
        if ((value >= ::ranges[ii].min) && (value <= ::ranges[ii].max)) {
            double ret = value * ::ranges[ii - 1].multi;
            sprintf (&StrBuff[BuffPtr], "%f%s", ret, ::ranges[ii - 1].term);
            int marker = BuffPtr;
            BuffPtr += (strlen (&StrBuff[marker]) + 1);
            return &StrBuff[marker];
        }
    }
    return "??";
}

// ***************************************************************************** 
// Utilities

/**
 * Turn the datalog slog on or off
 *
 * @param slog The datalog slot to act upon
 * @param is_fail_only If true, enable the slot as FailOnly instead of all data
 * @param cfilename Name of a file to send datalog information to. Can be empty string for no file.
 * @param reset Optional param. Defaults to true. If true and slot >0, then turn off all datalogs before turning on slot.
 * @return false if function did nothing (invalid slot); true otherwise.
 */
static bool EnableDlogSlot(int slot, bool is_fail_only, const std::string & cfilename, bool reset = true)
{
    std::string filename = DLOG_FILES_DIR + cfilename;

    if ((slot >= 0) && (slot < EV_MID_DATALOG_METHOD)) {
        if (reset) {
            for (int ii = 0; ii < EV_MID_DATALOG_METHOD; ++ii)
                EV_CURTP -> SetDLogFilterExpr(ii, "Dlog:FilterOff");
        }
        EV_CURTP -> SetDLogFilterExpr(slot, is_fail_only ? "Dlog:FailOnly" : "Dlog:FilterOn");
        EV_CURTP -> SetFileDestination(slot, (filename.size() > 0 ? filename.c_str() : ""));
        UTLDatalogMethod::SetupDatalogEnables();
        return true;
    }
    return false;
}

static int GX1_HWType = -1;

// The tuple is "Variable Name", "Variable Value", Force Update (bool value)
typedef std::tuple<std::string, std::string, bool> lotInfoInit;

    std::vector<lotInfoInit> lotVals {
        lotInfoInit { "TargetName", "CurrentBuild", true },
        lotInfoInit { "TesterName", "CurrentNode", true },
        lotInfoInit { "TestTemp", "27C", false },
        lotInfoInit { "TestSpecName", "time_specs", false },
        lotInfoInit { "RomCode", "204", false },
        lotInfoInit { "AuxDataFile", "DataFile1", false },
        lotInfoInit { "ProtectionCode", "X", false },
        lotInfoInit { "DateCode", "L", false },
        lotInfoInit { "TestSetup", "HandTest", false },
        lotInfoInit { "FileNameRev", "12", false },
        lotInfoInit { "TestFacility", "Xcerra", false },
        lotInfoInit { "TestFloor", "mil", false },
        lotInfoInit { "UserText", "Emulation unit test", false },
        lotInfoInit { "ExecDescription", "Unison", false },
        lotInfoInit { "Operator", "SUT_Ooperator", false },
        lotInfoInit { "OperFreq", "OpFr01", false },
        lotInfoInit { "EngrLotId", "EngLot123", false },
        lotInfoInit { "Supervisor", "SupId", false },
        lotInfoInit { "TestMode", "P", false },
        lotInfoInit { "BurnInTime", "1234", true },
        lotInfoInit { "Package", "QuadP", false },
        lotInfoInit { "CommandMode", "ModeC", false },
        lotInfoInit { "TestSpecRev", "Ts7.24", false },
        lotInfoInit { "DesignRev", "DR7.32", false },
        lotInfoInit { "FabId", "Frm_ID", false},
        lotInfoInit { "ExecDescription", "Some Exec Description", false},
        lotInfoInit { "WaferUserDesc", "Some User Wafer Description", false},
        lotInfoInit { "WaferMask", "Msk_Id", false},
        lotInfoInit { "HandlerType", "HandlerTypeVal", false},
        lotInfoInit { "DIBType", "DibTypeVal", false},
        lotInfoInit { "TesterType", "TesterTypeVal", false}
    };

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

/**
 * Initializes the lot information passed in by using TestProg.SetLogInfo
 *
 * @param lotVals Data struct of information used to set lot information.
 */
static void InitializeLotInfo(std::vector<lotInfoInit> lotVals)
{
    for (auto it1 = lotVals.begin(); it1 != lotVals.end(); ++it1) {
        StringS val = TestProg.GetLotInfo(std::get<0>(*it1).c_str());
        if (std::get<2>(*it1) || (val.Length() == 0))
            TestProg.SetLotInfo(std::get<0>(*it1).c_str(), std::get<1>(*it1).c_str());
    }
    UTL_DRIVER_MANAGER *drman = UTL_DRIVER_MANAGER::GetDriverManager();
    if (drman != NULL)
        GX1_HWType = drman -> GetHardwareType("GX1");
}

/**
 * Set up the datalog slots using information passed in
 *
 * @param slots Datastruct containing information on how to configure datalog slots. See EmulateUtlrtUtils.h for info on slot_attr_type datastruct.
 */
static void SetupSlots(const std::vector<slot_attr_type> &slots)
{
    int ii = 0;
    for (ii = 0; ii < EV_MAX_DLOG_FUNC; ++ii) {
        EV_CURTP -> GetUTLDlogImmediate()[ii].Zap();
        EV_CURTP -> GetUTLDlogBuffered()[ii].Zap();
    }
    std::map<std::string, BaseSymbol *> mid_lu;
    for (ii = 0; ii < slots.size(); ++ii) {
        const std::string &method = std::get<1>(slots[ii]);
        if (method.size() > 0) {
            BaseSymbol *mid1 = TR_FindSymbol(method.c_str(), EV_MID_DATALOG_METHOD);
            mid_lu[method] = mid1;
        }
    }
    for (ii = 0; ii < slots.size(); ++ii) {
        int slot = std::get<0>(slots[ii]);
        const std::string &method = std::get<1>(slots[ii]);
        const std::string &format = std::get<2>(slots[ii]);
        bool is_buffered = std::get<3>(slots[ii]);
        if (mid_lu[method] != NULL) {
            if (is_buffered)
                EV_CURTP -> GetUTLDlogBuffered()[slot] = *(UTL_DatalogMethod *)mid_lu[method];
            else
                EV_CURTP -> GetUTLDlogImmediate()[slot] = *(UTL_DatalogMethod *)mid_lu[method];
            EV_CURTP -> GetUTLDlogFormatNames()[slot].strcpy(format.c_str(), BASE_SHMINFO);
        }
    }
    extern void utl_install_dlmid();
    utl_install_dlmid();
}

/** 
 * Enable/disable the specified datalog attributes for the datalog slot.
 *
 * @param slot Datalog slot to act upon.
 * @param attribute Datalog attribute to enable/disable.
 * @param enable Enable/Disable the associated attribute on the datalog slot.
 * @return True if the function set attribute properly on the dlog slot; false otherwise
 */
static bool SetAttribute(int slot, const char *attribute, bool enable)
{
    if ((slot >= 0) && (slot < EV_MID_DATALOG_METHOD) && (attribute != NULL) && (attribute[0] != '\0')) {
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

/**
 * Set various datalog attributes on a given datalog slot.
 *
 * @param slot Datalog slot
 * @param append_pin_name True to enable AppendPinName dlog attribute; False to disable
 * @param unit_auto_scale True to autoscale units for slot; False to not
 * @param per_site_summary True to use a per-site summary for dlog slog; False to not
 * @param enable_verbose True to enable verbose datalog; false to use standard
 * @param enable_scan True to enable scan 2007 datalogging; false to not
 * @param summary_only True to have datalog be summary information only; false for full datalog.
 * @return string in the format of _tttfff or such where each t/f is the true/false state of passed in bool parameters in order. 
 *         Can be used for filenames to reference later how the dlog attributes were set
 */
static std::string SetAttributes(int slot, bool append_pin_name, bool unit_auto_scale, bool per_site_summary, bool enable_verbose, bool enable_scan, bool summary_only)
{
    SetAttribute(slot, "AppendPinName", append_pin_name);
    SetAttribute(slot, "UnitAutoscaling", unit_auto_scale);
    SetAttribute(slot, "PerSiteSummary", per_site_summary);
    SetAttribute(slot, "EnableVerbose", enable_verbose);
    SetAttribute(slot, "EnableScan2007", enable_scan);
    SetAttribute(slot, "ASCIISummaryOnly", summary_only);
    SetAttribute(slot, "ASCIIDatalogInColumns", false);
    std::string ret("_");
    ret += (append_pin_name ? "t" : "f");
    ret += (unit_auto_scale ? "t" : "f");
    ret += (per_site_summary ? "t" : "f");
    ret += (enable_verbose ? "t" : "f");
    ret += (enable_scan ? "t" : "f");
    ret += (summary_only ? "t" : "f");
    return ret;
}

/**
 * Get standard file extension based on standard Unison dlog format.
 *
 * @return The standard file extension used for Cohu Unison datalogs. (ie, .std for STDFV4 files, etc)
 */
static std::string GetFileExtension(const std::string format)
{
     if (format == "STDFV4")
         return ".std";
     else if (format == "File")
         return ".ritdb";
     else if (format == "ASCII")
         return ".txt";
     return "";     // Stream. Don't know what to do here.
}

static int PartCounter = 0;

/**
 * Sets up datalog information as well as some lot information.
 *
 * @param slots dlog slog information
 * @param lotid Lot Id
 * @param sublotId sub lot id
 * @param phid Prober Handler ID
 * @param enable_tsr True to collect test summary info
 * @param num_func_fails The number of functional vector fails to collect
 * @param num_scan_fails The number of scan failures to collect
 * @param waferid Wafer Id
 * @return Datalog filenames used for the input information. First in pair is the filename that could be used in Optool 
 *                                                          (using unexpanded Unison variable types (ie "${LotId}")
 *                                                          Second in pair is the expanded variables (ie the ACTUAL filename written to disk)
 */
std::vector<std::pair<std::string, std::string> > SetupDlog(const std::vector<slot_attr_type> &slots, const char *lotid, const char *sublotid, const char *phid, bool enable_tsr, int num_func_fails, int num_scan_fails, const char *waferid) 
{
    SetupSlots(slots);
    EV_CURTP -> SetLotId(lotid);
    EV_CURTP -> SetSublotId(sublotid);
    EV_CURTP -> SetPHId(phid);
    EV_CURTP -> SetCollectTestSummaryInfo(enable_tsr ? TRUE : FALSE);
    EV_CURTP -> SetDlgFuncFails(num_func_fails);
    EV_CURTP -> SetDlgScanFails(num_scan_fails);
    EV_CURTP -> SetNextWaferId(waferid);
    BaseSymbol *wafermap = TR_FindSymbol("Wafer1");
    bool is_wafer = ((waferid != NULL) && (*waferid != '\0') && (wafermap != NULL)) ? true : false;
    if (is_wafer) {
        EV_CURTP -> SetActiveWaferMap(wafermap);
        TestProg.SetLotInfo("CardID", "Prober1");
        TestProg.SetLotInfo("CardType", "ProbeCard1");
        TestProg.SetLotInfo("LoadBoardID", "");
        TestProg.SetLotInfo("LoadBoardType", "");
        if (strcmp(sublotid, "StripLot") == 0)
            TestProg.SetLotInfo("TestPhase", "StripTest");
        else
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
    std::vector<std::pair<std::string, std::string> > filenames;
    for (int ii = 0; ii < slots.size(); ++ii) {
        int slot = std::get<0>(slots[ii]);
        if (is_wafer && (sublotid != NULL) && (strcmp(sublotid, "Wafer") == 0))
            EV_CURTP -> SetDlgFileFreq(slot, "DlogFreq:Wafer");
        else
            EV_CURTP -> SetDlgFileFreq(slot, "DlogFreq:Lot");
        stringstream ret1, ret2;
        ret1 << "slot" << slot << "_${LotId}_${SublotId}_${PHID}_";
        ret2 << "slot" << slot << "_" << lotid << "_" << sublotid << "_" << phid << "_";
        if (enable_tsr) {
            ret1 << "tsr_";
            ret2 << "tsr_";
        }
        std::string attrinfo = SetAttributes(slot, std::get<4>(slots[ii]), std::get<5>(slots[ii]), std::get<6>(slots[ii]), std::get<7>(slots[ii]), std::get<8>(slots[ii]), std::get<9>(slots[ii]));
        ret1 << num_func_fails << "_" << num_scan_fails << attrinfo;
        ret2 << num_func_fails << "_" << num_scan_fails << attrinfo;
        filenames.push_back(std::pair<std::string, std::string>(ret1.str(), ret2.str()));
        std::string file_ext = GetFileExtension(std::get<2>(slots[ii]));
        EnableDlogSlot(slot, std::get<10>(slots[ii]), ret1.str() + file_ext, ii == 0 ? true : false);
    }
    PartCounter = 29;
    return filenames;
}

/**
 * Sets some sample wafer map information
 *
 * @param is_strip Is this a strip or a wafer? (true to strip; false for wafer)
 * @param dir Origin and orientation of axes
 * @param use_meter True to use meter units; false to use Inch units.
 */
static void SetupWaferMap(bool is_strip, int dir, bool use_meter)
{
    EVO_WaferDescriptor *wfd = (EVO_WaferDescriptor *)TR_FindSymbol("Wafer1");
    if (wfd != NULL) {
        wfd -> SetSubstrateType(is_strip ? "Strip" : "Wafer");
        wfd -> SetOriginLocation(dir == 1 ? "UpperRight" : dir == 2 ? "UpperLeft" : dir == 3 ? "LowerRight" : dir == 4 ? "LowerLeft": "Center");
        wfd -> NumberOfDie(4096);
        wfd -> Coord1stDie(127,31);
        wfd -> IncreasingXDirection(((dir == 1) || (dir == 3)) ? Left : Right);
        wfd -> IncreasingYDirection(((dir == 1) || (dir == 2)) ? Bottom : Top);
        wfd -> Orientation(dir == 1 ? Top : dir == 2 ? Left : dir == 3 ? Right : Bottom);
        Expr *ee = wfd -> GetDiamterExpr();
        if (ee != NULL)
            if (use_meter)
                ee -> Change("152.4mMeter");
            else 
                ee -> Change("6Inch");
        ee = wfd -> GetDieXExpr();
        if (ee != NULL)
            if (use_meter)
                ee -> Change("1.016mMeter");
            else
                ee -> Change("40mInch");
        ee = wfd -> GetDieYExpr();
        if (ee != NULL)
            if (use_meter)
                ee -> Change("1.524mMeter");
            else
                ee -> Change("60mInch");
        ee = wfd -> GetNumXDieExpr();
        if (ee != NULL)
            ee -> Change(is_strip ? "128" : "0");
        ee = wfd -> GetNumYDieExpr();
        if (ee != NULL)
            ee -> Change(is_strip ? "32" : "0");
    }
}

/** 
 * Have the active sites bin out. Does nothing if binname is empty or bin isn't in loaded program.
 *
 * @param binname The bin to place the active sites into.
 */
static void ExecuteBin(const char *binname)
{
    if ((binname != NULL) && (*binname != '\0')) {
        Bin exeBin = Bin::Find(binname);
        if (exeBin.Valid()) {
            exeBin.Execute(ActiveSites);
        } 
    }
}

std::vector<int> rem_sites(4, 0);

/**
 * Emulate the start of test program with appropriate setup
 *
 * @param pass_num The program execution number
 * @param do_wafer True if 'running' wafers and we 
 * @param deselectAllSites True to turn off all sites (want to make sure there are no crashes)
 */
static void DoStartOfTest(int pass_num, bool do_wafer, bool deselectAllSites)
{
    int ii = 0, rsite = 0;
    for(ii = 1; ii <= 128; ++ii)
    {
        EV_CURTP -> AddSelectedSite(ev_SiteNumber(ii));
    }

    if(!deselectAllSites)
    {
        int pn8 = pass_num & 7;
        if ((pn8 > 0) && (pn8 < 7)) {
            for (ii = 0; ii < 4; ++ii) {
                rsite = 1 + (pass_num & 0x1F) + ii * 32;
                EV_CURTP -> RemoveSelectedSite(ev_SiteNumber(rsite));
                rem_sites[ii] = rsite;
            }
        }
    }
    else
    {
        for(ii = 1; ii <= 128; ++ii)
        {
            EV_CURTP -> RemoveSelectedSite(ev_SiteNumber(ii));
        }
    }

    set_active_sites(EV_CURTP -> GetSelectedSites());
    EV_CURTP -> SetRunMode(EV_TP_TEST);
    initializeTestLimitResults();
    EV_CURTP -> SetNextSerial(-1);
    EV_CURTP -> UpdateSerial();
    int nsites = 0;
    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
    for (int si = 0; si < nsites; ++si) {
        if (do_wafer && !deselectAllSites)
        {
            EV_CURTP -> SetWaferCoords(pass_num, si, sites[si]);
        }
        else
            EV_CURTP -> SetWaferCoords(-32768, -32768, sites[si]);
    }
    EVO_Flow *flow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    if (flow != NULL)
        flow -> BeforeExec();
    ev_test_event("");
    ev_tems_test_event("");
}

/**
 * Emulate the end of test program execution with some cleanup. 
 * Executes Pass_All bin, which will bin sites that haven't already failed.
 */
static void DoEndOfTest()
{
    ExecuteBin("Pass_All");
    set_active_sites(EV_CURTP -> GetLoadedSites());  // reactivate all sites for EOT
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

/**
 * Class to set the current test context (which test, block, etc)
 */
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
/**
 * Bins non-passing sites and deactivates them.
 *
 * @param result Test result
 * @param binName Bin to have non-passing sites execute
 */
void failAndDeactivateSites(const TMResultM & result, const char * binName) {
    Sites savedSites(ActiveSites);
    Sites failingSites;
    Sites newActiveSites;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        if (result[*si] == TM_PASS)
            newActiveSites += *si;
        else
            failingSites += *si;
    }
    set_active_sites(failingSites);
    ExecuteBin(binName);
    set_active_sites(newActiveSites);
}

// ***************************************************************************** 
// Emulate test program execution using user code functions

void DoEmulationRun(int pass_num, vector<UTL::EndOfTestStruct> &EOTs, bool deselectAllSites, bool do_wafer = false)
{
    TMResultM result;
    DoStartOfTest(pass_num, do_wafer, deselectAllSites);
    if(!deselectAllSites)
    {
        initGlobals();
        // Int events
        {
            utl_TestContext cxt("IntTest");
            cxt.SetBlock("IntBlock");
            result = TestInt();
            failAndDeactivateSites(result, "FailInt");
        }
        // Unsigned events
        {
            utl_TestContext cxt("UnsignedTest");
            cxt.SetBlock("UnsignedBlock");
            result = TestUnsigned();
            failAndDeactivateSites(result, "FailUnsigned");
        }
        // Float events
        {
            utl_TestContext cxt("FloatTest");
            cxt.SetBlock("FloatBlock");
            result = TestFloat();
            failAndDeactivateSites(result, "FailFloat");
        }
        // Dowgrade bin check
        {
            utl_TestContext cxt("DowngradeTest");
            cxt.SetBlock("DowngradeBlock");
            result = DowngradeBinCheck();
            failAndDeactivateSites(result, NULL); // downgrade limit struct should do the binning
        }
    }
    DoEndOfTest();
    UTL::EndOfTestStruct eot;
    UTL::RunTime.GetEndOfTestData(eot);
    EOTs.push_back(eot);

}

// need to set selected and active sites for GetBinInfo 
void resetSites() 
{
    // re-select and activate all sites for proper GetBinInfo
    int ii = 0, rsite = 0;
    for (ii = 0; ii < 4; ii++) {
        if (rem_sites[ii] > 0) {
            EV_CURTP -> AddSelectedSite(ev_SiteNumber(rem_sites[ii]));
            rem_sites[ii] = 0;
        }
    }
    set_active_sites(EV_CURTP -> GetLoadedSites());

}

/**
 * Emulate a production lot of UNITs (non-substrate)
 *
 * @param num_td Number of touch downs (test program runs)
 * @param EOTs End of test data for the runs
 * @param binInfo SW bin summary information for the lot
 * @param Passes Pass bin summary information for the lot
 * @param Fails Failing bin summary information for the lot
 * @param hwBinInfo HW bin summary information for the lot
 * @return Amount of time the execution took.
 */
double EmulateLot(int num_td, vector<UTL::EndOfTestStruct> &EOTs, UTL::BinInfoArrayStruct &binInfo, UTL::BinCountStruct &Passes, UTL::BinCountStruct &Fails, UTL::HWBinInfoArrayStruct &hwBinInfo)
{
    cout << "In EmulateLot" << endl;
    InitializeLotInfo(lotVals);
    double start_t = local_GetTime();
    ev_update_start_of_lot(true);       // Startup events
    for (int pass = 0; pass < num_td; ++pass) {
        DoEmulationRun(pass, EOTs, false);
    }
    resetSites();
    //gather bin info before reset in ev_end_of_lot_event() call
    UTL::RunTime.GetBinInfo(binInfo, Passes, Fails);
    UTL::RunTime.GetBinInfo(hwBinInfo);
    ev_end_of_lot_event();          // Summary and finish events
    return local_GetTime() - start_t;
}

/**
 * Emulate a substrate production lot (wafers or strips)
 *
 * @param EOTs End of test data for the runs
 * @param binInfo SW bin summary information for the lot
 * @param Passes Pass bin summary information for the lot
 * @param Fails Failing bin summary information for the lot
 * @param hwBinInfo HW bin summary information for the lot
 * @param is_strip True if this lot uses strips; false for wafers
 * @param num_wafer Number of wafers/strips in lot
 * @param num_td Number of touch downs per substrate (number of program executions)
 * @param dir Origin and orientation of strip/wafer
 * @param use_meter Should wafer map use meters (true) or inches (false)
 * @param waferNumPartial Sends a partial summary on wafer number given on touchdown given
 * @param tdPartial Sends a partial summary on touchdown given on wafer number given
 * @param deselectAllSites True to turn off all sites for the program executions
 * @return Amount of time the execution took.
 */
double EmulateSubstrateLot(vector<vector<UTL::EndOfTestStruct>> &EOTs, vector<UTL::BinInfoArrayStruct> &binInfo, vector<UTL::BinCountStruct> &Passes, vector<UTL::BinCountStruct> &Fails, 
                           vector<UTL::HWBinInfoArrayStruct> &hwBinInfo, bool is_strip, int num_wafer, int num_td, int dir, bool use_meter, int waferNumPartial, int tdPartial, bool deselectAllSites)
{
    InitializeLotInfo(lotVals);
    SetupWaferMap(is_strip, dir, use_meter);
    double start_t = local_GetTime();
    UTL::BinInfoArrayStruct localBinInfo;
    UTL::BinCountStruct     localPasses;
    UTL::BinCountStruct     localFails;
    UTL::HWBinInfoArrayStruct localhwBinInfo;
    ev_update_start_of_lot(true);       // Startup events
    for (int wafer = 0; wafer < num_wafer; ++wafer) {
        ev_start_of_wafer_event();
        for (int pass = 0; pass < num_td; ++pass)
        {
            DoEmulationRun(pass, EOTs[wafer], deselectAllSites, true);
            if ((waferNumPartial == wafer) && (tdPartial == pass))
            {
                bool cPart = EV_CURTP->GetClearPartial();
                bool uFin = EV_CURTP->GetUpdateFinal();
                EV_CURTP->SetClearPartial(false);
                EV_CURTP->SetUpdateFinal(false);
                ev_summary_event(EV_OUTPUT_PARTIAL, false);

                resetSites();

                UTL::RunTime.GetBinInfo(localBinInfo, localPasses, localFails);
                UTL::RunTime.GetBinInfo(localhwBinInfo);

                //push back data
                binInfo.push_back(localBinInfo);
                Passes.push_back(localPasses);
                Fails.push_back(localFails);
                hwBinInfo.push_back(localhwBinInfo);

                EV_CURTP->SetUpdateFinal(uFin);
                EV_CURTP->SetClearPartial(cPart);
            }
        }
        
        resetSites();

        UTL::RunTime.GetBinInfo(localBinInfo, localPasses, localFails);
        UTL::RunTime.GetBinInfo(localhwBinInfo);

        //push back data
        binInfo.push_back(localBinInfo);
        Passes.push_back(localPasses);
        Fails.push_back(localFails);
        hwBinInfo.push_back(localhwBinInfo);

        //EV_CURTP->SetUpdateFinal(uFin);
        ev_end_of_wafer_event();
    }
    ev_end_of_lot_event();          // Summary and finish events
    return local_GetTime() - start_t;
}


/**
 * Emulate loading a program to check the test program load events
 *
 * @param doModeChange True if we are 'doing' a mode change
 * @param isLoad True if we are loading a program; false if we are unloading
 * @param isStart True if this is the start of (un)load; false for end of (un)load
 * @return The execution time
 */
double EmulateProgramLoadEvent(bool doModeChange, bool isLoad, bool isStart)
{
    double start_t = local_GetTime();
    ev_program_load_event(doModeChange, isLoad, isStart);
    return local_GetTime() - start_t;
}
