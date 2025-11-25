/**
 * AdapterBoard.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "AdapterBoard.h"
#include "UnisonVars.h"
#include "UTL_OA_Adapterboard.h"
#include "Device.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<ADAPTERBOARD_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<AdapterBoardServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<ADAPTERBOARD_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) Loadboard(name.c_str());
        }

        AdapterBoardServantImpl::AdapterBoardServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
    }
}
