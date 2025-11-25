#pragma once
#include <Unison.h>
#include "UTL_ModDemodBaseCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "PowerVsTimeExec.h"
#include "CalcManager.h"
#include "BufferedData.h"

namespace UTL { 
    namespace APPS { 
    

    
class PowerVsTimeCalc::PowerVsTimeCalcImpl : public BaseCalc::Impl
{
    public:
    PowerVsTimeCalcImpl(const StringS &SetupName, const PinM &MeasurePin):
    BaseCalc::Impl(CalcManager::GetCalc<PowerVsTimeExec>(SetupName, MeasurePin, ExecType::PowerVsTime ))
    {};
    void Prepare() override 
    {
        setup()->Prepare();        
    };
    
    virtual StringS1D GetCalcNames() override
    {
        return StringS1D(1, setup()->CalcName().c_str());
    };

    auto setup() -> PowerVsTimeExec*
    {  return static_cast<PowerVsTimeExec*>(BaseCalc::Impl::setup()); }
    
    auto setup() const -> PowerVsTimeExec const*
    {  return static_cast<PowerVsTimeExec const*>(BaseCalc::Impl::setup()); }
    
       
};



    }
}