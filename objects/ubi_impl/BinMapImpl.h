/**
 * BinImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/BinMapInterface.h"
#include "BaseSymbolImpl.h"

class EVO_BinMap;

namespace LTXC
{
namespace UBI
{
class UBIBinMapImpl : virtual public UBIBinMapServant, virtual public UBIBaseSymbolImpl
{
public:
    UBIBinMapImpl(BaseSymbol* symbol);
    virtual ~UBIBinMapImpl();

    virtual LTXC::UBI::BinMapData GetData(LTXC::UBI::GetDataContext&& context) override;

    static Uipc::Servant* CreateBinMapImpl(BaseSymbol* symbol);
    static Uipc::Servant* CreateBinMap(const std::string& objectName, const std::string& existingName);

    LTXC::UBI::BinMapData FetchData(LTXC::UBI::GetDataContext&& context);
    EVO_BinMap*           GetBinMap();
};
}
}
