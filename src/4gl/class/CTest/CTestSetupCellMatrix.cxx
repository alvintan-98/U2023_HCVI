////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
  //////////////////////////////////////////////////////////
  // Section Table
  //////////////////////////////////////////////////////////

  const char *SecClassName = "EVO_CTest_Section";

  // index to the cell callback functions
  enum CallbackIndex { SectName, TestGroup, Result };

  // section title row
  UTL_StaticCellInfo SecCellInfoRow1[] = {
    { SectName,  -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::EDITABLE,      SecClassName, SectName },
    { -1,        -1, UTL_ToolCellInfo::LABEL,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, SecClassName, -1 }
  };

  // section data row
  UTL_StaticCellInfo SecCellInfoRow2[] = {
    { TestGroup, -1, UTL_ToolCellInfo::OBJECT,
                     UTL_ToolCellInfo::NO_ATTRIBUTES, SecClassName, TestGroup },
    { Result,    -1, UTL_ToolCellInfo::EXPR,
                     UTL_ToolCellInfo::CellAttributes(UTL_ToolCellInfo::OUTPUT_VALUE |
                                                      UTL_ToolCellInfo::NOT_EDITABLE),
                     SecClassName, Result }
  };

  // section data row with no section name
  UTL_StaticCellInfo SecCellInfoRow3[] = {
    { TestGroup, -1, UTL_ToolCellInfo::OBJECT,
                     UTL_ToolCellInfo::NOT_EDITABLE, SecClassName, TestGroup },
    { Result,    -1, UTL_ToolCellInfo::EXPR,
                     UTL_ToolCellInfo::CellAttributes(UTL_ToolCellInfo::OUTPUT_VALUE |
                                                      UTL_ToolCellInfo::NOT_EDITABLE),
                     SecClassName, Result }
  };

  UTL_StaticCellRow StaticSectionCellMatrix[] = {
    { SecCellInfoRow1, sizeof(SecCellInfoRow1) / sizeof(UTL_StaticCellInfo) },
    { SecCellInfoRow2, sizeof(SecCellInfoRow2) / sizeof(UTL_StaticCellInfo) },
    { SecCellInfoRow3, sizeof(SecCellInfoRow3) / sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
  };

  inline int sectionIdx(int col) { return col / 2; }
  inline int testIdx(int row)    { return row > 0 ? row - 1 : -1; }

  inline UTL_ToolCellInfo *getSecCellInfo(UTL_ToolCellMatrix &matrix, int row, int col)
  {
    return const_cast<UTL_ToolCellInfo *>(matrix.GetCellInfo(row > 0 ? 1 : 0, col & 1));
  }

  inline UTL_ToolCellInfo *getSecCellInfo(UTL_ToolCellMatrix &matrix, int col)
  {
    return const_cast<UTL_ToolCellInfo *>(matrix.GetCellInfo(2, col & 1));
  }

  //------------------------------------------------------------------------------
  const char *getSectionName(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetSectionName(args.GetIndex1()) : 0);
  }

  //------------------------------------------------------------------------------
  bool setSectionName(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest && ctest->ChangeSectionName(args.GetIndex1(), args.GetString()));
  }
  
  //------------------------------------------------------------------------------
  const char *getTestGroupName(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetTestName(args.GetIndex1(), args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  const BaseSymbol *getTestGroup(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetTestGroup(args.GetIndex1(), args.GetIndex2()) : 0);
  }

  //------------------------------------------------------------------------------
  ev_type getTestGroupType(const UTC_CallbackArgs &args)
  {
    return EV_UTEST;
  }

  //------------------------------------------------------------------------------
  bool setTestGroup(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      const char *name = args.GetString();
      return (name && *name != '\0'
              ? ctest->ReplaceTestInSection(args.GetIndex1(), args.GetIndex2(), name, true)
              : ctest->RemoveTestFromSection(args.GetIndex1(), args.GetIndex2()));
    }
    return false;
  }
  
  //------------------------------------------------------------------------------
  const char *getTestGroupToolTip(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      EVO_FlowNode *testGrp = ctest->GetTestGroup(args.GetIndex1(), args.GetIndex2());
      if (testGrp) {
        const Expr *expr = testGrp->GetTestIDExpr();
        if (expr)
          return expr->GetValue(NATURAL_FORMAT);
      }
    }
    return 0;
  }
  
  //------------------------------------------------------------------------------
  const char *getResultStr(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      Expr *expr = ctest->GetTestResult(args.GetIndex1(), args.GetIndex2());
      if (expr)
        return expr->GetEnumValueOnly(expr->GetDisplaySite());
    }
    return 0;
  }
  
  //------------------------------------------------------------------------------
  Expr *getResult(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetTestResult(args.GetIndex1(), args.GetIndex2()) : 0);
  }
  
  //------------------------------------------------------------------------------
  const ExprType &getResultType(const UTC_CallbackArgs &args)
  {
    static ExprType dflt;
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      Expr *expr = ctest->GetTestResult(args.GetIndex1(), args.GetIndex2());
      if (expr)
        return expr->GetExprType();
    }
    return dflt;
  }

  //------------------------------------------------------------------------------
  void initCellCallbackFuncs()
  {
    // return if already created
    if (UTC_CallbackFuncs::GetFuncs(SecClassName, 0))
      return;

    // creating sequence should match with CallbackIndex
    new UTC_CallbackFuncs(SecClassName, getSectionName,   0, 0, 0, 0, 0, 0, setSectionName);
    new UTC_CallbackFuncs(SecClassName, getTestGroupName, 0, 0, 0, 0,
                                        getTestGroup, getTestGroupType, setTestGroup,
                                        0, getTestGroupToolTip);
    new UTC_CallbackFuncs(SecClassName, getResultStr, getResult, getResultType);
  }


  //////////////////////////////////////////////////////////
  // Attributes Table
  //////////////////////////////////////////////////////////

  const char *AttrClassName = "EVO_CTest_Attr";

  // index to the cell callback functions
  enum AttrCallbackIndex { SectionName, Attribute };

  // section title row
  UTL_StaticCellInfo AttrCellInfoRow1[] = {
    { SectionName, -1, UTL_ToolCellInfo::LABEL,
                   UTL_ToolCellInfo::NO_ATTRIBUTES, AttrClassName, SectionName }
  };

  // section attribute row
  // for now NOT_EDITABLE until instrument attributes are supported
  UTL_StaticCellInfo AttrCellInfoRow2[] = {
    { Attribute, -1, UTL_ToolCellInfo::STRING,
                     UTL_ToolCellInfo::NOT_EDITABLE, AttrClassName, Attribute }
  };

  UTL_StaticCellRow StaticAttrCellMatrix[] = {
    { AttrCellInfoRow1, sizeof(AttrCellInfoRow1) / sizeof(UTL_StaticCellInfo) },
    { AttrCellInfoRow2, sizeof(AttrCellInfoRow2) / sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
  };
    
  //------------------------------------------------------------------------------
  const char *getAttributes(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    return (ctest ? ctest->GetAttributes(args.GetIndex1()) : 0);
  }

  //------------------------------------------------------------------------------
  bool setAttributes(const UTC_CallbackArgs &args)
  {
    EVO_CTest *ctest = static_cast<EVO_CTest *>(args.GetObject());
    if (ctest) {
      ctest->SetAttributes(args.GetIndex1(), args.GetString());
      return true;
    }
    return false;
  }

  //------------------------------------------------------------------------------
  void initAttrCellCallbackFuncs()
  {
    // return if already created
    if (UTC_CallbackFuncs::GetFuncs(AttrClassName, 0))
      return;

    // creating sequence should match with CallbackIndex
    new UTC_CallbackFuncs(AttrClassName, getSectionName);
    new UTC_CallbackFuncs(AttrClassName, getAttributes, 0, 0, 0, 0, 0, 0, setAttributes);
  }
};


//------------------------------------------------------------------------------
int EVO_CTest::GetNumSectionCellRows() const
{
  int max      = 0;
  int numSects = NumSections();
  for (int idx = 0; idx < numSects; ++idx) {
    int num = GetNumTestsInSection(idx);
    if (num > max)
      max = num;
  }

  return (max + 2); // add title row & extra end row
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumSectionCellCols() const
{
  return (NumSections() + 1) * 2; // add extra end columns
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetSectionCellData(int row, int col)
{
  int numCols = GetMaxNumSectionCellCols();
  if (row < 0 || col < 0 || row >= GetNumSectionCellRows() || col >= numCols ||
      testIdx(row) > GetNumTestsInSection(sectionIdx(col)))
    return UTL_ToolCellData(this, 0);

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  // get cell info
  UTL_ToolCellInfo *cellInfo = (row > 0 && col >= numCols - 2) // if extra columns
                               ? getSecCellInfo(sectionCellMatrix, col)
                               : getSecCellInfo(sectionCellMatrix, row, col);
  if (cellInfo) {
    cellInfo->SetCellId1(sectionIdx(col));
    if (row > 0)
      cellInfo->SetCellId2(testIdx(row));
  }

  return UTL_ToolCellData(this, cellInfo);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetSectionCellValue(int row, int col, const char *newValue)
{
  int section = sectionIdx(col);
  int test    = testIdx(row);

  if (row < 0 || col < 0 ||
      row >= GetNumSectionCellRows() || col >= GetMaxNumSectionCellCols() ||
      test > GetNumTestsInSection(section))
    return false;

  // initialize callback functions if not done yet
  initCellCallbackFuncs();

  // append a new section if setting section name to the extra column
  if (row == 0 && section == NumSections())
    return (AddSection(newValue) >= 0);

  // append a new test group if setting test group to the end row
  if (test == GetNumTestsInSection(section)) {
    AddTestToSection(section, newValue, true, true);
    return true;
  }

  // get row cell info 
  const UTL_ToolCellInfo *cellInfo = getSecCellInfo(sectionCellMatrix, row, col);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(this, section, test, newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
void EVO_CTest::InsertSectionCellCol(int col, const char *section)
{
  InsertSection(sectionIdx(col), section);
}

//------------------------------------------------------------------------------
void EVO_CTest::DeleteSectionCellCol(int col)
{
  RemoveSection(sectionIdx(col));
}

//------------------------------------------------------------------------------
void EVO_CTest::InsertSectionCellRow(int row, int col, const char *testGrp)
{
  int section = sectionIdx(col);
  int test    = testIdx(row);

  if (test >= GetNumTestsInSection(section))
    AddTestToSection(section, testGrp, true, true);
  else
    InsertTestInSection(section, test, testGrp, true);
}

//------------------------------------------------------------------------------
void EVO_CTest::DeleteSectionCellRow(int row, int col)
{
  RemoveTestFromSection(sectionIdx(col), testIdx(row));
}

//------------------------------------------------------------------------------
const UTL_StaticCellRow *EVO_CTest::GetStaticSectionCellMatrix()
{
  return StaticSectionCellMatrix;
}


//------------------------------------------------------------------------------
int EVO_CTest::GetNumAttrCellRows() const
{
  return 2; // title and data
}

//------------------------------------------------------------------------------
int EVO_CTest::GetMaxNumAttrCellCols() const
{
  return NumSections();
}

//------------------------------------------------------------------------------
UTL_ToolCellData EVO_CTest::GetAttrCellData(int row, int col)
{
  if (row < 0 || col < 0 || row >= GetNumAttrCellRows() || col >= GetMaxNumAttrCellCols())
    return UTL_ToolCellData(this, 0);

  // initialize callback functions if not done yet
  initAttrCellCallbackFuncs();

  // get cell info
  UTL_ToolCellInfo *cellInfo =
                    const_cast<UTL_ToolCellInfo *>(attrCellMatrix.GetCellInfo(row, 0));
  if (cellInfo)
    cellInfo->SetCellId1(col);

  return UTL_ToolCellData(this, cellInfo);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetAttrCellValue(int row, int col, const char *newValue)
{
  if (row <= 0 || col < 0 || row >= GetNumAttrCellRows() || col >= GetMaxNumAttrCellCols())
    return false;

  // initialize callback functions if not done yet
  initAttrCellCallbackFuncs();

  // get data row cell info 
  const UTL_ToolCellInfo *cellInfo = attrCellMatrix.GetCellInfo(1, 0);
  if (!cellInfo || !cellInfo->GetSetValueCB())
    return false;

  // call the set value function of the cell
  UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
  UTC_CallbackArgs args(this, col, 0, newValue);
  return (*fn)(args);
}

//------------------------------------------------------------------------------
const UTL_StaticCellRow *EVO_CTest::GetStaticAttrCellMatrix()
{
  return StaticAttrCellMatrix;
}
