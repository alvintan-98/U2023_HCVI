/**
 * BinMap.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/BinMapInterface.h"
#include "client_lib/Common.h"

namespace UTL { class BinMap; }
class EVO_BinMap;

namespace LTXC
{
    namespace ObjectAccess
    {
        class BinMapServantImpl : virtual public LTXC::ObjectAccess::BinMapServant, virtual public ObjectServantImpl
        {
        public:
            BinMapServantImpl(BaseSymbol * ptr);
            virtual ~BinMapServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllBinMapData GetData(GetDataContext const &);

            virtual void SetComment(const std::string &Comment);
            virtual void SetHwBin(const std::string &BinName, int32_t BinNum);
            virtual void SetHwBin(const LTXC::Uipc::Object &BinObj, int32_t BinNum);

            UTL::BinMap & Get();
            EVO_BinMap  * GetEVO_BinMap();
        };
    }
}
