//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: BasicVarInterface.cxx
// Created: Oct 29, 2007
// Description:
//   This is the expression API for translating to and from BasicVars.
//

#include <dev/PinSupport.h>
#include <VarSupport.h>
#include <BasicVarInterface.h>
#include <UTL_FunctionCall.h>
#include <UTL_UTest.h>

// this is so I can get test/block name info for error messages
#include <RunTimeData.hxx>

using namespace UTL;

#ifdef PHASE_EXEC_LIB
//////////////////////////////////////////////////////////////////////////////////
//
//           Simple Helper Functions 
//
//////////////////////////////////////////////////////////////////////////////////

static inline SITE evSiteToSITE(ev_SiteNumber site)
{ 
  // I could simply cast SITE(site) because NO_SITES is 0 and SITE_1 is 1
  // But this is more general so that if for any reason SITE_1 is changed to some
  // other number, then this ensures that the site is always translated as an offset
  // from that.
  //
  // The ValidSite check, which is true if site is between 1 and ev_MaxSite (inclusive), 
  // is so that all of the other ev_SiteNumber constants, like ev_AllSites, which do
  // not have a translation into SITE will be translated as NO_SITES. 
  return (ValidSite(site) ? SITE(SITE_1 + site - 1) : NO_SITES);
}


static bool BVConfigIsArray(SV_CONFIG varConfig)
{
  bool isArray = false;
  switch (varConfig) {
    case SV_ARRAY_S1D:
    case SV_ARRAY_M1D:
    case SV_ARRAY_S2D:
    case SV_ARRAY_M2D:
    case SV_ARRAY_S3D:
    case SV_ARRAY_M3D:
    case SV_LIST_S:
    case SV_LIST_M:
      isArray = true;
  }
  return isArray;
}

template<class T>
static void ClearBasicVarData(T &var)
{
  // I want to clear out the BasicVar's data but leave the config and type in place
  // Note that the comment for Clear in UnisonVars.h says it clears the config and
  // type but it doesn't. So I am going to use it for now -- I added a test for
  // this in my unit test for this translator so that if that behavior changes
  // it will cause a test failure and we can revisit this if that happens.
  var.Clear();
}


static bool ExprValueIsGood(const Expr &, double val, bool isPin = false)
{
  return (val != TR_NO_FLOAT  &&  val != BAD_FLOAT_NUMBER);
}

static bool ExprValueIsGood(const Expr &, int val, bool isPin = false)
{
  return (val != TR_NO_INT  &&  (isPin ? val != TR_NULL_PIN : true));
}

static bool ExprValueIsGood(const Expr &expr, const char *val, bool isPin = false)
{
  // EXPR_STRING gets set with an empty string, i.e. "" for a bad value, so if I have 
  // that case, check the expr's input string and if it is NULL then we have an empty 
  // cell and we want to pass in UTL_VOID to the String SV.  So consider that case as 
  // a bad value.
  if (expr.GetFundementalType() == EXPR_STRING  &&  val != NULL  && *val == '\0') {
    if (expr.GetString() == NULL) 
      return false;
    else
      return true;
  }

  // Note for EXPR_OBJECT_REF, will get "??" so check for a single ?, then it will
  // handle "???" if I need it to later.
  return (val != NULL  &&  *val != '?');
}

static inline const char *getObjectName(const Expr &expr, ev_SiteNumber site = 1)
{
  BaseSymbolPtr baseSym = expr.GetObjectRefValue(site);
  return (baseSym.IsNull() ? 0 : baseSym->GetFullName());
}



// The variable PT in the templates JamBasicVarIntoExpr and AssignExprToBasicVar is
// the data type of the primitive expression value -- this can either be numeric or
// it can be a string. 
//
// Some expression types, e.g. dBV, store their values in a normalized form that
// allows them to be combined directly with other compatible types, e.g. dBV with Volts.
// Before passing in/out of user code, these normalized values need to be converted
// by getting the conversion function out of the ExprType. The conversion functions
// take and return a double and if there is a conversion function for a particular
// expression type, then the value to be converted will always either be a double
// (when it is an expression value) or a float (when it is an EXPR_ARRAY element).
// I had to write this intermediate template whose double/float specializations call
// the conversion function, and all the rest do nothing. This was needed to keep
// the compiler happy for cases such as when PT is a char*.
template <typename InPT, typename OutPT>
OutPT ConvertExpressionValue(InPT value, ExprValueConversionFn convFunc)
{
  return value;
}

template <>
double ConvertExpressionValue(double value, ExprValueConversionFn convFunc)
{
  if (convFunc)
    return (*convFunc)(value);
  else 
    return value;
}


// For plain BasicVar translation into Expr (either scalar or arrays) we use the
// config/type of the BV to set the jam type in the expr.
static bool JamExprTypeFromPlainBV(const BasicVar &var, Expr &expr)
{
  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();
  
  // if var is an enum, then I need the enum name
  EV_String enumNameForType;
  if (varType == SV_ENUM) {
    StringS tmpName;
    const char *enumTypeName = NULL;
    if (varConfig == SV_SCALAR_S) {
      tmpName = ((BasicEnumS&)(var)).GetEnumName();
      enumTypeName = "EnumS";
    }
    else {
      tmpName = ((BasicEnumM&)(var)).GetEnumName();
      enumTypeName = "EnumS";
    }
    // This is what my utility already parses so put it in that format.
    // I'm don't expect the users to do this much so I am not going to worry about
    // performance for this case.
    enumNameForType.sprintf("%s<%s>", enumTypeName, tmpName.operator const char *());
  }
  ExprType jamType;
  SV_TYPE dummyArrType;
  SV_CONFIG dummyArrConfig;
  UTL_MidUtil::SVTypeToExprType(jamType, dummyArrType, dummyArrConfig, 
                                varType, varConfig, enumNameForType.getStringSafe());
  if (jamType.GetType() == EXPR_ILLEGAL_TYPE)
    return false;

  if (!jamType.Identical(expr.GetJamType())) {
    expr.JamType(jamType);
    expr.SetNeedsParse();
    expr.GetExprTypeParse(); // need to force reparse before new value is jammed
  }

  return true;
}




//////////////////////////////////////////////////////////////////////////////////
//
//           Error Message Helpers 
//
//////////////////////////////////////////////////////////////////////////////////

// I split this part out because I might need this for other errors in the future
static void BuildErrorMessageContext(EV_String &message)
{
  message.concatSprintf("Failure during execution of ");

  UTL_FunctionCall *funcCall = ev_RunTime.GetActiveFunctionCall();
  if (funcCall != NULL) {
    message.concatSprintf("FunctionCall %s ", funcCall->GetName());
  }

  UUT_Block *activeBlock = ev_RunTime.GetActiveTestBlock();
  if (activeBlock != NULL) {
    if (funcCall != NULL)
      message.concatSprintf("in ");
    message.concatSprintf("Block %s in TestGroup %s ", activeBlock->GetTitle(), 
                          activeBlock->GetParent()->GetDisplayName());
  }
  else {
    // we won't have an active block if we are executing a FunctionCall entry/exit object
    const char *testName = ev_RunTime.GetTestName();
    if (testName != NULL)
      message.concatSprintf("in TestGroup %s ", testName);
  }

  message.concatSprintf(": \n");
}

// The leadString should identify the type of the expression, 
// e.g. "MultiSite expression" or "Pin expression", this will be followed by the
// expression name if it has one, and then the errString will be added to that.
static void IssueErrorMessage(const char *leadString, const Expr &expr, 
                              const char *errString)
{
  EV_String errMsg;

  BuildErrorMessageContext(errMsg);
  errMsg.concat(leadString);

  // I am counting on the expression name to contain the parameter name so I
  // am not going to do anything extra to try and figure out which parameter
  // is being translated
  const char *exprName = expr.GetName();
  if (exprName != NULL) 
    errMsg.concatSprintf(", %s,\n", exprName);

  errMsg.concat(errString);

  tr_error_handler(EVERROR, EXPR, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                   errMsg.getString());
}


static void MultiExprInSingleSVError(const Expr &expr)
{
  IssueErrorMessage("MultiSite expression", expr, 
                    "has different values across its sites.\n"
                    "You are not permitted to pass this into a SingleSite\n"
                    "structured variable. The variable is being set to UTL_VOID.\n");
}

static void PinGroupInPinMError(const Expr &expr)
{
    IssueErrorMessage("Pin expression", expr, "contains a group of pins.\n"
                      "Pin Expressions used to pass into a PinM must contain only\n"
                      "a single pin. The variable is being set to UTL_VOID.\n");
}

static void DiffObjTypesInObjectMError(const Expr &expr)
{
  IssueErrorMessage("An ObjectM with different object types across its sites \n"
                    "cannot be used as the value for the output argument \n"
                    "in expression", expr, "The expression value is being cleared.\n");
}

//////////////////////////////////////////////////////////////////////////////////
//
//           OutputRefCache for EXPR_ANY_OUTPUT_REF and EXPR_OUTPUT_REF
//
//////////////////////////////////////////////////////////////////////////////////

utl_ExprOutputRefCache utl_OutputRefCache;

static BasicVar utl_OutputRefCacheNIL = UTL_VOID;

utl_ExprOutputRefCache::utl_ExprOutputRefCache() : values(), transactionCounter(0)
{
}

utl_ExprOutputRefCache::~utl_ExprOutputRefCache()
{
}

void utl_ExprOutputRefCache::SetValue(const std::string &name, const BasicVar &val)
{
    if (name.size() > 0)
    {
        values[name] = val;
        EV_CURTP->IncrementOutputRefDisplayStringsTransactionCount();
    }
}

bool utl_ExprOutputRefCache::GetValue(const std::string &name, BasicVar &val) const
{
    auto it = values.find(name);
    if (it != values.end()) {
        val = it -> second;
        // if (val != UTL_VOID) // SPR189381 189381, this is returning true for non-void basic vars
            return true;
    }
    val = utl_OutputRefCacheNIL;
    return false;
}

const char* utl_ExprOutputRefCache::GetName(const Expr* expr)
{
    Expr* nc_expr = const_cast<Expr*>(expr);
    auto iter = nameCache.find(nc_expr);
    if (iter != nameCache.end())
        return iter->second.c_str();
    return nullptr;
}
    
void utl_ExprOutputRefCache::AddName(Expr* expr, std::string const& name)
{
    nameCache[expr] = name;
}

void utl_ExprOutputRefCache::ResetCache()
{
    for (auto it = values.begin(); it != values.end(); ++it)
    {
        it -> second = UTL_VOID;
    }
    EV_CURTP->IncrementOutputRefDisplayStringsTransactionCount();
}

void utl_ExprOutputRefCache::ClearCache()
{
    values.clear();
    EV_CURTP->IncrementOutputRefDisplayStringsTransactionCount();
}

int utl_ExprOutputRefCache::GetCacheSize() const
{
    return values.size();
}

std::unordered_map<std::string, UTL::BasicVar> const& utl_ExprOutputRefCache::GetCacheData() const
{
    return values;
}

uint64_t utl_ExprOutputRefCache::GetTransactionCounter() const
{
    return transactionCounter;
}

//////////////////////////////////////////////////////////////////////////////////
//
//           OutputRefCache Handlers
//
//////////////////////////////////////////////////////////////////////////////////

// This is an output expression using the &# syntax
inline bool isOutputRefExpr(Expr const& expr)
{
    return (expr.IsStatusFlagSet(OUTPUT_EXPR) && expr.IsStatusFlagSet(HAS_VALUE_REF));
}

// This is an expression whose equation references an output expression
inline bool isInputRefExpr(Expr const& expr)
{
    ExprFundementalType ftype = expr.GetFundementalType();
    return (!expr.IsStatusFlagSet(OUTPUT_EXPR) && ((ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF)));
}

// Returns true if this is a reference type expression, either an output ref expression
// or an expression which references an output ref expression
bool IsExprReferenceType(const Expr &expr)
{
    return (isOutputRefExpr(expr) || isInputRefExpr(expr));
}

// Go through the OutputRefCache and update the value of each expression to a string
// representing the current contents. This will allow the values to display in the tools.
// The time to do this could be significant so it only is executed when specifically
// requested by TestTool.
void JamDisplayStringsToOutputRefs()
{
    // copy display site to Expr::DisplaySite
    Expr::SetDisplaySite(EV_CURTP->GetDisplayableSite());
    std::unordered_map<std::string, UTL::BasicVar> const& cacheData = utl_OutputRefCache.GetCacheData();
    for (auto const& cacheEntry : cacheData)
    {
        std::string const& name = cacheEntry.first;
        UTL::BasicVar const& value = cacheEntry.second;
        Expr* expr = (!name.empty()) ? BaseSymbol::ExprLookup(name.c_str()) : nullptr;
        if (!expr)
            continue;
        if (value.GetText() == "UTL_VOID")
            expr->JamOutputRefDisplayString("??");
        else
        {
            Expr outputExpr;
            outputExpr.SetOutputExpr();
            outputExpr.Change("#");
            BasicVarToOutputExpr(value, outputExpr, EV_CURTP->GetActiveSites(), true);
            const ExprType *exprType = expr->GetArrayType(0);
            const char* displayString = nullptr;
            // Enums get a short form of the display string to match TestTool.
            if (exprType && exprType->GetType() == EXPR_ENUM)
                displayString = outputExpr.GetEnumValueOnly((ev_SiteNumber)EV_CURTP->GetDisplayableSite());
            else
                displayString = outputExpr.DisplayCell(ev_ShowValue);
            expr->JamOutputRefDisplayString(displayString);
        }
    }
}

bool OutputRefToBasicVar(const Expr &expr, BasicVar &var)
{
    const char *expr_name = utl_OutputRefCache.GetName(&expr);
    if (expr_name && utl_OutputRefCache.GetValue(expr_name, var))
        return true;
    return false;
}

// This will use the value of the expr to lookup a BasicVar in the utl_ExprOutputRefCache and return it.
// The detailed type checking is done as part of the propagation of the Expression. This is as simple
// as finding a valid cached value and returning it.
bool InputRefToBasicVar(const Expr &expr, BasicVar &var, const ev_SiteInfo &sites, const std::type_info *typeInfo, bool intoObject, bool isPlainBasicVar)
{
    std::string name;
    if (expr.IsStatusFlagSet(MULTI_VALUED)) {
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            const char *str = expr.GetStringValue(site);
            if (str != nullptr) {
                if (name.empty())
                    name = str;
                else if (name != str) {
                    // process error
                    IssueErrorMessage("Multisite expression", expr, "has different values across it's sites.\nThis is not supported for a Output Value Reference.");
                    return false;
                }
            }
        }
    }
    else {
        const char *str = expr.GetStringValue();
        if (str != nullptr)
            name = str;
    }
    if (name.size() > 0) {
        if (utl_OutputRefCache.GetValue(name, var))
            return true;
        // process error
        IssueErrorMessage("Output Value Reference", expr, "does not have a value stored in the value cache for this execution.\nMake sure the source of the Output Value Reference is enabled.");
        return false;
    }
    return false;
}

// This will use the value of the expr to assign a BasicVar into the utl_ExprOutputRefCache and Jam
// the name of the expr into the value of the expr. It will also set the output type into the
// indirect type.
bool BasicVarToOutputRef(const BasicVar &var, Expr &expr, const ev_SiteInfo &sites, bool isPlainBasicVar)
{
    if (isOutputRefExpr(expr)) {
        const char *expr_name = utl_OutputRefCache.GetName(&expr);
        if (!expr_name)
        {
            if (expr.NumNames() == 0)
            {
                // Happens when the expression is not named
                return false;
            }
            expr_name = expr.GetName();
            utl_OutputRefCache.AddName(&expr, expr_name);
            expr.JamType(EXPR_STRING);
            expr.JamString(expr_name);
        }
        utl_OutputRefCache.SetValue(expr_name, var);
        return true;
    }
    return false;
}

//////////////////////////////////////////////////////////////////////////////////
//
//           Array Translation Template Helpers 
//
//////////////////////////////////////////////////////////////////////////////////


// I need this because in the case of float, the BasicVar float arrays store doubles, 
// but the expression arrays store float. When the size is the same we want to do a
// simple memcpy, but if it is not then we need to iterate the arrays and copy each
// element.
//
// BPT   == C++ Primitive Type stored in BasicVar Array
// APT   == C++ Primitive Type stored in ArrayId
template <typename FromPT, typename ToPT>
void CopyPrimitiveArray(const FromPT *fromArray, ToPT *toArray, int size, 
                        ExprValueConversionFn convFunc)
{
  // if the size is different or there is a data conversion function, then we have to 
  // copy one element at a time
  if (sizeof(FromPT) == sizeof(ToPT)  &&  convFunc == NULL)
    memcpy(toArray, fromArray, size * sizeof(FromPT));
  else 
    for (int i = 0; i < size; i++) {
      if (convFunc) 
        // I could probably just call the conversion function directly in this
        // context, but be consistent with JamBasicVarIntoExpr and AssignExprToBasicVar 
        toArray[i] = ConvertExpressionValue<FromPT,ToPT>(fromArray[i], convFunc);
      else
        toArray[i] = fromArray[i];
    }
}


// BPT   == C++ Primitive Type stored in BasicVar Array
// APT   == C++ Primitive Type stored in ArrayId
template <typename BPT, typename APT>
bool CopyBackDoorIntoArrayId(const BasicVar &var, ev_ArrayId &arrayId, 
                             ev_ArrayCoordinate subArrayCoord,
                             APT* (ev_ArrayId::*getArrayFn)(const ev_ArrayCoordinate&,
                                                            ev_SiteNumber),
                             ev_SiteNumber site, ExprValueConversionFn convFunc)
{
  bool status = true;

  const BPT *start = NULL;
  const BPT *stop = NULL;
  const utl_BasicVar *bvPtr = UTL_SV_Helpers::GetPointer(var);
  status = (bvPtr == NULL) ? false : bvPtr->GetPointers(start, stop);
  if (start == NULL  ||  stop == NULL)
    status = false;

  if (status) {
    APT *ptArray = (arrayId.*getArrayFn)(subArrayCoord, site);
    if (ptArray != NULL)
      CopyPrimitiveArray<BPT, APT>(start, ptArray, stop - start, convFunc);
    else
      status = false;
  }
  
  return status;
}


template <typename APT, typename BPT>
bool CopyArrayIdIntoBackDoor(const BasicVar &ivar, ev_ArrayId &arrayId, 
                             APT* (ev_ArrayId::*getArrayFn)(ev_SiteNumber),
                             ev_SiteNumber site, ExprValueConversionFn convFunc)
{
  bool status = true;
  BasicVar & var = const_cast<BasicVar&>(ivar); // Hack to get around the Ref vars not being C refs

  BPT *start = NULL;
  BPT *stop = NULL;
  utl_BasicVar *bvPtr = UTL_SV_Helpers::GetPointer(var);
  status = (bvPtr == NULL) ? false : bvPtr->GetPointers(start, stop);
  if (start == NULL  ||  stop == NULL)
    status = false;

  if (status) {
    APT *ptArray = (arrayId.*getArrayFn)(site);
    if (ptArray != NULL)
      CopyPrimitiveArray<APT, BPT>(ptArray, start, stop - start, convFunc);
    else
      status =false;
  }
  
  return status;
}


// BVS1D == BasicVar Single-site 1D Array Type
// BVM1D == BasicVar Multi-site 1D Array Type
// BVS2D == BasicVar Single-site 2D Array Type
// BVM2D == BasicVar Multi-site 2D Array Type
// BVS3D == BasicVar Single-site 3D Array Type
// BVM3D == BasicVar Multi-site 3D Array Type
// BPT   == C++ Primitive Type stored in BasicVar Array
// EPT   == C++ Primitive Type stored in expression Array
//
template <typename BVS1D, typename BVM1D, typename BVS2D, typename BVM2D,
  typename BVS3D, typename BVM3D, typename BVSL, typename BVML,
          typename BPT, typename EPT>
bool CopyBVArrayIntoAid(const BasicVar &var, ev_ArrayId &arrayId, 
                        EPT* (ev_ArrayId::*getArrayFn)(const ev_ArrayCoordinate&,
                                                       ev_SiteNumber),
                        const ev_SiteInfo &sites, ExprValueConversionFn convFunc)
{
  bool status = true;

  // IMPORTANT NOTE: 
  // The indexing of dimensions for BasicVar arrays vs ev_ArrayIds is as follows:
  //    given some array[A][B][C]
  // In the ev_ArrayId::GetNumPoints(int dim) function:
  //    A is index 0, B is index 1 and C is index 2
  // But in the BasicVar array GetSize(int dim) function:
  //    C is index 1, B is index 2, A is index 3
  // These variable names correspond to the index names illustrated above
  int dimA = 0;
  int dimB = 0;
  int dimC = 0;
  bool isMultiSite = false;
  std::vector<int> list_size;

  SV_CONFIG varConfig = var.GetConfig();
  switch (varConfig) {
    case SV_ARRAY_S1D:
    {
      BVS1D &s1d = (BVS1D &)var;
      dimA = s1d.GetSize();
      break;
    }
    case SV_ARRAY_S2D:
    {
      BVS2D &s2d = (BVS2D &)var;
      dimA = s2d.GetSize(2);
      dimB = s2d.GetSize(1);
      break;
    }
    case SV_ARRAY_S3D:
    {
      BVS3D &s3d = (BVS3D &)var;
      dimA = s3d.GetSize(3);
      dimB = s3d.GetSize(2);
      dimC = s3d.GetSize(1);
      break;
    }
    case SV_ARRAY_M1D:
    {
      BVM1D &m1d = (BVM1D &)var;
      dimA = m1d.GetSize();
      isMultiSite = true;
      break;
    }
    case SV_ARRAY_M2D:
    {
      BVM2D &m2d = (BVM2D &)var;
      dimA = m2d.GetSize(2);
      dimB = m2d.GetSize(1);
      isMultiSite = true;
      break;
    }
    case SV_ARRAY_M3D:
    {
      BVM3D &m3d = (BVM3D &)var;
      dimA = m3d.GetSize(3);
      dimB = m3d.GetSize(2);
      dimC = m3d.GetSize(1);
      isMultiSite = true;
      break;
    }
    case SV_LIST_S:
    {
      BVSL &sl = (BVSL&)var;
      dimA = sl.GetSize();
      break;
    }
    case SV_LIST_M:
    {
      BVML &ml = (BVML&)var;
      IntM sizeML = ml.GetSize();
      list_size.resize(EV_CURTP -> GetLoadedSites().GetMaxSite() + 1, 0);
      int maxSize = 0;
      ev_SiteIterator Iter(sites);
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        int size = sizeML[evSiteToSITE(site)];
        list_size[site] = size;
        if (size > maxSize) {
          maxSize = size;
        }
      }
      dimA = maxSize;
      isMultiSite = true;
      break;
    }
    default:
      // called for the wrong type
      return false;
  }

  if (dimA <= 0) {
    status = false; // if empty return false so the caller can make an INVALID_ARRAY
  }
  else {
    arrayId.SetMultiSiteFlag(isMultiSite);

    // subtracting one because this is the max coordinate, not the size
    // this also means that -1 will get passed in for any dimensions we don't have
    // and that's what I want
    ev_ArrayCoordinate maxCoord(dimA-1, dimB-1, dimC-1);
    arrayId.SetNumPoints(maxCoord);

    switch (varConfig) {
      case SV_ARRAY_S1D:
      case SV_LIST_S:
      {
        ev_ArrayCoordinate dummyCoord; // for 1d, empty coordinate is offset 0 into data
        status = CopyBackDoorIntoArrayId<BPT, EPT>(var, arrayId, dummyCoord, getArrayFn,
                                                   1, convFunc);
        break;
      }
      case SV_ARRAY_S2D:
      {
        BVS2D &s2d = (BVS2D &)var;
        for (int i = 0; i < dimA; i++) {
          ev_ArrayCoordinate subArrayCoord(i);
          bool stat =
            CopyBackDoorIntoArrayId<BPT, EPT>(s2d[i], arrayId, subArrayCoord, getArrayFn,
                                              1, convFunc);
          if (!stat)
            status = false;
        }
        break;
      }
      case SV_ARRAY_S3D:
      {
        BVS3D &s3d = (BVS3D &)var;
        for (int i = 0; i < dimA; i++) {
          BVS2D s2d = s3d[i];
          for (int j = 0; j < dimB; j++) {
            ev_ArrayCoordinate subArrayCoord(i, j);
            bool stat =
              CopyBackDoorIntoArrayId<BPT, EPT>(s2d[j], arrayId, subArrayCoord, getArrayFn, 
                                                1, convFunc);
            if (!stat)
              status = false;
          }
        }
        break;
      }
      case SV_ARRAY_M1D:
      {
        BVM1D &m1d = (BVM1D &)var;
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          ev_ArrayCoordinate dummyCoord; // for 1d, empty coord is offset 0 into data
          bool stat =
            CopyBackDoorIntoArrayId<BPT, EPT>(m1d[evSiteToSITE(site)], arrayId, dummyCoord, getArrayFn, 
                                              site, convFunc);
          if (!stat)
            status = false;
        }
        break;
      }
      case SV_LIST_M:
      {
        BVML &ml = (BVML &)var;
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          // Note that we sized the array in the ArrayId to be the maximum size
          // across the sites. This API is just bookkeeping so we know how many we
          // actually filled in -- the underlying DataArray does not do anything with it.
          arrayId.SetNumPointsInSite((int)list_size[evSiteToSITE(site)], site);

          ev_ArrayCoordinate dummyCoord; // for 1d, empty coord is offset 0 into data
          bool stat =
            CopyBackDoorIntoArrayId<BPT, EPT>(ml[evSiteToSITE(site)], arrayId, dummyCoord, getArrayFn, 
                                              site, convFunc);
          if (!stat)
            status = false;
        }
        break;
      }
      case SV_ARRAY_M2D:
      {

        BVM2D &m2d = (BVM2D &)var;
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          BVS2D s2d = m2d[evSiteToSITE(site)];
          for (int i = 0; i < dimA; i++) {
            ev_ArrayCoordinate subArrayCoord(i);
            bool stat = CopyBackDoorIntoArrayId<BPT, EPT>(s2d[i], arrayId, subArrayCoord,
                                                          getArrayFn, site, convFunc);
            if (!stat)
              status = false;
          }
        }
        break;
      }
      case SV_ARRAY_M3D:
      {
        BVM3D &m3d = (BVM3D &)var;
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          BVS3D s3d = m3d[evSiteToSITE(site)];
          for (int i = 0; i < dimA; i++) {
            BVS2D s2d = s3d[i];
            for (int j = 0; j < dimB; j++) {
              ev_ArrayCoordinate subArrayCoord(i, j);
              bool stat = CopyBackDoorIntoArrayId<BPT, EPT>(s2d[j], arrayId, subArrayCoord, 
                                                            getArrayFn, site, convFunc);
              if (!stat)
                status = false;
            }
          }
        }
        break;
      }
      default:
        status = false; 
        break;
    }
  }

  return status;
}


// BVS1D == BasicVar Single-site 1D Array Type
// BVM1D == BasicVar Multi-site 1D Array Type
// BVS2D == BasicVar Single-site 2D Array Type
// BVM2D == BasicVar Multi-site 2D Array Type
// BVS3D == BasicVar Single-site 3D Array Type
// BVM3D == BasicVar Multi-site 3D Array Type
// BLSL  == BasicVar SL Array Type
// BLML  == BasicVar ML Array Type
// BPT   == C++ Primitive Type stored in BasicVar Array
// APT   == C++ Primitive Type stored in ArrayId
//
template <typename BVS1D, typename BVM1D, typename BVS2D, typename BVM2D,
          typename BVS3D, typename BVM3D, typename BVSL, typename BVML,
          typename BPT, typename APT>
bool AssignArrayIdToBVArray(ev_ArrayId *aids, BasicVar &var, const Expr &expr,
                            APT* (ev_ArrayId::*getArrayFn)(ev_SiteNumber),
                            const ev_SiteInfo &sites, ExprValueConversionFn convFunc,
                            SV_CONFIG varConfig)
{
  // Because I moved the consistency check that was mid-way down into
  // AidToBasicVarArray status is now true by default unless the translation code
  // ends up setting it to false.
  bool status = true;

  ev_SiteNumber firstSite = sites.GetFirstValidSite();
  bool isMultiSite = aids[firstSite].MultiSiteEnabled();
  int firstNumPoints = aids[firstSite].GetNumPoints();

  // Note -- I am doing the setup in the switch below before the intermediate error
  // checking intentionally so that errors result in clearing the previous contents
  // of the BasicVar array.
  // Also, I am assuming for the array configurations, all of the array ids are going 
  // to have the same number of points until I get a use case that proves otherwise.
  switch(varConfig) {
    case SV_ARRAY_S1D:
    {
      BVS1D s1d(firstNumPoints);
      var = s1d;
      break;
    }
    case SV_ARRAY_S2D:
    {
      BVS2D s2d(aids[firstSite].GetNumPoints(0), aids[firstSite].GetNumPoints(1));
      var = s2d;
      break;
    }
    case SV_ARRAY_S3D:
    {
      BVS3D s3d(aids[firstSite].GetNumPoints(0), aids[firstSite].GetNumPoints(1), 
                aids[firstSite].GetNumPoints(2));
      var = s3d;
      break;
    }
    case SV_ARRAY_M1D:
    {
      BVM1D m1d(firstNumPoints);
      // SPR 131137: when we come through here for 1 site (and probably for 
      // any subset of the active sites too), we don't want to clear out the 
      // values in the other sites. If we did "var = m1d" below, then 
      // BasicVar::operator= clears itself, and then the assignment will only
      // assign the current active sites. But if we cast it to the actual 
      // multi-site variable, the BVM1D in this case, then that operator= 
      // retains what is in any other sites. 
      if (var.GetConfig() == m1d.GetConfig() && var.GetType() == m1d.GetType())
        (BVM1D &)(var) = m1d;
      else
        var = m1d;
      break;
    }
    case SV_ARRAY_M2D:
    {
      BVM2D m2d(aids[firstSite].GetNumPoints(0), aids[firstSite].GetNumPoints(1));
      if (var.GetConfig() == m2d.GetConfig() && var.GetType() == m2d.GetType())
        (BVM2D &)(var) = m2d;  // See comment for SV_ARRAY_M1D above
      else
        var = m2d;
      break;
    }
    case SV_ARRAY_M3D:
    {
      BVM3D m3d(aids[firstSite].GetNumPoints(0), aids[firstSite].GetNumPoints(1), 
                aids[firstSite].GetNumPoints(2));
      if (var.GetConfig() == m3d.GetConfig() && var.GetType() == m3d.GetType())
        (BVM3D &)(var) = m3d;  // See comment for SV_ARRAY_M1D above
      else
        var = m3d;
      break;
    }

    // at least for now, the data in the SL/ML is contiguous just like S1D/M1D
    // so for now they can use the same copy mechanism
    case SV_LIST_S:
    {
      BVSL sl(firstNumPoints);
      var = sl;
      break;
    }
    case SV_LIST_M:
    {
      BVML ml;
      ev_SiteIterator Iter(sites);
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        ml[evSiteToSITE(site)].Resize(aids[site].GetNumPointsInSite(site));
      }
      if (var.GetConfig() == ml.GetConfig() && var.GetType() == ml.GetType())
        (BVML &)(var) = ml;   // See comment for SV_ARRAY_M1D above
      else
        var = ml;
      break;
    }
    default:
      break;
  }

  // I moved the consistency check that was here into the caller AidToBasicVarArray

  if (status) {
    switch(varConfig) {
      case SV_ARRAY_S1D:
      case SV_ARRAY_S2D:
      case SV_ARRAY_S3D:
      case SV_LIST_S:
      {
        // if the expression Array is multi-site, then the rule is that all the
        // values must be the same across the sites in order to assign this to a
        // single-site SV.- so make sure.
        bool allValsSame = true;
        if (isMultiSite) {
          ev_SiteIterator Iter(sites);
          ev_SiteNumber site = Iter.Start();
          APT *firstArray = (aids[site].*getArrayFn)(site);
          if (firstArray == NULL)
            status = false;
          for (; !Iter.Done()  &&  allValsSame  &&  status; site = Iter.Next()) {
            int nextNumPoints = aids[site].GetNumPointsInSite(site);
            allValsSame = (firstNumPoints == nextNumPoints);
            if (allValsSame) {
              APT *nextArray = (aids[site].*getArrayFn)(site);
              if (nextArray == NULL)
                status = false;
              else
                allValsSame = 
                  (memcmp(firstArray, nextArray, sizeof(APT)*firstNumPoints) == 0);
            }
          }
        }

        if (status && allValsSame && firstNumPoints == 1) {
          APT *primitiveArray = (aids[firstSite].*getArrayFn)(firstSite);
          if (primitiveArray != NULL) {
            if (varConfig == SV_ARRAY_S1D) {
              BVS1D &s1d = (BVS1D &)var;
              s1d = primitiveArray[0];
            }
            else if (varConfig == SV_ARRAY_S2D) {
              BVS2D &s2d = (BVS2D &)var;
              s2d = primitiveArray[0];
            }
            else if (varConfig == SV_ARRAY_S3D) {
              BVS3D &s3d = (BVS3D &)var;
              s3d = primitiveArray[0];
            }
            else if (varConfig == SV_LIST_S) {
              BVSL &sl = (BVSL &)var;
              sl = primitiveArray[0];
            }
          }
          else
            status = false;
        }
        else if (status && allValsSame) {
          status = 
            CopyArrayIdIntoBackDoor<APT, BPT>(var, aids[firstSite], getArrayFn, firstSite,
                                              convFunc);
        }
        else if (status) {
          // allVals not the same
          MultiExprInSingleSVError(expr.GetName());
          status = false;
        }

        break;
      }
      case SV_ARRAY_M1D:
      {
        BVM1D &m1d = (BVM1D &)var;

        if (!isMultiSite &&  firstNumPoints == 1) {
          APT *primitiveArray = (aids[firstSite].*getArrayFn)(1);
          if (primitiveArray != NULL)
            m1d = primitiveArray[0];
          else
            status = false;
        }
        else {
          ev_SiteIterator Iter(sites);
          for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            status = CopyArrayIdIntoBackDoor<APT, BPT>(m1d[evSiteToSITE(site)], aids[site], getArrayFn, site, convFunc);
          }
        }
        break;
      }
      case SV_LIST_M:
      {
        BVML &ml = (BVML &)var;

        if (!isMultiSite  &&  firstNumPoints == 1) {
          APT *primitiveArray = (aids[firstSite].*getArrayFn)(1);
          if (primitiveArray != NULL)
            ml = primitiveArray[0];
          else
            status = false;
        }
        else {
          ev_SiteIterator Iter(sites);
          for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            status = CopyArrayIdIntoBackDoor<APT, BPT>(ml[evSiteToSITE(site)], aids[site], getArrayFn, site, convFunc);
          }
        }
        break;
      }
      case SV_ARRAY_M2D:
      {
        BVM2D &m2d = (BVM2D &)var;
        if (!isMultiSite  &&  firstNumPoints == 1) {
          APT *primitiveArray = (aids[firstSite].*getArrayFn)(1);
          if (primitiveArray != NULL)
            m2d = primitiveArray[0];
          else
            status = false;
        }
        else {
          ev_SiteIterator Iter(sites);
          for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            status = CopyArrayIdIntoBackDoor<APT, BPT>(m2d[evSiteToSITE(site)], aids[site], getArrayFn, site, convFunc);
          }
        }
        break;
      }
      case SV_ARRAY_M3D:
      {
        BVM3D &m3d = (BVM3D &)var;
        if (!isMultiSite  &&  firstNumPoints == 1) {
          APT *primitiveArray = (aids[firstSite].*getArrayFn)(1);
          if (primitiveArray != NULL)
            m3d = primitiveArray[0];
          else
            status = false;
        }
        else {
          ev_SiteIterator Iter(sites);
          for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            status = CopyArrayIdIntoBackDoor<APT, BPT>(m3d[evSiteToSITE(site)], aids[site], getArrayFn, site, convFunc);
          }
        }
        break;
      }
      default:
        status = false;
        break;
    }
  }

  return status;
}


//////////////////////////////////////////////////////////////////////////////////
//
//           Scalar Translation Template Helpers
//
//////////////////////////////////////////////////////////////////////////////////

//
// PT   == C++ Primitive Type
//
template <typename PT> bool ValuesAreEqual(PT val1, PT val2)
{
  return val1 == val2;
}

template <> bool ValuesAreEqual(const char *val1, const char *val2)
{
  // both null -- treat as equal
  if (val1 == NULL && val2 == NULL)
    return true;

  // one is null and the other is not (otherwise first compare would have been true)
  // so these are not equal
  if (val1 == NULL || val2 == NULL)
    return false;

  // otherwise do string compare
  return (strcmp(val1, val2) == 0);
}

template <typename PT>
bool GetSingleValue(const Expr &expr, 
                    PT (Expr::*valueFn)(ev_SiteNumber) const,
                    const ev_SiteInfo &sites,
                    PT &value, bool isPin = false)
{
  bool valueIsGood = true;

  PT exprValue;    
  if (expr.IsStatusFlagSet(MULTI_VALUED)) {
    // Assigning a multi-site expr to a single-site SV requires that the values
    // across all the sites be the same.
    ev_SiteIterator Iter(sites);
    ev_SiteNumber site = Iter.Start();
    exprValue = (expr.*valueFn)(site);
    for (; !Iter.Done()  &&  valueIsGood; site = Iter.Next())
      valueIsGood = ValuesAreEqual(exprValue, (expr.*valueFn)(site));

    if (!valueIsGood)
      MultiExprInSingleSVError(expr);
  }
  else
    exprValue = (expr.*valueFn)(1);

  if (valueIsGood)
    valueIsGood = ExprValueIsGood(expr, exprValue, isPin);

  if (valueIsGood)
    value = exprValue;

  return valueIsGood;
}



//
// BVST == BasicVar Single-site Type
// BVMT == BasicVar Multi-site Type
// PT   == C++ Primitive Type
//
template <typename BVST, typename BVMT, typename PT>
bool JamBasicVarIntoExpr(const BasicVar &var, Expr &expr,
                         void (Expr::*jamFn)(PT, ev_SiteNumber),
                         PT badValue,
                         const ev_SiteInfo &sites)
{
  bool status = true;

  ExprValueConversionFn convFunc = expr.GetExprType().GetMethodOutputValueConvFn();

  // when var is not valid, jam the badValue
  PT value = badValue;
  bool varValid = var.Valid();

  SV_CONFIG varConfig = var.GetConfig();

  if (varConfig == SV_SCALAR_S) {
    if (varValid) {
      const BVST &svar = (const BVST &)var;
      value = (PT)svar;

      // If there is a value conversion function, then call it.
      if (convFunc)
        value = ConvertExpressionValue<PT, PT>(value, convFunc);
    }
    (expr.*jamFn)(value, ev_AllSites);
  }
  else if (varConfig == SV_SCALAR_M) {
    const BVMT &mvar = (const BVMT &)var;
    ev_SiteIterator Iter(sites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      if (varValid) {
        value = (PT)mvar[evSiteToSITE(site)];

        // If there is a value conversion function, then call it.
        if (convFunc)
          value = ConvertExpressionValue<PT, PT>(value, convFunc);
      }

      (expr.*jamFn)(value, site);
    }
  }
  else
    status = false;

  return status;
}


// BVST == BasicVar Single-site Type
// BVMT == BasicVar Multi-site Type
// PT   == C++ Primitive Type
//
template <typename BVST, typename BVMT, typename PT>
bool AssignExprToBasicVar(const Expr &expr, BasicVar &var, 
                          PT (Expr::*valueFn)(ev_SiteNumber) const,
                          const ev_SiteInfo &sites, SV_CONFIG varConfig)
{
  bool status = true;

  ExprValueConversionFn convFunc = expr.GetExprType().GetMethodInputValueConvFn();

  if (varConfig == SV_SCALAR_S) {
    
    // Assigning a multi-site expr to a single-site SV requires that the values
    // across all the sites be the same. This checks that and calls ExprValueIsGood.
    PT exprValue;    
    bool valueIsGood = GetSingleValue<PT>(expr, valueFn, sites, exprValue);

    if (valueIsGood) {
      // If there is a value conversion function, then call it.
      if (convFunc)
        exprValue = ConvertExpressionValue<PT, PT>(exprValue, convFunc);

      BVST svar(exprValue);
      var = svar;
    }
    else
      ClearBasicVarData(var);
  }
  else if (varConfig == SV_SCALAR_M) {
    if (expr.IsStatusFlagSet(MULTI_VALUED)) {
      BVMT mvar;
      ev_SiteIterator Iter(sites);
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        PT exprValue = (expr.*valueFn)(site);
        if (ExprValueIsGood(expr, exprValue)) {
          // If there is a value conversion function, then call it.
          if (convFunc)
            exprValue = ConvertExpressionValue<PT, PT>(exprValue, convFunc);

          mvar[evSiteToSITE(site)] = exprValue;
        }
        else
          mvar[evSiteToSITE(site)].Clear();
      }
      if (var.GetConfig() == mvar.GetConfig() && var.GetType() == mvar.GetType())
        (BVMT&)(var) = mvar;
      else
        var = mvar;
    }
    else {
      PT exprValue = (expr.*valueFn)(1);
      if (ExprValueIsGood(expr, exprValue)) {
        // If there is a value conversion function, then call it.
        if (convFunc)
          exprValue = ConvertExpressionValue<PT, PT>(exprValue, convFunc);

        BVMT mvar(exprValue);
        var = mvar;
      }
      else
        ClearBasicVarData(var);
    }
  }
  else
    status = false;

  return status;
}



//////////////////////////////////////////////////////////////////////////////////
//
//           Array Translation Functions 
//
//////////////////////////////////////////////////////////////////////////////////

bool BasicVarArrayToAid(const BasicVar &var, ev_ArrayId &aid, 
                        const ev_SiteInfo &sites, ExprValueConversionFn convFunc)
{
  bool status = false;

  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();

  // template is written to handle 3d arrays when we get them
  // just replace the second copy of the 2D template args below
  switch (varType) {
  case SV_INT:
    status =
      CopyBVArrayIntoAid<IntS1D, IntM1D, IntS2D, IntM2D, 
                         IntS3D, IntM3D,
                         IntSL, IntML, int, int>
      (var, aid, &ev_ArrayId::GetIntArray, sites, convFunc);
    break;
  case SV_UINT:
    status =
      CopyBVArrayIntoAid<UnsignedS1D, UnsignedM1D, UnsignedS2D, UnsignedM2D, 
                         UnsignedS3D, UnsignedM3D,
                         UnsignedSL, UnsignedML, unsigned32, unsigned32>
      (var, aid, &ev_ArrayId::GetUnsignedArray, sites, convFunc);
    break;
  case SV_FLOAT:
  {
    status = 
      CopyBVArrayIntoAid<FloatS1D, FloatM1D, FloatS2D, FloatM2D, 
                         FloatS3D, FloatM3D,
                         FloatSL, FloatML, double, ev_ArrayFloat>
        (var, aid, &ev_ArrayId::GetFloatArray, sites, convFunc);

    break;
  }
  case SV_BOOL:    
    status = 
      CopyBVArrayIntoAid<BoolS1D, BoolM1D, BoolS2D, BoolM2D, 
                         BoolS3D, BoolM3D,
                         IntSL, IntML,     // there is no BoolSL, BoolML,
                         bool, int>
      (var, aid, &ev_ArrayId::GetIntArray, sites, convFunc);
    break;

  case SV_PIN:
    // This is a PinML but not an array on the enVision side - this case is handled
    // by the callers of this function, 1) BasicVarArrayToExpr below, or 
    // 2) UTL_FuncCallExec::ExecuteUserFunction
    break;

  case SV_ENUM:
    status = 
      CopyBVArrayIntoAid<BasicEnumS1D, BasicEnumM1D, BasicEnumS2D, BasicEnumM2D, 
                         BasicEnumS3D, BasicEnumM3D,
                         BasicEnumSL, BasicEnumML,
                         int, int>
      (var, aid, &ev_ArrayId::GetIntArray, sites, convFunc);
    break;

  case SV_STRING:
  case SV_OBJECT:
    // Don't know how to handle these as arrays without array enhancements
  default:
    break;
  }

  return status;
}

static bool BasicVarArrayToExpr(const BasicVar &var, Expr &expr,
                                const ev_SiteInfo &sites, bool isPlainBasicVar)
{
  bool status = false;
  bool unitStatus = true;

  // if the BasicVar is not valid, then jam an invalid ArrayId into the expr
  if (!var.Valid()) {
    expr.Jam(ev_ArrayId(FALSE), sites);
    return false;
  }

  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();

  if (isPlainBasicVar) {
    bool jamTypeStatus = JamExprTypeFromPlainBV(var, expr);
    if (!jamTypeStatus)
      //FIXME
      // I think I should clear the expr here, but I am not sure how
      return false;
  }

  switch (varType) {
    case SV_PIN:
      // The only Pin "array" is a PinML
      // Note that this is not an array on the enVision side -- it is an EXPR_PIN
      if (varConfig == SV_LIST_M) {
        expr.Jam(UTL_GetPgidFromPinML(var.GetPinML())); 
        status = true;
      }
      break;
    case SV_FLOAT:
    {
      StringS bvArrUnits;
      switch (varConfig) {
      case SV_ARRAY_S1D:
        bvArrUnits = ((FloatS1D&)var).GetUnits();
        break;
      case SV_ARRAY_S2D:
        bvArrUnits = ((FloatS2D&)var).GetUnits();
        break;
      case SV_ARRAY_M1D:
        bvArrUnits = ((FloatM1D&)var).GetUnits();
        break;
      case SV_ARRAY_M2D:
        bvArrUnits = ((FloatM2D&)var).GetUnits();
        break;
      case SV_ARRAY_S3D:
        bvArrUnits = ((FloatS3D&)var).GetUnits();
        break;
      case SV_ARRAY_M3D:
        bvArrUnits = ((FloatM3D&)var).GetUnits();
        break;
      case SV_LIST_S:
        bvArrUnits = ((FloatSL&)var).GetUnits();
        break;
      case SV_LIST_M:
        bvArrUnits = ((FloatML&)var).GetUnits();
        break;
      }

      // Set the array units
      const ExprType &jamType = expr.GetJamType();
      if (bvArrUnits.Length() > 0) {
        if (jamType.GetType() == EXPR_ARRAY) {
          const char *newUnits = (const char*)bvArrUnits;

          // only set units that expr recognizes for now -- later if we get user units
          // back online, then this will need to be updated
          const ExprType *indexType = jamType.GetArrayIndexType();
          if (ExprType::isNextWordValidUnit(newUnits) && indexType != NULL) {
            ExprType newDataType(newUnits);
            ExprType newJamType;
            newJamType.SetIndirectType(newDataType);
            newJamType.SetArrayIndexType(*indexType);
            if (!newJamType.Identical(expr.GetJamType())) {
              expr.JamType(newJamType);
              expr.SetNeedsParse();
              expr.GetExprTypeParse(); // force reparse before new value is jammed
            }
          }
        }
        else
          // jam type is not an array -- something is wrong
          unitStatus = false;
      }
      // else if (!jamType.GetIndirectType().HasUnits()) { 
        // FIXME
        // there are no units -- if the expr has units then we need to clear them
        // need to put a fast function in expr_type to find out if the expr has units
        // IsScalar is not sufficient because it won't return true for ratio's, dB, etc.
        // Also, need to do this in all the other unit translation spots.

      //}
      // NO break if status is good -- fall through to copy the data
    }
    default:
    {
      // Get the array type from the jam type of the expression
      // If it is not there that is an error
      if (unitStatus) {
        const ExprType *exprArrayType =  expr.GetJamType().GetIndirectType();
        if (exprArrayType == NULL)
          status = false;
        else {
          ev_ArrayId arrayId(TRUE);
          arrayId.SetDataType(*exprArrayType);
          
          // This part is broken into another function so 
          // UTL_FuncCallExec::ExecuteUserFunction can call it.
          // Note that even though I could get the value conversion function from the
          // ArrayId, I am intentionally getting it from the expr in this layer. 
          // This is because there is no way for UserFunctions to get return value
          // types propagated into the the overall type of the expr that calls it.
          // So wehn they call BasicVarToArraid I don't want the value conversion.
          // Later for both the input parameters and the return value, this will need
          // to be fixed for both scalars and arrays, but for now they need
          // to at least be consistent.
          ExprValueConversionFn convFunc = 
           exprArrayType->GetMethodOutputValueConvFn();
          status = BasicVarArrayToAid(var, arrayId, sites, convFunc);

          // Jam the arrayId into the expr, 
          if (status) {
            if ((varConfig == SV_ARRAY_M1D) || (varConfig == SV_ARRAY_M2D) || (varConfig == SV_ARRAY_M3D))
              expr.Jam(arrayId, sites);
            else
              expr.Jam(arrayId);
          }
        }
      }
      break;
    }
  }

  // if anything went wrong, jam an invalid ArrayId into the expr
  if (!status) {
    expr.Jam(ev_ArrayId(FALSE), sites);
  }

  return status;
}

bool AidToBasicVarArray(ev_ArrayId *aids, BasicVar &var, 
                        const ev_SiteInfo &sites, const Expr &expr,
                        const std::type_info *typeInfo,
                        ExprValueConversionFn convFunc, 
                        bool isPlainBasicVar, bool forceM)
{
  bool status = false;
  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();

  // If there is more than one site in the list then the arrays must be
  // multi-site. But it could also be multi-site if there is only one array, so just
  // ask the first array if it is or not. I think it is safe to assume that
  // the arrays across the sites all have the same number of dimensions.
  ev_SiteNumber firstSite = sites.GetFirstValidSite();
  bool isMultiSite = aids[firstSite].MultiSiteEnabled();
  int numDim = aids[firstSite].GetNumDimensions();

  // Make sure all the ArrayIds are valid, that at least one of the arrays has data.
  // Also, even if the expression is not multi-site, the caller fills out the aids
  // site-array of ArrayIds putting the same ArrayId in each site.
  bool valid = true;
  bool haveSomePoints = false;
  ev_SiteIterator Iter(sites);
  for (ev_SiteNumber site = Iter.Start(); valid && !Iter.Done(); site = Iter.Next()) {
    if (!aids[site].IsValid())
      valid = false;
    else if (!haveSomePoints) // make sure at lease one of the arrays has data
      haveSomePoints = (aids[site].GetNumPoints() > 0);
  }

  if (!valid  ||  !haveSomePoints) {
    ClearBasicVarData(var);
    return false;
  }

  // for plain BasicVar, determine config from arrays
  if (isPlainBasicVar){
    if (numDim < 1 || numDim > 3) {
      ClearBasicVarData(var);
      return false;
    }

    if (isMultiSite) {
      if (numDim == 1) {
        bool needML = false;
        ev_SiteIterator Iter(sites);
        ev_SiteNumber site = Iter.Start();
        int pointsPerSite = aids[site].GetNumPointsInSite(site);
        for (; !Iter.Done(); site = Iter.Next()) {
          if (aids[site].GetNumPointsInSite(site) != pointsPerSite) {
            needML = true;
            break;
          }
        }
        if (needML)
          varConfig = SV_LIST_M;
        else
          varConfig = SV_ARRAY_M1D;
      }
      else if (numDim == 2) 
        varConfig = SV_ARRAY_M2D;
      else if (numDim == 3)
        varConfig = SV_ARRAY_M3D;
    }
    else {
      if (numDim == 1) 
        varConfig = (forceM ? SV_ARRAY_M1D : SV_ARRAY_S1D);
      else if (numDim == 2)
        varConfig = (forceM ? SV_ARRAY_M2D : SV_ARRAY_S2D);
      else if (numDim == 3)
        varConfig = (forceM ? SV_ARRAY_M3D : SV_ARRAY_S3D);
    }

  }

  // Make sure the number of dimensions in all of the arrays is consistent with the
  // BasicVar array. 
  ev_SiteIterator Iter2(sites);
  for (ev_SiteNumber site = Iter2.Start(); valid && !Iter2.Done(); site = Iter2.Next()) {
    int numDim = aids[site].GetNumDimensions();
    if (numDim == 1)
      valid = (varConfig == SV_ARRAY_S1D  ||  varConfig == SV_LIST_S ||
               varConfig == SV_ARRAY_M1D  ||  varConfig == SV_LIST_M);
    else if (numDim == 2)
      valid = (varConfig == SV_ARRAY_S2D  ||  varConfig == SV_ARRAY_M2D);
    else if (numDim == 3) 
      valid = (varConfig == SV_ARRAY_S3D  ||  varConfig == SV_ARRAY_M3D);
    else
      valid = false;
  }
  if (!valid) {
    ClearBasicVarData(var);
    return false;
  }


  // for now I am also going to assume the arrays all have the same type 
  // if it turns out they can be different, I'll deal with that when I have a use case
  const ExprType &dtype = aids[firstSite].GetDataType();
  switch (dtype.GetType()) {

  case EXPR_REAL:
  case EXPR_ANY_REAL:
  case EXPR_RATIO:
  case EXPR_EXP_RATIO:
  case EXPR_FS_RATIO:
  case EXPR_DB:
  case EXPR_DB_UNKNOWN_REFERENCE:
  {
    status = 
      AssignArrayIdToBVArray<FloatS1D, FloatM1D, FloatS2D, FloatM2D, 
                             FloatS3D, FloatM3D,
                             FloatSL, FloatML,
                             double, ev_ArrayFloat>
      (aids, var, expr, &ev_ArrayId::GetFloatArray, sites, convFunc, varConfig);

    // if the translation succeeded and the expr has units, then set them in the basic var
    if (status) {
      const char *units = NULL;
      units = dtype.PrintAnyUnit(true);

      if (units != NULL  &&  *units != '\0')
          UTL_SV_Helpers::SetUnits(var,units);
    }

    break;
  }

  case EXPR_BOOLEAN:
    status = AssignArrayIdToBVArray<BoolS1D, BoolM1D, BoolS2D, BoolM2D, 
                                    BoolS3D, BoolM3D,
                                    IntSL, IntML,     // there is no BoolSL, BoolML,
                                    bool, int>
             (aids, var, expr, &ev_ArrayId::GetIntArray, sites, convFunc, varConfig);
    break;

  case EXPR_STRING:
    // Not sure how we will handle the BV string arrays because ArrayIds do not
    // support arrays of strings...
    break;

  case EXPR_PIN:
    break;

  case EXPR_ENUM:
  {
    // I can't use the template here because the enum array ctor needs to
    // be passed the type info

    // Make sure we have the type info.
    if (typeInfo != NULL) 
      status = true;

    if (status) {
      int firstNumPoints = aids[firstSite].GetNumPoints();

      switch(varConfig) {
        case SV_ARRAY_S1D:
        case SV_ARRAY_S2D:
        case SV_ARRAY_S3D:
        case SV_LIST_S:
        {
          switch (varConfig) {
            case SV_ARRAY_S1D:
            {
              BasicEnumS1D s1d(*typeInfo, firstNumPoints);
              var = s1d;
              break;
            }
            case SV_ARRAY_S2D:
            {
              BasicEnumS2D s2d(*typeInfo, aids[firstSite].GetNumPoints(0), 
                               aids[firstSite].GetNumPoints(1));
              var = s2d;
              break;
            }
            case SV_ARRAY_S3D:
            {
              BasicEnumS3D s3d(*typeInfo, aids[firstSite].GetNumPoints(0), 
                               aids[firstSite].GetNumPoints(1),
                               aids[firstSite].GetNumPoints(2));
              var = s3d;
              break;
            }
            case SV_LIST_S:
            {
              BasicEnumSL enumSL(*typeInfo, firstNumPoints);
              var = enumSL;
              break;
            }
          }

          // if the expression Array is multi-site, then the rule is that all the
          // values must be the same across the sites in order to assign this to a
          // single-site SV.- so make sure.
          bool allValsSame = true;
          if (isMultiSite) {
            ev_SiteIterator Iter(sites);
            ev_SiteNumber site = Iter.Start();
            int *firstArray = aids[site].GetIntArray(site);
            if (firstArray == NULL)
              status = false;
            for (; !Iter.Done()  &&  allValsSame  &&  status; site = Iter.Next()) {
              int nextNumPoints = aids[site].GetNumPointsInSite(site);
              allValsSame = (firstNumPoints == nextNumPoints);
              if (allValsSame) {
                int *nextArray = aids[site].GetIntArray(site);
                if (nextArray == NULL)
                  status = false;
                else
                  allValsSame = 
                    (memcmp(firstArray, nextArray, sizeof(int)*firstNumPoints) == 0);
              }
            }
          }

          if (status && allValsSame  && firstNumPoints == 1) {
            int *primitiveArray = aids[firstSite].GetIntArray(); 
            switch (varConfig) {
              case SV_ARRAY_S1D:
              {
                BasicEnumS1D &s1dRef = (BasicEnumS1D &)var;
                s1dRef = primitiveArray[0];
                break;
              }
              case SV_ARRAY_S2D:
              {
                BasicEnumS2D &s2dRef = (BasicEnumS2D&)var;
                s2dRef = primitiveArray[0];
                break;
              }
              case SV_ARRAY_S3D:
              {
                BasicEnumS3D &s3dRef = (BasicEnumS3D&)var;
                s3dRef = primitiveArray[0];
                break;
              }
              case SV_LIST_S:
              {
                BasicEnumSL &enumSLRef = (BasicEnumSL &)var;
                enumSLRef = primitiveArray[0];
                break;
              }
            }
          }
          else if (status && allValsSame) {
            status = CopyArrayIdIntoBackDoor<int, int>(var, aids[firstSite], 
                                                       &ev_ArrayId::GetIntArray,
                                                       1, NULL);
          }
          else if (status) {
            // allVals not same
            MultiExprInSingleSVError(expr.GetName());
            status = false;
          }
          break;
        }
        case SV_ARRAY_M1D:
        {
          BasicEnumM1D m1d(*typeInfo, firstNumPoints);
          if (!isMultiSite  &&  firstNumPoints == 1) {
            int *primitiveArray = aids[firstSite].GetIntArray();
            if (primitiveArray != NULL)
              m1d = primitiveArray[0];
            else
              status = false;
            var = m1d;
          }
          else {
            ev_SiteIterator Iter(sites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
              BasicEnumS1DRef s1d = m1d[evSiteToSITE(site)];
              status = CopyArrayIdIntoBackDoor<int, int>(s1d, aids[site], 
                                                         &ev_ArrayId::GetIntArray,
                                                         site, NULL);
            }
            var = m1d;
          }
          break;
        }
        case SV_ARRAY_M2D:
        {
          BasicEnumM2D m2d(*typeInfo, aids[firstSite].GetNumPoints(0), 
                           aids[firstSite].GetNumPoints(1));
          if (!isMultiSite  &&  firstNumPoints == 1) {
            int *primitiveArray = aids[firstSite].GetIntArray();
            if (primitiveArray != NULL)
              m2d = primitiveArray[0];
            else
              status = false;
            var = m2d;
          }
          else {
            ev_SiteIterator Iter(sites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
              BasicEnumS2DRef s2d = m2d[evSiteToSITE(site)];
              status = CopyArrayIdIntoBackDoor<int, int>(s2d, aids[site], 
                                                         &ev_ArrayId::GetIntArray,
                                                         site, NULL);
            }
            var = m2d;
          }
          break;
        }
        case SV_ARRAY_M3D:
        {
          BasicEnumM3D m3d(*typeInfo, aids[firstSite].GetNumPoints(0), 
                           aids[firstSite].GetNumPoints(1),aids[firstSite].GetNumPoints(2));
          if (!isMultiSite  &&  firstNumPoints == 1) {
            int *primitiveArray = aids[firstSite].GetIntArray();
            if (primitiveArray != NULL)
              m3d = primitiveArray[0];
            else
              status = false;
            var = m3d;
          }
          else {
            ev_SiteIterator Iter(sites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
              BasicEnumS3DRef s3d = m3d[evSiteToSITE(site)];
              status = CopyArrayIdIntoBackDoor<int, int>(s3d, aids[site], 
                                                         &ev_ArrayId::GetIntArray,
                                                         site, NULL);
            }
            var = m3d;
          }
          break;
        }
        case SV_LIST_M:
        {
          BasicEnumML enumML(*typeInfo, firstNumPoints);
          if (!isMultiSite  &&  firstNumPoints == 1) {
            int *primitiveArray = aids[firstSite].GetIntArray();
            if (primitiveArray != NULL)
              enumML = primitiveArray[0];
            else
              status = false;
            var = enumML;
          }
          else {
            ev_SiteIterator Iter(sites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
              BasicEnumSLRef enumSL = enumML[evSiteToSITE(site)];
              status = CopyArrayIdIntoBackDoor<int, int>(enumSL, aids[site], 
                                                         &ev_ArrayId::GetIntArray,
                                                         site, NULL);
            }
            var = enumML;
          }
          break;
        }
        default:
          status = false;
          break;
      }
    }
    break;
  }
  case EXPR_INTEGER:
    status = AssignArrayIdToBVArray<IntS1D, IntM1D, IntS2D, IntM2D, 
                                    IntS3D, IntM3D,
                                    IntSL, IntML,
                                    int, int>
             (aids, var, expr, &ev_ArrayId::GetIntArray, sites, convFunc, varConfig);
    break;
  case EXPR_UNSIGNED:
    status = AssignArrayIdToBVArray<UnsignedS1D, UnsignedM1D, UnsignedS2D, UnsignedM2D, 
                                    UnsignedS3D, UnsignedM3D,
                                    UnsignedSL, UnsignedML,
                                    unsigned32, unsigned32>
             (aids, var, expr, &ev_ArrayId::GetUnsignedArray, sites, convFunc, varConfig);
    break;
  case EXPR_PAT_LABEL:
  case EXPR_ARRAY:
  case EXPR_OBJECT_REF:
  case EXPR_ANY_OBJECT_REF:
    // FINISH ME
    break;

  default:
    break;
  }

  // if anything went wrong, clear the data from the BasicVar
  if (!status)
    ClearBasicVarData(var);

  return status;
}


bool AidToBasicVarArray(ev_ArrayId &aid, BasicVar &var, 
                        const ev_SiteInfo &sites, const Expr &expr,
                        const std::type_info *typeInfo,
                        ExprValueConversionFn convFunc, 
                        bool isPlainBasicVar)
{
  // As of this writing (9/2010) this version is only being called from the
  // UserFunction arg translator and it only passes in one site.  But write it to
  // handle multiple sites in case that changes.
  //
  // I do not want this to be a local variable like this:
  //     ev_ArrayId aids[ev_MaxSite]
  // because I do not want to incure the contruction/destruction hit everytime this
  // function is called. And I cannot make it like this:
  //     static ev_ArrayId aids[ev_MaxSite]
  // because ArrayId destruction tries to access shared memory and by the time the
  // static destructors go off, shared memory is gone. So I had to make it a static
  // pointer that I allocate once and never delete.
  static ev_ArrayId *aids = NULL;
  if (aids == NULL) aids = new ev_ArrayId[ev_MaxSite];

  ev_SiteIterator Iter(sites);
  for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    aids[site] = aid;
  }

  return AidToBasicVarArray(aids, var, sites, expr, typeInfo, convFunc, isPlainBasicVar, false);
}


static bool ExprToBasicVarArray(const Expr &expr, BasicVar &var, 
                                const ev_SiteInfo &sites,
                                const std::type_info *typeInfo,
                                bool intoObject, bool isPlainBasicVar, bool forceM = false)
{
  
  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();

  ExprFundementalType fType = expr.GetFundementalType();

  // Need to handle PinML special case here -- it is not really an "L"
  if (fType == EXPR_PIN && varType == SV_PIN  &&  varConfig == SV_LIST_M) {
    // Just like the "L", the "M" in PinML is a misnomer -- it is in fact a single pgid
    // so if the expr is multi-site it must have the same pgid across all the sites
    int intVal;
    bool valueIsGood = GetSingleValue<int>(expr, &Expr::GetIntValue, sites, intVal, true);
    if (valueIsGood)
      var = UTL_GetPinMLFromPgid(intVal);
    else
      ClearBasicVarData(var);
    return true;
  }
  else if (fType != EXPR_ARRAY) { // otherwise if expr is not an array bail out
    ClearBasicVarData(var);
    return false;
  }

  // It is possible that some of the sites (but not all) need eval. I saw this when
  // loading in an expr like "Site(1.1,1.2,1.3)" -- when this expr is loaded and
  // tries to eval, only site 1 will get its value set -- maybe there isn't an active 
  // adapterboard yet (not sure). But the upshot is that if I just do this:
  //    ev_ArrayId aid = expr.GetArrayId();
  // that will only evaluate site 1, and the array data in the array id will not be
  // set properly for the other sites if they still need eval.
  //
  // The only way I can find around it is to get the array id for each site in turn.
  //
  // Also I had to update this code to allow for different array ids per site when
  // I debugged SPR131238 and realized that the new code I added to allow float, int 
  // and unsigned arrays to be used interchangeably can result in this case -- I have
  // to copy the data into a new id, so all the sites end up in their own id instead
  // of in the id that is cached in the rpn node. 
  //
  // I do not want this to be a local variable like this:
  //     ev_ArrayId aids[ev_MaxSite]
  // because I do not want to incure the contruction/destruction hit everytime this
  // function is called. And I cannot make it like this:
  //     static ev_ArrayId aids[ev_MaxSite]
  // because ArrayId destruction tries to access shared memory and by the time the
  // static destructors go off, shared memory is gone. So I had to make it a static
  // pointer that I allocate once and never delete.
  static ev_ArrayId *aids = NULL;
  if (aids == NULL) aids = new ev_ArrayId[ev_MaxSite+1];
  ev_SiteIterator Iter(sites);
  for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    aids[site] = expr.GetArrayId(site);
  }

  // I split the rest of this function out so User Function translation could use it
  // Note that even though I could get the value conversion function from the
  // ArrayId, I am intentionally getting it from the expr in this layer. 
  // This is because the UserFunction parameter translation has no type information
  // available for scalars and therefore cannot do value conversions for thos
  // args. If I get the conversion function from the ArrayId then those values would
  // get converted in UserFunction args and that would not be consistent.
  // Later we need to solve this for both scalars and arrays, but for now they need
  // to at least be consistent.
  ExprValueConversionFn convFunc = expr.GetExprType().GetMethodInputValueConvFn();

  return AidToBasicVarArray(aids, var, sites, expr, typeInfo, convFunc, isPlainBasicVar, forceM);
}




//////////////////////////////////////////////////////////////////////////////////
//
//           Scalar Translation Functions 
//
//////////////////////////////////////////////////////////////////////////////////

static bool BasicVarScalarToExpr(const BasicVar &var, Expr &expr,
                                 const ev_SiteInfo &sites, bool isPlainBasicVar)
{
  bool status = false;

  SV_TYPE varType = var.GetType();
  SV_CONFIG varConfig = var.GetConfig();

  if (isPlainBasicVar && var.GetText() == "UTL_VOID")
  {
      expr.UnJam();
      return true;
  }
  if (isPlainBasicVar) {
    bool jamTypeStatus = JamExprTypeFromPlainBV(var, expr);
    if (!jamTypeStatus)
      //FIXME
      // I think I should clear the expr here, but I am not sure how
      return false;
  }

  switch (varType) {
    // The compiler is resolving which overloaded version of Jam to call in all the
    // cases below (except string which explicitly passes in JamString
    // If we run into problems with the compiler not resolving the Jam function
    // correctly, then code like this could be added to every case to be more
    // explicit, e.g. in the case of SV_INT, declare this and pass "fn" to the 
    // template function instead of "&Expr:Jam"
    // 
    //    typedef void (Expr::*Fn)(int, ev_SiteNumber);
    //    static Fn fn = &Expr::Jam;
    //
  case SV_INT:
  {
    status = JamBasicVarIntoExpr<IntS, IntM, int>(var, expr, &Expr::Jam, 
                                                  TR_NO_INT, sites);
    break;
  }
  case SV_UINT:
  {
    // I can't use the template here because the unsigned bad value is not an
    // unsigned (it is TR_NO_FLOAT) so it doesn't fit the mold.
    bool varValid = var.Valid();
    status = true;
    if (varConfig == SV_SCALAR_S) {
      if (varValid) {
        const UnsignedS &svar = (const UnsignedS &)var;
        expr.Jam((unsigned)svar);
      }
      else
        // the bad value for unsigned has to be out of the unsigned range 
        expr.Jam(TR_NO_FLOAT);
    }
    else if (varConfig == SV_SCALAR_M) {
      const UnsignedM &mvar = (const UnsignedM &)var;
      ev_SiteIterator Iter(sites);
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (varValid) 
          expr.Jam((unsigned)mvar[evSiteToSITE(site)], site);
        else
          expr.Jam(TR_NO_FLOAT, site);
      }
    }
    else
      status = false;
    break;
  }
  case SV_FLOAT:
  {
    bool unitStatus = true;
    StringS bvUnits;
    if (varConfig == SV_SCALAR_S)
      bvUnits = ((FloatS&)var).GetUnits();
    else if (varConfig == SV_SCALAR_M)
      bvUnits = ((FloatM&)var).GetUnits();
    else
      unitStatus = false;

    // If the BV has units, set them as the new JamType. 
    // Note that there are only two possibilities for how we got here -- either with
    // an output arg that is a Float SV or one that is a plain BasicVar that the user 
    // set as a Float SV. In the case of the former, the expr fixes its type to
    // ANY_REAL, and in the case of the latter the type is not fixed. Either way, we
    // still want to propagate unit changes. 
    if (bvUnits.Length() > 0) {
      const char *newUnits = (const char*)bvUnits;

      // only set units that expr recognizes for now -- later if we get user units
      // back online, then this will need to be updated
      if (ExprType::isNextWordValidUnit(newUnits)) {
        ExprType newType(newUnits);
        if (!newType.Identical(expr.GetJamType())) {
          expr.JamType(newType);
          expr.SetNeedsParse();
          expr.GetExprTypeParse(); // need to force reparse before new value is jammed
        }
      }
    }

    if (unitStatus)
      status = JamBasicVarIntoExpr<FloatS, FloatM, double>(var, expr, &Expr::Jam, 
                                                           TR_NO_FLOAT, sites);
    break;
  }
  case SV_STRING:
  {
    status = JamBasicVarIntoExpr<StringS, StringM, const char*>(var, expr, 
                                                                &Expr::JamString, 
                                                                "", sites);
    break;
  }
  case SV_BOOL:    
  {
    status = JamBasicVarIntoExpr<BoolS, BoolM, int>(var, expr, &Expr::Jam, 
                                                    TR_NO_INT, sites);
    break;
  }
  case SV_PIN:
    // There is only PinM, i.e. no such thing as a PinS
    if (varConfig == SV_SCALAR_M) {
      expr.Jam(UTL_GetPgidFromPinML(PinML(var.GetPinM()))); 
      status = true;
    }
    break;

  case SV_OBJECT:
  {
    if (!var.Valid()) {
      expr.Jam((BaseSymbol*)NULL);
      status = true;
    }
    else if (varConfig == SV_SCALAR_S) {
      ObjectS objS = var.GetObjectS();
      BaseSymbol *baseSymbol = UTL_SV_Helpers::GetBaseSymbol((Object)(objS));

      // This does the right thing even if the BaseSymbol is null
      expr.Jam(baseSymbol);    
      status = true;
    }
    else if (varConfig == SV_SCALAR_M) {
      ObjectM objM = var.GetObjectM();

      // ObjectMs can have different object types across the sites, but we can't
      // support that in the expr. So first make sure all the types are the same.
      ev_SiteIterator Iter(sites);
      OBJECT_TYPE objType;
      bool firstSite = true;
      bool typesOk = true;
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done() && typesOk; site = Iter.Next()) {
        OBJECT_TYPE thisObjType = Object(objM[evSiteToSITE(site)]).GetType();
        if (firstSite) {
          objType = thisObjType;
          firstSite = false;
        }
        else if (objType != thisObjType)
          typesOk = false;
      }
      if (typesOk) {
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          ObjectSRef objS = objM[evSiteToSITE(site)];
          BaseSymbol *baseSymbol = UTL_SV_Helpers::GetBaseSymbol((Object)(objS));
          expr.Jam(baseSymbol, site);
        }
        status = true;
      }
      else {
        // Issue error, leave status set to false and clear the values
        DiffObjTypesInObjectMError(expr);

        // this will jam all sites 
        expr.Jam((BaseSymbol*)NULL);
      }
    }
    break;
  }
  case SV_ENUM:
  {
    // BasicEnumS, BasicEnumM
    // The enum type should alread be set and all we should have to do here is get
    // the int out of the enum and jam it into the expr
    // BasicEnums do not have operator int -- that's why I can't use the template
    // function I used for everything else.
    int value = TR_NO_INT;
    bool varValid = var.Valid();
    if (varConfig == SV_SCALAR_S) {
      if (varValid) {
        const BasicEnumS &svar = (const BasicEnumS &)var;
        value = svar.GetIntVal();
      }
      expr.Jam(value);
      status = true;
    }
    else if (varConfig == SV_SCALAR_M) {
      const BasicEnumM &mvar = ( const BasicEnumM &)var;
      ev_SiteIterator Iter(sites);
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        BasicEnumS svar = mvar[evSiteToSITE(site)];
        if (svar.Valid()) {
          value = svar.GetIntVal();
          expr.Jam(value, site);      
        } else {
          expr.Jam(TR_NO_INT, site);
        }
      }
      status = true;
    }

    break;
  }

  default:
    {
      // see if this is an object hiding in a BasicVar
      const utl_StdHdr & varHdr = UTL_SV_Helpers::GetHeader(var);
      if (varHdr.IsObject()) {
        // This is an ObjectAccessor, i.e. Object or one of its subclasses
        const Object *obj = UTL_SV_Helpers::GetObject(var);
        BaseSymbol *baseSymbol = NULL;
        if (obj)
          baseSymbol = UTL_SV_Helpers::GetBaseSymbol(*obj);
          
        // This does the right thing even if the BaseSymbol is null
        expr.Jam(baseSymbol);
        status = true;
      }
      break;
    }
  }

  return status;
}


static bool ExprToBasicVarScalar(const Expr &expr, BasicVar &var, 
                                 const ev_SiteInfo &sites,
                                 const std::type_info *typeInfo,
                                 bool intoObject, bool isPlainBasicVar, bool forceM = false)
{
  bool status = false;
  
  SV_CONFIG varConfig = SV_CONFIG_NONE;
  if (isPlainBasicVar) {
    if (forceM || expr.IsStatusFlagSet (MULTI_VALUED))
      varConfig = SV_SCALAR_M;
    else
      varConfig = SV_SCALAR_S;
  }
  else
    varConfig = var.GetConfig();


  switch (expr.GetFundementalType()) {

  case EXPR_REAL:
  case EXPR_ANY_REAL:
  case EXPR_RATIO:
  case EXPR_EXP_RATIO:
  case EXPR_FS_RATIO:
  case EXPR_DB:
  case EXPR_DB_UNKNOWN_REFERENCE:
  {
    status = 
      AssignExprToBasicVar<FloatS, FloatM, double>(expr, var, &Expr::GetValue, sites, 
                                                   varConfig);

    // if the expr has units, then set them in the basic var
    const char *units = expr.GetExprType().PrintAnyUnit(true);
    if (status && units != NULL  &&  *units != '\0'  &&  var != UTL_VOID)
        UTL_SV_Helpers::SetUnits(var,units);
    break;
  }

  case EXPR_BOOLEAN:
    status = 
      AssignExprToBasicVar<BoolS, BoolM, int>(expr, var, &Expr::GetIntValue, sites, 
                                              varConfig);
    break;
  case EXPR_STRING:
    status = 
      AssignExprToBasicVar<StringS, StringM, const char*>(expr, var, 
                                                          &Expr::GetStringValue, sites, 
                                                          varConfig);
    break;
  case EXPR_PIN:
  {
    // This translates to a PinM -- the "M" is a misnomer -- a PinM is a single pin. 
    // Make sure the expr pgid is for a single pin and if the expr is multi-site, it
    // must have the same pgid across all the sites. The exception to this is if we
    // are translating a plain BasicVar, in which case, it can be a single pin or a
    // pin group -- but for either we just always translate into a PinML.

    if (isPlainBasicVar) {
      var = PinML();
      status = ExprToBasicVarArray(expr, var, sites, typeInfo, intoObject, false);
      break;
    }

    int intVal;
    bool valueIsGood = GetSingleValue<int>(expr, &Expr::GetIntValue, sites, intVal, true);
    if (valueIsGood) {
      // now make sure the Pgid that corresponds to intVal is a single pin
      bool isSinglePin = false;
      EV_Pgid pgid(intVal);
      
      if (pgid.IsPin())
        isSinglePin = true;
      else if (pgid.NumPins() == 1) {
        intVal = pgid.GetPin(0);
        isSinglePin = true;
      }
      if (isSinglePin) {
        utl_StdHdr & varHdr = UTL_SV_Helpers::GetHeader(var);
        varHdr.RD.SetPgid(intVal);
        status = true;
      }
      else
        PinGroupInPinMError(expr);
    }

    break;
  }
  case EXPR_ENUM:
  {
    // Will have to lookup the type info
    if (isPlainBasicVar) {
      const ExprType &eType = expr.GetExprType();
      int enumIndex = eType.GetEnumIndex();
      const char *enumName = ev_EnumTypeName(enumIndex);
      if (enumName != NULL) {
        // strip colon off end
        EV_String enumStr(enumName, strlen(enumName) - 1);
        const UTL_EnumMidData *enumMid = UTL_MidData::FindEnumMid(enumStr);
        if (enumMid)
          typeInfo = enumMid->GetTypeInfo();
      }
    }

    // For enum, the typeinfo is required or else we cannot translate the values
    if (typeInfo != NULL) {
      if (varConfig == SV_SCALAR_S) {
        int exprValue;
        bool valueIsGood = 
          GetSingleValue<int>(expr, &Expr::GetIntValue, sites, exprValue);

        if (valueIsGood)
          var = BasicEnumS(*typeInfo, exprValue);
        else
          ClearBasicVarData(var);
        status = true;
      }
      else if (varConfig == SV_SCALAR_M) {
        if (expr.IsStatusFlagSet(MULTI_VALUED)) {
          BasicEnumM mvar(*typeInfo);
          ev_SiteIterator Iter(sites);
          for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            BasicEnumS &svar = mvar[evSiteToSITE(site)];
            int exprValue = expr.GetIntValue(site);
            if (ExprValueIsGood(expr, exprValue))
              svar = exprValue;
            else
              ClearBasicVarData(svar);
          }
          var = mvar;
        }
        else {
          int exprValue = expr.GetIntValue(1);
          if (ExprValueIsGood(expr, exprValue)) {
            BasicEnumM mvar(*typeInfo, exprValue);
            var = mvar;
          }
          else
            ClearBasicVarData(var);
        }
        status = true;
      }
    }

    break;
  }
  case EXPR_INTEGER:
    status = AssignExprToBasicVar<IntS, IntM, int>(expr, var, &Expr::GetIntValue, sites, 
                                                   varConfig);
    break;

  case EXPR_UNSIGNED:
  {
    // I can't use the template here because GetUnsignedValue does not fit the
    // prototype for the "get" function that is passed in -- instead of returning the 
    // value it returns a bool and the value is passed back out in reference arg when 
    // the value is a valid unsigned. The alternative would have been to write
    // wrappers for all of the other getters that fit the unsigned prototype and I
    // don't want to do that...
    status = true;
    if (varConfig == SV_SCALAR_S) {
      unsigned32 uval;
      bool goodVal = true;
      if (expr.IsStatusFlagSet(MULTI_VALUED)) {
        // Assigning a multi-site expr to a single-site SV requires that the values
        // across all the sites be the same.
        ev_SiteIterator Iter(sites);
        ev_SiteNumber site = Iter.Start();
        goodVal = expr.GetUnsignedValue(uval, site);
        for (; !Iter.Done()  &&  goodVal; site = Iter.Next()) {
          unsigned32 valAtSite;
          goodVal = expr.GetUnsignedValue(valAtSite, site);
          if (goodVal)
            goodVal = (uval == valAtSite);
        }
        if (!goodVal)
          MultiExprInSingleSVError(expr);
      }
      else
        goodVal = expr.GetUnsignedValue(uval);

      if (goodVal) {
        UnsignedS svar(uval);
        var = svar;
      }
      else
        ClearBasicVarData(var);
    }
    else if (varConfig == SV_SCALAR_M) {
      unsigned32 uval;
      if (expr.IsStatusFlagSet(MULTI_VALUED)) {
        UnsignedM mvar;
        ev_SiteIterator Iter(sites);
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
          UnsignedSRef svar = mvar[evSiteToSITE(site)];
          bool goodVal = expr.GetUnsignedValue(uval, site);
          if (goodVal)
            svar = uval;
          else
            ClearBasicVarData(svar);
        }
        var = mvar;
      }
      else {
        bool goodVal = expr.GetUnsignedValue(uval, 1);
        if (goodVal) {
          UnsignedM mvar(uval);
          var = mvar;
        }
        else
          ClearBasicVarData(var);
      }
    }
    else
      status = false;
    break;
  }
  case EXPR_PAT_LABEL:
    // I don't think this exists in BasicVar land - but double check on that
    break;

  case EXPR_ARRAY:
    // this is a type mismatch -- if expr is an EXPR_ARRAY then the BasicVar should
    // also be an array and we should be in the array translator not this one
    break;

  case EXPR_OBJECT_REF:
  case EXPR_ANY_OBJECT_REF:
  {
     // First do multi-valued expression error checking if needed because it is common 
     // for translating into Object and ObjectS
     const char* objName = NULL;
     bool goodVal = false;
     if (expr.IsStatusFlagSet(MULTI_VALUED) &&
         (intoObject  ||  varConfig == SV_SCALAR_S))
     {
       // Assigning a multi-site expr to a single-site SV requires that the values
       // across all the sites be the same.
       ev_SiteIterator Iter(sites);
       ev_SiteNumber site = Iter.Start();
       objName = getObjectName(expr, site);
       goodVal = ExprValueIsGood(expr, objName);
       for (; !Iter.Done()  &&  goodVal; site = Iter.Next()) {
         const char* objNameAtSite = getObjectName(expr, site);
         if (ExprValueIsGood(expr, objNameAtSite))
           goodVal = (strcmp(objName, objNameAtSite) == 0);
         else
           goodVal = false;
       }
       if (!goodVal)
         MultiExprInSingleSVError(expr);
     }
     else {
       objName = getObjectName(expr);
       goodVal = ExprValueIsGood(expr, objName);
     }

     if( intoObject == false ) // should return BasicVar ObjectS or ObjectM, not Object
     {
        status = true;
        if( varConfig == SV_SCALAR_S )
        {
           if( goodVal )
           {
              ObjectS svar( objName );
              var = svar;
           }
           else
              ClearBasicVarData( var );
        }
        else if( varConfig == SV_SCALAR_M || varConfig == SV_CONFIG_NONE )
        {
          if (expr.IsStatusFlagSet(MULTI_VALUED)) {
            ObjectM mvar;
            ev_SiteIterator Iter( sites );
            for(ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
              const char* objName = getObjectName(expr, site);
              ObjectSRef svar = mvar[evSiteToSITE(site)];
              if(ExprValueIsGood(expr, objName))
                svar = objName;
              else
                ClearBasicVarData(svar);
            }
            var = mvar;
          }
          else {
            const char* objName = getObjectName(expr);
            if(ExprValueIsGood(expr, objName)) {
              ObjectM mvar(objName);
              var = mvar;
            }
            else
              ClearBasicVarData(var);
          }
        }
        else
           status = false;
     }
     else 
     {
       // Note, if object can be any type, this will be EV_NOTHING and that will map to
       // OBJ_NO_TYPE so it is still what we want
       ev_type evType = expr.GetExprType().GetObjectGroupType();
       OBJECT_TYPE objType = UTL_MidUtil::EvTypeToObjectType(evType);

       // set up the object
       Object obj(objType);  

       // the Object ctor call above initialized local to true and this object is not 
       // a local one so have to reset that or else assignment from non-local will
       // not work
       utl_StdHdr & paramHdr = UTL_SV_Helpers::GetHeader(obj);
       paramHdr.EO.IsLocal = false;

       // Lock the type if needed
       if (objType != OBJ_NO_TYPE)
         obj.LockType();

       if (goodVal) {
         obj = objName;
       }
       UTL_SV_Helpers::AssignObject(var, obj);
       status = true;
     }
     break;
  }
  default:
    break;
  }

  if (!status)
    ClearBasicVarData(var);

  return status;
    
}


//////////////////////////////////////////////////////////////////////////////////
//
//           ArrayOf Translation Functions 
//
//////////////////////////////////////////////////////////////////////////////////
//
// AOScalarS == ArrayOf Scalar Single-site type
// AOScalarM == ArrayOf Scalar Multi-site Type
// AOS1D == ArrayOf Single-site 1D Array Type
// AOM1D == ArrayOf Multi-site 1D Array Type
// AOSL == ArrayOf Single-site List Type
// AOML ==ArrayOf Multi-site List Type
// DataScalarS == Scalar Single-site Data Type
// DataScalarM == Scalar Multi-site Data Type
// DataS1D == S1D Single-site Data Type
// DataM1D == M1D Multi-site Data Type
// DataSL == SL Single-site Data Type
// DataML == ML Multi-site Data Type
// 

template <typename AOT>
AOT CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  return AOT(arrLen);
}

template <> ArrayOfBasicEnumS CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumS(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumS(UTL_VOID);
}

template <> ArrayOfBasicEnumM CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumM(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumM(UTL_VOID);
}

template <> ArrayOfBasicEnumS1D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumS1D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumS1D(UTL_VOID);
}

template <> ArrayOfBasicEnumM1D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumM1D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumM1D(UTL_VOID);
}

template <> ArrayOfBasicEnumS2D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumS2D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumS2D(UTL_VOID);
}

template <> ArrayOfBasicEnumM2D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumM2D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumM2D(UTL_VOID);
}

template <> ArrayOfBasicEnumS3D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumS3D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumS3D(UTL_VOID);
}

template <> ArrayOfBasicEnumM3D CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumM3D(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumM3D(UTL_VOID);
}

template <> ArrayOfBasicEnumSL CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumSL(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumSL(UTL_VOID);
}

template <> ArrayOfBasicEnumML CreateArrayOf(int arrLen, const std::type_info *typeInfo)
{
  if (typeInfo != NULL)
    return ArrayOfBasicEnumML(*typeInfo, arrLen);
  else
    return ArrayOfBasicEnumML(UTL_VOID);
}

template <typename AOT, typename SVT>
bool ExprToArrayOfHelper(const ev_ArrayOfExpr &exprArray, 
                         BasicVar &var,
                         const ev_SiteInfo &sites, 
                         const std::type_info *typeInfo,
                         bool intoObject,
                         SV_CONFIG svConfig)
{
  bool status = true;

  int arrLen = exprArray.GetLen();

  AOT newArrayOf = CreateArrayOf<AOT>(arrLen, typeInfo);

  for (int i = 0; i < arrLen; i++) {
    bool stat = false;
    Expr *expr = exprArray.GetElement(i);
    if (expr != NULL) {

      if (isInputRefExpr(*expr))
        stat = InputRefToBasicVar(*expr, newArrayOf[i], sites, typeInfo, intoObject, false);
      else if (svConfig == SV_SCALAR_S  ||  svConfig == SV_SCALAR_M)
        stat = ExprToBasicVarScalar(*expr, newArrayOf[i], sites, typeInfo, intoObject, false);
      else
        stat = ExprToBasicVarArray(*expr, newArrayOf[i], sites, typeInfo, intoObject, false);
    }
    if (!stat)
      // set status for any single failure, but don't stop looping
      status = stat;
  }

  var = newArrayOf;

  return status;
}


template <typename AOScalarS, typename AOScalarM, 
          typename AOS1D, typename AOS2D, typename AOS3D, 
          typename AOM1D, typename AOM2D, typename AOM3D,
          typename AOSL, typename AOML,
          typename DataScalarS, typename DataScalarM,
          typename DataS1D, typename DataS2D, typename DataS3D,
          typename DataM1D, typename DataM2D, typename DataM3D,
          typename DataSL, typename DataML>
bool ExprToArrayOf(const ev_ArrayOfExpr &exprArray,
                   BasicVar &var,
                   const ev_SiteInfo &sites, 
                   const std::type_info *typeInfo,
                   bool intoObject)
{
  bool status = true;

  SV_CONFIG arrConfig = var.GetArrayConfig();

  switch (arrConfig) {
    case SV_SCALAR_S:
      status = ExprToArrayOfHelper<AOScalarS, DataScalarS>(exprArray, var, sites,
                                                           typeInfo, intoObject,
                                                           arrConfig);
      break;
    case SV_SCALAR_M:
      status = ExprToArrayOfHelper<AOScalarM, DataScalarM>(exprArray, var, sites,
                                                           typeInfo, intoObject,
                                                           arrConfig);
      break;
    case SV_ARRAY_S1D:
      status = ExprToArrayOfHelper<AOS1D, DataS1D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_ARRAY_S2D:
      status = ExprToArrayOfHelper<AOS2D, DataS2D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_ARRAY_S3D:
      status = ExprToArrayOfHelper<AOS3D, DataS3D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_ARRAY_M1D:
      status = ExprToArrayOfHelper<AOM1D, DataM1D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_ARRAY_M2D:
      status = ExprToArrayOfHelper<AOM2D, DataM2D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_ARRAY_M3D:
      status = ExprToArrayOfHelper<AOM3D, DataM3D>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_LIST_S:
      status = ExprToArrayOfHelper<AOSL, DataSL>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    case SV_LIST_M:
      status = ExprToArrayOfHelper<AOML, DataML>(exprArray, var, sites, typeInfo,
                                                   intoObject, arrConfig);
      break;
    default:
      status = false;
      break;
  }
  
  return status;
}


template <typename AOT>
bool ArrayOfToExprHelper(const BasicVar &var, SV_CONFIG svConfig,
                         ev_ArrayOfExpr &exprArray, const ev_SiteInfo &sites)
{
  bool status = true;

  const AOT &actualArray = (const AOT &)var;
  int svArrLen = actualArray.GetSize();

  // I expect the exprArray to have created all of the expr because only the parent
  // can name them, etc.  Also, I don't expect to hit any null expr -- if I do I
  // can't create it here so in the loops below status is set to to false if there
  // are any, but all that can be are still translated.
  int exprArrLen = exprArray.GetLen();
  if (svArrLen > 0  &&  svArrLen == exprArrLen) {
    for (int i = 0; i < exprArrLen; i++) {
      Expr *expr = exprArray.GetElement(i);
      if (expr != NULL) {
        if (!BasicVarToOutputExpr(actualArray[i], *expr, sites, false))
          status = false;
      }
      else 
        status = false;
    }
  }
  else if (svArrLen == 0) {
    // clear the expr array
    for (int i = exprArrLen - 1; i >= 0; i--)
      exprArray.DeleteElement(i);
  }

  return status;
}



template <typename AOScalarS, typename AOScalarM,
          typename AOS1D, typename AOS2D, typename AOS3D,
          typename AOM1D, typename AOM2D, typename AOM3D,
          typename AOSL, typename AOML>
bool ArrayOfToExpr(const BasicVar &var, ev_ArrayOfExpr &exprArray,
                   const ev_SiteInfo &sites)
{
  bool status = false;

  SV_CONFIG arrConfig = var.GetArrayConfig();

  switch (arrConfig) {
    case SV_SCALAR_S:
      status = ArrayOfToExprHelper<AOScalarS>(var, arrConfig, exprArray, sites);
      break;
    case SV_SCALAR_M:
      status = ArrayOfToExprHelper<AOScalarM>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_S1D:
      status = ArrayOfToExprHelper<AOS1D>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_S2D:
      status = ArrayOfToExprHelper<AOS2D>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_S3D:
      status = ArrayOfToExprHelper<AOS3D>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_M1D:
      status = ArrayOfToExprHelper<AOM1D>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_M2D:
      status = ArrayOfToExprHelper<AOM2D>(var, arrConfig, exprArray, sites);
      break;
    case SV_ARRAY_M3D:
      status = ArrayOfToExprHelper<AOM3D>(var, arrConfig, exprArray, sites);
      break;
    case SV_LIST_S:
      status = ArrayOfToExprHelper<AOSL>(var, arrConfig, exprArray, sites);
      break;
    case SV_LIST_M:
      status = ArrayOfToExprHelper<AOML>(var, arrConfig, exprArray, sites);
      break;
  }

  return status;
}



//////////////////////////////////////////////////////////////////////////////////
//
//           Public API
//
//////////////////////////////////////////////////////////////////////////////////
bool BasicVarToOutputExpr(const BasicVar &var, Expr &expr, bool isPlainBasicVar)
{
  return BasicVarToOutputExpr(var, expr, EV_CURTP->GetActiveSites(), isPlainBasicVar);
}

bool BasicVarToOutputExpr(const BasicVar &var, Expr &expr, const ev_SiteInfo &sites,
                    bool isPlainBasicVar)
{
  bool stat = false;

  if (isOutputRefExpr(expr))
      stat = BasicVarToOutputRef(var, expr, sites, false);

  // this must be an output expr with a pound sign
  else if (expr.IsOutputExpr()) {

    if (BVConfigIsArray(var.GetConfig()))
      stat = BasicVarArrayToExpr(var, expr, sites, isPlainBasicVar);
    else
      stat = BasicVarScalarToExpr(var, expr, sites, isPlainBasicVar);

  }

  return stat;
}


bool ArrayOfBasicVarToExpr(const BasicVar& var,
                           ev_ArrayOfExpr& exprArray, const ev_SiteInfo& sites)
{
    bool      status    = true;
    SV_TYPE   varType   = var.GetType();
    if (varType == SV_ARRAY_OF)
    {
        bool isPlainBasicVar = (var.GetConfig() == SV_CONFIG_NONE && var.GetArrayType() == SV_TYPE_NONE);
        const ArrayOfBasicVar& actualArray = var.GetArrayOfBasicVar();
        int                    svArrLen    = actualArray.GetSize();

        // I expect the exprArray to have created all of the expr because only the parent
        // can name them, etc.  Also, I don't expect to hit any null expr -- if I do I
        // can't create it here so in the loops below status is set to to false if there
        // are any, but all that can be are still translated.
        int exprArrLen = exprArray.GetLen();
        if (svArrLen > 0 && svArrLen == exprArrLen)
        {
            for (int i = 0; i < exprArrLen; i++)
            {
                Expr*     expr      = exprArray.GetElement(i);
                if (expr != NULL)
                {
                    if (!BasicVarToOutputExpr(actualArray[i], *expr, sites, isPlainBasicVar))
                        status = false;
                }
                else
                    status = false;
            }
        }
        else if (svArrLen == 0)
        {
            // clear the expr array
            for (int i = exprArrLen - 1; i >= 0; i--)
                exprArray.DeleteElement(i);
        }
    }
    else
        status = false;
    return status;
}


bool BasicVarToArrayOfOutputExpr(const BasicVar &var, ev_ArrayOfExpr &exprArray,
                                 const ev_SiteInfo &sites)
{
  bool status = true;

  // every element must be an output expr with a pound sign
  int len = exprArray.GetLen();
  for (int i = 0; i < len; i++) {
    Expr *expr = exprArray.GetElement(i);
    if (!expr || !expr->IsOutputExpr())
      return false;
  }

  SV_TYPE arrType = var.GetArrayType();
  switch (arrType) {
    case SV_INT:
      status = ArrayOfToExpr<ArrayOfIntS, ArrayOfIntM, 
                             ArrayOfIntS1D, ArrayOfIntS2D, ArrayOfIntS3D,
                             ArrayOfIntM1D, ArrayOfIntM2D, ArrayOfIntM3D,
                             ArrayOfIntSL, ArrayOfIntML>
               (var, exprArray, sites);
      break;
    case SV_FLOAT:
      status = ArrayOfToExpr<ArrayOfFloatS, ArrayOfFloatM, 
                             ArrayOfFloatS1D, ArrayOfFloatS2D, ArrayOfFloatS3D,
                             ArrayOfFloatM1D, ArrayOfFloatM2D, ArrayOfFloatM3D,
                             ArrayOfFloatSL, ArrayOfFloatML>
               (var, exprArray, sites);
      break;
    case SV_BOOL:
      // There's no ArrayOfBoolSL or ML
      status = ArrayOfToExpr<ArrayOfBoolS, ArrayOfBoolM,
                             ArrayOfBoolS1D, ArrayOfBoolS2D, ArrayOfBoolS3D,
                             ArrayOfBoolM1D, ArrayOfBoolM2D, ArrayOfBoolM3D,
                             ArrayOfBoolS1D, ArrayOfBoolM1D> 
               (var, exprArray, sites);
      break;
    case SV_STRING:
      status = ArrayOfToExpr<ArrayOfStringS, ArrayOfStringM, 
                             ArrayOfStringS1D, ArrayOfStringS2D, ArrayOfStringS3D,
                             ArrayOfStringM1D, ArrayOfStringM2D, ArrayOfStringM3D,
                             ArrayOfStringSL, ArrayOfStringML>
               (var, exprArray, sites);
      break;
    case SV_PIN:
      // there's only ArrayOfPinM and ArrayOfPinML
      status = ArrayOfToExpr<ArrayOfPinM, ArrayOfPinM, 
                             ArrayOfPinML, ArrayOfPinML, ArrayOfPinML,
                             ArrayOfPinML, ArrayOfPinML, ArrayOfPinML,
                             ArrayOfPinML, ArrayOfPinML>
               (var, exprArray, sites);
      break;
    case SV_UINT:
      status = ArrayOfToExpr<ArrayOfUnsignedS, ArrayOfUnsignedM, 
                             ArrayOfUnsignedS1D, ArrayOfUnsignedS2D, ArrayOfUnsignedS3D, 
                             ArrayOfUnsignedM1D, ArrayOfUnsignedM2D, ArrayOfUnsignedM3D,
                             ArrayOfUnsignedSL, ArrayOfUnsignedML>
               (var, exprArray, sites);
      break;
    case SV_OBJECT:
      status = ArrayOfToExpr<ArrayOfObjectS, ArrayOfObjectM, 
                             ArrayOfObjectS1D, ArrayOfObjectS2D, ArrayOfObjectS3D,
                             ArrayOfObjectM1D, ArrayOfObjectM2D, ArrayOfObjectM3D,
                             ArrayOfObjectSL, ArrayOfObjectML>
               (var, exprArray, sites);
      break;
    case SV_ENUM:
      status = ArrayOfToExpr<ArrayOfBasicEnumS, ArrayOfBasicEnumM, 
                             ArrayOfBasicEnumS1D, ArrayOfBasicEnumS2D, ArrayOfBasicEnumS3D,
                             ArrayOfBasicEnumM1D, ArrayOfBasicEnumM2D, ArrayOfBasicEnumM3D,
                             ArrayOfBasicEnumSL, ArrayOfBasicEnumML>
               (var, exprArray, sites);
      break;
    case SV_TYPE_NONE:
      status = ArrayOfBasicVarToExpr(var, exprArray, sites);
      break;
    case SV_ARRAY_OF:
      // there are no ArrayOfs ArrayOfs
    default:
      status = false;
      break;
  }

  return status;
}

bool ExprToBasicVar(const Expr &expr, BasicVar &var, 
                    const std::type_info *typeInfo, bool intoObject,
                    bool isPlainBasicVar, bool forceM)
{
   return ExprToBasicVar(expr, var, EV_CURTP->GetActiveSites(), typeInfo, intoObject,
                         isPlainBasicVar, forceM);
}

bool ExprToBasicVar(const Expr &expr, BasicVar &var, const ev_SiteInfo &sites,
                    const std::type_info *typeInfo, bool intoObject, 
                    bool isPlainBasicVar, bool forceM)
{
  bool stat = false;
  bool isArray = false;

   if (isInputRefExpr(expr))
     return InputRefToBasicVar(expr, var, sites, typeInfo, intoObject, isPlainBasicVar);

   if (isOutputRefExpr(expr))
      return OutputRefToBasicVar(expr, var);

  // Call GetValue on the expr because if it needs conversion to multi-site it
  // sometimes has to be evaluated before that conversion will take place.
  // But don't do this if the expr is already multi-site or if it is Volatile.
  // User functions are volatile and doing this would result in calling them
  // an extra time. If later this means something didn't get multi-site converted,
  // then I will find another solution. 
  //
  // For SPR145723, which was delivered in 144728, both of which were regressions of
  // multi-site transaction count updates I made in 141649:
  // I updated this to call GetValue on the first site passed in instead of passing
  // no argument which defaults to site 1. We only want to call 1 site to get the
  // multi-site conversion done (if it is needed), but if it really is multi-site we
  // don't want to pass a site that was not passed in to us. Also, note that if the
  // expr is not multi-valued, then passing any site number evaluates its single value.
  if (!expr.IsStatusFlagSet(MULTI_VALUED)  &&  !expr.IsStatusFlagSet(VOLATILE_EXPR)) {
    ev_SiteIterator Iter(sites);
    ev_SiteNumber site = Iter.Start();
    expr.GetValue(site);
  }
  
  if (isPlainBasicVar)
    isArray = (expr.GetFundementalType() == EXPR_ARRAY);
  else
    isArray = BVConfigIsArray(var.GetConfig());

  if (isArray)
    stat = ExprToBasicVarArray(expr, var, sites, typeInfo, intoObject, isPlainBasicVar, forceM);
  else
    stat = ExprToBasicVarScalar(expr, var, sites, typeInfo, intoObject, isPlainBasicVar, forceM);

  return stat;
}

bool ArrayOfExprToBasicVar(const ev_ArrayOfExpr &exprArray, BasicVar &var, 
                           const ev_SiteInfo &sites, 
                           const std::type_info *typeInfo, bool intoObject)
{
  bool status = true;

  SV_TYPE arrType = var.GetArrayType();
  switch (arrType) {
    case SV_INT:
      status = ExprToArrayOf<ArrayOfIntS, ArrayOfIntM, 
                             ArrayOfIntS1D, ArrayOfIntS2D, ArrayOfIntS3D,
                             ArrayOfIntM1D, ArrayOfIntM2D, ArrayOfIntM3D,
                             ArrayOfIntSL, ArrayOfIntML,
                             IntS, IntM,
                             IntS1D, IntS2D, IntS3D,
                             IntM1D, IntM2D, IntM3D,
                             IntSL, IntML>
               (exprArray, var, sites, typeInfo, intoObject);
      break;
    case SV_FLOAT:
      status = ExprToArrayOf<ArrayOfFloatS, ArrayOfFloatM,
                             ArrayOfFloatS1D, ArrayOfFloatS2D, ArrayOfFloatS3D,
                             ArrayOfFloatM1D, ArrayOfFloatM2D, ArrayOfFloatM3D, 
                             ArrayOfFloatSL, ArrayOfFloatML,
                             FloatS, FloatM,
                             FloatS1D, FloatS2D, FloatS3D,
                             FloatM1D, FloatM2D, FloatM3D,
                             FloatSL, FloatML>
              (exprArray, var, sites, typeInfo, intoObject);
      break;
    case SV_BOOL:
      status = ExprToArrayOf<ArrayOfBoolS, ArrayOfBoolM,
                             ArrayOfBoolS1D, ArrayOfBoolS2D, ArrayOfBoolS3D,
                             ArrayOfBoolM1D, ArrayOfBoolM2D, ArrayOfBoolM3D, 
                             ArrayOfBoolS1D, ArrayOfBoolM1D,
                             BoolS, BoolM, 
                             BoolS1D, BoolS2D, BoolS3D,
                             BoolM1D, BoolM2D, BoolM3D, 
                             BoolS1D, BoolM1D> // there's no array-of BoolSL or ML
              (exprArray, var, sites, typeInfo, intoObject);
      break;
    case SV_STRING:
      status = ExprToArrayOf<ArrayOfStringS, ArrayOfStringM, 
                             ArrayOfStringS1D, ArrayOfStringS2D, ArrayOfStringS3D,
                             ArrayOfStringM1D, ArrayOfStringM2D, ArrayOfStringM3D,
                             ArrayOfStringSL, ArrayOfStringML,
                             StringS, StringM,
                             StringS1D, StringS2D, StringS3D,
                             StringM1D, StringM2D, StringM3D,
                             StringSL, StringML>
              (exprArray, var, sites, typeInfo, intoObject);
      break;
    case SV_PIN:
      // there's only ArrayOfPinM and ArrayOfPinML
      status = ExprToArrayOf<ArrayOfPinM, ArrayOfPinM, 
                             ArrayOfPinML, ArrayOfPinML, ArrayOfPinML,
                             ArrayOfPinML, ArrayOfPinML, ArrayOfPinML,
                             ArrayOfPinML, ArrayOfPinML,
                             PinM, PinM,
                             PinML, PinML, PinML,
                             PinML, PinML, PinML,
                             PinML, PinML>
              (exprArray, var, sites, typeInfo, intoObject);
      break;
    case SV_UINT:
      status = ExprToArrayOf<ArrayOfUnsignedS, ArrayOfUnsignedM, 
                             ArrayOfUnsignedS1D, ArrayOfUnsignedS2D, ArrayOfUnsignedS3D,
                             ArrayOfUnsignedM1D, ArrayOfUnsignedM2D, ArrayOfUnsignedM3D,
                             ArrayOfUnsignedSL, ArrayOfUnsignedML,
                             UnsignedS, UnsignedM,
                             UnsignedS1D, UnsignedS2D, UnsignedS3D,
                             UnsignedM1D, UnsignedM2D, UnsignedM3D,
                             UnsignedSL, UnsignedML>
               (exprArray, var, sites, typeInfo, intoObject);
      break;

    case SV_OBJECT:
      status = ExprToArrayOf<ArrayOfObjectS, ArrayOfObjectM, 
                             ArrayOfObjectS1D, ArrayOfObjectS2D, ArrayOfObjectS3D,
                             ArrayOfObjectM1D, ArrayOfObjectM2D, ArrayOfObjectM3D,
                             ArrayOfObjectSL, ArrayOfObjectML,
                             ObjectS, ObjectM, 
                             ObjectS1D, ObjectS2D, ObjectS3D,
                             ObjectM1D, ObjectM2D, ObjectM3D,
                             ObjectSL, ObjectML>
               (exprArray, var, sites, typeInfo, intoObject);
      break;

    case SV_ENUM:
      status = ExprToArrayOf<ArrayOfBasicEnumS, ArrayOfBasicEnumM, 
                             ArrayOfBasicEnumS1D, ArrayOfBasicEnumS2D, ArrayOfBasicEnumS3D,
                             ArrayOfBasicEnumM1D, ArrayOfBasicEnumM2D, ArrayOfBasicEnumM3D,
                             ArrayOfBasicEnumSL, ArrayOfBasicEnumML,
                             BasicEnumS, BasicEnumM,
                             BasicEnumS1D, BasicEnumS2D, BasicEnumS3D,
                             BasicEnumM1D, BasicEnumM2D, BasicEnumM3D,
                             BasicEnumSL, BasicEnumML>
               (exprArray, var, sites, typeInfo, intoObject);
      break;

    case SV_ARRAY_OF:
      // there are no ArrayOfs ArrayOfs
    default:
      status = false;
      break;
  }

  return status;
}

bool CreateVMObject(const char *name, UTL::OBJECT_TYPE type, Object &obj)
{
   if (type == UTL::OBJ_SEARCH) {
      obj = UTL::Search::Create(name);
      return true;
   }
   return false;
}

bool IsObjectAccessInitDone() { return EV_CURTP -> ObjectAccessInitDone(); }


#else // STUBS FOR PHASE_EV_LIB

bool ExprToBasicVar(const Expr &, BasicVar &, const std::type_info*,bool , bool) { return false; }
bool ExprToBasicVar(const Expr &, BasicVar &, const ev_SiteInfo&, const std::type_info*, bool, bool) { return false; }
bool ArrayOfExprToBasicVar(const ev_ArrayOfExpr &, BasicVar &, const ev_SiteInfo&, const std::type_info*, bool) { return false; }

bool BasicVarToOutputExpr(const BasicVar &, Expr &, bool) { return false; }
bool BasicVarToOutputExpr(const BasicVar &, Expr &, const ev_SiteInfo&, bool) { return false; }
bool BasicVarToArrayOfOutputExpr(const BasicVar &, ev_ArrayOfExpr &, const ev_SiteInfo&) { return false; }
bool BasicVarArrayToAid(const BasicVar &, ev_ArrayId &, const ev_SiteInfo &, ExprValueConversionFn convFunc) { return false; }
bool CreateVMObject(const char *name, UTL::OBJECT_TYPE type, Object &obj) { return false; };
bool IsObjectAccessInitDone() { return true; }

#endif

