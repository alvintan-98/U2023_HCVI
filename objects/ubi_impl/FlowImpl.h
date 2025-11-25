/**
 * FlowImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/FlowInterface.h"
#include "BaseSymbolImpl.h"

class EVO_Flow;

namespace LTXC
{
namespace UBI
{
class UBIFlowImpl : virtual public UBIFlowServant, virtual public UBIBaseSymbolImpl
{
public:
    UBIFlowImpl(BaseSymbol* symbol);
    virtual ~UBIFlowImpl();

    virtual LTXC::UBI::AllFlowData GetData(LTXC::UBI::GetDataContext&& context) override;
    virtual void                   PutStringEntryPoint(LTXC::UBI::flow_entry_point entryPoint, std::string&& subflow) override;
    virtual void                   PutObjectEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const LTXC::Uipc::Object& subflow) override;
    virtual void                   SetProgramConfig(std::string&& funcCall) override;

private:
    EVO_Flow* GetFlow();
};
}
}
