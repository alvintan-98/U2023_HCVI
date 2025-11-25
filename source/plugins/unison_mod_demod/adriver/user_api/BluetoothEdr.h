///////////////////////////////////////////////////////////////////
//Name:          BluetoothEdr.h
//Purpose:       Bluetooth EDR Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Feb 21, 2014   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
#include <vector>
#include <complex>

namespace UTL {
    namespace APPS {

        class FftInterface;
        
        typedef struct {
        
            FloatS rmsEvm;
            FloatS rmsDevm;
            FloatS peakDevm;
            FloatS freqError;
        
        
        
        } BtEdrResults;
        
        
        typedef struct {
            std::vector< std::complex<double> > burstTime;
            unsigned numSlots;
            unsigned duration;
            unsigned startIndex;
            unsigned stopIndex;
        } BtBurst;
        
        
        typedef struct {
            double rmsEvm;
            double rmsDevm;
            double peakDevm;
            int    peakDevmLocation;
            double devm99pct;
            double carrierFrequencyError;    //average carrier frequency error of the EDR block relative to the system clock
        
            double maxBlockFrequencyError;  //[OPTIONAL] Maximum frequecy error of all measured 50us EDR blocks relative to the system clock
        
            double rmsPhaseErrorDeg;
            double rmsMagErrorPct;
        
            double gfskPower;
            double edrPower;
            double gfskToEdrPowerDifference;
        
        
            int numSlots;
            int burstDuration;
            int edrSyncLocation;
            int burstStartIndex ;  //location of the burst start in the total time domain signal
        
            int oversamplingRatio;
        
            std::vector<double> powerEnvelope;
        
            std::vector<double> evmVsSymbol;
            std::vector<double> devmVSymbol;
            std::vector<double> magErrorVsSymbol;
            std::vector<double> phaseErrorVsSymbol;
        
            std::vector<double> gfskDeviation;
        
            std::vector< std::complex<double> > measuredEdrSymbols;
            std::vector< std::complex<double> > idealEdrSymbols;
        
        
        
            //These are input parameters. Put here rather than create another struct 8 Jan 2014
            bool returnDeviation;
            int numSymbolsToAnalyze;
            bool enableEdrFreqDriftTracking;
            double edrPowerBackoffFactor;
            double gfskPowerBackoffFactor;
            int phaseIntSymbols;
        
        
        
        } BtDataResults;
        
        
        void BtBurstDetection(FloatS1D cplxCap, const FloatS &sampleRate, FloatS1D &cplxBurstOut, UnsignedS &duration, UnsignedS &slots);
        void BtCarrierFreqRecovery(FloatS1D &cplxBurst, const FloatS &sampleRate, FloatS &frequencyError);
        void BtApplyMeasureFilter(FloatS1D &cplxBurst, const FloatS &sampleRate);
        
        void BtSymbolTiming(FloatS1D &cplxBurst, const FloatS &sampleRate, UnsignedS &syncLocation );
        void BtIdealFineTune(FloatS1D &cplx, const FloatS &sampleRate, const UnsignedS &syncLoc, const UnsignedS &duration, FloatS1D &cplxDeci, FloatS1D &cplxIdeal, FloatS &fineFreqError);
        void BtComputeResults(FloatS1D &cplxMeasured, FloatS1D &cplxIdeal);
        
        
        void BtBurstDetectionC(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< std::vector< std::complex<double> > > &cplxBurstsOut, unsigned &durationOut, unsigned &slotsOut);
        void BtBurstDetectionCV2(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< std::vector< std::complex<double> > > &cplxBurstsOut, unsigned &durationOut, unsigned &slotsOut);
        //void BtBurstDetectionCV3(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< std::vector< std::complex<double> > > &cplxBurstsOut, unsigned &durationOut, unsigned &slotsOut);
        void BtBurstDetectionCV3(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< BtBurst > &BurstsOut);
        void BtBurstDetectionDecimate(const double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< BtBurst > &BurstsOut);
        void BtBurstDetectionDecimateNew(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, std::vector< BtBurst > &BurstsOut);
        void BtBurstDetectionDecimateExactStart(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate, const double &holdoff, std::vector< BtBurst > &BurstsOut);
        
        //void BtBurstDetectionC(double *cplxCap, unsigned &cplxCapNelm, double &sampleRate,std::vector< std::vector<double> > &cplxBurstsOut, unsigned &durationOut, unsigned &slotsOut);
        int BtBurstDemodulaton(std::vector < std::complex<double> > &cplxBurst, double &sampleRate, const unsigned &burstDuration, const unsigned &numSlots, BtDataResults &dataResults, FftInterface *fftAlgo);
        
        void BtFrequencyRecoveryC(std::vector < std::complex<double> > &cplxBurst, double &sampleRate, BtDataResults &dataResults, FftInterface *fftAlgo);
        void BtFrequencyCorrection(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection, FftInterface *fftAlgo);
        void BtCreateCplxMeasureFilterImpulse(std::vector< double > &filterImpulse, const unsigned &osr);
        void BtApplyMeasureFilterC(std::vector< std::complex<double> >&cplxBurst, const double &sampleRate, FftInterface *fftAlgo);
        int BtSymbolTimingC(std::vector< std::complex<double> >&cplxBurst, const double &sampleRate,BtDataResults &dataResults, FftInterface *fftAlgo);
        int BtSymbolTimingC2(std::vector< std::complex<double> >&cplxBurst, const double &sampleRate,BtDataResults &dataResults, FftInterface *fftAlgo);
        void BtTimeDelay(std::vector<double> &array, const double &sampleRate, const double &timeDelaySeconds, FftInterface *fftAlgo);
        void BtComputeBurstPower(std::vector< std::complex<double> >&cplxBurst, BtDataResults &dataResults);
        void BtIdealFineTuneC(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, BtDataResults &dataResults);
        //void BtIdealFineTuneC(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const unsigned &syncLocation, const unsigned &burstDuration, std::vector< std::complex<double> > &decimatedComplex, std::vector< std::complex<double> > &idealComplex, double &fineFreqError);
        //void BtComputeResultsC(std::vector< std::complex<double> > &cplxBurst);
        //void   BtComputeResultsC(std::vector< std::complex<double> > &deciMeasured, std::vector<std::complex<double> > &deciIdeal);
        void   BtComputeResultsC(  BtDataResults &dataResults);
        
        
        void BtPhaseProfile(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile, bool backgroundedCalc=false);
        void BtPhaseProfile(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile,  const int &numElements, bool backgroundedCalc=false);
        void BtCorrelate(const std::vector<double> &syncSequence, const std::vector<double> &searchArray, std::vector<double> &correlOut, FftInterface *fftAlgo);
        
        unsigned BtFindFftSize(const unsigned &value, const bool &allowLargerSize);

    }; // namespace APPS
};     // namespace UTL
