/**
 * ImmediateMode.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/ImmediateModeInterface.h"
#include "client_lib/Common.h"

class UTL_ImmediateMode;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ImmediateModeServantImpl : virtual public LTXC::ObjectAccess::UipcImmediateModeServant, virtual public ObjectServantImpl
        {
        public:
            ImmediateModeServantImpl(BaseSymbol * ptr);
            virtual ~ImmediateModeServantImpl() {}

        };
    }
}
