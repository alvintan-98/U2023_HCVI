#pragma once
#include <Unison.h>
// #include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodBaseCalc.h"
// #include "UTL_ModDemodSpectrumCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "WlanTxCalcExec.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/exception/Exceptions.h"
#include "CalcManager.h"
#include "BufferedData.h"

namespace UTL { 
    namespace APPS { 
    
 
class WlanTxCalc::WlanTxCalcImpl : public BaseCalc::Impl
{
    public:
        WlanTxCalcImpl(const StringS &SetupName, const PinM &MeasurePin):
            BaseCalc::Impl(CalcManager::GetCalc<WlanTxCalcExec>(SetupName, MeasurePin, ExecType::WlanTxCalc))
            // , m_specCalc(SetupName+DOT11_SPEC_TAG, MeasurePin)
        {};

        virtual ~WlanTxCalcImpl(){};

        auto setup() -> WlanTxCalcExec*
        {  return static_cast<WlanTxCalcExec*>(BaseCalc::Impl::setup()); }
        
        auto setup() const -> WlanTxCalcExec const*
        {  return static_cast<WlanTxCalcExec const*>(BaseCalc::Impl::setup()); }

        void Prepare() override 
        {
            //Validate configuration
            if(setup()->IsCalcEnabled())
            {
                setup()->Prepare();
            }

            // if(setup()->SpectrumIsEnabledMask() && setup()->SpectrumIsEnabledMaskInternal()) 
            // {
            //     checkMaskParameters();

            //     SetMask();
                
            //     m_specCalc.Prepare();
            // }

        };//Prepare()

        
        // void SetMask()
        // {
        //     double spectrumMaskSampleRate = setup()->SpectrumGetMaskSampleRate();
            
        //     if(!(spectrumMaskSampleRate>0))
        //     {
        //         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanTxCalcImpl::Prepare()::SetMask() ERROR-> Invalid signal sample rate!", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //     }


        //     std::array<double, 4> maskData = {};
        //     DOT11AX_SIGNAL_BANDWIDTH bandwidth = setup()->SignalGetBandwidth();
        //     double bandwidthValue = 0;

        //     // in case the user does not set a mask bandwidth value for the first time in the calc, use mask bandwidth from standard
        //     if(setup()->SpectrumGetUserRequestedMaskBandwidth() == 0)
        //     {
        //         setup()->SpectrumSetMaskBandwidth(setup()->SpectrumStandardMaskBandwidth(bandwidth));
        //     }

        //     if(setup()->SignalGetPpduFormat()<=3)
        //     {
        //         switch(bandwidth) 
        //         {
        //             case BW_20 :
        //             {   maskData = dot11MaskData[0];
        //                 bandwidthValue = 20e6;
        //                 break;}
        //             case BW_40 :
        //             {   maskData = dot11MaskData[1];
        //                 bandwidthValue = 40e6;
        //                 break;}
        //             case BW_80 : 
        //             {   maskData = dot11MaskData[2];
        //                 bandwidthValue = 80e6;
        //                 break;}
        //             case BW_160 :
        //             {   maskData = dot11MaskData[3];
        //                 bandwidthValue = 160e6;
        //                 break;}
        //             // case BW_320 : // 320MHz Mask is defined in dot11MaskAxData[] array.
        //             //     maskData = dot11MaskData[4];
        //             //     break;
        //             default : 
        //                 UTL_ReportError( UTL_ERR_INVALID_SETUP, "Error, signal bandwidth is unsupported for spectral mask", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //                 break;
        //         }
        //     }
        //     else
        //     {
        //         switch(bandwidth) 
        //         {
        //             case BW_20 :
        //             {   maskData = dot11MaskAxData[0];
        //                 bandwidthValue = 20e6;
        //                 break;}
        //             case BW_40 :
        //             {   maskData = dot11MaskAxData[1];
        //                 bandwidthValue = 40e6;
        //                 break;}
        //             case BW_80 : 
        //             {   maskData = dot11MaskAxData[2];
        //                 bandwidthValue = 80e6;
        //                 break;}
        //             case BW_160 :
        //             {   maskData = dot11MaskAxData[3];
        //                 bandwidthValue = 160e6;
        //                 break;}
        //             case BW_320 :
        //             {   maskData = dot11MaskAxData[4];
        //                 bandwidthValue = 320e6;
        //                 break;}
        //             default : 
        //                 UTL_ReportError( UTL_ERR_INVALID_SETUP, "Error, signal bandwidth is unsupported for spectral mask", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //                 break;
        //         }
        //     }

        //     if(setup()->SpectrumGetMaskBandwidth()<bandwidthValue)
        //     {
        //         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanTxCalcImpl::Prepare() ERROR-> Mask bandwidth must be larger than baseband channel bandwidth!", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //     }

        //     setup()->SpectrumSetEffectiveMaskBandwidth(setup()->SpectrumGetMaskBandwidth());
            
        //     if(setup()->SpectrumGetUserRequestedMaskBandwidth()>setup()->SpectrumStandardMaskBandwidth(bandwidth))
        //     {
        //         if(spectrumMaskSampleRate>setup()->SpectrumStandardMaskBandwidth(bandwidth))
        //         {
        //             UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Requested mask bandwidth value is larger than maximum allowed! Requested value: ("+CONV.FloatToString(setup()->SpectrumGetUserRequestedMaskBandwidth())+"). Computing mask over bandwidth defined by IEEE standard: ("+CONV.FloatToString(setup()->SpectrumStandardMaskBandwidth(bandwidth))+"). ", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //             setup()->SpectrumSetEffectiveMaskBandwidth(setup()->SpectrumStandardMaskBandwidth(bandwidth));
        //         }
        //         else
        //         {
        //             UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Requested mask bandwidth value is larger than measurement sample rate! Requested value: ("+CONV.FloatToString(setup()->SpectrumGetUserRequestedMaskBandwidth())+"). Computing mask over bandwidth by measurement sample rate: ("+CONV.FloatToString(spectrumMaskSampleRate)+"). ", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //             setup()->SpectrumSetEffectiveMaskBandwidth(spectrumMaskSampleRate);
        //         }
        //     }
        //     else
        //     {
        //         if(setup()->SpectrumGetUserRequestedMaskBandwidth()>spectrumMaskSampleRate)
        //         {
        //             UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Requested mask bandwidth value is larger than measurement sample rate! Requested value: ("+CONV.FloatToString(setup()->SpectrumGetUserRequestedMaskBandwidth())+"). Computing mask over bandwidth by measurement sample rate: ("+CONV.FloatToString(spectrumMaskSampleRate)+"). ", setup()->CapturePin(), NO_SITES, StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);
        //             setup()->SpectrumSetEffectiveMaskBandwidth(spectrumMaskSampleRate);
        //         }
        //     }

        //     FloatS rbw = 100kHz;
  
  
        //     //If the user has not specified a number of samples to process for the spectrum
        //     //Then default to the number of capture samples
        //     UnsignedS samplesToUse = setup()->SpectrumGetMaskNumberOfSamples();          
        //     if(samplesToUse== 0)
        //     {
        //         samplesToUse = setup()->CaptureSamples();    
        //     }   
 
 
 
        //     if(samplesToUse == 0)
        //     {
        //         UTL_ReportError(
        //                 UTL_ERR_INVALID_PARAMETER, 
        //                 "WlanTxCalcImpl::Prepare() ERROR-> Number of samples used by spectral mask has to be larger than 0. ", 
        //                 setup()->CapturePin(), 
        //                 NO_SITES, 
        //                 StringS((setup()->CalcName()).c_str()),
        //                 __FILE__,
        //                 __LINE__
        //             );

        //             setup()->SpectrumEnableMaskInternal(false);
        //             return;
        //     }
            
        //     m_specCalc.ComplexSetup(samplesToUse, spectrumMaskSampleRate, rbw, 0.0);

            
        //     // saving the actual RBW used. We request 100kHz but it might be something else. 
        //     setup()->SpectrumSetMaskUsedRbw( m_specCalc.GetRbw() );
            
        //     int maxIndex = maskData.size(); 
        //     double attLevel = 0.0;
        //     double targetMaskBandwidth = 0.0;
            
        //     if(setup()->SpectrumGetMaskBandwidth()<spectrumMaskSampleRate)
        //     {
        //         targetMaskBandwidth = setup()->SpectrumGetMaskBandwidth()/2.0;
        //     }
        //     else
        //     {
        //         targetMaskBandwidth = spectrumMaskSampleRate/2.0;
        //     }

        //     if(targetMaskBandwidth<setup()->SpectrumStandardMaskBandwidth(bandwidth)/2.0)
        //     {
        //         if(targetMaskBandwidth<=maskData[0]+std::numeric_limits<double>::epsilon())
        //         {
        //             targetMaskBandwidth=maskData[0]; //min mask bandwidth allowed
        //             maxIndex = 0;
        //             attLevel = 0.0; 
        //         }
        //         setup()->SpectrumEnableForcedMaskInternal(true);
        //     }
        //     else
        //     {
        //         targetMaskBandwidth=setup()->SpectrumStandardMaskBandwidth(bandwidth)/2.0; //max mask bandwidth allowed
        //         setup()->SpectrumEnableForcedMaskInternal(false);
        //     }

        //     double maskAttLevels[] = {0.0, -20.0, -28.0, -40.0};
        //     if(setup()->SpectrumIsEnabledForcedMaskInternal())
        //     {
        //         m_specCalc.ForceLoadMask(true);

        //         for(int i=maskData.size()-1; i>0; i--)
        //         {
        //             if((targetMaskBandwidth>maskData[i-1]) && (targetMaskBandwidth<=maskData[i]))
        //             {
        //                 maxIndex = i-1;
        //                 attLevel = (( (maskAttLevels[i]-maskAttLevels[i-1])/(maskData[i] - maskData[i-1]) ) * (targetMaskBandwidth-maskData[i-1])) + maskAttLevels[i-1];
        //                 break;
        //             }
        //         }
        //     }
            

        //     if(setup()->SpectrumIsEnabledForcedMaskInternal() &&( (maskData[maxIndex]+std::numeric_limits<double>::epsilon())<targetMaskBandwidth))
        //     {
        //         m_specCalc.SetRelativeLimit(-targetMaskBandwidth, attLevel, -maskData[maxIndex], maskAttLevels[maxIndex]);
        //     }

        //     if(maxIndex>=3)
        //         {m_specCalc.SetRelativeLimit(-maskData[3], -40.0, -maskData[2], -28.0); }
        //     if(maxIndex>=2)
        //         {m_specCalc.SetRelativeLimit(-maskData[2], -28.0, -maskData[1], -20.0); }
        //     if(maxIndex>=1)
        //         {m_specCalc.SetRelativeLimit(-maskData[1], -20.0, -maskData[0], 0.0); }

        //     m_specCalc.SetRelativeLimit(0.0, maskData[0]*2, 0.0);
            
        //     if(maxIndex>=1)
        //         {m_specCalc.SetRelativeLimit(maskData[0], 0.0, maskData[1], -20.0); }
        //     if(maxIndex>=2)
        //         {m_specCalc.SetRelativeLimit(maskData[1], -20.0, maskData[2], -28.0); }
        //     if(maxIndex>=3)
        //         {m_specCalc.SetRelativeLimit(maskData[2], -28.0, maskData[3], -40); }

        //     if(setup()->SpectrumIsEnabledForcedMaskInternal() &&( (maskData[maxIndex]+std::numeric_limits<double>::epsilon())<targetMaskBandwidth))
        //     {
        //         m_specCalc.SetRelativeLimit(maskData[maxIndex], maskAttLevels[maxIndex], targetMaskBandwidth, attLevel);
        //     }


        //     m_specCalc.SetReferenceBandwidth(0.0, maskData[0]*2, PEAK_POWER);
            
        //     if(maxIndex<3 && setup()->SpectrumIsEnabledForcedMaskInternal())
        //     {
        //         m_specCalc.SetupMaskMarginBand(DOT11_SPEC_MARGIN_LOWER_ADJACENT, (-(targetMaskBandwidth-maskData[0])/2.0)-maskData[0], (targetMaskBandwidth-maskData[0]));
        //         if(std::abs(targetMaskBandwidth-maskData[0])<rbw)
        //             targetMaskBandwidth += (rbw+std::numeric_limits<double>::epsilon()); //upper adjacent channel requires one more sample
        //         m_specCalc.SetupMaskMarginBand(DOT11_SPEC_MARGIN_UPPER_ADJACENT, ((targetMaskBandwidth-maskData[0])/2.0)+maskData[0], (targetMaskBandwidth-maskData[0]));
        //     }
        //     else
        //     {
        //         m_specCalc.SetupMaskMarginBand(DOT11_SPEC_MARGIN_LOWER_ADJACENT, (-(maskData[3]-maskData[0])/2)-maskData[0], (maskData[3]-maskData[0]));
        //         m_specCalc.SetupMaskMarginBand(DOT11_SPEC_MARGIN_UPPER_ADJACENT, ((maskData[3]-maskData[0])/2)+maskData[0], (maskData[3]-maskData[0]));
        //     }

        // };//SetMask()


        // void checkMaskParameters()
        // {
        //     //check the sample rate used for the mask of the spectrum
        //     if(!(setup()->SpectrumGetMaskSampleRate() > 0))
        //     {
            
       
        //         if(setup()->SignalGetSampleRate()>0)
        //         {
        //             setup()->SpectrumSetMaskSampleRate( setup()->SignalGetSampleRate() );
        //             setup()->SpectrumEnableMaskInternal(true);
        //         }
        //         else if((double)(RF.GetMeasureSampleRate(setup()->CapturePin())[*ActiveSites.Begin()]) > 0)
        //         {
        //             setup()->SpectrumSetMaskSampleRate( (double)(RF.GetMeasureSampleRate(setup()->CapturePin())[*ActiveSites.Begin()]) );
        //             setup()->SpectrumEnableMaskInternal(true);
        //         }
        //         else
        //         {
        //             UTL_ReportError(
        //                 UTL_ERR_INVALID_PARAMETER, 
        //                 "WlanTxCalcImpl::Prepare() ERROR-> Sample rate used by spectral mask has to be larger than 0. ", 
        //                 setup()->CapturePin(), 
        //                 NO_SITES, 
        //                 StringS((setup()->CalcName()).c_str()),
        //                 __FILE__,
        //                 __LINE__
        //             );

        //             setup()->SpectrumEnableMaskInternal(false);
        //             return;
        //         }
        //     }

                
        //     double capturedSignalExcessSampleRateFactor = 0.15;
        //     if(( (setup()->SpectrumGetMaskSampleRate())+std::numeric_limits<double>::epsilon()) < (setup()->SpectrumGetMaskBandwidth()+(capturedSignalExcessSampleRateFactor*setup()->SpectrumGetMaskBandwidth())))
        //     {
        //         setup()->SpectrumEnableForcedMaskInternal(true);   
        //     }
        //     else
        //     {
        //         setup()->SpectrumEnableForcedMaskInternal(false);
        //     }
        //     setup()->SpectrumEnableMaskInternal(true);

        // }// checkMaskParameters()

        

    
        virtual StringS1D GetCalcNames() override
        {
            StringS1D wlanNames(1);
            wlanNames[0]  = setup()->CalcName().c_str();
            // if(setup()->SpectrumIsEnabledMaskInternal()) 
            // {
            //     wlanNames.Resize(2);
            //     wlanNames[1] = m_specCalc.GetCalcName();
            // }
            
            return wlanNames;
        }

        // void DemodLoadReferencePrecomputeData(const Dot11AxWaveformData &waveformData)
        // {
        //     if(!setup()->IsCalcEnabled()) 
        //     {
        //         return;
        //     }

        //     SitesContext cxt(LOADED_SITES_TYPE); 
                                    
        //     size_t refSize = waveformData.refArray.GetSize()/2;
        //     Dot11axFrameConfig *config = Dot11axFrameConfigFact::GetConfig(waveformData.ppduFormat, waveformData.signalBandwidth);
        //     if(config == NULL)
        //     {
        //         UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to use precomputed data!", setup()->CapturePin(), NO_SITES, StringS( (setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        //     }

        //     config->SetDataCpType(waveformData.cyclicPrefix);
        //     config->SetLtfLength(waveformData.heLtfLength);
        //     config->SetSamplingParams(waveformData.refSampleRate, refSize);
        //     config->BuildSymbolIndices();
        //     std::vector<SymbolParams> *params =   config->GetSymbolIndicesPtr();

        //     // LTXC::Cosmos::CpuTickTime startTick;
        //     // std::cout.precision(17);
        //     // std::cout<< "Time at DemodLoadReferencePrecomputeData(): " << startTick.time()  << std::endl;
            
        //     FloatM1D fft;
        //     size_t startIndex;
        //     size_t stopIndex;
        //     size_t numSymbols = params->size();
        //     IntS fftSize;
        //     FloatM1D demodPrecomputeData;
        //     demodPrecomputeData.Resize(waveformData.refArray.GetSize());
        //     for(size_t i = 0;i<numSymbols;++i)
        //     {
        //         startIndex = (*params)[i].startIndex;
        //         stopIndex = (*params)[i].stopIndex;
        //         fftSize = stopIndex - startIndex + 1; 
        //         fft = MATH.ComplexFFT(waveformData.refArray.Slice(startIndex, stopIndex));
        //         VP.Pick(fft,0,1, demodPrecomputeData,startIndex,1, fftSize); 
        //     }
        //     delete config;
        //     // printf("    -> Num Symbols  = %lu\n",numSymbols);
        //     // printf("    -> ref_cache_sz  = %i\n", demodPrecomputeData.GetSize());
            

        //     //Create buffers and assign data
        //     int ref_sz = waveformData.refArray.GetSize();
        //     int ref_cache_sz = 0;
        //     if(demodPrecomputeData.GetSize()) {ref_cache_sz = demodPrecomputeData.GetSize();}
            
        //     int sidx = 0;
        //     int sitecount;
        //     StringS refBuffer;
        //     PinM capturePin = setup()->CapturePin();  
              
        //     if(ref_cache_sz) //ref_cache_ary = refSymArray = waveData.demodPrecomputeData
        //     {
        //         setup()->DemodSetPreComputeData(true);

        //         //Create buffer here for waveData.demodPrecomputeData
        //         refBuffer = StringS(setup()->GetOriginalReferencePrecomputeBuffName().c_str());

        //         if(!DATABUFF.IsInContext(refBuffer) )
        //         {
        //             DATABUFF.Create(refBuffer, DATABUFF_DOUBLE_DATA);
        //         } 
        //         else
        //         {
        //             DATABUFF.ReleaseStorage(refBuffer); //release
        //         }
        //         DATABUFF.Write(refBuffer, capturePin, demodPrecomputeData);//write again
        //     }
        // }; //LoadDemodReferencePrecomputeData()  


        // SpectrumCalc m_specCalc;

       
}; //WlanTxCalcImpl

    } //APPS
} //UTL