#pragma once

#include "UTL_ModDemodBaseResults.h"
#include "GenericCalcBuffered.h"

namespace UTL {
    namespace APPS {

//////////////////////////////////////////////
// This is the implementation class for the //
// BaseResults. Ideally this will only hold //
// a pointer to the GenericCalcBuffered and // 
// derived classes will access most methods //
// and data through the setup() interface.  //
// the setup() needs to be defined in each  //
// derived impl class to statically cast the//
// GenericCalc pointer to the derived class.//
// the only methods needed here are ones    //
// that need to be virtual                  //
//////////////////////////////////////////////

class BaseResults::ResultsImpl
{
    public:
    ResultsImpl(std::shared_ptr<GenericCalcBuffered> DerivedSetup)
    : m_setup(DerivedSetup) {
    };
    virtual ~ResultsImpl() {};
    
    ResultsImpl(){};
    
    auto setup() -> GenericCalcBuffered* { return m_setup.get(); };
    auto setup() const -> GenericCalcBuffered const* { return m_setup.get(); };


    virtual void SetDataTimeout(const FloatS& timeout) { setup()->SetDataTimeOut(timeout); }
    
    std::shared_ptr<GenericCalcBuffered> m_setup;
    
    Sites GetCalcSites() const
    {
        return  m_setup->GetActiveCalcSites();
    }
};    
    
    }
}