/**
 * MemoryDescriptor.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/MemoryDescriptorInterface.h"
#include "client_lib/Common.h"

namespace UTL { class MemoryDescriptor; }
class EV_MemoryDescriptor;

namespace LTXC
{
    namespace ObjectAccess
    {
        class MemoryDescriptorServantImpl : virtual public LTXC::ObjectAccess::UipcMemoryDescriptorServant, virtual public ObjectServantImpl
        {
        public:
            MemoryDescriptorServantImpl(BaseSymbol * ptr);
            virtual ~MemoryDescriptorServantImpl() {}

        };
    }
}
