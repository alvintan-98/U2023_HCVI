/**
 * FlowNodeImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/FlowNodeInterface.h"
#include "BaseSymbolImpl.h"

class EVO_FlowNode;

namespace LTXC
{
namespace UBI
{
class UBIFlowNodeImpl : virtual public UBIFlowNodeServant, virtual public UBIBaseSymbolImpl
{
public:
    UBIFlowNodeImpl(BaseSymbol *symbol);
    virtual ~UBIFlowNodeImpl();

    virtual LTXC::UBI::AllFlowNodeData GetData(LTXC::UBI::GetDataContext &&context) override;
    virtual void SetMajorId(std::string &&val) override;
    virtual void SetSyncPoint(bool val) override;
    virtual void SetEnabled(std::string &&val) override;
    virtual void ClearCalibrationObject() override;
    virtual void SetPort(uint32_t port, const UBIFlowNode &node) override;
    virtual void ClearPort(uint32_t port) override;

    static Uipc::Servant* CreateFlowNodeImpl(BaseSymbol *symbol);
    static Uipc::Servant* CreateFlowNode(const std::string& objectName, const std::string& existingName);
private:
    EVO_FlowNode* GetFlowNode();
};

}

}
