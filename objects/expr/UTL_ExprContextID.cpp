//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_ExprContextID.cpp
// Created: Feb 04, 2013
// Description:
//

#include <UTL_ExprContextID.h>
#include "4gl/base/expr/rpn_list.hxx"
#include <EVO_Spec.hxx>
#include <EVO_Mask.hxx>
#include <boost/container/flat_map.hpp>

namespace
{
  // I can use virtual memory for this because I only expect GetContextID to be called in utlrt
  typedef boost::container::flat_map<unsigned int, int> CIDMapType;
  CIDMapType & getContextIdMap()
  {
    static CIDMapType * instance = new CIDMapType;
    return *instance;
  }

  int nextContextID = 0;
}
//------------------------------------------------------------------------------
//
//  class UTL_ExprContextID
//
//    Added for SPR145360: For a given set of expressions, creates a unique ID 
// based on the currently active Masks and Categories that the expression is
// dependent on. By tracking this ID the last time the expressions in question were
// evaluated, the consumer can ask for the current ID to know if whatever these
// expressions were used for is now out of date.
// 


UTL_ExprContextID::UTL_ExprContextID()
  : exprSet(BASE_SHARED_SHMINFO),
    dependentSpecs(BASE_SHARED_SHMINFO),
    otherID(-1),
    isDirty(false)
{
}


UTL_ExprContextID::~UTL_ExprContextID()
{
  // unregister myself with all the expressions
  int len = exprSet.LargestDefined() + 1;
  for (int i = 0; i < len; i++) {
    Expr *expr = exprSet[i].dref();
    if (expr != NULL)
      expr->RemoveExprContext(this);
  }
}


void UTL_ExprContextID::AddSpecs(const Expr *expr)
{
  // Walk the expression's RPN list looking for parameters -- parameter's can only be
  // referenced by name so those are the only tokens we are interested in. The name
  // RPN nodes contain an expression that represents the value. Get that expression's
  // parent and if it a parameter, then get the parent spec of the parameter.

  // if the expr needs parse, then get its value so it will parse and have
  // its correct rpn list 
  if (expr->NeedsParse())
    expr->GetValue();
    
  RpnNode *rpn_ptr = expr->rpnList.GetListPtr();

  // if rpn_ptr is still null then something is wrong with the expression
  if (rpn_ptr == NULL)
    return;

  for (; rpn_ptr->GetTokenType() != END_OF_RPN; rpn_ptr++) {
    if (rpn_ptr->GetTokenType() == NAME  ||  rpn_ptr->GetTokenType() == NAME_NO_DOT) {

      Expr *expr_ptr = rpn_ptr->GetExprPtr();
      BaseSymbol *parent = expr_ptr->GetBaseSymbol();

      // if the parent is a parameter, put its spec in my list
      if (parent != NULL  &&  parent->GetType() == EV_PARAM) {

        EVO_Parameter *param = (EVO_Parameter*)parent;
        EVO_Spec *parentSpec = param->GetParentSpec();

        int len = dependentSpecs.LargestDefined() + 1;
        bool found = false;
        for (int i = 0; i < len && !found; i++) {
          EVO_Spec *spec = dependentSpecs[i].dref();
          if (spec != NULL  &&  spec == parentSpec)
            found = true;
        }
        if (!found)
          dependentSpecs[len] = parentSpec;

      }

      // now walk the ancestor list for this expr, and add all of its specs and
      // and register myself as an interested context
      int numAnc = expr_ptr->NumberDirectAncestors();
      for (int i = 0; i < numAnc; i++) {
        Expr *ancExpr = expr_ptr->GetDirectAncestor(i);
        if (ancExpr != NULL) {
          AddExpr(ancExpr);
        }
      }

      // Also need to register myself with all named expressions in the rpn list.
      // It is not good enough to just put in the ancestors because if I have an 
      // expr like this:  "A + B" this context needs to be notified when either 
      // A or B are changed.
      AddExpr(expr_ptr);

      // IMPORTANT NOTE: There is a known hole in the parameter dependencies. 
      // If expression A uses parameter B and parameter B uses parameter C in one of
      // its columns, A knows nothing about that through its ancestors. That is
      // because the expression which represents B is always its select expression
      // which is what figures out which column is the current one in a given context,
      // i.e. A never directly uses any of the expressions in the columns for B.
      // The only way we could add the spec dependencies for the other parameters B
      // uses is to walk its columns and process all of those expressions. So long as
      // the parameters that B may reference are in the same spec as B we do not have
      // a hole. It is only if B references parameters in a differenct spec that we
      // could have a problem. We believe it is a corner case for parameters to
      // reference parameters in a different spec so we are not going to address
      // this until we have a use case that does this.
    }
  }
}


void UTL_ExprContextID::AddExpr(Expr *expr)
{
  if (expr == 0)
    return;

  int len = exprSet.LargestDefined() + 1;
  auto array = exprSet.GetArray();

  // Convert the pointer into a shared-memory pointer so that we can compare
  // it quickly against each array element. This is an expensive operation,
  // but its cheaper than dereferencing each array element and then comparing
  // the C pointers.

  shmptr exp(expr);

  // Check if the expr is already in the set.

  for (int i = 0; i < len; ++i)
  {
	// If it is, then there is nothing more to do.

    if (exp == array[i])
      return;
  }

  // Its not already in the set, so add it to the end now.

  exprSet[len] = expr;
  AddSpecs(expr);

  expr->AddExprContext(this);
}


void UTL_ExprContextID::RemoveExpr(Expr *expr)
{
  bool found = false;
  int len = exprSet.LargestDefined() + 1;
  for (int i = 0; i < len  &&  !found; i++) {
    if (exprSet[i].dref() == expr) {
      exprSet[i].SetNull();
      found = true;
    }
  }

  // this changes my spec list, so set as dirty
  if (found)
    isDirty = true;
}


const char* UTL_ExprContextID::GetSpecName(int which) const 
{ 
  const char* specName = NULL;

  if (which >= 0  &&  which <= dependentSpecs.LargestDefined()  &&
      !dependentSpecs[which].IsNull())
    specName = dependentSpecs[which]->GetName();

  return specName;
}


void UTL_ExprContextID::SetOptionalID(int id)
{
  otherID = id;
}


static void AddToHash(unsigned int &hash, unsigned int data)
{
  hash ^= data;
  hash *= 16777619;
}


int UTL_ExprContextID::GetContextID()
{
  // If the context is dirty, refresh it
  if (isDirty)
    ExprHasChanged();

  unsigned int hash = 2166136261U;

  int length = dependentSpecs.LargestDefined() + 1;
  for (int i = 0; i < length; i++) {
    EVO_Spec *spec = dependentSpecs[i].dref();

    // there should not be any holes in the spec array, but check it
    if (spec != NULL) {
      int cat = spec->GetActiveCategory();
      if (cat >= 0)
        AddToHash(hash, cat);
      const EVO_Mask *mask = spec->GetActiveMask();
      if (mask != NULL)
        AddToHash(hash, mask->GetMaskID());
      if (otherID >= 0)
        AddToHash(hash, otherID);
    }
  }

  auto & contextIdMap = getContextIdMap();
  int cid = nextContextID;
  auto iter = contextIdMap.lower_bound(hash);
  // lower_bound + insert is a little faster than find + map[key] = val
  // Fewer lookups are done, and the iter hint returned from lower_bound
  // can speed up insertion.
  if (iter == contextIdMap.end() || iter->first != hash)
    contextIdMap.insert(iter, std::make_pair(hash, nextContextID++));
  else
    cid = iter->second;
    

  return cid;
}


void UTL_ExprContextID::ExprHasChanged()
{
  // I am not tracking what Specs go with which expressions. Since the same spec can
  // be used by more than one of the expressions, and I do not want duplicates in my
  // list. Keeping track of that is a complication I don't think it is worth doing
  // right now. So just throw away the whole spec list and redo it. 
  dependentSpecs.Zap();

  int len = exprSet.LargestDefined() + 1;
  for (int i = 0; i < len; i++) {
    Expr *expr = exprSet[i].dref();
    if (expr != NULL)
      AddSpecs(expr);
  }
  isDirty = false;
}

