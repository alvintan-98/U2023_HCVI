//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_ExprContextID.h
// Created: Jan 29, 2013
// Description:
//


#include <BaseSharedObject.hxx>
#include <array_typedefs.hxx>
#include <map>

class Expr;

//
// Added for SPR145360: For a given set of expressions, creates a unique ID 
// based on the currently active Masks and Categories that the expression is
// dependent on. By tracking this ID the last time the expressions in question were
// evaluated, the consumer can ask for the current ID to know if whatever these
// expressions were used for is now out of date.
// 
class UTL_ExprContextID : public BaseSharedObject
{
public:
  UTL_ExprContextID();
  ~UTL_ExprContextID();

  void AddExpr(Expr*);
  void RemoveExpr(Expr*);

  int GetNumSpecs() const { return dependentSpecs.LargestDefined() + 1; }
  const char* GetSpecName(int which) const;

  // This is an optional ID that the consumer of this class can provide, such as a
  // calibration ID, that will be used to contribute to the context ID
  void SetOptionalID(int);

  // NOTE: This function only expects to be called from utlrt.
  int GetContextID();

  void ExprHasChanged();

private:

  ExprShallowArray exprSet;
  EVO_SpecArray dependentSpecs;
  int otherID;
  bool isDirty;

  void AddSpecs(const Expr *expr);
};
