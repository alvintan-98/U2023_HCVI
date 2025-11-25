#pragma once

//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_TMBaseExec.h
// Created: Sep 21, 2007
// Description:
//   These classes provide the execute interface to Unison test methods, functions
//   and procedures.
//

#include <BaseSharedObject.hxx>
#include <pointer_typedefs.hxx>
#include <expr.hxx>
#include <UTL_MidData.h>
#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif


namespace UTL{ 
class BasicVar;
}

class UTL_TMBaseExec;
class UTL_TMFamilyExec;
class UTL_FuncCallExec;

class UTM_ParameterCache{
public:
    // Helper function for setting up the expressions
    static Expr *MakeArgExpr(const BaseSymbol *parent, 
                         const ExprTypeArray *etypes, 
                         bool isInput,
                         bool isSureTest,
                         const char *defValue,
                         int parentLookupId,
                         const SharedString *argSubName,
                         const SharedString *argName,
                         const SharedString *tagName);

    static Expr *MakeArgExpr(const BaseSymbol *parent, 
                         const ExprTypeArray *etypes, 
                         bool isInput,
                         bool isSureTest,
                         const char *defValue,
                         int parentLookupId,
                         const SharedString *argSubName,
                         const SharedString *argName);

private:
  // All of this data was originally in UTL_TMBaseExec. When I needed to also track
  // the translated sites, I encapsulated this cache data by moving it into its own
  // class. At this time, nothing else needs this cache except for the executor classes
  // below, so I am just making them friends so they can access this directly.
  // If this needs to be used somewhere else in the future and have public access,
  // then we should end the friendship and make UTL_TMBaseExec go through all the
  // accessors too. 
  //
  // It is possible that some day we may want this expr/BasicVar cache to be on a
  // per-FlowNode basis instead of on the test object. Being on the test object means 
  // the data is shared across all the FlowNodes that test is used in, and the expr
  // values can change contextually, and therefore require retranslation for each
  // FlowNode that uses the same test. Also, the expr values in the earlier FlowNodes 
  // become out-of-context if the later FlowNode context changes them. But moving
  // this into the FlowNode will have its own set of problems as the expr do
  // fundamentally live in the test object, i.e. if the expr is "A + B" then it is
  // "A + B" in every FlowNode that uses it. And if it is changed to "X + Y" in one
  // context, it changes everywhere -- it may have different values in different
  // contexts, but the underlying expression is the same.
  //
  friend class UTL_TMBaseExec;
  friend class UTL_TMFamilyExec;
  friend class UTL_FuncCallExec;
  friend class UTL_ResultsProcessingExec;

  UTM_ParameterCache(int numParams);

  ~UTM_ParameterCache();

  void SetupExprParentInfo(const BaseSymbol &exprParent, int exprParentId, 
                           const SharedString *argSubName, const SharedString *argSubSubName = nullptr);

  void SetExprLookupId(int id);

  void InitializeExpressions(UTL_BaseMid &mid);

  // Inheritance support
  void Inherit(UTM_ParameterCache &inheritFrom, UTL_BaseMid &mid, 
               EV_ShmString2DArray &arrayTagNames, int whichArg);
  void Disinherit();
  void MakeLocal();
  void MakeLocal(int which);
  void ReplaceParamExpr(Expr *newExpr, int paramIndex, int arrayIndex);
  void ClearParamExpr(int paramIndex);

  BaseSymbol* GetExprParent() const;
  const SharedString& GetExprSecondName() const;
  const SharedString& GetExprTagName() const;

  bool ParamIsArray(int which) const;
  bool ParamIsExpr(int which) const;

  // arrayIndex is used for array-of parameters
  Expr* GetExprParam(int paramIndex) const;
  ev_ArrayOfExpr* GetArrayParam(int paramIndex) const;

  Expr* GetExprParamFromFlowNode(int paramIndex) const;
  ev_ArrayOfExpr* GetArrayParamFromFlowNode(int paramIndex) const;

  ExprFinderMetaObject* GetFinderMetaData(int which);

  void ClearExprNames(int blockNum);

  // Presize the array-of's ev_ArrayOfExpr
  bool PreSizeArray(int which, int newSize, UTL_BaseMid &mid, 
                    const ShmStringArray &tagNames);

  int GetParamArrayLen(int which, UTL_BaseMid *mid = NULL) const;
  void InsertParamArrayElem(int paramIndex, int arrayIndex,
    UTL_BaseMid &mid, const char *tagName = NULL);
  bool DeleteParamArrayElem(int paramIndex, int arrayIndex);

  void MakeCache(UTL_BaseMid &mid, bool initTypes);
  void DeleteCache();

  bool LoadCache(UTL_BaseMid &mid, bool forceTranslation, bool clearOutputs = true);
  bool UnloadCache(UTL_BaseMid &mid);

  UTL::BasicVar *GetCache();
  const UTL::BasicVar *GetCache() const;

  UTL::BasicVar& GetCachedValue(int which);
  void SetCachedValue(int which, const UTL::BasicVar&);

  void DebugDump(FILE* file, int indent) const;


  BaseSymbolPtr exprParentPtr;
  int exprParentLookupId;
  SharedString exprSecondName;
  SharedString exprTagName;

  // EV_ExprParamCache (defined in expr.hxx) manages the fact that a parameter can be
  // an expression or an ev_ArrayOfExpr. 
  // Note that the ev_ArrayOfExpr expects to be told the
  // ExprType of the expressions it contains, but it does not seem to use it to
  // restrict the expressions placed in it. So in the future if the ArrayOf SVs are
  // not required to be homogeneous, we should still be ok with that container.
  int numParams;
  EV_ExprParamCache params;

  // For EXPR_STRING, the user can specify which finders to bring up on that expr
  // with the use-finders parameter attribute. If the user doesn't specify this
  // on his EXPR_STRING parameters, then a default set is added when the expr is 
  // created in the parameter cache.
  ExprFinderMetaObjectArray exprFinders;


  // NOTE 1: these pointers are only valid in the utlrt process
  // NOTE 2: return value is in index 0, args begin at 1
  // NOTE 3: I cannot put a BasicVar, a TransCounter64, and an ev_SiteInfo in a
  // struct/class and then have an array of those because in the case of 
  // function calls, I need to pass the args in as an array of BasicVars.
  UTL::BasicVar * bvCache;
  TransCounter64 * bvCacheTransCounter;
  ev_SiteInfo * translatedSites;
  bool transCacheNeedsRebuild;
  int transCacheSizeOfSecondDim;

  // I need to save/restore the SYSTEM_DEFAULTED_VALUE expr status for output
  // parameters when they are jammed because jam resets this and then they get
  // erroneously saved in the ascii.  For simple values this is just a local
  // variable, but for array-ofs I don't want to dynamically alloc/deealloc this for
  // every execution.  So here's a member variable for it.
  IntArray arrOfSysDefStatus;

};


struct ev_BlockExecInfo;
class UTL_TMBaseExec : public BaseSharedObject {
public:

  // Must use this instead of delete so the vtbl gets set up
  void Destruct();
  
  const char* GetName() const;
  UTL_BaseMid* GetMid() const;
  void SetExprLookupId(int id);

  int GetNumParams() const;
  const char* GetParamName(int which) const;
  const ExprType& GetParamType(int which) const;
  const ExprTypeArray* GetParamTypes(int which) const;
  ExprFinderMetaObject* GetParamFinderMetaData(int which);

  UTL_MidData::ParamDirection GetParamDirection(int which) const;
  int GetParamIndex(const char *pName) const;

  bool ParamIsArray(int which) const;
  bool ParamIsExpr(int which) const;

  void ClearExprNames(int blockNum);

  // arrayIndex is used for array-of parameters 
  Expr* GetParam(int paramIndex, int arrayIndex = -1) const;
  ev_ArrayOfExpr* GetArrayParam(int paramIndex) const;
  bool ChangeParamExpr(const char* newExprStr, int paramIndex, int arrayIndex = -1);

  // copy the expressions for all params of the same name and type from the
  // given exec object to this one
  void CopyParams(UTL_TMBaseExec &other, bool forMidReplacement, bool inherit,
                  UTL_TMBaseExec *inheritedFrom = NULL);

  // inherit all the expressions from given TMExec object if whichArg is -1
  // otherwise just inherit the given arg -- the latter is used to re-inherit
  // array-of args when the last row is deleted from one that was make local
  void Inherit(UTL_TMBaseExec &inheritFrom, int whichArg = -1);
  void Disinherit();
  void MakeLocal();
  void MakeLocal(int which);

  // Returns -1 if paramIndex is not an array
  int GetParamArrayLen(int paramIndex) const;

  // Returns maximum array length in the group or 1 if there are no arrays in group
  // If passed in a display-if array, then parameters in the group that are
  // display-if'd off are not taken into account for determining the max rows.
  int GetMaxDataRowsInGroup(int whichGroup, 
                            const UUT_ParamDisplayIfArray *displayIfArray = NULL) const;

  // given the name or index of an argument that is an array-of, finds the
  // beginning/ending index for the corresponding array-of group -- note that 
  // these beg/end indices are relative to the group
  //
  // if the arg with that name/index is not an array-of returns false
  bool FindArrayOfGroupBoundaries(const char *paramName, int &groupIndex, 
                                  int &indexInGroup, int &begIndex, int &endIndex) const;
  bool FindArrayOfGroupBoundaries(int paramIndex, int &groupIndex, 
                                  int &indexInGroup, int &begIndex, int &endIndex) const;

  // dnguyen_UTL_126734
  // Set/Get name tag for the array-of argument given paramIndex and arrayOfIndex
  bool SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex, const char *name);
  const char *GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const;
  bool InsertArrayOfGroupTagName(int paramIndex, int arrayOfIndex);
  bool DeleteArrayOfGroupTagName(int paramIndex, int arrayOfIndex);
  bool BuildArrayOfGroupBoundaryIndex();      

  // The following API is used by ToolCellMatrix to determine how many tagname column it needs
  int GetNumArrayOfGroupForParamGroup(int groupIndex);

  // Presize the array-of
  bool PreSizeArray(int which, int newSize);

  // Append a new element at the end of the array, or insert a new one at given index.
  void AppendParamArrayElem(int paramIndex);
  void InsertParamArrayElem(int paramIndex, int arrayIndex); 

  bool DeleteParamArrayElem(int paramIndex, int arrayIndex); 

  const ExprType& GetReturnType() const;

  // Jams the given expression with the return value/result
  void JamReturnValue(Expr *valueExpr) const;
  void JamReturnValue(Expr *valueExpr, const ev_SiteInfo &sites) const;
  void JamResult(Expr *valueExpr, const ev_SiteInfo &sites) const;
  
  // Execution support
  bool NeedsInitialized(int blockNum) const;
  bool NeedsParamCheck(int blockNum) const;
  bool ExecInitialize(int blockNum, bool force = false);
  bool ExecParamCheck(int blockNum, bool force = false,
                      bool isBeingCalledFromTool = false);
  bool ExecPrepareOnLoad(int blockNum);
  bool ExecPrepareOnDemand(int blockNum);
  void Execute(int blockNum = 0);
  void ExecutePhase(ev_BlockExecInfo &execInfo);

  int GetNumPhases() const;

  // translation support
  UTL::StringS TranslateArgs(const std::string &str);
  
  // error handler support
  //
  // Call the error handler function for this execute object.
  // If a flownode is given, then that is the flownode used to retrieve the UTL
  // method pointer. If none is given then it is retrieved from the runtime context.
  void CallErrorHandler(int blockNum, EVO_FlowNode *flowNode = NULL);

  // These functions allow me to shield the subclasses from the knowledge that the
  // return value is in paramCache[0] and to change that later if needed
  // I would really prefer that they be protected, but I need to call them from 
  // a static file level function
  void SetReturnValue(const UTL::BasicVar&, bool isPlainBasicVar = false);
  void ClearReturnValue();
  const UTL::BasicVar& GetReturnValue() const;
  
  void DebugDump(FILE* file, int indent) const;
  void DebugDumpExpr(FILE* file, Expr *expr) const;
  void DebugDumpArrayOf(FILE* file, int indent, 
                        ev_ArrayOfExpr *exprArray, int index) const;

  // Set/Get ForceTranslation
  static void SetForceTranslation(bool);
  static bool GetForceTranslation(); 

protected:
  // Force translation of expression to BasicVar all the time
  static bool ForceTranslation;
  static bool FirstInstance;
  static void InitForceTranslation();

  enum SubClassType { TM_FAMILY_EXEC = 0,
                      FUNCTION_EXEC,
                      RESULTS_PROCESSING_EXEC,
                    };

  BaseSymbolPtr parentPtr;

  SubClassType type;

  UTL_BaseMidPtr midPtr;

  UTM_ParameterCache paramCache;

  // dnguyen_UTL_126734
  // EV_ShmString2DArray is a 2 dim array to store tag name for each argument in the array-of group
  EV_ShmString2DArray  arrayOfGroupTagName;
  // Index of arrayofGroup group number for each paramIndex
  IntArray arrayOfGroupNumIndex;
  // Number of arrayof groups in a param group --> used to determine how many tag name cells to create
  IntArray numArrayOfGroupPerParamGroup;
  
  // true if the mid is a function and its return type is "BasicVar"
  bool retTypeIsPlainBasicVar;

  virtual ~UTL_TMBaseExec();
  UTL_TMBaseExec(BaseSymbol &parent, UTL_BaseMid &mid, int exprParentId,
                 const SharedString *argSubName, SubClassType tp,
                 const SharedString *argSubSubName = nullptr);

  UTL_TMBaseExec(UTL_BaseMid &mid, SubClassType tp); // this is for expr user functions

  // Helper functions for CopyParams
  boolean CopyParam(UTL_TMBaseExec &other, int paramIndex, int otherParamIndex,
                    bool forMidReplacement, bool inherit);
  void CopyArrayOfTags(UTL_TMBaseExec &other, int paramIndex, int otherParamIndex);
  boolean CopyArrayOfParam(UTL_TMBaseExec &other, int paramIndex, int otherParamIndex,
                           bool forMidReplacement, bool inherit);

  BaseSymbol* GetExecParent() const;
  BaseSymbol* GetExprParent() const;

  // GetParamArray returns the start of the actual parameters in the paramCache
  // if this is EXEC_LIB, otherwise returns NULL
  UTL::BasicVar *GetParamArray();

  // Execute support
  bool LoadParamCache(bool clearOutputs = true);
public:
  bool UnloadParamCache();
protected:
  bool HasRTVParameters(int blockNum) const;

  // virtual function support
  void SetVPtr() const;
  virtual const ExprType& GetReturnType__vtl() const;
  virtual bool NeedsInitialized__vtl(int blockNumber) const = 0;
  virtual bool NeedsParamCheck__vtl(int blockNumber) const = 0;
  virtual bool ExecInitialize__vtl(int blockNum, bool force) = 0;
  virtual bool ExecParamCheck__vtl(int blockNum, bool force, 
                                   bool isBeingCalledFromTool) = 0;
  virtual bool ExecPrepareOnLoad__vtl(int blockNum) = 0;
  virtual bool ExecPrepareOnDemand__vtl(int blockNum) = 0;
  virtual void Execute__vtl(int blockNum) = 0;
  virtual int GetNumPhases__vtl() const;
  virtual void ExecutePhase__vtl(ev_BlockExecInfo &execInfo);
  virtual void JamReturnValue__vtl(Expr *valueExpr, const ev_SiteInfo &sites) const;
  virtual void JamResult__vtl(Expr *resultExpr, const ev_SiteInfo &sites) const;
  virtual void CallErrorHandler__vtl(int blockNum, EVO_FlowNode *flowNode);
  virtual void DebugDump__vtl(FILE* file, int indent) const;
  virtual UTL::StringS TranslateArgs__vtl(const std::string &str);
};

namespace UTL { class SureTestFamily; }
class UTL_TMFamilyExec : public UTL_TMBaseExec {
public:
  UTL_TMFamilyExec(BaseSymbol &parent, UTL_TMFamily &family, int exprParentId,
                   const SharedString *argSubName);

  // add this API because there are times when we need to be told to reload
  // these externals to our own usage, e.g. from margin & plot
  // see comment at UTL_UTest.h
  void LoadParamsIntoExecObj(int blockNum);

  // return parameter index if param is defined, return -1 if not
  int FindParamIndex(int blockNum, const UTL::BasicVar &param) const;
  int FindParamIndex(int blockNum, const UTL::Object &param) const;

  UTL::EnumM<UTL::TM_RESULT> GetRowResult(int blockNum, int row); // SureTest only
  void UnloadParams(int blockNum); // SureTest only
  UTL::StringS ExecuteDisplayValue(int blockNum, int row, UTL::StringS const& parameter); // SureTest only

  void ExecuteBlock(int blockNum, UTL::BoolS IsShmoo); // SureTest only
  void ExecuteRow(int blockNum, UTL::IntS RowIndex, UTL::BoolS IsShmoo); // SureTest only
  void ExecuteDebug(int blockNum, int row, bool executeRow); // SureTest only

protected:
  virtual ~UTL_TMFamilyExec();

  // helper functions
  UTL::TMFamily *GetActiveFamily(int blockNum) const;
  UTL::SureTestFamily* GetActiveSureTest(int blockNum) const; // SureTest only
  evm_MethodPtrRec* GetMethodPtrRec(int blockNum) const;
  void LoadParamsIntoFamily(UTL::TMFamily *tmFamily, bool clearOutputs = true);
  void UnloadParamsFromFamily(UTL::TMFamily *tmFamily);

  virtual const ExprType& GetReturnType__vtl() const;
  virtual bool NeedsInitialized__vtl(int blockNum) const;
  virtual bool NeedsParamCheck__vtl(int blockNum) const;
  virtual bool ExecInitialize__vtl(int blockNum, bool force);
  virtual bool ExecParamCheck__vtl(int blockNum, bool force, bool isBeingCalledFromTool);
  virtual bool ExecPrepareOnLoad__vtl(int blockNum);
  virtual bool ExecPrepareOnDemand__vtl(int blockNum);
  virtual void Execute__vtl(int blockNum);
  virtual int GetNumPhases__vtl() const;
  virtual void ExecutePhase__vtl(ev_BlockExecInfo &execInfo);
  virtual void JamReturnValue__vtl(Expr *valueExpr, const ev_SiteInfo &sites) const;
  virtual void JamResult__vtl(Expr *resultExpr, const ev_SiteInfo &sites) const;
  virtual void CallErrorHandler__vtl(int blockNum, EVO_FlowNode *flowNode);
  virtual UTL::StringS TranslateArgs__vtl(const std::string &str);

private:
  int numPhases;

  // these are both EnumM<UTL::TM_RESULT> and are only valid in utlrt
  UTL::BasicVar *actionResult;  
  static UTL::BasicVar *NoTestResult;
};


class UTL_FuncCallExec : public UTL_TMBaseExec {
public:
  UTL_FuncCallExec(BaseSymbol &parent, UTL_FuncDescriptor &func, int exprParentId,
                   const SharedString *argSubName);
  UTL_FuncCallExec(UTL_FuncDescriptor &func); // for user func in expr

  // if this is called anywhere except from EXEC_LIB, TR_NO_FLOAT is stuffed in the
  // returned ExprValueType
  ExprValueType ExecuteUserFunction(expression_stack *exprStack, const Expr&);

protected:
  virtual ~UTL_FuncCallExec();

  UTL_FuncDescriptor* GetFuncDescriptor();
  const UTL_FuncDescriptor* GetFuncDescriptor() const;

  virtual const ExprType& GetReturnType__vtl() const;

  virtual bool NeedsInitialized__vtl(int blockNum) const;
  virtual bool NeedsParamCheck__vtl(int blockNum) const;
  virtual bool ExecInitialize__vtl(int blockNum, bool force);
  virtual bool ExecParamCheck__vtl(int blockNum, bool force, bool isBeingCalledFromTool);
  virtual bool ExecPrepareOnLoad__vtl(int blockNum);
  virtual bool ExecPrepareOnDemand__vtl(int blockNum);
  virtual void Execute__vtl(int blockNum);
};


class UTL_ResultsProcessingExec : public UTL_TMBaseExec {
  public:
    UTL_ResultsProcessingExec(BaseSymbol &parent, UTL_FuncDescriptor &func, int exprParentId,
                              const SharedString *blockName, const SharedString *tagName);
    const UTL_FuncDescriptor* GetFuncDescriptor() const;
    UTL_FuncDescriptor* GetFuncDescriptor();

    boolean Execute();

  protected:
    virtual ~UTL_ResultsProcessingExec();

    virtual const ExprType& GetReturnType__vtl() const;

    virtual bool NeedsInitialized__vtl(int blockNum) const;
    virtual bool NeedsParamCheck__vtl(int blockNum) const;
    virtual bool ExecInitialize__vtl(int blockNum, bool force);
    virtual bool ExecParamCheck__vtl(int blockNum, bool force, bool isBeingCalledFromTool);
    virtual bool ExecPrepareOnLoad__vtl(int blockNum);
    virtual bool ExecPrepareOnDemand__vtl(int blockNum);
    virtual void Execute__vtl(int blockNum);

  private:
};

