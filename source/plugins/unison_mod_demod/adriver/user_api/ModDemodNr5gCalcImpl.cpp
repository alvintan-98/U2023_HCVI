
#include "ModDemodNr5gCalcImpl.h"


namespace UTL {
    namespace APPS {


        Nr5gCalc::Nr5gCalcImpl::Nr5gCalcImpl(const StringS &CalcName, const PinM &MeasurePin)
        :  BaseCalc::Impl(CalcManager::GetCalc<Nr5gExec>(CalcName, MeasurePin, ExecType::Nr5g)),
        m_specCalc(CalcName+NR5G_SPEC_TAG, MeasurePin)
        { }

        
        void Nr5gCalc::Nr5gCalcImpl::Prepare()
        {   
            setup()->Prepare();   
            
            if(setup()->GetEnableAclrAny()) 
            { 
                CheckAclrParameters();
                bool passAclrCheck = SetAclr();
                if ( passAclrCheck ) 
                {
                    m_specCalc.SpectrumEnable(true);
                    m_specCalc.EnableSpectrumOptimization( setup()->GetSpectrumOptimizedEnable() );        // if the optimization of the spectrum was enabled it, enable it in the spectrum calc.
                    
                }else
                {
                    setup()->SetEnableAclrNr(false);
                    setup()->SetEnableAclrUTRA1(false);
                    setup()->SetEnableAclrUTRA2(false);
                    m_specCalc.SpectrumEnable(false);
                }
                
            }else
            {
                m_specCalc.SpectrumEnable(false);
            }
            
            m_specCalc.Prepare();
        }
        
        
        StringS1D Nr5gCalc::Nr5gCalcImpl::GetCalcNames()
        {
            StringS1D nr5gNames(1);
            nr5gNames[0]  = setup()->CalcName().c_str();
            
            if(setup()->GetEnableAclrAny()) {
                nr5gNames.Resize(2);
                nr5gNames[1] = m_specCalc.GetCalcName();
            }
            
            return nr5gNames;
        }
        
         void Nr5gCalc::Nr5gCalcImpl::CheckAclrParameters()
         {
            if ( setup()->GetEnableAclrAny() )
            {
                
                if (setup()->GetAclrSampleRate()<=0) // the length of the array has not been set up by the user. Set it from Nr5gExec parameters
                {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Nr5gCalcImpl::CheckAclrParameters->The ACLR Sample Rate can not be <= 0. Setting the ACLR sample rate equal to measure sample rate.", 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                setup()->SetAclrSampleRate( setup()->SampleRate() );
                }
                
            }
         }
        
        bool Nr5gCalc::Nr5gCalcImpl::SetAclr()
        { 
            Nr5gChannelSettings setupAclr = GetAclrSettings();
            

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
                             "Nr5gCalcImpl::SetAclr->Number of Aclr Samples cannot be 0. Setting Aclr Samples to 256. Use AclrSetCalcSamples() to set it.", 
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
            
            
            std::vector<FloatS> requiredBw;
            // save the BW in a list to choose if valid
            
            if ( setup()->GetEnableAclrNr() )
            {
                FloatS minAclrNrSampleRate = 2*(setupAclr.eutraOffset+setupAclr.eutraBandwidth/2);
                requiredBw.push_back(minAclrNrSampleRate);
            }
            
            // put bandwidth in the list to choose if valid
            if ( setup()->GetEnableAclrUTRA1() )
            {
                FloatS minAclrUtra1SampleRate = 2* ( setupAclr.utra_1_offset +
                                                    setupAclr.utra_1_bandwidth/2 );
                requiredBw.push_back(minAclrUtra1SampleRate);
            }
            
            // put bandwidth in the list to choose if valid
            if ( setup()->GetEnableAclrUTRA2() )
            {
                FloatS minAclrUtra2SampleRate = 2* ( setupAclr.utra_2_offset +
                                                    setupAclr.utra_2_bandwidth/2 );
                requiredBw.push_back(minAclrUtra2SampleRate);
            }
         
            
            // pick the largest BW based on the ACRL measure enabled. 
            FloatS requiredBandwidth = *std::max_element(requiredBw.begin(), requiredBw.end());
            
//            double bandwidthRequiredEUTRA = (setupAclr.eutraOffset + setupAclr.eutraBandwidth/2)*2;
//            double bandwidthRequiredUTRA = (setupAclr.utra_2_offset + setupAclr.utra_2_bandwidth/2)*2;
//            double requiredBandwidth = bandwidthRequiredEUTRA;
//            if(bandwidthRequiredUTRA>requiredBandwidth)
//            {
//                requiredBandwidth = bandwidthRequiredUTRA;
//            }
            
            
            if ( setup()->GetAclrSampleRate() < requiredBandwidth) 
            {   
                FloatS neededSampleRate = requiredBandwidth;
                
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
                             "Nr5gCalcImpl::SetAclr->ACLR Sample Rate of " 
                             + CONV.FloatToString( setup()->GetAclrSampleRate()) 
                             + " is not enough. It has to be > "+CONV.FloatToString( neededSampleRate)
                             + suggesterRatesMsg, 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                              

                              
                return (false);
            }
                
            // main channel is set as part of the first aclr channel setup so we need to keep track to call the right api
            bool isMainChannelSet = false;
            if (setup()->GetEnableAclrNr())
            {
                m_specCalc.SetupAclrMeasure(NR5G_EUTRA_TAG, 0.0, setupAclr.centerBandwidth , setupAclr.eutraOffset, setupAclr.eutraBandwidth);
                isMainChannelSet = true;
            }
            
            if ( setup()->GetEnableAclrUTRA1() )
            {
                if (isMainChannelSet)
                {
                    m_specCalc.AddAclrChannel(NR5G_UTRA_1_TAG, setupAclr.utra_1_offset, setupAclr.utra_1_bandwidth);
                }else
                {
                    m_specCalc.SetupAclrMeasure(NR5G_UTRA_1_TAG, 0.0, setupAclr.centerBandwidth, setupAclr.utra_1_offset, setupAclr.utra_1_bandwidth);
                    isMainChannelSet = true;
                }
            }
            
            if ( setup()->GetEnableAclrUTRA2() )
            {
                if (isMainChannelSet)
                {
                    m_specCalc.AddAclrChannel(NR5G_UTRA_2_TAG, setupAclr.utra_2_offset, setupAclr.utra_2_bandwidth);
                }else
                {
                    m_specCalc.SetupAclrMeasure(NR5G_UTRA_2_TAG, 0.0, setupAclr.centerBandwidth, setupAclr.utra_2_offset, setupAclr.utra_2_bandwidth);
                }
            }
//            std::cout<< "Nr5gCalcImpl::SetAclr center: "<< setupAclr.centerBandwidth<< " eutraOffset:  " << setupAclr.eutraOffset << " eutraBandwidth: "<< setupAclr.eutraBandwidth <<std::endl; 
//            std::cout<< "Nr5gCalcImpl::SetAclr UTRA1 eutraOffset "<< setupAclr.utra_1_offset<< " Bandwidth: "<< setupAclr.utra_1_bandwidth <<std::endl; 
//            std::cout<< "Nr5gCalcImpl::SetAclr UTRA2 eutraOffset "<< setupAclr.utra_2_offset<< " Bandwidth: "<< setupAclr.utra_2_bandwidth <<std::endl; 

//            m_specCalc.SetupAclrMeasure(NR5G_EUTRA_TAG, 0.0, setupAclr.centerBandwidth , setupAclr.eutraOffset, setupAclr.eutraBandwidth);
//            m_specCalc.AddAclrChannel( NR5G_UTRA_1_TAG, setupAclr.utra_1_offset, setupAclr.utra_1_bandwidth);
//            m_specCalc.AddAclrChannel( NR5G_UTRA_2_TAG, setupAclr.utra_2_offset, setupAclr.utra_2_bandwidth);
            
            return true;
        };
        
        Nr5gChannelSettings Nr5gCalc::Nr5gCalcImpl::GetAclrSettings() const
        {
            Nr5gChannelSettings settings;
            // reset the settings in case something changes. 
            settings.centerBandwidth    = UTL_VOID;
            settings.eutraBandwidth     = UTL_VOID;
            settings.eutraOffset        = UTL_VOID;
            settings.utra_1_bandwidth   = UTL_VOID;
            settings.utra_1_offset      = UTL_VOID;
            settings.utra_2_bandwidth   = UTL_VOID;
            settings.utra_2_offset      = UTL_VOID;
            
            NR5GBandwidth bandwidth = setup()->GetChannelBandwidth();
            
            std::array<double, 2> data {0, 0};
            switch (bandwidth) {
            
                case NR5G_BW_5MHZ:
                     data = aclrData5g[0];
                     break;
                case NR5G_BW_10MHZ:
                    data = aclrData5g[1];
                    break;
                case NR5G_BW_15MHZ:
                    data = aclrData5g[2];
                    break;
                case NR5G_BW_20MHZ:
                    data = aclrData5g[3];
                    break;
                case NR5G_BW_25MHZ:
                    data = aclrData5g[4];
                    break;
                case NR5G_BW_30MHZ:
                    data = aclrData5g[5];
                    break;
                case NR5G_BW_40MHZ:
                    data = aclrData5g[6];
                    break;
                case NR5G_BW_50MHZ:
                    data = aclrData5g[7];
                    break;
                case NR5G_BW_60MHZ:
                    data = aclrData5g[8];
                    break;
                case NR5G_BW_80MHZ:
                    data = aclrData5g[9];
                    break; 
                case NR5G_BW_90MHZ:
                    data = aclrData5g[10];
                    break;
                case NR5G_BW_100MHZ:
                    data = aclrData5g[11];
                    break;
                case NR5G_BW_70MHZ:
                    data = aclrData5g[12];
                    break;
                case NR5G_BW_35MHZ:
                    data = aclrData5g[13];
                    break;
                case NR5G_BW_45MHZ:
                    data = aclrData5g[14];
                    break;
                default:
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Nr5gCalc::GetAclrSettings -> ERROR: No ACLR config found for channel bandwidth", 
                             setup()->CapturePin(), 
                             NO_SITES, 
                             StringS(setup()->CalcName().c_str()), 
                              __FILE__, __LINE__);
                    break;
            }
            
            settings.utra_1_offset    = data[0]/2 + utra1Offset5g;
            settings.utra_1_bandwidth = utraBandwidth5g;
            settings.utra_2_offset    = data[0]/2 + utra2Offset5g;
            settings.utra_2_bandwidth = utraBandwidth5g;
            settings.eutraOffset      = data[0];
            settings.eutraBandwidth   = data[1];
            settings.centerBandwidth  = data[1];
            
            return settings;
        };
        
        // =========================================================================================
        //                          For precompute of the reference
        // =========================================================================================
        // Precomputes the fft of the reference and saves it in a buffer
        // this should be called only after Nr5G Exec has been created and initialized. We need the data from the Nr5gExec
        NR5G_PRECOMPUTE_STATUS Nr5gCalc::Nr5gCalcImpl::PrecomputeDemodData(const NR5GWaveformData &waveform, const BoolS forceReload)
        {   
            NR_NUMEROLOGY numerologyDsp         = setup()->ConvertNumerologyToDspVal(waveform.numerology);            
            NR_CHANNEL_BW channelBandwidthDsp   = setup()->ConvertChannelBwToDspVal(waveform.channelBandwidth);
            NR_FREQUENCY_RANGE frequencyRangeDsp = setup()->ConvertFreqRangeToDspValue(waveform.frequencyRange);
        
            FloatS1D refArray = waveform.refArray[SITE_1];  
        
            NrConfiguration *nrConfig = new NrConfiguration(
                                                (double)(waveform.refSampleRate),
                                                refArray.GetSize()/2,
                                                numerologyDsp,
                                                channelBandwidthDsp, 
                                                frequencyRangeDsp);
            
            int NumSymbols = nrConfig->GetNumSymbols();
            int NumSymbolsPerSlot = nrConfig->GetNumSymbolsPerSlot();
            int NumSlotBlocks = (int)floor((double)NumSymbols/(double)NumSymbolsPerSlot);
        
            std::vector< NrSymbolParam > paramsVec;
        
            nrConfig->GetSymbolParams(paramsVec);  //retrieve all symbol params
        
            int slotBlockIndex;
            int NumSymbolsPerSlotLocal;
            int StartSymbolLocal;
            int StartIndexRefLocal;
            int StopIndexRefLocal;
            
            // resize the dataPrecompute
            int numLoadedSites  = LoadedSites.GetNumSites(); 
            int fftSizePc  = nrConfig->GetFFTSize();
        
            NumSymbolsPerSlotLocal = nrConfig->GetNumSymbolsPerSlot();
            int     totalNumSymb = NumSymbolsPerSlotLocal*NumSlotBlocks;
            FloatM1D demodPrecomputeData(totalNumSymb * fftSizePc*2);      // this will just save the precomputed FFT data

            // for one site we precompute the FFT of the reference array
            for( int slotBlockIndex = 0; slotBlockIndex<NumSlotBlocks; ++slotBlockIndex )
            {
                NumSymbolsPerSlotLocal = nrConfig->GetNumSymbolsPerSlot();
                StartSymbolLocal = slotBlockIndex * NumSymbolsPerSlotLocal;

                StartIndexRefLocal  = 0;
                StopIndexRefLocal   = 0; 
                
                // processing one slot block at a time
                for ( int k = 0; k<NumSymbolsPerSlotLocal; ++k )
                {
                    StartIndexRefLocal   = 2*paramsVec[StartSymbolLocal+k].GetDataStartIndex();
                    StopIndexRefLocal    = StartIndexRefLocal + fftSizePc*2-1;
    
                    FloatM1D fft = MATH.ComplexFFT(refArray.Slice(StartIndexRefLocal, StopIndexRefLocal));
                    
                    for( size_t w = 0; w<(fftSizePc*2); w=w+2 )
                    {
                        size_t idx = (slotBlockIndex*NumSymbolsPerSlotLocal+k)*fftSizePc*2;
                        demodPrecomputeData.SetValue(idx + w,   fft[w]);
                        demodPrecomputeData.SetValue(idx + w+1, fft[w+1]);   
                    }
                }   // end for (int k = 0; ....)
            } // end for (int slotBlocIndex .... )
                
        //     if(debugging) printf("Precomputing waveform data!\n");
        //    VSAPlotter::PLOT.BasicLine("Data Prec ", "one site the rest 0", "abc", demodPrecomputeData[0]);


            int refArryPcSize = demodPrecomputeData.GetSize();
            PinM capturePin = setup()->CapturePin();
            // write to the buffer the precomputed ref array
            if (refArryPcSize) // if there is data in the refArray
            {
                //Create buffer here for demodPrecomputeData
                StringS refPCBuffer = StringS(setup()->GetRefPrecomputeBuffName().c_str());
                if(!DATABUFF.IsInContext(refPCBuffer) || forceReload)
                {   SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there. 
                    DATABUFF.Create(refPCBuffer, DATABUFF_DOUBLE_DATA);
                    DATABUFF.Write(refPCBuffer, capturePin , demodPrecomputeData); //Loads ref_cache_ary
                }else
                {   DATABUFF.ReleaseStorage(refPCBuffer);
                    DATABUFF.Write(refPCBuffer, capturePin , demodPrecomputeData); //Loads ref_cache_ary
                }
            }
        
            delete nrConfig;
            return (NR5G_PC_OK);
            
        } 
        



    
}
}