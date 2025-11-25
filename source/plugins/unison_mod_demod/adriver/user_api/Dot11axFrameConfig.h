///////////////////////////////////////////////////////////////////
//Name:          Dot11axFrameConfig.h
//Purpose:       802.11a/g/n/ac/p/j/ax Demodulator Frame configuration
//Author:        James Kondel
//Copyright:     (c) LTXC 2017
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Apr 24, 2017   Created
//2.0           Jul 12, 2021   TTR improvements (STF/LTF interpolation, cached data subcarrier, multithreaded evm calc, const pointers)
///////////////////////////////////////////////////////////////////
#pragma once


#include <vector>
#include <stdio.h>
#include "UTL_ModDemodDot11axEnums.h"

namespace UTL {
    namespace APPS {

       class SymbolParams
       {
       public:
           int startIndex;
           int stopIndex;
       
           //These are real
           int cpSize;
           int fftSize;
           int symbolSize;
       
           int symbolNum;
       
           
       
       };
       
       
       
       
       
       
       class Dot11axFrameConfig
       {
       
       public:
           Dot11axFrameConfig( );
           Dot11axFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw);
           virtual ~Dot11axFrameConfig();
       
           virtual void SetSamplingParams(const double &sampleRate, const int &numSamplesReal) {
               m_SampleRate = sampleRate;
               m_Samples = numSamplesReal;
           };
       
           virtual void SetDataCpType(const DOT11AX_CYCLIC_PREFIX_INTERVAL &cp) {
               m_Cp = cp;
           };
       
           //NOTE: 1x LTF is an optional mode in 11ax only
           //It will be ignored for legacy, HT and VHT frames
           //1xLTF is optional in the following cases, SU with a CP of 0.8us, UL-MU MIMO with CP of 1.6us.
           //virtual void SetOptional1xLtf(const bool &enable1xLTF){m_1xLtf = enable1xLTF;};
           virtual void SetLtfLength(const DOT11AX_HE_LTF_LENGTH &ltfLength) {
               m_ltfLength = ltfLength;
           };
       
       
           virtual int GetNumSt() {
               return(m_Nst);
           };
       
       
       
       
           // virtual void SetDataSigPeriod(const SIGNAL_TIME_US &sigPeriod){m_SigPer = sigPeriod;};  //no need to give the user this control. It is implied by the PPDU format
           //virtual void SetSymbolBackoffPct(const double &pctFftSize){m_backoffPer = pctFftSize;};
       
       
           virtual int GetDataFftSize();
           virtual int GetDataCpSize();
           virtual int GetSymbolSize(); //TODO::Make this GetDataSymbolSize()?
       
           virtual int GetSymbolSize( const DOT11AX_CYCLIC_PREFIX_INTERVAL &cp, const DOT11AX_SIGNAL_TIME_US &sigTime);
           virtual int GetFftSize   ( const DOT11AX_SIGNAL_TIME_US &sigTime);
           virtual int GetCpSize    ( const DOT11AX_CYCLIC_PREFIX_INTERVAL &cp);
       
       
           virtual int GetDataStart() {
               return(m_dataStart);
           };
       
           virtual std::vector<SymbolParams> * GetSymbolIndicesPtr( )
           {
               BuildSymbolIndices();
               return(&m_symbolIndices);
           };
       
           virtual std::vector<int> GetTrainingSymbolLocations(const int equalizer_training = 0)
           {
                BuildTrainingSymbolLocations(equalizer_training);
               return(m_trainingLocations);
           };
       
           virtual std::vector<int> GetPilotLocations()
           {
       
               if(!m_PilotLocations.size())BuildPilotLocations();
               return(m_PilotLocations);
       
           };

           virtual std::vector<int> GetDataSubcarrierIndices()
           {
                BuildSubcarrierDataIndices();
                return(m_DataSubcarrierIndices);
           };

           virtual std::vector<int> GetNullSubcarrierIndices()
           {
              BuildNullSubcarrierIndices();
              return(m_NullSubcarrierIndices);
           };

           virtual int GetNumPreambleSymbols()
           {
              return(m_numPreambleSymbols);
           };
       
           virtual void BuildSymbolIndices();
       
           virtual void BuildPilotLocations();

           virtual void BuildSubcarrierDataIndices() = 0;

           virtual void BuildNullSubcarrierIndices();

           virtual void BuildTrainingSymbolLocations(const int equalizer_training) = 0;

          
           virtual int GetNumPreampleSamples()
           {
              return(m_numPreampleSamples);
           }

           virtual int GetNumDataSamples()
           {
              return(m_numDataSamples);
           }
       
       
       
       
       protected:
       
           void  init(const DOT11AX_SIGNAL_BANDWIDTH &bw);
           double m_SampleRate;
           int m_Samples;
           DOT11AX_CYCLIC_PREFIX_INTERVAL m_Cp;
           DOT11AX_SIGNAL_TIME_US m_SigPer;
           //double m_backoffPer;
           DOT11AX_SIGNAL_BANDWIDTH m_Bw;
       
           int m_Nst;
       
       
           DOT11AX_HE_LTF_LENGTH  m_ltfLength;
           int m_dataStart;
           int m_numPreambleSymbols;
           int m_numPreampleSamples;
           int m_numDataSamples;
       
           std::vector<SymbolParams> m_symbolIndices;
           std::vector<int> m_trainingLocations;
           std::vector<int> m_PilotLocations;
           std::vector<int> m_DataSubcarrierIndices;
           std::vector<int> m_NullSubcarrierIndices;
       
       
       
           int CpToSamples( const DOT11AX_CYCLIC_PREFIX_INTERVAL &cpLen,const DOT11AX_SIGNAL_TIME_US &signalLen, const double &sampleRate);
           int SignalTimeToSamples( const DOT11AX_SIGNAL_TIME_US &signalLen, const double &sampleRate);
       
            
       };
       
       class LegacyFrameConfig:public Dot11axFrameConfig
       {
       public:
           LegacyFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
       
               //m_Cp = CP_0p8;
               m_Cp = CP_1_4TH;
               m_SigPer = ST_3p2;
               m_Bw= bw;
       
               m_dataStart = 6;
       
               m_numPreambleSymbols = 6;
       
               m_Nst = 52;
       
               BuildPilotLocations();

           };
           ~LegacyFrameConfig() {};
           virtual void BuildSubcarrierDataIndices();
           virtual void BuildTrainingSymbolLocations(const int equalizer_training);
       };
       
       class HtMixedModeFrameConfig:public Dot11axFrameConfig
       {
       public:
           HtMixedModeFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
       
               //m_Cp = CP_0p8;
               m_Cp = CP_1_4TH;
               m_SigPer = ST_3p2;
               m_Bw= bw;
       
               m_dataStart = 10;
               m_numPreambleSymbols = 10;
       
               m_Nst = 56;
               switch(m_Bw)
               {
               case(BW_20):
                   m_Nst = 56;
                   break;
               case(BW_40):
                   m_Nst = 116;
                   break;
               default:
                   fprintf(stderr, "HtMixedModeFrameConfig->Error, invalid bandwidth for HT-MM\n");
               }
       
               BuildPilotLocations();
       
           };
           ~HtMixedModeFrameConfig() {};
           virtual void BuildSubcarrierDataIndices();
           virtual void BuildTrainingSymbolLocations(const int equalizer_training);
       };
       
       class HtGreenfieldFrameConfig:public Dot11axFrameConfig
       {
       
       public:
           HtGreenfieldFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
       
               // m_Cp = CP_0p8;
               m_Cp = CP_1_4TH;
               m_SigPer = ST_3p2;
               m_Bw= bw;
       
               m_dataStart = 7;     //This doesnt look right, but was in the old code
               m_numPreambleSymbols = 7;
       
               m_Nst = 56;
               switch(m_Bw)
               {
               case(BW_20):
                   m_Nst = 56;
                   break;
               case(BW_40):
                   m_Nst = 116;
                   break;
               default:
                   fprintf(stderr, "HtGreenfieldFrameConfig->Error, invalid bandwidth for HT-GF\n");
               }
       
               BuildPilotLocations();
       
           };
           ~HtGreenfieldFrameConfig() {};
           virtual void BuildSubcarrierDataIndices();
           virtual void BuildTrainingSymbolLocations(const int equalizer_training);
       };
       
       class VhtFrameConfig:public Dot11axFrameConfig
       {
       
       public:
           VhtFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
       
               //m_Cp = CP_0p8;
               m_Cp = CP_1_4TH;
               m_SigPer = ST_3p2;
               m_Bw= bw;
       
               m_dataStart = 11;
               m_numPreambleSymbols = 11;
       
               m_Nst = 56;
               switch(m_Bw)
               {
               case(BW_20):
                   m_Nst = 56;
                   break;
               case(BW_40):
                   m_Nst = 116;
                   break;
               case(BW_80):
                   m_Nst = 244;
                   break;
               case(BW_160):
                   m_Nst = 500;
                   break;
               default:
                   fprintf(stderr, "VhtFrameConfig->Error, invalid bandwidth for VHT\n");
               }
       
               BuildPilotLocations();
       
           };
           ~VhtFrameConfig() {};
           virtual void BuildSubcarrierDataIndices();
           virtual void BuildTrainingSymbolLocations(const int equalizer_training);
       };
       
       class HeSuFrameConfig:public Dot11axFrameConfig
       {
       
       public:
           HeSuFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
       //printf("HeSuFrameConfig\n");
               // m_Cp = CP_3p2;
               m_Cp = CP_1_4TH;
               m_SigPer = ST_12p8;
               m_Bw= bw;
       //m_1xLtf = true;
               m_dataStart = 11;
               m_numPreambleSymbols = 9; //beyond this symbol the data fft size can change
       
               m_Nst = 56;
               switch(m_Bw)
               {
               case(BW_20):
                   m_Nst = 244;
                   break;
               case(BW_40):
                   m_Nst = 488;
                   break;
               case(BW_80):
                   m_Nst = 1000;
                   break;
               case(BW_160):
                   m_Nst = 2024;
                   break;
               default:
                   fprintf(stderr, "HeSuFrameConfig->Error, invalid bandwidth for HE SU\n");
               }
       
               BuildPilotLocations();
           };
           ~HeSuFrameConfig() {};
           virtual void BuildSymbolIndices();
           virtual void BuildPilotLocations();
           virtual void BuildSubcarrierDataIndices();
           virtual void BuildTrainingSymbolLocations(const int equalizer_training);
       };
       
       //As of 4 Feb 2021 the EHT frame config is essentially an extension of the HE SU frame config
       //There is no differentiation between SU and MU modes in the BE TG Framework documentation. 
       //We are adding this frame config and identifying it as beta because the BE spec is nowhere
       //near complete and subject to change, yet customers are requiring support for early waveforms
       //now. 
       class EhtBetaFrameConfig:public Dot11axFrameConfig
       {
       
        public:
                EhtBetaFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
                
                    m_Cp = CP_1_4TH;
                    m_SigPer = ST_12p8;
                    m_Bw= bw;
     
                    m_dataStart = 11; 
                    m_numPreambleSymbols = 9;  
 
                    //Note, this is actually Nsr in the draft. Not sure why I called it Nst. It represents the largest subcarrier index
                    //including DC guard subcarriers and inter-RU gap
                   m_Nst = 56;
                   switch(m_Bw)
                   {
                   case(BW_20):
                       m_Nst = 244;
                       break;
                   case(BW_40):
                       m_Nst = 488;
                       break;
                   case(BW_80):
                       m_Nst = 1000;
                       break;
                   case(BW_160):
                       m_Nst = 2024;
                       break;
                   case(BW_320):
                       m_Nst = 4072;
                       break;
                   default:
                       fprintf(stderr, "EhtBetaFrameConfig->Error, invalid bandwidth for EHT Beta\n");
                   }
        
                   BuildPilotLocations();
           };
           ~EhtBetaFrameConfig() {};
            virtual void BuildPilotLocations();
            virtual void BuildSymbolIndices();
            virtual void BuildSubcarrierDataIndices();
            virtual void BuildTrainingSymbolLocations(const int equalizer_training);     
       
       };

       class EhtBeta2FrameConfig:public Dot11axFrameConfig
       {
       
        public:
                EhtBeta2FrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) {
                
                    m_Cp = CP_1_4TH;
                    m_SigPer = ST_12p8;
                    m_Bw= bw;
     
                    m_dataStart = 12; 
                    m_numPreambleSymbols = 10;  
 
                    //Note, this is actually Nsr in the draft. Not sure why I called it Nst. It represents the largest subcarrier index
                    //including DC guard subcarriers and inter-RU gap
                   m_Nst = 56;
                   switch(m_Bw)
                   {
                   case(BW_20):
                       m_Nst = 244;
                       break;
                   case(BW_40):
                       m_Nst = 488;
                       break;
                   case(BW_80):
                       m_Nst = 1000;
                       break;
                   case(BW_160):
                       m_Nst = 2024;
                       break;
                   case(BW_320):
                       m_Nst = 4072;
                       break;
                   default:
                       fprintf(stderr, "EhtBetaFrameConfig->Error, invalid bandwidth for EHT Beta\n");
                   }
        
                   BuildPilotLocations();
           };
           ~EhtBeta2FrameConfig() {};
            virtual void BuildPilotLocations();
            virtual void BuildSymbolIndices();
            virtual void BuildSubcarrierDataIndices();
            virtual void BuildTrainingSymbolLocations(const int equalizer_training);     
       
       };
        
       class HeExtSuFrameConfig:public HeSuFrameConfig
       {
       
       public:
           HeExtSuFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw):HeSuFrameConfig(bw) {
       
               m_Cp = CP_1_4TH;
               m_SigPer = ST_12p8;
               m_Bw= bw;
       
               m_dataStart = 13;
               m_numPreambleSymbols = 11; //beyond this symbol the data fft size can change
       
               m_Nst = 56;
               switch(m_Bw)
               {
               case(BW_20):
                   m_Nst = 244;
                   break;
               case(BW_40):
                   m_Nst = 488;
                   break;
               case(BW_80):
                   m_Nst = 1000;
                   break;
               case(BW_160):
                   m_Nst = 2024;
                   break;
               default:
                   fprintf(stderr, "HeExtSuFrameConfig->Error, invalid bandwidth for HE EXT SU\n");
               }
       
               BuildPilotLocations();
           };
           ~HeExtSuFrameConfig() {};
            virtual void BuildSubcarrierDataIndices(); 
            virtual void BuildTrainingSymbolLocations(const int equalizer_training);     

           // virtual void BuildPilotLocations();
       };
       
       
       
       //class HeMuFrameConfig:public HeSuFrameConfig
       //{
       
       //public:
       //HeMuFrameConfig(){
       
       //m_Cp = CP_3p2;
       //m_SigPer = ST_12p8;
       
       //m_dataStart = 27;
       //m_numPreambleSymbols = 9; //beyond this symbol the data fft size can change
       
       //m_trainingLocations.clear();
       //m_trainingLocations.push_back(10);
       //};
       //~HeMuFrameConfig(){};
       //};
       
        class EhtBeta3FrameConfig:public EhtBeta2FrameConfig
        {
            public:
                EhtBeta3FrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw) : EhtBeta2FrameConfig(bw)
                {
                    m_dataStart = 13; 
                    m_numPreambleSymbols = 11;  
                };
                ~EhtBeta3FrameConfig() {};
                virtual void BuildTrainingSymbolLocations(const int equalizer_training);     
        };
       
       ///////////////////////////////
       ///////////////////////////////
       ///////////////////////////////
       class Dot11axFrameConfigFact
       {
       public:
           Dot11axFrameConfigFact() {};
           ~Dot11axFrameConfigFact() {};
       
           static Dot11axFrameConfig* GetConfig(const DOT11AX_PPDU_FORMAT &format, const DOT11AX_SIGNAL_BANDWIDTH &bandwidth);
       
       
       
       
       };

        class HeTrigFrameConfig:public HeSuFrameConfig
        {
            public:
                HeTrigFrameConfig(const DOT11AX_SIGNAL_BANDWIDTH &bw):HeSuFrameConfig(bw) {
                    
                    m_dataStart             = 12;
                    m_numPreambleSymbols    = 10; //beyond this symbol the data fft size can change

                    BuildPilotLocations();
                };
                ~HeTrigFrameConfig() {};
                // virtual void BuildSymbolIndices();
                virtual void BuildPilotLocations();
                virtual void BuildSubcarrierDataIndices();
                virtual void BuildTrainingSymbolLocations(const int equalizer_training);

                
                std::vector< std::vector<int> > getRuPilotsVec(int ruSize, DOT11AX_SIGNAL_BANDWIDTH bw) {buildRuPilotsVec(ruSize, bw); return m_RuPilotsVec;};

            private:
                std::vector< std::vector<int> > m_RuPilotsVec;
                void buildRuPilotsVec(int ruSize, DOT11AX_SIGNAL_BANDWIDTH bw);
                
        };

    }; // namespace APPS
};     // namespace UTL