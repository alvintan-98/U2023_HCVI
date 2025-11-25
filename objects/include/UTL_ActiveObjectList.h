////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/active_object_list/UTL_ActiveObjectList.cpp
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_ACTIVEOBJECTLIST_H
#define UTL_ACTIVEOBJECTLIST_H

#include "symtab.hxx"

// This is a base class to define type specific sub classes to refer BaseSharedObject
// such as UTL_LimitStruct from expressions or object access APIs. It keeps
// the reference count of the name.

class UTL_ActiveObjectList : public BaseSymbol
{
public:
  void add()            { ++_refCount; }
  bool remove()         { return (--_refCount == 0); }
  int  refCount() const { return _refCount; }

protected:
  UTL_ActiveObjectList(ev_type type);
  UTL_ActiveObjectList(const char *name, ev_type type, const char *special_chars = 0);
  virtual ~UTL_ActiveObjectList();

  virtual void DebugDump__vtl(FILE         *file,
                              unsigned int  indent,
                              const char   *) const;

private:
  // disallow implicit methods
  UTL_ActiveObjectList();
  UTL_ActiveObjectList(const UTL_ActiveObjectList &list);
  UTL_ActiveObjectList &operator=(const UTL_ActiveObjectList &);

  int _refCount; // reference count of the name
};

#endif
