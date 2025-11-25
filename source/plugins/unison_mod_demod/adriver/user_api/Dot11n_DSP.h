/***************************************************************************
                          Dot11n_DSP.h  -  description
                             -------------------
    begin               : Tues APR 6 2010  by JKondel
    * 					: Tues Sep 6 2011 Added Undersampling API and 802.11AC
 ***************************************************************************/
#pragma once

namespace UTL {
    namespace APPS {

        #define CHAN_HT_20MHZ 		1
        #define CHAN_NON_HT_20MHZ 	2
        #define CHAN_HT_40MHZ		3
        #define CHAN_NON_HT_40MHZ   4
        #define CHAN_HT_GF_20MHZ    5
        #define CHAN_HT_GF_40MHZ 	6
        #define CHAN_HT_80MHZ		7
        #define CHAN_HT_160MHZ		8
        #define CHAN_VHT_20MHZ		CHAN_HT_20MHZ
        #define CHAN_VHT_40MHZ		CHAN_HT_40MHZ
        #define CHAN_VHT_80MHZ		CHAN_HT_80MHZ
        #define CHAN_VHT_160MHZ		CHAN_HT_160MHZ
        #define CHAN_DOT11P			9
        
        
        
        
        
        
        #define DOT11N_TRIGGERED    1
        
        #define MCS_NOT_USED	99
        
        class FftInterface;
        
        
        struct _OfdmData {
        	
        	double *CplxMeasured;	//Demodulated I/Q at the oversampled rate
        	unsigned CplxMeasuredSize;
        	
        	double *constellationIdeal;
        	unsigned constellationIdealSize;
         
        	double *constellationMeasured;
        	unsigned constellationMeasuredSize;
        	 
        	double *evmVsSymbol;	 
        	unsigned evmVsSymbolSize;
        	
        	double *pilotMagVsSymbol;		
        	unsigned pilotMagVsSymbolSize;
        	
        	double *pilotPhaseVsSymbol;
        	unsigned pilotPhaseVsSymbolSize;
        	
        	
        	double *ltfIdeal;
        	unsigned ltfIdealSize;
        	
        	double *ltfMeasured;
        	unsigned ltfMeasuredSize;
        	//-
        	
        	double sampleRateUsed;
        	
        	double evmRmsPct;
        	double evmRmsDb;
        	
        	bool ampTrack;
        	bool phaseTrack;
        	bool triggered;
        	
        	unsigned syncWindow;	//Window over which the demod synchronizes, starting at the beginning of the capture
        	unsigned syncLoc;		//Location of the sync. 
        	
        	unsigned numTrainSyms;
        	
        };
        typedef struct _OfdmData OfdmData;
        
        
        #ifdef UNISON_LIB    
          int UnisonDspInfo(std::string &build_date, std::string &build_time, int &version, std::string &notes);
        #endif
          
        #ifdef UNISON
            int Dot11nDemodDbl(double *msr_data, unsigned long MSR_SZ, double *ref_ary, unsigned long REF_SZ, int channel_type, int amp_track, double F_if, double FS, int equalizer_training,int TRIGGER, double *results, double *constellation, unsigned long CON_SZ, unsigned char debug_switch, OfdmData *data, FftInterface *fftAlgo);
            int DeshuffleDbl(double *shuffle_array, unsigned long shuffle_size, unsigned long bin_stride, FftInterface *fftAlgo);
            int DeshuffleToCplxDbl(double *shuffle_array, unsigned long shuffle_size, double *complex_out_array, unsigned long complex_out_size,unsigned long if_bin, unsigned long bin_stride, FftInterface *fftAlgo );
            int DeshuffleToCplxDbl2(double *shuffle_array, unsigned long shuffle_size, double *complex_out_array, unsigned long complex_out_size,unsigned long if_bin, unsigned long bin_stride, FftInterface *fftAlgo );
        #endif
        
        namespace DOT11DEMOD
        {
        
        
        
        /******************************************
        Misc Math Functions
        *******************************************/
        float dc_via_lin_reg_slice(float* x_arr, float* y_arr, long xstart, long xstop, long ystart, long ystop);
        void generate_ramp(long samples, float start_val, float stop_val, float* ramp_array);
        float gain_via_lin_reg_slice(float* x_arr, float* y_arr, long xstart, long xstop, long ystart, long ystop);
        void Least_squares_fit (float *y_values, float *x_values, float * res, unsigned long nelm);
        int Next_size_power_of_two(int in_size);
        bool AreWe_size_power_of_two(int in_sz);
        void JK_Delay_Array_Int(float* in_array, float* out_array, int delay_pts, long elements);
        void xtreme(float* in_ary, float out_ary[4], long elements);
        void xtreme_range(float* in_ary, float out_ary[4], long start, long stop);
        int Compute_bin_number (float msr_freq, float Fsampling, int num_samples);
        void Plot_constellation_new (float *i_array, float *q_array, int n_elems, float *constellation);
        float Find_waveform_peak (float * in_ary, int n_elems);
        int What_size_power_of_two(int in_sz);
        
        
        /****************************************
        Misc Debug Functions
        *****************************************/
        void zlog (char * buf);
        void Warn (char * buf);
        void Dump_array(float *array, unsigned long sz);
        void Dump_array2(float *array, unsigned long sz);
        
        
         /***********************
        Demod Specific Routines
        ***********************/
        void decimate_complex_f(float *big_ary, unsigned long big_sz, float *small_ary, unsigned long small_sz, FftInterface *fftAlgo);
        //void Downconvert_f(float *in_ary, float *i_array, float *q_array, float carrier_freq, float fsamp, float fbw, unsigned long nelm, FftInterface *fftAlgo);
        void decimate_f (float  *big_ary, unsigned long big_size, float *small_ary, unsigned long small_sz, FftInterface *fftAlgo);
        //float calc_evm(float *cmplx_fft_in, float *cmplx_fft_ref, unsigned long c_size, int sym_Id);
        //float calc_evm_2(float *cmplx_fft_in, float *cmplx_fft_ref, unsigned long c_size, int sym_Id, float *iq_offset);
        void Downconvert_decimate_f(float *in_ary, float *i_array, float *q_array, float carrier_freq, float fsamp, int out_pts, int nelm, FftInterface *fftAlgo);
        
        int Dot11n_Demod(float *msr_data, unsigned long MSR_SZ, float *ref_ary, unsigned long REF_SZ, int channel_type, int amp_track, float F_if, float FS, int equalizer_training,int TRIGGER, float *results, float *constellation, unsigned long CON_SZ, float *debug_array, unsigned char debug_switch,  OfdmData *data, FftInterface *fftAlgo);
        unsigned long analyze_channel_cmplx_2( float *ref_iq, float *sum_iq, float *imp_resp, unsigned long num_harm, unsigned long len , FftInterface *fftAlgo);
        int dot11n_calc_evm(float *cmplx_fft_in, float *cmplx_fft_ref, int cfft_sz, int *pilots, int num_pilots,int num_subcarriers,bool amplitude_track,bool phase_track, float *evm_result,  float &pilotAmp, float &pilotPhase, FftInterface *fftAlgo);
        
        
        //int DownsampleShiftMakeComplex(float *in_ary, unsigned long in_size,unsigned long shift_bin, float *out_ary, unsigned long out_size, FftInterface *fftAlgo);
        
        int DeshuffleModuloNyquist(float *shuffled_time, unsigned long in_size, unsigned long bin_stride, FftInterface *fftAlgo);
        int DeshuffleModuloNyquist2(float *shuffled_time, unsigned long in_size, unsigned long bin_stride);
        int DeshuffleToComplex(float *shuffled_time, unsigned long in_size, float *complex_out, unsigned long out_size, unsigned long bin_stride, unsigned long if_bin, FftInterface *fftAlgo);
        int DeshuffleToComplexOriginal(float *shuffled_time, unsigned long in_size, float *complex_out, unsigned long out_size, unsigned long bin_stride, unsigned long if_bin, FftInterface *fftAlgo);
         
        }

    }; // namespace APPS
};     // namespace UTL
