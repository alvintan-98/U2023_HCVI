////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTL_UTest.h
// Created:     Friday June 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/22/07       Initial implementation, diana_UTL_114520
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/utest/UTL_UTest.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include "Chrptr1dArray.hxx"
#include "PrimitiveArrays.hxx"
#if !defined(UTL_UTEST_H)
#define UTL_UTEST_H


#include <Test.hxx>
#include <array_typedefs.hxx>

#include <string>
#include <sstream>
#include <set>
#include <map>
#include <vector>

#include "include/Breakpoint.h"
#include <UTL_ToolCellMatrix.h>
#include <UnisonGlobals.h>
#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupGUICommon.h"
#include "BaseStatusObj.hxx"

#ifdef PHASE_EXEC_LIB
#include <boost/container/flat_set.hpp>
#endif

namespace UTL {
  class StringS;
}
class utl_LimitStruct;
struct ActiveBreakPointHelper;

/////////////////////////////////////////////
//
//      Helpers
//

// returns true if the type is the new unison TM_RESULT
inline bool ExprTypeIsTmResult(const ExprType &etype)
{
  static int enum_index = ev_EnumTypeLookup("TM_RESULT:");
  return (etype.GetType() == EXPR_ENUM  &&  
          etype.GetEnumIndex() == enum_index);
}


/////////////////////////////////////////////
//
//      Classes that support the UUT_Block's built-in arguments
//
//


// I want to use a static initializer for the static ArgInfo array below,
// so this cannot have a constructor and its data must be public.
// But I've protected it as best I could by making the ArgInfo array private and 
// having its accessor return a const reference.
struct UUTB_BuiltInArgInfo {
  enum ArgIdentifier { INVALID_ARG_ID = -1,
                       ENABLE = 0,
                       VALUE,
                       RESULT,
                       CONTINUE_ON_FAIL,
                       NUM_ARGS,
                     };

  ArgIdentifier argId;
  std::string name;
  std::string typeString;
  ExprType exprType;
  bool isInput;
  std::string defaultValue;
  int exprParentId;

  static void InitializeExprTypes();

  bool IsValid() const;

  const char* GetName() const;
  const SharedString* GetNameSharedString() const;
  
  static const UUTB_BuiltInArgInfo& GetInfo(int which);
  static const UUTB_BuiltInArgInfo& GetInfo(ArgIdentifier which);

private:
  static UUTB_BuiltInArgInfo ArgInfo[NUM_ARGS];

  void InitializeExprType();
};


class UUT_Block;
class UUTB_BuiltInArgs
{
public:
  UUTB_BuiltInArgs(UUT_Block *parentBlock);
  ~UUTB_BuiltInArgs();

  UUTB_BuiltInArgs& operator=(const UUTB_BuiltInArgs &other);

  Expr* GetExpr(int which) const;
  const ExprType &GetExprType(int which) const;
  Expr* GetExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId) const;

  bool ChangeExpr(int which, const char *newValue);

  void RestoreExprDefault(int which, bool execIsFunction);
  void RestoreExprDefault(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                          bool execIsFunction = false);
  
  void Inherit(const UUTB_BuiltInArgs &inheritFrom);
  void Disinherit();
  void MakeLocal();
  bool HasAnyLocalExpr() const;
  void DoInheritanceBookeepingAfterClone(const UUTB_BuiltInArgs &other);

  void DebugDump(FILE *file, unsigned int indent) const;

  static int NumArgs() { return NUM_ARGS; }
  static const char* GetArgName(int which);
  
private:
  UUT_BlockPtr parent;

  enum NumArgs { NUM_ARGS = UUTB_BuiltInArgInfo::NUM_ARGS };
  
  ExprPtr args[NUM_ARGS];

  // not the way to make copies -- call operator= after constructing with the parent
  UUTB_BuiltInArgs(const UUTB_BuiltInArgs &other);
};



///////////////////////////////////////////////////////////////////////////////
//
//      class UUT_ParamDisplayIf
//
//
class UUT_ParamDisplayIf : public BaseSharedObject {
public:
  UUT_ParamDisplayIf(UTL_UTestPtr &parent, const SharedString *blockName, 
                     int lookupId, const char *exprStr);
  ~UUT_ParamDisplayIf();

  bool IsExpr(const Expr *expr) const { return expr == & displayIfExpr; }
  bool IsDisplayed() const { return isDisplayed; }
  void IsDisplayed(bool displayed) { isDisplayed = displayed; }

  bool DisplayParam();

  void SetExprLookupId(int lookupId);

  // dnguyen_UTL_125834
  void DebugDump(FILE *file, unsigned int indent);

private:
  bool isDisplayed;
  Expr displayIfExpr;
};

///////////////////////////////////////////////////////////////////////////////
//
//      class UUT_ResultsProcessing
//
//

static const std::string RESULT_NAME = "Result";

struct ResultsProcessingColumnLabel
{
    std::string labelStr;
    std::string toolTipStr;
    std::string descriptionStr;
};

inline std::map<int, ResultsProcessingColumnLabel> ResultsProcessingLabels()
{
    static const std::map<int, ResultsProcessingColumnLabel> headerParams = {
        {0, {"Tag Name", "", ""}},
        {1, {"Enable", "Enable/Disable Results Row", "Enable - Set to TRUE to execute this row. A disabled row does not contribute to the result of the SureTest. The default value for this parameter is TRUE."}},
        {2, {"Exec", "The name of a user supplied function", "Exec - The name of the function to be executed"}},
        {3, {RESULT_NAME, "Result of the test for this row", "Result - The returned result value of the user supplied function test"}},
        {4, {"Comment", "Comment Value", "Comment - Optional comment field for test program documentation purposes"}}
    };
    return headerParams;
}
class UUT_ResultsProcessing : public BaseStatusObj
{
public:
    UUT_ResultsProcessing(UUT_Block* parent, const std::string &tagName="");
    UUT_ResultsProcessing(const UUT_ResultsProcessing& other, UUT_Block& otherBlock, const char* newTag, bool inherit, bool maintainInheritance, bool doExecObjPropagation);
    ~UUT_ResultsProcessing();

    bool SetTag(std::string const& tag, bool forInheritancePropagation = false);
    std::string GetTag();
    const char* GetTagCStr();
    bool IsTagLocal()
    {
        return tagIsLocal;
    }

    Expr* GetEnableExpr() { return enable.dref(); }
    bool SetEnableExpr(const char* inputValue, bool forInheritancePropagation = false);
    const Expr* GetEnableExpr() const { return enable.dref(); }
    bool IsEnableLocal() { return enableIsLocal; }
    bool IsEnabled() const;
    void SetEnable(bool enabled, bool forInheritancePropagation = false);

    void SetComment(std::string const& tag, bool forInheritancePropagation = false);
    std::string GetComment();
    bool IsCommentLocal()
    {
        return commentIsLocal;
    }

    const char* GetFunctionName() const;
    UTL_BaseMid* GetFunction() const;
    bool PutFunction(const char *objName);
    bool PutFunction(UTL_BaseMid& mid, bool forInheritancePropagation = false);

    void ReplaceFunction(UTL_BaseMid &oldExec, UTL_BaseMid &newExec);
    bool ClearFunction(bool clearReturnValue = true);
    UTL_ResultsProcessingExec *GetExecObjectForLoad() { return exec.dref(); }
    bool IsExecLocal()
    {
        return execIsLocal;
    }

    // Parameter accessors/mutators.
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

    Expr* GetReturnValue()
    {
        return returnValue.dref();
    }

    Expr* GetReturnValue() const
    {
        return returnValue.dref();
    }

    void DebugDump(FILE* file, unsigned int indent, int idx);
    UTL::EnumM<UTL::TM_RESULT> Execute();
    
    // Inheritance support
    bool HasAnyLocalExpr() const;
    bool HasAnyLocalArrayOfExpr(int whichArg) const;
    bool IsParamLocal(int whichArg) const;
    bool IsLocal() const;
    void MakeLocal();
    bool IsCommentLocal() const { return commentIsLocal; }
    bool IsTagLocal() const { return tagIsLocal; }
    bool IsEnableLocal() const { return enableIsLocal; }
    bool IsExecLocal() const { return execIsLocal; }

    void Inherit(UUT_Block* otherBlock, UUT_ResultsProcessing* otherResultsProcessing);
    void Disinherit();

private:
    SharedString                 tag;
    bool                         tagIsLocal;
    ExprPtr                      enable;
    bool                         enableIsLocal;
    sm_chrptr                    comment;
    bool                         commentIsLocal;
    UTL_ResultsProcessingExecPtr exec;
    bool                         execIsLocal;
    UUT_BlockPtr                 parent;
    ExprPtr                      returnValue;
    SharedString                 returnValueName;
    UTL_UTest* GetUTest(); // grandparent
    UUT_Block* GetBlock(); // parent
};

typedef BaseSharedShm1D<UUT_ResultsProcessing> UUT_ResultsProcessingArray;

///////////////////////////////////////////////////////////////////////////////
//
//      class UUT_Block
//
//

class UTL_UTest;
struct BlockExecData;
typedef BaseSharedShm1D<DeviceSetupGUICommon::DeviceSetupShared::VisualInfoShared> VisualInfoArray;
typedef BaseSharedShm1D<DeviceSetupGUICommon::DeviceSetupShared::ExpandInfoShared> CollapseInfoArray;
class UUT_Block : public BaseStatusObj
{
public:
  UUT_Block(UTL_UTest &parentTest, bool isDummyBlock = false);

  // This constructor is used for copying, cloning and for inheriting
  UUT_Block(const UUT_Block &other, UTL_UTest &parentTest, int blockNum, 
            const char *newTitle = NULL, bool inherit  = false, 
            bool maintainInheritance = false, bool doExecObjPropagation = true);

  ~UUT_Block();

  enum class Section
  {
      Setup = 0,
      AfterSetup,
      Exec,
      ExitSetup,
      ResultsProcessing,
      AfterTest
  };
  static int NumSections;

  //
  //    GUI Support functions
  //

  bool MatrixRedrawNeeded() const;

  // Used by the GUI to open/close the block, turn on/off the wrapping
  void Open();
  void Close();
  bool IsOpen() const;
  void TurnWrappingOn();
  void TurnWrappingOff();
  bool WrappingIsOn() const;
  bool IsSureTestBreakpointEnabled(int row, int col);
  void ToggleSureTestBreakpoint(int row, int col, bool failMode = false);

  static int GetStaticNumRows();
   
  // Accessors for the GUI to use to get the labels and get/set the values of the
  // individual cells in the blocks
  // Note that the row, and col parameters are truly row and column appear in the spreadsheet
  bool HasCellMatrix() const;
  int GetNumCellRows() const;
  // Return number of columns for the current rows
  int GetNumCellCols(int row) const;
  // Return the maximum number of columns in all rows
  int GetMaxNumCellCols() const;

  // GUI support to access general cell information
  UTL_ToolCellData GetCellData(int row, int col);

  bool SetCellValue(int row, int col, const char *newValue, 
                    EVO_FlowNode *flowNodeContext = NULL);
  int GetParamGroupIndex(int row, int col) const;

  // This returns the total number of rows displayed for the column containing the
  // given cell on a per-group basis. Does not include those blank rows that are
  // fillers because other columns are longer.
  int GetNumRowsInColForGroup(int row, int col) const;

  // GUI ArrayOf Support
  bool InsertArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
  bool AppendArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
  bool DeleteArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext = nullptr);

  bool AddDeviceSetupRow(int row, int col, bool appendRow);
  bool DeleteDeviceSetupRow(int row, int col);

  bool AddResultsProcessingRow(int row, int col, bool appendRow, const char* inputValue);
  bool DeleteResultsProcessingRow(int row, int col);

    // bool CellExecuteSetup(int row, int col); // Execute DeviceSetup from breakpoint
    // bool CellExecuteRow(int row, int col);   // Execute a row from breakpoint
    // bool CellDisplayValue(int row, int col); // Call DisplayValue callback from breakpoint

  // called whenever this test is being opened in the tool
  void IsBeingLoadedByTestTool();


  //
  //  General accessors 
  //

  // Parent getter
  // I am not adding a parent setter for now because it implies that the parent can
  // change or that a block can be copied from one test to a different one. And if
  // that is true then all the internal expressions need to be renamed.
  const UTL_UTest* GetParent() const { return parent.dref(); }
  UTL_UTest* GetParent() { return parent.dref(); }

  // Title accessors
  // SetTitle will fail if another block in the same test already has the given title.
  // Passing in NULL or an empty string to SetTitle will clear the title.
  const char* GetTitle() const;
  const SharedString& GetSharedTitle() const { return title; }
  bool SetTitle(const char *newTitle, bool propagate = true,
                bool forInheritancePropagation = false);

  // Block number accessors
  // The setter sets the blockNumber so long as given number is not negative.
  // If a negative number is given, sets the blockNumber to invalid.
  int GetBlockNumber() const { return blockNumber; }
  void SetBlockNumber(int num);

  // Get Expr Lookup Id
  int GetLookupId() const;
  void UpdateLookupIds();

  // this is called from UTL_UTest::SetExprChange when it get notified 
  void ExprChangedValue(const EVO_Status &status, const Expr *expr);
  
  stgcore::Privacy GetUserPrivacy() const;
  void SetUserPrivacy(stgcore::Privacy privacy);
  stgcore::Privacy GetDerivedPrivacy() const;
  void SetDerivedPrivacy(stgcore::Privacy privacy);
  int                      GetNumDerivedPrivacyTrail() const;
  std::vector<const char*> GetDerivedPrivacyTrail() const;


  // Accessors for the built-in arguments
  static int GetNumBuiltInArgs()  { return UUTB_BuiltInArgs::NumArgs(); }
  static const char* GetBuiltInArgName(int which)
    { return UUTB_BuiltInArgs::GetArgName(which); }
  static const char* GetBuiltInArgName(UUTB_BuiltInArgInfo::ArgIdentifier argId)
    { return UUTB_BuiltInArgs::GetArgName(argId); }

  Expr* GetBuiltInArgExpr(int which) { return builtInArgs.GetExpr(which); }
  const ExprType &GetBuiltInArgExprType(int which) const { return builtInArgs.GetExprType(which); }
  Expr* GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId)
    { return builtInArgs.GetExpr(argId); }

  const char* GetBuiltInArgExprStr(int which,
                                   ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  const char* GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                                   ev_ExprDisplayMode displayMode = ev_ShowExpr) const;


  bool ChangeBuiltInArgExpr(int which, const char *newValue);
  bool ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                            const char *newValue);

  // These wrap the ones above to make the code cleaner 
  Expr* GetEnableExpr() { return GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE); }
  Expr* GetValueExpr() { return GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE); }
  Expr* GetResultExpr() { return GetBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT); }
  Expr* GetContinueOnFailExpr() 
    { return GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL); }

  bool EnableExprIsRTV() const;

  // Execute object accessors and argument support
  int NumPhases() const;

  // True if the exec is a SureTest test method
  bool GetIsSureTest() const;

  // Main Exec object
  const char* GetExecObjectName() const;
  UTL_BaseMid* GetExecObject() const;

  // At load time we don't make the cell matrix 
  bool PutExecObject(const char *objName, bool makeCellMatrix = true, 
                     bool forLibraryReload = false);
  bool PutExecObject(UTL_BaseMid&, bool makeCellMatrix = true, 
                     bool forLibraryReload = false, 
                     bool forInheritancePropagation = false,
                     bool doPropagation = true);

  void ReplaceExecObject(UTL_BaseMid &oldExec, UTL_BaseMid &newExec);
  void ClearExecObject(bool clearValue = true);

  bool ClearResultsProcessingFunction(int rpIndex);
  bool PutResultsProcessingFunction(int rpIndex, const char *objName, bool makeCellMatrix = true, bool forLibraryReload = false);
  bool PutResultsProcessingFunction(int rpIndex, UTL_BaseMid&, bool makeCellMatrix = true, 
                     bool forLibraryReload = false, 
                     bool forInheritancePropagation = false,
                     bool doPropagation = true);

  bool TagIsValid(const std::string &tagArg) const;

  // Results Processing
  int GetNumResultsProcessing() const;
  UUT_ResultsProcessing* GetResultsProcessing(int index, const std::string& tagName = "");
  UUT_ResultsProcessing const* GetResultsProcessing(int index) const;
  bool InsertResultsProcessingRow(int index, const char* inputValue);
  bool DeallocateResultsProcessing(int index);
  std::string GetNextResultsProcessingTagName();
  void ReleaseResultsProcessingTag(const std::string &tagName);

  const char*       GetResultsProcessingTagName(int rpIndex);
  bool              IsResultsProcessingTagNameInherited(int rpIndex);
  bool              SetResultsProcessingTagName(int rpIndex, const char* inputValue, bool forInheritancePropagation = false);

  const char*       GetResultsProcessingEnableStr(int rpIndex);
  Expr*             GetResultsProcessingEnableExpr(int rpIndex);
  const ExprType&   GetResultsProcessingEnableExprType(int rpIndex);
  bool              SetResultsProcessingEnableExpr(int rpIndex, const char* inputValue, bool forInheritancePropagation = false);
  bool              GetResultsProcessingEnableIsInherited(int rpIndex);

  UTL_BaseMid*      GetResultsProcessingExec(int rpIndex) const;
  const char*       GetResultsProcessingExecName(int rpIndex);
  bool              SetResultsProcessingExecExpr(int rpIndex, const char* inputValue);
  bool              GetResultsProcessingExecIsInherited(int rpIndex);

  const char*       GetResultsProcessingComment(int rpIndex);
  bool              SetResultsProcessingComment(int rpIndex, const char* inputValue, bool forInheritancePropagation = false);
  bool              IsResultsProcessingCommentInherited(int rpIndex);

  const char*       GetResultsProcessingResultStr(int rpIndex, ev_ExprDisplayMode displayMode = ev_ShowExpr);
  Expr*             GetResultsProcessingResult(int rpIndex);
  const ExprType&   GetResultsProcessingResultExprType(int rpIndex);
  bool              SetResultsProcessingResult(int rpIndex, const char* inputValue);

  const char*       GetResultsProcessingExecParamLabel(int rpIndex, int paramIndex);
  const char*       GetResultsProcessingExecParamLabelToolTip(int rpIndex, int paramIndex);
  const char*       GetResultsProcessingExecParamLabelDescription(int rpIndex, int paramIndex);
  const char*       GetResultsProcessingExecParamStr(int rpIndex, int paramIndex, ev_ExprDisplayMode displayMode = ev_ShowExpr);
  Expr*             GetResultsProcessingExecParamExpr(int rpIndex, int paramIndex);
  bool              SetResultsProcessingExecParamExpr(int rpIndex, int paramIndex, const char* inputValue);
  const ExprType&   GetResultsProcessingExecParamExprType(int rpIndex, int paramIndex);

  bool              IsResultsProcessingParamLocal(int rpIndex, int paramIndex);
  

  std::string GetNextExecuteRowTagName();
  void ReleaseExecuteRowTag(const std::string &tagName);

  int GetNumArgs() const;
  bool ArgIsArray(int which) const;
  bool ArgIsExpr(int which) const;
  int GetArgArrayLen(int which) const;
  Expr* GetArg(int argIndex, int arrayIndex = -1) const;
  const ExprType &GetArgType(int argIndex) const;
  const ExprTypeArray* GetArgTypes(int argIndex) const;
  ExprFinderMetaObject* GetArgFinders(int argIndex) const;
  const char* GetArgName(int which) const;
  const char* GetArgExprStr(int which,
                            ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  const char* GetArgExprStr(int argIndex, int arrayIndex,
                            ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
  bool ChangeArgExpr(const char *newValue, int argIndex, int arrayIndex = -1);

  UTL::SV_TYPE          GetArgSVType( int which ) const;
  UTL::SV_CONFIG        GetArgSVConfig( int which ) const;
      const std::type_info* GetArgTypeInfo( int which ) const;
      ev_ArrayOfExpr*  GetArgArray( int argIndex ) const;

  // if present array-of size is less than newSize, then adds elements with default 
  // values to fill out the array to newSize
  bool PreSizeArrayOf(int which, int newSize);

  // get label for the parameter group
  const char* GetParamGroupLabel(int whichGroup) const;

  // return index of the argument with the given name
  // returns -1 if there is no argument that name
  int GetArgIndex(const char *argName) const;

  // given the name or index of an argument that is an array-of, finds the
  // beginning/ending index for the corresponding array-of group -- note that 
  // these beg/end indices are relative to the group
  //
  // if the arg with that name/index is not an array-of returns false
  bool FindArrayOfGroupBoundaries(int argIndex, int &groupIndex, 
                                  int &indexInGroup, int &begIndex, int &endIndex) const;

  // Set/Get name tag for the array-of argument given paramIndex and arrayOfIndex
  // where paramIndex is the index for 1st param in the arrayof group
  // and arrayofIndex is the row to indicate which element in the arrayof
  bool SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex, const char *name,
                              bool forInheritancePropagation = false);
  const char *GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const;

  // Access functions used to map from column to paramIndex and via versa
  // Since block label, array-of tagname are not part of the params but they also
  // occupy some space in the spredsheet.  Therefore, column to param index
  // is not a 1-1 mapping.  The following API will help used to do that job
   int GetColumnIndexForGroupAndParamIndex(int groupIndex, int paramIndex) const;
   int GetParamIndexInGroupForColumn(int groupIndex, int column) const;

  // Use for GUI to display tagname for arrayof group
   void SetShowTagName(bool showName);

  // All of the group computations are the same for insert and delete so this is a
  // common helper function.
  // Some callers already have the info in the default args so added this so that
  // doesn't have to be recomputed
  enum ArrayOfAction { INSERT_ROW, DELETE_ROW };
  bool EditArrayOf(ArrayOfAction editAction, int row, int col, EVO_FlowNode *flowNodeContext = nullptr,
                   int argIndex = -1, int labelRow = -1, 
                   bool forInheritancePropagation = false);

  // returns true if block is enabled for the given site.
  bool IsEnabled(ev_SiteNumber site = Expr::GetDisplaySite()) const;

  // returns the list of sites from the given list that are enabled for this block 
  ev_SiteInfo GetEnabledSites(const ev_SiteInfo &sites);

  // Inheritance support 
  void Disinherit();    // Disinherits all inherited expressions
  void MakeLocal();     // Makes all inherited expressions local

  // True if the ArrayOf Arg was explicitly made local because of structure change
  // This is different from HasAnyLocalArrayOfExpr, which is based off the state of
  // the expr
  bool IsArrayOfArgLocal(int whichArg);
  bool IsArrayOfArgLocal(int row, int col);

  // These two are Inheritance support for Ascii saving
  // returns true if the block has any expressions that have local values
  // returns false if they are all inherited
  bool HasAnyLocalExpr() const;
  bool HasAnyLocalArrayOfExpr(int whichArg) const;

  // Execute functions
  bool ExecInitialize(const ev_SiteInfo &sites, bool force = false);
  bool ExecParamCheck(const ev_SiteInfo &sites, bool force = false, 
                      bool isBeingCalledFromTool = false);
  bool ExecPrepareOnLoad(const ev_SiteInfo &sites);
  bool ExecPrepareOnDemand(const ev_SiteInfo &sites);
  void Execute(ev_SiteInfo &sites);
  void Execute(ev_BlockExecInfo&, const ev_SiteInfo&);

  bool ExecNeedsInitialized() const;

  // this is needed by margin & plot so that the parameters in this block dependent on
  // what's being varied get updated and reloaded into the exec object
  // margin & plot call this directly
  void LoadParamsIntoExecObj();

  // translate ascii arguments
  UTL::StringS TranslateArgs(const std::string &str);

  // error handler support
  //
  // Call the error handler function for my execute object.
  // If a flownode is given, then that is the flownode used to retrieve the UTL
  // method pointer. If none is given then it is retrieved from the runtime context.
  void CallExecObjErrorHandler(EVO_FlowNode *flowNode = NULL);


  void DebugDump(FILE* file, unsigned int indent);
  void Save(FILE* file, int indent);


  // Adds title bar only -- used as the last block in the test so that there is always 
  // something display in the GUI for adding blocks
  static UUT_Block* MakeDummyBlock(UTL_UTest &parent);

  // Named Breakpoint Interface
  UTL_BreakpointSet* GetBlockBreakpointSet();
  UTL_BreakpointList GetBreakpointList();  
  bool SetBreakpointList (const UTL_BreakpointList &blist);  
  bool AddNewBreakpoint (const char* bname);
  bool UpdateTestBreakpointSet ();  // Add this blocks breakpointset to it's parent's breakpointset.  
  const char* GetBreakpointState (); // returns some, none, 
  bool LoadBreakpointsFromMethod ();  // Load time add breakpoints from method.
  // sets a contest for the static BreakIfEnabled API

  int GetCurrentSection(int row, int column);
  int GetDeviceSetupBreakPointBlockIndex(int row, int col);
  int GetCurrentSectionIndex(int row, int column);

  // Check if breakpoint is displayed
  // If it isn't, then we need to recreate the cell matrix before adding them to the table
  bool FindAndExpandEnabledSureTestBreakpoints(ActiveBreakPointHelper* breakpointHelper);

  //////////////////////////////////////////
  // Single step Breakpoint Interface
  // This class keeps track of what breakpoint is currently being checked/stopped at
  // This allows a tool API that uses static members
  class BreakpointContext
  {
  public:
      BreakpointContext(UUT_Block& block, Section section);
      ~BreakpointContext();
      static Section section;  // section in which we are checking for breakpoints
      static UUT_Block* block; // block in which we are checking for breakpoint
  };
  enum class BreakpointState {
    Off,
    On,
    FailOnly,
    OnDisabled,        // display state only
    FailOnlyDisabled,  // display state only
    Unavailable        // display state only
  };

  void DisableAllSureTestBreakpoints();

  BreakpointState GetBreakpointEnableState(Section section, int index) const;
  BreakpointState GetBreakpointDisplayState(Section section, int index) const;
  bool IsBreakpointEnabled(Section section, int index);
  static bool IsBreakpointEnabled(int index); // Static version, depends on the BreakpointContext being set
  void SetBreakpointEnable(Section section, int index, BreakpointState enable);
  void DisableAllBreakpoints(UUT_Block::Section section);
  void BreakIfEnabled(Section section, int index, std::string tagName = "");
  static void BreakIfEnabled(int index, std::string tagName = ""); // Static version, depends on the BreakpointContext being set
  // Per section, declare which rows are allowed to have breakpoints
  void DeclareBreakpointRows(Section section, const std::set<int>& breakpoint_rows);
  bool IsBreakpointAvailable(Section section, int index) const;
  // Breakpoint function (i.e. EV_BreakPoint) assigned as a pointer so we can override in unit tests
  static void InitializeBreakpointFunction(void (*new_breakpoint_function)(const char*));
  // return true and populate parameters if we are stopped at a breakpoint
  static bool GetBreakpointContext(std::string& testgroup, int& blockNumber, Section& section, int& rowIndex);
  //
  void SkootchBreakpoints(Section section, int index);
  static void SkootchBreakpoints(int index);
  //
  void SqueezeBreakpoints(Section section, int index);
  static void SqueezeBreakpoints(int index);
  //
  //
  // Whether each row breakpoint is enabled. First index is the section,
  // Second index is the row within the section. Illegal indexes return false
  Int2dArray singleStepBreakpointEnables;
  // Whether each row can support a breakpoint. First index is the section,
  // Second index is the row within the section.
  // Indexes beyond the array end return true
  Int2dArray singleStepBreakpointRows;
  //
  ShmStringArray cacheSetupEnabledBreakpoints;
  ShmStringArray cacheExitEnabledBreakpoints;
  //
  static bool stopOnNextBreakpoint;   // For single stepping, stop at next breakpoint even if not enabled
  static void (*breakpointFunction)(const char*); // breakpoint function, typically EV_BreakPoint

  bool ExecuteDebugMethod();
  bool DebugExecuteRow(int rowIndex, bool isShmoo = false);
  bool DebugAndExecuteRow(int rowIndex, bool debugAndExecute);
  bool DebugExecuteResultsProcessingRow(int rowIndex);
  UTL::StringS DebugDisplayValue(int rowIndex, UTL::StringS const& parameterName);

  static UTL::TMResultM ShmooSureTestCallback();

  ///////////////////////////////
  BlockExecData & GetExecData() const;
  
// this is for tool to show param check fail status
  void SetParamCheckFail(const UTL::BasicVar &value);
  void SetParamCheckFail(const UTL::BasicVar &value, int row); // for ArrayOf
  void SetParamCheckFail(const UTL::Object &value);

  // Register a characterization result 
  // and specify an initial enable flag state. If such a 
  // result has already been registered, only the enable state
  // will be updated.
  void RegisterCharacterizationResultEnable(const char* resultName, bool enable);

  // Delete a characterization result.
  // An error will be reported if the result name is not valid.
  void DeleteCharacterizationResultEnable(const char* resultName);

  // return true if the name exists.
  bool CharacterizationResultEnableNameExist(const char* resultName);

  // Return the value of the enable flag for the specified 
  // characterization result. 
  // If the result has not been registered, register it and set the 
  // flag to false.
  bool GetCharacterizationResultEnable(const char* resultName);

  // Return an array of the characterization result names.
  const ShmStringArray& GetCharacterizationResultEnableNames();

  UNO_DeviceSetup *GetDeviceSetup() const;
  void SetDeviceSetup(UNO_DeviceSetup *setup, bool inherit = false);
  void MakeDeviceSetupLocal();
  void ClearDeviceSetup();
  bool IsDeviceSetupLocal() const { return isDeviceSetupLocal; }

  UNO_DeviceSetup *GetExit() const;
  void SetExit(UNO_DeviceSetup *setup, bool inherit = false);
  void MakeExitLocal();
  void ClearExit();
  bool IsExitLocal() const { return isExitLocal; }

  // this for BaseSymbolLoadVisitor
  UTL_TMBaseExec *GetExecObjectForLoad() { return execObject.dref(); }
  bool            GetWrapArgs() const    { return wrapArgs; }

  void InitializeDeviceSetupVisualInfo();

  int GetSetupVisualInfoSize()
  {
      return deviceSetupVisualInfo.LargestDefined() + 1;
  }

  int GetSetupVisualInfoSize() const
  {
      return deviceSetupVisualInfo.LargestDefined() + 1;
  }

  DeviceSetupGUICommon::DeviceSetupShared::VisualInfoShared* GetSetupVisualInfo(int row)
  {
    if (row < 0 || row >= GetSetupVisualInfoSize())
        return nullptr;
    return deviceSetupVisualInfo[row].dref();
  }

  void InitializeDeviceExitVisualInfo();

  int GetExitVisualInfoSize()
  {
      return deviceExitVisualInfo.LargestDefined() + 1;
  }

  int GetExitVisualInfoSize() const
  {
      return deviceExitVisualInfo.LargestDefined() + 1;
  }

  DeviceSetupGUICommon::DeviceSetupShared::VisualInfoShared* GetExitVisualInfo(int row)
  {
    if (row < 0 || row >= GetExitVisualInfoSize())
        return nullptr;
    return deviceExitVisualInfo[row].dref();
  }

  bool IsDeviceSetupExpanded(int row, int col);
  void OpenDeviceSetup(int row, int col);
  void CloseDeviceSetup(int row, int col);


  // 1 row for header and 1 row for extra empty row for inserting new rows
  static int DEVICE_SETUP_PADDING_ROWS;
  static int AFTER_SETUP_PADDING_ROW;

protected:
    virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                                    const EVO_Status& status,
                                    EVO_StatusData*   data);

private:
  UTL_UTestPtr parent;
  
  SharedString title;

  // Whether or not to display tagName for arrayof group
  bool showTagName; 

  // 2 dim int array to map from tool col to object group param: columnMapGroupParamIndex[grp][col] = whichParamInGrp
  Int2dArray columnMapGroupParamIndex;   

  // index of the block in the parent UTest
  int blockNumber;

  // indicates if block is open/closed in the tool, open is the default
  // Note: this is not saved in the ascii
  bool isOpen;

  // indicates if block args are to be wrapped in the tool, default is not wrapped
  // Note: this is saved in the ascii
  bool wrapArgs;

  // This defines the layout of the cells in the GUI and provides holders for all the
  // accessor functions for getting/setting the cell labels/data.
  // Note that the cell labels are themselves individual cells in the matrix.
  UTL_ToolCellMatrix cellInfoMatrix;
  bool matrixCreationInProgress;

  // This holds the exec object (method/function mid) and its arguments
  UTL_TMBaseExecPtr execObject;

  // This holds all the pre-defined expressions on the block
  UUTB_BuiltInArgs builtInArgs;

  // Exec objects (method/function mid) and arguments for the results processing rows
  UUT_ResultsProcessingArray resultsProcessing;

  // holds the labels for the Param Groups because for now I did not copy them into
  // the shared memory mid (UTL_BaseMid)
  // I may need to put other attribute info there when I do, e.g. display-if
  // so that may change - but for now this is simpler to get groups working
  ShmStringArray paramGroupLabels;

  // remember the exec object name, getting it from the mid data tends to return
  // an autogenerated name rather than the original name.
  sm_chrptr execObjectName;

  // holds the display-if information for each parameter
  // as with the paramGroupLabels array, this could go in the params in UTL_BaseMid
  // but if I did that then the expr could have multiple parents (one for every test
  // that contains a block that uses that mid), and that would make the notification
  // messy.  With this approach each block using the mid has its own expr, but the
  // notification (when the expr changes) is more straight forward.
  UUT_ParamDisplayIfArray paramDisplayIf;

  // Holds the BreakpointSet for this block.
  UTL_BreakpointSetPtr BlockBPSet;

  // keeps track of whether or not an array-of arg has been made local
  // has an entry for every arg because it is index with the arg index, but only the
  // entries for the array-of args are meaningful
  IntArray arrayOfArgIsLocal;

  // LTE virtual memory data
  mutable BlockExecData * execData;
  bool needsToExecute;

  // parameter index failed during ParamCheck
  int failParamIndex;
  int failParamIndexRow;  // for ArrayOf

  // Characterization resultEnableNames. Array of characterization result enable names.  
  // Indexed the same as resultEnables
  ShmStringArray charResultEnableNames;

  // Characterization resultEnables. Array of characterization result enables.
  IntArray charResultEnables;

  UNO_DeviceSetupPtr deviceSetup;
  bool          isDeviceSetupLocal;
  UNO_DeviceSetupPtr exitSetup;
  bool          isExitLocal;

  bool IsSectionDeviceSetup(UUT_Block::Section section);

//   int FindFlattenedDeviceSetupRowIndex(UUT_Block::Section section, int breakpointSectionIndex);

  bool          doSetupBpProgagation;
  void UpdateSetupBpPropagation(bool doProp)
  {
        doSetupBpProgagation = doProp;
  }
  bool GetSetupBpPropagation()
  {
        return doSetupBpProgagation;
  }
  void CacheSetupBreakPoints();
  void GetSetupEnabledBreakPoints(std::set<std::string> & cachedBPs);

  bool          doExitBpProgagation;
  void UpdateExitSetupBpPropagation(bool doProp)
  {
        doExitBpProgagation = doProp;
  }
  bool GetExitSetupBpPropagation()
  {
        return doExitBpProgagation;
  }
  void CacheExitSetupBreakPoints();
  void GetExitEnabledBreakPoints(std::set<std::string> & cachedBPs);


  IntArray deviceSetupGroupIds;

  static int InvalidBlockNumber;

  stgcore::Privacy UserPrivacy;
  stgcore::Privacy DerivedPrivacy;

  int nextResultsProcessingTagIndex;
  int nextExecuteRowTagIndex;

  // Sets Value jam and result type when the exec object is a function
  // The newExecObj arg indicates should be true if this being called because a new
  // exec object was dropped in. 
  void SetValueType(bool newExecObj);

  // updates the mid object in all the flownodes for our parent test to the
  // mid of the currect exec object
  void SyncFlowNodeToMid();

  // There is no point filling out the cell matrix if this test is never opened in
  // the tool -- so this is called when the block is told by its parent test that
  // it is being loaded into test tool
  void CreateCellMatrix(int startingRow);

  void ReCreateCellMatrix(bool includingStaticRows = false);

  // maximum number of data rows in group, i.e. does not include the label row
  int GetMaxDataRowsInGroup(int whichGroup, bool takeDisplayIfIntoAccount) const;

  // find the cell above this one that has its label
  int FindCellLabelRow(int row, int col) const;

  // return index of the argument whose data resides at the given row,col
  // returns -1 if cell is not a data cell or if row,col are not in the cell matrix
  // note - callers that have already located the cellLabelRow should pass it in
  int GetArgIndex(int row, int col, int cellLabelRow = -1) const;

  // Inserts the 2 default rows of built-in args
  void InsertStaticCellRows();

  // Inserts rows into the cell matrix for the current exec object
  // Assumes rows for previous exec object have already been removed
  void InsertExecObjParamRows();

  void InsertRowsAfterHeaderStaticRows();

  void InsertAfterSetupBreakpointCells(int nextGroupIndex);
  void InsertAfterTestBreakpointCells(int nextGroupIndex);

  void InsertDeviceSetupCells(bool isSetup, int nextGroupIndex);
  void InsertDeviceSetup(bool isSetup, int dutGroupIndex);
  void InsertDeviceSetupParamHeaderRow(bool isSetup, int dutGroupIndex);
  void InsertDeviceSetupDataRows(bool isSetup, int dutGroupIndex);

  void AddToSetupVisualInfo(UNO_DeviceSetup* dSetup, int objRow, int layer, std::string const& fullTag);
  void AddToExitVisualInfo(UNO_DeviceSetup* dSetup, int objRow, int layer, std::string const& fullTag);
  void BuildDeviceSetupVisualInfo(UNO_DeviceSetup* dSetup, const string & parentTag, bool isExpanded, int embeddedLayers, bool isSetup);
  void AddBreakpointsToVisualInfo(bool isSetup, bool ancestorPropagation = false);

  VisualInfoArray deviceSetupVisualInfo; // index is visual row #, only includes VISUALIZED data
  VisualInfoArray deviceExitVisualInfo; // index is visual row #, only includes VISUALIZED data

  CollapseInfoArray deviceSetupCollapseHandler;
  void FindAndCollapseDeletedDeviceSetupSubObject(std::string const& fullRowTag);
  bool FindIsDeviceSetupExpanded(std::string const& fullTag);
  void RemoveDeviceSetupExpanded(std::string const& fullTag);
  bool FindAndExpandEnabledDeviceSetupBreakpoint(ActiveBreakPointHelper* breakpointHelper);

  int GetDeviceSetupCollapseSize()
  {
      return deviceSetupCollapseHandler.LargestDefined() + 1;
  }

  CollapseInfoArray deviceExitCollapseHandler;
  bool FindIsDeviceExitExpanded(std::string const& fullTag);
  void RemoveDeviceExitExpanded(std::string const& fullTag);

  int GetDeviceExitCollapseSize()
  {
      return deviceExitCollapseHandler.LargestDefined() + 1;
  }

  // DeviceSetup helper functions
  bool IsDeviceSetupArgCell(UTL_ToolCellInfo const* cellInfo) const;
  void InstantiateDeviceSetups();
  // ResultsProcessing helper functions
  bool IsResultsProcessingArgCell(UTL_ToolCellInfo const* cellInfo) const;
  bool IsNamedSureTestBreakpoint(UTL_ToolCellInfo const* cellInfo) const;

  void InsertResultsProcessing(int rpGroupIndex);
  void InsertResultsProcessingCells(int rpIndex, int rpGroupIndex);
  void InsertResultsProcessingHeaderRow(int rpIndex, int rpGroupIndex, bool isLastEmptyRow = false);
  void InsertResultsProcessingExecRow(int rpIndex, int rpGroupIndex);
  void InsertResultsProcessingParamsRow(int rpIndex, int rpGroupIndex);
  void InsertResultsProcessingEmptyRows(int rpGroupIndex);
  void SkootchResultsProcessing(int skootchIndex, UUT_ResultsProcessing* resultProcessing = nullptr);

  // Need to Execute with Breakpoints in context.  There's a if statement that sets context and Execute
  // needs to happen inside that if to remain in context.
  void ExecuteInContext(ev_SiteInfo &sites);
  void ExecuteInContext(ev_BlockExecInfo&, const ev_SiteInfo&);
  void ExecuteResultsProcessing(bool forDebug);

  bool DebugExecuteBlock(bool isShmoo = false);

  // Reset the result and value before every test
  void ResetValue();
  void ResetResult();

  // Creates a unique block name -- if the given name is already unique just returns
  // it. Otherwise appends 1,2,3,etc to it in turn until a unique name is found.
  // If no name is given, uses "Block" and always appends a number.
  EV_String CreateUniqueBlockName(const char *fromName = NULL);

  int GetCurrentSection(UTL_ToolCellInfo const* cellInfo);
  int GetCurrentSectionIndex(UTL_ToolCellInfo const* cellInfo, Section section);

  // Does cleanup when deleted from PHASE_EXEC_LIB
  void Cleanup();

  // this is so Load has access to the exec object
  friend class UNA_UTestBlock;

  // this is one of the callbacks for the cell matrix -- it needs access to the
  // execObject
  friend bool SetBlockExecObjArrayOfExpr(const UTC_CallbackArgs &);
  friend class UTL_UTest;

 };


struct ActiveBreakPointHelper
{
    ActiveBreakPointHelper()
    {
        // GetBreakpointContext handles the default value setters
        isStopped = UUT_Block::GetBreakpointContext(testGroupName, blockNumber, section, index);
    }

    bool               isStopped;
    std::string        testGroupName;
    int                blockNumber;
    UUT_Block::Section section;
    int                index;
    std::pair<int, int> stoppedCellLocation; // Used for test editor side
};


///////////////////////////////////////////////////////////////////////////////
//
//      class UTL_UTest
//
//
struct TestExecData;
class UTL_UTest : public EVO_Test
{

  friend class UUT_Block;
  
public:
  UTL_UTest(const EVO_SharedFlowNode *parent = 0);
  UTL_UTest(const char* name);
  UTL_UTest(const UTL_UTest& test, const EVO_SharedFlowNode *parent = 0);

  ///////////////////////////////////////////////////////////////////////
  //
  // GUI Support API
  //

  // called whenever this test is being opened in the tool
  void IsBeingLoadedByTestTool();

  // Used by the GUI to open/close the block
  void Open(int blockNum);
  void Close(int blockNum);
  bool IsOpen(int blockNum) const;
  void TurnWrappingOn(int blockNum);
  void TurnWrappingOff(int blockNum);
  bool WrappingIsOn(int blockNum) const;

  // Used by LTXIde tool when user want to disable/enable tag name display
  void SetShowTagName(bool showName);
  bool GetShowTagName() const { return showTagName; }
  
  // Accessors for the GUI to use to get the labels and get/set the values of the
  // individual cells in the blocks
  int GetNumCellRows(int blockNum) const;
  int GetNumCellCols(int blockNum, int rowNum) const;
  int GetMaxNumCellCols(int blockNum) const;

  UTL_ToolCellData GetCellData(int blockNum, int row, int col);
  bool SetCellValue(int blockNum, int row, int col, const char *newValue,
                    EVO_FlowNode *flowNodeContext = NULL);
  int GetParamGroupIndex(int blockNum, int row, int col) const;
  int GetNumRowsInColForGroup(int blockNum, int row, int col) const;

  bool InsertArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
  bool AppendArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
  bool DeleteArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
  void SureTestExpandEnabledBreakpoints();
  bool AddDeviceSetupRow(int blockNum, int row, int col, bool appendRow, bool recreateCellMatrix = false);
  bool DeleteDeviceSetupRow(int blockNum, int row, int col);

  bool AddResultsProcessingRow(int blockNum, int row, int col, bool appendRow, const char* inputValue, bool forInheritancePropagation = false);
  bool DeleteResultsProcessingRow(int blockNum, int row, int col, bool forInheritancePropagation = false);

  bool CellExecuteSetup(int blockNum, int row, int col);
  bool CellExecuteRow(int blockNum, int row, int col);
  bool CellDebugExecuteRow(int blockNum, int row, int col, bool debugAndExecute);
  UTL::StringS CellDisplayValue(int blockNum, int row, int col);

  // These return true if the input/output parameters are in context for the use of
  // this test in the given flownode.
  bool InputParamsAreInContext(EVO_FlowNode *fn) const;
  bool OutputParamsAreInContext(EVO_FlowNode *fn) const;
 

  ///////////////////////////////////////////////////////////////////////
  //
  // General block accessors
  //

  int GetNumBlocks(bool includeDummyBlock = true) const; 

  // Returns true if the given index is within the range of defined blocks.
  bool ValidBlockIndex(int index) const
  { return (index >= 0 && index < GetNumBlocks()); }
  
  // Lookup id helpers
  bool ValidLookupId(int parentLookupId) const;
  int GetLookupIdForBlockIndex(int blockIndex) const;
  int GetBlockIndexFromLookupId(int parentLookupId) const;

  // Returns the block at the given index or with the given title.
  // If no block exists at index, returns NULL.
  UUT_Block* GetBlock(int index) const;
  UUT_Block* GetBlock(const char *title) const;
  
  // Insert the given block at the given index, moves all existing blocks down 1 slot.
  // If given block is NULL, a new block is created. Returns the block.
  UUT_Block* InsertBlock(int index, UUT_Block *block = NULL, 
                         bool forInheritancePropagation = false);

  // Append given block at the end of the list. 
  // If given block is NULL, a new block is created. Returns the block.
  UUT_Block* AppendBlock(UUT_Block *block = NULL);

  // Delete the given block and squeeze its entry out of the block array.
  void DeleteBlock(int index, bool forInheritancePropagation = false);

  // returns true if given block is enabled for the given site.
  bool IsBlockEnabled (int index, ev_SiteNumber site = Expr::GetDisplaySite()) const;

  // replace exec object with new one in all blocks referring to the old one
  void ReplaceExecObject(UTL_BaseMid &oldExec, UTL_BaseMid &newExec);

  // Tool support for initialization, param check execution
  // See explanation below about how getting/setting the block index is part of that
  int GetExecBlockIndex() const { return execBlockIndex; }
  void SetExecBlockIndex(int index) { execBlockIndex = index; }
  bool DoInitialize (EVO_FlowNode *fn, UUT_Block *block = NULL);
  bool DoParamCheck (EVO_FlowNode *fn, UUT_Block *block = NULL);
  bool DoExecute (EVO_FlowNode *fn, UUT_Block *block = NULL);
  bool CallReExecuteBlock(int blockNumber);

  // error handler support
  //
  // call the error handler function for the Execute object of the given block
  // If a flownode is given, then that is the flownode used to retrieve the UTL
  // method pointer. If none is given then it is retrieved from the runtime context.
  void CallExecObjErrorHandler(int blockNum, EVO_FlowNode *flowNode = NULL);

  // Helper function to notify registered tools that something has changed. 
  enum UI_EVENTS { STRUCTURE_CHANGED,
                   VALUE_CHANGED };

  void DoInterToolNotify(UI_EVENTS);

  // test breakpoint interface functions
  // The breakpoint funcitons and memeber sit in EVO_Test.
  // These are specific UTest functions for breakpoints.
  bool LoadBreakpointsFromMethod ();  // Load time add breakpoints from method.

  // test accessors for block breakpoint functions
  UTL_BreakpointList GetBlockBreakpointList(const int block_index);  
  bool SetBlockBreakpointList (const int block_index, const UTL_BreakpointList &blist);  
  bool AddNewBlockBreakpoint (const int block_index, const char* bname);
  const char* GetBlockBreakpointState (const int block_index); // returns some, none, all

  // translate ascii of each block
  bool TranslateAscii(std::ostringstream &strm, const char *str = 0);
  static void TranslateAscii(UTL_UTest *test);
  static void TranslateTestGroupAscii();

  bool BlocksAreLocal() const { return blocksAreLocal; }
  void MakeAllInheritedBlocksLocal();

  // for ObjectProcessor
  void DeleteAllBlocks();
  void InitPorts();

  // LTE Sampling and Skipping support
  // Test number cache

  #ifdef PHASE_EXEC_LIB
  void RegisterTestNumber(
    int block_index,
    int test_number,
    utl_LimitStruct * ls);

  // Clear all test number cache data
  void ClearTestNumbers() const;
  // Clear test number cache for block
  void ClearTestNumbers(int block_index) const;

  boost::container::flat_set<int> const & GetTestNumbers() const;
  std::set<UNO_DeviceSetup*> GetDeviceSetups() const;

  #endif
  const IntArray & GetShmTestNumbers() const { return testNumbers; }
  void             ClearShmTestNumbers()     { testNumbers.Memory_Destroy(); }

  // Returns true if we need to execute this test group
  // This can happen if:
  // 1. A block isn't in the cache
  // 2. A limit struct on a block returns true for the active test
  bool CheckIfGoingToRun() const;

  // Characterization accessors

  // Register a characterization result 
  // and specify an initial enable flag state. If such a 
  // result has already been registered, only the enable state
  // will be updated.
  void RegisterCharacterizationResultEnable(const char* resultName, bool enable);

  // Delete a characterization result.
  // An error will be reported if the result name is not valid.
  void DeleteCharacterizationResultEnable(const char* resultName);

  // return true if the name exists.
  bool CharacterizationResultEnableNameExist(const char* resultName);

  // Return the value of the enable flag for the specified 
  // characterization result. 
  // If the result has not been registered, register it and set the 
  // flag to false.
  bool GetCharacterizationResultEnable(const char* resultName);

  // Return a vector of strings of the characterization result enable names
  // for all blocks in the UTest.
  std::vector<std::string> GetCharacterizationResultEnableNames();
  
  // Get the privacy flag for the TestBlock in which this expression is found
  stgcore::Privacy GetPrivacyForExpression(const Expr* ee);

  bool HasPrivateUserPrivacyBlock() const;

  void DisableAllSureTestBreakpoints();

  // Accessor to invoke the method's debug callback.
  boolean DebugMethod(int blockIndex);

  // Accessor to invoke the method's ExecuteRow callback.
  boolean ExecuteRow(int blockIndex, int rowIndex);
  boolean DebugAndExecuteRow(int blockIndex, int rowIndex, bool debugAndExecute);
  // Accessor to invoke the method's ExecuteRow callback.
  boolean ExecuteResultsProcessingRow(int blockIndex, int rowIndex);
  // Accessor to invoke the method's DisplayValue callback.
  UTL::StringS DisplayValue(int blockIndex, int rowIndex, const std::string parameterName);

  boolean DumpMethodsYAML(std::vector<std::string> const testMethods, std::string const yamlFileLocation);

  // utlrt side of DebugMethod.
  void CustomAction__vtl(ev_ObjectDataTransport &objectDataTransport);

protected:
  ~UTL_UTest();
  
  virtual void SetExprChange__vtl (const EVO_Status&, const Expr*);

  virtual const ev_type* GetSetupObjectTypes__vtl(evt_object_type) const;
  virtual bool IsValidSetupObjectType__vtl(evt_object_type, ev_type) const;

  virtual boolean Execute__vtl();
  virtual void ExecParamCheck__vtl();
  virtual void Plot__vtl(evm_MethodPtrRecArray &) { Execute__vtl(); }
  virtual void Margin__vtl()                      { Execute__vtl(); }

  virtual boolean ParseAndLoad__vtl();
  virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                                    const EVO_Status& status,
                                    EVO_StatusData*   data);
  virtual void    DebugDump__vtl(FILE*        file   = stderr,
                                 unsigned int indent = 0,
                                 const char*  select = NULL) const;

  virtual EVO_Test* Clone__vtl(const EVO_SharedFlowNode *parent);

  virtual bool UsesGlobalResult__vtl() const { return true; }

  virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

  // Return the block title name for breakTool
  virtual const char* GetTitle__vtl(int index) const;

  virtual const char *GetDisplayName__vtl() const; // return shared flow node name it resides

  // Adds the result expr and the default ports to the test object
  virtual void Init__vtl();

  // for TestGroup inheritance
  virtual void Inherit__vtl(EVO_Test *test, bool makeCellMatrix = true);
  virtual void Disinherit__vtl();
  void DisinheritHelper(); // for destructor to call
  
  // For Concurrent Test
  virtual int NumBlocks__vtl() const { return GetNumBlocks(false); }
  virtual int NumPhases__vtl(int whichBlock) const;
  virtual bool IsBlockEnabled__vtl(int);
  virtual void ExecuteBlock__vtl(ev_BlockExecInfo&, const ev_SiteInfo&, ev_multi_int32 &);
  virtual void InitResults__vtl();
  virtual Expr *GetBlockResult__vtl(int) const;
  virtual const char* GetBlockResultStr__vtl
                                 (int, ev_ExprDisplayMode dm = Expr::GetDisplayMode());

  TestExecData & GetExecData() const;
  
// SPR146739: Virtual side of the API for calling execute on a TestGroup in FlowTool
  virtual bool DoExecute__vtl (EVO_FlowNode *fn) { return DoExecute(fn); }

  bool GetSuppressedRecreationCellMatrix()
  {
      return suppressRecreation;
  }

private:
  UUT_BlockArray blocks;

  // This index is set/restored by the EVO_TestContext object. which is created in
  // Ghost when executing its EXEC_PARAM_CHECK and EXEC_OBJECT commands. The block
  // index comes through in the message data sent to ghost and is used to initialize, 
  // param check or execute a single block which can be done from the tool.
  int execBlockIndex;

  bool showTagName;

  bool blocksAreLocal;

  mutable TestExecData * execData;
  mutable bool testNumberCacheIsDirty;
  mutable bool needsToExecuteBlocks;

  mutable IntArray testNumbers;

  // LTE - set block as closed
  void SetBlockRegistrationClosed(UUT_Block*);

  // This needs to be called whenever blocks are inserted or deleted so that the
  // index stored in the block is correct.
  void RenumberBlocks(int startingIndex);

  // Need to Execute with Breakpoints in context.  There's a if statement that sets context and Execute
  // needs to happen inside that if to remain in context.
  boolean ExecuteInContext();
  void ExecuteBlockInContext(ev_BlockExecInfo&, const ev_SiteInfo&, ev_multi_int32 &);

  boolean ExecuteBlock(int blockIndex);

  //Get the Block Title for GetTitle__vtl.
  const char* GetBlockTitle(int index) const;

  // Iterates all the params of all the blocks in the test looking for params 
  // with the "needs-minor-id-init" attribute set that have a value, and finds an
  // available id value;
  int FindAvailableMinorId();

  // resultName is in the form of <block_name.result_name>
  // Separate the block name from the result name.
  bool parseBlockResultName(const char* resultName, std::string &blockName, std::string &resultEnableName);

  friend class ObjectProcess;
  void ClearBlocks();

  bool GetConfigAsYAML(std::vector<std::string> const& testMethods, std::string const& yamlLocation);

  // Does cleanup when deleted from PHASE_EXEC_LIB
  void Cleanup();
  static std::string DefaultValueDisplayFormat(const std::string& paramName, const UTL::BasicVar& value);

  bool suppressRecreation;
  void SuppressMatrixRecreation(bool supress)
  {
      suppressRecreation = supress;
  }

  friend class TestDefaultValueDisplayFormat;
};

class DebugMethodTransport : public ev_ObjectDataTransport
{
public:
    enum class Action {
        ExecuteBlock,
        InvokeDebugCallback,
        ExecuteRow,
        DebugAndExecuteRow,
        ExecuteResultsProcessingRow,
        DisplayValue,
        DumpMethod
    };

  DebugMethodTransport
    (
        UTL_UTest *uTest
        , Action action
        , int blockIndex
        , int rowIndex
        , std::string const& parameterParam
        , std::vector<std::string> const& testMethodParams = {}
        , std::string const& yamlLocationParam = ""
        , bool debugAndExecute = false
    )
    : ev_ObjectDataTransport(EV_UTEST, static_cast<BaseSymbol*>(uTest))
    , action(action)
    , result(FALSE)
    , blockIndex(blockIndex)
    , rowIndex(rowIndex)
    , debugAndExecute(debugAndExecute)
    , testMethods(BASE_SHARED_SHMINFO)
  {
    if (!parameterParam.empty())
        parameter = parameterParam;
    if (!yamlLocationParam.empty())
        yamlLocation = yamlLocationParam;

    for (long unsigned int ii = 0; ii < testMethodParams.size(); ++ii)
    {
        if (!testMethodParams[ii].empty())
        {
            testMethods.Submit(ii, testMethodParams[ii].c_str());
        }
    }
  } 
  ~DebugMethodTransport()
  {
    parameter.free();
    parameter.SetNull();
    for (int ii = 0; ii < testMethods.GetSize(); ++ii)
    {
        testMethods.Clear(ii);
    }
    yamlLocation.free();
    yamlLocation.SetNull();
    displayValue.free();
    displayValue.SetNull();
  }
  
  boolean result;
  Action action;
  int blockIndex;
  int rowIndex;
  bool debugAndExecute;
  sm_chrptr parameter;
  ShmStringArray testMethods;
  sm_chrptr yamlLocation;
  sm_chrptr displayValue;
};

///////////////////////////////////////////////////////////////////////////////
//
//      class UTL_UTestBlockClipboard
//
//
class UTL_UTestBlockClipboard : public BaseSharedObject {
public:
    UTL_UTestBlockClipboard();
    ~UTL_UTestBlockClipboard();

    static void Copy(const UUT_Block *srcBlock);
    static void Paste(UTL_UTest *testObj, int index);
    static void Clear();
    static bool IsEmpty();
private:
    int numBlocks;
    UTL_UTestPtr testPtr;
    static UTL_UTest *GetUTest();
    void Initialize();
    friend class UTL_UTest;
};

#endif // UTL_UTEST_H
