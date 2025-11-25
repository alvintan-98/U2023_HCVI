/**
 * Pattern.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PatternInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Pattern; }
class EVO_TIPattern;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PatternServantImpl : virtual public LTXC::ObjectAccess::UipcPatternServant, virtual public ObjectServantImpl
        {
        public:
            PatternServantImpl(BaseSymbol * ptr);
            virtual ~PatternServantImpl() {}

        };
    }
}
