#pragma once
#include <memory>
#include <Unison.h>


namespace UTL {
    namespace APPS {
    
class BaseCalc
{
    public:
    
        virtual ~BaseCalc();
        
        /// @brief used to prepare measure setups to run backgrounded calculation. Does not normally need to be called by the user
        void Prepare();
        
        /// @brief Returns the name used for the main calculation
        StringS GetCalcName() const;
        
        /// @brief Returns the names of all calcs that are active within the main calculation. Some calculations may have multiple active calcs
        StringS1D GetCalcNames() const;
        
        /// @brief Returns the capture pin of the calc
        PinM GetCapturePin() const;

        
        
        
    protected:
        class Impl;

        auto calc() -> Impl* { return m_calc.get(); }
        auto calc() const -> Impl const* { return m_calc.get(); }
    
        BaseCalc( std::unique_ptr<Impl> p_derived_impl );
    

    private:
        std::unique_ptr<Impl>    m_calc;
    

};

    }
}