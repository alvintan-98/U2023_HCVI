/**
 * WaferDescriptor.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/WaferDescriptorInterface.h"
#include "client_lib/Common.h"

class EVO_WaferDescriptor;

namespace LTXC
{
    namespace ObjectAccess
    {
        class WaferDescriptorServantImpl : virtual public LTXC::ObjectAccess::UipcWaferDescriptorServant, virtual public ObjectServantImpl
        {
        public:
            WaferDescriptorServantImpl(BaseSymbol * ptr);
            virtual ~WaferDescriptorServantImpl() {}

        };
    }
}
