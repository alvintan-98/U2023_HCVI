/**
 * ConcurrentTestGroup.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "ConcurrentTestGroup.h"
#include "UNO_TestGroup.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<CONCURRENT_TEST_GROUP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ConcurrentTestGroupServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<CONCURRENT_TEST_GROUP_OBJECT>::CreateObject(std::string const & name)
        {
            throw std::runtime_error("ConcurrentTestGroup can not be created through UIPC");
        }

        ConcurrentTestGroupServantImpl::ConcurrentTestGroupServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
    }
}
