/**
 * TestGroupImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/TestGroupInterface.h"
#include "BaseSymbolImpl.h"

class UNO_TestGroup;

namespace LTXC
{
namespace UBI
{
class UBITestGroupImpl : virtual public UBITestGroupServant, virtual public UBIBaseSymbolImpl
{
public:
    UBITestGroupImpl(BaseSymbol * ptr);
    virtual ~UBITestGroupImpl() {}

        virtual LTXC::UBI::AllTestGroupData GetData(LTXC::UBI::GetDataContext &&context);

  
    // virtual std::vector<std::string> GetBlockNames();
    // virtual void RegisterResult(const std::string &name, bool enabled);
    // virtual void DeleteResult(const std::string &name);
    
    static Uipc::Servant* CreateTestGroupImpl(BaseSymbol *symbol);
    static Uipc::Servant* CreateTestGroup(const std::string& objectName, const std::string& existingName);
private:
    UNO_TestGroup* GetTestGroup();

};
}
}
