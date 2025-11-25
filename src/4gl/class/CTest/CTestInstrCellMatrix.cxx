////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
  const char *ClassName = "EVO_CTest_Instr";
  const char *On        = "on";
  const char *Off       = "off";

  // index to the cell callback functions
  enum CallbackIndex { Section, DigSetup, Tag, InstrPins, Prim, ClkType,
                       UserVal, Actual, Error, MaxCol, ColLabel = MaxCol };

  // indexed by CallbackIndex
  const char *CellLabels[] = { "Section", "Digital Setup", "Tag", "Instrument Pins",
                               "Primary Period", "Clk Type",
                               "User Value", "Actual", "Error" };

  // instrument timing title row
  UTL_StaticCellInfo CellInfoRow1[] = {
    { Section,   -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { DigSetup,  -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Tag,       -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { InstrPins, -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Prim,      -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { ClkType,   -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { UserVal,   -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Actual,    -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel },
    { Error,     -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, ColLabel }
  };

  // instrument timing data row
  UTL_StaticCellInfo CellInfoRow2[] = {
    { Section,   -1, UTL_ToolCellInfo::STRING,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Section },
    { DigSetup,  -1, UTL_ToolCellInfo::OBJECT,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, DigSetup },
    { Tag,       -1, UTL_ToolCellInfo::STRING,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Tag },
    { InstrPins, -1, UTL_ToolCellInfo::EXPR,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, InstrPins },
    { Prim,      -1, UTL_ToolCellInfo::BOOL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, Prim },
    { ClkType,   -1, UTL_ToolCellInfo::STRING,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, ClkType },
    { UserVal,   -1, UTL_ToolCellInfo::EXPR,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, ClassName, UserVal },
    { Actual,    -1, UTL_ToolCellInfo::EXPR,
                     UTL_ToolCellInfo::NOT_EDITABLE,  ClassName, Actual },
    { Error,     -1, UTL_ToolCellInfo::EXPR,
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
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? instr->GetSectionName() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getDigSetupStr(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      EVO_PatSetup *patSetup = instr->GetPatSetup();
      if (patSetup)
        return patSetup->GetName();
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getDigSetup(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? instr->GetPatSetup() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getTag(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? instr->GetTag() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getInstrPinsStr(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetInstrPins();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getInstrPins(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? const_cast<Expr *>(instr->GetInstrPins()) : 0);
  }

  //------------------------------------------------------------------------------
  const char *getPrimary(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr && instr->GetPrimaryPeriod() ? On : Off);
  }

  //------------------------------------------------------------------------------
  bool setPrimary(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    EVO_CTest     *ctest   = (instr ? instr->GetParent() : 0);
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

    ctest->SetInstrRowPrimaryPeriod(args.GetIndex2(), val);
    return true;
  }

  //------------------------------------------------------------------------------
  const char *getClkType(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? instr->GetClkType() : 0);
  }

  //------------------------------------------------------------------------------
  const char *getUserValStr(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetUserValue();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getUserVal(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? const_cast<Expr *>(instr->GetUserValue()) : 0);
  }

  //------------------------------------------------------------------------------
  const ExprType &getUserValType(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetUserValue();
      if (expr)
        return expr->GetExprType();
    }
    return DefaultType;
  }

  //------------------------------------------------------------------------------
  bool setUserVal(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? instr->SetUserValue(args.GetString()) : false);
  }

  //------------------------------------------------------------------------------
  const char *getActualStr(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetActual();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getActual(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? const_cast<Expr *>(instr->GetActual()) : 0);
  }

  //------------------------------------------------------------------------------
  const ExprType &getActualType(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetActual();
      if (expr)
        return expr->GetExprType();
    }
    return DefaultType;
  }

  //------------------------------------------------------------------------------
  const char *getErrorStr(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetError();
      if (expr)
        return expr->DisplayCell(args.GetDisplayMode());
    }
    return 0;
  }

  //------------------------------------------------------------------------------
  Expr *getError(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    return (instr ? const_cast<Expr *>(instr->GetError()) : 0);
  }

  //------------------------------------------------------------------------------
  const ExprType &getErrorType(const UTC_CallbackArgs &args)
  {
    CTestInstrRow *instr = static_cast<CTestInstrRow *>(args.GetObject());
    if (instr) {
      const Expr *expr = instr->GetError();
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
    new UTC_CallbackFuncs(ClassName, getDigSetupStr,  0,          0, 0, 0, getDigSetup);
    new UTC_CallbackFuncs(ClassName, getTag);
    new UTC_CallbackFuncs(ClassName, getInstrPinsStr, getInstrPins);
    new UTC_CallbackFuncs(ClassName, getPrimary,      0,          0, 0, 0, 0, 0, setPrimary);
    new UTC_CallbackFuncs(ClassName, getClkType);
    new UTC_CallbackFuncs(ClassName, getUserValStr,   getUserVal,
                                     getUserValType, 0, 0, 0, 0, setUserVal);
    new UTC_CallbackFuncs(ClassName, getActualStr,    getActual,  getActualType);
    new UTC_CallbackFuncs(ClassName, getErrorStr,     getError,   getErrorType);
    new UTC_CallbackFuncs(ClassName, getCellLabel);
  }
};

//------------------------------------------------------------------------------
int EVO_CTest::GetNumInstrCellRows() const
{
  return (timingSupport.GetNumInstrRows() + 1); // add title row
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumInstrCellCols() const
{
  return instrCellMatrix.GetMaxNumCols();
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetInstrCellData(int row, int col)
{
  if (row < 0 || col < 0 ||
      row >= GetNumInstrCellRows() || col >= GetMaxNumInstrCellCols())
    return UTL_ToolCellData(this, 0);

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  if (row == 0) // column title row
    return UTL_ToolCellData(0, instrCellMatrix.GetCellInfo(row, col));

  CTestInstrRow *instr = timingSupport.GetInstrRow(row - 1);
  if (!instr)
    return UTL_ToolCellData(this, 0);

  // data row 1
  return UTL_ToolCellData(instr, instrCellMatrix.GetCellInfo(1, col));
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetInstrCellValue(int row, int col, const char *newValue)
{
  if (row <= 0 || col < 0 ||
      row >= GetNumInstrCellRows() || col >= GetMaxNumInstrCellCols())
    return false;

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  CTestInstrRow *instr = timingSupport.GetInstrRow(row - 1);
  if (!instr)
    return false;

  // data row 1
  const UTL_ToolCellInfo *cellInfo = instrCellMatrix.GetCellInfo(1, col);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(instr, cellInfo->GetCellId1(), row - 1, newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsPrimaryInstrCell(int col) const
{
  return (col == Prim);
}

//------------------------------------------------------------------------------
bool EVO_CTest::IsUserValInstrCell(int col) const
{
  return (col == UserVal);
}

//------------------------------------------------------------------------------
const UTL_StaticCellRow *EVO_CTest::GetStaticInstrCellMatrix()
{
  return StaticCellMatrix;
}
