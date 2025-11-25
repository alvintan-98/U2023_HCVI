/**
 * PatternDebug.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PatternDebugInterface.h"
#include "client_lib/Common.h"

class EVO_PatternDebug;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PatternDebugServantImpl : virtual public LTXC::ObjectAccess::UipcPatternDebugServant, virtual public ObjectServantImpl
        {
        public:
            PatternDebugServantImpl(BaseSymbol * ptr);
            virtual ~PatternDebugServantImpl() {}

            EVO_PatternDebug * GetPatternDebug();
        };
    }
}
