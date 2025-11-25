// Copyright 2022 Cohu

#include "SweepSupport.h"
#include <algorithm>
#include <memory>
#include <boost/functional/hash.hpp>

#include <Unison.h>
#include <UTL_ModDemod.h>
#include "UnisonDriver.h"
#include "dev/UnisonErrors.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
//#define MDM_SWEEP_DEBUG

namespace UTL {
    namespace APPS {

// property manager pointer
UTL_PROPERTY_MANAGER* DemodRFPropertyManager = nullptr;

UTL_PROPERTY_MANAGER* DemodDSPPropertyManager = nullptr;

UTL_RF_SETUP_MANAGER* DemodRFSetupManager = nullptr;

ModDemodHw SWEEP_HARDWARE;

std::size_t hash_value(SweepPoint const& point)
{
    uint64_t seed = 0;
    
    boost::hash_combine(seed, point.m_pointId);
    boost::hash_combine(seed, point.m_sourceFrequency);
    for(SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
    {
        boost::hash_combine(seed, static_cast<double>(point.m_sourceLevel[*it]));
        boost::hash_combine(seed, static_cast<double>(point.m_measureLevel[*it]));
    }
    boost::hash_combine(seed, point.m_measureFrequency);
    boost::hash_combine(seed, point.m_duration);
    boost::hash_combine(seed, point.m_averages);
    boost::hash_combine(seed, point.m_cluster);

    return seed;
}

bool operator<(const SweepPoint &left, const SweepPoint &right)
{
    if(left.m_cluster != right.m_cluster)
    {
        return left.m_cluster < right.m_cluster;
    }

    return left.m_measureFrequency < right.m_measureFrequency;
}

template<class Value, size_t RowSize, size_t ColumnSize>
class SampleRateTable
{
    public:
    explicit constexpr SampleRateTable(const std::array<std::array<Value, ColumnSize>, RowSize> &initialValues) : m_table(initialValues) {}

    constexpr Value at(unsigned row, unsigned column) const 
    {
        return m_table.at(row).at(column);
    };

    Value at_least(Value value, unsigned row) const
    {
        const auto& rowArray = m_table[row];

        const auto searchResult = std::lower_bound(rowArray.begin(), rowArray.end(), value);
        if(searchResult != rowArray.end())
        {
            return (*searchResult);
        }

        return value;
        

    };

    std::array<std::array<Value, ColumnSize>, RowSize> m_table;
};


// std::array<std::pair<unsigned, InfoType>, 6
// std::array<std::array<double, 12>,  6> sampleRateTable = 
// {{{{ 6.25e6 , 12.5e6 , 21.25e6 , 42.5e6 , 85e6 ,170e6 ,340e6 , 680e6 ,1360e6 , 0 ,0 ,0 }}, // DOT11
// {{7.68e6 ,11.52e6 ,15.36e6 ,30.72e6 ,61.44e6 ,122.88e6 ,245.76e6 ,491.52e6 ,614.4e6 ,983.04e6 ,0 ,0 }}, // NR5G
// {{1.92e6 ,3.84e6 , 7.68e6 ,11.52e6 ,15.36e6 ,30.72e6 ,61.44e6 ,122.88e6 ,245.76e6 ,491.52e6 ,614.4e6 ,983.04e6 }}, // LTE
// //{1.92e6 , 3.84e6 ,7.68e6 ,11.52e6 ,15.36e6 ,30.72e6 ,61.44e6 ,122.88e6 ,245.76e6 ,491.52e6 ,614.4e6 ,983.04e6 }, // nbiot
// {{1e6 ,2e6 ,4e6 ,8e6 ,16e6 ,32e6 ,64e6 , 0 ,0 , 0 ,0 ,0 }}, // BLUTOOTH
// {1.2288e6 ,1.92e6 ,3.84e6 ,7.68e6 ,11.52e6 ,15.36e6 ,30.72e6 ,0 , 0 , 0 ,0 , 0 }, // CDMA
// {{270.833e3*32 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0  }}}}; // EDGE

constexpr std::array<std::array<double, 7>, 7> LteMeasureBandwidths = 
{{
    /*chan BW           200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
    /*meas type*/
    /* Power      */ {{ 1.92e6 , 1.92e6 , 3.84e6  , 7.68e6 , 15.36e6, 30.72e6, 30.72e6  }},
    /* EVM        */ {{ 1.92e6 , 1.92e6 , 3.84e6  , 7.68e6 , 15.36e6, 30.72e6, 30.72e6  }},
    /* EUTRA      */ {{ 3.84e6 , 7.68e6 , 15.36e6 , 30.72e6, 61.44e6, 61.44e6, 122.88e6 }},
    /* UTRA TDD 1 */ {{ 0      , 7.68e6 , 7.68e6  , 15.36e6, 30.72e6, 30.72e6, 30.72e6  }},
    /* UTRA TDD 2 */ {{ 0      , 0      , 0       , 15.36e6, 30.72e6, 30.72e6, 61.44e6  }},
    /* UTRA FDD 1 */ {{ 0      , 15.36e6, 15.36e6 , 30.72e6, 30.72e6, 30.72e6, 61.44e6  }},
    /* UTRA FDD 2 */ {{ 0      , 0      , 0       , 30.72e6, 61.44e6, 61.44e6, 61.44e6  }}
}};

constexpr auto  LteSampleRateTable = SampleRateTable<double, 7, 7>(LteMeasureBandwidths);

constexpr std::array<std::array<double, 15>, 5> Nr5gMeasureBandwidths = 
{{
    /*chan BW          5MHz    ,  10MHz  , 15MHz   , 20MHz   , 25MHz  , 30MHz  , 35MHz   , 40MHz ,  45MHz   ,  50MHz  , 60MHz   ,  70MHz   ,  80MHz  , 90MHz  , 100MHz */
    /*meas type*/
    /* Power      */ {{ 7.68e6 , 15.36e6 , 30.72e6 , 30.72e6 , 30.72e6, 61.44e6, 61.44e6 , 61.44e6,  61.44e6,  61.44e6, 122.88e6,  122.88e6, 122.88e6,  122.88e6,  122.88e6  }},
    /* EVM        */ {{ 7.68e6 , 15.36e6 , 30.72e6 , 30.72e6 , 30.72e6, 61.44e6, 61.44e6 , 61.44e6,  61.44e6,  61.44e6, 122.88e6,  122.88e6, 122.88e6,  122.88e6,  122.88e6  }},
    /* NRACLR     */ {{ 30.72e6, 61.44e6 , 61.44e6 ,122.88e6 ,122.88e6,122.88e6,245.76e6 ,245.76e6, 245.76e6, 245.76e6, 245.76e6,  491.52e6, 491.52e6,  491.52e6,  491.52e6  }},
    /* UTRA 1     */ {{ 30.72e6, 30.72e6 , 30.72e6 , 61.44e6 , 61.44e6, 61.44e6, 61.44e6 , 61.44e6, 122.88e6, 122.88e6, 122.88e6,  122.88e6, 122.88e6,  122.88e6,  245.76e6  }},
    /* UTRA 2     */ {{ 30.72e6, 61.44e6 , 61.44e6 , 61.44e6 , 61.44e6, 61.44e6,122.88e6 ,122.88e6, 122.88e6, 122.88e6, 122.88e6,  122.88e6, 122.88e6,  245.76e6,  245.76e6  }},
}};

constexpr auto  Nr5gSampleRateTable = SampleRateTable<double, 5, 15>(Nr5gMeasureBandwidths);

constexpr std::array<std::array<double, 7>, 3> WlanMeasureBandwidths = 
{{
    /*chan BW           5MHz       , 10MHz      ,  20MHz   , 40MHz  , 80MHz , 160MHz  , 320MHz   */
    /*meas type*/
    /* Power      */ {{ 10.625e6   , 10.625e6   , 21.25e6  , 42.5e6 , 85e6  , 170e6, 340e6  }},
    /* EVM        */ {{ 10.625e6   , 10.625e6   , 21.25e6  , 42.5e6 , 85e6  , 170e6, 340e6  }},
    /* Mask       */ {{ 21.25e6    , 42.5e6     , 85e6     , 170e6  , 340e6 , 680e6, 960e6  }}
}};

constexpr auto  WlanSampleRateTable = SampleRateTable<double,  3, 7>(WlanMeasureBandwidths);

constexpr std::array<std::array<double, 7>, 1> BluetoothMeasureBandwidths = 
{{
    /*meas type*/
    /* Power      */ {{ 1e6 ,  2e6 , 4e6 ,  8e6 ,  16e6 ,  32e6 ,  64e6 }}
}};

constexpr auto  BluetoothSampleRateTable = SampleRateTable<double, 1, 7>(BluetoothMeasureBandwidths);

constexpr auto DEFAULT_SWEEP_CONVERTER_CLK = double(2457.6e6);

constexpr auto DEFAULT_SWEEP_BLOCK_ONE_DECI = 12;

constexpr double DEFAULT_SWEEP_RATE(3.2e6);

// will find a sample rate that is a power of 2 decimation
// of the converter clock entered and has at least the 
// bandwidth requested
digSettings findCompatibleSetup( double bandwidth, unsigned blockOneDecimation, double converterRate)
{   
    const auto blockRate = converterRate/blockOneDecimation;
    const auto maxStages = static_cast<unsigned>(floor(log2(blockRate)));

    auto nextRate = double(0.0);
    auto sampleRate = blockRate;
    auto totalDecimation = blockOneDecimation;
    
    for(unsigned i = 0; i < maxStages; ++i)
    {
        nextRate = blockRate/(pow(2, i));

        if(bandwidth > nextRate )
        {
            #ifdef MDM_SWEEP_DEBUG
                std::cout << "AUTO CLOCK SELECTION:" << std::endl;
                std::cout << "  REQUESTED BW: " << bandwidth << std::endl;
                std::cout << "  SAMPLE RATE: " << sampleRate;
                std::cout << "  CONVERTER RATE: " << converterRate;
                std::cout << " BLOCK ONE DEC: " << blockOneDecimation;
                std::cout << " TOTAL DEC: " << totalDecimation;
                std::cout << std::endl;
            #endif

            return {sampleRate, converterRate, totalDecimation, false};
        }

        sampleRate = nextRate;
        totalDecimation = pow(2, i) * blockOneDecimation;
    }
    totalDecimation = pow(2, maxStages) * blockOneDecimation;
    return {sampleRate, converterRate, maxStages, false};
}

// bool DigitizerSetup::GetCurrentSetup(const PinML measurePins, digSettings &setup, double &blockOneDecimation)
// {
//     auto previousSetup = RF.GetCurrentSetup(RF_SETUP_MSR);
//     if(previousSetup == UTL_VOID)
//     {
//         return false;
//     }
    
//     auto previousConverterRate = static_cast<double>(RF.GetDigitizerConverterRate(measurePins)[*ActiveSites.Begin()]);

//     unsigned blockOneDecimation(1), unusedSecondStage(1), totalDecimation(1);
//     DemodRFSetupManager->SelectPin (measurePins, RF_SETUP_MEASURE, true);

//     auto digPins = DemodRFSetupManager->GetDIGPins();
//     DemodDSPPropertyManager->WriteProperty(UTL_DSP_PR_DECIMATION_STAGES,
//                                             digPins, 
//                                             UTL_DSP_DECIMATION_STAGES_STRUCT(totalDecimation, blockOneDecimation, unusedSecondStage));

//     setup = {previousConverterRate/totalDecimation, previousConverterRate, totalDecimation, false};
// }

// void DigitizerSetup::CalculateSetup(const PinML &measurePins, double bandwidth)
// {
//     digSettings previousSetup{};
//     unsigned blockDecimation{0};
//     const bool hasSetup = GetCurrentSetup(measurePins, previousSetup, blockDecimation);

//     if(!hasSetup)
//     {
//         m_settings = findCompatibleSampleRate(bandwidth, DEFAULT_SWEEP_BLOCK_ONE_DECI, DEFAULT_SWEEP_CONVERTER_CLK);
//         return;
//     }

//     m_previousSettings = previousSetup;
//     m_settings = findCompatibleSampleRate(bandwidth, previousSetup.converterClock, blockDecimation);

// }

bool isCurrentSetupValid(const PinML &measurePins)
{
    auto previousSetup = RF.GetCurrentSetup(RF_SETUP_MSR);
    if(previousSetup == UTL_VOID)
    {
        return false;
    }

    return true;
}

digSettings GetCurrentSetup(const PinML measurePins)
{
    auto currentConverterRate = static_cast<double>(RF.GetDigitizerConverterRate(measurePins)[*ActiveSites.Begin()][0]); // TODO handle multisite better

    unsigned blockOneDecimation(1), unusedSecondStage(1), totalDecimation(1);
    DemodRFSetupManager->SelectPin (measurePins, RF_SETUP_MEASURE, true);

    auto digPins = DemodRFSetupManager->GetDIGPins();
    UTL_DSP_DECIMATION_STAGES_STRUCT decInfo(totalDecimation, blockOneDecimation, unusedSecondStage);
    DemodDSPPropertyManager->ReadProperty(UTL_DSP_PR_DECIMATION_STAGES,
                                            digPins, 
                                            decInfo);

    #ifdef MDM_SWEEP_DEBUG
        std::cout << "CURRENT DIG SETUP:"<< std::endl;
        std::cout << "PINS: " << digPins << std::endl;
        std::cout << "CONVERTER RATE = " << currentConverterRate << std::endl;
        std::cout << "DECIMATION TOTAL = " << decInfo.total << std::endl;
        std::cout << "DECIMATION BLOCK 1 = " << decInfo.firstStage << std::endl;
        std::cout << "DECIMATION BLOCK 2 = " << decInfo.secondStage << std::endl;
        std::cout << "SAMPLE RATE = " << currentConverterRate/decInfo.total << std::endl;
        
    #endif

    return {currentConverterRate/decInfo.total, currentConverterRate, decInfo.total, false, decInfo.firstStage};
}

bool RequiresNewSetup(const PinML &measurePins, const DigitizerSetup &setup)
{
    if(isCurrentSetupValid(measurePins) == false)
    {
        return true;
    }

    // initial setup should be managed at higher layer
    // only checking entry dig settings here
    if(setup.IsResyncAvoidanceEnabled() == false)
    {
        return false;
    }

    digSettings entrySetup = GetCurrentSetup(measurePins);
    digSettings previousSetup = setup.GetEntrySetup();

    if( (entrySetup.converterClock != previousSetup.converterClock)
        || 
        (entrySetup.blockDecimation != previousSetup.blockDecimation))
        {
            return true;
        }
    
    return false;
}

void UpdateDigSettings(const PinML &measurePins, double bandwidth, DigitizerSetup &setup)
{
    // option here is always true because resync avoidance is not implemented
    bool useDefaultSetup = true;
    // std::cout<< "----------->  UpdateDigSettings with bandwidth " <<std::endl;
    if(useDefaultSetup)
    {
        digSettings newSettings = findCompatibleSetup(bandwidth, DEFAULT_SWEEP_BLOCK_ONE_DECI, DEFAULT_SWEEP_CONVERTER_CLK);
        setup.SetInfo(newSettings);
        return;
    }
    
}

void UpdateDigSettings(const PinML &measurePins, const digSettings &settings, DigitizerSetup &setup)
{
    // std::cout<< "----------->  UpdateDigSettings with settings " <<std::endl;
    setup.SetInfo(settings);

}
// constexpr std::array<std::array<double, 7>, 1> CdmaMeasureBandwidths = 
// {{
//     /*meas type*/
//     /* Power      */ {{ 1.2288e6 ,1.92e6 ,3.84e6 ,7.68e6 ,11.52e6 ,15.36e6 , 30.72e6 }}
// }};

// constexpr auto  BluetoothSampleRateTable = SampleRateTable<double, 1, 7>(CdmaMeasureBandwidths);



constexpr std::array<digSettings, 10> LteDigSettings = 
{{
    { 1.92e6   , 1966.08e6 , 1024, false  },
    { 3.84e6   , 1966.08e6 , 512 , false  },
    { 7.68e6   , 1966.08e6 , 256 , false  },
    { 15.36e6  , 1966.08e6 , 128 , false  },
    { 30.72e6  , 1966.08e6 , 64  , false  },
    { 61.44e6  , 1966.08e6 , 32  , false  },
    { 122.88e6 , 1966.08e6 , 16  , false  },
    { 245.76e6 , 1966.08e6 , 8   , false  },
    { 491.52e6 , 1966.08e6 , 4   , false  },
    { 983.04e6 , 1966.08e6 , 2   , false  }

}};

constexpr std::array<digSettings, 10> Nr5gDigSettings = 
{{
    { 1.92e6   , 1966.08e6 , 1024, false  },
    { 3.84e6   , 1966.08e6 , 512 , false  },
    { 7.68e6   , 1966.08e6 , 256 , false  },
    { 15.36e6  , 1966.08e6 , 128 , false  },
    { 30.72e6  , 1966.08e6 , 64  , false  },
    { 61.44e6  , 1966.08e6 , 32  , false  },
    { 122.88e6 , 1966.08e6 , 16  , false  },
    { 245.76e6 , 1966.08e6 , 8   , false  },
    { 491.52e6 , 1966.08e6 , 4   , false  },
    { 983.04e6 , 1966.08e6 , 2   , false  }

}};

constexpr std::array<digSettings, 8> WlanDigSettings = 
{{
    { 10.625e6   , 2040e6 , 192 , false },
    { 21.25e6    , 2040e6 , 96 , false  },
    { 42.5e6     , 2040e6 , 48  , false },
    { 85e6       , 2040e6 , 24 , false  },
    { 170e6      , 2040e6 , 12 , false  },
    { 340e6      , 2040e6 , 6  , false  },
    { 680e6      , 2040e6 , 3  , false  },
    { 960e6      , 1920e6 , 2  , false  }
}};

constexpr std::array<digSettings, 10> BluetoothDigSettings = 
{{
    { 1e6  , 2048e6 , 2048 , false },
    { 2e6  , 2048e6 , 1028 , false },
    { 4e6  , 2048e6 , 512  , false },
    { 8e6  , 2048e6 , 256  , false },
    { 16e6 , 2048e6 , 128  , false },
    { 32e6 , 2048e6 , 64   , false },
    { 64e6 , 2048e6 , 32   , false },
    { 128e6, 2048e6 , 16   , false },
    { 256e6, 2048e6 , 8    , false },
    { 512e6, 2048e6 , 4    , false }
}};



constexpr std::array<digSettings, 7> CdmaDigSettings = 
{{
    { 1.2288e6  , 2048e6 , 2048 , false },
    { 2e6  , 2048e6 , 1028 , false  },
    { 4e6  , 2048e6 , 512  , false },
    { 8e6  , 2048e6 , 256  , false },
    { 16e6 , 2048e6 , 128  , false  },
    { 32e6 , 2048e6 , 64   , false },
    { 64e6 , 2048e6 , 32   , false },
}};

template<class T>
digSettings GetDigSettings(double sampleRate, const T &digSettingsArray, unsigned measureType)
{
    if (measureType == 0)
    {// find the diggitizer settings line with the exact sample rate searched for
        auto iter = std::find_if(digSettingsArray.begin(), digSettingsArray.end(), [&sampleRate]( decltype(*digSettingsArray.begin()) &digSetting) {
        return digSetting.sampleRate == sampleRate;
        });

    if(iter != digSettingsArray.end()) // found sample rate that matches: return the digSettings row from the table for that sample  
    {
        return (*iter);
    }
    }else
    {
        int intIter = 0;
        auto iter2 = digSettingsArray.begin();
        if (measureType != 0) // power measurement requested on a higher BW then the BW of the waveform sourced ! ! !
        {
            for (intIter = 0; intIter < digSettingsArray.size(); intIter++)
            {
                if (digSettingsArray[intIter].sampleRate >= sampleRate)
                {
                    // std::cout << "Sample Rate found: " << digSettingsArray[intIter].sampleRate << std::endl;
                    break;
                }
                iter2++;
            }
        }

        if (sampleRate <= digSettingsArray[intIter].sampleRate) // found an iteration: return the digSettings row from the table for that iteration iter ! ! !
        {
            return (*iter2);
        }
    }

    // std::cout<< "-----------> no dig settings was choosen"  <<std::endl;
    return {0, 0, 0};
}



// this only will be used for power measurements
// if we can't find a good sample rate in the table we
// will try to use 1.25 times bandwidth
digSettings GetWDSPModulationCaptureSettings(RfModulation::InfoType type, double bandwidth, unsigned measureType)
{
    auto settings = digSettings();
    auto msrType = unsigned(0); // 0 should be power in tables

    switch (type)
    {
    case RfModulation::InfoType::WLAN:
    {
        if (measureType != 0)
        {
            settings = GetDigSettings(bandwidth, WlanDigSettings, measureType);
        }else{
            settings = GetDigSettings(WlanSampleRateTable.at_least(bandwidth, measureType), WlanDigSettings, measureType);
        }
        break;
    }

    case RfModulation::InfoType::LTE :
    {
        if (measureType != 0)
        {
            settings = GetDigSettings(bandwidth, LteDigSettings, measureType);
            // std::cout<< "------------> GetWDSPModulationCaptureSettings:LTE : bandwidth : "<< bandwidth  <<std::endl;
            // std::cout<< "------------> GetWDSPModulationCaptureSettings:LTE : sampleRate: "<< settings.sampleRate  <<std::endl;
        }else{
            settings = GetDigSettings(LteSampleRateTable.at_least(bandwidth, measureType), LteDigSettings, measureType);
        }
        break;
    }

    case RfModulation::InfoType::NR5G :
    {
        if (measureType != 0)
        {
            settings = GetDigSettings(bandwidth, Nr5gDigSettings, measureType);
            // std::cout<< "------------> GetWDSPModulationCaptureSettings:NR5G : bandwidth : "<< bandwidth  <<std::endl;
            // std::cout<< "------------> GetWDSPModulationCaptureSettings:NR5G : sampleRate: "<< settings.sampleRate  <<std::endl;
        }else{
            settings = GetDigSettings(Nr5gSampleRateTable.at_least(bandwidth, measureType), Nr5gDigSettings, measureType);
        }
        break;
    }

    case RfModulation::InfoType::BLUETOOTH :
    {
        if (measureType != 0)
        {
            settings = GetDigSettings(bandwidth, BluetoothDigSettings, measureType);
        }else{
            settings = GetDigSettings(BluetoothSampleRateTable.at_least(bandwidth, measureType), BluetoothDigSettings, measureType);
        }
        break;
    }
    
    // TODO CDMA and EDGE Rates
    
    default: // I don't think the default works ! ! ! TO DO : check
    {
        // std::cout<< "We are in default mode ! " <<std::endl;
        settings.sampleRate = ((bandwidth * 1.25) < DEFAULT_SWEEP_RATE) ? DEFAULT_SWEEP_RATE : bandwidth * 1.25;
        settings.converterClock = 0;
        settings.decimation = 0;
        settings.clockAutoSelect = true;
        break;
    }
    }

    return settings;
};



std::vector<std::pair<StringS, PinM>> BasicSweep::SetupSweepCalcs( const StringS &name, const PinML &measPins, const UnsignedS &samples, const UnsignedS &loops)
{
    std::vector<std::pair<StringS, PinM>> pinList;
    for(PinMLIter pinIter = measPins.Begin(); !pinIter.End(); ++pinIter)
    {
        
        StringS calcName = name;
        calcName +=  "_" + (*pinIter).GetText();
        pinList.push_back({calcName, (*pinIter)});

        #ifdef MDM_SWEEP_DEBUG
            std::cout << "CREATING CALC NAME: " << calcName << " PIN: " << (*pinIter).GetText() << std::endl;
        #endif
        PowerVsTimeCalc sweep(calcName, (*pinIter));
        
        sweep.SetCalcSamples(samples);
        sweep.SetNumCaptures(loops);
    }

    return pinList;
}

std::vector<std::pair<StringS, PinM>> BasicSweep::SetupSweepCalcs( const StringS &name, const PinML &measPins, const UnsignedS &samples, const FloatS sampleRate, const UnsignedS &loops, const std::map<std::string, double> &bandSetups)
{
    std::vector<std::pair<StringS, PinM>> pinList;
    for(PinMLIter pinIter = measPins.Begin(); !pinIter.End(); ++pinIter)
    {
        
        StringS calcName = name;
        calcName +=  "_" + (*pinIter).GetText();
        pinList.push_back({calcName, (*pinIter)});

        #ifdef MDM_SWEEP_DEBUG
            std::cout << "CREATING CALC NAME: " << calcName << " PIN: " << (*pinIter).GetText() << std::endl;
        #endif
        SpectrumCalc sweep(calcName, (*pinIter));
        
        sweep.ComplexSetup(samples, sampleRate, m_rbw, 0.0);
        sweep.SetNumCaptures(loops);

        for(auto &bandSetup : bandSetups)
        {
            sweep.SetupBandMeasure((bandSetup.first).c_str(), 0.0, bandSetup.second);
        }
    }

    return pinList;
}

template <typename CalcType>
void StartSweepCalcs(const std::vector<std::pair<StringS, PinM>> &calcsInfo)
{
    for(auto &calcInfo : calcsInfo)
    {
        CalcType calc(calcInfo.first, calcInfo.second);
        SWEEP_HARDWARE.StartCalcs(calc, RF_DATA_RAW, UTL_VOID);
    }
}


double DigFilterFreq(const FILT_COMBO combo)
{
    if(combo == FILT_17)
        return(900e6);  
        
    if(combo == FILT_9)
        return(900e6);
    
    if(combo == FILT_10)
        return(900e6);
    
    return(2.4e9);
}
double IfFilterFreq(const FILT_COMBO combo)
{
    if(combo == FILT_17)
        return(50e6);  
        
    if(combo == FILT_9)
        return(1000e6);
    
    if(combo == FILT_10)
        return(1000e6);
    
    return(1e9);


}
double DiplexerFilterFreq(const FILT_COMBO combo)
{
    if(combo == FILT_17)
        return(7e6); 
        
    if(combo == FILT_9)
        return(400e6);
    
    if(combo == FILT_10)
        return(800e6);
    

    return(3200e6);

}

double FilterComboCenter(const FILT_COMBO combo)
{
    if(combo == FILT_17)
        return(4e6);
        
    if(combo == FILT_9)
        return(210e6);
    
    if(combo == FILT_10)
        return(425e6);
    
    return(1800e6);    //Filter combo 13. Questionable if we will use this, but include for now. 



}

double FilterComboBandwidth(const FILT_COMBO combo)
{
    if(combo == FILT_17)
        return(7e6);
        
    if(combo == FILT_9)
        return(360e6);
    
    if(combo == FILT_10)
        return(790e6);
    
    return(1200e6);    //Filter combo 13. Questionable if we will use this, but include for now. 
}

FILT_COMBO FilterComboSelection(double frequency)
{
        if(frequency<600e6)
            return(FILT_17);
        if(frequency<1.2e9)
            return(FILT_9);
        if(frequency<4.8e9)
            return(FILT_10);
        return(FILT_10);
}

double FilterComboMinFreq(FILT_COMBO combo)
{
    if(combo == FILT_17)
        return 10e6;
    if(combo == FILT_9)
        return 590e6; // covering corner case of 600 with non zero bw
    if(combo == FILT_10)
        return 1.190e9; // same as above instead of 1.2

    return 4.8e9; // FILT_13 min
}

// really only applys for FILT_17
double FilterComboMaxFreq(FILT_COMBO combo)
{
    if(combo == FILT_17)
        return 604e6; // extended to cover 599.9.. capture with 7MHz bw
    
    return 8.51e9;
}

RF_FILTER_TYPE RfFilterSelect(FILT_COMBO combo)
{
    if(combo == FILT_13)
        return RF_FILTER_HIGH_PASS;

    return RF_FILTER_LOW_PASS;
}


//For a given discriminator group, what is the minimum 
//rf center frequency required to select that group by the 
//red dragon driver
double DiscriminatorGroupMinCenter(const DISC_GROUP discGroup)
{
    if(discGroup == DISC_BYPASS)
        return(10e6);
    if(discGroup == DISC_1P6)
        return(2e9); 
    if(discGroup == DISC_3P2)
        return(4e9);
    
    return(6e9);
}

// returns the max center freq that cal covers for the
// requested discriminator
double DiscriminatorGroupMaxCenter(const DISC_GROUP discGroup)
{
    if(discGroup == DISC_BYPASS)
        return(2e9);
    if(discGroup == DISC_1P6)
        return(4e9); 
    if(discGroup == DISC_3P2)
        return(6e9);
    
    return(8.5e9);
}

DISC_GROUP DiscriminatorGroup(const double frequency)
{
        DISC_GROUP zGroup = DISC_BYPASS;
        if(frequency>=2e9)     //1.6e9)
            zGroup = DISC_1P6;    //1.6GHz high pass
        if(frequency>=4e9)    //3.2e9)   //4e9)  //3.2e9)
            zGroup = DISC_3P2;
        if(frequency>=6e9)     //4.5e9)
            zGroup = DISC_4P4;
            
        return(zGroup);
}

bool isDiscriminatorValid(const SweepPoint &point, DISC_GROUP discrim)
{
    auto freq = point.GetMeasureFreq();

    // get start and stop of discriminator
    auto discStart = DiscriminatorGroupMinCenter(discrim);
    auto discStop = DiscriminatorGroupMaxCenter(discrim);

    return ( ( discStart <= freq ) && ( discStop >= freq ) ) ? true : false;
}

// compute the lowest occupied bandwidth edge of two combined signals
double computeStartFreq(double centerA, double bandwidthA, double centerB, double bandwidthB)
{
    auto startA = centerA - bandwidthA/2.0;
    auto startB = centerB - bandwidthB/2.0;

    return ( startA < startB ) ? startA : startB;
}

// compute the highest occupied bandwidth edge of two combined signals
double computeStopFreq(double centerA, double bandwidthA, double centerB, double bandwidthB)
{
    auto stopA = centerA + bandwidthA/2.0;
    auto stopB = centerB + bandwidthB/2.0;

    return ( stopA > stopB ) ? stopA : stopB;
}

// compute the total continuous spectrum required to capture two combined signals simultaneously
double computeBandwidth(double centerA, double bandwidthA, double centerB, double bandwidthB)
{
    auto newStart = computeStartFreq(centerA, bandwidthA, centerB, bandwidthB);
    auto newStop = computeStopFreq(centerA, bandwidthA, centerB, bandwidthB);
    return ( newStop - newStart );
}

// compute the rf center frequency of the spectrum required to capture two signals
double computeCenterFreq(double centerA, double bandwidthA, double centerB, double bandwidthB)
{
    auto newStart = computeStartFreq(centerA, bandwidthA, centerB, bandwidthB);
    auto newStop = computeStopFreq(centerA, bandwidthA, centerB, bandwidthB);
    
    return  (newStop + newStart)/2.0;
}



bool isFilterComboValid(double centerFreqA, double bandwidthA, double centerFreqB, double bandwidthB, FILT_COMBO combo)
{
    auto fcBw = FilterComboBandwidth(combo);
    auto requiredBw = computeBandwidth(centerFreqA, bandwidthA, centerFreqB, bandwidthB);

    if(requiredBw > fcBw)
        return false;

    auto requiredStartFreq = computeStartFreq(centerFreqA, bandwidthA, centerFreqB, bandwidthB);
    auto fcMinFreq = FilterComboMinFreq(combo);

    if(requiredStartFreq < fcMinFreq)
        return false;

    auto requiredStopFreq = computeStopFreq(centerFreqA, bandwidthA, centerFreqB, bandwidthB);
    auto fcMaxFreq = FilterComboMaxFreq(combo);

    if(requiredStopFreq > fcMaxFreq)
        return false;

    return true;
}

bool fitsInGroup(const SweepPoint &point, double pointBandwidth, const SweepGroup &group)
{
    bool includeInDiscGroup = isDiscriminatorValid(point, group.m_discriminatorGroup);
    bool includeInFiltGroup = isFilterComboValid(group.m_centerFrequency, 
                                                group.m_bandwidth, 
                                                point.GetMeasureFreq(), 
                                                pointBandwidth, 
                                                group.m_filter);

    return includeInDiscGroup && includeInFiltGroup;
}

void UpdateGroupFreqAndBw(const SweepPoint &point, double pointBandwidth, SweepGroup &group)
{
    auto oldBandwidth = group.m_bandwidth;
    auto oldCenter = group.m_centerFrequency;
    group.m_bandwidth = computeBandwidth(oldCenter, oldBandwidth, point.GetMeasureFreq(), pointBandwidth);
    group.m_centerFrequency = computeCenterFreq(oldCenter, oldBandwidth, point.GetMeasureFreq(), pointBandwidth);
}

void InitializeGroup(const SweepPoint &point, double pointBandwidth, SweepGroup &group)
{
    group.m_centerFrequency = point.GetMeasureFreq();
    group.m_discriminatorGroup = DiscriminatorGroup(group.m_centerFrequency);
    group.m_filter = FilterComboSelection(group.m_centerFrequency);
    group.m_loOffset = FilterComboCenter(group.m_filter);
    group.m_bandwidth = pointBandwidth;
}

// this function will return an iterator to the last value in the 
// range that evaluates to true using the unary predicate, as well as a flag
// indicating if the iterator is valid. Similar to std::find_if_not but instead 
// of returning the first non valid iterator it returns the last valid iterator
// this makes it easier to use inside a loop
template<class Iter, class UnaryPredicate>
std::pair<Iter, bool> find_last_of(Iter first, Iter last, const UnaryPredicate& value)
{
    bool anyValidElements = false;

    // if first element doesn't match we return false
    // otherwise we have at least one element in the set/group
    if(!value(*first))
    {
        return {last, anyValidElements};
    }

    Iter result = first;
    for(Iter it = std::next(first, 1); it != last; ++it)
    {
        // this is the first element that doesn't match
        // return previous element as the end of the set/group
        if(!value(*it))
        {
            anyValidElements = true;
            return {result, anyValidElements};
        }
        result = it;
    }

    // if we reach the end and we haven't found any elements that don't match
    // then they are all part of the set/group
    anyValidElements = true;
    return {result, anyValidElements};
}

std::vector<SweepGroup> CalculateSweepBands(const std::vector<SweepPoint> &points, bool bandwidth, bool sort)
{
    std::vector<SweepPoint> localPoints(points);
    if(sort)
    {
        std::sort(localPoints.begin(), localPoints.end());
    }
    
    std::vector<SweepGroup> finalGroups;
    
    SweepGroup grp;

    auto wasAddedToGroup = [&grp, &bandwidth](SweepPoint &point)
    {
        bool doesItFit = fitsInGroup(point, bandwidth, grp);
        if(doesItFit)
        {
            UpdateGroupFreqAndBw(point, bandwidth, grp);
            grp.m_points.push_back(point);
            return true;
        }
        return false;
    };

    for(std::vector<SweepPoint>::iterator it = localPoints.begin(); it != localPoints.end(); ++it)
    {
        
        InitializeGroup(*it, bandwidth, grp);
        // adds points to the group until it reaches end of the range or
        // until the next point cannot be put in the same group
        // returns whether a group was created and an iterator to 
        // the last point put in the group
        auto updateInfo = find_last_of(it, localPoints.end(), wasAddedToGroup);
        
        // if false this means the current point was not valid and no group was created 
        if(updateInfo.second)
        {
            finalGroups.push_back(grp);
            grp = SweepGroup();

            // move current point in loop to the last one added to the group
            it = updateInfo.first;
        }
        else
        {
            UTL_ErrorValueList errInfo = {{"Frequency", FloatS((*it).GetMeasureFreq())} };
            UTL_ReportError(UTL_ERR_GENERIC_WARNING,"RfPowerSweep grouping Error: Measure Point does not have a valid setup for current hardware. Not adding to sweep", NO_SITES,
                    errInfo, __FILE__, __LINE__);
        }

    }

    #ifdef MDM_SWEEP_DEBUG
    std::cout << " NEW GROUP METHOD" << std::endl;
        for(size_t w = 0; w < finalGroups.size(); ++w)
        {
            std::cout << "GROUP [" << w << "]:";
            std::cout << " FILT: " << finalGroups[w].m_filter;
            std::cout << " DISC: " << finalGroups[w].m_discriminatorGroup;
            std::cout << " CENTER = " << finalGroups[w].m_centerFrequency/1e6;
            std::cout << " LO OFFSET = " << finalGroups[w].m_loOffset/1e6;
            std::cout << std::endl;

            for(auto &point : finalGroups[w].m_points)
                std::cout << point.GetMeasureFreq() << std::endl;
                
        }
    #endif


    return(finalGroups);
}

uint64_t computeIfPointsMatch(uint64_t pointHash, const std::vector<SweepPoint> &points)
{
    Profiler p(__PRETTY_FUNCTION__);
    return boost::hash_range(points.begin(), points.end());
}

// std::vector<SweepGroup> CalculateSweepBands(const std::vector<SweepPoint> &points, bool sort)
// {
//     std::vector<SweepPoint> sortedPoints(points);
//     std::sort(sortedPoints.begin(), sortedPoints.end(),
//     [](const SweepPoint &a, const SweepPoint &b) { return a.GetMeasureFreq() < b.GetMeasureFreq();});
    
//     std::vector<SweepGroup> finalGroups;
    
//     std::map< DISC_GROUP, std::vector<SweepPoint> > discriminatorGroups;
    
//     for(size_t i = 0;i<sortedPoints.size();++i)
//     {   
//         discriminatorGroups[DiscriminatorGroup(sortedPoints[i].GetMeasureFreq())].push_back(sortedPoints[i]);
//     }

//     std::map< DISC_GROUP, std::vector<SweepPoint> >::iterator mit;
//     for(mit = discriminatorGroups.begin();mit!=discriminatorGroups.end(); ++mit)
//     {
//      //   printf("Discriminator group = %i\n", mit->first);
//         FILT_COMBO comboToUse = FILT_9;
//         double bandwidthAvailable = 0;
//        // std::vector<double> centerFrequencies;
//         SweepGroup grp;
//         grp.m_bandwidth = 0;
//         double bandwidthUsed = 0;
//         double fstart = 0;
//         bool groupStarted = false;
//         for(size_t x = 0;x<mit->second.size();++x)
//         {
           
             
//             if(x==0 || !(bandwidthUsed>0))    //Use the lowest frequency in the list (they are sorted at this point) to determine the proper diplexer/filter combo
//             {   
//                    comboToUse = FilterComboSelection(mit->second[x].GetMeasureFreq());
//                    bandwidthAvailable = FilterComboBandwidth(comboToUse);
//                    bandwidthUsed = 1; //1Hz //needs to be modified for modulated signal. This is all just for cw at this point
                
//                    grp.m_centerFrequency = mit->second[x].GetMeasureFreq();
//                    grp.m_filter = comboToUse;
//                    grp.m_discriminatorGroup = mit->first;
//                    if(grp.m_points.size())
//                    {
//                     fstart = grp.m_points[grp.m_points.size()-1].GetMeasureFreq();
                   
//                    }
//                    else
//                    {
//                     fstart = mit->second[0].GetMeasureFreq();
//                    }

//                    grp.m_points.push_back(mit->second[x]);
      
//                    groupStarted  = true;
//             }
//             else
//             {
//                 bandwidthUsed = mit->second[x].GetMeasureFreq()-fstart;
//                 if(bandwidthUsed>bandwidthAvailable)        //break it off and start a new one
//                 {
                
//                    grp.m_centerFrequency = grp.m_points[0].GetMeasureFreq()+ ((grp.m_points[grp.m_points.size()-1].GetMeasureFreq() - grp.m_points[0].GetMeasureFreq())/2);
//                    grp.m_loOffset = FilterComboCenter(comboToUse); 
//                    finalGroups.push_back(grp);
//                    groupStarted = true;
//                    grp.m_points.clear();
//                    bandwidthUsed = 0;
                   
                 
//                 } 
//                 grp.m_points.push_back(mit->second[x]);
                
       
//             }
            
//           //   printf("        %f %i\n", mit->second[x]/1e6, comboToUse);
//             //continue until exceed bandwidth
            
        
//         }
//         if(groupStarted)
//         {
        
//             grp.m_centerFrequency = grp.m_points[0].GetMeasureFreq()+ ((grp.m_points[grp.m_points.size()-1].GetMeasureFreq() - grp.m_points[0].GetMeasureFreq())/2);   
//             grp.m_loOffset = FilterComboCenter(comboToUse); 
//             finalGroups.push_back(grp);    
//             grp.m_points.clear();
//         }
        
        

//     }
    
//     #ifdef MDM_SWEEP_DEBUG
//         for(size_t w = 0; w < finalGroups.size(); ++w)
//         {
//             std::cout << "GROUP [" << w << "]:";
//             std::cout << " FILT: " << finalGroups[w].m_filter;
//             std::cout << " DISC: " << finalGroups[w].m_discriminatorGroup;
//             std::cout << " CENTER = " << finalGroups[w].m_centerFrequency/1e6;
//             std::cout << " LO OFFSET = " << finalGroups[w].m_loOffset/1e6;
//             std::cout << std::endl;

//             for(auto &point : finalGroups[w].m_points)
//                 std::cout << point.GetMeasureFreq() << std::endl;
                
//         }
//     #endif


//     return(finalGroups);
// }

void BasicSweep::SetupBandMeasure(const StringS &MeasureTag, const FloatS &Bandwidth)
{
    m_bandPowerSetups[static_cast<std::string>(MeasureTag)] = static_cast<double>(Bandwidth);
}


void BasicSweep::AddMeasurePoint(   const StringS &pointId, 
                        // const PinM &measurePin, 
                        const FloatM &sourceLevel, 
                        const FloatM &measureLevel, 
                        const FloatS &sourceFrequency, 
                        const FloatS &measureFrequency, 
                        const FloatS &duration,
                        const UnsignedS &utpAverages )
{
    AddMeasurePoint(pointId,
                    0,
                    sourceLevel, 
                    measureLevel,
                    sourceFrequency,
                    measureFrequency,
                    duration,
                    utpAverages);
}

void BasicSweep::AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatM    &sourceLevel, 
                            const FloatM    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &utpAverages  )
{
    m_settingsChanged = true;

    SweepPoint point(static_cast<std::string>(pointId)); 
    point.SetSourceLevel(sourceLevel);
    point.SetMeasureLevel(measureLevel);
    point.SetMeasureFreq(measureFrequency);
    point.SetSourceFreq(sourceFrequency);
    point.SetDuration(duration);
    point.SetAverages(utpAverages);
    point.SetOptimizationCluster(userGroup);

    m_pointList.AddPoint(point);
}


void BasicSweep::SetTriggerMode(const MeasureTriggerMode mode)
{
    // we force the user to use the same trigger for source and measure, cannot use envelope trig until that is changed
    if(mode != MeasureTriggerMode::TRIGGER_BUS && mode != MeasureTriggerMode::TRIGGER_SOFTWARE )
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,"RfPowerSweep Trigger Mode: The requested trigger mode is not supported. Trigger type will be set to TRIGGER_SOFTWARE.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    }

    m_usingTrigger = (mode == MeasureTriggerMode::TRIGGER_BUS) ? true : false;
}


void BasicSweep::Prepare()
{
    if(m_pointList.size() < 1)
    {
         UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "No Points in the sweep. Nothing to execute", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("RfPowerSweep::Prepare"),
                          __FILE__, __LINE__);
        return;
    }

    #ifdef MDM_SWEEP_DEBUG
        for(auto &point : m_pointList.points)
        {
            std::cout << "SWEEP POINT: " << point.GetPointId();
            std::cout << " SRC: FREQ = " << point.GetSourceFreq() << " LVL = " << point.GetSourceLevel();
            std::cout << " MSR: FREQ = " << point.GetMeasureFreq() << " LVL = " << point.GetMeasureLevel();
            std::cout << std::endl;
        }
    #endif

    

    // always need to do this whether settings have changed or not
    // because delays are global, not a setting in the sweep
    // need to track so we can restore the state in cleanup
    m_userDelaysEnabled = TIME.GetSystemDelaysState();
    TIME.EnableSystemDelays();

    auto newHash = computeIfPointsMatch(m_pointsHash, m_pointList.points);

    if((newHash == m_pointsHash) && !m_switchSort && (m_sites >= ActiveSites))
    {
        m_settingsChanged = false;
    }
    else 
    {
        m_settingsChanged = true;
    }
    

    LTXC::Cosmos::CpuTickTime hashTime;
        
    auto maxSpectrumBw = double(0);     // should be double
    if(m_usingSpectrum)
    {
        auto maxBandwidthIter = std::max_element(m_bandPowerSetups.begin(), m_bandPowerSetups.end(),
            [](const std::pair<std::string, double> &a, const std::pair<std::string, double> &b){
                return a.second < b.second;
            });

        if(maxBandwidthIter == m_bandPowerSetups.end())
        {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                        "The calculation mode is spectrum but there is no band power measurement set", 
                        m_measurePins, 
                        NO_SITES, 
                        StringS("RfPowerSweep::Prepare"),
                        __FILE__, __LINE__);

            return;
        }
        // std::cout<< " iterations: maxBandwidthIter->second " << maxBandwidthIter->second  << std::endl;

        maxSpectrumBw = maxBandwidthIter->second;
    }

    // std::cout<< "maxSpectrumBw " << maxSpectrumBw  << std::endl;

    if(m_usingWaveInfo)
    {
        RfModulation::RfWaveformInfo info(m_waveInfo.c_str());

        const auto modBw = info.GetBandwidth()[*ActiveSites.Begin()];
        const auto requiredBandwidth = (maxSpectrumBw > modBw) ? maxSpectrumBw : modBw;
        // std::cout<< "requieredBandwidth: "<< requiredBandwidth << std::endl;
        // std::cout<< " modBw " << modBw <<std::endl;
        unsigned msrType = 0;
        if ( maxSpectrumBw > modBw )  // a measurement of a higher BW then the BW of the waveform loaded is requiered
        {
            msrType = 1;
        }
        auto modulatedSettings = GetWDSPModulationCaptureSettings(info.GetWaveformInfo(0), requiredBandwidth, msrType);


        UpdateDigSettings(m_measurePins, modulatedSettings, m_clockSetup);
    }
    else
    {
        const double requiredBandwidth = (maxSpectrumBw > DEFAULT_SWEEP_RATE) ? maxSpectrumBw : DEFAULT_SWEEP_RATE;
        
        UpdateDigSettings(m_measurePins, requiredBandwidth, m_clockSetup);

    }


    if(m_settingsChanged)
    {
        m_duration       = m_pointList.points.at(0).GetDuration();
        m_utpAverages = m_pointList.points.at(0).GetAverages();

        // check that all durations and utp averages are the same 
        for(auto &point : m_pointList.points)
        {
            if(point.GetDuration() != m_duration)
            {
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "RfPowerSweep::Prepare Durations for all captures in sweep must be the same.", 
                          m_measurePins,
                          NO_SITES, 
                          "Sweep capture duration",
                          FloatS(m_duration),
                          "Sweep point with differing duration",
                          StringS(point.GetPointId().c_str()),
                          __FILE__, __LINE__);
            }

            if(point.GetAverages() != m_utpAverages)
            {
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "RfPowerSweep::Dynamic Range Enhancement utp averages for all captures in sweep must be the same.", 
                          m_measurePins, 
                          NO_SITES,
                          "Sweep capture averages",
                          FloatS(m_utpAverages),
                          "Sweep point with differing averages",
                          StringS(point.GetPointId().c_str()),
                          __FILE__, __LINE__);
            }
        }
        m_samples     = MATH.Round(m_clockSetup.GetInfo().sampleRate*m_duration);
        
        
        m_groups = CalculateSweepBands(m_pointList.points, m_clockSetup.GetInfo().sampleRate , m_sortPoints);
        m_groupMap.clear();
        auto captureNum = unsigned(0);

        // need mapping from point id to actual position in sweep
        // to be able to find the right result
        for(size_t groupNum = 0; groupNum < m_groups.size(); ++groupNum)
        {
            for(auto &point : m_groups[groupNum].m_points)
            {
                m_groupMap.insert({point.GetPointId(), { captureNum, groupNum }});
                ++captureNum;
            }
        }

        m_loops = m_pointList.size();
    }

    if(m_groupMap.size() != m_pointList.size())
    {
         UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Sweep Setup contains invalid points. Unable to create grouping for hardware. May need to call ClearMeasurePoints() to remove invalid points", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("RfPowerSweep::Prepare"),
                          __FILE__, __LINE__);

        m_groups.clear();
        m_groupMap.clear();
        m_currentGroupIter = m_groups.end();
        return;
    }



    // find max measure level
    // find start frequency
    m_currentPointIter = (*m_groups.begin()).m_points.begin();
    m_currentGroupIter = m_groups.begin();

    FloatS sourceStartFreq = (*m_currentPointIter).GetSourceFreq();
    FloatM sourceStartLevel = (*m_currentPointIter).GetSourceLevel();

    if(m_usingWaveInfo)
    {
        RfModulation::RfWaveformInfo wave(m_waveInfo.c_str());
        if(m_usingTrigger)
            SWEEP_HARDWARE.SourceWaveform(m_sourcePin, sourceStartFreq, sourceStartLevel, wave, false, m_trigger, m_utpAverages);
        else
        {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Sweep with internal trigger cannot be used with modulated source. Internal trigger works for digitizer only, so cannot be used with untriggered source.", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("RfPowerSweep::Prepare"),
                          __FILE__, __LINE__);
        }
    }

    if(true)
    {
        RF.DefineSetup(m_sweepName.c_str(), m_measurePins, RF_MEASURE);
        RF.ResolveSetup(m_sweepName.c_str());
    }
    
    RF.SelectSetup(m_sweepName.c_str());

    // needs to be in between select setup and prepare
    // for some reason prepare seems to blow away all the pins
    // except the last on in a PinML setup
    m_digitizerPins  = DemodRFSetupManager->GetDIGPins();  

    if(m_settingsChanged) { m_calFactorsLoaded = false; }
    PrepareGroup(*m_currentGroupIter, PREPARE_TYPE::FULL);
    RF.SetTimeout(m_duration * m_utpAverages * 4); // safety factor of 4 shouldn't be too bad?

    if(m_usingSpectrum)
    {
        m_measureCalcs = SetupSweepCalcs(m_sweepName.c_str(), m_measurePins, m_samples, m_clockSetup.GetInfo().sampleRate, m_loops, m_bandPowerSetups);
        // std::cout<<"-----------> in m_usingSpectrum ! "  <<std::endl;
    }
    else
    {
        m_measureCalcs = SetupSweepCalcs(m_sweepName.c_str(), m_measurePins, m_samples, m_loops);
    }


    m_pointsHash = newHash;
    m_settingsChanged = false;
    m_switchSort = false;
    m_sites += ActiveSites;
}

StringS BasicSweep::GetNextPoint()
{
    if(m_currentGroupIter == m_groups.end())
    {
        return UTL_VOID;
    }

    std::string nextPoint = (*m_currentPointIter).GetPointId();
    return nextPoint.c_str();
}

void BasicSweep::ReadMeasurePoints(StringS1D& tags) const
{
    // TODO would be nice to have some warning here for if someone trys to use this before
    // prepare is called (meaning the order of the points might be wrong because it hasn't been sorted yet)
    // would probably need an extra flag for this , m_measuresettings changed is computed inside prepare so that's not an option

    if(tags.GetSize() < m_pointList.points.size() )
    {
        tags.Resize(m_pointList.points.size());
    }

    //    groupMap data layout: < point id   ,       <captureNum, groupNum>   
    using pointInfo = std::pair<std::string, std::pair<unsigned, unsigned>>;
    
    std::for_each(m_groupMap.begin(), m_groupMap.end(), [&tags] (const pointInfo &info) {
        // indexing by capture num from groupMap
        tags[info.second.first] = info.first.c_str();
    });
}

void BasicSweep::StartNextPoint(const FloatS &wait)
{
    
    if(m_currentGroupIter == m_groups.end())
    {
        #ifdef MDM_SWEEP_DEBUG
            std::cout << "END OF SWEEP" << std::endl;
        #endif

        return;
    }

    const SweepPoint &point = (*m_currentPointIter);
    SweepGroup &group = (*m_currentGroupIter);

    if(m_currentPointIter == group.m_points.begin())
    {
        if(m_currentGroupIter != m_groups.begin())
         {
            PrepareGroup(group, PREPARE_TYPE::RF_ONLY);
        }

        #ifdef MDM_SWEEP_DEBUG
            std::cout << "START # " << point.GetPointId();
            std::cout << " SRC: FREQ = " << point.GetSourceFreq() << " LVL = " << point.GetSourceLevel();
            std::cout << " MSR: FREQ = " << point.GetMeasureFreq() << " LVL = " << point.GetMeasureLevel();
            std::cout << " DDC FREQ = "<< group.m_loOffset - (group.m_centerFrequency - point.GetMeasureFreq());
            std::cout << std::endl;
        #endif
        
        

        auto ddc = group.m_loOffset + (group.m_centerFrequency - point.GetMeasureFreq());
        RF.SetDigitizerLOFrequency(m_measurePins, ddc);


        if(m_usingWaveInfo)
        {
            SWEEP_HARDWARE.StartSource();
        }
        else
        {
            SWEEP_HARDWARE.SourceCw(m_sourcePin, point.GetSourceLevel(), point.GetSourceFreq());
        }
        // use the queue so we don't wait for system delays
        TIME.QueueDelay("RfSweepSourceDelay", wait);
        TIME.Wait("RfSweepSourceDelay");

        
        if((m_currentGroupIter == m_groups.begin()))
        {
            RF.StartMeasure(m_measurePins);
        }
        else 
        {
            DemodRFPropertyManager->WriteProperty(UTL_RF_PR_WAIT, UTL_RF_PR_WAIT_STRUCT(UTL_RF_WAIT_FOR_THREADS));
            if(!m_usingTrigger) //This is for the TRIGGER_SOFTWARE
            {
                TIME.WaitForAllDelays();
                DemodDSPPropertyManager->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, m_digitizerPins, 1); 
            }
        }
        
        

        ++m_currentPointIter;
        // if we reach the end of the group
        // set iterators to start of the next group
        if(m_currentPointIter == (*m_currentGroupIter).m_points.end())
        {

            ++m_currentGroupIter;
            if(m_currentGroupIter != m_groups.end())
            {
                m_currentPointIter = (*m_currentGroupIter).m_points.begin();
            }
            else
            {
                // we have reached the end of the sweep
                // so we know all the calfactors have been loaded
                m_calFactorsLoaded = true;
            }
        }
        return;
    }

    #ifdef MDM_SWEEP_DEBUG
            std::cout << "START # " << point.GetPointId();
            std::cout << " SRC: FREQ = " << point.GetSourceFreq() << " LVL = " << point.GetSourceLevel();
            std::cout << " MSR: FREQ = " << point.GetMeasureFreq() << " LVL = " << point.GetMeasureLevel();
            std::cout << " DDC FREQ = "<< group.m_loOffset - (group.m_centerFrequency - point.GetMeasureFreq());
            std::cout << std::endl;
    #endif
    
    // switched to using RF setsource rather than VSA set source due to overhead concerns
    // the overhead is likely due to the ComputeSourceLevel in the VSA function, which is
    // basically a computation to deal with a modulated peak to average adjustment
    // when in average power mode. That is not needed here because 1. On red dragon this is 
    // taken care of already by the setpapr, and 2. This sweep only works on red dragon
    RF.SetSource(m_sourcePin, point.GetSourceLevel(), point.GetSourceFreq(), RF_PERFORMANCE_HIGH_SNR);
    //SWEEP_HARDWARE.SetSource(point.GetSourceLevel(), point.GetSourceFreq());
    TIME.QueueDelay("RfSweepSourceDelay", wait);
    
    auto ddc = group.m_loOffset + (group.m_centerFrequency - point.GetMeasureFreq());
    RF.SetDigitizerLOFrequency(m_measurePins, ddc);

    //TIME.Wait(wait);

    if(m_usingWaveInfo)
    {
        SWEEP_HARDWARE.StartSource();
    }
    
    TIME.Wait("RfSweepSourceDelay");
    DemodRFPropertyManager->WriteProperty(UTL_RF_PR_WAIT, UTL_RF_PR_WAIT_STRUCT(UTL_RF_WAIT_FOR_THREADS));

    if(!m_usingTrigger  )  //This is for the TRIGGER_SOFTWARE
    {
        TIME.WaitForAllDelays();
        DemodDSPPropertyManager->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, m_digitizerPins, 1); 
    }
    
    

    ++m_currentPointIter;
    // if we reach the end of the group
    // set iterators to start of the next group
    if(m_currentPointIter == (*m_currentGroupIter).m_points.end())
    {

        #ifdef MDM_SWEEP_DEBUG
            std::cout << "END OF GROUP. QUEUING CALC." << std::endl;
        #endif

        ++m_currentGroupIter;
        if(m_currentGroupIter != m_groups.end())
        {
            m_currentPointIter = (*m_currentGroupIter).m_points.begin();
        }
        else
        {
            // we have reached the end of the sweep
            // so we know all the calfactors have been loaded
            m_calFactorsLoaded = true;
        }
    }
    
}

void BasicSweep::StartCalcs()
{
    RF.Wait(m_measurePins);

    if(m_usingSpectrum)
    {
        StartSweepCalcs<SpectrumCalc>(m_measureCalcs);
    }
    else
    {
        StartSweepCalcs<PowerVsTimeCalc>(m_measureCalcs);
    }

    if(m_userDelaysEnabled == false)
    {
        TIME.DisableSystemDelays();
    }
    else
    {
        TIME.EnableSystemDelays();
    }

}


FloatM1D BasicSweep::GetPower(const StringS &pointId) const
{
    LTXC::Cosmos::CpuTickTime startTick;
    if(m_usingSpectrum)
    {
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Sweep is not using envelope for calculation.", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("GetPower"),
                          __FILE__, __LINE__);
    }
    if(m_groupMap.find(static_cast<std::string>(pointId)) == m_groupMap.end())
    {
        return FloatM1D(UTL_VOID);
    }
    auto captureInfo = m_groupMap.at(static_cast<std::string>(pointId));
    auto captureNum = captureInfo.first;
    auto captureGroup = captureInfo.second;
    
    auto calcInfo = m_measureCalcs; 

    FloatM1D result(calcInfo.size());
    FloatM1D ifCalfact, rfCalfact;

    auto doesPointMatch = [&pointId](const SweepPoint &a) { return a.GetPointId() == static_cast<std::string>(pointId); };
    auto pointIter = std::find_if( m_groups.at(captureGroup).m_points.begin(), 
                                   m_groups.at(captureGroup).m_points.end(), 
                                   doesPointMatch);
    
    const SweepPoint& point = (*pointIter);
    point.ReadIfCalfactor(ifCalfact);
    point.ReadRfCalfactor(rfCalfact);
    
    LTXC::Cosmos::CpuTickTime indexTick;
    for(int pinIndex = 0; pinIndex < calcInfo.size(); ++pinIndex)
    {
        #ifdef MDM_SWEEP_DEBUG
            std::cout << "READING POWER CALC: "<< calcInfo[pinIndex].first << " LOOP : " << captureNum << std::endl;
        #endif
        PowerVsTimeResults calc(calcInfo[pinIndex].first, calcInfo[pinIndex].second);
        result.SetValue(pinIndex, calc.GetAveragePower(captureNum));
    }
    #ifdef MDM_SWEEP_DEBUG
            std::cout << " RAW: " << result;
            std::cout << " IF CAL: " << ifCalfact;
            std::cout << " RF CAL: "<< rfCalfact;
            std::cout << std::endl;
    #endif
    result += ifCalfact + rfCalfact;

    LTXC::Cosmos::CpuTickTime stopTick;
    auto indexingTime = LTXC::Cosmos::SecondsValue(indexTick.time(startTick))*1000;
    auto resultsTime = LTXC::Cosmos::SecondsValue(stopTick.time(indexTick))*1000;
    // std::cout << " Indexing time = " << indexingTime << std::endl;
    // std::cout << " Results time = " << resultsTime << std::endl;
    return result;
    
}

void BasicSweep::ReadPower(const PinM &capturePin, StringS1D &powerTags, FloatM1D &powers) const
{
    LTXC::Cosmos::CpuTickTime startTick;
    if(m_usingSpectrum)
    {
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Sweep is not using envelope for calculation.", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("GetPower"),
                          __FILE__, __LINE__);
    }
    
    auto calcList = m_measureCalcs; 
    auto calcInfoIter =  std::find_if(calcList.begin(), calcList.end(), [&capturePin](const std::pair<StringS, PinM> entry) { return entry.second == capturePin;});

    auto pinIndex = std::distance(calcList.begin(), calcInfoIter);

    if(calcInfoIter == calcList.end())
    {
        return;
    }

    if(m_groupMap.size() != powers.GetSize())
    {
        return;
    }
    
    LTXC::Cosmos::CpuTickTime indexTick;

    PowerVsTimeResults results((*calcInfoIter).first, (*calcInfoIter).second);
    results.ReadAveragePower(powers);   
    powerTags.Resize(m_pointList.size());

    FloatM1D ifCalfact, rfCalfact;
    auto index = size_t(0);
    for(auto &group : m_groups)
    {
    
        for(auto &point : group.m_points)
        {
            point.ReadIfCalfactor(ifCalfact);
            point.ReadRfCalfactor(rfCalfact);
            powerTags[index] = point.GetPointId().c_str();
            auto pointPower = powers[index] + ifCalfact[pinIndex] + rfCalfact[pinIndex];
            powers.SetValue(index, pointPower);

            ++index;
        }
    }

    LTXC::Cosmos::CpuTickTime stopTick;
    auto indexingTime = LTXC::Cosmos::SecondsValue(indexTick.time(startTick))*1000;
    auto resultsTime = LTXC::Cosmos::SecondsValue(stopTick.time(indexTick))*1000;
    // std::cout << " Indexing time = " << indexingTime << std::endl;
    // std::cout << " Results time = " << resultsTime << std::endl;
    
}

FloatM1D BasicSweep::GetPower(const StringS &pointId, const StringS &bandTag) const
{
    if(!m_usingSpectrum)
    {
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Sweep is not using spectrum for calculation.", 
                          m_measurePins, 
                          NO_SITES, 
                          StringS("GetPower"),
                          __FILE__, __LINE__);
    }

    if(m_groupMap.find(static_cast<std::string>(pointId)) == m_groupMap.end())
    {
        return FloatM1D(UTL_VOID);
    }
    auto captureInfo = m_groupMap.at(static_cast<std::string>(pointId));
    auto captureNum = captureInfo.first;
    auto captureGroup = captureInfo.second;
    
    auto calcInfo = m_measureCalcs; 

    FloatM1D result(calcInfo.size());
    FloatM1D ifCalfact, rfCalfact;

    auto doesPointMatch = [&pointId](const SweepPoint &a) { return a.GetPointId() == static_cast<std::string>(pointId); };
    auto pointIter = std::find_if( m_groups.at(captureGroup).m_points.begin(), 
                                   m_groups.at(captureGroup).m_points.end(), 
                                   doesPointMatch);
    
    const SweepPoint& point = (*pointIter);
    point.ReadIfCalfactor(ifCalfact);
    point.ReadRfCalfactor(rfCalfact);
    
    
    for(int pinIndex = 0; pinIndex < calcInfo.size(); ++pinIndex)
    {
        #ifdef MDM_SWEEP_DEBUG
            std::cout << "READING POWER CALC: "<< calcInfo[pinIndex].first << " LOOP : " << captureNum << std::endl;
        #endif
        SpectrumResults calc(calcInfo[pinIndex].first, calcInfo[pinIndex].second);
        result.SetValue(pinIndex, calc.GetBandPower(bandTag, captureNum));
    }
    #ifdef MDM_SWEEP_DEBUG
            std::cout << " RAW: " << result;
            std::cout << " IF CAL: " << ifCalfact;
            std::cout << " RF CAL: "<< rfCalfact;
            std::cout << std::endl;
    #endif
    result += ifCalfact + rfCalfact;

    
    return result;
    
}


void pointsList::AddPoint(SweepPoint &point)
{
    auto location = index.find(point.GetPointId());
    if(location != index.end())
    {
        points[(*location).second] = std::move(point);
    }
    else
    {
        points.push_back(point);
        index.insert({point.GetPointId(), points.size()-1});
    }
}

void BasicSweep::PrepareGroup(SweepGroup &group, PREPARE_TYPE type)
{
    m_currentPointIter = (group.m_points).begin();
    const SweepPoint& firstPoint = (*m_currentPointIter);

    double centerFrequency = group.m_centerFrequency;
    double loOffset = group.m_loOffset;
    //unsigned loops = group.m_points.size();
    unsigned loops = m_loops;

    // TODO(lzakrajs) calculate during grouping assembly
    auto measureLevelMax = FloatS(-120.0);
    for(auto &point : m_pointList.points)
    {
        auto level = point.GetMeasureLevel();
        for(SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            if(level[*it] > measureLevelMax)
            {
                measureLevelMax = level[*it];
            }
        }
    }

    #ifdef MDM_SWEEP_DEBUG
        std::cout << "SWEEP PREPARE SETTINGS:" << std::endl;
        std::cout << "    SETUP NAME = " << m_sweepName << std::endl;
        std::cout << "    MEASURE PINS = " << m_measurePins.GetText() << std::endl;
        std::cout << "    SAMPLE RATE = " << m_clockSetup.GetInfo().sampleRate << std::endl;
        std::cout << "    CONVERTER CLK= " << m_clockSetup.GetInfo().converterClock << std::endl;
        std::cout << "    DECIMATION = " << m_clockSetup.GetInfo().decimation << std::endl;
        std::cout << "    PERIOD = " << m_duration << std::endl;
        std::cout << "    SAMPLES PER LOOP = " << m_samples << std::endl;
        std::cout << "    AVERAGES = " << m_utpAverages << std::endl;
        std::cout << "    MEASURE LEVEL = " << measureLevelMax << std::endl;
        std::cout << "    CENTER FREQ = " << centerFrequency << std::endl;
        std::cout << "    LO OFFSET = " << -loOffset << std::endl;
        std::cout << "    SWEEP SIZE = " << loops << std::endl;
    #endif
    
    if(type == PREPARE_TYPE::FULL)
    {
        if(m_clockSetup.GetInfo().clockAutoSelect)
        {
            RF.SetDigitizer(m_measurePins, m_clockSetup.GetInfo().sampleRate, m_samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), DigFilterFreq(group.m_filter), RF_HIGH_PRECISION, m_utpAverages, RF_AVERAGE_UTP, loops, MATH.Abs(loOffset), RF_LO_FREQUENCY, -loOffset, false, false);
        }
        else
        {
            RF.SetDigitizer(m_measurePins, m_clockSetup.GetInfo().converterClock, m_clockSetup.GetInfo().decimation, m_samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), DigFilterFreq(group.m_filter), RF_HIGH_PRECISION, m_utpAverages, RF_AVERAGE_UTP, loops, MATH.Abs(loOffset), RF_LO_FREQUENCY, -loOffset, false, false);
        }
    }

    RF.SetMeasureUser(m_measurePins, RF_SCALAR, measureLevelMax, centerFrequency, loOffset, RfFilterSelect(group.m_filter), IfFilterFreq(group.m_filter), DiplexerFilterFreq(group.m_filter), RF_PERFORMANCE_HIGH_SNR);

    

    if(type == PREPARE_TYPE::FULL)
    {
        if(m_usingTrigger) 
        {
            // for(PinMLIter pinIter = m_measurePins.Begin(); !pinIter.End(); ++pinIter)
            // {
                m_trigger.ExecBeforeMeasurePrepare(m_measurePins);
            //}
        }

        RF.Prepare();

        if(m_usingTrigger)
        {
            
            m_trigger.ExecAfterPrepare(); // TODO(lzakrajs) this will be wrong for PinML with multiple pins
            
        }

    }
    else
    {
        DemodRFPropertyManager->WriteProperty(UTL_RF_PR_PREPARE, 0);


    }

    if(m_calFactorsLoaded == false)
    {
        for(auto &point : group.m_points)
        {
            auto ddc = group.m_loOffset + (group.m_centerFrequency - point.GetMeasureFreq());
            
            auto numPins = m_measurePins.GetNumPins();
            FloatM1D ifCal(numPins), rfCal(numPins);
            auto pinIndex = unsigned(0);
            for(PinMLIter pinIter = m_measurePins.Begin(); !pinIter.End(); ++pinIter)
            {
                FloatM ifCalPerPin;
                RF.ReadCalFactorsIF(*pinIter, MATH.Abs(ddc), ifCalPerPin);
                ifCal.SetValue(pinIndex, ifCalPerPin);

                FloatM rfCalPerPin;
                RF.ReadCalFactorsRF(*pinIter, point.GetMeasureFreq(), rfCalPerPin);
                rfCal.SetValue(pinIndex, rfCalPerPin);

                #ifdef MDM_SWEEP_DEBUG
                    std::cout << " IF CAL: " << ifCalPerPin << " IF FREQ: " << MATH.Abs(ddc);
                    std::cout << " RF CAL: "<< rfCalPerPin << " RF FREQ: " << point.GetMeasureFreq();
                    std::cout << std::endl;
                #endif

                ++pinIndex;
            }

            point.SetRfCalfactor(rfCal);
            point.SetIfCalfactor(ifCal);
        }
    }

    
}

std::ostream& operator<<(std::ostream& os, const SweepPoint &point)
{
    os << " Point " << point.m_pointId;
    os << " : Src Freq: " << point.m_sourceFrequency;
    os << " Lvl: " << point.m_sourceLevel;
    os << " : Msr Freq: " << point.m_measureFrequency;
    os << " Lvl: " << point.m_measureLevel;

    FloatM1D rfcal, ifcal;
    point.ReadRfCalfactor(rfcal);
    point.ReadIfCalfactor(ifcal);
    os << " : RF Calfact: " << rfcal;
    os << " : IF Calfact: " << ifcal;

    return os;
}

std::ostream& operator<<(std::ostream& os, const BasicSweep &sweep )
{
    os << "============== Sweep Settings ==============" << std::endl;
    os << " Sweep Name         : " << sweep.m_sweepName << std::endl;
    os << " Source Pin         : " << sweep.m_sourcePin.GetText() << std::endl;
    os << " Measure Pins       : ";
    for(PinMLIter pinIter = sweep.m_measurePins.Begin(); !pinIter.End(); ++pinIter)
    {
        os << (*pinIter).GetText() << " , ";
    }
    os << std::endl;
    os << " Capture Sample Rate    : " << sweep.m_clockSetup.GetInfo().sampleRate << std::endl;
    os << " Capture Converter Rate : " << sweep.m_clockSetup.GetInfo().converterClock << std::endl;
    os << " Capture Decimation     : " << sweep.m_clockSetup.GetInfo().decimation << std::endl;
    os << " Capture Period         : " << sweep.m_duration * 1e6 << " us" << std::endl;
    os << " Capture Samples        : " << sweep.m_samples << std::endl;
    os << " Number of Captures     : " << sweep.m_loops << std::endl;
    os << " DRE (UTP Averages)     : " << sweep.m_utpAverages << std::endl;
    os << " Source Type            : " << ((sweep.m_usingWaveInfo) ? "MODULATED" : "CW") << std::endl;
    os << " Trigger                : " << ((sweep.m_usingTrigger) ? "ENABLED" : "DISABLED") << std::endl;
    os << " Measure Type           : " << ((sweep.m_usingSpectrum) ? "SPECTRUM" : "ENVELOPE") << std::endl;
    if(sweep.m_usingSpectrum)
    {
        os << "    Spectrum Resolution Bandwidth : " << sweep.m_rbw << std::endl;
        os << "    Spectrum Measure Setups : " << std::endl;
        for(auto &band : sweep.m_bandPowerSetups)
        {
            os << "        " << band.first << " : " << band.second << std::endl;
        }
    }

    os << "********* User Sweep Points *********" << std::endl;
    for(auto &point : sweep.m_pointList.points)
    {
        os << point << std::endl;
    }

    os << std::endl;
    os << "********* Sweep Groups *********" << std::endl;
    auto groupNum = unsigned(0);
    for(auto &group : sweep.m_groups)
    {
        os << "//////////////////////////////////" << std::endl;
        os << " Group : " << groupNum << std::endl;
        os << "//////////////////////////////////" << std::endl;
        os << "     Center Frequency    : " << group.m_centerFrequency << std::endl;
        os << "     LO Offset Frequency : " << group.m_loOffset << std::endl;
        os << "     Points : " << std::endl;
        for(auto &point : group.m_points)
        {
            os << point << std::endl;
        }
        ++groupNum;
    }

    return os;
}

void BasicSweep::Cleanup(bool disconnectTriggers, bool terminateSource)
{
    if(terminateSource)
    {
        if(m_groups.size() < 1)
        {
            return; // should never get to this point without err but will protect against vector range check
        }
        auto &lastPoints = m_groups.at(m_groups.size()-1).m_points;
        auto lastFrequency = lastPoints.at(lastPoints.size()-1).GetMeasureFreq();
        RF.SetSource(m_sourcePin, -120.0, lastFrequency);
        SWEEP_HARDWARE.Terminate(m_sourcePin);
    }

    if(disconnectTriggers)
    {
        m_trigger.Disconnect(m_sourcePin, m_measurePins);
    }

    if(m_userDelaysEnabled == false)
    {
        TIME.DisableSystemDelays();
    }
    else
    {
        // putting this just in case user calls cleanup and 
        // not prepare. Why would they do this? Cannot say, I
        // have been out of apps for too long to understand the
        // inner workings of the customer's mind
        TIME.EnableSystemDelays();
    }
}


SweepManager::SweepManager()
{
    DemodRFPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf");
    DemodDSPPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
    DemodRFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();
}


SweepManager& GetDefaultSweepManager()
{
    static SweepManager manager;
    return manager;
}

SweepPtr SweepManager::GetSweep(const std::string &sweepName) 
{ 
    if( m_sweeps.find(sweepName) != m_sweeps.end() )
    {
        return m_sweeps.at(sweepName);
    } 

    m_sweeps.emplace(std::make_pair(sweepName, std::make_shared<BasicSweep>(sweepName)));
    return m_sweeps.at(sweepName);
}

    } // namespace APPS
} // namespace UTL
