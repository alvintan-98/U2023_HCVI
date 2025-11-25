#pragma once
#include <memory>
#include <Unison.h>

namespace UTL {
    namespace APPS {
        
class BaseResults
{
    public:
    
        virtual ~BaseResults();

        /// @brief set timeout to wait for the calculation to finish if it is not already finished when any results are read back
        void SetDataTimeOut(const FloatS &timeout);
        
        /// @brief Returns currently set data timeout
        FloatS GetDataTimeout();
        
        /// @brief Returns Calc sites that were active at the time the last calculation was run
        Sites GetCalcSites() ;
        
    protected:
        class ResultsImpl;
    
        auto result() -> ResultsImpl* { return m_result.get(); }
        auto result() const -> ResultsImpl const* { return m_result.get(); }
    
        BaseResults( std::unique_ptr<ResultsImpl> p_derived_impl );
    

    private:
        std::unique_ptr<ResultsImpl>    m_result;

     
};

    }
}