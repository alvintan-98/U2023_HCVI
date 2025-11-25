/**
 * PinGroup.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PinGroupInterface.h"
#include "client_lib/Common.h"

class EVO_PinGroup;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PinGroupServantImpl : virtual public LTXC::ObjectAccess::UipcPinGroupServant, virtual public ObjectServantImpl
        {
        public:
            PinGroupServantImpl(BaseSymbol * ptr);
            virtual ~PinGroupServantImpl() {}

        };
    }
}
