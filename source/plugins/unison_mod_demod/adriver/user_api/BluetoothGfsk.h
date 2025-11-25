///////////////////////////////////////////////////////////////////
//Name:          BluetoothGfsk.h
//Purpose:       Bluetooth Gfsk Analysis Routines
//Author:        James Kondel
//Copyright:     (c) LTXC 2016
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 30, 2016   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include <vector>
#include <complex>

namespace UTL {
    namespace APPS {
        class wFft;
        
        
        typedef struct {
        
            double sampleRate;
        
            int oversamplingRatio;
            // int burstDuration;
            // int burstStartIndex;
            int maxNumBlocks;
            int numBlocksAnalyzed;
            int numBlocksAnalyzedDrift;
        
            int pduType;
            int dataStartIndex;
        
            std::vector<double> demodfsk;
            std::vector<double> decimatedfsk;
            std::vector<int> dataOut;
            std::vector<double> envelope;
        
        
            double minDeviation;
            int minDevLoc;
        
            double maxDeviation;
            int maxDevLoc;
        
            double avgDeviation;
        
            double maxDriftPer50us;
            double maxDriftRelativeToF0;
            double icft;
        
            int maxDriftBlock;
        
            int driftAnalysisStart;
            int driftAnalysisStop;
        
        
        
        } BtGfskData;
        
        
        void BtGfskFmDemodulation(std::vector< std::complex<double> > &cplxBurst, const double &samplingRate, std::vector<double> &demodulated);
        void BtGfskBurstDemodulation(std::vector < std::complex<double> > &cplxBurst, double &sampleRate, const unsigned &maxNumBlocks, const bool &enableFractionalDelay, BtGfskData &demodData, wFft *fftAlgo);
        void BtGfskSymbolTiming(BtGfskData &demodData,const bool &enableFractionalDelay, wFft *fftAlgo);
        
        void BtGfskSlicer(BtGfskData &demodData);
        
        void BtGfskProcessPduX(BtGfskData &demodData, const std::vector<int> &dataBitSequence, const std::vector<int> &bitsToAnalyze);
        void BtGfskProcessPdu(BtGfskData &demodData);
        void BtGfskProcessPdu1(BtGfskData &demodData);
        void BtGfskProcessPdu2(BtGfskData &demodData);
        void BtGfskProcessPdu2Drift(BtGfskData &demodData);

    }; // namespace APPS
};     // namespace UTL
