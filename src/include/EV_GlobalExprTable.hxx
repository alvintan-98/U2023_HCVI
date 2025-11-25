//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EV_GlobalExprTable.hxx
// Created: Sep 18, 2006
// Description:
//   The initial user of the EV_GlobalExpressionTable is the EVO_DecisionTable. The
//   EVO_DecisionTable wants to name the expression in its rows with just the row
//   name instead of having to scope it with the DecisionTable name. These row names
//   can appear in multiple DecisionTables, hence the need for the
//   EVO_GlobalExpressionTable to manage duplicates. However, it is only responsible
//   for managing the duplicate names and the references to their parents. The actual
//   association of the name with an expression is the responsibility of the parent
//   to manage. So, for instance, in the case of the EVO_DecisionTable, it will use
//   the Active DecisionTable to resolve duplicates to the appropriate expression.
//

#ifndef EV_GLOBALEXPRTABLE_HXX
#define EV_GLOBALEXPRTABLE_HXX

#include <EV_HashTable.hxx>
#include <sm_chrptr.hxx>
#include <symtab.hxx>
#include <array_typedefs.hxx>

class EVGT_DataBlock : public BaseSharedObject {
public:
  EVGT_DataBlock(const BaseSymbol &firstParent, bool dupAllowed):
    parents(BASE_SHMINFO, 5, 5), duplicatesAllowed(dupAllowed)
  { parents[0] = firstParent; }

  ~EVGT_DataBlock() {}

  // I might want to track the number of parents so that I don't have to call
  // LargestDefined all the time...
  int NumParents() const { return parents.LargestDefined() + 1; }
  BaseSymbolPtr& GetParent(int which);
  

  bool DuplicatesAllowed() const { return duplicatesAllowed; }

  void DebugDump(FILE *fout, int indent) const;
  
private:
  BaseSymbolArray parents;
  bool duplicatesAllowed;
};

  

// This table is a singleton that lives in the TestProg. For convenience I have left
// the constructor and destructor public, but all the accessors are static.
// Also since its sole instance is a member variable of TestProg, it does not need
// to be a BaseSharedObject. If there is a need to dynamically
// allocate it in shared memory in the future, then it can derived from
// BaseSharedObject at that time.
class EV_GlobalExprTable {
  
public:
  EV_GlobalExprTable() {}
  ~EV_GlobalExprTable() { /* does this need to do anything?? */ }

  void DebugDump(FILE *fout, int indent = 0) const;
  
  // Right now we always expect a parent and it will be in control of looking
  // up the actual expresssion when it is needed. If there is more than one parent,
  // then it should not be important which one is called to do the lookup.
  // Later for cases where duplicates are not allowed, we may want to add the option
  // of passing in the expression and store it directly instead of the parent. Also,
  // in that case the parent will likely not be needed at all.
  // Note also that allowing duplicates is assumed to be for the same parent type
  // only. So if an existing entry is found for a different parent type, Insert will
  // always fail.
  static Expr* Lookup(const char *name);
  static Expr* Lookup(const sm_chrptr &name);
private:
  EV_HashTable<sm_chrptr, EVGT_DataBlock> table;

  static EV_GlobalExprTable& GetInstance();
  Expr* LookupInternal(const sm_chrptr &name);
};




#endif

