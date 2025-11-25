#include <Unison.h>
// Cadence rf_math.mod converted to Unison with some minor changes/additions
	enum SCALE_PEAK
	{
		SCALE_RSS, 
		SCALE_MAX,
       SCALE_CAL  //SCALE_CAL does nothing - carried over from Cadence as is
	};
	typedef EnumS<SCALE_PEAK>       ScalePeakS;
    
 	enum PHASE_FORMAT
	{
		RAD, 
		DEG
	};
	typedef EnumS<PHASE_FORMAT>     PhaseFormatS;       
//rf math  class definition
class RFMATH
{
        public:
                // FloatS1D is a SV data type of double precision, not float. Use GetPointers() for double data access.
                // FloatArrayToFloatS1D and its counterpart can be used if native float arrays are required. 
                void     FloatArrayToFloatS1D(float   *fl_vector, FloatS1D &sv_vector,  int size);
                void     FloatS1DtoFloatArray(FloatS1D sv_vector, float    *fl_vector,  int size);
                
                // Same as Scale_waveforms_for_max_peak in rf_math.mod. Note: scale_peak should be either SCALE_RSS or SCALE_MAX, xsinx_on_off should be false to disable sin(x)/x correction
                void     ScaleWaveforms (float * I_array_fl, float * Q_array_fl, int size, ScalePeakS scale_peak, bool xsinx_on_off);
                void     ScaleWaveforms (FloatS1D &I_array, FloatS1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off);
                void     ScaleWaveforms (FloatM1D &I_array, FloatM1D &Q_array, ScalePeakS scale_peak, BoolS xsinx_on_off);                

                // Same as Normalize_to_rss in rf_math.mod
                void     NormalizeToRss (float    *array_1_fl, float    *array_2_fl, int size);
                void     NormalizeToRss (FloatS1D &array_1,    FloatS1D &array_2); 
                void     NormalizeToRss (FloatM1D &array_1,    FloatM1D &array_2); 

                // Same as Normalize_to_maximum in rf_math.mod
                void     NormalizeToMaximum (FloatS1D &array_1,    FloatS1D &array_2); 
                void     NormalizeToMaximum (FloatM1D &array_1,    FloatM1D &array_2); 
                void     NormalizeToMaximum (float    *array_1_fl, float    *array_2_fl, int size);

                // same as Cadence Get_array_binary in rf_math.mod - use this one to grab Cadence-generated binary file:
                BoolS    GetArrayBinaryLegacy (StringS file_pathname, FloatS1D &f_ary);                
                // Use this one to get Unison-generated binary file:
                BoolS    GetArrayBinary (StringS file_pathname, FloatS1D &f_ary);                
                // generate binary file with FloatS1D data
                void     FileArrayBinary(StringS file_pathname, FloatS1D f_ary);
                // generate ascii file with FloatS1D data
                void     FileArrayAscii (StringS file_pathname, FloatS1D f_ary);
                // grab ascii file with FloatS1D data
                void     GetArrayAscii  (StringS file_pathname, FloatS1D &f_ary);

                // same as Polar_add in rf_math.mod
                FloatS1D PolarAdd (FloatS1D Polar_vector1, FloatS1D Polar_vector2);
                FloatM1D PolarAdd (FloatM1D Polar_vector1, FloatM1D Polar_vector2);
                void     PolarAdd (float *  Polar_vector1, float *  Polar_vector2, float *  Polar_sum, int size);

                // compute cross spectrum of two time domain waveforms
                FloatS1D   CrossSpectrum (FloatS1D td_array1, FloatS1D td_array2);
                FloatM1D   CrossSpectrum (FloatM1D td_array1, FloatM1D td_array2);
                void       CrossSpectrum (float *  td_array1, float *  td_array2, float * cross_spec, int size);

                // same as Modulate_onto_carrier in rf_math.mod
                void    ModulateOntoCarrier (FloatS1D i_ary, FloatS1D q_ary, FloatS1D &out_ary, IntS carrier_bin, FloatS phase_offset_deg);
                void    ModulateOntoCarrier (FloatM1D i_ary, FloatM1D q_ary, FloatM1D &out_ary, IntM carrier_bin, FloatM phase_offset_deg);
                void    ModulateOntoCarrier (float *  i_ary, float *  q_ary, float *   out_ary, int size, int  carrier_bin, float  phase_offset_deg);

                // same as Convert_to_dBm in rf_math.mod
                void       ConvertTOdBm (float *  td_array, int size, float * spectrum);
                FloatS1D   ConvertTOdBm (FloatS1D td_array); 
                FloatM1D   ConvertTOdBm (FloatM1D td_array); 

                // same as Find_waveform_crest_factor in rf_math.mod
                FloatS     FindWaveformCrestFactor(FloatS1D in_ary);
                FloatM     FindWaveformCrestFactor(FloatM1D in_ary);
                
                // same as Compute_bin_number in rf_math.mod
                IntS    ComputeBinNumber (FloatS msr_freq, FloatS Fsampling, IntS num_samples);
                IntM    ComputeBinNumber (FloatM msr_freq, FloatM Fsampling, IntM num_samples);
                
                // this function will correct raw time domain array with the fft coefficient array using complex multiplication
                // size of all input arrays should be even and the same
                // corrected time domain array is returned
                FloatS1D   DeskewWaveform (FloatS1D raw_array, FloatS1D coefficient_array);
                FloatM1D   DeskewWaveform (FloatM1D raw_array, FloatM1D coefficient_array);
                
                // same as Build_tone_harmonics in rf_math.mod
                void    BuildToneHarmonics (IntS start_bin, IntS tone_step, IntS1D &which_tones);
                // same as Create_multitone_new in rf_math.mod
                void    CreateMultitone (FloatS1D &min_crest_array, IntS1D harm_set, BoolS sinx_on, FloatS phase_deg_offset);
                
                // same as Downconvert_to_baseband in rf_math.mod
                void    DownconvertToBaseband (FloatS1D in_ary, FloatS1D &i_ary, FloatS1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg);
                void    DownconvertToBaseband (FloatM1D in_ary, FloatM1D &i_ary, FloatM1D & q_ary, IntS carrier_bin, IntS filter_bin , FloatS carrier_phase_deg);
                
                // same as IQ_correction in rf_math.mod
                void    IQcorrection (FloatS1D &i_in, FloatS1D &q_in, FloatS amp_imbalance, FloatS phase_error_deg);
                
                // same as Cascaded_Noise_Figure in rf_math.mod
                FloatS  CascadedNoiseFigure (FloatS measured_nf , FloatS dut_gain , FloatS stage1_pad , FloatS stage3_pad );
                
                // same as Modulo_phase_deg in rf_math.mod
                FloatS ModuloPhaseDeg (FloatS phase_deg);
                
                // for deskew
                void    MagPhaseProfile (FloatM1D in_fft, FloatM1D &mag_values, FloatM1D &phase_values, PhaseFormatS phase_format);
 
                //return all ascii file contents in a string
                StringS ReadAsciiFile(StringS pathName);
 
                RFMATH();  //empty constructor
}; //end class RFMATH 
extern RFMATH RF_MATH;  //API example: IntS bin_number = RF_MATH.ComputeBinNumber(10kHz, 80MHz, 8000);




