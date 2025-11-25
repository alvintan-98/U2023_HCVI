/**
 * ApplicationLibrary.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/ApplicationLibraryInterface.h"
#include "client_lib/Common.h"

class UTL_ApplicationLibrary;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ApplicationLibraryServantImpl : virtual public LTXC::ObjectAccess::UipcApplicationLibraryServant, virtual public ObjectServantImpl
        {
        public:
            ApplicationLibraryServantImpl(BaseSymbol * ptr);
            virtual ~ApplicationLibraryServantImpl() {}

        };
    }
}
