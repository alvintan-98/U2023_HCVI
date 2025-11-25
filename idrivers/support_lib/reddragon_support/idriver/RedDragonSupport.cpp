#include "RedDragonSupport.h"
#include "support_lib/rf/rfLicenseSupport.h"

#include <algorithm>

using namespace UTL;
using namespace REDDRAGON;

namespace {

    // ---------------------------------------------------------------------------
    //typedef REDDRAGON::RedDragon_Port_Mapping_PortList PortList;
    std::vector<int> derivPathMapVector[32][32];  //Multi-S derivation map portA:portB
    std::vector<int> derivPathMapSwept[32][32];
    //RFS::LicenseSupport RD6_16("RD6_16"); //potential future license support for 16 ports?

    // ---------------------------------------------------------------------------
    // REDDRAGON_SUPPORT::GetRcvPortDiscriminator()
    // return port discriminator based on frequency
    // ---------------------------------------------------------------------------
    SweptMeasureReadDataStruct SweptMeasureReadData;
    int REDDRAGON_VERSION = 8; //Identifier for RD version- RD6, RD8, RD12?

    double level_list[REDDRAGON_SOURCE_LEVELS] = { 10, 7, 4, 1, -2, -5, -8, -11, -14, -17, -20, -23, -26, -29, -32, -35, -38, -41, -44, -47, -50, -53, -56 };

        // source paths for high linearity per frequency (dB)       
    static const unsigned short paths_lin[REDDRAGON_SOURCE_LEVELS][REDDRAGON_SOURCE_FREQUENCIES] = {
            // frequency (> GHz)
            // 0,  1,  2,  3,  4,  5,  6,  7,  8, 8.5,9.5, 10   //level (> than)
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, // 10
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, //  7
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, //  4
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, //  1
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, // -2
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, // -5
            {  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1 }, // -8
            {  2,  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1 }, // -11
            {  2,  2,  2,  2,  2,  2,  1,  1,  1,  1,  1,  1 }, // -14
            {  4,  2,  2,  2,  2,  2,  2,  1,  2,  1,  1,  1 }, // -17
            {  4,  4,  4,  2,  2,  2,  2,  2,  2,  2,  1,  1 }, // -20
            {  4,  4,  4,  2,  2,  2,  2,  2,  2,  2,  1,  1 }, // -23
            {  4,  4,  4,  4,  2,  2,  2,  2,  2,  2,  2,  2 }, // -26
            {  4,  4,  4,  4,  4,  2,  2,  2,  2,  2,  2,  2 }, // -29
            {  4,  4,  4,  4,  4,  4,  2,  2,  2,  2,  2,  2 }, // -32
            {  4,  4,  4,  4,  4,  4,  4,  2,  2,  2,  4,  4 }, // -35
            {  4,  4,  4,  4,  4,  4,  4,  4,  2,  4,  4,  4 }, // -38
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -41
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -44
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -47
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -50
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -53
            {  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4 }, // -56
        };

        const int NUM_FREQS_EVM = 13;
        const int NUM_LEVELS_EVM = 37;

        static const unsigned short paths_snr_evm[NUM_LEVELS_EVM][NUM_FREQS_EVM] = {                      
            // frequency (> GHz) MK updated >4,6,7,8Ghz 5/5/21: backed out <1Ghz due to srcSplitVrf low cpk at 200Mhz
            // 0,  1,  2,  3,  4,  5,  6,  7,  7.2,  8, 8.5, 9.5,10    // pk level (> than)
            {  3,  3,  3,  3,  2,  1,  1,  1,    1,  1,  1,  1,  1 },  //  14
            {  3,  3,  3,  3,  2,  2,  1,  1,    1,  1,  1,  1,  1 },  //  13
            {  3,  3,  3,  3,  2,  2,  1,  1,    1,  1,  1,  1,  1 },  //  12 //base line 7
            {  3,  3,  3,  3,  2,  2,  2,  1,    1,  1,  1,  1,  1 },  //  11
            {  3,  3,  3,  3,  2,  2,  2,  2,    1,  1,  1,  1,  1 },  //  10
            {  3,  3,  3,  3,  2,  2,  2,  2,    1,  1,  1,  1,  1 },  //  9
            {  3,  3,  3,  3,  3,  2,  2,  2,    1,  1,  1,  1,  1 },  //  8
            {  3,  3,  3,  3,  3,  3,  2,  2,    1,  1,  1,  1,  1 },  //  7  //baseline for 8
            {  3,  3,  3,  3,  3,  3,  3,  3,    1,  1,  1,  1,  1 },  //  6
            {  3,  3,  3,  3,  3,  3,  3,  3,    1,  2,  1,  1,  1 },  //  5  
            {  3,  3,  3,  3,  3,  3,  3,  3,    1,  2,  1,  1,  1 },  //  4  //final change
            {  3,  3,  3,  3,  3,  3,  3,  3,    3,  2,  1,  1,  1 },  //  3
            {  3,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  //  2
            {  3,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  //  1
            {  3,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  //  0
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -1
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -2
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -3
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -4
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -5
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -6
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -7
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -8
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -9
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -10
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -11
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -12
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -13
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -14
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -15
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -16
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -17
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -18
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -19
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -20
            {  4,  3,  3,  3,  3,  3,  3,  3,    3,  3,  1,  1,  1 },  // -21
            {  4,  4,  4,  4,  4,  4,  4,  4,    4,  4,  3,  1,  1 }   // -21 -> -120 
        };
        //here we use the High SNR EVM table
        static double levelListEVM[NUM_LEVELS_EVM] = { 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16, -17, -18, -19, -20, -21, -120 };
        static double freqListEVM[NUM_FREQS_EVM] = { 0, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 7.2e9, 8e9, 8.5e9, 9.5e9, 10e9 };            
};

RF_PORT_DISCRIMINATOR REDDRAGON_SUPPORT::GetRcvPortDiscriminator(const double freq,const int harmonic)
{
   //limit to 10 Harmonics
   //If the measure range is extended below 600Mhz we may need to add to the table
   int harm =harmonic;
   if (harm >10) 
      harm = 10;

    //std::cout<<"GetRcvPortDiscriminator. Freq "  <<  freq  << "\tHarmonic: " << harmonic  << std::endl;
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    for (auto const &descRule:DescriminatorSelectionRuleTable) 
    {
        if ((descRule.harmonic == harm) && (freq * harmonic >= descRule.frequency))
        {
            discriminator = descRule.discriminator;
            break; // out of for loop
        }
    }

   // std::cout<<"GetRcvPortDiscriminator. Freq "  <<  freq  << "\tHarmonic: " << harmonic  << "\tDiscriminator: " << discriminator  <<std::endl;
    return discriminator;
}


// ---------------------------------------------------------------------------
// REDDRAGON_SUPPORT::GetSplitModePairedPort(int sourcePort)
// This function returns the paired split mode channel for the given channel.
// ---------------------------------------------------------------------------
int REDDRAGON_SUPPORT::GetSplitModePairedPort(int sourcePort)
{            
    static const int split_port[32] = {
    //   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
        15, 16, 13, 14, 11, 12,  9, 10,  7,  8,  5,  6,  3,  4,  1,  2, 31, 32, 29, 30, 27, 28, 25, 26, 23, 24, 21, 22, 19, 20, 17, 18
    };
    return split_port[sourcePort-1];
}

void REDDRAGON_SUPPORT::SetSweptMeasureReadData(REDDRAGON::SweptMeasureReadDataStruct* SweptMeasureData)
{
    SweptMeasureReadData = *SweptMeasureData;
}

REDDRAGON::SweptMeasureReadDataStruct REDDRAGON_SUPPORT::GetSweptMeasureReadData()
{
    return SweptMeasureReadData;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::GetSourceTargetLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the initial DUT level based on level and frequency. The DUT DSA is then used to get to the real user requested value
// This is done to improve EVM when doing power sweeps
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double REDDRAGON_SUPPORT::GetSourceTargetLevel (const double level, const double frequency, const RF_PERFORMANCE performance)
{

    const int NUM_FREQS = 12;
    const int NUM_LEVELS_HIGH_SNR = 38;
    const int NUM_LEVELS_HIGH_LIN = 2; //target level only used for path 4 in high lin (lower levels)
    static double InputLevelList_HighSNR[NUM_LEVELS_HIGH_SNR] = { 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -5, -6,-7, -8, -9, -10, -11, -12, -13, -14, -15, -16, -17, -18, -19, -20, -21, -47, -120 };
    static double InputLevelList_HighLin[NUM_LEVELS_HIGH_LIN] = {-55, -120};
    
    static double freqList[NUM_FREQS] = { 0, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9, 8.5e9, 9.5e9, 10e9 };

    static const double TargetLevels_HighSNR[NUM_LEVELS_HIGH_SNR][NUM_FREQS] = {
        // frequency (> GHz)  MK modified >4,5,6,7,8Ghz 5/5/21: backed out <1Ghz due to srcSplitVrf low cpk at 200Mhz
        //  0,  1,  2,  3,  4,  5,  6,  7,  8, 8.5,9.5, 10    // level (> than)
        {  15, 15, 15, 15, 15, 15, 15, 15, 15, 15,  15, 15 },  //  14
        {  14, 14, 14, 14, 13, 13, 13, 13, 13, 14,  14, 14 },  //  13
        {  13, 13, 13, 13, 12, 12, 12, 12, 12, 13,  13, 13 },  //  12
        {  12, 12, 12, 12, 11, 11, 11, 11, 11, 12,  12, 12 },  //  11
        {  11, 11, 11, 11, 10, 10, 10, 10, 10, 12,  12, 12 },  //  10
        {  11, 11, 11, 11,  9, 10,  9,  9,  9, 12,  12, 12 },  //  9
        {  11, 11, 11, 11,  8,  9,  8,  9,  8, 12,  12, 12 },  //  8
        {  11, 11, 11, 11,  7,  8,  7,  9,  7, 12,  12, 12 },  //  7
        {  11, 11, 11, 11,  6,  7,  6,  6,  6, 11,  7,   7 },  //  6
        {  11, 11, 11, 11,  6,  7,  6,  5,  5, 10,  6,   6 },  //  5
        {  11, 11, 11, 11,  6,  7,  6,  4,  5,  9,  5,   5 },  //  4
        {  11, 11, 11, 11,  6,  7,  6,  3,  4,  8,  4,   4 },  //  3
        {  11, 11, 11, 11,  6,  7,  6,  3,  3,  7,  3,   3 },  //  2
        {  11, 11, 11, 11,  6,  7,  6,  3,  3,  6,  2,   2 },  //  1
        {  11, 11, 11, 11,  6,  7,  6,  3,  3,  5,  1,   1 },  //  0
        {   0, 11, 11, 11,  6,  7,  6,  3,  3,  4,  0,   0 },  // -1
        {   0, 11, 11, 11,  6,  7,  6,  3,  3,  3, -1,  -1 },  // -2
        {   0, 11, 11, 11,  6,  7,  6,  3,  3,  2, -2,  -2 },  // -3
        {   0, 11, 11, 11,  6,  7,  6,  3,  3,  1, -3,  -3 },  // -4
        {   0, 11, 11, 11,  6,  7,  6,  3,  3,  0, -4,  -4 },  // -5
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -1, -5,  -5 },  // -6
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -2, -6,  -6 },  // -7
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -3, -7,  -7 },  // -8
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -4, -8,  -8 },  // -9
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -5, -9,  -9 },  // -10
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -6, -10,-10 },  // -11
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -7, -11,-11 },  // -12
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -8, -13,-13 },  // -13
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -9, -14,-14 },  // -14
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-15,-15 },  // -15
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-16,-16 },  // -16
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-17,-17 },  // -17
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-18,-18 },  // -18
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-19,-19 },  // -19
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-20,-20 },  // -20
        {   0, 11, 11, 11,  6,  7,  6,  3,  3, -10,-20,-20 },  // -21
        {   0,  0,  0,  0,  0,  0,-10,-10,-10, -20,-20,-20 },  // -21 -> -47
        { -47,-47,-47,-47,-47,-47,-47,-47,-47, -25,-25,-25 }   // -47 -> -120   
    };      
    
    //if high linearity is using target level, it must be path 4, only 1 target level for each frequency
    //                                               0    1    2    3    4    5   6     7    8    9   10
    static const double TargetLevels_HighLin[NUM_LEVELS_HIGH_LIN][NUM_FREQS] = 
    {
       // frequency (> GHz)
       //  0,   1,   2,   3,   4,   5,   6,   7,   8, 8.5,  9.5, 10   // level (> than)
        {-17, -20, -20, -26, -29, -32, -35, -38, -41, -40, -40, -40}, // -55
        {-47, -47, -47, -47, -47, -47, -47, -47, -47, -45, -45, -45}  // -55 -> -120
    };

    //get frequency index
    int frequency_index = NUM_FREQS - 1;
    for (; frequency_index >= 0; --frequency_index)
        if (frequency > freqList[frequency_index])
            break;

    if (performance == RF_PERFORMANCE_HIGH_SNR)
    {
        //get level index
        int level_index = 0;
        for (; level_index < NUM_LEVELS_HIGH_SNR - 1; ++level_index)
            if (level > InputLevelList_HighSNR[level_index])
                break;
 
        //If user wants >+15dBm, let them have it
        if (level_index == 0  && level > InputLevelList_HighSNR[0])
            return level;
        else             
            return TargetLevels_HighSNR[level_index][frequency_index];
    }
    else
    {
        //get level index
        int level_index = 0;
        for (; level_index < NUM_LEVELS_HIGH_LIN - 1; ++level_index)
            if (level > InputLevelList_HighLin[level_index])
                break;
           
        return TargetLevels_HighLin[level_index][frequency_index];
    }
 
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::GetSourcePath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the source path based on level and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_SRC_PATH REDDRAGON_SUPPORT::GetSourcePath (const double level, const double frequency, const bool linearity)
{
    if (linearity)
    {
        // find frequency index
        unsigned short frequency_index = (unsigned short)((frequency + 1e9) / 1e9) - 1;

        // find level index, based on (level > level_list[index]?), then go back one. 
        // according to Jim, this is how to properly represent the func spec table for high linearity
        int level_index = 1;
        for (; level_index <  REDDRAGON_SOURCE_LEVELS; ++level_index)
            if (level > level_list[level_index])
                break;
                
        level_index--;
    
        return (RF_SRC_PATH)paths_lin[level_index][frequency_index];
    }
    else //new high SNR mode with focus on EVM performance
    {
        int level_index = 0;
        for (; level_index < NUM_LEVELS_EVM - 1; level_index++)
            if (level > levelListEVM[level_index])
                break;

        int frequency_index = NUM_FREQS_EVM - 1;
        for (; frequency_index >= 0; frequency_index--)
            if (frequency > freqListEVM[frequency_index])
                break;

        return (RF_SRC_PATH)paths_snr_evm[level_index][frequency_index];
      
    }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::IsDirectV2PCalPair()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGON_SUPPORT::IsDirectV2PCalPair(int port1, int port2)
{    
    BoolS isDirect = false;

    for (PortList::const_iterator portIter(portPairsBase[port1].begin()), pEnd(portPairsBase[port1].end()); portIter != pEnd; ++portIter) 
    {
        int const pPair(*portIter);
    
        if (pPair == port2)
        {
            isDirect = true;
            break;
        }
    }
    return isDirect;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::IsEdvtV2PCalPair()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGON_SUPPORT::IsEdvtV2PCalPair(int port1, int port2)
{    
    BoolS isDirect = false;

    for (PortList::const_iterator portIter(portPairsEdvt[port1].begin()), pEnd(portPairsEdvt[port1].end()); portIter != pEnd; ++portIter) 
    {
        int const pPair(*portIter);
    
        if (pPair == port2)
        {
            isDirect = true;
            break;
        }
    }
    return isDirect;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::ReturnEdvtV2PCalPair()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_SUPPORT::ReturnEdvtV2PCalPair(int port1)
{    
    int port2 = port1;

    for (PortList::const_iterator portIter(portPairsEdvt[port1].begin()), pEnd(portPairsEdvt[port1].end()); portIter != pEnd; ++portIter) 
    {
        int const pPair(*portIter);
    
        port2 = pPair;
        break;
    }
    return port2;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::PopulateDerivationPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_SUPPORT::PopulateDerivationPath(bool isSwept, int port1, int port2, int portDeriv)
{    
    if(isSwept)
    {
        //Always populate first entry
        if ( derivPathMapSwept[port1-1][port2-1].size() == 0)
        {
            derivPathMapSwept[port1-1][port2-1].push_back(portDeriv-1);        
        }
        else
        {
            //Check that this isn't a duplicate
            if (std::find( derivPathMapSwept[port1-1][port2-1].begin(), derivPathMapSwept[port1-1][port2-1].end(), portDeriv-1) == derivPathMapSwept[port1-1][port2-1].end() )
                derivPathMapSwept[port1-1][port2-1].push_back(portDeriv-1);
            //else
            //    std::cout << "PopulateDerivationPath NOT adding " << portDeriv << " as it is a duplicate entry.\n";
        }
    }
    else //isVector
    {
        //Always populate first entry
        if ( derivPathMapVector[port1-1][port2-1].size() == 0)
        {
            derivPathMapVector[port1-1][port2-1].push_back(portDeriv-1);        
        }
        else
        {
            //Check that this isn't a duplicate
            if (std::find( derivPathMapVector[port1-1][port2-1].begin(), derivPathMapVector[port1-1][port2-1].end(), portDeriv-1) == derivPathMapVector[port1-1][port2-1].end() )
                derivPathMapVector[port1-1][port2-1].push_back(portDeriv-1);
            //else
            //    std::cout << "PopulateDerivationPath NOT adding " << portDeriv << " as it is a duplicate entry.\n";
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::RetrieveDerivationPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::vector<int> REDDRAGON_SUPPORT::RetrieveDerivationPath(bool isSwept, int port1, int port2)
{                
    //if (_debug) std::cout << "RetrieveDerivationPath: " << port1 << " & " << port2 << "\n";
    if(isSwept)
        return derivPathMapSwept[port1-1][port2-1];
    else //isVector
        return derivPathMapVector[port1-1][port2-1];
}


// ---------------------------------------------------------------------------

void REDDRAGON_SUPPORT::SetRDVersion (int version)
{
    REDDRAGON_VERSION = version;
}

// ---------------------------------------------------------------------------

int REDDRAGON_SUPPORT::GetRDVersion()
{
    return REDDRAGON_VERSION;
}

// ---------------------------------------------------------------------------

bool REDDRAGON_SUPPORT::isRD6()
{
    return REDDRAGON_VERSION == 6;
}

// ---------------------------------------------------------------------------

bool REDDRAGON_SUPPORT::isRD6Port(int port, int optPort, bool is2Port)
{
    //restrict multiport pairs
    if(is2Port && !IsDirectV2PCalPair(port, optPort))
        return false;
    
    //potential future license support for 16 ports?
    //const unsigned numLicenseNeeded(1);
    //unsigned numRD8License = RD6_16.CheckAndAcquireLicenses(numLicenseNeeded);
    
    //license to unrestrict RD6 ports
    //if(numRD8License >= numLicenseNeeded)
    //    return true;
    
    int numPorts = RF_PORT_NUM - 1;
    
    //otherwise only half the ports are available
    return port <= numPorts/2 && optPort <= numPorts/2;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::GetFilterComboFromParams()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_SUPPORT::GetFilterComboFromParams (double freqUsed, const FCParams * paramsObj, bool default_fc)
{
    const int num_freqs = 3;
    bool iswdsp = (paramsObj[REDDRAGON_TOTAL_FILTER_COMBOS - 1].minFreq != 0);
    //Default filter table for WDSP
    double default_filter_wdsp[2][num_freqs] =
    {
      { 10e6, 600e6,    11e9  }, // freq                                                                                                  
      {   17,     9,      9  }, // filter number
    };
    int filterCombo = -1;

    //get the filter combo to be used based on passed in parameters (using default FC at input frequency)
    if (default_fc && iswdsp) // Use default filter combo table only for WDSP
    {
      for (int freqindex = 1; freqindex < num_freqs; freqindex++)
      {
        if(freqUsed >= default_filter_wdsp[0][freqindex - 1] && freqUsed < default_filter_wdsp[0][freqindex])
        {
          filterCombo = default_filter_wdsp[1][freqindex - 1];
          break;
        }
      }
    }
    else { //use the first filter combo in range
      for (int i = 0; i < REDDRAGON_TOTAL_FILTER_COMBOS; i++)
      {
        if (freqUsed >= paramsObj[i].minFreq && freqUsed < paramsObj[i].maxFreq)
        {
            filterCombo = paramsObj[i].FilterCombo; //find the first FC in frequency range
            break;
        }
      }
    }
    return filterCombo;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::DoesFCSupportThisFreq()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGON_SUPPORT::DoesFCSupportThisFreq (int filter_combo, double freq, const FCParams * paramsObj, bool isVector)
{
    if (filter_combo < 1)
        return false;
    else if(isVector)
        return freq >= paramsObj[filter_combo - 1].minFreq && freq < paramsObj[filter_combo - 1].maxFreq;
    else 
        return freq >= paramsObj[filter_combo - 1].minFreq && freq <= paramsObj[filter_combo - 1].maxFreq;    
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_SUPPORT::GetIFParamsFromFC()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_SUPPORT::GetIFParamsFromFC (int filter_combo, double &filterFreq, RF_FILTER_TYPE &filterType, double &diplexerFreq)
{
   
    IFFilterCombo selectedCombo = filterCombos[filter_combo - 1];   
    /////////////////////
    //populate diplexer frequency from requested filter combo
    switch (selectedCombo.diplexer)
    {
        case RF_PORT_DIPLEXER_7MHZ:
            diplexerFreq = 7e6;
            break;
        case RF_PORT_DIPLEXER_50MHZ:
            diplexerFreq = 50e6;
            break;
        case RF_PORT_DIPLEXER_200MHZ:
            diplexerFreq = 200e6;
            break;
        case RF_PORT_DIPLEXER_400MHZ:
            diplexerFreq = 400e6;
            break; 
        case RF_PORT_DIPLEXER_800MHZ:
            diplexerFreq = 800e6;
            break;
        case RF_PORT_DIPLEXER_3200MHZ:
            diplexerFreq = 3200e6;
            break;
        case RF_PORT_DIPLEXER_BYPASS:
            diplexerFreq = 0;
        default:
            diplexerFreq = 400e6;
            break;
    } 
    
    /////////////////////
    //populate filter frequency and type from requested filter combo
    switch (selectedCombo.portFilter)
    {
        case RF_RD_FILTER_BP_1MHZ:
            filterType = RF_FILTER_BAND_PASS;
            filterFreq = 1e6;
            break;
        case RF_RD_FILTER_LP_25MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 25e6;
            break;
        case RF_RD_FILTER_LP_50MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 50e6;
            break;
        case RF_RD_FILTER_LP_100MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 100e6;
            break;
        case RF_RD_FILTER_LP_200MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 200e6;
            break;
        case RF_RD_FILTER_LP_1000MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 1000e6;
            break;
        case RF_RD_FILTER_HP_1000MHZ:
            filterType = RF_FILTER_HIGH_PASS;
            filterFreq = 1000e6;
            break;
        case RF_RD_FILTER_BYPASS:
            filterType = RF_FILTER_NONE;
            filterFreq = 0;
            break;           
        default:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 1000e6;
            break;   
    }
   
   
   
}

//Generate Min/Mid/Max Source Level on each source path/for each freq range
std::map<double, std::vector<double>> REDDRAGON_SUPPORT::GetSourceLevels(bool linearity)
{
    std::map<double, std::vector<double>> levelSetup;
    if(linearity)
    {
	 for (unsigned int freqIndex = 0; freqIndex < REDDRAGON_SOURCE_FREQUENCIES; freqIndex++)
	 {
		 std::vector<double> levels;
		 int startPath = 0;
		 double startLevel = 0;
		 for (int levelIndex = 0; levelIndex < REDDRAGON_SOURCE_LEVELS; levelIndex++)
		 {
			 if (levelIndex == 0 || 
				 paths_lin[levelIndex][freqIndex] != startPath ||
				 levelIndex == (REDDRAGON_SOURCE_LEVELS - 1))
			 {
				 if (levelIndex != 0)
				 {
					 double stopLevel = paths_lin[levelIndex][freqIndex] != startPath ? level_list[levelIndex - 1] : level_list[levelIndex];
					 double midLevel = (startLevel + stopLevel) / 2;
					 levels.push_back(startLevel);
					 levels.push_back(midLevel);
					 levels.push_back(stopLevel);
				 }

				 startPath = paths_lin[levelIndex][freqIndex];
				 startLevel = level_list[levelIndex];
			 }
		 }
		 levelSetup[freqIndex] = levels;
	 }
    }
    else
    {
        for (unsigned int freqIndex = 0; freqIndex < REDDRAGON_SOURCE_FREQUENCIES; freqIndex++)
        {
            std::vector<double> levels;
            int startPath = 0;
            double startLevel = 0;
            for (int levelIndex = 0; levelIndex < NUM_LEVELS_EVM; levelIndex++)
            {
                if (levelIndex == 0 || 
                    paths_snr_evm[levelIndex][freqIndex] != startPath ||
                    levelIndex == (REDDRAGON_SOURCE_LEVELS - 1))
                {
                    if (levelIndex != 0)
                    {
                        double stopLevel = paths_snr_evm[levelIndex][freqIndex] != startPath ? levelListEVM[levelIndex - 1] : levelListEVM[levelIndex];
                        double midLevel = (startLevel + stopLevel) / 2;
                        levels.push_back(startLevel);
                        levels.push_back(midLevel);
                        levels.push_back(stopLevel);
                    }

                    startPath = paths_snr_evm[levelIndex][freqIndex];
                    startLevel = levelListEVM[levelIndex];
                }
            }
            levelSetup[freqIndex] = levels;
        }
      
    }
	return levelSetup;
}



// ---------------------------------------------------------------------------
