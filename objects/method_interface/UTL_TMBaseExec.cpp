//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_TMBaseExec.cpp
// Created: Sep 21, 2007
// Description:
//

#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>
#include <TMFamily.h>
#include <SureTestFamily.h>
#include <VarSupport.h>
#include <UTL_ModelInterface.h>
#include <ExprFinderMetaData.h>

#include <RunTimeData.hxx>
#include <TestProg.hxx>
#include <BasicVarInterface.h>
#include <UTL_UTest.h>

#include <Profiler/Region_Timer.hxx>
#include <ErrorMgmt.hxx>

using namespace UTL;
using namespace std;

// static bool defaultReferenceExpr = (getenv("DEFAULT_REFERENCE_EXPR") != nullptr);

/////////////////////////////////////////////////////////////////////////////////
//
//                        class UTM_ParameterCache
//
/////////////////////////////////////////////////////////////////////////////////

// Helper function for setting up the expressions
Expr *UTM_ParameterCache::MakeArgExpr(const BaseSymbol *parent, 
                         const ExprTypeArray *etypes, 
                         bool isInput,
                         bool isSureTest,
                         const char *defValue,
                         int parentLookupId,
                         const SharedString *argSubName,
                         const SharedString *argName,
                         const SharedString *tagName)
{
  // This array should never be NULL and should always have at least one element in
  // it. So if it doesn't then something is wrong, just return. 
  int numTypes = (etypes == NULL) ? 0 : etypes->LargestDefined() + 1;
  if (numTypes == 0)
    return NULL;
  const ExprType *firstType = (*etypes)[0].dref();
  if (firstType == NULL)
    return NULL;

  Expr *expr;
  if (parent != NULL  &&  tagName)
    expr = new(BASE_SHMINFO) Expr(parent, argSubName, argName, tagName);
  else if (parent != NULL  &&  argSubName)
    expr = new(BASE_SHMINFO) Expr(parent, argSubName, argName);
  else if (parent != NULL && argName != NULL)
    expr = new(BASE_SHMINFO) Expr(parent, argName);
  else if (parent)
    expr = new(BASE_SHMINFO) Expr(parent);
  else
    expr = new(BASE_SHMINFO) Expr();

  if (isInput) {
    for (int t = 0; t < numTypes; t++) {
      const ExprType *thisType = (*etypes)[t].dref();
      if (thisType != NULL) {
        // This function returns false and does not add the type if its
        // FundementalType is different from the other entries in the list. 
        // But UTL_MidParam constructor does not put anything in the fixed type
        // list that is not compatible with each other, so I am not checking it here.
        bool typeOk = expr->AddFixedType(*thisType);
      }
    }

    // set the default
    if (defValue != NULL  &&  strlen(defValue) > 0) {
      expr->Change(defValue);
      expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE));
    }
    else 
      expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE |
					 SYSTEM_DEFAULTED_VALUE));
  }
  else {
    expr->SetOutputExpr();

    // If the arg is a plain BasicVar, then its ExprType is an ANY and JamType barfs
    // if you pass it that.  There should not be multiple types on output expressions.
    // If there are, the mid data should complain, so just ignore them here if there
    // are. 
    if (firstType->GetType() != EXPR_ANY)
    {
      expr->JamType(*firstType);
      expr->FixType(*firstType);
    }

    expr->SetRunTimeVariant();

    expr->SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    expr->SetPersistance(PERSIST_DEVICE);
    expr->Change((isSureTest) ? "&#" : "#");
    expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE |
                                       SYSTEM_DEFAULTED_VALUE));
  }

  expr->SetParentLookupId(parentLookupId);

  return expr;
}


Expr *UTM_ParameterCache::MakeArgExpr(const BaseSymbol *parent, 
                         const ExprTypeArray *etypes, 
                         bool isInput,
                         bool isSureTest,
                         const char *defValue,
                         int parentLookupId,
                         const SharedString *argSubName,
                         const SharedString *argName)
{
  return MakeArgExpr(parent, etypes, isInput, isSureTest, defValue, parentLookupId, 
                     argSubName, argName, NULL);
}


UTM_ParameterCache::UTM_ParameterCache(int numPars)
  : exprParentPtr(),
    exprParentLookupId(0),
    numParams(numPars),
    params(numPars),
    exprFinders(BASE_SHMINFO),
    bvCache(NULL),
    bvCacheTransCounter(NULL),
    translatedSites(NULL),
    transCacheNeedsRebuild(true),
    transCacheSizeOfSecondDim(0),
    arrOfSysDefStatus(BASE_SHARED_SHMINFO, 0, 1, 0)
{
}

void UTM_ParameterCache::SetupExprParentInfo(const BaseSymbol &exprParent, 
                                             int exprParentId, 
                                             const SharedString *argSubName,
                                             const SharedString *tagName)
{
  exprParentPtr = exprParent;
  exprParentLookupId = exprParentId;

  // store for use so when expressions need to be made later their expressions can
  // be named -- this is the case for array-of expr which are not named until they are
  // given tag names
  if (argSubName != NULL)
  {
    exprSecondName = *argSubName;

    // The tag name is only valid if the second name is valid.  This is used
    // for generating the names of parameters in ResultsProcessing blocks.
    if (tagName != NULL)
    {
      exprTagName = *tagName;
    }
  }
}


UTM_ParameterCache::~UTM_ParameterCache()
{
  // Note, the paramCache destructor cleans up its memory for us

#ifdef PHASE_EXEC_LIB		
  // WARNING -- POTENTIAL MEMORY LEAK		
  // This exec object gets destructed when the block containing it gets a new		
  // exec object.  That can happen when libraries are reloaded and that "resyncing"		
  // takes place in utlrt.  But the user can also do a simple update of the exec		
  // object from the IDE replacing it with a different one. In that case this exec		
  // object will get destructed from the tool -- these pointers are not valid there		
  // and cannot be deleted in that scenario.  I could add a command to ghost to take		
  // care of the deletion, but since this is a small amount of memory and would never 		
  // be a production issue I am going to live with it for now.		
  if (bvCache != NULL)		
    delete[] bvCache;		
  if (bvCacheTransCounter != NULL)		
    delete[] bvCacheTransCounter;		
  if (translatedSites  != NULL)		
    delete[] translatedSites;		
#endif
}


void UTM_ParameterCache::SetExprLookupId(int id)
{
  exprParentLookupId = id;
  for (int i = 0; i < numParams; i++) {
    if (ParamIsExpr(i)) {
      Expr *expr = params.GetExpr(i);
      if (expr)
        expr->SetParentLookupId(id);
    }
    else if (ParamIsArray(i)) {
      ev_ArrayOfExpr *exprArray = params.GetArrayOfExpr(i);
      if (exprArray != NULL) {            
        int numElems = exprArray->GetLen();;
 
        for (int j = 0; j < numElems; j++) {
          Expr *expr = exprArray->GetElement(j);
          if (expr)
            expr->SetParentLookupId(id);
        }
      }
    }
  }
}


void UTM_ParameterCache::InitializeExpressions(UTL_BaseMid &mid)
{
  for (int i = 0; i < numParams; i++) {

    // Do this first because we need it for the LimitStruct case too.  We don't have
    // ArrayOfLimitStruct, but we will be adding support that will allow them to use
    // ArrayOfObjectS/M and say that they can only contain LimitStructs
    SV_TYPE svType = mid.GetParamSVType(i);
    if (svType == SV_ARRAY_OF)
      params.SetParamIsArray(i);
    else
      params.SetParamIsExpr(i);

    // Get the array of ExprTypes -- it should never be NULL and should always have
    // at least one element in it. So if it doesn't then something is wrong, just return.
    const ExprTypeArray *etypes = mid.GetParamExprTypes(i);
    int numTypes = (etypes == NULL) ? 0 :  etypes->LargestDefined() + 1;
    if (numTypes == 0)
      return;
    const ExprType *firstType = (*etypes)[0].dref();
    if (firstType == NULL)
      return;

    // set the finder types if we have them
    const IntArray* finderTypes = mid.GetParamFinderTypes(i);
    if (finderTypes != NULL) {
      int numFinderTypes = finderTypes->LargestDefined() + 1;
      const IntArray &fTypes = *finderTypes;
      ExprFinderMetaObject *metaObj = 
        new (BASE_SHMINFO) ExprFinderMetaObject();
      exprFinders[i] = metaObj;
      for (int t = 0; t < numFinderTypes; t++) {
        ExprFinderMetaData::FinderType fType = 
          ExprFinderMetaData::IntToFinderType(fTypes[t]);

        if (ExprFinderMetaData::FinderTypeIsValid(fType))
          metaObj->PutFinder(fType);
      }
    }

    const SharedString *argName  = mid.GetParamSharedName(i);
    bool isInput = (mid.GetParamDirection(i) == UTL_MidData::INPUT);
    BaseSymbol *parent = GetExprParent();
    const char *defValue = mid.GetParamDefaultValue(i);
    const SharedString *argSubName = 
        (exprSecondName.StringAvailable() ? &exprSecondName : NULL);
    const SharedString *tagName = 
        (exprTagName.StringAvailable() ? &exprTagName : NULL);

    if (svType == SV_ARRAY_OF) {
      // These arrays can have a default value, but that is used as the default when
      // a new row is added. To use it here would also require a way for the user to
      // specify an initial size, and for now anyway there is no way for them to
      // pre-size these. So the initial size is always zero.
      int arrLen = mid.GetParamFixedArrayLength(i);

      // the expr type in the ev_ArrayOfExpr is not used so just put in the first type
      ev_ArrayOfExpr *arrArg = 
        new(BASE_SHARED_SHMINFO) ev_ArrayOfExpr(0, arrLen, *firstType, parent);
      params.PutArrayOfExpr(arrArg, i);

      for (int i = 0; i < arrLen; i++) {
        // Note: these only get named if the row is given a tag name
        // so their name is set in UTL_TMBaseExec::SetArrayOfGroupTagName
        Expr *arrElem = MakeArgExpr(parent, etypes, isInput, mid.GetIsSureTest(), defValue, 
                                    exprParentLookupId, NULL, NULL);
        arrArg->SetElement(i, arrElem);
      }
    }
    else if (tagName == NULL) {
      Expr *expr = MakeArgExpr(parent, etypes, isInput, mid.GetIsSureTest(), defValue,
                               exprParentLookupId, argSubName, argName);

      params.PutExpr(expr, i);
    }
    else { // tagName != NULL
      // This is an argument of a ResultsProcessing object.  Include its tag
      // name in the expression name.
      Expr *expr = MakeArgExpr(parent, etypes, isInput, mid.GetIsSureTest(), defValue,
                               exprParentLookupId, argSubName,
                               argName, tagName);

      params.PutExpr(expr, i);
    }
  }
}


void UTM_ParameterCache::Inherit(UTM_ParameterCache &inheritFrom, UTL_BaseMid &mid, 
                                 EV_ShmString2DArray &arrayTagNames, int whichArg)
{
  int startIndex = 0;
  int stopIndex = numParams - 1;
  if (whichArg >= 0) {
    startIndex = whichArg;
    stopIndex = whichArg;
  }

  for (int i = startIndex; i <= stopIndex; i++) {
    if (ParamIsExpr(i)) {
      Expr *param = GetExprParam(i);
      Expr *inheritFromParam = inheritFrom.GetExprParam(i);
      if (param != NULL  &&  inheritFromParam != NULL) {
        param->Inherit(inheritFromParam);
      }
    }
    else  if (ParamIsArray(i)) {
      ev_ArrayOfExpr *exprArray = GetArrayParam(i);
      ev_ArrayOfExpr *inheritFromExprArray = inheritFrom.GetArrayParam(i);
      if (exprArray != NULL  &&  inheritFromExprArray  != NULL) {
        int exprArrLen = inheritFromExprArray->GetLen();
        PreSizeArray(i, exprArrLen, mid, arrayTagNames[i]);
        for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) {
          Expr *expr = exprArray->GetElement(exprIndex);
          Expr *inheritFromExpr = inheritFromExprArray->GetElement(exprIndex);
          if (expr != NULL  &&  inheritFromExpr != NULL)
            expr->Inherit(inheritFromExpr);
        }
      }
    }
  }

}


void UTM_ParameterCache::Disinherit()
{
  for (int i = 0; i < numParams; i++) {
    if (ParamIsExpr(i)) {
      Expr *param = GetExprParam(i);
      if (param != NULL)
        param->Disinherit();
    }
    else  if (ParamIsArray(i)) {
      ev_ArrayOfExpr *exprArray = GetArrayParam(i);
      if (exprArray != NULL) {
        int exprArrLen = exprArray->GetLen();
        for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) {
          Expr *expr = exprArray->GetElement(exprIndex);
          if (expr != NULL)
            expr->Disinherit();
        }
      }
    }
  }
}


void UTM_ParameterCache::MakeLocal()
{
  for (int i = 0; i < numParams; i++)
    MakeLocal(i);
}


void UTM_ParameterCache::MakeLocal(int which)
{
  if (which >= 0  &&  which < numParams) {
    if (ParamIsExpr(which)) {
      Expr *param = GetExprParam(which);
      if (param != NULL)
        param->Disinherit();
    }
    else  if (ParamIsArray(which)) {
      ev_ArrayOfExpr *exprArray = GetArrayParam(which);
      if (exprArray != NULL) {
        int exprArrLen = exprArray->GetLen();
        for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) {
          Expr *expr = exprArray->GetElement(exprIndex);
          if (expr != NULL)
            expr->Disinherit();
        }
      }
    }
  }
}


void UTM_ParameterCache::ReplaceParamExpr(Expr *expr, int paramIndex, int arrayIndex)
{
  // this is used from CopyParams when it is called for mid replacement
  // we want to reuse the existing expr whenever we can
  if (paramIndex >= 0  &&  paramIndex < numParams) {
    if (ParamIsExpr(paramIndex)) {
      Expr *param = GetExprParam(paramIndex);
      if (param != NULL)
        delete param;

      params.PutExpr(expr, paramIndex);
    }
    else if (ParamIsArray(paramIndex)) {
      ev_ArrayOfExpr *exprArray = GetArrayParam(paramIndex);
      if (exprArray != NULL) {
        int exprArrLen = exprArray->GetLen();
        if (arrayIndex >= 0  &&  arrayIndex < exprArrLen) {
          Expr *arrExpr = exprArray->GetElement(arrayIndex);
          if (arrExpr != NULL)
            delete arrExpr;

          exprArray->SetElement(arrayIndex, expr);
        }
      }
    }
  }
}


void UTM_ParameterCache::ClearParamExpr(int paramIndex)
{
  if (paramIndex >= 0  &&  paramIndex < numParams) {
    if (ParamIsExpr(paramIndex))
      params.PutExpr(NULL, paramIndex);
  }
}


BaseSymbol* UTM_ParameterCache::GetExprParent() const
{
  return exprParentPtr.dref();
}


const SharedString& UTM_ParameterCache::GetExprSecondName() const
{
  return exprSecondName;
}


const SharedString& UTM_ParameterCache::GetExprTagName() const
{
  return exprTagName;
}


bool UTM_ParameterCache::ParamIsArray(int which) const
{
  bool isArray = false;
  if (which >= 0  &&  which < numParams)
    isArray = params.ParamIsArray(which);

  return isArray;
}


bool UTM_ParameterCache::ParamIsExpr(int which) const
{
  bool isExpr = false;
  if (which >= 0  &&  which < numParams)
    isExpr = params.ParamIsExpr(which);

  return isExpr;
}


Expr* UTM_ParameterCache::GetExprParam(int which) const
{
  Expr *expr = NULL;
  if (ParamIsExpr(which))
    expr = params.GetExpr(which);

  return expr;
}


ev_ArrayOfExpr* UTM_ParameterCache::GetArrayParam(int which) const
{
  ev_ArrayOfExpr *exprArr = NULL;

  if (ParamIsArray(which))
    exprArr = params.GetArrayOfExpr(which);

  return exprArr;
}


ExprFinderMetaObject* UTM_ParameterCache::GetFinderMetaData(int which)
{
  if (which >= 0  &&  which < numParams)
    return exprFinders[which].dref();
  else
    return NULL;
}


void UTM_ParameterCache::ClearExprNames(int blockNum)
{
  for (int i = 0; i < numParams; i++) {
    if (ParamIsExpr(i)) {
      Expr *expr = params.GetExpr(i);
      if (expr)
        expr->RemoveLastAlias();
    }
    else if (ParamIsArray(i)) {
      ev_ArrayOfExpr *exprArray = params.GetArrayOfExpr(i);
      if (!exprArray)
        continue;

      int numElems = exprArray->GetLen();
      for (int j = 0; j < numElems; j++) {
        Expr *expr = exprArray->GetElement(j);
        if (expr)
          expr->RemoveLastAlias();
      }
    }
  }
}


bool UTM_ParameterCache::PreSizeArray(int which, int newSize, UTL_BaseMid &mid,
                                      const ShmStringArray &tagNames)
{
  bool status = false;

  ev_ArrayOfExpr *exprArr = GetArrayParam(which);
  if (exprArr != NULL) {
    int len = exprArr->GetLen();
    if (len >= newSize) 
        return true; // nothing to do, already big enough
    exprArr->Resize(newSize);
    transCacheNeedsRebuild = true;
    for (int i = len; i < newSize; i++) {
      Expr *expr = NULL;
      bool isInput = (mid.GetParamDirection(which) == UTL_MidData::INPUT);
      const ExprTypeArray *etypes = mid.GetParamExprTypes(which);
      const char *defValue = mid.GetParamDefaultValue(which);

      // if we have a tag name, name the expr at this point
      const SharedString *paramNameSS = NULL;
      const SharedString *tagNameSS = NULL;
      const SharedString *exprSecondNameSS = NULL;
      const char *tagName = tagNames.Get(i);
      if (tagName != NULL  &&  *tagName != '\0'  &&  !exprParentPtr.IsNull()) {

        paramNameSS = mid.GetParamSharedName(which);
        tagNameSS = 
           EV_CURTP->GetSharedStringTable().Submit(exprParentPtr->GetType(), tagName);

        if (exprSecondName.StringAvailable()) {
          const SharedString &exprSecondName = GetExprSecondName();
          exprSecondNameSS = &exprSecondName;
        }
      }

      if (exprSecondNameSS != NULL)
        expr = MakeArgExpr(GetExprParent(), etypes, isInput, mid.GetIsSureTest(), defValue, 
                           exprParentLookupId, exprSecondNameSS, paramNameSS, tagNameSS);
      else
        expr = MakeArgExpr(GetExprParent(), etypes, isInput, mid.GetIsSureTest(), defValue, 
                           exprParentLookupId, paramNameSS, tagNameSS, NULL);

      exprArr->SetElement(i, expr);
    }
  }

  return status;
}


int UTM_ParameterCache::GetParamArrayLen(int which, UTL_BaseMid *mid) const
{
  int len = 0;
  ev_ArrayOfExpr *exprArr = GetArrayParam(which);
  if (exprArr != NULL)
    len = exprArr->GetLen();
  return len;
}


void UTM_ParameterCache::InsertParamArrayElem(int paramIndex, int arrayIndex, 
                                              UTL_BaseMid &mid, const char *tagName)
{
  ev_ArrayOfExpr *exprArr = GetArrayParam(paramIndex);
  if (exprArr != NULL  && arrayIndex >= 0 && arrayIndex <=  exprArr->GetLen()) {
    bool isInput = (mid.GetParamDirection(paramIndex) == UTL_MidData::INPUT);
    const ExprTypeArray *etypes = mid.GetParamExprTypes(paramIndex);
    const char *defValue = mid.GetParamDefaultValue(paramIndex);
    const SharedString *argSubName
        = (exprSecondName.StringAvailable()) ? &exprSecondName : NULL;
    const SharedString *argName
        = (argSubName) ? mid.GetParamSharedName(paramIndex) : NULL;
    SharedString tagNameSS;
    tagNameSS.SetString(tagName, BASE_SHARED_SHMINFO);
    const SharedString *tagNamePtr = (tagName) ? &tagNameSS : NULL;
    Expr *expr = MakeArgExpr(GetExprParent(), etypes, isInput, mid.GetIsSureTest(), defValue, 
                             exprParentLookupId, argSubName, argName, tagNamePtr);
    
    exprArr->InsertElement(arrayIndex, expr);

    // technically I don't need to rebuild this if the size is big enough and I am
    // keeping track of that, but if I don't rebuild it I have to move existing trans 
    // counts down one after the point of insertion and I'd rather not mess with that
    // so just make all insert/delete rebuild this -- that's a runtime hit but
    // insert/delete is a GUI operation so they are developing
    transCacheNeedsRebuild = true;
  }
}


bool UTM_ParameterCache::DeleteParamArrayElem(int paramIndex, int arrayIndex)
{
  bool stat = false;

  ev_ArrayOfExpr *exprArr = GetArrayParam(paramIndex);
  if (exprArr != NULL  &&  arrayIndex >= 0 && arrayIndex <  exprArr->GetLen()) {
    // The only thing DeleteElement does is skootch the array if the expr in that
    // slot is NULL. So I have to get the expr and delete myself, then call
    // RemoveElement which sets the array element to null, then I can call
    // DeleteElement -- yes this is silly but I am just going to go with it.
    Expr *expr = exprArr->GetElement(arrayIndex);
    exprArr->RemoveElement(arrayIndex);
    exprArr->DeleteElement(arrayIndex);
    delete expr;
    stat = true;
      
    // this reduces the size so I really don't need to rebuild this, but if I don't
    // then I would have to move all the existing trans counts up one after the point 
    // of deletion and I don't want to mess with that -- that's a runtime hit but
    // delete is a GUI operation so they are developing
    transCacheNeedsRebuild = true;
  }

  return stat;
}

template<SV_TYPE TYPE>
class MyArrayOfResize
{
public:
  template<class T>
  static void DoResize(T & arr, int size, const type_info *)
  {
    arr.Resize(size);
  }
};

template<>
class MyArrayOfResize<SV_ENUM>
{
public:
  template<class T>
  static void DoResize(T & arr, int size, const type_info * type_ptr)
  {
    if (type_ptr != NULL)
      arr.Resize(*type_ptr, size);
  }
};

template <typename AOT, SV_TYPE TYPE>
bool ClearAOFData(BasicVar &var, const std::type_info *typeInfo, int size)
{
  bool status = true;
  AOT &actualArray = (AOT &)var;

  int svArrLen = actualArray.GetSize();
  if (svArrLen != size) MyArrayOfResize<TYPE>::DoResize(actualArray, size, typeInfo);

  for (int i = 0; i < size; i++) {
    bool stat = UTL_SV_Helpers::SetupBasicVar(actualArray[i], typeInfo);
    if (!stat)
      status = stat;
  }

  return status;
}



static bool SetupArrayOfIntoBasicVar(BasicVar &bv, SV_TYPE svType, SV_CONFIG svConfig,
                                     const std::type_info *tInfo, bool init, int size)
{
  bool stat = true;
  switch (svType) {
    case SV_INT:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfIntS(size); else ClearAOFData<ArrayOfIntS, SV_INT>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfIntM(size); else ClearAOFData<ArrayOfIntM, SV_INT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfIntS1D(size); else ClearAOFData<ArrayOfIntS1D, SV_INT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfIntM1D(size); else ClearAOFData<ArrayOfIntM1D, SV_INT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfIntS2D(size); else ClearAOFData<ArrayOfIntS2D, SV_INT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfIntM2D(size); else ClearAOFData<ArrayOfIntM2D, SV_INT>(bv, tInfo, size); 
          break;
        case SV_LIST_S: 
          if (init) bv = ArrayOfIntSL(size); else ClearAOFData<ArrayOfIntSL, SV_INT>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfIntML(size); else ClearAOFData<ArrayOfIntML, SV_INT>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_UINT:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfUnsignedS(size); else ClearAOFData<ArrayOfUnsignedS, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfUnsignedM(size); else ClearAOFData<ArrayOfUnsignedM, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfUnsignedS1D(size); else ClearAOFData<ArrayOfUnsignedS1D, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfUnsignedM1D(size); else ClearAOFData<ArrayOfUnsignedM1D, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfUnsignedS2D(size); else ClearAOFData<ArrayOfUnsignedS2D, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfUnsignedM2D(size); else ClearAOFData<ArrayOfUnsignedM2D, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_LIST_S: 
          if (init) bv = ArrayOfUnsignedSL(size); else ClearAOFData<ArrayOfUnsignedSL, SV_UINT>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfUnsignedML(size); else ClearAOFData<ArrayOfUnsignedML, SV_UINT>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_FLOAT:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfFloatS(size); else ClearAOFData<ArrayOfFloatS, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfFloatM(size); else ClearAOFData<ArrayOfFloatM, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfFloatS1D(size); else ClearAOFData<ArrayOfFloatS1D, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfFloatM1D(size); else ClearAOFData<ArrayOfFloatM1D, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfFloatS2D(size); else ClearAOFData<ArrayOfFloatS2D, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfFloatM2D(size); else ClearAOFData<ArrayOfFloatM2D, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_LIST_S: 
          if (init) bv = ArrayOfFloatSL(size); else ClearAOFData<ArrayOfFloatSL, SV_FLOAT>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfFloatML(size); else ClearAOFData<ArrayOfFloatML, SV_FLOAT>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_BOOL:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfBoolS(size); else ClearAOFData<ArrayOfBoolS, SV_BOOL>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfBoolM(size); else ClearAOFData<ArrayOfBoolM, SV_BOOL>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfBoolS1D(size); else ClearAOFData<ArrayOfBoolS1D, SV_BOOL>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfBoolM1D(size); else ClearAOFData<ArrayOfBoolM1D, SV_BOOL>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfBoolS2D(size); else ClearAOFData<ArrayOfBoolS2D, SV_BOOL>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfBoolM2D(size); else ClearAOFData<ArrayOfBoolM2D, SV_BOOL>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_STRING:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfStringS(size); else ClearAOFData<ArrayOfStringS, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfStringM(size); else ClearAOFData<ArrayOfStringM, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfStringS1D(size); else ClearAOFData<ArrayOfStringS1D, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfStringM1D(size); else ClearAOFData<ArrayOfStringM1D, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfStringS2D(size); else ClearAOFData<ArrayOfStringS2D, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfStringM2D(size); else ClearAOFData<ArrayOfStringM2D, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_LIST_S: 
          if (init) bv = ArrayOfStringSL(size); else ClearAOFData<ArrayOfStringSL, SV_STRING>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfStringML(size); else ClearAOFData<ArrayOfStringML, SV_STRING>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_PIN:
    {
      switch (svConfig) {
        case SV_SCALAR_M:
          if (init) bv = ArrayOfPinM(size); else ClearAOFData<ArrayOfPinM, SV_PIN>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfPinML(size); else ClearAOFData<ArrayOfPinML, SV_PIN>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_OBJECT:
    {
      switch (svConfig) {
        case SV_SCALAR_S: 
          if (init) bv = ArrayOfObjectS(size); else ClearAOFData<ArrayOfObjectS, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_SCALAR_M: 
          if (init) bv = ArrayOfObjectM(size); else ClearAOFData<ArrayOfObjectM, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S1D:
          if (init) bv = ArrayOfObjectS1D(size); else ClearAOFData<ArrayOfObjectS1D, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M1D:
          if (init) bv = ArrayOfObjectM1D(size); else ClearAOFData<ArrayOfObjectM1D, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_S2D:
          if (init) bv = ArrayOfObjectS2D(size); else ClearAOFData<ArrayOfObjectS2D, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_ARRAY_M2D:
          if (init) bv = ArrayOfObjectM2D(size); else ClearAOFData<ArrayOfObjectM2D, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_LIST_S: 
          if (init) bv = ArrayOfObjectSL(size); else ClearAOFData<ArrayOfObjectSL, SV_OBJECT>(bv, tInfo, size); 
          break;
        case SV_LIST_M: 
          if (init) bv = ArrayOfObjectML(size); else ClearAOFData<ArrayOfObjectML, SV_OBJECT>(bv, tInfo, size); 
          break;
        default: stat = false; break;
      }
      break;
    }
    case SV_ENUM:
    {
      if (tInfo != NULL) {
        switch (svConfig) {
          case SV_SCALAR_S: 
            if (init) bv = ArrayOfBasicEnumS(*tInfo); else ClearAOFData<ArrayOfBasicEnumS,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_SCALAR_M: 
            if (init) bv = ArrayOfBasicEnumM(*tInfo); else ClearAOFData<ArrayOfBasicEnumM,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_ARRAY_S1D:
            if (init) bv = ArrayOfBasicEnumS1D(*tInfo); else ClearAOFData<ArrayOfBasicEnumS1D,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_ARRAY_M1D:
            if (init) bv = ArrayOfBasicEnumM1D(*tInfo); else ClearAOFData<ArrayOfBasicEnumM1D,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_ARRAY_S2D:
            if (init) bv = ArrayOfBasicEnumS2D(*tInfo); else ClearAOFData<ArrayOfBasicEnumS2D,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_ARRAY_M2D:
            if (init) bv = ArrayOfBasicEnumM2D(*tInfo); else ClearAOFData<ArrayOfBasicEnumM2D,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_LIST_S: 
            if (init) bv = ArrayOfBasicEnumSL(*tInfo); else ClearAOFData<ArrayOfBasicEnumSL,SV_ENUM>(bv, tInfo, size); 
            break;
          case SV_LIST_M: 
            if (init) bv = ArrayOfBasicEnumML(*tInfo); else ClearAOFData<ArrayOfBasicEnumML,SV_ENUM>(bv, tInfo, size); 
            break;
          default: stat = false; break;
        }
      }
      break;
    }
    case SV_TYPE_NONE:
    {
        // ArrayOfBasicVar
        if (svConfig == SV_CONFIG_NONE)
            if (init) bv = ArrayOfBasicVar(size); else ClearAOFData<ArrayOfBasicVar, SV_TYPE_NONE>(bv, tInfo, size);
        else
            stat = false;
    }
    break;
    default: stat = false; break;
  }
  return stat;
}



#ifdef PHASE_EXEC_LIB
static bool ClearBasicVarData(BasicVar &bv, UTL_BaseMid &mid, int paramIndex, int arrLen)
{
  bool stat = true;
  if (mid.ParamIsObject(paramIndex))
    ((Object&)bv).Clear();
  else if (bv.GetType() == SV_ARRAY_OF) {
    stat = SetupArrayOfIntoBasicVar(bv, mid.GetParamSVArrOfType(paramIndex),
                                    mid.GetParamSVArrOfConfig(paramIndex),
                                    mid.GetParamTypeInfo(paramIndex),
                                    false,   // false = not initial setup
                                    arrLen); 
  }
  else {
    // SetupBasicVar is in ExternalVarSupport
    // It will create a BasicVar of the appropriate type if needed, and it clears 
    // the data but leaves other attributes, like units, in place
    stat = UTL_SV_Helpers::SetupBasicVar(bv, mid.GetParamTypeInfo(paramIndex));
  }
  return stat;
}
#endif // PHASE_EXEC_LIB


void UTM_ParameterCache::MakeCache(UTL_BaseMid &mid, bool initTypes)
{
  if (transCacheNeedsRebuild) {
    if (bvCacheTransCounter != NULL) delete [] bvCacheTransCounter;

    // get the largest array-of size for the trans counter cache
    transCacheSizeOfSecondDim = 1;  // default if no array-ofs
    for (int i = 0; i < numParams; i++) {
      if (ParamIsArray(i)) {
        int arrayLen = GetParamArrayLen(i, &mid);
        if (arrayLen > transCacheSizeOfSecondDim)
          transCacheSizeOfSecondDim = arrayLen;
      }
    }

    int poolSize = numParams * transCacheSizeOfSecondDim;
    bvCacheTransCounter = new TransCounter64[poolSize];
    for (int i = 0; i < poolSize; i++) 
      bvCacheTransCounter[i].Reset();


    transCacheNeedsRebuild = false;
  }

  if (bvCache == NULL) {

    // add one extra slot so we can put the return value in slot 0
    bvCache = new BasicVar[numParams+1];
    if (numParams)
    translatedSites = new ev_SiteInfo[numParams];
    else
        translatedSites = 0;

    if (initTypes) {

      // ExprToBasicVar uses the BasicVar type and config to figure out how to do the
      // translation, so initialize the type and config of the basic vars
      // Note -- there's a flag for this because it is not needed in the user
      // function context.
      for (int i = 0; i < numParams; i++) {
        int cacheIndex = i + 1;
      
        // For ArrayOf I really need to create the initial array so that it has its
        // type and config established for the translator to access
        // For everything else, just setup the type throught the backdoor
        if (ParamIsArray(i)) {
          // SPR134430 - I need to size the array in particular for the output 
          // arguments but do it for everything
          SetupArrayOfIntoBasicVar(bvCache[cacheIndex], 
                                   mid.GetParamSVArrOfType(i),
                                   mid.GetParamSVArrOfConfig(i),
                                   mid.GetParamTypeInfo(i),
                                   true,  // true for initial setup
                                   GetParamArrayLen(i)); // initial size
        }
        else {
          SV_TYPE svType = mid.GetParamSVType(i);
          SV_CONFIG svConfig = mid.GetParamSVConfig(i);

          // don't set this for the Object case
          if (!mid.ParamIsObject(i))
            UTL_SV_Helpers::SetupBasicVarHdr(bvCache[cacheIndex], svType, svConfig);
        }

        // NOTE: I don't have to do any further initialization of translatedSites
        // The ev_SiteInfo default ctor does what I need it to
      }
    }
  }
}

void UTM_ParameterCache::DeleteCache()
{
  delete [] bvCacheTransCounter;
  delete [] bvCache;
  delete [] translatedSites;
  
  bvCacheTransCounter = NULL;		
  bvCache = NULL;		
  translatedSites = NULL;
}


//
// NOTES about tracking when translation needs to be done:
// 1. The transaction count is the most straight forward indicator that the expr has
//    changed since the last time it was translated.  But there are cases where the
//    transaction count can be the same but the expression can still need to be
//    re-evaluated and therefore need translation.
// 2. If the expr is RTV (runtime variant) or NeedsEval, are the obvious cases.
// 3. Also, for multi-site expressions, we could come through with different sites
//    active than we previously had, and if that is the case, the expression will
//    still look up to date even though we have out-of-date site data in our cache.
//    That is why translatedSites are tracked. Note however that in adding this, I
//    discovered that depending on how a multi-site expression is evaluated, it can
//    leave itself in a perpetual NeedsEval state. Look at the output from the shmem
//    command I added "expr multi-site" for evidence of this. Even so, I decided to
//    leave the site check in place for safety.
// 4. Before I added the NeedsEval check, there was a problem with arrays changing
//    data (particularly multi-site arrays), but the ArrayId was not changing. So in
//    Expr::SetInternalValue it was not bumping the transaction count. I thought I
//    was going to have to do something with the array notification to its dependent
//    expressions. But that already tells them they NeedEval so adding that check
//    took care of it.
// 5. As a last safety/debugging feature, the forceTranslation flag can either be set 
//    programmatically or via the env var LTXC_BV_EXPR_FORCE. This way if there are
//    bugs we suspect are because of data changing and not getting translated, we can 
//    set this variable to see if it fixes the problem.
//
bool UTM_ParameterCache::LoadCache(UTL_BaseMid &mid, bool forceTranslation,
                                   bool clearOutputs)
{
  bool status = true;

#ifdef PHASE_EXEC_LIB
  // If we don't have a cache, this creates it and sets up the types
  MakeCache(mid, true);
  
  // call expression function to translate values
  for (int i = 0; i < numParams; i++) {
    int argCacheIndex = i + 1;  // return value is at 0, args start at 1
    bool stat = false;

    if (mid.GetParamDirection(i) == UTL_MidData::OUTPUT && clearOutputs) {
      // the output params in the cache need to be cleared before every execution
      ClearBasicVarData(bvCache[argCacheIndex], mid, i, GetParamArrayLen(i));
      continue;
    }
    else if (mid.GetParamDirection(i) != UTL_MidData::INPUT)
      continue;

    // diana, 7/2010: I originally always translated all of the enabled sites because 
    // that corresponded to the legacy model for the C++ methods. Even though ETest loaded 
    // only the active sites, we decided to go with the C++ model. However, when the values 
    // actually get assigned into the corresponding SV, the SV assignment operator doesn't 
    // copy in anything but the active sites anyway. In SPR130502, we discovered that if the 
    // active sites have changed since we translated last, then the logic below did not know 
    // it needed to translate again. The combination of these two factors convinced me to 
    // change this to Active sites.
    ev_SiteInfo sitesToTranslate = EV_CURTP->GetActiveSites();

    if (ParamIsExpr(i)) {
      Expr *param = GetExprParam(i);
      if (param != NULL)
      {
        // this is a one dimensional array that I am using like a 2D, hence the math
        int transCacheIndex = i*transCacheSizeOfSecondDim;

        // See start of this function for notes about these conditions
        if (param->GetTransactionCount() !=  bvCacheTransCounter[transCacheIndex] ||
        // SPR140353: Add support for re-evaluating single valued multisite SVs when sites
        // change. For example, if EnabledSites changes from SITE_1,SITE_2 to SITE_2 then
        // back to SITE_1,SITE_2 at the end of execution. Note that this case won't be caught 
        // by the translatedSites check because the sites changed and then changed back 
        // in between the last translation and this one.
            param->IsRunTimeVariant()  ||  forceTranslation || (param->NeedsEval() && param->GetString() && strlen(param->GetString())) ||
            translatedSites[i] != sitesToTranslate ||
            NeedsEvaluation(bvCache[argCacheIndex]))
        {
           translatedSites[i] = sitesToTranslate;
           bvCacheTransCounter[transCacheIndex] = param->GetTransactionCount();
           stat = ExprToBasicVar(*param, bvCache[argCacheIndex], 
                                 sitesToTranslate,
                                 mid.GetParamTypeInfo(i), mid.ParamIsObject(i),
                                 mid.ParamIsPlainBasicVar(i));
        } 
      }
    }
    else if (ParamIsArray(i)) 
    {
      // I am not sure if I want to create an empty array at this point
      // but let's not for now (that's the false -- don't create if doesn't exist)
      ev_ArrayOfExpr *exprArray = GetArrayParam(i);
      bool transCountChanged = false;
      if (exprArray != NULL)
      {
        int exprArrLen = exprArray->GetLen();
        // Search for largest transaction count in this arrayOfExpr
        // and check if any of the expr are RTV
        bool hasRTV = false;
        bool needsEval = false;
        bool lengthMismatch = false;
        for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) 
        {
            Expr *expr = exprArray->GetElement(exprIndex);
            if (expr->IsRunTimeVariant()) {
              hasRTV = true;

              // we have to translate so no need to find largest trans count
              break;
            }
            if (expr->NeedsEval() && expr->GetString() && strlen(expr->GetString())) {
               needsEval = true;
               break;
            }

            // this is a one dimensional array that I am using like a 2D, hence the math
            int transCacheIndex = i*transCacheSizeOfSecondDim + exprIndex;
            if (expr->GetTransactionCount() != bvCacheTransCounter[transCacheIndex]) {
              transCountChanged = true;
              break;
            }
        }
        // compare with the cache to make sure that they are lined up
        // If not, then we need to update
        const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(bvCache[argCacheIndex]);
        const utl_BasicArrayOfVarBase * optr = static_cast<const utl_BasicArrayOfVarBase*>(hd.RD.GetPtr());
        int bvArrLen = optr ? optr->GetSize() : 0;
        if (exprArrLen != bvArrLen)
            lengthMismatch = true;

        // See start of this function for notes about these conditions
        if (transCountChanged || hasRTV  || needsEval || forceTranslation ||
            translatedSites[i] != sitesToTranslate || lengthMismatch)
        {
           translatedSites[i] = sitesToTranslate;
           stat = ArrayOfExprToBasicVar(*exprArray, bvCache[argCacheIndex], 
                                        sitesToTranslate,
                                        mid.GetParamTypeInfo(i),
                                        mid.ParamIsObject(i));

           for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) {
             Expr *expr = exprArray->GetElement(exprIndex);

             int transCacheIndex = i*transCacheSizeOfSecondDim + exprIndex;
             bvCacheTransCounter[transCacheIndex] = expr->GetTransactionCount();
           }
        }
      }
    }
    if (!stat)
      status = stat;
  }
#else
  status = false;
#endif
  return status;
}


bool UTM_ParameterCache::UnloadCache(UTL_BaseMid &mid)
{
  bool status = true;
#ifdef PHASE_EXEC_LIB
  for (int i = 0; i < numParams; i++) {
    
    if (mid.GetParamDirection(i) == UTL_MidData::OUTPUT) {

      int argCacheIndex = i + 1;  // return value is at 0, args start at 1
      bool stat = false;
      if (ParamIsExpr(i)) {
        Expr *param = GetExprParam(i);
        bool isSystemDefault = 
          param->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

    
        if (param != NULL)
          bool stat = BasicVarToOutputExpr(bvCache[argCacheIndex], *param, 
                                           EV_CURTP->GetActiveSites(),
                                           mid.ParamIsPlainBasicVar(i));

        // Jam resets this status flag so if we don't restore it, it will erroneously
        // get saved in the ascii 
        if (isSystemDefault)
          param->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
      }
      else if (ParamIsArray(i)) {
        // I don't think I should make the array if it doesn't exist here either
        // if the output array was not already sized, then we don't let them change
        // that in the code below -- when I revisit that then this will need some
        // revision. 
        ev_ArrayOfExpr *exprArray = GetArrayParam(i);

        const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(bvCache[argCacheIndex]);
        const utl_BasicArrayOfVarBase * optr = static_cast<const utl_BasicArrayOfVarBase*>(hd.RD.GetPtr());
        int bvArrLen = optr ? optr->GetSize() : 0;

        if (exprArray != NULL) {

          int exprArrLen = exprArray->GetLen();

          // If the lengths do not match, this is an error.
          // The arrays across an array-of group must all be the same size so how can
          // they change the size of an output array to be different from the inputs
          // in that group. 
          // If they are all outputs and they change them all to the same size,
          // then that would be ok, but checking for that here would be complicated
          // So not going to support that unless someone complains.
          if (bvArrLen != exprArrLen) {
            EV_String msg;
            msg.sprintf("ArrayOf output parameter %s has invalid number of rows.\n",
                        mid.GetParamName(i));
            msg.concatSprintf("This ArrayOf group contains %d rows, but %s is being "
                              "returned from the method with %d rows.",
                              exprArrLen, mid.GetParamName(i), bvArrLen);
            tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, msg.getString());

            // clear cached bv and reset its size so that the translation below
            // will clear any previous expr values
            ClearBasicVarData(bvCache[argCacheIndex], mid, i, exprArrLen);
          }

          if (exprArrLen > 0) {

            // save SYSTEM_DEFAULTED_VALUE status of each expr so we can restore it
            arrOfSysDefStatus.PreSize(bvArrLen);
            for (int exprIndex = 0; exprIndex < std::min(bvArrLen, exprArrLen); exprIndex++) {
              Expr *expr = exprArray->GetElement(exprIndex);
              if (expr)
              {
                int isSet = expr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
                arrOfSysDefStatus[exprIndex]  = isSet;
              }
            }

            stat = BasicVarToArrayOfOutputExpr(bvCache[argCacheIndex], *exprArray, 
                                               EV_CURTP->GetActiveSites());

            // jam resets this so I need to set it back so we don't save stuff in ascii 
            // that shouldn't be there
            for (int exprIndex = 0; exprIndex < bvArrLen; exprIndex++) {
              Expr *expr = exprArray->GetElement(exprIndex);
              int wasSet = arrOfSysDefStatus[exprIndex];
              if (wasSet)
                expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
            }
          }

          /* 
           * This can't happen anymore.  See comment above where lengths are compared.
          // Check if Array of Expr got changed
          int curExprArrLen = exprArray->GetLen();
          if (exprArrLen != curExprArrLen)
          {
             // Notify parent about the change
             BaseSymbol *bs = GetParent();
             if (bs != NULL  &&  bs->GetType() == EV_UTEST) 
                ((UTL_UTest *)bs)->ArrayOfSizeChanged(exprArray);  
             else if (bs != NULL  &&   bs->GetType() == EV_FUNCTION_CALL) 
                ((UTL_FunctionCall *)bs)->ArrayOfSizeChanged();
          }
          */
        }
      }

      if (!stat) 
        status = stat;
          
    }

  }
#else
  status = false;
#endif
  
  return status;
}


BasicVar *UTM_ParameterCache::GetCache()
{
  BasicVar *pCache = NULL;

#ifdef PHASE_EXEC_LIB
  pCache = bvCache;
#endif

  return pCache;
}


const BasicVar *UTM_ParameterCache::GetCache() const
{
  const BasicVar *pCache = NULL;

#ifdef PHASE_EXEC_LIB
  pCache = bvCache;
#endif

  return pCache;
}


BasicVar& UTM_ParameterCache::GetCachedValue(int which)
{
  BasicVar *pCache = GetCache();
  if (pCache != NULL  &&  which >= 0  &&  which < numParams)
    return pCache[which + 1];
  return UTL_VOID;
}


void UTM_ParameterCache::SetCachedValue(int which, const BasicVar &var)
{
  BasicVar *pCache = GetCache();
  if (pCache != NULL  &&  which >= 0  &&  which < numParams)
    pCache[which + 1] = var;
}



/////////////////////////////////////////////////////////////////////////////////
//
//                        class UTL_TMBaseExec
//
/////////////////////////////////////////////////////////////////////////////////

// This static variable can be set programmatically with the Setter below, or it can
// be turned on by setting the environment variable LTXC_BV_EXPR_FORCE.
bool UTL_TMBaseExec::ForceTranslation = false;
bool UTL_TMBaseExec::FirstInstance = true;
void UTL_TMBaseExec::InitForceTranslation()
{
  if (FirstInstance) {
    FirstInstance = false;
    ForceTranslation = (getenv("LTXC_BV_EXPR_FORCE") != NULL);
  }
}

void UTL_TMBaseExec::SetForceTranslation( bool forceVal)
{
  ForceTranslation = forceVal;
}

bool UTL_TMBaseExec::GetForceTranslation()
{
  return UTL_TMBaseExec::ForceTranslation;
}



UTL_TMBaseExec::UTL_TMBaseExec(BaseSymbol &parent, UTL_BaseMid &mid, int exprParentId,
                               const SharedString *argSubName, SubClassType tp,
                               const SharedString *tagName)
  : BaseSharedObject(),
    parentPtr(parent),
    type(tp),
    midPtr(mid),
    paramCache(mid.GetNumParameters()),
    arrayOfGroupTagName(BASE_SHARED_SHMINFO),
    arrayOfGroupNumIndex(BASE_SHARED_SHMINFO, -1),
    numArrayOfGroupPerParamGroup(BASE_SHARED_SHMINFO),
    retTypeIsPlainBasicVar(false)
{
  if (parent.GetType() == EV_FUNCTION_CALL)
    paramCache.SetupExprParentInfo(parent, exprParentId, argSubName);
  else if (parent.GetType() == EV_UTEST) {
    const EVO_SharedFlowNode* sfnParent = ((UTL_UTest&)parent).GetTestGroupSharedFlowNodeParent();
    if (sfnParent != NULL)
      paramCache.SetupExprParentInfo(*sfnParent, exprParentId, argSubName, tagName);
  }

  // initialize the expressions in the cache
  paramCache.InitializeExpressions(mid);

  // ArrayOf bookkeeping
  BuildArrayOfGroupBoundaryIndex();

  // read in env var for forcing translation
  InitForceTranslation();
}


UTL_TMBaseExec::UTL_TMBaseExec(UTL_BaseMid &mid, SubClassType tp)
  : BaseSharedObject(),
    parentPtr(),
    type(tp),
    midPtr(mid),
    paramCache(mid.GetNumParameters()),
    arrayOfGroupTagName(BASE_SHARED_SHMINFO),
    arrayOfGroupNumIndex(BASE_SHARED_SHMINFO, -1),
    numArrayOfGroupPerParamGroup(BASE_SHARED_SHMINFO),
    retTypeIsPlainBasicVar(false)
{
  // initialize the expressions in the cache
  paramCache.InitializeExpressions(mid);

  // ArrayOf bookkeeping
  BuildArrayOfGroupBoundaryIndex();

  // read in env var for forcing translation
  InitForceTranslation();
}


UTL_TMBaseExec::~UTL_TMBaseExec()
{
}


void UTL_TMBaseExec::Destruct()
{
  SetVPtr();
  delete this;
}


BaseSymbol* UTL_TMBaseExec::GetExecParent() const
{
  return parentPtr.dref();
}


BaseSymbol* UTL_TMBaseExec::GetExprParent() const
{
  return paramCache.GetExprParent();
}

const char* UTL_TMBaseExec::GetName() const
{
  const char *nm = NULL;
  if (!midPtr.IsNull())
    nm = midPtr->GetFullName();
  return nm;
}


UTL_BaseMid* UTL_TMBaseExec::GetMid() const
{
  return midPtr.dref();
}


void UTL_TMBaseExec::SetExprLookupId(int id)
{
  paramCache.SetExprLookupId(id);
}


int UTL_TMBaseExec::GetNumParams() const
{
  return paramCache.numParams;
}


const char* UTL_TMBaseExec::GetParamName(int which) const
{
  const char *nm = NULL;
  if (!midPtr.IsNull())
    nm = midPtr->GetParamName(which);
  return nm;
}


const ExprType& UTL_TMBaseExec::GetParamType(int which) const
{
  if (!midPtr.IsNull())
    return midPtr->GetParamExprType(which);
  else
    return ExprType::NIL;
}


const ExprTypeArray* UTL_TMBaseExec::GetParamTypes(int which) const
{
  if (!midPtr.IsNull())
    return midPtr->GetParamExprTypes(which);
  else
    return NULL;
}


ExprFinderMetaObject* UTL_TMBaseExec::GetParamFinderMetaData(int which) 
{
  return paramCache.GetFinderMetaData(which);
}


UTL_MidData::ParamDirection UTL_TMBaseExec::GetParamDirection(int which) const
{
  UTL_MidData::ParamDirection dir = UTL_MidData::NO_DIRECTION;
  if (!midPtr.IsNull())
    dir = midPtr->GetParamDirection(which);

  return dir;
}


int UTL_TMBaseExec::GetParamIndex(const char *pName) const
{
  int pIndex = -1;
  for (int j = 0; j < GetNumParams()  && pIndex == -1; j++) {
    if (strcmp(pName, GetParamName(j)) == 0)
      pIndex = j;
  }
  return pIndex;
}


bool UTL_TMBaseExec::ParamIsArray(int which) const
{
  return paramCache.ParamIsArray(which);
}


bool UTL_TMBaseExec::ParamIsExpr(int which) const
{
  return paramCache.ParamIsExpr(which);
}


void UTL_TMBaseExec::ClearExprNames(int blockNum)
{
  paramCache.ClearExprNames(blockNum);
}


ev_ArrayOfExpr* UTL_TMBaseExec::GetArrayParam(int which) const
{
  return paramCache.GetArrayParam(which);
}


Expr* UTL_TMBaseExec::GetParam(int paramIndex, int arrayIndex) const
{
  Expr *expr = NULL;

  if (paramIndex >= 0  &&  paramIndex < GetNumParams()) {
    // first try to get an expr -- I expect this will be the majority
    expr = paramCache.GetExprParam(paramIndex);

    // if we didn't get an expr see if this is an array
    if (expr == NULL) {
      ev_ArrayOfExpr *exprArray = paramCache.GetArrayParam(paramIndex);
      if (exprArray != NULL  &&  arrayIndex >= 0  &&  arrayIndex < exprArray->GetLen())
        expr = exprArray->GetElement(arrayIndex);
    }
  }

  return expr;
}

bool UTL_TMBaseExec::ChangeParamExpr(const char* newExprStr, 
                                     int paramIndex, int arrayIndex)
{
  bool status = false;
  Expr *expr = GetParam(paramIndex, arrayIndex);

  if (expr != NULL) {
    boolean stat = expr->Change(newExprStr);
    if (stat == TRUE)
      status = true;
  }

  return status;
}

boolean UTL_TMBaseExec::CopyParam(UTL_TMBaseExec &other, int paramIndex, 
                                  int otherParamIndex, bool forMidReplacement, 
                                  bool inherit)
{
  if (!paramCache.ParamIsExpr(paramIndex)  || 
      !other.paramCache.ParamIsExpr(otherParamIndex))
    return TRUE;

  boolean changeStatus = TRUE;

  Expr *expr = paramCache.GetExprParam(paramIndex);
  Expr *otherExpr = other.paramCache.GetExprParam(otherParamIndex);

  // if we were not called forMidReplacement, then
  // don't copy in the system defaulted values -- the new param should
  // get its own default or nothing if it doesn't have a default
  bool doTheCopy = false;
  if (expr != NULL  &&  otherExpr != NULL) {
    if (forMidReplacement  ||
        !otherExpr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE)))
      doTheCopy = true;
  }

  if (doTheCopy) {

    if (forMidReplacement) {
      // reuse the old expression, this will delete the expression that was
      // was in the cache, i.e. that is what expr is pointing to
      paramCache.ReplaceParamExpr(otherExpr, paramIndex, -1);
      
      // now clear the expr in other's param cache so it doesn't delete the expr
      // when it is destructed
      other.paramCache.ClearParamExpr(otherParamIndex);

      // restore the expr name that was cleared by the caller before creating
      // the new exec object
      UTL_BaseMid *myMid = GetMid();
      const SharedString &exprSecondName = paramCache.GetExprSecondName();
      const SharedString &exprTagName = paramCache.GetExprTagName();
      const SharedString *paramName = myMid->GetParamSharedName(paramIndex);
      if (!exprTagName.StringAvailable())
      {
          otherExpr->SetAlias(&exprSecondName, paramName);
      }
      else
      {
          otherExpr->SetAlias(&exprSecondName, paramName, &exprTagName);
      }

      if (!inherit) {
        // if we are not suppose to maintain the inheritance then tell the expr to
        // disinherit -- if it is not inherited this is a no-op
        // note that this really isn't necessary under the current scenarios
        // because the only call that is for mid replacement that passes false for
        // the inherit arg is when replacing the exec object in FunctionCalls
        // and since there is no inheritance on FunctionCalls, these expr will not be
        // inherited
        otherExpr->Disinherit();
      }
    }
    else {
      changeStatus = expr->Change(otherExpr->GetString());

      if (inherit) {
        if (otherExpr->IsInherited()) 
          expr->DoInheritanceBookeepingAfterClone(otherExpr);
      }
    }

  }

  return changeStatus;
}


void UTL_TMBaseExec::CopyArrayOfTags(UTL_TMBaseExec &other, int paramIndex, 
                                     int otherParamIndex)
{
  ev_ArrayOfExpr *arrayOf = paramCache.GetArrayParam(paramIndex);
  ev_ArrayOfExpr *otherArrayOf = other.paramCache.GetArrayParam(otherParamIndex);

  if (arrayOf != NULL  &&  otherArrayOf != NULL) {
    int arrLen = arrayOf->GetLen();
    int otherArrLen = otherArrayOf->GetLen();
    if (arrLen != otherArrLen) return;  // something is wrong

    for (int arrElem = 0; arrElem < otherArrLen; arrElem++) {
      const char *tagName = other.GetArrayOfGroupTagName(otherParamIndex, arrElem);
      if (tagName && tagName[0] != '\0') {
        // diana 8/1/2012 -- stopped calling SetArrayOfGroupTagName here because 
        // it sets the name for all the expr in the row but only if the tag name 
        // is different. But when we call it the first time the expr only exists 
        // in the first ArrayOf so the others can't be set. Then when we call it 
        // for the next one, it sees that the tag name is already set and 
        // doesn't do anything. So put the code here to set the tagname instead,
        int arrayOfGroupIndex = arrayOfGroupNumIndex[paramIndex];
        
        arrayOfGroupTagName.Submit(arrayOfGroupIndex, arrElem, tagName);

        // now name the arrayOf expr
        Expr *arrExpr = arrayOf->GetElement(arrElem);
        BaseSymbol *parent = GetExprParent();
        if (parent != NULL) {                
          UTL_BaseMid *myMid = GetMid();
          const SharedString *paramName = myMid->GetParamSharedName(paramIndex);
          const SharedString *sharedTagName =
            EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), tagName);
          const SharedString &exprSecondName = paramCache.GetExprSecondName();
          // We don't support a custom tag name on ArrayOf parameters (because
          // we don't support ArrayOf parameters on ResultsProcessing objects),
          // so no need to get it here.  The tag name will be the sharedTagName.
          if (exprSecondName.StringAvailable())
            arrExpr->SetAlias(&exprSecondName, paramName, sharedTagName);
          else
            arrExpr->SetAlias(paramName, sharedTagName);
        }
      }
    }
  }
}



boolean UTL_TMBaseExec::CopyArrayOfParam(UTL_TMBaseExec &other, int paramIndex, 
                                         int otherParamIndex, bool forMidReplacement, 
                                         bool inherit)
{
  if (!paramCache.ParamIsArray(paramIndex)  || 
      !other.paramCache.ParamIsArray(otherParamIndex))
    return TRUE;

  boolean changeStatus = TRUE;


  ev_ArrayOfExpr *arrayOf = paramCache.GetArrayParam(paramIndex);
  int arrayLen = arrayOf ? arrayOf->GetLen() : 0;
  ev_ArrayOfExpr *otherArrayOf = other.paramCache.GetArrayParam(otherParamIndex);
  int otherArrLen = 0;
  if (otherArrayOf != NULL) {
    otherArrLen = otherArrayOf->GetLen();
    for (int arrElem = arrayLen; arrElem < otherArrLen; arrElem++)
      // Note this will put in the new default if there is one
      AppendParamArrayElem(paramIndex);
  }

  if (arrayOf != NULL  &&  otherArrayOf != NULL) {
    for (int arrElem = 0; arrElem < otherArrLen; arrElem++) {

      // don't copy in the system defaulted values -- the new param should
      // get its own default or nothing if it doesn't have a default
      Expr *arrExpr = arrayOf->GetElement(arrElem);
      Expr *otherArrExpr = otherArrayOf->GetElement(arrElem);
      if (arrExpr != NULL  &&  otherArrExpr != NULL  &&
          !otherArrExpr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE))) {

        if (forMidReplacement) {
          // reuse the old expression, this will delete the expression that was
          // was in the cache, i.e. that is what expr is pointing to
          paramCache.ReplaceParamExpr(otherArrExpr, paramIndex, arrElem);

          // now remove expr from otherArrayOf so it doesn't get deleted when the
          // other param cache is destructed
          otherArrayOf->RemoveElement(arrElem);

          // note expr name is always restored for array-of below in tag name code

          if (!inherit) {
            // if we are not suppose to maintain the inheritance then tell the expr to
            // disinherit -- if it is not inherited this is a no-op
            // note that this really isn't necessary under the current scenarios
            // because the only call that is for mid replacement that passes false for
            // the inherit arg is when replacing the exec object in FunctionCalls
            // and since there is no inheritance on FunctionCalls, these expr will not be
            // inherited
            otherArrExpr->Disinherit();
          }
 
        }
        else {
          changeStatus = arrExpr->Change(otherArrExpr->GetString());

          if (inherit) {
            if (otherArrExpr->IsInherited()) 
              arrExpr->DoInheritanceBookeepingAfterClone(otherArrExpr);
          }
        }
      }
    }

    // copy tag names and name the arrayOf expressions
    CopyArrayOfTags(other, paramIndex, otherParamIndex);
  }

  return changeStatus;
}


void UTL_TMBaseExec::CopyParams(UTL_TMBaseExec &other, bool forMidReplacement, 
                                bool inherit, UTL_TMBaseExec *inheritedFrom)
{
  int numParams = GetNumParams();
  if (numParams < 1)
    return;

  // There are three contexts where params are copied:
  //    1. the block's exec obj is being replaced
  //    2. the test is being cloned
  //    3. the block is being copied/pasted

  UTL_BaseMid *myMid = GetMid();
  UTL_BaseMid *otherMid = other.GetMid();
  for (int myParam = 0; myParam < numParams; myParam++) {
    bool found = false;

    for (int otherParam = 0; (otherParam < other.GetNumParams()) && !found; otherParam++) {
      if (myMid->IsSameParam(myParam, *otherMid, otherParam)) {
        found = true;

        boolean changeStatus = TRUE;
        if (paramCache.ParamIsExpr(myParam) && other.paramCache.ParamIsExpr(otherParam))
          changeStatus = CopyParam(other, myParam, otherParam,
                                   forMidReplacement, inherit);
        else
          changeStatus = CopyArrayOfParam(other, myParam, otherParam,
                                          forMidReplacement, inherit);

        // if change failed, the user just got a parse error
        // tell the user which arg didn't parse
        // we don't do this at load time because the expr parse errors are suppressed
        extern int ev_i_am_object_mgr;
        if (changeStatus == FALSE  &&  ev_i_am_object_mgr == 0) {
          BaseSymbol *parent = parentPtr.dref();
          ev_type pType = parent->GetType();

          const char *blockName = "";
          if (pType == EV_UTEST) {
            UTL_UTest *test = (UTL_UTest*)parent;
            int bIndex = test->GetBlockIndexFromLookupId(paramCache.exprParentLookupId);
            UUT_Block *block = test->GetBlock(bIndex);
            if (block != NULL)
              blockName = block->GetTitle();
          }

          EV_String msg;
          msg.sprintf("The previous error message was about the expression for "
                      "the argument named %s in %s%s%s %s", 
                      GetParamName(myParam),
                      (pType == EV_UTEST) ? "Block " : "",
                      blockName,
                      (pType == EV_FUNCTION_CALL ? "FunctionCall" : " in TestGroup"),
                      parent->GetDisplayName());
          tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, msg.getString());
        }

      } // end IsSameParam
    } // end iteration of other params

    // if we didn't find it and we are suppose to maintain inheritance, and we were
    // passed who we inherit from, then we need to inherit this expr
    if (!found && inherit) {
      if (inheritedFrom != NULL) {
        UTL_BaseMid *inheritedFromMid = inheritedFrom->GetMid();

        // make sure the parameter at the index of myParam in who we inherit from is
        // the same name/type, etc as me -- if we are dropping in a different exec
        // object, then we could have very different params at this location
        if (myMid->IsSameParam(myParam, *inheritedFromMid, myParam))
          paramCache.Inherit(inheritedFrom->paramCache, *myMid, arrayOfGroupTagName, myParam);
      }

      // now if we are here because we are reloading libraries, then anything that
      // inherits from this that was loaded first did not have this expr to inherit
      // from -- find them and hook up the inheritance
      BaseSymbol *parent = parentPtr.dref();

      // we only need to do this for if the param is and Expr because new array-ofs
      // won't have any expr in them yet
      if (parent != NULL  &&  parent->GetType() == EV_UTEST  && 
          paramCache.ParamIsExpr(myParam) ) {
        UTL_UTest *test = (UTL_UTest*)parent;
        int numInheritsFromParent = test->NumInheritsFromMe();
        for (int i = 0; i < numInheritsFromParent; i++) {
          UTL_UTest *inheritsFromMe = (UTL_UTest*)(test->GetInheritsFromMe(i));
          int bIndex = test->GetBlockIndexFromLookupId(paramCache.exprParentLookupId);
          UUT_Block *inheritedBlock = inheritsFromMe->GetBlock(bIndex);
          if (inheritedBlock != NULL) {
            UTL_BaseMid *inheritedMid = inheritedBlock->GetExecObject();
            if (inheritedMid != NULL &&
                myMid->IsSameParam(myParam, *inheritedMid, myParam)) {
              Expr *param = paramCache.GetExprParam(myParam);
              Expr *inheritedParam = inheritedBlock->GetArg(myParam);
              if (param != NULL  &&  inheritedParam != NULL)
                inheritedParam->Inherit(param);
            }
          }
        }
      }
    }
  } // end iteration of my params

  // Now go through the loop and search for new array-of params. There won't be any
  // expressions to copy in but if the array-of was added to an existing group, 
  // then we need to make the array-of length match that of the group
  for (int myParam = 0; myParam < numParams; myParam++) {
    bool found = false;
    for (int otherParam = 0; (otherParam < other.GetNumParams()) && !found; otherParam++) {
      if (myMid->IsSameParam(myParam, *otherMid, otherParam)) 
          found = true;
    }
    if (!found) {  // new param 
      // Check if myArrayOf belong in any array-of group.
      // if so, then get the max num elements of myArrayOf group's array-of
      int groupIndex = -1, indexInGroup = -1, begIndex = -1, endIndex = -1;
      if (FindArrayOfGroupBoundaries(myParam, groupIndex, indexInGroup, 
                                    begIndex, endIndex) == true) {
        if (groupIndex != -1) {
          int maxLen = GetMaxDataRowsInGroup(groupIndex) - 1;
          for (int arrElem = 0; arrElem < maxLen; arrElem++) {
            // Always make the new expr -- this will put in the new default if
            // there is one, otherwise it will be an empty expression
            AppendParamArrayElem(myParam);
          }
        }
      }
    }
  }
}

void UTL_TMBaseExec::Disinherit()
{
  UTL_BaseMid *mid = midPtr.dref();
  if (mid != NULL) 
    paramCache.Disinherit();
}


void UTL_TMBaseExec::Inherit(UTL_TMBaseExec &inheritFrom, int whichArg)
{
  UTL_BaseMid *mid = midPtr.dref();
  if (mid != NULL) {
    paramCache.Inherit(inheritFrom.paramCache, *mid, arrayOfGroupTagName, whichArg);

    // copy the array-of tags
    int startIndex = 0;
    int stopIndex = GetNumParams() - 1;
    if (whichArg >= 0) {
      startIndex = whichArg;
      stopIndex = whichArg;
    }

    for (int i = startIndex; i <= stopIndex; i++) {
      CopyArrayOfTags(inheritFrom, i, i);
    }
  }
}


void UTL_TMBaseExec::MakeLocal()
{
  paramCache.MakeLocal();
}


void UTL_TMBaseExec::MakeLocal(int which)
{
  paramCache.MakeLocal(which);
}


int UTL_TMBaseExec::GetParamArrayLen(int which) const
{
  int len = -1;
  UTL_BaseMid *mid = midPtr.dref();
  len = paramCache.GetParamArrayLen(which, mid);

  return len;
}


int UTL_TMBaseExec::GetMaxDataRowsInGroup(int whichGroup, 
                                          const UUT_ParamDisplayIfArray *displayIfArray) const
{
  int numDataRows = 0;

  UTL_BaseMid *mid = GetMid();
  if (mid != NULL) {
    int numParamsInGroup = mid->GetNumParamsInGroup(whichGroup);
    if (numParamsInGroup > 0) {
      // we have a valid group and all groups have at least one data row
      numDataRows = 1;

      bool haveNoParamsDisplayed = true;

      for (int i = 0; i < numParamsInGroup; i++) {
        bool paramIsDisplayed = true;
        int pIndex = mid->GetGroupParamIndex(whichGroup, i);

        // if we were passed a displayIfArray and the param is not displayed then we
        // don't count its rows -- this was added for SPR142138 to fix problem adding 
        // rows to an array-of if groups before it were completely display-if'd off
        if (displayIfArray != NULL  &&  !(*displayIfArray)[pIndex].IsNull()) {
          paramIsDisplayed = (*displayIfArray)[pIndex]->DisplayParam();
          if (paramIsDisplayed)
            // there is at least one param displayed
            haveNoParamsDisplayed = false;
        }
        else
          // since there was no display-if for this parameter it is displayed
          // so there is at least one param displayed
          haveNoParamsDisplayed = false;

        int arrLen = GetParamArrayLen(pIndex);
        if (paramIsDisplayed  &&  arrLen >= numDataRows)
          numDataRows = arrLen + 1;   // extra blank row
      }

      // if we were passed a displayIfArray and none are displayed, return 0
      if (displayIfArray != NULL  &&  haveNoParamsDisplayed)
        numDataRows = 0;
    }
  }
  
  return numDataRows;
}

// Return the number of arrayOf groups for this param group
int UTL_TMBaseExec::GetNumArrayOfGroupForParamGroup(int groupIndex)
{
  UTL_BaseMid *mid = GetMid();
  if (!mid) 
    return 0;
  int numGroup = 0;
  if (groupIndex >= 0 && groupIndex < mid->GetNumParamGroups()) {
    numGroup = numArrayOfGroupPerParamGroup[groupIndex];
  }
  return numGroup;
}

bool UTL_TMBaseExec::BuildArrayOfGroupBoundaryIndex()
{
  UTL_BaseMid *mid = GetMid();
  if (!mid)
     return false;

  // if array-of group index has been built in the mid, 
  // then we don't make those calls again in the loop below
  bool doMidParts = (mid->HasArrayOfGroupIndexBeenBuilt() == false);

  // Initialize numArrayOfGroup
  int numArrayOfGroup = 0;

  // Loop through Group
  for (int groupIndex = 0; groupIndex < mid->GetNumParamGroups(); groupIndex++) {
    int numParamsInGroup = mid->GetNumParamsInGroup(groupIndex);
    int begIndex, endIndex;
    begIndex = -1;
    endIndex = -1;

    // Init begIndex and endIndex to -1
    if (doMidParts) mid->InitArrayOfGroupBoundaryIndex(groupIndex);
    numArrayOfGroupPerParamGroup[groupIndex] = 0;

    // Loop through all params in group
    for (int paramIndex = 0; paramIndex < numParamsInGroup; ) {
      // If param is an array of continue to find out the group of this arrayof belongs to
      if (paramCache.ParamIsArray(mid->GetGroupParamIndex(groupIndex, paramIndex))) {
         begIndex = paramIndex;
         endIndex = paramIndex;

         for (int end = paramIndex + 1; 
              end < numParamsInGroup && 
                paramCache.ParamIsArray(mid->GetGroupParamIndex(groupIndex, end));  end++)
            endIndex = end;
         // Now record back the data for all arrayof params from start to end of this group
         for (paramIndex = begIndex; paramIndex <= endIndex; paramIndex++) {
           if (doMidParts)
             mid->AddArrayOfGroupIndex(groupIndex, paramIndex, begIndex, endIndex);

            // Init arrayofGroup index number for all params associate with this arrayof group
            arrayOfGroupNumIndex[mid->GetGroupParamIndex(groupIndex, paramIndex)] = numArrayOfGroup;
         }
         // Update number of arrayofGroup count
         numArrayOfGroup++;
         numArrayOfGroupPerParamGroup[groupIndex]++;

      } else paramIndex++;
    }
  }
  if (doMidParts) mid->UpdateArrayOfGroupIndexFlag();
  return true;

}




bool UTL_TMBaseExec::FindArrayOfGroupBoundaries(const char *paramName, int &groupIndex, 
                                                int &indexInGroup, int &begIndex, 
                                                int &endIndex) const
{
  bool status = false;
  int paramIndex = GetParamIndex(paramName);
 
  status = FindArrayOfGroupBoundaries(paramIndex, groupIndex, indexInGroup, 
                                        begIndex, endIndex);

  return status;
}


bool UTL_TMBaseExec::FindArrayOfGroupBoundaries(int paramIndex, int &groupIndex, 
                                                int &indexInGroup, int &begIndex, 
                                                int &endIndex) const
{
  bool status = false;

  if (paramIndex >= 0  &&  paramIndex < GetNumParams()  && 
      paramCache.ParamIsArray(paramIndex)) {
    groupIndex = indexInGroup = begIndex = endIndex = -1;
    int whichGroup, whichParam;
    UTL_BaseMid *mid = GetMid();
    if (mid != NULL) {
      status = mid->ParamIndexToGroup(paramIndex, whichGroup, whichParam);
      if (status && whichGroup >= 0 && whichParam >= 0) {
        groupIndex = whichGroup;
        indexInGroup = whichParam;
        status = mid->GetArrayOfGroupIndex(whichGroup, whichParam, begIndex, endIndex);
      }
    }
  }

  return status;
}


// Set name tag for the array-of argument given paramIndex and arrayOfIndex
bool UTL_TMBaseExec::SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex, const char *name)
{
  bool status = false;

  // diana, SPR132990 - this code (which I did not do the initial implementation for), 
  // was only setting the expr alias for the first array-of parameter in the array-of group
  // and it was not setting it for FunctionCall.  I completely reworked this code
  // when I fixed it for this SPR. Also note that there is no reason to be storing
  // the tag name on a per array-of basis because all the rows across a given group
  // have the same name, but I am not going to change that now.
  if ((paramIndex >= 0) && (arrayOfIndex >= 0)) {

    int whichParamGroup = -1;    // the parameter group index
    int pIndexInParamGroup = -1; // the param index relative to param group
    int begParamIndex = -1;      // index of first param in array-of group
    int endParamIndex = -1;      // index of last param in array-of group

    // find beginning and end of the array-of group relative to the parameter group
    // returns false if paramIndex is not the index of a param in an arr-of group
    status = FindArrayOfGroupBoundaries(paramIndex, whichParamGroup,
                                        pIndexInParamGroup, begParamIndex, endParamIndex);

    UTL_BaseMid *mid = GetMid();

    // I don't think it's possible for the mid to be null but it check anyway
    if (status && mid != NULL && whichParamGroup >= 0 && 
        begParamIndex >= 0  &&  endParamIndex >= 0) {

      // set the name in our table
      int arrayOfGroupIndex = arrayOfGroupNumIndex[paramIndex];
      if (name == NULL || *name == '\0')
        // clear the name
        arrayOfGroupTagName.Clear(arrayOfGroupIndex, arrayOfIndex);
      else {
        // go through all elements in this arrayof group to see if this name is already used
        int numArrayRows = GetParamArrayLen(paramIndex);
        for (int j = 0; j < numArrayRows; j++) {
          const char *tempNameTag =  arrayOfGroupTagName.Get(arrayOfGroupIndex, j);
          if (tempNameTag && (strcmp(name, tempNameTag) == 0)) {
            // if this is the same index, then there is nothing to do
            // otherwise it is an error
            if (j == arrayOfIndex)
              return true;
            else {
              EV_String msg;
              msg.sprintf("%s%s%s",
                          "Error in Tag Name:\nThere is already a tag named ",
                          name, " in this ArrayOf group.");
              tr_error_handler(EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0,
                               __FILE__, __LINE__, msg.getString());
              return false;
            }
          }
        }
        // Set the new name 
        if(status)
          arrayOfGroupTagName.Submit(arrayOfGroupIndex, arrayOfIndex, name);

      }

      // Make sure we have an expr parent -- I think we always
      // have to have an expr parent but make sure because if we don't then the expr
      // does not have its ExprTable to put names in.
      BaseSymbol *parent = GetExprParent();
      if (parent == NULL)
        return status;

      // now set the expr alias for this row in every parameter in this array-of group
      for (int pIndexInGroup = begParamIndex; pIndexInGroup <= endParamIndex; pIndexInGroup++) {

        // Get actual param index. We were passed in one whose name is being set, but 
        // there is no guarantee that the consequtive params in the array group are
        // consequtive in actual param index. This will be true for functions but not 
        // necessarily for test methods
        int pIndex = mid->GetGroupParamIndex(whichParamGroup, pIndexInGroup);

        ev_ArrayOfExpr *paramArray = paramCache.GetArrayParam(pIndex);
        Expr *paramExpr =  paramArray->GetElement(arrayOfIndex);

        if (paramExpr != NULL) { // should never be null, but check it

          // Always remove the last alias because even if this is the first time
          // the tag name is being set, when we created the expr with a parent, an
          // entry was put in the expr table that is just the parent name. So this
          // will clear that the first time we name the tag.
          paramExpr->RemoveLastAlias();

          // Name the expression -- we should have the exprSecondName if the
          // parent is a UTest because that is the block name. For FunctionCall we
          // don't have it. But don't worry about that -- use it if we have it,
          // otherwise don't.
          if (name && *name != '\0') {
            const SharedString *paramName = mid->GetParamSharedName(pIndex);
            const SharedString *tagName =
              EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), name);
            const SharedString &exprSecondName = paramCache.GetExprSecondName();
            // We don't support a custom tag name on ArrayOf parameters (because
            // we don't support ArrayOf parameters on ResultsProcessing objects),
            // so no need to get it here.  The tag name will be the ArrayOf
            // tag name.
            if (exprSecondName.StringAvailable())
              paramExpr->SetAlias(&exprSecondName, paramName, tagName);
            else
              paramExpr->SetAlias(paramName, tagName);
          }
        }
      }
      status = true;
    }
  }

  return status;
}

// Set/Get name tag for the array-of argument given paramIndex and arrayOfIndex
bool UTL_TMBaseExec::InsertArrayOfGroupTagName(int paramIndex, int arrayOfIndex)
{
  bool status = true;
  // validate input parameters
  if ((paramIndex >= 0) && (arrayOfIndex >= 0)) {
    // Go through all params in this param group, check for the matching array of group,
    // then for the matching group, insert new empty tagname at the array of index and
    // push all other name down 1 element
    int whichGroup, whichParam;
    UTL_BaseMid *mid = GetMid();
    if (mid != NULL) {
       status = mid->ParamIndexToGroup(paramIndex, whichGroup, whichParam);
       if ((status == true) && (whichGroup != -1) && (whichParam != -1)) {
          int numParamsInGroup = mid->GetNumParamsInGroup(whichGroup);
          for (int i = 0; i < numParamsInGroup; i++) {
             int pIndex = mid->GetGroupParamIndex(whichGroup, i);
             // is this the same arrayofGroup 
             if (arrayOfGroupNumIndex[paramIndex] == arrayOfGroupNumIndex[pIndex]) {
                // Move all tagname from arrayOfIndex down 1
                for (int j = GetParamArrayLen(pIndex); j > arrayOfIndex; j--) {
                    const char *tempNameTag =  arrayOfGroupTagName.Get(arrayOfGroupNumIndex[pIndex], j-1);
                    arrayOfGroupTagName.Submit(arrayOfGroupNumIndex[paramIndex], j, tempNameTag);
                }
                // Fill in blank tagname for new arrayof element
                arrayOfGroupTagName.Submit(arrayOfGroupNumIndex[paramIndex], arrayOfIndex, "");
                return true;
             }
          }
       }
    }
  }
  return false;

}

bool UTL_TMBaseExec::DeleteArrayOfGroupTagName(int paramIndex, int arrayOfIndex)
{
  bool status = true;
  // validate input parameters
  if ((paramIndex >= 0) && (arrayOfIndex >= 0)) {
    // Go through all params in this param group, check for the matching array of group,
    // then for the matching group, insert new empty tagname at the array of index and
    // push all other name down 1 element
    int whichGroup, whichParam;
    UTL_BaseMid *mid = GetMid();
    if (mid != NULL) {
       status = mid->ParamIndexToGroup(paramIndex, whichGroup, whichParam);
       if ((status == true) && (whichGroup != -1) && (whichParam != -1)) {
          int numParamsInGroup = mid->GetNumParamsInGroup(whichGroup);
          for (int i = 0; i < numParamsInGroup; i++) {
             int pIndex = mid->GetGroupParamIndex(whichGroup, i);
             // is this the same arrayofGroup 
             if (arrayOfGroupNumIndex[paramIndex] == arrayOfGroupNumIndex[pIndex]) {
                // Move all tagname from arrayOfIndex up 1
                for (int j = arrayOfIndex; j < GetParamArrayLen(pIndex); j++) {
                    const char *tempNameTag =  arrayOfGroupTagName.Get(arrayOfGroupNumIndex[pIndex], j+1);
                    arrayOfGroupTagName.Submit(arrayOfGroupNumIndex[paramIndex], j, tempNameTag);
                }
                // Fill in blank tagname for last (now empty) arrayof element
                arrayOfGroupTagName.Submit(arrayOfGroupNumIndex[paramIndex],
                                           GetParamArrayLen(pIndex), "");
                return true;
             }
          }
       }
    }
  }
  return false;

}


const char *UTL_TMBaseExec::GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const
{
  const char *nameTag = NULL;
  // Check if paramIndex is a arrayOf param
  if (paramCache.ParamIsArray(paramIndex) && paramIndex >= 0 && arrayOfIndex >= 0) 
     nameTag = arrayOfGroupTagName.Get(arrayOfGroupNumIndex[paramIndex], arrayOfIndex);
 
  return nameTag;

}

bool UTL_TMBaseExec::PreSizeArray(int which, int newSize)
{
  bool status = false;

  UTL_BaseMid *mid = midPtr.dref();
  if (mid != NULL) {
    int arrayOfGroupIndex = arrayOfGroupNumIndex[which];
    status = paramCache.PreSizeArray(which, newSize, *mid,
                                     arrayOfGroupTagName[arrayOfGroupIndex]);
  }

  return status;
}


void UTL_TMBaseExec::AppendParamArrayElem(int paramIndex)
{
  int len = GetParamArrayLen(paramIndex);
  InsertParamArrayElem(paramIndex, len);
}


void UTL_TMBaseExec::InsertParamArrayElem(int paramIndex, int arrayIndex)
{
  UTL_BaseMid *mid = midPtr.dref();
  if (mid != NULL) {
    paramCache.InsertParamArrayElem(paramIndex, arrayIndex, *mid,
      GetArrayOfGroupTagName(paramIndex, arrayIndex));
  }
}


bool UTL_TMBaseExec::DeleteParamArrayElem(int paramIndex, int arrayIndex)
{
  bool stat = paramCache.DeleteParamArrayElem(paramIndex, arrayIndex);
  return stat;
}


const ExprType& UTL_TMBaseExec::GetReturnType() const
{
  SetVPtr();
  return GetReturnType__vtl();
}

const ExprType& UTL_TMBaseExec::GetReturnType__vtl() const
{
  return ExprType::NIL;
}


 
const BasicVar& UTL_TMBaseExec::GetReturnValue() const
{
  const BasicVar *pCache = paramCache.GetCache();
  if (pCache != NULL)
    return pCache[0];

  return UTL_VOID;
}


void UTL_TMBaseExec::JamReturnValue(Expr *valueExpr) const
{
  SetVPtr();
  JamReturnValue__vtl(valueExpr, EV_CURTP->GetActiveSites());
}


void UTL_TMBaseExec::JamReturnValue(Expr *valueExpr, const ev_SiteInfo &sites) const
{
  SetVPtr();
  JamReturnValue__vtl(valueExpr, sites);
}


void UTL_TMBaseExec::JamReturnValue__vtl(Expr *valueExpr, const ev_SiteInfo &sites) const
{
  if (valueExpr == NULL ||
      ! valueExpr->IsStatusFlagSet(OUTPUT_EXPR)  ||  
      ! valueExpr->IsStatusFlagSet(HAS_POUND)) 
    return;

#ifdef PHASE_EXEC_LIB
  // if this flag is set, then reset it after we change the value
  bool isSystemDefault = 
    valueExpr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

  BasicVarToOutputExpr(GetReturnValue(), *valueExpr, sites, 
                       retTypeIsPlainBasicVar);

  // Jam resets the SYSTEM_DEFAULTED_VALUE status flag, so if it was set before then
  // restore it so that it will not erroneously get saved in the ascii 
  if (isSystemDefault)
    valueExpr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
#endif
}

void UTL_TMBaseExec::JamResult(Expr *resultExpr, const ev_SiteInfo &sites) const
{
  SetVPtr();
  JamResult__vtl(resultExpr, sites); 
}


void UTL_TMBaseExec::JamResult__vtl(Expr *, const ev_SiteInfo &sites) const
{
  // only have result expr in TMFamily
}



void UTL_TMBaseExec::SetReturnValue(const BasicVar &retVal, bool isPlainBasicVar)
{
  BasicVar *pCache = paramCache.GetCache();
  if (pCache != NULL) {
    pCache[0] = retVal;
    retTypeIsPlainBasicVar = isPlainBasicVar;
  }
}


void UTL_TMBaseExec::ClearReturnValue()
{
  BasicVar *pCache = paramCache.GetCache();
  if (pCache != NULL)
    pCache[0].Clear();
}


BasicVar *UTL_TMBaseExec::GetParamArray()
{
  BasicVar *paramStart = NULL;

  BasicVar *pCache = paramCache.GetCache();
  if (pCache != NULL)
    paramStart = &(pCache[1]);

  return paramStart;
}


bool UTL_TMBaseExec::LoadParamCache(bool clearOutputs)
{
  // if this is NULL, something is wrong
  UTL_BaseMid *mid = GetMid();
  if (mid == NULL) return false;

  // I need an error manager or else we will not get parse errors from Yacc
  ErrorMgmt errorMgmt("LoadParamCache");

  // the second is so we know whose parameters we are loading
  Region_Timer rt("UTL_TMBaseExec::LoadParamCache", __FILE__, __LINE__, GetExprParent());
  Region_Timer rt1(GetName(), __FILE__, __LINE__, GetExprParent());

  bool status = paramCache.LoadCache(*mid, ForceTranslation, clearOutputs);
  
  return status;
}



bool UTL_TMBaseExec::UnloadParamCache()
{
  // if this is NULL, something is wrong
  UTL_BaseMid *mid = GetMid();
  if (mid == NULL) return false;

  // I need an error manager or else we will not get parse errors from Yacc
  ErrorMgmt errorMgmt("UnloadParamCache");

  // the second is so we know whose parameters we are unloading
  Region_Timer rt("UTL_TMBaseExec::UnloadParamCache", __FILE__, __LINE__, GetExprParent());
  Region_Timer rt1(GetName(), __FILE__, __LINE__, GetExprParent());

  bool status = paramCache.UnloadCache(*mid);

  return status;
}


bool UTL_TMBaseExec::HasRTVParameters(int blockNum) const
{
  bool status = false;

  // first see if the enabled expr is RTV, if it is we don't need to go through the
  // loop below
  BaseSymbol *parent = GetExecParent();
  if (parent != NULL  &&  parent->GetType() == EV_UTEST) {
    UTL_UTest *utest = (UTL_UTest *)parent;
    UUT_Block *block = utest->GetBlock(blockNum);
    if (block != NULL  &&  block->EnableExprIsRTV())
      status = true;
  }

  int numParams = GetNumParams();
  for (int i = 0; i < numParams  &&  !status; i++) {
    if (GetParamDirection(i) == UTL_MidData::INPUT) {
      if (paramCache.ParamIsExpr(i)) {
        Expr *param = paramCache.GetExprParam(i);
        if (param != NULL) 
          status = param->IsRunTimeVariant(TRUE);
      }
      else if (paramCache.ParamIsArray(i)) {
        ev_ArrayOfExpr *exprArray = paramCache.GetArrayParam(i);
        if (exprArray != NULL) {
          int exprArrLen = exprArray->GetLen();
          for (int exprIndex = 0; ((exprIndex < exprArrLen)  &&  !status); exprIndex++) {
            Expr *expr = exprArray->GetElement(exprIndex);
            if (expr != NULL)
              status = expr->IsRunTimeVariant(TRUE);
          }
        }
      }
    }
  }

#if defined(PHASE_EXEC_LIB)

  if (parent != NULL  &&  parent->GetType() == EV_UTEST) {
    UTL_UTest *utest = (UTL_UTest *)parent;
    EVO_FlowNode *fn = utest->GetTestGroupFlowNode();
    if (fn != NULL  &&  fn->IsSpecCatRunTimeVariant())
      status = true;
  }

#endif

  return status;
}


bool UTL_TMBaseExec::NeedsInitialized(int blockNumber) const
{
  SetVPtr();
  return NeedsInitialized__vtl(blockNumber);
}


bool UTL_TMBaseExec::NeedsParamCheck(int blockNumber) const
{
  SetVPtr();
  return NeedsParamCheck__vtl(blockNumber);
}


bool UTL_TMBaseExec::ExecInitialize(int blockNum, bool force)
{
  UTL_BaseMid *mid = GetMid();
  bool clearOutputs = !(mid && mid->GetIsSureTest());
  LoadParamCache(clearOutputs);

  SetVPtr();
  bool status = ExecInitialize__vtl(blockNum, force);

  // SPR145506, force is only true for initialize if this was called from the tool
  // if we are being called from the tool, then unload the parameters
  if (force)
    UnloadParamCache();

  return status;
}


bool UTL_TMBaseExec::ExecParamCheck(int blockNum, bool force, bool isBeingCalledFromTool)
{
  UTL_BaseMid *mid = GetMid();
  bool clearOutputs = !(mid && mid->GetIsSureTest());
  LoadParamCache(clearOutputs);

  SetVPtr();
  bool status = ExecParamCheck__vtl(blockNum, force, isBeingCalledFromTool);

  // SPR145506, if we are being called from the tool, then unload the parameters
  if (isBeingCalledFromTool)
    UnloadParamCache();

  return status;
}


bool UTL_TMBaseExec::ExecPrepareOnLoad(int blockNum)
{
  LoadParamCache();

  SetVPtr();
  return ExecPrepareOnLoad__vtl(blockNum);
}


bool UTL_TMBaseExec::ExecPrepareOnDemand(int blockNum)
{
  LoadParamCache();

  SetVPtr();
  return ExecPrepareOnDemand__vtl(blockNum);
}

void UTL_TMBaseExec::Execute(int blockNum)
{
  UTL_BaseMid *mid = GetMid();
  bool clearOutputs = !(mid && mid->GetIsSureTest());
  LoadParamCache(clearOutputs);

  SetVPtr();
  Execute__vtl(blockNum);

  UnloadParamCache();
}


void UTL_TMBaseExec::ExecutePhase(ev_BlockExecInfo &execInfo)
{
  if (execInfo.FirstPhase())
    LoadParamCache();

  SetVPtr();
  
  if (execInfo.PhaseNumber == 0)
    Execute__vtl(execInfo.BlockIndex);
  else
    ExecutePhase__vtl(execInfo);

  // I'm relying on LastPhase to both be true when PhaseNumber is 0
  if (execInfo.LastPhase)
    UnloadParamCache();
}


void UTL_TMBaseExec::ExecutePhase__vtl(ev_BlockExecInfo &execInfo)
{
  // If we are here, the subclass, e.g. Functions, did not implement
  // ExecutePhase__vtl because it is not relevant.
  // Just call Execute.
  Execute__vtl(execInfo.BlockIndex);
}


int UTL_TMBaseExec::GetNumPhases() const
{
  SetVPtr();
  return GetNumPhases__vtl();
}


int UTL_TMBaseExec::GetNumPhases__vtl() const
{
  return 0;
}


void UTL_TMBaseExec::CallErrorHandler(int blockNum, EVO_FlowNode *flowNode)
{
  SetVPtr();
  CallErrorHandler__vtl(blockNum, flowNode);
}


void UTL_TMBaseExec::CallErrorHandler__vtl(int, EVO_FlowNode *)
{
}


StringS UTL_TMBaseExec::TranslateArgs(const string &str)
{
  SetVPtr();
  return TranslateArgs__vtl(str);
}


StringS UTL_TMBaseExec::TranslateArgs__vtl(const string &)
{
  return UTL_VOID;
}


void UTL_TMBaseExec::DebugDump(FILE* file, int indent) const
{
  SetVPtr();
  DebugDump__vtl(file, indent);
}


void UTL_TMBaseExec::DebugDump__vtl(FILE* file, int indent) const
{
  UTL_BaseMid *mid = GetMid();
  fprintf(file, "%sBegin Block execution object", BaseSharedObject::Indent(indent));

  if (mid == NULL) {
    fprintf(file, "has no mid.\n");
    return;
  }
  int numGroups = mid->GetNumParamGroups();
  fprintf(file, ", mid %s has %d parameters in %d groups:\n", mid->GetFullName(),
          GetNumParams(), numGroups);

  for (int group = 0; group < numGroups; group ++) {
    fprintf(file, "%sGroup '%s' (includes %d array-of group):\n", BaseSharedObject::Indent(indent+1),
            mid->GetParamGroupName(group), numArrayOfGroupPerParamGroup[group]);
    int numParamsInGroup = mid->GetNumParamsInGroup(group);
    for (int arg = 0; arg < numParamsInGroup; arg++) {
      // get the actual param index from the group
      int pIndex = mid->GetGroupParamIndex(group, arg);
      const char *nm = GetParamName(pIndex);
      ExprType parType = GetParamType(pIndex);
      fprintf(file, "%s%s: type =  %s, dir = %s, value ", 
              BaseSharedObject::Indent(indent+2), nm,
              ((parType != NULL) ? parType.PrintType() : "NULL"),
              UTL_MidData::ParamDirToString(GetParamDirection(pIndex)));
      if (paramCache.ParamIsExpr(pIndex))
        DebugDumpExpr(file, paramCache.GetExprParam(pIndex));
      else if (paramCache.ParamIsArray(pIndex))
          DebugDumpArrayOf(file, indent+3, 
                           paramCache.GetArrayParam(pIndex),
                           pIndex);
    }
  }
  // dnguyen_UTL125834
  fprintf(file, "%sEnd Group dump\n", BaseSharedObject::Indent(indent+1));

  int numAOGN = arrayOfGroupNumIndex.LargestDefined() + 1;
  fprintf(file, "%sarrayOfGroupNumIndex has %d elements:\n", BaseSharedObject::Indent(indent+1),
          numAOGN);
  for (int i = 0; i < numAOGN; i++) {
    fprintf(file, "%sarrayOfGroupNumIndex[%d] = %d\n", BaseSharedObject::Indent(indent+2),
            i, arrayOfGroupNumIndex[i]);
  }

  fprintf(file, "%stype = %s\n", BaseSharedObject::Indent(indent+1), ((type == 0) ? "TM_FAMILY_EXEC" : "FUNCTION_EXEC"));
  fprintf(file, "%sexprParentLoopupId = %d\n", BaseSharedObject::Indent(indent+1), paramCache.exprParentLookupId);
  fprintf(file, "%sforceTranslation = %s\n", BaseSharedObject::Indent(indent+1), BooleanName(GetForceTranslation()));
  fprintf(file, "%sEnd of Block execution object dump\n", BaseSharedObject::Indent(indent));
}


void UTL_TMBaseExec::DebugDumpExpr(FILE* file, Expr *expr) const
{
  if (expr == NULL)
    fprintf(file, "is NULL\n");
  else
    fprintf(file, "= %s (%s)\n", expr->GetValue(NATURAL_FORMAT), expr->to_cmd_line());
}


void UTL_TMBaseExec::DebugDumpArrayOf(FILE* file, int indent, 
                                      ev_ArrayOfExpr *exprArray, int pIndex) const
{
  if (exprArray == NULL)
    fprintf(file, "is NULL\n");
  else {
    fprintf(file, "is an array-of: \n");
    int grpIdx = -1; 
    int idxInGrp = -1;
    int begIdx = -1;
    int endIdx = -1;
    FindArrayOfGroupBoundaries(pIndex, grpIdx, idxInGrp, begIdx, endIdx);
    fprintf(file, "%sparamIdx = %d grpIdx = %d idxInGrp = %d begIdx = %d endIdx = %d\n",
            BaseSharedObject::Indent(indent),
            pIndex, grpIdx, idxInGrp, begIdx, endIdx);

    int exprArrLen = exprArray->GetLen();
    for (int exprIndex = 0; exprIndex < exprArrLen; exprIndex++) {
      const char *tagname = GetArrayOfGroupTagName(pIndex, exprIndex);
      Expr *expr = exprArray->GetElement(exprIndex);
      if (expr == NULL)
        fprintf(file, "%stagName[%d] = %s, value is NULL\n",
                BaseSharedObject::Indent(indent), exprIndex, 
                (tagname == NULL) ? "NULL" : tagname);
      else
        fprintf(file, "%stagName[%d] = %s, value = %s (%s)\n",
                BaseSharedObject::Indent(indent), exprIndex, 
                (tagname == NULL) ? "NULL" : tagname, 
                expr->GetValue(NATURAL_FORMAT), expr->to_cmd_line());
    }
    fprintf(file, "\n");
  }
}

/////////////////////////////////////////////////////////////////////////////////
//
//                        class UTL_TMFamilyExec
//
/////////////////////////////////////////////////////////////////////////////////
BasicVar *UTL_TMFamilyExec::NoTestResult = NULL;

UTL_TMFamilyExec::UTL_TMFamilyExec(BaseSymbol &parent, UTL_TMFamily &family, 
                                   int exprParentId, const SharedString *argSubName)
  : UTL_TMBaseExec(parent, family, exprParentId, argSubName, TM_FAMILY_EXEC),
    numPhases(family.GetNumPhases()),
    actionResult(NULL)
{
}


UTL_TMFamilyExec::~UTL_TMFamilyExec()
{
#ifdef PHASE_EXEC_LIB
  // WARNING -- POTENTIAL MEMORY LEAK
  // See corresponding comment in ~UTL_TMBaseExec
  if (actionResult != NULL) 
    delete actionResult;
#endif
}


const ExprType& UTL_TMFamilyExec::GetReturnType__vtl() const
{
  UTL_BaseMid *mid = GetMid();
  UTL_TMFamily *tmMid = (UTL_TMFamily*)mid;
  if (tmMid != NULL)
    return tmMid->GetReturnType();
  else
    return ExprType::NIL;
}


void UTL_TMFamilyExec::LoadParamsIntoExecObj(int blockNum)
{
  // this is called from UUT_Block::LoadParamsIntoExecObj which is called explicitly
  // from Margin, Search and Plot -- do not clear outputs when called this way
  // because that happens from the user's code and we only want to clear the outputs
  // when we first enter their code
  LoadParamCache(false);

  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL)
    LoadParamsIntoFamily(tmFamily, false);  // false == same comment as above
#endif
}


int UTL_TMFamilyExec::FindParamIndex(int blockNum, const UTL::BasicVar &param) const
{
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    int num = tmFamily->GetNumParameters();
    for (int idx = 0; idx < num; ++idx) {
      if (&tmFamily->GetParameterValue(idx) == &param)
        return idx;
    }
  }
#endif

  return -1;
}


int UTL_TMFamilyExec::FindParamIndex(int blockNum, const UTL::Object &param) const
{
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    int num = tmFamily->GetNumParameters();
    for (int idx = 0; idx < num; ++idx) {
      if (&tmFamily->GetParameterObject(idx) == &param)
        return idx;
    }
  }
#endif

  return -1;
}

UTL::EnumM<TM_RESULT> UTL_TMFamilyExec::GetRowResult(int blockNum, int row) // SureTest only
{
#ifdef PHASE_EXEC_LIB
    UTL_BaseMid *mid = GetMid();
    if (mid && mid->GetIsSureTest())
    {
        SureTestFamily *stFamily = dynamic_cast<SureTestFamily*>(GetActiveFamily(blockNum));
        if (stFamily)
            return stFamily->GetRowResult(row);
    }
#endif
    return TM_NOTEST;
}

void UTL_TMFamilyExec::UnloadParams(int blockNum) // SureTest only
{
    TMFamily *tmFamily = GetActiveFamily(blockNum);
    UnloadParamsFromFamily(tmFamily);
    UnloadParamCache();
}

void UTL_TMFamilyExec::ExecuteBlock(int blockNum, BoolS IsShmoo) // SureTest only
{
#if PHASE_EXEC_LIB
    class Raii
    {
    public:
        Raii(SureTestFamily *stFamily, bool IsShmoo) : stFamily(stFamily) { 
            stFamily->SetIsShmoo(IsShmoo);
        }
        ~Raii() {}
        SureTestFamily *stFamily;
    };
    SureTestFamily *stFamily = GetActiveSureTest(blockNum);
    if (stFamily)
    {
        Raii raii(stFamily, (bool)IsShmoo);
        Execute(blockNum);
    }
#endif
}

void UTL_TMFamilyExec::ExecuteRow(int blockNum, IntS RowIndex, BoolS IsShmoo) // SureTest only
{
#if PHASE_EXEC_LIB
    class Raii
    {
    public:
        Raii(SureTestFamily *stFamily, int RowIndex, bool IsShmoo) : stFamily(stFamily) { 
            stFamily->SetDebugRow(RowIndex); 
            stFamily->SetIsShmoo(IsShmoo);
        }
        ~Raii() { stFamily->ClearDebugRow(); }
        SureTestFamily *stFamily;
    };
    SureTestFamily *stFamily = GetActiveSureTest(blockNum);
    if (stFamily)
    {
        Raii raii(stFamily, RowIndex, (bool)IsShmoo);
        Execute(blockNum);
    }
#endif
}

UTL::StringS UTL_TMFamilyExec::ExecuteDisplayValue(int blockNum, int row, UTL::StringS const& parameter) // SureTest only
{
#if PHASE_EXEC_LIB
    SureTestFamily *stFamily = GetActiveSureTest(blockNum);
    if (stFamily)
        return stFamily->DisplayValue(row, parameter);
#endif
    return UTL::StringS();
}

void UTL_TMFamilyExec::ExecuteDebug(int blockNum, int row, bool executeRow) // SureTest only
{
#if PHASE_EXEC_LIB
    class Raii
    {
    public:
        Raii(SureTestFamily *stFamily, int row) : stFamily(stFamily) { 
            stFamily->SetDebugRow(row); 
            stFamily->SetDebugMethod(true);
        }
        ~Raii() { 
            stFamily->ClearDebugRow(); 
            stFamily->SetDebugMethod(false);
        }
        SureTestFamily *stFamily;
    };
    SureTestFamily *stFamily = GetActiveSureTest(blockNum);
    if (stFamily)
    {
        // if the user intends to re-execute the row, we are going to load/unload
        // the caches and all that stuff that goes along with execution.
        if (executeRow)
        {
            Raii raii(stFamily, row);
            Execute(blockNum);
        }
        // if not re-executing the row, just call the function directly
        else
        {
            stFamily->Debug(row, false);
        }
    }
#endif
}

TMFamily *UTL_TMFamilyExec::GetActiveFamily(int blockNum) const
{
  TMFamily *tmFamily = NULL;

#ifdef PHASE_EXEC_LIB
  evm_MethodPtrRec *mptr = GetMethodPtrRec(blockNum);
  if (mptr != NULL)
    tmFamily = mptr->GetUtlMethodPtr();
#endif

  return tmFamily;
}

SureTestFamily* UTL_TMFamilyExec::GetActiveSureTest(int blockNum) const // SureTest only
{
#ifdef PHASE_EXEC_LIB
    UTL_BaseMid *mid = GetMid();
    if (mid && mid->GetIsSureTest())
        return dynamic_cast<SureTestFamily*>(GetActiveFamily(blockNum));
#endif
    return nullptr;
}

evm_MethodPtrRec* UTL_TMFamilyExec::GetMethodPtrRec(int blockNum) const
{
  evm_MethodPtrRec *mpRec = NULL;

#ifdef PHASE_EXEC_LIB
  // Get family instance from the TestGroup's flow node
  BaseSymbol *parent = GetExecParent(); 
  if (parent != NULL  &&  parent->GetType() == EV_UTEST) {
    UTL_UTest *utest = (UTL_UTest *)parent;
    EVO_FlowNode *fn = utest->GetTestGroupFlowNode();
    if (fn != NULL) {
      // SPR147469, diana: After recompiling the block was not executing because the 
      // MethodPtrRec did not get resync'd. The problem was that there were multiple 
      // instances of the FlowNode, GetTestGroupFlowNode always returns instance
      // zero, but we were executing instance 1. The FlowNode execute resync's itself
      // but nothing was resyncing instance 0. So added this Resync.
      fn->Resync();

      evm_MethodPtrRec &MP = fn->GetTestMethodPtr(blockNum);
      mpRec = &MP;
    }
  }
#endif

  return mpRec;
}


void UTL_TMFamilyExec::LoadParamsIntoFamily(TMFamily *tmFamily, bool clearOutputs)
{
#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    int nParams = GetNumParams();
    UTL_BaseMid *mid = GetMid();
    tmFamily->SetResult(UTL::TM_NOTEST);
    for (int i = 0; i < nParams; i++) {
      if (GetParamDirection(i) == UTL_MidData::INPUT) {
        if (mid->ParamIsObject(i))
          tmFamily->SetParameterObject(i, (UTL::Object&)(paramCache.GetCachedValue(i)));
        else
          tmFamily->SetParameterValue(i, paramCache.GetCachedValue(i));
      }
      else if (GetParamDirection(i) == UTL_MidData::OUTPUT  && clearOutputs) {
        // clear the output args before each execution
        BasicVar &var = (BasicVar&)(tmFamily->GetParameterValue(i));
        ClearBasicVarData(var, *mid, i, GetParamArrayLen(i));
      }
    }
  }
#endif
}


void UTL_TMFamilyExec::UnloadParamsFromFamily(TMFamily *tmFamily)
{
#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    int nParams = GetNumParams();
    for (int i = 0; i < nParams; i++)
      if (GetParamDirection(i) == UTL_MidData::OUTPUT) {
        UTL_BaseMid *mid = GetMid();
        if (mid->ParamIsObject(i))
          paramCache.SetCachedValue(i, (BasicVar&)tmFamily->GetParameterObject(i));
        else
          paramCache.SetCachedValue(i, tmFamily->GetParameterValue(i));
      }
  }
#endif
}

bool UTL_TMFamilyExec::NeedsInitialized__vtl(int blockNum) const
{
  bool status = false;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    status = tmFamily->NeedsInitialized();
  }
#endif

  return status;
}


bool UTL_TMFamilyExec::NeedsParamCheck__vtl(int blockNum) const
{
  bool status = false;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily) 
  {
    evm_MethodPtrRec *mPtrRec = GetMethodPtrRec(blockNum);
    if (mPtrRec && mPtrRec->IsDirty()) {
      mPtrRec->SetDirty(FALSE);
      tmFamily->ClearInvariant();
      tmFamily->SetNeedsInitialization();
      tmFamily->SetNeedsParamCheck();
      status = true;
    }
    else
      status = tmFamily->NeedsParamCheck();
  }
#endif
  return status;

}


bool UTL_TMFamilyExec::ExecInitialize__vtl(int blockNum, bool force)
{
  bool status = true;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    LoadParamsIntoFamily(tmFamily);

  evm_MethodPtrRec *mPtrRec = GetMethodPtrRec(blockNum);
  if (mPtrRec && mPtrRec->IsDirty()) { // should never happen
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::ExecInitialize__vtl called with mid dirty", UTL_VOID, NO_SITES, UTL_VOID, "", 0);  
  }  void ExecuteDisplayValue(int blockNum); // SureTest only


  BoolM initStatus(false);
    if (tmFamily->Invariant() && tmFamily->NeedsParamCheck()) // should never happen
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::ExecInitialize__vtl called with invalid param check", UTL_VOID, NO_SITES, UTL_VOID, "", 0);
    }
    else if (force || tmFamily->NeedsInitialized())
    {
        initStatus = tmFamily->ExecuteInitialization();
        status = (initStatus == true);

        // SPR145506, force is only true if we are being called from the tool, 
        // if we are being called from the tool, then unload the parameters
        if (force)
          UnloadParamsFromFamily(tmFamily);
    }

    // ExecParamCheck locked this flag so that TestTool could not sneak in and reset
    // it when at a breakpoint in the IDE. Unlock it here.
    if (mPtrRec)
      mPtrRec->LockDirtyFlag(false);
  }
#endif
  return status;
}

//
// This function should only be called from the STARTUP flow walk. The ParamCheck
// action will only be invoked from here if there are no run-time variant parameters.
// If there are run-time variant parameters, param check will be invoked from Execute__vtl.
bool UTL_TMFamilyExec::ExecParamCheck__vtl(int blockNum, bool force, 
                                           bool isBeingCalledFromTool)
{
  bool status = true;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);
  evm_MethodPtrRec *mPtrRec = GetMethodPtrRec(blockNum);

#ifdef PHASE_EXEC_LIB
  if (mPtrRec && tmFamily && mPtrRec->IsDirty()) {
      mPtrRec->SetDirty(FALSE);
      tmFamily->ClearInvariant();
      tmFamily->SetNeedsInitialization();
      tmFamily->SetNeedsParamCheck();
  }

  // if we hit a breakpoint in ParamCheck the IDE will release the semaphore
  // this lock will keep TestTool from sneaking in and setting the dirty flag back to
  // true before we can call initialize
  // if we are calling ParamCheck from the tool then we do not lock this because
  // Initialize does not get called next in that context
  if (mPtrRec  &&  !isBeingCalledFromTool)
    mPtrRec->LockDirtyFlag();


  // See if the method has RTV parameters
  // If we're being called from TestTool, just revalidate since we don't care about performance at this point
  if (tmFamily && (!tmFamily->VarianceChecked() || isBeingCalledFromTool)) {
      bool has_rtv = HasRTVParameters(blockNum);
      tmFamily->SetInvariant(!has_rtv);
  }
  if (force || (tmFamily && tmFamily->NeedsParamCheck()))
  {
      if (tmFamily && tmFamily->Invariant())
      {
          UTL_BaseMid *mid = GetMid();
          bool clearOutputs = true;
          if (mid && mid->GetIsSureTest()) // Don't clear outputs for SureTest
              clearOutputs = false;
          LoadParamsIntoFamily(tmFamily, clearOutputs);
          BoolM paramCheckStatus = tmFamily->ExecuteParamCheck();
          status = (paramCheckStatus == true);
          // if the param check failed and we are not being called from TestTool (i.e. force == false)
          // then set the block result to param check failed.
          if (!status && !force)
          {
              ClearReturnValue();
              if (actionResult == NULL)
                 actionResult = new EnumM<UTL::TM_RESULT>(UTL::TM_PARAM_FAIL);
              else
                 *actionResult = EnumM<UTL::TM_RESULT>(UTL::TM_PARAM_FAIL);
          }
          
          // SPR145506, if we are being called from the tool, then unload the parameters
          if (isBeingCalledFromTool)
            UnloadParamsFromFamily(tmFamily);
      }
      else if (force) // force means this was called from TestTool, tell the user why we are skipping it.
      {
          UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Method has variant parameters, ParamCheck not executed.", 
                          UTL_VOID, NO_SITES, UTL_VOID, "", 0);
      }
  }

  // If ParamCheck failed, then unlock the dirty flag
  // If ParamCheck succeeded, then Initialize will get called and it will unlock it
  if (mPtrRec  &&  !status)
    mPtrRec->LockDirtyFlag(false);

#endif

  return status;
}


bool UTL_TMFamilyExec::ExecPrepareOnLoad__vtl(int blockNum)
{
  bool prepareStatus = false;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    LoadParamsIntoFamily(tmFamily);
    prepareStatus = tmFamily->ExecutePrepareOnLoad();
  }
#endif

  return prepareStatus;
}


bool UTL_TMFamilyExec::ExecPrepareOnDemand__vtl(int blockNum)
{
  bool prepareStatus = false;
  
  TMFamily *tmFamily = GetActiveFamily(blockNum);

#ifdef PHASE_EXEC_LIB
  if (tmFamily != NULL) {
    LoadParamsIntoFamily(tmFamily);
    prepareStatus = tmFamily->ExecutePrepareOnDemand();
  }
#endif

  return prepareStatus;
}


void UTL_TMFamilyExec::Execute__vtl(int blockNum)
{
  evm_MethodPtrRec *mPtrRec = GetMethodPtrRec(blockNum);

#ifdef PHASE_EXEC_LIB
  TMFamily *tmFamily = NULL;
  if (mPtrRec != NULL)
    tmFamily = mPtrRec->GetUtlMethodPtr();

  if (tmFamily != NULL) {
    UTL_BaseMid *mid = GetMid();
    bool clearOutputs = true;
    if (mid && mid->GetIsSureTest()) // Performance upgrade, but limit this to SureTest so we don't change legacy behavior
        clearOutputs = false;
    LoadParamsIntoFamily(tmFamily, clearOutputs);

    // Create result variables
    EnumM<UTL::TM_RESULT> paramFail(UTL::TM_PARAM_FAIL);
    if (actionResult == NULL)
      actionResult = new EnumM<UTL::TM_RESULT>(UTL::TM_NOTEST);
    if (NoTestResult == NULL)
      NoTestResult = new EnumM<UTL::TM_RESULT>(UTL::TM_NOTEST);

    // this should be have been done by ExecParamCheck during the STARTUP flow walk
    if (!tmFamily->VarianceChecked()) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::Execute() called when dirty",
                         UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
    }

    /*
        If we have RTV parameters AND the Test Method does not have an override parameter attribute.  i.e. "is-runtime-variant",
        then we need to run ParamCheck / Initialize
    */
    if (!tmFamily->Invariant() && !mid->HasRTVariantParameter()) {
        ProfilerTimer pt1("ParamCheck", __FILE__, __LINE__, GetName());
        BoolM rtpcStatus = tmFamily->ExecuteParamCheck();
        if (rtpcStatus.AnyEqual(BoolM(false))) {
            *actionResult = paramFail;
             ClearReturnValue();
             UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::Execute() parameter check failure", 
                             UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
        }
        BoolM initStatus(false);
        initStatus = tmFamily->ExecuteInitialization();
        if (initStatus.AnyEqual(BoolM(false)))
        {
            *actionResult = *NoTestResult;
             ClearReturnValue();
             UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::Execute() Initialize failure", 
                             UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
        }
      }
      ProfilerTimer pt1("Execute", __FILE__, __LINE__, GetName());

      TM_RETURN actionReturn = tmFamily->DoAction(TM_EXECUTE);

      if (TMFamily::HasValue(actionReturn))
        SetReturnValue(tmFamily->GetValue());
      else
        ClearReturnValue();

      if (TMFamily::HasResult(actionReturn))
        *actionResult = tmFamily->GetResult();
      else
        *actionResult = *NoTestResult;

      UnloadParamsFromFamily(tmFamily);
  }
#endif
}


int UTL_TMFamilyExec::GetNumPhases__vtl() const
{
  return numPhases;
}


void UTL_TMFamilyExec::ExecutePhase__vtl(ev_BlockExecInfo &execInfo)
{
#ifdef PHASE_EXEC_LIB
  TM_ACTION tmAction;
  switch (execInfo.PhaseNumber) {
  case 1: tmAction = TM_EXECUTE_PHASE1; break;
  case 3: tmAction = TM_EXECUTE_PHASE3; break;
  case 5: tmAction = TM_EXECUTE_PHASE5; break;
  case 7: tmAction = TM_EXECUTE_PHASE7; break;
  case 9: tmAction = TM_EXECUTE_PHASE9; break;
  case 11: tmAction = TM_EXECUTE_PHASE11; break;
  case 13: tmAction = TM_EXECUTE_PHASE13; break;
  case 15: tmAction = TM_EXECUTE_PHASE15; break;
  case 17: tmAction = TM_EXECUTE_PHASE17; break;
  case 19: tmAction = TM_EXECUTE_PHASE19; break;
  default:
    // if we were not passed a valid phase number return;
    return;
  }
#endif

  evm_MethodPtrRec *mPtrRec = GetMethodPtrRec(execInfo.BlockIndex);

#ifdef PHASE_EXEC_LIB
  TMFamily *tmFamily = NULL;
  if (mPtrRec != NULL)
    tmFamily = mPtrRec->GetUtlMethodPtr();

  if (tmFamily != NULL) {
    if (execInfo.FirstPhase())
      LoadParamsIntoFamily(tmFamily);

    // Create result variables
    EnumM<UTL::TM_RESULT> paramFail(UTL::TM_PARAM_FAIL);
    if (actionResult == NULL)
      actionResult = new EnumM<UTL::TM_RESULT>(UTL::TM_NOTEST);
    if (NoTestResult == NULL)
      NoTestResult = new EnumM<UTL::TM_RESULT>(UTL::TM_NOTEST);

    // this should be have been done by ExecParamCheck during the STARTUP flow walk
    if (!tmFamily->VarianceChecked()) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::ExecutePhase() called when dirty",
                         UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
    }

    // FIXME...
    // This is the ParamCheck/Initialize logic from UTL_TMFamilyExec::Execute__vtl
    // I don't know yet what is correct here -- maybe only try this
    // when phase is 1, and if it failed there, don't even try to run it again for
    // the remaining phases
    //
    // if we have RTV parameters, then we need to run ParamCheck / Initialize
    if (!tmFamily->Invariant()) {
        ProfilerTimer pt1("ParamCheck", __FILE__, __LINE__, GetName());
        BoolM rtpcStatus = tmFamily->ExecuteParamCheck();
        if (rtpcStatus.AnyEqual(BoolM(false))) {
            *actionResult = paramFail;
             ClearReturnValue();
             UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::ExecutePhase() parameter check failure", 
                             UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
        }
        BoolM initStatus(false);
        initStatus = tmFamily->ExecuteInitialization();
        if (initStatus.AnyEqual(BoolM(false)))
        {
            *actionResult = *NoTestResult;
             ClearReturnValue();
             UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: UTL_TMFamilyExec::ExecutePhase() Initialize failure", 
                             UTL_VOID, NO_SITES, UTL_VOID, "", 0); // will throw an exception
        }
      }
      ProfilerTimer pt1("ExecutePhase", __FILE__, __LINE__, GetName());


      TM_RETURN actionReturn = tmFamily->DoAction(tmAction);

      if (execInfo.LastPhase) {
        if (TMFamily::HasValue(actionReturn))
          SetReturnValue(tmFamily->GetValue());
        else
          ClearReturnValue();

        if (TMFamily::HasResult(actionReturn))
          *actionResult = tmFamily->GetResult();
        else
          *actionResult = *NoTestResult;
        
        UnloadParamsFromFamily(tmFamily);
      }
  }
#endif
}


void UTL_TMFamilyExec::JamReturnValue__vtl(Expr *valueExpr, const ev_SiteInfo &sites) const
{
  if (valueExpr == NULL ||
      ! valueExpr->IsStatusFlagSet(OUTPUT_EXPR)  ||  
      ! valueExpr->IsStatusFlagSet(ExprStatusType(HAS_POUND|HAS_VALUE_REF))) 
    return;

#ifdef PHASE_EXEC_LIB
  // There is no set type on the return value from a method, and nothing to stop them 
  // from returning different types under different conditions. So we have to set the 
  // JamType everytime through
  const BasicVar &retValue = GetReturnValue();
  if (retValue.Valid()) {

    bool isSystemDefault = 
      valueExpr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

    SV_TYPE retType = retValue.GetType();
    SV_CONFIG retConfig = retValue.GetConfig();

    // I don't think the UI is prepared to support array-of values in the Value field 
    // so for now if that's what we have, jam a UTL_VOID to clear any old values.
    if (retType == SV_ARRAY_OF) {
      BasicVarToOutputExpr(BasicVar(), *valueExpr, sites); 
    }
    else {
      // First need to create a type string for BasicVars that are enums.
      // This util would also do that for ArrayOf but we eliminated that case above,
      // and for the subclasses of Object but that is not possible in this context
      // because the TMFamily return value is a BasicVar.
      // The SV_TYPE and SV_CONFIG passed in will be set for the case of Objects
      // but again I don't need that in this context.
      string typeStr;
      const type_info *typeInfo;
      SV_TYPE svType = SV_TYPE_NONE;
      SV_CONFIG svConfig = SV_CONFIG_NONE;
      UTL_MidUtil::BasicVarTypeToString(retValue, typeStr, svType, svConfig, typeInfo);

      ExprType jamType;
      SV_TYPE arrOfType = SV_TYPE_NONE;
      SV_CONFIG arrOfConfig = SV_CONFIG_NONE;
      UTL_MidUtil::SVTypeToExprType(jamType, arrOfType, arrOfConfig,
                                    retType, retConfig, typeStr.c_str());

      // If the arg is a plain BasicVar, then its ExprType is an ANY and JamType barfs
      // if you pass it that.
      if (jamType.GetType() != EXPR_ANY)
        valueExpr->JamType(jamType);

      valueExpr->SetNeedsParse();
      BasicVarToOutputExpr(retValue, *valueExpr, sites); 
    }

    if (isSystemDefault)
      valueExpr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
  }
#endif
}


void UTL_TMFamilyExec::JamResult__vtl(Expr *resultExpr, const ev_SiteInfo &sites) const
{
  if (resultExpr == NULL ||
      ! resultExpr->IsStatusFlagSet(OUTPUT_EXPR)  ||  
      ! resultExpr->IsStatusFlagSet(HAS_POUND)) 
    return;

  // this should only be called after an execute, and if it was then actionResult
  // cannot be NULL -- so if it is NULL just return
  if (actionResult == NULL) return;

#ifdef PHASE_EXEC_LIB

  bool isSystemDefault = 
    resultExpr->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

  BasicVarToOutputExpr(*actionResult, *resultExpr, sites); 

  // Jam resets the SYSTEM_DEFAULTED_VALUE status flag, so if it was set before then
  // restore it so that it will not erroneously get saved in the ascii 
  if (isSystemDefault)
    resultExpr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

#endif
}


void UTL_TMFamilyExec::CallErrorHandler__vtl(int blockNum, EVO_FlowNode *flowNode)
{
#ifdef PHASE_EXEC_LIB
  // if we were not passed a flownode then get it from the TestGroup
  EVO_FlowNode *fn = flowNode;
  BaseSymbol *parent = GetExecParent(); 
  if (fn == NULL  &&  parent != NULL  &&  parent->GetType() == EV_UTEST) {
    UTL_UTest *utest = (UTL_UTest *)parent;
    fn = utest->GetTestGroupFlowNode();
    if (fn != NULL) {
      fn = ev_RunTime.GetEVOFlowNode();
    }
  }

  if (fn != NULL) {
    // make sure the flownode has our parent test as its exec object
    // we don't need to do this in CallFamilyDoAction because there we trust that 
    // we are being called from the correct context, but best to verify it here
    if (parent != NULL  &&  fn->GetExecuteObj() == parent) {
      evm_MethodPtrRec &MP = fn->GetTestMethodPtr(blockNum);
      TMFamily* tmFamily = MP.GetUtlMethodPtr();
      if (tmFamily!= NULL)
        tmFamily->HandleError();
    }
  }
#endif
}

StringS UTL_TMFamilyExec::TranslateArgs__vtl(const string &str)
{
  return UTL_VOID;
}



/////////////////////////////////////////////////////////////////////////////////
//
//                        class UTL_FuncCallExec
//
/////////////////////////////////////////////////////////////////////////////////
UTL_FuncCallExec::UTL_FuncCallExec(BaseSymbol &parent, UTL_FuncDescriptor &func,
                                   int exprParentId, const SharedString *argSubName)
  : UTL_TMBaseExec(parent, func, exprParentId, argSubName, FUNCTION_EXEC)
{
}

 
UTL_FuncCallExec::UTL_FuncCallExec(UTL_FuncDescriptor &func)
  : UTL_TMBaseExec(func, FUNCTION_EXEC)
{
}

UTL_FuncCallExec::~UTL_FuncCallExec()
{
}


UTL_FuncDescriptor* UTL_FuncCallExec::GetFuncDescriptor()
{
  return (UTL_FuncDescriptor *)midPtr.dref();
}


const UTL_FuncDescriptor* UTL_FuncCallExec::GetFuncDescriptor() const
{
  return (UTL_FuncDescriptor *)midPtr.dref();
}


const ExprType& UTL_FuncCallExec::GetReturnType__vtl() const
{
  return GetFuncDescriptor()->GetReturnExprType();
}


// There is no initialization, param checking, etc. that I know of for the functions.
//
// But I added these instead of defaulting it in the base class, because I don't
// want default implementations of these functions in the base class that 
// return false/true respectively.
bool UTL_FuncCallExec::NeedsInitialized__vtl(int /*blockNumber*/) const
{
  return false;
}

bool UTL_FuncCallExec::NeedsParamCheck__vtl(int /*blockNumber*/) const
{
  return false;
}

bool UTL_FuncCallExec::ExecInitialize__vtl(int /*blockNum*/, bool /*force*/)
{
  return true;
}

bool UTL_FuncCallExec::ExecParamCheck__vtl(int /*blockNum*/, bool /*force*/,
                                           bool /*isBeingCalledFromTool*/)
{
  return true;
}

bool UTL_FuncCallExec::ExecPrepareOnLoad__vtl(int /*blockNum*/)
{
  return true;
}

bool UTL_FuncCallExec::ExecPrepareOnDemand__vtl(int /*blockNum*/)
{
  return true;
}


void UTL_FuncCallExec::Execute__vtl(int /*blockNum*/)
{
  ProfilerTimer pt1("Execute", __FILE__, __LINE__, GetName());

  UTL_FuncDescriptor *funcDesc = GetFuncDescriptor();
  if (funcDesc != NULL) {  
    SetReturnValue(funcDesc->Execute(GetParamArray(), GetNumParams()), 
                   funcDesc->ReturnTypeIsPlainBasicVar());
  }
}


ExprValueType UTL_FuncCallExec::ExecuteUserFunction(expression_stack *exprStack,
                                                    const Expr &expr)
{
  extern ev_SiteNumber ev_ExprSite;

  ExprValueType retVal(TR_NO_FLOAT);

  // Note -- the mid ptr will be null if we are not in EXEC_LIB but I still need the
  // ifdefs because the SV lib is only linked there
  UTL_BaseMid *mid = GetMid();
  if (mid != NULL  &&  exprStack != NULL) {

#ifdef PHASE_EXEC_LIB
    // the second is so we know whose fields we are loading
    Region_Timer rt("UTL_FuncCallExec::ExecuteUserFunction", __FILE__, __LINE__, 
                    GetExprParent());
    Region_Timer rt1(GetName(), __FILE__, __LINE__, GetExprParent());

    // If we don't have a cache, this creates it -- the false says the types do not
    // need to be set up -- we don't need that in this context
    paramCache.MakeCache(*mid, false);

    // Args are iterated in reverse because we are popping them off the expr eval stack
    for (int i = GetNumParams() - 1; i >= 0; i--) {
      int argCacheIndex = i + 1;
      BasicVar &basicVar = paramCache.bvCache[argCacheIndex];
      const ExprType &eType = GetParamType(i);
      SV_CONFIG config = mid->GetParamSVConfig(i);

      switch(eType.GetType()) {
        case EXPR_REAL:
        case EXPR_ANY_REAL:
        {
          double val = Expr::RpnGetDouble(exprStack);
          if (val != TR_NO_FLOAT)
          basicVar = FloatS(val);
          break;
        }
        case EXPR_BOOLEAN:
        {
          int val = Expr::RpnGetInt(exprStack);
          basicVar = BoolS(val);
          break;
        }
        case EXPR_STRING:
        {
          const char *val = Expr::RpnGetString(exprStack);
          basicVar = StringS(val);
          break;
        }
        case EXPR_PIN:
        {
          // This is a PinM or a PinML which are not really multi-site
          EV_Pgid pgid = Expr::RpnGetPin(exprStack);
          if (config == SV_SCALAR_M) {
            bool isSinglePin = false;
            int intVal = (int)pgid;
            if (pgid.IsPin())
              isSinglePin = true;
            else if (pgid.NumPins() == 1) {
              intVal = pgid.GetPin(0);
              isSinglePin = true;
            }
            if (isSinglePin) {
              PinM pinM;
              utl_StdHdr * varHdr = reinterpret_cast<utl_StdHdr*>(&pinM);
              (*varHdr).RD.SetPgid(intVal);
              basicVar = pinM;
            }
          }
          else if (config == SV_LIST_M) {
            PinML pinML(UTL_GetPinMLFromPgid((int)pgid));
            basicVar = pinML;
          }
          else
            basicVar = UTL_VOID;
          break;
        }
        case EXPR_ENUM:
        {
          int val = Expr::RpnGetInt(exprStack);
          const type_info *tInfo = mid->GetParamTypeInfo(i);
          if (tInfo != NULL) // if this is NULL something is wrong
            basicVar = BasicEnumS(*tInfo, val);
          else
            basicVar = UTL_VOID;
          break;
        }
        case EXPR_INTEGER:
        {
          int val = Expr::RpnGetInt(exprStack);
          basicVar = IntS(val);
          break;
        }
        case EXPR_UNSIGNED:
        {
          unsigned32 val = Expr::RpnGetUnsigned(exprStack);
          basicVar = UnsignedS(val);
          break;
        }
        case EXPR_PAT_LABEL:
        {
          // FINISH ME???
          // I don't think there is any SV that corresponds to this
          // Mark D. says he needs to figure out how he wants to handle these in
          // Unison, thinks they will be passed in as a string...
          int32 val = Expr::RpnGetPatternLabel(exprStack);
          break;
        }
        case EXPR_ARRAY:
        {
          evc_ArrayId evcAid = Expr::RpnGetArrayId(exprStack);
          ev_ArrayId *aid = ev_ArrayId::Translate(evcAid);

          if (aid) {
            // the helper function I'm calling below expects the BasicVar 
            // type and config to be set
            UTL_SV_Helpers::SetupBasicVarHdr(basicVar, mid->GetParamSVType(i), 
                                mid->GetParamSVConfig(i));

            // if this is an array of enums then this will be set
            const type_info *tInfo = mid->GetParamTypeInfo(i);

            // nothing to do if this fails for some reason -- we just pass in the
            // invalid basic var to the function
            bool stat = 
              AidToBasicVarArray(*aid, basicVar, ev_ExprSite, expr, tInfo, NULL, false);
          }
          break;
        }
        case EXPR_OBJECT_REF:
        case EXPR_ANY_OBJECT_REF:
        {
          const char *name = NULL;
          BaseSymbol* val = Expr::RpnGetObject(exprStack);

          // there should be no anonymous names in this context
          if (val != NULL) name = val->GetName(); 

          if (config == SV_CONFIG_NONE) { // this is an Object
            UTL::Object obj;
            if (name != NULL) {
              obj = name;
            }
            UTL_SV_Helpers::AssignObject(basicVar, obj);
          }
          else if (config == SV_SCALAR_S) { // this is an ObjectS
            if (name != NULL) {
              ObjectS svar(name);
              basicVar = svar;
            }
            else
              basicVar = UTL_VOID;
          }
          else // something is wrong
            basicVar = UTL_VOID;
          break;
        }

        // there is no way the param type can be set to one of these
        // I need to see what happens if I enter one of these into a float arg...
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
        default:
        {
          // If we are here we still need to take something off the stack...
          ExprValueType val = Expr::RpnGet(exprStack);

          // Set the arg to UTL_VOID??
          basicVar = UTL_VOID;
          break;
        }
      }
    }

    {
      // switch active sites, set flag so drivers know UF is executing, etc.
      UTL_UserFunctionContextSetup myContext(ev_ExprSite);
      SetVPtr();

      ProfilerTimer pt1("Execute", __FILE__, __LINE__, GetName());
      Execute__vtl(0);
    }

    const BasicVar &retValue = GetReturnValue();
    const ExprType &retType = GetReturnType();

    if (retType.IsObjectRef()) {

      BaseSymbol *baseSymbol = NULL;
      SV_CONFIG config = ((UTL_FuncDescriptor*)mid)->GetReturnSVConfig();
      if (config == SV_CONFIG_NONE) { // this is an Object
        const UTL::Object *obj = UTL_SV_Helpers::GetObject(retValue);
        if (obj)
          baseSymbol = UTL_SV_Helpers::GetBaseSymbol(*obj);
      }
      else if (config == SV_SCALAR_S) { // this is an ObjectS
        baseSymbol = 
          UTL_SV_Helpers::GetBaseSymbol((UTL::Object)(retValue.GetObjectS()));
      }
      retVal.SetTempBaseSymbol(baseSymbol);

    }
    else if (retValue.Valid()) {

      switch(retType.GetType()) {
        case EXPR_REAL:
        case EXPR_ANY_REAL:
          retVal = (double)(retValue.GetFloatS());
          break;
        case EXPR_BOOLEAN:
          retVal = (int)(retValue.GetBoolS());
          break;
        case EXPR_STRING:
          retVal.SetString((const char*)retValue.GetStringS());
          break;
        case EXPR_PIN:
        {
          // I know this is a function so this is safe
          UTL_FuncDescriptor *func = (UTL_FuncDescriptor*)mid;
          SV_CONFIG retConfig = func->GetReturnSVConfig();
          if (retConfig == SV_SCALAR_M) {
            EV_Pgid pgid = UTL_GetPgidFromPinML(PinML(retValue.GetPinM()));
            retVal = (int)pgid;
          }
          else if (retConfig == SV_LIST_M) {
            EV_Pgid pgid = UTL_GetPgidFromPinML(retValue.GetPinML());
            retVal = (int)pgid;
          }

          break;
        }
        case EXPR_ENUM:
          retVal = ((const BasicEnumS &)retValue).GetIntVal();
          break;
        case EXPR_INTEGER:
          retVal = (int)(retValue.GetIntS());
          break;
        case EXPR_UNSIGNED:
          retVal = (unsigned)(retValue.GetUnsignedS());
          break;
        case EXPR_PAT_LABEL:
          // FINISH ME -- same problem as with loading the args...
          break;
        case EXPR_ARRAY:
        {
          ev_ArrayId arrayId(TRUE);
          const ExprType *exprArrayType =  retType.GetIndirectType();
          if (exprArrayType != NULL) {
            arrayId.SetDataType(*exprArrayType);
            bool status = BasicVarArrayToAid(retValue, arrayId, ev_ExprSite, NULL);
            if (!status)
              arrayId.Deallocate();
          }
          retVal = arrayId;
          break;
        }
        // there is no way the return type can be set to one of these
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
        default:
          break;
      }
    }
    paramCache.DeleteCache();
#endif
  }

  return retVal;
}

