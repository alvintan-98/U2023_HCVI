#ifndef _INTERNAL_EVM_H_
#define _INTERNAL_EVM_H_

namespace LTXC
{
	//-----------------------------------------------------------------------------
	//!
	//! This is the interface definitions for a general purpose EVM library.
	//!
	//-----------------------------------------------------------------------------

	namespace Evm
	{                               
		const int CONS_PARAM = 1;
		const int EVM_PARAM  = 2;
		const int RMS_PARAM  = 4;
		const int OFDMA_MAX_SYMBOL = 95;

       #define  MAX_SYMBOLS 2048*4*4

		void DspChanImb(const double *InputArray, int InputArrayCount, double SampleRate, 
						double *OutputMagArray, bool DegNotRad, bool WindowOn, double *Results);

		void Demodulation80211b(const double *sig_arr, unsigned int sig_len,
								const double *fil_arr, unsigned int fil_len,
								unsigned int oversample,
								int data_rate,
								double *evm_pk,
								int flag = 0,
								double *rms_addr = 0,                            
								double *con_addr = 0, unsigned int con_size = 0, 
								double *evm_addr = 0, unsigned int evm_size = 0); 

		void Demodulation80211b(const double *sig_arr, unsigned int sig_len,
								const double *fil_arr, unsigned int fil_len,
								unsigned int oversample,
								int data_rate,
                                double *results_arr,
                                const bool  freq_correction,
								int *calc_constal_elems,
								int flag = 0,
								double *con_addr = 0, unsigned int con_size = 0, 
								double *evm_addr = 0, unsigned int evm_size = 0);
        
		void PhaseNoiseCalculation(const double *signal_array, int in_size, 
								   double sample_rate, double *freq_msr, double video_bw, 
								   const double *offset_freq_ary, int in_freq_sz, 
								   bool window_on, int return_what, double *out_data, int out_sz);

		double OfdmEvm(double *in_ary, const double *ref_ary, int in_size, 
					   double sample_rate, int num_symbols, double *constell = 0);

	};
};

#endif //_INTERNAL_EVM_H_
