////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_LimitTable.h"
#include "ErrorMgmt.hxx"
#include "UTL_LimitStructBaseSymbol.h"
#include "include/PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

using namespace std;

namespace {
  const char *TestNumNamePrefix = "@";
  const char *LowLimitName = "LowLimit";
  const char *HighLimitName = "HighLimit";
  const char *SimValueName = "SimValue";
  const char *QALowLimitName    = "QALowLimit";
  const char *QAHighLimitName   = "QAHighLimit";

  inline bool emptyStr(const char *str)      { return (!str || str[0] == '\0'); }
  inline int  getNumGB(const FloatArray *gb) { return (gb ? gb->LargestDefined() + 1 : 0); }
  inline double getGB(const FloatArray *gb, int idx, bool subtract)
                { return (subtract ? -gb->GetData(idx) : gb->GetData(idx)); }

  inline bool isArray(const Expr *expr)
                { return expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) &&
                         expr->GetFundementalType() == EXPR_ARRAY; }

  inline const SharedString *getTestNumSharedStr(int testNum, ev_type objType)
  {
    char buf[64];
    snprintf(buf, 64, "__T%d", testNum);
    return EV_CURTP->GetSharedStringTable().Submit(objType, buf);
  }

  inline void addAliases(Expr *expr, const char *name, const char *type,
                         const SharedString *typeStr,
                         const SharedString *testNumStr, ev_type objType)
  {
    // the first limit will have "LimitTable.Name.LowLimit0" & "LimitTable.Name.LowLimit"
    // and "LimitTable.__Txx.LowLimit0" & "LimitTable.__Txx.LowLimit"

    if (name) { // add name alias if defined
      const SharedString *nameStr = EV_CURTP->GetSharedStringTable().Submit(objType, name);
      expr->SetAlias(nameStr, typeStr); // add LimitTable.Name.LowLimitx

      if (type) // add LimitTable.Name.LowLimit if first
        expr->SetAlias(nameStr, EV_CURTP->GetSharedStringTable().Submit(objType, type));
    }

    if (type) // add LimitTable.__Txx.LowLimit if first
      expr->SetAlias(testNumStr, EV_CURTP->GetSharedStringTable().Submit(objType, type));
  }
};


//------------------------------------------------------------------------------
UTL_LimitStruct::UTL_LimitStruct(const UTL_LimitTable &parent)
        : BaseSharedObject(),
          _parent(parent),
          _testNumber(0),
          _inc(NoInc),
          _arrayEnd(false),
          _lowGuardBand(BASE_SHARED_SHMINFO, 0.0),  // default value 0.0
          _highGuardBand(BASE_SHARED_SHMINFO, 0.0), // default value 0.0
          _limitSets(BASE_SHARED_SHMINFO, 1, 1),    // size 1
          _skippingEnable(false),
          _skipping(false),
          _samplingEnable(false),
          _testFail(false),
          _samplingStartAfter(-1),
          _samplingInterval(-1),
          _skipIntervalCounter(-1),
          _skipSamplingCounter(-1),
          _byObjAccess(false),
          _activatedFlag(UNINITIALIZED),
          _userPrivacy(stgcore::Privacy::Inherit),
          _derivedPrivacy(stgcore::Privacy::Public),
	  _testFailPerSite()
{
}

//------------------------------------------------------------------------------
UTL_LimitStruct::UTL_LimitStruct(const UTL_LimitStruct &limit, const UTL_LimitTable &parent)
        : BaseSharedObject(),
          _parent(parent),
          _testNumber(limit._testNumber),
          _name(limit._name, BASE_SHARED_SHMINFO),
          _units(limit._units, BASE_SHARED_SHMINFO),
          _dlogText(limit._dlogText, BASE_SHARED_SHMINFO),
          _inc(limit._inc),
          _arrayEnd(limit._arrayEnd),
          _lowGuardBand(limit._lowGuardBand, BASE_SHARED_SHMINFO),
          _highGuardBand(limit._highGuardBand, BASE_SHARED_SHMINFO),
          _limitSets(BASE_SHARED_SHMINFO, 1, limit.GetNumLimitSets()),
          _skippingEnable(limit._skippingEnable),
          _skipping(limit._skipping),
          _samplingEnable(limit._samplingEnable),
          _testFail(limit._testFail),
          _samplingStartAfter(limit._samplingStartAfter),
          _samplingInterval(limit._samplingInterval),
          _skipIntervalCounter(limit._skipIntervalCounter),
          _skipSamplingCounter(limit._skipSamplingCounter),
          _byObjAccess(false),
          _activatedFlag(UNINITIALIZED),
          _userPrivacy(limit._userPrivacy),
          _derivedPrivacy(limit._derivedPrivacy),
	  _testFailPerSite()
{
  int numLimitSets = limit.GetNumLimitSets();
  for (int idx = 0; idx < numLimitSets; ++idx)
    _limitSets[idx] = new(BASE_SHARED_SHMINFO) LimitSet(*limit.GetLimitSet(idx), *this);

  Expr *expr = limit.GetSimValue();
  if (expr)
    AllocSimValueExpr(expr);

  expr = limit.GetTestResult();
  if (expr)
    AllocTestResultExpr(expr);

  // add to active list
  if (_testNumber > 0)
    AddToActiveList(_testNumber);
  if (!emptyStr(_name.dref()))
    AddToActiveList(_name.dref());
}

//------------------------------------------------------------------------------
UTL_LimitStruct::~UTL_LimitStruct()
{
  RemoveFromActiveList(_testNumber);
  RemoveFromActiveList(_name);

  int numSets = GetNumLimitSets();
  for (int idx = 0; idx < numSets; ++idx)
    delete _limitSets[idx].dref();
  _limitSets.Zap();

  delete GetSimValueInternal();
  delete GetTestResult();

  _name.free();
  _units.free();
  _dlogText.free();

  delete GetQALimitSet();
  
  // LTE tells the next execution to clear the test number cache
  EV_CURTP->BumpTestNumberCacheTransactionCount();
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetLowLimit(int setIdx, bool qaSet) const
{
  ColumnType col = (qaSet ? QALowLimit : LowLimit);
  if (!IsEnabled(col, setIdx))
   return 0;

  const LimitSet *limitSet = (qaSet ? GetQALimitSet() : GetLimitSet(setIdx));
  return (limitSet ? limitSet->GetLowLimit() : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetHighLimit(int setIdx, bool qaSet) const
{
  ColumnType col = (qaSet ? QAHighLimit : HighLimit);
  if (!IsEnabled(col, setIdx))
    return 0;

  const LimitSet *limitSet = (qaSet ? GetQALimitSet() : GetLimitSet(setIdx));
  return (limitSet ? limitSet->GetHighLimit() : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetSimValue() const
{
  return (IsEnabled(SimValue) ? _simValue.dref() : 0);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetDlogText() const
{
  return (IsEnabled(DlogText) ? _dlogText.GetString() : 0);
}

//------------------------------------------------------------------------------
EVO_Bin *UTL_LimitStruct::GetFailBin(int setIdx, bool qaSet) const
{
  ColumnType col = (qaSet ? QABin : FailBin);
  if (!IsEnabled(col, setIdx))
    return 0;

  const LimitSet *limitSet = (qaSet ? GetQALimitSet() : GetLimitSet(setIdx));
  return (limitSet ? limitSet->GetBin() : 0);
}

//------------------------------------------------------------------------------
UTL_LimitStruct::IncrementType UTL_LimitStruct::GetIncrement() const
{
  return (IsEnabled(IncrementBy) ? _inc : NoInc); // NoInc is default
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::GetArrayEnd() const
{
  return (IsEnabled(ArrayEnd) ? _arrayEnd : false); // false is default
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetUnits() const
{
  return (IsEnabled(Units) ? GetUnitsInternal() : 0);
}

//------------------------------------------------------------------------------
const FloatArray *UTL_LimitStruct::GetLowGuardBand() const
{
  return (IsEnabled(LowGuardBand) ? GetLowGBPtr() : 0);
}

//------------------------------------------------------------------------------
const FloatArray *UTL_LimitStruct::GetHighGuardBand() const
{
  return (IsEnabled(HighGuardBand) ? GetHighGBPtr() : 0);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetLowLimitStr(ev_ExprDisplayMode dispMode, int setIdx) const
{
  return GetLimitStr(GetLowLimit(setIdx), dispMode,
                     _parent->GuardBandApplied() ? GetLowGuardBand() : 0, false);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetHighLimitStr(ev_ExprDisplayMode dispMode, int setIdx) const
{
  return GetLimitStr(GetHighLimit(setIdx), dispMode,
                     _parent->GuardBandApplied() ? GetHighGuardBand() : 0, true);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetQALowLimitStr(ev_ExprDisplayMode dispMode) const
{
  return GetLimitStr(GetQALowLimit(), dispMode,
                     _parent->GuardBandApplied() ? GetLowGuardBand() : 0, false);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetQAHighLimitStr(ev_ExprDisplayMode dispMode) const
{
  return GetLimitStr(GetQAHighLimit(), dispMode,
                     _parent->GuardBandApplied() ? GetHighGuardBand() : 0, true);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetSimValueStr(ev_ExprDisplayMode dispMode) const
{
  return GetLimitStr(GetSimValue(), dispMode);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::GetSkippingEnable() const
{
  return (IsEnabled(SkipEnable) && _skippingEnable);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::GetSamplingEnable() const
{
  return (IsEnabled(SampleEnable) && _samplingEnable);
}

//------------------------------------------------------------------------------
int UTL_LimitStruct::GetSamplingStartAfter() const
{
  return (IsEnabled(SampleStartAfter) ? _samplingStartAfter : -1);
}

//------------------------------------------------------------------------------
int UTL_LimitStruct::GetSamplingInterval() const
{
  return (IsEnabled(SampleInterval) ? _samplingInterval : -1);
}

stgcore::Privacy UTL_LimitStruct::GetUserPrivacy() const
{
    return _userPrivacy;
}

stgcore::Privacy UTL_LimitStruct::GetDerivedPrivacy() const
{
    return _derivedPrivacy;
}

int UTL_LimitStruct::GetNumDerivedPrivacyTrail() const
{
    if (_userPrivacy != stgcore::Privacy::Inherit)
        return 0;

    auto parent = GetParent();
    return (parent ? parent->GetNumDerivedPrivacyTrail() + 1 : 0);
}

std::vector<const char*> UTL_LimitStruct::GetDerivedPrivacyTrail() const
{
    std::vector<const char*> trail;
    int num = GetNumDerivedPrivacyTrail();
    if (num > 0)
    {
        auto parent = const_cast<UTL_LimitTable*>(GetParent());
        if (num > 1)
            trail = parent->GetDerivedPrivacyTrail();
        trail.push_back(parent->GetDisplayName());
    }
    return trail;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetTestNumber(int num, bool checkDuplicate, int grp, int row)
{
  if (IsDefault() && num > 0) {
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "TestNumber is not allowed in the LimitDefault because "
                     "the duplicate TestNumber is not supported any more");
    return;
  }

  if (num < 0) {
    char buf[256];
    snprintf(buf, 256, "Invalid TestNumber %d: should be a positive number", num);
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return;
  }

  if (checkDuplicate && _parent->GetLimit(num)) {
    char buf[256];
    snprintf(buf, 256, "Duplicate TestNumber %d is not supported", num);
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return;
  }

  int oldTestNum = _testNumber;
  _testNumber = num;

    // add to active list if not default limit struct
    UpdateActiveList(oldTestNum, num);

  // rename LowLimit, HighLimit and SimValue expressions
  RenameExprs(oldTestNum != num);

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetName(const char *name, int grp, int row, bool checkDuplicate)
{
  if (IsDefault()) {
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "Name is not allowed in the LimitDefault because "
                     "the duplicate Name is not supported any more");
    return;
  }

  if (!IsEnabled(Name, true))
    return;

  std::string oldName;
  if (_name.dref())
    oldName = _name.dref();

  if (emptyStr(name))
    _name.free();
  else {
    if (row > 0) { // check name syntax if set from tool
      std::string err;
      if (!EV_CheckNameSyntax(name, err)) {
        tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, err.c_str());
        return;
      }
    }

    // check for duplicate
    if (checkDuplicate && _parent->GetLimit(name)) {
      char buf[256];
      snprintf(buf, 256, "Duplicate Name %s is not supported", name);
      tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR",
                       0, __FILE__, __LINE__, buf);
      return;
    }
    _name.strcpy(name, BASE_SHARED_SHMINFO);
  }

  // add to the active list
    UpdateActiveList(oldName.c_str(), name);

  // rename LowLimit, HighLimit and SimValue expressions
  RenameExprs(false);

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetUnits(const char *units, int grp, int row)
{
  if (!IsEnabled(Units, true))
    return;

  if (emptyStr(units))
    _units.free();
  else {
    _units.strcpy(units, BASE_SHARED_SHMINFO);
  }

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetDlogText(const char *text, int grp, int row)
{
  if (!IsEnabled(DlogText, true))
    return;

  if (emptyStr(text))
    _dlogText.free();
  else
    _dlogText.strcpy(text, BASE_SHARED_SHMINFO);
  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetFailBin(EVO_Bin *bin, int setIdx, int grp, int row)
{
  if (!IsEnabled(FailBin, setIdx, true))
    return;

  LimitSet *limitSet = AddLimitSet(setIdx);
  if (limitSet)
    limitSet->SetBin(bin);

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::SetFailBin(const char *name, int setIdx, int grp, int row)
{
  EVO_Bin *bin = 0;
  if (!emptyStr(name)) {
    bin = static_cast<EVO_Bin *>(TR_FindSymbol(name, EV_BIN));
    if (!bin)
      return false;
  }

  SetFailBin(bin, setIdx, grp, row);
  return true;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetIncrement(IncrementType inc, int grp, int row)
{
  if (!IsEnabled(IncrementBy, true))
    return;

  _inc = inc;
  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetArrayEnd(bool end, int grp, int row)
{
  if (!IsEnabled(ArrayEnd, true))
    return;

  _arrayEnd = end;
  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetLowLimit(const char *str, int setIdx, int grp, int row)
{
  if (!IsEnabled(LowLimit, setIdx, true) || !ValidValue(str, LowLimit, setIdx))
    return;

  if (!emptyStr(str) || GetLowLimit(setIdx))
    ChangeExpr(AllocLowLimitExpr(setIdx), str, grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetHighLimit(const char *str, int setIdx, int grp, int row)
{
  if (!IsEnabled(HighLimit, setIdx, true) || !ValidValue(str, HighLimit, setIdx))
    return;

  if (!emptyStr(str) || GetHighLimit(setIdx))
    ChangeExpr(AllocHighLimitExpr(setIdx), str, grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetSimValue(const char *str, int grp, int row)
{
  if (!IsEnabled(SimValue, true) || !ValidValue(str, SimValue))
    return;

  if (!emptyStr(str) || GetSimValue())
    ChangeExpr(AllocSimValueExpr(), str, grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetTestResult(const char *str)
{
  Expr *expr = AllocTestResultExpr();
  if (expr)
    expr->Jam(str);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocLowLimitExpr(int setIdx, Expr *src)
{
  LimitSet *limitSet = AddLimitSet(setIdx);
  return (limitSet ? limitSet->AllocLowLimitExpr(src) : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocHighLimitExpr(int setIdx, Expr *src)
{
  LimitSet *limitSet = AddLimitSet(setIdx);
  return (limitSet ? limitSet->AllocHighLimitExpr(src) : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocSimValueExpr(Expr *src)
{
  Expr *expr = GetSimValueInternal();
  if (!expr) {
    expr = AllocExpr(src, SimValueName, true);
    _simValue = *expr;
  }
  return expr;
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocTestResultExpr(Expr *src)
{
  Expr *expr = GetTestResult();
  if (!expr) {
    expr = AllocExpr(src, "TestResult");
    expr->JamType("TM_RESULT:");
    expr->SetOutputExpr();
    expr->Change("#");
    _testResult = *expr;
  }
  return expr;
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj)
{
  bool found   = false;
  int  numSets = GetNumLimitSets();
  for (int idx = 0; idx < numSets; ++idx) {
    LimitSet *limitSet = GetLimitSet(idx);
    if (limitSet && limitSet->UpdateObject(oldObj, newObj))
      found = true;
  }

  LimitSet *qaSet = GetQALimitSet();
  if (qaSet && qaSet->UpdateObject(oldObj, newObj))
      return true;

  return found;
}

//------------------------------------------------------------------------------
LimitSet *UTL_LimitStruct::AddQALimitSet()
{
  LimitSet *qaSet = GetQALimitSet();
  if (!qaSet) {
    qaSet       = new(BASE_SHARED_SHMINFO) LimitSet(*this);
    _qaLimitSet = *qaSet;
    _parent->AddQALimitSet(); // add cols if not added yet
  }
  return qaSet;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetQALowLimit(const char *str, int grp, int row)
{
  if (!IsEnabled(QALowLimit, true) || !ValidValue(str, QALowLimit))
    return;

  if (!emptyStr(str) || GetQALowLimit())
    ChangeExpr(AllocQALowLimitExpr(), str, grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetQAHighLimit(const char *str, int grp, int row)
{
  if (!IsEnabled(QAHighLimit, true) || !ValidValue(str, QAHighLimit))
    return;

  if (!emptyStr(str) || GetQAHighLimit())
    ChangeExpr(AllocQAHighLimitExpr(), str, grp, row);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetQABin(EVO_Bin *bin, int grp, int row)
{
  if (!IsEnabled(QABin, true))
    return;

  LimitSet *limitSet = AddQALimitSet();
  if (limitSet)
    limitSet->SetBin(bin);

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::SetQABin(const char *name, int grp, int row)
{
  EVO_Bin *bin = 0;
  if (!emptyStr(name)) {
    bin = static_cast<EVO_Bin *>(TR_FindSymbol(name, EV_BIN));
    if (!bin)
      return false;
  }

  SetQABin(bin, grp, row);
  return true;
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocQALowLimitExpr(Expr *src)
{
  LimitSet *limitSet = AddQALimitSet();
  return (limitSet ? limitSet->AllocLowLimitExpr(src) : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocQAHighLimitExpr(Expr *src)
{
  LimitSet *limitSet = AddQALimitSet();
  return (limitSet ? limitSet->AllocHighLimitExpr(src) : 0);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetSkippingEnable(bool enable, int grp, int row)
{
  if (IsEnabled(SkipEnable, true)) {
    _skippingEnable = enable;
    _parent->AddSkippingCol();
    _parent->NotifyChange(grp, row);
  }
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetSamplingEnable(bool enable, int grp, int row)
{
  if (IsEnabled(SampleEnable, true)) {
    _samplingEnable = enable;
    _parent->AddSamplingCols();
    _parent->NotifyChange(grp, row);
  }
  // Change was made so start from the beginning
  ResetCounter();
}

void UTL_LimitStruct::SetUserPrivacy(stgcore::Privacy privacy)
{
    _userPrivacy = privacy;
    EV_CURTP->UpdateDerivedPrivacy();
}

void UTL_LimitStruct::SetDerivedPrivacy(stgcore::Privacy privacy)
{
    _derivedPrivacy = privacy;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetSamplingStartAfter(int num, int grp, int row)
{
  if (IsEnabled(SampleStartAfter, true)) {
    _samplingStartAfter = num;
    _parent->AddSamplingCols();
    _parent->NotifyChange(grp, row);
  }
  // Change was made so start from the beginning
  ResetCounter();
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetSamplingInterval(int num, int grp, int row)
{
  if (IsEnabled(SampleInterval, true)) {
    _samplingInterval = num;
    _parent->AddSamplingCols();
    _parent->NotifyChange(grp, row);
  }
  // Change was made so start from the beginning
  ResetCounter();
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::Activated()
{
    const UTL_LimitTable * parent = GetParent();
    if (!parent)
        return true;

    if (_activatedFlag != UNINITIALIZED)
      return _activatedFlag == ACTIVATED;

    // Tests for checking if we should sample or skip
    // If we sample or skip, we do NOT run the block associated with this limit struct
    if (_testFail == false &&
        // Sampling test: 
        (
            // Check to see if we've decremented the count enough times to run
	 ((_skipIntervalCounter - EV_CURTP->GetSelectedSites().NumberOfSites()) > 0) &&
            // And that we're after the start after value
            _skipSamplingCounter == 0 &&
            // Check the global flag
            EV_CURTP->GetSamplingEnable() &&
            // The limit table flag
            parent->IsSamplingEnabled() &&
            // And the limit struct flag
            GetSamplingEnable()
        ) ||
        // Skipping test:
        (
            // Global flag
            EV_CURTP->GetSkippingEnable() &&
            // Limit table flag
            parent->IsSkippingEnabled() &&
            // Limit struct flag
            GetSkippingEnable() &&
            // External control
            _skipping
        )
    )
    {
	// fprintf(stderr, "%d SampleTest is DEACTIVATED\n", _testNumber);
        _activatedFlag = DEACTIVATED;
        return false;
    }

    // Otherwise, we're sampling or skipping

    // fprintf(stderr, "%d SampleTest is ACTIVATED\n", _testNumber);
    _activatedFlag = ACTIVATED;
    return true;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::ResetCounter()
{
    _skipIntervalCounter = _samplingEnable ? _samplingInterval : -1;
    _skipSamplingCounter = _samplingEnable ? _samplingStartAfter : -1;
    _testFail = false;
    _activatedFlag = UNINITIALIZED;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::DecrementCounter(size_t total)
{
    _activatedFlag = UNINITIALIZED;
    if (!_samplingEnable)
        return;

    size_t count = total;
    // If we haven't started sampling yet, reduce the count by the the total - sites that failed NonSampled tests
    // Otherwise we reduce the count by the total sites.
    if (_skipSamplingCounter > 0) {
	size_t NSFails = LTXC::GetNonSamplingFails().count();
	count = total - NSFails;
    }

    // Don't decrement interval until we are done with sampling.
    if((_skipSamplingCounter == 0) && (_skipIntervalCounter > 0)) {
        _skipIntervalCounter -= count;
        if (_skipIntervalCounter <= 0) {
	    // reset the interval counter for the next run.
	    // fprintf(stderr, "%d Setting _skipIntervalCounter to %d\n", _testNumber, _samplingInterval);
          _skipIntervalCounter =  _samplingInterval;
	}
    }
    if(_skipSamplingCounter > 0) {
        _skipSamplingCounter -= count;
        if (_skipSamplingCounter < 0)
          _skipSamplingCounter = 0;
    }
    // fprintf(stderr, "DecrementCounter _skipSamplingCounter:%d _skipIntervalCounter:%d\n", _skipSamplingCounter, _skipIntervalCounter);
    CheckPerSiteFail();
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetTestFail(bool value)
{
    _testFail = value;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::DebugDump(FILE *file, unsigned int indent) const
{
  fprintf(file, "%sTestNumber        = %d\n", EV_NS(Indent(indent)), _testNumber);

  if (GetName())
    fprintf(file, "%sName              = %s\n", EV_NS(Indent(indent)), EV_NS(GetName()));
  if (GetSimValueInternal())
    fprintf(file, "%sSim Value         = %s\n", EV_NS(Indent(indent)),
            EV_NS(GetSimValueInternal()->GetValue(NATURAL_FORMAT)));
  if (GetUnitsInternal())
    fprintf(file, "%sUnits             = %s\n", EV_NS(Indent(indent)),
            EV_NS(GetUnitsInternal()));
  if (GetDlogText())
    fprintf(file, "%sDlogText          = %s\n", EV_NS(Indent(indent)), EV_NS(GetDlogText()));

  int numLimitSets = GetNumLimitSets();
  for (int idx = 0; idx < numLimitSets; ++idx) {
    const LimitSet *limitSet = GetLimitSet(idx);
    if (limitSet)
      limitSet->DebugDump(file, indent);
  }

  const LimitSet *qaLimitSet = GetQALimitSet();
  if (qaLimitSet)
    qaLimitSet->DebugDump(file, indent);

  fprintf(file, "%sIncrement Type    = %s\n", EV_NS(Indent(indent)), GetIncStr(_inc));
  fprintf(file, "%sArray End         = %s\n", EV_NS(Indent(indent)), _arrayEnd ? "True" : "False");
  fprintf(file, "%sSkip Enable       = %s\n", EV_NS(Indent(indent)), _skippingEnable ? "True" : "False");
  fprintf(file, "%sSkipping          = %s\n", EV_NS(Indent(indent)), _skipping ? "True" : "False");
  fprintf(file, "%sSample Enable     = %s\n", EV_NS(Indent(indent)), _samplingEnable ? "True" : "False");
  fprintf(file, "%sTest Fail         = %s\n", EV_NS(Indent(indent)), _testFail ? "True" : "False");
  fprintf(file, "%sSample StartAfter = %d\n", EV_NS(Indent(indent)), _samplingStartAfter);
  fprintf(file, "%sSample Interval   = %d\n", EV_NS(Indent(indent)), _samplingInterval);
  fprintf(file, "%sSkip Interval Counter = %d\n", EV_NS(Indent(indent)), _skipIntervalCounter);
  fprintf(file, "%sSkip Sampling Counter = %d\n", EV_NS(Indent(indent)), _skipSamplingCounter);
  fprintf(file, "%sTestFail Per Site = 0x%lX\n", EV_NS(Indent(indent)), _testFailPerSite.to_ulong());
  fprintf(file, "%sNon Sampled TestFail Per Site = 0x%lX\n", EV_NS(Indent(indent)), LTXC::GetNonSamplingFails().to_ulong());

  if (GetTestResult())
    fprintf(file, "%sTest Result       = %s\n", EV_NS(Indent(indent)),
            EV_NS(GetTestResult()->GetValue(NATURAL_FORMAT)));

  if (GetNumLowGB() > 0) {
    int num = GetNumLowGB();
    if (num == 1)
      fprintf(file, "%sLow GuardBand     = %f\n", EV_NS(Indent(indent)), _lowGuardBand[0]);
    else {
      fprintf(file, "%sNum of Low GB     = %d\n", EV_NS(Indent(indent)), num);
      fprintf(file, "%sLow GuardBand     =\n", EV_NS(Indent(indent)));
      for (int idx = 0; idx < num; ++idx)
        fprintf(file, "%s    [%d] = %f\n", EV_NS(Indent(indent)), idx, _lowGuardBand[idx]);
    }
  }
  if (GetNumHighGB() > 0) {
    int num = GetNumHighGB();
    if (num == 1)
      fprintf(file, "%sHigh GuardBand    = %f\n", EV_NS(Indent(indent)), _highGuardBand[0]);
    else {
      fprintf(file, "%sNum of High GB    = %d\n", EV_NS(Indent(indent)), num);
      fprintf(file, "%sHigh GuardBand    =\n", EV_NS(Indent(indent)));
      for (int idx = 0; idx < num; ++idx)
        fprintf(file, "%s    [%d] = %f\n", EV_NS(Indent(indent)), idx, _highGuardBand[idx]);
    }
  }

  if (_byObjAccess)
    fprintf(file, "%sbyObjAccess       = True\n", EV_NS(Indent(indent)));

  fprintf(file, "%sUserPrivacy       = %s\n", EV_NS(Indent(indent)), stgcore::to_string(_userPrivacy).c_str());
  fprintf(file, "%sDerivedPrivacy    = %s\n", EV_NS(Indent(indent)), stgcore::to_string(_derivedPrivacy).c_str());
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetIncStr(IncrementType inc)
{
  switch (inc) {
    case IncByTestNum    : return "Test Number";
    case IncByLimitStruct: return "LimitStruct";
  }
  return "None";
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::Copy(const UTL_LimitStruct &limit, bool dflt)
{
  SetTestNumber(limit._testNumber);
  SetName(limit.GetName());
  SetUnits(limit.GetUnits());
  SetDlogText(limit.GetDlogText());

  _inc      = limit._inc;
  _arrayEnd = limit._arrayEnd;
  _skippingEnable     = limit._skippingEnable;
  _skipping           = limit._skipping;
  _samplingEnable     = limit._samplingEnable;
  _testFail           = limit._testFail;
  _samplingStartAfter = limit._samplingStartAfter;
  _samplingInterval   = limit._samplingInterval;
  _skipIntervalCounter = limit._skipIntervalCounter;
  _skipSamplingCounter = limit._skipSamplingCounter;
  _testFailPerSite     = limit._testFailPerSite;

  Expr *expr = limit.GetSimValue();
  if (expr)
    AllocSimValueExpr(expr);
  else
    SetSimValue(0);

  int numSets = limit.GetNumLimitSets();
  for (int idx = 0; idx < numSets; ++idx) {
    LimitSet *limitSet = AddLimitSet(idx);
    if (limitSet)
      limitSet->Copy(*limit.GetLimitSet(idx));
  }

  LimitSet *qaSet = limit.GetQALimitSet();
  if (qaSet) {
    LimitSet *limitSet = AddQALimitSet();
    limitSet->Copy(*qaSet);
  }

  if (dflt) // don't load test result if defult limit struct
    return;

  expr = limit.GetTestResult();
  if (expr)
    AllocTestResultExpr(expr);
  else
    SetTestResult(0);
}

//------------------------------------------------------------------------------
std::string UTL_LimitStruct::MakeBaseSymbolName(int testNum)
{
  char name[128];
  sprintf(name, "%s%d", TestNumNamePrefix, testNum);
  return name;
}

//------------------------------------------------------------------------------
int UTL_LimitStruct::ConvToTestNum(const char *name)
{
  return ((!emptyStr(name) && name[0] == TestNumNamePrefix[0]) ? atoi(name + 1) : 0);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::RenameExprs(bool renameTestNum)
{
  int num = GetNumLimitSets();
  for (int idx = 0; idx < num; ++idx) {
    LimitSet *limitset = GetLimitSet(idx);
    if (limitset) {
      UpdateExprName(limitset->GetLowLimit(), LowLimitName, renameTestNum, idx);
      UpdateExprName(limitset->GetHighLimit(), HighLimitName, renameTestNum, idx);
    }
  }

  LimitSet *qaset = GetQALimitSet();
  if (qaset) {
    UpdateExprName(qaset->GetLowLimit(), QALowLimitName, renameTestNum);
    UpdateExprName(qaset->GetHighLimit(), QAHighLimitName, renameTestNum);
  }

  UpdateExprName(_simValue.dref(), SimValueName, renameTestNum);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::UpdateExprName(Expr *expr, const char *type,
                                     bool renameTestNum, int setIdx)
{
  if (!expr) return;

  // remove all but one name.
  // NumNames() returns (# names + 1) if any alias is defined and it looks like a bug.
  int num = expr->NumNames();
  if (num > 1) {
    for (int idx = 2; idx < num; ++idx)
      expr->RemoveLastAlias();
  }

  const UTL_LimitTable *parent  = GetParent();
  ev_type               objType = parent->GetType();

  // build type name
  char buf[128];
  if (setIdx >= 0) snprintf(buf, 128, "%s%d", type, setIdx);
  else             strcpy(buf, type);
  const SharedString *typeStr = EV_CURTP->GetSharedStringTable().Submit(objType, buf);

  // get test num string
  const SharedString *testNumStr = 0;
  if (renameTestNum || setIdx == 0) // 0 always has two names for Limit & Limit0
    testNumStr = getTestNumSharedStr(_testNumber, objType);

  // rename using test num if changed
  if (renameTestNum)
    expr->ReName(*parent, testNumStr, typeStr);

  // add aliases to expr
  addAliases(expr, GetName(), (setIdx == 0 ? type : 0), typeStr, testNumStr, objType);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::AllocExpr(Expr *src, const char *type,
                                 bool nameTheExpr, const char *alias)
{
  const UTL_LimitTable *parent     = GetParent();
  const SharedString   *testNumStr = 0;
  const SharedString   *typeStr    = 0;
  ev_type               objType    = parent->GetType();

  if (nameTheExpr) {
    testNumStr = getTestNumSharedStr(_testNumber, objType);
    typeStr = EV_CURTP->GetSharedStringTable().Submit(objType, type);
  }

  Expr *expr = new(BASE_SHARED_SHMINFO) Expr(*parent, testNumStr, typeStr);
  expr->SetParentLookupId (_testNumber);

  if (nameTheExpr) // add aliases to expr
    addAliases(expr, GetName(), alias, typeStr, testNumStr, objType);

  if (src) { // copy the source
    const char *exprStr = src->DisplayCell(ev_ShowExpr);
    if (!emptyStr(exprStr))
      expr->Change(exprStr);
  }

  return expr;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::ChangeExpr(Expr *expr, const char *str, int grp, int row)
{
  if (!expr)
    return;

  expr->Change(str ? str : "");
  if (emptyStr(str))
    expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);

  _parent->NotifyChange(grp, row);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::ValidValue(const char *str, ColumnType col, int setIdx) const
{
  if (emptyStr(str))
    return true;

  const UTL_LimitTable *parent = GetParent();
  if (!parent)
    return true;

  Expr            *csvFile = parent->GetCSVFile();
  bool             hasCSV  = (csvFile && !csvFile->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));
  if (!hasCSV)
    return true;

  // create a temporary expression to check the type
  ErrorMgmt dummy("ValidValue");
  Expr::SuspendErrorReports();
  Expr tmpExpr(str, *parent);
  Expr::ResumeErrorReports();
  ExprType &type = tmpExpr.GetExprType();
  char buf[512];

  // if csv file is defined, TMResult and Bool are not allowed
  if (hasCSV && (type == EXPR_BOOLEAN || type == ExprType("TM_RESULT:"))) {
    sprintf(buf, "Unsupported Expression type %s when CSV file is defined",
            (type == EXPR_BOOLEAN ? "BOOLEAN" : "TM_RESULT"));
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  return true;
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::ValidTypeForCSV() const
{
  int numSets = GetMaxNumLimitSets();
  for (int idx = 0; idx < numSets; ++idx) {
    if (!ValidTypeForCSV(GetLowLimit(idx)) ||
        !ValidTypeForCSV(GetHighLimit(idx)))
    return false;
  }

  return true;
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::ValidTypeForCSV(Expr *expr) const
{
  if (expr) {
    ExprType &type = expr->GetExprType();
    if (type == EXPR_BOOLEAN || type == ExprType("TM_RESULT:"))
      return false;
  }

  return true;
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetLimitStr(const Expr         *expr,
                                         ev_ExprDisplayMode  dispMode,
                                         const FloatArray   *gb,
                                         bool                subtract) const
{
  if (!expr || expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    return 0;

  if (dispMode == ev_ShowExpr)
    return expr->DisplayCell(ev_ShowExpr);

  // if not float nor int type call DisplayCell()
  ExprFundementalType type = expr->GetFundementalType();
  if (type == EXPR_ARRAY) {
    const ExprType      *arrType  = expr->GetExprType().GetIndirectType();
    ExprFundementalType  arrFType = arrType->GetType();
    if (!arrType->HasFloatData() && arrFType != EXPR_INTEGER && arrFType != EXPR_UNSIGNED)
      return expr->DisplayCell(dispMode);
  }
  else if (!expr->GetExprType().HasFloatData() &&
           type != EXPR_INTEGER && type != EXPR_UNSIGNED)
    return expr->DisplayCell(dispMode);

  // return a similar format as DisplayCell() but without units
  // apply guardband if necessary
  switch (dispMode) {
    case ev_ShowValue     : return GetValueStr(*expr, gb, subtract);
    case ev_ShowMultiValue: return ShowMultiValue(*expr, gb, subtract);
    case ev_ShowMultiRange: return ShowMultiRange(*expr, gb, subtract);
    default: break;
  }

  return "INVALID MODE";
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::ShowMultiValue(const Expr       &expr,
                                            const FloatArray *gb,
                                            bool              subtract) const
{
  if (!expr.IsStatusFlagSet(MULTI_VALUED))
    return GetValueStr(expr, gb, subtract);

  ev_SiteInfo   &sites     = EV_CURTP->GetLoadedSites();
  ev_SiteNumber  maxSite   = sites.GetMaxSite();
  char           buf[1024] = "";

  for (ev_SiteNumber site = 1; site <= maxSite; ++site) {
    const char *str = sites.IsSiteSet(site) ? GetValueStr(expr, gb, subtract, site) : "--";
    int         len = strlen(buf);
    sprintf(buf + len, "%s%s", (len > 0 ? "," : ""), str);
  }

  return EV_Buffer::Submit(buf);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::ShowMultiRange(const Expr       &expr,
                                            const FloatArray *gb,
                                            bool              subtract) const
{
  if (!expr.IsStatusFlagSet(MULTI_VALUED))
    return GetValueStr(expr, gb, subtract);

  double max       = 0.0;
  double min       = 9999999999.0;
  bool   first     = true;
  char   buf[1024] = "";
  string minStr, maxStr;
  ExprFundementalType type = expr.GetFundementalType();

  ev_SiteNumber buffer[2];
  for (const ev_SiteNumber *site = expr.GetSiteList(ev_AllSites, buffer);
       *site != ev_NoSite; ++site) {
    if (type == EXPR_ARRAY) {
      double arrMin = expr.GetArrayId(*site).GetMin(*site);
      double arrMax = expr.GetArrayId(*site).GetMax(*site);
      if (first || arrMin < min) {
        min = arrMin;
        minStr = GetValueStr(expr, gb, subtract, *site);
      }
      if (first || arrMax > max) {
        max = arrMax;
        maxStr = GetValueStr(expr, gb, subtract, *site);
      }
    }
    else {
      double value = expr.GetValue(*site);
      if (first || value < min) {
        min = value;
        minStr = GetValueStr(expr, gb, subtract, *site);
      }
      if (first || value > max) {
        max = value;
        maxStr = GetValueStr(expr, gb, subtract, *site);
      }
    }
    first = false;
  }

  sprintf(buf, "%s..%s", minStr.c_str(), maxStr.c_str());
  return EV_Buffer::Submit(buf);
}

//------------------------------------------------------------------------------
const char *UTL_LimitStruct::GetValueStr(const Expr       &expr,
                                         const FloatArray *gb,
                                         bool              subtract,
                                         ev_SiteNumber     site) const
{
  if (site < 1)
    site = expr.GetDisplaySite();

  if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(&expr))
      return "????";

  double val = expr.GetValue(site);
  if (val == BAD_FLOAT_NUMBER)
    return EXPR_BAD_VALUE_STRING;
  if (val == TR_NO_FLOAT)
    return EXPR_NO_VALUE_STRING;
  if (val == EV_MIN_CONSTRAINT || val == EV_MAX_CONSTRAINT)
    return "";

  char   buf[1024] = "";
  double gbVal = (gb ? getGB(gb, 0, subtract) : 0.0);

  // non array value
  ExprFundementalType type = expr.GetFundementalType();
  if (type != EXPR_ARRAY) {
    sprintf(buf, "%g", expr.GetValue(site) + gbVal);
    return EV_Buffer::Submit(buf);
  }

  // process array

  const ev_ArrayId &arrId = expr.GetInternalValue(site).GetArrayId();
  if (!arrId.IsValid())
    return "INVALID ARRAY";

  double min       = arrId.GetMinDouble(site);
  double max       = arrId.GetMaxDouble(site);
  int    numDim    = arrId.GetNumDimensions();
  int    numPoints = arrId.GetTotalNumPoints();

  if (gb) { // apply guardband
    if (numPoints <= 1 || getNumGB(gb) == 1) {
      min += gbVal;
      max += gbVal;
    }
    else if (numDim <= 1) {
      int arrSize = arrId.MultiSiteEnabled() ? arrId.GetNumPointsInSite(site) : numPoints;
      for (int idx = 0, cnt = 0; idx < arrSize && cnt < 2; ++idx) {
        double val = arrId.GetFloatValue(idx, site);
        if (val == min) { min += getGB(gb, idx, subtract); ++cnt; }
        if (val == max) { max += getGB(gb, idx, subtract); ++cnt; }
      }
    }
  }

  char minStr[64], maxStr[64];
  sprintf(minStr, "%g", min);
  sprintf(maxStr, "%g", max);

  if (numDim <= 1) {
    if (numPoints <= 1)
      sprintf(buf, "%s[%d]", minStr, numPoints);
    else {
      if (arrId.MultiSiteEnabled())
        numPoints = arrId.GetNumPointsInSite(site);
      sprintf(buf, "%s .. %s[%d]", minStr, maxStr, numPoints);
    }
  }
  else {
    if (numPoints <= 1) sprintf(buf, "%s", minStr);
    else                sprintf(buf, "%s .. %s", minStr, maxStr);

    for (int dim = 0; dim < numDim; ++dim)
      sprintf(buf + strlen(buf), "[%d]", arrId.GetNumPoints(dim));
  }

  return EV_Buffer::Submit(buf);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::AddToActiveList(int num) const
{
  // make base symbol name
  std::string name(MakeBaseSymbolName(num));

  // add the test number
  AddToActiveList(name.c_str());
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::AddToActiveList(const char *name) const
{
  if (emptyStr(name))
    return;

  UTL_LimitStructBaseSymbol *obj =
        static_cast<UTL_LimitStructBaseSymbol *>(TR_FindSymbol(name, EV_LIMIT_STRUCT));

  // create new symbol for the limit struct name if not found
  if (!obj) {
    obj = new(BASE_SHMINFO) UTL_LimitStructBaseSymbol(name);
    if (!obj)
      return;
  }

  obj->add();
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::RemoveFromActiveList(int num) const
{
  // make base symbol name
  std::string name(MakeBaseSymbolName(num));

  // remove the test number
  RemoveFromActiveList(name.c_str());
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::RemoveFromActiveList(const char *name, UTL_LimitStructBaseSymbol *obj) const
{
  if (!obj && !emptyStr(name))
    obj = static_cast<UTL_LimitStructBaseSymbol *>(TR_FindSymbol(name, EV_LIMIT_STRUCT));

  // remove from the list and if the list is empty destroy it
  if (obj && obj->remove())
    obj->Destruct();
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::UpdateActiveList(int oldNum, int newNum)
{
  if (newNum == 0) { // clear the test num
    if (oldNum > 0) {
      std::string oldName(MakeBaseSymbolName(oldNum));
      UpdateActiveList(oldName.c_str(), 0);
    }
  }
  else if (oldNum <= 0)
    AddToActiveList(newNum);
  else {
    std::string oldName(MakeBaseSymbolName(oldNum));
    std::string newName(MakeBaseSymbolName(newNum));
    UpdateActiveList(oldName.c_str(), newName.c_str());
  }
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::UpdateActiveList(const char *oldName, const char *newName)
{
  if (!emptyStr(oldName)) {
    UTL_LimitStructBaseSymbol *obj =
        static_cast<UTL_LimitStructBaseSymbol *>(TR_FindSymbol(oldName, EV_LIMIT_STRUCT));

    if (obj) {
      // rename BaseSymbol if oldName is used only once and newName is not used
      if (obj->refCount() == 1 && !emptyStr(newName) && !TR_FindSymbol(newName)) {
        obj->Rename(newName, TestNumNamePrefix);
        return;
      }

      // remove old one
      RemoveFromActiveList(0, obj);
    }
  }

  // add new one
  if (!emptyStr(newName))
    AddToActiveList(newName);
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::IsDefault() const
{
  return (this == _parent->GetLimitDefault());
}

//------------------------------------------------------------------------------
bool UTL_LimitStruct::IsEnabled(ColumnType col, int setIdx, bool err) const
{
  if (_parent->IsColumnEnabled(col, setIdx))
    return true;

  if (!err)
    return false;

  const char *name;
  switch (col) {
    case TestNum    : name = "Test Number";  break;
    case LowLimit   : name = "Low Limit";    break;
    case HighLimit  : name = "High Limit";   break;
    case Units      : name = "Units";        break;
    case DlogText   : name = "Dlog Text";    break;
    case FailBin    : name = "Fail Bin";     break;
    case Name       : name = "Name";         break;
    case SimValue   : name = "Sim Value";    break;
    case IncrementBy     : name = "Increment By";         break;
    case ArrayEnd   : name = "Array End";    break;
    case QALowLimit      : name = "QA Low Limit";         break;
    case QAHighLimit     : name = "QA High Limit";        break;
    case QABin           : name = "QA Bin";               break;
    case SkipEnable      : name = "Skipping Enable";      break;
    case SampleEnable    : name = "Sampling Enable";      break;
    case SampleStartAfter: name = "Sampling Start After"; break;
    case SampleInterval  : name = "Sampling Interval";    break;
    case Privacy         : name = "Privacy";              break;
    default         : name = "Undefined";    break;
  }

  char buf[256];
  if (setIdx < 0)
  sprintf(buf, "%s column is disabled and cannot change the value", name);
  else
    sprintf(buf, "%s%d column is disabled and cannot change the value", name, setIdx);

  tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
  return false;
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetLowGuardBand(const vector<double> &val)
{
  if (val.empty())
    return;

  int numVal = val.size();
  for (int idx = 0; idx < numVal; ++idx)
    _lowGuardBand[idx] = val[idx];

  if (_parent->GetGuardBandOption() == UTL_LimitTable::Off)
    _parent->SetGuardBandOption(UTL_LimitTable::Applied);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::SetHighGuardBand(const vector<double> &val)
{
  if (val.empty())
    return;

  int numVal = val.size();
  for (int idx = 0; idx < numVal; ++idx)
    _highGuardBand[idx] = val[idx];

  if (_parent->GetGuardBandOption() == UTL_LimitTable::Off)
    _parent->SetGuardBandOption(UTL_LimitTable::Applied);
}

//------------------------------------------------------------------------------
int UTL_LimitStruct::GetMaxNumLimitSets() const
{
  return _parent->GetMaxNumLimitSets();
}

//------------------------------------------------------------------------------
int UTL_LimitStruct::GetNumberOfLimitSets() const
{
  return GetNumLimitSets();
}

//------------------------------------------------------------------------------
LimitSet *UTL_LimitStruct::GetLimitSet(int setIdx) const
{
  return (setIdx >= 0 && setIdx < GetNumLimitSets() ? _limitSets[setIdx].dref() : 0);
}

//------------------------------------------------------------------------------
LimitSet *UTL_LimitStruct::AddLimitSet(int setIdx)
{
  LimitSet *limitSet = GetLimitSet(setIdx);
  if (limitSet)
    return limitSet;

  int max = GetMaxNumLimitSets();
  if (setIdx > max) {
    char buf[256];
    snprintf(buf, 256, "Cannot add noncontiguous limits and bins index %d", setIdx);
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return 0;
  }

  // add new limit set cols if valid to add
  if (setIdx == max && !_parent->AddLimitSet())
    return 0;

  limitSet  = new(BASE_SHARED_SHMINFO) LimitSet(*this, setIdx);
  _limitSets[setIdx] = *limitSet;

  return limitSet;
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetLowLimitInternal(int setIdx) const
{
  LimitSet *limitSet = GetLimitSet(setIdx);
  return (limitSet ? limitSet->GetLowLimit() : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetHighLimitInternal(int setIdx) const
{
  LimitSet *limitSet = GetLimitSet(setIdx);
  return (limitSet ? limitSet->GetHighLimit() : 0);
}

//------------------------------------------------------------------------------
EVO_Bin *UTL_LimitStruct::GetFailBinInternal(int setIdx) const
{
  LimitSet *limitSet = GetLimitSet(setIdx);
  return (limitSet ? limitSet->GetBin() : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetQALowLimitInternal() const
{
  LimitSet *limitSet = GetQALimitSet();
  return (limitSet ? limitSet->GetLowLimit() : 0);
}

//------------------------------------------------------------------------------
Expr *UTL_LimitStruct::GetQAHighLimitInternal() const
{
  LimitSet *limitSet = GetQALimitSet();
  return (limitSet ? limitSet->GetHighLimit() : 0);
}

//------------------------------------------------------------------------------
EVO_Bin *UTL_LimitStruct::GetQABinInternal() const
{
  LimitSet *limitSet = GetQALimitSet();
  return (limitSet ? limitSet->GetBin() : 0);
}


//------------------------------------------------------------------------------
void UTL_LimitStruct::SetTestFailPerSite(const UTL::SITE &site)
{
    _testFailPerSite.set((size_t)site);
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::ResetPerSiteFails()
{
    _testFailPerSite.reset();
}

//------------------------------------------------------------------------------
void UTL_LimitStruct::CheckPerSiteFail()
{
    // if This LimitStruct has a Fail and the same site did not fail a non-sampled test
    // then set _testFail flag.

    std::bitset<UTL::MAX_SUPPORTED_SITES> tmp = _testFailPerSite;
    tmp ^= LTXC::GetNonSamplingFails();
    tmp &= _testFailPerSite;
    if (tmp.any())
        _testFail = true;
}

////////////////////////////////////////////////////////////////////////////////
// LimitSet Class
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
LimitSet::LimitSet(const UTL_LimitStruct &parent, int setIdx)
        : BaseSharedObject(),
          _parent(parent),
          _setIndex(setIdx)
{
}

//------------------------------------------------------------------------------
LimitSet::LimitSet(const LimitSet &limitSet, const UTL_LimitStruct &parent)
        : BaseSharedObject(),
          _parent(parent),
          _setIndex(limitSet._setIndex),
          _bin(limitSet._bin)
{
  Expr *expr = limitSet.GetLowLimit();
  if (expr)
    AllocLowLimitExpr(expr);

  expr = limitSet.GetHighLimit();
  if (expr)
    AllocHighLimitExpr(expr);

  SetBin(limitSet.GetBin());
}

//------------------------------------------------------------------------------
LimitSet::~LimitSet()
{
  delete GetLowLimit();
  delete GetHighLimit();
  SetBin(0);
}

//------------------------------------------------------------------------------
void LimitSet::Copy(const LimitSet &limit)
{
  Expr *expr = limit.GetLowLimit();
  if (expr)
    AllocLowLimitExpr(expr);
  else
    if (QALimitSet()) _parent->SetQALowLimit(0, _setIndex);
    else              _parent->SetLowLimit(0, _setIndex);

  expr = limit.GetHighLimit();
  if (expr)
    AllocHighLimitExpr(expr);
  else
    if (QALimitSet()) _parent->SetQAHighLimit(0, _setIndex);
    else              _parent->SetHighLimit(0, _setIndex);

  SetBin(limit.GetBin());
}

//------------------------------------------------------------------------------
Expr *LimitSet::AllocLowLimitExpr(Expr *src)
{
  Expr *expr = GetLowLimit();
  if (!expr) {
    char name[128];
    bool isDefault = _parent->IsDefault();
    if (_setIndex < 0)
      snprintf(name, 128, "%s",   QALowLimitName);
    else if (isDefault)
      snprintf(name, 128, "%s",   LowLimitName);
    else
      snprintf(name, 128, "%s%d", LowLimitName, _setIndex);

    // first limit adds type name for backward compatibiliy
    expr = _parent->AllocExpr(src, name, !isDefault, (_setIndex == 0 ? LowLimitName : 0));
    _lowLimit = *expr;
  }
  return expr;
}

//------------------------------------------------------------------------------
Expr *LimitSet::AllocHighLimitExpr(Expr *src)
{
  Expr *expr = GetHighLimit();
  if (!expr) {
    char name[128];
    bool isDefault = _parent->IsDefault();
    if (_setIndex < 0)
      snprintf(name, 128, "%s",   QAHighLimitName);
    else if (isDefault)
      snprintf(name, 128, "%s",   HighLimitName);
    else
      snprintf(name, 128, "%s%d", HighLimitName, _setIndex);

    // first limit adds type name for backward compatibiliy
    expr = _parent->AllocExpr(src, name, !isDefault, (_setIndex == 0 ? HighLimitName : 0));
    _highLimit = *expr;
  }
  return expr;
}

//------------------------------------------------------------------------------
void LimitSet::SetBin(EVO_Bin *bin)
{
  EVO_Bin *curBin = GetBin();
  if (curBin)
    curBin->DelAncestor(_parent->GetParent());

  if (bin) {
    bin->AddAncestor(_parent->GetParent());
    _bin = *bin;
  }
  else
    _bin.SetNull();
}

//------------------------------------------------------------------------------
bool LimitSet::UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj)
{
  if (oldObj == GetBin()) {
    if (newObj)
      _bin = *(EVO_Bin *)newObj;
    else
      _bin.SetNull();
    return true;
  }

  return false;
}

//------------------------------------------------------------------------------
void LimitSet::DebugDump(FILE *file, unsigned int indent) const
{
  if (_setIndex >= 0) {
    if (GetLowLimit())
      fprintf(file, "%sLow Limit [%d]     = %s\n", EV_NS(Indent(indent)), _setIndex,
              EV_NS(GetLowLimit()->GetValue(NATURAL_FORMAT)));
    if (GetHighLimit())
      fprintf(file, "%sHigh Limit[%d]     = %s\n", EV_NS(Indent(indent)), _setIndex,
              EV_NS(GetHighLimit()->GetValue(NATURAL_FORMAT)));
    if (GetBin())
      fprintf(file, "%sBin       [%d]     = %s\n", EV_NS(Indent(indent)), _setIndex,
              EV_NS(GetBin()->Id()));
  }
  else {
    if (GetLowLimit())
      fprintf(file, "%sQA Low Limit      = %s\n", EV_NS(Indent(indent)),
              EV_NS(GetLowLimit()->GetValue(NATURAL_FORMAT)));
    if (GetHighLimit())
      fprintf(file, "%sQA High Limit     = %s\n", EV_NS(Indent(indent)),
              EV_NS(GetHighLimit()->GetValue(NATURAL_FORMAT)));
    if (GetBin())
      fprintf(file, "%sQA Bin            = %s\n", EV_NS(Indent(indent)),
              EV_NS(GetBin()->Id()));
  }
}
