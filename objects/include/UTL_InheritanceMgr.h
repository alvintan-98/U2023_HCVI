////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <stdio.h>

#include "ShmDebugInfo.hxx"

// T    should be BaseSymbol with TPTR & TARR available and
//      have API Disinherit(), AddInheritsFromMe(), and RemoveInheritsFromMe()
// TPTR should be pointer type of T
// TARR should be array type of T
//
// e.g) UTL_InheritanceMgr<Expr, ExprPtr, ExprShallowArray>

template<class T, class TPTR, class TARR>
class UTL_InheritanceMgr
{
public:
  UTL_InheritanceMgr(T *obj) : me(obj), inheritsFromMe(BASE_SHMINFO) {}

  ~UTL_InheritanceMgr() {
    T *myPtr = me.dref();
    if (myPtr) myPtr->Disinherit();

    // we need to iterate this list backwards because calling disinherit on who
    // inheritsFromMe comes back here and removes themself from my list which will
    // squeeze it
    int num = NumInheritsFromMe();
    for (int idx = num - 1; idx >= 0; idx--) {
        T *obj = inheritsFromMe[idx].dref();
        if (obj) obj->Disinherit();
    }
    inheritsFromMe.Zap();
  }

  bool  IsInherited() const       { return !inheritsFrom.IsNull(); }

  T    *GetInheritsFrom() const   { return inheritsFrom.dref(); }

  int   NumInheritsFromMe() const { return inheritsFromMe.LargestDefined() + 1; }
  T    *GetInheritsFromMe(int index) const
  { return ((index >= 0 && index < NumInheritsFromMe()) ? inheritsFromMe[index].dref() : 0); }

  bool  Inherit(T *obj) {
    if (obj) {
      // remove me from current parent's list
      T *from = GetInheritsFrom();
      if (from) from->RemoveInheritsFromMe(me.dref());

      inheritsFrom = *obj;
      obj->AddInheritsFromMe(me.dref()); // add to the new parent's list
      return true;
    }
    return false;
  }

  bool  Disinherit() {
    T *from = GetInheritsFrom();
    if (from) {
      from->RemoveInheritsFromMe(me.dref()); // remove me from parent's list
      inheritsFrom.SetNull();
      return true;
    }
    return false;
  }

  bool  AddInheritsFromMe(const T *obj) {
    if (obj) { // add if not found
      int num = NumInheritsFromMe();
      for (int idx = 0; idx < num; ++idx) {
          if (inheritsFromMe[idx].dref() == obj) // found
              return false;
      }
      inheritsFromMe[num] = *obj;
      return true;
    }
    return false;
  }

  bool  RemoveInheritsFromMe(const T *obj) {
    if (obj) { // remove if found
      int num = NumInheritsFromMe();
      for (int idx = 0; idx < num; ++idx)
          if (inheritsFromMe[idx].dref() == obj) { // found
              inheritsFromMe.Squeeze(idx);
              return true;
          }
    }
    return false;
  }

  void  DebugDump(FILE *file, unsigned int indent) const {
    int  len = indent * 4;
    char spaces[len + 1];
    memset(spaces, ' ', len); spaces[len] = 0;

    fprintf(file, "%sInheritsFrom: %s\n", spaces,
            IsInherited() ?  EV_NS(GetInheritsFrom()->Id()) : "Null");

    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx)
      fprintf(file, "%sInheritsFromMe[%d]: %s\n", spaces,
              idx, EV_NS(GetInheritsFromMe(idx)->Id()));
  }

private:
  // disallow implicit methods
  UTL_InheritanceMgr(const UTL_InheritanceMgr &);
  UTL_InheritanceMgr &operator=(const UTL_InheritanceMgr &);

  TPTR me; // object which creates this
  TPTR inheritsFrom;
  TARR inheritsFromMe;
};
