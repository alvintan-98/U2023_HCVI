////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
  const char *ClassName      = "EVO_CTest_Exec";
  const int   ColsPerSection = 2; // name & phase

  // index to the cell callback functions
  enum CallbackIndex { NameCol, Phase, Wait, Duration, Time, Result, NumCols,
                       ColumnLabel = NumCols, ColLabelName, NumFixed = NumCols - Wait };

  // indexed by CallbackIndex: NOTE: Change heading label of "Wait" to "Free"
  const char *CellLabels[] = { "", "Phase", "Free", "Duration", "Time", "Result" };

  const UTL_ToolCellInfo::CellAttributes AttrDisabled = UTL_ToolCellInfo::DISABLED;
  UTL_StaticCellInfo NoCell = { 
      -1, -1, UTL_ToolCellInfo::NO_CELL, UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, -1 };
  UTL_StaticCellInfo NoCellDisabled = { 
      -1, -1, UTL_ToolCellInfo::NO_CELL, AttrDisabled, ClassName, -1 };

  // the first row of labels: there can be multiple SectionName/Phase columns
  UTL_StaticCellInfo CellInfoRow1[] = {
    { NameCol,  -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabelName },
    { Phase,    -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel },
    { Wait,     -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel },
    { Duration, -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel },
    { Time,     -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel },
    { Result,   -1, UTL_ToolCellInfo::LABEL, 
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColumnLabel }
  };

  // data cells corresponding to CellInfoRow1 labels
  UTL_StaticCellInfo CellInfoRow2[] = {
    { NameCol,  -1, UTL_ToolCellInfo::OBJECT_SUBOBJECT,
                    UTL_ToolCellInfo::NOT_EDITABLE, ClassName, NameCol },
    { Phase,    -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE, ClassName, Phase },
    { Wait,     -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE, ClassName, Wait },
    { Duration, -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE, ClassName, Duration },
    { Time,     -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE, ClassName, Time },
    { Result,   -1, UTL_ToolCellInfo::EXPR,
                    UTL_ToolCellInfo::CellAttributes(UTL_ToolCellInfo::OUTPUT_VALUE |
                                                     UTL_ToolCellInfo::NOT_EDITABLE),
                    ClassName, Result }
  };

  UTL_StaticCellRow StaticCellMatrix[] = {
    { CellInfoRow1, sizeof(CellInfoRow1) / sizeof(UTL_StaticCellInfo) },
    { CellInfoRow2, sizeof(CellInfoRow2) / sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
  };

  inline int getExecIndex(int row) { return row - 1; }
  inline UTL_ToolCellInfo::CellAttributes getCellAttr(int attr, bool enabled)
         { return static_cast<UTL_ToolCellInfo::CellAttributes>(enabled ? attr : (attr | AttrDisabled)); }

  //------------------------------------------------------------------------------
  const char *getCellLabel(const UTC_CallbackArgs &args)
  {
    int index = args.GetIndex1();
    return (index > 0 && index < NumCols ? CellLabels[index] : 0);
  }

  //------------------------------------------------------------------------------
  const char *getCellLabelName(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetSectionName(args.GetIndex1()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const char *getName(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryName(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const BaseSymbol *getNameObj(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryTestGroup(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  ev_type getNameObjType(const UTC_CallbackArgs &args)
  {
    return EV_UTEST;
  }
  
  //------------------------------------------------------------------------------
  int getNameSubObj(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryBlockIndex(args.GetIndex2()) : -1);
  }
  
  //------------------------------------------------------------------------------
  const char *getPhase(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      char buf[128];
      sprintf(buf, "%d", ctest->GetExecEntryPhaseNum(args.GetIndex2()));
      return EV_Buffer::Submit(buf);
    }
    return 0;
  }
  
  //------------------------------------------------------------------------------
  const char *getWait(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryWaitTime(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const char *getDuration(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryDuration(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const char *getTime(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryElapsedTime(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const char *getResultStr(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryResultStr(args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  Expr *getResult(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetExecEntryResult(args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const ExprType &getResultType(const UTC_CallbackArgs &args)
  {
    static ExprType dflt;
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      Expr *expr = ctest->GetExecEntryResult(args.GetIndex2());
      if (expr)
        return expr->GetExprType();
    }
    return dflt;
  }

  //------------------------------------------------------------------------------
  void initCellCallbackFuncs()
  {
    // return if already created
    if (UTC_CallbackFuncs::GetFuncs(ClassName, 0))
      return;

    // creating sequence should match with CallbackIndex
    new UTC_CallbackFuncs(ClassName, getName, 0, 0, 0, 0, getNameObj, getNameObjType,
                                     0, 0, 0, 0, getNameSubObj);
    new UTC_CallbackFuncs(ClassName, getPhase);
    new UTC_CallbackFuncs(ClassName, getWait);
    new UTC_CallbackFuncs(ClassName, getDuration);
    new UTC_CallbackFuncs(ClassName, getTime);
    new UTC_CallbackFuncs(ClassName, getResultStr, getResult, getResultType);
    new UTC_CallbackFuncs(ClassName, getCellLabel);
    new UTC_CallbackFuncs(ClassName, getCellLabelName);
  }
};

//------------------------------------------------------------------------------
int EVO_CTest::GetNumExecCellRows() const
{
  return (GetNumExecEntries() + 1); // add title row
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumExecCellCols() const
{
  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  // get sections in exec table
  SectionSet sections;
  int num = NumSections();
  for (int sec = 0; sec < num; ++sec) {
    if (GetNumTestsInSection(sec) > 0)
      sections.insert(sec);
  }

  int numSections = sections.size() - 1;
  int numCols     = (numSections > 0 ? NumCols + numSections * 2 : NumCols);

  // check if cell matrix can be reused
  int mapSize = execSectionMap.LargestDefined() + 1;
  if (mapSize > 0 && numCols == execCellMatrix.GetMaxNumCols()) {
    int sect = 0;
    for ( ; sect < mapSize; ++sect) {
      if ((execSectionMap[sect] < 0) != (sections.count(sect) == 0))
        break;
    }
    if (sect == mapSize)
      return numCols;
  }
  
  // update section map and create cell matrix
  const_cast<EVO_CTest *>(this)->CreateExecCellMatrix(numCols, sections);

  return numCols;
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetExecCellData(int row, int col)
{
  if (row < 0 || col < 0 ||
      getExecIndex(row) >= GetNumExecEntries() || col >= GetMaxNumExecCellCols())
    return UTL_ToolCellData(this, 0);

  // column title row 0
  if (row == 0)
    return UTL_ToolCellData(this, execCellMatrix.GetCellInfo(row, col)); 

  // data row
  UTL_ToolCellInfo *cellInfo = const_cast<UTL_ToolCellInfo *>(
                                 execCellMatrix.GetCellInfo(GetExecCellMatrixRow(row), col));
  if (cellInfo) {
    // set index to exec entries
    if (cellInfo->GetCellType() != UTL_ToolCellInfo::NO_CELL)
      cellInfo->SetCellId2(getExecIndex(row));
  }
  return UTL_ToolCellData(this, cellInfo);
}

//------------------------------------------------------------------------------
int EVO_CTest::GetNumExecCellSectionCols() const
{
  return (execCellMatrix.GetMaxNumCols() - NumFixed);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetExecCellSectionEnable(int col, bool enable)
{
  // return if not name nor phase column
  if (col < 0 || col >= execCellMatrix.GetMaxNumCols() - NumFixed)
    return false;

  // enable section of the given column
  int sectionIdx = col / ColsPerSection;
  int section    = FindExecSection(sectionIdx);
  if (section >= 0) {
    if (IsSectionEnabled(section) != enable) {
      // update exec cell matrix attributes
      // update all columns if row belongs to the section
      // update section's name/phase cols if row does not belong to the section
      int numRows = GetNumExecCellRows();
      int numCols = execCellMatrix.GetMaxNumCols();
      for (int row = 0; row < numRows; ++row) {
        int numUpdate = numCols;
        int cellCol   = 0;
        int cellRow   = GetExecCellMatrixRow(row);
        if (cellRow != sectionIdx + 1) { // row does not belong to the section
          cellCol   = sectionIdx * ColsPerSection;
          numUpdate = cellCol + ColsPerSection;
        }

        for ( ; cellCol < numUpdate; ++cellCol) {
          UTL_ToolCellInfo *cellInfo =
              const_cast<UTL_ToolCellInfo *>(execCellMatrix.GetCellInfo(cellRow, cellCol));
          if (cellInfo) {
            int attr = cellInfo->GetCellAttributes();
            cellInfo->SetCellAttr(static_cast<UTL_ToolCellInfo::CellAttributes>(enable ?
                                  (attr & ~AttrDisabled) : (attr | AttrDisabled)));
          }
        }
      }

      EnableSection(section, enable);
    }
    return true;
  }

  return false;
}

//------------------------------------------------------------------------------
void EVO_CTest::GetSerialOptions(Options &options) const
{
  options.clear();
  options.reserve(2);
  options.push_back("Off");
  options.push_back("On");
}

//------------------------------------------------------------------------------
void EVO_CTest::GetMetricsOptions(Options &options) const
{
  options.clear();
  options.reserve(3);
  options.push_back("Off");
  options.push_back("On");
  options.push_back("Average");
}

//------------------------------------------------------------------------------
void EVO_CTest::CreateExecCellMatrix(int numCols, const SectionSet &sections)
{
  // update section map which maps section to column
  execSectionMap.PreSize(NumSections()); // presize
  execSectionMap.Zap();                  // init to default -1
  SectionSet::iterator itr = sections.begin();
  for (int idx = 0; idx < sections.size(); ++idx)
    execSectionMap[*itr++] = idx;

  execCellMatrix.Clear(); // clear current matrix

  int numRows = sections.size() + 1;
  if (numRows <= 1) { // no sections
    execCellMatrix.InsertRow(0, StaticCellMatrix[0]);
    execCellMatrix.InsertRow(1, StaticCellMatrix[1]);
    return;
  }

  int numNamePhase = numCols - NumFixed;            // # of name & phase columns
  int offset       = numNamePhase - ColsPerSection; // offset to the wait column
  int row          = 0;

  // title row 0
  execCellMatrix.InsertRow(row, numCols);
  int col = 0;
  itr = sections.begin();
  for ( ; col < numNamePhase; ++col) { // name & phase
    int  section = *itr;
    bool enabled = IsSectionEnabled(section);
    if ((col & 0x1) == NameCol) { // name
      const UTL_StaticCellInfo &name = CellInfoRow1[NameCol];
      execCellMatrix.AddCellInfo(row, col, UTL_ToolCellInfo(section,
                                           name.cellId2, name.cellType,
                                           getCellAttr(name.cellAttr, enabled),
                                           name.className, name.offsetIndex));
    }
    else { // phase
      const UTL_StaticCellInfo &phase = CellInfoRow1[Phase];
      execCellMatrix.AddCellInfo(row, col, UTL_ToolCellInfo(phase.cellId1,
                                           phase.cellId2, phase.cellType,
                                           getCellAttr(phase.cellAttr, enabled),
                                           phase.className, phase.offsetIndex));
      ++itr; // set to the next section
    }
  }
  for ( ; col < numCols; ++col) // rest of columns
    execCellMatrix.AddCellInfo(row, col, CellInfoRow1[col - offset]);

  // data rows by section index
  const UTL_StaticCellInfo &name  = CellInfoRow2[NameCol];
  const UTL_StaticCellInfo &phase = CellInfoRow2[Phase];
  itr = sections.begin();
  for (++row ; row < numRows; ++row) {
    execCellMatrix.InsertRow(row, numCols);
    bool enabled = IsSectionEnabled(*itr++);
    for (col = 0; col < numNamePhase; ++col) { // name & phase
      int sectionIdx = col / ColsPerSection;
      if (sectionIdx == row - 1) {
        execCellMatrix.AddCellInfo(row,   col, UTL_ToolCellInfo(name.cellId1,
                                               name.cellId2, name.cellType,
                                               getCellAttr(name.cellAttr, enabled),
                                               name.className, name.offsetIndex));
        execCellMatrix.AddCellInfo(row, ++col, UTL_ToolCellInfo(name.cellId1,
                                               name.cellId2, phase.cellType,
                                               getCellAttr(phase.cellAttr, enabled),
                                               phase.className, phase.offsetIndex));
      }
      else { // empty cells
        bool colEnabled = IsSectionEnabled(FindExecSection(sectionIdx));
        execCellMatrix.AddCellInfo(row,   col, colEnabled ? NoCell : NoCellDisabled);
        execCellMatrix.AddCellInfo(row, ++col, colEnabled ? NoCell : NoCellDisabled);
      }
    }
    for ( ; col < numCols; ++col) { // rest of columns
      const UTL_StaticCellInfo &info = CellInfoRow2[col - offset];
      execCellMatrix.AddCellInfo(row, col, UTL_ToolCellInfo(info.cellId1,
                                           info.cellId2, info.cellType,
                                           getCellAttr(info.cellAttr, enabled),
                                           info.className, info.offsetIndex));
    }
  }
}

//------------------------------------------------------------------------------
int EVO_CTest::GetExecCellMatrixRow(int row) const
{
  return (row > 0 ? execSectionMap[GetExecEntrySectionIndex(getExecIndex(row))] + 1 : 0);
}

//------------------------------------------------------------------------------
int EVO_CTest::FindExecSection(int sectionIdx) const
{
  // find section from column section index of exec table
  int mapSize = execSectionMap.LargestDefined() + 1;
  for (int section = 0; section < mapSize; ++section) {
    if (execSectionMap[section] == sectionIdx)
      return section;
  }
  return -1;
}
