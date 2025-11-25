///////////////////////////////////////////////////////////////////
//Name:          Dot11Dsp.h
//Purpose:       802.11a/g/n/ac/p/j Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2015
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           May 12, 2015   Created		 
///////////////////////////////////////////////////////////////////
#pragma once

  
#include <string>
#include "DemodBase.h"
#include <vector>

namespace UTL {
    namespace APPS {

        //TOODO: BRING IN BRCM VERSION
        
        //EvmVsSymbol
        //EvmVsSubcarrier
        //Equalizer MAG
        //Equalizer Phase
        //CommonPilotPhase Vs Symol 
        //CommonPilotMag Vs Symbol
        //Constellation
        
        
        class Dot11Demodulator: public DemodulatorBase
        {
        public:
        		Dot11Demodulator(FftInterface *fftAlgo);
        		virtual ~Dot11Demodulator();
        		
        		
        		
        		virtual void  SetParams(double *msr_datax,  long MSR_SZx, double *ref_aryx,   long REF_SZx, int channel_typex, int trackingx, double F_ifx, double FSx, int equalizer_trainingx,int TRIGGERx);  //, double *constellationx,  long CON_SZx);
        		
        		
        		virtual int RunCalc();
        		virtual bool CheckParams();
        		
        		
        		
        		/////////////
        		//Results below
        		/////////////
        		virtual double GetEvmResult(const bool &returnInDb = false);
        		virtual int GetSyncSampleLocation(){return(syncLocSample);};
        		virtual double GetPeakSymbolEvm(const bool &returnInDb = false);
        		virtual int GetPeakEvmSymbol(){return(m_peakEvmSymLoc);};
        
        
        		virtual int GetConstellationSize(){return(constellationRef.size());};		//Measure and Reference constellations will always be the same size
        		virtual void CopyConstellationMsr(double *constellationArray, const int &arraySize);
        		virtual void CopyConstellationRef(double *constellationArray, const int &arraySize);
        		
        		
        		virtual int GetNumSymbolsAnalyzed(){return(sym_count);};
        		virtual void CopyEvmVsSymbol(double *evmVsSymbolArray, const int &arraySize);
        		virtual void CopyPilotPhaseVsSymbol(double *pilotPhasesArray, const int &arraySize);
        		virtual void CopyPilotMagVsSymbol(double *pilotMagArray, const int &arraySize);
        		
        		
        		virtual int GetMeasureTimeDomainSize(){return(c_size);};
        		virtual void CopyMeasureTimeDomain(double *timeDomainArray, const int &arraySize);
        		virtual void CopyReferenceTimeDomain(double *timeDomainArray, const int &arraySize);
        		 
        		 
        		virtual int GetCfftSize(){return(cfft_sz);}
        		virtual int GetNumTones(){return(num_tones);}
        		virtual void CopyChannelResponseCplx(double *chanResponseArray, const int &arraySize);
        		
        		virtual int GetNumSd(){return(OFDM_n_N_sd);};
         
        
         
         private:
         
         
        	///////
        		double m_evmResults[2];
        		double m_peakEvmSym;
        		int m_peakEvmSymLoc;
        	
        	//////
         
         
        		bool AllocateMemory();
        		bool AllocateIqDeciC(const int &arraySize);
        
        		void CleanupMemory();
        		void InitPointers();
        		DemodulatorErrorCodes RunDemodulation();
        		
        		
        		void SetTrackingParams(const int &tracking, bool &ampTrack, bool &phaseTrack, bool &freqTrack);
        		
        		
        	 
                    
                    
        		void SetChannelParams( const int &channel, int &fft_sz, int &OFDM_n_N_sd, int &OFDM_n_N_st, int &guard_int, double &calc_sample_rate, int *train_locs, int &num_train_syms, int &ofdm_data_start);
        		void SetPilotLocations(const int &channel_type, int *x_pilot_ary, int &OFDM_n_N_sp);
        		
        		int Compute_bin_number (double msr_freq, double Fsampling, int num_samples);
        		double abs_f(double in);
        		int round_f(double val);
        		void v_mgsq_f (double * v1, long i1, double * v2, long i2, long nelm);
        		void revrf_k(double *v1, long start, long i1, long nel);
        		void cmulf (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel);
        		void absf (double *v1, long i1, double *v2,long i2, long nel);
        		void maxif (long *scal, double *v1,long i1, long nel);
        		void decimate_complex_f(double *big_ary, unsigned long big_sz, double *small_ary, unsigned long small_sz);
        		void Downconvert_decimate_f(double *in_ary, double *i_array, double *q_array, double carrier_freq, double fsamp, unsigned long out_pts, unsigned long nelm);
        		void v_pick_f(double *a, unsigned long as,  unsigned long ai, double * b,  unsigned long bs,  unsigned long bi,  unsigned long n_elem);
        		void JK_Delay_Array_Int(double* in_array, double* out_array, int delay_pts, long elements);
        		unsigned long analyze_channel_cmplx_2( double *ref_iq, double *sum_iq, double *imp_resp, unsigned long num_harm, unsigned long len );
        
        		void	cmplx_divide( double *a, double *b, double *c, unsigned long nr_cmplx_elem );
        		
        		int dot11n_calc_evm(double *cmplx_fft_in, double *cmplx_fft_ref, int cfft_sz, int *pilots, int num_pilots,int num_subcarriers,bool amplitude_track, bool phase_track,double *evm_result, double &pilotAmp, double &pilotPhase);
        
        		DemodulatorErrorCodes cartesian_to_polar_f (double * addr, int n_elem, double * ansptr, bool  return_type);
        
        		void Least_squares_fit (double *y_values, double *x_values, double * res, unsigned long nelm);
        		void rampf(double start, double inc, double *v1,long i1, long nel);
        		void setf(double * scal, double *v1, long i1, long nel);
        		int f_polar_to_cartesian(double * addr, long nelm, double * ansptr, bool accept_type ,unsigned long arr_dim);
        		double rms_f (double * in, long nelm);
        
        
        		
        	 
        		
        		bool m_allocOk;
        		bool m_paramsSet;
        		bool m_free_iq_deci;
        		
        		
        		//Parameters used in the calculation that we might need afterwards
        		int     cfft_sz;
        		int     sym_count;
        		int     c_size;		//complex size of measure after downconversion and decimation
        		int 	syncLocSample;
        		int     evm_sym_start;
        		int     evm_sym_end;
        		
        		int     OFDM_n_N_sd;
        		int     OFDM_n_N_st;
        		int     OFDM_n_N_sp;
        		    
        		//stuff we will eventually return to the user
        		double *hf_cfft;		//size is cfft_sz
        		double *evm_symbol;		//size is at least sym_count
        		
        		
        		
        		std::vector<double> constellationMsr;
        		std::vector<double> constellationRef;
        		
        		std::vector<double> pilotMags;
        		std::vector<double> pilotPhases;
        
         
        	//////
        	//Params
        	/////
        		double *msr_data;
        		long MSR_SZ;
        		double *ref_ary;
        	//	double *constellation;
        	//	long CON_SZ;
        		long REF_SZ;
        		int channel_type;
        		int tracking;
        		double F_if;
        		double FS;
        		int equalizer_training;
        		int TRIGGER;
         
        
        		 
        
         
         //////
         
           int     gather_ary_int[4096];
            int     num_tones;
            int     num_tones_c;
         
         
        	double *conj ;                 
            double *c ;                    
            double *i_wave  ;           
            double *q_wave  ;          
            double *iq_deci_c ;     			//This has the measured, shifted and decimated data     
            double *iq_ref_deci_c ;     
            double *in_ary_fft ;         
            double *ref_ary_fft ;       
            double *loc_msr_data ;
            double *loc_ref_ary ;
            
        
            
         
        	
        	bool debugit;
        	 
        };

    }; // namespace APPS
};     // namespace UTL         
