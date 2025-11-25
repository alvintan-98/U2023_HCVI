//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EV_GlobalExprTable.cxx
// Created: Sep 18, 2006
// Description:
//

#include <TestProg.hxx>

///////////////////////////////////////////////////////////////////////////////
//
//         class EVGT_DataBlock
//
///////////////////////////////////////////////////////////////////////////////

BaseSymbolPtr& EVGT_DataBlock::GetParent(int which)
{
  static BaseSymbolPtr NullPtr;
  
  int len = NumParents();
  if (which >= 0  &&  which < len)
    return parents[which];

  return NullPtr;
}


void EVGT_DataBlock::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "%sParents:", BaseSharedObject::Indent(indent));
  int len = NumParents();
  for (int i = 0; i < len; i++)
    fprintf(fout, " %s", parents[i]->GetFullName());
  fprintf(fout, ", Duplicates: %sallowed\n",
          duplicatesAllowed ? "" : "not ");
}



///////////////////////////////////////////////////////////////////////////////
//
//         class EV_GlobalExprTable
//
///////////////////////////////////////////////////////////////////////////////

EV_GlobalExprTable& EV_GlobalExprTable::GetInstance()
{
  return EV_CURTP->GetGlobalExprTable();
}


void EV_GlobalExprTable::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "Debug Dump of the Global Expression Table:\n");
  table.DebugDump(fout, indent + 1);
}



Expr* EV_GlobalExprTable::Lookup(const char *name)
{
  sm_chrptr namePtr(name, BASE_SHMINFO);
  Expr *expr = Lookup(namePtr);
  namePtr.free();
  
  return expr;
}

Expr* EV_GlobalExprTable::Lookup(const sm_chrptr &name)
{
  return GetInstance().LookupInternal(name);
}


Expr* EV_GlobalExprTable::LookupInternal(const sm_chrptr &name)
{
  Expr *expr = NULL;

  EVGT_DataBlock *tableEntry = table.Lookup(name);
  if (tableEntry != NULL) {
    BaseSymbolPtr &parent = tableEntry->GetParent(0);
    expr = parent->LookupGlobalExpr(name.dref());
  }

  return expr;
}
