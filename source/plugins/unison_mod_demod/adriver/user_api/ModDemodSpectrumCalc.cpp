#include "UTL_ModDemodSpectrumCalc.h"
#include "ModDemodSpectrumCalcImpl.h"


namespace UTL {
    namespace APPS {

//////////////////////////////////////////////
//   IMPLEMENTATION Definition            /////
///////////////////////////////////////////////

//class SpectrumCalc::SpectrumCalcImpl
//{
//    public:
//    //since this implementation class is only available 
//    //in this cpp I am defining the members public to
//    //avoid another wrapper of identical function names
//        SpectrumCalcImpl(const StringS &SetupName) { setup() = PowerSpectrumBuffered::GetPowerSpectrum(SetupName); };
//        std::shared_ptr<PowerSpectrumBuffered> setup();

//};


//////////////////////////////////////////////
//   Pass through to IMPL                /////
///////////////////////////////////////////////
auto SpectrumCalc::calc() -> SpectrumCalcImpl*
{ return static_cast<SpectrumCalcImpl*>(BaseCalc::calc()); }

auto SpectrumCalc::calc() const -> SpectrumCalcImpl const*
{ return static_cast<SpectrumCalcImpl const*>(BaseCalc::calc()); }

SpectrumCalc::SpectrumCalc(const StringS &SetupName, const PinM &MeasurePin) : BaseCalc(std::move(std::unique_ptr<SpectrumCalcImpl>(new SpectrumCalcImpl(SetupName, MeasurePin))))
{  
}

SpectrumCalc::~SpectrumCalc() 
{
 
}


void SpectrumCalc::SetOffsetSamples(const UnsignedM &OffsetSamples)
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}

UnsignedM SpectrumCalc::GetOffsetSamples() const
{
    return calc()->CalcOffsetSamples();
}

UnsignedS SpectrumCalc::GetSamples() const
{
    return calc()->setup()->CalcSamples();
}

void SpectrumCalc::SetNumCaptures(const UnsignedS &NumCaptures)
{
    calc()->setup()->SetNumLoops(NumCaptures);
}

void SpectrumCalc::ComplexSetup(const IntS &NumSamples, 
                                       const FloatS &SampleRate, 
                                       const FloatS &rbw, 
                                       const FloatS &CenterFrequency
                                       )
{
    calc()->setup()->ComplexSetup(NumSamples, SampleRate, rbw, CenterFrequency);
}

void SpectrumCalc::ComplexSetup(  const IntS &NumSamples, 
                            const FloatS &SampleRate, 
                            const FloatS &rbw, 
                            const FloatS &CenterFrequency,
                            const FloatS &PercentOverlap,
                            const SpectrumDetectorMode &detectorMode
                          )
{
    calc()->setup()->ComplexSetup(NumSamples, SampleRate, rbw, CenterFrequency, PercentOverlap, detectorMode );
}

void SpectrumCalc::RealSetup( const IntS &NumSamples, 
                    const FloatS &SampleRate, 
                    const FloatS &rbw, 
                    const FloatS &StartFrequency
                  )
{
    calc()->setup()->RealSetup(NumSamples, SampleRate, rbw, StartFrequency);
}

void SpectrumCalc::RealSetup( const IntS &NumSamples, 
                    const FloatS &SampleRate, 
                    const FloatS &rbw, 
                    const FloatS &StartFrequency,
                    const FloatS &PercentOverlap,
                    const SpectrumDetectorMode &detectorMode
                  )
{
    calc()->setup()->RealSetup(NumSamples, SampleRate, rbw, StartFrequency, PercentOverlap, detectorMode);
}


void SpectrumCalc::SetupBandMeasure(const StringS &MeasureTag, 
                                           const FloatS &CenterFrequency, 
                                           const FloatS &Bandwidth)
{
    calc()->setup()->SetupBandMeasure(MeasureTag, CenterFrequency, Bandwidth);
}

void SpectrumCalc::SetupAclrMeasure( 
                           const StringS &ChannelTag,
                           const FloatS &CenterFrequency,
                           const FloatS &MainChannelBandwidth, 
                           const FloatS &Offset, 
                           const FloatS &Bandwidth
                         )
{
    calc()->setup()->SetupAclrMeasure(ChannelTag, CenterFrequency, MainChannelBandwidth, Offset, Bandwidth);                   
}

void SpectrumCalc::AddAclrChannel(
                         const StringS &ChannelTag,
                         const FloatS &Offset,
                         const FloatS &Bandwidth
                       )
{
    calc()->setup()->AddAclrChannel(ChannelTag, Offset, Bandwidth);                            
}

void SpectrumCalc::SetupAclrMeasure( 
                           const StringS &ChannelTag,
                           const FloatS &CenterFrequency,
                           const FloatS &MainChannelBandwidth, 
                           const FloatS &Offset, 
                           const FloatS &Bandwidth,
                           const AclrChannel &Channel
                         )
{
    calc()->setup()->SetupAclrMeasure( ChannelTag, CenterFrequency, MainChannelBandwidth, Offset, Bandwidth, Channel);
}
                         

void SpectrumCalc::SetupIntegratedPhaseNoise(   const StringS &MeasureTag,
                                   const FloatS &carrierOffsetStartFrequency,
                                   const FloatS &carrierOffsetStopFrequency)
{
    calc()->setup()->SetupIntegratedPhaseNoise(MeasureTag, carrierOffsetStartFrequency, carrierOffsetStopFrequency);
}      

void SpectrumCalc::SetupPhaseNoise(const StringS &MeasureTag, 
                        const FloatS &CarrierOffset, 
                        const FloatS &Bandwidth)
{
    calc()->setup()->SetupPhaseNoise(MeasureTag, CarrierOffset, Bandwidth);
}

void SpectrumCalc::SetupPhaseNoise(const StringS &MeasureTag, 
                              const FloatS &CarrierOffset)
{
   calc()->setup()->SetupPhaseNoise(MeasureTag, CarrierOffset, UTL_VOID);
}

void SpectrumCalc::SetupPeakPower(const StringS &MeasureTag)
{
    calc()->setup()->SetupPeakPower(MeasureTag);
}

void SpectrumCalc::SetupPeakFrequency(const StringS &MeasureTag)
{
    calc()->setup()->SetupPeakFrequency(MeasureTag);
}

void SpectrumCalc::SetupPeakPower( const StringS &MeasureTag, 
                  const FloatS &centerFreq, 
                  const FloatS &bandwidth
                 )
{
    calc()->setup()->SetupPeakPower(MeasureTag, centerFreq, bandwidth);
}
                
void SpectrumCalc::SetupPeakFrequency( const StringS &MeasureTag, 
                     const FloatS &centerFreq, 
                     const FloatS &bandwidth
                   )
{
    calc()->setup()->SetupPeakFrequency(MeasureTag, centerFreq, bandwidth);
}

void SpectrumCalc::SetupTonePower(const StringS &MeasureTag)
{
    calc()->setup()->SetupTonePower(MeasureTag);
}

void SpectrumCalc::SetupToneFrequency(const StringS &MeasureTag)
{
    calc()->setup()->SetupToneFrequency(MeasureTag);
}

void SpectrumCalc::SetupTonePower(const StringS &MeasureTag, const FloatS &frequency)
{
    calc()->setup()->SetupTonePower(MeasureTag, frequency);
}

void SpectrumCalc::SetAbsoluteLimit(   const FloatM &startFreq, 
                        const FloatM &startValuedBm, 
                        const FloatM &stopFreq,
                        const FloatM &stopValuedBm
                     )
{
    calc()->setup()->SetLinearMarker(startFreq, startValuedBm, stopFreq, stopValuedBm);
}
                     
void SpectrumCalc::SetAbsoluteLimit(  const FloatM &centerFreq, 
                     const FloatS &bandwidth, 
                     const FloatM &valuedBm
                   )
{
    calc()->setup()->SetBandMarker(centerFreq, bandwidth, valuedBm);
}

                                
void SpectrumCalc::SetRelativeLimit(const FloatM &startFreq, 
                                const FloatM &startValuedB, 
                                const FloatM &stopFreq,
                                const FloatM &stopValuedB)
{
    calc()->setup()->SetLinearMarker(startFreq, startValuedB, stopFreq, stopValuedB, true);
}
                                
void SpectrumCalc::SetRelativeLimit(  const FloatM &centerFreq, 
                     const FloatS &bandwidth, 
                     const FloatM &valuedB
                   )
{
    calc()->setup()->SetBandMarker(centerFreq, bandwidth, valuedB, true);
}
                                
void SpectrumCalc::SetReferenceBandwidth(const FloatS &centerFreq, 
                             const FloatS &Bandwidth, const MaskReference &RefType
                             )
{
    calc()->setup()->SetMaskReference(centerFreq, Bandwidth, RefType);
}

        
void SpectrumCalc::SetupMaskMargin(const StringS &MarginTag, const FloatS &StartFreq, const FloatS &StopFreq)
{
    calc()->setup()->SetupMaskMargin(MarginTag, StartFreq, StopFreq);
}

void SpectrumCalc::SetupMaskMarginBand(const StringS &MarginTag, const FloatS &centerFreq, const FloatS &bandwidth)
{
    calc()->setup()->SetupMaskMarginBand(MarginTag, centerFreq, bandwidth);
}

void SpectrumCalc::SetupIMD()
{
    calc()->setup()->SetupIMD();
}


FloatS SpectrumCalc::GetStartFrequency()
{
    return calc()->setup()->GetStartFrequency();
}

FloatS SpectrumCalc::GetRbw()
{
    return calc()->setup()->GetRbw();
}

FloatS SpectrumCalc::GetNumFrequencyBins()
{
    return calc()->setup()->GetNumFrequencyBins();
}

void SpectrumCalc::SetSpectralInversion(const BoolS &invertSpectrum)
{
    calc()->setup()->SetSpectralInversion(invertSpectrum);
}

void SpectrumCalc::ForceLoadMask(const BoolS Enable)
{
    calc()->setup()->ForceLoadMask(Enable);
}

void SpectrumCalc::SpectrumEnable(const BoolS &EnableSpectrum)
{
    calc()->setup()->SpectrumEnable(bool(EnableSpectrum));
}

BoolS SpectrumCalc::IsSpectrumEnabled()
{
    return calc()->setup()->IsCalcEnabled();
}

void SpectrumCalc::EnableSpectrumOptimization(const BoolS &EnableSpectrumOptimization)
{
    calc()->setup()->SetSpectrumOptimizedEnable(EnableSpectrumOptimization);
}

BoolS SpectrumCalc::IsSpectrumOptimizationEnabled()
{
    return calc()->setup()->GetSpectrumOptimizedEnable();
}

void SpectrumCalc::Print() const
{
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const SpectrumCalc& spec)
{
    return spec.calc()->setup()->dumpSetup(os);
}

    } //APPS
} //UTL