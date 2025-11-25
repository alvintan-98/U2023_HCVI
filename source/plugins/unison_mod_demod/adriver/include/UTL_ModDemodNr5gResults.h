#pragma once 
#include <Unison.h>
#include <ostream>
#include "UTL_ModDemodBaseResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "UTL_ModDemodSpectrumCalc.h"

namespace UTL {
    namespace APPS {
    
enum NR5G_ACLR_CHANNEL_TYPE
{
    NR5G_ACLR_UTRA_1,
    NR5G_ACLR_UTRA_2, 
    NR5G_ACLR_EUTRA,
};
typedef EnumS<NR5G_ACLR_CHANNEL_TYPE> Nr5gAclrChannelType;


/// @brief Nr5G results object.
//!Nr5gResults is a RF results object that contains the results for the NR5G Demodulation. See the Detailed Description section in UTL::APPS::Nr5gCalc for a code example using this results object.
class Nr5gResults final : public BaseResults
{
    public:
    
    Nr5gResults(const StringS &SetupName, const PinM &MeasurePin);
    virtual ~Nr5gResults();
    
    Nr5gResults(const Nr5gResults&) = delete;
    Nr5gResults& operator=(Nr5gResults&) = delete;
    Nr5gResults(Nr5gResults&& other) = delete;
    
    Nr5gResults& operator=(Nr5gResults&& a) = delete;
    
    
    
    //! Return the EVM of the symbols in dB.
    FloatM DemodGetDataEvm()         const;
    //! Return DMRS EVM.
    FloatM DemodGetDmrsEvm()         const;
    //! Return the execution time of the Nr5G demodulator in ms.
    //! Only returns execution time when EVM result is enabled.
    FloatM DemodGetExecutionTime()   const;
    //! Return the IQ Offset in dB.
    FloatM DemodGetIQOffset()        const;
    //! Return the EVM value in dB.
    FloatM DemodGetRmsEvmDb()        const;
    //! Return the EVM value in percentage.
    FloatM DemodGetRmsEvmPercent()   const;
    
    
    
    
    /// @brief Retrieves the captured signal constellation array.
    /// 
    /// Returns the captured signal constellation array if the constellation is enabled in the NR5G calculation object using UTL::APPS::Nr5gCalc::DemodEnableConstellationResult(). 
    FloatM1D DemodGetConstellation();
    /// @brief Retrieves the EVM(%) per data symbol array.
    /// 
    /// Return the RMS EVM (%) of each data symbol in an array. 
    FloatM1D DemodGetDataEvmVsSymbol() const;
    /// @brief Retrieves the data EVM per slot array
    /// 
    /// Return the RMS EVM(%) of all data symbols in each slot in an array.
    FloatM1D DemodGetDataEvmVsSlot() const;
    /// @brief Retrieves the EVM per symbol array
    /// 
    /// Return the RMS EVM(%) of each DMRS symbol in an array.
    FloatM1D DemodGetDmrsEvmVsSymbol() const;
    /// @brief Retrieves the DMRS EVM per slot array
    /// 
    /// Return the RMS EVM(%) of all DMRS symbols in each slot in an array.
    FloatM1D DemodGetDmrsEvmVsSlot() const;
    /// @brief Retrieves the Time Domain array of the captured signal.
    /// 
    /// Returns the Time Domain array of the captured signal in a complex way, with I and Q parts interleaved IF the Measured Time Domain is enabled in the NR5G calculation object using UTL::APPS::Nr5gCalc::DemodEnableTimeDomainResult().
    /// 
    FloatM1D DemodGetMeasuredTimeDomain();
    
    /// @brief Returns the ACLR(Adjacent Channel Leakage Power Ratio) result in dBc 
    /// 
    /// The ACRL is computed as the difference in dB between the mean power centered on the selected channel and the mean power of the adjcent channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used.
    /// if DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel
    /// has worse performance (a higher absolute power) 
    FloatM GetAclrResult(const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
    
    /// @brief Returns the absolute ACLR(Adjacent Channel Leakage Power Ratio) result in dBm 
    /// 
    /// The result returned is computed as the absolute mean power of the requested channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used. If DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel has worse performance (a higher absolute power) 
    FloatM GetAclrResultAbs(const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
    
    /// @brief retrieves the measured power of the center channel in the ACLR measurement in dB
    FloatM GetAclrCenterChannelPower() ;
    
    BoolS WaitForResults(const FloatS &timeOutPeriod) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Nr5gResults& nr5gResult);
    
    /// @brief Plots the arrays enabled in the NR5G calculation object.
    /// 
    /*!  Prints in the DataAnalysis tab the EVM in dB and % if the EVM measurement was enabled in the NR5G calculation object using UTL::APPS::Nr5gCalc::DemodEnableEvmResult().
        
        Plots in the DataAnalysis tab
        <ul>
            <li> the constellation - if it was enabled in the NR5G calculation object using UTL::APPS::Nr5gCalc::DemodEnableConstellationResult()
            <li> the envelope and spectrum - if the Measured Time Domain is enabled in the NR5G calculation object using UTL::APPS::Nr5gCalc::DemodEnableTimeDomainResult()
        </ul>

    */ 
    void Plot(const StringS &optionalPlotID="");
    /// @brief Plots the Spectrum used for the ACLR calculations. 
    /// 
    /// Plots the Spectrum and marks the corresponding channels used for the EUTRA and UTRA1 and UTRA2 lower and upper channels. 
    void PlotAclrResults(const StringS &optionalPlotID);  
    /// @brief Plots the Spectrum used for the ACLR calculations. 
    /// 
    /// Plots the Spectrum and marks the corresponding channels used for the EUTRA and UTRA1 and UTRA2 lower and upper channels. 
    void PlotAclrResults();  
    
    /// @brief Prints the results of the EVM calculation and ACLR if enabled.
    /// 
    /// Prints the EVM results for the measurement if enabled. 
    /// Prints the results of the ACLR calculation if ACLR was enabled. 
    void Print();
    
    private:
    class Nr5gResultsImpl;

    auto result() -> Nr5gResultsImpl*;
    auto result() const -> Nr5gResultsImpl const*; 

};    
    
    }
}
