//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagUtil.hxx
// Created: May 22, 2006
// Description:
//

#ifndef DIAGUTIL_HXX
#define DIAGUTIL_HXX

#include "primitives.h"

template <class X>
class dcv_AutoDelete
{
   private:
      X *theObject;
   public:
      dcv_AutoDelete<X>(X *theObject_arg) : theObject(theObject_arg) {};
      ~dcv_AutoDelete<X>() { if (theObject) delete theObject;};
};

class dcv_Timer {
      double startTime;
      char label[128];
   public:
      dcv_Timer (const char *labelArg) { startTime = ev_GetTime(); strncpy (label, labelArg, 128); };
      ~dcv_Timer() { printf ("%s took %ss to run\n", label, feng(ev_GetTime() - startTime, 3)); };
};

#endif

