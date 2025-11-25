/////////////////////////////////////////////////
// Rf_ca.h
//Rf-Carrier Aggregation Utilities
//
//Created 19 Mar, 2015	JKONDEL
////////////////////////////////////////////////

#pragma once

#include <map>

namespace UTL {
    namespace APPS {

        class wFft;

        class RfComponentCarrier
        {
        public:
            RfComponentCarrier(const double &centerFrequency, const double &bandwidth, const double &sampleRate, wFft *fftalgo);
            RfComponentCarrier(const RfComponentCarrier& that);
              RfComponentCarrier& operator=(const RfComponentCarrier& that);
            ~RfComponentCarrier();
        
        
            void SetCenterFrequency(const double &centerFrequency){m_centerFreq=centerFrequency;};
            void BuildChanelFromSpectrum(double *complexSpectrum, const int &spectrumN, const double &sampleRate, const double &startFreq);
        
            double GetSampleRate(){return(m_sampleRate);}
            double GetCenterFrequency(){return(m_centerFreq);};
            double * GetTimeDomainPtr(  int &timeDomainSamples);
        
            double GetMaxFrequency();
            double GetMinFrequency();
        
        
        private:
          //  RfComponentCarrier();
            double m_centerFreq;
            double m_bandwidth;
            double m_sampleRate;
            
            wFft *m_fft;
        
            double *m_timeDomain;
            int m_numSamples;
        
            int isgn(const int &value);
        
        };
        
        class RfChannelizer
        {
        public:
            RfChannelizer( const double &sampleRate, const bool &isComplex, const double &startFreq, wFft *fftalgo, const int &samplingRatio = 1);		
            RfChannelizer( const RfChannelizer& that);
            RfChannelizer& operator=(const RfChannelizer& that);
        
            ~RfChannelizer();
        
        
            int AddComponentCarrier(const double &centerFrequency, const double &bandwidth, const double &sampleRate);
            int GetNumComponentCarriers() {
                return(m_carriers.size());
            };
            void RemoveComponentCarrier(const  int &carrierId);
        
            void EnableErrorChecking(const bool &enableErrorCheck) {
                m_errorCheck = enableErrorCheck;
            };
         
            //Num samples is number of elements in the real case, and number of complex pairs in the complex case
            void Channelize(double *timeDomainSamples, const int &numSamples);
        
            double* GetChannelTimeDomainPtr(const int &carrierId, int &numCplxSamples);
            
            int GetTotalSpectrumSize();
            double* GetTotalSpectrumPtr(int &size);
            
            double GetEffectiveSampleRate(); //Rate of the input timedomain. This is the rate after resequencing if required;
        
            
            //double* GetTotalSpectrumPtr(int &numCplxSamples);
        
        private:
            double m_sampleRate;
            double m_effectiveSampleRate;
            bool    m_isComplex;
            double  m_fStart;
            int 	m_samplingRatio;		//undersampling ratio. 1=no undersampling
            wFft *m_fft;
            
            int m_complexSpectrumSize;
            double *m_complexSpectrum ;
            
            
            double m_freqTweak;
        
            bool m_errorCheck;
        
            std::map<int, RfComponentCarrier> m_carriers;
            int m_carrierId;
        
            void resequenceCplxSpectrum(double *scrambledSpectrum, int inSize, int  stride);
            void resequenceCplxSpectrumBandLimited(double *scrambledSpectrum, int inSize, int stride, double &sampleRate, double &fmax, double &fmin);
            void resequenceCplxSpectrumBandLimitedInt(double *scrambledSpectrum, int inSize, int stride, double &sampleRate, double &fmax, double &fmin, double &fcenter);
        
         
            void binCalc(const double &freq, const double &ff, const double &sampleRate, int &binNum, int &sign, double &aFreq);
            void intBinFolder(const int &inputBin, const int &modulo, int &outputBin, int &outputSign);
        };

    }; // namespace APPS
};     // namespace UTL
        
        
        
        
        
