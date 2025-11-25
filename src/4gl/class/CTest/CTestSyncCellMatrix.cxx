////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
  const char *ClassName = "EVO_CTest_Sync";
  const char *On        = "on";
  const char *Off       = "off";

  // index to the cell callback functions
  enum CallbackIndex { Section, DigSetup, SyncName, Prim, ClkType,
                       UserVal, Actual, Error, MaxCol, ColLabel = MaxCol };

  // indexed by CallbackIndex
  const char *CellLabels[] = { "Section", "Digital Setup", "Sync Name",
                               "Primary Period", "Clk Type",
                               "User Value", "Actual", "Error" };

  // sync reference timing title row
  UTL_StaticCellInfo CellInfoRow1[] = {
    { Section,  -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { DigSetup, -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { SyncName, -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Prim,     -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { ClkType,  -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { UserVal,  -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Actual,   -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Error,    -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel }
  };

  // sync reference timing data row
  UTL_StaticCellInfo CellInfoRow2[] = {
    { Section,  -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Section },
    { DigSetup, -1, UTL_ToolCellInfo::OBJECT,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, DigSetup },
    { SyncName, -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, SyncName },
    { Prim,     -1, UTL_ToolCellInfo::BOOL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, Prim },
    { ClkType,  -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, ClkType },
    { UserVal,  -1, UTL_ToolCellInfo::EXPR,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, UserVal },
    { Actual,   -1, UTL_ToolCellInfo::EXPR,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Actual },
    { Error,    -1, UTL_ToolCellInfo::EXPR,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Error }
  };

  UTL_StaticCellRow StaticCellMatrix[] = {
    { CellInfoRow1, sizeof(CellInfoRow1) / sizeof(UTL_StaticCellInfo) },
    { CellInfoRow2, sizeof(CellInfoRow2) / sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
  };

  ExprType DefaultType;


  //------------------------------------------------------------------------------
  const char *getCellLabel(const UTC_CallbackArgs &args)
  {
    int index = args.GetIndex1();
    return (index >= 0 && index < MaxCol ? CellLabels[index] : 0);
  }

  //------------------------------------------------------------------------------
  const char *getSectionName(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? sync->GetSectionName() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getDigSetupStr(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    if (sync) {
      EVO_PatSetup *patSetup = sync->GetPatSetup();
      if (patSetup)
        return patSetup->GetName();
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getDigSetup(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? sync->GetPatSetup() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getSyncName(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? sync->GetSyncName() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getPrimary(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync && sync->GetPrimaryPeriod() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setPrimary(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    EVO_CTest       *ctest   = (sync ? sync->GetParent() : 0);
    if (!ctest || !args.GetString())
      return false;

    bool val;
    const char *str = args.GetString();
    if (strcmp(str, On) == 0)
      val = true;
    else if (strcmp(str, Off) == 0)
      val = false;
    else
      return false;

    ctest->SetSyncRefRowPrimaryPeriod(args.GetIndex2(), val);
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getClkType(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? sync->GetClkType() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getUserValStr(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    if (sync) {
      const Expr *expr = sync->GetUserValue();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getUserVal(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? const_cast<Expr *>(sync->GetUserValue()) : 0);
  }

  //------------------------------------------------------------------------------
  bool setUserVal(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? sync->SetUserValue(args.GetString()) : false);
  }

  //------------------------------------------------------------------------------
  const char *getActualStr(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    if (sync) {
      const Expr *expr = sync->GetActual();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getActual(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? const_cast<Expr *>(sync->GetActual()) : 0);
  }

  //------------------------------------------------------------------------------
  const char *getErrorStr(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    if (sync) {
      const Expr *expr = sync->GetError();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getError(const UTC_CallbackArgs &args)
  {
    CTestSyncRefRow *sync = static_cast<CTestSyncRefRow *>(args.GetObject());
    return (sync ? const_cast<Expr *>(sync->GetError()) : 0);
  }

  //------------------------------------------------------------------------------
  void initCellCallbackFuncs()
  {
    // return if already created
    if (UTC_CallbackFuncs::GetFuncs(ClassName, 0))
      return;

    // creating sequence should match with CallbackIndex
    new UTC_CallbackFuncs(ClassName, getSectionName);
    new UTC_CallbackFuncs(ClassName, getDigSetupStr, 0,          0, 0, 0, getDigSetup);
    new UTC_CallbackFuncs(ClassName, getSyncName);
    new UTC_CallbackFuncs(ClassName, getPrimary,     0,          0, 0, 0, 0, 0, setPrimary);
    new UTC_CallbackFuncs(ClassName, getClkType);
    new UTC_CallbackFuncs(ClassName, getUserValStr,  getUserVal, 0, 0, 0, 0, 0, setUserVal);
    new UTC_CallbackFuncs(ClassName, getActualStr,   getActual);
    new UTC_CallbackFuncs(ClassName, getErrorStr,    getError);
    new UTC_CallbackFuncs(ClassName, getCellLabel);
  }
};

//------------------------------------------------------------------------------
int EVO_CTest::GetNumSyncCellRows() const
{
  return (timingSupport.GetNumSyncRefRows() + 1); // add title row
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumSyncCellCols() const
{
  return syncCellMatrix.GetMaxNumCols();
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetSyncCellData(int row, int col)
{
  if (row < 0 || col < 0 ||
      row >= GetNumSyncCellRows() || col >= GetMaxNumSyncCellCols())
    return UTL_ToolCellData(this, 0);

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  if (row == 0) // column title row
    return UTL_ToolCellData(0, syncCellMatrix.GetCellInfo(row, col));

  CTestSyncRefRow *sync = timingSupport.GetSyncRefRow(row - 1);
  if (!sync)
    return UTL_ToolCellData(this, 0);

  // data row 1
  return UTL_ToolCellData(sync, syncCellMatrix.GetCellInfo(1, col));
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetSyncCellValue(int row, int col, const char *newValue)
{
  if (row <= 0 || col < 0 ||
      row >= GetNumSyncCellRows() || col >= GetMaxNumSyncCellCols())
    return false;

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  CTestSyncRefRow *sync = timingSupport.GetSyncRefRow(row - 1);
  if (!sync)
    return false;

  // data row 1
  const UTL_ToolCellInfo *cellInfo = syncCellMatrix.GetCellInfo(1, col);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(sync, cellInfo->GetCellId1(), row - 1, newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsPrimarySyncCell(int col) const
{
  return (col == Prim);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsUserValSyncCell(int col) const
{
  return (col == UserVal);
}

//------------------------------------------------------------------------------
const UTL_StaticCellRow *EVO_CTest::GetStaticSyncCellMatrix()
{
  return StaticCellMatrix;
}
