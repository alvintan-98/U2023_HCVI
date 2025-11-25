#define BOOST_TEST_MODULE DatalogEmulateTest
#undef TC

#include "unit_test/BoostTestSut.h"
#include <boost/test/framework.hpp>
#include "STDFv4Reader.h"
#include "TSRChecker.h"
#include "uxi/ProgramEvents.h"
#include "ProgramEvents.h"

#include <boost/filesystem.hpp>
#include <boost/range/combine.hpp>
#include <tuple>
#include <cmath>
#include <iomanip>
#include <condition_variable>
#include <mutex>
#include <queue>

// Headers for handling MQTT and CBOR
// Including these before unison headers due to #define's breaking things
#include "mqtt/client.h"
#include "tao/json/to_string.hpp"
#include "tao/json/cbor.hpp"
#undef DISALLOW_COPY_AND_ASSIGN

#include "SQLiteCpp/Database.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteCpp/Transaction.h"

#include "UTL_ModelInterface.h"
#include "ShmemMutex.h"
#include "RunTimeData.hxx"
#include "WaferDescriptor.hxx"
#include "UTL_UTest.h"
#include "Unison.h"
#include "DatalogMethod.h"
#include "UtlDatalogMethod.h"
#include "UtlDatalogData.h"
#include "UTL_LimitTable.h"
#include "UTL_BaseMid.h"
#include "unit_test/LtxUtso.h"
#include "UTL_UTest.h"
#include "UNO_TestGroup.hxx"
#include "etic/EVe_Sites.hxx"
#include "UTLDriverManager.h"
#include "UTL_GenBurstExec.h"
#include "UTLBurstSupport.h"
#include "UTL_ModelSupport.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "mtplib/evx_arch_name.hxx"
#include "STDFV4_record_types.hxx"

// FailRatios data structure is defined in the following file
#include "FailRatios.inc"

#include "gen_ritdb_rules/RITdbRules.cpp"   // 'C' struct file generated from RITdb spec file (gen_ritdb_rules directory)

namespace utf = boost::unit_test;
namespace tt = boost::test_tools;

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
extern void set_unit_test_TestCellIdentity_path(const char *path);   // unit test backdoor for controlling TestCellIdentity.xml
    
namespace LTXC { namespace Datalog { namespace UnitTest {
    void SetLocked(int dlog_slot, bool locked);
    bool GetLocked(int dlog_slot);
    size_t GetNumSlots();
}}}


// Types we don't have output stream operators for:
BOOST_TEST_DONT_PRINT_LOG_VALUE( UTL::DatalogLimitPair );

// ***************************************************************************** 
// Primitives

static const std::string ARCH_NAME = getenv("ARCH_NAME") ? : "x86_64_linux_unknown";
static const std::string UT_DIR = "/vobs/objects/datalog/unit_test/emulate/";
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

void setTestCellIdentityPath(const std::string &filename = "")
{
    if (filename.size() > 0) 
        set_unit_test_TestCellIdentity_path((UT_ARCH_DIR + filename).c_str());
    else
        set_unit_test_TestCellIdentity_path("");
}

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

namespace
{
    struct Timer
    {
        Timer(int numWafer, int numLoop)
            : startC(clock())
            , startT(local_GetTime())
            , numWafer(numWafer)
            , numLoop(numLoop)
        {

        }
        ~Timer()
        {
            clock_t endC = clock();
            double endT = local_GetTime();
            double runTime = endT - startT;
            double elapsed = (double)(endC - startC) / CLOCKS_PER_SEC;

            auto testName = boost::unit_test::framework::current_test_case().p_name;
            std::cout << "End of Test " << std::left << std::setw(25) << testName << " - Took " << local_feng(runTime) << "s to run ";
            if (numWafer)
                std::cout << numWafer << " wafers each with ";
            std::cout << numLoop << " passes." << std::endl;
            std::cout << std::right << std::setw(45) << "clock time: " << local_feng(elapsed) << std::endl << std::endl;
        }
        clock_t startC;
        double startT;
        int numWafer, numLoop;
    };
}

// ***************************************************************************** 
// FailRatios usage

inline double GetSiteValue(double start, double step, int nfailsites, int var, SITE site)   // change this to inline
{
    double val = start + (FailRatios[nfailsites][var][site - 1] * step);
    return val;
}

template<class PR>
void SetSiteArrValues(PR start, PR step, int nfailsites, int var, SITE site, PR *arr, int npins)
{
    PR endval = (PR)GetSiteValue(start, step, nfailsites, var, site);
    PR step2 = (endval - start) / 128;
    for (int pi = 0; pi < npins; pi++)
        arr[pi] = start + (PR)(FailRatios[0][var][pi] * step2);
}

// ***************************************************************************** 

static std::map<std::string, int> NumRowsPerFile 
{
    { "slot4_MIXED_Wafer_Mix_tsr_2_7_tttfff.ritdb", 354903 },
    { "slot6_MIXED_Wafer_Mix_tsr_2_7_tttttf.ritdb", 356026 },
    { "slot4_MIXED_Lot_Mix_tsr_1_1_fttfff.ritdb", 330096 },
    { "slot6_MIXED_Lot_Mix_tsr_1_1_ftttff.ritdb", 330096 },
    { "slot4_RITDB_Wafer_Imm_tsr_3_100_tttttf.ritdb", 370973 },
    { "slot4_RITDB_WaferLot_Imm_tsr_1_1_tftfff.ritdb", 354516 },
    { "slot2_FailO_Lot_Mix_tsr_2_7_tttfff.ritdb", 115845 },
    { "slot3_Inherit_WaferLot_Mix_tsr_1_1_tttfff.ritdb", 107334 },
    { "slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb", 116968 }
};

// enum bool3 { False, True, None };
// typedef std::map<std::string, std::string> string_lu;
// typedef std::set<std::string> string_set;
//                    type,        usage,     usecases,   val_closed, val_choice, val2_closed, val2_choice, min_val, max_val, eid_type,    indexid
// typedef std::tuple<std::string, string_lu, string_set, bool3,      string_set, bool3,       string_set,  int,     int,     std::string, std::string> rule_base_type;

static bool test_rit_value(const std::string &type, const std::string &value)
{
    if (type == "INTEGER") {
        for (int ii = 0; ii < value.size(); ++ii)
            if ((value[ii] < '0') || (value[ii] > '9'))
                return false;
    }
    else if (type == "FLOAT") {
        for (int ii = 0; ii < value.size(); ++ii)
            if ((value[ii] != '.') && ((value[ii] < '0') || (value[ii] > '9')))
                return false;
    }
    return true;
}

static bool test_rit_int_value(const std::string &value, int min_val, int max_val)
{
    if (value.size() > 0) {
        if (test_rit_value("INTEGER", value)) {
            char *temp;
            int ival = strtol(value.c_str(), &temp, 10);
            if ((ival >= min_val) && ((max_val < 0) || (ival <= max_val)))
                return true;
        }
        else if (test_rit_value("FLOAT", value)) {
            char *temp;
            double fval = strtod(value.c_str(), &temp);
            if ((fval >= min_val) && ((max_val < 0) || (fval <= max_val)))
                return true;
        }
    }
    return false;
}

static int64_t get_rit_int64_value(const std::string &value)
{
    if (value.size() > 0) {
        char *temp;
        return strtoll(value.c_str(), &temp, 10);
    }
    return 0;
}


namespace
{
    namespace cbor = tao::json::cbor;
    namespace json = tao::json;

    bool IsNull(SQLite::Column const & col)
    {
        return col.isNull();
    }

    std::string GetValueAsString(SQLite::Column const & col)
    {
        return col.getString();
    }

    bool IsNull(json::value const & value)
    {
        return value.is_null();
    }

    std::string GetValueAsString(json::value const & value)
    {
        std::string ret;
        if (value.is_null())
            return ret;

        if (value.is_string())
            ret = value.get_string();
        else
            ret = json::to_string(value);

        return ret;
    }

    struct RITdbRuleChecker
    {
        RITdbRuleChecker(const std::string &usecase) : usecase{usecase} {
            ErrorKeywords.insert("UNIT_TEST_CUSTOM1");                  // These two exceptions are used for testing the UserCustomRITdb Inherit datalog method below.
            ErrorKeywords.insert("UNIT_TEST_CUSTOM2");
        }

        typedef std::tuple<std::string, std::set<std::string> > eid_info_type;
        std::string usecase;
        std::map<int64_t, eid_info_type> eid_info;                  // indexed by eid, contains information about entity type
        std::map<std::string, std::set<int64_t> > entity_info;      // indexed by entity type, contains eids of type
        std::set<std::string> ErrorKeywords;                        // Show only a single instance of an invalid keyword
        int num_rows = 0;

        template<class T1, class T2>
        void push(int64_t eid, int64_t index, std::string const & name, T1 const & optValue, T2 const & optValue2)
        {
            ++num_rows;

            BOOST_CHECK(!IsNull(optValue) || !IsNull(optValue2));
            
            std::string value = GetValueAsString(optValue);
            std::string value2 = GetValueAsString(optValue2);

            auto it1type = RITdbKeywords.find(name);
            if (it1type != RITdbKeywords.end()) {
                if (name == "ENTITY_TYPE") {
                    auto itval = RITdbEntities.find(value);
                    if (itval == RITdbEntities.end()) {
                        BOOST_CHECK(itval != RITdbEntities.end());
                        std::cout << "Error! ENITY_TYPE \"" << value << "\" for EID " << eid << " not found in specification." << std::endl;
                    }
                    auto it1 = entity_info.find(value);
                    if (it1 == entity_info.end())
                        entity_info[value].insert(eid);
                    else {
                        auto it2 = it1 -> second.find(eid);
                        if (it2 != it1 -> second.end()) {
                            BOOST_CHECK(it2 == it1 -> second.end());       // redundant declaration
                            std::cout << "Error! ENTITY_TYPE \"" << value << "\" for EID " << eid << " redundantly declared." << std::endl;
                        }
                        it1 -> second.insert(eid);
                    }
                    auto it3 = eid_info.find(eid);
                    BOOST_CHECK(it3 == eid_info.end());
                    eid_info_type info(value, std::set<std::string>());
                    std::get<1>(info).insert("ENTITY_TYPE");
                    eid_info[eid] = info;
                }
                else {    // Must be attribute
                    auto it1 = eid_info.find(eid);
                    if (it1 != eid_info.end()) {
                        std::string entity_type = std::get<0>(it1 -> second);
                        auto itrule1 = RITdbEntities.find(entity_type);
                        if (itrule1 != RITdbEntities.end()) {               // if this fails RITdbKeywords has an issue
                            std::get<1>(it1 -> second).insert(name);
                            auto itrule2 = itrule1 -> second.find(name);
                            if (itrule2 == itrule1 -> second.end()) {
                                BOOST_CHECK(itrule2 != itrule1 -> second.end());
                                std::cout << "Error! Attribute \"" << name << "\" not found in specification for Entity \"" << entity_type << "\"." << std::endl;
                            }
                            else {
                                const std::string &type = std::get<0>(itrule2 -> second);
                                const string_lu &usage = std::get<1>(itrule2 -> second);
                                const string_set &usecases = std::get<2>(itrule2 -> second);
                                bool3 val_closed = std::get<3>(itrule2 -> second);
                                const string_set &val_choice = std::get<4>(itrule2 -> second);
                                bool3 val2_closed = std::get<5>(itrule2 -> second);
                                const string_set &val2_choice = std::get<6>(itrule2 -> second);
                                int min_val = std::get<7>(itrule2 -> second);
                                int max_val = std::get<8>(itrule2 -> second);
                                const std::string eid_type = std::get<9>(itrule2 -> second);
                                const std::string indexid = std::get<10>(itrule2 -> second);
                                // Test usecase rules
                                bool valid_usecase = (usecases.find(usecase) != usecases.end()) || (usage.find(usecase) != usage.end());
                                if (valid_usecase == false) {
                                    BOOST_TEST(valid_usecase != false);
                                    std::cout << "Error! Specified usecase (" << usecase << ") for " << name << " of " << entity_type << " not found in usecase or usage rules." << std::endl;
                                }

                                // Test value
                                if (value.size() > 0) {
                                    bool valid = test_rit_value(type, value);
                                    if (valid == false) {
                                        BOOST_CHECK(valid);
                                        std::cout << "Error! Value " << value << " not valid for type (" << type << ") for " << name << " of " << entity_type << "." << std::endl;
                                    }
                                    if (val_closed != None) {
                                        if (min_val >= 0) {
                                            BOOST_TEST(test_rit_int_value(value, min_val, max_val));
                                        }
                                       else if ((val_closed == True) && (val_choice.find(value) == val_choice.end())) {
                                            BOOST_CHECK(val_choice.find(value) != val_choice.end());
                                            std::cout << "Error! Closed value " << value << " not found in choices for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                    if ((eid_type.size() > 0) and (eid_type != "None")) {
                                        int64_t ref_eid = get_rit_int64_value(value);
                                        auto itreid = eid_info.find(ref_eid);
                                        if (itreid != eid_info.end()) {
                                            if (eid_type != "ANY") {
                                                if (eid_type != std::get<0>(itreid -> second)) {
                                                    BOOST_TEST(eid_type == std::get<0>(itreid -> second));
                                                    std::cout << "Error! EID value " << ref_eid << " S/B " << eid_type << ", is " << std::get<0>(itreid -> second) << " for " << name << " of " << entity_type << "." << std::endl;
                                                }
                                            }
                                        }
                                        else {
                                            BOOST_CHECK(false);
                                            std::cout << "Error! EID value " << ref_eid << " not found for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                }
                                // Test value2
                                if (value2.size() > 0) {
                                    if (val2_closed != None) {
                                       if (val2_choice.find(value2) == val2_choice.end()) {
                                            BOOST_CHECK(val2_choice.find(value2) != val2_choice.end());
                                            std::cout << "Error! Closed value2 " << value2 << " not found in choices for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                }
                                // Test index
                                if (indexid.size() > 0) {
                                    if (indexid == "0") {              // Zero index rule
                                        if (index != 0) {
                                            BOOST_TEST(index == 0);
                                            std::cout << "Error! Zero index = " << index << " for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                    else if (indexid == "Array0") {    // >= 0
                                        if (index < 0) {
                                            BOOST_TEST(index >= 0);
                                            std::cout << "Error! Zero or Array index = " << index << " for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                    else if (indexid == "Array1") {    // > 0
                                        if (index < 1) {
                                            BOOST_TEST(index > 0);
                                            std::cout << "Error! Array index = " << index << " for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                    else if ((indexid != "None") && (RITdbEntities.find(indexid) != RITdbEntities.end())) {      // EID of type
                                        auto itreid = eid_info.find(index);
                                        if (itreid != eid_info.end()) {
                                            if (indexid != std::get<0>(itreid -> second)) {
                                                BOOST_TEST(indexid == std::get<0>(itreid -> second));
                                                std::cout << "Error! Index as EID " << index << " S/B " << indexid << ", is " << std::get<0>(itreid -> second) << " for " << name << " of " << entity_type << "." << std::endl;
                                            }
                                        }
                                        else {
                                            BOOST_CHECK(false);
                                            std::cout << "Error! EID index " << index << " not found for " << name << " of " << entity_type << "." << std::endl;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                       BOOST_CHECK(it1 != eid_info.end());
                       std::cout << "Error! Attribute " << name << " found on EID " << eid << " but EID not defined previously. Row = " << num_rows << std::endl;
                    }
                }
            }
            else if (ErrorKeywords.find(name) == ErrorKeywords.end()) {
                BOOST_CHECK(it1type != RITdbKeywords.end());       // Check that the name is valid
                std::cout << "Error! Found unsupported RITdb name: " << name << " at row " << num_rows << ", EID " << eid << std::endl;
                ErrorKeywords.insert(name);
            }
        }

        void verifyData(std::string const & rowCountKey)
        {
            // Go back and check that all required records were generated
            // Check for Required Entity records
            for (auto it1 = RITdbEntities.begin(); it1 != RITdbEntities.end(); ++it1) {
                auto it2 = it1 -> second.find(it1 -> first);
                if (it2 != it1 -> second.end()) {
                    string_lu usage = std::get<1>(it2 -> second);
                    auto it3 = usage.find(usecase);
                    if ((it3 != usage.end()) && (it3 -> second == "required")) {
                        auto itent = entity_info.find(it1 -> first);
                        if (itent != entity_info.end()) {
                            if (itent -> second.size() == 0) {
                                BOOST_TEST(itent->second.size() > 0);
                                std::cout << "Error! Entity " << it1 -> first << " is Required but no records were found in the file." << std::endl;
                            }
                        }
                        else {
                            BOOST_CHECK(itent != entity_info.end());
                            std::cout << "Error! Entity " << it1 -> first << " is Required but no records were found in the file." << std::endl;
                        }
                    }
                }
            }
            // Check for Required attributes
            for (auto it4 = eid_info.begin(); it4 != eid_info.end(); ++it4) {
                int64_t eid = it4 -> first;
                const std::string &eid_type = std::get<0>(it4 -> second);
                const std::set<std::string> &attrs_found = std::get<1>(it4 -> second);
                auto it5 = RITdbEntities.find(eid_type);
                if (it5 != RITdbEntities.end()) {
                    for (auto it6 = it5 -> second.begin(); it6 != it5 -> second.end(); ++it6) {
                        if (it6 -> first != eid_type) {     // entries with the same name as entity are not attributes
                            const string_lu &usage = std::get<1>(it6 -> second);
                            auto it7 = usage.find(usecase);
                            if ((it7 != usage.end()) && (it7 -> second == "required")) {
                                auto it8 = attrs_found.find(it6 -> first);
                                if (it8 == attrs_found.end()) {
                                    BOOST_CHECK(it8 != attrs_found.end());
                                    std::cout << "Error! Attribute " << it6 -> first << " of entity type " << eid_type << " but this attribute was not defined for EID " << eid << "." << std::endl;
                                }
                            }
                        }
                    }
                }
            }
            // Check number of rows in file have not changed
            auto itnrows = NumRowsPerFile.find(rowCountKey);
            BOOST_REQUIRE(itnrows != NumRowsPerFile.end());
            
            BOOST_TEST(num_rows == itnrows->second);
            if (itnrows -> second != num_rows)
                std::cout << rowCountKey << ": Error! num_rows = " << num_rows << ", expected " << itnrows -> second << endl;
        }
    };
}


static void TestRITdbRules(const std::string &file_name, const std::string &usecase)
{
    RITdbRuleChecker checker { usecase };

    std::string ritdb_file = file_name + ".ritdb";

    std::string dlog_file = DLOG_FILES_DIR + ritdb_file;
    SQLite::Database db {dlog_file};
    SQLite::Statement stmt {db, "select * from ritdb1 order by sequence"};
    while(stmt.executeStep()) {
        int64_t eid = stmt.getColumn(1).getInt64();
        int64_t index = stmt.getColumn(2).getInt64();
        std::string name = stmt.getColumn(3).getString();

        checker.push(eid, index, name, stmt.getColumn(4), stmt.getColumn(5));
    }
    checker.verifyData(ritdb_file);
}

// ***************************************************************************** 
// Utilities

//                 slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnly
typedef std::tuple<int, std::string, std::string, bool, bool, bool, bool, bool, bool, bool, bool> slot_attr_type;

static bool EnableDlogSlot(int slot, bool is_fail_only, const std::string & cfilename, bool reset = true)
{
    std::string filename = DLOG_FILES_DIR + cfilename;

    if ((slot >= 0) && (slot < EV_MID_DATALOG_METHOD)) {
        if (reset) {
            for (int ii = 0; ii < EV_MID_DATALOG_METHOD; ++ii)
                EV_CURTP -> SetDLogFilterExpr(ii, "Dlog:FilterOff");
        }
        EV_CURTP -> SetDLogFilterExpr(slot, is_fail_only ? "Dlog:FailOnly" : "Dlog:FilterOn");
        EV_CURTP -> SetFileDestination(slot, (cfilename.size() > 0 ? filename.c_str() : ""));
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
    };
    for (auto it1 = lot_info_vals.begin(); it1 != lot_info_vals.end(); ++it1) {
        StringS val = TestProg.GetLotInfo(std::get<0>(*it1).c_str());
        if (std::get<2>(*it1) || (val.Length() == 0))
            TestProg.SetLotInfo(std::get<0>(*it1).c_str(), std::get<1>(*it1).c_str());
    }
    extern int utl_unit_test_stuff_all_lot_fields(std::map<std::string, std::string> &info); // defined in /vobs/objects/object_access/test_program/TestProgram.cpp
    std::map<std::string, std::string> info;
    int num_lot_info = utl_unit_test_stuff_all_lot_fields(info);
    int counter = 33;
    std::set<std::string> exceptions = { "TesterType", "CommandMode", "TestMode" }; // Each of these have alternative paths in UnisonDatalog.cpp that we want to test
    for (auto it2 = info.begin(); it2 != info.end(); ++it2) {    // find all blank LotInfo fields and put something in them
        if ((it2 -> second.size() == 0) && (it2 -> first.size() > 0) && (exceptions.find(it2 -> first) == exceptions.end())) {
            StringS next_val = std::to_string(counter++).c_str();
            TestProg.SetLotInfo(it2 -> first.c_str(), next_val);
        }
    }
    UTL_DRIVER_MANAGER *drman = UTL_DRIVER_MANAGER::GetDriverManager();
    if (drman != NULL)
        GX1_HWType = drman -> GetHardwareType("GX1");
}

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

static std::string ReadLotVar(const char *name)
{
    std::string ret;
    if (name != NULL) {
        StringS lot_var = TestProg.GetLotInfo(name);
        if (lot_var.Length() > 0)
            ret += (const char *)lot_var;
    }
    return ret;
}

static std::string SetAttributes(int slot, bool append_pin_name, bool unit_auto_scale, bool per_site_summary, bool enable_verbose, bool enable_scan, bool summary_only)
{
    SetAttribute(slot, "AppendPinName", append_pin_name);
    SetAttribute(slot, "UnitAutoscaling", unit_auto_scale);
    SetAttribute(slot, "PerSiteSummary", per_site_summary);
    SetAttribute(slot, "EnableVerbose", enable_verbose);
    SetAttribute(slot, "EnableScan2007", enable_scan);
    SetAttribute(slot, "ASCIISummaryOnly", summary_only);
    SetAttribute(slot, "ASCIIDatalogInColumns", false);
    SetAttribute(slot, "EnableDebugText", false);
    SetAttribute(slot, "EnhancedFunctionalChars", false);
    SetAttribute(slot, "ASCIIOptimizeForUnscaledValues", false);
    std::string ret("_");
    ret += (append_pin_name ? "t" : "f");
    ret += (unit_auto_scale ? "t" : "f");
    ret += (per_site_summary ? "t" : "f");
    ret += (enable_verbose ? "t" : "f");
    ret += (enable_scan ? "t" : "f");
    ret += (summary_only ? "t" : "f");
    return ret;
}

static std::string GetFileExtension(const std::string format)
{
     if (format == "STDFV4")
         return ".stdf";
     else if (format == "File")
         return ".ritdb";
     else if (format == "ASCII")
         return ".txt";
     return "";     // Stream. Don't know what to do here.
}

static void ClearDlogSetupRecs(evm_MethodPtrRecArray &recs)
{
    int len = recs.LargestDefined() + 1;
    for (int ii = 0; ii < len; ii++) {
        evm_MethodPtrRec *rec = recs[ii].dref();
        if (rec != NULL)
            rec -> ClearUtlDatalogMethodPtr();
    }
}

static void ClearDlogSetup()
{
    ClearDlogSetupRecs(EV_CURTP -> GetUTLDlogImmediateRecs());
    ClearDlogSetupRecs(EV_CURTP -> GetUTLDlogBufferedRecs());
    extern void ev_remove_datalog(int);
    for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ++ii) {
        ev_remove_datalog(ii);
        EV_CURTP -> GetUTLDlogImmediate()[ii].Zap();
        EV_CURTP -> GetUTLDlogBuffered()[ii].Zap();
    }
}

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

static int PartCounter = 0;

static std::vector<std::pair<std::string, std::string> > SetupDlog(const std::vector<slot_attr_type> &slots, const char *lotid, const char *sublotid, const char *phid, bool enable_tsr, int num_func_fails, int num_scan_fails, const char *waferid = nullptr, bool isStream = false) 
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
        if (isStream)
            EnableDlogSlot(slot, std::get<10>(slots[ii]), "", ii == 0 ? true : false);
        else
            EnableDlogSlot(slot, std::get<10>(slots[ii]), ret1.str() + file_ext, ii == 0 ? true : false);
    }
    PartCounter = 29;
    return filenames;
}

static void SetupWaferMap(bool is_strip, int dir)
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
            ee -> Change("6Inch");
        ee = wfd -> GetDieXExpr();
        if (ee != NULL)
            ee -> Change("40mInch");
        ee = wfd -> GetDieYExpr();
        if (ee != NULL)
            ee -> Change("60mInch");
        ee = wfd -> GetNumXDieExpr();
        if (ee != NULL)
            ee -> Change(is_strip ? "128" : "0");
        ee = wfd -> GetNumYDieExpr();
        if (ee != NULL)
            ee -> Change(is_strip ? "32" : "0");
    }
}

static void ExecuteBin(const char *binname)
{
    if ((binname != NULL) && (*binname != '\0')) {
        BaseSymbol *BinObj = TR_FindSymbol(binname, EV_BIN);
        if (BinObj != NULL)
            BinObj -> Execute();
    }
}

static void DoStartOfTest(int pass_num, bool do_wafer)
{
    static std::vector<int> rem_sites(4, 0);
    int ii = 0, rsite = 0;
    for (ii = 0; ii < 4; ii++) {
        if (rem_sites[ii] > 0) {
            EV_CURTP -> AddSelectedSite(ev_SiteNumber(rem_sites[ii]));
            rem_sites[ii] = 0;
        }
    }
    int pn8 = pass_num & 7;
    if ((pn8 > 0) && (pn8 < 7)) {
        for (ii = 0; ii < 4; ii++) {
            rsite = 1 + (pass_num & 0x1F);
            EV_CURTP -> RemoveSelectedSite(ev_SiteNumber(rsite));
            rem_sites[0] = rsite;
            rsite += 32;
        }
    }
    set_active_sites(EV_CURTP -> GetSelectedSites());
    EV_CURTP -> SetRunMode(EV_TP_TEST);
    initializeTestLimitResults();
    EV_CURTP -> SetNextSerial(-1);
    EV_CURTP -> UpdateSerial();
    int nsites = 0;
    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
    for (int si = 0; si < nsites; si++) {
        if (do_wafer)
            EV_CURTP -> SetWaferCoords(pass_num, si, sites[si]);
        else
            EV_CURTP -> SetWaferCoords(-32768, -32768, sites[si]);
    }
    EVO_Flow *flow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    if (flow != NULL)
        flow -> BeforeExec();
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

static void DoASCIIGoldCompare(const std::string & filename)
{
    namespace fs = boost::filesystem;
    fs::path dlogFile = fs::path(DLOG_FILES_DIR) / (filename + ".txt");
    fs::path goldFile = fs::path(UT_DIR) / "goldfiles" / (filename + ".txt");

    std::ifstream dlog(dlogFile.string());
    std::ifstream gold(goldFile.string());
    std::string dstr, gstr;
    int ln = 1;
    while(std::getline(dlog, dstr) && std::getline(gold, gstr)) {
        if ((dstr != gstr) && (dstr.find("TIME") < 0)) {
            std::cout << "    Error line " << ln << ": \"" << dstr << "\" S/B \"" << gstr << "\"" << std::endl;
            BOOST_TEST(dstr == gstr);
        }
        ln += 1;
    }
    bool no_align_issue = true;
    if (std::getline(dlog, dstr)) {
        std::cout << "    Error - " << filename << " dlog had more lines than gold file!" << std::endl;
        BOOST_TEST(false);
        no_align_issue = false;
    }
    if (std::getline(gold, gstr)) {
        std::cout << "    Error - " << filename << " dlog had less lines than gold file!" << std::endl;
        BOOST_TEST(false);
        no_align_issue = false;
    }
    if ((ln <= 1) && no_align_issue) {
        std::cout << "    Error - " << filename << " is empty!" << std::endl;
        BOOST_TEST(ln > 1);
    }
}

static void DoSTDFGoldCompare(const std::string & filename, bool in_fail_only = false)
{
    namespace fs = boost::filesystem;
    namespace stdf = LTXC::STDFv4;

    fs::path stdfFile = fs::path(DLOG_FILES_DIR) / (filename + ".stdf");
    fs::path goldStdfFile = fs::path(UT_DIR) / "goldfiles" / (filename + ".stdf");

    BOOST_TEST_INFO("STDF file: " << stdfFile);
    BOOST_TEST_INFO("GOLD file: " << goldStdfFile);

    stdf::Reader reader { stdfFile.string() };
    stdf::Reader goldReader { goldStdfFile.string() };

    int errLim(LTXC::Cosmos::EnvAccess::getInt("ExecEmulateDiffErr", 1));
    int errCnt(0);
    
    // This data is used for verifying the TSRs later:
    TSRChecker::TSRData regenedTSRData;

    while(!reader.eof() && !goldReader.eof())
    {
        auto recPtr = reader.NextRecord();
        auto & record = *recPtr;
        auto goldRecPtr = goldReader.NextRecord();
        auto & goldRecord = *goldRecPtr;
        
        typedef stdf::Record::TYPES TYPES;

        // Certain records have values that change, like times, so we clear them here to ignore them.
        switch (record.Type())
        {
            case TYPES::MIR:
            {
                auto & rec = record.Get<stdf::MIR_struct>();
                auto & gold = goldRecord.Get<stdf::MIR_struct>();

                rec.SETUP_T = gold.SETUP_T = 0;
                rec.START_T = gold.START_T = 0;
                break;
            }
            case TYPES::MRR:
            {
                auto & rec = record.Get<stdf::MRR_struct>();
                auto & gold = goldRecord.Get<stdf::MRR_struct>();

                rec.FINISH_T = gold.FINISH_T = 0;
                break;
            }
            case TYPES::WIR:
            {
                auto & rec = record.Get<stdf::WIR_struct>();
                auto & gold = goldRecord.Get<stdf::WIR_struct>();

                rec.START_T = gold.START_T = 0;
                break;
            }
            case TYPES::WRR:
            {
                auto & rec = record.Get<stdf::WRR_struct>();
                auto & gold = goldRecord.Get<stdf::WRR_struct>();

                rec.FINISH_T = gold.FINISH_T = 0;
                break;
            }
            // For regenerating TSRs, we process PTRs and MPRs
            case TYPES::PTR:
                regenedTSRData.process(record.Get<stdf::PTR_struct>());
                break;
            case TYPES::MPR:
                regenedTSRData.process(record.Get<stdf::MPR_struct>());
                break;
            // Store the original TSRs, but only for MPR and PTR:
            case TYPES::TSR:
            {
                auto ptr = std::dynamic_pointer_cast<stdf::TSR_struct>(recPtr);
                // Only going to look at PTR and MPR related TSRs, not FTRs or STRs.
                switch (ptr->TEST_TYP)
                {
                    case 'M':
                    case 'P':
                        regenedTSRData.insertOrig(ptr);
                        break;
                    default: break;
                }
                break;
            }
            default: break;
        }

        // LTXC::STDFv4 records have a Diff method that will print out what fields are different in a record (if any are):
        if (!record.Diff(goldRecord, std::cerr))
        {
            if (!errCnt) {
                std::cerr << "STDF file: " << stdfFile << "\n";
                std::cerr << "GOLD file: " << goldStdfFile << "\n";
            }
            BOOST_CHECK(false);
            if (++errCnt >= errLim) return;
        }
    }
    BOOST_CHECK_EQUAL(reader.eof(), goldReader.eof());


    if (in_fail_only) {
        // The code below is used to ensure our TSRs for PTRs and MPRs match the actual PTR and MPRs in the file
        regenedTSRData.finish();
        // Compare imports the UT context and does CHECK's itself
        regenedTSRData.compare();
    }
}

// ***************************************************************************** 
extern void UTL_ResetMinorId();
namespace
{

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
                    ev_RunTime.RegisterFlowNode(node);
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
        ev_RunTime.Zap();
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
}

// ***************************************************************************** 
// Parametric Test values


template<class SVT, class PR>
static bool TestParametric(const PinML &pins, int minor_id, PR min, PR max, int nfailsites, int var, const char *bin, const char *units = "", const char *limit_name = NULL, bool limit_sequence = false)
{
    SVT tvalue;
    PR step = (max - min) / 128;
    PR start = min + (step / 2);
    int nsites = 0;
    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
    for (int si = 0; si < nsites; si++)
        tvalue[sites[si]] = (PR)GetSiteValue(start, step, nfailsites, var, sites[si]);
    if (limit_name != NULL) {
        LimitTable LT = TestProg.GetActiveLimitTable();
        if (LT.Valid()) {
            LimitStruct LS = LT.FindLimit(limit_name);
            if (LS.Valid()) {
                if (limit_sequence) {
                   if (DLOG.ArrayLS(tvalue, LS) == TM_PASS)
                       return true;
                }
                else {
                   if (DLOG.ValueLS(tvalue, LS) == TM_PASS)
                       return true;
                }
            }
        }
    }
    else if (DLOG.Value(pins, tvalue, min, max, units, UTL_VOID, bin, UTL_VOID, minor_id) == TM_PASS)
        return true;
    return false;
}

template<class SVT>
static bool TestParametricNoLims(const PinML &pins, SVT val, int minor_id, const char *units = "", const char *limit_name = NULL)
{
    if (limit_name != NULL) {
        LimitTable LT = TestProg.GetActiveLimitTable();
        if (LT.Valid()) {
            LimitStruct LS = LT.FindLimit(limit_name);
            if (LS.Valid()) {
               if (DLOG.ValueLS(val, LS) == TM_PASS)
                   return true;
            }
        }
    }
    else if (DLOG.Value(pins, val, UTL_VOID, UTL_VOID, units, UTL_VOID, UTL_VOID, UTL_VOID, minor_id) == TM_PASS)
        return true;
    return false;
}

template<class SVT, class PR>
static bool TestParametricArr(const PinML &pins, int minor_id, PR min, PR max, int nfailsites, int var, const char *bin, const char *units = "", const char *limit_name = NULL, bool limit_sequence = false)
{
    int npins = pins.GetNumPins();
    SVT tvalue(npins);
    SVT lolim(npins, min);
    SVT hilim(npins, max);
    PR step = (max - min) / 128;
    PR start = min + (step / 2);
    int nsites = 0;
    PR *astart = NULL, *aend = NULL;
    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
    for (int si = 0; si < nsites; si++) {
        tvalue[sites[si]].GetPointers(astart, aend);
        SetSiteArrValues(start, step, nfailsites, var, sites[si], astart, npins);
    }
    if (limit_name != NULL) {
        LimitTable LT = TestProg.GetActiveLimitTable();
        if (LT.Valid()) {
            LimitStruct LS = LT.FindLimit(limit_name);
            if (LS.Valid()) {
                if (limit_sequence) {
                   if (DLOG.ArrayLS(tvalue, LS) == TM_PASS)
                       return true;
                }
                else {
                   if (DLOG.ValueLS(tvalue, LS) == TM_PASS)
                       return true;
                }
            }
        }
    }
    else if (DLOG.Value(pins, tvalue, lolim, hilim, units, UTL_VOID, bin, UTL_VOID, minor_id) == TM_PASS)
        return true;
    return false;
}

template<class SVT, class PR>
static SVT GetArrValues(int num, PR min, PR max, int var)
{
    SVT tvalue(num);
    PR step = (max - min) / 128;
    PR start = min + (step / 2);
    PR *astart = NULL, *aend = NULL;
    tvalue.GetPointers(astart, aend);
    SetSiteArrValues(start, step, 0, var, SITE_1, astart, num);
    return tvalue;
}

// ***************************************************************************** 
// Functional test

static void TestFunctional(const char *patname, const char *burst_str, int minor_id, const char *fail_bin, int fail_offset, int fsite_offset, int jump_sites, const char *limit_name = NULL)
{
    static std::vector<int> fpins { 4, 5, 6, 7, 16, 17, 18, 19 };    // These come from P04 - P07 and P16 - P19 unless someone changes Adapterboard order
    int num_fail_vecs = EV_CURTP -> GetDlgFuncFails();
    UTL::Pattern pat(patname);
    if (pat.Valid()) {
        TMResultM res(TM_PASS);
        int nvecs = pat.GetNumberOfVectors();
        if (num_fail_vecs > nvecs)
            num_fail_vecs = nvecs;
        int fstep = ((nvecs - fail_offset) + (num_fail_vecs - 1)) / num_fail_vecs;
        UTLBurstExecSupport::ActivateBurst(burst_str != NULL ? burst_str : patname, "emulator", 20, true);
        UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
        UTLDigitalDlogSliceCache *dlcache = dlman -> GetDriverCache(GX1_HWType, UTLDigitalSlice(0, 1));
        if (dlcache != NULL) {
            dlcache -> Initialize();
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            int next_fail = fsite_offset;
            for (int si = 0; si < nsites; si++) {
                if (si == next_fail) {
                    for (int ii = 0; ii < num_fail_vecs; ii++) {
                        UTLDigitalDlogSiteCache *srec = dlcache -> GetSiteRecord(sites[si], ii);
                        if (srec != NULL) {
                            int vec = fail_offset + (ii * fstep);
                            srec -> SetPatternInfo(false, vec + 1, pat, vec, 1);
                            srec -> SetScanInfo(-1, -1);
                            int nfpins = ((ii + si) & 1) + 1;
                            int poff = ((ii + si) & 3) * 2;
                            for (int fp = 0; fp < nfpins; fp++)
                                srec -> SetPinFail(fpins[poff + fp], 'F');
                        }
                    }
                    res[sites[si]] = TM_FAIL;
                    next_fail += jump_sites;
                }
                else {
                    UTLDigitalDlogSiteCache *srec = dlcache -> GetSiteRecord(sites[si], 0);
                    srec -> SetPatternInfo(true, 0, UTL::Pattern(), 0, 1);
                }
            }
        }
        if (limit_name != NULL) {
            LimitTable LT = TestProg.GetActiveLimitTable();
            if (LT.Valid()) {
                LimitStruct LS = LT.FindLimit(limit_name);
                if (LS.Valid())
                    DLOG.FunctionalLS(res, LS);
            }
        }
        else
            DLOG.Functional(pat.GetPatternPins(), res, "DigPat1 Exec", fail_bin, UTL_VOID, minor_id);
    }
}

static void TestScan(const char *patname, const char *burst_str, int minor_id, const char *fail_bin, int fail_offset, int fsite_offset, int jump_sites)
{
    bool scan_mode = UTLTestProgSupport::GetScanDlogEnable();
    int num_scan_fails = EV_CURTP -> GetDlgScanFails();
    int num_bit_fails = num_scan_fails + 2;     // two extra to run over
    int num_fail_vecs = EV_CURTP -> GetDlgFuncFails();
    UTL::Pattern pat(patname);
    if (pat.Valid() && (pat.GetPatternType() == UTL::PATTERN_SCAN)) {
        TMResultM res(TM_PASS);
        int P04pgid = EV_Pgid::NameToPin("P04");
        int P16pgid = EV_Pgid::NameToPin("P16");
        if (scan_mode) {
            utl_HWAttr hw_types(GX1_HWType);
            const int num_scan_cycles = 256 * 8;         // ScanPat1 has 9 chains but fails only in the last 8
            const int max_scan_fails = num_scan_cycles * 2;  // 8 care scan vectors, 256 cycles each, 2 output pins, P04 and P16
            const int scan_fail_start = 256;                 // First scan vector is all X characters
            if (num_bit_fails > (max_scan_fails - fail_offset))
                num_bit_fails = max_scan_fails - fail_offset;
            int fstep = (max_scan_fails - fail_offset) / num_bit_fails;
// std::cout << "fail_offset " << fail_offset << ", max_scan_fails " << max_scan_fails << ", num_bit_fails " << num_bit_fails << " fstep " << fstep << std::endl;
            UTLBurstExecSupport::ActivateBurst(burst_str != NULL ? burst_str : patname, "emulator", 20, true);
            UTLDigitalScanFailCache *sdlman = UTLDigitalScanFailCache::instance();
            sdlman -> Initialize(num_scan_fails);
            UTLDigitalScanFailSliceCache *sdlcache = sdlman -> GetDriverCache(GX1_HWType, UTLDigitalSlice(0, 1));
            if (sdlcache != NULL) {
                sdlcache -> Initialize();
                sdlcache -> SetHWTypes(hw_types);
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                for (int si = fsite_offset; si < nsites; si += jump_sites) {
                    SITE site = sites[si];
                    sdlcache -> AddTotalFails(site, num_bit_fails);
                    for (int ii = 0; ii < num_bit_fails; ii++) {
                        int fbit = (ii * fstep) + fail_offset + (scan_fail_start * 2);
                        int pgid = (ii & 1) ? P16pgid : P04pgid;
                        int cycle = ((fbit / 512) * 512) + 256 + ((fbit / 2) & 0xFF);
                        if (sdlcache -> AddFail(site, cycle, pgid) == false)
                            break;
// if (ii < 10) std::cout << "    site " << site << ", fbit " << fbit << ", pgid " << pgid << ", cycle " << cycle << std::endl;
                    }
                    res[site] = TM_FAIL;
                }
            }
        }
        else {     // Scan2007 Attribute was not set
            int nvecs = 2048;      // Scan vecs within Scan vector 1 - 8 (scan vec 0 has no compares)
            if (num_fail_vecs > nvecs)
                num_fail_vecs = nvecs;
            int fstep = ((nvecs - fail_offset) + (num_fail_vecs - 1)) / num_fail_vecs;
            UTLBurstExecSupport::ActivateBurst(patname, "emulator", 20, true);
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            UTLDigitalDlogSliceCache *dlcache = dlman -> GetDriverCache(GX1_HWType, UTLDigitalSlice(0, 1));
            if (dlcache != NULL) {
                dlcache -> Initialize();
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                int next_fail = fsite_offset;
                for (int si = 0; si < nsites; si++) {
                    SITE site = sites[si];
                    if (si == next_fail) {
                        for (int ii = 0; ii < num_fail_vecs; ii++) {
                            UTLDigitalDlogSiteCache *srec = dlcache -> GetSiteRecord(site, ii);
                            if (srec != NULL) {
                                int bitcell = fail_offset + (ii * fstep);
                                int sreg = (bitcell / 256);
                                int sbit = (bitcell % 0xFF);
                                int cycle = 768 + (sreg * 512) + sbit;
                                int vec = 21 + (sreg * 5);   // one for scan vector, 4 for parallel vectors 
// if ((ii < 10) && (num_fail_vecs > 1)) std::cout << "    site " << site << ", bitcell " << bitcell << ", sreg " << sreg << ", sbit " << sbit << ", cycle " << cycle << ", vec " << vec << std::endl;
                                srec -> SetPatternInfo(false, cycle, pat, vec, 1);
                                srec -> SetScanInfo(sreg + 1, sbit);
                                srec -> SetPinFail(P04pgid, 'F');     // P04
                                srec -> SetPinFail(P16pgid, 'F');     // P16
                            }
                        } 
                        res[site] = TM_FAIL;
                        next_fail += jump_sites;
                    }
                    else {
                        UTLDigitalDlogSiteCache *srec = dlcache -> GetSiteRecord(site, 0);
                        srec -> SetPatternInfo(true, 0, UTL::Pattern(), 0, 1);
                    }
                }
            }
        }
        DLOG.Functional(pat.GetPatternPins(), res, "ScanPat1 Exec", fail_bin, UTL_VOID, minor_id);
    }
}

// ***************************************************************************** 
// Program emulation

static void DoEmulationRun(int pass_num, int fail_multi = 1, bool do_wafer = false)
{
    DoStartOfTest(pass_num, do_wafer);
    int tid = 1;
    // Coverage Stuff
    {
        utl_TestContext cxt("ConnectEm");
        cxt.SetBlock("Block1");
        DLOG.Text("Checking BoardIDs");
        TestParametric<IntM, int>("P01", 1000, -100000, 300000, 0 * fail_multi, (pass_num + 0) & 0x7, "", "");                      // IntM variables
        TestParametricNoLims<IntM>("P22", IntM(9), 1001);                      // Check no hi/lo limits - info only
        TestParametric<UnsignedM, unsigned>("P02", 2000, 100000, 9000000, 0 * fail_multi, (pass_num + 0) & 0x7, "", "");            // UnsignedM variables
        cxt.SetBlock("Block2");
        DLOG.Text("Checking SerialNumbers");
        TestParametricArr<IntM1D, int>("P03+P04", 3000, -1000000, 80000, 0 * fail_multi, (pass_num + 0) & 0x7, "", "");             // IntM1D
        TestParametricArr<UnsignedM1D, unsigned int>("P05+P06", 4000, 1000, 8000000, 0 * fail_multi, (pass_num + 0) & 0x7, "", ""); // UnsignedM1D
        ArrayOfBasicVar bv(7);
        bv[0] = IntS(20);
        bv[1] = UnsignedS(40);
        bv[2] = FloatS(3.2);
        bv[3] = StringS("Testing Generic");
        bv[4] = GetArrValues<IntS1D, int>(4, -50000, 100000, pass_num % 0x7);
        bv[5] = GetArrValues<UnsignedS1D, unsigned int>(3, 50000, 900000, pass_num % 0x7);
        bv[6] = GetArrValues<FloatS1D, double>(2, 1.0, 3.0, pass_num % 0x7);
        DLOG.Generic(bv);
    }
    // Parametric events
    {
        utl_TestContext cxt("OpenShorts");
        cxt.SetBlock("DCOpens");
        TestParametric<FloatM, double>("AnaPins", 1000, -2.0, -0.7, 2 * fail_multi, (pass_num + 0) & 0x7, "Fail_Cont", "V");        // continuity
    }
    {
        utl_TestContext cxt("Leakage");
        cxt.SetBlock("Leak1");
        TestParametric<FloatM, double>("P08", 1000, 0.0, 100e-6, 4 * fail_multi, (pass_num + 0) & 0x7, "Fail_Leak", "A", "Leakage_P08");    // leakage
        cxt.SetBlock("Leak2");
        TestParametricArr<FloatM1D, double>("P09+P10", 2000, 0.0, 100e-6, 0 * fail_multi, (pass_num + 0) & 0x7, "Fail_Leak", "A", "Leakage_P09", true);   // leakage
        cxt.SetBlock("Leak3");
        TestParametric<FloatM, double>("P20", 3000, 0.0, 100e-6, 4 * fail_multi, (pass_num + 1) & 0x7, "Fail_Leak", "A", "Leakage_P20");        // leakage
    }
    {
        utl_TestContext cxt("TestICC");
        cxt.SetBlock("ICC1");
        TestParametric<FloatM, double>("P21", 1000, 100e-3, 300e-3, 3 * fail_multi, (pass_num + 1) & 0x7, "Fail_ICC", "mA");     // ICC
        cxt.SetBlock("ICC2");
        TestParametric<FloatM, double>("P22", 2000, 400e-3, 800e-3, 0 * fail_multi, (pass_num + 0) & 0x7, "Fail_ICC", "A");     // ICC
    }
    // ParametricArray events
    {
        utl_TestContext cxt("VolVoh");
        cxt.SetBlock("VOL");
        TestParametricArr<FloatM1D, double>("Lbus", 1000, 0.0, 800e-3, 5 * fail_multi, (pass_num + 0) & 0x7, "Fail_Vol", "V");        // VOL
        TestParametricArr<FloatM1D, double>("Hbus", 2000, 0.0, 600e-3, 1 * fail_multi, (pass_num + 1) & 0x7, "Fail_Vol", "V", "VOL_P12", true);   // VOL
        cxt.SetBlock("VOH");
        TestParametricArr<FloatM1D, double>("Lbus", 3000, 2.4, 3.0, 2 * fail_multi, (pass_num + 1) & 0x7, "Fail_Voh", "V", "VOH_P00", true);  // VOH
        TestParametricArr<FloatM1D, double>("Hbus", 4000, 2.1, 3.0, 6 * fail_multi, (pass_num + 1) & 0x7, "Fail_Voh", "V");       // VOH
    }
    // Functional events
    {
        utl_TestContext cxt("ExecPats");
        UnitTestSetupObjects setup("Setup1");
        cxt.SetBlock("DigPat1");
        TestFunctional("DigPat1", "DigBurst1", 1000, "Fail_Func", pass_num & 7, pass_num & 3, 23, "PatsDigPat1");
    // Scan events
        cxt.SetBlock("ScanPat1");
        TestScan("ScanPat1", NULL, 2000, "Fail_Scan", pass_num & 7, pass_num & 3, 29);
    // ECID addon
        if (RITInterface::GetNumWriteableStreams() > 0) {
            cxt.SetBlock("ReadECID");
            UnsignedM ecids;
            SiteIter s1;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                ecids[*s1] = PartCounter;
                PartCounter += 3;
            }
            TMResultM res = DLOG.Value(ecids, 1, 10000000, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 4000);
            RITRows rows;
            RITRows::EntityOrIndex result_info_eid("RESULT_INFO", 1004000);
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                rows.Write(RITRows::Entity("PART_RESULT_EVENT", *s1), result_info_eid, "ECID", std::to_string((unsigned int)ecids[*s1]), res[*s1] == TM_PASS ? "P" : "F");
            }
            RITInterface::Write(rows);
        }

    // Test RITRows with Locked streams - should not write any records
        {
            size_t numSlots = LTXC::Datalog::UnitTest::GetNumSlots();
            std::vector<bool> locked;
            locked.resize(numSlots);

            // Backup and set locked setting
            for(size_t it = 0; it < numSlots; ++it)
            {
                locked[it] = LTXC::Datalog::UnitTest::GetLocked(it);
                LTXC::Datalog::UnitTest::SetLocked(it, true);
            }

            // Write some rows out that shouldn't go anywhere
            RITRows rows;
            rows.Write(RITRows::Entity("DOES_NOT_WRITE"), RITRows::EntityOrIndex(1), "BAD_TYPE", "value1", "value2");
            rows.Write(RITRows::Entity("DOES_NOT_WRITE"), RITRows::EntityOrIndex(2), "BAD_TYPE", "value1", "value2");
            rows.Write(RITRows::Entity("DOES_NOT_WRITE"), RITRows::EntityOrIndex(3), "BAD_TYPE", "value1", "value2");
            rows.Write(RITRows::Entity("DOES_NOT_WRITE"), RITRows::EntityOrIndex(4), "BAD_TYPE", "value1", "value2");
            RITInterface::Write(rows);

            // Restore locked setting
            for(size_t it = 0; it < numSlots; ++it)
                LTXC::Datalog::UnitTest::SetLocked(it, locked[it]);
        }
    }
    // Text events
    DoEndOfTest();
}

void validate_open_file_exists(std::string const& fileNameOpened)
{
    namespace fs = boost::filesystem;
    BOOST_CHECK(fs::exists(DLOG_FILES_DIR + fileNameOpened));
}

// ***************************************************************************** 

static double EmulateLot(int num_td, std::string const& fileNameOpened = "")
{
    InitializeLotInfo();
    Timer tm { 0, num_td };
    double start_t = local_GetTime();
    ev_update_start_of_lot(true);       // Startup events
    for (int pass = 0; pass < num_td; ++pass)
        DoEmulationRun(pass);
    if (!fileNameOpened.empty())
        validate_open_file_exists(fileNameOpened);
    ev_end_of_lot_event();          // Summary and finish events
    return local_GetTime() - start_t;
}

// ***************************************************************************** 

static double EmulateWafer(int num_td)
{
    InitializeLotInfo();
    Timer tm { 0, num_td };
    double start_t = local_GetTime();
    ev_start_of_wafer_event();
    for (int pass = 0; pass < num_td; ++pass)
        DoEmulationRun(pass, 3, true);
    ev_end_of_wafer_event();
    ev_end_of_lot_event();          // needed to reset TSR
    return local_GetTime() - start_t;
}

// ***************************************************************************** 

static double EmulateWaferLot(int num_wafer, int num_td)
{
    InitializeLotInfo();
    Timer tm { num_wafer, num_td };
    double start_t = local_GetTime();
    ev_update_start_of_lot(true);       // Startup events
    for (int wafer = 0; wafer < num_wafer; ++wafer) {
        ev_start_of_wafer_event();
        if (RITInterface::GetNumWriteableStreams() > 0) {
            RITRows rows;
            rows.Write("SUBSTRATE_EVENT", 0, "CARRIER_ID", "DES85641P2360005");
            rows.Write("SUBSTRATE_EVENT", 0, "SLOT_NUMBER", wafer + 1);
            RITInterface::Write(rows);
        }
        for (int pass = 0; pass < num_td; ++pass)
            DoEmulationRun(pass, (wafer & 3) + 1, true);
        ev_end_of_wafer_event();
    }
    ev_end_of_lot_event();          // Summary and finish events
    return local_GetTime() - start_t;
}

static bool ExecSTDF = true;
static bool ExecRITDB = true;
static bool ExecRITDBMQTT = true;
static bool ExecMIXED = true;
static bool ExecASCII = true;
static bool ExecFAILO = true;
static bool ExecInherit = true;
// ***************************************************************************** 
// STDF Tests
// ***************************************************************************** 
BOOST_AUTO_TEST_SUITE(STDF)

BOOST_AUTO_TEST_CASE(STDFLotImm_1)
{
    if (ExecSTDF == false) return;
    std::cout << "Start of Test STDFLotImm_1" << std::endl;
    int slot = 1, num_td = 32;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "STDFV4", false, true, true, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "STDF", "Lot", "Imm", true, 1, 1);
    EV_CURTP -> SetNextSerial(1);
    EmulateLot(num_td, filenames[0].second + ".stdf_open");
    DoSTDFGoldCompare(filenames[0].second);
    ClearDlogSetup();
}

// ***************************************************************************** 

BOOST_AUTO_TEST_CASE(STDFWaferLotBuf_1)
{
    if (ExecSTDF == false) return;
    std::cout << "Start of Test STDFWaferLotBuf_1" << std::endl;
    int slot = 3, num_td = 8, num_wf = 4;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "STDFV4", true, true, false, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "STDF", "WaferLot", "Buf", true, 1, 1, "1");
    SetupWaferMap(false, 0);
    EV_CURTP -> SetNextSerial(1);
    EmulateWaferLot(num_wf, num_td);
    DoSTDFGoldCompare(filenames[0].second);
    ClearDlogSetup();
}

// ***************************************************************************** 

/// @brief Retrieve the value of MIR.START_T from an STDF file.
///
/// @param stdfLeaf The filename of the STDF file, including the file extension
///   but without the leading path information.
///
/// @param Returns an unsigned 32-bit integer representing the value of
///   MIR.START_T on success, 0 on failure.
uint32_t GetMirStartT(const std::string &stdfLeaf) {
    uint32_t returnValue = 0;

    namespace fs = boost::filesystem;
    namespace stdf = LTXC::STDFv4;

    fs::path stdfFile = fs::path(DLOG_FILES_DIR) / (stdfLeaf);
    stdf::Reader reader { stdfFile.string() };
    stdf::Reader::record_ptr_type cur;

    while ((!reader.eof()) && (cur = reader.NextRecord())) {
        if (cur->Type() != stdf::Record::MIR) {
            continue;
        }

        // Record is the MIR record.  Extract START_T.
        stdf::MIR_struct const &mir = cur->Get<stdf::MIR_struct>();
        returnValue = mir.START_T;
        break;
    }

    return returnValue;
}

/// @brief Verify that the MIR.START_T values in STDF files are correct.
///
/// @details
/// This function is to be run after STDF logging has been configured on a
/// per-wafer basis.  The behavior of the MIR.START_T field of per-wafer
/// STDF files changes based on the value of EVG_DisableLotStartTimeFix in
/// EV_CURTP.  When this value is false, the value of MIR.START_T will be
/// consistent across all wafers in a lot.  When this value is true, MIR.START_T
/// will be unique for each wafer.
///
/// Configuring the datalog for STDF logging on a per-wafer basis is expected
/// to occur outside of this function.  Changing the value of
/// EVG_DisableLotStartTimeFix also happens outside of this function.  This
/// function will determine the behavior to verify by examining the value of
/// EVG_DisableLotStartTimeFix in EV_CURTP.
/// 
/// @param slots A std::vector of slot_attr_type objects describing the slots
///   configured for this run.
/// @param stdfBasename A std::string representing the base of the filename
///   for the STDF file to generate.  This function will append information that
///   identifies the state of EVG_DisableLotStartTimeFix, the lot, and the wafer
///   of the run.
/// @param fileExtension A std::string containing the file extension of the STDF
///   file to generate.
///
/// @return Returns true on success, false on failure.
bool CheckMirStartT(const std::vector<slot_attr_type> &slots,
    const std::string &stdfBasename, const std::string &fileExtension
) {
    // Steps taken from SPR187623

    int slot = std::get<0>(slots[0]);
    int numTouchdowns = 8, numWafers = 4, numLots = 3;
    bool returnValue = true;
    const char *lotStartTimeFixDisabled = (
        (EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix))
            ? "true" : "false"
    );
    uint32_t firstLotMirStartT = 0, mostRecentLotMirStartT = 0;

    std::cout << "Verifying behavior when EVG_DisableLotStartTimeFix is "
        << lotStartTimeFixDisabled << std::endl << std::endl;

    // 3.e. Loop steps 3.a. through 3.d. a few times
    for (int lot = 0; lot < numLots; ++lot) {
        InitializeLotInfo();
        double start_t = local_GetTime();
        ev_update_start_of_lot(true); // Startup events

        uint32_t lotMirStartT = 0;
        uint32_t mostRecentWaferMirStartT = 0;
        // 3.c. Loop steps 3.a. and 3.b. a few times
        for (int wafer = 0; wafer < numWafers; ++wafer) {
            std::string stdfFilename = stdfBasename + "_"
                + lotStartTimeFixDisabled + "_"
                + std::to_string(lot) + "_" + std::to_string(wafer)
                + fileExtension;
            EnableDlogSlot(slot, std::get<10>(slots[0]), stdfFilename, true);
            ev_start_of_wafer_event();

            // 3.a. Run the test a few times
            for (int pass = 0; pass < numTouchdowns; ++pass) {
                DoEmulationRun(pass, (wafer & 3) + 1, true);
            }

            // 3.b. End the wafer
            ev_end_of_wafer_event();

            if (wafer != 0) {
                // We're beyond the first wafer of the lot.
                // This is the expected case.
                uint32_t waferMirStartT = GetMirStartT(stdfFilename);
                BOOST_CHECK(waferMirStartT != 0);
                if (waferMirStartT == 0) {
                    returnValue = false;
                    continue;
                }

                if (EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix)
                    == false
                ) {
                    // 5. Analyze the STDF file created and verify that
                    // MIR.START_T is the same across files from the same lot.
                    BOOST_CHECK(waferMirStartT == mostRecentWaferMirStartT);
                    if (waferMirStartT == mostRecentWaferMirStartT) {
                        std::cout << "Wafer MIR.START_T is the same as lot as expected."
                            << std::endl;
                    } else {
                        std::cout << "ERROR:  Wafer MIR.START_T is unique."
                            << std::endl;
                        returnValue = false;
                    }
                } else {
                    // 8. Analyze the STDF file created and verify that the
                    // MIR.START_T is unique for each file.
                    BOOST_CHECK(waferMirStartT != mostRecentWaferMirStartT);
                    if (waferMirStartT != mostRecentWaferMirStartT) {
                        std::cout << "Wafer MIR.START_T is unique as expected."
                            << std::endl;
                    } else {
                        std::cout << "ERROR:  Wafer MIR.START_T is the same as lot."
                            << std::endl;
                        returnValue = false;
                    }
                }

                mostRecentWaferMirStartT = waferMirStartT;
            } else {
                // Get the mirStartT for the lot out of the STDF file.
                if (firstLotMirStartT != 0) {
                    std::cout << "Retrieving lot MIR.START_T." << std::endl;
                } else {
                    std::cout << "Retrieving first lot MIR.START_T."
                        << std::endl;
                }
                lotMirStartT = GetMirStartT(stdfFilename);
                BOOST_CHECK(lotMirStartT != 0);
                if (lotMirStartT == 0) {
                    returnValue = false;
                }

                // Check against previous lot mirStartT values.
                if (firstLotMirStartT != 0) {
                    BOOST_CHECK(lotMirStartT != mostRecentLotMirStartT);
                    if (lotMirStartT != mostRecentLotMirStartT) {
                        std::cout << "Lot MIR.START_T is unique as expected."
                            << std::endl;
                    } else {
                        std::cout << "ERROR:  Lot MIR.START_T is the same as previous."
                            << std::endl;
                        returnValue = false;
                    }
                } else {
                    firstLotMirStartT = lotMirStartT;
                }

                mostRecentWaferMirStartT = lotMirStartT;
                mostRecentLotMirStartT = lotMirStartT;
            }
            sleep(1);		// StartT has 1 second resolution. After speeding up the datalog, it is possible for this loop to execute inside of 1 second. This insures there will be a difference when expected
        }

        // 3.d. End the lot
        ev_end_of_lot_event(); // Summary and finish events

        std::cout << std::endl;
    }

    return returnValue;
}

BOOST_AUTO_TEST_CASE(STDFLotTimes)
{
    if (ExecSTDF == false) {
        return;
    }

    std::cout << "Start of Test STDFLotTimes" << std::endl;
    int slot = 3;
    std::vector<slot_attr_type> slots {
        slot_attr_type {
            slot,            // slot
            "UnisonDatalog", // method
            "STDFV4",        // format
            false,           // buf
            true,            // AppendPinName
            true,            // UnitAutoscaling
            true,            // PerSiteSummary
            false,           // EnableVerbose
            false,           // EnableScan2007
            false,           // ASCIISummaryOnly
            false            // FailOnlyMode
        }
    };

    // 2. Configure STDF output on a per-wafer basis
    std::vector< std::pair<std::string, std::string> > filenames = SetupDlog(
        slots,      // slots
        "STDF",     // lotid
        "Wafer",    // sublotid
        "Times",    // phid
        true,       // enable_tar
        1,          // num_func_fails
        1,          // num_scan_fails
        "1"         // waferid
                    // isStream = false
    );

    std::string stdfFilename = filenames[0].second;
    SetupWaferMap(false, 0);
    EV_CURTP->SetNextSerial(1);
    std::string fileExtension = GetFileExtension(std::get<2>(slots[0]));

    // EVG_DisableLotStartTimeFix is false by default.
    BOOST_CHECK(EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix) == false);
    bool success = CheckMirStartT(slots, stdfFilename, fileExtension);
    BOOST_CHECK(success == true);
    EV_CURTP->SetUserControlValue(EVG_DisableLotStartTimeFix, true);
    BOOST_CHECK(EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix) == true);
    success = CheckMirStartT(slots, stdfFilename, fileExtension);
    BOOST_CHECK(success == true);
    EV_CURTP->SetUserControlValue(EVG_DisableLotStartTimeFix, false);
    BOOST_CHECK(EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix) == false);
    success = CheckMirStartT(slots, stdfFilename, fileExtension);
    BOOST_CHECK(success == true);

    ClearDlogSetup();

    std::cout << "End of Test STDFLotTimes" << std::endl << std::endl;
}

BOOST_AUTO_TEST_SUITE_END()

// ***************************************************************************** 
// RIT Database Tests
// ***************************************************************************** 
BOOST_AUTO_TEST_SUITE(RITdbSQL)

BOOST_AUTO_TEST_CASE(RITDBWaferImm_2)
{
    if (ExecRITDB == false) return;
    std::cout << "Start of Test RITDBWaferImm_2" << std::endl;
    int slot = 4, num_td = 32;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonRITdb", "File", false, true, true, true, true, true, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "RITDB", "Wafer", "Imm", true, 3, 100, "1");
    SetupWaferMap(false, 1);
    EV_CURTP -> SetNextSerial(1);
    EmulateWafer(num_td);
    TestRITdbRules(filenames[0].second, "datalog.wafer");
    ClearDlogSetup();
}

// ***************************************************************************** 

BOOST_AUTO_TEST_CASE(RITDBWaferLotImm_1)
{
    if (ExecRITDB == false) return;
    std::cout << "Start of Test RITDBWaferLotImm_1" << std::endl;
    int slot = 4, num_td = 8, num_wf = 4;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonRITdb", "File", false, true, false, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "RITDB", "WaferLot", "Imm", true, 1, 1, "1");
    SetupWaferMap(true, 2);
    EV_CURTP -> SetNextSerial(1);
    EmulateWaferLot(num_wf, num_td);
    TestRITdbRules(filenames[0].second, "datalog.strip");
    ClearDlogSetup();
}
BOOST_AUTO_TEST_SUITE_END()

// ***************************************************************************** 
// RIT Stream Tests
// ***************************************************************************** 

// This API will let us set a prefix to the MQTT topic for filtering for the unit test
namespace LTXC { namespace RITdb { namespace UT {
    void SetTopicPrefix(const char * ptr);
}}}
namespace
{
    struct MQTTListener
    {
        MQTTListener(std::string const & topicPrefix)
            : mc { "tcp://localhost:1883", RITWriterBase::GetUuid() }
            , topicPrefix { topicPrefix }
        {
            mc.connect();
            BOOST_TEST_REQUIRE(mc.is_connected());
            // '+' will subscribe to everything under this topic prefix
            mc.subscribe(topicPrefix + "#");
            mc.start_consuming();
        }
        void check(std::string const & file_name, std::string const & usecase)
        {
            // Because we are consuming after execution has finished sending the broker all the messages
            // We will try to consume until there is nothing left to consume
            
            mqtt::const_message_ptr msg;

            RITdbRuleChecker checker { usecase };
            while(mc.try_consume_message(&msg))
            {
                BOOST_TEST_REQUIRE(msg);
                BOOST_TEST((topicPrefix + ReadLotVar("TesterName") + "_" + ReadLotVar("TestFacility") + "_" + ReadLotVar("TestFloor") + "/" + ReadLotVar("TesterName") + "/").find(msg->get_topic()));

                auto & payload = msg->get_payload_ref();
                BOOST_TEST_REQUIRE(!payload.empty());

                namespace cbor = tao::json::cbor;
                namespace json = tao::json;

                json::value data = cbor::from_string(payload.str());
                
                BOOST_TEST_REQUIRE(data.is_object());
                auto & object = data.get_object();
                auto & rows = object["rows"].get_array();


                BOOST_TEST_REQUIRE(!rows.empty());
                for(auto & rowObj : rows)
                {
                    auto row = rowObj.get_array();
                    BOOST_TEST_REQUIRE(!row.empty());
                    auto entityId = row[1].get_unsigned();
                    auto indexId = row[2].get_unsigned();
                    auto & name = row[3].get_string();
                    auto & value = row[4];
                    auto & value2 = row[5];

                    // For CBOR, we encode arrays in one row instead of across multiple rows
                    if (value.is_array())
                    {
                        auto & arr = value.get_array();
                        size_t index = 1;
                        for(auto & value : arr)
                            checker.push(entityId, indexId, name, value, value2);
                    }
                    else
                        checker.push(entityId, indexId, name, value, value2);
                }
            }
            
            mc.stop_consuming();

            std::string rowsCountKey = file_name + ".ritdb";
            checker.verifyData(rowsCountKey);
        }
        mqtt::client mc;
        std::string topicPrefix;
    };
}

BOOST_AUTO_TEST_SUITE(RITdbMQTT)

BOOST_AUTO_TEST_CASE(RITDBMQTTWaferImm_2)
{
    if (ExecRITDBMQTT == false) return;
    
    std::string uniqueTopic = "ExecEmulationTest/";
    uniqueTopic += RITWriterBase::GetUuid();
    uniqueTopic += "/";
    LTXC::RITdb::UT::SetTopicPrefix(uniqueTopic.c_str());
    MQTTListener mqtt { uniqueTopic };

    std::cout << "Start of Test RITDBMQTTWaferImm_2" << std::endl;
    int slot = 4, num_td = 32;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonRITdb", "Stream", false, true, true, true, true, true, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "RITDB", "Wafer", "Imm", true, 3, 100, "1", true);
    SetupWaferMap(false, 1);

    EV_CURTP -> SetNextSerial(1);
    EmulateWafer(num_td);

    mqtt.check(filenames[0].second, "datalog.wafer");
    ClearDlogSetup();
}

// ***************************************************************************** 

BOOST_AUTO_TEST_CASE(RITDBMQTTWaferLotImm_1)
{
    if (ExecRITDBMQTT == false) return;
    
    std::string uniqueTopic = "ExecEmulationTest/";
    uniqueTopic += RITWriterBase::GetUuid();
    uniqueTopic += "/";
    LTXC::RITdb::UT::SetTopicPrefix(uniqueTopic.c_str());
    MQTTListener mqtt { uniqueTopic };

    std::cout << "Start of Test RITDBMQTTWaferLotImm_1" << std::endl;
    int slot = 4, num_td = 8, num_wf = 4;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonRITdb", "Stream", false, true, false, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "RITDB", "WaferLot", "Imm", true, 1, 1, "1", true);
    SetupWaferMap(true, 2);
    EV_CURTP -> SetNextSerial(1);
    EmulateWaferLot(num_wf, num_td);

    mqtt.check(filenames[0].second, "datalog.strip");
    ClearDlogSetup();
}

BOOST_AUTO_TEST_SUITE_END()

// ***************************************************************************** 
// Mixed (parallel) tests
// ***************************************************************************** 

BOOST_AUTO_TEST_SUITE(Mixed)

BOOST_AUTO_TEST_CASE(MIXEDLotMix_1)
{
    if (ExecMIXED == false) return;
    std::cout << "Start of Test MIXEDLotMix_1" << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { 1, "UnisonDatalog", "STDFV4", false, false, true, true, true, false, false, false },
                                        slot_attr_type { 3, "UnisonDatalog", "STDFV4", true, false, true, true, false, false, false, false },
                                        slot_attr_type { 4, "UnisonRITdb", "File", false, false, true, true, false, false, false, false },
                                        slot_attr_type { 6, "UnisonRITdb", "File", true, false, true, true, true, false, false, false } };
    int num_td = 32;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "MIXED", "Lot", "Mix", true, 1, 1);
    EV_CURTP -> SetNextSerial(1);
    EmulateLot(num_td);
    for (int ii = 0; ii < filenames.size(); ++ii) {
        if (std::get<2>(slots[ii]) == "STDFV4")
            DoSTDFGoldCompare(filenames[ii].second);
        else if (std::get<2>(slots[ii]) == "File")
            TestRITdbRules(filenames[ii].second, "datalog.unit");
    }
    ClearDlogSetup();
}

BOOST_AUTO_TEST_CASE(MIXEDWaferMix_1)
{
    if (ExecMIXED == false) return;
    std::cout << "Start of Test MIXEDWaferMix_1" << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { 1, "UnisonDatalog", "STDFV4", false, true, true, true, true, true, false, false },
                                        slot_attr_type { 3, "UnisonDatalog", "STDFV4", true, true, true, true, false, false, false, false },
                                        slot_attr_type { 4, "UnisonRITdb", "File", false, true, true, true, false, false, false, false },
                                        slot_attr_type { 6, "UnisonRITdb", "File", true, true, true, true, true, true, false, false } };
    int num_td = 32;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "MIXED", "Wafer", "Mix", true, 2, 7, "1");
    SetupWaferMap(true, 3);
    EV_CURTP -> SetNextSerial(1);
    EmulateWafer(num_td);
    for (int ii = 0; ii < filenames.size(); ++ii) {
        if (std::get<2>(slots[ii]) == "STDFV4")
            DoSTDFGoldCompare(filenames[ii].second);
        else if (std::get<2>(slots[ii]) == "File")
            TestRITdbRules(filenames[ii].second, "datalog.strip");
    }
    ClearDlogSetup();
}

BOOST_AUTO_TEST_SUITE_END()

namespace LTXC { namespace Datalog { namespace UnitTest {
    void SetLocked(int dlog_slot, bool locked);
}}}
    
BOOST_AUTO_TEST_SUITE(Other)

// The NumStreams test should be right after the MixedWafer1 test.
BOOST_AUTO_TEST_CASE(NumStreams)
{
    std::vector<slot_attr_type> slots { slot_attr_type { 1, "UnisonDatalog", "STDFV4", false, true, true, true, true, true, false, false },
                                        slot_attr_type { 3, "UnisonDatalog", "STDFV4", true, true, true, true, false, false, false, false },
                                        slot_attr_type { 4, "UnisonRITdb", "File", false, true, true, true, false, false, false, false },
                                        slot_attr_type { 6, "UnisonRITdb", "File", true, true, true, true, true, true, false, false } };
    int num_td = 32;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "MIXED", "Wafer", "Mix", true, 2, 7, "1");
    SetupWaferMap(false, 0);

    BOOST_CHECK_EQUAL(2, STDFV4Interface::GetNumStreams());
    BOOST_CHECK_EQUAL(2, STDFV4Interface::GetNumWriteableStreams());
    BOOST_CHECK_EQUAL(2, RITInterface::GetNumStreams());
    BOOST_CHECK_EQUAL(2, RITInterface::GetNumWriteableStreams());

    // Set 1 STDF and 1 RITdb stream as locked
    LTXC::Datalog::UnitTest::SetLocked(1, true);
    LTXC::Datalog::UnitTest::SetLocked(4, true);

    BOOST_CHECK_EQUAL(2, STDFV4Interface::GetNumStreams());
    BOOST_CHECK_EQUAL(1, STDFV4Interface::GetNumWriteableStreams());
    BOOST_CHECK_EQUAL(2, RITInterface::GetNumStreams());
    BOOST_CHECK_EQUAL(1, RITInterface::GetNumWriteableStreams());
    
    // Set things back
    LTXC::Datalog::UnitTest::SetLocked(1, false);
    LTXC::Datalog::UnitTest::SetLocked(4, false);

    BOOST_CHECK_EQUAL(2, STDFV4Interface::GetNumStreams());
    BOOST_CHECK_EQUAL(2, STDFV4Interface::GetNumWriteableStreams());
    BOOST_CHECK_EQUAL(2, RITInterface::GetNumStreams());
    BOOST_CHECK_EQUAL(2, RITInterface::GetNumWriteableStreams());
    ClearDlogSetup();
}

BOOST_AUTO_TEST_CASE(ASCIIWaferLotMix_1)
{
    if (ExecASCII == false) return;
    std::cout << "Start of Test ASCIIWaferLotMix_1" << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { 1, "UnisonDatalog", "ASCII", false, true, true, true, false, false, false, false },
                                        slot_attr_type { 2, "UnisonDatalog", "ASCII", false, true, true, true, false, false, true, false },
                                        slot_attr_type { 3, "UnisonDatalog", "ASCII", false, true, true, true, false, false, false, false },
                                        slot_attr_type { 4, "UnisonDatalog", "ASCII", false, true, true, true, false, false, true, false },
                                        slot_attr_type { 5, "UnisonDatalog", "ASCII", false, false, false, false, true, false, false, false },
                                        slot_attr_type { 6, "UnisonDatalog", "ASCII", false, true, true, false, false, true, false, false } };
    int num_td = 2, num_wf = 4;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "ASCII", "WaferLot", "Mix", true, 1, 1, "A20");
    SetupWaferMap(false, 0);
    SetAttribute(2, "ASCIIWaferSublotSummary", false);     // The ASCIIWaferSublotSummary is unique to this test condition so it was not added to the harness
    SetAttribute(3, "ASCIIShortSummary", true);     // The ASCIIShortSummary is unique to this test condition so it was not added to the harness
    SetAttribute(4, "ASCIIShortSummary", true);     // The ASCIIShortSummary is unique to this test condition so it was not added to the harness
    SetAttribute(6, "ASCIIDatalogInColumns", true); // The ASCIIDatalogInColumns is unique to this test condition so it was not added to the harness
    EV_CURTP -> SetNextSerial(1);
    EmulateWaferLot(num_wf, num_td);
    for (int ii = 0; ii < filenames.size(); ++ii)
        DoASCIIGoldCompare(filenames[ii].second);
    SetAttribute(2, "ASCIIWaferSublotSummary", true);     // set Attribute back
    SetAttribute(3, "ASCIIShortSummary", false);    // set Attribute back
    SetAttribute(4, "ASCIIShortSummary", false);    // set Attribute back
    SetAttribute(6, "ASCIIDatalogInColumns", false);    // set Attribute back
    ClearDlogSetup();
}
    
BOOST_AUTO_TEST_CASE(FailOLotMix_1)
{
    if (ExecFAILO == false) return;
    std::cout << "Start of Test FailOLotMix_1" << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { 0, "UnisonDatalog", "STDFV4", false, true, true, true, true, true, false, true },
                                        slot_attr_type { 1, "UnisonDatalog", "STDFV4", false, true, true, true, false, false, false, true },
                                        slot_attr_type { 2, "UnisonRITdb", "File", false, true, true, true, false, false, false, true },
                                        slot_attr_type { 3, "UnisonRITdb", "File", false, true, true, true, true, true, false, true },
                                        slot_attr_type { 4, "UnisonDatalog", "ASCII", false, true, true, true, false, false, false, true },
                                        slot_attr_type { 5, "UnisonDatalog", "ASCII", false, true, true, true, false, false, true, true } };
    int num_td = 32;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "FailO", "Lot", "Mix", true, 2, 7);
    EV_CURTP -> SetNextSerial(1);
    EmulateLot(num_td);
    for (int ii = 0; ii < filenames.size(); ++ii) {
        if (std::get<2>(slots[ii]) == "STDFV4")
            DoSTDFGoldCompare(filenames[ii].second);
        else if (std::get<2>(slots[ii]) == "File")
            TestRITdbRules(filenames[ii].second, "datalog.unit");
        else if (std::get<2>(slots[ii]) == "ASCII")
            DoASCIIGoldCompare(filenames[ii].second);
    }
    ClearDlogSetup();
}

BOOST_AUTO_TEST_CASE(InheritWaferLotMix_1)
{
    if (ExecInherit == false) return;
    std::cout << "Start of Test InheritWaferLotMix_1" << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { 1, "UserCustomNoInherit", "ASCII", false, true, true, true, false, false, false, true },  // Validates original interface
                                        slot_attr_type { 2, "UserCustomDatalog", "ASCII", false, true, true, true, false, false, true, false }, // Validates forward inheritance
                                        slot_attr_type { 3, "UserCustomRITdb", "File", false, true, true, true, false, false, false, false }, // Validates forward inheritance
                                      };
    int num_td = 2, num_wf = 4;
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "Inherit", "WaferLot", "Mix", true, 1, 1, "C2000");
    SetAttribute(2, "ASCIIShortSummary", true);     // The ASCIIShortSummary is unique to this test condition so it was not added to the harness
    SetAttribute(2, "ASCIIWaferSublotSummary", false);     // The ASCIIWaferSublotSummary is unique to this test condition so it was not added to the harness
    SetupWaferMap(false, 0);
    EV_CURTP -> SetNextSerial(1);
    EmulateWaferLot(num_wf, num_td);
    for (int ii = 0; ii < filenames.size(); ++ii)
        if (std::get<2>(slots[ii]) == "File")
            TestRITdbRules(filenames[ii].second, "datalog.wafer");
        else
            DoASCIIGoldCompare(filenames[ii].second);
    SetAttribute(2, "ASCIIShortSummary", false);    // set Attribute back
    SetAttribute(2, "ASCIIWaferSublotSummary", true);     // set Attribute back
    ClearDlogSetup();
}



BOOST_AUTO_TEST_CASE(DatalogLimitPairTest)
{
    {
        DatalogLimitPair p1 { IntS(1), IntS(1) };
        DatalogLimitPair p2 { IntS(2), IntS(2) };
        DatalogLimitPair p1c { p1 };
        DatalogLimitPair p2c { p2 };
        BOOST_TEST(!(p1 < p1));
        BOOST_TEST(!(p2 < p2));
        BOOST_TEST(p1 < p2);
        BOOST_TEST(!(p2 < p1));

        BOOST_TEST(!(p1 < p1c));
        BOOST_TEST(!(p2 < p2c));
        BOOST_TEST(p1 < p2c);
        BOOST_TEST(!(p2 < p1c));
    }
    {
        DatalogLimitPair p1 { IntM(1), IntM(1) };
        DatalogLimitPair p2 { IntM(2), IntM(2) };
        DatalogLimitPair p1c { p1 };
        DatalogLimitPair p2c { p2 };
        BOOST_TEST(!(p1 < p1));
        BOOST_TEST(!(p2 < p2));
        BOOST_TEST(p1 < p2);
        BOOST_TEST(!(p2 < p1));

        BOOST_TEST(!(p1 < p1c));
        BOOST_TEST(!(p2 < p2c));
        BOOST_TEST(p1 < p2c);
        BOOST_TEST(!(p2 < p1c));
    }

    {
        int iarr[] = { 1, 2, 3, 4 };
        unsigned uarr[] = { 1, 2, 3, 4 };
        double farr[] = { 1, 2, 3, 4 };

        IntS is(1);
        UnsignedS us(1);
        FloatS fs(1);

        IntM im(1);
        im[SITE_1] = 1; // Clears scalar value
        FloatM fm(1);
        fm[SITE_1] = 1; // Clears scalar value
        UnsignedM um(1);
        um[SITE_1] = 1; // Clears scalar value

        IntS1D is1d {iarr};
        IntM1D im1d {iarr};
        FloatS1D fs1d {farr};
        FloatM1D fm1d {farr};
        UnsignedS1D us1d {uarr};
        UnsignedM1D um1d {uarr};

        DatalogLimitPair p1 { is, im };
        DatalogLimitPair p2 { is1d, im1d };

        DatalogLimitPair p3 { us, um };
        DatalogLimitPair p4 { us1d, um1d };

        DatalogLimitPair p5 { fs, fm };
        DatalogLimitPair p6 { fs1d, fm1d };

        DatalogLimitPair p7 { im, im };
        DatalogLimitPair p8 { um, um };
        DatalogLimitPair p9 { fm, fm };

        
        BOOST_TEST(p1 < p2);
        BOOST_TEST(!(p2 < p1));
        
        BOOST_TEST(p3 < p4);
        BOOST_TEST(!(p4 < p3));

        BOOST_TEST(p5 < p6);
        BOOST_TEST(!(p6 < p5));

        
        BOOST_TEST(!(p1 < p3));
        BOOST_TEST(!(p2 < p1));
        
        BOOST_TEST(!(p2 < p4));
        BOOST_TEST(!(p2 < p6));
        BOOST_TEST(!(p4 < p2));
        BOOST_TEST(!(p4 < p6));
        BOOST_TEST(!(p6 < p2));
        BOOST_TEST(!(p6 < p4));

        BOOST_TEST(!(p7 < p8));
        BOOST_TEST(!(p7 < p9));
        BOOST_TEST(!(p8 < p7));
        BOOST_TEST(!(p8 < p9));
        BOOST_TEST(!(p9 < p7));
        BOOST_TEST(!(p9 < p8));

        DatalogLimitPair p10 { IntM(0), IntM(0) };
        BOOST_TEST(!(p10 < p10));

        DatalogLimitPair p11 { im, IntS1D(0, 0) };
        BOOST_TEST(!(p11 < p11));
    }

    {
        IntM m1(0), m2(1);
        m1[SITE_1] = 0;
        m2[SITE_1] = 1;

        DatalogLimitPair p1 { m1, m2 };
        DatalogLimitPair p2 { m2, m1 };
        BOOST_TEST(p1 < p2);
    }
}

BOOST_AUTO_TEST_SUITE_END()

// *****************************************************************************
// TEMS Stream Tests
// *****************************************************************************

namespace LTXC { namespace Uxi {
    namespace TestDataStructs {
        std::ostream & operator<<(std::ostream & strm, TestType type)
        {
            switch(type)
            {
            case TestType::Parametric: strm << "Parametric"; break;
            case TestType::Functional: strm << "Functional"; break;
            }
            return strm;
        }
    }

    std::ostream & operator<<(std::ostream & strm, TestMethodResult val)
    {
        switch(val)
        {
        case TestMethodResult::Pass: strm << "PASS"; break;
        case TestMethodResult::Fail: strm << "FAIL"; break;
        case TestMethodResult::NoTest: strm << "NOTEST"; break;
        case TestMethodResult::ParamFail: strm << "PARAM_FAIL"; break;
        case TestMethodResult::Repairable: strm << "REPAIRABLE"; break;
        case TestMethodResult::Timeout: strm << "TIMEOUT"; break;
        };
        return strm;
    }

    TM_RESULT convert(LTXC::Uxi::TestMethodResult val)
    {
        switch(val)
        {
        case LTXC::Uxi::TestMethodResult::Pass: return TM_PASS;
        case LTXC::Uxi::TestMethodResult::Fail: return TM_FAIL;
        case LTXC::Uxi::TestMethodResult::NoTest: return TM_NOTEST;
        case LTXC::Uxi::TestMethodResult::ParamFail: return TM_PARAM_FAIL;
        case LTXC::Uxi::TestMethodResult::Repairable: return TM_REPAIRABLE;
        case LTXC::Uxi::TestMethodResult::Timeout: return TM_TIMEOUT;
        };
        throw std::runtime_error("Unexpected result type");
    }
}}

BOOST_AUTO_TEST_SUITE(TEMS)

namespace
{
    // Map from test id to limit struct name and test group name
    std::map<int, std::pair<const char *, const char *>> testIdToNameMap {
            { 9001000, {"", "FlowNorm_OnInitFlow.ConnectEm"}},
            { 9001001, {"", "FlowNorm_OnInitFlow.ConnectEm"}},
            { 9002000, {"", "FlowNorm_OnInitFlow.ConnectEm"}},
            { 9003000, {"", "FlowNorm_OnInitFlow.ConnectEm"}},
            { 9004000, {"", "FlowNorm_OnInitFlow.ConnectEm"}},
            { 2001000, {"", "FlowNorm_OnStart.OpenShorts"}},
            { 3001000, {"Leakage_P08", "FlowNorm_OnStart.Leakage"}},
            { 3002000, {"Leakage_P09", "FlowNorm_OnStart.Leakage"}},
            { 3002001, {"Leakage_P10", "FlowNorm_OnStart.Leakage"}},
            { 3003000, {"Leakage_P20", "FlowNorm_OnStart.Leakage"}},
            { 5001000, {"", "FlowNorm_OnStart.TestICC"}},
            { 5002000, {"", "FlowNorm_OnStart.TestICC"}},
            { 6001000, {"", "FlowNorm_OnStart.VolVoh"}},
            { 6002000, {"VOL_P12", "FlowNorm_OnStart.VolVoh"}},
            { 6002001, {"VOL_P13", "FlowNorm_OnStart.VolVoh"}},
            { 6002002, {"VOL_P14", "FlowNorm_OnStart.VolVoh"}},
            { 6002003, {"VOL_P15", "FlowNorm_OnStart.VolVoh"}},
            { 6002004, {"VOL_P16", "FlowNorm_OnStart.VolVoh"}},
            { 6002005, {"VOL_P17", "FlowNorm_OnStart.VolVoh"}},
            { 6002006, {"VOL_P18", "FlowNorm_OnStart.VolVoh"}},
            { 6002007, {"VOL_P19", "FlowNorm_OnStart.VolVoh"}},
            { 6003000, {"VOH_P00", "FlowNorm_OnStart.VolVoh"}},
            { 6003001, {"VOH_P01", "FlowNorm_OnStart.VolVoh"}},
            { 6003002, {"VOH_P02", "FlowNorm_OnStart.VolVoh"}},
            { 6003003, {"VOH_P03", "FlowNorm_OnStart.VolVoh"}},
            { 6003004, {"VOH_P04", "FlowNorm_OnStart.VolVoh"}},
            { 6003005, {"VOH_P05", "FlowNorm_OnStart.VolVoh"}},
            { 6003006, {"VOH_P06", "FlowNorm_OnStart.VolVoh"}},
            { 6003007, {"VOH_P07", "FlowNorm_OnStart.VolVoh"}},
            { 6004000, {"", "FlowNorm_OnStart.VolVoh"}},
            { 1001000, {"PatsDigPat1", "FlowNorm_OnStart.ExecPats"}},
            { 1002000, {"", "FlowNorm_OnStart.ExecPats"}}
        };

    std::map<int, std::vector<std::string>> testIdToPinNames {
            {9001000, {"P01" }},
            {9001001, {"P22" }},
            {9002000, {"P02" }},
            {9003000, {"P03", "P04" }},
            {9004000, {"P05", "P06" }},
            {2001000, {"P08", "P09", "P10", "P20", "P21", "P22" }},
            {5001000, {"P21" }},
            {5002000, {"P22" }},
            {6001000, {"P00", "P01", "P02", "P03", "P04", "P05", "P06", "P07" }},
            {6004000, {"P12", "P13", "P14", "P15", "P16", "P17", "P18", "P19" }},
            {1002000, {"P00", "P01", "P02", "P03", "P04", "P05", "P06", "P07", "P12", "P13", "P14", "P15", "P16", "P17", "P18", "P19" }}
    };

    struct TEMSCallbacks : public LTXC::Uxi::ProgramEventsCallbackServant
    {
        TEMSCallbacks(int testCount) : testsLeft(testCount) {}

        void testerOs(LTXC::Uxi::TesterOsData &&data) override {}
        void lotStart(LTXC::Uxi::LotStartData &&data) override {}
        void runStart(LTXC::Uxi::RunStartData &&data) override {}
        void runSummary(LTXC::Uxi::RunSummaryData &&data) override {}
        void testProgramLoad(LTXC::Uxi::TestProgramLoadData &&data) override {}
        void startOfTest(LTXC::Uxi::StartOfTestData &&data) override {}
        void fileChange(LTXC::Uxi::FileChangeData &&data) override {}
        void configuration(LTXC::Uxi::ConfigurationData &&data) override {}

        void endOfTest(LTXC::Uxi::EndOfTestData &&data) override
        {
            --testsLeft;
            std::cout << __PRETTY_FUNCTION__ << ": " << testsLeft << "\n";
            if (testsLeft == 0)
            {
                std::unique_lock<std::mutex> lock(mtx);
                done = true;
                lock.unlock();
                cv.notify_one();
            }
        }
        void testData(LTXC::Uxi::TestDataData &&data) override
        {
            dataMap[data.resultId].push(std::move(data));
        }

        int testsLeft;
        std::mutex mtx;
        std::condition_variable cv;
        bool done = false;

        // We use a queue so we can run multiple loops of the tests
        // as they will re-use the test IDs. They will show up in the STDF file
        // in the order executed, so we use a queue
        std::map<size_t, std::queue<LTXC::Uxi::TestDataData>> dataMap;
    };

    namespace stdf = LTXC::STDFv4;

    LTXC::Uxi::TestMethodResult getResultFromFlag(stdf::_b1 TEST_FLG)
    {
        std::bitset<8> bits { static_cast<long long unsigned>(TEST_FLG) };
        if (bits.test(6))
            return LTXC::Uxi::TestMethodResult::NoTest;
        if (bits.test(7))
            return LTXC::Uxi::TestMethodResult::Fail;
        return LTXC::Uxi::TestMethodResult::Pass;
    };

    // This function tests the limits between the UII data and the STDF data
    void testLimits(LTXC::Uxi::TestDataData const & testData, std::vector<double> const & lowLimits, std::vector<double> const & highLimits)
    {
        // If we have scalar limits, then the limits should all be equal
        // to the limits from the TestData event:
        if (!std::isnan(testData.scalarLimits.low))
        {
            BOOST_TEST_CONTEXT("Low limits test")
            {
                std::for_each(lowLimits.begin(), lowLimits.end(), [&](double v){
                    BOOST_TEST_REQUIRE(v == testData.scalarLimits.low);
                });
            }
        }
        // Otherwise, compare the individual site values:
        else if (!lowLimits.empty())
        {
            auto it = lowLimits.begin();
            for(auto & site : testData.siteArray)
            {
                BOOST_TEST_CONTEXT("Site: " << site.siteNum)
                {
                    // PTRs will only have a single value per site
                    BOOST_TEST_REQUIRE(site.results.size() == 1);
                    BOOST_TEST_REQUIRE(site.results[0].limits.low == *it);
                }
                ++it;
            }

        }
        // See low limit comments above
        if (!std::isnan(testData.scalarLimits.high))
        {
            BOOST_TEST_CONTEXT("High limits test")
            {
                std::for_each(highLimits.begin(), highLimits.end(), [&](double v){
                    BOOST_TEST_REQUIRE(v == testData.scalarLimits.high);
                });
            }
        }
        else if (!highLimits.empty())
        {
            auto it = highLimits.begin();
            for(auto & site : testData.siteArray)
            {
                BOOST_TEST_CONTEXT("Site: " << site.siteNum)
                {
                    // PTRs will only have a single value per site
                    BOOST_TEST_REQUIRE(site.results.size() == 1);
                    BOOST_TEST_REQUIRE(site.results[0].limits.high == *it);
                }
                ++it;
            }
        }
    }

    std::shared_ptr<stdf::Record> testPTR(stdf::Reader & reader, stdf::PTR_struct const & rec, LTXC::Uxi::TestDataData const & testData)
    {
        std::shared_ptr<stdf::Record> nextRecord;

        BOOST_TEST_CONTEXT("\nPTR:\n"
            << "  rec:\n"
            << "    TEST_NUM: " << rec.TEST_NUM << "\n"
            << "  TD:\n"
            << "    resultId: " << testData.resultId << "\n")
        {
            BOOST_TEST(testData.testType == LTXC::Uxi::TestDataStructs::TestType::Parametric);

            // Use separate vectors for each limit so it's easy to check for scalar-ness
            std::vector<double> lowLimits, highLimits;
            unsigned long optFlag = rec.OPT_FLAG.to_ulong();
            if (!(optFlag & NO_LO_LIMIT)) // check if limit is real
                lowLimits.push_back(rec.LO_LIMIT);
            //else
            //    cout << "No PTR LowLimits for record " << rec.TEST_NUM << endl;
            if (!(optFlag & NO_HI_LIMIT)) // check if limit is real
                highLimits.push_back(rec.HI_LIMIT);
            //else
            //    cout << "No PTR HighLimits for record " << rec.TEST_NUM << endl;

            std::vector<std::pair<double, LTXC::Uxi::TestMethodResult>> results;
            results.push_back({rec.RESULT, getResultFromFlag(rec.TEST_FLG)});

            // Combine this PTR's sites
            while((nextRecord = reader.NextRecord()) && nextRecord->Type() == stdf::Record::TYPES::PTR)
            {
                auto & nextRec = nextRecord->Get<stdf::PTR_struct>();
                if (nextRec.TEST_NUM != rec.TEST_NUM)
                    break;

                unsigned long optFlag = nextRec.OPT_FLAG.to_ulong();
                if (!(optFlag & NO_LO_LIMIT)) // check if limit is real
                    lowLimits.push_back(nextRec.LO_LIMIT);
                //else
                //    cout << "No PTR LowLimits for next record " << nextRec.TEST_NUM << endl;
                if (!(optFlag & NO_HI_LIMIT)) // check if limit is real
                    highLimits.push_back(nextRec.HI_LIMIT);
                //else
                //    cout << "No PTR HighLimits for next record " << nextRec.TEST_NUM << endl;
                results.push_back({nextRec.RESULT, getResultFromFlag(nextRec.TEST_FLG)});
                nextRecord.reset();
            }

            BOOST_TEST(results.size() == testData.siteArray.size());

            testLimits(testData, lowLimits, highLimits);

            // Check the results.
            // boost::combine helps iterate over multiple arrays simultaneously
            for(auto tup : boost::combine(results, testData.siteArray))
            {
                std::pair<double,LTXC::Uxi::TestMethodResult> const & result = tup.get<0>();
                LTXC::Uxi::TestDataStructs::SiteData const & site = tup.get<1>();
                BOOST_TEST_CONTEXT("Site: " << site.siteNum)
                {
                    BOOST_TEST_REQUIRE(site.results.size() == 1);
                    BOOST_TEST_REQUIRE(result.first == site.results[0].value);
                    BOOST_TEST_REQUIRE(result.second == site.results[0].result);
                }
            }
        }
        return nextRecord;
    }

    std::shared_ptr<stdf::Record> testMPR(stdf::Reader & reader, stdf::MPR_struct const & rec, LTXC::Uxi::TestDataData const & testData)
    {
        std::shared_ptr<stdf::Record> nextRecord;

        BOOST_TEST_CONTEXT("\nMPR:\n"
            << "  rec:\n"
            << "    TEST_NUM: " << rec.TEST_NUM << "\n"
            << "  TD:\n"
            << "    resultId: " << testData.resultId << "\n")
        {
            BOOST_TEST(testData.testType == LTXC::Uxi::TestDataStructs::TestType::Parametric);
         
            // Use separate vectors for each limit so it's easy to check for scalar-ness
            std::vector<double> lowLimits, highLimits;
            unsigned long optFlag = rec.OPT_FLAG.to_ulong();
            if (!(optFlag & NO_LO_LIMIT)) // check if limit is real
                lowLimits.push_back(rec.LO_LIMIT);
            //else
            //    cout << "No MPR LowLimits for record " << rec.TEST_NUM << endl;
            if (!(optFlag & NO_HI_LIMIT)) // check if limit is real
                highLimits.push_back(rec.HI_LIMIT);
            //else
            //    cout << "No MPR HighLimits for record " << rec.TEST_NUM << endl;

            std::vector<std::vector<double>> results;
            results.push_back(std::vector<double> { rec.RTN_RSLT.begin(), rec.RTN_RSLT.end() });
            std::vector<stdf::_kxn1> resultStates;
            resultStates.push_back(rec.RTN_STAT);

            // Combine this MPR's sites
            while((nextRecord = reader.NextRecord()) && nextRecord->Type() == stdf::Record::TYPES::MPR)
            {
                auto & nextRec = nextRecord->Get<stdf::MPR_struct>();
                if (nextRec.TEST_NUM != rec.TEST_NUM)
                    break;
                BOOST_TEST_REQUIRE(rec.RTN_ICNT == nextRec.RTN_ICNT);

                unsigned long optFlag = nextRec.OPT_FLAG.to_ulong();
                if (!(optFlag & NO_LO_LIMIT)) // check if limit is real
                    lowLimits.push_back(nextRec.LO_LIMIT);
                //else
                //    cout << "No MPR LowLimits for next record " << nextRec.TEST_NUM << endl;
                if (!(optFlag & NO_HI_LIMIT)) // check if limit is real
                    highLimits.push_back(nextRec.HI_LIMIT);
                //else
                //    cout << "No MPR HighLimits for next record " << nextRec.TEST_NUM << endl;
                results.push_back(std::vector<double> { nextRec.RTN_RSLT.begin(), nextRec.RTN_RSLT.end() });
                resultStates.push_back(nextRec.RTN_STAT);

                nextRecord.reset();
            }

            testLimits(testData, lowLimits, highLimits);

            // Per site
            for(auto tup : boost::combine(results, resultStates, testData.siteArray))
            {
                std::vector<double> const & results = tup.get<0>();
                stdf::_kxn1 const & stateNibbles = tup.get<1>();
                LTXC::Uxi::TestDataStructs::SiteData const & site = tup.get<2>();

                std::vector<unsigned char> states;
                states.reserve(stateNibbles.size()*2);
                for(stdf::_n1 const & nibble : stateNibbles)
                {
                    states.push_back(nibble.first);
                    states.push_back(nibble.second);
                }
                states.resize(results.size());
                BOOST_TEST_REQUIRE(results.size() == site.results.size());

                // Per pin
                for(auto pinTup : boost::combine(results, states, site.results))
                {
                    double const & value = pinTup.get<0>();
                    unsigned char state = pinTup.get<1>();
                    LTXC::Uxi::TestDataStructs::ResultType const & result = pinTup.get<2>();

                    // Check the value
                    BOOST_TEST(value == result.value);
                    // Check the TM_RESULT
                    switch(result.result)
                    {
                    case LTXC::Uxi::TestMethodResult::Pass:
                        BOOST_TEST(state == 2);
                        break;
                    case LTXC::Uxi::TestMethodResult::Fail:
                        BOOST_TEST(state == 5);
                        break;
                    }
                }
            }
        }
        return nextRecord;
    }

    std::shared_ptr<stdf::Record> testFTR(stdf::Reader & reader, stdf::FTR_struct const & rec, LTXC::Uxi::TestDataData const & testData)
    {
        std::shared_ptr<stdf::Record> nextRecord;

        BOOST_TEST_CONTEXT("\nFTR:\n"
            << "  rec:\n"
            << "    TEST_NUM: " << rec.TEST_NUM << "\n"
            << "  TD:\n"
            << "    resultId: " << testData.resultId << "\n")
        {
            BOOST_TEST(testData.testType == LTXC::Uxi::TestDataStructs::TestType::Functional);

            std::vector<LTXC::Uxi::TestMethodResult> resultStates;
            resultStates.push_back(getResultFromFlag(rec.TEST_FLG));
            
            // Combine this FTR's sites
            while((nextRecord = reader.NextRecord()) && nextRecord->Type() == stdf::Record::TYPES::FTR)
            {
                auto & nextRec = nextRecord->Get<stdf::FTR_struct>();
                if (nextRec.TEST_NUM != rec.TEST_NUM)
                    break;
                BOOST_TEST_REQUIRE(rec.RTN_ICNT == nextRec.RTN_ICNT);
                resultStates.push_back(getResultFromFlag(nextRec.TEST_FLG));

                nextRecord.reset();
            }
            // Check the results of the FTR
            // Currently we're only doing results, not pattern data
            for(auto tup : boost::combine(resultStates, testData.siteArray))
            {
                LTXC::Uxi::TestMethodResult const & result = tup.get<0>();
                LTXC::Uxi::TestDataStructs::SiteData const & site = tup.get<1>();
                BOOST_TEST_REQUIRE(!site.results.empty());
                BOOST_TEST_REQUIRE(result == site.results.front().result);
            }
        }
        return nextRecord;
    }
}

// 0.0001% tolerance for double values. Adjust if necessary.
BOOST_AUTO_TEST_CASE(TEMSLotImm_1, * utf::tolerance( tt::fpc::percent_tolerance(0.0001) ))
{
    std::string uniqueTopic = "ExecEmulationTest/";
    uniqueTopic += RITWriterBase::GetUuid();
    uniqueTopic += "/";
    LTXC::RITdb::UT::SetTopicPrefix(uniqueTopic.c_str());
    MQTTListener mqtt { uniqueTopic };

    int slot = 4, num_td = 4;

    LTXC::Uipc::LocalServer programServer;
    programServer.serve(LTXC::Uxi::getProgramEventsPublisher(), "Uxi::ProgramEventsPublisher");
    programServer.publishService("ExecEmulationTestProgramServer");

    std::string testerName = (getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "");
    LTXC::Uipc::RemoteServer uiiServer {testerName, "ExecEmulationTestProgramServer"};
    LTXC::Uxi::ProgramEventsPublisher publisher(uiiServer, "Uxi::ProgramEventsPublisher");

    auto cbObjPtr = std::make_shared<TEMSCallbacks>(num_td);
    auto & cbObj = *cbObjPtr;
    LTXC::Uipc::LocalServer localServer;
    localServer.serve(cbObjPtr);
    publisher.subscribe(LTXC::Uxi::ProgramEventType::StartOfTest, cbObj);
    publisher.subscribe(LTXC::Uxi::ProgramEventType::EndOfTest, cbObj);
    publisher.subscribe(LTXC::Uxi::ProgramEventType::TestData, cbObj);

    std::cout << "Start of Test " << boost::unit_test::framework::current_test_case().p_name << std::endl;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "STDFV4", false, true, true, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "TEMS", "Lot", "Imm", true, 1, 1);
    EV_CURTP -> SetNextSerial(1);
    EmulateLot(num_td);

    // Wait for all the tests to be ran
    std::unique_lock<std::mutex> lock(cbObj.mtx);
    cbObj.cv.wait(lock, [&cbObj](){ return cbObj.done; });

    namespace fs = boost::filesystem;

    fs::path stdfFile = fs::path(DLOG_FILES_DIR) / (filenames[0].second + ".stdf");

    // Test limit struct, test group, and pin names
    auto testLSTGPinNames = [](LTXC::Uxi::TestDataData const & data){
        auto & val = testIdToNameMap[data.resultId];
        BOOST_TEST(data.limitStructName == val.first);
        BOOST_TEST(data.testGroupName == val.second);
        BOOST_TEST(data.pinNames == testIdToPinNames[data.resultId]);
    };

    stdf::Reader reader { stdfFile.string() };
    std::shared_ptr<stdf::Record> nextRecord;
    while(!reader.eof())
    {
        std::shared_ptr<stdf::Record> recPtr;
        if (nextRecord)
            recPtr = std::move(nextRecord);
        else
            recPtr = reader.NextRecord();

        auto & record = *recPtr;
        
        typedef stdf::Record::TYPES TYPES;

        // Certain records have values that change, like times, so we clear them here to ignore them.
        switch (record.Type())
        {
            case TYPES::FTR:
            {
                // Each FTR is a single site with a single result, so we process the first then collect the rest
                // of the sites. This data is then compared to the TestData from the Uxi event.
                auto rec = record.Get<stdf::FTR_struct>();
                //if (rec.TEST_NUM != 9001000)
                    //continue;
                auto it = cbObj.dataMap.find(rec.TEST_NUM);
                BOOST_REQUIRE(it != cbObj.dataMap.end());
                BOOST_REQUIRE(!it->second.empty());
                auto & testData = it->second.front();
                testLSTGPinNames(testData);

                nextRecord = testFTR(reader, rec, testData);

                // Remove the test from the queue for this test id
                it->second.pop();
                break;
            }
            case TYPES::MPR:
            {
                // Each MPR is a single site with multiple values, so we process the first then collect the rest
                // of the sites. This data is then compared to the TestData from the Uxi event.
                auto rec = record.Get<stdf::MPR_struct>();
                //if (rec.TEST_NUM != 9001000)
                    //continue;
                auto it = cbObj.dataMap.find(rec.TEST_NUM);
                BOOST_REQUIRE(it != cbObj.dataMap.end());
                BOOST_REQUIRE(!it->second.empty());
                auto & testData = it->second.front();
                testLSTGPinNames(testData);

                nextRecord = testMPR(reader, rec, testData);

                // Remove the test from the queue for this test id
                it->second.pop();
                break;
            }
            case TYPES::PTR:
            {
                // Each PTR is a single site, so we process the first then collect the rest
                // of the sites. This data is then compared to the TestData from the Uxi event.
                auto rec = record.Get<stdf::PTR_struct>();
                //if (rec.TEST_NUM != 9001000)
                    //continue;
                auto it = cbObj.dataMap.find(rec.TEST_NUM);
                BOOST_REQUIRE(it != cbObj.dataMap.end());
                BOOST_REQUIRE(!it->second.empty());
                auto & testData = it->second.front();
                testLSTGPinNames(testData);

                nextRecord = testPTR(reader, rec, testData);

                // Remove the test from the queue for this test id
                it->second.pop();
                break;
            }
            default: break;
        }
    }
    ClearDlogSetup();
}

BOOST_AUTO_TEST_CASE(TestCellIdentity)
{
    std::cout << "Start of Test " << boost::unit_test::framework::current_test_case().p_name << std::endl;
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("FACILITY_ID") == "COHU");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("FLOOR_ID") == "MILPITAS");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("CELL_ID") == "COHU_MILPITAS_TC11");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("CELL_NAME") == "TestCell11");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("COUNTRY") == "USA");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("STATE") == "CA");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("CITY") == "Milpitas");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("ADDRESS") == "880 N McCarthy Blvd #100");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("LATITUDE") == UTL_VOID);
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("LONGITUDE") == UTL_VOID);
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("BUILDING") == UTL_VOID);
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("FLOOR") == UTL_VOID);
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("USERFIELD1") == "UserField1");
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("USERFIELD2") == UTL_VOID);
    BOOST_TEST(DatalogBaseUserData::GetCellIdentityField("USERFIELD3") == "UserField3");
    std::cout << "End of Test " << boost::unit_test::framework::current_test_case().p_name << std::endl;
}

BOOST_AUTO_TEST_SUITE_END()

// Setup for tests:

#include "classlib/tester.hxx"

bool SetupForTests()
{
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Sites128", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("Setup1");
        if (setup != NULL) {
            setup->ClearPatterns(); // causes PatternTranslate to happen
            ((BaseSymbol *)setup)->ExecPrep();
            setup->RegisterPatSetup();
            int cid = ev_RunTime.GetLastSpecCxt();
            setup->LoadTiming();
            setup->EvaluatePatternExecs();
        }

        EV_CURTP -> SetShift("1");
        EV_CURTP -> SetUser("build");
        EV_CURTP -> SetLotDesc("Datalog Emulation Bench");
        EV_CURTP -> SetUser("build");
        EV_CURTP -> SetProdId("EM1");
        EV_CURTP -> SetFabId("FID1");
        EV_CURTP -> SetLotId("1");
        EV_CURTP -> SetSublotId("1");
        EV_CURTP -> SetPHId("1");

        char filename[1024];
        sprintf(filename, "/vobs/objects/datalog/unit_test/emulate/local_methods/%s/libut_local_methods.un.so", evx_arch_name());
        void *fptr = dlopen(filename, RTLD_NOW);
        if (fptr == NULL) {
            std::cout << "Error! fptr == NULL:" << std::endl;
            char *err_str = dlerror();
            if (err_str != NULL)
                std::cout << "   error string: " << err_str << std::endl;
        }
        UTL_MidData::InstallTableIntoSharedMemory();
        setTestCellIdentityPath("TestCellIdentity1.xml");	// unit test back door for having a local version of TestCellIdentity.xml
    }

    {
        // Clean up old dlog files
        namespace fs = boost::filesystem;
        fs::path dlogDir = DLOG_FILES_DIR;
        if (fs::exists(dlogDir))
            fs::remove_all(dlogDir);
        fs::create_directories(dlogDir);
    }

    const char *load_time = tr_gettime();
    EV_CURTP -> SetOpTime(load_time);
    return true;
}

void UTLoadDrivers();
void UTLoadApplicationLibraries();
bool PresetupPattern()
{
    CompilePatterns("ExecEmulation.una", "GX");

    UTLoadDrivers();
    UTLoadApplicationLibraries();
    return true;
}


RUN_TESTS_UNO_WITH_SETUP("ExecEmulation.una", PresetupPattern, SetupForTests)
