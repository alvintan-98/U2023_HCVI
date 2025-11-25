#include <limits>
#include <cmath>
#include "Nr5gExec.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
//#include "UTL_ModDemodPlotter.h"
//#include "UTL_ModDemod.h"




namespace UTL { 
    namespace APPS {

Nr5gExec::Nr5gExec(std::string calcIdString, const PinM &MeasurePin) : GenericCalcBuffered(calcIdString, MeasurePin)
        , m_execName(calcIdString)
        , m_refPrecomputeBufferName(calcIdString + "_REFPRECOMPUTEARRAY")
        , m_refBufferName(calcIdString+"_REFARRAY")
        , m_evmResultBufferName(calcIdString+"_RESULTEVM")
        , m_constellationResultBuffer (calcIdString+"_RESULTCONSTEL")
        , m_analyzedTimedomainDataBuffer (calcIdString+"_ANALYZEDTIMED") 
        , m_demodStatus (calcIdString+"_DEMODSTATUS")
        , m_dataEvmVsSymbolResultBufferName (calcIdString + "_RESULT_DATAEVMVSSYMBOL")
        , m_dataEvmVsSlotResultBufferName (calcIdString + "_RESULT_DATAEVMVSSLOT")
        , m_dmrsEvmVsSymbolResultBufferName (calcIdString + "_RESULT_DMRSEVMVSSYMBOL")
        , m_dmrsEvmVsSlotResultBufferName (calcIdString + "_RESULT_DMRSEVMVSSLOT")
        {
            // buffer related variables: 
            
            // from the constructor of NR5GDemodConfiguration: 
            m_channelBandwidth  = NR5G_BW_100MHZ;
            m_frequencyRange    = NR5G_FR1;
            m_numerology        = NR5G_30KHZ_SCS;
            m_dmrsDuration      = NR5G_DMRS_SINGLE_SYMBOL;
            m_puschMappingType  = NR5G_PUSCH_TYPEA;
            m_dmrsPosition      = NR5G_DMRS_POS2;
            m_dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;  
            m_dmrsAddPos        = 1;
            m_transformPrecodingEnabled = true; ///< Transform precoding enabled = DFT-S-OFDM
            
            // Demodulator and Results Options    ----> some from the constructor of NR5GDemodOptions()
            m_enableConstellation       = false;
            m_enableDcOffsetCorrection  = false;
            m_enableEvmResults          = true;
            m_enablePrecompute          = false;
            m_demodSyncMode             = NR5G_FREE_RUN;
            m_debug                     = 0;
            m_saveAnalyzedTimeDomain    = false;
            m_expectedNumComplexSamples = 0;
            m_resampleMode              = NR5G_DOWNSAMPLE_ONLY;
            m_enableDemodResampler      = false;
            
            // ACLR related settings
            m_enableAclrNr              = false;
            m_enableAclrUTRA1           = false;
            m_enableAclrUTRA2           = false;
            m_aclrCenterFreq            = 0.0;      //<Specifies the center frequency of the RfPowerSpectrum. Default is 0Hz.
            m_aclrNumberOfSamples       = 0;
         //   m_aclrOffsetSamples         = 0;
            m_aclrOverlap               = 0.5;      //<Specifies the overlap of the RfPowerSpectrum calculation. Default is 0.5. 
            m_aclrRBW                   = 100e3;    //<Specifies the desired RBW of the RfPowerSpectrum. Default is 100KHz
            m_aclrUsedRBW               = 0;        // the actual used RBW for the ACLR calculations. 
            m_aclrSampleRate            = 0;
            
            m_refSampleRate             = 0;
            m_refArrayHash              = UnsignedM(0);
            
            m_originalRefBufferName     = m_refBufferName;
            m_originalRefPrecomputeBufferName = m_refPrecomputeBufferName;
            m_originalRefSampleRate     = 0;
        };
        
void Nr5gExec::SetChannelBandwidth    (const NR5G_BANDWIDTH  value)   {CalcGuard(); m_channelBandwidth = value;};
void Nr5gExec::SetDebug               (const int value)               {CalcGuard(); m_debug = value;};
void Nr5gExec::SetDemodSyncMode       (const NR5G_SYNC_MODE value)    {CalcGuard(); m_demodSyncMode = value;};
void Nr5gExec::SetDmrsAddPos          (const int value)               {CalcGuard(); m_dmrsAddPos = value;};
void Nr5gExec::SetDmrsConfiguration   (const NR5G_DMRS_CONFIG value)  {CalcGuard(); m_dmrsConfiguration = value;};            
void Nr5gExec::SetDmrsDuration        (const NR5G_DMRS_DURATION value){CalcGuard(); m_dmrsDuration = value;};
void Nr5gExec::SetDmrsPosition        (const NR5G_DMRS_TYPEA_POS value){CalcGuard(); m_dmrsPosition = value;};
void Nr5gExec::SetEnableConstellation (const bool value)              {CalcGuard(); m_enableConstellation = value;};
void Nr5gExec::SetEnableDcOffsetCorrection(const bool value)          {CalcGuard(); m_enableDcOffsetCorrection = value;};
void Nr5gExec::SetFrequencyRange      (const NR5G_FREQ_RANGE value)   {CalcGuard(); m_frequencyRange = value;};
void Nr5gExec::SetNumerology          (const NR5G_NUMEROLOGY value)   {CalcGuard(); m_numerology = value;};
void Nr5gExec::SetPuschMappingType    (const NR5G_PUSCH_MAPPING_TYPE value){CalcGuard(); m_puschMappingType = value;};
void Nr5gExec::SetRefSampleRate       (const double value)            {CalcGuard(); m_refSampleRate = value;};
void Nr5gExec::SetRefArrayHash        (const UnsignedM value)         {CalcGuard(); m_refArrayHash = value;};
void Nr5gExec::SetResampleMode        (const NR5G_RESAMPLE_MODE value){CalcGuard(); m_resampleMode = value;};
void Nr5gExec::SetSaveAnalyzedTimeDomain(const bool value)            {CalcGuard(); m_saveAnalyzedTimeDomain = value;};
void Nr5gExec::SetTransformPrecodingEnabled(const bool value)         {CalcGuard(); m_transformPrecodingEnabled = value;}; 
void Nr5gExec::SetEnableEvmResults    (const bool value)              {m_enableEvmResults = value;};
void Nr5gExec::SetEnablePrecompute    (const bool value)              {m_enablePrecompute = value;};
void Nr5gExec::SetEnableDemodResampler(const bool value)              {m_enableDemodResampler = value;};
void Nr5gExec::DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples)    
    {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_expectedNumComplexSamples = expectedNumComplexSamples;}
void Nr5gExec::SetOriginalRefSampleRate(const double value)           {CalcGuard(); m_originalRefSampleRate = value;};
// ACLR settings: 
void Nr5gExec::SetEnableAclrNr         (bool enable)                   {m_enableAclrNr = enable; }
void Nr5gExec::SetEnableAclrUTRA1      (bool enable)                   {m_enableAclrUTRA1 = enable; }
void Nr5gExec::SetEnableAclrUTRA2      (bool enable)                   {m_enableAclrUTRA2 = enable; }
void Nr5gExec::SetAclrSampleRate       (const double value)            {CalcGuard(); m_aclrSampleRate = value;};
void Nr5gExec::SetAclrNumberOfSamples  (const double value)            {CalcGuard(); m_aclrNumberOfSamples = value;};
void Nr5gExec::SetAclrCenterFreq       (const double value)            {CalcGuard(); m_aclrCenterFreq = value;};
void Nr5gExec::SetAclrOverlap          (const double value)            {CalcGuard(); m_aclrOverlap = value;}; 
void Nr5gExec::SetAclrRBW              (const double value)            {CalcGuard(); m_aclrRBW = value;};   
//void Nr5gExec::SetAclrOffsetSamples    (const int    value)            {CalcGuard(); m_aclrOffsetSamples = value;};
void Nr5gExec::SetAclrUsedRBW          (const double value)            {CalcGuard(); m_aclrUsedRBW = value;};   

// Gets for the Nr5GExec variables
NR5G_BANDWIDTH      Nr5gExec::GetChannelBandwidth() const         {return(m_channelBandwidth);};
int                 Nr5gExec::GetDebugFlag() const                {return m_debug;};
NR5G_SYNC_MODE      Nr5gExec::GetDemodSyncMode() const            {return m_demodSyncMode;};
int                 Nr5gExec::GetDmrsAddPos() const               {return m_dmrsAddPos;};
NR5G_DMRS_CONFIG    Nr5gExec::GetDmrsConfiguration() const        {return m_dmrsConfiguration;};
NR5G_DMRS_DURATION  Nr5gExec::GetDmrsDuration() const             {return m_dmrsDuration;};
NR5G_DMRS_TYPEA_POS Nr5gExec::GetDmrsPosition() const             {return m_dmrsPosition;};
bool                Nr5gExec::GetEnableConstellation() const      {return m_enableConstellation;};        
bool                Nr5gExec::GetEnableDcOffsetCorrection() const {return m_enableDcOffsetCorrection;};
bool                Nr5gExec::GetEnableEvmResults() const         {return m_enableEvmResults;};
bool                Nr5gExec::GetEnablePrecompute() const         {return m_enablePrecompute;};
NR5G_FREQ_RANGE     Nr5gExec::GetFrequencyRange() const           {return m_frequencyRange;};
NR5G_NUMEROLOGY     Nr5gExec::GetNumerology() const               {return m_numerology;};
NR5G_PUSCH_MAPPING_TYPE Nr5gExec::GetPuschMappingType() const     {return m_puschMappingType;};
double              Nr5gExec::GetRefSampleRate() const            {return m_refSampleRate;};
UnsignedM           Nr5gExec::GetRefArrayHash() const             {return m_refArrayHash;};
NR5G_RESAMPLE_MODE  Nr5gExec::GetResampleMode() const             {return m_resampleMode; };
bool                Nr5gExec::GetSaveAnalyzedTimeDomain() const   {return m_saveAnalyzedTimeDomain;};
bool                Nr5gExec::GetTransformPrecodingEnabled() const{return m_transformPrecodingEnabled;}; 
bool                Nr5gExec::GetEnableDemodResampler() const     {return m_enableDemodResampler;};
// GETS related to the buffer name
std::string         Nr5gExec::GetDemodStatusBuffName() const      {return(m_demodStatus);};
std::string         Nr5gExec::GetEvmResultsBuffName() const       {return(m_evmResultBufferName);};
std::string         Nr5gExec::GetExecName() const                 {return(m_execName);};
std::string         Nr5gExec::GetReferenceBuffName() const        {return(m_refBufferName);};
std::string         Nr5gExec::GetRefPrecomputeBuffName() const    {return(m_refPrecomputeBufferName);};
std::string         Nr5gExec::GetConstellationResultBuffName() const        {return(m_constellationResultBuffer);};
std::string         Nr5gExec::GetOriginalReferenceBuffName() const          {return(m_originalRefBufferName); };                
std::string         Nr5gExec::GetOriginalReferencePrecomputeBuffName() const{return(m_originalRefPrecomputeBufferName);};
std::string         Nr5gExec::GetAnalyzedTimedomainDataBuffName() const     {return(m_analyzedTimedomainDataBuffer);};
unsigned            Nr5gExec::DemodGetExpectedNumComplexSamples() const     {return(m_expectedNumComplexSamples);}
double              Nr5gExec::GetOriginalRefSampleRate() const    {return(m_originalRefSampleRate);}
std::string         Nr5gExec::GetDataEvmVsSymbolBuffName() const  {return(m_dataEvmVsSymbolResultBufferName);};
std::string         Nr5gExec::GetDataEvmVsSlotBuffName() const    {return(m_dataEvmVsSlotResultBufferName);};
std::string         Nr5gExec::GetDmrsEvmVsSymbolBuffName() const  {return(m_dmrsEvmVsSymbolResultBufferName);};
std::string         Nr5gExec::GetDmrsEvmVsSlotBuffName() const    {return(m_dmrsEvmVsSlotResultBufferName);}; 
// GETS related to the ACRL calculations
bool                Nr5gExec::GetEnableAclrAny() const            {return (m_enableAclrNr||m_enableAclrUTRA1||m_enableAclrUTRA2); } ;
bool                Nr5gExec::GetEnableAclrNr() const             {return m_enableAclrNr; } ;
bool                Nr5gExec::GetEnableAclrUTRA1() const          {return m_enableAclrUTRA1; } ;
bool                Nr5gExec::GetEnableAclrUTRA2() const          {return m_enableAclrUTRA2; } ;
// GETS for the ACLR measurements
double              Nr5gExec::GetAclrSampleRate() const           {return(m_aclrSampleRate); };
double              Nr5gExec::GetAclrNumberOfSamples() const      {return(m_aclrNumberOfSamples); };
double              Nr5gExec::GetAclrCenterFreq() const           {return(m_aclrCenterFreq); };
double              Nr5gExec::GetAclrOverlap() const              {return(m_aclrOverlap); }; 
double              Nr5gExec::GetAclrRBW() const                  {return(m_aclrRBW); };   
//int                 Nr5gExec::GetAclrOffsetSamples() const        {return(m_aclrOffsetSamples); };
double              Nr5gExec::GetAclrUsedRBW() const              {return(m_aclrUsedRBW); };

// GETS for the specific DSP values needed for the demodulator
NR_NUMEROLOGY       Nr5gExec::ConvertNumerologyToDspVal(NR5G_NUMEROLOGY value)
{   
    NR_NUMEROLOGY numerologyDsp = MU_0;
    if (value == NR5G_30KHZ_SCS)
        numerologyDsp = MU_1;
    if (value == NR5G_60KHZNCP_SCS)
        numerologyDsp = MU_2_NCP;
    if (value == NR5G_60KHZECP_SCS)
        numerologyDsp = MU_2_ECP;
    if (value == NR5G_120KHZ_SCS)
        numerologyDsp = MU_3;
    if (value == NR5G_240KHZ_SCS)
        numerologyDsp = MU_4;
        
    return numerologyDsp;
}  
NR_CHANNEL_BW Nr5gExec::ConvertChannelBwToDspVal(NR5G_BANDWIDTH  value)
{
   NR_CHANNEL_BW channelBandwidth = CH_BW_100M; //default value
    switch (value)
    {
    case (NR5G_BW_5MHZ):
        channelBandwidth = CH_BW_5M;
        break;
    case (NR5G_BW_10MHZ):
        channelBandwidth = CH_BW_10M;
        break;
    case (NR5G_BW_15MHZ):
        channelBandwidth = CH_BW_15M;
        break;
    case (NR5G_BW_20MHZ):
        channelBandwidth = CH_BW_20M;
        break;
    case (NR5G_BW_25MHZ):
        channelBandwidth = CH_BW_25M;
        break;
    case (NR5G_BW_30MHZ):
        channelBandwidth = CH_BW_30M;
        break;
    case (NR5G_BW_35MHZ):               // Added May 2023 for Release 17
        channelBandwidth = CH_BW_35M;
        break;
    case (NR5G_BW_40MHZ):
        channelBandwidth = CH_BW_40M;
        break;
    case (NR5G_BW_45MHZ):               // Added May 2023 for Release 17
        channelBandwidth = CH_BW_45M;
        break;
    case (NR5G_BW_50MHZ):
        channelBandwidth = CH_BW_50M;
        break;
    case (NR5G_BW_60MHZ):
        channelBandwidth = CH_BW_60M;
        break;
    case (NR5G_BW_70MHZ):
        channelBandwidth = CH_BW_70M;
        break;
    case (NR5G_BW_80MHZ):
        channelBandwidth = CH_BW_80M;
        break;
    case (NR5G_BW_90MHZ):
        channelBandwidth = CH_BW_90M;
        break;
    case (NR5G_BW_100MHZ):
        channelBandwidth = CH_BW_100M;
        break;
    case (NR5G_BW_200MHZ):
        channelBandwidth = CH_BW_200M;
        break;
    case (NR5G_BW_400MHZ):
        channelBandwidth = CH_BW_400M;
        break;
    default:
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Nr5gExec::userCode()->ERROR->Invalid channel bandwidth!", "");
        break;
    };
    return channelBandwidth;
}
NR_FREQUENCY_RANGE Nr5gExec::ConvertFreqRangeToDspValue(NR5G_FREQ_RANGE value)
{
    NR_FREQUENCY_RANGE frequencyRange = FR1;
    if (value == NR5G_FR2)
        frequencyRange = FR2;
    return frequencyRange; 
}

void Nr5gExec::ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate,
                                   unsigned &upsampleRatio, unsigned &downsampleRatio)
{

    double fsRatio = desiredSampleRate / startSampleRate;

    int   numerator   = 1;
    int   denominator = 1;
    double deltRatio   = ((double)numerator) / ((double)denominator);
    while (deltRatio != fsRatio)
    {
        if (deltRatio < fsRatio)
            ++numerator;
        else
        {
            ++denominator;
            numerator = (int)((int)(fsRatio * (double)denominator));
        }
        deltRatio = ((double)numerator) / ((double)denominator);
    }

    upsampleRatio   = numerator;
    downsampleRatio = denominator;
}

void Nr5gExec::IntFrac(const double &value, double &frac_val, int &int_val)
{
        double locvalue = value;
        double intval;
        if (value > 0)
            intval = floor(locvalue);
        else
            intval = ceil(locvalue);
        locvalue -= intval;
        frac_val = locvalue;
        int_val  = ((int)intval);
}

std::vector<double>  Nr5gExec::GetSampleRateSuggestions(const double minBandwidthRequired)
{

    std::vector<double> rates;
    double refSampleRate = GetRefSampleRate();
    if(IsCalcEnabled() && (refSampleRate>0.0))  //If we are running demodulation we should run the sample rate at an integer multiple of the reference rate
    {
    
       if(minBandwidthRequired<=refSampleRate)
       {
            rates.push_back(refSampleRate);
            return (rates);
       }
    
       int minRat = (int)ceil(minBandwidthRequired/refSampleRate);
 
       for(size_t i = 0;i<3;++i)
       {
            rates.push_back((minRat+i)*refSampleRate);
       }
  
    }else
    {
    
        const std::vector<double> baseRates = {7.68e6, 11.52e6, 19.2e6};
        for(size_t i = 0;i<baseRates.size();++i)
        {
            if(minBandwidthRequired<baseRates[i])
            {
                rates.push_back(baseRates[i]);
            }else
            {
                int rat = (int)ceil(minBandwidthRequired/baseRates[i]);
                rates.push_back(rat*baseRates[i]);
            }
        }
    }

    return(rates);

}


bool Nr5gExec::GetDemodStatus() const
{
   if ( !IsCalcEnabled())
   {
       UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDemodStatus()->ERROR->DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
       return(false);
   }      
    std::string dStatusBuff = this->GetDemodStatusBuffName();
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(dStatusBuff.c_str()), this->CapturePin(), this->DataTimeout()));
    if(resultSize.AnyEqual(0)) //if (DATABUFF.IsDataComplete(dStatusBuff.c_str(), this->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDemodStatus()->ERROR->Timeout while reading demod status. Attempt to read results before calculation has finished!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
    
    IntM1D demodStatus;
    DATABUFF.Read(StringS(dStatusBuff.c_str()), this->CapturePin(), demodStatus);
    
    BoolM demodStatusBoolM(true);
    
    // check for DEMOD_OK first. All demodulators on all sites finished in OK state. 
    if (!demodStatus[0].AllNotEqual(DEMOD_OK))
    {   
//        std::cout<< "All are DEMOD_OK !" <<std::endl;
        return (true);
    }
    
    // DEMOD is NOT ENABLED
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if ( demodStatus[*siterator][0] == DEMOD_NOT_ENABLED )
        {   
            demodStatusBoolM[*siterator] = false;
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->NR5G Demodulator not enabled!", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        }
    }
    if ( demodStatusBoolM.AnyEqual(false) )
    {   return (false);     }
    
    // DEMOD timed out !!! 
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if ( demodStatus[*siterator][0] == DEMOD_TIMED_OUT )
        {   
            demodStatusBoolM[*siterator] = false;
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Analyzed time domain did not finish writing to the buffer! \n Increase time out by using SetDataTimeout!", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        }
    }
    if ( demodStatusBoolM.AnyEqual(false) )
    {   return (false);
    }
    
    // UPSAMPLE not supported 
    if (demodStatus[0].AnyEqual(DEMOD_UPSAMPLE_NOT_SUPPORTED))
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Upsample is not supported! Found", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
    
    // UPSAMPLE - fraction array size. 
    if (demodStatus[0].AnyEqual(DEMOD_UPSAMPLE_FRAC_ARY_SZ))
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR-> Decimation requires fractional array size\n!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
    
    // errors from the demodulator
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        switch (demodStatus[*siterator][0])
        {
            case (DEMOD_ERROR_BAD_ALLOC):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Bad alloc in the demodulator!\n  >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_BAD_PARAMETER):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Bad parameter in the demodulator! \n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_BAD_ARRAY_SIZE):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Bad array size in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_GENERIC_PROBLEM):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Generic problem in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            default:
                break;
        }
    }
    if ( demodStatusBoolM.AnyEqual(false) )
    {   return (false);     }
    

    // any other errors  not specifically caught
    if (demodStatus[0].AnyGreater(DEMOD_OK))
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GExec::GetDemodStatus()->ERROR->Demodulator exited in error, did not finish the calculation!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
       
    return (false);
}


void Nr5gExec::Prepare()
{
//    std::cout<< "Nr5gExec::Prepare :: We are in prepare ! " << std::endl;
    CalcGuard(); 
//    std::cout<< "Nr5gExec::Prepare :: after Calc Guard ! " << std::endl;
    StringS resName         = StringS (GetEvmResultsBuffName().c_str());
    StringS constName       = StringS (GetConstellationResultBuffName().c_str());
    StringS analyzedTimedomainName   = StringS (GetAnalyzedTimedomainDataBuffName().c_str());
    StringS demodStatusName = StringS (GetDemodStatusBuffName().c_str());    
    
    StringS dataVsSymbol    = StringS (GetDataEvmVsSymbolBuffName().c_str());
    StringS dataVsSlot      = StringS (GetDataEvmVsSlotBuffName().c_str());
    StringS dmrsVsSymbol    = StringS (GetDmrsEvmVsSymbolBuffName().c_str());
    StringS dmrsVsSlot      = StringS (GetDmrsEvmVsSlotBuffName().c_str());
    
    //Create the results and constellation buffer   
    if(!DATABUFF.IsInContext(resName))
    {   //std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(resName, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(resName);
    }
    
    if(!DATABUFF.IsInContext(constName))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(constName, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(constName);
    }
    
    if(!DATABUFF.IsInContext(dataVsSymbol))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(dataVsSymbol, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(dataVsSymbol);
    }
    
    if(!DATABUFF.IsInContext(dataVsSlot))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(dataVsSlot, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(dataVsSlot);
    }
    
    if(!DATABUFF.IsInContext(dmrsVsSymbol))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(dmrsVsSymbol, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(dmrsVsSymbol);
    }
    
    if(!DATABUFF.IsInContext(dmrsVsSlot))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(dmrsVsSlot, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(dmrsVsSlot);
    }
    
    if(!DATABUFF.IsInContext(analyzedTimedomainName))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(analyzedTimedomainName, DATABUFF_DOUBLE_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(analyzedTimedomainName);
    }
    
    if(!DATABUFF.IsInContext(demodStatusName))
    {   // std::cout<< "Databuff results is not in context!! Create Buffer!!\n" <<std::endl;
        DATABUFF.Create(demodStatusName, DATABUFF_INT_32_DATA); 
    }else
    {   //std::cout<< "Databuff results is in context!!! Just Release storage!\n"<<std::endl;
        DATABUFF.ReleaseStorage(demodStatusName);
    }
    
    // check to see if the sample rates are >0, SITELESS, sample rates are the same for each site
    if (! (SampleRate()>0) )
    {   UTL_ReportError( UTL_ERR_INVALID_SETUP, "Nr5GExec::Prepare()->ERROR->Invalid signal sample rate. Signal sample rate should be greater than 0!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
    }
    // Check to see if the reference sample rate is >= 0 when the calc is enabled. 
    if ((! (this->GetRefSampleRate()>0)) && IsCalcEnabled() )
    {   UTL_ReportError( UTL_ERR_INVALID_SETUP, "Nr5GExec::Prepare()->ERROR->Invalid reference sample rate. Reference sample rate should be greater than 0! Use DemodLoadReferenceData() to update reference sample rate.", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
    }
    
//    std::cout<< "Nr5gExec::Prepare :: end of prepare ! " << std::endl;
    
}  

void Nr5gExec::ClearCalcBuffers()
{
    CalcGuard();
    RemoveResultsDataBuffers();
    ClearCalcReferenceBuffers();
}

void Nr5gExec::RemoveResultsDataBuffers()
{
    CalcGuard();
    std::set<StringS> buffNames;
    StringS resName = StringS (GetEvmResultsBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetDemodStatusBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetConstellationResultBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetDataEvmVsSymbolBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetDataEvmVsSlotBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetDmrsEvmVsSymbolBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    resName = StringS (GetDmrsEvmVsSlotBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);

    resName = StringS (GetAnalyzedTimedomainDataBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
    {
        if (DATABUFF.GetDataSize(*it) != 0){
            std::string msg = "In Nr5gExec::RemoveResultsDataBuffers(), results buffer " + std::string(*it) + " not cleared properly, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
//            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str()); //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__, __LINE__);
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        }
    }
}


void Nr5gExec::ClearCalcReferenceBuffers()
{
    StringS refPreCompBuffer = StringS(GetRefPrecomputeBuffName().c_str());
    DATABUFF.ReleaseStorage(refPreCompBuffer);
    if (DATABUFF.GetDataSize(refPreCompBuffer) != 0)
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), refPreCompBuffer " + std::string(refPreCompBuffer) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(refPreCompBuffer))).c_str());
        
    StringS refBuffer = StringS(GetReferenceBuffName().c_str()); // Clear buffers created in WlanCalc::LoadDemodReferenceData in ModDemodWlanCalc.cpp
    DATABUFF.ReleaseStorage(refBuffer);
    if (DATABUFF.GetDataSize(refBuffer) != 0)
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), refBuffer " + std::string(refBuffer) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(refBuffer))).c_str());
        
    StringS resampledRefBufferName;
    StringS resampledRefPrecomputeBufferName;
    if(m_refWaveBuffersAvailableMap.size()>0)
    {
        for(int i=0; i<m_refWaveBuffersAvailableMap.size(); i++)
        {
            resampledRefBufferName = StringS((m_originalRefBufferName+"_"+(std::to_string(i)).c_str()).c_str() );
            DATABUFF.ReleaseStorage(resampledRefBufferName);
            if (DATABUFF.GetDataSize(resampledRefBufferName) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), resampledRefBufferName " + std::string(resampledRefBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(resampledRefBufferName))).c_str());
                    
            resampledRefPrecomputeBufferName = StringS((m_originalRefPrecomputeBufferName+"_"+(std::to_string(i)).c_str()).c_str() );
            DATABUFF.ReleaseStorage(resampledRefPrecomputeBufferName);
            if (DATABUFF.GetDataSize(resampledRefPrecomputeBufferName) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), resampledRefPrecomputeBufferName " + std::string(resampledRefPrecomputeBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(resampledRefPrecomputeBufferName))).c_str());
        }
    }
}


void Nr5gExec::UpdateCaptureParams() 
{
    if(CalcSamples() > 0)
    {
        DemodSetExpectedNumComplexSamples(CalcSamples());
    }
    else
    {
        DemodSetExpectedNumComplexSamples(CaptureSamples());
    } 
    
    // one more check on parameters: 
    if ( (SampleRate()<=0) )
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "UpdateCaptureParams::Unable to resample data! Sample rate is <= 0.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
    }
    
    if ((this->GetOriginalRefSampleRate()<=0) && IsCalcEnabled() ) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "UpdateCaptureParams::Unable to resample data! Initial sample rate is <= 0.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
    } 
        
    DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(), DATABUFF_PER_PIN);
       
    // ==================================================================================================
    //              BEGIN : resample reference data (up and down)
    //                          & resample the refenrence mode has been enabled. Up or Down.
    // ==================================================================================================
    
//    std::cout<< "Nr5gExec::UpdateCaptureParams :: SampleRate()" << SampleRate() <<std::endl;
//    
//    std::cout<< "Nr5gExec::UpdateCaptureParams :: GetOriginalRefSampleRate() "<< GetOriginalRefSampleRate() <<std::endl;
    if(std::abs(SampleRate() - GetOriginalRefSampleRate()) > std::numeric_limits<double>::epsilon() && (GetResampleMode()==NR5G_RESAMPLE_REF) )
    {
        this->SetEnableDemodResampler(true);
        double inputSampleRate  = GetOriginalRefSampleRate();
        double outputSampleRate = SampleRate();      
        // check to see if the refence has already been up/down sampled
        for(auto it = m_refWaveBuffersAvailableMap.cbegin(); it != m_refWaveBuffersAvailableMap.cend() /*zzz*/; /*zzz*/)
        { 
            if ( (std::abs(it->second - SampleRate()) <= std::numeric_limits<double>::epsilon()) && DATABUFF.IsInContext(StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() )) )
            {
                this->SetEnableDemodResampler(false); // we already have the buffer, skip the resampler 
                m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str();
                this->SetRefSampleRate(it->second);
                if( GetEnablePrecompute() && DATABUFF.IsInContext(StringS((m_originalRefPrecomputeBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() ))  )
                {
                    m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName+"_"+(std::to_string(it->first)).c_str();
                }
                break;
             }else
             {
                if (!m_refWaveBuffersAvailableMap.empty() &&  !DATABUFF.IsInContext(StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() ) )  )
                    m_refWaveBuffersAvailableMap.erase(it++);
                else
                    ++it;
              } 
        }
        
        
        // Resample Reference waveform
        if(GetEnableDemodResampler())
        {
            TimeStamper::Stamp(CalcName()+"_Resampler_Begin_");
            int mapKey = 0;
            if(!m_refWaveBuffersAvailableMap.empty())
            {
                mapKey = (m_refWaveBuffersAvailableMap.end())->first;
                m_refWaveBuffersAvailableMap[mapKey] = SampleRate();
            }
            else
            {
                m_refWaveBuffersAvailableMap.insert({0, SampleRate()});
                mapKey = 0;
            }

            m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(mapKey).c_str());  
                    
            if(GetEnablePrecompute())
            {
                m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName+"_"+(std::to_string(mapKey).c_str());
            }
            
            double resamplingRatio = SampleRate()/GetOriginalRefSampleRate();
            
            // making up a config object to get the start and stop indeces of the symbols
            NR_NUMEROLOGY       numerologyDsp       = this->ConvertNumerologyToDspVal(m_numerology);            
            NR_CHANNEL_BW       channelBandwidthDsp = this->ConvertChannelBwToDspVal(m_channelBandwidth);
            NR_FREQUENCY_RANGE  frequencyRangeDsp   = this->ConvertFreqRangeToDspValue(m_frequencyRange);
            

            // Reference buffer
            FloatM1D refArray;
            const StringS refBufferName = StringS((GetOriginalReferenceBuffName()).c_str());
            SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there.  
            DATABUFF.Read(refBufferName, CapturePin(), refArray);
     
            unsigned        ref_sz      = refArray.GetSize();
//            std::cout<< "GetOriginalRefSampleRate " << GetOriginalRefSampleRate() << std::endl;
//            std::cout<< " (double)GetOriginalRefSampleRate() " << (double)GetOriginalRefSampleRate()<< " ref_sz/2 " << ref_sz/2<< " numerologyDsp " << numerologyDsp<<  " channelBandwidthDsp " << channelBandwidthDsp << " frequencyRangeDsp: " << frequencyRangeDsp << std::endl;
            NrConfiguration *inputFrameConfig = new NrConfiguration(
                                                (double)GetOriginalRefSampleRate(),
                                                ref_sz/2,
                                                numerologyDsp,
                                                channelBandwidthDsp,
                                                frequencyRangeDsp);                                                                              
            if(inputFrameConfig == NULL)
            {   
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to resample precomputed data! Missing NR5G frame information.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
            }                                    
            
            
            int numSymbols = inputFrameConfig->GetNumSymbols();
            int numSymbolsPerSlot = inputFrameConfig->GetNumSymbolsPerSlot();
            int inputNumSlotBlocks = (int)floor((double)numSymbols/(double)numSymbolsPerSlot);
        
            std::vector< NrSymbolParam > inputParamsVec;
        
            inputFrameConfig->GetSymbolParams(inputParamsVec);  //retrieve all symbol params
            
            unsigned newRef_sz = 0;
            
            //checking for unsupported sample rates
            for(int t=0; t<(int)numSymbols; t++)
            {
                if (std::fmod(inputParamsVec[t].GetFftSize()*resamplingRatio, 1.0) > std::numeric_limits<double>::epsilon())
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Nr5gExec::UpdateCaptureParams()-> ERROR-> Cannot resample reference time domain! Please check the digitizer sample rate.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
                    delete inputFrameConfig;
                    return;
                }else
                    newRef_sz += inputParamsVec[t].GetFftSize()*resamplingRatio*2;
                    
                if (std::fmod(inputParamsVec[t].GetCpSize()*resamplingRatio, 1.0) > std::numeric_limits<double>::epsilon())
                {
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Nr5gExec::UpdateCaptureParams()-> ERROR-> Cannot resample reference time domain! Please check the digitizer sample rate.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
                    delete inputFrameConfig;
                    return;
                 }else
                    newRef_sz += inputParamsVec[t].GetCpSize()*resamplingRatio*2;
            }
            
            
            // creating the output frameconfig with the new params
            double period = ref_sz / GetOriginalRefSampleRate();
            newRef_sz = period * SampleRate();
            NrConfiguration *outputFrameConfig = new NrConfiguration(
                                                (double)SampleRate(),
                                                newRef_sz/2,
                                                numerologyDsp,
                                                channelBandwidthDsp,
                                                frequencyRangeDsp);
            if(outputFrameConfig == NULL)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Nr5gExec::UpdateCaptureParams() -> Unable to resample reference time domain data! Missing Nr5G frame information for resampling.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
            }
                   
            std::vector< NrSymbolParam > outputParamsVec;
            outputFrameConfig->GetSymbolParams(outputParamsVec);  //retrieve all symbol params            
            
            double inputSampleRate  = GetOriginalRefSampleRate();
            double outputSampleRate = SampleRate();
            
            int resampledRefTimeDomainSize = ceil(ref_sz*resamplingRatio);
            
            std::vector<NrSymbolParam> minFftParamsVec;
            if(inputSampleRate > outputSampleRate)
            {
                minFftParamsVec = outputParamsVec; //down
            }
            else
            {
                minFftParamsVec = inputParamsVec; //up
            }

            int minFftSize  = 0;
            int outputFftSize;
            int inputFftSize;
            int inputFftSizeTimes2;
            int outputFftSizeTimes2;
            int newStartIndexPrecompute     = 0;
            int startIndex                  = 0;
            int startDataIndex              = 0;
            int stopIndex                   = 0;
            int startIndexOut               = 0;
            int startDataIndexOut           = 0;
            int stopIndexOut                = 0;
            int in1, in2, in3, in4, in5, in6;
            int sizeFftArr2 = 0;
            
            FloatM1D tempFftOutputArray;
            FloatM1D fft, iFft;
            FloatM1D demodResampledRefTimeDomain(resampledRefTimeDomainSize, 0);

            FloatM1D demodPrecomputeData;
            if(GetEnablePrecompute())
            {
                demodPrecomputeData.Resize(numSymbols*outputParamsVec[0].GetFftSize()*2, 0);
            }

            int newPrecSize = 0;
            // do the resampling 
            for(size_t i = 0;i<numSymbols; ++i)
            {
                minFftSize      = 2*minFftParamsVec[i].GetFftSize();
                outputFftSize   = 2*outputParamsVec[i].GetFftSize();
                inputFftSize    = 2*inputParamsVec[i].GetFftSize();
                startDataIndex  = startIndex + inputParamsVec[i].GetCpSize()*2; 
                stopIndex       = startIndex + inputParamsVec[i].GetCpSize()*2+ inputFftSize-1;
                

                tempFftOutputArray.Resize(2, 0);
                tempFftOutputArray.Resize(outputFftSize, 0);
                fft = MATH.ComplexFFT(refArray.Slice(startDataIndex, stopIndex));
                VP.Pick(fft, 0, 1, tempFftOutputArray, 0, 1, minFftSize/2+2); //inputFftSize/2+2); //positive halfband
                in2 = (inputFftSize     - minFftSize/2 +2);
                in3 = (outputFftSize    - minFftSize/2+2);
                in4 = (minFftSize/2-2);
                VP.Pick(fft, in2,1, tempFftOutputArray, in3, 1, in4); //negative halfband
                
                iFft = MATH.InverseComplexFFT(tempFftOutputArray);
//                iFft = iFft / iFft.GetSize();
              
                startDataIndexOut   = startIndexOut + outputParamsVec[i].GetCpSize()*2;
                stopIndexOut        = startIndexOut + outputParamsVec[i].GetCpSize()*2 + outputFftSize-1;

                in5 = (outputFftSize-outputParamsVec[i].GetCpSize()*2);
                in6 = outputParamsVec[i].GetCpSize()*2;
                // copy the symbol data timedomain
                VP.Pick(iFft,0,1,  demodResampledRefTimeDomain, startDataIndexOut, 1,  outputFftSize);
                // copy the CP 
                VP.Pick(iFft, in5,1,  demodResampledRefTimeDomain, startIndexOut, 1,  in6);
                
                //Precomputed resampled data
                if(GetEnablePrecompute())
                {
                    VP.Pick(tempFftOutputArray, 0, 1, demodPrecomputeData, newStartIndexPrecompute, 1, outputFftSize);
                    newStartIndexPrecompute = newStartIndexPrecompute + outputFftSize;
                    newPrecSize += outputFftSize;
                }
                
                startIndex      = startIndex    + inputParamsVec[i].GetCpSize()*2   + inputFftSize;
                startIndexOut   = startIndexOut + outputParamsVec[i].GetCpSize()*2  + outputFftSize;
                
            } // for loop over numSymbols
            delete inputFrameConfig;
            delete outputFrameConfig;
            TimeStamper::Stamp(CalcName()+"_Resampler_End_writtingBuffers_Start_");

            //Ref time domain
            StringS refTimeDomainBuffer;
            refTimeDomainBuffer = StringS(GetReferenceBuffName().c_str());
            if(!DATABUFF.IsInContext(refTimeDomainBuffer))
            {
                DATABUFF.Create(refTimeDomainBuffer, DATABUFF_DOUBLE_DATA);
            } 
            else
            {
                DATABUFF.ReleaseStorage(refTimeDomainBuffer); //release
            }
            DATABUFF.Write(refTimeDomainBuffer, CapturePin(), demodResampledRefTimeDomain);//write again

            FloatM1D demosPrecomputeDataOriginal;
            //Precomputed Ref
            if(GetEnablePrecompute())
            {
                StringS preComputedRefBuffer;
                preComputedRefBuffer = StringS(GetRefPrecomputeBuffName().c_str());
                if(!DATABUFF.IsInContext(preComputedRefBuffer))
                {
                    DATABUFF.Create(preComputedRefBuffer, DATABUFF_DOUBLE_DATA);
                }else
                {
                    DATABUFF.ReleaseStorage(preComputedRefBuffer); //release
                }
                DATABUFF.Write(preComputedRefBuffer, CapturePin(), demodPrecomputeData);//write again         
            }
            SetRefSampleRate( SampleRate() );  
            TimeStamper::Stamp(CalcName()+"_Resampler_writtingBuffers_end_");  
                    
        }// resampler
    }// different sample rates
    else
    {
        m_refBufferName = m_originalRefBufferName;
        m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName;
    }
         
    // ==================================================================================================
    //              END : resample reference data
    // ==================================================================================================
    
    
} //UpdateCaptureParams()

void Nr5gExec::userCode(LTXC::DataBuffer::BufferHandle &buff) 
{
    // setting the DEMOD STATUS buffer ! 
    LTXC::DataBuffer::BufferHandle demodStatusBuffer( LTXC::DataBuffer::get().getDataBuffer(GetDemodStatusBuffName().c_str()  , buff.getPinId(), true, LTXC::DataBuffer::I32Data));
    demodStatusBuffer.setArraySize(2,1);
    int *demodStatus(demodStatusBuffer.getI32Array() );   //getI32Array());
    demodStatus[0] = DEMOD_GENERIC_PROBLEM; // Presume the demod failed ! 
    demodStatus[1] = 2;
    
    // if EVM demodulation has not been enabled. Do not run the demodulator. 
    if (!IsCalcEnabled()) {
        demodStatus[0] = DEMOD_NOT_ENABLED; // Demod was not enabled ! 
        demodStatusBuffer.setDataComplete(true);

        // NOTE:  ReleaseGuard() must be the last call before return!
        ReleaseGuard(buff);
        return;
    }
    
    // if sample rate OR/AND reference sample rate are 0 or negative error out. 
    if ( (m_refSampleRate<=0) || (SampleRate()<=0) ) {
        demodStatus[0] = DEMOD_BAD_PARAMETER; // Bad input parameter with which the demodulator does not work ! 
        demodStatusBuffer.setDataComplete(true);

        // NOTE:  ReleaseGuard() must be the last call before return!
        ReleaseGuard(buff);
        return;
    }
    
    LTXC::Cosmos::CpuTickTime startTick;

//    int uId = buff.getPinId().getUniqueId();
    
    //       read the buffer for the measArray
    // ======================================================================================================
    //reading offset samples
    LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
    auto const *offsetArray = offsetBuff.getConstDblArray();
    auto offset = static_cast<unsigned>(offsetArray[0]) * 2; //x2 because sample is complex
    
    //   std::cout<<"About to wait for complete"<<std::endl;
    unsigned dataSize(buff.waitForCompletion(10));  //10 seconds timeout! // size of the array that was read from buffer
    if (dataSize < m_expectedNumComplexSamples*2 + offset) 
    {   //std::cout<< "Nr5gExec::userCode()->ERROR->Timeout while reading the digitizer timedomain. Attempt to read data before retrieving it from the digitizer!"<<std::endl;
        demodStatus[0] = DEMOD_TIMED_OUT; // Data did not finish ! 
        demodStatusBuffer.setDataComplete(true);

        // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"Nr5gExec::userCode()->ERROR->Timeout while reading the digitizer timedomain. Attempt to read data before retrieving it from the digitizer! \n","");
        return;
    }
    //Get the time domain data from the buffer
    const double *msr_ary(buff.getConstDblArray());
    msr_ary = msr_ary + offset;
    int     msr_sz = m_expectedNumComplexSamples*2;
    //            std::cout<<"userCode::Data Capture Size = "<<dataSize<<std::endl;
    //std::cout<<"Unique ID = "<<uId<<std::endl;
    
  
    //        assign the refArray
    // =============================================================
    LTXC::DataBuffer::BufferHandle refBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));         
    const double *ref_ary = refBuffer.getConstDblArray();
    unsigned ref_sz = refBuffer.getArraySize();  
//    std::cout<< "User Code: refBuffer name: " << m_refBufferName <<  std::endl;        

    NR_SYNCHRONIZATION synchronizationType = FREE_RUN_SYNC;
    if (m_demodSyncMode == NR5G_TRIGGERED)
        synchronizationType = TRIGGERED_SYNC;
    if (m_demodSyncMode == NR5G_TRIGGERED_BURST)
        synchronizationType = TRIGGERED_BURST_SYNC;

    NR_NUMEROLOGY       numerology          = ConvertNumerologyToDspVal(m_numerology);
    NR_CHANNEL_BW       channelBandwidth    = ConvertChannelBwToDspVal(m_channelBandwidth);
    NR_FREQUENCY_RANGE  frequencyRange      = ConvertFreqRangeToDspValue(m_frequencyRange);

    NR_DMRS_CONFIG_TYPE dmrsConfigType = DMRS_CONFIG_TYPE1;
    if (m_dmrsConfiguration == NR5G_DMRS_CONFIG_TYPE2)
        dmrsConfigType = DMRS_CONFIG_TYPE2;

    int dmrsAddPos   = m_dmrsAddPos;
    NR_PUSCH_MAPPING_TYPE puschMapping = PUSCH_MAPPING_TYPEA;
    if (m_puschMappingType == NR5G_PUSCH_TYPEB)
        puschMapping = PUSCH_MAPPTING_TYPEB;

    NR_DMRS_TYPEA_POS typeAPos = DMRS_TYPEA_POS2;
    if (m_dmrsPosition == NR5G_DMRS_POS3)
        typeAPos = DMRS_TYPEA_POS3;

    NR_DMRS_DURATION dmrsDuration = DMRS_SINGLE_SYMBOL;
    if (m_dmrsDuration == NR5G_DMRS_DUAL_SYMBOL)
        dmrsDuration = DMRS_DUAL_SYMBOL;
 
    bool enableTransformPrecoding   = m_transformPrecodingEnabled;
    bool enableDcOffsetCompensation = m_enableDcOffsetCorrection;
    
    wFft                nr5gFft;
    NR5GDemodulator     Demodulator(&nr5gFft);

    double   h;
    int      return_codez = 0;

    // for FFT precomputed 
    const std::complex<double> *ref_cache_ary = NULL;
    int     ref_cache_sz1    =  0 ;//refSymArray.size();

    bool debugit = true;
    
    // the buffer for the constellation and the corresponding pointers
    LTXC::DataBuffer::BufferHandle constBuffer( LTXC::DataBuffer::get().getDataBuffer(m_constellationResultBuffer.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
    double *const_ary = NULL; 
    unsigned const_sz = 0; 

    if (m_enableConstellation)
    {
        constBuffer.setArraySize(ref_sz,1);
        const_ary   = constBuffer.getDblArray(); 
        const_sz    = constBuffer.getArraySize();                
//                std::cout << "userCode :: const size= "<< ( constBuffer.getArraySize() ) << std::endl;
    }
    
    
    // ==================================================================================================
    //              BEGIN : resample data
    // ==================================================================================================
    // find the ratio of the resampling
    
    unsigned int    downsample =1;  
    double*         downsampledArray;
    int             msr_sz_new = -2;
  
    
    //Do the resampling there
//    if ( (std::abs(SampleRate() - m_refSampleRate) > std::numeric_limits<double>::epsilon() ) && ( ( GetResampleMode() == NR5G_DOWNSAMPLE_ONLY) ))  //Do the resampling there
    if ( GetResampleMode() == NR5G_DOWNSAMPLE_ONLY )   //Do the resampling there
    {
        //fprintf(stderr, "PUSCHDemodInternal->Sample rate does not match reference rate!\n");
        unsigned int us = 0;       
        ResamplingRatio(SampleRate(), m_refSampleRate, us, downsample);
        if(us>1)
        {   demodStatus[0] = DEMOD_UPSAMPLE_NOT_SUPPORTED; // Upsampled not available ! 
            demodStatusBuffer.setDataComplete(true);

            // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
            ReleaseGuard(buff);
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"Nr5gExec::userCode()->ERROR->Upsample not supported \n","");
            return;
        }
        double  newSize = (double)msr_sz/(double)downsample;
        double fr;
        int in;
        IntFrac(newSize, fr, in);
        if(fr>0)
        {   demodStatus[0] = DEMOD_UPSAMPLE_FRAC_ARY_SZ; // Upsampled not available ! 
            demodStatusBuffer.setDataComplete(true);
            
            // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
            ReleaseGuard(buff);
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"Nr5gExec::userCode()->ERROR: Decimation requires fractional array size\n","");
            return;
        } 
    
     
//    std::cout<< "userExec:downsample ratio of downsampling =  "<< downsample <<std::endl; 
      
    // ============= > resample the data : < ============================

    if(downsample>1)
    {
        msr_sz_new          = msr_sz / downsample;
        downsampledArray    = new double [msr_sz_new];
        unsigned index2 = 0;
        for (int i=0; i<msr_sz_new; i=i+2)
        {
            
            downsampledArray[i]      = msr_ary[index2];
            downsampledArray[i+1]    = msr_ary[index2+1];
            index2 = index2 + downsample*2;
        }
    }

    
    // ============ > extract the pointer to the resampled data and send it down to the demodulator < ===========
    if ( (dataSize) && (downsample>1) )  // if there is data read from the buffer and we had to downsample the data:
    {
            msr_ary = reinterpret_cast<const double*>(downsampledArray);
            msr_sz  = msr_sz_new;
    }
    }

    // ==================================================================================================
    //              END : resample data
    // ==================================================================================================
       
    // for FFT precompute : if enabled, read the fft of the ref, and cast it to const complex double
    if(m_enablePrecompute)
    {   
        LTXC::DataBuffer::BufferHandle precomputeBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refPrecomputeBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
//        std::cout<< "UserCode: Precompute: Buffer name: "<< m_refPrecomputeBufferName << std::endl;
//        std::cout<< "UserCode: Precompute: array size: "<< precomputeBuffer.getArraySize() << std::endl;
//        std::cout<< "UserCode: Precompute: ref_cache_sz1 "<< (precomputeBuffer.getArraySize())/2 << std::endl;
        ref_cache_sz1 = (precomputeBuffer.getArraySize())/2;
        if (ref_cache_sz1)
        {
            double *ref_aryDoubleConst = precomputeBuffer.getDblArray();
            ref_cache_ary = reinterpret_cast< std::complex<double> * > (ref_aryDoubleConst);
        }
    }
    
    
                       
    Demodulator.SetParams(msr_ary, msr_sz, ref_ary, ref_sz,
                          synchronizationType, // TRIGGERED_SYNC,
                                               // //FREE_RUN_SYNC
                          SampleRate()/downsample, numerology, channelBandwidth, frequencyRange, dmrsConfigType,
                          dmrsAddPos, puschMapping, typeAPos, dmrsDuration, enableTransformPrecoding,
                          0, debugit, enableDcOffsetCompensation, const_ary, const_sz);

    Demodulator.SetDebugLevel(m_debug);


    // if it exists, set the precomputed fft for the reference: 
//    std::cout<< "NR5gExec: userCode() Precompute size: "<< ref_cache_sz1  <<std::endl;
    Demodulator.SetRefSymbolData(ref_cache_ary, ref_cache_sz1);  


    Demodulator.RunCalc();
    
//    std::cout << "User Code: DemodStatus = "<< Demodulator.GetDemodStatus() << std::endl;
    demodStatus[0] = Demodulator.GetDemodStatus();
    if ( demodStatus[0] != DEMOD_OK )
    {   // Demodulator ERRORED out! Demodulator did not finish the calculations !  
//        std::cout << "User Code: DemodStatus = "<< Demodulator.GetDemodStatus() << std::endl;
        demodStatusBuffer.setDataComplete(true);
        if (downsample>1)
        {   // free the downsampled array, no longer needed beyond this point
            delete [] downsampledArray;
        }

        // NOTE:  ReleaseGuard() must be the last call before return!
        ReleaseGuard(buff);
        return;
    }
    
    // If the returned constellation from the demodulator is smaller than 
    // the current size of const_ary, we zero out the remaining elements. 
    if (m_enableConstellation)
    {   
//                std::cout<< "userCode::true const size:"<< Demodulator.GetConstellationSize() <<std::endl;
        int newConstSize = Demodulator.GetConstellationSize();
        if ( newConstSize < constBuffer.getArraySize() )
        {  for (int i=newConstSize ; i<const_sz ; i++)
           {    const_ary[i] = 0;
           } 
        }
        constBuffer.setDataComplete(true); 
    }

    
//            std::cout << "Results in userCode ============= : " << std::endl;
//            std::cout << "Demodulator.GetEvmResult()= "     << Demodulator.GetEvmResult() <<std::endl; 
//            std::cout << "Demodulator.GetDataEvmResult()= " << Demodulator.GetDataEvmResult() <<std::endl; 
//            std::cout << "Demodulator.GetDmrsEvmResult()= " << Demodulator.GetDmrsEvmResult() <<std::endl; 
//            std::cout << "Demodulator.GetIQOffsetResult()= "<< Demodulator.GetIQOffsetResult() <<std::endl; 


    //  ================= save the results  =============================
    // // create the buffer for results
    if (m_enableEvmResults)
    {
        LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmResultBufferName.c_str()  , buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        
        rsltBuffer.setArraySize(NR5G_RESULT_MAX+1,1);
        double *rsltDat(rsltBuffer.getDblArray());
       
        rsltDat[NR5G_RMS_EVM_PCT]   = Demodulator.GetEvmResult();
        double tempVar = Demodulator.GetEvmResult(); 
        if (tempVar>0)
        {   rsltDat[NR5G_RMS_EVM_DB]    = 20.0*log10(tempVar/100.0); }
        else
        {   rsltDat[NR5G_RMS_EVM_DB]    = -9999.99;
        }
        rsltDat[NR5G_DATA_EVM]      = Demodulator.GetDataEvmResult();
        rsltDat[NR5G_DMRS_EVM]      = Demodulator.GetDmrsEvmResult();
        rsltDat[NR5G_IQ_OFFSET_DB]  = Demodulator.GetIQOffsetResult();
        
        LTXC::Cosmos::CpuTickTime stopTick;
        rsltDat[NR5G_EXEC_TIME]     = LTXC::Cosmos::SecondsValue(stopTick.time(startTick))*1000; 
        // send signal that the results are done!
        rsltBuffer.setDataComplete(true); 
    }   
    
    // ---------------> EVM vs Symbol/Slot <-----------------------------------------------------------------

    if ( Demodulator.GetNumberOfDataSymbolsAnalyzed() > 0)   
    {
        // the buffer for the Data Evm VS Symbol and the corresponding pointers
        LTXC::DataBuffer::BufferHandle dataEvmVsSymbBuffer( LTXC::DataBuffer::get().getDataBuffer(GetDataEvmVsSymbolBuffName().c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        double *dataEvmVsSymb_ary = NULL; 
        dataEvmVsSymbBuffer.setArraySize(Demodulator.GetNumberOfDataSymbolsAnalyzed());
        dataEvmVsSymb_ary   = dataEvmVsSymbBuffer.getDblArray(); 
        CopyStdVector(dataEvmVsSymb_ary, dataEvmVsSymbBuffer.getArraySize(), Demodulator.GetDataEvmVsSymbol());
        dataEvmVsSymbBuffer.setDataComplete(true);
     }
     
    if (Demodulator.GetNumberOfDataSlotsAnalyzed() > 0)   
    {
        // the buffer for the Data Evm VS Slot and the corresponding pointers
        LTXC::DataBuffer::BufferHandle dataEvmVsSlotBuffer( LTXC::DataBuffer::get().getDataBuffer(GetDataEvmVsSlotBuffName().c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        double *dataEvmVsSlot_ary = NULL; 
        dataEvmVsSlotBuffer.setArraySize( Demodulator.GetNumberOfDataSlotsAnalyzed() );
        dataEvmVsSlot_ary   = dataEvmVsSlotBuffer.getDblArray(); 
        CopyStdVector(dataEvmVsSlot_ary, dataEvmVsSlotBuffer.getArraySize(), Demodulator.GetDataEvmVsSlot());
        dataEvmVsSlotBuffer.setDataComplete(true);
     }
     
     if ( Demodulator.GetNumberOfDmrsSymbolsAnalyzed() > 0)   
    {
        // the buffer for the Dmrs Evm VS Symbol and the corresponding pointers
        LTXC::DataBuffer::BufferHandle dmrsEvmVsSymbBuffer( LTXC::DataBuffer::get().getDataBuffer(GetDmrsEvmVsSymbolBuffName().c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        double *dmrsEvmVsSymb_ary = NULL; 
        dmrsEvmVsSymbBuffer.setArraySize(Demodulator.GetNumberOfDmrsSymbolsAnalyzed());
        dmrsEvmVsSymb_ary   = dmrsEvmVsSymbBuffer.getDblArray();     
        CopyStdVector(dmrsEvmVsSymb_ary, dmrsEvmVsSymbBuffer.getArraySize(), Demodulator.GetDmrsEvmVsSymbol());
        dmrsEvmVsSymbBuffer.setDataComplete(true);
     }
     
    if (Demodulator.GetNumberOfDmrsSlotsAnalyzed() > 0)   
    {
        // the buffer for the Data Evm VS Slot and the corresponding pointers
        LTXC::DataBuffer::BufferHandle dmrsEvmVsSlotBuffer( LTXC::DataBuffer::get().getDataBuffer(GetDmrsEvmVsSlotBuffName().c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        double *dmrsEvmVsSlot_ary = NULL; 
        dmrsEvmVsSlotBuffer.setArraySize( Demodulator.GetNumberOfDmrsSlotsAnalyzed() );
        dmrsEvmVsSlot_ary   = dmrsEvmVsSlotBuffer.getDblArray(); 
        CopyStdVector(dmrsEvmVsSlot_ary, dmrsEvmVsSlotBuffer.getArraySize(), Demodulator.GetDmrsEvmVsSlot());
        dmrsEvmVsSlotBuffer.setDataComplete(true);
     }
        
    if (downsample>1)
    {   // free the downsampled array, no longer needed beyond this point
        delete [] downsampledArray;
    }
    
    demodStatusBuffer.setDataComplete(true);

    // NOTE:  ReleaseGuard() must be the last call before return!
    ReleaseGuard(buff);      
}; // end for userCode       


void Nr5gExec::CopyStdVector(double *copyIntoArray, const int &arraySize, const std::vector<double>& copyFromVector)
{
    int copySize = copyFromVector.size();
//    int copySize = arraySizeCopyFrom;
    
    if(copySize>arraySize)
    {
        fprintf(stderr, "Nr5gDemodulator::CopyStdVector->the array to copy into has size too small. Will only copy a subset of the data\n");
        copySize= arraySize;
    }
    
    if(copyIntoArray && copyFromVector.size()>0)
    {
        for(int i =0; i<copySize; i++)
            copyIntoArray[i] = copyFromVector[i];

    } else
        fprintf(stderr, "Nr5gDemodulator::CopyStdVector->copyIntoArray array is NULL?\n");
}


        
}// APPS
}// UTL
