#pragma once 

#include <Unison.h> 
#include "GenericCalcBuffered.h"
#include "UTL_ModDemodBaseCalc.h"
#include "dev/UnisonErrors.h"
#include <unordered_map>



#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/time/CpuTickTime.h"
#include "dev/UTL_ModelSupport.h"

namespace UTL { 
    namespace APPS {
    
    
enum class ExecType
{
    Spectrum,
    PowerVsTime,
    Wlan,
    lte,
    Nr5g,
    Dect,
    Bluetooth,
    WlanTxCalc
};

class CalcManager
{
    public:
    
    static void ClearCalcs();
    static void ClearCalcsResults();
    static void ClearCalcsCaptures();
    
    static std::shared_ptr<GenericCalcBuffered> RequestCalc(const std::string &CalcName);
    
    static void AddCalc(const std::string &CalcName, std::shared_ptr<GenericCalcBuffered> NewCalc);
    static void AddCapture(const StringS &CaptureName);

    //will create new calc to return if one does not already exist
    template <class Exec>
    static std::shared_ptr<Exec> GetCalc(const StringS &SetupName, const PinM &MeasurePin, ExecType CalcType)
    {
        StringS name = SetupName + "/" + MeasurePin.GetText() + CalcTypeTag(CalcType);
        
        std::shared_ptr<GenericCalcBuffered> calc = CalcManager::RequestCalc(std::string(name));
        if(calc.get() != nullptr)
            return std::static_pointer_cast<Exec>(calc);
        else {
            calc = std::make_shared<Exec>(std::string(name), MeasurePin);
            CalcManager::AddCalc(std::string(name), calc);
            return std::static_pointer_cast<Exec>(calc);
        }
    }
    
    //Will throw an error if no calc already exists
    template <class Exec>
    static std::shared_ptr<Exec> GetExistingCalc(const StringS &SetupName, const PinM &MeasurePin, ExecType CalcType)
    {
        StringS name = SetupName + "/" + MeasurePin.GetText() + CalcTypeTag(CalcType);
        
        std::shared_ptr<GenericCalcBuffered> calc = CalcManager::RequestCalc(std::string(name));
        
        if(calc.get() == nullptr)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "No Calc with this name Exists", 
                             MeasurePin, 
                             NO_SITES, 
                             StringS(name),  
                             __FILE__, __LINE__);
        
        return std::static_pointer_cast<Exec>(calc);
    }
    
    private:
    static std::unordered_map<std::string, std::shared_ptr<GenericCalcBuffered>> m_calcLib;
    static std::set<StringS> m_captureNames;
    
    static StringS CalcTypeTag(ExecType input);
    
    
};

class ResultsSitesContext
{
    public:
    
    ResultsSitesContext(const Sites &sites)
    {
        m_savedSites = ActiveSites;
        RunTime.SetActiveSites(sites);
    };
    
    ~ResultsSitesContext()
    {
        RunTime.SetActiveSites(m_savedSites);
    };
    
    ResultsSitesContext(const ResultsSitesContext &) = delete;
    ResultsSitesContext &operator=(const ResultsSitesContext &) = delete;
    
    private:
        Sites m_savedSites;
};  


class TimeStamper
{
    public:
       
       static void Clear(){
            LTXC::Cosmos::Mutex::Lock lock(m_mu); 
            m_stamps.clear();
            };
            
       static void Stamp(std::string tag)
       {
           LTXC::Cosmos::Mutex::Lock lock(m_mu); 
           LTXC::Cosmos::CpuTickTime startTick;
           m_stamps[tag] = startTick.time();
       
       };
       static void Dump()
       {
            LTXC::Cosmos::Mutex::Lock lock(m_mu); 
            std::map<std::string, double>::iterator it;
            std::multimap<double, std::string> sortMe;
            std::multimap<double, std::string>::iterator sit;
            for(it = m_stamps.begin();it!=m_stamps.end();it++)
            {
            
                sortMe.insert(std::pair<double, std::string>(it->second, it->first));
          
            }
            for(sit = sortMe.begin();sit!=sortMe.end();sit++)
            {
                std::cout.precision(17);
                std::cout<<sit->second<<","<<sit->first<<std::endl;
            
            }
            
            

       };
       
        
    
    

    private:
        
        
        static LTXC::Cosmos::Mutex m_mu;
        static std::map<std::string, double>  m_stamps;

};


// class to hold the FftSize in a MAP.     
class FftSizeManager
{
public:

    FftSizeManager(){};
    ~FftSizeManager(){};
    
    // add a new size to the map depeding on the noOfSamples and wheather larger sizes are allowed or not in identifying the FftSize
    static void        AddFftSize(const UnsignedS &noOfSamples, UnsignedS &FftSize,const BoolS &allowLargerSize);
    // check to see if an FftSize has already been saved for the noOfSamples for the specific flag type: allowing a larger size or not
    static BoolS       ExistFftSize(const UnsignedS &noOfSamples,const BoolS &allowLargerSize);
    // of it exists it will return the FftSize for the specific number of samples with the specific flag to allow for larger sizes enabled or disabled. 
    static UnsignedS   GetFftSize(const UnsignedS &noOfSamples,const BoolS &allowLargerSize);
    static UnsignedS   FindFFTSize(const UnsignedS &value, const BoolS &allowLargerSize = true);

private:
    static std::map<std::pair<unsigned, bool>, unsigned> m_FftSizeSaveMap;
    
    
};
extern FftSizeManager fftMapManager;
    
    } //APPS
} //UTL