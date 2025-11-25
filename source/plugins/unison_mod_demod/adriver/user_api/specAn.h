///////////////////////////////////////////////////////////////////
// Name:          specAn.h
// Purpose:       RF Spectrum Analysis
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 26, 2013   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include <map>
#include <vector>

namespace UTL {
    namespace APPS {

        typedef struct
        {
            double   converterRate; // Digitizer converter rate
            double   sampleRate;    // effective sampling rate
            unsigned acquireN;      // Number of samples to be acquired (accounting for # averages, and overlap percentage)
            unsigned processN;      // Number of samples that shall be used as a processing block to achieve requested RBW
            double   ifFreq;        // where to place the LO
        
        } samplingParameters;
        
        class specAn
        {
          public:
            specAn();
            ~specAn();
        
            samplingParameters calculateSamplingParameters(const double &rbw, const double &span);
        
          private:
            unsigned FindFftSize(const unsigned &value);
            bool     IsGoodFftSize(const unsigned &value);
            bool     IsPowerOfTwo(const unsigned &value);
            void     PrimeFactorization(const unsigned &value, std::vector<unsigned> &factors);
            void     IntFrac(const double &value, double &frac_val, int &int_val);
        
            std::map<unsigned, unsigned> m_FftSizeMap;
        
            double m_TargetConverterRate;
        };

    }; // namespace APPS
};     // namespace UTL
