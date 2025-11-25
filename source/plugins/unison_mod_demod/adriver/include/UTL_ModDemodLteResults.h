#pragma once 
#include <Unison.h>
#include <ostream>
#include "UTL_ModDemodBaseResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "UTL_ModDemodSpectrumCalc.h"

namespace UTL {
    namespace APPS {
    
enum LTE_ACLR_CHANNEL_TYPE
{
    LTE_ACLR_UTRA_1,
    LTE_ACLR_UTRA_2,
    LTE_ACLR_EUTRA,
};
typedef EnumS<LTE_ACLR_CHANNEL_TYPE> LteAclrChannelType;


/// @brief LTE results object.
//!LteResults is a RF results object that contains the results for the LTE Demodulation. See the Detailed Description section in UTL::APPS::LteCalc for a code example using this results object.
class LteResults final : public BaseResults
{
    public:
    
    LteResults(const StringS &SetupName, const PinM &MeasurePin);
    virtual ~LteResults();
    
    LteResults(const LteResults&) = delete;
    LteResults& operator=(LteResults&) = delete;
    LteResults(LteResults&& other) = delete;
    
    LteResults& operator=(LteResults&& a) = delete;

    
    //! Return the EVM in percentage.
    FloatM DemodGetRmsEvmPercent() const;
    //! Return the EVM in dB.
    FloatM DemodGetRmsEvmDb() const;
    //! Return the EVM of the data symbols in dB.
    FloatM DemodGetDataEvm()         const;
    //! Return IQ Offset in dB.
    FloatM DemodGetIQOffset()        const;
    //! Return Gain imbalance in dB.
    FloatM DemodGetGainImbalance()   const;
    //! Return Quadrature error in degrees.
    FloatM DemodGetQuadratureError()   const;     
    //! Return Carrier frequency offset in Hz.
    FloatM DemodGetCarrierFrequencyOffset()   const;  
    //! Return RMS constellation magnitude error in percentage(%).
    FloatM DemodGetRmsMagError()   const;         
    //! Return RMS constellation phase error in degrees.
    FloatM DemodGetRmsPhaseError()   const;      
    //! Return Maximum RMS Error Vector Magnitude in percent of data symbols only.
    FloatM DemodGetMaxDataEvm()   const;    
    //! Return Symbol number at which maximum EVM occurs.
    FloatM DemodGetMaxDataEvmLocation()   const;   
    //! Return Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window.
    FloatM DemodGetRmsEvmHiWindow()   const;
    //! Return Overall RMS EVM in percent measured at the end of the 3GPP EVM timing window.
    FloatM DemodGetRmsEvmLoWindow()   const;
    //! RMS magnitude error in dB measured at the beginning of the 3GPP evm window.
    FloatM DemodGetMagErrorHiWindow()   const;
    //! RMS magnitude error in dB measured at the end of the 3GPP evm window.
    FloatM DemodGetMagErrorLoWindow()   const;    
    //! RMS phase error in degrees measured at the beginning of the 3GPP evm window.
    FloatM DemodGetPhaseErrorHiWindow()   const;
    //! RMS phase error in degrees measured at the end of the 3GPP evm window.
    FloatM DemodGetPhaseErrorLoWindow()   const;
            
    //! Return the execution time of the LTE demodulator in ms.
    FloatM DemodGetExecutionTime()   const;

       
    /// @brief Retrieves the captured signal constellation array.
    /// 
    /// Returns the captured signal constellation array if the constellation is enabled in the LTE calculation object using UTL::APPS::LteCalc::DemodEnableConstellationResult(). 
    FloatM1D DemodGetConstellation();
    /// @brief Retrieves the Time Domain array of the captured signal.
    /// 
    /// Returns the Time Domain array of the captured signal in a complex way, with I and Q parts interleaved IF the Measured Time Domain is enabled in the LTE calculation object using UTL::APPS::LteCalc::DemodEnableTimeDomainResult().
    /// 
    FloatM1D DemodGetMeasuredTimeDomain();
    
    /// @brief Returns the ACLR(Adjacent Channel Leakage Power Ratio) result in dBc
    /// 
    /// The ACRL is computed as the difference in dB between the mean power centered on the selected channel and the mean power of the adjcent channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used.
    /// if DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel
    /// has worse performance (a higher absolute power) 
    FloatM GetAclrResult(const LteAclrChannelType &ChannelType, const AclrChannel &Channel);
    
    /// @brief Returns the absolute ACLR(Adjacent Channel Leakage Power Ratio) result in dBm 
    /// 
    /// The result returned is computed as the absolute mean power of the requested channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used. If DUAL_CHANNEL is chosen the result returned 
    /// will be the one for the whichever channel has worse performance (a higher absolute power) 
    FloatM GetAclrResultAbs(const LteAclrChannelType &ChannelType, const AclrChannel &Channel);
    
    /// @brief retrieves the measured power of the center channel in the ACLR measurement in dB
    FloatM GetAclrCenterChannelPower();
    
    friend std::ostream& operator<<(std::ostream& os, const LteResults& lteResult);
    
    //! @brief Plots the arrays enabled in the LTE calculation object.
    /// 
    /*!  Prints in the DataAnalysis tab the EVM in dB and % if the EVM measurement was enabled in the LTE calculation object using UTL::APPS::LteCalc::DemodEnableEvmResult().
        
        Plots in the DataAnalysis tab
        <ul>
            <li> the constellation - if it was enabled in the LTE calculation object using UTL::APPS::LteCalc::DemodEnableConstellationResult()
            <li> the envelope and spectrum - if the Measured Time Domain is enabled in the LTE calculation object using UTL::APPS::LteCalc::DemodEnableTimeDomainResult()
        </ul>

    */ 
    void Plot(const StringS &optionalPlotID="");

    /// @brief Plots the Spectrum used for the ACLR calculations. 
    /// 
    /// Plots the Spectrum and marks the corresponding channels used for the EUTRA and UTRA1 and UTRA2 lower and upper channels.
    void PlotAclrResults(const StringS &optionalPlotID="");  
    
    /// @brief Prints the results of the EVM calculation and ACLR if enabled.
    /// 
    /// Prints the EVM results for the measurement if enabled. 
    /// Prints the results of the ACLR calculation if ACLR was enabled.
    void Print();
    
    private:
    class LteResultsImpl;

    auto result() -> LteResultsImpl*;
    auto result() const -> LteResultsImpl const*; 

};    
    
    }
}