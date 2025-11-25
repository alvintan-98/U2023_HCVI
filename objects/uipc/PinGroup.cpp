/**
 * PinGroup.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "PinGroup.h"
#include "Device.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PIN_GROUP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PinGroupServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PIN_GROUP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_PinGroup(name.c_str());
        }

        PinGroupServantImpl::PinGroupServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
    }
}
