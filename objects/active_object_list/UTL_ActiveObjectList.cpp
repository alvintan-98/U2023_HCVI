////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "UTL_ActiveObjectList.h"

//------------------------------------------------------------------------------
UTL_ActiveObjectList::UTL_ActiveObjectList(ev_type type)
   : BaseSymbol(type),
     _refCount(0)
{
}

//------------------------------------------------------------------------------
UTL_ActiveObjectList::UTL_ActiveObjectList(const char *name,
                                           ev_type     type,
                                           const char *special_chars)
   : BaseSymbol(name, type, special_chars),
     _refCount(0)
{
}

//------------------------------------------------------------------------------
UTL_ActiveObjectList::~UTL_ActiveObjectList()
{
}

//------------------------------------------------------------------------------
void UTL_ActiveObjectList::DebugDump__vtl(FILE         *file,
                                          unsigned int  indent,
                                          const char   *) const
{
  fprintf(file, "%sDebugDump of %s, %s:\n",
          EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

  BaseSymbol::DebugDump__vtl(file, indent + 1);

  fprintf(file, "%sReference count = %d\n", EV_NS(Indent(indent + 1)), _refCount);

  fprintf(file, "%sEnd of DebugDump of %s, %s\n",
          EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}
