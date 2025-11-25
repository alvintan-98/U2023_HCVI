////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_LimitTable.h"

namespace {
  inline bool emptyStr(const char *str) { return (!str || str[0] == '\0'); }
};


//------------------------------------------------------------------------------
LimitTableFileHeader::LimitTableFileHeader(const UTL_LimitTable &parent)
        : BaseSharedObject(),
          _parent(parent),
          _qaEnable(false),
          _qaStartAfter(-1),
          _qaInterval(-1),
          _qaStopAfter(-1),
          _qaRetestCount(0),
          _qaKeepProdPassBin(true),
          _qaLimitsRequired(true),
          _qaSampleAllSites(false),
          _downgradingEnable(false),
          _skippingEnable(false),
          _samplingEnable(false),
          _improvedLimitScaling(true),
          _binPriority(SoftBin)
{
}

//------------------------------------------------------------------------------
LimitTableFileHeader::LimitTableFileHeader(const LimitTableFileHeader &fileHeader,
                                           const UTL_LimitTable       &parent)
        : BaseSharedObject(),
          _parent(parent),
          _name(fileHeader._name, BASE_SHARED_SHMINFO),
          _limitType(fileHeader._limitType, BASE_SHARED_SHMINFO),
          _revision(fileHeader._revision, BASE_SHARED_SHMINFO),
          _date(fileHeader._date, BASE_SHARED_SHMINFO),
          _comment(fileHeader._comment, BASE_SHARED_SHMINFO),
          _qaEnable(fileHeader._qaEnable),
          _qaStartAfter(fileHeader._qaStartAfter),
          _qaInterval(fileHeader._qaInterval),
          _qaStopAfter(fileHeader._qaStopAfter),
          _qaRetestCount(fileHeader._qaRetestCount),
          _qaKeepProdPassBin(fileHeader._qaKeepProdPassBin),
          _qaLimitsRequired(fileHeader._qaLimitsRequired),
          _qaSampleAllSites(fileHeader._qaSampleAllSites),
          _downgradingEnable(fileHeader._downgradingEnable),
          _skippingEnable(fileHeader._skippingEnable),
          _samplingEnable(fileHeader._samplingEnable),
          _improvedLimitScaling(fileHeader._improvedLimitScaling),
          _binPriority(fileHeader._binPriority)
{
  SetQASubFlow(fileHeader.GetQASubFlow());
  SetQABin(fileHeader.GetQABin());
  SetQASampleBin(fileHeader.GetQASampleBin());
}

//------------------------------------------------------------------------------
LimitTableFileHeader::~LimitTableFileHeader()
{
  _name.free();
  _limitType.free();
  _revision.free();
  _date.free();
  _comment.free();

  SetQASubFlow(0);
  SetQABin(0);
  SetQASampleBin(0);
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetName(const char *name)
{
  if (!emptyStr(name))
    _name.strcpy(name, BASE_SHARED_SHMINFO);
  else
    _name.free();
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetLimitType(const char *limitType)
{
  if (!emptyStr(limitType))
    _limitType.strcpy(limitType, BASE_SHARED_SHMINFO);
  else
    _limitType.free();
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetRevision(const char *revision)
{
  if (!emptyStr(revision))
    _revision.strcpy(revision, BASE_SHARED_SHMINFO);
  else
    _revision.free();
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetDate(const char *date)
{
  if (!emptyStr(date))
    _date.strcpy(date, BASE_SHARED_SHMINFO);
  else
    _date.free();
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetComment(const char *comment)
{
  if (!emptyStr(comment))
    _comment.strcpy(comment, BASE_SHARED_SHMINFO);
  else
    _comment.free();
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQAEnable(bool enable)
{
  _qaEnable = enable;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQASubFlow(EVO_SubFlow *flow)
{
  EVO_SubFlow *curFlow = GetQASubFlow();
  if (curFlow)
    curFlow->DelAncestor(GetParent());

  if (flow) {
    flow->AddAncestor(GetParent());
    _qaSubFlow = *flow;
  }
  else
    _qaSubFlow.SetNull();

  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQABin(EVO_Bin *bin)
{
  EVO_Bin *curBin = GetQABin();
  if (curBin)
    curBin->DelAncestor(GetParent());

  if (bin) {
    bin->AddAncestor(GetParent());
    _qaBin = *bin;
  }
  else
    _qaBin.SetNull();

  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQASampleBin(EVO_Bin *bin)
{
  EVO_Bin *curBin = GetQASampleBin();
  if (curBin)
    curBin->DelAncestor(GetParent());

  if (bin) {
    bin->AddAncestor(GetParent());
    _qaSampleBin = *bin;
  }
  else
    _qaSampleBin.SetNull();

  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQAStartAfter(int num)
{
  _qaStartAfter = num;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQAInterval(int num)
{
  _qaInterval = num;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQAStopAfter(int num)
{
  _qaStopAfter = num;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQARetestCount(int num)
{
  _qaRetestCount = (num >= 0 ? num : 0);
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQAKeepProductionPassBin(bool keep)
{
  _qaKeepProdPassBin = keep;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQALimitsRequired(bool required)
{
  _qaLimitsRequired = required;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetQASampleAllSites(bool set)
{
  _qaSampleAllSites = set;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetDowngradingEnable(bool enable)
{
  if (!enable && _parent->GetMaxNumLimitSets() > 1) {
    char buf[256];
    snprintf(buf, 256, "Cannot disable Downgrading because multiple limits and bins "
             "are defined in the LimitTable %s", _parent->GetFullName());
    tr_error_handler(ERR_EVERROR, LIMIT_TABLE, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return;
  }

  _downgradingEnable = enable;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetSkippingEnable(bool enable)
{
  _skippingEnable = enable;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetSamplingEnable(bool enable)
{
  _samplingEnable = enable;
  _parent->NotifyChange();

  // Change was made so start from the beginning
  _parent->ResetCounter();

}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetImprovedScaling(bool enable)
{
  bool current = _improvedLimitScaling;
  _improvedLimitScaling = enable;
  _parent->NotifyChange();
  if ((current != _improvedLimitScaling) && (GetParent() == EV_CURTP->GetActiveLimitTable()))
    EV_CURTP -> set_limit_scale_level((int)_improvedLimitScaling);
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::SetBinPriority(BinPriority priority)
{
  _binPriority = priority;
  _parent->NotifyChange();
}

//------------------------------------------------------------------------------
const char *LimitTableFileHeader::GetBinPriorityStr(BinPriority priority)
{
  switch (priority) {
    case SoftBin       : return "Soft Bin";
    case ExecutionOrder: return "Execution Order";
  }
  return "Undefined";
}

//------------------------------------------------------------------------------
bool LimitTableFileHeader::UpdateObject(const BaseSymbol *oldObj, const BaseSymbol *newObj)
{
  if (oldObj == GetQASubFlow()) {
    if (newObj) _qaSubFlow = *(EVO_SubFlow *)newObj;
    else        _qaSubFlow.SetNull();
    return true;
  }

  bool ret = false;
  if (oldObj == GetQABin()) {
    if (newObj) _qaBin = *(EVO_Bin *)newObj;
    else        _qaBin.SetNull();
    ret = true;
  }

  if (oldObj == GetQASampleBin()) {
    if (newObj) _qaSampleBin = *(EVO_Bin *)newObj;
    else        _qaSampleBin.SetNull();
    return true;
  }

  return ret;
}

//------------------------------------------------------------------------------
void LimitTableFileHeader::DebugDump(FILE *file, unsigned int indent) const
{
  fprintf(file, "%sName               = %s\n", EV_NS(Indent(indent)), EV_NS(GetName()));
  fprintf(file, "%sLimitType          = %s\n", EV_NS(Indent(indent)), EV_NS(GetLimitType()));
  fprintf(file, "%sRevision           = %s\n", EV_NS(Indent(indent)), EV_NS(GetRevision()));
  fprintf(file, "%sDate               = %s\n", EV_NS(Indent(indent)), EV_NS(GetDate()));
  fprintf(file, "%sComment            = %s\n", EV_NS(Indent(indent)), EV_NS(GetComment()));
  fprintf(file, "%sQA Enable          = %s\n", EV_NS(Indent(indent)), _qaEnable ? "True" : "False");

  if (GetQASubFlow())
    fprintf(file, "%sQA SubFlow         = %s\n", EV_NS(Indent(indent)), EV_NS(GetQASubFlow()->Id()));

  if (GetQABin())
    fprintf(file, "%sQA Default Bin     = %s\n", EV_NS(Indent(indent)), EV_NS(GetQABin()->Id()));
  if (GetQASampleBin())
    fprintf(file, "%sQA Sample Bin      = %s\n", EV_NS(Indent(indent)), EV_NS(GetQASampleBin()->Id()));

  fprintf(file, "%sQA StartAfter      = %d\n", EV_NS(Indent(indent)), _qaStartAfter);
  fprintf(file, "%sQA Interval        = %d\n", EV_NS(Indent(indent)), _qaInterval);
  fprintf(file, "%sQA StopAfter       = %d\n", EV_NS(Indent(indent)), _qaStopAfter);
  fprintf(file, "%sQA RetestCount     = %d\n", EV_NS(Indent(indent)), _qaRetestCount);
  fprintf(file, "%sQA KeepProdPassBin = %s\n", EV_NS(Indent(indent)), _qaKeepProdPassBin ? "True" : "False");
  fprintf(file, "%sQA LimitsRequired  = %s\n", EV_NS(Indent(indent)), _qaLimitsRequired ? "True" : "False");
  fprintf(file, "%sQA SampleAllSites  = %s\n", EV_NS(Indent(indent)), _qaSampleAllSites ? "True" : "False");
  fprintf(file, "%sDowngrading Enable = %s\n", EV_NS(Indent(indent)), _downgradingEnable ? "True" : "False");
  fprintf(file, "%sSkipping Enable    = %s\n", EV_NS(Indent(indent)), _skippingEnable ? "True" : "False");
  fprintf(file, "%sSampling Enable    = %s\n", EV_NS(Indent(indent)), _samplingEnable ? "True" : "False");
  fprintf(file, "%sBinPriority        = %s\n", EV_NS(Indent(indent)), GetBinPriorityStr(_binPriority));
  fprintf(file, "%sImproved Scaling   = %s\n", EV_NS(Indent(indent)), _improvedLimitScaling ? "True" : "False");
}
