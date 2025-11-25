#include "UTL_ModDemodBaseCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include <utility>

namespace UTL {
    namespace APPS {


BaseCalc::BaseCalc(std::unique_ptr<Impl> derived_calc)
: m_calc(std::move(derived_calc))
{}

BaseCalc::~BaseCalc()
{}

void BaseCalc::Prepare()
{
    m_calc->Prepare();
}


StringS BaseCalc::GetCalcName() const
{
    return m_calc->GetCalcName();
}
        
StringS1D BaseCalc::GetCalcNames() const
{
    return m_calc->GetCalcNames();
}

PinM BaseCalc::GetCapturePin() const
{
    return m_calc->GetCapturePin();
}


//FloatS BaseCalc::SignalGetCalcTime()
//{
//    return m_calc->CalcTime();
//}

//FloatM BaseCalc::SignalGetOffsetTime()
//{
//    return m_calc->CalcOffsetTime();
//}

//FloatS BaseCalc::GetRfFrequency()
//{
//    return m_calc->RfFrequency();
//}
//    
    
    }
}