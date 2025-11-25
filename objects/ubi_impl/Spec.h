/**
 * Spec.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/SpecInterface.h"
#include "BaseSymbolImpl.h"

class EVO_Spec;
class EVO_Parameter;
/*  */
namespace LTXC
{
namespace UBI
{
class UBISpecImpl : virtual public LTXC::UBI::UBISpecServant, virtual public LTXC::UBI::UBIBaseSymbolImpl
{
public:
    UBISpecImpl(BaseSymbol* ptr);
    virtual ~UBISpecImpl() {}

    // Get
    virtual LTXC::UBI::AllSpecData GetData(GetDataContext &&context) override;
    virtual LTXC::UBI::SpecMasks GetMasksOfSpec() override;

    // Set
    virtual void SetCell(int row, int col, std::string &&str) override;
    virtual void SetActiveMask(std::string &&maskName) override;
    virtual void SetMask(int row, int ui_col) override;
    virtual void SetFixedMask(int row, int ui_col) override;
    virtual void SetMaskForColumn(int ui_col) override;

    virtual void InsertCategory(int catNum) override;
    virtual void DeleteCategory(int catNum) override;
    virtual void RenameCategory(int catNum, std::string &&str) override;
    virtual void SetActiveCategory(int catNum) override;
    virtual void InheritFromCategory(std::string &&fromName, std::string &&toName) override;
    virtual void UninheritFromCategory(std::string &&catInhParName, std::string &&catName) override;	

    static Uipc::Servant* CreateSpecImpl(BaseSymbol *symbol);
    static Uipc::Servant* CreateSpec(const std::string& objectName, const std::string& existingName);
private:
    LTXC::UBI::Parameter FillParameter(EVO_Parameter* param, LTXC::UBI::GetDataContext const& context);
    EVO_Spec* GetSpec();
};
}
}
