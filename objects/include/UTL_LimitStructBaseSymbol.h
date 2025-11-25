////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_LIMITSTRUCTBASESYMBOL_H
#define UTL_LIMITSTRUCTBASESYMBOL_H

#include "UTL_ActiveObjectList.h"

class UTL_LimitStructBaseSymbol : public UTL_ActiveObjectList
{
public:
  UTL_LimitStructBaseSymbol()
              : UTL_ActiveObjectList(EV_LIMIT_STRUCT) {}
  UTL_LimitStructBaseSymbol(const char *name)
              : UTL_ActiveObjectList(name, EV_LIMIT_STRUCT, "@") {}

protected:
  ~UTL_LimitStructBaseSymbol() {}

private:
  // disallow implicit methods
  UTL_LimitStructBaseSymbol(const UTL_LimitStructBaseSymbol &list);
  UTL_LimitStructBaseSymbol &operator=(const UTL_LimitStructBaseSymbol &);
};

#endif
