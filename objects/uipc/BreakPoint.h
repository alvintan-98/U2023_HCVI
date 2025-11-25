/**
 * BreakPoint.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/BreakPointInterface.h"
#include "client_lib/Common.h"

class UTL_Breakpoint;

namespace LTXC
{
    namespace ObjectAccess
    {
        class BreakPointServantImpl : virtual public LTXC::ObjectAccess::UipcBreakPointServant, virtual public ObjectServantImpl
        {
        public:
            BreakPointServantImpl(BaseSymbol * ptr);
            virtual ~BreakPointServantImpl() {}

        };
    }
}
