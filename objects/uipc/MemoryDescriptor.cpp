/**
 * MemoryDescriptor.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "MemoryDescriptor.h"
#include "UTL_OA_MemoryDescriptor.h"
#include "MemoryDescriptor.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<MEMORY_DESCRIPTOR_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<MemoryDescriptorServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<MEMORY_DESCRIPTOR_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EV_MemoryDescriptor(name.c_str());
        }

        MemoryDescriptorServantImpl::MemoryDescriptorServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
