//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_ToolCellMatrix.h
// Created: Jul 24, 2007
// Description:
//

#ifndef UTL_TOOLCELLMATRIX_H
#define UTL_TOOLCELLMATRIX_H

#include <array_typedefs.hxx>
#include <mtplib/ev_ExprDisplayMode.hxx>
#include <sm_chrptr.hxx>

#include <string>

class ExprFinderMetaObject;

///////////////////////////////////////////////////////////////////////////////
//
//  class UTC_CallbackArgs
//
//  Description:
//  This structure is the argument to all of the cell callbacks.
//
class UTC_CallbackArgs {
public:
  UTC_CallbackArgs(BaseSharedObject *obj, int index1, int index2)
    : object(obj), indexArg1(index1), indexArg2(index2), strArg(NULL), 
      displayMode(ev_ShowExpr) {}

  UTC_CallbackArgs(BaseSharedObject *obj, int index1, int index2, ev_ExprDisplayMode mode)
    : object(obj), indexArg1(index1), indexArg2(index2), strArg(NULL), 
      displayMode(mode) {}

  UTC_CallbackArgs(BaseSharedObject *obj, int index1, int index2, const char *str)
    : object(obj), indexArg1(index1), indexArg2(index2), strArg(str), 
      displayMode(ev_ShowExpr) {}

  UTC_CallbackArgs(BaseSharedObject *obj, int index1, int index2, int index3, const char *str)
    : object(obj), indexArg1(index1), indexArg2(index2), indexArg3(index3), strArg(str), 
      displayMode(ev_ShowExpr) {}

  UTC_CallbackArgs(BaseSharedObject *obj)
    : object(obj) {}

  ~UTC_CallbackArgs() {}

  BaseSharedObject *GetObject() const { return object; }
  int GetIndex1() const { return indexArg1; }
  int GetIndex2() const { return indexArg2; }
  int GetIndex3() const { return indexArg3; }
  const char* GetString() const { return strArg; }
  ev_ExprDisplayMode GetDisplayMode() const { return displayMode; }
  
private:
  BaseSharedObject *object;
  int indexArg1;
  int indexArg2;
  int indexArg3;
  const char *strArg;
  ev_ExprDisplayMode displayMode;

  // I don't need these and I am not adding them unless I have a good reason.
  UTC_CallbackArgs(const UTC_CallbackArgs &);
  UTC_CallbackArgs& operator=(const UTC_CallbackArgs &);
};



///////////////////////////////////////////////////////////////////////////////
//
//  class UTC_CallbackFuncs
//
//  Description:
//  This defines the cell callback function signatures and
//  contains the set of callback functions for a single cell.
//  It also manages a static table of registered callback functions.
//
class UTC_CallbackFuncs {
public:
  // signatures for cell callbacks
  typedef const char* (*DisplayStrFn)(const UTC_CallbackArgs&);
  typedef Expr* (*ExprFn)(const UTC_CallbackArgs&);
  typedef const ExprType& (*ExprTypeFn)(const UTC_CallbackArgs&);
  typedef const ExprTypeArray* (*ExprTypesFn)(const UTC_CallbackArgs&);
  typedef ExprFinderMetaObject* (*ExprFindersFn)(const UTC_CallbackArgs&);
  typedef const BaseSymbol* (*ObjectFn)(const UTC_CallbackArgs&);
  typedef ev_type (*ObjectTypeFn)(const UTC_CallbackArgs&);
  typedef bool (*SetValueFn)(const UTC_CallbackArgs&);
  typedef const char* (*BreakpointFn)(const UTC_CallbackArgs&);
  typedef const char* (*TooltipFn)(const UTC_CallbackArgs&);
  typedef const char* (*DescriptionFn)(const UTC_CallbackArgs&);
  typedef int (*SubObjectFn)(const UTC_CallbackArgs&);
  typedef bool (*BlockLocalFn)(const UTC_CallbackArgs&);

  UTC_CallbackFuncs(const char *cName, DisplayStrFn dFn, ExprFn eFn = NULL,
                    ExprTypeFn etFn = NULL, ExprTypesFn etsFn = NULL, 
                    ExprFindersFn efFn = NULL,
                    ObjectFn oFn = NULL, ObjectTypeFn otFn = NULL, SetValueFn sFn = NULL,
                    BreakpointFn bFn = NULL, TooltipFn ttFn = NULL, 
		    DescriptionFn descFn = NULL, SubObjectFn subFn = NULL,
                    BlockLocalFn blockFn = NULL);
  
  ~UTC_CallbackFuncs() { }

  DisplayStrFn GetDisplayStrCB() const { return displayStrFn; }
  ExprFn GetExprCB() const { return exprFn; }
  ExprTypeFn GetExprTypeCB() const { return exprTypeFn; }
  ExprTypesFn GetExprTypesCB() const { return exprTypesFn; }
  ExprFindersFn GetExprFindersCB() const { return exprFindersFn; }
  ObjectFn GetObjectCB() const { return objFn; }
  ObjectTypeFn GetObjectTypeCB() const { return objTypeFn; }
  SetValueFn GetSetValueCB() const { return setValueFn; }
  BreakpointFn GetBreakpointCB() const { return breakpointFn; }
  TooltipFn GetTooltipCB() const { return tooltipFn; }
  DescriptionFn GetDescriptionCB() const { return descriptionFn; }
  SubObjectFn GetSubObjectCB() const { return subObjFn; }
  BlockLocalFn GetBlockLocalCB() const { return blockLocalFn; }

  // all entries for a class are expected to be consequtive entries in the table
  // the index is an offset from the first entry found for the given classname
  static UTC_CallbackFuncs* GetFuncs(const char *cName, int index);

private:
  std::string className; // the name of the class these callbacks are relevant to
  
  DisplayStrFn displayStrFn;    // callbacks to access cell data
  ExprFn       exprFn;
  ExprTypeFn   exprTypeFn;
  ExprTypesFn  exprTypesFn;
  ExprFindersFn exprFindersFn;
  ObjectFn     objFn;
  ObjectTypeFn objTypeFn;
  SetValueFn   setValueFn;
  BreakpointFn breakpointFn;
  TooltipFn   tooltipFn;
  DescriptionFn descriptionFn;
  SubObjectFn   subObjFn;
  BlockLocalFn blockLocalFn;

  static UTC_CallbackFuncs **CBTable;
  static int CBTableSize;
  static int CBTableEntries;
};



///////////////////////////////////////////////////////////////////////////////
//
//  class UTL_ToolCellInfo
//
//  Description:
//  This contains all the information about a particular cell, along with 
//  pointers to the callback functions that get/set the cell data.
//  The cell matrix class below contains this cell info.
//
struct UTL_StaticCellInfo;  // this is below 

class UTL_ToolCellInfo : public BaseSharedObject {
public:
  enum CellType { NO_CELL, LABEL, STRING, EXPR, OBJECT, OBJECT_SUBOBJECT,
                  BREAKPOINT, BOOL, ENUM };

  enum CellAttributes { NO_ATTRIBUTES           = 0x00000000, 
                        INPUT_VALUE             = 0x00000001, // can pertain to both the in/out
                        OUTPUT_VALUE            = 0x00000002, //   value and label cells
                        PARAM_GROUP_LABEL       = 0x00000004,
                        ARRAY_OF_ELEMENT        = 0x00000008,
                        HAS_TOP_EDGE            = 0x00000010,
                        HAS_BOTTOM_EDGE         = 0x00000020,
                        HAS_LEFT_EDGE           = 0x00000040,
                        HAS_RIGHT_EDGE          = 0x00000080,
                        IS_PARAM_GROUP_CELL     = 0x00000100,
                        IS_BUILT_IN_VALUE       = 0x00000200,
                        COLLAPSIBLE             = 0x00000400,
                        REDUNDANT_DATA          = 0x00000800,
                        NOT_EDITABLE            = 0x00001000,
                        EDITABLE                = 0x00002000,
                        IS_INHERITED            = 0x00004000,
                        DISABLED                = 0x00008000,
                        PARAM_CHECK_FAILED      = 0x00010000,
                        DEVICE_SETUP_CELL       = 0x00020000,
                        RESULT_PROCESSING_CELL  = 0x00040000,
                        SURE_TEST_BREAKPOINT    = 0x00080000,
                        NO_UNITS                = 0x00100000,
                      };

  UTL_ToolCellInfo(int id1, int id2, CellType cType, CellAttributes cAttr, 
                   const char *cName, int offset);
  UTL_ToolCellInfo(const UTL_ToolCellInfo&);
  UTL_ToolCellInfo(const UTL_StaticCellInfo &cellInfo);
  ~UTL_ToolCellInfo() { className.free(); }

  UTL_ToolCellInfo& operator=(const UTL_ToolCellInfo&);
  UTL_ToolCellInfo& operator=(const UTL_StaticCellInfo&);

  int GetCellId1() const { return cellId1; }
  int GetCellId2() const { return cellId2; }
  CellType GetCellType() const { return cellType; }
  const char *GetCellTypeString()const;
  CellAttributes GetCellAttributes() const { return cellAttr; }
  const char *GetCellAttributesString() const;
  bool HasCellAttribute(CellAttributes attr) const { return ((attr & cellAttr) != 0); }
  int GetOffsetIndex() const { return offsetIndex; }

  void SetCellId1(int id) { cellId1 = id; }
  void SetCellId2(int id) { cellId2 = id; }
  void SetCellAttr(CellAttributes attr) { cellAttr = attr; }

  UTC_CallbackFuncs::DisplayStrFn GetDisplayStrCB() const;
  UTC_CallbackFuncs::ExprFn GetExprCB() const;
  UTC_CallbackFuncs::ExprTypeFn GetExprTypeCB() const;
  UTC_CallbackFuncs::ExprTypesFn GetExprTypesCB() const;
  UTC_CallbackFuncs::ExprFindersFn GetExprFindersCB() const;
  UTC_CallbackFuncs::ObjectFn GetObjectCB() const;
  UTC_CallbackFuncs::ObjectTypeFn GetObjectTypeCB() const;
  UTC_CallbackFuncs::SetValueFn GetSetValueCB() const;
  UTC_CallbackFuncs::BreakpointFn GetBreakpointCB() const;
  UTC_CallbackFuncs::TooltipFn GetTooltipCB() const;
  UTC_CallbackFuncs::DescriptionFn GetDescriptionCB() const;
  UTC_CallbackFuncs::SubObjectFn GetSubObjectCB() const;
  UTC_CallbackFuncs::BlockLocalFn GetBlockLocalCB() const;
  void DebugDump(FILE *file, int indent) const;

private:
  int cellId1;                  // identifies the cell for accessing the data in its
                                // respective data structure, e.g. the arg list
  int cellId2;                  // in most case this is the row and col, but not always
  
  CellType cellType;            // type of the data in the cell
  CellAttributes cellAttr;      // various attributes of the cell

  sm_chrptr className;          // the className and offsetIndex together are
  int offsetIndex;              // used to find UTC_CallbackFuncs entry in table 

  UTC_CallbackFuncs* FindCallbackFuncs() const;
};


///////////////////////////////////////////////////////////////////////////////
//
//  struct UTL_StaticCellInfo and UTL_StaticCellRow
//
//  Description:
//  These structures can be used by the object to construct a static
//  array of cell info for those rows that are always present.
//  The UTL_ToolCellInfo class can be constructed from a UTL_StaticCellInfo and
//  the UTL_ToolCellMatrix class can be constructed from an array of UTL_StaticCellRow.
//
struct UTL_StaticCellInfo {
  int                               cellId1;
  int                               cellId2;
  UTL_ToolCellInfo::CellType        cellType;
  UTL_ToolCellInfo::CellAttributes cellAttr;
  const char  *className;
  int offsetIndex;

  // This contains one cell whose type is NO_CELL and should be used as the
  // last row in the static array passed to the UTL_ToolCellMatrix constructor
  static UTL_StaticCellInfo NullRow[];
  static const int NumNullRows;
};

struct UTL_StaticCellRow {
  UTL_StaticCellInfo *row;
  int numCols;
};


///////////////////////////////////////////////////////////////////////////////
//
//  Class UTL_ToolCellMatrix
//
//  Description:
//  This is a row based matrix of columns, where each row can have a different
//  number of columns, containing cell information for displaying and changing
//  the cell data.
//



class UTL_ToolCellMatrix {
public:
  UTL_ToolCellMatrix();
  ~UTL_ToolCellMatrix();

  // Use this to initialize the matrix from a static array. The end of the array is 
  // indicated by making the last row be the UTL_StaticCellInfo::NullRow
  UTL_ToolCellMatrix(const UTL_StaticCellRow *);

  int GetNumRows() const;
  int GetNumCols(int row) const;
  int GetMaxNumCols() const;

  bool ValidRow(int row) const;
  bool ValidIndices(int row, int col) const;
  
  const UTL_ToolCellInfo* GetCellInfo(int row, int col) const;

  void InsertRow(int rowNum, int numCol);
  void InsertRow(int rowNum, const UTL_StaticCellRow &rowInfo);
  
  void AddRowInfo(int row, const UTL_StaticCellRow &rowInfo);
  void AddCellInfo(int row, int col, const UTL_ToolCellInfo &info);
  void AddCellInfo(int row, int col, const UTL_StaticCellInfo &info);
  
  // These two are not implemented - the idea was to....
  //   Skootch/Squeeze the row only in the given column or range of columns
  //   Skootch checks to see if the row after endRow is an empty cell and if not then
  //   it inserts a row.
  //   Squeeze sets the entries for the last row in the given range of columns to NULL
  // I thought I needed that for insert/delete if ArrayOf rows, but I did something else.
  //void SkootchRows(int startRow, int endRow, int startCol, int endCol);
  //void SqueezeRows(int startRow, int endRow, int startCol, int endCol);

  void DeleteRow(int row);
  
  // Clears all rows from the matrix starting with the given row 
  void Clear(int startingRow = 0);

  void DebugDump(FILE* file, int indent) const;
  
private:
  // I don't want a 2d array because I want each row to be able to have a different
  // number of cells - so I have to manage this myself
  typedef BaseSharedShm1D<UTL_ToolCellInfoArray> CellInfoMatrix;
  CellInfoMatrix cellMatrix;

  // I don't need these and I am not adding them unless I have a good reason.
  UTL_ToolCellMatrix(const UTL_ToolCellMatrix&);
  UTL_ToolCellMatrix& operator=(const UTL_ToolCellMatrix&);

  void AddCellInfo(int row, int col, UTL_ToolCellInfo *info);

};



///////////////////////////////////////////////////////////////////////////////
//
//  class UTL_ToolCellData
//
//  Description:
//  This class is used by the object to return the cell data to the tool.
//  It needs to be kept as small as possible because it is constructed on the stack.
//  
class UTL_ToolCellData {
public:
  UTL_ToolCellData(BaseSharedObject *obj, const UTL_ToolCellInfo *info)
    : object(obj), cellInfo(info)
  { }
  
  UTL_ToolCellData(const UTL_ToolCellData &other) { *this = other; }
  
  ~UTL_ToolCellData() { }

  UTL_ToolCellData& operator=(const UTL_ToolCellData &other)
  { object = other.object; cellInfo = other.cellInfo; return *this; }
  
  UTL_ToolCellInfo::CellType GetCellType() const;
  UTL_ToolCellInfo::CellAttributes GetCellAttributes() const;

  // The mode is only relevant for expressions, for all other cell types it is ignored.
  const char* GetDisplayString(ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  Expr* GetExpr();
  const ExprType &GetExprType();
  const ExprTypeArray* GetExprTypes();
  ExprFinderMetaObject* GetExprFinders();
  const BaseSymbol* GetObject() const;
  ev_type GetObjectType() const;
  const char* GetBreakpointState() const;
  const char* GetTooltipStr() const;
  const char* GetDescriptionStr() const;
  int GetSubObjectIndex() const;

  // When a TestGroup is inherited, certain block value changes require that all the
  // blocks are made local, and certain array-of changes require that the entire
  // array-of group expressions become local. This API is for the tool to call when
  // values are changed in a cell so the user can be warned about this and have the
  // opportunity to cancel. 
  bool HasMakeLocalSideEffects() const;
  
private:
  BaseSharedObject *object;
  const UTL_ToolCellInfo *cellInfo;
};


#endif

