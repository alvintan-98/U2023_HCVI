#include <limits>
#include <cmath>
#include <iostream>
#include <fstream>
#include "LteExec.h"
#include "UTL_ModDemodMath.h"

void writeToFile(std::string fileName, const double *arr_ptr, size_t arr_size)
{
  std::ofstream myfile (fileName);
  if (myfile.is_open())
  {
    for(size_t i = 0; i < arr_size; i ++){
        myfile << *(arr_ptr + i) << std::endl ;
    }
    myfile.close();
  }
}

void writeToFile(std::string fileName, double *arr_ptr, size_t arr_size)
{
  std::ofstream myfile (fileName);
  if (myfile.is_open())
  {
    for(size_t i = 0; i < arr_size; i ++){
        myfile << *(arr_ptr + i) << std::endl ;
    }
    myfile.close();
  }
}

namespace UTL { 
    namespace APPS {

LteExec::LteExec(std::string calcIdString, const PinM &MeasurePin) : GenericCalcBuffered(calcIdString, MeasurePin)
        , m_execName(calcIdString)
        , m_refBufferName(calcIdString+"_REFARRAY")
        , m_evmResultBufferName(calcIdString+"_RESULTEVM")
        , m_constellationResultBuffer (calcIdString+"_RESULTCONSTEL")
        , m_analyzedTimedomainDataBuffer (calcIdString+"_ANALYZEDTIMED") 
        , m_demodStatus (calcIdString+"_DEMODSTATUS")
        
        , m_channelBandwidth (LTE_BW_20MHZ)
        , m_cyclicPrefixType (LTE_NCP)
        , m_linkDirection (LTE_UPLINK)
        , m_udConfig (LTE_TDD_UD_CONFIG_1)
        , m_frameStructure (LTE_FRAME_TDD)
        
        , m_demodTrigger (LTE_FREE_RUN)
        , m_resampleMode (LTE_RESAMPLE_NONE)
        
        , m_fif (0.0)
        
        , m_enableDcOffsetCorrection(false)
        , m_enableDataEqualizer(true)
        , m_enableIqImbalanceCalc(false)
        , m_enableCfoCorrection(false)
        , m_enableEvmWindow(false)
        , m_debug(false)
        
        , m_enableConstellation (false)
        , m_enableEvmResults (true)
        , m_saveAnalyzedTimeDomain (false)
        
        , m_expectedNumComplexSamples (0)
        , m_enableDemodResampler (false)
        
        , m_enableEutra(false)
        , m_enableUtra1(false)
        , m_enableUtra2(false)
        , m_aclrCenterFreq (0.0)
        , m_aclrNumberOfSamples (0)
        , m_aclrOffsetSamples (0)
        , m_aclrOverlap (0.5)
        , m_aclrRBW (100e3)
        , m_aclrUsedRBW (0)
        , m_aclrSampleRate (0)
        
        , m_refSampleRate (0)
        , m_refLength (0)
        , m_refArrayHash (UnsignedM(0))   
        , m_subcarrierSpacing(LTE_SUBCARRIER_SPACING_15kHz)
        , m_subcarrierSpacingValue(15e3)
        , m_slotTimeDuration(0.5e-3)
        , m_Nfft20M(2048)
        , m_cpSizeFirst(160)
        , m_cpSizeElse(144)
        {
            /*
            // buffer related variables: 
            
            // from the constructor of LteDemodConfiguration: 
            m_channelBandwidth  = LTE_BW_20MHZ;
            m_cyclicPrefixType  = LTE_NCP;
            m_linkDirection     = LTE_UPLINK;
            m_udConfig          = LTE_TDD_UD_CONFIG_1;
            m_frameStructure    = LTE_FRAME_TDD;
            m_fif               = 0.0;
            
            // Demodulator and Results Options    ----> some from the constructor of LteDemodOptions()
            m_enableConstellation       = false;
            m_enableDcOffsetCorrection  = false;
            m_enableEvmResults          = true;
            m_demodTrigger              = LTE_FREE_RUN;
            m_debug                     = 0;
            m_saveAnalyzedTimeDomain    = false;
            m_expectedNumComplexSamples = 0;
            
            // ACLR related settings
            m_enableAclr                = false;
            m_aclrCenterFreq            = 0.0;      //<Specifies the center frequency of the RfPowerSpectrum. Default is 0Hz.
            m_aclrNumberOfSamples       = 0;
            //m_aclrOffsetSamples         = 0;
            m_aclrOverlap               = 0.5;      //<Specifies the overlap of the RfPowerSpectrum calculation. Default is 0.5. 
            m_aclrRBW                   = 100kHz;   //<Specifies the desired RBW of the RfPowerSpectrum. Default is 100KHz
            m_aclrUsedRBW               = 0;        // the actual used RBW for the ACLR calculations. 
            m_aclrSampleRate            = 0;
            
            m_refSampleRate             = 0;
            */
            
            m_originalRefBufferName = m_refBufferName;
        };
        
void LteExec::SetChannelBandwidth    (const LtemBandwidth  value)   {CalcGuard(); m_channelBandwidth = value;};
void LteExec::SetDebug               (const int value)               {CalcGuard(); m_debug = value;};
void LteExec::SetDemodSyncMode       (const LtemTrigger value)    {CalcGuard(); m_demodTrigger = value;};
void LteExec::SetCyclicPrefixType    (const LtemCpType value)    {CalcGuard(); m_cyclicPrefixType = value;};
void LteExec::SetLinkDirection       (const LtemLinkDirection value)  {CalcGuard(); m_linkDirection = value;};            
void LteExec::SetUdConfiguration     (const LtemUdConfig value) {CalcGuard(); m_udConfig = value;};
void LteExec::SetFrameStructure      (const LtemFrameStructure value) {CalcGuard(); m_frameStructure = value;};
void LteExec::SetCaptureCarrierFrequency (const double value)        {CalcGuard(); m_fif = value;};
void LteExec::SetEnableConstellation (const bool value)              {CalcGuard(); m_enableConstellation = value;};
void LteExec::SetEnableDcOffsetCorrection(const bool value)          {CalcGuard(); m_enableDcOffsetCorrection = value;};
void LteExec::SetEnableDataEqualizer (const bool value)               {CalcGuard(); m_enableDataEqualizer = value;};
void LteExec::SetEnableIqImbalanceCalc(const bool value)               {CalcGuard(); m_enableIqImbalanceCalc = value;};
void LteExec::SetEnableCfoCorrection (const bool value)               {CalcGuard(); m_enableCfoCorrection = value;};
void LteExec::SetEnableEvmWindow     (const bool value)               {CalcGuard(); m_enableEvmWindow = value;};
void LteExec::SetDebug               (const bool value)               {CalcGuard(); m_debug = value;};
void LteExec::SetRefSampleRate       (const double value)            {CalcGuard(); m_refSampleRate = value;};
void LteExec::SetRefLength           (const int refLength)           {CalcGuard(); m_refLength = refLength;};
void LteExec::SetRefArrayHash        (const UnsignedM value)         {CalcGuard(); m_refArrayHash = value;};
void LteExec::SetSubcarrierSpacing   (const LteSubcarrierSpacing value)    {CalcGuard(); m_subcarrierSpacing = value;};

void LteExec::SetResampleMode        (const LTE_RESAMPLE_MODE value){CalcGuard(); m_resampleMode = value;};

void LteExec::SetSaveAnalyzedTimeDomain(const bool value)            {CalcGuard(); m_saveAnalyzedTimeDomain = value;};
void LteExec::SetEnableEvmResults    (const bool value)              {m_enableEvmResults = value;};
void LteExec::DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples)    
    {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_expectedNumComplexSamples = expectedNumComplexSamples;}
void LteExec::SetEnableDemodResampler(const bool enable)                                        
    {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodResampler = enable;};
// ACLR settings: 
void LteExec::SetEnableAclrEutra           (bool enable)                   {m_enableEutra = enable; }
void LteExec::SetEnableAclrUtra1           (bool enable)                   {m_enableUtra1 = enable; }
void LteExec::SetEnableAclrUtra2           (bool enable)                   {m_enableUtra2 = enable; }
void LteExec::SetAclrSampleRate       (const double value)            {CalcGuard(); m_aclrSampleRate = value;};
void LteExec::SetAclrNumberOfSamples  (const int value)               {CalcGuard(); m_aclrNumberOfSamples = value;};
void LteExec::SetAclrCenterFreq       (const double value)            {CalcGuard(); m_aclrCenterFreq = value;};
void LteExec::SetAclrOverlap          (const double value)            {CalcGuard(); m_aclrOverlap = value;}; 
void LteExec::SetAclrRBW              (const double value)            {CalcGuard(); m_aclrRBW = value;};   
//void LteExec::SetAclrOffsetSamples    (const int    value)            {CalcGuard(); m_aclrOffsetSamples = value;};
void LteExec::SetAclrUsedRBW          (const double value)            {CalcGuard(); m_aclrUsedRBW = value;}; 

// Gets for the LteExec variables
LtemBandwidth      LteExec::GetChannelBandwidth() const         {return(m_channelBandwidth);};
int                LteExec::GetDebugFlag() const                {return m_debug;};
LtemTrigger        LteExec::GetDemodSyncMode() const            {return m_demodTrigger;};
LtemCpType         LteExec::GetCyclicPrefixType() const        {return m_cyclicPrefixType;};
LtemLinkDirection  LteExec::GetLinkDirection() const           {return m_linkDirection;};
LtemUdConfig       LteExec::GetUdConfiguration() const         {return m_udConfig;};
LtemFrameStructure LteExec::GetFrameStructure() const          {return m_frameStructure;};
double              LteExec::GetCaptureCarrierFrequency() const  {return m_fif;};
bool                LteExec::GetEnableConstellation() const      {return m_enableConstellation;};        
bool                LteExec::GetEnableDcOffsetCorrection() const {return m_enableDcOffsetCorrection;};
bool                LteExec::GetEnableDataEqualizer() const {return m_enableDataEqualizer;};
bool                LteExec::GetEnableIqImbalanceCalc() const {return m_enableIqImbalanceCalc;};
bool                LteExec::GetEnableCfoCorrection() const {return m_enableCfoCorrection;};
bool                LteExec::GetEnableEvmWindow() const {return m_enableEvmWindow;};
bool                LteExec::GetDebug() const {return m_debug;};
bool                LteExec::GetEnableEvmResults() const         {return m_enableEvmResults;};
double              LteExec::GetRefSampleRate() const            {return m_refSampleRate;};
UnsignedM           LteExec::GetRefArrayHash() const          {return m_refArrayHash;};
int                 LteExec::GetRefLength() const {return(m_refLength);};
LTE_RESAMPLE_MODE   LteExec::GetResampleMode() const             {return m_resampleMode; };
bool                LteExec::GetEnableDemodResampler() const     {return m_enableDemodResampler;};

bool                LteExec::GetSaveAnalyzedTimeDomain() const   {return m_saveAnalyzedTimeDomain;};
LteSubcarrierSpacing LteExec::GetSubcarrierSpacing() const   {return m_subcarrierSpacing;};

// GETS related to the buffer name
std::string         LteExec::GetDemodStatusBuffName() const      {return(m_demodStatus);};
std::string         LteExec::GetEvmResultsBuffName() const       {return(m_evmResultBufferName);};
std::string         LteExec::GetExecName() const                 {return(m_execName);};
std::string         LteExec::GetReferenceBuffName() const        {return(m_refBufferName);};
std::string         LteExec::GetConstellationResultBuffName() const {return(m_constellationResultBuffer);};
std::string         LteExec::GetAnalyzedTimedomainDataBuffName() const {return(m_analyzedTimedomainDataBuffer);};
std::string         LteExec::GetOriginalReferenceBuffName() const {return(m_originalRefBufferName);};


unsigned            LteExec::DemodGetExpectedNumComplexSamples() const {return(m_expectedNumComplexSamples);}

// GETS related to the ACRL calculations
bool                LteExec::GetEnableAnyAclr() const               {return m_enableEutra||m_enableUtra1||m_enableUtra2; } ;
bool                LteExec::GetEnableAclrEutra() const               {return m_enableEutra; } ;
bool                LteExec::GetEnableAclrUtra1() const               {return m_enableUtra1; } ;
bool                LteExec::GetEnableAclrUtra2() const               {return m_enableUtra2; } ;
// GETS for the ACLR measurements
double              LteExec::GetAclrSampleRate() const           {return(m_aclrSampleRate); };
int                 LteExec::GetAclrNumberOfSamples() const      {return(m_aclrNumberOfSamples); };
double              LteExec::GetAclrCenterFreq() const           {return(m_aclrCenterFreq); };
double              LteExec::GetAclrOverlap() const              {return(m_aclrOverlap); }; 
double              LteExec::GetAclrRBW() const                  {return(m_aclrRBW); };   
//int                 LteExec::GetAclrOffsetSamples() const        {return(m_aclrOffsetSamples); };
double              LteExec::GetAclrUsedRBW() const              {return(m_aclrUsedRBW); };

// GETS for the specific DSP values needed for the demodulator 
LTE_BANDWIDTH LteExec::ConvertChannelBwToDspVal(LTE_BANDWIDTH  value)
{
   LTE_BANDWIDTH channelBandwidth = LTE_BW_20MHZ; //default value
    switch (value) // TODO: Check in enum list and assign instead of switch case
    {
    case (LTE_BW_1p4MHZ):
    case (LTE_BW_1p6MHZ):
    case (LTE_BW_3MHZ):
    case (LTE_BW_3p2MHZ):
    case (LTE_BW_5MHZ):
    case (LTE_BW_10MHZ):
    case (LTE_BW_15MHZ):
    case (LTE_BW_20MHZ):
    case (LTE_BW_200KHZ):
        channelBandwidth = value;
        break;
    default:
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "LteExec::userCode()->ERROR->Invalid channel bandwidth!", "");
        break;
    };
    return channelBandwidth;
}

void LteExec::ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate,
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

void LteExec::IntFrac(const double &value, double &frac_val, int &int_val)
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

std::vector<double>  LteExec::GetSampleRateSuggestions(const double minBandwidthRequired)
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
    
        const std::vector<double> baseRates = {1.92e6, 3.84e6, 5.76e6, 7.68e6, 9.6e6, 11.52e6, 13.44e6, 15.36e6, 17.28e6, 19.2e6};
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


bool LteExec::GetDemodStatus() const
{
    if (!GetEnableEvmResults())
    {
      return(false);
    }
    
    std::string dStatusBuff = this->GetDemodStatusBuffName();
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(dStatusBuff.c_str()), this->CapturePin(), this->DataTimeout()));
    if(resultSize.AnyEqual(0)) //if (DATABUFF.IsDataComplete(dStatusBuff.c_str(), this->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Timeout while reading demod status. Attempt to read results before calculation has finished!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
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
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->LTE Demodulator not enabled!", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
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
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Analyzed time domain did not finish writing to the buffer! \n Increase time out by using SetDataTimeout!", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        }
    }
    if ( demodStatusBoolM.AnyEqual(false) )
    {   return (false);
    }
    
    // UPSAMPLE not supported 
    if (demodStatus[0].AnyEqual(DEMOD_UPSAMPLE_NOT_SUPPORTED))
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Upsample is not supported!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
    
    // UPSAMPLE - fraction array size. 
    if (demodStatus[0].AnyEqual(DEMOD_UPSAMPLE_FRAC_ARY_SZ))
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR-> Decimation requires fractional array size\n!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
    
    // errors from the demodulator
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        switch (demodStatus[*siterator][0])
        {
            case (DEMOD_ERROR_BAD_ALLOC):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Bad alloc in the demodulator!\n  >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_BAD_PARAMETER):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Bad parameter in the demodulator! \n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_BAD_ARRAY_SIZE):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Bad array size in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_INSUFFICIENT_SAMPLES):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Insufficient samples in buffer. Check number of samples in measure setup!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }                 
            case (DEMOD_GENERIC_PROBLEM):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Generic problem in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_EMPTY_MSR_ARY):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Empty measure array in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_EMPTY_REF_ARY):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Empty reference array in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
                    break;
                }
            case (DEMOD_EMPTY_CONSTL_ARY):
                {   demodStatusBoolM[*siterator] = false;
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Empty constellation array in the demodulator!\n >>Please see Dataviewer for details<<", this->CapturePin(), *siterator, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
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
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::GetDemodStatus()->ERROR->Demodulator exited in error, did not finish the calculation!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        return (false);
    }
       
    return (false);
}


void LteExec::Prepare()
{
//    std::cout<< "LteExec::Prepare :: We are in prepare ! " << std::endl;
    CalcGuard(); 
//    std::cout<< "LteExec::Prepare :: after Calc Guard ! " << std::endl;
    StringS resName         = StringS (GetEvmResultsBuffName().c_str());
    StringS constName       = StringS (GetConstellationResultBuffName().c_str());
    StringS analyzedTimedomainName   = StringS (GetAnalyzedTimedomainDataBuffName().c_str());
    StringS demodStatusName = StringS (GetDemodStatusBuffName().c_str());
    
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
    {   UTL_ReportError( UTL_ERR_INVALID_SETUP, "LteExec::Prepare()->ERROR->Invalid signal sample rate. Signal sample rate should be greater than 0!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
    }
    
    if ((! (this->GetRefSampleRate()>0)) && IsCalcEnabled())
    {   UTL_ReportError( UTL_ERR_INVALID_SETUP, "LteExec::Prepare()->ERROR->Invalid reference sample rate. Reference sample rate should be greater than 0!", this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
    }
    
//    std::cout<< "LteExec::Prepare :: end of prepare ! " << std::endl;
    
}  

void LteExec::ClearCalcBuffers()
{
    CalcGuard();
    RemoveResultsDataBuffers();
    
    ClearCalcReferenceBuffers();
}

void LteExec::ClearCalcReferenceBuffers()
{
    StringS refBuffer = StringS(GetReferenceBuffName().c_str()); // Clears buffers created in LteCalc::LoadDemodReferenceData in ModDemodLteCalc.cpp
    DATABUFF.ReleaseStorage(refBuffer);
    if (DATABUFF.GetDataSize(refBuffer) != 0)
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In LteExec::ClearCalcBuffers() refBuffer " + std::string(refBuffer) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(refBuffer))).c_str());

    // clearing resampled buffers, if any at any time a reference waveform is 'force' loaded 
    StringS resampledRefBufferName;
    if(m_refWaveBuffersAvailable.size()>0)
    {
        for(int i=0; i<m_refWaveBuffersAvailable.size(); i++)
        {
            resampledRefBufferName = StringS((m_originalRefBufferName+"_"+(std::to_string(i)).c_str()).c_str() );
            DATABUFF.ReleaseStorage(resampledRefBufferName);
            if (DATABUFF.GetDataSize(resampledRefBufferName) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In LteExec::ClearCalcBuffers(), resampledRefBufferName " + std::string(resampledRefBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(resampledRefBufferName))).c_str());
            
        }
    }
}

void LteExec::RemoveResultsDataBuffers()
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

    resName = StringS (GetAnalyzedTimedomainDataBuffName().c_str());
    DATABUFF.ReleaseStorage(resName);
    buffNames.insert(resName);
    
    for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
    {
        if (DATABUFF.GetDataSize(*it) != 0){
            std::string msg = "In LteExec::RemoveResultsDataBuffers(), results buffer " + std::string(*it) + " not cleared properly, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
//            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str()); //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__, __LINE__);
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), this->CapturePin(), NO_SITES, StringS( (this->CalcName()).c_str()),  __FILE__, __LINE__);
        }
    }
}


void LteExec::UpdateCaptureParams() 
{
    if(CalcSamples() > 0)
    {
        DemodSetExpectedNumComplexSamples(CalcSamples());
        //SetAclrNumberOfSamples(CalcSamples());
    }
    else
    {
        DemodSetExpectedNumComplexSamples(CaptureSamples());
        //SetAclrNumberOfSamples(CaptureSamples());
    }
        
    DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(), DATABUFF_PER_PIN);
    
    // Perform resampling
    if(!IsCalcEnabled()) {
        return;
     }
     
    switch(m_subcarrierSpacing){
        case LTE_SUBCARRIER_SPACING_3p75kHz:
            m_subcarrierSpacingValue = 3.75e3;
            m_slotTimeDuration = 2e-3;
            m_Nfft20M = 8192;
            m_cpSizeFirst = 256;
            m_cpSizeElse = 256;
            break;
        default:
            m_subcarrierSpacingValue = 15e3;
            m_slotTimeDuration = 0.5e-3;
            m_Nfft20M = 2048;
            m_cpSizeFirst = 160;
            m_cpSizeElse = 144;
    }
     
    if(!(DemodGetExpectedNumComplexSamples() > 0))
    {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "LteExec::UpdateCaptureParams()->ERROR->Invalid expected number of samples to be captured! Please check the digitizer settings.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
    }
    
    if ( std::abs(SampleRate() - m_refSampleRate) > std::numeric_limits<double>::epsilon() && (GetResampleMode()== LTE_RESAMPLE_REF))  
    {
        this->SetEnableDemodResampler(true);
        
        double inputSampleRate  = m_refSampleRate;
        double outputSampleRate = SampleRate();
        
        //unsigned int usr(0), dsr(0);       
        //ResamplingRatio(SampleRate(), m_refSampleRate, usr, dsr);
        
        //std::cout << "$DEBUG; " << "refWaveBuffersAvailable array size : " << m_refWaveBuffersAvailable.size() << std::endl;
        for(auto it = m_refWaveBuffersAvailable.cbegin(); it!=m_refWaveBuffersAvailable.cend(); /**/)
        {
            //std::cout<<"    m_refWaveBuffersAvailable (first, second) = ("<<it->first << ", " << it->second << ")" <<std::endl;
            if(std::abs(it->second - SampleRate()) <= std::numeric_limits<double>::epsilon() && DATABUFF.IsInContext( StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() ) ))
            {
                this->SetEnableDemodResampler(false);
                m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str();

                //std::cout <<"   REF BUFFER LOOP, found same sample rate " << "    is RefBufferName inContext?? "<<DATABUFF.IsInContext(  StringS((m_originalRefBufferName+"_"+(std::to_string((int)it->first)).c_str()).c_str())  ) <<std::endl;
                
                break;
            }
            else if (!m_refWaveBuffersAvailable.empty() && !DATABUFF.IsInContext( StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() ) ))
            {
                m_refWaveBuffersAvailable.erase(it++);
            }
            else
            {
                ++it;
            }
            
        }
        
        //Resample Reference waveform
        if(GetEnableDemodResampler())
        {
            TimeStamper::Stamp(CalcName()+"_Resampler_Begin_");
            //m_refWaveBuffersAvailable.emplace_back(SampleRate());

            int mapKey = 0;
            if (!m_refWaveBuffersAvailable.empty())
            {
                // TODO(lzakrajs) I changed this line to avoid potential crash, someone should check that this behavior is intended
                mapKey = (m_refWaveBuffersAvailable.begin())->first;
                m_refWaveBuffersAvailable[mapKey] = SampleRate();
            }
            else
            {
                m_refWaveBuffersAvailable.insert({0,SampleRate()});
                mapKey = 0;
            }
            
            
            //m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(m_refWaveBuffersAvailable.size()-1)).c_str();
            m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(mapKey)).c_str();
        
            double resamplingRatio = SampleRate()/m_refSampleRate;
            //unsigned int usr(0), dsr(0); //TODO: Comment out after analysis/debug    
            //ResamplingRatio(SampleRate(), m_refSampleRate, usr, dsr); //TODO: Comment out after analysis/debug          
            
            UnsignedS resampledRefTimeDomainSize = (unsigned)MATH.Round(m_refLength*resamplingRatio);
            FloatM1D demodResampledRefTimeDomain;
            demodResampledRefTimeDomain.Resize(resampledRefTimeDomainSize, 0);
            
            // Read reference Array from reference buffer for resampling
            FloatM1D refArray;
            const StringS refBufferName = StringS((GetOriginalReferenceBuffName()).c_str());
            SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there.
            DATABUFF.Read(refBufferName, CapturePin(), refArray);
            
            //std::cout << "$ LteExec::UpdateCaptureParams, inputSampleRate = " << (inputSampleRate/1e6) << "MHz, outputSampleRate = " << (outputSampleRate/1e6) << "MHz" << std::endl;
            //std::cout << "$ LteExec::UpdateCaptureParams, refArraySize = " << refArray.GetSize() << ", resampledRefTimeDomainSize = " << resampledRefTimeDomainSize << std::endl;
            //std::cout << "$ LteExec::UpdateCaptureParams, resamplingRatio = " << resamplingRatio << ", upsamplingRatio = " << usr << ", downsamplingRatio = " << dsr << std::endl;
            
            BoolS resampleStatus = ResampleReference(refArray, inputSampleRate, m_cyclicPrefixType, m_channelBandwidth, outputSampleRate, demodResampledRefTimeDomain);        
            
            if (!resampleStatus) // Check buffer handing if this case is reached
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::UpdateCaptureParams()->ERROR->Failure in reference resampling.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
                return;
            }
                
            
            TimeStamper::Stamp(CalcName()+"_Resampler_End_writtingBuffers_Start_");

            // Write resampled reference Array into reference buffer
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

            TimeStamper::Stamp(CalcName()+"_Resampler_writtingBuffers_end_");

        }// resampler
        
        
    }// different sample rates
    else
    {
        m_refBufferName = m_originalRefBufferName;
    }
    
    //std::cout << "$DEBUG; " << "REF BUFFER NAME : " << m_refBufferName << std::endl;        
    
}

BoolS LteExec::ResampleReference(FloatM1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LtemCpType &cpType,
                                     const LtemBandwidth &bandwidth, const FloatS &desiredFs, FloatM1D &complexRefOut)
{
    //std::cout << "$DEBUG; Entered" << __FUNCTION__ << std::endl;
    UnsignedS inSizeC = cplxReferenceIn.GetSize();
    if (inSizeC % 2)
    {
        fprintf(stderr, "LteExec::ResampleReference->Error: Input must be complex\n"); 
        //UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "LteExec::UpdateCaptureParams()->ERROR->Invalid expected number of samples to be captured! Please check the digitizer settings.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteExec::UpdateCaptureParams()->ERROR->Invalid reference array(odd size) for reference resampler. Reference data must be complex!", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__); //UTL_ERR_INVALID_PARAMETER
        
        return false;
    }
    UnsignedS inSize = inSizeC / 2;

    FloatS    baseSampleRate = GetBaseSampleRate(bandwidth);
    UnsignedS baseFftSize    = GetFFTSize(bandwidth);

    FloatS slotPeriod = m_slotTimeDuration;

    FloatS    inputOsr          = refSampleRateIn / baseSampleRate;
    FloatS    outputOsr         = desiredFs / baseSampleRate;
    FloatS    ioRatio           = inputOsr / outputOsr;
    UnsignedS outSizeC          = (unsigned)MATH.Round(inSizeC / ioRatio);
    FloatS    inSamplesPerSlot  = refSampleRateIn * slotPeriod;
    FloatS    outSamplesPerSlot = desiredFs * slotPeriod;

    // inSamplesPerSlot.Print();

    UnsignedS numSlot = (unsigned)MATH.Round((double)inSize / inSamplesPerSlot);

    //  printf("numSlot\n");
    //  inSize.Print();
    //  numSlot.Print();

    // printf("Output osr = ");outputOsr.Print();

    complexRefOut.Resize(outSizeC);

    // outSizeC.Print();
    //  ioRatio.Print();

    UnsignedS inputFftSize  = (unsigned)MATH.Round(baseFftSize * inputOsr);
    UnsignedS outputFftSize = (unsigned)MATH.Round(baseFftSize * outputOsr);

    IntS   in;
    FloatS frac;
    MD_MATH.IntFrac(baseFftSize * outputOsr, frac, in);

    if (frac != 0.0)
    {
        fprintf(stderr,
                "LteExec::ResampleReference-->Error, output sample "
                "rate would require fractional FFT size of %f samples. "
                "Returning\n",
                (double)baseFftSize * (double)outputOsr);
                
        StringS suggesterRatesMsg = "Suggested nearest valid capture rates: ";
        FloatS1D rates(2);
        FloatS rateStep(1.92*1e6);
        StringS delim = ", ";
        rates[0] = MATH.Round(std::floor((desiredFs/rateStep).GetScalarValue()))*rateStep;
        rates[1] = MATH.Round(std::ceil((desiredFs/rateStep).GetScalarValue()))*rateStep;
             
        
        for(UnsignedS i = 0; i < rates.GetSize(); ++i)
        {
            if (i == rates.GetSize()-1)
                delim = StringS("");
                
            suggesterRatesMsg += CONV.FloatToString(rates[i]/1e6) + "MHz" + delim;
        
        }
          
        StringS errMsg = "LteExec::UpdateCaptureParams()->ERROR->Invalid capture sample rate of " + CONV.FloatToString(desiredFs/1e6) + "MHz"
                     + " for reference resampler (See dataviewer for details)\n"
                     + suggesterRatesMsg;
                                                              
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, std::string(errMsg).c_str(), CapturePin(), NO_SITES, StringS(CalcName().c_str()), __FILE__, __LINE__);
        //std::cout << "$DEBUG in LteExec::ResampleReference; Proceeded after error" << std::endl; // UTL_ERR_INVALID_PARAMETER // UTL_ERR_GENERIC_WARNING
        return false;
    }
    

    UnsignedS inputFftSizeC  = inputFftSize * 2;
    UnsignedS outputFftSizeC = outputFftSize * 2;

    // baseFftSize.Print();
    // inputFftSize.Print();
    //  outputFftSize.Print();

    UnsignedS1D baseCpLengths;
    UnsignedS   numSymbolsPerSlot = 7;
    if (cpType == LTE_NCP)
    {
        numSymbolsPerSlot = 7;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = m_cpSizeElse * baseFftSize / m_Nfft20M;
        baseCpLengths[0] = m_cpSizeFirst * baseFftSize / m_Nfft20M;
    }
    else // ECP
    {
        numSymbolsPerSlot = 6;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = 512 * baseFftSize / 2048;
    }

    UnsignedS1D symbolIndices(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesInput(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesOutput(numSymbolsPerSlot);
    UnsignedS1D cpSizesInput(numSymbolsPerSlot);
    UnsignedS1D cpSizesOutput(numSymbolsPerSlot);
    for (int i = 0; i < numSymbolsPerSlot; i++)
    {
        if (i == 0)
        {
            symbolIndices[i] = baseCpLengths[i] * 2;
        }
        else
        {
            symbolIndices[i] = symbolIndices[i - 1] + (baseFftSize * 2) + (baseCpLengths[i] * 2);
        }
        symbolIndicesInput[i]  = (unsigned)MATH.Round((double)symbolIndices[i] * inputOsr);
        symbolIndicesOutput[i] = (unsigned)MATH.Round((double)symbolIndices[i] * outputOsr);

        MD_MATH.IntFrac((double)baseCpLengths[i] * outputOsr, frac, in);

        if (frac != 0.0)
        {
            fprintf(stderr,
                    "LteExec::ResampleReference-->Error, output sample "
                    "rate would require fractional CP size of %f samples. "
                    "Returning\n",
                    (double)baseCpLengths[i] * (double)outputOsr);
                    
            StringS suggesterRatesMsg = "Suggested nearest valid capture rates: ";
            FloatS1D rates(2);
            FloatS rateStep(1.92*1e6);
            StringS delim = ", ";
            rates[0] = MATH.Round(std::floor((desiredFs/rateStep).GetScalarValue()))*rateStep;
            rates[1] = MATH.Round(std::ceil((desiredFs/rateStep).GetScalarValue()))*rateStep;
                 
            for(UnsignedS i = 0; i < rates.GetSize(); ++i)
            {
                if (i == rates.GetSize()-1)
                    delim = StringS("");
                    
                suggesterRatesMsg += CONV.FloatToString(rates[i]/1e6) + "MHz" + delim; //StringS(std::to_string(rates[i]/1e6).c_str())
            
            }
                                              
            StringS errMsg = "LteExec::UpdateCaptureParams()->ERROR->Invalid capture sample rate of " + CONV.FloatToString(desiredFs/1e6) + "MHz"
                        + " for reference resampler (See dataviewer for details)\n"
                        + suggesterRatesMsg;
                                                              
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, std::string(errMsg).c_str(), CapturePin(), NO_SITES, StringS(CalcName().c_str()), __FILE__, __LINE__);
            return false;
        }

        cpSizesInput[i]  = (unsigned)MATH.Round((double)baseCpLengths[i] * inputOsr);
        cpSizesOutput[i] = (unsigned)MATH.Round((double)baseCpLengths[i] * outputOsr);
        //   printf("Symbol Indices base = %u        Input = %u      Output = %u
        //   CpBase = %u  CpIn = %u   CpOut = %u\n", symbolIndices[i],
        //   symbolIndicesInput[i], symbolIndicesOutput[i],
        //   baseCpLengths[i],cpSizesInput[i],cpSizesOutput[i] );
    }

    int idx           = 0;
    int slotOffset    = 0;
    int slotOffsetOut = 0;
    for (int i = 0; i < numSymbolsPerSlot * numSlot; i++)
    {
        if (idx == numSymbolsPerSlot - 1)
        {
            // printf("RollOver\n");
            slotOffset += (inSamplesPerSlot * 2);
            slotOffsetOut += (outSamplesPerSlot * 2);
        }
        idx = i % (numSymbolsPerSlot);

        //   printf("Index = %i\n", idx);
        UnsignedS sstart = symbolIndicesInput[idx] + slotOffset;
        UnsignedS sstop  = symbolIndicesInput[idx] + inputFftSizeC - 1 + slotOffset;
        //  sstart.Print();
        //   sstop.Print();
        FloatM1D symArray = cplxReferenceIn.Slice(sstart, sstop);
        MD_MATH.FrequencyCorrect(symArray, refSampleRateIn, -m_subcarrierSpacingValue / 2);
        symArray = MATH.ComplexFFT(symArray);
        FloatM1D symOutArray(outputFftSizeC, 0.0);
        
        for (SiteIter sit = ActiveSites.Begin(); !sit.End(); ++sit)
        {
            for (int x = 0; x < outputFftSize; x++)
            {
                if (x < inputFftSize)
                    symOutArray[*sit][x] = symArray[*sit][x];
                else
                    break;
            }
            for (int x = 0; x < outputFftSize; x++)
            {
                if (inputFftSizeC - x >= inputFftSize)
                    symOutArray[*sit][outputFftSizeC - x - 1] = symArray[*sit][inputFftSizeC - x - 1];
                else
                    break;
            }
        }

        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxf",  symArray);
        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxout",  symOutArray);

        symOutArray = MATH.InverseComplexFFT(symOutArray);

        MD_MATH.FrequencyCorrect(symOutArray, desiredFs, m_subcarrierSpacingValue / 2);
        //  printf("CP E\n");
        // cyclic extension
        FloatM1D symOutExtended(MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC);
        symOutExtended.Slice(MATH.Round(baseCpLengths[idx] * 2 * outputOsr),
                             MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC - 1) = symOutArray;
        // printf("Slice1\n");
        symOutExtended.Slice(0, MATH.Round(baseCpLengths[idx] * 2 * outputOsr) - 1) =
            symOutArray.Slice(outputFftSizeC - baseCpLengths[idx] * 2 * outputOsr, outputFftSizeC - 1) * -1.0;

        //   printf("Slite 2\n");

        sstart = symbolIndicesOutput[idx] + (unsigned)slotOffsetOut -
                 (unsigned)(MATH.Round(baseCpLengths[idx] * 2 * outputOsr));
        sstop = symbolIndicesOutput[idx] + outputFftSizeC - 1 + (unsigned)slotOffsetOut;
        //  sstart.Print();
        //  sstop.Print();
        complexRefOut.Slice(sstart, sstop) = symOutExtended;

        // VSAPlotter::PLOT.BasicLine("Resampler", "outextended",
        // CONV.IntToString(IntS(i+slotOffset)),  complexRefOut);
    }
    
    return true;
}

FloatS LteExec::GetBaseSampleRate(const LtemBandwidth &bandwidth) { return (GetFFTSize(bandwidth) * m_subcarrierSpacingValue); }

UnsignedS LteExec::GetFFTSize(const LtemBandwidth &bandwidth)
{
    UnsignedS N_fft_sz;
    switch (bandwidth)
    {

    case LTE_BW_1p4MHZ:
        N_fft_sz = 128;
        // xN_rb_UL_max = 6;
        break;
    case LTE_BW_1p6MHZ:
        N_fft_sz = 128;
        // xN_rb_UL_max = 7;
        break;
    case LTE_BW_3MHZ:
        N_fft_sz = 256;
        // xN_rb_UL_max = 15;
        break;
    case LTE_BW_3p2MHZ:
        N_fft_sz = 256;
        // xN_rb_UL_max = 16;
        break;
    case LTE_BW_5MHZ:
        N_fft_sz = 512;
        // xN_rb_UL_max = 25;
        break;
    case LTE_BW_10MHZ:
        N_fft_sz = 1024;
        // xN_rb_UL_max = 50;
        break;
    case LTE_BW_15MHZ:
        N_fft_sz = 1536;
        // xN_rb_UL_max = 75;
        break;
    case LTE_BW_20MHZ:
        N_fft_sz = 2048;
        // xN_rb_UL_max = 100;
        break;

    case LTE_BW_200KHZ:
        N_fft_sz = m_subcarrierSpacing == LTE_SUBCARRIER_SPACING_15kHz ? 128 : 512;
        // xN_rb_UL_max = 1;
        break;
    default:
        fprintf(stderr, "LTE::Warning::Unknown LTE Bandwidth Parameter\n");
    }

    return (N_fft_sz);
}


//use std c, not unison types
void LteExec::userCode(LTXC::DataBuffer::BufferHandle &buff) 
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
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR-The sample rate OR/AND reference sample rate are 0 or negative! \n","");
        return;
    }
    
    LTXC::Cosmos::CpuTickTime startTick;

    //int uId = buff.getPinId().getUniqueId();
    
    //       read the buffer for the measArray
    // ======================================================================================================
    //reading offset samples
    LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
    auto const *offsetArray = offsetBuff.getConstDblArray();
    auto offset = static_cast<unsigned>(offsetArray[0]) * 2; //x2 because sample is complex
    
    //   std::cout<<"About to wait for complete"<<std::endl;
    unsigned dataSize(buff.waitForCompletion(10));  //10 seconds timeout! // size of the array that was read from buffer
    /*
    if (dataSize < m_expectedNumComplexSamples*2 + offset) 
    {   //std::cout<< "LteExec::userCode()->ERROR->Timeout while reading the digitizer timedomain. Attempt to read data before retrieving it from the digitizer!"<<std::endl;
        demodStatus[0] = DEMOD_TIMED_OUT; // Data did not finish ! 
        demodStatusBuffer.setDataComplete(true);
        
        // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Timeout while reading the digitizer timedomain. Attempt to read data before retrieving it from the digitizer! \n","");
        return;
    }
    */
    if (dataSize < m_expectedNumComplexSamples*2 + offset) 
    {   //std::cout<< "LteExec::userCode()->ERROR->Insufficient samples("<< std::to_string(dataSize) <<") in buffer. Expected " << std::to_string(m_expectedNumComplexSamples*2 + offset) << " samples for calc!" << std::endl;
        demodStatus[0] = DEMOD_INSUFFICIENT_SAMPLES; // Insufficient samples in buffer ! 
        demodStatusBuffer.setDataComplete(true);
        
        // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
        ReleaseGuard(buff);
        //COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Timeout while reading the digitizer timedomain. Attempt to read data before retrieving it from the digitizer! \n","");
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Insufficient samples in buffer. Samples in buffer is less than expected sample for calc! \n","");
        return;
    }
    
    //Get the time domain data from the buffer
    const double *msr_ary(buff.getConstDblArray());
    msr_ary = msr_ary + offset;
    int     msr_sz = m_expectedNumComplexSamples*2;
    //            std::cout<<"userCode::Data Capture Size = "<<dataSize<<std::endl;
    //std::cout<<"Unique ID = "<<uId<<std::endl;
    
    if (msr_sz == 0)
    {
        demodStatus[0] = DEMOD_EMPTY_MSR_ARY; 
        demodStatusBuffer.setDataComplete(true);
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Time domain capture data buffer is empty! \n","");
        return;
    }
    
    //        assign the refArray
    // =============================================================
    LTXC::DataBuffer::BufferHandle refBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));         
    //std::cout<< "userCode:: Buffer name ref: " << m_refBufferName.c_str() <<std::endl;
    //std::cout<< "userCode:: Buffer name ref: " << refBuffer.getArraySize() <<std::endl; 
    const double *ref_ary = refBuffer.getConstDblArray();
    unsigned ref_sz = refBuffer.getArraySize();

    if (ref_sz == 0)
    {
        demodStatus[0] = DEMOD_EMPTY_REF_ARY; 
        demodStatusBuffer.setDataComplete(true);
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Reference data buffer is empty! \n","");
        return;
    }               

    wFft                lteFft;
    LtemDemodulator     Demodulator(&lteFft);

    double   h;
    int      return_codez = 0;

    bool debugit = true;
    
    // the buffer for the constellation and the corresponding pointers
    LTXC::DataBuffer::BufferHandle constBuffer( LTXC::DataBuffer::get().getDataBuffer(m_constellationResultBuffer.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
    double *const_ary = NULL; 
    unsigned const_sz = 0; 

    if (m_enableConstellation)
    {
        constBuffer.setArraySize(ref_sz,1);   //ref_sz/2
        const_ary   = constBuffer.getDblArray(); 
        const_sz    = constBuffer.getArraySize();                
        //std::cout << "userCode :: const size= "<< ( constBuffer.getArraySize() ) << std::endl;
        if (const_sz == 0)
        {
          demodStatus[0] = DEMOD_EMPTY_CONSTL_ARY;
          demodStatusBuffer.setDataComplete(true);
          ReleaseGuard(buff); 
          COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Constellation is enabled, but constellation buffer is empty! \n","");
          return;  
        }
    }
    
    
    // ==================================================================================================
    //              BEGIN : resample data
    // ==================================================================================================
    // find the ratio of the resampling
    
    unsigned int downsample =1;  
    
    //if(SampleRate()!=m_refSampleRate)  //Do the resampling there
    //if ( (std::abs(SampleRate() - m_refSampleRate) > std::numeric_limits<double>::epsilon()) )  //Do the resampling there
    
    if ( (std::abs(SampleRate() - m_refSampleRate) > std::numeric_limits<double>::epsilon() ) 
        && ( ( GetResampleMode() == LTE_DOWNSAMPLE_ONLY) || (GetResampleMode() == LTE_RESAMPLE_NONE) ))  //Do the resampling of capture array here																						  
    {
        //fprintf(stderr, "PUSCHDemodInternal->Sample rate does not match reference rate!\n");
        unsigned int us = 0;       
        ResamplingRatio(SampleRate(), m_refSampleRate, us, downsample);
        if(us>1)
        {   demodStatus[0] = DEMOD_UPSAMPLE_NOT_SUPPORTED; // Upsampled not available ! 
            demodStatusBuffer.setDataComplete(true);

            // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
            ReleaseGuard(buff);
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR->Upsample not supported \n","");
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
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR: Decimation requires fractional array size\n","");
            return;
        } 
    }
      
    // ============= > resample the data : < ============================
    double* downsampledArray;
    int msr_sz_new = -2;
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

    // TODO: Test for resampling: ref sr  < capture rate
    // ============ > extract the pointer to the resampled data and send it down to the demodulator < ===========
    if ( (dataSize) && (downsample>1) )  // if there is data read from the buffer and we had to downsample the data:
    {
            //msr_ary = reinterpret_cast<const double*>(downsampledArray);
            msr_ary = downsampledArray;
            msr_sz  = msr_sz_new;
    }

    // ==================================================================================================
    //              END : resample data
    // ==================================================================================================
    
    double *msr_ary_dbl = const_cast<double *>(msr_ary);
    double *ref_ary_dbl = const_cast<double *>(ref_ary);
    //m_Demodulators[sindex]->SetParams(msr_ary, msr_sz, ref_ary, ref_sz, m_BW, m_CP_TYPE, 1, m_TRIGGER, F_IF,
    //                                      sampleRate, const_ary, const_sz);
    
    /*
    writeToFile("/u/nperiasamy/Projects/LteBackgroundCalcs/debug/msr_ary_const_LteCalc.txt", msr_ary, msr_sz);
    writeToFile("/u/nperiasamy/Projects/LteBackgroundCalcs/debug/ref_ary_const_LteCalc.txt", ref_ary, ref_sz);
    writeToFile("/u/nperiasamy/Projects/LteBackgroundCalcs/debug/msr_ary_LteCalc.txt", msr_ary_dbl, msr_sz);
    writeToFile("/u/nperiasamy/Projects/LteBackgroundCalcs/debug/ref_ary_LteCalc.txt", ref_ary_dbl, ref_sz);
    
    std::cout << "$DEBUG LteCalc SetParams | msr_sz = "<< msr_sz << ", ref_sz " << ref_sz 
              <<", BW = " << m_channelBandwidth << ", CP = " << m_cyclicPrefixType << ", LD = " << m_linkDirection << ", TT = " << m_demodTrigger 
              << ", F_IF = " << m_fif << ", SR = " << SampleRate()/downsample << ", const_sz = " << const_sz << std::endl;
    */
    
    Demodulator.SetParams(msr_ary_dbl, msr_sz, 
                          ref_ary_dbl, ref_sz,
                          m_channelBandwidth, m_cyclicPrefixType, m_linkDirection, m_demodTrigger,
                          m_fif, SampleRate()/downsample, const_ary, const_sz, m_subcarrierSpacing );
                                  
    
    Demodulator.SetDcOffsetTracking(m_enableDcOffsetCorrection);
    Demodulator.SetDataEqualizer(m_enableDataEqualizer);
    Demodulator.SetIQImbalanceEstimation(m_enableIqImbalanceCalc);
    Demodulator.SetCfoCorrection(m_enableCfoCorrection);
    Demodulator.SetEvmWindow(m_enableEvmWindow);
    Demodulator.SetDebug(m_debug);

    demodStatus[0] = Demodulator.RunCalc();
    //std::cout << "User Code: DemodStatus = "<< Demodulator.GetDemodStatus() << std::endl;
    
    //demodStatus[0] = Demodulator.GetDemodStatus();
    if ( demodStatus[0] != DEMOD_OK )
    {   // Demodulator ERRORED out! Demodulator did not finish the calculations !  
        // std::cout << "User Code: DemodStatus = "<< Demodulator.GetDemodStatus() << std::endl;
        demodStatusBuffer.setDataComplete(true);

        if (downsample>1)
        {   // free the downsampled array, no longer needed beyond this point
            delete [] downsampledArray;
        }
        
        // TODO: Throw error
        // NOTE:  ReleaseGuard() must be the last call before return!
        ReleaseGuard(buff);
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError,"LteExec::userCode()->ERROR: Demodulator did not finish the calculations !\n","");
        return;
    }    

    // If the returned constellation from the demodulator is smaller than 
    // the current size of const_ary, we zero out the remaining elements. 
    if (m_enableConstellation)
    {   
        // std::cout<< "userCode::true const size:"<< Demodulator.GetConstellationSize() <<std::endl; // NOTE: LtemDemodulator has no member 'GetConstellationSize()' 
        
        int newConstSize = msr_sz; //msr_sz/2;
        //std::cout << "msr_sz/2 = " << msr_sz/2 << "; const_sz = " << const_sz << "; constBuffer.getArraySize() = " << constBuffer.getArraySize() << std::endl;
        if ( newConstSize < constBuffer.getArraySize() )
        {  for (int i=newConstSize ; i<const_sz ; i++)
           {    const_ary[i] = 0;
           } 
        }
        constBuffer.setDataComplete(true);
        //writeToFile("/u/nperiasamy/Projects/LteBackgroundCalcs/debug/const_ary_LteCalc.txt", const_ary, const_sz);
    }
    
    // std::cout << "Results in userCode ============= : " << std::endl;
    // std::cout << "Demodulator.GetEvmResult()= "     << Demodulator.GetEvmResult() <<std::endl; 

    //  ================= save the results  =============================
    // // create the buffer for results
    if (m_enableEvmResults)
    {
        LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmResultBufferName.c_str()  , buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
        
        rsltBuffer.setArraySize(LTE_RESULT_MAX+1,1);
        double *rsltDat(rsltBuffer.getDblArray());
       
        rsltDat[LTE_RMS_EVM_PCT]   = Demodulator.GetEvmResult();
        
        double tempVar = Demodulator.GetEvmResult(); 
        if (tempVar>0)
        {   rsltDat[LTE_RMS_EVM_DB]    = 20.0*log10(tempVar/100.0); }
        else
        {   rsltDat[LTE_RMS_EVM_DB]    = -9999.99;
        }
        
        rsltDat[LTE_DATA_EVM]   = Demodulator.GetDataEvmResult();
        rsltDat[LTE_IQ_OFFSET]  = Demodulator.GetIQOffsetResult();
        rsltDat[LTE_GAIN_IMBALANCE] = Demodulator.GetGainImbalance();
        rsltDat[LTE_QUADRATURE_ERROR]   = Demodulator.GetQuadratureError();
        rsltDat[LTE_FREQ_ERROR] = Demodulator.GetCfoResult();
        rsltDat[LTE_MAG_ERROR]  = Demodulator.GetMagErrorResult();
        rsltDat[LTE_PHASE_ERROR]    = Demodulator.GetPhaseErrorResult();
        rsltDat[LTE_MAX_DATA_EVM]   = Demodulator.GetMaxDataEvm();
        rsltDat[LTE_MAX_DATA_EVM_LOC]  = Demodulator.GetMaxDataEvmLocation();
        rsltDat[LTE_RMS_EVM_HI_WINDOW]  = Demodulator.GetRmsEvmHiWindowResult();
        rsltDat[LTE_RMS_EVM_LO_WINDOW]  = Demodulator.GetRmsEvmLoWindowResult();
        rsltDat[LTE_MAG_ERR_HI_WINDOW]  = Demodulator.GetMagErrorHiWindowResult();
        rsltDat[LTE_MAG_ERR_LO_WINDOW]  = Demodulator.GetMagErrorLoWindowResult();
        rsltDat[LTE_PHASE_ERR_HI_WINDOW]  = Demodulator.GetPhaseErrorHiWindowResult();
        rsltDat[LTE_PHASE_ERR_LO_WINDOW]  = Demodulator.GetPhaseErrorLoWindowResult();
        
        LTXC::Cosmos::CpuTickTime stopTick;
        rsltDat[LTE_EXEC_TIME]     = LTXC::Cosmos::SecondsValue(stopTick.time(startTick))*1000; 
        // send signal that the results are done!
        rsltBuffer.setDataComplete(true); 
    }        
    
    if (downsample>1)
    {   // free the downsampled array, no longer needed beyond this point
        delete [] downsampledArray;  
    }
    
    demodStatusBuffer.setDataComplete(true);

    // NOTE:  ReleaseGuard() must be the last call before return!
    ReleaseGuard(buff);     
}; // end for userCode       

        
}// APPS
}// UTL