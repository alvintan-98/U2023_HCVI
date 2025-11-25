// Container class for the evm bifs.

#pragma once

#include "UnisonVars.h"


namespace UTL
{    

    /** @file
    @brief Defines @ref EVMAPIs "EVM.*" built-in RF math functions */
    /** @addtogroup EVMAPIs RF Signal Math
    @{
    @ingroup MATHAPIs

    These routines perform math calculations on digitized RF waveforms.
    */
	enum DATA_RATE
    {
        OFDM_1MBPS = 1,  ///< 1MB/s data rate
        OFDM_2MBPS,      ///< 2MB/s QPSK data rate 
        OFDM_5P5MBPS,    ///< 5.5MMB/s CCK data rate 
        OFDM_11MBPS      ///< 11MB/s CCK data rate
    };
    typedef EnumS<DATA_RATE>       DataRateS;
    /** @} */
    /** @brief Class for @ref EVMAPIs "EVM.*" built-in RF math functions */
	class UTL_EVM
	{
	public:
        /** @addtogroup EVMAPIs
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
		- Results = EVM.DspChanImb( InputArray, SampleRate, OutputMagArray, DegNotRad, WindowOn );

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS2D\, FloatM2D InputArray  }
             @cell{ I }
             @cell{ a 2-dimensional array. The first dimension must be 
                     2\, the second dimension must be an even number. }
          @endrow
          @startrow
             @cell{ FloatS SampleRate }
             @cell{ I }
             @cell{ sampling rate at which the input data was acquired }
          @endrow
          @startrow
             @cell{  FloatS2D\, FloatM2D OutputMagArray}
             @cell{ O }
             @cell{ a 2-dimensional array. Its first dimension must be 
                     2 and its second dimension must be: N/2 + 1\, where 
                     N is the size of the input array. }
          @endrow
          @startrow
             @cell{  BoolS DegNotRad }
             @cell{ I }
             @cell{ TRUE for phase in degrees and FALSE for phase in radians }
          @endrow
          @startrow
             @cell{  BoolS WindowOn }
             @cell{ I }
             @cell{ TRUE for incoherent data capture and FALSE for coherent capture data }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ 10-element results array }
          @endrow
        @endtable

        @par Description
                  
        This function calculates two-channel (such as I-Q) magnitude and
        phase imbalance. It uses the Rosenfeld window for incoherent
        data.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray  }
             @cell{ a 2-dimensional array. The first dimension must be 
                     2\, the second dimension must be an even number 
                     (power of 2 array lengths execute faster).
                     The first array slice contains time-domain data for 
                     channel 1. The second array slice contains the 
                     time-domain data for channel 2. }
          @endrow
          @startrow
             @cell{SampleRate }
             @cell{ sampling rate at which the input data was acquired }
          @endrow
          @startrow
             @cell{ OutputMagArray}
             @cell{ a 2-dimensional output array which contains the magnitude FFT of the 
                    input data. The frequency domain results are of the 
                     windowed time domain signals if WindowOn is true.}
          @endrow
          @startrow
             @cell{ DegNotRad }
             @cell{ TRUE for phase in degrees and FALSE for phase in radians }
          @endrow
          @startrow
             @cell{ WindowOn }
             @cell{ TRUE for incoherent data capture and FALSE for coherent capture data }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ 10-element results array :
                    - Results[0] - magnitude of channel 1
                    - Results[1] - magnitude of channel 2
                    - Results[2] - absolute magnitude imbalance
                    - Results[3] - absolute phase of channel 1 (in degrees or radians depending on DegNotRad)
                    - Results[4] - absolute phase of channel 2 (in degrees or radians depending on DegNotRad)
                    - Results[5] - absolute phase imbalance (in degrees or radians depending on DegNotRad)
                    - Results[6] - frequency of channel 1
                    - Results[7] - frequency of channel 2
                    - Results[8] - frequency bin+1 of channel 1
                    - Results[9] - frequency bin+1 of channel 2 }
          @endrow
        @endtable

        @par Context
                  
        Not context dependent.
                  
        @par Restrictions
                  
        No restrictions apply.
                  
        @par Errors
        
        None
        
        @par Examples
        
        @code
FloatM1D myCaptureDataPin1(1024);
FloatM1D myCaptureDataPin2(1024);
FloatM2D InputArray(2, 1024);
FloatM1D Results(10);
InputArray.SetValue(0, myCaptureDataPin1);
InputArray.SetValue(1, myCaptureDataPin2);
FloatM2D Spectrum(2, 513);
Results = EVM.DspChanImb( InputArray, 2MHz, Spectrum, true, false );
        @endcode
                
        @par See Also
                
        - PhaseNoiseCalc() - calculate the phase noise
        */
		static FloatS1D        DspChanImb( const FloatS2D& InputArray, const FloatS& SampleRate, FloatS2DRef OutputMagArray, const BoolS& DegNotRad, const BoolS& WindowOn );
        /** See @ref DspChanImb() */
		static FloatM1D        DspChanImb( const FloatM2D& InputArray, const FloatS& SampleRate, FloatM2DRef OutputMagArray, const BoolS& DegNotRad, const BoolS& WindowOn );
		
        /**
        @par Synopsis
        
      <table border="0">
		<tr><td>Result = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate); </td><td></td><td></td><td></td></tr>
		<tr><td>Result = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate, </td><td valign="bottom">ConArray);</td><td></td><td></td></tr>
		<tr><td>Result = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate, </td><td></td><td valign="bottom"> EvmRms);</td><td></td></tr>
		<tr><td>Result = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate, </td><td></td><td valign="bottom"> EvmRms,</td><td valign="bottom"> EvmArray);</td></tr>
		<tr><td>Result = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate, </td><td valign="bottom">ConArray,</td><td valign="bottom"> EvmRms,</td><td valign="bottom"> EvmArray);</td></tr>
      </table>

      <table border="0">
		<tr><td>ResultsArr = EVM.Demodulation80211b (SigArray, FilterArray, OverSample, DataRate, </td><td> </td><td></td><td valign="bottom"> FreqCorrOn);</td></tr>
		<tr><td>ResultsArr = EVM.Demodulation80211bCon (SigArray, FilterArray, OverSample, DataRate, </td><td valign="bottom">ConArray,</td><td></td><td valign="bottom"> FreqCorrOn);</td></tr>
		<tr><td>ResultsArr = EVM.Demodulation80211bEvm (SigArray, FilterArray, OverSample, DataRate, </td><td></td><td valign="bottom">EvmArray,</td><td valign="bottom">FreqCorrOn);</td></tr>
		<tr><td>ResultsArr = EVM.Demodulation80211bConEvm (SigArray, FilterArray, OverSample, DataRate, </td><td valign="bottom"> ConArray,</td><td valign="bottom"> EvmArray,</td><td valign="bottom"> FreqCorrOn);</td></tr>
      </table>

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D SigArray }
             @cell{ I }
             @cell{ A Float array }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  FilterArray }
             @cell{ I }
             @cell{ A Float array }
          @endrow
          @startrow
             @cell{ UnsignedS\, UnsignedM OverSample }
             @cell{ I }
             @cell{ non-zero Unsigned }
          @endrow
          @startrow
             @cell{ DataRateS DataRate }
             @cell{ I }
             @cell{ Selection from #DATA_RATE }
          @endrow
          @startrow
             @cell{ BoolS\, BoolM FreqCorrOn }
             @cell{ O }
             @cell{ true\, if frequency correction is enabled\, and false otherwise }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D ConArray }
             @cell{ O }
             @cell{ Reference to a Float array }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM EvmRms }
             @cell{ O }
             @cell{ Reference to a Float }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D EvmArray  }
             @cell{ O }
             @cell{ Reference to a Float array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Result}
             @cell{ O }
             @cell{ Float containing the normalized Error Vector Magnitude }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D ResultsArr}
             @cell{ O }
             @cell{ 3 elements float array with values:
                   - [0] RMS value of the Error Vector Magnitude
                   - [1] normalized Error Vector Magnitude as a scalar
                   - [2] measured frequency }
          @endrow
        @endtable

        @par Description
                  
        Demodulation80211b is a function that performs a
        software demodulation algorithm for 802.11b wireless LAN parts.
        Demodulation can be performed with or without frequency correction.
        The function returns:\n
        - normalized Error Vector Magnitude as a scalar\n
        - or 3-element float array with values:
           - [0] RMS value of the Error Vector Magnitude
           - [1] normalized Error Vector Magnitude as a scalar
           - [2] measured frequency


        @starttable
          @startrow
             @header{ Arguments }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SigArray }
             @cell{ An array that contains the signal to be measured\, in the time domain. }
          @endrow
          @startrow
             @cell{ FilterArray }
             @cell{ receive filter impulse response }
          @endrow
          @startrow
             @cell{ OverSample }
             @cell{ ratio of sampling frequency to chipping frequency }
          @endrow
          @startrow
             @cell{ DataRate }
             @cell{ Selection from #DATA_RATE
                    - #OFDM_1MBPS - 1MB/s data rate
                    - #OFDM_2MBPS - 2MB/s data rate
                    - #OFDM_5P5MBPS - 5.5MMB/s CCK data rate
                    - #OFDM_11MBPS  - 11MB/s CCK data rate }
          @endrow
          @startrow
             @cell{ FreqCorrOn }
             @cell{ true\, if frequency correction is enabled\, and false otherwise }
          @endrow
          @startrow
             @cell{ ConArray }
             @cell{ Receives the constellation data }
          @endrow
          @startrow
             @cell{ EvmRms }
             @cell{ RMS value of the Error Vector Magnitude }
          @endrow
          @startrow
             @cell{ EvmArray  }
             @cell{ Error Vector Magnitude array of peak values }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ normalized Error Vector Magnitude or 
                    3 elements float array with values }
          @endrow
        @endtable

        @par Context
                  
        Not context dependent.
                  
        @par Restrictions
                  
        No restrictions apply.
                  
        @par Errors
        
        - #ERR_PARAMETER_OUT_OF_RANGE 
        - Filter array shouldn't be longer than signal array
        - Filter array must be odd in length
        - Signal array is too large! sigArrSize/OverSample should be less than max symbols
        - Constellation array should be size of CalcConstalElems, returning ConstArrSize elements only

        @par Examples
        
        @code
FloatS Evm, RMSEvm;
FloatS1D SampleData(8192);
FloatS1D Filter(49);
FloatS1D EVMarray(2048);
FloatS1D Constellation(2048);
Evm = EVM.Demodulation80211b(SampleData, Filter, 8, OFDM_1MBPS, 
      Constellation, RMSEvm, EVMarray);
FloatS1D ResultsArr;
BoolS FreqCorr (true);
FloatS1D Constellation(2048);
ResultsArr = EVM.Demodulation80211bConEvm(SampleData, Filter, 8, OFDM_1MBPS, 
          Constellation, EVMarray, FreqCorr);

        @endcode

        @par See Also
                
        - OfdmEvm() - EVM calculation for OFDM modulation
        */
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate);
        /** See @ref Demodulation80211b() */
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray);
        /** See @ref Demodulation80211b() */
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatSRef EvmRms);
        /** See @ref Demodulation80211b() */
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatSRef EvmRms, FloatS1DRef EvmArray);
        /** See @ref Demodulation80211b() */
		static FloatS		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, FloatSRef EvmRms, FloatS1DRef EvmArray);
        /** See @ref Demodulation80211b() */
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate);
        /** See @ref Demodulation80211b() */
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray);
        /** See @ref Demodulation80211b() */
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms);
        /** See @ref Demodulation80211b() */
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms, FloatM1DRef EvmArray);
        /** See @ref Demodulation80211b() */
		static FloatM		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, FloatMRef EvmRms, FloatM1DRef EvmArray);

        /** See @ref Demodulation80211b() */
        static FloatS1D		Demodulation80211b(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, const BoolS& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatS1D		Demodulation80211bCon(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, const BoolS& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatS1D		Demodulation80211bEvm(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef EvmArray, const BoolS& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatS1D		Demodulation80211bConEvm(const FloatS1D& SigArray, const FloatS1D& FilterArray, const UnsignedS& OverSample, DataRateS DataRate, FloatS1DRef ConArray, FloatS1DRef EvmArray, const BoolS& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatM1D		Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, const BoolM& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatM1D		Demodulation80211bCon(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, const BoolM& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatM1D		Demodulation80211bEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef EvmArray, const BoolM& FreqCorrOn);
        /** See @ref Demodulation80211b() */
        static FloatM1D		Demodulation80211bConEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, FloatM1DRef EvmArray, const BoolM& FreqCorrOn);

        /**
        @par Synopsis
        
		- Results = EVM.PhaseNoiseCalc(SigArray, SampleRate, FreqMsr, VideoBW, OffsetFreqArray, WindowOn, ReturnWhat);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D SigArray }
             @cell{ I }
             @cell{ An array that contains the signal\, in the time domain. }
          @endrow
          @startrow
             @cell{ FloatS SampleRate }
             @cell{ I }
             @cell{ Sample rate of the digitizer }
          @endrow
          @startrow
             @cell{ FloatS FreqMsr }
             @cell{ O }
             @cell{ Measured frequency of the IF carrier }
          @endrow
          @startrow
             @cell{ FloatS VideoBW }
             @cell{ I }
             @cell{ Smoothing bandwidth\, in Hz. In most cases\, it is set to 0.0 }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D OffsetFreqArray }
             @cell{ I }
             @cell{ An array that contains a list of the frequencies at 
                     which the phase noise is to be computed }
          @endrow
          @startrow
             @cell{ BoolS WindowOn  }
             @cell{ I }
             @cell{ TRUE to measure an asynchronous signal and 
                     FALSE to measure a coherent signal. }
          @endrow
           @startrow
             @cell{ IntS ReturnWhat  }
             @cell{ I }
             @cell{ An integer scalar/constant that defines what should be returned in the result.
                    - 1 - POWER_FFT: Returns the power_fft of the phase noise vs time\, as a time domain array. The number of elements in the result array must be equal to SigArray.GetSize()/2+1.
                    - 2 - MAG_FFT: Returns the mag_fft of the phase noise vs time\, as a time domain array. The number of elements in the result array must be equal to SigArray.GetSize()/2+1.
                    - 3 - PN_DBC_HZ_LOG: Returns the phase noise in DBC/HZ for each frequency specified in OffsetFreqArray.  The number of elements in the result arrayresult array must be the same as the number of elements in the OffsetFreqArray.
                    - 4 - INTEGRATED_PN: Returns the rms integrated phase noise derived from the time_domain array of the phase noise vs time. The offset_freq_ary must contain 2 elements\, the start and end frequencies. The result array must also contain 2 elements. The 1st element contains the rms integrated phase noise in radians. The 2nd contains the integrated phase noise in degrees.
                    - 5 - PHASE_TIME: Returns the time domain array of phase noise vs time. The result array must contain the same number of elements as are in the SigArray.  }
          @endrow
         @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ Result array as defined by ReturnWhat }
          @endrow
        @endtable

        @par Description
                  
        PhaseNoiseCalc is a built in function that computes the
        relative phase noise at offset frequencies (OffsetFreqArray)
        from the carrier measured frequency (FreqMsr). It also passes
        back the measured frequency of the IF carrier.

        @par Context
                  
        Not context dependent.
                  
        @par Restrictions
                  
        No restrictions apply.
                  
        @par Errors
        
        None
        
        @par Examples
        
        @code
FloatS MeasCarrierFreq;
FloatS1D SampleData(8192);
FloatS1D FreqSelection(6);
FloatS1D Results(6);
FreqSelection [0] = 5kHz;
FreqSelection [1] = 10kHz;
FreqSelection [2] = 20kHz;
FreqSelection [3] = 100kHz;
FreqSelection [4] = 400kHz;
FreqSelection [5] = 1000kHz;
Results = EVM.PhaseNoiseCalc(SampleData, 5MHz, MeasCarrierFreq, 
          0Hz, FreqSelection, true, 3);
        @endcode
                
        @par See Also
                
        - DspChanImb() - calculate the channel imbalance

        */
		static FloatS1D 	PhaseNoiseCalc(const FloatS1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatS1D& OffsetFreqArray, const BoolS& WindowOn, const IntS& ReturnWhat);
        /** See @ref PhaseNoiseCalc() */
		static FloatM1D 	PhaseNoiseCalc(const FloatM1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatM1D& OffsetFreqArray, 
							 const BoolS& WindowOn, const IntS& ReturnWhat);


        /**
        @par Synopsis
        
		- Results = EVM.OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols);
		- Results = EVM.OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D MsrArray }
             @cell{ I }
             @cell{ time-domain measured data\, its length has to be at least (NrSymbols+5)*320 points }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D RefArray }
             @cell{ I }
             @cell{ Float array with the reference time-domain 
                     waveform. Its length has to be equal to the length of MsrArray. }
          @endrow
          @startrow
             @cell{ FloatS SampleRate }
             @cell{ I }
             @cell{ Sample rate of the digitizer }
          @endrow
          @startrow
             @cell{ IntS NrSymbols }
             @cell{ I }
             @cell{ Number of symbols in the reference waveform. The 
                     maximum number of symbols is 16. }
          @endrow
          @startrow
             @cell{ FloatS2D\, FloatM2D ConArray }
             @cell{ O }
             @cell{ Two-dimensional output float array for constellation 
                     plot complex pairs. The number of complex pairs has to be 
                     equal or greater than NrSymbols*52. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM }
             @cell{ O }
             @cell{ Error Vector Magnitude }
          @endrow
        @endtable

        @par Description
         
        OfdmEvm calculates Error Vector Magnitude of Orthogonal
        Frequency Division Multiplex modulation. It returns the scalar
        value of Error Vector Magnitude for the given data set.        

        @par Context
                  
        Not context dependent.
                  
        @par Restrictions
                  
        No restrictions apply.
                  
        @par Errors
        
        None
        
        @par Examples
        
        @code
FloatS Symbols = 16;          
FloatS1D SampleData((Symbols+5)*320);
FloatS1D RefIdeal((Symbols+5)*320);
FloatS2D Constellation(Symbols*52,2);
FloatS Result = EVM.OfdmEvm( SampleData, RefIdeal, 5MHz, Symbols, Constellation);
        @endcode
                
        @par See Also
                
        - Demodulation80211b() - EVM calculation for 802.11b demodulation
        */
		static FloatS	OfdmEvm(FloatS1DRef MsrArray, const FloatS1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols);
        /** See @ref OfdmEvm() */
		static FloatS	OfdmEvm(FloatS1DRef MsrArray, const FloatS1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols, FloatS2DRef ConArray);

        /** See @ref OfdmEvm() */
		static FloatM	OfdmEvm(FloatM1DRef MsrArray, const FloatM1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols);
        /** See @ref OfdmEvm() */
		static FloatM	OfdmEvm(FloatM1DRef MsrArray, const FloatM1D& RefArray, const FloatS& SampleRate, const IntS& NrSymbols, FloatM2DRef ConArray);
        /** @} */
	};
	extern UTL_EVM EVM;     /**< Instantiated class for @ref EVMAPIs "EVM.*" built-in RF math functions */
}

