#include <boost/test/unit_test.hpp>
#include <iostream>
#include <fstream>
#include "UipcInterfaces.h"
#include "ubi/LimitTableInterface.h"

using namespace std;
using namespace LTXC::UBI;

namespace {
    void TestGroup1(const LimitGroup &group)
    {
        BOOST_CHECK_EQUAL("DC Tests", group.Name);
        const vector<LimitStruct> &limits = group.Limits;
        BOOST_CHECK_EQUAL(2, limits.size());

        { // Limit 20
        const LimitStruct &limit = limits[0];
        BOOST_CHECK_EQUAL(20,                                      limit.TestNumber);
        BOOST_CHECK_EQUAL("NAME20",                                limit.Name);
        BOOST_CHECK_EQUAL("uA",                                    limit.Units);
        BOOST_CHECK_EQUAL("IccLeak",                               limit.DlogText);
        BOOST_CHECK_EQUAL((int)LimitIncrementType::INC_BY_TESTNUM, (int)limit.IncrementBy);
        BOOST_CHECK_EQUAL(false,                                   limit.ArrayEnd);
        BOOST_CHECK_EQUAL("1.0",                                   limit.SimValue.Expr);
        BOOST_CHECK_EQUAL("0.0",                                   limit.QALimitSet.LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                   limit.QALimitSet.HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limit.QALimitSet.Bin.Name);
        BOOST_CHECK_EQUAL(true,                                    limit.SkippingEnable);
        BOOST_CHECK_EQUAL(true,                                    limit.SamplingEnable);
        BOOST_CHECK_EQUAL(100,                                     limit.SamplingStartAfter);
        BOOST_CHECK_EQUAL(10,                                      limit.SamplingInterval);

        const vector<LimitSet> &limitsets = limit.LimitSets;
        BOOST_CHECK_EQUAL(2,                                       limitsets.size());
        BOOST_CHECK_EQUAL("-3.0",                                  limitsets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("8.5",                                   limitsets[0].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limitsets[0].Bin.Name);
        BOOST_CHECK_EQUAL("-1.0",                                  limitsets[1].LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.5",                                   limitsets[1].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limitsets[1].Bin.Name);
        }

        { // Limit 21
        const LimitStruct &limit = limits[1];
        BOOST_CHECK_EQUAL(21,                                      limit.TestNumber);
        BOOST_CHECK_EQUAL(true,                                    limit.Name.empty());
        BOOST_CHECK_EQUAL("mA",                                    limit.Units);
        BOOST_CHECK_EQUAL("IccNom",                                limit.DlogText);
        BOOST_CHECK_EQUAL((int)LimitIncrementType::INC_BY_TESTNUM, (int)limit.IncrementBy);
        BOOST_CHECK_EQUAL(false,                                   limit.ArrayEnd);
        BOOST_CHECK_EQUAL("100.0",                                 limit.SimValue.Expr);
        BOOST_CHECK_EQUAL("0.0",                                   limit.QALimitSet.LowLimit.Expr);
        BOOST_CHECK_EQUAL("250.0",                                 limit.QALimitSet.HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limit.QALimitSet.Bin.Name);
        BOOST_CHECK_EQUAL(true,                                    limit.SkippingEnable);
        BOOST_CHECK_EQUAL(false,                                   limit.SamplingEnable);
        BOOST_CHECK_EQUAL(-1,                                      limit.SamplingStartAfter);
        BOOST_CHECK_EQUAL(-1,                                      limit.SamplingInterval);

        const vector<LimitSet> &limitsets = limit.LimitSets;
        BOOST_CHECK_EQUAL(2,                                       limitsets.size());
        BOOST_CHECK_EQUAL("0.0",                                   limitsets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("800.0",                                 limitsets[0].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limitsets[0].Bin.Name);
        BOOST_CHECK_EQUAL("0.0",                                   limitsets[1].LowLimit.Expr);
        BOOST_CHECK_EQUAL("200.0",                                 limitsets[1].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limitsets[1].Bin.Name);
        }
    }

    void TestGroup2(const LimitGroup &group)
    {
        BOOST_CHECK_EQUAL("IF Cal", group.Name);
        const vector<LimitStruct> &limits = group.Limits;
        BOOST_CHECK_EQUAL(2, limits.size());

        { // Limit 20001
        const LimitStruct &limit = limits[0];
        BOOST_CHECK_EQUAL(20001,                                       limit.TestNumber);
        BOOST_CHECK_EQUAL(true,                                        limit.Name.empty());
        BOOST_CHECK_EQUAL(true,                                        limit.Units.empty());
        BOOST_CHECK_EQUAL("IF_1M_low_min",                             limit.DlogText);
        BOOST_CHECK_EQUAL((int)LimitIncrementType::NO_INC,             (int)limit.IncrementBy);
        BOOST_CHECK_EQUAL(false,                                       limit.ArrayEnd);
        BOOST_CHECK_EQUAL(true,                                        limit.SimValue.Expr.empty());
        BOOST_CHECK_EQUAL("-1.0",                                      limit.QALimitSet.LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                       limit.QALimitSet.HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                     limit.QALimitSet.Bin.Name);
        BOOST_CHECK_EQUAL(false,                                       limit.SkippingEnable);
        BOOST_CHECK_EQUAL(true,                                        limit.SamplingEnable);
        BOOST_CHECK_EQUAL(1000,                                        limit.SamplingStartAfter);
        BOOST_CHECK_EQUAL(100,                                         limit.SamplingInterval);

        const vector<LimitSet> &limitsets = limit.LimitSets;
        BOOST_CHECK_EQUAL(2,                                           limitsets.size());
        BOOST_CHECK_EQUAL("-4.0",                                      limitsets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("4.0",                                       limitsets[0].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_101",                                   limitsets[0].Bin.Name);
        BOOST_CHECK_EQUAL("-2.0",                                      limitsets[1].LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                       limitsets[1].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_101",                                   limitsets[1].Bin.Name);
        }

        { // Limit 20002
        const LimitStruct &limit = limits[1];
        BOOST_CHECK_EQUAL(20002,                                       limit.TestNumber);
        BOOST_CHECK_EQUAL(true,                                        limit.Name.empty());
        BOOST_CHECK_EQUAL(true,                                        limit.Units.empty());
        BOOST_CHECK_EQUAL("IF_1M_low_max",                             limit.DlogText);
        BOOST_CHECK_EQUAL((int)LimitIncrementType::INC_BY_LIMITSTRUCT, (int)limit.IncrementBy);
        BOOST_CHECK_EQUAL(true,                                        limit.ArrayEnd);
        BOOST_CHECK_EQUAL(true,                                        limit.SimValue.Expr.empty());
        BOOST_CHECK_EQUAL("-1.0",                                      limit.QALimitSet.LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                       limit.QALimitSet.HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                     limit.QALimitSet.Bin.Name);
        BOOST_CHECK_EQUAL(false,                                       limit.SkippingEnable);
        BOOST_CHECK_EQUAL(false,                                       limit.SamplingEnable);
        BOOST_CHECK_EQUAL(-1,                                          limit.SamplingStartAfter);
        BOOST_CHECK_EQUAL(-1,                                          limit.SamplingInterval);

        const vector<LimitSet> &limitsets = limit.LimitSets;
        BOOST_CHECK_EQUAL(2,                                           limitsets.size());
        BOOST_CHECK_EQUAL("-4.0",                                      limitsets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("4.0",                                       limitsets[0].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_101",                                   limitsets[0].Bin.Name);
        BOOST_CHECK_EQUAL("-2.0",                                      limitsets[1].LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                       limitsets[1].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_101",                                   limitsets[1].Bin.Name);
        }
    }

    void TestColumnTypes(const vector<LimitColumn> &columns)
    {
        const int NA = -1;
        BOOST_CHECK_EQUAL(20,                                      columns.size());
        BOOST_CHECK_EQUAL((int)LimitColumnType::TESTNUM,           (int)columns[0].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[0].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::LOWLIMIT,          (int)columns[1].Type);
        BOOST_CHECK_EQUAL(0,                                       columns[1].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::HIGHLIMIT,         (int)columns[2].Type);
        BOOST_CHECK_EQUAL(0,                                       columns[2].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::UNITS,             (int)columns[3].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[3].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::DLOGTEXT,          (int)columns[4].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[4].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::BIN,               (int)columns[5].Type);
        BOOST_CHECK_EQUAL(0,                                       columns[5].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::LOWLIMIT,          (int)columns[6].Type);
        BOOST_CHECK_EQUAL(1,                                       columns[6].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::HIGHLIMIT,         (int)columns[7].Type);
        BOOST_CHECK_EQUAL(1,                                       columns[7].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::BIN,               (int)columns[8].Type);
        BOOST_CHECK_EQUAL(1,                                       columns[8].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::QA_LOWLIMIT,       (int)columns[9].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[9].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::QA_HIGHLIMIT,      (int)columns[10].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[10].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::QA_BIN,            (int)columns[11].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[11].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::SKIP_ENABLE,       (int)columns[12].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[12].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::SAMPLE_ENABLE,     (int)columns[13].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[13].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::SAMPLE_STARTAFTER, (int)columns[14].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[14].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::SAMPLE_INTERVAL,   (int)columns[15].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[15].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::SIMVALUE,          (int)columns[16].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[16].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::NAME,              (int)columns[17].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[17].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::INCREMENTBY,       (int)columns[18].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[18].LimitSetId);
        BOOST_CHECK_EQUAL((int)LimitColumnType::ARRAYEND,          (int)columns[19].Type);
        BOOST_CHECK_EQUAL(NA,                                      columns[19].LimitSetId);
    }

    void TestHeader(const LimitFileHeader &header)
    {
        BOOST_CHECK_EQUAL("Test Limit File",                      header.Name);
        BOOST_CHECK_EQUAL("QA",                                   header.FileType);
        BOOST_CHECK_EQUAL("Rev10",                                header.Revision);
        BOOST_CHECK_EQUAL("21-Aug-2018",                          header.Date);
        BOOST_CHECK_EQUAL("This file contains \"limits\" for...\nMultiple lines", header.Comment);
        BOOST_CHECK_EQUAL(true,                                   header.QAEnable);
        BOOST_CHECK_EQUAL("QAFlow",                               header.QASubFlow.DisplayName);
        BOOST_CHECK_EQUAL("GoodDUT",                              header.QABin.Name);
        BOOST_CHECK_EQUAL("BadDUT",                               header.QASampleBin.Name);
        BOOST_CHECK_EQUAL(100,                                    header.QAStartAfter);
        BOOST_CHECK_EQUAL(1000,                                   header.QAInterval);
        BOOST_CHECK_EQUAL(100,                                    header.QAStopAfter);
        BOOST_CHECK_EQUAL(10,                                     header.QARetestCount);
        BOOST_CHECK_EQUAL(true,                                   header.QAKeepProductionPassBin);
        BOOST_CHECK_EQUAL(true,                                   header.QALimitsRequired);
        BOOST_CHECK_EQUAL(true,                                   header.DowngradingEnable);
        BOOST_CHECK_EQUAL(true,                                   header.SkippingEnable);
        BOOST_CHECK_EQUAL(true,                                   header.SamplingEnable);
        BOOST_CHECK_EQUAL((int)LimitBinPriority::EXECUTION_ORDER, (int)header.BinPriority);
    }

    void TestGroups(UBILimitTable &limitTable)
    {
        limitTable.SetGroupName(1, "DC Group");
        limitTable.StartNewGroup(1, 1, "Group2");
        limitTable.InsertGroup(3, "Group3");
        limitTable.InsertRow(3, 0);

        AllLimitTableData allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL(5,          allData.Groups.size());
        BOOST_CHECK_EQUAL(true,       allData.Groups[0].Name.empty());
        BOOST_CHECK_EQUAL(0,          allData.Groups[0].Limits.size());
        BOOST_CHECK_EQUAL("DC Group", allData.Groups[1].Name);
        BOOST_CHECK_EQUAL(1,          allData.Groups[1].Limits.size());
        BOOST_CHECK_EQUAL("Group2",   allData.Groups[2].Name);
        BOOST_CHECK_EQUAL(1,          allData.Groups[2].Limits.size());
        BOOST_CHECK_EQUAL("Group3",   allData.Groups[3].Name);
        BOOST_CHECK_EQUAL(1,          allData.Groups[3].Limits.size());
        BOOST_CHECK_EQUAL("IF Cal",   allData.Groups[4].Name);
        BOOST_CHECK_EQUAL(2,          allData.Groups[4].Limits.size());

        limitTable.DeleteRow(3, 0);
        limitTable.DeleteGroup(2);

        allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL(4,          allData.Groups.size());
        BOOST_CHECK_EQUAL(true,       allData.Groups[0].Name.empty());
        BOOST_CHECK_EQUAL(1,          allData.Groups[0].Limits.size());
        BOOST_CHECK_EQUAL("DC Group", allData.Groups[1].Name);
        BOOST_CHECK_EQUAL(1,          allData.Groups[1].Limits.size());
        BOOST_CHECK_EQUAL("Group3",   allData.Groups[2].Name);
        BOOST_CHECK_EQUAL(0,          allData.Groups[2].Limits.size());
        BOOST_CHECK_EQUAL("IF Cal",   allData.Groups[3].Name);
        BOOST_CHECK_EQUAL(2,          allData.Groups[3].Limits.size());
    }

    void TestDefault(UBILimitTable &limitTable)
    {
        AllLimitTableData allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL(200,   allData.LimitDefault.SamplingStartAfter);
        BOOST_CHECK_EQUAL(20,    allData.LimitDefault.SamplingInterval);
        BOOST_CHECK_EQUAL("0.0", allData.LimitDefault.SimValue.Expr);

        // change default
        int grp = -1; // default
        limitTable.SetSamplingStartAfter(grp, 0, 220);
        limitTable.SetSamplingInterval(grp, 0, 22);
        limitTable.SetSimValue(grp, 0, "1.0");

        // check default
        allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL(220,   allData.LimitDefault.SamplingStartAfter);
        BOOST_CHECK_EQUAL(22,    allData.LimitDefault.SamplingInterval);
        BOOST_CHECK_EQUAL("1.0", allData.LimitDefault.SimValue.Expr);
    }

    void SetHeader(UBILimitTable &limitTable, UBISubFlow &qaflow, UBIBin &bin4, UBIBin &bin101)
    {
        limitTable.SetFileHeaderName("new header");
        limitTable.SetFileHeaderFileType("new type");
        limitTable.SetFileHeaderRevision("Rev13");
        limitTable.SetFileHeaderDate("08/21/2018");
        limitTable.SetFileHeaderComment("new header comment");
        limitTable.SetFileHeaderQAEnable(true);
        limitTable.SetFileHeaderQAStartAfter(200);
        limitTable.SetFileHeaderQAInterval(20);
        limitTable.SetFileHeaderQAStopAfter(300);
        limitTable.SetFileHeaderQARetestCount(13);
        limitTable.SetFileHeaderQAKeepProductionPassBin(true);
        limitTable.SetFileHeaderQALimitsRequired(true);
        limitTable.SetFileHeaderDowngradingEnable(true);
        limitTable.SetFileHeaderSkippingEnable(true);
        limitTable.SetFileHeaderSamplingEnable(true);
        limitTable.SetFileHeaderBinPriority(LimitBinPriority::SOFT_BIN);
        limitTable.SetFileHeaderQASubFlow(qaflow);
        limitTable.SetFileHeaderQABin(bin4);
        limitTable.SetFileHeaderQASampleBin(bin101);
    }

    void TestNewHeader(const LimitFileHeader &header)
    {
        BOOST_CHECK_EQUAL("new header",                    header.Name);
        BOOST_CHECK_EQUAL("new type",                      header.FileType);
        BOOST_CHECK_EQUAL("Rev13",                         header.Revision);
        BOOST_CHECK_EQUAL("08/21/2018",                    header.Date);
        BOOST_CHECK_EQUAL("new header comment",            header.Comment);
        BOOST_CHECK_EQUAL(true,                            header.QAEnable);
        BOOST_CHECK_EQUAL("QAFlow",                        header.QASubFlow.DisplayName);
        BOOST_CHECK_EQUAL("Bin_4",                         header.QABin.Name);
        BOOST_CHECK_EQUAL("Bin_101",                       header.QASampleBin.Name);
        BOOST_CHECK_EQUAL(200,                             header.QAStartAfter);
        BOOST_CHECK_EQUAL(20,                              header.QAInterval);
        BOOST_CHECK_EQUAL(300,                             header.QAStopAfter);
        BOOST_CHECK_EQUAL(13,                              header.QARetestCount);
        BOOST_CHECK_EQUAL(true,                            header.QAKeepProductionPassBin);
        BOOST_CHECK_EQUAL(true,                            header.QALimitsRequired);
        BOOST_CHECK_EQUAL(true,                            header.DowngradingEnable);
        BOOST_CHECK_EQUAL(true,                            header.SkippingEnable);
        BOOST_CHECK_EQUAL(true,                            header.SamplingEnable);
        BOOST_CHECK_EQUAL((int)LimitBinPriority::SOFT_BIN, (int)header.BinPriority);
    }

    void SetLimitStruct(UBILimitTable &limitTable, UBIBin &bin4, UBIBin &bin101)
    {
        int grp = 0;
        int row = 0;
        limitTable.SetTestNumber        (grp, row, 30);
        limitTable.SetName              (grp, row, "NewName");
        limitTable.SetUnits             (grp, row, "V");
        limitTable.SetDlogText          (grp, row, "new dlog");
        limitTable.SetIncrementBy       (grp, row, LimitIncrementType::INC_BY_TESTNUM);
        limitTable.SetArrayEnd          (grp, row, true);
        limitTable.SetSimValue          (grp, row, "1.0");
        limitTable.SetSkippingEnable    (grp, row, true);
        limitTable.SetSamplingEnable    (grp, row, true);
        limitTable.SetSamplingStartAfter(grp, row, 300);
        limitTable.SetSamplingInterval  (grp, row, 30);
        limitTable.SetQALowLimit        (grp, row, "0.0");
        limitTable.SetQAHighLimit       (grp, row, "2.0");
        limitTable.SetQABin             (grp, row, bin4);
        limitTable.SetLowLimit          (grp, row, 0, "0.5");
        limitTable.SetHighLimit         (grp, row, 0, "2.5");
        limitTable.SetBin               (grp, row, 0, bin101);
    }

    void TestNewLimitStruct(const LimitGroup &group)
    {
        BOOST_CHECK(group.Name.empty());
        const vector<LimitStruct> &limits = group.Limits;
        BOOST_CHECK_EQUAL(1, limits.size());

        const LimitStruct &limit = limits[0];
        BOOST_CHECK_EQUAL(30,                                      limit.TestNumber);
        BOOST_CHECK_EQUAL("NewName",                               limit.Name);
        BOOST_CHECK_EQUAL("V",                                     limit.Units);
        BOOST_CHECK_EQUAL("new dlog",                              limit.DlogText);
        BOOST_CHECK_EQUAL((int)LimitIncrementType::INC_BY_TESTNUM, (int)limit.IncrementBy);
        BOOST_CHECK_EQUAL(true,                                    limit.ArrayEnd);
        BOOST_CHECK_EQUAL("1.0",                                   limit.SimValue.Expr);
        BOOST_CHECK_EQUAL("0.0",                                   limit.QALimitSet.LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.0",                                   limit.QALimitSet.HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_4",                                 limit.QALimitSet.Bin.Name);
        BOOST_CHECK_EQUAL(true,                                    limit.SkippingEnable);
        BOOST_CHECK_EQUAL(true,                                    limit.SamplingEnable);
        BOOST_CHECK_EQUAL(300,                                     limit.SamplingStartAfter);
        BOOST_CHECK_EQUAL(30,                                      limit.SamplingInterval);

        const vector<LimitSet> &limitsets = limit.LimitSets;
        BOOST_CHECK_EQUAL(1,                                       limitsets.size());
        BOOST_CHECK_EQUAL("0.5",                                   limitsets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("2.5",                                   limitsets[0].HighLimit.Expr);
        BOOST_CHECK_EQUAL("Bin_101",                               limitsets[0].Bin.Name);
    }

    void TestSet(UBILimitTable &limitTable, UBIBaseSymbolLookup &lookup)
    {
        UBIBin bin4       = static_cast<UBIBin>(lookup.LookupBaseSymbol("Bin_4", UBIBin::uipcClassId));
        BOOST_CHECK_EQUAL("Bin_4", bin4.GetName());
        UBIBin bin101     = static_cast<UBIBin>(lookup.LookupBaseSymbol("Bin_101", UBIBin::uipcClassId));
        BOOST_CHECK_EQUAL("Bin_101", bin101.GetName());
        UBISubFlow qaflow = static_cast<UBISubFlow>(lookup.LookupBaseSymbol("QAFlow__0", UBISubFlow::uipcClassId));
        BOOST_CHECK_EQUAL("QAFlow__0", qaflow.GetName());

        // set new values
        SetLimitStruct(limitTable, bin4, bin101);
        SetHeader(limitTable, qaflow, bin4, bin101);

        // check new values
        AllLimitTableData allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL(1, allData.Groups.size());
        TestNewHeader(allData.FileHeader);
        TestNewLimitStruct(allData.Groups[0]);
    }

    void TestClear(UBILimitTable &limitTable)
    {
        limitTable.ClearQABin(0, 0);
        limitTable.ClearBin(0, 0, 0);
        limitTable.ClearFileHeaderQASubFlow();
        limitTable.ClearFileHeaderQABin();
        limitTable.ClearFileHeaderQASampleBin();

        AllLimitTableData allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK(allData.Groups[0].Limits[0].QALimitSet.Bin.Name.empty());
        BOOST_CHECK(allData.Groups[0].Limits[0].LimitSets[0].Bin.Name.empty());
        BOOST_CHECK(allData.FileHeader.QASubFlow.Name.empty());
        BOOST_CHECK(allData.FileHeader.QABin.Name.empty());
        BOOST_CHECK(allData.FileHeader.QASampleBin.Name.empty());
    }

    void TestCSVFileAndColumns(UBILimitTable &limitTable)
    {
        limitTable.SetCSVFile("limit2.csv");
        limitTable.LoadCSVFile();
        limitTable.SaveCSVFile("save.csv");

        AllLimitTableData allData = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL("limit2.csv", allData.CSVFile);
        BOOST_CHECK_EQUAL(1,            allData.Groups.size());
        BOOST_CHECK_EQUAL(1,            allData.Groups[0].Limits.size());
        BOOST_CHECK_EQUAL(111,          allData.Groups[0].Limits[0].TestNumber);
        BOOST_CHECK_EQUAL("-1.0",       allData.Groups[0].Limits[0].LimitSets[0].LowLimit.Expr);
        BOOST_CHECK_EQUAL("1.0",        allData.Groups[0].Limits[0].LimitSets[0].HighLimit.Expr);

        // test columns
        BOOST_CHECK_EQUAL(10, allData.Columns.size());
        limitTable.SetFileHeaderDowngradingEnable(true); // for multi limitsets
        limitTable.AddLimitSet();     // 3 cols
        limitTable.AddQALimitSet();   // 3 cols
        limitTable.AddSkippingCol();  // 1 col
        limitTable.AddSamplingCols(); // 3 cols
        BOOST_CHECK_EQUAL(20, limitTable.GetData(GetDataContext()).Columns.size());
    }
}

void UBILimitTableTest()
{
    try
    {
        UBIBaseSymbolLookup &lookup = UipcInterfaces::instance().baseSymbolLookup();
        BOOST_CHECK_EQUAL("LimitTable", lookup.GetBaseSymbolTypeName(UBILimitTable::uipcClassId));

        vector<UBIReference> limitTables = lookup.GetBaseSymbolList(UBILimitTable::uipcClassId);
        BOOST_CHECK_EQUAL(2,             limitTables.size());
        BOOST_CHECK_EQUAL("LimitTable1", limitTables[0].Name);
        BOOST_CHECK_EQUAL("LimitTable2", limitTables[1].Name);

        // LimitTable1
        UBILimitTable     limitTable = static_cast<UBILimitTable>(limitTables[0].Object);
        AllLimitTableData allData    = limitTable.GetData(GetDataContext());
        BOOST_CHECK_EQUAL("limit.csv", allData.CSVFile);

        vector<LimitGroup> &groups = allData.Groups;
        BOOST_CHECK_EQUAL(3, groups.size());
        BOOST_CHECK(groups[0].Name.empty());  // no name group
        BOOST_CHECK(groups[0].Limits.empty());

        TestGroup1(groups[1]);
        TestGroup2(groups[2]);

        TestColumnTypes(allData.Columns);
        TestHeader(allData.FileHeader);
        TestGroups(limitTable);

        // LimitTable2
        UBILimitTable limitTable2 = static_cast<UBILimitTable>(limitTables[1].Object);
        TestDefault(limitTable2);
        TestSet(limitTable2, lookup);
        TestClear(limitTable2);
        TestCSVFileAndColumns(limitTable2);
    }
    catch (exception& e)
    {
        BOOST_ERROR(e.what());
    }
}
