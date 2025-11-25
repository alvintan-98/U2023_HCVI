//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_ToolCellMatrix.cpp
// Created: Jul 24, 2007
// Description:
//

#include <UTL_ToolCellMatrix.h>
#include <symtab.hxx>
#include <sstream>

// Use this row to mark the end of a static matrix table
UTL_StaticCellInfo UTL_StaticCellInfo::NullRow[] = 
{ 
  {
    -1,
    -1,
    UTL_ToolCellInfo::NO_CELL,
    UTL_ToolCellInfo::NO_ATTRIBUTES,
    NULL,
    -1
  }
};

const int UTL_StaticCellInfo::NumNullRows =
    sizeof(UTL_StaticCellInfo::NullRow)/sizeof(UTL_StaticCellInfo);



////////////////////////////////////////////////////////////////////////////////
//
//  UTC_CallbackFuncs
//
////////////////////////////////////////////////////////////////////////////////
UTC_CallbackFuncs **UTC_CallbackFuncs::CBTable = NULL;
int UTC_CallbackFuncs::CBTableSize = 500;
int UTC_CallbackFuncs::CBTableEntries = 0;

UTC_CallbackFuncs::UTC_CallbackFuncs(const char *cName, DisplayStrFn dFn,
                                     ExprFn eFn, ExprTypeFn etFn, 
                                     ExprTypesFn etsFn, ExprFindersFn efFn, ObjectFn oFn,
                                     ObjectTypeFn otFn, SetValueFn sFn,
                                     BreakpointFn bFn, TooltipFn ttFn, 
				     DescriptionFn descFn, SubObjectFn subFn,
                                     BlockLocalFn blockFn)
  : className(cName),
    displayStrFn(dFn),
    exprFn(eFn),
    exprTypeFn(etFn),
    exprTypesFn(etsFn),
    exprFindersFn(efFn),
    objFn(oFn),
    objTypeFn(otFn),
    setValueFn(sFn),
    breakpointFn(bFn),
    tooltipFn(ttFn),
    descriptionFn(descFn),
    subObjFn(subFn),
    blockLocalFn(blockFn)
{
  // put myself in the table
  if (CBTable == NULL) {
    CBTable = new UTC_CallbackFuncs*[CBTableSize];
    memset(CBTable, 0, CBTableSize * sizeof (UTC_CallbackFuncs*));
  }
  else if (CBTableEntries == CBTableSize) {
    // Resize the table
    int newSize = CBTableSize * 2;
    UTC_CallbackFuncs **newTable = new UTC_CallbackFuncs*[newSize];
    memcpy(newTable, CBTable, CBTableSize * sizeof (UTC_CallbackFuncs*));
    memset(newTable+CBTableSize, 0, CBTableSize * sizeof (UTC_CallbackFuncs*));
    delete [] CBTable;
    CBTable = newTable;
  }
  CBTable[CBTableEntries++] = this;
}


UTC_CallbackFuncs* UTC_CallbackFuncs::GetFuncs(const char *cName, int index)
{
  UTC_CallbackFuncs *funcs = NULL;
  if (cName) 
  {
    for (int i = 0; i < CBTableEntries && index >= 0; i++) {
      // find the first entry for the given class
      if (CBTable[i]->className == cName) {

        // make sure the index is within the remaining table entries
        if (i + index  <  CBTableEntries)
          funcs = CBTable[i + index];

        // we found the entries for the class, so exit the loop
        break;
      }
    }
  }
  return funcs;
}



////////////////////////////////////////////////////////////////////////////////
//
//  UTL_ToolCellInfo 
//
////////////////////////////////////////////////////////////////////////////////

UTL_ToolCellInfo::UTL_ToolCellInfo(int row, int col, CellType cType,
                                   CellAttributes cAttr, 
                                   const char *cName, int offset)
  : cellId1(row),
    cellId2(col),
    cellType(cType),
    cellAttr(cAttr),
    className(cName, BASE_SHARED_SHMINFO),
    offsetIndex(offset)
{
}


UTL_ToolCellInfo::UTL_ToolCellInfo(const UTL_ToolCellInfo &other)
  : cellId1(-1), cellId2(-1), cellType(NO_CELL), cellAttr(NO_ATTRIBUTES), 
    className(), offsetIndex(-1)
{
  *this = other;
}


UTL_ToolCellInfo::UTL_ToolCellInfo(const UTL_StaticCellInfo &other)
  : cellId1(-1), cellId2(-1), cellType(NO_CELL), cellAttr(NO_ATTRIBUTES), 
    className(), offsetIndex(-1)
{
  *this = other;
}


UTL_ToolCellInfo& UTL_ToolCellInfo::operator=(const UTL_ToolCellInfo &cellInfo)
{
  cellId1 = cellInfo.cellId1;
  cellId2 = cellInfo.cellId2;
  cellType = cellInfo.cellType;
  cellAttr = cellInfo.cellAttr;
  className.strcpy(cellInfo.className, BASE_SHARED_SHMINFO);
  offsetIndex = cellInfo.offsetIndex;
  
  return *this;
}


UTL_ToolCellInfo& UTL_ToolCellInfo::operator=(const UTL_StaticCellInfo &cellInfo)
{
  cellId1 = cellInfo.cellId1;
  cellId2 = cellInfo.cellId2;
  cellType = cellInfo.cellType;
  cellAttr = cellInfo.cellAttr;
  className.strcpy(cellInfo.className, BASE_SHARED_SHMINFO);
  offsetIndex = cellInfo.offsetIndex;

  return *this;
}
 
const char *UTL_ToolCellInfo::GetCellTypeString() const
{
    static const char *cellTypeStrArray[] = {"NO_CELL", "LABEL", "STRING", "EXPR", "OBJECT", "BREAKPOINT"};
    return cellTypeStrArray[cellType];
}

const char *UTL_ToolCellInfo::GetCellAttributesString() const
{
    static char cellAttrStr[1024];
    std::stringstream str{};

    // strcpy(cellAttrStr, "");
    if (cellAttr == NO_ATTRIBUTES) str << "NO_ATTRIBUTES";
    else {
        if (cellAttr & INPUT_VALUE)         str << "INPUT_VALUE";
        if (cellAttr & OUTPUT_VALUE)        str << " OUTPUT_VALUE";
        if (cellAttr & PARAM_GROUP_LABEL)   str << " PARAM_GROUP_LABEL";
        if (cellAttr & ARRAY_OF_ELEMENT)    str << " ARRAY_OF_ELEMENT";
        if (cellAttr & HAS_TOP_EDGE)        str << " HAS_TOP_EDGE";
        if (cellAttr & HAS_BOTTOM_EDGE)     str << " HAS_BOTTOM_EDGE";
        if (cellAttr & HAS_LEFT_EDGE)       str << " HAS_LEFT_EDGE";
        if (cellAttr & HAS_RIGHT_EDGE)      str << " HAS_RIGHT_EDGE";
        if (cellAttr & IS_PARAM_GROUP_CELL) str << " IS_PARAM_GROUP_CELL";
        if (cellAttr & IS_BUILT_IN_VALUE)   str << " IS_BUILT_IN_VALUE";
        if (cellAttr & COLLAPSIBLE)         str << " COLLAPSIBLE";
        if (cellAttr & REDUNDANT_DATA)      str << " REDUNDANT_DATA";
        if (cellAttr & NOT_EDITABLE)        str << " NOT_EDITABLE";
        if (cellAttr & EDITABLE)            str << " EDITABLE";
        if (cellAttr & IS_INHERITED)        str << " IS_INHERITED";
        if (cellAttr & DISABLED)            str << " DISABLED";
    }
    strcpy(cellAttrStr, str.str().c_str());

    return cellAttrStr;
}


void UTL_ToolCellInfo::DebugDump(FILE *file, int indent) const
{
    fprintf(file, "cellId1 = %d cellId2 = %d className = %s offsetIndex = %d \n", cellId1, cellId2, (char *)className, offsetIndex);
    fprintf(file, "%scellType = %s cellAttr = %s\n", Indent(indent+1), GetCellTypeString(), GetCellAttributesString());
}

UTC_CallbackFuncs::DisplayStrFn UTL_ToolCellInfo::GetDisplayStrCB() const
{
  UTC_CallbackFuncs::DisplayStrFn displayStrFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    displayStrFn = cb->GetDisplayStrCB();
  
  return displayStrFn;
}


UTC_CallbackFuncs::ExprFn UTL_ToolCellInfo::GetExprCB() const
{
  UTC_CallbackFuncs::ExprFn exprFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    exprFn = cb->GetExprCB();
  
  return exprFn;
}


UTC_CallbackFuncs::ExprTypeFn UTL_ToolCellInfo::GetExprTypeCB() const
{
  UTC_CallbackFuncs::ExprTypeFn exprTypeFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    exprTypeFn = cb->GetExprTypeCB();
  
  return exprTypeFn;
}


UTC_CallbackFuncs::ExprTypesFn UTL_ToolCellInfo::GetExprTypesCB() const
{
  UTC_CallbackFuncs::ExprTypesFn exprTypesFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    exprTypesFn = cb->GetExprTypesCB();
  
  return exprTypesFn;
}


UTC_CallbackFuncs::ExprFindersFn UTL_ToolCellInfo::GetExprFindersCB() const
{
  UTC_CallbackFuncs::ExprFindersFn exprFindersFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    exprFindersFn = cb->GetExprFindersCB();
  
  return exprFindersFn;
}


UTC_CallbackFuncs::ObjectFn UTL_ToolCellInfo::GetObjectCB() const
{
  UTC_CallbackFuncs::ObjectFn objFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    objFn = cb->GetObjectCB();
  
  return objFn;
}


UTC_CallbackFuncs::ObjectTypeFn UTL_ToolCellInfo::GetObjectTypeCB() const
{
  UTC_CallbackFuncs::ObjectTypeFn objTypeFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    objTypeFn = cb->GetObjectTypeCB();
  
  return objTypeFn;
}


UTC_CallbackFuncs::SetValueFn UTL_ToolCellInfo::GetSetValueCB() const
{
  UTC_CallbackFuncs::SetValueFn setValueFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    setValueFn = cb->GetSetValueCB();
  
  return setValueFn;
}


UTC_CallbackFuncs::BreakpointFn UTL_ToolCellInfo::GetBreakpointCB() const
{
  UTC_CallbackFuncs::BreakpointFn breakpointFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    breakpointFn = cb->GetBreakpointCB();
  
  return breakpointFn;
}


UTC_CallbackFuncs::TooltipFn UTL_ToolCellInfo::GetTooltipCB() const
{
  UTC_CallbackFuncs::TooltipFn tooltipFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    tooltipFn = cb->GetTooltipCB();
  
  return tooltipFn;
}


UTC_CallbackFuncs::DescriptionFn UTL_ToolCellInfo::GetDescriptionCB() const
{
  UTC_CallbackFuncs::DescriptionFn descriptionFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    descriptionFn = cb->GetDescriptionCB();
  
  return descriptionFn;
}


UTC_CallbackFuncs::SubObjectFn UTL_ToolCellInfo::GetSubObjectCB() const
{
  UTC_CallbackFuncs::SubObjectFn subObjFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    subObjFn = cb->GetSubObjectCB();
  
  return subObjFn;
}


UTC_CallbackFuncs::BlockLocalFn UTL_ToolCellInfo::GetBlockLocalCB() const
{
  UTC_CallbackFuncs::BlockLocalFn blockFn = NULL;
  UTC_CallbackFuncs *cb = FindCallbackFuncs();
  if (cb)
    blockFn = cb->GetBlockLocalCB();

  return blockFn;
}


UTC_CallbackFuncs* UTL_ToolCellInfo::FindCallbackFuncs() const
{
  return UTC_CallbackFuncs::GetFuncs(className, offsetIndex);
}


////////////////////////////////////////////////////////////////////////////////
//
//  UTL_ToolCellData
//
////////////////////////////////////////////////////////////////////////////////
UTL_ToolCellInfo::CellType UTL_ToolCellData::GetCellType() const
{
  UTL_ToolCellInfo::CellType cellType = UTL_ToolCellInfo::NO_CELL;

  if (cellInfo != NULL)
    cellType = cellInfo->GetCellType();
    
  return cellType;
}

UTL_ToolCellInfo::CellAttributes UTL_ToolCellData::GetCellAttributes() const
{
  UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::NO_ATTRIBUTES;

  if (cellInfo != NULL)
    cellAttr = cellInfo->GetCellAttributes();
    
  return cellAttr;
}


const char* UTL_ToolCellData::GetDisplayString(ev_ExprDisplayMode displayMode) const
{
  const char *displayStr = NULL;

  if (cellInfo != NULL) {
    UTC_CallbackFuncs::DisplayStrFn fn = cellInfo->GetDisplayStrCB();
    if (fn != NULL)
    {
      UTC_CallbackArgs args(object, cellInfo->GetCellId1(),
                            cellInfo->GetCellId2(), displayMode);
      displayStr = (*fn)(args);
    }
  }
    
  return displayStr;
}


Expr* UTL_ToolCellData::GetExpr()
{
  Expr *expr = NULL;

  if (cellInfo != NULL) {
    UTC_CallbackFuncs::ExprFn fn = cellInfo->GetExprCB();
    if (fn != NULL)
    {
     UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
                           cellInfo->GetCellId2());
     expr = (*fn)(args);
    }
  }
    
  return expr;
}

const ExprType& UTL_ToolCellData::GetExprType()
{
  static ExprType default_rtn;
  if (cellInfo != NULL) {
    UTC_CallbackFuncs::ExprTypeFn fn = cellInfo->GetExprTypeCB();
    if (fn != NULL)
    {
     UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
                           cellInfo->GetCellId2());
      return (*fn)(args);
    }
  }
    
  return default_rtn;
}

const ExprTypeArray* UTL_ToolCellData::GetExprTypes()
{
  const ExprTypeArray *exprTypes = NULL;
  if (cellInfo != NULL) {
    UTC_CallbackFuncs::ExprTypesFn fn = cellInfo->GetExprTypesCB();
    if (fn != NULL)
    {
     UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
                           cellInfo->GetCellId2());
     exprTypes = (*fn)(args);
    }
  }
    
  return exprTypes;
}

ExprFinderMetaObject* UTL_ToolCellData::GetExprFinders()
{
  ExprFinderMetaObject *finders = NULL;
  if (cellInfo != NULL) {
    UTC_CallbackFuncs::ExprFindersFn fn = cellInfo->GetExprFindersCB();
    if (fn != NULL)
    {
     UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
                           cellInfo->GetCellId2());
     finders = (*fn)(args);
    }
  }

  return finders;
}

const BaseSymbol* UTL_ToolCellData::GetObject() const
{
  const BaseSymbol *obj = NULL;

  if (cellInfo != NULL) {
    UTC_CallbackFuncs::ObjectFn fn = cellInfo->GetObjectCB();
    if (fn != NULL)
    {
     UTC_CallbackArgs args(object, cellInfo->GetCellId1(),
                           cellInfo->GetCellId2());
     obj = (*fn)(args);
    }
  }
    
  return obj;
}

ev_type UTL_ToolCellData::GetObjectType() const
{
  ev_type objType = EV_NOTHING;

  if (cellInfo != NULL) {
    UTC_CallbackArgs args(object, cellInfo->GetCellId1(), cellInfo->GetCellId2());
    UTC_CallbackFuncs::ObjectTypeFn fn = cellInfo->GetObjectTypeCB();
    if (fn != NULL)
      objType = (*fn)(args);
    else {
      UTC_CallbackFuncs::ObjectFn ofn = cellInfo->GetObjectCB();
      if (ofn != NULL) {
        const BaseSymbol *obj = (*ofn)(args);
        if (obj != NULL)
          objType = obj->GetType();
      }
    }
  }
    
  return objType;
}

const char* UTL_ToolCellData::GetBreakpointState() const
{
  const char *bpstate;
  if (object != NULL) {
    UTC_CallbackFuncs::BreakpointFn fn = cellInfo->GetBreakpointCB();
    if (fn != NULL) {
	UTC_CallbackArgs args(object);
	bpstate = (*fn)(args);
    }
  }

  return bpstate;
}


const char* UTL_ToolCellData::GetTooltipStr() const
{
  const char *tooltipstr = NULL;  
  if (object != NULL) {
    UTC_CallbackFuncs::TooltipFn fn = cellInfo->GetTooltipCB();
    if (fn != NULL) {
	UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
			      cellInfo->GetCellId2());
	tooltipstr = (*fn)(args);
    }
  }

  return tooltipstr;
}

const char* UTL_ToolCellData::GetDescriptionStr() const
{
  const char *descriptionstr = NULL;
  if (object != NULL) {
    UTC_CallbackFuncs::DescriptionFn fn = cellInfo->GetDescriptionCB();
    if (fn != NULL) {
	UTC_CallbackArgs args(object, cellInfo->GetCellId1(), 
			      cellInfo->GetCellId2());
	descriptionstr = (*fn)(args);
    }
  }

  return descriptionstr;
}

int UTL_ToolCellData::GetSubObjectIndex() const
{
  if (object != NULL) {
    UTC_CallbackFuncs::SubObjectFn fn = cellInfo->GetSubObjectCB();
    if (fn != NULL) {
	UTC_CallbackArgs args(object, cellInfo->GetCellId1(), cellInfo->GetCellId2());
	return (*fn)(args);
    }
  }

  return -1;
}


bool UTL_ToolCellData::HasMakeLocalSideEffects() const
{
  if (object != NULL) {
    UTC_CallbackFuncs::BlockLocalFn fn = cellInfo->GetBlockLocalCB();
    if (fn != NULL) {
	UTC_CallbackArgs args(object, cellInfo->GetCellId1(), cellInfo->GetCellId2());
	return (*fn)(args);
    }
  }

  return false;
}


////////////////////////////////////////////////////////////////////////////////
//
//  UTL_ToolCellMatrix
//
////////////////////////////////////////////////////////////////////////////////

UTL_ToolCellMatrix::UTL_ToolCellMatrix()
  : cellMatrix(BASE_SHMINFO, 2, 0)
{
}

UTL_ToolCellMatrix::UTL_ToolCellMatrix(const UTL_StaticCellRow *staticMatrix)
  : cellMatrix(BASE_SHMINFO, 2, 0)
{
  if (staticMatrix != NULL) {
    // first walk the static data to see how many rows there are
    // the last entry is indicated by a NO_CELL cell type
    int numRows = 0;
    for (int row = 0; numRows == 0; row++)
      if (staticMatrix[row].row->cellType == UTL_ToolCellInfo::NO_CELL &&
          staticMatrix[row].numCols == UTL_StaticCellInfo::NumNullRows)
        numRows = row;

    // The arg to PreSize is the desired index, so need to add 1 to numRows
    cellMatrix.PreSize(numRows+1);
  
    // add the static data to the cell matrix
    for (int row = 0; row < numRows; row++)
      InsertRow(row, staticMatrix[row]);

  }
}


UTL_ToolCellMatrix::~UTL_ToolCellMatrix()
{
  int numRows = GetNumRows();
  Clear(0);
  cellMatrix.Zap();
}


int UTL_ToolCellMatrix::GetNumRows() const
{
  // I may find that I want to track this myself, but for now this will do.
  return cellMatrix.LargestDefined() + 1;
}


int UTL_ToolCellMatrix::GetNumCols(int row) const
{
  int numCols = 0;
  if (ValidRow(row))
    numCols = cellMatrix[row]->LargestDefined() + 1;

  return numCols;
}


int UTL_ToolCellMatrix::GetMaxNumCols() const
{
  int maxCols = 0;
  int numRows = GetNumRows();
  for (int row = 0; row < numRows; row++) {
    int numCols = GetNumCols(row);
    if (numCols > maxCols)
      maxCols = numCols;
  }
  
  return maxCols;
}


bool UTL_ToolCellMatrix::ValidRow(int row) const
{
  return (row >= 0  &&  row < GetNumRows());
}


bool UTL_ToolCellMatrix::ValidIndices(int row, int col) const
{
  bool valid = ValidRow(row);
  if (valid) {
    int numCols = GetNumCols(row);
    valid = (col >= 0  &&  col < numCols);
  }

  return valid;
}


const UTL_ToolCellInfo* UTL_ToolCellMatrix::GetCellInfo(int row, int col) const
{
  UTL_ToolCellInfo *cellInfo = NULL;
  if (ValidIndices(row, col)) {
    UTL_ToolCellInfoArray *rowInfo = cellMatrix[row].dref();
    if (rowInfo != NULL)
      cellInfo = rowInfo->operator[](col).dref();
  }

  return cellInfo;
}


void UTL_ToolCellMatrix::InsertRow(int rowNum, int numCol)
{
  if (ValidRow(rowNum))
    cellMatrix.Skootch(rowNum);

  UTL_ToolCellInfoArray *newRow =
    new(BASE_SHARED_SHMINFO) UTL_ToolCellInfoArray(BASE_SHARED_SHMINFO, 1, numCol);
  cellMatrix[rowNum]= newRow;
}


void UTL_ToolCellMatrix::InsertRow(int rowNum, const UTL_StaticCellRow &rowInfo)
{
  InsertRow(rowNum, rowInfo.numCols);
  AddRowInfo(rowNum, rowInfo);
}


void UTL_ToolCellMatrix::AddRowInfo(int row, const UTL_StaticCellRow &rowInfo)
{
  int numCols = rowInfo.numCols;
  if (numCols > 0) {
    for (int col = 0; col < numCols; col++)
      AddCellInfo(row, col, rowInfo.row[col]);
  }
}


void UTL_ToolCellMatrix::AddCellInfo(int row, int col, UTL_ToolCellInfo *info)
{
  if (ValidRow(row)) {
    UTL_ToolCellInfoArray *rowInfo = cellMatrix[row].dref();
    
    // if there is already something there, delete it
    UTL_ToolCellInfo *cellInfo = rowInfo->operator[](col).dref();
    if (cellInfo)
      delete cellInfo;
    
    rowInfo->operator[](col) = info;
  }
}


void UTL_ToolCellMatrix::AddCellInfo(int row, int col, const UTL_ToolCellInfo &info)
{
  AddCellInfo(row, col, new(BASE_SHARED_SHMINFO) UTL_ToolCellInfo(info));
}


void UTL_ToolCellMatrix::AddCellInfo(int row, int col, const UTL_StaticCellInfo &info)
{
  AddCellInfo(row, col, new(BASE_SHARED_SHMINFO) UTL_ToolCellInfo(info));
}




void UTL_ToolCellMatrix::DeleteRow(int row)
{
  if (ValidRow(row)) {
    UTL_ToolCellInfoArray *rowInfo = cellMatrix[row].dref();
    cellMatrix[row].SetNull();
    cellMatrix.Squeeze(row);

    int numCols = rowInfo->LargestDefined() + 1;
    for (int col = 0; col < numCols; col++) {
      UTL_ToolCellInfo *cellInfo = rowInfo->operator[](col).dref();
      delete cellInfo;
    }

    delete rowInfo;
  }
}


void UTL_ToolCellMatrix::Clear(int startingRow)
{
  if (ValidRow(startingRow)) {
    int numRows = GetNumRows();
    for (int row = startingRow; row < numRows; row++) {
      UTL_ToolCellInfoArray *rowInfo = cellMatrix[row].dref();
      cellMatrix[row].SetNull();

      // I could call DeleteRow here instead of duplicating this code, but then it
      // will Squeeze the cell matrix for every row and I don't want to do that
      int numCols = rowInfo->LargestDefined() + 1;
      for (int col = 0; col < numCols; col++) {
        UTL_ToolCellInfo *cellInfo = rowInfo->operator[](col).dref();
        delete cellInfo;
      }

      delete rowInfo;
    }
  }
}



void UTL_ToolCellMatrix::DebugDump(FILE *file, int indent) const
{
    int numRow = GetNumRows();
    for (int row = 0; row < numRow; row++) {
        int numCol = GetNumCols(row);
        for (int col = 0; col < numCol; col++) {
            //UTL_ToolCellInfo *cellInfo = GetCellInfo(row, col);
            fprintf(file, "%scellInfo[%d, %d]::", EV_NS(BaseSharedObject::Indent(indent)), row, col);
            GetCellInfo(row, col)->DebugDump(file, indent);
        }
    }
}
