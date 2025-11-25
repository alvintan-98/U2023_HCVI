// Container class for the evm bifs.

#pragma once

#include "UnisonVars.h"


namespace UTL
{    



	enum DATA_RATE
    {
        OFDM_1MBPS = 1,  // 1MB/s data rate
        OFDM_2MBPS,      // 2MB/s QPSK data rate 
        OFDM_5P5MBPS,    // 5.5MMB/s CCK data rate 
        OFDM_11MBPS      // 11MB/s CCK data rate
    };
    typedef EnumS<DATA_RATE>       DataRateS;
	class UTL_EVM
	{
	public:


		static FloatS1D        DspChanImb( const FloatS2D& InputArray, const FloatS& SampleRate, FloatS2DRef OutputMagArray, const BoolS& DegNotRad, const BoolS& WindowOn );
		static FloatM1D        DspChanImb( const FloatM2D& InputArray, const FloatS& SampleRate, FloatM2DRef OutputMagArray, const BoolS& DegNotRad, const BoolS& WindowOn );
		

		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate);
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray);
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatSRef EvmRms);
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatSRef EvmRms, FloatS1DRef EvmArray);
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, FloatSRef EvmRms, FloatS1DRef EvmArray);
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate);
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray);
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms);
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms, FloatM1DRef EvmArray);
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, FloatMRef EvmRms, FloatM1DRef EvmArray);

        static FloatS1D		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, const BoolS& FreqCorrOn);
        static FloatS1D		Demodulation80211bCon(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, const BoolS& FreqCorrOn);
        static FloatS1D		Demodulation80211bEvm(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef EvmArray, const BoolS& FreqCorrOn);
        static FloatS1D		Demodulation80211bConEvm(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, FloatS1DRef EvmArray, const BoolS& FreqCorrOn);
        static FloatM1D		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, const BoolM& FreqCorrOn);
        static FloatM1D		Demodulation80211bCon(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, const BoolM& FreqCorrOn);
        static FloatM1D		Demodulation80211bEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef EvmArray, const BoolM& FreqCorrOn);
        static FloatM1D		Demodulation80211bConEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, FloatM1DRef EvmArray, const BoolM& FreqCorrOn);


		static FloatS1D 	PhaseNoiseCalc(const FloatS1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatS1D& OffsetFreqArray, const BoolS& WindowOn, const IntS& ReturnWhat);
		static FloatM1D 	PhaseNoiseCalc(const FloatM1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatM1D& OffsetFreqArray, 
							 const BoolS& WindowOn, const IntS& ReturnWhat);



		static FloatS	OfdmEvm(FloatS1DRef MsrArray, const FloatS1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols);
		static FloatS	OfdmEvm(FloatS1DRef MsrArray, const FloatS1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols, FloatS2DRef ConArray);

		static FloatM	OfdmEvm(FloatM1DRef MsrArray, const FloatM1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols);
		static FloatM	OfdmEvm(FloatM1DRef MsrArray, const FloatM1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols, FloatM2DRef ConArray);
	};
	extern UTL_EVM EVM;     /* Instantiated class for "EVM.*" built-in RF math functions */
}

