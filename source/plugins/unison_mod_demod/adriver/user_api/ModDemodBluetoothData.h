///////////////////////////////////////////////////////////////////
// Name:          ModDemodBluetoothData.h
// Purpose:       Bluetooth Data structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Mar 25, 2014  Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "BluetoothEdr.h"
#include "BluetoothGfsk.h"
#include "BluetoothLe.h"

namespace UTL {
    namespace APPS {

        class wFft;
        
        typedef struct
        {
            double *             cplxCap;
            unsigned             cplxCapNelm;
            double               sampleRate;
            std::vector<BtBurst> BurstsOut;
        
        } bt_burst_iso_data;
        
        typedef struct
        {
            double * cplxCap;
            unsigned cplxCapNelm;
            double   sampleRate;
        
            bool   returnDeviation;
            int    numSymbolsToAnalyze;
            bool   enableEdrFreqDriftTracking;
            double gfskPowerBackoffPct;
            double edrPowerBackoffPct;
            double pulseDetectHoldoff;
            int    phaseIntSymbols;
        
            wFft *fftAlgo;
        
            std::vector<BtDataResults> dataResults;
        
            int           burstsAnalyzed;
            std::set<int> burstsToAnalyze;
        
            std::vector<std::vector<std::complex<double>>> cplxDataSlices;
        
        } bt_demod_data;
        
        typedef struct
        {
            double * cplxCap;
            unsigned cplxCapNelm;
            double   sampleRate;
        
            std::vector<BtLeData> demodData;
        
            int burstsAnalyzed;
            int burstStart;
            int burstsToAnalyze;
            // std::set<int> burstsToAnalyze;
        
            wFft *fftAlgo;
        
            bool disablePduLengthMask;
        
            double symbolRate;
        
        } bt_le_demod_data;
        
        typedef struct
        {
            double * cplxCap;
            unsigned cplxCapNelm;
            double   sampleRate;
        
            BtGfskData demodData;
        
            bool enableBurstDetection;
        
            wFft *fftAlgo;
        
        } bt_br_demod_data;

    }; // namespace APPS
};     // namespace UTL
