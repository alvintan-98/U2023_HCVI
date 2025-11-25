/**
 * Mask.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/MaskInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Mask; }
class EVO_Mask;

namespace LTXC
{
    namespace ObjectAccess
    {
        class MaskServantImpl : virtual public LTXC::ObjectAccess::UipcMaskServant, virtual public ObjectServantImpl
        {
        public:
            MaskServantImpl(BaseSymbol * ptr);
            virtual ~MaskServantImpl() {}

            LTXC::ObjectAccess::AllMaskData GetData(GetDataContext const & context);

            virtual ObjectData Clone(std::string const & name);

            EVO_Mask * GetMask();
            std::string GetSpecName();
        };
    }
}
