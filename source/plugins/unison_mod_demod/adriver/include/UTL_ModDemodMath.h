/** @file UTL_ModDemodMath.h
 * @brief Generic math support functions
 * 
 */
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodMath.h
//Purpose:       Modulation/Demodulation Math Support Functions
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Nov 17, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_MATH_H_
#define _MOD_DEMOD_MATH_H_

#include "Unison.h"
#include <string>
#include <vector>
#include <complex>
#include <map>

namespace UTL {
    namespace APPS {
 
        #define MD_STS_OK 0
        #define MD_FILE_READ_ERROR -1
        
        #define OBW_NOT_COMPLEX -1
        #define OBW_ODD -3
        #define OBW_CAPTURE_BW_TOO_NARROW -2
        
        #define MD_GENERIC_ERROR -1
        
        //forward declarations
        class BasicRfWaveform;
         
        
        
        /// @brief Specify the format of saved data files
        enum FileDataFormat{BigEndianSingle=0,     ///<Big endian single precision float
                            LittleEndianSingle, ///<Little endian single precision float
                            BigEndianDouble,     ///<Big endian double precision float
                            LittleEndianDouble, ///<Little endian double precision float
                            Ascii,                ///<Text formatting, one number per line
                   AsciiCsv      ///<Text formatting, csv delimited
                            };
        
        /// @brief Phase formatting as Degrees or Radians
        enum PhaseFormat{PHASE_DEG, /**<Degrees*/ PHASE_RAD /**<Radians*/};
        
        /// @brief Phase formatting as Degrees or Radians
        typedef EnumS<PhaseFormat>   PhaseFormatS;
        
        /// @brief Defines a type of cosine filter
        enum CosFilterType{FILTER_RC, /**<Raised Cosine*/ FILTER_RRC /**<Root Raised Cosine*/};
        
        /// @brief Defines a type of consine filter
        typedef EnumS<CosFilterType> CosFilterTypeS;
        
        /// @brief Defines a burst taper function
        enum BurstTaperFunction{TAPER_COSINE, /**<Raised Cosine*/ TAPER_LINEAR /**<Linear Power Ramp*/};
        
        /// @brief Defines a burst taper function
        typedef EnumS<BurstTaperFunction> BurstTaperFunctionS;
        
        /// @brief Defines sorting order
        enum SortOrder{SORT_ASCENDING, /**<Ascending Order*/ SORT_DESCENDING /**<Descending Order*/};
        
        /// @brief Defines sorting order
        typedef EnumS<SortOrder> SortOrderS;
        
        /// @brief Structure of data returned by ParabolicPeakInterpolation
        typedef struct
        {
            FloatM PeakLocation;    /**<Interpolated Peak Magnitude Location*/
            FloatM PeakMagnitude;   /**<Interpolated Peak Magnitude Value*/
            FloatM ParabolCurvature;    /**<Curvature factor of the fitted parabola*/
        
        }ParabolInterpResultsM;
        
        /// @brief Structure of data returned by ParabolicPeakInterpolation
        typedef struct
        {
            FloatS PeakLocation;    /**<Interpolated Peak Magnitude Location*/
            FloatS PeakMagnitude;   /**<Interpolated Peak Magnitude Value*/
            FloatS ParabolCurvature;    /**<Curvature factor of the fitted parabola*/
        
        }ParabolInterpResultsS;
        
        
        /// @brief Structure of sampling parameters returned by CalcUndersamplingParams
        typedef struct
        {
           FloatS DigitizerSampleRate;
           UnsignedS DigitizerNpoints;
           UnsignedS SamplingRatio;
           FloatS   RfLoOffset;
           UnsignedS IfBinNumber;
           FloatS TotalCaptureBandwidth; 
        }SamplingParametersS;
        
        
        class ModDemodMath   
        {
        public:
            
            ModDemodMath();
            ~ModDemodMath();
            
            /// @brief Reads an array of floating point values from file
            /// 
            /// The default data format is Big Endian single precision for compatibility with legacy files from Cadence/Envision
            /// 
            /// @param [in] file_path Specify the path to the file
            /// @param [out] data Array of data read from the file. This array will be re-sized if necesary
            /// @param [in] data_format Specify the binary or ascii formatting of the file. See ::FileDataFormat
            ///     
            int GetFloatArray(StringS file_path, FloatS1D& data, FileDataFormat data_format = BigEndianSingle);
            
            /// @brief Writes an array of floating point values to file
            /// 
            /// The default data format is Big Endian single precision for compatibility with legacy files from Cadence/Envision
            /// 
            /// @param [in] file_path Specify the path to the file
            /// @param [out] data Array of data to be written to file.
            /// @param [in] data_format Specify the binary or ascii formatting of the file. See ::FileDataFormat
            ///     
            int WriteFloatArray(const StringS& file_path, const FloatS1D& data, const FileDataFormat& data_format = BigEndianSingle);
                
            /// @brief Writes a multisite array of floating point values to file
            /// 
            /// The default data format is Big Endian single precision for compatibility with legacy files from Cadence/Envision
            /// 
            /// This routine writes a FloatM1D array to file. It will create a zip archive file with .zip appended to the user supplied filePath argument.
            /// Within the archive will be individual files for each of the sites within ActiveSites. 
            /// 
            /// @param [in] filePath Specify the path to the file
            /// @param [out] data Array of data to be written to file.
            /// @param [in] dataFormat Specify the binary or ascii formatting of the file. See ::FileDataFormat
            ///  
            int WriteFloatArray(const StringS& filePath, const FloatM1D &data, const FileDataFormat &dataFormat = BigEndianSingle);
                
                
            /// @brief Saves a complex time domain array in the 89600 recording format. 
            /// 
            /// This routine will save a complex time domain data array in a format compatible with the Agilent 89600 software. 
            /// It assumes that the data is complex at baseband, centered at 0Hz;
            /// 
            /// @param [in] filePath Specify the path to the file
            /// @param [in] sampleRate Specify the sample rate of the waveform to be saved
            /// @param [in] data Array of complex time domain data to be written to file
            /// 
            int WriteComplex89600File(const StringS &filePath, const FloatS &sampleRate, const FloatS1D &data);
        
            /// @brief Saves a multisite complex time domain array in the 89600 recording format. 
            /// 
            /// This routine will save a complex time domain data array in a format compatible with the Agilent 89600 software. 
            /// It assumes that the data is complex at baseband, centered at 0Hz;
            /// 
            /// @param [in] filePath Specify the path to the file
            /// @param [in] sampleRate Specify the sample rate of the waveform to be saved
            /// @param [in] data Array of complex time domain data to be written to file
            /// 
            int WriteComplex89600File(const StringS &filePath, const FloatS &sampleRate, const FloatM1D &data);
                
            /// @brief Saves a time domain array in the 89600 recording format. 
            /// 
            /// This routine will save a real time domain data array in a format compatible with the Agilent 89600 software. 
            /// 
            /// @param [in] filePath Specify the path to the file
            /// @param [in] sampleRate Specify the sample rate of the waveform to be saved
            /// @param [in] data Array of real time domain data to be written to file
            /// @param [in] centerFreq Optional argument specifying the center frequency of the time domain signal. UTL_VOID (default) will assume sampleRate/4.0
            ///       
            int WriteReal89600File(const StringS &filePath, const FloatS &sampleRate, const FloatS1D &data,  FloatS &centerFreq = UTL_VOID);
          
            /// @brief Saves a multisite time domain array in the 89600 recording format. 
            /// 
            /// This routine will save a real time domain data array in a format compatible with the Agilent 89600 software. 
            /// 
            /// @param [in] filePath Specify the path to the file
            /// @param [in] sampleRate Specify the sample rate of the waveform to be saved
            /// @param [in] data Array of real time domain data to be written to file
            /// @param [in] centerFreq Optional argument specifying the center frequency of the time domain signal. UTL_VOID (default) will assume sampleRate/4.0
            ///       
            int WriteReal89600File(const StringS &filePath, const FloatS &sampleRate, const FloatM1D &data,  FloatS &centerFreq = UTL_VOID);
        
            /// @brief Resizes an array and appends copies of the original array.
            /// 
            /// This routine modifies the input array by first resizing the array to size + (size*numCopies). It then fills the resized array with 
            /// numCopies copies of the original input array.
            /// 
            /// @param [in] dataArray Array of input data to be modified
            /// @param [in] numCopies Number of copies of the original array that will be appended
            void AppendCopy(FloatS1D &dataArray, const UnsignedS &numCopies);
           void AppendCopy(IntS1D &dataArray, const UnsignedS &numCopies);
        
               /// @brief Resizes an array and appends copies of the original array.
            /// 
            /// This routine modifies the input array by first resizing the array to size + (size*numCopies). It then fills the resized array with 
            /// numCopies copies of the original input array.
            /// 
            /// @param [in] dataArray Array of input data to be modified
            /// @param [in] numCopies Number of copies of the original array that will be appended
            void AppendCopy(FloatM1D &dataArray, const UnsignedS &numCopies);
           
            /// @brief Returns a slice of a complex data array.
            /// 
            /// Returns a slice of the input complex data array. The slice is taken started at element startIndices for a duration of length elements. 
            /// In the even that the startIndices is an odd number, one element will be subtracted from this value to prevent swapping cos and sin values in the array. 
            /// 
            /// @param [in] cplxDataArray Input complex array that will be sliced
            /// @param [in] startIndices Location in cplxDataArray where the slice will begin. 
            /// @param [in] length    Number of array elements to be sliced. 
            FloatM1D    SliceComplexArray(const FloatM1D &cplxDataArray, const UnsignedM &startIndices, const UnsignedS &length);
         
            /// @brief Returns a slice of a real data array.
            /// 
            /// Returns a slice of the input realdata array. The slice is taken started at element startIndices for a duration of length elements. 
            /// 
            /// @param [in] realDataArray Input array that will be sliced
            /// @param [in] startIndices Location in realDataArray where the slice will begin. 
            /// @param [in] length    Number of array elements to be sliced.  
            FloatM1D SliceRealArray(const FloatM1D &realDataArray, const UnsignedM &startIndices, const UnsignedS &length);
            
            /// @brief Returns a slice of a real data array.
            /// 
            /// Returns a slice of the input realdata array. The slice is taken started at element startIndices for a duration of length elements. 
             /// 
            /// @param [in] realDataArray Input array that will be sliced
            /// @param [in] startIndices Location in realDataArray where the slice will begin. 
            /// @param [in] length    Number of array elements to be sliced.  
            FloatS1D SliceRealArray(const FloatS1D &realDataArray, const UnsignedS &startIndices, const UnsignedS &length);
          
            /// @brief Returns a slice of a complex data array.
            /// 
            /// Returns a slice of the input complex data array. The slice is taken started at element startIndices for a duration of length elements. 
            /// In the even that the startIndices is an odd number, one element will be subtracted from this value to prevent swapping cos and sin values in the array. 
            /// 
            /// @param [in] cplxDataArray Input complex array that will be sliced
            /// @param [in] startIndex Location in cplxDataArray where the slice will begin. 
            /// @param [in] length    Number of elements to be sliced.   
            FloatS1D    SliceComplexArray(const FloatS1D &cplxDataArray, const UnsignedS &startIndex, const UnsignedS &length);
        
           
            /// @brief Converts STL vector of doubles to FloatS1D
            FloatS1D VectorConvert(std::vector<double> &array);
            
            /// @brief Converts STL complex vector of doubles to FloatS1D
            FloatS1D VectorConvert(std::vector< std::complex<double> > &arrayCplx);
            
            /// @brief Converts FloatS1D to a complex vector of doubles
            std::vector< std::complex<double> > ConvertToComplexVector(FloatS1D &complexArray);
           
            /// @brief Returns a string representation of a SITE object
            /// 
            /// @param [in] theSite Input SITE object
            /// 
            StringS SiteToString(const SITE &theSite);
                
            /// @brief Normalizes a waveform to root sum square
            /// 
            /// Adjusts the amplitude of I and Q signals such that @f$\max{\sqrt{(I)^2+(Q)^2}}=1.0@f$.
            /// 
            /// @param  i_ary In-Phase array
            /// @param  q_ary Quadrature array         
            void NormalizeToRss(FloatM1D& i_ary, FloatM1D& q_ary);
                
            /// @brief Normalizes a waveform to root sum square
            /// 
            /// Adjusts the amplitude of I and Q signals such that @f$\max{\sqrt{(I)^2+(Q)^2}}=1.0@f$.
            /// 
            /// @param i_ary In-Phase array
            /// @param q_ary Quadrature array  
            void NormalizeToRss(FloatS1D& i_ary, FloatS1D& q_ary);
                
            /// @brief Normalizes a waveform to root sum square
            /// 
            /// Adjusts the amplitude of I and Q signals such that @f$\max{\sqrt{(I)^2+(Q)^2}}=1.0@f$.
            /// 
            /// @param cplx_ary Complex array of interleaved I and Q samples
            /// 
            void NormalizeToRss(FloatM1D& cplx_ary);

            /// @brief Normalizes a waveform to root sum square
            /// 
            /// Adjusts the amplitude of I and Q signals such that @f$\max{\sqrt{(I)^2+(Q)^2}}=1.0@f$.
            /// 
            /// @param cplx_ary Complex array of interleaved I and Q samples
            /// 
            void NormalizeToRss(FloatS1D& cplx_ary);
                
            /// @brief Normalizes a waveform to peak
            /// 
            /// Normalizes the amplitude of I and Q to the peak amplitude of either I or Q, whichever is greater. 
            /// 
            /// @param i_ary In-Phase array
            /// @param q_ary Quadrature array  
            ///    
                
            void NormalizeToPeak(FloatM1D& i_ary, FloatM1D& q_ary);
                
            /// @brief Normalizes a waveform to peak
            /// 
            /// Normalizes the amplitude of I and Q to the peak amplitude of either I or Q, whichever is greater. 
            /// 
            /// @param i_ary In-Phase array
            /// @param q_ary Quadrature array  
            /// 
            void NormalizeToPeak(FloatS1D& i_ary, FloatS1D& q_ary);
                
                
            /// @brief Normalizes a waveform to peak
            /// 
            /// Normalizes the amplitude of I and Q to the peak amplitude of either I or Q, whichever is greater. 
            /// 
            /// @param cplx_ary Complex array of interleaved I and Q samples
            /// 
            void NormalizeToPeak(FloatM1D& cplx_ary);
                
                
            /// @brief Normalizes a waveform to peak
            /// 
            /// Normalizes the amplitude of I and Q to the peak amplitude of either I or Q, whichever is greater. 
            /// 
            /// @param cplx_ary Complex array of interleaved I and Q samples
            /// 
            void NormalizeToPeak(FloatS1D& cplx_ary);
                
            /// @brief Apply Sin(x)/x correction to a waveform
            /// 
            /// Equalizes a waveform to account for the @f$\sin(X)/X@f$ response of a DAC
            /// 
            /// @param I_array In-Phase array
            /// @param Q_array Quadrature array
            /// 
            void ScaleXSinX(FloatS1D &I_array, FloatS1D &Q_array); //TODO: Need Multisite of this
                
            /// @brief Computes the FFT bin of a signal
            /// 
            /// Computes the FFT bin of a signal given the waveform sample rate and number of samples.
            /// This function handles aliased tones. 
            /// 
            /// @param signal_freq     Frequency of the signal in Hz for which to calculate the FFT bin
            /// @param sample_rate    Sampling frequency in Hz of the waveform
            /// @param num_samples    Number of samples in the waveform. 
            /// @return Returns the FFT bin number
            ///   
            IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
                
            /// @brief Computes the sum of values in an array between start and stop indicies.
            /// 
            /// 
            /// @param signal_array    Input array 
            /// @param start_idx    Start index for the sum. Must be less than stop_idx.
            /// @param stop_idx    Stop index for the sum. Must be greater than start_idx.
            /// @return Returns sum of values between start_idx and stop_idx
            ///    
            FloatM SumArraySlice(const FloatM1D& signal_array, const UnsignedS& start_idx, const UnsignedS& stop_idx);
                
            /// @brief Computes the sum of values in an array between start and stop indicies.
            /// 
            /// 
            /// @param signal_array    Input array 
            /// @param start_idx    Start index for the sum. Must be less than stop_idx.
            /// @param stop_idx    Stop index for the sum. Must be greater than start_idx.
            /// @return Returns sum of values between start_idx and stop_idx
            ///    
            FloatS SumArraySlice(const FloatS1D& signal_array, const UnsignedS& start_idx, const UnsignedS& stop_idx);
        
            void Conjugate(FloatS1D &cplxIO);
            
            FloatS1D DotProductCplx(FloatS1D &cplxIn1, FloatS1D &cplxIn2);
            FloatS DotProduct(FloatS1D &In1, FloatS1D &In2);
            FloatM DotProduct(FloatM1D &In1, FloatM1D &In2);
        
             
            /// @brief Introduces a quadrature skew between I and Q
            /// 
            /// Ideally, I and Q should be orthogonal (90 degrees apart). This function modifies this orthogonality by
            /// adjusting the phase between I and Q. 
            /// 
            /// \image html QuadratureError.png
            /// 
            /// @param i_ary    I signal array. This array will be modified.
            /// @param q_ary Q signal array. This array will be modified.
            /// @param phasedeg Adjustment phase value in degrees. 
            ///       
            void QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary,  FloatM phasedeg);
            
            /// @brief Introduces a quadrature skew between I and Q
            /// 
            /// Ideally, I and Q should be orthogonal (90 degrees apart). This function modifies this orthogonality by
            /// adjusting the phase between I and Q. 
            /// 
            /// \image html QuadratureError.png
            /// 
            /// @param i_ary    I signal array. This array will be modified.
            /// @param q_ary Q signal array. This array will be modified.
            /// @param phasedeg Adjustment phase value in degrees. 
            /// 
            void QuadraturePhaseCorrection(FloatS1D& i_ary, FloatS1D& q_ary,  FloatS phasedeg);
                
            /// @brief Rotates the carrier phase of a complex time domain signal.
            /// 
            /// 
            /// \image html CarrierPhaseRotate.png
            /// 
            /// @param i_ary    I signal array. This array will be modified.
            /// @param q_ary Q signal array. This array will be modified.
            /// @param phasedeg Rotation phase value in degrees. 
            /// 
            void CarrierRotation(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg);
                
            /// @brief Rotates the carrier phase of a complex time domain signal.
            /// 
            /// 
            /// \image html CarrierPhaseRotate.png
            /// 
            /// @param i_ary    I signal array. This array will be modified.
            /// @param q_ary Q signal array. This array will be modified.
            /// @param phasedeg Rotation phase value in degrees. 
            /// 
            void CarrierRotation(FloatS1D& i_ary, FloatS1D& q_ary, FloatS phasedeg);
                
            /// @brief Computes the carrier frequency of an O-QPSK or MSK complex time domain signal
            /// 
            /// Computes the carrier frequency error of a complex OQPSK or MSK signal at baseband. The function will compute the carrier
            /// frequency error and correct the input signal for this error so that the signal is centered at 0Hz. The calculated frequency
            /// error is returned. 
            /// 
            /// @param cplxInOut Complex time domain signal containing a MSK/O-QPSK waveform
            /// @param sampleRate Sampling rate of the complex input signal
            /// @param OSR   Oversampling ratio of the signal. OSR is defined as sampleRate/symbolRate
            FloatS CarrierFrequencyRecoveryOQPSK(FloatS1D &cplxInOut, const FloatS &sampleRate, const UnsignedS &OSR);
                
            /// @brief Computes the carrier frequency of an 8DPSK or Pi/4DQPSK complex time domain signal
            /// 
            /// Computes the carrier frequency error of a complex 8DPSK or Pi/4DQPSK signal at baseband. The function will compute the carrier
            /// frequency error and correct the input signal for this error so that the signal is centered at 0Hz. The calculated frequency
            /// error is returned. 
            /// 
            /// @param cplxInOut Complex time domain signal containing a 8DPSK or Pi/4DQPSK waveform
            /// @param sampleRate Sampling rate of the complex input signal
            /// @param OSR   Oversampling ratio of the signal. OSR is defined as sampleRate/symbolRate
                
            FloatS CarrierFrequencyRecovery8DPSK(FloatS1D &cplxInOut, const FloatS &sampleRate, const UnsignedS &OSR);
                
                
                
            //Places a time skew between the real and imaginary arrays of a complex signal
            /// @brief Places a timing skew between I and Q arrays.
            /// 
            /// @param i_ary I signal array. This array remains fixed in time.
            /// @param q_ary Q signal array. This array will be modified and delayed by skew_seconds.
            /// @param sample_rate Sampling rate of the I and Q signal arrays
            /// @param skew_seconds Desired time skew appled between I and Q signal arrays. Time is defined in seconds
            void SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds);
           
            /// @brief Places a timing skew between I and Q arrays.
            /// 
            /// @param i_ary I signal array. This array remains fixed in time.
            /// @param q_ary Q signal array. This array will be modified and delayed by skew_seconds.
            /// @param sample_rate Sampling rate of the I and Q signal arrays
            /// @param skew_seconds Desired time skew appled between I and Q signal arrays. Time is defined in seconds
            void SkewIQ(const FloatS1D& i_ary, FloatS1D& q_ary, const FloatS& sample_rate, const FloatS& skew_seconds);
                
            //Compute the fractional part and integeral part of a float value
            /// @brief Computes the fractional and integral parts of a float value
            void IntFrac(const FloatS& value, FloatS& frac_val, IntS& int_val);
            /// @brief Computes the fractional and integral parts of a float value
            void IntFrac(const FloatM& value, FloatM& frac_val, IntM& int_val);
                
            //Shifts a time domain array in time
            void TimeDelay(FloatS1D& time_domain, const FloatS& sample_rate, const FloatS& delay_seconds);
            void TimeDelay(FloatM1D& time_domain, const FloatS& sample_rate, const FloatM& delay_seconds);
            void TimeDelay(FloatS1DRef time_domain, const FloatS& sample_rate, const FloatS& delay_seconds);
        
         
            /// @brief Interleaves I and Q arrays into a single complex array
            /// \image html InterleaveComplex.png
            /// 
            /// @param [in] i_ary    I signal array.
            /// @param [in] q_ary Q signal array. 
            /// @param [out] cplx_ary Output complex array
            /// 
            void InterleaveComplex(const FloatM1D& i_ary, const FloatM1D& q_ary, FloatM1D& cplx_ary);
            /// @brief Interleaves I and Q arrays into a single complex array
            /// \image html InterleaveComplex.png
            /// 
            /// @param [in] i_ary    I signal array.
            /// @param [in] q_ary Q signal array. 
            /// @param [out] cplx_ary Output complex array
            /// 
            void InterleaveComplex(const FloatS1D& i_ary, const FloatS1D& q_ary, FloatS1D& cplx_ary);
                
            /// @brief Separates a complex array into separate I and Q components
            /// 
            /// @param [in] cplx_ary Complex input array
            /// @param [out] i_ary I output array
            /// @param [out] q_ary Q output array
            void DeInterleaveComplex(const FloatM1D& cplx_ary, FloatM1D& i_ary, FloatM1D& q_ary);
                
            /// @brief Separates a complex array into separate I and Q components
            /// 
            /// @param [in] cplx_ary Complex input array
            /// @param [out] i_ary I output array
            /// @param [out] q_ary Q output array
            void DeInterleaveComplex(const FloatS1D& cplx_ary, FloatS1D& i_ary, FloatS1D& q_ary);
                
            //Shifts a complex FFT so that 0Hz is in the center
            /// @brief Rotates a complex Power/Mag FFT array such that 0Hz is shifted to the middle of the array 
            /// \image html FftShift.png
            /// 
            /// @param [in] in_ary Input spectrum array
            /// @param [out] out_ary Output shifted spectrum array
            void FftShift(const FloatM1D& in_ary, FloatM1D& out_ary);
            /// @brief Rotates a complex Power/Mag FFT array such that 0Hz is shifted to the middle of the array 
            /// \image html FftShift.png
            /// 
            /// @param [in] in_ary Input spectrum array
            /// @param [out] out_ary Output shifted spectrum array
            void FftShift(const FloatS1D& in_ary, FloatS1D& out_ary);
                
            //Input real time domain signal. Outputs complex time in quadrature
            /// @brief Computes the Hilbert transform on a real valued signal, producing a complex output signal
            /// 
            /// Example:
             /*!\code
            UnsignedS N = 8192;
            FloatS1D realArray(N);
            FloatS1D cplxArray(N*2);
            FloatS1D iArray(N);
            FloatS1D qArray(N);
            
            realArray = MATH.SineBin(N, FloatS(1.0), UnsignedS(5), FloatS(0.0));
            
            VSA.Math.HilbertTransform(realArray, cplxArray);
            VSA.Math.DeInterleaveComplex(cplxArray, iArray, qArray);
        
            VSAPlotter::PLOT.BasicLine("HilbertTest", "TimeReal", "real", realArray);
            VSAPlotter::PLOT.BasicLine("HilbertTest", "TimeCplx", "I", iArray);
            VSAPlotter::PLOT.BasicLine("HilbertTest", "TimeCplx", "Q", qArray);
     
            \endcode
            */
            /// \image html HilbertXform.png
            /// 
            /// @param [in] real_in Real signal array
            /// @param [out] cplx_out Complex output signal array. Format is interleaved I/Q (IQIQ...)
            /// 
               
            
            void HilbertTransform(const FloatM1D& real_in,FloatM1D& cplx_out);
            
            /// @brief Computes the Hilbert transform on a real valued signal, producing a complex output signal
            /// \image html HilbertXform.png
            /// 
            /// @param [in] real_in Real signal array
            /// @param [out] cplx_out Complex output signal array. Format is interleaved I/Q (IQIQ...)
            void HilbertTransform(const FloatS1D& real_in,FloatS1D& cplx_out);
                
            //Computes the magnitude envelope of a complex signal
            /// @brief Computes the envelope of a complex signal
            /// 
            /// @param cplx_in Input complex signal. Format is interleaved I/Q (IQIQI...)
            /// @param envelope_out Output signal containing the envelope of cplx_in. The envelope is defined as @f$\sqrt{(I)^2+(Q)^2}@f$.
            void Envelope(const FloatM1D& cplx_in, FloatM1D& envelope_out);
                 
                 
            /// @brief Computes the envelope of a complex signal
            /// 
            /// @param cplx_in Input complex signal. Format is interleaved I/Q (IQIQI...)
            /// @param envelope_out Output signal containing the envelope of cplx_in. The envelope is defined as @f$\sqrt{(I)^2+(Q)^2}@f$.
            void Envelope(const FloatS1D& cplx_in, FloatS1D& envelope_out);
                
            /// @brief Computes the envelope of a complex signal
            /// 
            /// @param i_in Input I array
            /// @param q_in Input Q array
            /// @param envelope_out Output signal containing the envelope of the input I and Q arrays. The envelope is defined as @f$\sqrt{(I)^2+(Q)^2}@f$.
            void Envelope(const FloatM1D& i_in, const FloatM1D& q_in, FloatM1D& envelope_out);
            
            /// @brief Computes the envelope of a complex signal
            /// 
            /// @param i_in Input I array
            /// @param q_in Input Q array
            /// @param envelope_out Output signal containing the envelope of the input I and Q arrays. The envelope is defined as @f$\sqrt{(I)^2+(Q)^2}@f$.
            void Envelope(const FloatS1D& i_in, const FloatS1D& q_in, FloatS1D& envelope_out);
                
            //Computes the magnitude envelope of a complex signal
            /// @brief Computes the power envelope of a complex signal
            /// 
            /// @param cplx_in Input complex signal. Format is interleaved I/Q (IQIQI...)
            /// @param envelope_out Output signal containing the envelope of cplx_in. The power envelope is defined as (I^2 + Q^2).
            void PowerEnvelope(const FloatM1D& cplx_in, FloatM1D& envelope_out);
                 
                 
            /// @brief Computes the power envelope of a complex signal
            /// 
            /// @param cplx_in Input complex signal. Format is interleaved I/Q (IQIQI...)
            /// @param envelope_out Output signal containing the envelope of cplx_in. The envelope is defined as (I^2 + Q^2).
            void PowerEnvelope(const FloatS1D& cplx_in, FloatS1D& envelope_out);
            
            /// @brief Computes the power envelope of a complex signal
            /// 
            /// @param i_in Input I array
            /// @param q_in Input Q array
            /// @param envelope_out Output signal containing the envelope of the input I and Q arrays. The envelope is defined as (I^2 + Q^2).
            void PowerEnvelope(const FloatM1D& i_in, const FloatM1D& q_in, FloatM1D& envelope_out);
        
            /// @brief Computes the Powerenvelope of a complex signal
            /// 
            /// @param i_in Input I array
            /// @param q_in Input Q array
            /// @param envelope_out Output signal containing the envelope of the input I and Q arrays. The envelope is defined as (I^2 + Q^2).
            void PowerEnvelope(const FloatS1D& i_in, const FloatS1D& q_in, FloatS1D& envelope_out);
              
            /// @brief Computes the unwrapped phase profile of a complex signal
            /// 
            /// @param cplx_in Input complex array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of unwrapped phases
            void PhaseProfile(const FloatM1D& cplx_in, PhaseFormatS format, FloatM1D& phase_out);
                
            /// @brief Computes the unwrapped phase profile of a complex signal
            /// 
            /// @param cplx_in Input complex array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of unwrapped phases
            void PhaseProfile(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out);
            
            /// @brief Computes the unwrapped phase profile of a complex signal
            /// 
            /// @param i_in Input "I" array
            /// @param q_in Input "Q" array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of unwrapped phases
            void PhaseProfile(const FloatM1D& i_in,const FloatM1D& q_in, PhaseFormatS format, FloatM1D& phase_out);
                
            /// @brief Computes the unwrapped phase profile of a complex signal
            /// 
            /// @param i_in Input "I" array
            /// @param q_in Input "Q" array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of unwrapped phases
            void PhaseProfile(const FloatS1D& i_in,const FloatS1D& q_in, PhaseFormatS format, FloatS1D& phase_out);
            
            //Computes the wrapped phase profile of a complex signal
            /// @brief Computes the bounded phase profile of a complex signal
            /// 
            /// @param cplx_in Input complex array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of wrapped phases
            void PhaseProfileWrapped(const FloatM1D& cplx_in, PhaseFormatS format, FloatM1D& phase_out);
    
            /// @brief Computes the bounded phase profile of a complex signal
            /// 
            /// @param cplx_in Input complex array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of wrapped phases
            void PhaseProfileWrapped(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out);
            
                
            /// @brief Computes the bounded phase profile of a complex signal
            /// 
            /// @param i_in Input "I" array
            /// @param q_in Input "Q" array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of wrapped phases       
            void PhaseProfileWrapped(const FloatM1D& i_in,const FloatM1D& q_in, PhaseFormatS format, FloatM1D& phase_out);
        
            /// @brief Computes the bounded phase profile of a complex signal
            /// 
            /// @param i_in Input "I" array
            /// @param q_in Input "Q" array
            /// @param format Phase format parameter 
            /// @param phase_out Output array of wrapped phases      
            void PhaseProfileWrapped(const FloatS1D& i_in,const FloatS1D& q_in, PhaseFormatS format, FloatS1D& phase_out);
    
            //Computes the Peak-To-Average power ratio of a complex signal in dB 
            /// @brief Computes the peak-to-average ratio of a complex signal
            void PeakToAverage(const FloatM1D& i_in, const FloatM1D& q_in, FloatM& peak_to_average_db);
            
            /// @brief Computes the peak-to-average ratio of a complex signal
            void PeakToAverage(const FloatS1D& i_in, const FloatS1D& q_in, FloatS& peak_to_average_db);
                
            /// @brief Computes the peak-to-average ratio of a complex signal
            void PeakToAverage(const FloatS1D& cplx_in, FloatS& peak_to_average_db);
                
            /// @brief Computes the peak-to-average ratio of a complex signal
            void PeakToAverage(const FloatM1D& cplx_in, FloatM& peak_to_average_db);
                
             FloatS ComputeWaveformDutyCycle(const FloatS1D &cplxTimeDomain, const FloatS &sampleRate, const FloatS &smoothingPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
             FloatS ComputeWaveformDutyCycle(const FloatS1D &iArray,const FloatS1D &qArray, const FloatS &sampleRate, const FloatS &smoothingPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
             FloatS ComputeEnvelopeDutyCycle(const FloatS1D &envelope, const FloatS &sampleRate, const FloatS &smoothingPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
             FloatM ComputeEnvelopeDutyCycle(const FloatM1D &envelope, const FloatS &sampleRate, const FloatS &smoothingPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
            
            /// @brief Computes frequency vs time of a complex signal
            /// 
            /// @param [in] cplx_in Interleaved complex input sigal
            /// @param [in] sample_rate Sampling rate of the complex input signal
            /// @param [out] fvt_out Output frequency vs time array. Size will be size of cplx_in/2 -1; 
            void FrequencyVsTime(const FloatS1D& cplx_in, const FloatS& sample_rate, FloatS1D& fvt_out);
            
            /// @brief Computes frequency vs time of a complex signal
            /// 
            /// @param [in] cplx_in Interleaved complex input sigal
            /// @param [in] sample_rate Sampling rate of the complex input signal
            /// @param [out] fvt_out Output frequency vs time array. Size will be size of cplx_in/2 -1; 
            void FrequencyVsTime(const FloatM1D& cplx_in, const FloatS& sample_rate, FloatM1D& fvt_out);
            
            /// @brief Generate a single tone amplitude modulated signal with defined modulation depth and tone bin
            IntS GenerateAM(const UnsignedS& tone_bin, const FloatS& percent_modulation, FloatS1D& cplx_out);
            /// @brief Generate a single tone frequency modulated signal with defined tone frequency and deviation in Hz
            IntS GenerateFM(const FloatS& tone_freq, const FloatS& sample_rate, const FloatS& deviation_hz, FloatS1D& cplx_out);
            
            /// @brief Generate a linear FM chirp
            /// 
            /// Generates a frequency modulated waveform whereby the modulating signal is a linear ramp. The modulating signal sweeps in the direction of
            /// increasing frequency and then ramps downwards in the direction of decreasing frequency. This produces a FM signal which is continuous in the 
            /// time domain. The resulting FM modulated signal will linearly sweep frequency between fStartHz frequency and fStopHz frequency.
            /// 
            /// fStartHz and fStopHz parameters must be constrained to within the nyquist bandwidth of the specified sampleRate. If the specified fStartHz or fStopHz exceed
            /// nyquist, the waveform bandwidth will be truncated to nyquist. 
            /// 
            /// To maintain continuity in the time domain, fStartHz and fStopHz will be rounded as needed so that they are integer multiples of the waveform 
            /// fourier frequency, which is specified by the chirpDurationSeconds parameter. 
            /// 
            /// chirpDurationSeconds defines the length of the time domain signal. This will be rounded such that the waveform duration will be an integer
            /// multiple of the sample rate period and so that the number of waveform samples include factors of 2, 3, 5 and 7 only. 
            BasicRfWaveform GenerateFMChirp(const FloatS& chirpDurationSeconds,  const FloatS &fStartHz, const FloatS &fStopHz, const FloatS &sampleRate);
    
        
            void CosSin(const FloatS1D& in_ary, FloatS1D& cplx_out);
            void CosSin(const FloatM1D& in_ary, FloatM1D& cplx_out);
        
       
            /// @brief Integrate a signal
            void Integrate( const FloatS1D& in_wave, FloatS1D& out_wave); 
            
            /// @brief Integrate a signal
            void Integrate( const FloatM1D& in_wave, FloatM1D& out_wave);  
            
            /// @brief Differentiates a signal
            /// 
            /// @param [in] in_ary Input signal array
            /// @param [out] out_ary Output array. This array will be re-sized to sizeof(in_ary)-1 if the periodic parameter is false, otherwise this array will be dimensioned to sizeof(in_ary)
            /// @param [in] periodic Optional input indicating if the input signal is periodic. If true the calculation will wrap around to the beginning of the input array, otherwise the calculation stops at the last sample of the input. 
            void Differentiate(FloatS1D &in_ary, FloatS1D& out_ary,const BoolS &periodic = false);
            
            /// @brief Differentiates a signal
            /// 
            /// @param [in] in_ary Input signal array
            /// @param [out] out_ary Output array. This array will be re-sized to sizeof(in_ary)-1 if the periodic parameter is false, otherwise this array will be dimensioned to sizeof(in_ary)
            /// @param [in] periodic Optional input indicating if the input signal is periodic. If true the calculation will wrap around to the beginning of the input array, otherwise the calculation stops at the last sample of the input. 
            void Differentiate(FloatM1D &in_ary, FloatM1D& out_ary,const BoolS &periodic = false);
            
            /// @brief Computes the CCDF curve of a waveform
            /// 
            /// Calculates the complimentary cumulative distribution function (CCDF) of a baseband waveform, returning the CCDF curve 
            /// as an interleaved single dimension array. Even elements of the resulting array represent power in dB relative to the average power
            /// of the waveform envelope. Odd elements of the array represent the percentage of time that the envelope is at or above 
            /// the power specified in the preceeding even array element. 
            /// 
            /// @param [in] iAry Input in-phase signal array. Must have the same length as qAry
            /// @param [in] qAry Input quadrature signal array. Must have the same length as iAry
            /// @param [out] ccdfCurve Interleaved output CCDF curve. This array must be 2x the length of qAry and will be resized if required.
            /// 
            void CcdfCurve(FloatS1D &iAry, FloatS1D &qAry, FloatS1D &ccdfCurve);
            
            /// @brief Returns the power above average envelope power at the requested percentages from the CCDF curve
            /// 
            /// @param [in] iAry Input in-phase signal array. Must have the same length as qAry
            /// @param [in] qAry Input quadrature signal array. Must have the same length as iAry 
            /// @param [in] requestedPercentages Percentage values at which to evaluate the CCDF curve
            /// @param [out] powerAboveAverage dB values relative to average envelope power at the requested percentage values of the CCDF curve
            /// 
            void CcdfValue(FloatS1D &iAry, FloatS1D &qAry, const FloatS1D &requestedPercentages, FloatS1D &powerAboveAverage);
            
            /// @brief Sort values in an array
            void Sort(FloatS1D &array, const SortOrder &order = SORT_ASCENDING);
            
            /// @brief Sort values in an array
            void Sort(IntS1D &array, const SortOrder &order = SORT_ASCENDING);
            
            /// @brief Sort values in an array
            void Sort(UnsignedS1D &array, const SortOrder &order = SORT_ASCENDING);
     
            /// @brief Returns true if a number is a power of two, false otherwise
            bool IsPowerOfTwo(const unsigned& value);
            
            /// @brief Computes prime factors
            void PrimeFactorization(const UnsignedS &value, UnsignedS1D &factors);
            
            /// @brief Product of array elements
            FloatS Product(const FloatS1D &array);
            
            /// @brief Product of array elements
            FloatM Product(const FloatM1D &array);
            
            /// @brief Product of array elements
            UnsignedS Product(const UnsignedS1D &array);
            
            /// @brief Product of array elements
            UnsignedM Product(const UnsignedM1D &array);
            
            /// @brief Product of array elements
            IntS Product(const IntS1D &array);
            
            /// @brief Product of array elements
            IntM Product(const IntM1D &array);
          
            /// @brief Returns the closest array size which provides optimized FFT execution time
            /// 
            /// @param value Desired array size for FFT computation. 
            /// @param allowLargerSize If true allows the calculation to increase the size, otherwise the resulting size is <=value
            /// 
            /// @return Returns an optimized size which is close to the input argument value
            UnsignedS FindFftSize(const UnsignedS &value, const BoolS &allowLargerSize=true);
            
             /// @brief Returns the closest array size which provides optimized FFT execution time, excluding factors of 3
            /// 
            /// @param value Desired array size for FFT computation. 
            /// @param allowLargerSize If true allows the calculation to increase the size, otherwise the resulting size is <=value
            /// 
            /// @return Returns an optimized size which is close to the input argument value       
            UnsignedS FindFftSizeExclude3(const UnsignedS &value, const BoolS &allowLargerSize=true);
    
            /// @brief Returns the closest array size which provides optimized FFT execution time, excluding factors of 5
            /// 
            /// @param value Desired array size for FFT computation. 
            /// @param allowLargerSize If true allows the calculation to increase the size, otherwise the resulting size is <=value
            /// 
            /// @return Returns an optimized size which is close to the input argument value       
            UnsignedS FindFftSizeExclude5(const UnsignedS &value, const BoolS &allowLargerSize=true);
    
            
            /// @brief Verify if an array size is optimized for FFT execution speed
            /// 
            /// @param value Unsigned value to check
            BoolS IsGoodFftSize(const UnsignedS &value);
            
            /// @brief Calculates the interpolation and decimation ratios required to resample a signal
            /// 
            /// @param [in] startSampleRate Sample rate of the original signal
            /// @param [in] desiredSampleRate Desired sample rate after resampling
            /// @param [out] upsampleRatio Require interpolation ratio
            /// @param [out] downsampleRatio Required decimation ratio
            /// 
            /// See also UTL::APPS::IsGoodFftSize 
            /// UTL::APPS::PrimeFactorization
            void ResamplingRatio(const FloatS &startSampleRate, const FloatS &desiredSampleRate, UnsignedS &upsampleRatio, UnsignedS &downsampleRatio);
            
            SamplingParametersS CalculateUndersamplingParams(const FloatS &basebandPeriod, const FloatS &desiredBandwidth, const FloatS &desiredIf, const FloatS &maxFs);
            
            void BuildCosineFilterFreqResponse(const CosFilterTypeS& type, const FloatS &fRolloffStart, const FloatS &beta, const FloatS &sampleRate, FloatS1D &filterMagArrayOut);
            
            /// @brief Generate the impulse response of a raised cosine or root raised cosine low pass filter
            void BuildCosineFilter(const CosFilterTypeS& type, const UnsignedS& osr, const FloatS& alpha_beta, FloatS1D& filter_taps);
            
            /// @brief Generate the impulse response of a raised cosine or root raised cosine low pass filter
            void BuildCosineFilter(const CosFilterTypeS& type, const FloatS& osr, const FloatS& alpha_beta, FloatS1D& filter_taps);
            // void BuildBandlimitFilter(const UnsignedS& FCutBin, const FloatS& alpha_beta, 
           
            // void BuildSmoothingFilter(const SmoothingFilterTypeS &type, const UnsignedS& width, FloatS1D& filterTaps);
           
            void GaussianImpulse(const FloatS &btProd, const FloatS &samplingRate,const FloatS &oversamplingRatio, FloatS1D &filterCoefficients);
           
            void GaussianWindow(const FloatS &sigma, FloatS1D &windowArray);
            
            /// @brief Gerates a window function useful for controlling the rising and falling power envelope of a waveform
            /// 
            /// \image html PowerRamp.png
            /// 
            /// @param totalWindowSamples Number of samples which defines the total length of the window
            /// @param powerRampSamples Number of samples over which the power ramp is applied at the beginning and end of the window array
            /// @param function Defines the function utilized to generate the power ramp. See also  ::BurstTaperFunction
            /// @param outputWindow Output array containing the window array. This array will be resized to totalWindowSamples if required. 
            void BuildBurstTaperWindow(const UnsignedS &totalWindowSamples, const UnsignedS &powerRampSamples, const BurstTaperFunction &function, FloatS1D &outputWindow);
            
            /// @brief Gerates a window function useful for controlling the rising and falling power envelope of a waveform
            /// 
            /// \image html PowerRamp.png
            /// 
            /// @param totalWindowSamples Number of samples which defines the total length of the window
            /// @param powerRampSamples Number of samples over which the power ramp is applied at the beginning and end of the window array
            /// @param function Defines the function utilized to generate the power ramp. See also  ::BurstTaperFunction
            /// @param outputWindow Output array containing the window array. This array will be resized to totalWindowSamples if required. 
            void BuildBurstTaperWindow(const UnsignedS &totalWindowSamples, const UnsignedS &powerRampSamples, const BurstTaperFunction &function, FloatM1D &outputWindow);
            
            
            void BuildGDemodReferences(const FloatS1D &ichips, const FloatS1D &qchips,const FloatS &chipRate, const UnsignedS &oversampling, const FloatS &ifFreq, const FloatS &filterAlpha, const StringS &baseName); 
            
            
            
            /// @brief Generates an array of gaussian noise with specified mean and standard deviation
            /// 
            /// @param mean Mean value of the generated noise array
            /// @param sigma Standard deviation of the generated noise array
            /// @param noise_array Output array of gaussian noise with defined mean and sigma
            void GaussianNoise(const FloatS& mean, const FloatS& sigma, FloatS1D& noise_array);
            
            /// @brief Generates an array of gaussian noise with specified mean and standard deviation
            /// 
            /// @param mean Mean value of the generated noise array
            /// @param sigma Standard deviation of the generated noise array
            /// @param noise_array Output array of gaussian noise with defined mean and sigma
            void GaussianNoise(const FloatM& mean, const FloatM& sigma, FloatM1D& noise_array);
            
            void Quantize(const FloatS1D &inputArray, const IntS &numBits, FloatS1D &outputArray);
            void Quantize(const FloatM1D &inputArray, const IntS &numBits, FloatM1D &outputArray);
    
            
            /// @brief Add a noise impairment to a complex signal
            void NoiseImpairment(const FloatS& CNRdB, FloatM1D &iArray, FloatM1D &qArray);
            
            /// @brief Add a noise impairment to a complex signal
            void NoiseImpairment(const FloatS& CNRdB, FloatS1D &iArray, FloatS1D &qArray);
            
            /// @brief Computes the occupied bandwidth of a real time domain signal
            IntS OccupiedBandwidthReal(const FloatS1D& real_in, const FloatS& sample_rate, const FloatS &total_power_bw, const FloatS& pct_bw, FloatS1D& results);
           
            /// @brief Computes the occupied bandwidth of a real time domain signal
            IntS OccupiedBandwidthReal(const FloatM1D& real_in, const FloatS& sample_rate, const FloatS &total_power_bw, const FloatS& pct_bw, FloatM1D& results);
            
            /// @brief Computes the occupied bandwidth of a complex time domain signal
            IntS OccupiedBandwidthComplex(const FloatS1D& cplx_in, const FloatS& sample_rate, const FloatS& total_power_bw, const FloatS& pct_bw, FloatS1D& results); //Results are 3 elements
            
            /// @brief Computes the occupied bandwidth of a complex time domain signal
            IntS OccupiedBandwidthComplex(const FloatM1D& cplx_in, const FloatS& sample_rate, const FloatS& total_power_bw, const FloatS& pct_bw, FloatM1D& results); //Results are 3 elements
            
            //Amplitude is RMS, Accepts REAL waveform. 
            /// @brief Measures the frequency and amplitude of the largest spectral line present in a real time domain array
            /// 
            /// @param time_array Input array of real time domain data
            /// @param sample_rate Sampling rate of the input time domain array, specified in Hz
            /// @param freq_amplitude Two element output array containing the frequency of the largest spectral component in element 0 and the RMS magnitude in element 1
            void MeasureFrequency(const FloatS1D& time_array, const FloatS& sample_rate, FloatS1D& freq_amplitude);
            
               //Amplitude is RMS, Accepts REAL waveform. 
            /// @brief Measures the frequency and amplitude of the largest spectral line present in a complex time domain array
            /// 
            /// @param cplxTime Input array of complex time domain data
            /// @param sampleRate Sampling rate of the input time domain array, specified in Hz
            /// @param freqAmplitude Two element output array containing the frequency of the largest spectral component in element 0 and the RMS magnitude in element 1
            void MeasureFrequencyComplex(const FloatS1D& cplxTime, const FloatS& sampleRate, FloatS1D &freqAmplitude);
            
            //Fits a sine to a waveform
            /// @brief Fits a sine to a waveform
            void BestFitSine(const FloatS1D& time_array, const FloatS &sample_rate, FloatS1D& fit_array );
    
            BoolS SineGlitch(const FloatS1D& time_array, const FloatS &sample_rate, const FloatS &threshold, UnsignedS &glitch_sample);
           
            /// @brief Computes the peak location and magnitude based on a parabolic fit to three magnitude points. 
            /// 
            /// This function is useful for interpolating spectral peaks. The three input parameters represent the
            /// spectral MAGNITUDE of bins surrounding a local extreme within the spectra. ParabolInterpResultsM is a structure
            /// of results containing the location of the interpolation peak (in bins relative to the local extreme), the interpolated
            /// magnitude of the interpolated peak and a parameter representing the curvature of the fitted parabola. High curvature values
            /// indicate that the interpolated peak is more likely to be a spectral representation of a sinusoid, where low values indicate peaks
            /// within noise or modulated signals. 
            /// 
            /// @param magAtPeakMinusOne Magnitude value of the signal in the local extreme location minus one bin. 
            /// @param magAtPeak         Magnitude value of the signal at the local extreme location.
            /// @param magAtPeakPlusOne  Magnitude value of the signal at the local extreme location plus one bin.
            /// @return ParabolInterpResultsM Results structure containing the interpolated peak location, peak value and level of curve in the fitted parabol. 
            ParabolInterpResultsM ParabolicPeakInterpolation(const FloatM &magAtPeakMinusOne, const FloatM &magAtPeak, const FloatM &magAtPeakPlusOne);
            
            /// @brief Computes the peak location and magnitude based on a parabolic fit to three magnitude points. 
            /// 
            /// This function is useful for interpolating spectral peaks. The three input parameters represent the
            /// spectral MAGNITUDE of bins surrounding a local extreme within the spectra. ParabolInterpResultsS is a structure
            /// of results containing the location of the interpolation peak (in bins relative to the local extreme), the interpolated
            /// magnitude of the interpolated peak and a parameter representing the curvature of the fitted parabola. High curvature values
            /// indicate that the interpolated peak is more likely to be a spectral representation of a sinusoid, where low values indicate peaks
            /// within noise or modulated signals. 
            /// 
            /// @param magAtPeakMinusOne Magnitude value of the signal in the local extreme location minus one bin. 
            /// @param magAtPeak         Magnitude value of the signal at the local extreme location.
            /// @param magAtPeakPlusOne  Magnitude value of the signal at the local extreme location plus one bin.
            /// @return ParabolInterpResultsS Results structure containing the interpolated peak location, peak value and level of curve in the fitted parabol. 
            ParabolInterpResultsS ParabolicPeakInterpolation(const FloatS &magAtPeakMinusOne, const FloatS &magAtPeak, const FloatS &magAtPeakPlusOne);
           
            //Fitting functions
            void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept );
            void LeastSquaresFit (const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept);
            void LeastSquaresFit (const FloatM1D &y_values, const FloatM1D &x_values, FloatM &slope, FloatM &intercept);
        
            /// @brief Fits a polynomial to the provided input dataset using least-squares method and returns the polynomial coefficients.
            /// 
            /// A polynomial of order (number of coefficients - 1) is fit to the provided data forming an overdetermined linear system of equations. The exact solution 
            /// to the system of equations is computed by Gaussian elimination and returns the polynomial coefficients that minimizes the least mean square errors (norm-2).
            /// NOTE: the number of x-y pairs in the dataset must be greater or, at least equal to the number of coefficients. 
            /// NOTE: a pair containing zeros will results in numerical instability and another fitting method must be used. 
            /// NOTE: This method only produces polynomials that have all orders up to the requested order, i.e., it does
            /// not produce cross-terms coefficients, neither it allows the user to pick coefficients for specific orders.
            /// 
            /// Example of a 3rd order polynomial: y = a + (b * x) + (c * x^2) + (d * x^3)
            /// Coefficients are returned in the following order: [a, b, c, d]
            /// 
            /// @param [in] yValues Vector containing Y values.
            /// @param [in] xValues Vector containing X values.
            /// @param [in] numCoeffs Number of polynomial coefficients (polynomial order + 1).
            /// @param [out] coefficients Vector containing coefficients values.
            void PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients);
            
            /// @brief Fits a polynomial to the provided input dataset using least-squares method and returns the polynomial coefficients.
            /// 
            /// A polynomial of order (number of coefficients - 1) is fit to the provided data forming an overdetermined linear system of equations. The exact solution 
            /// to the system of equations is computed by Gaussian elimination and returns the polynomial coefficients that minimizes the least mean square errors (norm-2).
            /// NOTE: the number of x-y pairs in the dataset must be greater or, at least equal to the number of coefficients. 
            /// NOTE: a pair containing zeros will results in numerical instability and another fitting method must be used. 
            /// NOTE: This method only produces polynomials that have all orders up to the requested order, i.e., it does
            /// not produce cross-terms coefficients, neither it allows the user to pick coefficients for specific orders.
            /// 
            /// Example of a 3rd order polynomial: y = a + (b * x) + (c * x^2) + (d * x^3)
            /// Coefficients are returned in the following order: [a, b, c, d]
            /// 
            /// @param [in] yValues Vector containing Y values.
            /// @param [in] xValues Vector containing X values.
            /// @param [in] numCoeffs Number of polynomial coefficients (polynomial order + 1).
            /// @param [out] coefficients Vector containing coefficients values.
            void PolyFit(const FloatS1D &yValues, const FloatS1D &xValues, const UnsignedS &numCoeffs, FloatS1D &coefficients);
            
            /// @brief Fits a polynomial to the provided input dataset using least-squares method and returns the polynomial coefficients.
            /// 
            /// A polynomial of order (number of coefficients - 1) is fit to the provided data forming an overdetermined linear system of equations. The exact solution 
            /// to the system of equations is computed by Gaussian elimination and returns the polynomial coefficients that minimizes the least mean square errors (norm-2).
            /// NOTE: the number of x-y pairs in the dataset must be greater or, at least equal to the number of coefficients. 
            /// NOTE: a pair containing zeros will results in numerical instability and another fitting method must be used. 
            /// NOTE: This method only produces polynomials that have all orders up to the requested order, i.e., it does
            /// not produce cross-terms coefficients, neither it allows the user to pick coefficients for specific orders.
            /// 
            /// Example of a 3rd order polynomial: y = a + (b * x) + (c * x^2) + (d * x^3)
            /// Coefficients are returned in the following order: [a, b, c, d]
            /// 
            /// @param [in] yValues Vector containing Y values.
            /// @param [in] xValues Vector containing X values.
            /// @param [in] numCoeffs Number of polynomial coefficients (polynomial order + 1).
            /// @param [out] coefficients Vector containing coefficients values.
            void PolyFit(const FloatM1D &yValues, const FloatM1D &xValues, const UnsignedS &numCoeffs, FloatM1D &coefficients);
                
            double PolyValue(const std::vector<double> &coefficients, const double &xValue);
            
            void ComplexSpectrumLogdBc(const FloatM1D& cplx_in, FloatM1D& spectrum_out);
             
            /// @brief Downconvert a signal to baseband and apply a decimation filter
            void  DigitalDownconversion(const FloatM1D& real_in, const FloatS& sample_rate, const FloatM& carrier_freq, const UnsignedS &deciRatio, FloatM1D& i_out, FloatM1D& q_out);
            
            /// @brief Downconvert a signal to baseband and apply a decimation filter
            void  DigitalDownconversion(const FloatS1D& real_in, const FloatS& sample_rate, const FloatS& carrier_freq, const UnsignedS &deciRatio, FloatS1D& i_out, FloatS1D& q_out);
           
            void SpectrumShiftToBaseband(const FloatS1D &realIn, const FloatS& sampleRate, const FloatS& carrier_freq, FloatS1D &cplxOut);
            
            
            void  Correlate(const FloatS1D &patternArray, const FloatS1D &searchArray, FloatS1D &correlArray);
            void  Correlate(const FloatS1D &patternArray, const FloatM1D &searchArray, FloatM1D &correlArray);
            void  CorrelateCplx(const FloatS1D &patternArray, const FloatS1D &searchArray, FloatS1D &correlArray);
    
            /// @brief Modulate a signal onto a carrier
            void ModulateOntoCarrier(const FloatM1D& iArray, const FloatM1D& qArray,  const FloatM& sample_rate, const FloatM& carrier_freq, FloatM1D& realOut);
            
            /// @brief Modulate a signal onto a carrier
            void ModulateOntoCarrier(const FloatS1D& iArray, const FloatS1D& qArray,  const FloatS& sample_rate, const FloatS& carrier_freq, FloatS1D& realOut);
           
            void FrequencyCorrect(  FloatM1D& cplxArray, const FloatM &sampleRate, const FloatM &frequencyError);
            void FrequencyCorrect(  FloatS1D& cplxArray, const FloatS &sampleRate, const FloatS &frequencyError);
             
            BasicRfWaveform TwoTone(const FloatS &toneSpacing, const FloatS &offsetFrequency = 0.0, const FloatS &maxFs = 105e6);
           
            //Assumes signal is at baseband
            void OQpskDemodulation(const FloatS1D& cplx_in, const FloatS& sample_rate,const FloatS& chip_rate, FloatS& evm, const BoolS& debug);
          
            void HalfSineFilter(const FloatS &sample_rate, const UnsignedS &oversample_ratio, FloatS1D &half_sine_out);
            
            FloatS ModuloPhaseDeg (FloatS &phase);    
            void  GenerateMultitone (FloatS1D &timeDomain, IntS1D &toneBins, const BoolS &enableSinXCorrection = BoolS(false), const FloatS &phaseOffsetDegrees = FloatS(0.0));
            
            void GeneratePRBS(const IntS &seqLen2n,   IntS1D &dataSequenceOut);
            IntS BitsToInt(IntS1D &dataBits);
            void MapQam(IntS1D &dataBitsIn, const IntS &numStates, IntS1D &cplxOut);


            //Byteswapper functions
            float           byteswapper_float(float data);
            double          byteswapper_double(double data);
            unsigned long   byteswapper_ulong(unsigned long data);
            unsigned short  byteswapper_ushort(unsigned short data);
            
            
            //Functions for converting from strings
            int string_to_int(const char *string_val);
            int string_to_int(const std::string &string_val);
            
            long int string_to_long_int(const char *string_val);
            unsigned string_to_unsigned(const char *string_val);
            unsigned long string_to_unsigned_long(const char *string_val);
    
            double   string_to_double( const char *string_val);
     
            std::string double_to_string(const double &value);
            std::string float_to_string(const float &value);
            std::string int_to_string(const int &value);
            std::string unsigned_to_string(const unsigned &value);
            
            std::vector<std::string> split_string(const std::string &st );
            std::vector<std::string> split_csv_string(const std::string &st );
            void RemoveSpecialChars(std::string &datastring);
            
            void ResequenceTimeDomain(FloatM1D &timeDomainIn, FloatM1D &timeDomainOut, const UnsignedS &SamplingRatio, const UnsignedS &offsetStart = 0);
            
            void signalAlignment(const FloatM1D &reference, const FloatM1D &capture, FloatS sampleRate, FloatM1D &outputCaptureAligned, bool debugFlag=false);
            void signalAlignment(const FloatM1D &reference, const FloatM1D &capture, FloatS sampleRate, FloatS alignmentBandwidth, FloatM1D &outputCapture, bool debugFlag=false);
            void signalAlignmentSliced(const FloatM1D &reference, const FloatM1D &capture, IntS startSample, IntS stopSample, FloatS sampleRate, FloatM1D &outputCaptureAligned, bool debugFlag=false);
            void signalAlignmentSliced(const FloatM1D &reference, const FloatM1D &capture, IntS startSample, IntS stopSample, FloatS sampleRate, FloatS alignmentBandwidth, FloatM1D &outputCaptureAligned, bool debugFlag=false);
    
         private:
            void BuildFilters();
            FloatS1D HalfBandFilter1;
            
            FloatS MD_PI;
            FloatS MD_TWO_PI;
            
            std::map<unsigned, unsigned> m_FftSizeMap;
            
            //Used By CCDF
            unsigned long FindTargetIndex(double *y, unsigned long nelm, const double &targetValue);
            void PrintCcdfTable(double *x, double *y, unsigned long nelm);
            void CcdfCalc(double* i_wave, double* q_wave, unsigned long nelm, double *x, double *y);
        };
         
        extern ModDemodMath MD_MATH;

    }; // namespace APPS
};     // namespace UTL

#endif
