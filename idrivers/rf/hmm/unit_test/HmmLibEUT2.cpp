#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UnisonDiag.h>
#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>

#include "helpers.h"

using namespace Helpers;

void initializePins();
namespace {
    const StringS &waveOne() {
        static const StringS wave("WaveOne");
        return wave;
    }

    const StringS &waveInvalid() {
        static const StringS wave("InvalidWave");
        return wave;
    }

    const FloatM &OneMHz() {
        static const FloatM oneMHz(FM(1e6, 1e6));
        return oneMHz;
    }

    const FloatM &TenMHz() {
        static const FloatM tenMHz(FM(10e6, 10e6));
        return tenMHz;
    }

    const FloatM &OnemHz() {
        static const FloatM onemHz(FM(1e-3));
        return onemHz;
    }

    const FloatM &OneVolt() {
        static const FloatM oneVolt(FM(1.0));
        return oneVolt;
    }

    const FloatM &OnemVolt() {
        static const FloatM onemVolt(FM(1e-3));
        return onemVolt;
    }

    const UnsignedM &Ten() {
        static const UnsignedM ten(UM(10));
        return ten;
    }

    const StringS &EvenSetup() {
        static const StringS evenSetup("EvenSetup");
        return evenSetup;
    }

    const StringS &OddSetup() {
        static const StringS oddSetup("OddSetup");
        return oddSetup;
    }

    const FloatM &TenHz() {
        static const FloatM freq(FM(10.0));
        return freq;
    }

    PinML oddPins, evenPins;
    const PinML &OddPins() {
        initializePins();
        return oddPins;
    }

    const PinML &EvenPins() {
        initializePins();
        return evenPins;
    }

    PinM p9_13, p11_15, p10_14, p12_16;

    void DefResSelSetup(const StringS &setup, const PinML &pins, const RFSetupModeS mode = RF_SOURCE_2TONE_MOD, const StringS &sMapName = "") {
        RF.DefineSetup(setup, pins, mode, RF_GEN_SPLIT);
        if (sMapName == "") {
            RF.ResolveSetup(setup);
        }
        else {
            RF.ResolveSetup(setup, sMapName);
        }
        RF.SelectSetup(setup);
    }

    const BoolM1D &EnabledModulation() {
        static const BoolM1D enabled(BM1D(true, true, true, true));
        return enabled;
    }

    const BoolM1D &DisabledModulation() {
        static const BoolM1D disabled(BM1D(false, false, false, false));
        return disabled;
    }

    const FloatM1D sineWave(const double sampleRate, const unsigned int numSamples, const double frequency) {
        const double amplitude(1.0);
        const double phase(0.0);
        const bool doCorrection(false);

        return MATH.SineFrequency(FM(sampleRate), numSamples, FM(amplitude), FM(frequency), FM(phase), doCorrection);
    }

}

void initializePins() {
    static bool _init(false);

    if(_init) return;

    p9_13 = "pin9_13";
    p11_15 = "pin11_15";

    oddPins += p9_13;
    oddPins += p11_15; 

    p10_14 = "pin10_14";
    p12_16 = "pin12_16";

    evenPins += p10_14;
    evenPins += p12_16;

    _init = true;
}

TEST(Source) {
    initializePins();

    const StringS SMapName = "Site_Map_Simple";
    DefResSelSetup(OddSetup(), OddPins(), RF_SOURCE_2TONE_MOD, SMapName);
    SerMap SMap = SMapName;
    SerMapIter smap_iter(SMap);

    for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
    {
        CHECK_EQUAL(true, OddPins().Valid());

        RF.DefineWaveform(waveOne(), OddPins(), OneMHz(), TenMHz(), RF_MODULATION_I_Q, RF_TONE_1);
        // check sample rate
        const FloatM waveOneSampleRate(RF.GetWaveformSampleRate(waveOne(), RF_MODULATION_I, RF_TONE_1));

        CHECK_CLOSE(OneMHz(), waveOneSampleRate, OnemHz());

        // check filter frequency
        const FloatM waveOneFilterFrequency(RF.GetWaveformFilterFrequency(waveOne(), RF_MODULATION_I, RF_TONE_1));

        CHECK_CLOSE(TenMHz(), waveOneFilterFrequency, TenHz());

        // check amplitude
        const FloatM waveOneMaxVoltage(RF.GetWaveformMaxVoltage(waveOne(), RF_MODULATION_I, RF_TONE_1));

        CHECK_CLOSE(OneVolt(), waveOneMaxVoltage, OnemVolt());

        // check modulation mode
        const RFModulationModeM waveOneModMode(RF.GetWaveformModulationMode(waveOne(), RF_TONE_1));

        CHECK_EQUAL(RF_MODULATION_I_Q, waveOneModMode);

        // loop count 
        RF.SetWaveformLoopCount(waveOne(), Ten(), RF_MODULATION_I_Q, RF_TONE_1);

        const UnsignedM waveOneLoopCount(RF.GetWaveformLoopCount(waveOne(), RF_MODULATION_I, RF_TONE_1));

        CHECK_EQUAL(Ten(), waveOneLoopCount);

        // waveform list
        const StringS1D waveformList(RF.GetWaveforms(OddPins()));
        const bool waveOneInList(checkInList(waveOne(), waveformList));
        const bool waveInvalidInList(checkInList(waveInvalid(), waveformList));
        CHECK_EQUAL(true, waveOneInList);
        CHECK_EQUAL(false, waveInvalidInList);
    }
}

struct SetMeasureUserStruct {
    const StringS &setup;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM loFrequency;
    const RFFilterTypeS filterType;
    const FloatM ifFilterFrequency;
    const FloatM diplexerFrequency;
    const RFPerformanceS performance;
    const RFSyncModeS syncMode;
    const UnsignedM harmonic;
    const FloatS sampleRate;
    const UnsignedS samples;
};

#define RUN_SET_MEASURE_USER 1
#ifdef RUN_SET_MEASURE_USER
TEST(HMM_SET_MEASURE_USER) {
    initializePins();

    // SetMeasureUser
    {
        typedef std::vector<SetMeasureUserStruct> SetMeasureUsers;
        const SetMeasureUsers SetMeasureUserSetups({
                                                    {
                                                        OddSetup()  
                                                      , OddPins()
                                                      , RF_REFLECTED
                                                      , -9.0
                                                      , 8e9
                                                      , 1e3
                                                      , RF_FILTER_LOW_PASS
                                                      , 500
                                                      , 1000
                                                      , RF_PERFORMANCE_HIGH_LINEARITY
                                                      , RF_SYNC_MODE_ASYNCHRONOUS
                                                      , 1
                                                      , 900.15e3
                                                      , 2048*16
                                                    }
                                                   ,{  
                                                       OddSetup()
                                                     , OddPins()
                                                     , RF_REFLECTED
                                                     , -12.0
                                                     , 9e9
                                                     , 400
                                                     , RF_FILTER_LOW_PASS
                                                     , 20.0
                                                     , 40.0
                                                     , RF_PERFORMANCE_HIGH_SNR
                                                     , RF_SYNC_MODE_SYNCHRONOUS
                                                     , 2
                                                     , 100e6
                                                     , 2048*32
                                                    }
                                                   ,{  EvenSetup()
                                                     , EvenPins()
                                                     , RF_REFLECTED
                                                     , -3.0
                                                     , 8e9
                                                     , 3.0e3
                                                     , RF_FILTER_LOW_PASS
                                                     , 1.5e3
                                                     , 3e3
                                                     , RF_PERFORMANCE_HIGH_SNR
                                                     , RF_SYNC_MODE_ASYNCHRONOUS
                                                     , 2
                                                     , 50.0e6
                                                     , 2048*64
                                                    }  
                                                  });

        SetMeasureUsers::const_iterator eitr(SetMeasureUserSetups.cend());
        for (SetMeasureUsers::const_iterator itr(SetMeasureUserSetups.cbegin()); itr != eitr; ++itr) {
            
            const StringS SMapName = "Site_Map_Simple";
            SerMap SMap = SMapName;
            SerMapIter smapIter(SMap);

            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            for (smapIter.Begin(); !smapIter.End(); smapIter++)
            {
                RF.SetMeasureHarmonic(itr->pins, -7.0, 2.25e9, 4, 10e3, 64);
                RF.Prepare();
                RF.StartMeasure(itr->pins);

                RF.SetMeasureUser( itr->pins, itr->mode, itr->maxLevel
                                 , itr->frequency, itr->loFrequency
                                 , itr->filterType, itr->ifFilterFrequency
                                 , itr->diplexerFrequency, itr->performance
                                 , itr->syncMode, itr->harmonic
                                 );
                RF.SetDigitizer(itr->pins, itr->sampleRate, itr->samples);
                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.Wait(itr->pins);
            }
        }
    }
}
#endif

struct SetDigitizerStruct {
    const StringS &setup;
    const PinML &pins;
    const FloatS sampleRate;
    const UnsignedS samples;
};

#define RUN_SET_DIGITIZER 1
#ifdef RUN_SET_DIGITIZER
TEST(HMM_SET_DIGITIZER) {
	initializePins();

    // SetDigitizer
    {
        typedef std::vector<SetDigitizerStruct> SetDigitizers;
        const SetDigitizers SetDigitizerSetups{
                                                {  OddSetup()
                                                 , OddPins()
                                                 , 25e6
                                                 , 65535
                                                }
                                               ,{  EvenSetup()
                                                 , EvenPins()
                                                 , 95e6
                                                 , 65535*16
                                                }
                                               ,{  OddSetup()
                                                 , OddPins()
                                                 , 125e6
                                                 , 65535*8
                                                }
                                              };

        SetDigitizers::const_iterator eitr(SetDigitizerSetups.cend());
        for (SetDigitizers::const_iterator itr(SetDigitizerSetups.cbegin()); itr != eitr; ++itr) {

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasureHarmonic(itr->pins, -7.0, 2e9, 4, 10e3, 64);
                RF.Prepare();
                RF.StartMeasure(itr->pins);

                RF.SetMeasureUser( itr->pins, RF_REFLECTED, -10,
                                   8.5e9, 10e3,
                                   RF_FILTER_LOW_PASS, 50e3
                                 );
                RF.SetDigitizer(itr->pins, itr->sampleRate, itr->samples);
                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.Wait(itr->pins);
            }
        }
    }
}
#endif

struct EnableModulationStruct {
    const StringS &setup;
    const PinML &pins;
};

#define RUN_ENABLE_MODULATION 1
#ifdef RUN_ENABLE_MODULATION
TEST(HMM_ENABLE_MODULATION) {
    initializePins();

    // EnableModulation
    {
        typedef std::vector<EnableModulationStruct> EnableModulations;
        const EnableModulations EnableModulationSetups{
                                                        {
                                                         OddSetup(), OddPins()
                                                        }
                                                      };

        EnableModulations::const_iterator eitr(EnableModulationSetups.cend());
        for (EnableModulations::const_iterator itr(EnableModulationSetups.cbegin()); itr != eitr; ++itr) {
            BoolM1D ModulationState;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_SOURCE_MOD, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.EnableModulation(itr->pins);
                ModulationState = RF.GetModulationState(itr->pins);
                CHECK_EQUAL(EnabledModulation(), ModulationState);
            }
        }
    }
}
#endif

struct DisableModulationStruct {
    const StringS &setup;
    const PinML &pins;
};

#define RUN_DISABLE_MODULATION 1
#ifdef RUN_DISABLE_MODULATION
TEST(HMM_DISABLE_MODULATION) {
    initializePins();

    // DisableModulation
    {
        typedef std::vector<DisableModulationStruct> DisableModulations;
        const DisableModulations DisableModulationSetups{
                                                          {
                                                           OddSetup(), OddPins()
                                                          }
                                                        };

        DisableModulations::const_iterator eitr(DisableModulationSetups.cend());
        for (DisableModulations::const_iterator itr(DisableModulationSetups.cbegin()); itr != eitr; ++itr) {
            BoolM1D ModulationState;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_SOURCE_MOD, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.DisableModulation(itr->pins);
                ModulationState = RF.GetModulationState(itr->pins);
                CHECK_EQUAL(DisabledModulation(), ModulationState);
            }
        }
    }
}
#endif

struct ReadFrequencyDomainStruct {
    const StringS &setup;
    const FloatM1D simData;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM loOffset;
    const RFFilterTypeS filterType;
    const FloatM filterFrequency;
    const FloatM diplexerFrequency;
    const RFPerformanceS performance;
    const RFSyncModeS syncMode;
    const UnsignedM harmonic;
    const FloatS sampleRate;
    const UnsignedS samples;
    const RFFrequencyDomainModeS readMode;
    const RFDataModeS dataMode;
};

#define RUN_READ_FREQUENCY_DOMAIN 1
#ifdef RUN_READ_FREQUENCY_DOMAIN
TEST(HMM_READ_FREQUENCY_DOMAIN) {
    initializePins();

    // ReadFrequencyDomain
    {
        const FloatM1D sine4Meg500KHz(sineWave(40e6, 4000000, 500e3));
        const FloatM1D sine8Meg1MHz(sineWave(400e6, 8000000, 1.0e6));

        typedef std::vector<ReadFrequencyDomainStruct> ReadFrequencyDomains;

        const ReadFrequencyDomains ReadFrequencyDomainSetups({
                                                              {
                                                                 OddSetup()
                                                               , sine4Meg500KHz
                                                               , OddPins()
                                                               , RF_REFLECTED
                                                               , -9.0
                                                               , 10e9
                                                               , 1.0e3
                                                               , RF_FILTER_LOW_PASS
                                                               , 500.0
                                                               , 1e3
                                                               , RF_PERFORMANCE_HIGH_LINEARITY
                                                               , RF_SYNC_MODE_ASYNCHRONOUS
                                                               , 1
                                                               , 900.15e3
                                                               , 2048*16
                                                               , RF_FFT
                                                               , RF_DATA_RAW
                                                              }
                                                             ,{
                                                                 OddSetup()
                                                               , sine8Meg1MHz
                                                               , OddPins()
                                                               , RF_REFLECTED
                                                               , -12.0
                                                               , 9e9
                                                               , 400
                                                               , RF_FILTER_LOW_PASS
                                                               , 20.0
                                                               , 400.0
                                                               , RF_PERFORMANCE_HIGH_SNR
                                                               , RF_SYNC_MODE_SYNCHRONOUS
                                                               , 2
                                                               , 100e6
                                                               , 2048*32
                                                               , RF_FFT
                                                               , RF_DATA_RAW
                                                              }
                                                             ,{
                                                                 EvenSetup()
                                                               , sine8Meg1MHz
                                                               , EvenPins()
                                                               , RF_REFLECTED
                                                               , -3.0
                                                               , 8.5e9
                                                               , 3.0e3
                                                               , RF_FILTER_LOW_PASS
                                                               , 1.5e3
                                                               , 6e6
                                                               , RF_PERFORMANCE_HIGH_SNR
                                                               , RF_SYNC_MODE_ASYNCHRONOUS
                                                               , 2
                                                               , 50.0e6
                                                               , 2048*64
                                                               , RF_FFT
                                                               , RF_DATA_RAW
                                                              }
                                                            });

        ReadFrequencyDomains::const_iterator eitr(ReadFrequencyDomainSetups.cend());
        for (ReadFrequencyDomains::const_iterator itr(ReadFrequencyDomainSetups.cbegin()); itr != eitr; ++itr) {
            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);
            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                FloatM2D simData(itr->simData), data(itr->pins.GetNumPins(), itr->samples, 0.0);
                RF.SetMeasureHarmonic(itr->pins, -7.0, 2e9, 4, 10e3, 64);
                RF.Prepare();
                RF.StartMeasure(itr->pins);

                RF.SetMeasureUser( itr->pins, itr->mode, itr->maxLevel
                                 , itr->frequency, itr->loOffset, itr->filterType
                                 , itr->filterFrequency, itr->diplexerFrequency
                                 , itr->performance, itr->syncMode, itr->harmonic);

                RF.SetDigitizer(itr->pins, itr->sampleRate, itr->samples);
                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.ReadFrequencyDomain(itr->pins, itr->readMode, itr->dataMode, data, simData);
                CHECK_EQUAL(simData, data);
            }
        }
    }
}
#endif

struct ReadTimeDomainStruct {
    const StringS &setup;
    const FloatM1D simData;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM loOffset;
    const RFFilterTypeS filterType;
    const FloatM filterFrequency;
    const FloatM diplexerFrequency;
    const RFPerformanceS performance;
    const RFSyncModeS syncMode;
    const UnsignedM harmonic;
    const FloatS sampleRate;
    const UnsignedS samples;
    const RFDataModeS dataMode;
};

#define RUN_READ_TIME_DOMAIN 1
#ifdef RUN_READ_TIME_DOMAIN
TEST(HMM_READ_TIME_DOMAIN) {
    initializePins();

    // ReadTimeDomain
    {
        const FloatM1D sine4Meg500KHz(sineWave(40e6, 4000000, 500e3));
        const FloatM1D sine8Meg1MHz(sineWave(400e6, 8000000, 1.0e6));

        typedef std::vector<ReadTimeDomainStruct> ReadTimeDomains;
        const ReadTimeDomains ReadTimeDomainSetups{
                                                    {
                                                       OddSetup()
                                                     , sine4Meg500KHz
                                                     , OddPins()
                                                     , RF_REFLECTED
                                                     , -9.0
                                                     , 8e9
                                                     , 10e3
                                                     , RF_FILTER_LOW_PASS
                                                     , 100e3
                                                     , 500e3
                                                     , RF_PERFORMANCE_HIGH_SNR
                                                     , RF_SYNC_MODE_SYNCHRONOUS
                                                     , 1
                                                     , 400e6
                                                     , 256000*16
                                                     , RF_DATA_CALIBRATED
                                                    }
                                                   ,{
                                                       EvenSetup()
                                                     , sine8Meg1MHz
                                                     , EvenPins()
                                                     , RF_REFLECTED
                                                     , -18.0
                                                     , 8e9
                                                     , 5e3
                                                     , RF_FILTER_LOW_PASS
                                                     , 10e3
                                                     , 100e3
                                                     , RF_PERFORMANCE_HIGH_LINEARITY
                                                     , RF_SYNC_MODE_ASYNCHRONOUS
                                                     , 2
                                                     , 800e6
                                                     , 128*4096
                                                     , RF_DATA_RAW
                                                    }
                                                  };

        ReadTimeDomains::const_iterator eitr(ReadTimeDomainSetups.cend());
        for (ReadTimeDomains::const_iterator itr(ReadTimeDomainSetups.cbegin()); itr != eitr; ++itr) {
            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                FloatM2D simData(itr->pins.GetNumPins(), itr->simData.GetSize()), data(itr->pins.GetNumPins(), itr->simData.GetSize(), 0.0);
                simData = itr->simData;
                RF.SetMeasureUser( itr->pins, itr->mode, itr->maxLevel
                                 , itr->frequency, itr->loOffset, itr->filterType
                                 , itr->filterFrequency, itr->diplexerFrequency
                                 , itr->performance, itr->syncMode, itr->harmonic);

                RF.SetDigitizer(itr->pins, itr->sampleRate, itr->samples);
                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.ReadTimeDomain(itr->pins, itr->dataMode, data, simData);
                CHECK_EQUAL(simData, data);
            }
        }
    }
}
#endif

struct ReadPowerStruct {
    const StringS &setup;
    const FloatM1D simData;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM resolutionBandwidth;
};

#define RUN_READ_POWER 1
#ifdef RUN_READ_POWER
TEST(HMM_READ_POWER) {
    initializePins();

    // ReadPower
    {
        const FloatM1D sine40Meg1MHz(sineWave(40e6, 40000000, 1e6));
        const FloatM1D sine80Meg20MHz(sineWave(400e6, 80000000, 20e6));

        typedef std::vector<ReadPowerStruct> ReadPowers;
        const ReadPowers ReadPowerSetups{
                                          {
                                             OddSetup()
                                           , sine40Meg1MHz
                                           , OddPins()
                                           , RF_REFLECTED
                                           , -9.0
                                           , 18e9
                                           , 100e3
                                          }
                                         ,{
                                             EvenSetup()
                                           , sine80Meg20MHz
                                           , EvenPins()
                                           , RF_REFLECTED
                                           , -18.0
                                           , 8e9
                                           , 80e3
                                          }
                                        };

        ReadPowers::const_iterator eitr(ReadPowerSetups.cend());
        for (ReadPowers::const_iterator itr(ReadPowerSetups.cbegin()); itr != eitr; ++itr) {
            FloatM1D simData(itr->simData), data;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasure( itr->pins, itr->mode, itr->maxLevel, itr->frequency
                             , itr->resolutionBandwidth);

                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.ReadPower(itr->pins, data, simData);
                CHECK_EQUAL(simData, data);
            }
        }
    }
}
#endif

struct ReadDigOverFlagStruct {
    const StringS &setup;
    const BoolM1D simData;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM resolutionBandwidth;
};

#define RUN_READ_DIGITIZER_OVERRANGE_FLAG 1
#ifdef RUN_READ_DIGITIZER_OVERRANGE_FLAG
TEST(HMM_READ_DIG_OVERRANGE) {
    initializePins();

    // ReadDigitizerOverrangeFlag
    {
        const BoolM1D overrangeSet{true};
        const BoolM1D overrangeNotSet{false};

        typedef std::vector<ReadDigOverFlagStruct> ReadDigOverFlags;
        const ReadDigOverFlags ReadDigOverFlagSetups{
                                                       {
                                                          OddSetup()
                                                        , overrangeSet
                                                        , OddPins()
                                                        , RF_REFLECTED
                                                        , -12.0
                                                        , 10e9
                                                        , 10e3
                                                       }
                                                      ,{
                                                          EvenSetup()
                                                        , overrangeNotSet
                                                        , EvenPins()
                                                        , RF_REFLECTED
                                                        , -6.0
                                                        , 18e9
                                                        , 100e3
                                                       }
                                                    };

        ReadDigOverFlags::const_iterator eitr(ReadDigOverFlagSetups.cend());
        for (ReadDigOverFlags::const_iterator itr(ReadDigOverFlagSetups.cbegin()); itr != eitr; ++itr) {
            BoolM1D simData(itr->simData), data;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasure( itr->pins, itr->mode, itr->maxLevel, itr->frequency
                             , itr->resolutionBandwidth);

                RF.Prepare();
                RF.StartMeasure(itr->pins);
                RF.ReadDigitizerOverrangeFlag(itr->pins, data, simData);
                CHECK_EQUAL(simData, data);
            }
        }
    }
}
#endif

struct SetMeasureLevelOffsetStruct {
    const StringS &setup;
    const PinML &pins;
    const FloatM levelOffset;
};

#define RUN_SET_MEASURE_LEVEL_OFFSET 1            
#ifdef RUN_SET_MEASURE_LEVEL_OFFSET
TEST(HMM_SET_MEASURE_LEVEL_OFFSET) {
    initializePins();

    // SetMeasureLevelOffset
    {
        typedef std::vector<SetMeasureLevelOffsetStruct> SetMeasureLevelOffsets;
        const SetMeasureLevelOffsets SetMeasureLevelOffsetSetups{
                                                                   {OddSetup(), OddPins(), 3.0}
                                                                 , {EvenSetup(), EvenPins(), 4.0}
                                                                 , {OddSetup(), OddPins(), 2.0}
                                                                 , {EvenSetup(), EvenPins(), 2.5}
                                                                };

        SetMeasureLevelOffsets::const_iterator eitr(SetMeasureLevelOffsetSetups.cend());
        for (SetMeasureLevelOffsets::const_iterator itr(SetMeasureLevelOffsetSetups.cbegin()); itr != eitr; ++itr) {
            FloatM1D measureLevelOffset;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasureLevelOffset(itr->pins, itr->levelOffset);
                measureLevelOffset = RF.GetMeasureLevelOffset(itr->pins);
                CHECK_EQUAL(itr->levelOffset, measureLevelOffset);
            }
        }
    }
}
#endif

struct SetMeasureLOFrequencyStruct {
    const StringS &setup;
    const PinML &pins;
    const FloatM frequency;
    const FloatM levelOffset;
};

#define RUN_SET_MEASURE_LO_FREQUENCY 1
#ifdef RUN_SET_MEASURE_LO_FREQUENCY
TEST(HMM_SET_MEASURE_LO_FREQUENCY) {
    initializePins();

    // SetMeasureLOFrequency
    {
        typedef std::vector<SetMeasureLOFrequencyStruct> SetMeasureLOFrequencies;
        const SetMeasureLOFrequencies SetMeasureLOFrequencySetups{
                                                                    {OddSetup(), OddPins(), 8000002000.0, 10e3}
                                                                  , {OddSetup(), OddPins(), 9300001000.0, 5e3}
                                                                  , {EvenSetup(), EvenPins(), 10100001000.0, 100e3}
                                                                  , {EvenSetup(), EvenPins(), 11400001000.0, 50e3}
                                                                 };

        SetMeasureLOFrequencies::const_iterator eitr(SetMeasureLOFrequencySetups.cend());
        for (SetMeasureLOFrequencies::const_iterator itr(SetMeasureLOFrequencySetups.cbegin()); itr != eitr; ++itr) {
            FloatM1D measureLOFrequencies, measureLOOffset;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasureLOFrequency(itr->pins, itr->frequency, itr->levelOffset);
                measureLOFrequencies = RF.GetMeasureLOFrequency(itr->pins);
                measureLOOffset = RF.GetMeasureLOOffset(itr->pins);
                CHECK_EQUAL(itr->frequency + itr->levelOffset, measureLOFrequencies);
                CHECK_EQUAL(itr->levelOffset, measureLOOffset);
            }
        }
    }
}
#endif

struct MeasureIFFrequencyStruct {
    const StringS &setup;
    const FloatM1D simData;
    const PinML &pins;
    const RFMeasureModeS mode;
    const FloatM maxLevel;
    const FloatM frequency;
    const FloatM loOffset;
    const RFFilterTypeS filterType;
    const FloatM filterFrequency;
    const FloatM diplexerFrequency;
    const RFPerformanceS performance;
    const RFSyncModeS syncMode;
    const UnsignedM harmonic;
};

#define RUN_GET_MEASURE_IF_FREQUENCY 1
#ifdef RUN_GET_MEASURE_IF_FREQUENCY
TEST(HMM_GET_MEASURE_IFFREQUENCY) {
    initializePins();

    // GetMeasureIFFrequency
    {
        const FloatM1D sine28Meg20MHz(sineWave(40e6, 28000000, 20));
        const FloatM1D sine80Meg10KHz(sineWave(900e6, 96000000, 10e3));

        typedef std::vector<MeasureIFFrequencyStruct> MeasureIFFrequencies;
        const MeasureIFFrequencies MeasureIFFrequencySetups{
                                                             {
                                                                OddSetup()
                                                              , sine28Meg20MHz
                                                              , OddPins()
                                                              , RF_REFLECTED
                                                              , -6.0
                                                              , 8.6e9
                                                              , 300e3
                                                              , RF_FILTER_LOW_PASS
                                                              , 100e3
                                                              , 500e3
                                                              , RF_PERFORMANCE_HIGH_LINEARITY
                                                              , RF_SYNC_MODE_SYNCHRONOUS
                                                              , 2
                                                             }
                                                            ,{
                                                                OddSetup()
                                                              , sine80Meg10KHz
                                                              , OddPins()
                                                              , RF_REFLECTED
                                                              , -6.0
                                                              , 10e9
                                                              , 400e3
                                                              , RF_FILTER_LOW_PASS
                                                              , 50e3
                                                              , 500e3
                                                              , RF_PERFORMANCE_HIGH_LINEARITY
                                                              , RF_SYNC_MODE_SYNCHRONOUS
                                                              , 1
                                                             }
                                                            ,{
                                                                OddSetup()
                                                              , sine28Meg20MHz
                                                              , OddPins()
                                                              , RF_REFLECTED
                                                              , -6.0
                                                              , 8.5e9
                                                              , 500e3
                                                              , RF_FILTER_LOW_PASS
                                                              , 1.0e6
                                                              , 500e3
                                                              , RF_PERFORMANCE_HIGH_LINEARITY
                                                              , RF_SYNC_MODE_SYNCHRONOUS
                                                              , 2
                                                             }
                                                            ,{
                                                                OddSetup()
                                                              , sine28Meg20MHz
                                                              , OddPins()
                                                              , RF_REFLECTED
                                                              , -6.0
                                                              , 17e9
                                                              , 600e3
                                                              , RF_FILTER_LOW_PASS
                                                              , 9.0e9
                                                              , 500e3
                                                              , RF_PERFORMANCE_HIGH_LINEARITY
                                                              , RF_SYNC_MODE_SYNCHRONOUS
                                                              , 1
                                                             }
                                                            };
        

        MeasureIFFrequencies::const_iterator eitr(MeasureIFFrequencySetups.cend());
        for (MeasureIFFrequencies::const_iterator itr(MeasureIFFrequencySetups.cbegin()); itr != eitr; ++itr) {
            FloatM1D ifFrequency;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetMeasureUser( itr->pins, itr->mode, itr->maxLevel
                                 , itr->frequency, itr->loOffset, itr->filterType
                                 , itr->filterFrequency, itr->diplexerFrequency
                                 , itr->performance, itr->syncMode, itr->harmonic);

                RF.Prepare();
                ifFrequency = RF.GetMeasureIFFrequency(itr->pins);
                CHECK_EQUAL(itr->loOffset, ifFrequency);
            }
        }
    }
}
#endif

struct SetInvalidMeasureStruct {
    const StringS &setup;
    const PinML &pins;
    const FloatM value;
};

#define RUN_SET_INVALID_MEASURE_VALUE 1
#ifdef RUN_SET_INVALID_MEASURE_VALUE
TEST(HMM_SET_INVALID_MEASURE_VALUE) {
    initializePins();

    // SetInvalidMeasureValue
    {
        typedef std::vector<SetInvalidMeasureStruct> SetInvalidMeasures;
        const SetInvalidMeasures SetInvalidMeasureSetups{
                                                           {OddSetup(), OddPins(), 3.14}
                                                         , {EvenSetup(), EvenPins(), 3.19}
                                                         , {OddSetup(), OddPins(), 10.2}
                                                         , {EvenSetup(), EvenPins(), 10.1}
                                                        };

        SetInvalidMeasures::const_iterator eitr(SetInvalidMeasureSetups.cend());
        for (SetInvalidMeasures::const_iterator itr(SetInvalidMeasureSetups.cbegin()); itr != eitr; ++itr) {
            FloatM1D invalidMeasureValue;

            const StringS SMapName = "Site_Map_Simple";
            DefResSelSetup(itr->setup, itr->pins, RF_MEASURE_EXTENDED, SMapName);
            SerMap SMap = SMapName;
            SerMapIter smap_iter(SMap);

            for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
            {
                RF.SetInvalidMeasureValue(itr->pins, itr->value);
                invalidMeasureValue = RF.GetInvalidMeasureValue(itr->pins);
                CHECK_EQUAL(itr->value, invalidMeasureValue);
            }
        }
    }
}
#endif
