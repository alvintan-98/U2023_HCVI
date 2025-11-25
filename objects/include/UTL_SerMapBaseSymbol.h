////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_SERMAPBASESYMBOL_H
#define UTL_SERMAPBASESYMBOL_H

#include "UTL_ActiveObjectList.h"

class UTL_SerMapBaseSymbol : public UTL_ActiveObjectList
{
public:
  UTL_SerMapBaseSymbol()
              : UTL_ActiveObjectList(EV_SERMAP) {}
  UTL_SerMapBaseSymbol(const char *name)
              : UTL_ActiveObjectList(name, EV_SERMAP) {}

protected:
  ~UTL_SerMapBaseSymbol() {}

private:
  // disallow implicit methods
  UTL_SerMapBaseSymbol(const UTL_SerMapBaseSymbol &list);
  UTL_SerMapBaseSymbol &operator=(const UTL_SerMapBaseSymbol &);
};

#endif

