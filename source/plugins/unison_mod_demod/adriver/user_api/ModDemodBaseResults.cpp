#include "UTL_ModDemodBaseResults.h"
#include "ModDemodBaseResultsImpl.h"
#include <utility>

namespace UTL {
    namespace APPS {

void BaseResults::SetDataTimeOut(const FloatS &timeout)
{
    result()->setup()->SetDataTimeOut(timeout);
}
   
FloatS BaseResults::GetDataTimeout()
{
    return result()->setup()->DataTimeout();
}

BaseResults::BaseResults(std::unique_ptr<ResultsImpl> derived_calc)
: m_result(std::move(derived_calc))
{}

BaseResults::~BaseResults()
{}

Sites BaseResults::GetCalcSites()
{
    return result()->GetCalcSites();
}

    
    }
    }