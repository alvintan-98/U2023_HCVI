/**
 * PinState.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "PinState.h"
#include "PinState.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PIN_STATE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PinStateServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PIN_STATE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_PinState(name.c_str());
        }

        PinStateServantImpl::PinStateServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
    }
}
