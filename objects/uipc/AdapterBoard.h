/**
 * AdapterBoard.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/AdapterBoardInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Adapterboard; }
class Loadboard;

namespace LTXC
{
    namespace ObjectAccess
    {
        class AdapterBoardServantImpl : virtual public LTXC::ObjectAccess::UipcAdapterBoardServant, virtual public ObjectServantImpl
        {
        public:
            AdapterBoardServantImpl(BaseSymbol * ptr);
            virtual ~AdapterBoardServantImpl() {}
        };
    }
}
