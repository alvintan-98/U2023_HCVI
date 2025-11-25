////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <NewFlow.hxx>

#include "unit_test/LtxSutMacros.h"
#include "Unison.h"

//------------------------------------------------------------------------------
void SetFlowContextVars(bool state)
{
    EVO_Flow::DoingOnLoadFlow = (state) ? TRUE : FALSE;
}

//------------------------------------------------------------------------------

namespace {
  LimitStruct Limit10(10);
  LimitStruct Limit200(200);
  LimitTable  LimitTbl1("LimitTable_1");
}

//-----------------------------------------------------------------------------
TEST(Get)
{
  CHECK(LimitTbl1.Valid());
  LimitTable limitTable = LimitTbl1;
  CHECK(limitTable.Valid());
  CHECK_EQUAL(6, limitTable.GetNumberOfLimits());

  LimitHeaderInfo headerInfo(limitTable.GetHeaderInfo());
  CHECK_EQUAL("FileHeader Name",      headerInfo.Name);
  CHECK_EQUAL("FileHeader LimitType", headerInfo.FileType);
  CHECK_EQUAL("Revision 1.0",         headerInfo.Revision);
  CHECK_EQUAL("Sep 1, 2010",          headerInfo.Date);
  CHECK_EQUAL("FileHeader Comment",   headerInfo.Comment);

  FlowControlInfo ctrlInfo(limitTable.GetFlowControlInfo());
  CHECK_EQUAL(false,                    ctrlInfo.QAEnable);
  CHECK_EQUAL(UTL_VOID,                 ctrlInfo.QASubFlow);
  CHECK_EQUAL(UTL_VOID,                 ctrlInfo.QADefaultBin);
  CHECK_EQUAL(UTL_VOID,                 ctrlInfo.QAStartAfter);
  CHECK_EQUAL(UTL_VOID,                 ctrlInfo.QAInterval);
  CHECK_EQUAL(UTL_VOID,                 ctrlInfo.QAStopAfter);
  CHECK_EQUAL(0,                        ctrlInfo.QARetestCount);
  CHECK_EQUAL(true,                     ctrlInfo.QAKeepProductionPassBin);
  CHECK_EQUAL(EXECUTION_ORDER_PRIORITY, ctrlInfo.Priority);
  CHECK_EQUAL(false,                    ctrlInfo.SamplingEnable);
  CHECK_EQUAL(false,                    ctrlInfo.SkippingEnable);
}

//-----------------------------------------------------------------------------
TEST(Set)
{
  LimitTable limitTable("LimitTable_1");
  CHECK(limitTable.Valid());
  unsigned int tc = limitTable.GetTransactionCount();
  CHECK(limitTable.SetFileName("limit.csv"));
  CHECK_EQUAL(tc+1, limitTable.GetTransactionCount());
  CHECK_EQUAL("limit.csv", limitTable.GetFileName());
  CHECK(!limitTable.SetFileName(UTL_VOID));
  CHECK_EQUAL(tc+2, limitTable.GetTransactionCount());
  CHECK_EQUAL("", limitTable.GetFileName());

  CHECK_EQUAL(0, limitTable.AddLimitGroup("NewGroup"));
  CHECK_EQUAL(1, limitTable.AddLimitGroup("LimitGrp_1"));
  CHECK_EQUAL(tc+2, limitTable.GetTransactionCount());

  LimitHeaderInfo headerInfo;
  headerInfo.Name     = "New Name";
  headerInfo.Revision = "R2.0";
  headerInfo.Date     = "30-Sep-2010";
  tc = limitTable.GetTransactionCount();
  limitTable.SetHeaderInfo(headerInfo);
  CHECK(limitTable.GetTransactionCount() > tc);

  FlowControlInfo ctrlInfo;
  ctrlInfo.QAEnable                = false;
  ctrlInfo.QADefaultBin            = Bin("BadDUT");
  ctrlInfo.QASampleBin             = Bin("GoodDUT");
  ctrlInfo.QAStartAfter            = 10;
  ctrlInfo.QAInterval              = 5;
  ctrlInfo.QAStopAfter             = 4;
  ctrlInfo.QARetestCount           = 10;
  ctrlInfo.QAKeepProductionPassBin = false;
  ctrlInfo.Priority                = SOFT_BIN_PRIORITY;
  ctrlInfo.SamplingEnable          = true;
  ctrlInfo.SkippingEnable          = true;
  tc = limitTable.GetTransactionCount();
  limitTable.SetFlowControlInfo(ctrlInfo);
  CHECK(limitTable.GetTransactionCount() > tc);

  LimitHeaderInfo newHeaderInfo = limitTable.GetHeaderInfo();
  CHECK_EQUAL(headerInfo.Name,     newHeaderInfo.Name);
  CHECK_EQUAL(headerInfo.FileType, newHeaderInfo.FileType);
  CHECK_EQUAL(headerInfo.Revision, newHeaderInfo.Revision);
  CHECK_EQUAL(headerInfo.Date,     newHeaderInfo.Date);
  CHECK_EQUAL(headerInfo.Comment,  newHeaderInfo.Comment);

  CHECK_EQUAL(false, limitTable.GetQASampleAllSites());
  tc = limitTable.GetTransactionCount();
  limitTable.SetQASampleAllSites(true);
  CHECK_EQUAL(true, limitTable.GetQASampleAllSites());
  CHECK(limitTable.GetTransactionCount() > tc);

  FlowControlInfo newCtrlInfo = limitTable.GetFlowControlInfo();
  CHECK_EQUAL(ctrlInfo.QAEnable,                newCtrlInfo.QAEnable);
  CHECK_EQUAL(ctrlInfo.QASubFlow,               newCtrlInfo.QASubFlow);
  CHECK_EQUAL(ctrlInfo.QADefaultBin,            newCtrlInfo.QADefaultBin);
  CHECK_EQUAL(ctrlInfo.QASampleBin,             newCtrlInfo.QASampleBin);
  CHECK_EQUAL(ctrlInfo.QAStartAfter,            newCtrlInfo.QAStartAfter);
  CHECK_EQUAL(ctrlInfo.QAInterval,              newCtrlInfo.QAInterval);
  CHECK_EQUAL(ctrlInfo.QAStopAfter,             newCtrlInfo.QAStopAfter);
  CHECK_EQUAL(ctrlInfo.QARetestCount,           newCtrlInfo.QARetestCount);
  CHECK_EQUAL(ctrlInfo.QAKeepProductionPassBin, newCtrlInfo.QAKeepProductionPassBin);
  CHECK_EQUAL(ctrlInfo.Priority,                newCtrlInfo.Priority);
  CHECK_EQUAL(ctrlInfo.SamplingEnable,          newCtrlInfo.SamplingEnable);
  CHECK_EQUAL(ctrlInfo.SkippingEnable,          newCtrlInfo.SkippingEnable);

  ctrlInfo.Priority = EXECUTION_ORDER_PRIORITY;
  tc = limitTable.GetTransactionCount();
  limitTable.SetFlowControlInfo(ctrlInfo);
  CHECK_EQUAL(ctrlInfo.Priority,       limitTable.GetFlowControlInfo().Priority);
  CHECK(limitTable.GetTransactionCount() > tc);

  LimitTable newTbl(LimitTable::Create("new"));
  LimitHeaderInfo hdr(newTbl.GetHeaderInfo());
  CHECK_EQUAL(UTL_VOID, hdr.Name);
  CHECK_EQUAL(UTL_VOID, hdr.FileType);
  CHECK_EQUAL(UTL_VOID, hdr.Revision);
  CHECK_EQUAL(UTL_VOID, hdr.Date);
  CHECK_EQUAL(UTL_VOID, hdr.Comment);

  ctrlInfo = newTbl.GetFlowControlInfo();
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QAEnable);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QASubFlow);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QADefaultBin);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QASampleBin);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QAStartAfter);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QAInterval);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QAStopAfter);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QARetestCount);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.QAKeepProductionPassBin);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.Priority);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.SamplingEnable);
  CHECK_EQUAL(UTL_VOID, ctrlInfo.SkippingEnable);
}

//-----------------------------------------------------------------------------
TEST(FindLimit)
{
  RunTime.SetActiveSites(SITE_1); // to make check simple

  LimitTable limitTable("LimitTable_1");
  CHECK(limitTable.Valid());

  LimitStruct limit = limitTable.FindLimit(100);
  CHECK(limit.Valid());
  CHECK_EQUAL(100,            limit.GetTestNumber());
  CHECK_EQUAL("-1e-06",       limit.GetLowLimit(0).GetText());
  CHECK_EQUAL("2e-06",        limit.GetHighLimit(0).GetText());
  CHECK_EQUAL("1e-06",        limit.GetSimulateValue().GetText());
  CHECK_EQUAL("uA",           limit.GetUnits());
  CHECK_EQUAL("DlogText 100", limit.GetDlogText());
  CHECK_EQUAL("BadDUT",       limit.GetBin(0).GetName());
  CHECK_EQUAL("Name_100",     limit.GetName());

  LimitStruct limit2 = limitTable.FindLimit("Name_200");
  CHECK(limit2.Valid());
  CHECK_EQUAL(200,            limit2.GetTestNumber());
  CHECK_EQUAL("-0.0001",      limit2.GetLowLimit(0).GetText());
  CHECK_EQUAL("0.0002",       limit2.GetHighLimit(0).GetText());
  CHECK_EQUAL("0.0001",       limit2.GetSimulateValue().GetText());
  CHECK_EQUAL("mA",           limit2.GetUnits());

  int expectedTestNum[] = { 10, 20, 30, 100, 101, 200 };
  for (int idx = 0; idx < limitTable.GetNumberOfLimits(); ++idx) {
    LimitStruct lim = limitTable.GetLimit(idx);
    CHECK(lim.Valid());
    CHECK_EQUAL(expectedTestNum[idx], lim.GetTestNumber());
  }

  LimitStruct def = limitTable.GetDefaultLimit();
  CHECK(def.Valid());
  CHECK_EQUAL(NO_INCREMENT, def.GetIncrement());

  def.SetIncrement(INC_BY_TESTNUMBER);
  CHECK_EQUAL(INC_BY_TESTNUMBER, def.GetIncrement());

  FloatM low;
  LimitStruct def2(0, low, UTL_VOID, "newUnit", UTL_VOID);
  def2.SetIncrement(NO_INCREMENT);
  limitTable.SetDefaultLimit(def2);

  CHECK_EQUAL(0,            def.GetTestNumber());
  CHECK_EQUAL(NO_INCREMENT, def.GetIncrement());
  CHECK_EQUAL("newUnit",    def.GetUnits());

  // invalid limit
  CHECK(!limitTable.FindLimit(500).Valid());
  CHECK(!limitTable.FindLimit("TempStruct").Valid());
}

//-----------------------------------------------------------------------------
TEST(AddLimit)
{
  LimitTable limitTable("LimitTable_1");
  CHECK(limitTable.Valid());

  LimitTable limitTable2 = LimitTable::Create("LimitTable_2");
  CHECK(limitTable2.Valid());

  unsigned int tc = limitTable.GetTransactionCount();
  unsigned int tc2 = limitTable2.GetTransactionCount();

  LimitStruct limit = limitTable.FindLimit(200);
  limit.SetQALowLimit(FloatM(0.0));
  CHECK_EQUAL(tc+1, limitTable.GetTransactionCount());
  limit.SetQAHighLimit(FloatM(1.0));
  CHECK_EQUAL(tc+2, limitTable.GetTransactionCount());
  limit.SetQABin("Bin_4");
  CHECK_EQUAL(tc+3, limitTable.GetTransactionCount());
  limit.SetSamplingStartAfter(200);
  CHECK_EQUAL(tc+4, limitTable.GetTransactionCount());
  limit.SetSamplingInterval(20);
  CHECK_EQUAL(tc+5, limitTable.GetTransactionCount());

  tc2 = limitTable2.GetTransactionCount();
  CHECK_EQUAL(0, limitTable2.AddLimit(limit, "Group1", -1));
  CHECK(limitTable2.GetTransactionCount() > tc2);
  tc2 = limitTable2.GetTransactionCount();
  CHECK_EQUAL(1, limitTable2.AddLimit(limitTable.FindLimit(101)));
  CHECK(limitTable2.GetTransactionCount() > tc2);
  tc2 = limitTable2.GetTransactionCount();
  CHECK_EQUAL(2, limitTable2.AddLimit(limitTable.FindLimit(100), "Group1", 0));
  CHECK(limitTable2.GetTransactionCount() > tc2);
  CHECK_EQUAL(3, limitTable2.GetNumberOfLimits());

  // to check the group is added
  tc2 = limitTable2.GetTransactionCount();
  CHECK_EQUAL(1, limitTable2.AddLimitGroup("Group1"));
  CHECK(limitTable.GetTransactionCount() > tc2);

  // check the limit is added
  LimitStruct limit2 = limitTable2.FindLimit(200);
  CHECK(limit2.Valid());
  CHECK_EQUAL("mA",                          limit2.GetUnits());
  CHECK_EQUAL("DlogText 200",                limit2.GetDlogText());
  CHECK_EQUAL("Name_200",                    limit2.GetName());
  CHECK_EQUAL("-0.0001",                     limit2.GetLowLimit(0).GetText());
  CHECK_EQUAL("0.0002",                      limit2.GetHighLimit(0).GetText());
  CHECK_EQUAL("0.0001",                      limit2.GetSimulateValue().GetText());
  CHECK_EQUAL(limit.GetQALowLimit(),         limit2.GetQALowLimit());
  CHECK_EQUAL(limit.GetQAHighLimit(),        limit2.GetQAHighLimit());
  CHECK_EQUAL(limit.GetQABin(),              limit2.GetQABin());
  CHECK_EQUAL(limit.GetSamplingStartAfter(), limit2.GetSamplingStartAfter());
  CHECK_EQUAL(limit.GetSamplingInterval(),   limit2.GetSamplingInterval());

  // to check a new limit is added to table 2
  tc2 = limitTable2.GetTransactionCount();
  limit2.SetUnits("mV");
  CHECK(limitTable2.GetTransactionCount() > tc2);
  tc2 = limitTable2.GetTransactionCount();
  limit2.SetName("NewName");
  CHECK(limitTable2.GetTransactionCount() > tc2);
  CHECK_EQUAL("mV",       limit2.GetUnits());
  CHECK_EQUAL("NewName",  limit2.GetName());
  CHECK_EQUAL("mA",       limit.GetUnits());
  CHECK_EQUAL("Name_200", limit.GetName());
}

//-----------------------------------------------------------------------------
TEST(ChangeActiveTable)
{
  SetFlowContextVars(true); // enables TestProg.SetActiveLimitTable capability

  CHECK_EQUAL(LimitTable("LimitTable_1").GetImprovedUnitScaling(), false);
  // set active limit table for this test
  TestProg.SetActiveLimitTable(LimitTable("LimitTable_1"));

  // check global variables
  CHECK(Limit10.Valid());
  CHECK_EQUAL(10, Limit10.GetTestNumber());
  CHECK(Limit200.Valid());
  CHECK_EQUAL(200,        Limit200.GetTestNumber());
  CHECK_EQUAL("Name_200", Limit200.GetName());

  // change active limit table
  LimitTable limitTable2("LimitTable_2");
  CHECK(limitTable2.Valid());
  CHECK_EQUAL(limitTable2.GetImprovedUnitScaling(), true);
  TestProg.SetActiveLimitTable(limitTable2);

  // check limit is changed to new active table's limit
  CHECK_EQUAL(200,       Limit200.GetTestNumber());
  CHECK_EQUAL("NewName", Limit200.GetName());

  // not valid since 10 is not in the new active limit table
  CHECK(!Limit10.Valid());
}

//-----------------------------------------------------------------------------
TEST(LoadLimitFile)
{
  LimitTable limitTable("LimitTable_1");
  unsigned int tc = limitTable.GetTransactionCount();
  CHECK(limitTable.SetFileName("limit.csv"));
  CHECK_EQUAL(tc+1, limitTable.GetTransactionCount());
  CHECK(limitTable.LoadLimitFile());
  CHECK(limitTable.GetTransactionCount() > tc + 1);
  CHECK_EQUAL(4, limitTable.GetNumberOfLimits());

  LimitHeaderInfo headerInfo;
  headerInfo = limitTable.GetHeaderInfo();
  CHECK_EQUAL("MyDUT Limit File", headerInfo.Name);
  CHECK_EQUAL("QA",               headerInfo.FileType);
  CHECK_EQUAL("R1.3",             headerInfo.Revision);
  CHECK_EQUAL("15-Dec-2010",      headerInfo.Date);
  CHECK_EQUAL("limit list",       headerInfo.Comment);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  LimitTable limitTable("LimitTable_1");
  limitTable.SetFileName("newfile.csv");
  limitTable.AddLimitGroup(UTL_VOID);

  limitTable.GetLimit(10);
  limitTable.SetDefaultLimit(UTL_VOID);

  LimitStruct limit = limitTable.FindLimit(21);
  limitTable.AddLimit(UTL_VOID);
  limitTable.AddLimit(limit, "", -1);
  limitTable.AddLimit(limit, "TempGrp",  0);
  limitTable.AddLimit(limit, "DC Tests", 5);

  LimitStruct lim(0, FloatM(), UTL_VOID, UTL_VOID, UTL_VOID);
  limitTable.AddLimit(lim);

  // no object error since 10 is not in the new active limit table
  Limit10.GetTestNumber();
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("limit.uno");
