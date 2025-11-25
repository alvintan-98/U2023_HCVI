///////////////////////////////////////////////////////////////////
//Name:          NR5GDemodDsp.h
//Purpose:       5G NR uplink Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2018
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep  11, 2018   Created
///////////////////////////////////////////////////////////////////
#pragma once


 
 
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
        #define xLTE_75Khz_F0             75000.0
        class Timer;
        
        
        enum NR_DMRS_DURATION{DMRS_SINGLE_SYMBOL, DMRS_DUAL_SYMBOL};  
        enum NR_DMRS_CONFIG_TYPE{DMRS_CONFIG_TYPE1, DMRS_CONFIG_TYPE2};
        enum NR_DMRS_TYPEA_POS{DMRS_TYPEA_POS2, DMRS_TYPEA_POS3};
        
        enum NR_PUSCH_MAPPING_TYPE{PUSCH_MAPPING_TYPEA, PUSCH_MAPPTING_TYPEB};
        
        enum NR_CP_TYPE{NR_NCP, NR_ECP};
        //IMPORTANT: enums CH_BW_35M and CH_BW_45M added at the end for backwards compatibility. Do not change!
        enum NR_CHANNEL_BW{CH_BW_5M = 0, CH_BW_10M, CH_BW_15M, CH_BW_20M, CH_BW_25M, CH_BW_30M, CH_BW_40M, CH_BW_50M, CH_BW_60M, CH_BW_70M, CH_BW_80M, CH_BW_90M, CH_BW_100M, CH_BW_200M, CH_BW_400M, CH_BW_35M, CH_BW_45M};
        enum NR_FREQUENCY_RANGE{FR1, FR2};
        
        
        enum NR_NUMEROLOGY{MU_0, MU_1, MU_2_NCP, MU_2_ECP, MU_3, MU_4};  //15KHz, 30KHz, 60KHz NCP, 60KHz ECP, 120KHz, 240KHz
        
        enum NR_SYNCHRONIZATION{FREE_RUN_SYNC, TRIGGERED_SYNC, TRIGGERED_BURST_SYNC};
        
        
        class NrSymbolParam
        {
        	public:
        		NrSymbolParam();
        		NrSymbolParam(const NR_CP_TYPE &cpType, const int &symbolIndex, const double &sampleRate, const int &mu);
        		virtual ~NrSymbolParam(){};
        		
        		void SetTimingOffsetSamples(const int &offsetSamples);
        		int GetTimingOffsetSamples();
        		
        		int GetFftSize();
        		int GetSymbolSize();
        		int GetCpSize();
        		
        		int GetDataStartIndex();
        		int GetStopIndex();
        		int GetStartIndex();
        	
        	
        	private:
        		int m_OffsetSamples;
        		double m_SampleRate;
        		int m_Mu;
        		int m_SymbolIndex;
        		
        		
        		int m_FftSize;
        		int m_SymbolSize;
        		int m_CpSize;
        		
        		int m_DataStartIndex;
        		int m_StopIndex;
        		int m_StartIndex;
        		
        		bool m_IsLongCp;
        	
        };
        
        
        
        class NrConfiguration
        {
        	public:
        		NrConfiguration();
        		NrConfiguration(const double &sampleRate, const int &numSamples, const NR_NUMEROLOGY &numerology, const NR_CHANNEL_BW &channelBandwidth, const NR_FREQUENCY_RANGE &freqRange);
        		~NrConfiguration();
        	
        	
        		void Initialize();
        		void SetSyncOffsetSamples(const int &offsetSamples); //Set the offset samples after synchronization
        		
        		bool ValidateParams();
        		
        		int GetMaxResourceBlocks(); //Get the maximum resource blocks fro this numerology and bandwidth
        		double GetMaxBandwidth();  //Get the maximum bandwidth for this numerology and channel bandwidth
        		double GetSubcarrierSpacing();  //Get the subcarrier spacing given the configured numerology
        		
        		
        		int GetSymbolParams(std::vector< NrSymbolParam > &params);  //retrieve all symbol params
        		NrSymbolParam  GetSymbolParams(const int &symbolIndex); //retrieve the params for a particular symbol
        		
        		int GetNumSymbols(){return(m_SymbolParams.size());};
        		int GetNumSymbolsPerSlot(){return(14);};
        		
        		int GetFFTSize();
        		
        		
        		std::vector<int> GetDmrsSymbolsWithinSlot(const NR_DMRS_DURATION &duration, const NR_DMRS_CONFIG_TYPE &configType, const int &dmrsAddPos, const NR_PUSCH_MAPPING_TYPE &puschMapping, const NR_DMRS_TYPEA_POS &typeAPos, const bool &freqHop, const int &startSymbol, const int &lastSymbol);
        		
        		std::vector<int> GetDmrsSubcarrierMapping(const bool &transformPrecodingEnabled, const NR_DMRS_CONFIG_TYPE &configType, const int &antennaPortNum,  const int &numAllocatedSubcarriers);
        			
        	private:
        		double m_SampleRate;
        		double m_NumSamples;
        		NR_NUMEROLOGY m_Numerology;
        		NR_CP_TYPE m_CpType;
        		
        		NR_CHANNEL_BW m_ChannelBandwidth;
        		NR_FREQUENCY_RANGE m_FreqRange;
        		
        		int m_Mu;
        		int m_OffsetSamples;
        		
        		
        		std::vector<NrSymbolParam> m_SymbolParams;
        	
        	
        	
        	
        	
        };
        
        
        
        
        class symParams
        {
        	public:
        		int sigStartIndex;
        		int sigStopIndex;
         		int sigStartIndexC;
        		int sigStopIndexC;
        	
        	
        };
        
        
         
        class NR5GDemodulator: public DemodulatorBase
        {
        public:
        		NR5GDemodulator(FftInterface *fftAlgo);
        		virtual ~NR5GDemodulator();
        		
        	 
        		
         		virtual void SetParams(const	double *msr_datax, unsigned long MSR_SZx, 
        								const double *ref_aryx,  unsigned long REF_SZx,   
        								const NR_SYNCHRONIZATION &synchronizationType,  
        								const double &SampleRate, 
        								const NR_NUMEROLOGY &numerology, 
        								const NR_CHANNEL_BW &channelBandwidth, 
        								const NR_FREQUENCY_RANGE &frequencyRange, 
        								const NR_DMRS_CONFIG_TYPE &dmrsConfigType, 
        								const int &dmrsAddPos, 
        								const NR_PUSCH_MAPPING_TYPE &puschMapping, 
        								const NR_DMRS_TYPEA_POS &typeAPos, 
        								const NR_DMRS_DURATION &dmrsDuration, 
        								const bool enableTransformPrecoding,
        								const int &calcId,
        								const bool enableDebugPlots,
        								const bool enableDcOffsetCompensation,
        								double *constellationx, unsigned long CON_SZx 
        								);
        		
                // for Precompute data: 
        		virtual void SetRefSymbolData(const std::complex<double> *refSymData, int sizeRefSymData);//, const int & totalNumSymbCache, const int &fftSizeCache);
     		
        		
        		virtual void SetDcOffsetTracking(const bool &enableDcOffsetTracking){m_enableDcOffsetTracking = enableDcOffsetTracking;};
        		virtual void SetDataEqualizer(const bool &enableDataEqualizer){m_enableDataEqualizer = enableDataEqualizer;};
        		virtual void SetIQImbalanceEstimation(const bool &enableIQImbalanceEst){m_enableIQImbalanceEstimation = enableIQImbalanceEst;};
        		virtual bool GetDcOffsetTracking(){return(m_enableDcOffsetTracking);};
        		virtual bool GetDataEqualizer(){return(m_enableDataEqualizer);};
        		
        		
        		virtual void SetDebugLevel(const int &debug);
        		
        		virtual void SetSaveConstellation(const bool enbConst){m_enableConstellation = enbConst;};
        		
        		virtual int RunCalc();
        		virtual bool CheckParams();
        		
        		
        		virtual double GetEvmResult();
        		virtual double GetDataEvmResult();
        		virtual double GetDmrsEvmResult();
        		virtual double GetIQOffsetResult();
        		virtual double GetGainImbalance();
        		virtual double GetQuadratureError();
          virtual int    GetConstellationSize();
          virtual int    GetDemodStatus();
        		
        		
        		virtual double  GetMaxDataEvm();
        		virtual int		GetMaxDataEvmLocation();
        		
        		virtual std::vector< std::vector<double> > GetFastReferenceData();
        		virtual void SetFastReferenceData(const std::vector< std::vector<double> > &data);
        		virtual void SetBuildFastReference(const bool &saveFastRef){m_SaveReferenceData = saveFastRef;};
        		virtual void SetUseFastReference(const bool &useFastRef){m_UseFastReferenceData = useFastRef;};
        		
          virtual std::vector<double>   GetDataEvmVsSymbol();
          virtual std::vector<double>   GetDataEvmVsSlot();
          virtual std::vector<double>   GetDmrsEvmVsSymbol();
          virtual std::vector<double>   GetDmrsEvmVsSlot();
          virtual int                   GetNumberOfDataSymbolsAnalyzed();
          virtual int                   GetNumberOfDataSlotsAnalyzed();
          virtual int                   GetNumberOfDmrsSymbolsAnalyzed();
          virtual int                   GetNumberOfDmrsSlotsAnalyzed();
         
         private:
         
        		void Init();
        		
        		
        		
        	
        	NrConfiguration *m_Configuration;	 
        
           bool m_enableDcOffsetTracking;
           bool m_enableConstellation;          // if true, enable the saving of the constellation for plotting later
            
            NR_SYNCHRONIZATION m_SyncType;
            double m_SampleRate;
            NR_NUMEROLOGY m_Numerology;
            NR_CHANNEL_BW m_ChannelBandwidth;
            NR_FREQUENCY_RANGE m_FrequencyRange;
            NR_DMRS_CONFIG_TYPE m_DmrsConfigType;
            int m_DmrsAddPos;
            NR_PUSCH_MAPPING_TYPE m_PuschMapping;
            NR_DMRS_DURATION m_DmrsDuration;
            NR_DMRS_TYPEA_POS m_DmrsTypeAPos;
            bool m_TransformPrecoding;
        		
        	bool m_DebugPlots;
        	bool m_TimeIt;
        		
        	std::vector<std::complex<double> > m_Ffts;
        	std::vector< std::vector<int> > m_Subcarriers;
        	std::vector< NrSymbolParam > m_Params;
        	std::vector< NrSymbolParam > m_ParamsRef;
        	std::vector<int> m_subcarrierCounter;
        	
        	
        	
        	std::vector< std::complex <double> > m_Hf;
        	std::vector< std::complex <double> > m_HfNumeratorAccum;
        	std::vector< std::complex <double> > m_HfDenominatorAccum;
        	
        	std::vector<int> m_dmrsSymbols;
        	
        	
        	int m_numberOfDataSymbols;
        	int m_numberOfDmrsSymbols;
        	int m_numberOfDataSlots;
        	int m_numberOfDmrsSlots;
        	std::vector<double> m_DataEvmVsSymbol;
        	std::vector<double> m_DmrsEvmVsSymbol;
        	
        	std::vector<double> m_DataEvmVsSlot;
        	std::vector<double> m_DmrsEvmVsSlot;
        	
        	std::map<unsigned, unsigned> m_FftSizeMap;	
        	
        	int m_CalcId;
        	
        	int m_CurrentSymbol;
        	int m_FftSize;
        	int m_BackoffSamples;
        	int m_ConstelN;
        	
        	
        	unsigned FindFftSize(const unsigned &value, const bool &allowLargerSize);
        	bool IsGoodFftSize(const unsigned &value);
        	bool IsPowerOfTwo(const unsigned& value);
        	void  WriteComplexFile(std::string &filepath, double *cplxDataArray, const int c_size, const double &xScale = 1.0, const double &xOffset = 0.0);
        	void  WriteComplexFile(std::string &filepath,  std::vector< std::complex<double> > &cplxDataArray,  const double &xScale = 1.0, const double &xOffset = 0.0);
        	void  WriteFile(std::string &filepath,  std::vector< double > &DataArray,  const double &xScale = 1.0, const double &xOffset = 0.0);
        	void  WriteComplexFile(std::string &filepath,  std::complex<double> *cplxDataArray, const int c_size, const double &xScale = 1.0, const double &xOffset = 0.0);
       	 void  WriteComplexFile(std::string &filepath, const std::complex<double> *cplxDataArray, const int c_size, const double &xScale = 1.0, const double &xOffset = 0.0);
        	std::string  toString(const int &value);
        	
        	DemodulatorErrorCodes	FrameSynchronization();
        	
        	//Process one slot of data. The symbols argument specifies the number of the number of active symbols
        	//within the slot for the case where a subset of symbols are used. 
        	void ProcessSlotBlock(const int &slotBlockIndex, const int &symbols =  14);
        	
        	//Presize the fft vectors. The optional symbols argument specifies the nuymber of active symbols for the case wehre a subset of the symbols are used per slot. 
        	//void PresizeSymbolStorage(const int &symbols = 14);
        	void AccumulateChannelEstimate(const int &numSubcarriers, std::vector<int> &subcarrierMap, const int &symbolIndex);
        	void BuildChannelEstimate();
        	void CorrectChannelResponse();
        	double EstimateDc(  );
        
        	//int SubcarrierDetection(double *cplxSymbolFd, const int &sz, const double &threshold, std::vector<int> &subcarrierMap, std::vector<int> &subcarrierAccumulator);
         int SubcarrierDetection(const std::complex<double>* cplxSymbolFd, const double &threshold, std::vector<int> &subcarrierMap, std::vector<int> &subcarrierAccumulator,  const int &slot, const int &symbol);        
        
        	double  RemoveDmrsSubcarriers(const std::vector<int> &allSubcarriers,   std::vector<int> &dmrsSubcarriers, std::vector<int> &dataOnlySubcarriers);
        	double CalcEvm(std::vector<std::complex<double> > &cplxIn, std::vector<std::complex<double> > &cplxRef, int sym_Id  );
        	double  rms (std::vector<double> &vec);
        				
        	//void  CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg, const double &magsscale);
        
        
        
        	double m_RmsEvm;
        	double m_RmsEvmData;
        	double m_RmsEvmDmrs;
        	double m_IQOffset;
        
        		
         
        	///////
        		double m_evmResult;
        		 double m_dataEvmResult;
        		
        		double m_gainImbalance;
        		double m_quadError;
        		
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
        		
        		DemodulatorErrorCodes RunDemodulation3();
        		
        		bool AllocateIqDeciC(const int &arraySize);
        		
        		bool m_allocOk;
        		bool m_paramsSet;
        		bool m_free_iq_deci;
        		
        		//bool m_enableDcOffsetTracking;
        		bool m_enableDataEqualizer;
        		bool m_enableIQImbalanceEstimation;
        		
        		unsigned long BLOCK_SIZE;
        	   int xN_rb_UL_max;
        		   int N_fft_sz;
        		   int N_FFT_ALLOC_SZ;
         
        		const double *msr_data;
          const std::complex<double> *m_msr_data; // pointer for the array containing the measured time domain / baseband signal measured
          std::complex<double> *local_msr_data;      // to be used to store the time domain for FREE RUN and TRIGGERED modes
        		unsigned long MSR_SZ;
          const std::complex<double> *m_reference; // pointer for the array containing the reference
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
        	//	double calc_evm_2(double *cmplx_fft_in, double *cmplx_fft_ref, int c_size, int sym_Id, double *iq_offset);
        	//	void LTE_half_subcarrier_offset(double *iq_ary, int in_sig_sz, int in_sym_sz, double offset_freq);
        	//	void LTE_dft_swap(double *dft_in, unsigned long IN_SZ, double *dft_out, unsigned long OUT_SZ);
        
        void CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg);
        void CarrierRotation(double *cplx, const int nelemcomplex, const double &phasedeg, const double &magscale);
        void CarrierRotation(std::complex<double> *cplx, const int nelemcomplex, const double &phasedeg);
        void PhaseUnwrapRad(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary );
        void PhaseUnwrapRadMapped(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary, std::vector<double> &weightArray );
        
        
        		void DcOffsetRemoval (std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,    int signalSize, double &sampleRate);
        		//void DcOffsetRemoval2(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int signalSize, double &sampleRate, const int &slotNum);
        		void DcOffsetRemoval2(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int fftSize, double &sampleRate, const int &slotNum, std::vector<int> &signalIndices);
        		//void DcOffsetRemoval3(std::vector< std::complex<double> > &msrin, std::vector< std::complex<double> > &refin,  int signalSize, double &sampleRate, const int &slotNum);
        
        
        		void Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset);
        		void Least_squares_fit (std::vector<double> &y_values, std::vector<double> &x_values, double * res );
        void  TimeDelay(std::vector<double> &array, const double &sampleRate, const double &timeDelaySeconds);
        std::string  IntToString(const int &value);
        
        double EstimateCarrierPhaseFromEq(const std::complex<double>  *msrfd,const std::complex<double> *reffd, const double &sampleRate, double &magScale);
        
         void  FrequencyCorrection(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection);
         
         
         
        
        		double calc_evm_2(double *cmplx_fft_in, double *cmplx_fft_ref, int c_size, int sym_Id, double *iq_offset);
        		
        		void BuildSymbolIndices(const int &refSamples, const double &sampleRate, std::vector< symParams> &indices);
         
         //////
        	double m_carrierPhaseRadians;
        	int    m_sampleDelay;
        	double m_delayTime;
         
         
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
        	
        	bool m_dumpFiles;

            // for Precompute data: 
            bool        m_useRefCache;
            const std::complex<double>  *m_fftsRef;
            std::complex<double> * m_fftsRefTemp;
            int     m_sizeFftsRef;
            int         m_slotBlockIndex;      // the slotBlock index. It helps track the actual symbol inside the precomputed FFT for the reference.Otherwise =0;
            DemodulatorErrorCodes m_demodStatus;
        };

    }; // namespace APPS
};     // namespace UTL
         
