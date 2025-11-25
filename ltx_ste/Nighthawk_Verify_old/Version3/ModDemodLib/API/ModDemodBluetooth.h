/** \file ModDemodBluetooth.h
 * @brief Bluetooth Measurement API's
 * 
 */
///////////////////////////////////////////////////////////////////
//Name:          ModDemodBluetooth.h
//Purpose:       Bluetooth library
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 4, 2013   Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_BLUETOOTH_H_
#define _MOD_DEMOD_BLUETOOTH_H_

#include "Unison.h"
#include "ModDemodHardware.h"
#include "ModDemodWaveform.h"

 


///@brief Structure of data returned by the Bluetooth analysis routines
typedef struct
{
    FloatM      initialCarrierFrequencyError;	    ///<Initial carrier frequency error of the packet
    FloatM      preambleAveragePower;    ///<Average power of the GFSK preamble expressed in dBm (Not currently supported)
    FloatM      preamblePeakPower;      ///<Peak power of the GFSK preamble expressed in dBm (Not currently supported)
    
    UnsignedM   packetStartSampleIndex;       ///<Sample location in the envelope signal where the packet begins
    UnsignedM   packetStopSampleIndex;       ///<Sample location in the envelope signal where the packet ends;
     
} BluetoothData;

///Defines the Bluetooth Packet Type
enum BT_PACKET_TYPE
{
    PACKET_UNDEFINED = 0, 
    PACKET_DM1, 
    PACKET_DH1, 
    PACKET_DM3, 
    PACKET_DH3, 
    PACKET_DM5, 
    PACKET_DH5, 
    PACKET_2DH1, 
    PACKET_2DH3, 
    PACKET_2DH5, 
    PACKET_3DH1, 
    PACKET_3DH3, 
    PACKET_3DH5
};
typedef EnumS <BT_PACKET_TYPE> BtPacketType;

class BluetoothWaveformData: public BasicRfWaveform{};

class ModDemodBluetooth:  public ModDemodHw, private RfWaveform
{
 public:
    ModDemodBluetooth();
   ~ModDemodBluetooth();
   
   BluetoothWaveformData GetWaveformData(const StringS &urfTag);
   
   
   ///\brief Configures the measure hardware for a Bluetooth measurement. 
   ///
   ///This API configures the measure hardware to make a Bluetooth measurement. By default this API captures the 
   ///Bluetooth signal at 16x Oversampling. 
   ///
   ///@param [in] measurePin The RF measure pin on which the measurement will be made
   ///@param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
   ///@param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
   ///@param [in] capturePeriod Period of the capture in seconds. 
   ///@param [in] oversamplingRatio Waveform oversampling ratio used when calculating the sample rate. Default of 16x OSR, or 16MHz sample Rate. Minimum is 4xOSR
   void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriod, const UnsignedS &oversamplingRatio = 16);
   
   ///\brief Configures the measure hardware for a Bluetooth measurement. 
   ///
   ///This API configures the measure hardware to make a Bluetooth measurement. By default this API captures the 
   ///Bluetooth signal at 16x Oversampling. 
   ///
   ///@param [in] measurePin The RF measure pin on which the measurement will be made
   ///@param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
   ///@param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
   ///@param [in] numSlotsToCapture Number of Bluetooth slots to acquire
   ///@param [in] oversamplingRatio Waveform oversampling ratio used when calculating the sample rate. Default of 16x OSR, or 16MHz sample Rate. Minimum is 4xOSR
   void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numSlotsToCapture, const UnsignedS &oversamplingRatio = 16);
   
   
   ///\brief Applies a measure filter to the digitized Bluetooth signal
   void ApplyGfskMeasureFilter(FloatM1D &complexIn, const FloatS &samplingRate);
   
   ///\brief Analyzes a Bluetooth GFSK signal
   ///
   ///This API demodulates a complex Bluetooth GFSK signal. Characteristics of the demodulated waveform are measured and provided in the returned BluetoothData structure. 
   ///
   ///@param [in] complexIn Complex input array containing the Bluetooth signal. The real and imaginary components of the signal shall be interleaved in the order I,Q,I,Q,I,Q....
   ///@param [in] samplingRate Sample rate of the complexIn input array. It is suggested to use sampling rates of 8MHz, 16MHz or 32MHz for Bluetooth signals. 
   ///@param [in] numSlots Number of Bluetooth slots to analyze. Currently this input is not used and should be set to a value of 1.
   ///@param [in] syncSequence Unsigned array of bits representing the synchronization sequence expected to exist in the waveform. 
   ///@param [in] doSymTiming  If set TRUE the demodulator will estimate the optimum symbol sampling location and make fine adjustments to the waveform timing accordingly. If FALSE the demodulator will utilize the 
   ///                            coarse symbol timing derived from synchronization with the provided syncSequence. 
   ///@param [in] pulseSearch If set TRUE the demodulator will locate the first rising signal edge and begin its analysis from this point. If FALSE the demodulator assumes that the input signal has been triggered and that 
   ///                            the rising edge of the signal burst is located within the first 10 samples of the complexIn input array. 
   ///@param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
   ///@param plotTag Optional label for the debug display in the data analysis tool. \n
   ///
   BluetoothData BluetoothGfskAnalysis(  FloatM1D complexIn, const FloatS &samplingRate, const UnsignedS &numSlots, const UnsignedS1D &syncSequence , const BoolS &doSymTiming, const BoolS &pulseSearch, const BoolS &enablePlots = false, const StringS &plotTag = "");

   BluetoothData BluetoothLEAnalysis(  FloatM1D complexIn, const FloatS &samplingRate, const UnsignedS &numSlots, const UnsignedS1D &syncSequence , const BoolS &doSymTiming, const BoolS &pulseSearch, const BoolS &enablePlots = false, const StringS &plotTag = "");

   
   
private:
    FloatS m_SlotPeriod;
    FloatS m_symRate;




};

#endif
