////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTL_FunctionCall.h
// Created:     Monday March 10, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/10/08       Initial implementation, diana_UTL_119293
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/function_call/UTL_FunctionCall.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_FUNCTIONCALL_H)
#define UTL_FUNCTIONCALL_H

#include <symtab.hxx>
#include <pointer_typedefs.hxx>
#include <UTL_ToolCellMatrix.h>
#include <UTL_TMBaseExec.h>


class UTL_FunctionCall : public BaseSymbol
{
public:
  UTL_FunctionCall();
  UTL_FunctionCall(const char* name);
  UTL_FunctionCall(const UTL_FunctionCall&);

  //
  //    GUI Support functions
  //

  // Used by the GUI to turn on/off the wrapping
  void TurnWrappingOn();
  void TurnWrappingOff();
  bool WrappingIsOn() const;

  // Used by GUI to support dispay tagname for arrayof group
  void SetShowTagName(bool show);

  // Accessors for the GUI to use to get the labels and get/set the values of the
  // individual cells 
  bool HasCellMatrix() const;
  int GetNumCellRows() const;
  int GetNumCellCols(int row) const;
  int GetMaxNumCellCols() const;
  bool ValidCellMatrixIndices(int row, int col) const;
  
  UTL_ToolCellData GetCellData(int row, int col);
  bool SetCellValue(int row, int col, const char *newValue);

  bool InsertArrayOfElem(int row, int col);
  bool AppendArrayOfElem(int row, int col);
  bool DeleteArrayOfElem(int row, int col);

  // called whenever this test is being opened in the tool
  void IsBeingLoadedByTheTool();

  // Tool support for execution
  void DoExecute();

  // FuncDescriptor object accessors and argument support
  const char* GetFunctionName() const;
  UTL_FuncDescriptor* GetFuncDescriptor() const;
  bool PutFuncDescriptor(const char *objName, bool makeCellMatrix = true);
  bool PutFuncDescriptor(UTL_FuncDescriptor&, bool makeCellMatrix = true);
  void ReplaceFuncDescriptor(UTL_FuncDescriptor &oldFd, UTL_FuncDescriptor &newFd);
  void ClearFuncDescriptor();

 // Set/Get name tag for the array-of argument given paramIndex and arrayOfIndex
  // where paramIndex is the index for 1st param in the arrayof group
  // and arrayofIndex is the row to indicate which element in the arrayof
  bool SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex, const char *name);
  const char *GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const;
  int GetParamIndexForColumn(int col) const { return columnMapParamIndex[col]; }
  int GetColumnForParamIndex(int paramIndex) const;


  int GetNumParams() const;
  bool ParamIsExpr(int which) const;
  bool ParamIsArray(int which) const;
  int GetParamArrayLen(int which) const;
  UTL::SV_TYPE GetParamSVType(int which) const;
  UTL::SV_CONFIG GetParamSVConfig(int which) const;
  const std::type_info* GetParamTypeInfo(int which) const;
  const char* GetParamTypeStr(int which) const;
  Expr* GetParam(int paramIndex, int arrayIndex = -1) const;
  const ExprType &GetParamType(int paramIndex) const;
  ExprFinderMetaObject* GetParamFinders(int paramIndex) const;
  const char* GetParamName(int which) const;
  const char* GetParamExprStr(int which,
                              ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  const char* GetParamExprStr(int paramIndex, int arrayIndex,
                              ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  bool ChangeParamExpr(const char *newValue, int paramIndex, int arrayIndex = -1);


  // true if the function exec object is set, and all the input parameters have values
  bool Valid() const;

  // Return value support
  UTL::SV_TYPE GetReturnSVType() const;
  UTL::SV_CONFIG GetReturnSVConfig() const;
  const std::type_info* GetReturnTypeInfo() const;
  const char* GetReturnTypeStr() const;
  const Expr* GetReturnValueExpr() const;
  const char* GetReturnValueExprStr(ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  bool ChangeValueExpr(const char *newValue);

  // Helper function to notify registered tools that something has changed. 
  enum UI_EVENTS { STRUCTURE_CHANGED,
                   VALUE_CHANGED };

  void DoInterToolNotify(UI_EVENTS);
  
  UTL_FuncCallExecPtr GetExecObject() const;

protected:
  ~UTL_FunctionCall();

  virtual boolean Execute__vtl();
  virtual boolean ParseAndLoad__vtl();
  virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                                    const EVO_Status& status,
                                    EVO_StatusData*   data);
  virtual void    DebugDump__vtl(FILE*        file   = stderr,
                                 unsigned int indent = 0,
                                 const char*  select = NULL) const;

  virtual boolean  ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

private:
  // This defines the layout of the cells in the GUI and provides holders for all the
  // accessor functions for getting/setting the cell labels/data.
  // Note that the cell labels are themselves individual cells in the matrix.
  UTL_ToolCellMatrix cellInfoMatrix;

  // This holds the function mid, its arguments and return value, and handles the
  // function execution, including all the arg loading/unloading and func
  UTL_FuncCallExecPtr execObject;

  // Tag name for arrayof group support
  bool showTagName;
  IntArray columnMapParamIndex;

  ExprPtr returnValue;
  SharedString returnValueName;

  // indicates if args are to be wrapped in the tool, default is not wrapped
  bool wrapArgs;

  // There is no point filling out the cell matrix if this is never opened in
  // the tool -- so this is called when the object is first opened in the tool
  void CreateCellMatrix();

  // All of the group computations are the same for insert and delete so this is a
  // common helper function.
  enum ArrayOfAction { INSERT_ROW, DELETE_ROW };
  bool EditArrayOf(ArrayOfAction editAction, int row, int col);

  // this is so Load has access to the exec object
  friend class UNA_FunctionCall;

}; // UTL_FunctionCall */

#endif // UTL_FUNCTIONCALL_H
