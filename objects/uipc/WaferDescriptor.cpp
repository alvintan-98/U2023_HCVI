/**
 * WaferDescriptor.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "WaferDescriptor.h"
#include "WaferDescriptor.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<WAFER_DESCRIPTOR_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<WaferDescriptorServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<WAFER_DESCRIPTOR_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_WaferDescriptor(name.c_str());
        }

        WaferDescriptorServantImpl::WaferDescriptorServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
