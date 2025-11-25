
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTL_FunctionCall.cpp
// Created:     Monday March 10, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/10/08       Initial implementation, diana_UTL_119293
//
////////////////////////////////////////////////////////////////////////////////

#include <UTL_FunctionCall.h>
#include <UTL_BaseMid.h>
#include <GhostExec.hxx>

using namespace UTL;

const int CellMatrixParamRow = 2;

static const char *FUNC_CALL_VALUE_NAME = "Value";

//------------------------------------------------------------------------------
static const char* GetFuncCallBuiltInLabel(const UTC_CallbackArgs &args)
{
  int which = args.GetIndex1();
  if (which == 0)
    return "Exec";
  else if (which == 1)
    return "Return Type";
  else if (which == 2)
    return FUNC_CALL_VALUE_NAME;

  return NULL;
}

static const char* GetFuncCallExecObjectName(const UTC_CallbackArgs &args)
{
  const char *execName = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    execName = funcCall->GetFunctionName();

  return execName;
}

static const BaseSymbol* GetFuncCallExecObject(const UTC_CallbackArgs &args)
{
  const BaseSymbol *obj = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    obj = funcCall->GetFuncDescriptor();

  return obj;
}

static bool SetFuncCallExecObject(const UTC_CallbackArgs &args)
{
  bool status = false;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    status = funcCall->PutFuncDescriptor(args.GetString());

  return status;
}

static const char* GetFuncCallReturnTypeStr(const UTC_CallbackArgs &args)
{
  const char *typeStr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    typeStr = funcCall->GetReturnTypeStr();

  return typeStr;
}

static const char* GetFuncCallValueExprStr(const UTC_CallbackArgs &args)
{
  const char *valStr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    valStr = funcCall->GetReturnValueExprStr(args.GetDisplayMode());

  return valStr;
}

static Expr* GetFuncCallValueExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    expr = (Expr*)(funcCall->GetReturnValueExpr());

  return expr;
}

static const ExprType &GetFuncCallValueType(const UTC_CallbackArgs &args)
{
  static ExprType ret_exprType;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL) {
    const Expr* retExpr = funcCall->GetReturnValueExpr();
    if (retExpr != NULL)
      return retExpr->GetExprType();
  }

  return ret_exprType;
}


static bool SetFuncCallValueExpr(const UTC_CallbackArgs &args)
{
  bool status = false;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    status = funcCall->ChangeValueExpr(args.GetString());

  return status;
}

static const char* GetFuncCallParamRowLabel(const UTC_CallbackArgs &args)
{
  return "Parameters";
}

static const char* GetFuncCallParamName(const UTC_CallbackArgs &args)
{
  const char *argName = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    argName = funcCall->GetParamName(args.GetIndex1());
  
  return argName;
}

static Expr* GetFuncCallParamExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    expr = funcCall->GetParam(args.GetIndex1());
  
  return expr;
}

static const ExprType &GetFuncCallParamExprType(const UTC_CallbackArgs &args)
{
  static ExprType ret_exprType;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    return funcCall->GetParamType(args.GetIndex1());
  
  return ret_exprType;
}

static ExprFinderMetaObject* GetFuncCallParamExprFinders(const UTC_CallbackArgs &args)
{
  ExprFinderMetaObject *exprFinders = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    return funcCall->GetParamFinders(args.GetIndex1());
  
  return exprFinders;
}

static const char* GetFuncCallParamExprStr(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    exprStr = funcCall->GetParamExprStr(args.GetIndex1(), args.GetDisplayMode());

  return exprStr;
}

static bool SetFuncCallParamExpr(const UTC_CallbackArgs &args)
{
  bool status = false;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    status = funcCall->ChangeParamExpr(args.GetString(), args.GetIndex1());
  
  return status;
}

static const char* GetFuncCallArrayOfExprStr(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    exprStr = funcCall->GetParamExprStr(args.GetIndex1(), args.GetIndex2(), 
                                        args.GetDisplayMode());
    
  return exprStr;
}

static Expr* GetFuncCallArrayOfExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    expr = funcCall->GetParam(args.GetIndex1(), args.GetIndex2());
  
  return expr;
}

static const ExprType &GetFuncCallArrayOfExprType(const UTC_CallbackArgs &args)
{
  static ExprType ret_exprType;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL)
    return funcCall->GetParamType(args.GetIndex1());
  
  return ret_exprType;
}

static bool SetFuncCallArrayOfExpr(const UTC_CallbackArgs &args)
{
  bool status = false;
  UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
  if (funcCall != NULL) {
    status = true;
    int argIndex = args.GetIndex1();
    int arrayIndex = args.GetIndex2();

    // Always add a new row at the end
    int arrLen = funcCall->GetParamArrayLen(argIndex);
    if (arrLen == arrayIndex) {
       UTL_FuncCallExec *execObj = funcCall->GetExecObject().dref();
       if (execObj == NULL) 
          status = false;
       else {
          int groupIndex = -1;
          int indexInGroup = -1;
          UTL_BaseMid *mid = execObj->GetMid();
          mid->ParamIndexToGroup(argIndex, groupIndex, indexInGroup);
          if (groupIndex == 0) {
            int col = funcCall->GetColumnForParamIndex(indexInGroup);
            status = funcCall->InsertArrayOfElem(CellMatrixParamRow + 1 + arrayIndex, col);
          } else status = false;   // invalid groupIndex
       }
    } else if (arrLen == 0) 
        status = false; // bad arrayIndex

    if (status)
      status = funcCall->ChangeParamExpr(args.GetString(), argIndex, arrayIndex);
  }

  return status;
}

static const char *GetFuncCallArrayOfGroupTagLabel(const UTC_CallbackArgs &args)
{
    return "Tag Name";
}

static const char *GetFuncCallArrayOfGroupTagName(const UTC_CallbackArgs &args)
{
    const char *tagName = NULL;
    UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
    if (funcCall != NULL)
       tagName = funcCall->GetArrayOfGroupTagName(args.GetIndex1(), args.GetIndex2());
    return tagName;
}


static bool SetFuncCallArrayOfGroupTagName(const UTC_CallbackArgs &args)
{
    bool status = false;
    UTL_FunctionCall *funcCall = (UTL_FunctionCall *)args.GetObject();
    if (funcCall != NULL) 
       status = funcCall->SetArrayOfGroupTagName(args.GetIndex1(), args.GetIndex2(), args.GetString()); 
    return status;
}


static const UTL_StaticCellInfo FC_NULL_ROW = 
{ 
  -1,
  -1,
  UTL_ToolCellInfo::NO_CELL,
  UTL_ToolCellInfo::NO_ATTRIBUTES,
  "UTL_FunctionCall",
  -1
};

// These enum values are the offsets (relative to the UTL_FunctionCall entries)
// for the UTL_FunctionCall entries in the UTC_CallbackFuncs table for its
// various GUI cell types.  At present there are only 3 cell types I know of, the
// "Parameters" label for the Row, the arg name and the arg value
enum FUNCTION_CALLBACK_CELLS {
  FC_BUILT_IN_LABEL = 0,
  FC_EXEC_OBJ_CELL = 1,
  FC_RETURN_TYPE_CELL = 2,
  FC_VALUE_CELL = 3,
  FC_PARAMETER_LABEL = 4,
  FC_ARG_NAME = 5,
  FC_ARG_VALUE = 6,
  FC_ARRAY_OF_VALUE = 7,
  FC_ARRAY_OF_TAGLABEL = 8,
  FC_ARRAY_OF_TAGNAME = 9
};

static void InitializeCellCallbackFunctions()
{
  static bool initialized = false;
  if (initialized) return;

  // FC_BUILT_IN_LABEL index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get labels for built-in first row
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallBuiltInLabel, // DisplayStrFn gets the col label
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);

  // FC_EXEC_OBJ_CELL index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get/set exec object
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallExecObjectName, // DisplayStrFn gets the obj name
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        &GetFuncCallExecObject,  // ObjectFn returns a pointer to the object
                        NULL,
                        &SetFuncCallExecObject); // SetValueFn changes the exec object
 
  // FC_RETURN_TYPE_CELL index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get Return Type as a string
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallReturnTypeStr, 
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);                        

  // FC_VALUE_CELL index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get/set Value
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallValueExprStr, // DisplayStrFn gets Value Expr string
                        &GetFuncCallValueExpr,    // ExprFn returns pointer to the Expr
                        &GetFuncCallValueType,    // return Value expression type
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        &SetFuncCallValueExpr);   // SetValueFn changes the Value Expr

  // FC_PARAMETER_LABEL index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get the Parameters label
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallParamRowLabel,  // DisplayStrFn gets the cell label
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);

  // FC_ARG_NAME index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get the argument name
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallParamName,  // DisplayStrFn gets the arg name
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);
                   
  // FC_ARG_VALUE index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get the argument expr getters/setters
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallParamExprStr, // DisplayStrFn gets the expr string
                        &GetFuncCallParamExpr,    // ExprFn returns pointer to the Expr
                        &GetFuncCallParamExprType,// get expression type
                        NULL,
                        &GetFuncCallParamExprFinders,
                        NULL,
                        NULL,
                        &SetFuncCallParamExpr);     // SetValueFn changes the Expr
  
  // FC_ARRAY_OF_VALUE index (offset) in the table that UTC_CallbackFuncs maintains
  // Callback to get the array-of expr getters/setters
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallArrayOfExprStr, // DisplayStrFn gets the expr string
                        &GetFuncCallArrayOfExpr,    // ExprFn returns pointer to the Expr
                        &GetFuncCallArrayOfExprType,// get expression type
                        NULL,
                        &GetFuncCallParamExprFinders,
                        NULL,
                        NULL,
                        &SetFuncCallArrayOfExpr);     // SetValueFn changes the Expr

  // FC_ARRAY_OF_TAGLABEL
  // Callback to get arayof tag label
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallArrayOfGroupTagLabel,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);

  // FC_ARRAY_OF_TAGNAME
  // Callback to set/get arrayof group tagname
  new UTC_CallbackFuncs("UTL_FunctionCall",
                        &GetFuncCallArrayOfGroupTagName,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        &SetFuncCallArrayOfGroupTagName);

  initialized = true;

}



////////////////////////////////////////////////////////////////////////////////
//
//  Statically initialized data that is used to construct the entries in the 
//  UTL_ToolCellMatrix that are always there.
//
////////////////////////////////////////////////////////////////////////////////

static UTL_StaticCellInfo CellInfoRow1[] = 
{ // This is the first row of labels
  {
    0,                         // Column index of Exec Object
    -1,
    UTL_ToolCellInfo::LABEL,   // Type: Label Cell
    UTL_ToolCellInfo::INPUT_VALUE,
    "UTL_FunctionCall",
    FC_BUILT_IN_LABEL          // offset into callback function table
  },
  {
    1,                         // Column index of Return Type string
    -1,
    UTL_ToolCellInfo::LABEL,          // Type: Label Cell
    UTL_ToolCellInfo::INPUT_VALUE, // call it INPUT_VALUE so its text color is black
    "UTL_FunctionCall",
    FC_BUILT_IN_LABEL          // offset into callback function table
  },
  {
    2,                         // Column index of Value Expression
    -1,
    UTL_ToolCellInfo::LABEL,          // Type: Label Cell
    UTL_ToolCellInfo::OUTPUT_VALUE,
    "UTL_FunctionCall",
    FC_BUILT_IN_LABEL          // offset into callback function table
  }
};

static UTL_StaticCellInfo CellInfoRow2[] = 
{ // This is the second row of value cells for Exec, Return Type and Value
  {
    -1,                        // no additional info needed by the callback funcs
    -1,
    UTL_ToolCellInfo::OBJECT,  // Type: Object Cell
    UTL_ToolCellInfo::INPUT_VALUE,
    "UTL_FunctionCall",
    FC_EXEC_OBJ_CELL           // offset into callback function table
  },
  {
    -1,                        // no additional info needed by the callback funcs
    -1,
    UTL_ToolCellInfo::STRING,  // Type: String display of ReturnType
    UTL_ToolCellInfo::NOT_EDITABLE,
    "UTL_FunctionCall",
    FC_RETURN_TYPE_CELL
  },
  {
    -1,                        // no additional info needed by the callback funcs
    -1,
    UTL_ToolCellInfo::EXPR,    // Type: Expression Cell
    UTL_ToolCellInfo::OUTPUT_VALUE,
    "UTL_FunctionCall",
    FC_VALUE_CELL              // offset into callback function table
  }
};

static UTL_StaticCellRow StaticCellInfoMatrix[] =
{
  { CellInfoRow1, sizeof(CellInfoRow1)/sizeof(UTL_StaticCellInfo) },
  { CellInfoRow2, sizeof(CellInfoRow2)/sizeof(UTL_StaticCellInfo) },
  { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows}
};




////////////////////////////////////////////////////////////////////////////////
//
//   UTL_FunctionCall
//
////////////////////////////////////////////////////////////////////////////////

UTL_FunctionCall::UTL_FunctionCall()
  : BaseSymbol(EV_FUNCTION_CALL),
    cellInfoMatrix(StaticCellInfoMatrix),
    execObject(), 
    showTagName(false), 
    columnMapParamIndex(BASE_SYMBOL_SHMINFO),
    returnValueName(FUNC_CALL_VALUE_NAME, BASE_SYMBOL_SHMINFO),
    wrapArgs(false)
{
  InitializeCellCallbackFunctions();
}


//------------------------------------------------------------------------------
UTL_FunctionCall::UTL_FunctionCall(const char* name)
  : BaseSymbol(name, EV_FUNCTION_CALL),
    cellInfoMatrix(StaticCellInfoMatrix),
    execObject(), 
    showTagName(false), 
    columnMapParamIndex(BASE_SYMBOL_SHMINFO),
    returnValueName(FUNC_CALL_VALUE_NAME, BASE_SYMBOL_SHMINFO),
    wrapArgs(false)
{
  InitializeCellCallbackFunctions();

  // if overlay tell ancestors to replace EV_NULL_SYMBOL with this one
  CheckNullReplace();
}


//------------------------------------------------------------------------------
UTL_FunctionCall::~UTL_FunctionCall()
{
  if (!execObject.IsNull()) {
    UTL_BaseMid *mid = execObject->GetMid();
    if (mid)
      mid->DelAncestor(this);

    execObject->Destruct();
  }
}


//------------------------------------------------------------------------------
UTL_FunctionCall::UTL_FunctionCall(const UTL_FunctionCall &other)
  : BaseSymbol(EV_FUNCTION_CALL),
    cellInfoMatrix(StaticCellInfoMatrix),
    execObject(),
    showTagName(other.showTagName), 
    columnMapParamIndex(BASE_SHARED_SHMINFO),
    returnValueName(FUNC_CALL_VALUE_NAME, BASE_SYMBOL_SHMINFO),
    wrapArgs(other.wrapArgs)
{
  InitializeCellCallbackFunctions();

  UTL_FuncDescriptor *otherFuncDesc = other.GetFuncDescriptor();
  if (otherFuncDesc != NULL) {
    // put the mid
    PutFuncDescriptor(*otherFuncDesc, false);

    // copy the params
    // the falses in the CopyParams call says this is not for mid replacement and 
    // there is no inheritance to maintain
    UTL_FuncCallExec *otherExec = other.execObject.dref();
    execObject->CopyParams(*otherExec, false, false);
    
    int numParams = execObject->GetNumParams();
    if (numParams > 0) {
      int numArrayOfGroup = 0;
      if (showTagName == true) 
         numArrayOfGroup = execObject->GetNumArrayOfGroupForParamGroup(0);
      int numCol = numParams + numArrayOfGroup + 1;
      for (int i = 0; i < numCol; i++) {
         columnMapParamIndex[i] = other.GetParamIndexForColumn(i);
      }
    }
  }

  // copy and recalculate if user privacy is inherit
  CopyPrivacyFields(&other, true);
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::IsBeingLoadedByTheTool()
{
  if (!HasCellMatrix())
    CreateCellMatrix();
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::DoExecute() 
{
  EV_Command (EXEC_FUNCTION_CALL, BaseSharedObjectPtr(*this));
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::TurnWrappingOn() 
{ 
  if (!wrapArgs)
    DoInterToolNotify(UTL_FunctionCall::STRUCTURE_CHANGED);

  wrapArgs = true; 
}


void UTL_FunctionCall::TurnWrappingOff() 
{ 
  if (wrapArgs)
    DoInterToolNotify(UTL_FunctionCall::STRUCTURE_CHANGED);

  wrapArgs = false; 
}


bool UTL_FunctionCall::WrappingIsOn() const 
{ 
  return wrapArgs; 
}

void UTL_FunctionCall::SetShowTagName(bool show)
{    
  showTagName = show;
  if (HasCellMatrix()) {
    cellInfoMatrix.Clear(CellMatrixParamRow);
    CreateCellMatrix();
  }
  DoInterToolNotify(UTL_FunctionCall::STRUCTURE_CHANGED);
}


  // Set/Get name tag for the array-of argument given froupIndex and indexInGroup
bool UTL_FunctionCall::SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex, const char *name)
{
  bool status = true;
  if (!execObject.IsNull()) {
    if (GetParamArrayLen(paramIndex) == arrayOfIndex) {
        int col = GetColumnForParamIndex(paramIndex);
        status = EditArrayOf(INSERT_ROW, CellMatrixParamRow + arrayOfIndex + 1, col);
    }
    if (status == true) 
        status = execObject->SetArrayOfGroupTagName(paramIndex, arrayOfIndex, name);
  } else status = false;
  if (status == true) {    
    DoInterToolNotify(UTL_FunctionCall::VALUE_CHANGED);
  }
  return status;
}

  
const char *UTL_FunctionCall::GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const
{
   const char *nameTag = NULL;
   if (!execObject.IsNull()) 
      nameTag = execObject->GetArrayOfGroupTagName(paramIndex, arrayOfIndex);

   return nameTag;
}


//------------------------------------------------------------------------------
bool UTL_FunctionCall::HasCellMatrix() const
{
  // if there are more rows than the static ones the matrix has already been created
  return (GetNumCellRows() > CellMatrixParamRow);
}

int UTL_FunctionCall::GetNumCellRows() const
{
  return cellInfoMatrix.GetNumRows();
}

int UTL_FunctionCall::GetNumCellCols(int row) const
{
  return cellInfoMatrix.GetNumCols(row);
}

int UTL_FunctionCall::GetMaxNumCellCols() const
{
  return cellInfoMatrix.GetMaxNumCols();
}

bool UTL_FunctionCall::ValidCellMatrixIndices(int row, int col) const
{
  return cellInfoMatrix.ValidIndices(row, col);
}

  
UTL_ToolCellData UTL_FunctionCall::GetCellData(int row, int col)
{
  InitializeCellCallbackFunctions();
  return UTL_ToolCellData(this, cellInfoMatrix.GetCellInfo(row, col));
}


bool UTL_FunctionCall::SetCellValue(int row, int col, const char *newValue)
{
  bool status = false;

  // It is unlikely that any process would call SetCellValue without having first
  // called GetCellData - but just in case make sure the callbacks are initialized
  InitializeCellCallbackFunctions();

  const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
  if (cellInfo != NULL) {
    UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
    if (fn != NULL) {
     UTC_CallbackArgs args(this, cellInfo->GetCellId1(),
                           cellInfo->GetCellId2(), newValue);
     status = (*fn)(args);
    }
  }
    
  return status;
}


//------------------------------------------------------------------------------
bool UTL_FunctionCall::EditArrayOf(ArrayOfAction editAction, int row, int col)
{
  // make sure being asked to either insert or delete
  // so that in checks below I know if it is not one of them it must be the other
  if (editAction != INSERT_ROW  &&  editAction != DELETE_ROW)
    return false;

  if (execObject.IsNull()) 
    return false;
  UTL_FuncCallExec *execObj = execObject.dref();
  UTL_BaseMid *mid = execObj->GetMid();
  if (!mid) {
      return false;
  }

  bool status = false;
  // convert col to argIndex
  int argIndex = GetParamIndexForColumn(col);
  int groupIndex = -1;
  int indexInGroup = -1;
  mid->ParamIndexToGroup(argIndex, groupIndex, indexInGroup);

  if (argIndex >= 0) {

    int groupIndex = -1;
    int indexInGroup = -1;
    int beginIndex = -1;
    int endIndex = -1;

    // get all the group boundaries and the length
    bool found = execObj->FindArrayOfGroupBoundaries(argIndex, groupIndex, indexInGroup,
                                                     beginIndex, endIndex);
    // Check to see if col is tagName, then adjust col since tagName is not a true param 
    int tempCol = col;
    if (columnMapParamIndex[tempCol] == columnMapParamIndex[tempCol+1])
        tempCol += 1;

    int arrLen = GetParamArrayLen(argIndex);

    // make sure we found everything and that row is either within the array
    // boundaries or for insert is at most a new entry at the end
    int maxPossibleRow = arrLen + 1;  // extra blank row
    if (editAction == INSERT_ROW)
      maxPossibleRow += 1;  // one more after the insert

    if (found &&
        groupIndex >= 0 && beginIndex >= 0  && endIndex >= beginIndex &&
        row > CellMatrixParamRow  &&  row - CellMatrixParamRow <= maxPossibleRow)
      status = true; // if all this was true the insert/delete has to work

    if (status) {
      int arrIndex = row - CellMatrixParamRow - 1;  // CellMatrixParamRow is the label row

      // insert/delete the row in all the columns in the group
      int startCol = tempCol - (indexInGroup - beginIndex);
      int endCol = tempCol + (endIndex - indexInGroup);
      for (int colIndex = startCol; colIndex <= endCol; colIndex++) {
        // Adjust column to which param index in group 0
        int argIndex = columnMapParamIndex[colIndex];
         // Insert/Delete array element
        if (editAction == INSERT_ROW) {
            if (colIndex == startCol) 
                 execObject->InsertArrayOfGroupTagName(argIndex, arrIndex);
            execObject->InsertParamArrayElem(argIndex, arrIndex);
        } else {
            if (colIndex == startCol) 
                 execObject->DeleteArrayOfGroupTagName(argIndex, arrIndex);
            execObject->DeleteParamArrayElem(argIndex, arrIndex);
        }

        // Clear the matrix and rebuild it.
        // If the array length is 0 and we are inserting then this is filling in the
        // empty cell we have in place and if the length is 1, and we are deleting
        // then we need to maintain that empty cell, so for these cases the matrix
        // does not need to be updated
        if ((editAction == INSERT_ROW && arrLen >= 0) ||
            (editAction == DELETE_ROW && arrLen >= 1)) {
          cellInfoMatrix.Clear(CellMatrixParamRow);
          CreateCellMatrix(); 
        }
      }

      // if we filled in the empty cell that was already there, then we didn't
      // actually change the structure - so this could be streamlined for that case
      // if we need to but this is simpler for now
      DoInterToolNotify(STRUCTURE_CHANGED);
    }
  }
  return status;

}

bool UTL_FunctionCall::InsertArrayOfElem(int row, int col)
{
  return EditArrayOf(INSERT_ROW, row, col);
}


// 
// this function always append to the end of the array
// but row can be the row of any data cell in the array
//
bool UTL_FunctionCall::AppendArrayOfElem(int row, int col)
{
  bool status = false;

  // convert col to argIndex: groupIdx arg = 0 because there is only one param group for each Functioncall
  int argIndex = GetParamIndexForColumn(col);

  int len = GetParamArrayLen(argIndex);
  if (len >= 0 )
    status = EditArrayOf(INSERT_ROW, CellMatrixParamRow + len + 1, col);

  return status;
}


bool UTL_FunctionCall::DeleteArrayOfElem(int row, int col)
{ 
  return EditArrayOf(DELETE_ROW, row, col);
}


//------------------------------------------------------------------------------
const char* UTL_FunctionCall::GetFunctionName() const
{
  const char *objName = NULL;
  if (!execObject.IsNull())
    objName = execObject->GetName();
  
  return objName;
}


//------------------------------------------------------------------------------
UTL_FuncDescriptor* UTL_FunctionCall::GetFuncDescriptor() const
{
  UTL_FuncDescriptor *midPtr = NULL;
  if (!execObject.IsNull())
    midPtr = (UTL_FuncDescriptor *)(execObject->GetMid());

  return midPtr;
}


//------------------------------------------------------------------------------
bool UTL_FunctionCall::PutFuncDescriptor(const char *objName, bool makeCellMatrix)
{
  bool status = true;

  if (objName == NULL  ||  *objName == '\0') {
    ClearFuncDescriptor();
  }
  else {
    BaseSymbol *baseSym = TR_FindSymbol(objName);

    if (baseSym != NULL  && baseSym->GetType() == EV_MID_FUNC_DESCRIPTOR)
      status = PutFuncDescriptor(*(UTL_FuncDescriptor *)baseSym, makeCellMatrix);
    else 
      status = false;
  }

  return status;
}


bool UTL_FunctionCall::PutFuncDescriptor(UTL_FuncDescriptor &func, bool makeCellMatrix)
{
  bool status = true;
  
  // make the new exec object
  UTL_FuncCallExec *newExecObject = 
    new(BASE_SHARED_SHMINFO) UTL_FuncCallExec(*this, func, 0, NULL);

  // copy matching args from old to new
  // and clear old exec object
  int prevNumParams = 0; 
  if (!execObject.IsNull()) {
    // the true in the CopyParams call says this is for mid replacement and 
    // the false says there is no inheritance to maintain
    newExecObject->CopyParams(*execObject.dref(), true, false);
    ClearFuncDescriptor();
  }

  execObject = newExecObject;
  func.AddAncestor(this);

  const ExprType &retType = execObject->GetReturnType();
  Expr *retExpr = new(BASE_SYMBOL_SHMINFO) Expr(this, &returnValueName);
  returnValue = retExpr;

  // I want to do this even if the return type is EXPR_NONE, i.e. void
  // If I end up reusing the previous expr instead of making a new one,
  // then need to tell it that it needs parse.
  //
  // 8/9/2011, SPR136741: If the arg is a plain BasicVar, then its ExprType is an ANY
  // and JamType barfs if you pass it that. I had caught that in the block, but not here.
  if (retType.GetType() != EXPR_ANY) {
    retExpr->JamType(retType);
    retExpr->FixType(retType);
  }
  retExpr->SetOutputExpr();
  retExpr->Change("#");
  retExpr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

  if (makeCellMatrix)
    CreateCellMatrix();

  DoInterToolNotify(UTL_FunctionCall::STRUCTURE_CHANGED);

  return status;
}


void UTL_FunctionCall::CreateCellMatrix()
{
  if (execObject.IsNull()) return;

  UTL_FuncCallExec *execObj = execObject.dref();

  // insert the function args into the cell matrix
  int numParams = execObj->GetNumParams();
  if (numParams > 0) {
    // insert all the rows and the cell info for the first column
    // this gets the max rows based on the mas array-of length in the group
    // there is only one group in a function call -- hence the 0
    int numDataRows = execObj->GetMaxDataRowsInGroup(0);
    int numArrayOfGroup = 0;
    if (showTagName == true) 
        numArrayOfGroup = execObj->GetNumArrayOfGroupForParamGroup(0);

    for (int i = 0; i <= numDataRows; i++) {

      cellInfoMatrix.InsertRow(CellMatrixParamRow + i, numParams+numArrayOfGroup+1);

      // The Parameters label is the first column of the first row (note I made up
      // "Parameters" because there is nothing for this in the concept doc)
      // and all the rest of the cells in the virst column are no_cell
      if (i == 0)
        cellInfoMatrix.AddCellInfo(CellMatrixParamRow, 0,
                                   UTL_ToolCellInfo(-1, -1, UTL_ToolCellInfo::LABEL,
                                                    UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                                    "UTL_FunctionCall", 
                                                    FC_PARAMETER_LABEL));
      else
        cellInfoMatrix.AddCellInfo(CellMatrixParamRow + i, 0,
                                   UTL_ToolCellInfo(-1, -1, UTL_ToolCellInfo::NO_CELL,
                                                    UTL_ToolCellInfo::NO_ATTRIBUTES,
                                                    "UTL_FunctionCall", -1));;
    }

    // First column is for label column
    int col = 0;
    columnMapParamIndex[col] = -1; // group label is not a param
    // Now insert the columns for the args
    for (int i = 0; i < numParams; i++) {
      UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::NO_ATTRIBUTES;
      UTL_MidData::ParamDirection paramDir = execObject->GetParamDirection(i);
      switch (paramDir) {
        case UTL_MidData::INPUT:
          cellAttr = UTL_ToolCellInfo::INPUT_VALUE;
          break;
        case UTL_MidData::OUTPUT:
          cellAttr = UTL_ToolCellInfo::OUTPUT_VALUE;
          break;
      }
      col++;
      // Used for ArrayOf boundaries in two places below -- for arg label and for data
      // Once again, FunctionCalls only have one parameter group, and the index in
      // the group is the same as the arg index, but I want to use the utility I
      // wrote for the test blocks.
      int groupIndex = -1;
      int indexInGroup = -1;
      int beginIndex = -1;
      int endIndex = -1;

      int attrWithLeftEdge, attrWithRightEdge, attrWithTopEdge, attrWithBottomEdge;

      // Special for tagname
      UTL_ToolCellInfo::CellAttributes cellAttrNextToTag;
      UTL_ToolCellInfo::CellAttributes labelAttrNextToTag;
      UTL_ToolCellInfo::CellAttributes labelAttr;

      labelAttr = cellAttr;

      bool isArray = execObj->ParamIsArray(i);
      int arrLen = -1;
      if (isArray) {
        arrLen = execObject->GetParamArrayLen(i);
        // make sure there is always one empty cell for arrayof
        arrLen += 1;

        // fill out the array specific cell attributes
        int attrWithArrayOf = cellAttr |  UTL_ToolCellInfo::ARRAY_OF_ELEMENT;
        cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithArrayOf;
        cellAttrNextToTag = cellAttr;
        labelAttrNextToTag = cellAttr;

        // Note that groupIndex should always be 0 for FunctionCall
        execObj->FindArrayOfGroupBoundaries(i, groupIndex, indexInGroup,
                                            beginIndex, endIndex);

        if (indexInGroup == beginIndex) {
          // The cells for the first column in the ArrayOf group are the left edge
          attrWithLeftEdge = cellAttr | UTL_ToolCellInfo::HAS_LEFT_EDGE;
          cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithLeftEdge;
        }
        if (indexInGroup == endIndex) {
          // Check if this is the only arg in the group then RIGH_EDGE should be for nextTotag
          if ( showTagName && (indexInGroup == beginIndex) ) {
            attrWithRightEdge = cellAttrNextToTag | UTL_ToolCellInfo::HAS_RIGHT_EDGE;
            cellAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)attrWithRightEdge;
          } else {
            // The cells for the last column in the ArrayOf group are the right edge
            attrWithRightEdge = cellAttr | UTL_ToolCellInfo::HAS_RIGHT_EDGE;
            cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithRightEdge;
          }
        }
        labelAttr = cellAttr;
      
        // The label cell for ArrayOf needs the top edge attribute turned on
        attrWithTopEdge = labelAttr | UTL_ToolCellInfo::HAS_TOP_EDGE;
        labelAttr = (UTL_ToolCellInfo::CellAttributes)attrWithTopEdge;
        if (showTagName) {
          // Build and create column cells of tag name
          labelAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)(labelAttrNextToTag | UTL_ToolCellInfo::HAS_TOP_EDGE);
          if ((indexInGroup == beginIndex) && (indexInGroup == endIndex)) {
            labelAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)(labelAttrNextToTag | UTL_ToolCellInfo::HAS_RIGHT_EDGE); 
          }
              
          // Now create the label cell for tagname based on above attributes
          if (indexInGroup == beginIndex) {
            cellInfoMatrix.AddCellInfo(CellMatrixParamRow, col,
                                       UTL_ToolCellInfo(i, -1, UTL_ToolCellInfo::LABEL,
                                                        labelAttr, 
                                                        "UTL_FunctionCall", 
                                                        FC_ARRAY_OF_TAGLABEL));
 
            // then draw the tag name column first
            for (int row = 0; row < numDataRows; row++) {
              if (row < arrLen) {
                // The (row < arrLen) is needed because numDataRows is the max for this
                // parameter group, but this particular array group could have fewer rows.
                // for arrLen = 1 or row =0 and row is the last item in arrayof, we need to
                // build the bottom attributes
                if (row == arrLen - 1) {
                  // add bottom edge attribute
                  attrWithBottomEdge = cellAttr | UTL_ToolCellInfo::HAS_BOTTOM_EDGE;
                  cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithBottomEdge;
                }
                // Create array of elemment tagname cell
                cellInfoMatrix.AddCellInfo(CellMatrixParamRow+row+1, col,
                                           UTL_ToolCellInfo(i, row, 
                                                            UTL_ToolCellInfo::STRING, 
                                                            cellAttr, 
                                                            "UTL_FunctionCall",
                                                            FC_ARRAY_OF_TAGNAME));

              } else {
                // fill with empty cells
                cellInfoMatrix.AddCellInfo(CellMatrixParamRow+row+1, col, 
                                           UTL_ToolCellInfo(FC_NULL_ROW));
              }
            }
               
            // Store Tag column number 
            columnMapParamIndex[col] = i;  
            col++;
            labelAttr = labelAttrNextToTag;
            cellAttr = cellAttrNextToTag;
          }
        }
      } 

      // Create the label cell for param
      cellInfoMatrix.AddCellInfo(CellMatrixParamRow, col,
                                 UTL_ToolCellInfo(i, -1, UTL_ToolCellInfo::LABEL, 
                                                  labelAttr, "UTL_FunctionCall",
                                                  FC_ARG_NAME));

      columnMapParamIndex[col] = i;

      // Create element's cell (whether it is array of or just an expr
      for (int row = 0; row < numDataRows; row++) {
        if (isArray && (row < arrLen)) {
          // The (row < arrLen) is needed because numDataRows is the max for this
          // parameter group, but this particular array group could have fewer rows.
          // for arrLen = 1 or row =0 and row is the last item in arrayof, we need to
          // build the bottom attributes
          if (row == arrLen - 1) {
            // add bottom edge attribute
            attrWithBottomEdge = cellAttr | UTL_ToolCellInfo::HAS_BOTTOM_EDGE;
            cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithBottomEdge;
          }
          // Create array of element cell for this param
          cellInfoMatrix.AddCellInfo(CellMatrixParamRow+row+1, col, 
                                     UTL_ToolCellInfo(i, row, 
                                                      UTL_ToolCellInfo::EXPR, 
                                                      cellAttr, 
                                                      "UTL_FunctionCall",
                                                      FC_ARRAY_OF_VALUE));
        } else {
          if (row == 0)
            cellInfoMatrix.AddCellInfo(CellMatrixParamRow+row+1, col, 
                                       UTL_ToolCellInfo(i, -1, UTL_ToolCellInfo::EXPR, 
                                                        cellAttr, "UTL_FunctionCall",
                                                        FC_ARG_VALUE));
          else
            cellInfoMatrix.AddCellInfo(CellMatrixParamRow+row+1, col, 
                                       UTL_ToolCellInfo(FC_NULL_ROW));
        } // end if !isArray
      } // end for param rows loop
    } // end if param loop
  } // end there is datas
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::ReplaceFuncDescriptor(UTL_FuncDescriptor &oldFd, 
                                             UTL_FuncDescriptor &newFd)
{
  UTL_FuncDescriptor *currentFd = GetFuncDescriptor();
  if (currentFd == &oldFd)
    PutFuncDescriptor(newFd);
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::ClearFuncDescriptor()
{
  if (!execObject.IsNull()) {
    // this is used below to determine if there are cells that need 
    // to be cleared in the matrix
    int prevNumArgs = execObject->GetNumParams();

    // now clean up
    UTL_BaseMid *oldMid = execObject->GetMid();
    if (oldMid != NULL)
      oldMid->DelAncestor(this);

    execObject->Destruct();
    execObject.SetNull();

    if (!returnValue.IsNull()) {
      delete returnValue.dref();
      returnValue.SetNull();
    }

    // Clear all the rows that hold the parameters of the previous exec obj
    if (prevNumArgs > 0)
      cellInfoMatrix.Clear(CellMatrixParamRow);

    DoInterToolNotify(STRUCTURE_CHANGED);
  }
}


//------------------------------------------------------------------------------
void UTL_FunctionCall::DoInterToolNotify(UI_EVENTS event)
{
  // Note that the BaseSymbol contains a WindowNotify member variable and its
  // Notify__vtl is calling WindowNotify::Notify on that member.  The WindowNotify
  // object has a pointer to the base symbol in it and it takes care of putting that
  // in the structure that is actually passed across to the tool. It also inserts the
  // process pid (that was newly added), so I don't have to pass that in from here.
  Notify(EV_INTERTOOL, event);
}

//------------------------------------------------------------------------------
int UTL_FunctionCall::GetNumParams() const
{
  int numParams = 0;
  if (!execObject.IsNull())
    numParams = execObject->GetNumParams();

  return numParams;
}


bool UTL_FunctionCall::ParamIsExpr(int which) const
{
  bool isExpr = false;
  if (!execObject.IsNull())
    isExpr = execObject->ParamIsExpr(which);

  return isExpr;
}


bool UTL_FunctionCall::ParamIsArray(int which) const
{
  bool isArray = false;
  if (!execObject.IsNull())
    isArray = execObject->ParamIsArray(which);

  return isArray;
}


int UTL_FunctionCall::GetParamArrayLen(int which) const
{
  int arrLen = -1;
  if (!execObject.IsNull())
    arrLen = execObject->GetParamArrayLen(which);
  return arrLen;
}


SV_TYPE UTL_FunctionCall::GetParamSVType(int which) const
{
  SV_TYPE svType = SV_TYPE_NONE;

  if (!execObject.IsNull()) {
    UTL_BaseMid* mid = execObject->GetMid();
    if (mid != NULL)
      svType = mid->GetParamSVType(which);
  }

  return svType;
}


SV_CONFIG UTL_FunctionCall::GetParamSVConfig(int which) const
{
  SV_CONFIG svConfig = SV_CONFIG_NONE;

  if (!execObject.IsNull()) {
    UTL_BaseMid* mid = execObject->GetMid();
    if (mid != NULL)
      svConfig = mid->GetParamSVConfig(which);
  }

  return svConfig;
}


const type_info* UTL_FunctionCall::GetParamTypeInfo(int which) const
{
  const type_info *tInfo = NULL;
  if (!execObject.IsNull()) {
    UTL_BaseMid* mid = execObject->GetMid();
    if (mid != NULL)    
      tInfo = mid->GetParamTypeInfo(which);
  }

  return tInfo;
}


const char* UTL_FunctionCall::GetParamTypeStr(int which) const
{
  const char *typeStr = NULL;
  if (!execObject.IsNull()) {
    UTL_BaseMid* mid = execObject->GetMid();
    if (mid != NULL)    
      typeStr = mid->GetParamTypeStr(which);
  }

  return typeStr;
}


Expr* UTL_FunctionCall::GetParam(int paramIndex, int arrayIndex) const
{
  Expr *expr = NULL;
  if (!execObject.IsNull())
    expr = execObject->GetParam(paramIndex, arrayIndex);

  return expr;
}

const ExprType &UTL_FunctionCall::GetParamType (int paramIndex) const
{
  static ExprType ret_exprType;
  if (!execObject.IsNull())
    return execObject->GetParamType(paramIndex);

  return ret_exprType;
}


ExprFinderMetaObject* UTL_FunctionCall::GetParamFinders(int paramIndex) const
{
  ExprFinderMetaObject *finders = NULL;
  if (!execObject.IsNull())
    finders = execObject->GetParamFinderMetaData(paramIndex);

  return finders;
}

 
const char* UTL_FunctionCall::GetParamName(int which) const
{
  const char *nm = NULL;
  if (!execObject.IsNull())
    nm = execObject->GetParamName(which);
  
  return nm;
}


const char* UTL_FunctionCall::GetParamExprStr(int which,
                                              ev_ExprDisplayMode displayMode) const
{
  return GetParamExprStr(which, -1, displayMode);
}


const char* UTL_FunctionCall::GetParamExprStr(int paramIndex, int arrayIndex,
                                              ev_ExprDisplayMode displayMode) const
{
  const char *exprStr = NULL;

  Expr *expr = GetParam(paramIndex, arrayIndex);
  if (expr != NULL)
    exprStr = expr->DisplayCell(displayMode);

  return exprStr;
}

bool UTL_FunctionCall::ChangeParamExpr(const char *newValue, int paramIndex, 
                                       int arrayIndex)
{
  bool status = false;
  if (!execObject.IsNull()) {
    // this function will add "&" or "@" appropriately based on the expr type
    // if not appropriate, returns given string
    Expr *expr = execObject->GetParam(paramIndex, arrayIndex);
    const char *updatedValueStr = expr->GetObjectRefExprStr(newValue);

    status = execObject->ChangeParamExpr(updatedValueStr, paramIndex, arrayIndex);
  }

  return status;
}


//------------------------------------------------------------------------------
bool UTL_FunctionCall::Valid() const
{
  bool valid = false;
  if (!execObject.IsNull()) {
    // for now just let valid mean it has a function
    // if all the input args also need to have values, then need to add some api 
    // to UTL_TMBaseExec 
    valid = true;
    //valid = execObject.InputParamsAllSet();
  }

  return valid;
}


//------------------------------------------------------------------------------
SV_TYPE UTL_FunctionCall::GetReturnSVType() const
{
  SV_TYPE svType = SV_TYPE_NONE;

  UTL_FuncDescriptor *midPtr = GetFuncDescriptor();
  if (midPtr != NULL)
    svType = midPtr->GetReturnSVType();

  return svType;
}


SV_CONFIG UTL_FunctionCall::GetReturnSVConfig() const
{
  SV_CONFIG svConfig = SV_CONFIG_NONE;

  UTL_FuncDescriptor *midPtr = GetFuncDescriptor();
  if (midPtr != NULL)
    svConfig = midPtr->GetReturnSVConfig();

  return svConfig;
}


const type_info* UTL_FunctionCall::GetReturnTypeInfo() const
{
  const type_info *typeInfo = NULL;

  UTL_FuncDescriptor *midPtr = GetFuncDescriptor();
  if (midPtr != NULL)
    typeInfo = midPtr->GetReturnTypeInfo();

  return typeInfo;
}


const char* UTL_FunctionCall::GetReturnTypeStr() const
{
  const char *typeStr = NULL;

  UTL_FuncDescriptor *midPtr = GetFuncDescriptor();
  if (midPtr != NULL)
    typeStr = midPtr->GetReturnTypeStr();

  return typeStr;
}


const Expr* UTL_FunctionCall::GetReturnValueExpr() const
{
  return returnValue.dref();
}

const char* UTL_FunctionCall::GetReturnValueExprStr(ev_ExprDisplayMode displayMode) const
{
  const char *exprStr = NULL;

  const Expr *expr = GetReturnValueExpr();
  if (expr != NULL)
    exprStr = expr->DisplayCell(displayMode);

  return exprStr;
}


bool UTL_FunctionCall::ChangeValueExpr(const char *newValue)
{
  //bool status = false;
  Expr *retExpr = returnValue.dref();

  // if we don't have a returnValue expr that means we don't have an exec object so
  // we don't know its type, ignore change request in that case
  if (retExpr != NULL) {
    if (newValue == NULL ||  *newValue == '\0') {
      // return to default
      retExpr->Change("#");
      retExpr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
      //status = true;
    }
    else
      /*status =*/ retExpr->Change(newValue);
  }

  return false;
}


int UTL_FunctionCall::GetColumnForParamIndex(int paramIndex) const
{
   int column = -1;
   if (!execObject.IsNull())
   {
      UTL_BaseMid *mid = execObject->GetMid();
      if (mid != NULL)
      {
          int numArrayOfGroupForParamGroup = 0;
          if (showTagName == true) 
             numArrayOfGroupForParamGroup = execObject->GetNumArrayOfGroupForParamGroup(0);
          int numParamsInGroup = mid->GetNumParamsInGroup(0);
          int numCol = numParamsInGroup + numArrayOfGroupForParamGroup + 1; // for label
          bool found = false;
          for (int col = 0; !found && (col < numCol); col++) {
             if (columnMapParamIndex[col] == paramIndex) {
                 column = col;
                 found = true;
             }
          }
      }
   }
   return column;
}


//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UTL_FunctionCall::SetAncChange__vtl(BaseStatusObj*    obj,
                                         const EVO_Status& status,
                                         EVO_StatusData*   data)
{
  // I don't have any references to other subobjects in the FunctionCall object at
  // this time.  The object references that can be arguments are stored in
  // expressions and the expression dependent system handles those.
  //
  // But leave this code here just in case we need it in the future.
  if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
    // When doing a destruct (not overlay), obj is the object being deleted. 
    // For overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol* oldobj = (const BaseSymbol*)obj;
    //const BaseSymbol* newobj = NULL;
    if (data  &&  data->GetType() == EVO_StatusData::SubObjChange) {
      // This is the overlay case
      EVO_SubObjChangeData* real_data = (EVO_SubObjChangeData*)data;
      oldobj = real_data->GetOldSymbol();
      /*newobj =*/ real_data->GetNewSymbol();
    }
    else if (data == NULL  && status.IsChangeBitSet(EVO_Status::DeletedSubObj)) {
      // this is the simple delete case called from the BaseSymbol::Destruct function
      // when we are not in overlay mode 
      if (!execObject.IsNull() && execObject->GetMid() == oldobj) 
        ClearFuncDescriptor();
    }
  }
} // UTL_FunctionCall::SetAncChange__vtl */

//------------------------------------------------------------------------------
void UTL_FunctionCall::DebugDump__vtl(FILE*        file,
                                      unsigned int indent,
                                      const char*) const
{
  fprintf(file, "%sDebugDump of %s, %s:\n",
          EV_NS(Indent(indent)),
          EV_NS(ev_GetTypeStr(GetType())),
          EV_NS(GetName()));
  
  BaseSymbol::DebugDump__vtl(file, indent + 1);
  // dnguyen_UTL125834
  fprintf(file, "%swrapArgs = %s\n", Indent(indent+1), EV_NS(BooleanName(wrapArgs)));

  if (HasCellMatrix() == true) {
    if (!getenv("DUMP_CELL_MATRIX")) 
      fprintf(file, "%sPlease do--> setenv DUMP_CELL_MATRIX if you want to dump CellMatrix info\n", Indent(indent+1));
    else
      cellInfoMatrix.DebugDump(file, indent+1);
  } else
      fprintf(file, "%sCellInfoMatrix is empty.\n", Indent(indent+1));

  if (execObject.IsNull())
    fprintf(file, "%sExec Object is NULL.\n", Indent(indent+1));
  else
    execObject->DebugDump(file, indent+1);
  
  fprintf(file, "%sReturn Value: ", BaseSharedObject::Indent(indent+1));
  Expr *expr = returnValue.dref();
  if (expr == NULL)
    fprintf(file, "is NULL");
  else
    fprintf(file, "%s (%s)", expr->GetValue(NATURAL_FORMAT), expr->to_cmd_line());
  fprintf(file, "\n");

  fprintf(file, "%sEnd of DebugDump of %s, %s\n",
          EV_NS(Indent(indent)),
          EV_NS(ev_GetTypeStr(GetType())),
          EV_NS(GetName()));
} // UTL_FunctionCall::DebugDump__vtl */

boolean 
UTL_FunctionCall::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
  return ((sessionType == EVX_UNISON_SESSION_TYPE) ? true : false);
}


//------------------------------------------------------------------------------
boolean UTL_FunctionCall::ParseAndLoad__vtl()
{
  // Is here just in case, wrapper is not used.
  return FALSE;
}

UTL_FuncCallExecPtr UTL_FunctionCall::GetExecObject() const
{
  return execObject;
}
//==============================================================================

