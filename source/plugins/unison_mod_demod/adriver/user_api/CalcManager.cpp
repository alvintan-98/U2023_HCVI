#include "CalcManager.h"
#include "UTL_ModDemodMath.h"

#include "cosmlib/thread_support/Mutex.h"


namespace UTL { 
    namespace APPS {
    
   LTXC::Cosmos::Mutex TimeStamper::m_mu;
   std::map<std::string, double>  TimeStamper::m_stamps;
    
    std::unordered_map<std::string, std::shared_ptr<GenericCalcBuffered>> CalcManager::m_calcLib;
    std::set<StringS> CalcManager::m_captureNames;
    
    std::map<std::pair<unsigned, bool>, unsigned> FftSizeManager::m_FftSizeSaveMap;
    
    std::shared_ptr<GenericCalcBuffered> CalcManager::RequestCalc(const std::string &CalcName)
    {
        if(!m_calcLib.count(CalcName))
            return std::shared_ptr<GenericCalcBuffered>(nullptr);
        else
            return (m_calcLib.at(CalcName));
    }
    
    void CalcManager::AddCalc(const std::string &CalcName, std::shared_ptr<GenericCalcBuffered> NewCalc)
    {
        m_calcLib[CalcName] = NewCalc;
    }

    void CalcManager::AddCapture(const StringS &CaptureName)
    {
        m_captureNames.insert(CaptureName);
    }
    
    void CalcManager::ClearCalcs()
    {
        /* Iterate through the m_calcLib and invoke the clearCalcBuffers() */
        for ( auto it = m_calcLib.begin(); it != m_calcLib.end(); ++it ){
            //std::cout <<"Clearing result of calc " << it->first << std::endl;
            it->second->ClearCalcBuffers(); // This will inturn call the respective RemoveResultsDataBuffers() 
        }
        m_calcLib.clear();

        //std::cout << "Size of calc map = " << m_calcLib.size() << std::endl;
        StringS1D names = DATABUFF.GetNames();
        //std::cout << "Names = " << names << std::endl;
        ClearCalcsCaptures();
    }

    /* Method to iterate through m_calcLib and call RemoveResultsDataBuffers, but will not clear map  */
    void CalcManager::ClearCalcsResults()
    {
        for ( auto it = m_calcLib.begin(); it != m_calcLib.end(); ++it ){
            it->second->RemoveResultsDataBuffers();
        }
    }

    void CalcManager::ClearCalcsCaptures()
    {
        for ( auto it = m_captureNames.begin(); it != m_captureNames.end(); ++it ){
            DATABUFF.ReleaseStorage(*it);
            if (DATABUFF.GetDataSize(*it) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("CalcManager::ClearCalcsCaptures() capture buffer not cleared for " + std::string(*it) + ", Size = " + std::to_string(DATABUFF.GetDataSize(*it))).c_str());
        
        }
        m_captureNames.clear();
    }
    
    StringS CalcManager::CalcTypeTag(ExecType input)
    {
        switch(input) {
        
            case ExecType::Spectrum:
                return "_SPECTRUM_CALC";
                break;
            case ExecType::PowerVsTime:
                return "_POWERVSTIME_CALC";
                break;
            case ExecType::Wlan:
                return "_WLAN_CALC";
                break;
            case ExecType::Nr5g:
                return "_NR5G_CALC";
                break;
            case ExecType::Bluetooth:
                return "_BLUETOOTH_CALC";
                break;
            case ExecType::lte:
                return "_LTE_CALC";
                break;
            case ExecType::Dect:
                return "_DECT_CALC";
                break;
            default:
                return "NO_CALC";
                break;
        
        }
    }

    void FftSizeManager::AddFftSize(const UnsignedS &noOfSamples, UnsignedS &FftSize,const BoolS &allowLargerSize)
    {
        std::pair <unsigned, bool> pairTemp(noOfSamples, allowLargerSize);
        if (! m_FftSizeSaveMap.count(pairTemp) )
            m_FftSizeSaveMap[pairTemp] = FftSize;
    }
    
    BoolS FftSizeManager::ExistFftSize(const UnsignedS &noOfSamples,const BoolS &allowLargerSize)
    {
        std::pair <unsigned, bool> pairTemp(noOfSamples, allowLargerSize);
        if ( m_FftSizeSaveMap.count(pairTemp) )
            return true;
        else
            return false;
    }
    
    UnsignedS   FftSizeManager::GetFftSize(const UnsignedS &noOfSamples,const BoolS &allowLargerSize)
    {
        std::pair <unsigned, bool> pairTemp(noOfSamples, allowLargerSize);
        if ( ExistFftSize(noOfSamples, allowLargerSize) )
            return m_FftSizeSaveMap[pairTemp];
        else
            return 0;
    }
    

    UnsignedS FftSizeManager::FindFFTSize(const UnsignedS &value, const BoolS &allowLargerSize)
    {
        unsigned two, three, five;
    two   = 2;
    three = 1;
    five  = 1;
    int currentValue;
    int closestValue = 0;
    int compare      = value;
    if (allowLargerSize)
        compare += (value / 2);
    int diff1, diff2;

    if ( ExistFftSize(value, allowLargerSize) ){
//        std::cout<<  " FftSizeManager::FindFFTSize "<< GetFftSize(value, allowLargerSize) <<std::endl;
        UnsignedS storedValue = GetFftSize(value, allowLargerSize);
//        std::cout<< "!!!!!!!!!!!!!!!!!!! fftSize value was stored ! " <<std::endl;
        //this catches when we want to get an fft size with the same number
        //of points but change the allowLargerSize from true to false
        if( storedValue <= compare)
        {
                return storedValue;
        }
    }
        

    if (MD_MATH.IsGoodFftSize(value))
    {
        UnsignedS tempV = value;
        AddFftSize(value, tempV, allowLargerSize);
        return (value);
    }

    currentValue = two;
    while (two <= compare)
    {
        three = 1;
           while ((three * two) <= compare)
        {
            five = 1;
            while ((three * two * five) <= compare)
            {
                currentValue = three * two * five;
                diff1        = currentValue - value;
                diff2        = closestValue - value;
                 //printf("Diff1 = %li    Diff2 = %li    %u    %u \n", diff1, diff2, closestValue, currentValue);
//                 std::cout<< "Diff1: "<< diff1 << " Diff2: " << diff2 << " clossest: " << closestValue <<  " Current: "<< currentValue<< " value: " << value <<std::endl;
                if (abs(diff1) < abs(diff2))
                {
                    closestValue = currentValue;
//                     printf("  -----   >   closestValuye = %u   Current Value = %u\n",
//                     closestValue, currentValue);
                }
                five *= 5;
            }
            three *= 3;
        }
        two *= 2;
    }
    
    UnsignedS tempV(closestValue);
    AddFftSize(value, tempV, allowLargerSize);
    return (closestValue);
    }
   

    } //APPS
} // UTL