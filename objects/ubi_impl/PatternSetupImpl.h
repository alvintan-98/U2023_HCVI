/**
 * PatternSetup.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/PatternSetupInterface.h"
#include "BaseSymbolImpl.h"

class EVO_PatSetup;

namespace LTXC
{
namespace UBI
{
class UBIPatternSetupImpl : virtual public UBIPatternSetupServant, virtual public UBIBaseSymbolImpl
{
public:
    UBIPatternSetupImpl(BaseSymbol *symbol);
    virtual ~UBIPatternSetupImpl();

    virtual LTXC::UBI::AllPinModesData GetPinModes(LTXC::UBI::GetDataContext &&context) override;
    virtual std::vector<std::string> GetPinModesColumns() override;
    virtual std::vector<std::string> GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE colType) override;
    virtual void SetPinModesRowCell(int32_t mainRow, int32_t subRow, LTXC::UBI::PMODE_COL_TYPE colType, std::string &&value) override;
    virtual void InsertPinModesRow(int32_t row, std::string &&pinName) override;
    virtual void DeletePinModesRow(int32_t row) override;
    virtual void PinModesDeepPaste(int32_t mainRow, std::string &&pinName, std::vector<std::string> &&values) override;

    static Uipc::Servant* CreatePatternSetupImpl(BaseSymbol *symbol);
    static Uipc::Servant* CreatePatternSetup(const std::string& objectName, const std::string& existingName);
private:
    EVO_PatSetup* GetPatSetup();
};

}

}
