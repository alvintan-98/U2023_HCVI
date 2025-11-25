#include "UTL_ModDemodSpectrumResults.h"
#include "ModDemodSpectrumResultsImpl.h"


namespace UTL {
    namespace APPS {



    
SpectrumResults::SpectrumResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<SpectrumResultsImpl>(new SpectrumResultsImpl(SetupName, MeasurePin))))
{
}

SpectrumResults::~SpectrumResults() 
{
    
}

auto SpectrumResults::result() -> SpectrumResultsImpl*
{  return static_cast<SpectrumResultsImpl*>(BaseResults::result()); }

auto SpectrumResults::result() const -> SpectrumResultsImpl const*
{  return static_cast<SpectrumResultsImpl const*>(BaseResults::result()); }



FloatM SpectrumResults::GetBandPower(const StringS &ResultTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    FloatM  Result;
    result()->setup()->GetResults(ResultTag, Result);
    return Result;
}

FloatM SpectrumResults::GetBandPower(const StringS &ResultTag, const UnsignedS &CaptureNum)
{
    ResultsSitesContext ctx(GetCalcSites());
    FloatM  Result;
    result()->setup()->GetResults(ResultTag, CaptureNum, Result);
    return Result;
}

void SpectrumResults::ReadSpectrum(FloatM1D &SpectrumArray)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->GetSpectrum(SpectrumArray);
}

void SpectrumResults::ReadMarkerArray(FloatM1D &markers)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->GetMarkerArray(markers);
}

FloatM SpectrumResults::GetAclrResult( 
                         const StringS &ChannelTag, 
                         const AclrChannel &channel
                      ) 
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetAclrResult(ChannelTag, channel);
}


FloatM SpectrumResults::GetAclrResultAbs( const StringS &ChannelTag, 
                         const AclrChannel &channel
                      ) 
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetAclrAbsPower(ChannelTag, channel);
}

FloatM SpectrumResults::GetAclrCenterChannelPower() 
{
    ResultsSitesContext ctx(GetCalcSites());
    FloatM Result;
    result()->setup()->GetAclrCenterChannelPower(Result);
    return Result;
}

FloatM SpectrumResults::GetPhaseNoiseResults(const StringS &ResultTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    FloatM Result;
    result()->setup()->GetPhaseNoiseResults(ResultTag, Result);
    return Result;
}

FloatM SpectrumResults::GetPeakPower(const StringS &MeasureTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetPeakPower(MeasureTag);
}

FloatM SpectrumResults::GetPeakFrequency(const StringS &MeasureTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetPeakFrequency(MeasureTag);
}

IntM SpectrumResults::GetPeakSegment(const StringS &MeasureTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetPeakSegment(MeasureTag);
}

TonePowerResults SpectrumResults::GetToneResults(const StringS &MeasureTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetToneResults(MeasureTag);
}

BoolM SpectrumResults::GetMaskResult()
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetMask();
}

FloatM SpectrumResults::GetMinMaskMargin(const StringS &MarginTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetMinMaskMargin(MarginTag);
}

FloatM SpectrumResults::GetMinMaskMarginFrequency(const StringS &MarginTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetMinMaskMarginFrequency(MarginTag);
}
 
ImdResults SpectrumResults::GetIMD()
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetIMD();
}

ImdResults SpectrumResults::GetIMD(const UnsignedS &CaptureNum)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetIMD(CaptureNum);
}

void SpectrumResults::Plot(const StringS &plotTag)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->Plot(plotTag);
}

void SpectrumResults::Plot(const StringS &workspaceName, const StringS &plotName, const StringS &spectrumTraceName)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->Plot(workspaceName, plotName, spectrumTraceName);
}

void SpectrumResults::SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->SetPlotBandwidth(bandwidth, centerFreq);
}

ObwResults SpectrumResults::GetObw(const FloatS &percentPower)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetObw(percentPower);
}

ObwResults SpectrumResults::GetObw()
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetObw(99.0);
}

void SpectrumResults::Print() const 
{
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const SpectrumResults& spec)
{
    return spec.result()->setup()->dumpResults(os);
}


    } //APPS
} //UTL