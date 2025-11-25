/**
 * BinImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/BinInterface.h"
#include "BaseSymbolImpl.h"

class EVO_Bin;

namespace LTXC
{
namespace UBI
{
class UBIBinImpl : virtual public UBIBinServant, virtual public UBIBaseSymbolImpl
{
public:
    UBIBinImpl(BaseSymbol* symbol);
    virtual ~UBIBinImpl();

    virtual LTXC::UBI::AllBinData GetData(LTXC::UBI::GetDataContext&& context) override;
    virtual void                  SetComment(std::string&& Comment) override;
    virtual void                  SetHwBin(int32_t BinNum) override;
    virtual void                  SetSwBin(int32_t BinNum) override;
    virtual void                  SetMaxCount(int32_t Count) override;
    virtual void                  SetBinType(bool IsPass) override;
    virtual void                  SetOverFlow(bool IsByPass) override;
    virtual void                  SetColorMapIndex(int32_t Index) override;

    LTXC::UBI::AllBinData FetchData(LTXC::UBI::GetDataContext&& context);
    EVO_Bin*              GetBin();
};
}
}
