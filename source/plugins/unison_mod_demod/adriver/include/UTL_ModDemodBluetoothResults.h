#pragma once 
#include <Unison.h>
#include "UTL_ModDemodBaseResults.h"


namespace UTL {
    namespace APPS {

/// @brief Bluetooth results object.
//!BluetoothResults is a RF results object that contains the results for the Bluetooth demodulation. See the 'Detailed Description' section in UTL::APPS::BluetoothCalc for a code example using this results object.
/// 
/// Demodulation results available depend on the burst packet type can be grouped into Modulation Characteristics and/or Drift, and must be retrieved individually, as described below. See UTL::APPS::BluetoothResults::DemodGetPacketType() for more details.
/// <ul>
/// <li> Modulation Characteristics include the following parameters:
/// <ul>
/// <li> DemodGetdFxAverage();
/// <li> DemodGetFxCcfNumValuesPerBurst();
/// <li> DemodGetFxCcfNumValues();
/// <li> DemodGetdFxMaxNumValuesPerBurst();
/// <li> DemodGetdFxMaxValues();
/// </ul>
/// 
/// <li> Drift include the following parameters:
/// <ul>
/// <li> DemodGetFnNumValuesPerBurst();
/// <li> DemodGetFn();
/// <li> DemodGeDriftPer50usNumValuesPerBurst();  
/// <li> DemodGetDriftPer50usNumValues();
/// <li> DemodGetMaxDriftPer50us();
/// <li> DemodGetMaxDriftFromPreamble();
/// </ul>
/// </ul>
/// 
class BluetoothResults final : public BaseResults
{
    public:
    
    BluetoothResults(const StringS &SetupName, const PinM &MeasurePin);
    virtual ~BluetoothResults();
    
    BluetoothResults(const BluetoothResults&) = delete;
    BluetoothResults& operator=(BluetoothResults&) = delete;
    BluetoothResults(BluetoothResults&& other) = delete;
    
    BluetoothResults& operator=(BluetoothResults&& a) = delete;

    friend std::ostream& operator<<(std::ostream& os, BluetoothResults& BluetoothResult); //friend std::ostream& operator<<(std::ostream& os, const BluetoothResults& BluetoothResult);
    
    /// @brief Prints out Bluetooth demodulation results in the DataViewer.
    /// 
    /// Prints out the following Bluetooth demodulation results:
    /// <ul>
    /// <li>Generic results
    /// <li>Modulation Characteristics parameters as defined above in BluetoothResults.
    /// <li>Drift parameters as defined above in BluetoothResults.
    /// </ul>
    void Print();

    /// @brief Retrieves the time domain array of the captured signal.
    /// 
    /// Returns the time domain array of the captured signal.
    /// If a plot is requested using Plot() and the Measured Time Domain is enabled in the Bluetooth calculation object using UTL::APPS::BluetoothCalc::DemodEnableMeasuredTimeDomainResult(), 
    /// the time domain array of the captured signal will be plotted.
    FloatM1D DemodGetMeasuredTimeDomain() const;

    /// @brief Plots the arrays enabled in the Bluetooth calculation object.
    /// 
    /*! Displays multiple demodulation measurement results plots and a summary of the demodulation measurement results in the DataAnalysis tab. Values and plots will be displayed depending on the burst packet type.
        
        Plots displayed in the DataAnalysis tab
        <ul>
            <li> DemodSignal - Displays by default, shows frequency vs. sample plot of the demodulated signal.
            <li> dFxMax -  Displays dFxMax and/or Fn and DriftPer50us depending on the burst packet type. Markers for each of these curves are also displayed.
            <li> FxCCF - Displays FxCCF depending on the burst packet type..
            <li> powerEnvelope - Displays the power envelope (with the burst locations shown as green horizontal bars) if the time domain measurement is enabled in the UTL::APPS::BluetoothCalc object using UTL::APPS::BluetoothCalc::DemodEnableMeasuredTimeDomainResult()
            <li> BurstPower - Displays by default, shows the power per burst.
            <li> F0 - Displays by default, shows the F0 per burst.
            <li> Drift - Displays dFxAverage depending on the burst packet type.
            <li> dFxAverage - Displays dFxAverage depending on the burst packet type.
        </ul>

    */ 
    void Plot();

    /// @brief Plots the arrays enabled in the Bluetooth calculation object using the provided workspace name. See Plot() for more details.
    /// 
    /// @param [in] workspaceName User-defined workspace name.
    void Plot(StringS workspaceName);

    void SetDataTimeOut(const FloatS &timeout); //non-virtual override

    /// @brief Returns the average F0 (initial carrier frequency offset) for all packets included in the analysis
    /// 
    /// F0 is measured by integrating frequency over the preamble portion of the packet. The F0 value for each detected burst is average and returned by this API. 
    FloatM DemodGetF0Average() const;
    
    /// @brief Returns the delta F1avg value for all packets included in the analysis
    /// 
    /// This method returns the average frequency value of all deltaF1max frequencies included in the analysis. 
    /// The value returned is the average for all packets including the 11110000 payload sequence. 
    /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
    FloatM DemodGetDeltaF1Average() ;
    
    /// @brief Returns the delta F2avg value for all packets included in the analysis
    /// 
    /// This method returns the average frequency value of all deltaF2max frequencies included in the analysis. 
    /// The value returned is the average for all packets including the 10101010 payload sequence. 
    /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 10101010 payload sequence. 
    FloatM DemodGetDeltaF2Average() ;
    
    /// @brief Returns the maximum delta F1Max value for all packets included in the analysis
    /// 
    /// This method returns the maximum of all deltaF1max values included in the analysis. This is the maximum deviation value 
    /// for all measured packets with a 11110000 payload sequence
    /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
    FloatM DemodGetMaximumDeltaF1Max() ;
    
    /// @brief Returns the minimum delta F1Max value for all packets included in the analysis
    /// 
    /// This method returns the minimum of all deltaF1max values included in the analysis. This is the minimum deviation value 
    /// for all measured packets with a 11110000 payload sequence
    /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
    FloatM DemodGetMinimumDeltaF1Max() ;
    
    /// @brief Returns the maximum delta F2Max for all packets included in the analysis
    /// 
    /// This method returns the maximum of all deltaF2Max values included in the analysis. This is the maximum deviation value
    /// for all measured packets with a 10101010 payload sequence
    FloatM DemodGetMaximumDeltaF2Max() ;
    
    /// @brief Returns the minimum delta F2Max for all packets included in the analysis
    /// 
    /// This method returns the minimum of all deltaF2Max values included in the analysis. This is the minimum deviation value
    /// for all measured packets with a 10101010 payload sequence
    FloatM DemodGetMinimumDeltaF2Max() ;
    
    /// @brief  Returns the delta F2Max value above which lies 99.9% of all delta F2Max frequency values included in the analysis
    FloatM DemodGetDeltaF2Max99p9Pct() ;
    
    /// @brief Returns the average power of all packets analyzed
    /// 
    /// Average Power in dBm for all packets included in the demodulation. Power is calculated over 20% to 80% of the duration of each burst. The
    /// resulting burst powers are averaged and returned. 
    FloatM DemodGetAverageBurstPower() const;
    
    /// @brief Returns the peak power (dBmPk) measured over all packets analyzed.
    /// 
    /// Peak power for each burst is calculated over the entire duration of the burst, starting from the beginning of the first preamble bit. 
    /// The maximum peak power value for all bursts included in the analysis is selected and returned by this method. 
    FloatM DemodGetPeakBurstPower() const; 
        
    /// @brief Returns the maximum drift rate calculated across all packets analyzed
    /// 
    /// This method returns the maximum drift rate found across all packets analyzed. Drift rate is
    /// defined as the difference in frequency between 10-bit payload data groups separated 50us in time. 
    /// The frequency Fn of each 10-bit group is calculated by computing the integral sum of the FM demodulated signal in 10-bit
    /// blocks. 
    FloatM DemodGetMaximumDriftRate() const;
    
    /// @brief Returns the maximum frequency difference between F0 and F1 measurements across all packets
    /// 
    /// This method returns the maximum frequency difference between the initial frequency measurement (F0) and the frequency
    /// measurement of the first 10-bit payload sequence (F1) calculated across all packets analyzed. F0 is measured by integrating the demodulated FM signal
    /// over the preamble, starting from the center of the first preamble bit and stopping at the center of the bit after 
    /// the 8th preamble bit. F1 is computed by integrating the demodulated FM signal over the first 10-bit sequence of the 
    /// payload, starting at the second bit of the payload. F0 and F1 are separated 57.5us in time. 
    FloatM DemodGetMaximumF1F0Delta() ;
    
    
    /// @brief Returns the maximum frequency drift from the initial frequency measurement across all packets
    /// 
    /// This method returns the maximum absolute frequency difference between the initial frequency measurement (F0) of each packet
    /// and frequency measurements for all following 10-bit sequences within the packet. The maximum value calculated across all analyzed packets
    /// is returned. 
    FloatM DemodGetMaximumDriftFromF0() const;
    
    /// @brief Returns the maximum Fn measurement across all packets
    FloatM DemodGetMaximumFn();
    
    /// @brief Returns the minimum Fn measurement across all packets
    FloatM DemodGetMinimumFn();
    
    /// @brief Returns the number of bursts detected by the demodulator
    UnsignedM DemodGetNumBurstsAnalyzed() const;

    /// @brief Returns TRUE if the demodulation calculation ran all the way through for a site.
    BoolM DemodGetIsCalcDone() const;

    /// @brief Returns TRUE if different packet types were found by the demodulator
    BoolM DemodGetIsMixedPacketAnalysis() const;

    /// @brief Plots the Eye Diagram
    void PlotEyeDiagram(const int &burstNum, const StringS &plotTag = "");

    /// @brief Returns the initial carrier frequency measurement for each detected burst 
    FloatM1D DemodGetF0() const;

    /// @brief Returns the average Power in dBm for each detected burst. Power is calculated over 20% to 80% of the burst duration
    FloatM1D DemodGetBurstPower() const;

    /// @brief Returns the power in dBmPeak for each detected burst. Peak power is calculated over the entire duration of the burst, starting from the beginning of the first bit in the preamble.
    FloatM1D DemodGetBurstPeakPower() const;

    /// @brief Returns the detected packet type for each burst, per site
    /// Packet type for each detected burst. Packet type 1=0x0F data payload 00001111, packet type 2=0xAA data payload 10101010, otherwise unknown
    UnsignedM1D DemodGetPacketType() const;

    /// @brief Returns the sample index value representing the start of each detected burst in the raw time domain capture
    UnsignedM1D DemodGetBurstStartIndices() const;

    /// @brief Returns the duration in samples of the detected burst
    UnsignedM1D DemodGetBurstDuration() const;

    /// @brief Returns the decoded number of octets in the payload
    UnsignedM1D DemodGetPduLengthOctets() const;

    /// @brief Returns the packet PDU start index
    UnsignedM1D DemodGetPduStartIndex() const;

    /// @brief Returns the oversampling ratio based on the sample and symbol rates
    UnsignedM DemodGetOversamplingRatio() const;

    /// @brief Returns the demodulated bluetooth packet array for each detected burst. [burstNumberIndex][burstArrayIndex]
    FloatM2D DemodGetDemodSignal() ;

    /// @brief Returns the maximum number of bursts analyzed across all sites
    IntS DemodGetMaxNumBurstsAnalyzed() const;

    /// @brief Returns the array of either dF1Average or dF2Average values, depending on packet type. For packet type 1 (0x0F) this will contain dF1Avg values and for packet type 2 (0xAA) will contain dF2Avg values. dF1/2Avg is defined as the average frequency value of all deltaF1max or deltaF2max frequencies.
    FloatM1D DemodGetdFxAverage() const;

    /// @brief Returns the number of F1/2ccf values calculated per burst. The array is indexed by burst.
    UnsignedM1D DemodGetFxCcfNumValuesPerBurst() ;
    
    /// @brief Returns the f1ccf or f2ccf values, depending on packet type. Array is indexed: [burst index][ccfIndex]. Ccf is the sequence center frequency and is either calculated as the average frequency of all samples over each 00001111 sequence (packet type 1 = 0x0F) or 10101010 sequence (packet type 2 = 0xAA).
    FloatM2D DemodGetFxCcfNumValues() ;

    /// @brief Returns the number of dF1Max or dF2Max values calculated per burst. Array is indexed by burst
    UnsignedM1D DemodGetdFxMaxNumValuesPerBurst() const;

    /// @brief Returns the dF1Max or dF2Max values depending on packet type. Array is indexed: [burst index][dFxMaxIndex]. dF1Max/dF2Max is defined as the absolute value of the frequency offset from f1ccf or f2ccf. dF1Max is calculated as the average frequency of the samples within each bit period, where dF2Max is calculated as the max deviation from f2ccf for ecah individual data bit.
    FloatM2D DemodGetdFxMaxValues() const;

    /// @brief Returns the number of Fn values measured per detected burst
    UnsignedM1D DemodGetFnNumValuesPerBurst() ;

    /// @brief Returns the array of Fn values per burst. Array is indexed: [burst index][FnIndex]. Fn is defined as the integral sum of the FM demodulated signal in 10-bit intervals over the payload portion of the burst, not including the CRC fields of the packet. 
    FloatM2D DemodGetFn() ;

    /// @brief Returns the number of frequency drift/50us values calculated per burst
    UnsignedM1D DemodGeDriftPer50usNumValuesPerBurst() ;

    /// @brief Returns the array of drift values per 50us calculated per burst. Array is indexed: [burst index][driftIndex]
    FloatM2D DemodGetDriftPer50usNumValues() ;

    /// @brief Returns the maximum drift/50us for each burst
    FloatM1D DemodGetMaxDriftPer50us() const;

    /// @brief Returns the maxumum drift from the preamble center frequency for each burst
    FloatM1D DemodGetMaxDriftFromPreamble() const;

    /// @brief Returns the number of slots per burst (one slot is assumed to be an interval of 625usec)
    FloatM1D DemodGetNumSlots() const;

    /// @brief Returns the start indices per burst.
    FloatM1D DemodGetSyncStartIndices() const;

    /// @brief Returns if the sync is valid per burst.
    BoolM1D DemodGetValidSync() const;

    
    private:
        class BluetoothResultsImpl;

        auto result() -> BluetoothResultsImpl*;
        auto result() const -> BluetoothResultsImpl const*; 

};//BluetoothResults    
    
    }//APPS
}//UTL