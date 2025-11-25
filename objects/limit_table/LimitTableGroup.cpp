////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_LimitTable.h"


//------------------------------------------------------------------------------
LimitTableGroup::LimitTableGroup(const UTL_LimitTable &parent, const char *name)
        : BaseSharedObject(),
          _parent(parent),
          _limitIndices(BASE_SHARED_SHMINFO, -1), // default value -1
          _open(true)
{
  if (name)
    _name.strcpy(name, BASE_SHARED_SHMINFO);
}

//------------------------------------------------------------------------------
LimitTableGroup::LimitTableGroup(const LimitTableGroup &group, const UTL_LimitTable &parent)
        : BaseSharedObject(),
          _parent(parent),
          _name(group._name, BASE_SHARED_SHMINFO),
          _limitIndices(group._limitIndices, BASE_SHARED_SHMINFO),
          _open(group._open)
{
}

//------------------------------------------------------------------------------
LimitTableGroup::~LimitTableGroup()
{
  _name.free();
}

//------------------------------------------------------------------------------
int LimitTableGroup::GetLimitId(int index) const
{
  return (index >= 0 && index < GetNumLimits() ? _limitIndices[index] : -1);
}

//------------------------------------------------------------------------------
UTL_LimitStruct *LimitTableGroup::GetLimit(int index) const
{
  return _parent->GetLimitById(GetLimitId(index));
}

//------------------------------------------------------------------------------
bool LimitTableGroup::SetName(const char *name, int grp, int row)
{
  if (name && name[0] != 0) {
    _name.strcpy(name, BASE_SHARED_SHMINFO);
    _parent->NotifyChange(grp, row);
    return true;
  }
  return false;
}

//------------------------------------------------------------------------------
void LimitTableGroup::AddLimit(int limitId)
{
  _limitIndices[GetNumLimits()] = limitId;
}

//------------------------------------------------------------------------------
void LimitTableGroup::InsertLimit(int limitId, int index)
{
  int numLimits = GetNumLimits();
  if (index < 0 || index > numLimits)
    return;

  if (index < numLimits)
    _limitIndices.Skootch(index);

  _limitIndices[index] = limitId;
}

//------------------------------------------------------------------------------
void LimitTableGroup::DeleteLimit(int index)
{
  if (index < 0 || index >= GetNumLimits())
    return;

  _limitIndices.Squeeze(index);
}

//------------------------------------------------------------------------------
void LimitTableGroup::DeleteLimit(int index, int cnt)
{
  if (index < 0 || index >= GetNumLimits())
    return;

  if (cnt < 0) // delete all from index
    cnt = GetNumLimits() - index;

  for (int idx = index + cnt - 1; idx >= index; --idx)
    _limitIndices.Squeeze(idx);
}

//------------------------------------------------------------------------------
bool LimitTableGroup::SetOpen(bool open)
{
  if (open != _open) {
    _open = open;
    return true;
  }
  return false;
}
