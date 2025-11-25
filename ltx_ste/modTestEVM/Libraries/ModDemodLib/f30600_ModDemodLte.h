///@file ModDemodLte.h
///\brief LTE Demodulation Libary
///////////////////////////////////////////////////////////////////
//Name:          ModDemodLte.h
//Purpose:       LTE Uplink/Downlink Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
//2.0           Aug 1, 2013    Added Waveform Methods
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_LTE_H_
#define _MOD_DEMOD_LTE_H_

#include "Unison.h"
#include "ModDemodLib.h"
#include "ModDemodHardware.h"
#include "ModDemodWaveform.h"



/**
 * Structure of data returned by the EVM function
 */
typedef struct
{
    FloatM      evm;
    FloatM1D    constellation;
} LteEvmData;

///Defines the LTE channel bandwidth
enum LTE_BANDWIDTH
{
    LTE_BW_UNDEFINED =0,
    LTE_BW_1p4MHZ,		///< 1.4MHz
    LTE_BW_1p6MHZ,		///< 1.6MHz
    LTE_BW_3MHZ,		///< 3MHz
    LTE_BW_3p2MHZ,		///< 3.2MHz
    LTE_BW_5MHZ,		///< 5MHz
    LTE_BW_10MHZ,		///< 10MHz
    LTE_BW_15MHZ,		///< 15MHz
    LTE_BW_20MHZ		///< 20MHz
};
typedef EnumS <LTE_BANDWIDTH> LteBandwidth;

///\brief LTE Cyclic Prefix
enum LTE_CP_TYPE
{
    LTE_CP_UNDEFINED = 0,
    LTE_NCP = 1,		///< Normal Cyclic Prefix
    LTE_ECP = 2			///< Extended Cyclic Prefix
};
typedef EnumS <LTE_CP_TYPE> LteCpType;

///\brief LTE Link Direction
enum LTE_LINK_DIRECTION
{
    LTE_LINK_UNDEFINED = 0, 
    LTE_UPLINK,         ///<Uplink signal (handset to base)
    LTE_DOWNLINK        ///<Downlink signal (base to handset)
  

};
typedef EnumS <LTE_LINK_DIRECTION> LteLinkDirection;

///\brief LTE Uplink/Downlink configurations for Frame structure type 2 (TDD)
enum LTE_UD_CONFIG
{

    LTE_TDD_UD_CONFIG_0 = 0,
    LTE_TDD_UD_CONFIG_1,
    LTE_TDD_UD_CONFIG_2,
    LTE_TDD_UD_CONFIG_3,
    LTE_TDD_UD_CONFIG_4,
    LTE_TDD_UD_CONFIG_5,
    LTE_TDD_UD_CONFIG_6,
    LTE_TDD_UD_CONFIG_NONE = 999
};
typedef EnumS <LTE_UD_CONFIG> LteUdConfig;

///\brief LTE Frame structures
enum LTE_FRAME_STRUCTURE
{
    LTE_FRAME_UNDEFINED = 0,
    LTE_FRAME_FDD,
    LTE_FRAME_TDD
};
typedef EnumS <LTE_FRAME_STRUCTURE> LteFrameStructure;

///Defines the triggering used while capturing the signal
enum LTE_TRIGGER
{
    LTE_TRIGGER_UNDEFINED = 0,
    LTE_FREE_RUN,	///< Capture timing is made asynchronously. LTE frame may be anywhere in the capture.
    LTE_TRIGGERED	///< Capture was triggered. Beginning of the LTE frame is guaranteed to occur at the beginning of the capture
};
typedef EnumS <LTE_TRIGGER> LteTrigger;



/////@brief Structure of LTE Waveform Data

class LteWaveformData:public BasicRfWaveform
{
public:
    LteWaveformData();
    
    LteBandwidth    channelBandwidth; ///<Defines the LTE channel bandwidth
    LteCpType       cyclicPrefixType;   ///<Defines the cyclic prefix length used in the waveform
    LteLinkDirection linkDirection; ///<See ::LTE_LINK_DIRECTION
    LteUdConfig udConfig;  ///< set to LTE_TDD_UD_CONFIG_NONE for FDD
    LteFrameStructure frameStructure;  ///<TDD or FDD
    
    
    
    FloatM1D    refArray;       ///<Reference waveform array for the demodulator
    FloatS      refSampleRate;  ///<Sample rate of the reference waveform specified in Hz
    
    
    void Plot(const StringS &plotIdString = "");

};

///\brief Structure containing results of the LTE Aclr measurement. 
typedef struct
{
    FloatM MainChannelAbsolutePower;            ///<Absolute power of the Main channel in dBm
    FloatM UpperEutraAclr1;          ///<Power of the upper adjacent channel relative to the absolute power of the main channel (dB)
    FloatM LowerEutraAclr1;
    FloatM UpperUtraAclr1;
    FloatM LowerUtraAclr1;
    FloatM UpperUtraAclr2;
    FloatM LowerUtraAclr2;
}LteAclrResults;
 

class ModDemodLte:  public ModDemodHw     
{
public:
    ModDemodLte();
   ~ModDemodLte();
   
   
   
   ///\brief Retrieves LTE waveform parameters from a previously loaded waveform file
   ///
   ///@param [in] waveIdString User defined string to identify a loaded waveform
   LteWaveformData GetWaveformData(const StringS &waveIdString);
   
 
    void AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriodSeconds, const BoolS &includeAclr2 = true, const UnsignedS numDreAverages = 1,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
    void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const LteBandwidth &BW, const FloatS &capturePeriodSeconds,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);

    FloatM  GetChannelPower(const FloatM &RfFreq,const LteBandwidth &BW,  const BoolS &enablePlots = false, const StringS &plotTag = "" );
    
    FloatM  GetAveragePower(const FloatS &timeGateStartTime = 0, const FloatS &timeGateStopTime = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "");
    FloatM  GetAveragePower(const UnsignedS &timeGateStartSample = 0, const UnsignedS &timeGateStopSample = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "", const BoolS &displayPlotAsTime = false);
    FloatM  GetAveragePower(const BoolS &enablePlots = false, const StringS &plotTag = "");
   
    LteAclrResults GetAclr(const FloatM &RfFreq, const LteBandwidth &BW, const BoolS &enablePlots = false, const StringS &plotTag = "");


   void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const LteWaveformData &waveformData,RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);

   IntS GetEvm(  LteWaveformData &waveformData, LteEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
   
   IntS Evm(FloatM1D &measArray,   LteWaveformData &waveformData, LteTrigger &TRIGGER, FloatS F_IF, FloatS sampleRate, LteEvmData &results, const BoolS &enablePlots = false, const StringS &plotTag = "");


   FloatS1D GetTddBurstPeriods(const LteUdConfig &uplinkDownlinkConfig, const LteLinkDirection &uplinkOrDownlink);



	///\brief LTE Uplink EVM Calculation
	///
	///The LTE demodulator supports the following:
	///-	Up to 20slot RMS EVM measurement
	///-	QPSK, 16QAM and 64QAM modulation schemes
	///- 	Normal and Extended Cyclic Prefix
	///-	IF or Baseband input options 
	///-	1.4MHz, 1.6MHz, 3MHz, 3.2MHz, 5MHz, 10MHz, 15MHz and 20MHz bandwidths.
	///-	Continuous or triggered demodulation
	///
	///@param [in] measArray Float array of captured data from the digitizer. \n\n
	///This array may take one of two forms depending on the F_IF parameter. If F_IF = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
	///If F_IF != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
	///Although there is no limit placed on the max size of this array, the demodulator is designed to operated over a maximum of 280 symbols. In the situation where measArray contains more than 280 symbols worth of data, only the first 280 symbols will be utilized in the evm calculation. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
	///
	///@param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
	///Like measArray, this input array may take one of two forms depending on the value of F_IF. If F_IF = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
	///If F_IF!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency F_IF. In this case ref_array is simply a single dimension array of real time domain data. \n\n
	///The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
	///
	///@param [in] BW Defines the bandwidth of the LTE signal. See ::LTE_BANDWIDTH for more information. 
	///
	///@param [in] CP_TYPE Defines the cyclic prefix type of the waveform. See ::LTE_CP_TYPE for more information. 
	///
	///@param [in] TRIGGER Defines the trigger mode of the measurement. See ::LTE_TRIGGER for further information
	///
	///@param [in] F_IF Defines the carrier frequency of the digitized capture waveform. 
	///					F_IF should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
	///					The capture may also be made at IF if the DDC is not available. In this case F_IF should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
	/// 				<em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
	///
	///@param [in] 	sampleRate Parameter which defines the waveform sample rate. 
	///
	///@param [out] results Parameter which returns the LteEvmData structure containing rms EVM in percent along with the measured constellation
	///
	///\image html LteConstellation.jpg
    IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray,const LteBandwidth &BW,const LteCpType &CP_TYPE,const LteTrigger &TRIGGER,const FloatS &F_IF,const FloatS &sampleRate, LteEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
   
 	///\brief LTE Downlink EVM Calculation
	///
	///The LTE demodulator supports the following:
	///-	Up to 20slot RMS EVM measurement
	///-	QPSK, 16QAM and 64QAM modulation schemes
	///- 	Normal and Extended Cyclic Prefix
	///-	IF or Baseband input options 
	///-	1.4MHz, 1.6MHz, 3MHz, 3.2MHz, 5MHz, 10MHz, 15MHz and 20MHz bandwidths.
	///-	Continuous or triggered demodulation
	///
	///@param [in] measArray Float array of captured data from the digitizer. \n\n
	///This array may take one of two forms depending on the F_IF parameter. If F_IF = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
	///If F_IF != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
	///Although there is no limit placed on the max size of this array, the demodulator is designed to operated over a maximum of 280 symbols. In the situation where measArray contains more than 280 symbols worth of data, only the first 280 symbols will be utilized in the evm calculation. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
	///
	///@param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
	///Like measArray, this input array may take one of two forms depending on the value of F_IF. If F_IF = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
	///If F_IF!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency F_IF. In this case ref_array is simply a single dimension array of real time domain data. \n\n
	///The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
	///
	///@param [in] BW Defines the bandwidth of the LTE signal. See ::LTE_BANDWIDTH for more information. 
	///
	///@param [in] CP_TYPE Defines the cyclic prefix type of the waveform. See ::LTE_CP_TYPE for more information. 
	///
	///@param [in] TRIGGER Defines the trigger mode of the measurement. See ::LTE_TRIGGER for further information
	///
	///@param [in] F_IF Defines the carrier frequency of the digitized capture waveform. 
	///					F_IF should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
	///					The capture may also be made at IF if the DDC is not available. In this case F_IF should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
	/// 				<em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
	///
	///@param [in] 	sampleRate Parameter which defines the waveform sample rate. 
	///
  ///@param [out] results Parameter which returns the LteEvmData structure containing rms EVM in percent along with the measured constellation
	///
	///@param [out] constellation Float array of constellation data for debug purposes.    
    
    IntS DownlinkEvm(FloatM1D measArray, FloatM1D refArray, LteBandwidth BW, LteCpType CP_TYPE, LteTrigger TRIGGER, FloatS F_IF, FloatS sampleRate,LteEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );

private:
    void RegisterRfWaveParameters();
    StringS BandwidthParamToString(const unsigned &bandwidth);
    StringS CyclicParamToString(const unsigned &cyclicNum);
    StringS DirectionParamToString(const unsigned &directionNum);
    
    FloatS GetBaseSampleRate(const LteBandwidth &bandwidth);
    UnsignedS GetFFTSize(const LteBandwidth &bandwidth);
    UnsignedS GetMaxRB(const LteBandwidth &bandwidth);
    FloatS GetIntegrationBandwidth(const LteBandwidth &bandwidth);
    FloatS GetChannelBandwidth(const LteBandwidth &bandwidth);



    RfWaveform m_waveAccess;
    ModDemodLib m_pluginLibAccess;
    
    
    void PlotDemod(const LteEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");


};

#endif

