/**
 * Bin.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/BinInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Bin; }
class EVO_Bin;

namespace LTXC
{
    namespace ObjectAccess
    {
        class BinServantImpl : virtual public LTXC::ObjectAccess::BinServant, virtual public ObjectServantImpl
        {
        public:
            BinServantImpl(BaseSymbol * ptr);
            virtual ~BinServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllBinData GetData(GetDataContext const &);

            virtual void SetComment(const std::string &Comment);

            void SetSwBin(int32_t BinNum);
            void SetMaxCount(int32_t Count);
            void SetBinType(bool IsPass);
            void SetOverFlow(bool IsByPass);
            void SetColorMapIndex(int32_t Index);

            UTL::Bin & Get();
            EVO_Bin  * GetEVO_Bin();
        };
    }
}
