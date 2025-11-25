///////////////////////////////////////////////////////////////////
//Name:          Dot11axDemodDsp.cpp
//Purpose:       802.11a/g/n/ac/p/j/ax Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2017
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Apr 24, 2017   Created
//2.0           Jul 12, 2021   TTR improvements (STF/LTF interpolation, cached data subcarrier, multithreaded evm calc, const pointers)
///////////////////////////////////////////////////////////////////
#pragma once


#include <string>
#include "DemodBase.h"
#include <vector>
#include "Dot11axFrameConfig.h"
#include <complex>
#include <thread>
#include <list>
#include "FftInterface.h"
#include "FftwImpl.h"

#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/exception/BaseException.h"

namespace UTL {
    namespace APPS { 

       struct evmParams{

        bool useRefCacheBool            = false; 
        bool phaseTrackingBool          = false; 
        bool sampleClockCorrectionBool  = false; 
        bool ampTrackingBool            = false; 
        bool enableConstellationBool    = false;
        bool pilotMagBool               = false; 

        int *symNumberResults             = NULL;
        int *symCountResults              = NULL;
        int *nullSubcarrierIndicesVecPtr  = NULL;
        int *dataIndicesVecPtr            = NULL;
        int *pilotsAllPositiveVecPtr      = NULL;

        int nullSubcarrierIndicesVecSize  = 0;
        int numDataSubIndices             = 0;
        int pilotsVecSize                 = 0;
        int fftSize                       = 0;
        int evm_sym_startGlobal           = 0;
        int evmSymbolStart                = 0;
        int evmSymbolEnd                  = 0;
        int msrOffset                     = 0;
        int refDeciSizeC                  = 0;
        int complexFftSize                = 0;
        int realFftSize                   = 0;
        int numSubcarriers                = 0;
        int symIdx                        = 0;
        int dataSymIdx                    = 0;
        int firstDataSymbolIndex          = 0;

        const double *iq_ref_deci_cPtr          = NULL;
        const double *cachedFftRefDataSymbolPtr = NULL;
        const double *ref_cfftVecPtrConst       = NULL;
        
        double *hf_cfftPtr          = NULL;
        double *i_wavePtr           = NULL; 
        double *msr_inPtr           = NULL;
        double *pilotPhasesPtr      = NULL;
        double *pilotMagsPtr        = NULL;  
        double *pilotFbinsPtr       = NULL;
        double *evm_symbolPtr       = NULL;
        double *constellationMsrPtr = NULL;
        double *constellationRefPtr = NULL;
        double *ref_cfftVecPtr      = NULL;
        double *msr_corrVecPtr      = NULL;
        double *n_rampPtr           = NULL;
        double *c_phasePtr          = NULL;
        double *lsq_degPtr          = NULL;
        double *lsq_radPtr          = NULL;
        double *var_cartPtr         = NULL;
        double *var_cart_refPtr     = NULL;
        double *var_polPtr          = NULL;
        double *ratio_polarPtr      = NULL;
        double *ratio_cartPtr       = NULL;
        double *pilot_degPtr        = NULL;
        double *pilot_magPtr        = NULL;
        double *ref_pilot_magPtr    = NULL;
        double *p_rampPtr           = NULL;
        double *complex_phasePtr    = NULL;
        double *resPtr              = NULL;

        double varPolConstant = 0.0;

        std::vector< SymbolParams> *indicesPtr = NULL;
        FftInterface *m_FftPtr = NULL;

      };

      

       class Dot11axDemodulator: public DemodulatorBase
       {
            public:
                Dot11axDemodulator(FftInterface *fftAlgo);
                virtual ~Dot11axDemodulator();

                virtual bool CheckParams() override;
                virtual int RunCalc() override;

                void SetRefSymbolData(const double *ref_cache_aryConst, const size_t &refSymbolSize);
                void SetParams(const double *msr_aryConst, long MSR_SZx, const double *ref_aryConst, long REF_SZx, const double *ref_cache_aryConst, bool phaseTracking, bool magTracking, bool sampleClockCorrection, double FSx, int equalizer_trainingx,int TRIGGERx, int calcIdNum = 0, int dbg = 0, int numThreads = 1, bool eqSmoothingEnable=false, int eqSmoothingWindowSize = 0, bool pilotMagBool = false);
                void SetFrameParams( const DOT11AX_SIGNAL_BANDWIDTH &sigBW,  const DOT11AX_PPDU_FORMAT &ppduFormat, const DOT11AX_CYCLIC_PREFIX_INTERVAL &cpTime, const DOT11AX_HE_LTF_LENGTH &heLtfLength);
                void SetSaveConstellation(const bool enbConst){m_enableConstellation = enbConst;};
                void SetUseReferenceCache(const bool enbCache){m_useRefCache = enbCache;};
                void CopyConstellationMsr(double *constellationArray, const int &arraySize);
                void CopyConstellationRef(double *constellationArray, const int &arraySize);
                void CopyEvmVsSymbol(double *evmVsSymbolArray, const int &arraySize);
                void CopyPilotPhaseVsSymbol(double *pilotPhasesArray, const int &arraySize);
                void CopyPilotMagVsSymbol(double *pilotMagArray, const int &arraySize);
                void CopyMeasureTimeDomain(double *timeDomainArray, const int &arraySize);
                void CopyReferenceTimeDomain(double *timeDomainArray, const int &arraySize);
                void CopyChannelResponseCplx(double *chanResponseArray, const int &arraySize);

                int RunTest();
                int GetExpectedNumPreambleComplexSamples();
                int GetExpectedNumDataComplexSamples();
                int GetSyncSampleLocation() {
                    return(syncLocSample);
                };
                int GetPeakEvmSymbol() {
                    return(m_peakEvmSymLoc);
                };
                int GetConstellationSize() {
                    return(constellationRef.size());
                };   //Measure and Reference constellations will always be the same size
                int GetNumSymbolsAnalyzed() {
                    return(sym_count);
                };
                int GetMeasureTimeDomainSize() {
                    return(c_size);
                };
                int GetCfftSize() {
                    return(m_cfftSz);
                };
                int GetNumTones() {
                    return(num_tones);
                };

                double GetEvmResult(const bool &returnInDb = false);
                double GetPeakSymbolEvm(const bool &returnInDb = false);
                
                // namedBuffer-compatible functions
                DemodulatorErrorCodes SetupCalcUsingNamedBuffer();               
                DemodulatorErrorCodes DemodulatePreambleUsingNamedBuffer();      
                DemodulatorErrorCodes DemodulateDataSymbolsUsingNamedBuffer();   

                static void runEvmCalc(UTL::APPS::evmParams &evmParamsStruct);
                static void evmCalcThread(UTL::APPS::evmParams &evmParamsStruct);
        
                void detectRuSubcarriersIndices();
                
            private:
    
                bool setupCalcDone;
                bool demodulatePreambleDone;
                bool demodulateDataSymbolsDone;
                bool lastSymbol;
                bool m_enableConstellation;
                bool m_allocOk;
                bool m_paramsSet;
                bool m_dumpFiles;
                bool m_timeProfile;
                bool m_printDebug;
                bool m_PhaseTracking;
                bool m_AmpTracking;
                bool debugit;
                bool m_useRefCache;
                bool m_enableDemodEqualizerSmoothing;
                bool m_pilotMagBool;

                //Set true to track out sampling clock frequency errors
                //Generally this is not required, but for particular waveforms on the pax (300us, 50% dc, 160MHz)
                //the SWG sample clock becomes unstable and becomes phase modulated by the burst period of the wavform. 
                //This mode will track out that sample clock phase instability. 
                //
                //It may also be useful for testing transcievers where the sample clock may be derived from a 
                //crystal reference and is not coherent to the tester timebase. 
                bool m_SampleClockCorrection; 

                long MSR_SZ;
                long REF_SZ;
                long temp_long;

                int m_peakEvmSymLoc;
                int m_cfftSz;
                int sym_count;
                int c_size;     
                int syncLocSample;
                int evm_sym_start;
                int evm_sym_end;
                int m_expectedNumDataComplexSamples;
                int m_expectedNumPreambleComplexSamples;
                int OFDM_n_N_st;
                int OFDM_n_N_sp;
                int hfSizeMax;
                int equalizer_training;
                int TRIGGER;
                int m_numThreads;
                int m_CalcId;
                int num_tones;
                int num_tones_c;
                int ref_sz_d2;
                int used_dbg_sz;
                int deci_ratio;
                int ref_deci_sz;
                int ref_deci_sz_c;
                int ref_sz;
                int ref_sz_c;
                int guard_int;
                int fft_sz;
                int N_symbol;
                int N_cp_size;
                int N_symbol_c;
                int i, k, j, index;
                int r_size;
                int position;
                int num_blocks;
                int msr_offset;
                int deci_sz;
                int deci_sz_c;
                int dataIndicesVecSize;
                int cp_sz, correlation_sz;
                int groupBlocksize;
                int num_train_syms;
                int ofdm_data_start;
                int Id_1_c, Id_2_c;
                int debugCount;
                int m_equalizerSmoothingSetNumSubcarriers;
                // int m_equalizerSmoothingAlgorithm;

                size_t m_REF_SYMBOL_SZ;

                const double *msr_data;
                const double *ref_ary;
                const double *cachedFftRefDataSymbol;
                const double *iq_deci_c; //This has the measured, shifted and decimated data
                const double *iq_ref_deci_c;

                double *hf_cfft;       
                double *evm_symbol;     
                double *tempCopyVec;
                double *c;
                double *i_wave;
                double *in_ary_fft;
                double *ref_ary_fft;
                double *loc_msr_data;
                double *evm_results;
                double *ref_cfft;
                double *msr_cfft;
                double *msr_corr;
                double *hf_cfft_accumulate;
                double *msr_in;
                double *delta_cfft;
                double *new_fft_in;
                double *reusableMemBlock;
                double *nRamp;
                double *cPhase;
                double *lsq_degPtr;
                double *lsq_radPtr;
                double *var_cartPtr;
                double *var_cart_refPtr;
                double *var_polPtr;
                double *ratio_polarPtr;
                double *ratio_cartPtr;
                double *pilot_degPtr;
                double *pilot_magPtr;
                double *ref_pilot_magPtr;
                double *p_rampPtr;
                double *complex_phasePtr;
                double *resPtr;

                double FS;
                double used_osr;
                double evm_msr;
                double Fs_used;
                double sqrt_num_tones;
                double m_peakEvmSym;

                double m_evmResults[2];
           
                std::vector<int> m_dataIndicesVec;
                std::vector<int> m_nullSubcarrierIndices;
                std::vector<int> trainingLocations;
                std::vector<int> pilots;
                std::vector<int> pilotsAllPositive;
                std::vector<int> numSymbolsperThreadVec;
                std::vector<int> reusableResultsBlock;
                  
                std::vector<double> constellationMsr;
                std::vector<double> constellationRef;
                std::vector<double> pilotMags;
                std::vector<double> pilotPhases;
                std::vector<double> tempVe;
                std::vector<double> pilotFbins;
                
                std::vector<double*> m_threadMsrData;   
                std::vector<double*> m_threadRefData;

                std::vector< SymbolParams> *indices;

                Dot11axFrameConfig *m_FrameConfig;

                std::string toString(const int &value);

                DOT11AX_CYCLIC_PREFIX_INTERVAL  m_CP;       //{CP_0p8, CP_1p6, CP_3p2};
                DOT11AX_PPDU_FORMAT m_PpduFormat;           //{NON_HT, HT_MF, HT_GF, VHT, HE_SU, HE_MU, HE_EXT_SU, HE_TRIG};
                DOT11AX_SIGNAL_BANDWIDTH m_SignalBandwidth; //{BW_20, BW_40, BW_80, BW160};
                DOT11AX_HE_LTF_LENGTH m_LtfLength;          //{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};

                UTL::APPS::evmParams m_evmParamsStruct;

                void CleanupMemory();
                void InitPointers();
                void v_mgsq_fConst (const double * v1, long i1, double * v2, long i2, long nelm);
                void revrf_k(double *v1, long start, long i1, long nel);
                void cmulfConjugate (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel);
                void maxif (long *scal, double *v1,long i1, long nel);
                void v_pick_f(double *a, unsigned long as,  unsigned long ai, double * b,  unsigned long bs,  unsigned long bi,  unsigned long n_elem);
                void isolateSymbolConst(const double *inArray,const int &idealStartOffsetC, const size_t &cfftSize, const int &timingBackoffC, std::vector<double> &symbolFftSlice);
                void DoFft(double *timeDomainInPtr, double *fdOutPtr, const int sizeComplex);
                void WriteComplexFile(std::string &filepath, double *cplxDataArray, const int c_size, const double &xScale, const double &xOffset);
                void WriteComplexFileConst(std::string &filepath,  const double *cplxDataArray, const int c_size, const double &xScale, const double &xOffset);
                void WriteRealFile(std::string &filepath,  double *DataArray, const int size, const double &xScale, const double &xOffset);
                
                bool AllocateMemory(); 

                unsigned long analyze_channel_cmplx_2Const( const double *ref_iq, double *sum_iq, double *imp_resp, unsigned long len );
                unsigned long analyze_channel_cmplx_2_preambleConst( const double *ref_iq, double *sum_iq, double *imp_resp, unsigned long len, std::vector<int> &binIndices );
                unsigned long analyze_channel_cmplx_4Const( const double *ref_iq, double *sum_iq, double *imp_resp, int len, int lenOut ); //different in and out sizes
                
                double rmsfWithSqrt (double * in, long nelm);

                DemodulatorErrorCodes DemodulateInit();          
                DemodulatorErrorCodes DemodulatePreamble();
                DemodulatorErrorCodes DemodulateDataSymbols(); 

                static void cmulf (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel);
                static void cmulfScalar (double *v1, long i1, double *v2,double *v3,long i3, long nel);
                static void Least_squares_fit (double *y_values, double *x_values, double * res, unsigned long nelm);
                static void cmplx_divide( double *a, double *b, double *c, unsigned long nr_cmplx_elem );
                static void rampf(double start, double inc, double *v1,long i1, long nel);
                static void setf(double * scal, double *v1, long i1, long nel);
                static int f_polar_to_cartesian(double * addr, long nelm, double * ansptr, bool accept_type ,unsigned long arr_dim);
                static size_t isolateSymbolIdx2Const(const double *inArray,const int &idealStartOffsetC, const size_t &cfftSize, const int &timingBackoffC, const int &backoffModFftSz, double *outArray);
                static DemodulatorErrorCodes cartesian_to_polar_f_Rev1 (double * addr, int n_elem, double * ansptr, bool  return_type);
       };


        ////////////////////////////////////////////////////////////////////////////////
        //  multi-threading
        ////////////////////////////////////////////////////////////////////////////////
        // Each worker runs in a different thread from where UserCode() is called
        class Worker: public LTXC::Cosmos::FutureData
        {
            public:
              UTL::APPS::evmParams evmParamsStruct;

            public:
                Worker(UTL::APPS::evmParams evmParamsStruct) :
                  evmParamsStruct(evmParamsStruct)
                {
                }

                virtual void UserCode()
                {
                  UTL::APPS::Dot11axDemodulator::runEvmCalc(evmParamsStruct);
                }
        };


        class WorkersPool: public LTXC::Cosmos::ManagedObjectMap<int, Worker>
        {

            public:
                #define USE_MULTI_THREADING  1
                LTXC::Cosmos::MicroSecDelay timeout;

            public:
                WorkersPool(LTXC::Cosmos::MicroSecDelay timeout) :
                  timeout(timeout)
                {
                }

                virtual void doJob(int numThreads);
        };

       
    }; // namespace APPS
};     // namespace UTL
