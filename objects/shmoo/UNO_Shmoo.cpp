////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include <stdexcept>
#include "TestProg.hxx"
#include "UTL_UTest.h"
#include "UNO_Shmoo.h"
#include "EventsAPI.h"

// static ShmooAlgorithmName variables
// put them here to build into libev_com.so
#include "UTL_ShmooAlgorithm.h"
const char *ShmooAlgorithmName::Scan         = "SCAN";
const char *ShmooAlgorithmName::Binary       = "BINARY_SEARCH";
const char *ShmooAlgorithmName::Linear       = "LINEAR_SEARCH";
const char *ShmooAlgorithmName::BinLin       = "BINLIN_SEARCH";
const char *ShmooAlgorithmName::LinLin       = "LINLIN_SEARCH";
const char *ShmooAlgorithmName::SerialBinary = "SERIAL_BINARY_SEARCH";
const char *ShmooAlgorithmName::SerialLinear = "SERIAL_LINEAR_SEARCH";
const char *ShmooAlgorithmName::SerialBinLin = "SERIAL_BINLIN_SEARCH";
const char *ShmooAlgorithmName::SerialLinLin = "SERIAL_LINLIN_SEARCH";


namespace {
  const int MaxNumAxes = 3; // max # of axes allowed in shmoo
};

//------------------------------------------------------------------------------
UNO_Shmoo::UNO_Shmoo()
        : BaseSymbol(EV_SHMOO),
          _axes(BASE_SYMBOL_SHMINFO),
          _axisIds(BASE_SYMBOL_SHMINFO),
          _axisId(0),
          _testGrpEnable(false),
          _bypin(false),
          _halt(false),
          _paramCheckFail(false),
          _data(0),
          _byCharTool(false),
          _readable(false),
          _testFailCount(false),
          _singlePointExec(false),
          _dataSpace(this),
          _byPlotTool(false)
{
}

//------------------------------------------------------------------------------
UNO_Shmoo::UNO_Shmoo(const char *name)
        : BaseSymbol(name, EV_SHMOO),
          _axes(BASE_SYMBOL_SHMINFO),
          _axisIds(BASE_SYMBOL_SHMINFO),
          _axisId(0),
          _testGrpEnable(false),
          _bypin(false),
          _halt(false),
          _paramCheckFail(false),
          _data(0),
          _byCharTool(false),
          _readable(false),
          _testFailCount(false),
          _singlePointExec(false),
          _dataSpace(this),
          _byPlotTool(false)
{
}

//------------------------------------------------------------------------------
UNO_Shmoo::UNO_Shmoo(const UNO_Shmoo &shmoo)
        : BaseSymbol(shmoo),
          _title(shmoo._title, BASE_SYMBOL_SHMINFO),
          _axes(BASE_SYMBOL_SHMINFO, 1, shmoo.GetNumAxes()),
          _axisIds(shmoo._axisIds, BASE_SYMBOL_SHMINFO),
          _axisId(0),
          _testGrpEnable(shmoo._testGrpEnable),
          _bypin(shmoo._bypin),
          _algorithm(shmoo._algorithm, BASE_SYMBOL_SHMINFO),
          _formatter(shmoo._formatter, BASE_SYMBOL_SHMINFO),
          _halt(shmoo._halt),
          _paramCheckFail(false),
          _byCharTool(false),
          _data(0),
          _readable(false),
          _testFailCount(shmoo._testFailCount),
          _singlePointExec(shmoo._singlePointExec),
          _singlePoint(shmoo._singlePoint),
          _dataSpace(this),
          _byPlotTool(false)
{
  int numAxes = shmoo.GetNumAxes();
  for (int idx = 0; idx < numAxes; ++idx)
    SetAxis(idx, shmoo._axes[idx].dref());

  SetTestGroup(shmoo.GetTestGroup(), shmoo.GetBlock());
}

//------------------------------------------------------------------------------
const char *UNO_Shmoo::GetAlgorithm(bool dflt) const
{
  const char *algorithm = _algorithm.GetString();
  return (EmptyStr(algorithm) && dflt ? ShmooAlgorithmName::Scan : algorithm);
}

//------------------------------------------------------------------------------
const char *UNO_Shmoo::GetFormatter(bool dflt) const
{
  const char *formatter = _formatter.GetString();
  return (EmptyStr(formatter) && dflt ? "ASCII_STDOUT" : formatter);
}

//------------------------------------------------------------------------------
EVO_Axis *UNO_Shmoo::GetAxis(int index) const
{
  return (index >= 0 && index < GetNumAxes() ? _axes[index].dref() : 0);
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::SetAxis(int index, EVO_Axis *axis)
{
  return SetAxis(index, axis, false);
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::InsertAxis(int index, EVO_Axis *axis, bool before)
{
  if (!before && index < GetNumAxes()) // to change insert after to insert before
    ++index;

  return (axis ? SetAxis(index, axis, true) : false);
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::DeleteAxis(int index)
{
  return ((index >= 0 && index < GetNumAxes()) ? SetAxis(index, 0, false) : false);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetTestGroupEnable(bool enable)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  _testGrpEnable = enable;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetByPin(bool bypin)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  _bypin = bypin;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetTestGroup(EVO_SharedFlowNode *testGrp, const char *block)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  EVO_SharedFlowNode *cur = GetTestGroup();
  if (cur)
    cur->DelAncestor(this);

  if (testGrp) {
    testGrp->AddAncestor(this);
    _testGrp = *testGrp;

    if (block)
      _block.strcpy(block, BASE_SHARED_SHMINFO);
    else
      _block.free();
  }
  else { // clear
    _testGrp.SetNull();
    _block.free();
  }
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ValidBlockName(EVO_SharedFlowNode &testGrp, const char *block)
{
  const BaseSymbol *exec = testGrp.GetExecuteObj();
  if (!EmptyStr(block) && exec && exec->GetType() == EV_UTEST) {
    const UTL_UTest *utest     = (UTL_UTest *)exec;
    int              numBlocks = utest->GetNumBlocks();
    for (int idx = 0; idx < numBlocks; ++idx) {
      const char *title = utest->GetTitle(idx);
      if (title && strcmp(title, block) == 0) // found
        return true;
    }
  }

  return false;
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::SetTestGroupName(const char *name)
{
  if (EmptyStr(name)) {
    SetTestGroup(0);
    return true;
  }

  // get test group
  BaseSymbol *obj;
  const char *dot = strchr(name, '.');
  if (dot) { // find test grp name
    int  len = dot - name;
    char testgrp[len + 1];
    strncpy(testgrp, name, len);
    testgrp[len] = '\0';
    obj = TR_FindSymbol(testgrp);
  }
  else
    obj = TR_FindSymbol(name);

  // check if test group is valid
  if (!obj || (obj->GetType() != EV_TESTGROUP && obj->GetType() != EV_CTESTGROUP)) {
    char buf[512];
    snprintf(buf, 512, "Undefined TestGroup %s", name);
    tr_error_handler(ERR_EVERROR, PLOT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  // check if block name is valid
  const char *blockName = 0;
  if (dot) {
    blockName = dot + 1;
    if (!ValidBlockName(*static_cast<EVO_SharedFlowNode *>(obj), blockName)) {
      char buf[512];
      snprintf(buf, 512, "Undefined TestGroup Block %s", name);
      tr_error_handler(ERR_EVERROR, PLOT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
      return false;
    }
  }

  SetTestGroup(static_cast<EVO_SharedFlowNode *>(obj), blockName); 
  return true;
}

//------------------------------------------------------------------------------
std::string UNO_Shmoo::GetTestGroupName() const
{
  const EVO_SharedFlowNode *testGrp = GetTestGroup();
  if (!testGrp)
    return "";

  const char *grpName  = testGrp->GetName();
  if (EmptyStr(grpName))
    return "";

  const char *block = GetBlock();
  if (EmptyStr(block))
    return grpName;

  // TestGroup.Block
  std::ostringstream strm;
  strm << grpName << "." << block;
  return strm.str();
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetTitle(const char *title)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  if (EmptyStr(title)) // clear
    _title.free();
  else
    _title.strcpy(title, BASE_SHARED_SHMINFO);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetAlgorithm(const char *algorithm)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  if (EmptyStr(algorithm)) // clear
    _algorithm.free();
  else
    _algorithm.strcpy(algorithm, BASE_SHARED_SHMINFO);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetFormatter(const char *formatter)
{
  // Notify UIPC clients of data change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);

  if (EmptyStr(formatter)) // clear
    _formatter.free();
  else
    _formatter.strcpy(formatter, BASE_SHARED_SHMINFO);
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::SetAxis(int index, EVO_Axis *axis, bool insert)
{
  char buf[256];
  int  numAxes = GetNumAxes();
  if (index >= MaxNumAxes || insert && numAxes == MaxNumAxes) {
    snprintf(buf, 256, "Maximum number of Axes can not be more than %d", MaxNumAxes);
    tr_error_handler(ERR_EVERROR, PLOT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  if (index < 0 || index > numAxes) {
    snprintf(buf, 256, "Invalid Axis index %d", index);
    tr_error_handler(ERR_EVERROR, PLOT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
  }

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  if (!insert) {
    EVO_Axis *cur = GetAxis(index);
    if (cur)
      cur->DelAncestor(this);
  }

  if (axis) {
    axis->AddAncestor(this);

    // make a space to insert
    if (insert && index < numAxes) {
      _axes.Skootch(index);
      _axisIds.Skootch(index);
    }

    // set new id
    if (insert || index == numAxes)
      _axisIds[index] = ++_axisId;

    _axes[index] = *axis;
  }
  else { // clear
    _axes.Squeeze(index);
    _axisIds.Squeeze(index);
  }
 
  EV_CURTP->UpdateDerivedPrivacy();
  return true;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::MoveAxis(int fromIdx, int toIdx, bool before)
{
  int numAxes = GetNumAxes();
  if (fromIdx < 0 || toIdx < 0 || fromIdx >= numAxes || toIdx >= numAxes)
    throw std::runtime_error("Invalid index to move");

  // nothing to do
  if (fromIdx == toIdx || (before && toIdx == fromIdx + 1) || (!before && toIdx == fromIdx - 1))
    return;

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  auto fromAxis = _axes[fromIdx];
  auto fromId   = _axisIds[fromIdx];
  int  target;

  if (fromIdx < toIdx) { // move up to make a space for target
    target = (before ? toIdx - 1 : toIdx);
    for (int idx = fromIdx + 1; idx <= target; ++idx)
      SetAxisAndId(idx - 1, _axes[idx], _axisIds[idx]);
  }
  else {                 // move down to make a space for target
    target = (before ? toIdx : toIdx + 1);
    for (int idx = fromIdx - 1; idx >= target; --idx)
      SetAxisAndId(idx + 1, _axes[idx], _axisIds[idx]);
  }

  SetAxisAndId(target, fromAxis, fromId);
}

//------------------------------------------------------------------------------
UNO_Shmoo *UNO_Shmoo::Clone(const std::string &name) const
{
  if (!IsCreatedByObjectAccessor()) { // not temporary object
    UNO_Shmoo *shmoo = new(BASE_SHMINFO) UNO_Shmoo(*this);
    shmoo->Rename(name.c_str());
    return shmoo;
  }
  return CloneTemporary(name);
}

UNO_Shmoo *UNO_Shmoo::CloneTemporary(const std::string &name) const
{
  // check new axis names
  char type[]  = { 'X', 'Y', 'Z' };
  int  numAxes = GetNumAxes();
  for (int idx = 0; idx < numAxes; ++idx) {
    EVO_Axis *axis = _axes[idx].dref();
    if (!axis)
      continue;

    // build new axis name
    std::string axisName = name + type[idx];
    if (TR_SymbolExists(axisName.c_str()) ||
        (EV_CURTP->GetProgName() && axisName == EV_CURTP->GetProgName())) // found name
      throw std::runtime_error(std::string("Failed to clone because object with "
                               "the name for the new axis already exists: ") + axisName);
  }

  UNO_Shmoo *shmoo = new(BASE_SHMINFO) UNO_Shmoo(*this);
  shmoo->Rename(name.c_str());

  // clone axes
  for (int idx = 0; idx < numAxes; ++idx) {
    EVO_Axis *axis = _axes[idx].dref();
    if (!axis)
      continue;

    EVO_Axis *newAxis = new(BASE_SHMINFO) EVO_Axis(*axis);
    newAxis->Rename((name + type[idx]).c_str());

    shmoo->SetAxis(idx, newAxis);
  }

  return shmoo;
}

//------------------------------------------------------------------------------
unsigned UNO_Shmoo::GetAxisId(int index) const
{
  return (index >= 0 && index < GetNumAxes() ? _axisIds[index] : 0);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetAxisAndId(int index, EVO_AxisPtr &axis, unsigned id)
{
  _axes[index]    = axis;
  _axisIds[index] = id;
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UNO_Shmoo::SetAncChange__vtl(BaseStatusObj    *obj,
                                  const EVO_Status &status,
                                  EVO_StatusData   *data)
{
  // If a sub object was renamed, send a change event
  if (status.IsChangeBitSet(EVO_Status::RenameSubObj))
  {
    LTXC::UBI::Events::SendChangedEvent(this);
    return;
  }

  // if deleted or overlaid
  // (check data for ChangedSubObj because for some reason
  //  EVO_ParameterVariance calls for it when a param is added)
  if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      (status.IsChangeBitSet(EVO_Status::ChangedSubObj) && data)) {
    // When doing a destruct (not overlay), obj is the object being deleted.
    // However, for overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol* oldobj = (const BaseSymbol*)obj;
    const BaseSymbol* newobj = 0;
    if (data && data->GetType() == EVO_StatusData::SubObjChange) {
      EVO_SubObjChangeData* sData = (EVO_SubObjChangeData*)data;
      oldobj = sData->GetOldSymbol();
      newobj = sData->GetNewSymbol();
    }

    if (!oldobj)
      return;

    if (oldobj == GetTestGroup()) {
      if (newobj) _testGrp = *(EVO_SharedFlowNode *)newobj;
      else        _testGrp.SetNull();
      LTXC::UBI::Events::SendChangedEvent(this);
      return;
    }

    bool axesChanged = false;
    int numAxes = GetNumAxes();
    for (int idx = numAxes - 1; idx >= 0; --idx)
      if (oldobj == GetAxis(idx)) {
        axesChanged = true;
        if (newobj) {
          _axes[idx] = *(EVO_Axis *)newobj;
        }
        else {
          _axes.Squeeze(idx);
          _axisIds.Squeeze(idx);
        }
      }

    if (axesChanged)
      LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);
  }
}


////////////////////////////////////////////////////////////////////////////////
// Start of Legacy PlotTools support
//  To be deleted once the new CharacterizationTool is avaible
////////////////////////////////////////////////////////////////////////////////

#include <X11/Xlib.h>

extern Window WindowID;

bool UNO_Shmoo::Readable() const
{
  return _readable;
}

bool UNO_Shmoo::Halted() const
{
  return GetHalt();
}

void UNO_Shmoo::SetLastTestRtls(int, bool on)
{
  SetTestGroupEnable(!on);
}

void UNO_Shmoo::SetPatCntOnFail(int, bool on)
{
  _testFailCount = on;
}

void UNO_Shmoo::SetSinglePointExec(bool on)
{
  _singlePointExec = on;
}

void UNO_Shmoo::SinglePointExec(const EVO_Coord &point)
{
  _singlePoint     = point;
  _singlePointExec = true;
}

bool UNO_Shmoo::SinglePointExec() const
{
  return _singlePointExec;
}

void UNO_Shmoo::SetTestGroup(BaseSymbol *testgrp, int)
{
  if (!testgrp) { // clear
    SetTestGroup(0);
    return;
  }

  if (testgrp->GetType() != EV_FLOWNODE)
    return;

  EVO_SharedFlowNode *shared = static_cast<EVO_FlowNode *>(testgrp)->GetSharedFlowNode();
  if (shared && shared->IsTestGroupType() && shared->GetExecuteObj()) {
    SetTestGroup(shared);
    SetTestGroupEnable(true);
  }
}

EVO_FlowNode *UNO_Shmoo::GetTestGroup(int) const
{
  EVO_SharedFlowNode *testGrp = GetTestGroup();
  return (testGrp ? testGrp->GetFirstFlowNode() : 0);
}

EVP_PlotStatus UNO_Shmoo::GetStatus() const
{
  // tool only checks for TestMethodExec which is never set in plot
  return EVP_PlotStatus();
}

EVP_TestSpaceStatus UNO_Shmoo::GetTestSpaceStatus(int) const
{
  EVP_TestSpaceStatus status;
  if (_testGrpEnable) status.ResetBit(EVP_TestSpaceStatus::UseLastTestRtls);
  else                status.SetBit  (EVP_TestSpaceStatus::UseLastTestRtls);
  if (_testFailCount) status.SetBit  (EVP_TestSpaceStatus::UsePatCntOnFail);
  else                status.ResetBit(EVP_TestSpaceStatus::UsePatCntOnFail);
  return status;
}

void UNO_Shmoo::Register()
{
  // this part is BaseSymbol::Register()
  signed int window = WindowID;
  WN.Register(window);
  EV_CURTP->GlobalRegister(int(window));

  int numAxes = GetNumAxes();
  for (int idx = 0; idx < numAxes; ++idx) {
    EVO_Axis *axis = GetAxis(idx);
    if (axis && !axis->AmIRegistered())
      axis->Register();
  }
}

void UNO_Shmoo::UnRegister()
{
  // this part is BaseSymbol::UnRegister()
  signed int window = WindowID;
  WN.UnRegister(window);
  EV_CURTP->GlobalUnregister(int(window));

  int numAxes = GetNumAxes();
  for (int idx = 0; idx < numAxes; ++idx) {
    EVO_Axis *axis = GetAxis(idx);
    if (axis && axis->AmIRegistered())
      axis->UnRegister();
  }
}

double UNO_Shmoo::GetValue(const EVO_Coord &coord)
{
  return _dataSpace.GetValue(coord);
}

bool UNO_Shmoo::GetCheckParam(const EVO_Coord &coord)
{
  return (_dataSpace.GetParameterCheck(coord) != 0);
}

EVO_DataSpace &UNO_Shmoo::GetDataSpace()
{
  return _dataSpace;
}
