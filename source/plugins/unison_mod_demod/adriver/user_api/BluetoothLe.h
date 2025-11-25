///////////////////////////////////////////////////////////////////
//Name:          BluetoothLe.h
//Purpose:       Bluetooth Low-Energy Demodulator
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           May 7, 2014   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
#include <vector>
#include <complex>

namespace UTL {
    namespace APPS {
        class wFft;
        
        //typedef struct{
        //
        //    int numSlots;
        //    int burstDuration;
        //    int edrSyncLocation;
        //    int burstStartIndex ;  //location of the burst start in the total time domain signal
        //
        //    int oversamplingRatio;
        //
        //    std::vector<double> powerEnvelope;
        //
        //}BtLeDataResults;
        
        
        typedef struct {
        
            double sampleRate;
        
            double symbolRate;
        
            int oversamplingRatio;
            int burstDuration;
            int burstStartIndex;
            int numSlots;
        
            bool disablePduLengthMask;
        
            bool validSync;
        
            double burstPower;
            double burstPeakPower;
        
            std::vector<double> demodfsk;
        
        
            int preambleStartIndex; //Index where the preamble begins
            int pduStartIndex;  //Index where the PDU begins
        
            double f0; //Carrier frequency offset
            int pduType;    //Type of packet
            int pduLengthOctets;    //Number of Octets in pdu
        
        
            //Modulation Characteristics
            double dFxAverage;          //Either dF1Average or dF2Average depending on pduType
            std::vector<double> Fxccf;  //Either F1 or F2 depending on pduType
            std::vector<double> dFxMaxValues; //Either F1Max or F2Max depending on pduType
        
        
            //These are drift parameters
            std::vector<double> Fn;     //Populated during drift test
            std::vector<double> driftPer50us;   //Populated during drift test. Drift rate
            double maxDriftPer50us;
            double maxDriftFromPreamble;
        
        } BtLeData;
        
        
        
        
        void BuildLeMeasureFilter(std::vector<std::complex<double> > &CplxFilterSpectrum, double &sampleRate, wFft *fftAlgo, BtLeData &demodData);
        void BtLeApplyMeasureFilter(std::vector< std::complex<double> > &cplxBurst, double &sampleRate,  wFft *fftAlgo, BtLeData &demodData);
        void BtLeApplyMeasureFilter(std::vector< std::complex<double> > &cplxBurst, std::vector< std::complex<double> > &newCplxFiltered, double &sampleRate,  wFft *fftAlgo, BtLeData &demodData, bool backgroundedCalc, const std::vector< std::complex<double> > &hFilterFft, int originalFilterSize);
        std::vector< std::complex<double> > BtLeDesignFilterBackgrounded(int &originalFilterSize, double symbolRate, double sampleRate,  wFft *fftAlgo);
        void BtLeBurstDemodulation(std::vector < std::complex<double> > &cplxBurst, double &sampleRate, const unsigned &burstDuration, const unsigned &numSlots, BtLeData &dataResults, wFft *fftAlgo);
        void BtLeBurstDemodulation(std::vector < std::complex<double> > &cplxBurst, double &sampleRate, const unsigned &burstDuration, const unsigned &numSlots, BtLeData &dataResults, wFft *fftAlgo, bool backgroundedCalc, const std::vector< std::complex<double> > &hFilterFft, int originalFilterSize, bool &bluetoothCalcDone);

    }; // namespace APPS
};     // namespace UTL
