#pragma once 
#include <Unison.h>
#include <ostream>
#include "UTL_ModDemodBaseResults.h"


namespace UTL {
    namespace APPS {

/// @brief WLAN results object.
//!WlanResults is a RF results object that contains the results for the Wireless LAN demodulation. See the 'Detailed Description' section in UTL::APPS::WlanCalc for a code example using this results object.
class WlanResults final : public BaseResults
{
    public:
    
    WlanResults(const StringS &SetupName, const PinM &MeasurePin);
    virtual ~WlanResults();
    
    WlanResults(const WlanResults&) = delete;
    WlanResults& operator=(WlanResults&) = delete;
    WlanResults(WlanResults&& other) = delete;
    
    WlanResults& operator=(WlanResults&& a) = delete;

    friend std::ostream& operator<<(std::ostream& os, const WlanResults& wlanEvmResult);
    
    /// @brief Retrieves the data symbol EVM value in %
    /// 
    /// The EVM is computed as the EVM RMS value in % across all data symbols.
    FloatM DemodGetRmsEvmPercent() const;
    
    /// @brief Retrieves the EVM RMS value in dB
    /// 
    /// The EVM is computed as the EVM RMS value in dB across all data symbols.
    FloatM DemodGetRmsEvmDb() const;

    /// @brief Retrieves the peak EVM RMS value in %
    /// 
    /// The peak EVM is the highest EVM RMS value in % among all data symbols.
    FloatM DemodGetPeakSymbolEvm() const;

    /// @brief Retrieves the peak EVM RMS value in dB
    /// 
    /// The peak EVM is the highest EVM RMS value in dB among all data symbols.
    FloatM DemodGetPeakSymbolEvmDb() const;

    /// @brief Retrieves the symbol with the peak EVM
    /// 
    /// The symbol location with the highest EVM RMS, zero indexed.
    IntM DemodGetPeakSymbolEvmLoc() const;

    /// @brief Retrieves the sample where burst starts.
    /// 
    /// First sample indicating where the captured burst starts, found by the synchronization algorithm.
    IntM DemodGetSyncSampleLocation() const;

    /// @brief Prints out Wireless LAN demodulation results in the DataViewer.
    /// 
    /// Prints out the following Wireless LAN demodulation results:
    /// <ul>
    /// <li>EVM results if UTL::APPS::WlanCalc::DemodEnable() is enabled in the UTL::APPS::WlanCalc object.
    /// <li>WLAN Spectrum Mask if UTL::APPS::WlanCalc::SpectrumEnableMask() is enabled in the UTL::APPS::WlanCalc object.
    /// </ul>
    void Print();
    
    // void PlotMask();
    
    // FloatM GetMaskMarginUpper();
    
    // FloatM GetMaskMarginLower();

    /// @brief Retrieves the EVM vs. Symbol array.
    /// 
    /// Returns the EVM vs. Symbol array. 
    /// If a plot is requested using Plot() and the EVM vs. Symbol is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnableEvmVsSymbolResult(), 
    /// the EVM vs. Symbol will be plotted. 
    FloatM1D DemodGetEvmVsSymbol() const;

    /// @brief Retrieves the captured signal constellation array.
    /// 
    /// Returns the captured signal constellation array. 
    /// If a plot is requested using Plot() and the constellation is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnableConstellationResult(), 
    /// the captured signal constellation will be plotted along with the ideal constellation signal.
    FloatM1D DemodGetConstellation() const;

    /// @brief Retrieves the reference signal constellation array.
    /// 
    /// Returns the reference signal constellation array. 
    /// If a plot is requested using Plot() and the constellation is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnableConstellationResult(), 
    /// the reference signal constellation will be plotted as the ideal constellation signal along with the constellation of the captured signal.
    FloatM1D DemodGetRefConstellation() const;

    /// @brief Retrieves the Pilot Magnitude vs. Symbol array.
    /// 
    /// Returns the Pilot Magnitude vs. Symbol array. 
    /// If a plot is requested using Plot() and the Pilot Magnitude vs. Symbol is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnablePilotMagVsSymbolResult(), 
    /// the Pilot Magnitude vs. Symbol will be plotted.
    FloatM1D DemodGetPilotMagVsSymbol() const;

    /// @brief Retrieves the Pilot Phase vs. Symbol array.
    /// 
    /// Returns the Pilot Phase vs. Symbol array. 
    /// If a plot is requested using Plot() and the Pilot Phase vs. Symbol is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnablePilotPhaseVsSymbolResult(), 
    /// the Pilot Phase vs. Symbol will be plotted.
    FloatM1D DemodGetPilotPhaseVsSymbol() const;

    /// @brief Retrieves the Channel Magnitude response array.
    /// 
    /// Returns the Channel Magnitude response array. 
    /// If a plot is requested using Plot() and the Channel Magnitude response is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnableChannelMagResponseResult(), 
    /// the Channel Magnitude response will be plotted.
    FloatM1D DemodGetChannelMagResponse() const;


    /// @brief Retrieves the Time Domain array of the captured signal.
    /// 
    /// Returns the Time Domain array of the captured signal.
    /// If a plot is requested using Plot() and the Measured Time Domain is enabled in the WLAN calculation object using UTL::APPS::WlanCalc::DemodEnableMeasuredTimeDomainResult(), 
    /// the Time Domain array of the captured signal will be plotted.
    FloatM1D DemodGetMeasuredTimeDomain() const;

    /// @brief Plots the arrays enabled in the WLAN calculation object.
    /// 
    /*! Displays multiple demodulation measurement results plots and a summary of the EVM results of the demodulated waveform in the 'Results' box in the DataAnalysis tab. Plots will be displayed depending on which results were enabled before the calculation.
        
        Plots displayed in the DataAnalysis tab
        <ul>
            <li> Constellation - Shows frequency vs. sample plot of the demodulated signal if UTL::APPS::WlanCalc::DemodEnableConstellationResult() is enabled in the UTL::APPS::WlanCalc object.
            <li> Frequency Domain - Shows the measured signal spectrum if UTL::APPS::WlanCalc::DemodEnableMeasuredTimeDomainResult() is enabled in the UTL::APPS::WlanCalc object.
            <li> Envelope Measured - Shows the envelope of the measured signal if UTL::APPS::WlanCalc::DemodEnableMeasuredTimeDomainResult() is enabled in the UTL::APPS::WlanCalc object.
            <li> EVM vs Symbol - Shows the EVM vs. Symbol plot if UTL::APPS::WlanCalc::DemodEnableEvmVsSymbolResult() is enabled in the UTL::APPS::WlanCalc object.
            <li> Pilot Mag vs Symbol - Shows the Pilot Mag vs Symbol if UTL::APPS::WlanCalc::DemodEnablePilotMagVsSymbolResult() is enabled in the UTL::APPS::WlanCalc object.
            <li> Pilot Phase vs Symbol - Shows the Pilot Phase vs Symbol if UTL::APPS::WlanCalc::DemodEnablePilotPhaseVsSymbolResult() is enabled in the UTL::APPS::WlanCalc object.
        </ul>

    */ 
    void Plot();

    /// @brief Plots the arrays enabled in the WLAN calculation object using the provided workspace name.
    /// 
    /// @param [in] workspaceName User-defined workspace name.
    void Plot(StringS workspaceName);
    
    /// @brief Retrieves a pass/fail result for the WLAN mask test.
    /// 
    /// Returns 1 if the WLAN mask test passes (measured signal always stays below the mask, the mask is not violated), and 0 if the test fails (measured signal crosses above the mask, the mask is violated). This test only analyses the measured signal over the mask bandwidth, any measured signal bandwidth outside the mask bandwith is not verified. Both the upper and lower adjacent channels are considered in this test. 
    BoolM SpectrumGetMaskResult();

    /// @brief Retrieves the minimum WLAN mask margin value in the lower adjacent channel.
    /// 
    /// Returns the minimum WLAN mask margin value in the lower adjacent channel. A negative margin indicates the signal has violated the mask. This test only analyses the lower adjacent channel of the measured signal over the lower adjacent channel of the mask bandwidth, any measured signal's lower adjacent channel bandwidth outside the mask's lower adjacent channel bandwith is not verified.
    FloatM SpectrumGetMaskMarginLower();

    /// @brief Retrieves the mimimum WLAN mask margin value in the upper adjacent channel.
    /// 
    /// Returns the minimum WLAN mask margin value in the upper adjacent channel. A negative margin indicates the signal has violated the mask. This test only analyses the upper adjacent channel of the measured signal over the upper adjacent channel of the mask bandwidth, any measured signal's upper adjacent channel bandwidth outside the mask's upper adjacent channel bandwith is not verified.
    FloatM SpectrumGetMaskMarginUpper();

    /// @brief Retrieves the minimum WLAN mask margin value.
    /// 
    /// Returns the minimum WLAN mask margin between the upper and lower adjacent channels. A negative margin indicates the signal has violated the mask. This measurement only analyses the measured signal over the mask bandwidth, any measured signal bandwidth outside the mask bandwith is not verified. Both the upper and lower adjacent channels are considered in this measurement.
    FloatM SpectrumGetMinMaskMargin();

    /// @brief Retrieves the WLAN frequency bin of the minimum mask margin value in the lower adjacent channel.
    /// 
    /// Returns the WLAN frequency bin of the minimum mask margin value in the lower adjacent channel. This test only analyses the lower adjacent channel of the measured signal over the lower adjacent channel of the mask bandwidth, any measured signal's lower adjacent channel bandwidth outside the mask's lower adjacent channel bandwith is not verified.
    FloatM SpectrumGetMinMaskMarginFrequencyLower();

    /// @brief Retrieves the WLAN frequency bin of the minimum mask margin value in the upper adjacent channel.
    /// 
    /// Returns the WLAN frequency bin of the minimum mask margin value in the upper adjacent channel. This test only analyses the upper adjacent channel of the measured signal over the upper adjacent channel of the mask bandwidth, any measured signal's upper adjacent channel bandwidth outside the mask's upper adjacent channel bandwith is not verified.
    FloatM SpectrumGetMinMaskMarginFrequencyUpper();

    /// @brief Retrieves the frequency bin of the minimum WLAN mask margin value.
    /// 
    /// Returns the frequency bin of the minimum WLAN mask margin between the upper and lower adjacent channels. This measurement only analyses the measured signal over the mask bandwidth, any measured signal bandwidth outside the mask bandwith is not verified. Both the upper and lower adjacent channels are considered in this measurement.
    FloatM SpectrumGetMaskMarginFrequency();

    /// @brief Plots the WLAN mask spectrum and the measured signal spectrum
    void SpectrumPlotMask();

    /// @brief Plots the WLAN mask spectrum and the measured signal spectrum and assigns the input name tag to the plot tab.
    void SpectrumPlotMask(const StringS &plotTag);

    void SetDataTimeOut(const FloatS &timeout); //non-virtual override


    private:
    class WlanResultsImpl;

    auto result() -> WlanResultsImpl*;
    auto result() const -> WlanResultsImpl const*; 

};    
    
    }
}