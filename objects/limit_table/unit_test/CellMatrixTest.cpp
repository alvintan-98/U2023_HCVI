////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTL_LimitTable.h"

using namespace std;


namespace {
  const int   TestNumCol = UTL_LimitStruct::TestNum;
  const char *NoInc = UTL_LimitStruct::GetIncStr(UTL_LimitStruct::NoInc);
  const char *ByTN  = UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByTestNum);
  const char *ByLS  = UTL_LimitStruct::GetIncStr(UTL_LimitStruct::IncByLimitStruct);
  const char *On    = "on";
  const char *Off   = "off";
  UTL_LimitTable *limitTable = 0;

  const char *getDisplayStr(int grp, int row, int col) {
    return limitTable->GetCellData(grp, row, col).GetDisplayString();
  }

  std::string buildExpected(const char *label, int setIdx = 0) {
    char buf[100];
    sprintf(buf, "%s %c", label, 'A' + setIdx);
    return buf;
 }

  bool limitSetType(int col) { return (col == UTL_LimitStruct::LowLimit ||
                                       col == UTL_LimitStruct::HighLimit ||
                                       col == UTL_LimitStruct::FailBin); }
}

//-----------------------------------------------------------------------------
TEST(Get)
{
  int grp0 = 0;
  CHECK(limitTable->IsOpen(grp0));

  int numCols = limitTable->GetMaxNumCellCols();
  CHECK_EQUAL(10, numCols);

  // check the group name row 0
  int row = 0;
  int col = 0;
  int numGroups = limitTable->GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    const char *name = limitTable->GetGroupName(grp);
    UTL_ToolCellData cellData(limitTable->GetCellData(grp, row, col));
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL,       cellData.GetCellType());
    CHECK_EQUAL(UTL_ToolCellInfo::COLLAPSIBLE, cellData.GetCellAttributes());
    if (!name) CHECK(!cellData.GetDisplayString());
    else       CHECK_EQUAL(name, cellData.GetDisplayString());
  }

  // check the no_cell columns of group name row 0
  for (int col = 1; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp0, row, col));
    CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL,       cellData.GetCellType());
    CHECK_EQUAL(UTL_ToolCellInfo::NO_ATTRIBUTES, cellData.GetCellAttributes());
  }

  // check the column title row 1
  const char **cellLabels = UTL_LimitTable::GetCellLabels();
  row = 1;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp0, row, col));
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL,         cellData.GetCellType());
    CHECK_EQUAL(UTL_ToolCellInfo::NO_ATTRIBUTES, cellData.GetCellAttributes());
    int setIdx;
    int type = limitTable->GetCellColType(col, setIdx);
    if (limitSetType(type))
      CHECK_EQUAL(buildExpected(cellLabels[type]), cellData.GetDisplayString());
    else
      CHECK_EQUAL(cellLabels[type],                cellData.GetDisplayString());
  }

  // check type & attribute of data row 2
  const UTL_StaticCellInfo *cellInfo = UTL_LimitTable::GetDataRowCellInfo();
  row = 2;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp0, row, col));
    CHECK_EQUAL(cellInfo[col].cellType, cellData.GetCellType());

    UTL_LimitStruct::ColumnType type = 
          static_cast<UTL_LimitStruct::ColumnType>(cellInfo[col].cellId1);
    if (type == UTL_LimitStruct::LowLimit ||
        type == UTL_LimitStruct::HighLimit ||
        type == UTL_LimitStruct::SimValue)
      CHECK_EQUAL(cellInfo[col].cellAttr | UTL_ToolCellInfo::NO_UNITS, cellData.GetCellAttributes());
    else
      CHECK_EQUAL(cellInfo[col].cellAttr, cellData.GetCellAttributes());
  }
}

//-----------------------------------------------------------------------------
TEST(GetDataRow)
{
  // check data row values by group

  int grp = 0;
  int numCols = limitTable->GetMaxNumCellCols();
  int numRows = limitTable->GetNumCellRows(grp);
  CHECK_EQUAL(4, numRows);
  const char *rows0[2][11] = {
    { "10", "Name_10", "-1.0", "2.0", "BadDUT", "mA", "DlogText 10", "1.0", NoInc, On },
    { "20", "Name_20", "0",    "3",   "",       "",   "",            "1.5", ByTN,  Off }};
  for (int row = 2; row < numRows; ++row) {
    for (int col = 0; col < numCols; ++col) {
      const char *expect = rows0[row - 2][col];
      if (expect[0] == '\0') CHECK      (       !getDisplayStr(grp, row, col));
      else                   CHECK_EQUAL(expect, getDisplayStr(grp, row, col));
    }
  }

  grp = 1;
  numRows = limitTable->GetNumCellRows(grp);
  CHECK_EQUAL(4, numRows);
  const char *rows1[2][11] = {
    { "100", "Name_100", "-1.0", "2.0", "BadDUT", "uA", "DlogText 100", "1.0", NoInc, Off },
    { "101", "",         "",     "2.1", "BadDUT", "",   "",             "",    NoInc, Off }};
  for (int row = 2; row < numRows; ++row) {
    for (int col = 0; col < numCols; ++col) {
      const char *expect = rows1[row - 2][col];
      if (expect[0] == '\0') CHECK      (       !getDisplayStr(grp, row, col));
      else                   CHECK_EQUAL(expect, getDisplayStr(grp, row, col));
    }
  }

  grp = 2;
  numRows = limitTable->GetNumCellRows(grp);
  CHECK_EQUAL(3, numRows);
  const char *rows2[] = {
      "200", "Name_200", "-0.1", "0.2", "", "mA", "DlogText 200", "0.1", ByLS, Off };
  int row = 2;
  for (int col = 0; col < numCols; ++col) {
    const char *expect = rows2[col];
    if (expect[0] == '\0') CHECK      (       !getDisplayStr(grp, row, col));
    else                   CHECK_EQUAL(expect, getDisplayStr(grp, row, col));
  }

  // get cell row by test number
  CHECK      (limitTable->GetCellRow(101, grp, row));
  CHECK_EQUAL(1, grp);
  CHECK_EQUAL(3, row);

  // get cell row by limit struct name
  CHECK      (limitTable->GetCellRow("Name_200", grp, row));
  CHECK_EQUAL(2, grp);
  CHECK_EQUAL(2, row);

  // get cell global row index
  grp = 2; row = 2;
  int rowNum = 0;
  for (int group = 0; group < grp; ++group)
    rowNum += limitTable->GetNumCellRows(group);
  CHECK_EQUAL(rowNum + row, limitTable->GetCellRowIndex(grp, row));
}

//-----------------------------------------------------------------------------
TEST(Set)
{
  int grp = 1;
  limitTable->Close(grp); CHECK(!limitTable->IsOpen(grp));
  limitTable->Open(grp);  CHECK(limitTable->IsOpen(grp));

  // change name of group row
  int row = 0;
  int col = 0;
  CHECK      (!limitTable->SetCellValue(grp, row, col, ""));
  CHECK      (limitTable->SetCellValue(grp, row, col, "NewGrpName"));
  CHECK_EQUAL("NewGrpName", getDisplayStr(grp, row, col));

  // set to new values to data row
  grp = 0;
  row = 3;
  int numCols = limitTable->GetMaxNumCellCols();
  const char *newVal[] = {
      "22", "Name_22", "-0.11", "0.22", "GoodDUT", "A", "New DlogText", "0.11", ByTN, On };
  for (int col = 0; col < numCols; ++col)
    CHECK(limitTable->SetCellValue(grp, row, col, newVal[col]));
  for (int col = 0; col < numCols; ++col)
    CHECK_EQUAL(newVal[col], getDisplayStr(grp, row, col));

  // clear values using null pointer
  for (int col = 0; col < numCols; ++col) {
    switch (col) {
      case TestNumCol: // gets a tr_error now
        break;

      case UTL_LimitStruct::IncrementBy: // can not clear because always has a default
      case UTL_LimitStruct::ArrayEnd:
        CHECK(!limitTable->SetCellValue(grp, row, col, 0));
        break;

      default:
        CHECK(limitTable->SetCellValue(grp, row, col, 0));
        CHECK(!getDisplayStr(grp, row, col));
        break;
    }
  }

  // clear values using empty string
  for (int col = 1; col < numCols; ++col) {
    switch (col) {
      case TestNumCol:
      case UTL_LimitStruct::IncrementBy:
      case UTL_LimitStruct::ArrayEnd:
        CHECK(!limitTable->SetCellValue(grp, row, col, ""));
        break;

      default:
        CHECK(limitTable->SetCellValue(grp, row, col, newVal[col])); // restore first
        CHECK(limitTable->SetCellValue(grp, row, col, ""));
        CHECK(!getDisplayStr(grp, row, col));
        break;
    }
  }
}

//-----------------------------------------------------------------------------
TEST(ObjectAndExpr)
{
  int grp = 1;
  int row = 2;

  // fail bin
  int col = UTL_LimitStruct::FailBin;
  UTL_ToolCellData cellData(limitTable->GetCellData(grp, row, col));
  CHECK      (cellData.GetObject());
  CHECK_EQUAL(EV_BIN,   cellData.GetObjectType());
  CHECK_EQUAL("BadDUT", cellData.GetObject()->GetName());

  // undefined fail bin: should still return object type
  cellData = limitTable->GetCellData(2, row, col);
  CHECK      (!cellData.GetObject());
  CHECK_EQUAL(EV_BIN, cellData.GetObjectType());

  // low limit
  cellData = limitTable->GetCellData(grp, row, UTL_LimitStruct::LowLimit);
  CHECK      (cellData.GetExpr());
  CHECK_EQUAL("-1.0", cellData.GetExpr()->GetString());

  // high limit
  cellData = limitTable->GetCellData(grp, row, UTL_LimitStruct::HighLimit);
  CHECK      (cellData.GetExpr());
  CHECK_EQUAL("2.0", cellData.GetExpr()->GetString());

  // sim value
  cellData = limitTable->GetCellData(grp, row, UTL_LimitStruct::SimValue);
  CHECK      (cellData.GetExpr());
  CHECK_EQUAL("1.0", cellData.GetExpr()->GetString());
}

//-----------------------------------------------------------------------------
TEST(AddAndDelete)
{
  int grp = 1;
  int row = 2;
  int numRows = limitTable->GetNumCellRows(grp);

  // invalid row and group
  CHECK_EQUAL(-1, limitTable->InsertCellRow(grp, 10));
  CHECK      (!limitTable->DeleteCellRow(10, 1));

  // add new rows
  CHECK_EQUAL(row,       limitTable->InsertCellRow(grp, row));
  CHECK_EQUAL(++numRows, limitTable->GetNumCellRows(grp));
  CHECK_EQUAL(numRows,   limitTable->AppendCellRow(grp));
  CHECK_EQUAL(++numRows, limitTable->GetNumCellRows(grp));

  // set test num
  CHECK(limitTable->SetCellValue(grp, numRows - 1, TestNumCol, "1000"));

  // delete inserted row 1
  CHECK      (limitTable->DeleteCellRow(grp, row));
  CHECK_EQUAL(--numRows, limitTable->GetNumCellRows(grp));

  // check rows after deletion
  CHECK_EQUAL("100",  getDisplayStr(grp, 2, TestNumCol));
  CHECK_EQUAL("101",  getDisplayStr(grp, 3, TestNumCol));
  CHECK_EQUAL("1000", getDisplayStr(grp, 4, TestNumCol));
}

//-----------------------------------------------------------------------------
TEST(Group)
{
  int grp = 1;
  int numGroups = limitTable->GetNumGroups();

  // add new groups
  CHECK_EQUAL(grp,         limitTable->InsertGroup(grp, "NewGrp"));
  CHECK_EQUAL(++numGroups, limitTable->GetNumGroups());
  CHECK_EQUAL(numGroups,   limitTable->AppendGroup("NewGrp2"));
  CHECK_EQUAL(++numGroups, limitTable->GetNumGroups());

  // new group has only title rows
  CHECK_EQUAL(2, limitTable->GetNumCellRows(grp));
  CHECK_EQUAL(2, limitTable->GetNumCellRows(numGroups - 1));

  // add new limit 1111 to the new group
  CHECK_EQUAL(2, limitTable->AppendCellRow(grp));
  CHECK(limitTable->SetCellValue(grp, 2, TestNumCol,            "1111"));
  CHECK(limitTable->SetCellValue(grp, 2, UTL_LimitStruct::Name, "Name_1111"));

  // get the current # of limits in no-name group
  int grp0      = 0;
  int numLimits = limitTable->GetNumLimits(grp0);

  // delete inserted group 1
  CHECK(limitTable->DeleteGroup(grp));
  CHECK_EQUAL(--numGroups, limitTable->GetNumGroups());

  // check limit 1111 is moved to no-name group
  CHECK_EQUAL(numLimits + 1, limitTable->GetNumLimits(grp0));
  CHECK_EQUAL("1111",        getDisplayStr(grp0, numLimits + 2, TestNumCol));

  // check group names after deletion
  CHECK      (             !limitTable->GetGroupName(0));
  CHECK_EQUAL("NewGrpName", limitTable->GetGroupName(1));
  CHECK_EQUAL("LimitGrp_2", limitTable->GetGroupName(2));
  CHECK_EQUAL("NewGrp2",    limitTable->GetGroupName(3));

  // start a new group at group 1 row 3
  int newGrp = grp + 1;
  CHECK_EQUAL(5,           limitTable->GetNumCellRows(grp));
  CHECK_EQUAL(newGrp,      limitTable->StartNewGroup(grp, 3, "StartGrp"));
  CHECK_EQUAL(++numGroups, limitTable->GetNumGroups());

  // check new group
  CHECK_EQUAL("StartGrp",  limitTable->GetGroupName(newGrp));
  CHECK_EQUAL(4,           limitTable->GetNumCellRows(newGrp));
  CHECK_EQUAL("101",       getDisplayStr(newGrp, 2, TestNumCol));
  CHECK_EQUAL("1000",      getDisplayStr(newGrp, 3, TestNumCol));

  // check splitted group 1
  CHECK_EQUAL(3,           limitTable->GetNumCellRows(grp));
  CHECK_EQUAL("100",       getDisplayStr(grp,    2, TestNumCol));
}

//-----------------------------------------------------------------------------
TEST(GuardBandOption)
{
  ConstCharPtrArray options;
  limitTable->GetGuardBandOptions(options);
  CHECK_EQUAL(UTL_LimitTable::NumGBOptions, options.LargestDefined() + 1);
  CHECK_EQUAL("Off",        options[0]);
  CHECK_EQUAL("NotApplied", options[1]);
  CHECK_EQUAL("Applied",    options[2]);

  CHECK_EQUAL(UTL_LimitTable::Off,        limitTable->GetSelectedGuardBandOption());
  limitTable->SetGuardBandOption(UTL_LimitTable::NotApplied);
  CHECK_EQUAL(UTL_LimitTable::NotApplied, limitTable->GetSelectedGuardBandOption());
}

//-----------------------------------------------------------------------------
TEST(FileHeader)
{
  UTL_LimitTable::FileHeaderValues values;
  limitTable->GetFileHeader(values);
  CHECK_EQUAL(21, values.size());

  CHECK_EQUAL("Name",                    values[0].first);
  CHECK_EQUAL("FileHeader Name",         values[0].second);

  CHECK_EQUAL("FileType",                values[1].first);
  CHECK_EQUAL("FileHeader LimitType",    values[1].second);

  CHECK_EQUAL("Revision",                values[2].first);
  CHECK_EQUAL("Revision 1.0",            values[2].second);

  CHECK_EQUAL("Date",                    values[3].first);
  CHECK_EQUAL("Sep 1, 2010",             values[3].second);

  CHECK_EQUAL("Comment",                 values[4].first);
  CHECK_EQUAL("FileHeader Comment",      values[4].second);

  CHECK_EQUAL("QASubFlow",               values[5].first);
  CHECK_EQUAL("",                        values[5].second);

  CHECK_EQUAL("QADefaultBin",            values[6].first);
  CHECK_EQUAL("",                        values[6].second);

  CHECK_EQUAL("QASampleBin",             values[7].first);
  CHECK_EQUAL("",                        values[7].second);

  CHECK_EQUAL("QAStartAfter",            values[8].first);
  CHECK_EQUAL("",                        values[8].second);

  CHECK_EQUAL("QAInterval",              values[9].first);
  CHECK_EQUAL("",                        values[9].second);

  CHECK_EQUAL("QAStopAfter",             values[10].first);
  CHECK_EQUAL("",                        values[10].second);

  CHECK_EQUAL("QARetestCount",           values[11].first);
  CHECK_EQUAL("0",                       values[11].second);

  CHECK_EQUAL("QAKeepProductionPassBin", values[12].first);
  CHECK_EQUAL("true",                    values[12].second);

  CHECK_EQUAL("QALimitsRequired",        values[13].first);
  CHECK_EQUAL("false",                   values[13].second);

  CHECK_EQUAL("QASampleAllSites",        values[14].first);
  CHECK_EQUAL("false",                   values[14].second);

  CHECK_EQUAL("InlineQAEnable",          values[15].first);
  CHECK_EQUAL("false",                   values[15].second);

  CHECK_EQUAL("DowngradingEnable",       values[16].first);
  CHECK_EQUAL("false",                   values[16].second);

  CHECK_EQUAL("SkippingEnable",          values[17].first);
  CHECK_EQUAL("false",                   values[17].second);

  CHECK_EQUAL("SamplingEnable",          values[18].first);
  CHECK_EQUAL("false",                   values[18].second);

  CHECK_EQUAL("BinPriority",             values[19].first);
  CHECK_EQUAL("Execution Order",         values[19].second);

  CHECK_EQUAL("ImprovedScaling",         values[20].first);
  CHECK_EQUAL("false",                   values[20].second);  // S/B false for existing LimitTables, true for new LimitTables

  // change the values
  values[0].second = "new name";
  values[1].second = "new type";
  values[2].second = "new rev";
  values[3].second = "new date";
  values[4].second = "new comment";
  values[5].second = "QAFlow2";
  values[6].second = "Bin_4";
  values[7].second = "BadDUT";
  values[8].second = "110";
  values[9].second = "1100";
  values[10].second = "120";
  values[11].second = "12";
  values[12].second = "false";
  values[13].second = "false";
  values[14].second = "true";
  values[15].second = "true";
  values[16].second = "true";
  values[17].second = "true";
  values[18].second = "true";
  values[19].second = "Soft Bin";
  limitTable->SetFileHeader(values);

  // verify new values
  UTL_LimitTable::FileHeaderValues newVal;
  limitTable->GetFileHeader(newVal);
  for (int idx = 0; idx < values.size(); ++idx)
    CHECK_EQUAL(values[idx].second, newVal[idx].second);

  // clear all values
  for (int idx = 0; idx < values.size(); ++idx)
    values[idx].second.clear();
  limitTable->SetFileHeader(values);

  // verify empty values
  limitTable->GetFileHeader(newVal);
  for (int idx = 0; idx < values.size(); ++idx)
    CHECK(values[idx].second.empty());
}

//-----------------------------------------------------------------------------
TEST(UniqueList)
{
  // sorted unique test numbers
  UTL_LimitTable::TestNumbers numbers;
  limitTable->GetUniqueTestNumbers(numbers);
  UTL_LimitTable::TestNumbers::iterator itr = numbers.begin();
  CHECK_EQUAL(7,    numbers.size());
  CHECK_EQUAL(10,   *itr++);
  CHECK_EQUAL(22,   *itr++);
  CHECK_EQUAL(100,  *itr++);
  CHECK_EQUAL(101,  *itr++);
  CHECK_EQUAL(200,  *itr++);
  CHECK_EQUAL(1000, *itr++);
  CHECK_EQUAL(1111, *itr++);

  // sorted unique limit struct names
  UTL_LimitTable::LimitNames names;
  limitTable->GetUniqueLimitNames(names);
  UTL_LimitTable::LimitNames::iterator nitr = names.begin();
  CHECK_EQUAL(4,           names.size());
  CHECK_EQUAL("Name_10",   *nitr++);
  CHECK_EQUAL("Name_100",  *nitr++);
  CHECK_EQUAL("Name_1111", *nitr++);
  CHECK_EQUAL("Name_200",  *nitr++);

  // # of redundant test numbers - obsolete
  CHECK_EQUAL(0, limitTable->GetNumRedundantTestNums());

  // increment by types
  UTL_LimitTable::IncByTypes types;
  limitTable->GetIncByTypes(types);
  CHECK_EQUAL(3,     types.size());
  CHECK_EQUAL(NoInc, types[0]);
  CHECK_EQUAL(ByTN,  types[1]);
  CHECK_EQUAL(ByLS,  types[2]);
}

//-----------------------------------------------------------------------------
TEST(DefaultLimit)
{
  int grp = -1; // default limit
  CHECK_EQUAL(2, limitTable->GetNumCellRows(grp));

  // check the column title row
  const char **cellLabels = UTL_LimitTable::GetCellLabels();
  int numCols = limitTable->GetMaxNumCellCols();
  int row     = 0;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp, row, col));
    if (limitSetType(col))
      CHECK_EQUAL(buildExpected(cellLabels[col]), cellData.GetDisplayString());
    else
      CHECK_EQUAL(cellLabels[col], cellData.GetDisplayString());
  }

  // get default limit data
  row = 1;
  CHECK_EQUAL(NoInc,  getDisplayStr(grp, row, UTL_LimitStruct::IncrementBy));
  CHECK      (       !getDisplayStr(grp, row, TestNumCol));
  CHECK      (       !getDisplayStr(grp, row, UTL_LimitStruct::LowLimit));
  CHECK      (       !getDisplayStr(grp, row, UTL_LimitStruct::Units));

  // set default limit data
  CHECK(limitTable->SetCellValue(grp, row, UTL_LimitStruct::LowLimit,    "1.0"));
  CHECK(limitTable->SetCellValue(grp, row, UTL_LimitStruct::Units,       "mA"));
  CHECK(limitTable->SetCellValue(grp, row, UTL_LimitStruct::IncrementBy, ByTN));
  CHECK_EQUAL("1.0",  getDisplayStr(grp, row, UTL_LimitStruct::LowLimit));
  CHECK_EQUAL("mA",   getDisplayStr(grp, row, UTL_LimitStruct::Units));
  CHECK_EQUAL(ByTN,   getDisplayStr(grp, row, UTL_LimitStruct::IncrementBy));

  // clear units
  CHECK(limitTable->SetCellValue(grp, row, UTL_LimitStruct::Units, ""));
  CHECK(!getDisplayStr(grp, row, UTL_LimitStruct::Units));

  // invalid row to set
  CHECK(!limitTable->SetCellValue(grp, 0, 0, "11"));

  // delete default limit and check
  limitTable->DeleteLimitDefault();
  CHECK(!getDisplayStr(grp, row, 0));
  int col = 0;
  CHECK_EQUAL(cellLabels[col], limitTable->GetCellData(grp, 0, col).GetDisplayString());
}

//-----------------------------------------------------------------------------
TEST(CSVAttributes)
{
  // load csv file
  limitTable->SetCSVFile("limit.csv");
  CHECK(limitTable->LoadCSVFile());

  int numCols = limitTable->GetMaxNumCellCols();
  int grp     = 1;
  int row     = 3;

  string low;
  int    lowCol;
  int    incCol;
  int    attr        = UTL_ToolCellInfo::INPUT_VALUE;
  int    attrNoUnits = attr | UTL_ToolCellInfo::NO_UNITS;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp, row, col));
    int setIdx;
    switch (limitTable->GetCellColType(col, setIdx)) {
      case TestNumCol:
        CHECK_EQUAL("21", cellData.GetDisplayString());
        break;

      case UTL_LimitStruct::IncrementBy:
        incCol = col;
        break;

      case UTL_LimitStruct::LowLimit: // save for the comparison below
        if (setIdx == 0) lowCol = col;
        low = cellData.GetDisplayString();
        CHECK_EQUAL(attrNoUnits, cellData.GetCellAttributes());
        continue;

      case UTL_LimitStruct::HighLimit:
      case UTL_LimitStruct::SimValue:
      case UTL_LimitStruct::QALowLimit:
      case UTL_LimitStruct::QAHighLimit:
        CHECK_EQUAL(attrNoUnits, cellData.GetCellAttributes());
        continue;

      default:
        break;
    }

    CHECK_EQUAL(attr, cellData.GetCellAttributes());
  }

  // disable all columns except TestNum
  for (int col = 1; col < numCols; ++col) {
    int setIdx;
    UTL_LimitStruct::ColumnType type = limitTable->GetCellColType(col, setIdx);
    limitTable->DisableColumn(type, setIdx);
  }

  // check not-editable attribute and value is empty when disabled
  attr        = UTL_ToolCellInfo::INPUT_VALUE | UTL_ToolCellInfo::NOT_EDITABLE;
  attrNoUnits = attr | UTL_ToolCellInfo::NO_UNITS;
  for (int col = 1; col < numCols; ++col) {
    UTL_ToolCellData cellData(limitTable->GetCellData(grp, row, col));
    int setIdx;
    switch (limitTable->GetCellColType(col, setIdx)) {
      case UTL_LimitStruct::IncrementBy: // return default value if disabled
        CHECK_EQUAL(NoInc, cellData.GetDisplayString());
        break;

      case UTL_LimitStruct::ArrayEnd:
      case UTL_LimitStruct::SkipEnable:
      case UTL_LimitStruct::SampleEnable:
        CHECK_EQUAL(Off, cellData.GetDisplayString());
        break;

      case UTL_LimitStruct::LowLimit:
      case UTL_LimitStruct::HighLimit:
      case UTL_LimitStruct::SimValue:
      case UTL_LimitStruct::QALowLimit:
      case UTL_LimitStruct::QAHighLimit:
        CHECK_EQUAL(attrNoUnits, cellData.GetCellAttributes());
        continue;

      default:
        CHECK(!cellData.GetDisplayString());
        break;
    }

    CHECK_EQUAL(attr, cellData.GetCellAttributes());
  }

  // enable back low limit column and check the previous value is still there
  limitTable->EnableColumn(UTL_LimitStruct::LowLimit);
  CHECK_EQUAL(low, limitTable->GetCellData(grp, row, lowCol).GetDisplayString());

  // enable back inc column and check the previous value is still there
  grp = 2;
  row = 3;
  limitTable->EnableColumn(UTL_LimitStruct::IncrementBy);
  CHECK_EQUAL(ByLS, limitTable->GetCellData(grp, row, incCol).GetDisplayString());
}

//-----------------------------------------------------------------------------
TEST(EmptyTestNumber)
{
  UTL_LimitTable  *tbl   = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_2"); CHECK(tbl);
  UTL_LimitStruct *limit = tbl->AddLimit();                                  CHECK(limit);

  int numCols = tbl->GetMaxNumCellCols();
  int col     = 0;

  // test number col
  UTL_ToolCellData cellData(tbl->GetCellData(0, 2, col));
  CHECK_EQUAL(UTL_ToolCellInfo::INPUT_VALUE, cellData.GetCellAttributes());

  // check cell attribute is NOT_EDITABLE when test number is empty
  for (++col ; col < numCols; ++col) {
    UTL_ToolCellData cellData(tbl->GetCellData(0, 2, col));
    CHECK_EQUAL(UTL_ToolCellInfo::NOT_EDITABLE, cellData.GetCellAttributes());
  }
}

//-----------------------------------------------------------------------------
TEST(LimitSet)
{
  UTL_LimitTable  *tbl   = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_3"); CHECK(tbl);
  UTL_LimitStruct *limit = tbl->AddLimit();                                  CHECK(limit);
  LimitTableFileHeader *header = tbl->AddFileHeader(); CHECK(header);
  header->SetDowngradingEnable(true); // enable downgrading

  int numCols = tbl->GetMaxNumCellCols();
  CHECK_EQUAL(UTL_LimitStruct::MaxDefaultCol, tbl->GetMaxNumCellCols());

  tbl->AddLimitSet();
  numCols += 3;
  CHECK_EQUAL(numCols, tbl->GetMaxNumCellCols());

  CHECK(!tbl->HasQALimitSet());
  tbl->AddQALimitSet();
  CHECK(tbl->HasQALimitSet());
  tbl->AddQALimitSet(); // no-op
  numCols += 3;
  CHECK_EQUAL(numCols, tbl->GetMaxNumCellCols());

  CHECK(!tbl->HasSamplingCols());
  tbl->AddSamplingCols();
  CHECK(tbl->HasSamplingCols());
  numCols += 3;
  CHECK_EQUAL(numCols, tbl->GetMaxNumCellCols());

  CHECK(!tbl->HasSkippingCol());
  tbl->AddSkippingCol();
  CHECK(tbl->HasSkippingCol());
  CHECK_EQUAL(++numCols, tbl->GetMaxNumCellCols());

  // check the column title row 1
  const char **cellLabels = UTL_LimitTable::GetCellLabels();
  int grp = 0;
  int row = 1;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData cellData(tbl->GetCellData(grp, row, col));
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL,         cellData.GetCellType());
    CHECK_EQUAL(UTL_ToolCellInfo::NO_ATTRIBUTES, cellData.GetCellAttributes());
    int setIdx;
    int type = tbl->GetCellColType(col, setIdx);
    if (limitSetType(type))
      CHECK_EQUAL(buildExpected(cellLabels[type], setIdx), cellData.GetDisplayString());
    else
      CHECK_EQUAL(cellLabels[type], cellData.GetDisplayString());
  }

  // get/set data row
  row = 2;
  const char *val[] = {
      "30", "Name30", Off, On, "100", "10",
      "1.0", "2.0", "GoodDUT", "3.0", "4.0", "BadDUT",
      "1.5", "2.5", "Bin_101",
      "A", "DlogText 30", "1.5", ByTN, On };
  for (int col = 0; col < numCols; ++col)
    CHECK(tbl->SetCellValue(grp, row, col, val[col]));

  CHECK_EQUAL(3, tbl->GetNumCellRows(grp));
  for (int col = 0; col < numCols; ++col)
    CHECK_EQUAL(val[col], tbl->GetCellData(grp, row, col).GetDisplayString());
}


//-----------------------------------------------------------------------------
bool findLimitTable()
{
  limitTable = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1", EV_LIMIT_TABLE));
  if (!limitTable)
    std::cout << "Cannot find 'LimitTable_1'" << std::endl;
  return (limitTable != 0);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("LimitTable.uno", findLimitTable);
