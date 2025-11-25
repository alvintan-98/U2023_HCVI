///////////////////////////////////////////////////////////////////
//Name:          LtemDemodDsp.h
//Purpose:       LTE-M Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2018
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           May 30, 2016   Created		 
///////////////////////////////////////////////////////////////////
#pragma once


 /***************************************************************************
                          LTE_DSP.h  -  description
                             -------------------
    begin                : Tues OCT 13 2009  by JKondel
    * 					  : Jun 18 2014	Added stuff for static build
 ***************************************************************************/
 
#include <string>
#include "DemodBase.h"
#include <complex>
#include <vector>
#include <map>
 
namespace UTL {
    namespace APPS {

        #define xLTE_MAX_SYM_SZ     7
        
        #define ary_16k                         1024*16
        #define max_sym_sz                 280
        //#define max_one_block_sz         1024*32
        //#define max_one_block_sz_c      2*max_one_block_sz
        #define xN_sc_RB                      12
         
        class Timer;
         
        class LtemDemodulator: public DemodulatorBase
        {
        public:
        		LtemDemodulator(FftInterface *fftAlgo);
        		
        		
        		virtual ~LtemDemodulator();
        		
        		 
        		virtual void SetParams(double *msr_datax, unsigned long MSR_SZx, double *ref_aryx, unsigned long REF_SZx, unsigned long BWx, unsigned long CP_TYPEx, unsigned long DIRECTIONx,unsigned long TRIGGERx,  double F_IFx, double SAMPLE_RATEx,   double *constellationx, unsigned long CON_SZx);
        		virtual void SetParams(double *msr_datax, unsigned long MSR_SZx, double *ref_aryx, unsigned long REF_SZx, unsigned long BWx, unsigned long CP_TYPEx, unsigned long DIRECTIONx,unsigned long TRIGGERx,  double F_IFx, double SAMPLE_RATEx,   double *constellationx, unsigned long CON_SZx, int subcarrierSpacing );
        		virtual void SetDcOffsetTracking(const bool &enableDcOffsetTracking){m_enableDcOffsetTracking = enableDcOffsetTracking;};
        		virtual void SetDataEqualizer(const bool &enableDataEqualizer){m_enableDataEqualizer = enableDataEqualizer;};
        		virtual void SetIQImbalanceEstimation(const bool &enableIQImbalanceEst){m_enableIQImbalanceEstimation = enableIQImbalanceEst;};
        		virtual void SetCfoCorrection(const bool &enableCfoCorrection){m_FreqEstimation=enableCfoCorrection;};
        		virtual void SetEvmWindow(const bool &enableEvmWindow){m_evmWindow = enableEvmWindow;};
        		
        		virtual void SetDebug(const bool &enableDebug){m_debugit = enableDebug;};
        		
        		virtual bool GetDcOffsetTracking(){return(m_enableDcOffsetTracking);};
        		virtual bool GetDataEqualizer(){return(m_enableDataEqualizer);};
        		virtual bool GetCfoCorrection(){return(m_FreqEstimation);};
        		
        		virtual int RunCalc();
        		virtual bool CheckParams();
        		
        		
        		virtual double GetEvmResult();
        		virtual double GetDataEvmResult();
        		virtual double GetIQOffsetResult();
        		virtual double GetGainImbalance();
        		virtual double GetQuadratureError();
        		virtual double GetCfoResult();
        		
        		virtual double GetPhaseErrorResult();
        		virtual double GetMagErrorResult();
        		
        		
        		virtual double  GetMaxDataEvm();
        		virtual int		GetMaxDataEvmLocation();
        		
        		
        		
        		double GetRmsEvmHiWindowResult();
        		double GetRmsEvmLoWindowResult();
        		double GetMagErrorHiWindowResult();
        		double GetMagErrorLoWindowResult();
        		double GetPhaseErrorHiWindowResult();
        		double GetPhaseErrorLoWindowResult();
         	
        		
        		virtual std::vector< std::vector<double> > GetFastReferenceData();
        		virtual void SetFastReferenceData(const std::vector< std::vector<double> > &data);
        		virtual void SetBuildFastReference(const bool &saveFastRef){m_SaveReferenceData = saveFastRef;};
        		virtual void SetUseFastReference(const bool &useFastRef){m_UseFastReferenceData = useFastRef;};
         
         private:
        	 
        	 
        	 //Make these constructors private, dont want to allow copying
             LtemDemodulator(const LtemDemodulator& that);
             LtemDemodulator& operator=(const LtemDemodulator& that);
         
        		void Init();
         
        	///////
        		double m_evmResult;
        		double m_dataEvmResult;
        		double m_IQOffset;
        		double m_gainImbalance;
        		double m_quadError;
        		double m_freqError;
        		
        		double m_magError;
        		double m_phaseError;
        		
        		//New Gets for evm min max window
        		double m_evmRmsHiWindow;
        		double m_evmRmsLoWindow;
        		
        		double m_magErrorHiWindow;
        		double m_magErrorLoWindow;
        		
        		double m_phaseErrorHiWindow;
        		double m_phaseErrorLoWindow;

				int m_subcarrierSpacingEnum;
				int m_Nfft20M;
				int m_cpSizeFirst;
				int m_cpSizeElse;
				double m_subcarrierSpacing;
				double m_slotTimeDuration;
        		
        		
        		bool m_FreqEstimation;
        		
        		double m_maxDataEvm ;
                int m_maxDataEvmLoc;
        		
        		int m_numSlotBlocks;
        	//////
        		bool m_timeProfiler;
        		std::map<std::string, double> m_timeMap;
        		Timer *m_timer;
        	
        		//std::vector<double> m_ReferenceData;
        		
        		std::vector< std::vector<  double  > > m_FastReferenceData;
        		bool m_SaveReferenceData;
        		bool m_UseFastReferenceData;
        		
        		void WriteRefDataFile();
         
        		bool AllocateMemory();
        		void CleanupMemory();
        		void InitPointers();
        		DemodulatorErrorCodes RunDemodulation();
        		
        		bool AllocateIqDeciC(const int &arraySize);
        		
        		
        		 
        		int  GetWindowLength(const double &sampleRate, const unsigned long &CP_TYPE);
        		
        		bool m_allocOk;
        		bool m_paramsSet;
        		bool m_free_iq_deci;
        		
        		bool m_enableDcOffsetTracking;
        		bool m_enableDataEqualizer;
        		bool m_enableIQImbalanceEstimation;
        		
        		unsigned long BLOCK_SIZE;
        	   int xN_rb_UL_max;
        		   int N_fft_sz;
        		   int N_FFT_ALLOC_SZ;
         
        		double *msr_data;
        		unsigned long MSR_SZ;
        		double *ref_ary;
        		unsigned long REF_SZ;
        		unsigned long BW;
        		unsigned long CP_TYPE;
        		unsigned long DIRECTION;
        		unsigned long TRIGGER;
        		double F_IF;
        		double SAMPLE_RATE;
        		double res_array;
        		double *constellation;
        		unsigned long CON_SZ;
        		
        		double rms_f (double * in, long nelm);
        		void cmulf (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel);
        		void absf (double *v1, long i1, double *v2,long i2, long nel);
        		void cmplx_divide( double *a, double *b, double *c, unsigned long nr_cmplx_elem );
        		void maxif (long *scal, double *v1,long i1, long nel);
        		DemodulatorErrorCodes cartesian_to_polar_f (double * addr, int n_elem, double * ansptr, bool  return_type);
        		double dc_via_lin_reg_slice(double* x_arr, double* y_arr, long xstart, long xstop, long ystart, long ystop);
        		double gain_via_lin_reg_slice(double* x_arr, double* y_arr, long xstart, long xstop, long ystart, long ystop);
        		void Least_squares_fit (double *y_values, double *x_values, double * res, unsigned long nelm);
        		void generate_ramp(long samples, double start_val, double stop_val, double* ramp_array);
        		void JK_Delay_Array_Int(double* in_array, double* out_array, int delay_pts, long elements);
        		bool AreWe_size_power_of_two(int in_sz);
        		void v_pick_f(double *a, unsigned long as,  unsigned long ai, double * b,  unsigned long bs,  unsigned long bi,  unsigned long n_elem);
        		int round_f(double val);
        		int Next_size_power_of_two(int in_size);
        		void v_mgsq_f (double * v1, long i1, double * v2, long i2, long nelm);
        		void  revrf_k(double *v1, long start, long i1, long nel);
        		void xtreme(double* in_ary, double out_ary[4], long elements);
        		void xtreme_range(double* in_ary, double out_ary[4], long start, long stop);
        		double abs_f(double in);
        		int Compute_bin_number (double msr_freq, double Fsampling, int num_samples);
        		double 	Find_waveform_peak (double * in_ary, int n_elems);
        		void decimate_complex_f(double *big_ary, unsigned long big_sz, double *small_ary, unsigned long small_sz);
        		void Downconvert_decimate_f(double *in_ary, double *i_array, double *q_array, double carrier_freq, double fsamp, unsigned long out_pts, unsigned long nelm);
        		double calc_evm_2(double *cmplx_fft_in, double *cmplx_fft_ref, unsigned long c_size, int sym_Id, double *iq_offset, double *phaseErrorTracking, double *magError, double *phaseError );
        		void LTE_half_subcarrier_offset(double *iq_ary, int in_sig_sz, int in_sym_sz, double offset_freq);
        		void LTE_dft_swap(double *dft_in, unsigned long IN_SZ, double *dft_out, unsigned long OUT_SZ);
        
        void CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg);
        void CarrierRotation(double *cplx, const int nelemcomplex, const double &phasedeg, const double &magscale);
        void PhaseUnwrapRad(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary );
        
        
        		void DcOffsetRemoval (std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,    int signalSize, double &sampleRate);
        		//void DcOffsetRemoval2(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int signalSize, double &sampleRate, const int &slotNum);
        		void DcOffsetRemoval2(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int fftSize, double &sampleRate, const int &slotNum, std::vector<int> &signalIndices);
        	//	void DcOffsetRemovalCfo(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int fftSize, double &sampleRate, const int &slotNum, std::vector<int> &signalIndices, const unsigned long CP_TYPE);
        	//	void DcOffsetRemoval3(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int signalSize, double &sampleRate, const int &slotNum);
        
        
        		void Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset);
        		void Least_squares_fit (std::vector<double> &y_values, std::vector<double> &x_values, double * res );
        void  TimeDelay(std::vector<double> &array, const double &sampleRate, const double &timeDelaySeconds);
        std::string  IntToString(const int &value);
        
        double EstimateCarrierPhaseFromEq(const std::vector< std::complex<double> > &msrfd, const std::vector< std::complex<double> > &reffd, const double &sampleRate, double &magScale);
        double LteFineCfoWithRef(std::vector< std::vector< std::complex<double> > > &msrFfts, std::vector< std::vector< std::complex<double> > > &refFfts, const int &syncIndex);
        double LteFineCfoWithRefNB2(std::vector< std::vector< std::complex<double> > > &msrFfts, std::vector< std::vector< std::complex<double> > > &refFfts, const int &syncIndex);
        
        //void CfoEstimatorSlot(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int fftSize, double &sampleRate, const int &slotNum,   std::vector<int> &signalIndices);
        double  CfoEstimatorSlot(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int fftSize, double &sampleRate, const int &slotNum,   std::vector<int> &signalIndices, const unsigned long &cpType);
        double  LteCalcFreqError(std::vector<double> &phaseErrors, const int &cpType);
        
        
         void  FrequencyCorrection(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection);
         //////
        	double m_carrierPhaseRadians;
        	int    m_sampleDelay;
        	double m_delayTime;
        	
        	bool m_evmWindow;
        	int m_windowLength;
         
         
        	double *conj;                  
            double *c;                     
            double *i_wave ;           
            double *q_wave ;           
            double *iq_deci_c;           
            double *iq_ref_deci_c;   
            double *in_ary_fft;         
            double *ref_ary_fft;       
            double *loc_msr_data ;
            double *loc_ref_ary ;
        
        
            double *tone_location ;
            double *tone_location1 ; 
            double *ref_cfft ;
            double *msr_cfft ;
            double *ref_cfft_swap ;
            double *msr_cfft_swap ;
            double *msr_corr ;
            double *ref_corr ;
            double *msr_corr_swap ;
            double *ref_corr_swap ;
         
            int    *gather_ary_int ;
            double  *hf_cfft ;
            double  *hf_cfftd ;
            
            double *numeratorAccum;
            double *denominatorAccum;
         
            
            double  *r_block_slot ;
            double  *m_block_slot ;
            double  *hsc_correction_inv ;
        	int *N_cp_length;
        	int *N_symbol_length;
        	
        	bool m_debugit;
        	
        	
        	int sym_sequence_ncp[7];
        	int sym_sequence_ecp[7];
        	int sym_sequence_ncp_dl[7];
        	int sym_sequence_ecp_dl[7];
        	
        	//    double ref_cfft_ary[7][ary_16k];
           // double msr_cfft_ary[7][ary_16k];
           // double ref_cdft_ary[7][ary_16k];
           // double msr_cdft_ary[7][ary_16k];
            
            double **ref_cfft_ary; 
            double **msr_cfft_ary; 
            double **ref_cdft_ary; 
            double **msr_cdft_ary; 
            double **hf_symbol_c;   //[max_sym_sz][2400];
            
            int symbol_indices[xLTE_MAX_SYM_SZ][2];
            int signal_indices[xLTE_MAX_SYM_SZ][2];
            int symbol_indices_osr[xLTE_MAX_SYM_SZ][2];
            int signal_indices_osr[xLTE_MAX_SYM_SZ][2];
            int symbol_indices_osr_c[xLTE_MAX_SYM_SZ][2];
            int signal_indices_osr_c[xLTE_MAX_SYM_SZ][2];
            
            
            
              double *	ia   ;
             double *   	qa  ;
              double *   	qar   ;
               double * 	iar  ;
        	double * delta_cfft;
        	//double * delta_mag;
        	//double * delta_phase;
        	
        	
        	   double evm_symbol[max_sym_sz];
        	   double phaseError_symbol[max_sym_sz];
        	   double magError_symbol[max_sym_sz];
        	
        	std::vector<int> signalIndices;
        	std::vector<double> phaseErrors  ;
        	std::vector<double> FreqErrorPerSlot  ;
        	 
        };

    }; // namespace APPS
};     // namespace UTL
