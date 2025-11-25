///////////////////////////////////////////////////////////////////
//Name:          ModDemodMath.h
//Purpose:       Modulation/Demodulation Math Support Functions
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 17, 2011   Created
///////////////////////////////////////////////////////////////////

#ifndef _MOD_DEMOD_MATH_H_
#define _MOD_DEMOD_MATH_H_

#include "Unison.h"
#include <string>
#include <vector>

#include "PlotWrapper.h"

#define MD_STS_OK 0
#define MD_FILE_READ_ERROR -1

#define OBW_NOT_COMPLEX -1
#define OBW_CAPTURE_BW_TOO_NARROW -2

#define MD_GENERIC_ERROR -1

//TODO:: Need littleendiansingle
enum FileBinaryFormat{BigEndianSingle=0, LittleEndianSingle, BigEndianDouble, LittleEndianDouble, Ascii};

enum PhaseFormat{PHASE_DEG, PHASE_RAD};
typedef EnumS<PhaseFormat>   PhaseFormatS;

enum CosFilterType{FILTER_RC, FILTER_RRC};
typedef EnumS<CosFilterType> CosFilterTypeS;


class ModDemodMath   
{
    public:
    
        ModDemodMath();
        ~ModDemodMath();
        
        int GetFloatArray(StringS file_path, FileBinaryFormat data_format, FloatS1D& data);
        int WriteFloatArray(const StringS& file_path, const FileBinaryFormat& data_format, const FloatS1D& data);
        
        void NormalizeToRss(FloatS1D& i_ary, FloatS1D& q_ary);
        IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
        
    
    
        //Modifies the quadrature phsae of a complex time domain signal
        void QuadraturePhaseCorrection(FloatS1D& i_ary, FloatS1D& q_ary,  FloatS phasedeg);
        
        //Places a DC phase rotation to a complex time domain signal
        void InterleaveComplex(const FloatS1D& i_ary, const FloatS1D& q_ary, FloatS1D& cplx_ary);

        void DeInterleaveComplex(const FloatS1D& cplx_ary, FloatS1D& i_ary, FloatS1D& q_ary);
        //Input real time domain signal. Outputs complex time in quadrature
        void Envelope(const FloatS1D& cplx_in, FloatS1D& envelope_out);
        //Computes the unwrapped phase profile of a complex signal
        void PhaseProfile(const FloatM1D& cplx_in, PhaseFormatS format, FloatM1D& phase_out);
        void PhaseProfile(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out);
        void PhaseProfile(const FloatM1D& i_in,const FloatM1D& q_in, PhaseFormatS format, FloatM1D& phase_out);
        void PhaseProfile(const FloatS1D& i_in,const FloatS1D& q_in, PhaseFormatS format, FloatS1D& phase_out);
    //MTONE stuff
     //Burst_generator (burst duration, duty cycle, edge tapering)
        bool IsPowerOfTwo(const unsigned& value);
        // void BuildBandlimitFilter(const UnsignedS& FCutBin, const FloatS& alpha_beta, 
        
        void GaussianNoise(const FloatS& mean, const FloatS& sigma, FloatS1D& noise_array);
       
        //Fitting functions
        void LeastSquaresFit (const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept);
        double PolyValue(const std::vector<double> &coefficients, const double &xValue);
      


        //Byteswapper functions
        float           byteswapper_float(float data);
        double          byteswapper_double(double data);
        
        //Functions for converting from strings
        int string_to_int(const std::string &string_val);
        
        long int string_to_long_int(const char *string_val);
        std::vector<std::string> split_pn(const std::string &st );
       
     private:
        FloatS1D HalfBandFilter1;
    
        
        FloatS MD_PI;
        FloatS MD_TWO_PI;
        
        
       
        

};
extern ModDemodMath MD_MATH;
#endif

