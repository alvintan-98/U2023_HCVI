#pragma once

// common helpers to RedDragon instrument driver

#include <cfloat>             // for DBL_MAX
#include <UnisonDiag.h>
#include "dev/UTLRFCommon.h"  // for RF_PORT_DISCRIMINATOR
#include <vector>
#include <forward_list>



namespace REDDRAGON {

    struct DescriminatorSelectionRule {
        int                        harmonic;
        double                     frequency;
        UTL::RF_PORT_DISCRIMINATOR discriminator;
    };
    
    #define MAX_GEN_LEVEL 18.0
    #define MIN_GEN_LEVEL -120.0
    #define LEVEL_KEY(gLvl) int(gLvl+121.0)
    
     /*----------------------------------------------
        Minimum allowed freq for certain features 
        
        (Basic CW source and Scalar Measure Min Freq is 10MHz) 
     -----------------------------------------------*/
    //Modulation
    static const double REDDRAGON_MIN_MODULATION_FREQ = 80e6;
    
    //Vector
    static const double REDDRAGON_MIN_VECTOR_FREQ = 300e6;
    static const double REDDRAGON_BOUNDARY_VECTOR_FREQ = 600e6;
    
    //SWEPT-S
    static const double REDDRAGON_MIN_SWEPT_FREQ = 600e6;
    
    //DIGHB FC8
    static const double REDDRAGON_DIGHB_MIN_FC8_FREQ = 600e6;

    static double const REDDRAGON_FREQUENCY_MIN(10e6); 
    static double const REDDRAGON_FREQUENCY_MAX(10.6e9);
  
    /*----------------------------------------------------*
            
            Filter Combination Data 
    
                (Shared by both driver and DCV)
     *----------------------------------------------------*/
    
    // # of supported filter SetMeasure Filter combinations (8 is only used by DigHB, 9 is only used by WDSP, so they don't co-exist)
    const unsigned short REDDRAGON_CALIBRATED_FILTER_COMBOS = 2;
    const unsigned short REDDRAGON_CALIBRATED_FILTER_COMBOS_DIGHB = 2;
    const unsigned short REDDRAGON_CALIBRATED_FILTER_COMBOS_WDSP = 6;
//    const unsigned short REDDRAGON_CALIBRATED_FILTER_COMBOS_VECTOR = 2;
    
    const unsigned short REDDRAGON_TOTAL_FILTER_COMBOS = 17;
    
    //Filter Combination Data to be used by both the driver and DCV
    struct IFFilterCombo
    {
        std::string description;
        bool active; //are we currently supporting this filter combination?
        RF_PORT_DIPLEXER diplexer;
        RF_PORT_FILTER portFilter;
        RF_MSB_FILTER msbFilter;

        DSP_FILTER_TYPE dspFilterType;
        double dspFilterFrequency;
    };   
    
    const IFFilterCombo filterCombos[] = 
    { 
    //        ------------Filter Combo Description---------------------,              --active?--, ------diplexer--------, --------PM Filter--------,  -----MSB Filter --------,----DSP Filter ----, ---DSP Filter Freq---
    /*  0 */ { "COMBO 1: 7MHz DIP / PM 1MHz BPF / MSB 900MHz LPF / DIG BYPASS ",        true,      RF_PORT_DIPLEXER_7MHZ,    RF_RD_FILTER_BP_1MHZ,    RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   },
    /*  1 */ { "COMBO 2: 7MHz DIP / PM 25MHz LPF / MSB 900MHz LPF / DIG BYPASS",        false,     RF_PORT_DIPLEXER_7MHZ,    RF_RD_FILTER_LP_25MHZ,   RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   },
    /*  2 */ { "COMBO 3: 50MHz DIP / PM 25MHz LPF / MSB 900MHz LPF / DIG BYPASS",       false,     RF_PORT_DIPLEXER_50MHZ,   RF_RD_FILTER_LP_25MHZ,   RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /*  3 */ { "COMBO 4: 50MHz DIP / PM 50MHz LPF / MSB 900MHz LPF / DIG BYPASS",       false,     RF_PORT_DIPLEXER_50MHZ,   RF_RD_FILTER_LP_50MHZ,   RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /*  4 */ { "COMBO 5: 200MHz DIP / PM 100MHz LPF / MSB 900 MHz LPF, DIG BYPASS",     false,     RF_PORT_DIPLEXER_200MHZ,  RF_RD_FILTER_LP_100MHZ,  RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   },
    /*  5 */ { "COMBO 6: 200MHz DIP / PM 200MHz LPF / MSB 900MHz LPF / DIG 150MHz BPF", false,     RF_PORT_DIPLEXER_200MHZ,  RF_RD_FILTER_LP_200MHZ,  RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BANDPASS,     150.0e6 }, 
    /*  6 */ { "COMBO 7: 200MHz DIP / PM 200MHz LPF / MSB 900MHz LPF / DIG BYPASS",     false,     RF_PORT_DIPLEXER_200MHZ,  RF_RD_FILTER_LP_200MHZ,  RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /*  7 */ { "COMBO 8: 400MHz DIP / PM 1GHz LPF / MSB 900MHz LPF / DIG 300MHz BPF",   true,      RF_PORT_DIPLEXER_400MHZ,  RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BANDPASS,     300.0e6 }, 
    /*  8 */ { "COMBO 9: 400MHz DIP / PM 1GHz LPF / MSB 900MHz LPF / DIG BYPASS",       true,      RF_PORT_DIPLEXER_400MHZ,  RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /*  9 */ { "COMBO 10: 800MHz DIP / PM 1GHz LPF / MSB 900MHz LPF / DIG BYPASS",      true,      RF_PORT_DIPLEXER_800MHZ,  RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /* 10 */ { "COMBO 11: 3.2GHz DIP / PM 1GHz LPF / MSB 900MHz LPF / DIG BYPASS",      false,     RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   }, 
    /* 11 */ { "COMBO 12: 3.2GHz DIP / PM 1GHz HPF / MSB 1900MHz LPF / DIG BYPASS",     false,     RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_HP_1000MHZ, RF_MSB_FILTER_LP_1900MHZ, DSP_FILTER_BYPASS,         0.0   },
    /* 12 */ { "COMBO 13: 3.2GHz DIP / PM 1GHz HPF / MSB 2400MHz LPF / DIG BYPASS",     true,      RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_HP_1000MHZ, RF_MSB_FILTER_LP_2400MHZ, DSP_FILTER_BYPASS,         0.0   }, 
    /* 13 */ { "COMBO 14: 3.2GHz DIP / PM 1GHz HPF / MSB BYPASS / DIG BYPASS",          false,     RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_HP_1000MHZ, RF_MSB_FILTER_BYPASS,     DSP_FILTER_BYPASS,         0.0   },
    /* 14 */ { "COMBO 15: 3.2GHz DIP / PM BYPASS / MSB BYPASS / DIG BYPASS",            false,     RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_BYPASS,     RF_MSB_FILTER_BYPASS,     DSP_FILTER_BYPASS,         0.0   }, 
    /* 15 */ { "COMBO 16: 3.2GHz DIP / PM 1GHz LPF / MSB 1900MHz LPF / DIG BYPASS",     false,     RF_PORT_DIPLEXER_3200MHZ, RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_1900MHZ, DSP_FILTER_BYPASS,         0.0   },
    /* 16 */ { "COMBO 17: 7MHz DIP / PM 50MHz LPF / MSB 900MHz LPF / DIG BYPASS",       true,      RF_PORT_DIPLEXER_7MHZ,    RF_RD_FILTER_LP_50MHZ,   RF_MSB_FILTER_LP_900MHZ,  DSP_FILTER_BYPASS,         0.0   },     
    };


    //Filter Combo Params to determine which filter combo to pick
    struct FCParams
    {
        int FilterCombo;
        double minFreq;
        double maxFreq;
    };
    
    //currently supported FCs and the requirements to use them ( freq >= minFreq && freq < maxFreq )
    const FCParams  ParamsToDetermineFC_WDSP[REDDRAGON_TOTAL_FILTER_COMBOS] =
    {
        {1,   10e6,     600e6},
        {2,      0,         0},
        {3,      0,         0},
        {4,      0,         0},
        {5,      0,         0},
        {6,      0,         0},
        {7,  400e6,     600e6},
        {8,      0,         0},
        {9,  600e6,   REDDRAGON_FREQUENCY_MAX},
       {10,  1.2e9,   REDDRAGON_FREQUENCY_MAX},
       {11,      0,         0},
       {12,      0,         0},
       {13,  4.8e9,   REDDRAGON_FREQUENCY_MAX},
       {14,      0,         0},
       {15,      0,         0},
       {16,      0,         0},
       {17,   10e6,     600e6}, //FC '2A' AKA 17, replacement for filter combo #1 for <600MHz
    };
    
    const FCParams   ParamsToDetermineFC_DigHB[REDDRAGON_TOTAL_FILTER_COMBOS] =
    {
        {1,   10e6,     600e6},
        {2,      0,         0},
        {3,      0,         0},
        {4,      0,         0},
        {5,      0,         0},
        {6,      0,         0},
        {7,      0,         0},
        {8,  600e6,  10.001e9},
        {9,      0,         0},
       {10,      0,         0},
       {11,      0,         0},
       {12,      0,         0},
       {13,      0,         0},
       {14,      0,         0},
       {15,      0,         0},
       {16,      0,         0},
       {17,      0,         0},
    };

    // digitizer settings struct, used to contain a single digitizer setup
    struct FCDigSettings
    {
        //constructor with deci samples- used by DCV when we need a number of samples for both ddc off and ddc on is needed 
        // (no ddcOn bool passed in since both values are used)
        FCDigSettings(int fComboNumber, double lo_offset, int samples, double converter_rate, int decimation_ratio, int deci_samples)
        : FilterComboNumber(fComboNumber), LOOffset(lo_offset), Samples(samples), ConverterRate(converter_rate),
            DecimationRatio(decimation_ratio), ddcOn(true), DeciSamples(deci_samples)
        {}
        
        //constructor to ignore DeciSamples if only one value for number of samples is needed
        //pass in ddcOn boolean instead to determine if Dig setup will use ddc or not
        FCDigSettings(int fComboNumber, double lo_offset, int samples, double converter_rate, int decimation_ratio, bool ddc_on)
        : FilterComboNumber(fComboNumber), LOOffset(lo_offset), Samples(samples), ConverterRate(converter_rate),
            DecimationRatio(decimation_ratio), ddcOn(ddc_on), DeciSamples(samples/decimation_ratio)
        {}
        
        int FilterComboNumber;
        double LOOffset;
        int Samples; // Samples for DDC off
        
        double ConverterRate;
        int DecimationRatio; // Decimation Ratio
        bool ddcOn; //use DDC?
        int DeciSamples; // Samples for DDC on (only currently used by DCV)
    };

    typedef struct SweptMeasureReadDataStruct {
        FloatS1D m_frequencies;
        int m_numCenterFreqs;         // number of center freqs (bands) used
        double m_centerFreqs[45];     // center freq list
        int m_centerFreqStep[45];     // the step count for the center freq in the band (which step in that center freq usage is the actual center freq)
        int m_bandStepCounts[45];     // the number of freq steps in each center freq / band
        int m_bandStepData[45][761];  // the list of freq step indicies in each band (how far from center freq)
        int m_bandPosition[45][761];
                
        //SWEPT_BAND_POSITION m_bandPosition[45][761]; //specifies the tone needed, in relation to the center freq (left, right, or dual if using both tones)
        int numSweepsRequired;  //how many times do we need to sweep to get frequency grid to 10KHz-250KHz (only 1 needed if Freq Step is >250KHz)
        double FreqOffsets[25];
        
        std::pair<int, int> m_freqIndex[45][761]; //index of frequency being measured for that particular step (m_frequencies[m_freqIndex[currentCF][currentMeasureStep]] = freq being measured), aligns with storeIndex in Read()
    } SweptMeasureReadDataStruct;
    
    

    const DescriminatorSelectionRule DescriminatorSelectionRuleTable[] = {
        // Harm, >=Freq,                Descriminator
        {  1,    6e9,        UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  1,    4e9,        UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  1,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  1,   -DBL_MAX,    UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  2,    5.4e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  2,    3.2e9,      UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  2,    1.2e9,      UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  2,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  3,    5.4e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  3,    3.6e9,      UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  3,    1.8e9,      UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  3,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  4,    5.6e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  4,    3.6e9,      UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  4,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  4,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  5,    5.5e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  5,    3.5e9,      UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  5,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  5,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  6,    5.4e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  6,    3.6e9,      UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  6,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  6,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  7,    5.6e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  7,    4e9,        UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  7,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  7,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  8,    5.6e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  8,    4e9,        UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  8,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  8,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  9,    5.4e9,      UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  9,    4e9,        UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  9,    2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  9,    -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

        {  10,   6e9,        UTL::RF_PORT_DISCRIMINATOR_5GHZ   },
        {  10,   4e9,        UTL::RF_PORT_DISCRIMINATOR_3_2GHZ },
        {  10,   2e9,        UTL::RF_PORT_DISCRIMINATOR_1_6GHZ },
        {  10,   -DBL_MAX,   UTL::RF_PORT_DISCRIMINATOR_BYPASS },

    };
        
    const unsigned short SRC_PA_REF_CODE = 0xC0; //192
    const unsigned short SRC_PA_MIN_CODE = 0x64; //100
    const unsigned short SRC_PA_MAX_CODE = 0xFF; //255
    
    const int SRC_PA_LVL_SZ = 8;  //8 levels used in cal
    const double SRC_PA_CAL_LVLS[SRC_PA_LVL_SZ] { -10.0 , -5.0, -2.0, +1.0, +4.0, +7.0, +10.0, +13.0}; //, +16.0 };
    
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SOURCE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    // # of frequencies for source path
    const unsigned int REDDRAGON_SOURCE_FREQUENCIES = 12;

    // # levels per frequency for source path
    const unsigned short REDDRAGON_SOURCE_LEVELS = 23;


    //AutoCal Port Pairs - used by cal object, DCV
    // portPairs extracted for RedDragon_Port_Mapping.xls
    typedef std::forward_list<int> RedDragon_Port_Mapping_PortList;
    typedef RedDragon_Port_Mapping_PortList PortList;
    PortList const portPairs[] = {
        // index = port1, value = list of paired 2nd port (both ways)
        //port1    port2    standard    edvt
        /*  0 */ PortList(), // N/A
        /*  1 */ PortList({ 3,11,19,27,   7}),
        /*  2 */ PortList({ 4,12,20,28,   8}),
        /*  3 */ PortList({ 1, 5           }),
        /*  4 */ PortList({ 2, 6           }),
        /*  5 */ PortList({ 3, 7           }),
        /*  6 */ PortList({ 4, 8           }),
        /*  7 */ PortList({ 5,            1}),
        /*  8 */ PortList({ 6,            2}),
        /*  9 */ PortList({11,           15}),
        /* 10 */ PortList({12,           16}),
        /* 11 */ PortList({ 1, 9,13        }),
        /* 12 */ PortList({ 2,10,14        }),
        /* 13 */ PortList({11,15           }),
        /* 14 */ PortList({12,16           }),
        /* 15 */ PortList({13,            9}),
        /* 16 */ PortList({14,           10}),
        /* 17 */ PortList({19,           23}),
        /* 18 */ PortList({20,           24}),
        /* 19 */ PortList({ 1,17,21        }),
        /* 20 */ PortList({ 2,18,22        }),
        /* 21 */ PortList({19,23           }),
        /* 22 */ PortList({20,24           }),
        /* 23 */ PortList({21,           17}),
        /* 24 */ PortList({22,           18}),
        /* 25 */ PortList({27,           31}),
        /* 26 */ PortList({28,           32}),
        /* 27 */ PortList({ 1,25,29        }),
        /* 28 */ PortList({ 2,26,30        }),
        /* 29 */ PortList({27,31           }),
        /* 30 */ PortList({28,32           }),
        /* 31 */ PortList({29,           25}),
        /* 32 */ PortList({30,           26})
    };   
    PortList const portPairsBase[] = {
        // index = port1, value = list of paired 2nd port (both ways)
        //port1    port2    standard only
        /*  0 */ PortList(), // N/A
        /*  1 */ PortList({ 3,11,19,27}),
        /*  2 */ PortList({ 4,12,20,28}),
        /*  3 */ PortList({ 1, 5           }),
        /*  4 */ PortList({ 2, 6           }),
        /*  5 */ PortList({ 3, 7           }),
        /*  6 */ PortList({ 4, 8           }),
        /*  7 */ PortList({ 5}),
        /*  8 */ PortList({ 6}),
        /*  9 */ PortList({11}),
        /* 10 */ PortList({12}),
        /* 11 */ PortList({ 1, 9,13        }),
        /* 12 */ PortList({ 2,10,14        }),
        /* 13 */ PortList({11,15           }),
        /* 14 */ PortList({12,16           }),
        /* 15 */ PortList({13}),
        /* 16 */ PortList({14}),
        /* 17 */ PortList({19}),
        /* 18 */ PortList({20}),
        /* 19 */ PortList({ 1,17,21        }),
        /* 20 */ PortList({ 2,18,22        }),
        /* 21 */ PortList({19,23           }),
        /* 22 */ PortList({20,24           }),
        /* 23 */ PortList({21}),
        /* 24 */ PortList({22}),
        /* 25 */ PortList({27}),
        /* 26 */ PortList({28}),
        /* 27 */ PortList({ 1,25,29        }),
        /* 28 */ PortList({ 2,26,30        }),
        /* 29 */ PortList({27,31           }),
        /* 30 */ PortList({28,32           }),
        /* 31 */ PortList({29}),
        /* 32 */ PortList({30})
    }; 
    PortList const portPairsEdvt[] = {
        // index = port1, value = list of paired 2nd port (both ways)
        //port1    edvt; same value as port means no pairing
        /*  0 */ PortList(), // N/A
        /*  1 */ PortList({7}),
        /*  2 */ PortList({8}),
        /*  3 */ PortList({3}),
        /*  4 */ PortList({4}),
        /*  5 */ PortList({5}),
        /*  6 */ PortList({6}),
        /*  7 */ PortList({1}),
        /*  8 */ PortList({2}),
        /*  9 */ PortList({15}),
        /* 10 */ PortList({16}),
        /* 11 */ PortList({11}),
        /* 12 */ PortList({12}),
        /* 13 */ PortList({13}),
        /* 14 */ PortList({14}),
        /* 15 */ PortList({9}),
        /* 16 */ PortList({10}),
        /* 17 */ PortList({23}),
        /* 18 */ PortList({24}),
        /* 19 */ PortList({19}),
        /* 20 */ PortList({20}),
        /* 21 */ PortList({21}),
        /* 22 */ PortList({22}),
        /* 23 */ PortList({17}),
        /* 24 */ PortList({18}),
        /* 25 */ PortList({31}),
        /* 26 */ PortList({32}),
        /* 27 */ PortList({27}),
        /* 28 */ PortList({28}),
        /* 29 */ PortList({29}),
        /* 30 */ PortList({30}),
        /* 31 */ PortList({25}),
        /* 32 */ PortList({26})
    };   

    // ---------------------------------------------------------------------------

    class REDDRAGON_SUPPORT {
    public:
        // return port discriminator based on frequency
        static UTL::RF_PORT_DISCRIMINATOR GetRcvPortDiscriminator(const double frequency, const int harmonic);
        static int GetSplitModePairedPort(int sourcePort);
        static void SetSweptMeasureReadData(SweptMeasureReadDataStruct* SweptMeasureData);
        static SweptMeasureReadDataStruct GetSweptMeasureReadData();
        static double GetSourceTargetLevel (const double level, const double frequency, const RF_PERFORMANCE performance);
        static UTL::RF_SRC_PATH GetSourcePath (const double level, const double frequency, const bool linearity);
        static bool IsDirectV2PCalPair(int port1, int port2);
        static bool IsEdvtV2PCalPair(int port1, int port2);
        static int  ReturnEdvtV2PCalPair(int port1);
        static std::vector<int> RetrieveDerivationPath(bool isSwept, int port1, int port2);
        static void PopulateDerivationPath(bool isSwept, int port1, int port2, int portDeriv);        
    
        static void SetRDVersion (int version);
        static int GetRDVersion();
        static bool isRD6();
        static bool isRD6Port(int port, int optPort = 0, bool is2Port = false);
        //Get a FilterCombo number to use based on passed in params and the FCParams (rules) object
        static int GetFilterComboFromParams (double frequencyUsed, const FCParams * paramsObj, bool preferred);
        
        //Determine whether a passed in Filter Combo supports the passed in frequency
        static bool DoesFCSupportThisFreq (int filter_combo, double freq, const FCParams * paramsObj, bool isVector = false);
        
        //Get the SetMeasure friendly params to use based on filter combo number
        static void GetIFParamsFromFC(int filter_combo, double &filterFreq, RF_FILTER_TYPE &filterType, double &diplexerFreq);

        static std::map<double, std::vector<double>> GetSourceLevels(bool linearity);

    };
        
    // ---------------------------------------------------------------------------

} // namespace REDDRAGON
