////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
  const char *ClassName = "EVO_CTest_Digital";
  const char *On        = "on";
  const char *Off       = "off";

  // index to the cell callback functions
  enum CallbackIndex { Section, DigSetup, WaveformRef, Prim,
                       ClkType, UserVal, Actual, Error, MaxCol, ColLabel = MaxCol };

  // indexed by CallbackIndex
  const char *CellLabels[] = { "Section", "Digital Setup", "Waveform Ref", "Primary Period",
                               "Clk Type", "User Value", "Actual", "Error" };

  // digital timing title row
  UTL_StaticCellInfo CellInfoRow1[] = {
    { Section,  -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { DigSetup, -1, UTL_ToolCellInfo::LABEL,
                    UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { WaveformRef,  -1, UTL_ToolCellInfo::LABEL,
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

  // digital timing data row for T0
  UTL_StaticCellInfo CellInfoRow2[] = {
    { Section,  -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Section },
    { DigSetup, -1, UTL_ToolCellInfo::OBJECT,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, DigSetup },
    { WaveformRef,  -1, UTL_ToolCellInfo::STRING,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, WaveformRef },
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

  // digital timing data row for C0 - C3
  UTL_StaticCellInfo CellInfoRow3[] = {
    { -1,       -1, UTL_ToolCellInfo::NO_CELL,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, -1 },
    { -1,       -1, UTL_ToolCellInfo::NO_CELL,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, -1 },
    { -1,       -1, UTL_ToolCellInfo::NO_CELL,
                    UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, -1 },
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
    { CellInfoRow3, sizeof(CellInfoRow3) / sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
  };

  ExprType DefaultType;

  //------------------------------------------------------------------------------
  inline int getCellRow(CTestDigitalRow &digital)
  {
    return (digital.GetRowType() == CTestDigitalRow::Type_T0 ? 1 : 2); // CellInfoRow2/3
  }

  //------------------------------------------------------------------------------
  const char *getCellLabel(const UTC_CallbackArgs &args)
  {
    int index = args.GetIndex1();
    return (index >= 0 && index < MaxCol ? CellLabels[index] : 0);
  }

  //------------------------------------------------------------------------------
  const char *getSectionName(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? digital->GetSectionName() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getDigSetupStr(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      EVO_PatSetup *patSetup = digital->GetPatSetup();
      if (patSetup)
        return patSetup->GetName();
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getDigSetup(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? digital->GetPatSetup() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getWaveformRefStr(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? digital->GetWaveformRefName() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getPrimary(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital && digital->GetPrimaryPeriod() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setPrimary(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    EVO_CTest       *ctest   = (digital ? digital->GetParent() : 0);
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

    ctest->SetDigitalRowPrimaryPeriod(args.GetIndex2(), val);
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getClkType(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? digital->GetClkType() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getUserValStr(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetPeriodExpr();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getUserVal(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? const_cast<Expr *>(digital->GetPeriodExpr()) : 0);
  }
    
  //------------------------------------------------------------------------------
  const ExprType &getUserValType(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetPeriodExpr();
      if (expr)
        return expr->GetExprType();
    }
    return DefaultType;
  }

  //------------------------------------------------------------------------------
  bool setUserVal(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? digital->SetUserValue(args.GetString()) : false);
  }

  //------------------------------------------------------------------------------
  const char *getActualStr(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetActualPeriodExpr();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getActual(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? const_cast<Expr *>(digital->GetActualPeriodExpr()) : 0);
  }

  //------------------------------------------------------------------------------
  const ExprType &getActualType(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetActualPeriodExpr();
      if (expr)
        return expr->GetExprType();
    }
    return DefaultType;
  }

  //------------------------------------------------------------------------------
  const char *getErrorStr(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetPeriodErrorExpr();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getError(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    return (digital ? const_cast<Expr *>(digital->GetPeriodErrorExpr()) : 0);
  }

  //------------------------------------------------------------------------------
  const ExprType &getErrorType(const UTC_CallbackArgs &args)
  {
    CTestDigitalRow *digital = static_cast<CTestDigitalRow *>(args.GetObject());
    if (digital) {
      const Expr *expr = digital->GetPeriodErrorExpr();
      if (expr)
        return expr->GetExprType();
    }
    return DefaultType;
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
    new UTC_CallbackFuncs(ClassName, getWaveformRefStr);
    new UTC_CallbackFuncs(ClassName, getPrimary,     0,          0, 0, 0, 0, 0, setPrimary);
    new UTC_CallbackFuncs(ClassName, getClkType);
    new UTC_CallbackFuncs(ClassName, getUserValStr,  getUserVal,
                                     getUserValType, 0, 0, 0, 0, setUserVal);
    new UTC_CallbackFuncs(ClassName, getActualStr,   getActual,  getActualType);
    new UTC_CallbackFuncs(ClassName, getErrorStr,    getError,   getErrorType);
    new UTC_CallbackFuncs(ClassName, getCellLabel);
  }
};

//------------------------------------------------------------------------------
int EVO_CTest::GetNumDigitalCellRows() const
{
  return (timingSupport.GetNumDigitalRows() + 1); // add title row
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumDigitalCellCols() const
{
  return digitalCellMatrix.GetMaxNumCols();
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetDigitalCellData(int row, int col)
{
  if (row < 0 || col < 0 ||
      row >= GetNumDigitalCellRows() || col >= GetMaxNumDigitalCellCols())
    return UTL_ToolCellData(this, 0);

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  if (row == 0) // column title row
    return UTL_ToolCellData(0, digitalCellMatrix.GetCellInfo(row, col));

  CTestDigitalRow *digital = timingSupport.GetDigitalRow(row - 1);
  if (!digital)
    return UTL_ToolCellData(this, 0);

  // data row
  return UTL_ToolCellData(digital, digitalCellMatrix.GetCellInfo(getCellRow(*digital), col));
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetDigitalCellValue(int row, int col, const char *newValue)
{
  if (row <= 0 || col < 0 ||
      row >= GetNumDigitalCellRows() || col >= GetMaxNumDigitalCellCols())
    return false;

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  CTestDigitalRow *digital = timingSupport.GetDigitalRow(row - 1);
  if (!digital)
    return false;

  // data row
  const UTL_ToolCellInfo *cellInfo = digitalCellMatrix.GetCellInfo(getCellRow(*digital), col);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(digital, cellInfo->GetCellId1(), row - 1, newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsPrimaryDigitalCell(int col) const
{
  return (col == Prim);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsUserValDigitalCell(int col) const
{
  return (col == UserVal);
}

//------------------------------------------------------------------------------
const UTL_StaticCellRow *EVO_CTest::GetStaticDigitalCellMatrix()
{
  return StaticCellMatrix;
}
