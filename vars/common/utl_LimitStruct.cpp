////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "BasicVarInterface.h"
#include "UTL_LimitTable.h"
#include "utl_LimitStruct.h"
#include "VarInternals.h"

using namespace UTL;

namespace {
  //------------------------------------------------------------------------------
  inline UTL_LimitTable *getLimitTable(const hdr_index_type &tableIdx)
  {
    return static_cast<UTL_LimitTable *>
           (utl_ObjectAccessor::instance().FindSymbol(tableIdx, OBJ_LIMIT_TABLE));
  }

  //------------------------------------------------------------------------------
  inline EVO_Bin *getBinObj(const Object &bin)
  {
    return static_cast<EVO_Bin *>(utl_ObjectAccessor::instance().
           FindSymbol(utl_ObjectAccessor::instance().GetHdr(bin)));
  }

  //------------------------------------------------------------------------------
  inline Object getObject(const EVO_Bin *bin)
  {
    return (bin ? Object(bin->GetFullName(), OBJ_BIN) : UTL_VOID);
  }

  //------------------------------------------------------------------------------
  inline BasicVar getLowLimit(const UTL_LimitStruct &limit, int index = 0, bool scale = false)
  {
    return LimitUtil::convExprToBasicVar(limit.GetLowLimit(index), "LowLimit",
                                         (scale ? limit.GetUnits() : 0),
                                         limit.GetParent(),
                                         limit.GetLowGuardBand());
  }

  //------------------------------------------------------------------------------
  inline BasicVar getHighLimit(const UTL_LimitStruct &limit, int index = 0, bool scale = false)
  {
    return LimitUtil::convExprToBasicVar(limit.GetHighLimit(index), "HighLimit",
                                         (scale ? limit.GetUnits() : 0),
                                         limit.GetParent(),
                                         limit.GetHighGuardBand(), true); // to subtract
  }

  //------------------------------------------------------------------------------
  inline BasicVar getQALowLimit(const UTL_LimitStruct &limit, bool scale = false)
  {
    return LimitUtil::convExprToBasicVar(limit.GetQALowLimit(), "LowLimit",
                                         (scale ? limit.GetUnits() : 0),
                                         limit.GetParent(),
                                         limit.GetLowGuardBand());
  }

  //------------------------------------------------------------------------------
  inline BasicVar getQAHighLimit(const UTL_LimitStruct &limit, bool scale = false)
  {
    return LimitUtil::convExprToBasicVar(limit.GetQAHighLimit(), "HighLimit",
                                         (scale ? limit.GetUnits() : 0),
                                         limit.GetParent(),
                                         limit.GetHighGuardBand(), true); // to subtract
  }

  //------------------------------------------------------------------------------
  inline BasicVar getSimValue(const UTL_LimitStruct &limit, bool scale = false)
  {
    return LimitUtil::convExprToBasicVar(limit.GetSimValue(), "SimulateValue",
                                         (scale ? limit.GetUnits() : 0));
  }

  //------------------------------------------------------------------------------
  inline TMResultM getTestResult(const UTL_LimitStruct &limit)
  {
    TMResultM result;
    Expr *expr = limit.GetTestResult();
    if (expr) ExprToBasicVar(*expr, result, EV_CURTP->GetActiveSites(), &typeid(TM_RESULT));
    return result;
  }

  //------------------------------------------------------------------------------
  inline void setTestResult(UTL_LimitStruct &limit, const TMResultM &result)
  {
    Expr *expr = limit.GetTestResult();
    if (expr)
      BasicVarToOutputExpr(static_cast<const BasicVar &>(result), *expr);
  }

  TM_RESULT GetValue(TMResultM const & var, SITE site)
  {
      // Can only use this for TMResultM.  Cannot use for M1D or any Array.

      auto mptr = static_cast<const utl_BasicM<SV_ENUM>*>(UTL_SV_Helpers::GetPointer(var));
      if (!mptr) return TM_NOTEST;
      auto sptr = reinterpret_cast<const utl_SInHdr<SV_ENUM>*>(mptr->GetSiteHdr(site));
      if (!sptr || sptr->IsVoid()) return TM_NOTEST;
      return static_cast<TM_RESULT>(sptr->Val());
  }

  //------------------------------------------------------------------------------
  inline void updateTestResult(UTL_LimitStruct &limit, const TMResultM &result)
  {
    Expr *expr = limit.GetTestResult();
    if (expr) {
	for (SiteIter itr = ActiveSites.Begin(); !itr.End(); ++itr) {
            const SITE site = *itr;
	    auto resultSiteValue = GetValue(result, site);
	    auto exprSite = expr->GetValue(ev_SiteNumber(site));
	    if (exprSite == +TM_NOTEST) { // initial value
		expr->Jam(resultSiteValue, ev_SiteNumber(site));  
	    }
	    else if ((exprSite == +TM_PASS) && (resultSiteValue == +TM_FAIL)) {
		expr->Jam(resultSiteValue, ev_SiteNumber(site));
	    }		
	}
    }
  }

  //------------------------------------------------------------------------------
  inline LimitStructInc convType(UTL_LimitStruct::IncrementType type)
  {
    switch (type) {
      case UTL_LimitStruct::IncByTestNum    : return INC_BY_TESTNUMBER;
      case UTL_LimitStruct::IncByLimitStruct: return INC_BY_LIMITSTRUCT;
      default: break;
    }
    return NO_INCREMENT;
  }

  //------------------------------------------------------------------------------
  inline UTL_LimitStruct::IncrementType convType(const LimitStructIncS &type)
  {
    switch (type) {
      case INC_BY_TESTNUMBER : return UTL_LimitStruct::IncByTestNum;
      case INC_BY_LIMITSTRUCT: return UTL_LimitStruct::IncByLimitStruct;
      default: break;
    }
    return UTL_LimitStruct::NoInc;
  }
}


////////////////////////////////////////////////////////////////////////////////
// Class utl_LimitStruct
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
utl_LimitStruct::utl_LimitStruct()
        : utl_BasicObj(OBJ_LIMIT_STRUCT),
          _limitTableIdx(0),
          _limitIdx(-1),
          _testNum(0),
          _active(true),
          _default(false),
          _local(0)
{
}

//------------------------------------------------------------------------------
utl_LimitStruct::utl_LimitStruct(int testNum)
        : utl_BasicObj(OBJ_LIMIT_STRUCT),
          _limitTableIdx(0),
          _limitIdx(-1),
          _testNum(testNum),
          _active(true),
          _default(false),
          _local(0)
{
  UpdateActiveIndices();
}

//------------------------------------------------------------------------------
utl_LimitStruct::utl_LimitStruct(const char *name)
        : utl_BasicObj(OBJ_LIMIT_STRUCT),
          _limitTableIdx(0),
          _limitIdx(-1),
          _testNum(0),
          _active(true),
          _default(false),
          _local(0)
{
  // convert to number if test number name
  _testNum = UTL_LimitStruct::ConvToTestNum(name);

  // set name if not test number
  if (_testNum == 0 && name)
    _name = name;

  UpdateActiveIndices();
}

//------------------------------------------------------------------------------
utl_LimitStruct::~utl_LimitStruct()
{
  delete _local;
}

//------------------------------------------------------------------------------
utl_LimitStruct &utl_LimitStruct::operator=(int testNum)
{
  Clear(); // clear current values

  _testNum = testNum;
  UpdateActiveIndices();
  return *this;
}

//------------------------------------------------------------------------------
utl_LimitStruct &utl_LimitStruct::operator=(const char *name)
{
  Clear(); // clear current values

  if (name)
    _name = name;
  else
    _name.clear();

  UpdateActiveIndices();
  return *this;
}

//------------------------------------------------------------------------------
utl_LimitStruct &utl_LimitStruct::operator=(const utl_LimitStruct &limitStruct)
{
  if (this == &limitStruct)
    return *this;

  _limitTableIdx = limitStruct._limitTableIdx;
  _limitIdx      = limitStruct._limitIdx;
  _testNum       = limitStruct._testNum;
  _name          = limitStruct._name;
  _active        = limitStruct._active;
  _default       = limitStruct._default;

  if (limitStruct._local) {
    if (_local)
      *_local = limitStruct;
    else
      _local = new LocalLimitStruct(limitStruct);
  }
  else if (_local) {
    delete _local;
    _local = 0;
  }

  return *this;
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::operator==(const utl_LimitStruct &limitStruct) const
{
  return (this == &limitStruct ||
          (!_local && _limitTableIdx > 0 &&
           _limitTableIdx == limitStruct._limitTableIdx &&
           _limitIdx      == limitStruct._limitIdx      &&
           _testNum       == limitStruct._testNum       &&
           _name          == limitStruct._name          &&
           _default       == limitStruct._default));
}

//------------------------------------------------------------------------------
void utl_LimitStruct::CopyContent(const utl_BasicObj &ot)
{
  if (ot.GetType() == OBJ_LIMIT_STRUCT)
    *this = static_cast<const utl_LimitStruct &>(ot);
}

//------------------------------------------------------------------------------
BaseSymbol *utl_LimitStruct::GetBaseSymbol(bool activeOnly) const
{
  // if activeOnly is true, it's for the case LimitStruct is used as output
  // parameter and return symbol only if active table's limit struct

  if (_local)
    return 0;

  // see if table is currently active when created through LimitTable
  if (!_active && activeOnly) {
    const UTL_LimitTable *limitTable = getLimitTable(_limitTableIdx);
    if (!limitTable || !limitTable->Active())
      return 0;
  }

  // get base symbol name to search
  std::string name;
  if (_testNum > 0)
    name = UTL_LimitStruct::MakeBaseSymbolName(_testNum);
  else if (!_name.empty())
    name = _name;

  // find the symbol
  if (!name.empty())
    return utl_ObjectAccessor::instance().FindSymbol(name.c_str(), OBJ_LIMIT_STRUCT);
  return 0;
}

//------------------------------------------------------------------------------
IntS utl_LimitStruct::GetTestNumber() const
{
  if (_local)
    return _local->GetTestNumber();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return limit->GetTestNumber();

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetTestNumber(const IntS &testNum)
{
  if (_local)
    return _local->SetTestNumber(testNum);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetTestNumber(testNum);
}

//------------------------------------------------------------------------------
BasicVar utl_LimitStruct::GetLowLimit(int index) const
{
  // return the scaled value if units is scalable

  if (_local) {
    BasicVar var = _local->GetLowLimit(index);
    LimitUtil::scaleValue(var, _local->GetUnits());
    return var;
  }

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getLowLimit(*limit, index, true) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetLowLimit(const BasicVar &var, int index)
{
  if (_local) {
    if (var == UTL_VOID || LimitUtil::validType(var, "LowLimit"))
      _local->SetLowLimit(index, var);
    return;
  }

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear low limit if invalid
  if (var == UTL_VOID) {
    limit->SetLowLimit(0, index);
    return;
  }

  // convert BasicVar to Expr string
  std::string str = LimitUtil::convBasicVarToExprStr(var, "LowLimit", *limit);

  // set the expression
  if (!str.empty())
    limit->SetLowLimit(str.c_str(), index);
}

//------------------------------------------------------------------------------
BasicVar utl_LimitStruct::GetHighLimit(int index) const
{
  // return the scaled value if units is scalable

  if (_local) {
    BasicVar var = _local->GetHighLimit(index);
    LimitUtil::scaleValue(var, _local->GetUnits());
    return var;
  }

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getHighLimit(*limit, index, true) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetHighLimit(const BasicVar &var, int index)
{
  if (_local) {
    if (var == UTL_VOID || LimitUtil::validType(var, "HighLimit"))
      _local->SetHighLimit(index, var);
    return;
  }

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear high limit if invalid
  if (var == UTL_VOID) {
    limit->SetHighLimit(0, index);
    return;
  }

  // convert BasicVar to Expr string
  std::string str = LimitUtil::convBasicVarToExprStr(var, "HighLimit", *limit);

  // set the expression
  if (!str.empty())
    limit->SetHighLimit(str.c_str(), index);
}

//------------------------------------------------------------------------------
BasicVar utl_LimitStruct::GetSimulateValue() const
{
  // return the scaled value if units is scalable

  if (_local) {
    BasicVar var = _local->GetSimulateValue();
    LimitUtil::scaleValue(var, _local->GetUnits());
    return var;
  }

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getSimValue(*limit, true) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetSimulateValue(const BasicVar &var)
{
  if (_local) {
    if (var == UTL_VOID || LimitUtil::validType(var, "SimulateValue"))
      _local->SetSimulateValue(var);
    return;
  }

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear sim value if invalid
  if (var == UTL_VOID) {
    limit->SetSimValue(0);
    return;
  }

  // convert BasicVar to Expr string
  std::string str = LimitUtil::convBasicVarToExprStr(var, "SimulateValue", *limit);

  // set the expression
  if (!str.empty())
    limit->SetSimValue(str.c_str());
}

//------------------------------------------------------------------------------
StringS utl_LimitStruct::GetUnits() const
{
  if (_local)
    return _local->GetUnits();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit) {
    const char *unit = limit->GetUnits();
    if (unit)
      return unit;
  }

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetUnits(const StringS &units)
{
  if (_local)
    return _local->SetUnits(units);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetUnits(units == UTL_VOID ? 0 : units);
}

//------------------------------------------------------------------------------
StringS utl_LimitStruct::GetDlogText() const
{
  if (_local)
    return _local->GetDlogText();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit) {
    const char *text = limit->GetDlogText();
    if (text)
      return text;
  }

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetDlogText(const StringS &text)
{
  if (_local)
    return _local->SetDlogText(text);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetDlogText(text == UTL_VOID ? 0 : text);
}

//------------------------------------------------------------------------------
Object utl_LimitStruct::GetFailBin(int index) const
{
  if (_local)
    return _local->GetBin(index);

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getObject(limit->GetFailBin(index)) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetFailBin(const Bin &bin, int index)
{
  if (_local)
    return _local->SetBin(index, bin);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear if invalid
  if (bin == UTL_VOID) {
    limit->SetFailBin("", index);
    return;
  }

  limit->SetFailBin(getBinObj(bin), index);
}

//------------------------------------------------------------------------------
BasicVar utl_LimitStruct::GetQALowLimit() const
{
  // return the scaled value if units is scalable

  if (_local) {
    BasicVar var = _local->GetQALowLimit();
    LimitUtil::scaleValue(var, _local->GetUnits());
    return var;
  }

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getQALowLimit(*limit, true) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetQALowLimit(const BasicVar &var)
{
  if (_local) {
    if (var == UTL_VOID || LimitUtil::validType(var, "LowLimit"))
      _local->SetQALowLimit(var);
    return;
  }

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear low limit if invalid
  if (var == UTL_VOID) {
    limit->SetQALowLimit(0);
    return;
  }

  // convert BasicVar to Expr string
  std::string str = LimitUtil::convBasicVarToExprStr(var, "LowLimit", *limit);

  // set the expression
  if (!str.empty())
    limit->SetQALowLimit(str.c_str());
}

//------------------------------------------------------------------------------
BasicVar utl_LimitStruct::GetQAHighLimit() const
{
  // return the scaled value if units is scalable

  if (_local) {
    BasicVar var = _local->GetQAHighLimit();
    LimitUtil::scaleValue(var, _local->GetUnits());
    return var;
  }

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getQAHighLimit(*limit, true) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetQAHighLimit(const BasicVar &var)
{
  if (_local) {
    if (var == UTL_VOID || LimitUtil::validType(var, "HighLimit"))
      _local->SetQAHighLimit(var);
    return;
  }

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear high limit if invalid
  if (var == UTL_VOID) {
    limit->SetQAHighLimit(0);
    return;
  }

  // convert BasicVar to Expr string
  std::string str = LimitUtil::convBasicVarToExprStr(var, "HighLimit", *limit);

  // set the expression
  if (!str.empty())
    limit->SetQAHighLimit(str.c_str());
}

//------------------------------------------------------------------------------
UTL::Object utl_LimitStruct::GetQABin() const
{
  if (_local)
    return _local->GetQABin();

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getObject(limit->GetQABin()) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetQABin(const UTL::Bin &bin)
{
  if (_local)
    return _local->SetQABin(bin);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  // clear if invalid
  if (bin == UTL_VOID) {
    limit->SetQABin("");
    return;
  }

  limit->SetQABin(getBinObj(bin));
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::VMEqual(const utl_BasicObj &ot) const
{
  if ((this != NULL) && (GetType() == OBJ_LIMIT_STRUCT) && (ot.GetType() == OBJ_LIMIT_STRUCT))
      return (*this) == ((const utl_LimitStruct &)ot);
  return false;
}

//------------------------------------------------------------------------------
const char *utl_LimitStruct::GetVMName() const
{
  if (_local)
    return _local->GetName();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit) 
     return limit->GetName();
  return NULL;
}

//------------------------------------------------------------------------------
StringS utl_LimitStruct::GetName() const
{
  if (_local)
    return _local->GetName();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit) {
    const char *name = limit->GetName();
    if (name)
      return name;
  }

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetName(const StringS &name)
{
  if (_local)
    return _local->SetName(name);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetName(name == UTL_VOID ? 0 : name);
}

//------------------------------------------------------------------------------
LimitStructIncS utl_LimitStruct::GetIncrement() const
{
  if (_local)
    return _local->GetIncrement();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return convType(limit->GetIncrement());

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetIncrement(const LimitStructIncS &inc)
{
  if (_local)
    return _local->SetIncrement(inc);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetIncrement(convType(inc));
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::GetArrayEnd() const
{
  if (_local)
    return _local->GetArrayEnd();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return limit->GetArrayEnd();

  return false;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetArrayEnd(bool end)
{
  if (_local)
    return _local->SetArrayEnd(end);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetArrayEnd(end);
}

//------------------------------------------------------------------------------
TMResultM utl_LimitStruct::GetResult() const
{
  if (_local)
    return _local->GetResult();

  const UTL_LimitStruct *limit = GetLimitStruct();
  return (limit ? getTestResult(*limit) : UTL_VOID);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetResult(const TMResultM &result)
{
  if (result == UTL_VOID)
    return;

  if (_local)
    return _local->SetResult(result);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  setTestResult(*limit, result);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::UpdateResult(const TMResultM &result)
{
  if (result == UTL_VOID)
    return;

  if (_local)
    return _local->UpdateResult(result);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (!limit)
    return;

  updateTestResult(*limit, result);
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::GetSkippingEnable() const
{
  if (_local)
    return _local->GetSkippingEnable();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return limit->GetSkippingEnable();

  return false;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetSkippingEnable(bool enable)
{
  if (_local)
    return _local->SetSkippingEnable(enable);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetSkippingEnable(enable);
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::GetSamplingEnable() const
{
  if (_local)
    return _local->GetSamplingEnable();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return limit->GetSamplingEnable();

  return false;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetSamplingEnable(bool enable)
{
  if (_local)
    return _local->SetSamplingEnable(enable);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetSamplingEnable(enable);
}

//------------------------------------------------------------------------------
UnsignedS utl_LimitStruct::GetSamplingStartAfter() const
{
  if (_local)
    return _local->GetSamplingStartAfter();

  const UTL_LimitStruct *limit = GetLimitStruct();
  int val = (limit ? limit->GetSamplingStartAfter() : -1);
  if (val >= 0)
    return val;

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetSamplingStartAfter(const UnsignedS &val)
{
  if (_local)
    return _local->SetSamplingStartAfter(val);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetSamplingStartAfter(val.Valid() ? (int)val : -1);
}

//------------------------------------------------------------------------------
UnsignedS utl_LimitStruct::GetSamplingInterval() const
{
  if (_local)
    return _local->GetSamplingInterval();

  const UTL_LimitStruct *limit = GetLimitStruct();
  int val = (limit ? limit->GetSamplingInterval() : -1);
  if (val >= 0)
    return val;

  return UTL_VOID;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetSamplingInterval(const UnsignedS &val)
{
  if (_local)
    return _local->SetSamplingInterval(val);

  UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    limit->SetSamplingInterval(val.Valid() ? (int)val : -1);
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::Activated() const
{
  if (_local)
      return true; // always return true so the test related to this LimitStruct executes.

  UTL_LimitStruct *limit = GetLimitStruct();
  bool val = (limit ? limit->Activated() : true);
  return val;
}

//------------------------------------------------------------------------------
void  utl_LimitStruct::ResetCounter()
{
  if (_local)
      return;

  UTL_LimitStruct *limit = GetLimitStruct();
  if(limit) limit->ResetCounter();

}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetTestFail(bool value)
{
  if (_local)
      return;

  UTL_LimitStruct *limit = GetLimitStruct();
  if(limit) limit->SetTestFail(value);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::Setup(int                   testNum,
                            const hdr_handle     &limitTblHD,
                            const UTL_LimitTable &limitTable)
{
  _active        = false;
  _testNum       = testNum;
  _limitTableIdx = utl_ObjHdr::GetHdr(limitTblHD).EO.PtrIndex;

  // update limit index
  UpdateLimitIdx(limitTable, false);
}

//------------------------------------------------------------------------------
int utl_LimitStruct::GetNumberOfLimitSets() const
{
  if (_local)
    return _local->GetNumberOfLimitSets();

  const UTL_LimitStruct *limit = GetLimitStruct();
  if (limit)
    return limit->GetNumberOfLimitSets();

  return 0;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::Setup(const char           *name,
                            const hdr_handle     &limitTblHD,
                            const UTL_LimitTable &limitTable)
{
  _active        = false;
  _name          = name;
  _limitTableIdx = utl_ObjHdr::GetHdr(limitTblHD).EO.PtrIndex;

  // update limit index
  UpdateLimitIdx(limitTable, false);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetupByIndex(int                   index, 
                                   const hdr_handle     &limitTblHD,
                                   const UTL_LimitTable &limitTable)
{
  _active        = false;
  _limitTableIdx = utl_ObjHdr::GetHdr(limitTblHD).EO.PtrIndex;

  // update limit index
  UpdateLimitIdx(limitTable, true, index);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetupDefault(const hdr_handle &limitTblHD)
{
  // default has no index
  _active        = false;
  _default       = true;
  _limitTableIdx = utl_ObjHdr::GetHdr(limitTblHD).EO.PtrIndex;
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetupLocal(int                  testNum,
                                 const UTL::BasicVar &low,
                                 const UTL::BasicVar &high,
                                 const UTL::StringS  &units,
                                 const UTL::Bin      &failBin)
{
  Clear(true); // clear except local

  if (_local)
    _local->Copy(testNum, low, high, units, failBin);
  else
    _local = new LocalLimitStruct(testNum, low, high, units, failBin);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::SetupLocal(const utl_LimitStruct &limitStruct)
{
  Clear(true); // clear except local

  if (_local)
    *_local = limitStruct;
  else
    _local = new LocalLimitStruct(limitStruct);
}

//--------------------------------------------------------------------------
void utl_LimitStruct::LoadLimit(UTL_LimitStruct &limit, bool dflt) const
{
  // load to UTL_LimitStruct

  if (_local) {
    _local->Load(limit, dflt);
    return;
  }

  UTL_LimitStruct *from = GetLimitStruct();
  if (from)
    limit.Copy(*from, dflt);
}

//------------------------------------------------------------------------------
void utl_LimitStruct::Clear(bool local)
{
  _limitTableIdx = 0;
  _limitIdx      = -1,
  _testNum       = 0;
  _active        = !local;
  _default       = false;
  _name.clear();

  if (!local) {
    delete _local; // delete current local
    _local = 0;
  }
}

//------------------------------------------------------------------------------
UTL_LimitStruct *utl_LimitStruct::GetLimitStruct(bool reportErr) const
{
  UTL_LimitStruct      *limit      = 0;
  const UTL_LimitTable *limitTable = getLimitTable(_limitTableIdx);
  utl_LimitStruct      *myThis     = const_cast<utl_LimitStruct *>(this);

  // if limitTable is not found nor currently active, update indices
  // with the current active table
  if (_active && (!limitTable || !limitTable->Active()))
    limit = myThis->UpdateActiveIndices(false);
  else if (limitTable) {
    if (_default)
      limit = limitTable->GetLimitDefault();
    else if (_limitIdx >= 0) {
      limit = limitTable->GetLimitById(_limitIdx);

      // if the limit is deleted or testNum/name has changed
      // see if the same testNum/name exists
      if (!limit || (_testNum > 0 && _testNum != limit->GetTestNumber()) ||
                    (!_name.empty() && strcmp(_name.c_str(), limit->GetName()) != 0)) {
        limit = myThis->UpdateLimitIdx(*limitTable, false);
        if (!limit)
          myThis->_limitIdx = -1;
      }
    }
  }

  if (!limit && reportErr)
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);

  return limit;
}

//------------------------------------------------------------------------------
int utl_LimitStruct::GetLimitStructIndex() const
{
  const UTL_LimitTable *limitTable = getLimitTable(_limitTableIdx);
  return (limitTable ? limitTable->GetLimitIndex(_limitIdx) : -1);
}

//------------------------------------------------------------------------------
bool utl_LimitStruct::Active() const
{
  const UTL_LimitTable *limitTable = getLimitTable(_limitTableIdx);
  return (limitTable ? limitTable->Active() : false);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *utl_LimitStruct::UpdateActiveIndices(bool reportErr)
{
  // shared memory is not initialized
  if (!utl_ObjectAccessor::instance().InitDone())
    return 0;

  // get active limit table
  UTL_LimitTable *limitTable = 0;
  {
    SharedMemory::lock shmLock;
    limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
  }
  if (!limitTable)
    return 0;

  // update table index
  _limitTableIdx = 
    utl_ObjectAccessor::instance().GetIndex(limitTable->GetFullName(), OBJ_LIMIT_TABLE);

  // update limit index
  return UpdateLimitIdx(*limitTable, reportErr);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *utl_LimitStruct::UpdateLimitIdx(const UTL_LimitTable &limitTable,
                                                 bool                  reportErr,
                                                 int                   index)
{
  if (_default) // default has no index
    return 0;

  // update _limitIdx
  UTL_LimitStruct *limit = 0;
  if (index >= 0)
    limit = limitTable.GetLimitAndIdByIndex(index, _limitIdx);
  else if (_testNum > 0)
    limit = limitTable.GetLimitAndId(_testNum, _limitIdx);
  else if (!_name.empty())
    limit = limitTable.GetLimitAndId(_name.c_str(), _limitIdx);

  if (!limit && reportErr) {
    char buf[256];
    if (index >= 0)
      sprintf(buf, "Invalid parameter Index");
    else if (_testNum > 0)
      sprintf(buf, "Invalid parameter TestNum '%d'", _testNum);
    else
      sprintf(buf, "Invalid parameter Name '%s'", _name.empty() ? "" : _name.c_str());
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
  }

  return limit;
}


////////////////////////////////////////////////////////////////////////////////
// Class LocalLimitStruct
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
LocalLimitStruct::LocalLimitStruct(int                  testNum,
                                   const UTL::BasicVar &low,
                                   const UTL::BasicVar &high,
                                   const UTL::StringS  &units,
                                   const UTL::Bin      &bin)
        : _limits(),
          _testNum(testNum),
          _arrEnd(false),
          _units(units),
          _sampleStartAfter(UTL_VOID),
          _sampleInterval(UTL_VOID)
{
  _limits.push_back(LimitSet(low, high, bin));

  SetDefault(); // set the rest of variables with the default limit
}

//------------------------------------------------------------------------------
LocalLimitStruct::LocalLimitStruct(const LocalLimitStruct &local)
        : _limits(local._limits),
          _testNum(local._testNum),
          _name(local._name),
          _simValue(local._simValue),
          _units(local._units),
          _dlogText(local._dlogText),
          _inc(local._inc),
          _arrEnd(local._arrEnd),
          _testResult(local._testResult),
          _ILQA(local._ILQA),
          _sampleStartAfter(local._sampleStartAfter),
          _sampleInterval(local._sampleInterval)
{
}

//------------------------------------------------------------------------------
LocalLimitStruct::LocalLimitStruct(const utl_LimitStruct &limitStruct)
        : _testNum(0),
          _inc(NO_INCREMENT),
          _arrEnd(false)
{
  *this = limitStruct;
}

//------------------------------------------------------------------------------
LocalLimitStruct &LocalLimitStruct::operator=(const LocalLimitStruct &local)
{
  if (this != &local) {
    _limits           = local._limits;
    _testNum          = local._testNum;
    _name             = local._name;
    _simValue         = local._simValue;
    _units            = local._units;
    _dlogText         = local._dlogText;
    _inc              = local._inc;
    _arrEnd           = local._arrEnd;
    _testResult       = local._testResult;
    _ILQA             = local._ILQA;
    _sampleStartAfter = local._sampleStartAfter;
    _sampleInterval   = local._sampleInterval;
  }
  return *this;
}

//------------------------------------------------------------------------------
LocalLimitStruct &LocalLimitStruct::operator=(const utl_LimitStruct &limitStruct)
{
  // copy from local
  const LocalLimitStruct *local = limitStruct.GetLocal();
  if (local) {
    *this = *local;
    return *this;
  }

  // copy from UTL_LimitStruct
  UTL_LimitStruct *limit = limitStruct.GetLimitStruct();
  if (limit) {
    _testNum    = limit->GetTestNumber();
    _name       = limit->GetName();
    _units      = limit->GetUnits();
    _dlogText   = limit->GetDlogText();
    _arrEnd     = limit->GetArrayEnd();
    _inc        = convType(limit->GetIncrement());

    _simValue   = getSimValue(*limit);
    _testResult = getTestResult(*limit);

    int count = limitStruct.GetNumberOfLimitSets();
    _limits.reserve(count);
    for(int it = 0; it < count; ++it)
    {
      _limits.push_back(LimitSet(
        limitStruct.GetLowLimit(it),
        limitStruct.GetHighLimit(it),
        limitStruct.GetFailBin(it)
      ));
    }

    _ILQA.Low = limitStruct.GetQALowLimit();
    _ILQA.High = limitStruct.GetQAHighLimit();
    _ILQA.Bin = limitStruct.GetQABin();

    _sampleStartAfter = limit->GetSamplingStartAfter();
    _sampleInterval   = limit->GetSamplingInterval();
  }
  else {
    _arrEnd = false;
  }

  return *this;
}

//------------------------------------------------------------------------------
void LocalLimitStruct::Copy(int                  testNum,
                            const UTL::BasicVar &low,
                            const UTL::BasicVar &high,
                            const UTL::StringS  &units,
                            const UTL::Bin      &bin)
{
  _testNum   = testNum;
  _units     = units;

  _limits.resize(1);
  _limits[0].Low = low;
  _limits[0].High = high;
  _limits[0].Bin = bin;

  SetDefault(); // set the rest of variables with the default limit
}

//------------------------------------------------------------------------------
void LocalLimitStruct::Load(UTL_LimitStruct &limit, bool dflt) const
{
  limit.SetTestNumber(_testNum);

  if (_name.Length() > 0 || limit.GetName())
    limit.SetName(_name.Length() > 0 ? _name : 0);

  if (_units.Length() > 0 || limit.GetUnitsInternal())
    limit.SetUnits(_units.Length() > 0 ? _units : 0);

  if (_dlogText.Length() > 0 || limit.GetDlogText())
    limit.SetDlogText(_dlogText.Length() > 0 ? _dlogText : 0);

  limit.SetIncrement(convType(_inc));

  if (_arrEnd != limit.GetArrayEnd())
    limit.SetArrayEnd(_arrEnd);

  if (_simValue != UTL_VOID || limit.GetSimValue())
    limit.SetSimValue(LimitUtil::convBasicVarToExprStr(_simValue, "SimulateValue", limit).c_str());

  int countIt = 0;
  typedef std::vector<LimitSet>::const_iterator it_type;
  for(it_type it = _limits.begin(); it != _limits.end(); ++it, ++countIt)
  {
    limit.SetFailBin(getBinObj(it->Bin), countIt);
    limit.SetLowLimit(
      LimitUtil::convBasicVarToExprStr(it->Low, "LowLimit", limit).c_str(),
      countIt);
    limit.SetHighLimit(
      LimitUtil::convBasicVarToExprStr(it->High, "HighLimit", limit).c_str(),
      countIt);
  }

  // Set ILQA
  limit.SetQABin(getBinObj(_ILQA.Bin), countIt);
  limit.SetQALowLimit(
    LimitUtil::convBasicVarToExprStr(_ILQA.Low, "LowLimit", limit).c_str(),
    countIt);
  limit.SetQAHighLimit(
    LimitUtil::convBasicVarToExprStr(_ILQA.High, "HighLimit", limit).c_str(),
    countIt);

  limit.SetSkippingEnable(false);
  limit.SetSamplingEnable(false);

  if (_sampleStartAfter.Valid())
    limit.SetSamplingStartAfter(_sampleStartAfter);
  else if (limit.GetSamplingStartAfter() >= 0)
    limit.SetSamplingStartAfter(-1); // clear

  if (_sampleInterval.Valid())
    limit.SetSamplingInterval(_sampleInterval);
  else if (limit.GetSamplingInterval() >= 0)
    limit.SetSamplingInterval(-1); // clear

  if (!dflt) // don't set test result if default limit struct
    setTestResult(limit, _testResult);
}

//------------------------------------------------------------------------------
void LocalLimitStruct::SetDefault()
{
  _arrEnd = false;

  // init to no test
  _testResult = TM_NOTEST;

  // get active limit table
  UTL_LimitTable *limitTable = 0;
  {
    SharedMemory::lock shmLock;
    limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
  }
  if (!limitTable)
    return;

  // set the rest of variables with the default limit
  UTL_LimitStruct *dfltLimit = limitTable->GetLimitDefault();
  if (dfltLimit) {
    _inc    = convType(dfltLimit->GetIncrement());
    _arrEnd = dfltLimit->GetArrayEnd();

    if (dfltLimit->GetName())
      _name = dfltLimit->GetName();

    if (dfltLimit->GetDlogText())
      _dlogText = dfltLimit->GetDlogText();

    if (dfltLimit->GetSimValue())
      _simValue = getSimValue(*dfltLimit);

    if (dfltLimit->GetSamplingStartAfter() >= 0)
      _sampleStartAfter = dfltLimit->GetSamplingStartAfter();

    if (dfltLimit->GetSamplingInterval() > 0)
      _sampleInterval = dfltLimit->GetSamplingInterval();
  }
}

//------------------------------------------------------------------------------
void LocalLimitStruct::SetEnableFlag(bool enable, bool skipping) const
{
  if (enable) {
    char buf[512];
    snprintf(buf, 512, "TestNum %d: %s Enable is not supported for the local limit struct",
            _testNum, (skipping ? "Skipping" : "Sampling"));
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
  }
}

//------------------------------------------------------------------------------
LocalLimitStruct::LimitSet::LimitSet()
  : Low(UTL::UTL_VOID),
    High(UTL::UTL_VOID),
    Bin(OBJ_BIN)
{
  // The bin is UTL_VOID, but we don't want it to be considered an LO
  utl_ObjHdr & binHd = utl_ObjectAccessor::instance().GetHdr(Bin);
  binHd.EO.IsLocal = false;
}
