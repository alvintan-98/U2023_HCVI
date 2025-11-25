/**
 * ImmediateMode.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "ImmediateMode.h"
#include "UTL_ImmediateMode.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<IMMEDIATE_MODE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ImmediateModeServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<IMMEDIATE_MODE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_ImmediateMode(name.c_str());
        }

        ImmediateModeServantImpl::ImmediateModeServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
