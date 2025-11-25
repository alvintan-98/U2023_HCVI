#pragma once
#include "ModDemodBaseCalcImpl.h"
#include "UTL_ModDemodSpectrumCalc.h"

#include "SpectrumExec.h"
#include "CalcManager.h"

namespace UTL {
    namespace APPS {

//////////////////////////////////////////////
//   IMPLEMENTATION Definition            /////
///////////////////////////////////////////////

class SpectrumCalc::SpectrumCalcImpl : public BaseCalc::Impl
{
    public:
    //since this implementation class is only available 
    //in this cpp I am defining the members public to
    //avoid another wrapper of identical function names
        SpectrumCalcImpl(const StringS &SetupName, const PinM &MeasurePin) 
        : BaseCalc::Impl(CalcManager::GetCalc<SpectrumExec>(SetupName, MeasurePin, ExecType::Spectrum))
        {}

        void Prepare() override 
        {
            setup()->Prepare();
        };
        
        virtual StringS1D GetCalcNames() override
        {
            return StringS1D(1, setup()->CalcName().c_str());
        };
        
        auto setup() -> SpectrumExec*
        {  return static_cast<SpectrumExec*>(BaseCalc::Impl::setup()); }
        
        auto setup() const -> SpectrumExec const*
        {  return static_cast<SpectrumExec const*>(BaseCalc::Impl::setup()); }

};

}
}