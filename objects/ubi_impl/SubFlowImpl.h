/**
 * SubFlowImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/SubFlowInterface.h"
#include "BaseSymbolImpl.h"

class EVO_SubFlow;

namespace LTXC
{
namespace UBI
{
class UBISubFlowImpl : virtual public UBISubFlowServant, virtual public UBIBaseSymbolImpl
{
public:
    UBISubFlowImpl(BaseSymbol *symbol);
    virtual ~UBISubFlowImpl();

    virtual LTXC::UBI::AllSubFlowData GetData(LTXC::UBI::GetDataContext &&context) override;

    static Uipc::Servant* CreateSubFlowImpl(BaseSymbol *symbol);
    static Uipc::Servant* CreateSubFlow(const std::string& objectName, const std::string& existingName);

    EVO_SubFlow* GetSubFlow();
};

}

}
