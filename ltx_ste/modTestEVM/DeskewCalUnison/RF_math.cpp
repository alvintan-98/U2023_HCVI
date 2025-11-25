#include <Unison.h>
#include <RF_math.h>
#include <fstream>
#include <sstream>

RFMATH RF_MATH;

//private functions and variables used by class members:
static FloatS RFMATH_PI = MATH.Rad(FloatS(180.0));

static void     Float_ary_to_FloatS1D(float   *fl_vector, FloatS1D &sv_vector,  int size);
static void     FloatS1D_to_float_ary(FloatS1D sv_vector, float   *fl_vector,  int size);

static void     Scale_waveforms_for_max_peak_float (float * I_array_fl, float * Q_array_fl, int size, ScalePeakS scale_peak, bool xsinx_on_off);
static void     Scale_waveforms_for_max_peak_S1D   (FloatS1D &I_array, FloatS1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off);
static void     Scale_waveforms_for_max_peak_M1D   (FloatM1D &I_array, FloatM1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off);

static void     Normalize_to_rss_float (float    *array_1_fl, float    *array_2_fl, int size);
//void     Normalize_to_rss       (BasicVar &array_1,    BasicVar &array_2);
static void     Normalize_to_rss_S1D (FloatS1D &array_1,    FloatS1D &array_2); 
static void     Normalize_to_rss_M1D (FloatM1D &array_1,    FloatM1D &array_2); 

static void     Normalize_to_maximum_S1D (FloatS1D &array_1,    FloatS1D &array_2); 
static void     Normalize_to_maximum_M1D (FloatM1D &array_1,    FloatM1D &array_2); 
static void     Normalize_to_maximum_float (float    *array_1_fl, float    *array_2_fl, int size);

static BoolS    Get_array_binary_legacy (StringS file_pathname, FloatS1D &f_ary); 
static BoolS    Get_array_binary (StringS file_pathname, FloatS1D &f_ary);
static void     File_array_binary(StringS file_pathname, FloatS1D f_ary);
static void     File_array_ascii (StringS file_pathname, FloatS1D f_ary);
static void     Get_array_ascii  (StringS file_pathname, FloatS1D &f_ary);

static FloatS1D Polar_add_S1D (FloatS1D Polar_vector1, FloatS1D Polar_vector2);
static FloatM1D Polar_add_M1D (FloatM1D Polar_vector1, FloatM1D Polar_vector2);
static void     Polar_add_float (float *  Polar_vector1, float *  Polar_vector2, float *  Polar_sum, int size);

static FloatS1D   Cross_spectrum_S1D (FloatS1D td_array1, FloatS1D td_array2);
static FloatM1D   Cross_spectrum_M1D (FloatM1D td_array1, FloatM1D td_array2);
static void       Cross_spectrum_float (float *  td_array1, float *  td_array2, float * cross_spec, int size);

static void    Modulate_onto_carrier_S1D (FloatS1D i_ary, FloatS1D q_ary, FloatS1D &out_ary, IntS carrier_bin, FloatS phase_offset_deg);
static void    Modulate_onto_carrier_M1D (FloatM1D i_ary, FloatM1D q_ary, FloatM1D &out_ary, IntM carrier_bin, FloatM phase_offset_deg);
static void    Modulate_onto_carrier_float (float *  i_ary, float *  q_ary, float *   out_ary, int size, int  carrier_bin, float  phase_offset_deg);

static void       Convert_to_dBm_float (float *  td_array, int size, float * spectrum);
//void       Convert_to_dBm       (BasicVar td_array, BasicVar &spectrum); 
static FloatS1D   Convert_to_dBm_S1D (FloatS1D td_array); 
static FloatM1D   Convert_to_dBm_M1D (FloatM1D td_array); 

static FloatS     Find_waveform_crest_factor_S(FloatS1D in_ary);
static FloatM     Find_waveform_crest_factor_M(FloatM1D in_ary);
     
static IntS    Compute_bin_number (FloatS msr_freq, FloatS Fsampling, IntS num_samples);
static IntM    Compute_bin_number (FloatM msr_freq, FloatM Fsampling, IntM num_samples);

static FloatS1D   Deskew_waveform (FloatS1D raw_array, FloatS1D coefficient_array);
static FloatM1D   Deskew_waveform (FloatM1D raw_array, FloatM1D coefficient_array);

static void    Build_tone_harmonics (IntS start_bin, IntS tone_step, IntS1D &which_tones);
static void    Create_multitone_new (FloatS1D &min_crest_array, IntS1D harm_set, BoolS sinx_on, FloatS phase_deg_offset);

static void    Downconvert_to_baseband (FloatS1D in_ary, FloatS1D &i_ary, FloatS1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg);
static void    Downconvert_to_baseband (FloatM1D in_ary, FloatM1D &i_ary, FloatM1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg);

static void    IQ_correction (FloatS1D &i_in, FloatS1D &q_in, FloatS amp_imbalance, FloatS phase_error_deg);

static FloatS  Cascaded_Noise_Figure (FloatS measured_nf , FloatS dut_gain , FloatS stage1_pad , FloatS stage3_pad );

static FloatS  Modulo_phase_deg (FloatS phase);

//RFMATH class:
RFMATH::RFMATH()
{
        //empty constr
}

//return all ascii file contents in a string
StringS RFMATH::ReadAsciiFile(StringS pathName)
{    
    std::ifstream t(pathName);
    std::stringstream buffer;
    buffer << t.rdbuf();
    
    std::string str(buffer.str());
    const char* cstr1 = str.c_str();
    StringS fileContents(cstr1);
    // fileContents.Print();
    return(fileContents);
} //end of StringS RFMATH::ReadAsciiFile()

//deskew:
void    RFMATH::MagPhaseProfile (FloatM1D in_fft, FloatM1D &mag_values, FloatM1D &phase_values, PhaseFormatS phase_format)
{
    mag_values.SetValue(0,in_fft[0]);
    IntS in_size = in_fft.GetSize();
    IntS size = in_size/2;
    IntS mag_sz = mag_values.GetSize();
   
    VP.Mgsq(in_fft, 1, mag_values, 0, size); //      vp_mgsq ( (in_fft[1:]), 1, mag_values[1:], 0, size)     --find magnitude.
    VP.Sqrt(mag_values, 1, mag_values, 1, size); //      vp_sqrt(mag_values[1:], 1, mag_values[1:], 1, size)

      if (mag_sz == size+2)// then
         mag_values.Slice((int)size,mag_sz-1) = mag_values[size];
         
    FloatM1D i_values (size), q_values(size);
    VP.Pick(in_fft, 0, 2, i_values,0, 1, size) ;//      vp_pick (in_fft[1:], 1, 2, i_values[1:], 1, 1, size) --find phase
    VP.Pick(in_fft.Slice(1,in_fft.GetSize()-1), 0, 2, q_values, 0, 1, size) ;//      vp_pick (in_fft[2:], 1, 2, q_values[1:], 1, 1, size) 
    //VP.ATan2(i_values, 1, q_values, 1, phase_values, 1,  size); //      vp_atn2 (i_values[1:size], 1, q_values[1:size], 1, phase_values[1:size], 1,  size)
    //DUE to UNISON BUG I AND Q ARE FLIPPED!
    VP.ATan2(q_values, 1, i_values, 1, phase_values, 1,  size); //      vp_atn2 (i_values[1:size], 1, q_values[1:size], 1, phase_values[1:size], 1,  size)


    FloatS       pi_local = MATH.Rad(FloatS(180.0)) ;
    VP.PhaseUnwrapRad(pi_local, phase_values,1, i_values, 1,  size); //         vp_phase_unwrap_rad (pi_local, phase_values[1:size],1, i_values[1:size], 1,  size)
    phase_values      = i_values.Slice(0,in_size/2-1);           
    
    if ( phase_format == DEG )
          phase_values =phase_values*180.0/FloatM(pi_local) ;// convert to degrees.
  
}

//sampling
IntS    RFMATH::ComputeBinNumber (FloatS msr_freq, FloatS Fsampling, IntS num_samples)
{
        return( Compute_bin_number (msr_freq, Fsampling,  num_samples) );
}
IntM    RFMATH::ComputeBinNumber (FloatM msr_freq, FloatM Fsampling, IntM num_samples)
{
        return( Compute_bin_number (msr_freq, Fsampling,  num_samples) );
}
//conversions
void    RFMATH::FloatArrayToFloatS1D(float   *fl_vector, FloatS1D &sv_vector,  int size)
{
        Float_ary_to_FloatS1D(fl_vector, sv_vector, size);
}
void     RFMATH::FloatS1DtoFloatArray(FloatS1D sv_vector, float   *fl_vector,  int size)
{
        FloatS1D_to_float_ary(sv_vector, fl_vector, size);    
}
//overloaded scale/normalize routines
void     RFMATH::ScaleWaveforms (float * I_array_fl, float * Q_array_fl, int size, ScalePeakS scale_peak, bool xsinx_on_off)
{
        Scale_waveforms_for_max_peak_float (I_array_fl, Q_array_fl, size, scale_peak, xsinx_on_off); 
}
void     RFMATH::ScaleWaveforms (FloatS1D &I_array, FloatS1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off)
{
        Scale_waveforms_for_max_peak_S1D (I_array, Q_array, scale_peak, xsinx_on_off);       
}
void     RFMATH::ScaleWaveforms (FloatM1D &I_array, FloatM1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off)
{
        Scale_waveforms_for_max_peak_M1D (I_array, Q_array, scale_peak, xsinx_on_off);       
}
void     RFMATH::NormalizeToRss (float    *array_1_fl, float    *array_2_fl, int size)
{
        Normalize_to_rss_float (array_1_fl, array_2_fl, size);   
}
void     RFMATH::NormalizeToRss (FloatS1D &array_1,    FloatS1D &array_2)
{
        Normalize_to_rss_S1D (array_1, array_2);  
}
void     RFMATH::NormalizeToRss (FloatM1D &array_1,    FloatM1D &array_2)
{
        Normalize_to_rss_M1D (array_1, array_2);
}
void     RFMATH::NormalizeToMaximum (FloatS1D &array_1,    FloatS1D &array_2)
{
        Normalize_to_maximum_S1D (array_1, array_2);
}
void     RFMATH::NormalizeToMaximum (FloatM1D &array_1,    FloatM1D &array_2)
{
        Normalize_to_maximum_M1D (array_1, array_2);
}
void     RFMATH::NormalizeToMaximum (float    *array_1_fl, float    *array_2_fl, int size)
{
        Normalize_to_rss_float (array_1_fl, array_2_fl, size);
}
//waveform files read/write
BoolS    RFMATH::GetArrayBinaryLegacy (StringS file_pathname, FloatS1D &f_ary)
{
       return(Get_array_binary_legacy (file_pathname, f_ary));
}                 
BoolS    RFMATH::GetArrayBinary (StringS file_pathname, FloatS1D &f_ary)
{
       return(Get_array_binary (file_pathname, f_ary));
}    
void     RFMATH::FileArrayBinary(StringS file_pathname, FloatS1D f_ary)
{
        File_array_binary(file_pathname, f_ary);        
}
void     RFMATH::FileArrayAscii (StringS file_pathname, FloatS1D f_ary)
{
        File_array_ascii (file_pathname, f_ary);
}
void     RFMATH::GetArrayAscii  (StringS file_pathname, FloatS1D &f_ary)
{
        Get_array_ascii  (file_pathname, f_ary);
}
// overloaded Polar_add 
FloatS1D        RFMATH::PolarAdd (FloatS1D Polar_vector1, FloatS1D Polar_vector2)
{
        return(Polar_add_S1D (Polar_vector1, Polar_vector2));
}
FloatM1D        RFMATH::PolarAdd (FloatM1D Polar_vector1, FloatM1D Polar_vector2)
{
        return(Polar_add_M1D (Polar_vector1, Polar_vector2));
}
void     RFMATH::PolarAdd (float *  Polar_vector1, float *  Polar_vector2, float *  Polar_sum, int size)
{
        Polar_add_float (Polar_vector1, Polar_vector2, Polar_sum, size);        
}
// overloaded cross_spectrum 
FloatS1D   RFMATH::CrossSpectrum (FloatS1D td_array1, FloatS1D td_array2)
{
        return(Cross_spectrum_S1D (td_array1, td_array2));        
}
FloatM1D   RFMATH::CrossSpectrum (FloatM1D td_array1, FloatM1D td_array2)
{
        return(Cross_spectrum_M1D (td_array1, td_array2));        
}
void       RFMATH::CrossSpectrum (float *  td_array1, float *  td_array2, float * cross_spec, int size)
{
        Cross_spectrum_float (td_array1, td_array2, cross_spec, size);
}
// overloaded Modulate_onto_carrier 
void    RFMATH::ModulateOntoCarrier (FloatS1D i_ary, FloatS1D q_ary, FloatS1D &out_ary, IntS carrier_bin, FloatS phase_offset_deg)
{
        Modulate_onto_carrier_S1D ( i_ary, q_ary, out_ary, carrier_bin, phase_offset_deg);        
}
void    RFMATH::ModulateOntoCarrier (FloatM1D i_ary, FloatM1D q_ary, FloatM1D &out_ary, IntM carrier_bin, FloatM phase_offset_deg)
{
        Modulate_onto_carrier_M1D ( i_ary, q_ary, out_ary, carrier_bin, phase_offset_deg); 
}
void    RFMATH::ModulateOntoCarrier (float *  i_ary, float *  q_ary, float *   out_ary, int size, int  carrier_bin, float  phase_offset_deg)
{
        Modulate_onto_carrier_float (i_ary, q_ary, out_ary, size, carrier_bin, phase_offset_deg);
}
// overloaded Convert_to_dBm 
void       RFMATH::ConvertTOdBm (float *  td_array, int size, float * spectrum)
{
        Convert_to_dBm_float ( td_array, size, spectrum);        
}
FloatS1D   RFMATH::ConvertTOdBm (FloatS1D td_array)
{
        return(Convert_to_dBm_S1D (td_array));
}
FloatM1D   RFMATH::ConvertTOdBm (FloatM1D td_array)
{
        return(Convert_to_dBm_M1D (td_array));
} 
// overloaded Find_waveform_crest_factor 
FloatS     RFMATH::FindWaveformCrestFactor(FloatS1D in_ary)
{
        return(Find_waveform_crest_factor_S(in_ary));
}
FloatM     RFMATH::FindWaveformCrestFactor(FloatM1D in_ary)
{
        return(Find_waveform_crest_factor_M(in_ary));
}
// deskew
FloatS1D   RFMATH::DeskewWaveform (FloatS1D raw_array, FloatS1D coefficient_array)
{
       return(Deskew_waveform (raw_array, coefficient_array)); 
}
FloatM1D   RFMATH::DeskewWaveform (FloatM1D raw_array, FloatM1D coefficient_array)
{
       return(Deskew_waveform (raw_array, coefficient_array)); 
}
// for multitone creation
void    RFMATH::BuildToneHarmonics (IntS start_bin, IntS tone_step, IntS1D &which_tones)
{
        Build_tone_harmonics (start_bin, tone_step, which_tones);
}
void    RFMATH::CreateMultitone (FloatS1D &min_crest_array, IntS1D harm_set, BoolS sinx_on, FloatS phase_deg_offset)
{
        Create_multitone_new (min_crest_array, harm_set, sinx_on, phase_deg_offset);
}
// Downconvert_to_baseband
void    RFMATH::DownconvertToBaseband (FloatS1D in_ary, FloatS1D &i_ary, FloatS1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg)
{
        Downconvert_to_baseband (in_ary, i_ary, q_ary, carrier_bin, filter_bin , carrier_phase_deg);
}
void    RFMATH::DownconvertToBaseband (FloatM1D in_ary, FloatM1D &i_ary, FloatM1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg)
{
        Downconvert_to_baseband (in_ary, i_ary, q_ary, carrier_bin, filter_bin , carrier_phase_deg);
}

// IQ_correction 
void    RFMATH::IQcorrection (FloatS1D &i_in, FloatS1D &q_in, FloatS amp_imbalance, FloatS phase_error_deg)
{
        IQ_correction (i_in, q_in, amp_imbalance, phase_error_deg);
}
// Cascaded_Noise_Figure 
FloatS  RFMATH::CascadedNoiseFigure (FloatS measured_nf , FloatS dut_gain , FloatS stage1_pad , FloatS stage3_pad )
{
        return(Cascaded_Noise_Figure (measured_nf , dut_gain , stage1_pad , stage3_pad ));     
}
// Modulo_phase_deg 
FloatS RFMATH::ModuloPhaseDeg (FloatS phase_deg)
{
        return(Modulo_phase_deg(phase_deg));    
}



//private functions defined outside of a class used inside class func members:
#if 0
void     Float_ary_to_FloatS1D(float   fl_vector[], FloatS1D &sv_vector,  int size)
{       //this function converts a float array of known size to FloatS1D
        for (int i = 0; i<size; i++)
        {
                sv_vector[i] = fl_vector[i]; //slow
        }      
}
void     FloatS1D_to_float_ary(FloatS1D sv_vector, float   fl_vector[],  int size)
{       //this function converts a FloatS1D array to float array of known size
        for (int i = 0; i<size; i++)
        {
                fl_vector[i] = sv_vector[i]; //slow 
        }      
}
#endif
void     Float_ary_to_FloatS1D(float   *fl_vector, FloatS1D &sv_vector,  int size)
{       //this function converts a float array of known size to FloatS1D
        double *start_p, *end_p;
        sv_vector.GetPointers(start_p, end_p);
        for (int i = 0; i<size; i++)
        {
                *start_p = *fl_vector; //fast
                start_p++;
                fl_vector++;
        }      
}
void     FloatS1D_to_float_ary(FloatS1D sv_vector, float   *fl_vector,  int size)
{       //this function converts a FloatS1D array to float array of known size
        const double *start_p, *end_p;
        sv_vector.GetPointers(start_p, end_p);
        for (int i = 0; i<size; i++)
        {
                *fl_vector= *start_p; //fast
                start_p++;
                fl_vector++;
        }     
}

void     Scale_waveforms_for_max_peak_S1D (FloatS1D &I_array, FloatS1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off)
{       // use this routine to scale FloatS1D waveforms for max peak or rss peak and to correct for sin(x)/x roll-off
        if (scale_peak == SCALE_RSS)
                Normalize_to_rss_S1D (I_array, Q_array);
        else if (scale_peak == SCALE_MAX)
                Normalize_to_maximum_S1D (I_array, Q_array); 
        else
                printf("        Note: arrays will be normalized to max peak if sin(x)/x correction xsinx_on_off = true\n");                       

        if     (xsinx_on_off) 
        {
                Q_array = MATH.FFT(Q_array);
                I_array = MATH.FFT(I_array);
                int harm, in_size;
                FloatS x;
                in_size = I_array.GetSize();
                for (harm = 1; harm < in_size/2; harm++)
                {
                        x = RFMATH_PI*harm/in_size;
                        Q_array[2*harm+1] = x/MATH.Sin(x) * Q_array[2*harm+1];              
                        Q_array[2*harm+2] = x/MATH.Sin(x) * Q_array[2*harm+2];              
                        I_array[2*harm+1] = x/MATH.Sin(x) * I_array[2*harm+1];              
                        I_array[2*harm+2] = x/MATH.Sin(x) * I_array[2*harm+2];                
                }
                I_array = MATH.InverseFFT(I_array);
                Q_array = MATH.InverseFFT(Q_array);
                if ( scale_peak != SCALE_RSS )
                        Normalize_to_maximum_S1D(I_array, Q_array);
        }    
}
void     Scale_waveforms_for_max_peak_float (float * I_array_fl, float * Q_array_fl, int size, ScalePeakS scale_peak, bool xsinx_on_off)
{       // use this routine to scale float arrays of known size for max peak or rss peak and to correct for sin(x)/x roll-off
        FloatS1D  I_array(size);
        Float_ary_to_FloatS1D(I_array_fl, I_array, size);
        FloatS1D  Q_array(size);
        Float_ary_to_FloatS1D(Q_array_fl, Q_array, size);

        Scale_waveforms_for_max_peak_S1D(I_array, Q_array, scale_peak, xsinx_on_off);

        FloatS1D_to_float_ary(I_array , I_array_fl, size);
        FloatS1D_to_float_ary(Q_array , Q_array_fl, size);           
}
void     Scale_waveforms_for_max_peak_M1D (FloatM1D &I_array, FloatM1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off)
{       // use this routine to scale FloatM1D waveforms for max peak or rss peak and to correct for sin(x)/x roll-off
        if (scale_peak == SCALE_RSS)
                Normalize_to_rss_M1D (I_array, Q_array);
        else if (scale_peak == SCALE_MAX)
                Normalize_to_maximum_M1D (I_array, Q_array); 
        else
                printf("        Note: arrays will be normalized to max peak if sin(x)/x correction xsinx_on_off = true\n");                       

        if     (xsinx_on_off) {
                Q_array = MATH.FFT(Q_array);
                I_array = MATH.FFT(I_array);
                int harm, in_size;
                FloatS x;
                in_size = I_array.GetSize();
                for (harm = 1; harm < in_size/2; harm++){
                        x = RFMATH_PI*harm/in_size;
                        Q_array.SetValue( 2*harm+1 , x/MATH.Sin(x) * Q_array[2*harm+1] );
                        Q_array.SetValue( 2*harm+2 , x/MATH.Sin(x) * Q_array[2*harm+2] );              
                        I_array.SetValue( 2*harm+1 , x/MATH.Sin(x) * I_array[2*harm+1] );              
                        I_array.SetValue( 2*harm+2 , x/MATH.Sin(x) * I_array[2*harm+2] );                
                }
                I_array = MATH.InverseFFT(I_array);
                Q_array = MATH.InverseFFT(Q_array);
                if ( scale_peak != SCALE_RSS )
                        Normalize_to_maximum_M1D(I_array, Q_array);
        } 
}
void Normalize_to_rss_S1D (FloatS1D &array_1, FloatS1D &array_2) 
{       // use Normalize_to_rss instead        
        FloatS1D  rss_array = MATH.Sqrt(array_1 * array_1 + array_2 * array_2);    
        FloatS    max_value = MATH.Max(rss_array);
        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
}
void Normalize_to_rss_M1D (FloatM1D &array_1, FloatM1D &array_2)
{       // use Normalize_to_rss instead
        FloatM1D  rss_array = MATH.Sqrt(array_1 * array_1 + array_2 * array_2);    
        FloatM    max_value = MATH.Max (rss_array);
        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
}
/*
void     Normalize_to_rss (BasicVar &array_1, BasicVar &array_2)
{       
        // this routine will normalize two arrays to max root sum square value        
        // currently FloatM1D, FloatS1D, FloatM and FloatS types are supported
        
        bool both_float_s1d=false;
        bool both_float_m1d=false;
        bool both_float_s=false;
        bool both_float_m=false;
        // figure out SV type:
        if  ((array_1.GetType() == SV_FLOAT) and (array_1.GetConfig() == SV_ARRAY_S1D))
        {
                if ((array_2.GetType() == SV_FLOAT) and (array_2.GetConfig() == SV_ARRAY_S1D))
                        both_float_s1d = true;
        }
        else if  ((array_1.GetType() == SV_FLOAT) and ( array_1.GetConfig() == SV_ARRAY_M1D))
        {
                if ((array_2.GetType() == SV_FLOAT) and ( array_2.GetConfig() == SV_ARRAY_M1D))
                        both_float_m1d=true;                        
        }
        else if ((array_1.GetType() == SV_FLOAT) and ( array_1.GetConfig() == SV_SCALAR_S))
        {
                if ((array_2.GetType() == SV_FLOAT) and ( array_2.GetConfig() == SV_SCALAR_S))
                        both_float_s=true; 
        }
        else if ((array_1.GetType() == SV_FLOAT) and ( array_1.GetConfig() == SV_SCALAR_M))
        {
                if ((array_2.GetType() == SV_FLOAT) and ( array_2.GetConfig() == SV_SCALAR_M))
                        both_float_m=true; 
        }
        else
                printf("Currently only FloatM1D, FloatS1D, FloatM and FloatS types are supported inside Normalize_to_rss\n");
        // now do the math:
        if (both_float_s1d)
        {       
                FloatS1D temp1 = array_1.GetFloatS1D();
                FloatS1D temp2 = array_2.GetFloatS1D(); 
                Normalize_to_rss_S1D ( temp1 , temp2);  
                array_1 = temp1;
                array_2 = temp2;              
        }
        else if (both_float_m1d) 
        {
                FloatM1D temp1 = array_1.GetFloatM1D();
                FloatM1D temp2 = array_2.GetFloatM1D(); 
                Normalize_to_rss_M1D ( temp1 , temp2); 
                array_1 = temp1;
                array_2 = temp2;        
        }
        else if (both_float_s) 
        {
                FloatS temp1 = array_1.GetFloatS();
                FloatS temp2 = array_2.GetFloatS(); 
                FloatS rss   = MATH.Sqrt(temp1 * temp1 + temp2 * temp2);    
                if ( rss > 0 ) 
                {
                        temp1 = temp1/rss;
                        temp2 = temp2/rss;
                }
                array_1 = temp1;
                array_2 = temp2;        
        }        
        else if (both_float_m) 
        {
                FloatM temp1 = array_1.GetFloatM();
                FloatM temp2 = array_2.GetFloatM(); 
                FloatM rss   = MATH.Sqrt(temp1 * temp1 + temp2 * temp2);    
                if ( rss > 0 ) 
                {
                        temp1 = temp1/rss;
                        temp2 = temp2/rss;
                }
                array_1 = temp1;
                array_2 = temp2;        
        }        
        else
                printf("Normalize_to_rss does not support this data type. You can try using Normalize_to_rss_float\n");              

}
*/
void Normalize_to_rss_float (float *array_1_fl, float *array_2_fl, int size)
{       // this routine will normalize two float arrays of a known size to a max root sum square value        
        FloatS1D  array_1(size);
        Float_ary_to_FloatS1D(array_1_fl, array_1, size);
        FloatS1D  array_2(size);
        Float_ary_to_FloatS1D(array_2_fl, array_2, size);
        FloatS1D  rss_array = MATH.Sqrt(array_1 * array_1 + array_2 * array_2);    
        FloatS    max_value = MATH.Max (rss_array);
        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
        FloatS1D_to_float_ary(array_1 , array_1_fl, size);
        FloatS1D_to_float_ary(array_2 , array_2_fl, size);        
}

void Normalize_to_maximum_S1D (FloatS1D &array_1, FloatS1D &array_2) 
{       // this routine will normalize two FloatS1D arrays to max value      
        FloatS    max1 = MATH.Max(MATH.Abs(array_1));    
        FloatS    max2 = MATH.Max(MATH.Abs(array_2));    
        FloatS    max_value;
        if ( max1 > max2 )
               max_value = max1;
        else
               max_value = max2; 

        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
}
void Normalize_to_maximum_M1D (FloatM1D &array_1, FloatM1D &array_2) 
{       // this routine will normalize two FloatM1D arrays to max value      
        FloatM    max1 = MATH.Max(MATH.Abs(array_1));    
        FloatM    max2 = MATH.Max(MATH.Abs(array_2));    
        FloatM    max_value;
        if ( max1 > max2 )
               max_value = max1;
        else
               max_value = max2; 

        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
}
void Normalize_to_maximum_float (float *array_1_fl, float *array_2_fl, int size)
{       // this routine will normalize two float arrays of a known size to a max value        
        FloatS1D  array_1(size);
        Float_ary_to_FloatS1D(array_1_fl, array_1, size);
        FloatS1D  array_2(size);
        Float_ary_to_FloatS1D(array_2_fl, array_2, size);
        FloatS    max1 = MATH.Max(MATH.Abs(array_1));    
        FloatS    max2 = MATH.Max(MATH.Abs(array_2));    
        FloatS    max_value;
        if ( max1 > max2 )
               max_value = max1;
        else
               max_value = max2; 

        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
        FloatS1D_to_float_ary(array_1 , array_1_fl, size);
        FloatS1D_to_float_ary(array_2 , array_2_fl, size);        
}

FloatS1D Polar_add_S1D (FloatS1D Polar_vector1, FloatS1D Polar_vector2) {
        // this function returns the sum of polar vectors or polar vector arrays of any size
        FloatS1D cart1  = CONV.PolarToCartesian(Polar_vector1);
        FloatS1D cart2  = CONV.PolarToCartesian(Polar_vector2);
        FloatS1D sum    = cart1+cart2;
        sum             = CONV.CartesianToPolar(sum);

        return(sum);      
}
FloatM1D Polar_add_M1D (FloatM1D Polar_vector1, FloatM1D Polar_vector2) {
        // this function returns the sum of polar vectors or polar vector arrays of any size
        FloatM1D cart1  = CONV.PolarToCartesian(Polar_vector1);
        FloatM1D cart2  = CONV.PolarToCartesian(Polar_vector2);
        FloatM1D sum    = cart1+cart2;
        sum             = CONV.CartesianToPolar(sum);

        return(sum);      
}
void     Polar_add_float (float *  Polar_vector1, float *  Polar_vector2, float *  Polar_sum, int size)
{       // this function returns the polar sum of polar vectors or polar vector arrays of known size       
        FloatS1D pv1(size);
        Float_ary_to_FloatS1D(Polar_vector1, pv1, size);
        pv1             = CONV.PolarToCartesian(pv1);
        FloatS1D pv2(size);
        Float_ary_to_FloatS1D(Polar_vector2, pv2, size);
        pv2             = CONV.PolarToCartesian(pv2);
        FloatS1D sum    = pv1+pv2;
        sum             = CONV.CartesianToPolar(sum);                 
        FloatS1D_to_float_ary(sum, Polar_sum, size);    
}

FloatS1D   Cross_spectrum_S1D (FloatS1D td_array1, FloatS1D td_array2)
{       //this function computes cross spectrum on two time domain arrays using complex division
        FloatS1D fft1 = MATH.FFT(td_array1);
        FloatS1D fft2 = MATH.FFT(td_array2);
        FloatS1D cs   = MATH.ComplexDivide(fft1,fft2);    
        // check
        //FloatS1D fft1_= MATH.ComplexMultiply(cs,fft2);  
        cs[0]=1.0;
        cs[1]=1.0;        
        return(cs);
}
FloatM1D   Cross_spectrum_M1D (FloatM1D td_array1, FloatM1D td_array2)
{       //this function computes cross spectrum on two time domain arrays using complex division
        FloatM1D fft1 = MATH.FFT(td_array1);
        FloatM1D fft2 = MATH.FFT(td_array2);
        FloatM1D cs   = MATH.ComplexDivide(fft1,fft2);      
        //cs[0]=1.0; //this doesn't work SPR127479
        //cs[1]=1.0; //this doesn't work SPR127479
        cs.SetValue(0,FloatM(1.0)); //workaround
        cs.SetValue(1,FloatM(1.0));    
        return(cs);
}
void    Cross_spectrum_float (float *  td_array1, float *  td_array2, float * cross_spec, int size)
{       //this function computes cross spectrum on two time domain arrays of known size using complex division
        //size should be even
        FloatS1D td1(size);    
        Float_ary_to_FloatS1D(td_array1, td1, size);
        FloatS1D td2(size);    
        Float_ary_to_FloatS1D(td_array2, td2, size);
        FloatS1D fft1 = MATH.FFT(td1);
        FloatS1D fft2 = MATH.FFT(td2);
        FloatS1D cs   = MATH.ComplexDivide(fft1,fft2);  
        cs[0]=1.0;
        cs[1]=1.0;        
        FloatS1D_to_float_ary (cs, cross_spec, size);
}

void    Modulate_onto_carrier_S1D (FloatS1D i_ary, FloatS1D q_ary, FloatS1D &out_ary, IntS carrier_bin, FloatS phase_offset_deg)
{
        IntS ary_sz = i_ary.GetSize();
        FloatS1D rampary = MATH.GenerateRamp( ary_sz, 0.0, double(ary_sz-1)/ary_sz );
        FloatS1D cos_ary = MATH.Cos( rampary*carrier_bin*2.0*RFMATH_PI + MATH.Rad(phase_offset_deg) ); 
        FloatS1D sin_ary = MATH.Cos( rampary*carrier_bin*2.0*RFMATH_PI + MATH.Rad(phase_offset_deg) - RFMATH_PI/2.0 ) * -1.0; 
        FloatS1D real_ary= i_ary * cos_ary;
        FloatS1D imag_ary= q_ary * sin_ary;
        out_ary = real_ary + imag_ary;
}
void    Modulate_onto_carrier_M1D (FloatM1D i_ary, FloatM1D q_ary, FloatM1D &out_ary, IntM carrier_bin, FloatM phase_offset_deg)
{
        IntS ary_sz = i_ary.GetSize();
        FloatM1D rampary = MATH.GenerateRamp( ary_sz, 0.0, double(ary_sz-1)/ary_sz );
        FloatM1D cos_ary = MATH.Cos( rampary*carrier_bin*2.0*double(RFMATH_PI) + MATH.Rad(phase_offset_deg) ); 
        FloatM1D sin_ary = MATH.Cos( rampary*carrier_bin*2.0*double(RFMATH_PI) + MATH.Rad(phase_offset_deg) - double(RFMATH_PI/2.0) ) * -1.0; 
        FloatM1D real_ary= i_ary * cos_ary;
        FloatM1D imag_ary= q_ary * sin_ary;
        out_ary = real_ary + imag_ary;
}

void    Modulate_onto_carrier_float (float *  i_ary, float *  q_ary, float *   out_ary, int size, int  carrier_bin, float  phase_offset_deg)
{       // size of i, q and out arrays must be passed in
        FloatS1D  array_i(size);
        Float_ary_to_FloatS1D(i_ary, array_i, size);
        FloatS1D  array_q(size);
        Float_ary_to_FloatS1D(q_ary, array_q, size);
        
        FloatS1D rampary = MATH.GenerateRamp( size, FloatS(0.0), double(size-1)/size );
        FloatS1D cos_ary = MATH.Cos( rampary*carrier_bin*2.0*RFMATH_PI + MATH.Rad(FloatS(phase_offset_deg)) ); 
        FloatS1D sin_ary = MATH.Cos( rampary*carrier_bin*2.0*RFMATH_PI + MATH.Rad(FloatS(phase_offset_deg)) - RFMATH_PI/2.0 ) * -1.0; 
        FloatS1D real_ary= array_i * cos_ary;
        FloatS1D imag_ary= array_q * sin_ary;
        FloatS1D out_ary_sv = real_ary + imag_ary;

        FloatS1D_to_float_ary(out_ary_sv, out_ary, size);
}
/*
void       Convert_to_dBm (BasicVar td_array, BasicVar &spectrum)
{        
        // this routine converts time domain array (in Volts) to spectrum (in dBm) in 50ohm environment
        // size of td_array must be even   
        // currently only S1D and M1D data types are supported
             
        IntS type = td_array.GetType();
        IntS config = td_array.GetConfig();
        if ((type == SV_FLOAT) and (config == SV_ARRAY_S1D)) 
                spectrum = Convert_to_dBm_S1D (td_array.GetFloatS1D() );               
        else if  ((type == SV_FLOAT) and ( config == SV_ARRAY_M1D))
                spectrum = Convert_to_dBm_M1D ( td_array.GetFloatM1D() );
        else
        {
                printf("Convert_to_dBm does not support this data type. You can try using Convert_to_dBm_float\n");              
//                FloatS1D spectrum1 (2,td_array.GetFloatS());
//                spectrum = spectrum1;
        }
}
*/
FloatS1D   Convert_to_dBm_S1D (FloatS1D td_array)
{       // use Convert_to_dBm instead
        FloatS1D spectrum = MATH.PowerFFT(td_array); //Vp^2
        spectrum = MATH.Log(spectrum*10.0+0.000001nV) * 10.0 ;        
        return(spectrum); //dBm
}
FloatM1D   Convert_to_dBm_M1D (FloatM1D td_array) //Unison static func bug
{       // use Convert_to_dBm instead
        FloatM1D spectrum = MATH.PowerFFT(td_array); //Vp^2
        spectrum = MATH.Log(spectrum*10.0+0.000001nV) * 10.0 ;        
        return(spectrum); //dBm
}
void       Convert_to_dBm_float (float *  td_array, int size, float * spectrum)
{       // this function converts time domain array (in Volts) to spectrum (in dBm)  
        // size of td_array must be even
        // spectrum array must be sized size/2+1 at least
        FloatS1D td_array_sv(size);
        Float_ary_to_FloatS1D(td_array, td_array_sv, size);
        FloatS1D spectrum_sv = MATH.PowerFFT(td_array_sv); //Vp^2
        spectrum_sv = MATH.Log(spectrum_sv*10.0+0.000001nV) * 10.0 ;        
        FloatS1D_to_float_ary(spectrum_sv, spectrum, size);
}

BoolS    Get_array_binary_legacy (StringS file_pathname, FloatS1D &f_ary)
{       //use this function to read Cadence-generated binary float files into FloatS1D array
        StringS message;
        IntS    file_num;
        file_num = IO.Open(file_pathname, "r");
        if (file_num == 0) {
                message = "  ERROR: Failed to open BINARY file "+file_pathname;
                message.Print();
                f_ary = 0;
                return (0);
        }
        f_ary.Resize(IO.Inquire(file_num)/sizeof(float));
        IntS error_closing, num_bytes ;
        num_bytes     = IO.Read(file_num, f_ary, BIG_ENDIAN_FLOAT);
        error_closing = IO.Close(file_num);
        if ( (error_closing == 0) and (num_bytes>0) ) {
                message = "O'K -- Read data from BINARY file "+ file_pathname;
                message.Print();
        }
        
        return (1);     
}

BoolS    Get_array_binary (StringS file_pathname, FloatS1D &f_ary)
{       // use this function to read a binary file with double or FloatS1D datatype into an array of FloatS1D 
        StringS message;
        IntS    file_num;
        file_num = IO.Open(file_pathname, "r");
        if (file_num == 0) {
                message = "  ERROR: Failed to open BINARY file "+file_pathname;
                message.Print();
                return (false);
        }
        f_ary.Resize(IO.Inquire(file_num)/sizeof(double));
        IntS error_closing, num_bytes ;
        num_bytes     = IO.Read(file_num, f_ary);
        error_closing = IO.Close(file_num);
        if ( (error_closing == 0) and (num_bytes>0) ) {
                message = "O'K -- Read data from BINARY file "+ file_pathname;
                message.Print();
        }
        
        return (true);
} 
void     File_array_binary(StringS file_pathname, FloatS1D f_ary)
{       // use this function to write data to a binary file
        StringS message;
        IntS    file_num;
        file_num = IO.Open(file_pathname, "w");
        if (file_num == 0) {
                message = "  ERROR: Failed to open BINARY file "+file_pathname;
                message.Print();
                return;
        }
        
        IntS error_closing, num_bytes ;
        num_bytes     = IO.Write(file_num, f_ary);
        error_closing = IO.Close(file_num);
        if ( (error_closing == 0) and (num_bytes>0) ) {
                message = "O'K -- Wrote data to BINARY file "+ file_pathname;
                message.Print();
        }   
}
void    Get_array_ascii (StringS file_pathname, FloatS1D &f_ary)
{       // use this function to read an ascii float data file into a FloatS1D array  
        StringS message;
        IntS    file_num;
        file_num = IO.Open(file_pathname, "r");
        if (file_num == 0) {
                message = "  ERROR: Failed to open ASCII file "+file_pathname;
                message.Print();
                return ;
        }
        //f_ary = 0.0;
        IntS error_closing, num_bytes ;
        num_bytes     = IO.Scan(file_num,"%f", f_ary);
        error_closing = IO.Close(file_num);
        if ( (error_closing == 0) and (num_bytes>0) ) {
                message = "O'K -- Read data from Ascii file "+ file_pathname;
                message.Print();
        }
        
        return ;
} 
void    File_array_ascii (StringS file_pathname, FloatS1D f_ary)
{       // use this function to write a FloatS1D array into an ascii float data file
        StringS message;
        IntS    file_num;
        file_num = IO.Open(file_pathname, "w");
        if (file_num == 0) {
                message = "  ERROR: Failed to open ASCII file "+file_pathname;
                message.Print();
                return ;
        }
        IntS error_closing, num_bytes ;
        num_bytes     = IO.Print(file_num,"%f", f_ary);
        error_closing = IO.Close(file_num);
        if ( (error_closing == 0) and (num_bytes>0) ) {
                message = "O'K -- Wrote data to Ascii file "+ file_pathname;
                message.Print();
        }
        
        return ;
} 
// */
FloatS     Find_waveform_crest_factor_S(FloatS1D in_ary)
{       //returns peak to average (rms) ratio in linear terms
        FloatS crest_factor;        
        
        FloatS dc_value = MATH.Average(in_ary);
        in_ary = in_ary - dc_value;
        FloatS rms_value= MATH.RMS(in_ary);
        FloatS peak_value = MATH.Max(MATH.Abs(in_ary));
        if ( rms_value > 0 )
                crest_factor = peak_value/rms_value;
        else  
                crest_factor = 1 ;         
 
        return(crest_factor);   
}
FloatM     Find_waveform_crest_factor_M(FloatM1D in_ary)
{
        FloatM crest_factor;        
        
        FloatM dc_value = MATH.Average(in_ary);
        in_ary = in_ary - dc_value;
        FloatM rms_value= MATH.RMS(in_ary);
        FloatM peak_value = MATH.Max(MATH.Abs(in_ary));
        if ( rms_value > 0 )
                crest_factor = peak_value/rms_value;
        else  
                crest_factor = 1 ;         
 
        return(crest_factor);   
}

IntS    Compute_bin_number (FloatS msr_freq, FloatS Fsampling, IntS num_samples)
{       // this function computes tone bin number based on tone frequency, sample rate and number of samples
        FloatS f_nyquist= Fsampling/2.0;
        FloatS ff       = Fsampling/num_samples;
        
        FloatS image    = MATH.Abs(msr_freq)/f_nyquist;
        IntS   band     = image;
        FloatS baseband_freq;
        if ( band % 2 == 0 )
                baseband_freq = MATH.Abs(msr_freq) - f_nyquist * band;
        else
                baseband_freq = f_nyquist * (band+1) - MATH.Abs(msr_freq);
        
        image = baseband_freq/ff; 
        IntS bin_num = MATH.LegacyRound(image);
        return bin_num; //do not add 1 !
}
IntM    Compute_bin_number (FloatM msr_freq, FloatM Fsampling, IntM num_samples)
{       // this function computes tone bin number based on tone frequency, sample rate and number of samples
        FloatM f_nyquist= Fsampling/2.0;
        FloatM ff       = Fsampling/num_samples;
        
        FloatM image    = MATH.Abs(msr_freq)/f_nyquist;
        IntM   band     = image;
        FloatM baseband_freq;
        // need a site loop
        Sites all_active = ActiveSites; 
        SITE current_site ;
        for (SiteIter site_iter = all_active.Begin(); !site_iter.End(); site_iter++)
        {
                current_site = site_iter.GetValue();
                if ( band[current_site] % 2 == 0 )
                        baseband_freq[current_site] = MATH.Abs(msr_freq[current_site]) - f_nyquist[current_site] * band[current_site];
                else
                        baseband_freq[current_site] = f_nyquist[current_site] * (band[current_site]+1) - MATH.Abs(msr_freq[current_site]);
        }
        image = baseband_freq/ff; 
        IntM bin_num = MATH.LegacyRound(image);
        return bin_num; //do not add 1 !
}

FloatS1D        Deskew_waveform (FloatS1D raw_array, FloatS1D coefficient_array)
{       // this function will correct raw time domain array with the fft coefficient array using complex multiplication
        // size of all input arrays should be even and the same
        // corrected time domain array is returned
        FloatS1D fft_ary = MATH.FFT (raw_array);
        IntS    sz = fft_ary.GetSize();
        FloatS1D corr_ary(sz);
        corr_ary.Slice(2,sz-1) = MATH.ComplexMultiply(fft_ary.Slice(2,sz-1),coefficient_array.Slice(2,sz-1));
        corr_ary[0] = fft_ary[0];
        corr_ary[1] = fft_ary[1];
        FloatS1D ret_ary = MATH.InverseFFT(corr_ary);
        return ret_ary;
}
FloatM1D        Deskew_waveform (FloatM1D raw_array, FloatM1D coefficient_array)
{       // this function will correct raw time domain array with the fft coefficient array using complex multiplication
        // size of all input arrays should be even and the same
        // corrected time domain array is returned
        FloatM1D fft_ary = MATH.FFT (raw_array);
        IntS    sz = fft_ary.GetSize();
        FloatM1D corr_ary(sz);
        corr_ary.Slice(2,sz-1) = MATH.ComplexMultiply(fft_ary.Slice(2,sz-1),coefficient_array.Slice(2,sz-1));
        corr_ary.SetValue(0, fft_ary[0]);
        corr_ary.SetValue(1, fft_ary[1]);
        FloatM1D ret_ary = MATH.InverseFFT(corr_ary);
        return ret_ary;
}
void    Build_tone_harmonics (IntS start_bin, IntS tone_step, IntS1D &which_tones)
{       // populates which_tones with bin numbers behind tones in a multitone
        // input array must be dimensioned for required number of tones prior to entering this routine
        // output of this routine (which_tones array) is usually used by Create_multitone_new() 
        IntS tone_sz = which_tones.GetSize();
        if (tone_sz > 0) {
                for (IntS  i=0; i<tone_sz; i++){
                        which_tones[i] = tone_step * i + start_bin;
                }
        }
}
FloatS Modulo_phase_deg (FloatS phase)
{       // unwraps the phase in degrees to a value between 0 and 360
        FloatS phase_unwrap;
        if (phase < 0)
                phase_unwrap = phase + MATH.Truncate(MATH.Abs(phase/360.0))*360.0;
        else
                phase_unwrap = phase - MATH.Truncate(MATH.Abs(phase/360.0))*360.0;
        
        if (MATH.Abs(phase_unwrap) > 180.0)
        {
                if (phase_unwrap > 0)
                        phase_unwrap = phase_unwrap - 360.0;
                else
                        phase_unwrap = phase_unwrap + 360.0;
        }
        return phase_unwrap;
}

void    Create_multitone_new (FloatS1D &min_crest_array, IntS1D harm_set, BoolS sinx_on, FloatS phase_deg_offset)
{       //This procedure generates a low crest factor multitone.
        //min_crest_array must be properly dimensioned to even number of samples prior to entering this routine
                                                                                                                          
        //                      RANDOM   METHOD                                                                                   
        //  uses Schroeder , Newman method .                                                                                      
        //  Method phase(n) = -PI * k * k / N                                                                                     
        //                     where N = total number of tones and k varies from 2 to N                                           

        IntS in_size = min_crest_array.GetSize();
        int num_tones = harm_set.GetSize();
        FloatS amp = 1.0/MATH.Sqrt((FloatS)num_tones);
        min_crest_array = 0.0;
        FloatS x;
        FloatS raw_phase, phase, mag;
        IntS index;
        StringS message;
        for (IntS i=0; i<num_tones; i++)
        {
                x = double(i*i)/num_tones;
                raw_phase = phase_deg_offset - x*180.0;
                phase   = Modulo_phase_deg (raw_phase);
                index = harm_set[i];
                if (index > in_size/2)
                {
                        message = " frequency exceeds Nyquist rate !!";
                        message.Print();
                        index = 1;
                        break; 
                }
                if  ( (sinx_on) and (index != 0) ) 
                {
                        x = double(index)/in_size;
                        mag = amp * RFMATH_PI * x / MATH.Sin(RFMATH_PI*x);      
                }
                else
                        mag = amp;     
                
                if (index == 0)
                        min_crest_array[0] = mag;
                else
                {
                        min_crest_array[2*index] = mag * MATH.Cos(MATH.Rad(phase));
                        min_crest_array[2*index+1] = mag * MATH.Sin(MATH.Rad(phase));
                }
                
        }
        min_crest_array = MATH.InverseFFT(min_crest_array);       
}

void    Downconvert_to_baseband (FloatS1D in_ary, FloatS1D &i_ary, FloatS1D &q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg)
{       // This routine demodulates in_ary from IF to baseband I and Q data.

        IntS     in_size = in_ary.GetSize();
        FloatS1D cos_ary(in_size,0);
        FloatS1D sin_ary(in_size,0);
        FloatS   carrier_phase = MATH.Rad(carrier_phase_deg);
        
        cos_ary [2*carrier_bin]=  2.0*MATH.Cos(carrier_phase);
        cos_ary [2*carrier_bin+1]=  2.0*MATH.Sin(carrier_phase);
        sin_ary [2*carrier_bin]=  2.0*MATH.Sin(carrier_phase);
        sin_ary [2*carrier_bin+1]= -2.0*MATH.Cos(carrier_phase);

        cos_ary = MATH.InverseFFT(cos_ary);
        sin_ary = MATH.InverseFFT(sin_ary)*(-1);

        i_ary = in_ary * cos_ary;
        q_ary = in_ary * sin_ary;

        i_ary = MATH.FFT(i_ary);
        q_ary = MATH.FFT(q_ary);

        i_ary.Slice(2*filter_bin, in_size-1) = 0;
        q_ary.Slice(2*filter_bin, in_size-1) = 0;
        i_ary[1] = 0;
        q_ary[1] = 0;
        
        i_ary = MATH.InverseFFT(i_ary);
        q_ary = MATH.InverseFFT(q_ary);
}
void    Downconvert_to_baseband (FloatM1D in_ary, FloatM1D &i_ary, FloatM1D &q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg)
{       // This routine demodulates in_ary from IF to baseband I and Q data multisite.

        IntS     in_size = in_ary.GetSize();
        FloatS1D cos_ary(in_size,0);
        FloatS1D sin_ary(in_size,0);
        FloatS   carrier_phase = MATH.Rad(carrier_phase_deg);
        
        cos_ary [2*carrier_bin]=  2.0*MATH.Cos(carrier_phase);
        cos_ary [2*carrier_bin+1]=  2.0*MATH.Sin(carrier_phase);
        sin_ary [2*carrier_bin]=  2.0*MATH.Sin(carrier_phase);
        sin_ary [2*carrier_bin+1]= -2.0*MATH.Cos(carrier_phase);

        cos_ary = MATH.InverseFFT(cos_ary);
        sin_ary = MATH.InverseFFT(sin_ary)*(-1);

        i_ary = in_ary * cos_ary;
        q_ary = in_ary * sin_ary;

        i_ary = MATH.FFT(i_ary);
        q_ary = MATH.FFT(q_ary);

        i_ary.Slice(int(2*filter_bin), (int)in_size-1) = 0;
        q_ary.Slice(int(2*filter_bin), (int)in_size-1) = 0;
        i_ary.SetValue(1, 0);
        q_ary.SetValue(1, 0);
        
        i_ary = MATH.InverseFFT(i_ary);
        q_ary = MATH.InverseFFT(q_ary);
}

void    IQ_correction (FloatS1D &i_in, FloatS1D &q_in, FloatS amp_imbalance, FloatS phase_error_deg)
{       /*this routine replaces RFP_MATH_iq_correction
 in_out  float   : i_in   [?]
 in_out  float   : q_in   [?]
 in      float   : amp_imbalance       -- amplitude error Amp_q/Amp_i
 in      float   : phase_error_deg     -- in degrees.
 in      boolean : upper_sideband      -- = true  ALWAYS */
 
        BoolS   upper_sideband = true;
        FloatS  gain_error_db  = MATH.Log(amp_imbalance) * 20;
        
        IntS     in_size = i_in.GetSize();
        FloatS1D i_store = i_in;
        FloatS1D q_store = q_in;
        
        FloatS  sign_scale = -1.0; //upper sideband
        
        FloatS  beta = sign_scale * MATH.Tan(MATH.Rad(phase_error_deg));   
        FloatS  alpha = 1.0/( amp_imbalance * MATH.Cos(MATH.Rad(phase_error_deg)) );
        i_in  = i_store -  q_store * beta;
        q_in  = q_store * alpha;

}

FloatS  Cascaded_Noise_Figure (FloatS measured_nf , FloatS dut_gain , FloatS stage1_pad , FloatS stage3_pad )
{       /*   This function assumes a 3 stage cascaded system of Attenuator 1 -- DUT -- Atenuator 2
             It will return back the DUT NF alone in dB.  All values passed in are in dB! */
        FloatS stage1_gain_linear = MATH.Pow(10.0,-1.0*stage1_pad/10.0);
        FloatS stage3_gain_linear = MATH.Pow(10.0,-1.0*stage3_pad/10.0);
        FloatS dut_gain_linear    = MATH.Pow(10.0,dut_gain/10.0);

        FloatS measured_nf_linear = MATH.Pow(10.0,measured_nf/10.0);
        FloatS stage1_nf_linear   = MATH.Pow(10.0,stage1_pad/10.0);
        FloatS stage3_nf_linear   = MATH.Pow(10.0,stage3_pad/10.0);

        FloatS dut_nf_linear = stage1_gain_linear*measured_nf_linear - stage1_nf_linear*stage1_gain_linear + 1.0 - stage3_nf_linear/dut_gain_linear + 1.0/dut_gain_linear;
        FloatS dut_nf = 10.0*MATH.Log(dut_nf_linear);

        return(dut_nf);
}




