
#include "ModDemodLteCalcImpl.h"

#include <algorithm>

namespace UTL {
    namespace APPS {


        LteCalc::LteCalcImpl::LteCalcImpl(const StringS &CalcName, const PinM &MeasurePin)
        :  BaseCalc::Impl(CalcManager::GetCalc<LteExec>(CalcName, MeasurePin, ExecType::lte)),
        m_specCalc(CalcName+LTE_SPEC_TAG, MeasurePin)
        { }

        
        void LteCalc::LteCalcImpl::Prepare()
        {   
            setup()->Prepare();
              
            if(setup()->GetEnableAnyAclr())
            {
                CheckAclrParameters();
                bool passAclrCheck = SetAclr();
                if (passAclrCheck ) 
                {
                    m_specCalc.SpectrumEnable(true);
                }
                else
                {
                    setup()->SetEnableAclrEutra(false);
                    setup()->SetEnableAclrUtra1(false);
                    setup()->SetEnableAclrUtra2(false);
                    m_specCalc.SpectrumEnable(false);
                }
                
            }
            else 
            {
                m_specCalc.SpectrumEnable(false);
            }

            m_specCalc.Prepare();
        }
        
        
        StringS1D LteCalc::LteCalcImpl::GetCalcNames()
        {
            StringS1D lteNames(1);
            lteNames[0]  = setup()->CalcName().c_str();
            
            if(setup()->GetEnableAnyAclr()) {
                lteNames.Resize(2);
                lteNames[1] = m_specCalc.GetCalcName();
            }
            
            return lteNames;
        }
        
         void LteCalc::LteCalcImpl::CheckAclrParameters()
         {
            if ( setup()->GetEnableAnyAclr() )
            {
                
                if (setup()->GetAclrSampleRate()<=0) // the length of the array has not been set up by the user. Set it from LteExec parameters
                {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "LteCalcImpl::CheckAclrParameters->The ACLR Sample Rate can not be <= 0. Setting the ACLR sample rate equal to measure sample rate.", 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                setup()->SetAclrSampleRate( setup()->SampleRate() );
                }
                
            }
         }
        
        bool LteCalc::LteCalcImpl::SetAclr()
        { 
            LteChannelSettings setupAclr = GetAclrSettings();
            
            
            //If the user has not specified a number of samples to process for the spectrum
            //Then default to the number of capture samples
            UnsignedS samplesToUse = setup()->GetAclrNumberOfSamples();          
            if(samplesToUse== 0)
            {
                samplesToUse = setup()->CaptureSamples();    
            }   
 

            if(samplesToUse == 0)
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "LteCalcImpl::SetAclr->Number of Aclr Samples cannot be 0. Setting Aclr Samples to 256. Use AclrSetCalcSamples() to set it.", 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                       // setup()->SetAclrNumberOfSamples( 256 );
                                 return(false);
            }
            
            
            
            
            m_specCalc.ComplexSetup(samplesToUse, 
                                    setup()->GetAclrSampleRate(),
                                    setup()->GetAclrRBW(),
                                    setup()->GetAclrCenterFreq());                                   
            if (m_specCalc.GetRbw() != setup()->GetAclrRBW() ) // if a new RBW has been set by the spectrum:
                setup()->SetAclrUsedRBW( m_specCalc.GetRbw() ) ;
                
            if (setupAclr.eutraBandwidth == UTL_VOID && setup()->GetEnableAclrEutra()){
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteCalcImpl::SetAclr->ACLR EUTRA Bandwidth not defined for " 
                             + CONV.FloatToString( setup()->GetChannelBandwidth()), setup()->CapturePin(),NO_SITES,StringS(setup()->CalcName().c_str()),__FILE__, __LINE__);
                return (false);
            }
            if (setupAclr.utra_1_bandwidth == UTL_VOID && setup()->GetEnableAclrUtra1()){
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteCalcImpl::SetAclr->UTRA ACLR1 bandwidth not defined for " 
                             + CONV.FloatToString( setup()->GetChannelBandwidth()), setup()->CapturePin(),NO_SITES,StringS(setup()->CalcName().c_str()),__FILE__, __LINE__);
                return (false);
            }
            
            std::vector<FloatS> requiredBw;
            
            // put bandwidth in list to choose if valid
            if(setup()->GetEnableAclrEutra())
            {
                FloatS minAclrEutraSampleRate = 2*(setupAclr.eutraOffset + setupAclr.eutraBandwidth/2);     
                requiredBw.push_back(minAclrEutraSampleRate);
            }

            // put bandwidth in list to choose if valid
            FloatS utraChannelBw = (setup()->GetFrameStructure() == LTE_FRAME_TDD)?utraBandwidthTDD4g:utraBandwidthFDD4g;
            if(setup()->GetEnableAclrUtra1())
            {
                FloatS minAclrUtraSampleRate = 2*(setupAclr.eutraOffset/2 + (utraChannelBw/2) + setupAclr.utra_1_bandwidth/2);
                requiredBw.push_back(minAclrUtraSampleRate);
            }
            
            // put bandwidth in list to choose if valid
            if (setup()->GetEnableAclrUtra2()
                && setup()->GetChannelBandwidth() != LTE_BW_1p4MHZ
                && setup()->GetChannelBandwidth() != LTE_BW_3MHZ )
            {
                
                FloatS minAclrUtraSampleRate = 2*(setupAclr.eutraOffset/2 + (3*utraChannelBw/2) + setupAclr.utra_1_bandwidth/2);
                requiredBw.push_back(minAclrUtraSampleRate);
            }            
            FloatS minAclrSampleRate = *std::max_element(requiredBw.begin(), requiredBw.end());
               
            if ( setup()->GetAclrSampleRate() < minAclrSampleRate) 
            {   
                FloatS neededSampleRate = minAclrSampleRate;
                
                std::vector<double> rates = setup()->GetSampleRateSuggestions(neededSampleRate);
                StringS suggesterRatesMsg = ". Suggested ACLR Sample Rates: ";
                StringS delim(", ");
                for(auto zrate:rates)
                {
                    if (zrate == rates.back())
                        delim = StringS("");
                        
                    suggesterRatesMsg += StringS(std::to_string(zrate/1e6).c_str()) + "MHz" + delim;
                
                }
                                          
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "LteCalcImpl::SetAclr->ACLR Sample Rate of " 
                             + CONV.FloatToString( setup()->GetAclrSampleRate()/1e6) 
                             + "MHz is not enough. It has to be >= "+CONV.FloatToString( minAclrSampleRate/1e6) + "MHz"
                             + suggesterRatesMsg , 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                

                return (false);
            }
                                                     
            // main channel is set as part of the first aclr channel setup so we need to keep track to call the right api
            bool isMainChannelSet = false; 
            if(setup()->GetEnableAclrEutra())
            {
                m_specCalc.SetupAclrMeasure(LTE_EUTRA_TAG, 0.0, setupAclr.centerBandwidth , setupAclr.eutraOffset, setupAclr.eutraBandwidth);
                isMainChannelSet = true;
            }
            if(setup()->GetEnableAclrUtra1())
            {
                if(isMainChannelSet)
                {
                    m_specCalc.AddAclrChannel( LTE_UTRA_1_TAG, setupAclr.utra_1_offset, setupAclr.utra_1_bandwidth);
                }
                else 
                {
                    m_specCalc.SetupAclrMeasure(LTE_UTRA_1_TAG, 0.0, setupAclr.centerBandwidth ,  setupAclr.utra_1_offset, setupAclr.utra_1_bandwidth);
                    isMainChannelSet = true;
                }
            }
            if (setup()->GetEnableAclrUtra2() && setup()->GetChannelBandwidth() != LTE_BW_1p4MHZ && setup()->GetChannelBandwidth() != LTE_BW_3MHZ)
            {
                if(isMainChannelSet)
                {
                    m_specCalc.AddAclrChannel( LTE_UTRA_2_TAG, setupAclr.utra_2_offset, setupAclr.utra_2_bandwidth);
                }
                else 
                {
                    m_specCalc.SetupAclrMeasure(LTE_UTRA_2_TAG, 0.0, setupAclr.centerBandwidth ,  setupAclr.utra_2_offset, setupAclr.utra_2_bandwidth);
                }
            }
            return true;
        };
        
        LteChannelSettings LteCalc::LteCalcImpl::GetAclrSettings() const
        {
            LteChannelSettings settings;
            settings.utra_1_offset    = UTL_VOID;
            settings.utra_1_bandwidth = UTL_VOID;
            settings.utra_2_offset    = UTL_VOID;
            settings.utra_2_bandwidth = UTL_VOID;
            settings.eutraOffset      = UTL_VOID;
            settings.eutraBandwidth   = UTL_VOID;
            settings.centerBandwidth  = UTL_VOID;
            
            LteBandwidth bandwidth = setup()->GetChannelBandwidth();
            
            std::array<double, 2> data {0, 0};
            size_t idx = (size_t)bandwidth-1;
            if (idx >=0 && idx < aclrData4g.size())
            {
                data = aclrData4g[idx];
            }
            else
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                        "LteCalc::GetAclrSettings -> ERROR: No ACLR config found for channel bandwidth", 
                        setup()->CapturePin(), 
                        NO_SITES, 
                        StringS(setup()->CalcName().c_str()), 
                        __FILE__, __LINE__);
                return settings;
                              
            }
            
            double utraBandwidth(utraBandwidthFDD4g);
            double utraChMeasBandwidth(utraChMeasBandwidthFDD4g);
            
            if (setup()->GetFrameStructure() == LTE_FRAME_TDD)
            {
                utraBandwidth = utraBandwidthTDD4g;
                utraChMeasBandwidth = utraChMeasBandwidthTDD4g;
            }    
            
            //std::cout << "LteCalcImpl::GetAclrSettings() data = [ " <<data[0]<< "," <<data[1]<<std::endl;   
            settings.utra_1_offset    = ((data[0]/2) + (utraBandwidth/2));
            settings.utra_1_bandwidth = utraChMeasBandwidth;
            settings.utra_2_offset    = ((data[0]/2) + (3*utraBandwidth/2));
            settings.utra_2_bandwidth = utraChMeasBandwidth;
            settings.eutraOffset      = data[0];
            settings.eutraBandwidth   = data[1];
            settings.centerBandwidth  = data[1];
            
            if (bandwidth == LTE_BW_1p4MHZ || bandwidth == LTE_BW_3MHZ)
            {
                settings.utra_2_offset = UTL_VOID;
                settings.utra_2_bandwidth = UTL_VOID;
            }  
            
            return settings;
        };        

    
}
}