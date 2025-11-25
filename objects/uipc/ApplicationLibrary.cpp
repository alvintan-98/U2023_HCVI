/**
 * ApplicationLibrary.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "ApplicationLibrary.h"
#include "UTL_ApplicationLibrary.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<APPLICATION_LIBRARY_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ApplicationLibraryServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<APPLICATION_LIBRARY_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_ApplicationLibrary(name.c_str());
        }

        ApplicationLibraryServantImpl::ApplicationLibraryServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
