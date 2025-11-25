////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "contextStack.hxx"
#include "UNO_Margin.h"
#include <TestProg.hxx>

//------------------------------------------------------------------------------
boolean UNO_Margin::Execute__vtl()
{
  StackContext stkCtx(this);
  UNO_Shmoo::ExecutingContext execCtx;

  // check if shmoo is already running to prevent nested shmoo execution
  if (EV_CURTP->GetLargestPlotOrMarginObjectId() >= 0)
    return false;

  SetHalt(false); // clear halt

  bool ret     = true;
  int  numRows = GetNumRows();
  for (int idx = 0; !IsReset() && idx < numRows; ++idx) {
    const MarginRow *row = GetMarginRow(idx);
    if (!row || !row->Enabled()) // row not enabled
      continue;

    UNO_Shmoo *shmoo = row->GetShmoo();
    if (shmoo && !shmoo->GetHalt()) {
      // execute shmoo
      ret = shmoo->Execute() && ret;
    }
  }

  return ret;
}

//------------------------------------------------------------------------------
void UNO_Margin::SetByCharTool(bool set)
{
  // for each row call same API in shmoo
  int numRows = GetNumRows();
  for (int idx = 0; idx < numRows; ++idx) {
    UNO_Shmoo *shmoo = GetShmoo(idx);
    if (shmoo)
      shmoo->SetByCharTool(set);
  }
}

//------------------------------------------------------------------------------
bool UNO_Margin::IsReset() const
{
  return (tr_sp->reset_flag != EVs_RUN_MODE || UNO_Shmoo::AbortedExecution());
}
