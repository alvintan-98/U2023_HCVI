////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "TestProg.hxx"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UTL_ShmooAlgorithm.h"
#include "UNO_Margin.h"
#include "EventsAPI.h"
#include <stdexcept>

//------------------------------------------------------------------------------
UNO_Margin::UNO_Margin()
        : BaseSymbol(EV_MARGIN),
          _rows(BASE_SYMBOL_SHMINFO),
          _rowId(0),
          _enableCount(0),
          _shmooNameCount(0)
{
}
    
//------------------------------------------------------------------------------
UNO_Margin::UNO_Margin(const char* name)
        : BaseSymbol(EV_MARGIN, name),
          _rows(BASE_SYMBOL_SHMINFO),
          _rowId(0),
          _enableCount(0),
          _shmooNameCount(0)
{
}

//------------------------------------------------------------------------------
UNO_Margin::UNO_Margin(const UNO_Margin &margin)
        : BaseSymbol(margin),
          _rows(BASE_SYMBOL_SHMINFO, 1, margin.GetNumRows()),
          _rowId(margin._rowId),
          _enableCount(margin._enableCount),
          _shmooNameCount(0)
{
  int numRows = margin.GetNumRows();
  for (int idx = 0; idx < numRows; ++idx)
    _rows[idx] =  new(BASE_SYMBOL_SHMINFO) MarginRow(*margin.GetMarginRow(idx), this);
}

//------------------------------------------------------------------------------
UNO_Margin::~UNO_Margin()
{
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx)
    delete _rows[idx].dref();
  _rows.Zap();
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
UNO_Shmoo *UNO_Margin::GetShmoo(int rowIndex) const
{
  const MarginRow *row = GetMarginRow(rowIndex);
  return (row ? row->GetShmoo() : 0);
}

//------------------------------------------------------------------------------
void UNO_Margin::SetShmoo(int rowIndex, UNO_Shmoo *shmoo)
{
  if (!ValidRow(rowIndex, true))
    return;

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  if (!shmoo) {
    DeleteRow(rowIndex);
    return;
  }

  MarginRow *row = GetMarginRow(rowIndex);
  if (row)
    row->SetShmoo(shmoo);
  else
    InsertShmoo(rowIndex, shmoo);
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
void UNO_Margin::InsertShmoo(int rowIndex, UNO_Shmoo *shmoo, bool before)
{
  bool after = (!before && rowIndex < GetNumRows());
  if (!shmoo || !ValidRow(rowIndex, !after))
    return;

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  if (after) // to change insert after to insert before
    ++rowIndex;

  // make a space to insert
  if (rowIndex < GetNumRows())
    _rows.Skootch(rowIndex);

  // build the enable expr name
  char buf[128];
  snprintf(buf, 128, "Enable%d", ++_enableCount);

  // add a new row
  _rows[rowIndex] = new(BASE_SYMBOL_SHMINFO) MarginRow(shmoo, this, buf, ++_rowId);
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
void UNO_Margin::MoveShmoo(int fromIdx, int toIdx, bool before)
{
  int numRows = GetNumRows();
  if (fromIdx < 0 || toIdx < 0 || fromIdx >= numRows || toIdx >= numRows)
    throw std::runtime_error("Invalid index to move");

  // nothing to do
  if (fromIdx == toIdx || (before && toIdx == fromIdx + 1) || (!before && toIdx == fromIdx - 1))
    return;

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  auto from = _rows[fromIdx];
  int  target;

  if (fromIdx < toIdx) { // move up to make a space for target
    target = (before ? toIdx - 1 : toIdx);
    for (int idx = fromIdx + 1; idx <= target; ++idx)
      _rows[idx - 1] =  _rows[idx];
  }
  else {                 // move down to make a space for target
    target = (before ? toIdx : toIdx + 1);
    for (int idx = fromIdx - 1; idx >= target; --idx)
      _rows[idx + 1] =  _rows[idx];
  }

  _rows[target] = from;
}

//------------------------------------------------------------------------------
void UNO_Margin::DeleteRow(int rowIndex)
{
  if (ValidRow(rowIndex)) {
    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    delete GetMarginRow(rowIndex);
    _rows.Squeeze(rowIndex);
    NotifyChange();
    EV_CURTP->UpdateDerivedPrivacy();
  }
}

//------------------------------------------------------------------------------
EVO_Axis *UNO_Margin::GetAxis(int rowIndex) const
{
  const UNO_Shmoo *shmoo = GetShmoo(rowIndex);
  return (shmoo ? shmoo->GetAxis(0) : 0);
}

//------------------------------------------------------------------------------
void UNO_Margin::SetAxis(int rowIndex, EVO_Axis *axis)
{
  // expect to be called by object access only

  if (axis)
    SetAxis(rowIndex, axis, false, true);
  else
    DeleteRow(rowIndex);
}

//------------------------------------------------------------------------------
void UNO_Margin::SetAxis(int rowIndex, EVO_Axis *axis, bool insert, bool byObjAccess)
{
  if (!axis || !ValidRow(rowIndex, true))
    return;

  UNO_Shmoo *shmoo = 0;
  if (insert || rowIndex == GetNumRows()) { // create new shmoo
    // need margin name to create a shmoo
    const char *name = GetName();
    if (!name) {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Please name the Margin "
                      "before setting an Axis", PLOT, __FILE__, __LINE__);
      return;
    }

    // build a shmoo name
    char shmooName[512];
    while (1) {
      snprintf(shmooName, 512, "%s_Shmoo%d", name, ++_shmooNameCount);
      if (!TR_FindSymbol(shmooName)) // found undefined name
        break;
    }

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    // create a new shmoo & set the 1st axis
    shmoo = new(BASE_SYMBOL_SHMINFO) UNO_Shmoo(shmooName);
    shmoo->SetAxis(0, axis);

    if (byObjAccess)
      shmoo->SetCreatedByObjectAccessor();

    // insert or set the shmoo to the row
    if (insert)
      InsertShmoo(rowIndex, shmoo);
    else 
      SetShmoo(rowIndex, shmoo);
  }
  else { // replace shmoo axis
    shmoo = GetShmoo(rowIndex);
    if (shmoo)
      shmoo->SetAxis(0, axis);
  }
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
Expr *UNO_Margin::GetEnable(int rowIndex) const
{
  MarginRow *row = GetMarginRow(rowIndex);
  return (row ? row->GetEnable() : 0);
}

//------------------------------------------------------------------------------
void UNO_Margin::SetEnable(int rowIndex, const char *str)
{
  MarginRow *row = GetMarginRow(rowIndex);
  if (row)
    row->SetEnable(str);
}

//------------------------------------------------------------------------------
bool UNO_Margin::GetRowEnable(int rowIndex) const
{
  MarginRow *row = GetMarginRow(rowIndex);
  return (row ? row->Enabled() : false);
}

//------------------------------------------------------------------------------
void UNO_Margin::SetRowEnable(int rowIndex, bool enable)
{
  MarginRow *row = GetMarginRow(rowIndex);
  if (row)
    row->SetEnable(enable);
}

//------------------------------------------------------------------------------
bool UNO_Margin::GetHalt() const
{
  // return true if any shmoo is set to halt
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo && shmoo->GetHalt())
      return true;
  }

  return false;
}

//------------------------------------------------------------------------------
void UNO_Margin::SetHalt(bool halt)
{
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo)
      shmoo->SetHalt(halt);
  }
}

//------------------------------------------------------------------------------
unsigned UNO_Margin::GetRowId(int rowIndex) const
{
  MarginRow *row = GetMarginRow(rowIndex);
  return (row ? row->GetId() : 0);
}

//------------------------------------------------------------------------------
MarginRow *UNO_Margin::AddRow(BaseSymbol *obj)
{
  if (!obj)
    return 0;

  // Notify UIPC clients of children change
  LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

  int index = GetNumRows();
  if (obj->GetType() == EV_SHMOO)
    InsertShmoo(index, static_cast<UNO_Shmoo *>(obj));
  else
    SetAxis(index, static_cast<EVO_Axis *>(obj), true);

  return GetMarginRow(index);
}

//------------------------------------------------------------------------------
bool UNO_Margin::ValidRow(int rowIndex, bool set) const
{
  int num = GetNumRows() + (set ? 1 : 0); // allow to add one more if set
  return (rowIndex >= 0 && rowIndex < num);
}

//------------------------------------------------------------------------------
MarginRow *UNO_Margin::GetMarginRow(int rowIndex) const
{
  return (ValidRow(rowIndex) ? _rows[rowIndex].dref() : 0);
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UNO_Margin::SetAncChange__vtl(BaseStatusObj    *obj,
                                    const EVO_Status &status,
                                    EVO_StatusData   *data)
{
  // if deleted or overlaid
  if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
    // When doing a destruct (not overlay), obj is the object being deleted.
    // However, for overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol *oldobj = (const BaseSymbol *)obj;
    const BaseSymbol *newobj = 0;
    if (data && data->GetType() == EVO_StatusData::SubObjChange) {
      EVO_SubObjChangeData* sData = (EVO_SubObjChangeData*)data;
      oldobj = sData->GetOldSymbol();
      newobj = sData->GetNewSymbol();
    }

    if (!oldobj)
      return;

    bool found   = false;
    int  numRows = GetNumRows();
    for (int idx = numRows - 1; idx >= 0; --idx) {
      MarginRow *row = _rows[idx].dref();
      if (row && row->UpdateObject(oldobj, newobj)) {
        if (!newobj)
          DeleteRow(idx);
        found = true;
      }
    }

    if (found)
    {
      // Notify UIPC clients of children change
      LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);
      
      NotifyChange();
    }
  }
}
    
//------------------------------------------------------------------------------
void UNO_Margin::DebugDump__vtl(FILE*        file,
                                 unsigned int indent,
                                 const char*) const
{
  BaseSymbol::DebugDump__vtl(file, indent + 1);

  fprintf(file, "%sDebugDump of %s, %s:\n",
          EV_NS(Indent(indent + 1)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

  int num = GetNumRows();
  fprintf(file, "%sNumRows = %d\n", EV_NS(Indent(indent + 1)), num);
  for (int idx = 0; idx < num; ++idx) {
    const UNO_Shmoo *shmoo  = GetShmoo(idx);
    const Expr      *enable = GetEnable(idx);
    fprintf(file, "%sRow[%d]: %s  Enable = %s Id = %d\n", EV_NS(Indent(indent + 1)), idx,
            (shmoo ? EV_NS(shmoo->Id()) : EV_NS(0)),
            (enable ? EV_NS(enable->Id()) : EV_NS(0)), GetRowId(idx));
  }

  fprintf(file, "%sRowId = %d\n", EV_NS(Indent(indent + 1)), _rowId);
    
  fprintf(file, "%sEnd of DebugDump of %s, %s\n",
          EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}


////////////////////////////////////////////////////////////////////////////////
// MarginRow Class
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
MarginRow::MarginRow(UNO_Shmoo *shmoo, const UNO_Margin *parent, const char *exprName, unsigned id)
        : _parent(parent),
          _enable(*parent, GetSharedString(exprName)),
          _id(id)
{
  SetShmoo(shmoo);

  _enable.FixType(EXPR_BOOLEAN);
  SetEnable("TRUE");
}

//------------------------------------------------------------------------------
MarginRow::MarginRow(const MarginRow &row, const UNO_Margin *parent)
        : _parent(parent),
          _enable(row._enable, *parent),
          _id(row._id)
{
  SetShmoo(row.GetShmoo());
}

//------------------------------------------------------------------------------
MarginRow::~MarginRow()
{
  SetShmoo(0);
}

//------------------------------------------------------------------------------
bool MarginRow::Enabled() const
{
  return (_enable.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)
          ? true : static_cast<bool>(_enable.GetValue()));
}

//------------------------------------------------------------------------------
void MarginRow::SetShmoo(UNO_Shmoo *shmoo)
{
  UNO_Margin *parent = GetParent();
  UNO_Shmoo  *cur    = GetShmoo();
  if (cur)
    cur->DelAncestor(parent);

  if (shmoo) {
    shmoo->AddAncestor(parent);
    _shmoo = shmoo;
  }
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
void MarginRow::SetEnable(const char *str)
{
  if (str && *str)
    _enable.Change(str);
  else {
    _enable.Change("");
    _enable.SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
  }
}

//------------------------------------------------------------------------------
void MarginRow::SetEnable(bool enable)
{
  _enable.Change(enable ? "TRUE" : "FALSE");
}

//------------------------------------------------------------------------------
bool MarginRow::UpdateObject(const BaseSymbol *oldobj, const BaseSymbol *newobj)
{
  if (oldobj == GetShmoo()) {
    if (newobj)
      _shmoo = *(UNO_Shmoo *)newobj;
    else
      _shmoo.SetNull();
    EV_CURTP->UpdateDerivedPrivacy();
    return true;
  }

  return false;
}

//------------------------------------------------------------------------------
const SharedString *MarginRow::GetSharedString(const char *name) const
{
  return EV_CURTP->GetSharedStringTable().Submit(_parent->GetType(), name);
}
    

////////////////////////////////////////////////////////////////////////////////
// Start of Legacy MarginTool support
//  To be deleted once the new CharacterizationTool is available
////////////////////////////////////////////////////////////////////////////////

void UNO_Margin::SetRow(int row, BaseSymbol *obj)
{
  SetAxis(row, static_cast<EVO_Axis *>(obj));
  NotifyChange();
  EV_CURTP->UpdateDerivedPrivacy();
}

void UNO_Margin::InsertRow(int row, BaseSymbol *obj)
{
  SetAxis(row, static_cast<EVO_Axis *>(obj), true);
  NotifyChange();
}

BaseSymbol *UNO_Margin::GetTestGroup() const
{
  // returns EVO_FlowNode
  const UNO_Shmoo          *shmoo = GetShmoo(0);
  const EVO_SharedFlowNode *node  = (shmoo ? shmoo->GetTestGroup() : 0);
  return (node ? node->GetFirstFlowNode() : 0);
}

void UNO_Margin::SetTestGroup(BaseSymbol *obj)
{
  // expects obj of EVO_FlowNode
  EVO_SharedFlowNode *testGrp = 0;
  if (obj && obj->GetType() == EV_FLOWNODE)
    testGrp = static_cast<EVO_FlowNode *>(obj)->GetSharedFlowNode();

  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo)
      shmoo->SetTestGroup(testGrp);
  }

  NotifyChange();
}

EVm_MarginMode UNO_Margin::GetMarginMode() const
{
  const UNO_Shmoo *shmoo     = GetShmoo(0);
  const char      *algorithm = (shmoo ? shmoo->GetAlgorithm() : 0);
  if (!algorithm || strcmp(algorithm, ShmooAlgorithmName::Scan) == 0)
    return EVm_Scan;
  return EVm_Normal;
}

void UNO_Margin::SetMarginMode(EVm_MarginMode mode)
{
  const char *algorithm = (mode == EVm_Scan ? ShmooAlgorithmName::Scan : 0);

  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (!shmoo)
      continue;

    if (algorithm)
      shmoo->SetAlgorithm(algorithm);
    else if (shmoo->IsScanAlgorithm()) // set to legacy default binary if scan
      shmoo->SetAlgorithm(ShmooAlgorithmName::SerialBinary);
  }

  NotifyChange();
}

evS_search_types UNO_Margin::GetSearchType() const
{
  const UNO_Shmoo *shmoo     = GetShmoo(0);
  const char      *algorithm = (shmoo ? shmoo->GetAlgorithm() : 0);

  if (algorithm) {
    if (strcmp(algorithm, ShmooAlgorithmName::Linear) == 0 ||
        strcmp(algorithm, ShmooAlgorithmName::SerialLinear) == 0)
      return EVS_LINEAR_SEARCH;
    else if (strcmp(algorithm, ShmooAlgorithmName::BinLin) == 0 ||
             strcmp(algorithm, ShmooAlgorithmName::SerialBinLin) == 0)
      return EVS_BIN_LIN_SEARCH;
    else if (strcmp(algorithm, ShmooAlgorithmName::LinLin) == 0 ||
             strcmp(algorithm, ShmooAlgorithmName::SerialLinLin) == 0)
      return EVS_LIN_LIN_SEARCH;
  }

  return EVS_BINARY_SEARCH; // legacy default
}

void UNO_Margin::SetSearchType(evS_search_types type)
{
  const char *algorithm = 0;
  switch (type) {
    case EVS_BINARY_SEARCH:  algorithm = ShmooAlgorithmName::SerialBinary; break;
    case EVS_LINEAR_SEARCH:  algorithm = ShmooAlgorithmName::SerialLinear; break;
    case EVS_BIN_LIN_SEARCH: algorithm = ShmooAlgorithmName::SerialBinLin; break;
    case EVS_LIN_LIN_SEARCH: algorithm = ShmooAlgorithmName::SerialLinLin; break;
    default: break;
  }
  if (!algorithm)
    return;

  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo)
      shmoo->SetAlgorithm(algorithm);
  }

  NotifyChange();
}

EVm_MarginTest UNO_Margin::GetMarginTest() const
{
  const UNO_Shmoo *shmoo       = GetShmoo(0);
  bool             testEnabled = (shmoo ? shmoo->GetTestGroupEnable() : false);
  return (testEnabled ? EVm_UseTest : EVm_UseEtic);
}

void UNO_Margin::SetMarginTest(EVm_MarginTest test)
{
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo)
      shmoo->SetTestGroupEnable(test == EVm_UseTest);
  }

  NotifyChange();
}

EVm_MarginStatus UNO_Margin::GetStatus() const
{
  int status  = 0;
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx)
    status |= GetStatus(idx);

  return static_cast<EVm_MarginStatus>(status);
}

EVm_MarginStatus UNO_Margin::GetStatus(int rowIndex) const
{
  const MarginRow *row = GetMarginRow(rowIndex);
  if (!row)
    return EVm_NoStatus;

  int status = EVm_NoStatus;
  if (row->Enabled())
    status = EVm_Enabled;

  UNO_Shmoo *shmoo = row->GetShmoo();
  if (shmoo) {
    if (shmoo->GetHalt())
      status |= EVm_HaltMargin;
    if (shmoo->GetByPin())
      status |= EVm_IndividualPins;
  }

  return static_cast<EVm_MarginStatus>(status);
}

void UNO_Margin::SetStatus(unsigned32 status)
{
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx)
    SetStatus(idx, status);
}

void UNO_Margin::SetStatus(int rowIndex, unsigned32 status)
{
  UpdateStatus(rowIndex, status, true);
}

void UNO_Margin::ResetStatus(unsigned32 status)
{
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx)
    ResetStatus(idx, status);
}

void UNO_Margin::ResetStatus(int rowIndex, unsigned32 status)
{
  UpdateStatus(rowIndex, status, false);
}

void UNO_Margin::UpdateStatus(int rowIndex, unsigned32 status, bool set)
{
  MarginRow *row = GetMarginRow(rowIndex);
  if (!row)
    return;

  if (status & EVm_Enabled)
    row->SetEnable(set);

  UNO_Shmoo *shmoo = row->GetShmoo();
  if (shmoo) {
    if (status & EVm_HaltMargin)
      shmoo->SetHalt(set);
    if (status & EVm_IndividualPins)
      shmoo->SetByPin(set);
  }

  NotifyChange();
}

void UNO_Margin::NotifyChange()
{
  Notify(EV_QUEUED_EVENTS);
}
