/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// Description: REDDRAGON DCV source file
// inspired from rf32/check/RF32CheckConnectionsAwg.cpp@@/main/UTL_integration/U1909_integration/3

#include "REDDRAGONCheckConnectionsAwg.h"
#include "REDDRAGONCheckTestIDRegistry.h" // for localRegistry[]
#include "testerbus/manager/TesterBusIf.h"
#include "GNUplotSV.h" // GNU Plot Structured Variable Class
#include "DiagCommonSupport.h"  // WriteSVArray
#include "common/support/dspFunctionsSV.h"
#include "support_lib/scpi/SCPI.h"
#include "support_lib/scpi/std_socket.h"
#include "config/pxi_M9336A/M9336A_globals.h"
#include "config/pxi_M9037A/M9037A_globals.h"
#include "UTL_ModDemod.h"

using namespace SCPI;
using namespace LTXC;
using namespace DCV;
using namespace REDDRAGON;

static int gPlotPortsWidth = 33;          // 0=Xaxis, Yaxis=1..32=Ports
static int gPlotTimeDomainLength = 8192;     // Num Samples
static int gPlotFreqDomainLength = 8192/2;     // Num bins
static double gPlotArrayEmptyVal = 0.0;
static int gNumGenFreqPlotArrays = 24;            // EVM(0=G1F1, 1=G2F1, 2=G1F2, 3=G2F2, 4=G1FX, 5=G2FX) NF50(6..11) NFCW(12..17) NFMOD(18..23)

// Arrays for saving plot data to use with plot_tabular_data.py
static FloatS2D TimeDomainG1F1_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F1_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1F2_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F2_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1FX_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2FX_S2D_EVM(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);

static FloatS2D TimeDomainG1F1_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F1_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1F2_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F2_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1FX_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2FX_S2D_NF50(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);

static FloatS2D TimeDomainG1F1_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F1_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1F2_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F2_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1FX_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2FX_S2D_NFCW(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);

static FloatS2D TimeDomainG1F1_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F1_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1F2_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2F2_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG1FX_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);
static FloatS2D TimeDomainG2FX_S2D_NFMOD(gPlotPortsWidth, gPlotTimeDomainLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfTimeDomainS2D(gNumGenFreqPlotArrays);

static FloatS2D FreqDomainG1F1_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F1_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1F2_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F2_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1FX_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2FX_S2D_EVM(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);

static FloatS2D FreqDomainG1F1_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F1_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1F2_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F2_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1FX_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2FX_S2D_NF50(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);

static FloatS2D FreqDomainG1F1_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F1_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1F2_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F2_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1FX_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2FX_S2D_NFCW(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);

static FloatS2D FreqDomainG1F1_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F1_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1F2_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2F2_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG1FX_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);
static FloatS2D FreqDomainG2FX_S2D_NFMOD(gPlotPortsWidth, gPlotFreqDomainLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfFreqDomainS2D(gNumGenFreqPlotArrays);

namespace 
{

    //------------------------
    // DMDx vs PAX Differences
    //------------------------

    int const max2BrickPorts(32);
    char const *pairPortNamesDmdx[max2BrickPorts] =    { "Slot20_RF_3" , "Slot21_RF_4" , "Slot20_RF_1" , "Slot21_RF_2",
                                                         "Slot20_RF_7" , "Slot21_RF_8" , "Slot20_RF_5" , "Slot21_RF_6",
                                                         "Slot20_RF_11", "Slot21_RF_12", "Slot20_RF_9" , "Slot21_RF_10",
                                                         "Slot20_RF_15", "Slot21_RF_16", "Slot20_RF_13", "Slot21_RF_14",
                                                         "Slot20_RF_19", "Slot21_RF_20", "Slot20_RF_17", "Slot21_RF_18",
                                                         "Slot20_RF_23", "Slot21_RF_24", "Slot20_RF_21", "Slot21_RF_22",
                                                         "Slot20_RF_27", "Slot21_RF_28", "Slot20_RF_25", "Slot21_RF_26",
                                                         "Slot20_RF_31", "Slot21_RF_32", "Slot20_RF_29", "Slot21_RF_30"};
    char const *pairPortNamesXseries[max2BrickPorts] = {"Slot228_RF_3" ,"Slot229_RF_4" ,"Slot228_RF_1" ,"Slot229_RF_2",
                                                        "Slot228_RF_7" ,"Slot229_RF_8" ,"Slot228_RF_5" ,"Slot229_RF_6",
                                                        "Slot228_RF_11","Slot229_RF_12","Slot228_RF_9" ,"Slot229_RF_10",
                                                        "Slot228_RF_15","Slot229_RF_16","Slot228_RF_13","Slot229_RF_14",
                                                        "Slot228_RF_19","Slot229_RF_20","Slot228_RF_17","Slot229_RF_18",
                                                        "Slot228_RF_23","Slot229_RF_24","Slot228_RF_21","Slot229_RF_22",
                                                        "Slot228_RF_27","Slot229_RF_28","Slot228_RF_25","Slot229_RF_26",
                                                        "Slot228_RF_31","Slot229_RF_32","Slot228_RF_29","Slot229_RF_30"};
                                                        
    char const *pairPortNamesDmdxRD6[max2BrickPorts/2] =    { "Slot20_RF_3" , "Slot21_RF_4" , "Slot20_RF_1" , "Slot21_RF_2",
                                                         "Slot20_RF_7" , "Slot21_RF_8" , "Slot20_RF_5" , "Slot21_RF_6",
                                                         "Slot20_RF_11", "Slot21_RF_12", "Slot20_RF_9" , "Slot21_RF_10",
                                                         "Slot20_RF_15", "Slot21_RF_16", "Slot20_RF_13", "Slot21_RF_14"};
    char const *pairPortNamesXseriesRD6[max2BrickPorts/2] = {"Slot228_RF_3" ,"Slot229_RF_4" ,"Slot228_RF_1" ,"Slot229_RF_2",
                                                        "Slot228_RF_7" ,"Slot229_RF_8" ,"Slot228_RF_5" ,"Slot229_RF_6",
                                                        "Slot228_RF_11","Slot229_RF_12","Slot228_RF_9" ,"Slot229_RF_10",
                                                        "Slot228_RF_15","Slot229_RF_16","Slot228_RF_13","Slot229_RF_14"};
                                                        
    char const **pairPortNames(pairPortNamesXseries);

    //--------------------------
    // DIGHB vs WDSP Differences
    //--------------------------
    struct DigConnectionsAwgParams 
    {
        StringS hwTypeName;
        REDDRAGON::FCDigSettings digSettings;
      //  double digSampleRate;
      //  unsigned int digNumSamples;
      //  unsigned int digDecimation;
      //  double digLOOffset;
      //  double digFilterFreq;
       // DSPFilterTypeS digFilterType;
    };
    
   //                                                              FilterCombo  LO Offset   Samples   ConverterRate  Decimation  DeciSamples
   REDDRAGON::FCDigSettings const connectionAwgSettings_DigHB =  {         8,    300.0e6,   8192,     320.0e6,          4,         8192};
   
   //                                                              FilterCombo  LO Offset   Samples   ConverterRate  Decimation  DeciSamples
   REDDRAGON::FCDigSettings const connectionAwgSettings_WDSP =  {          9,    -20.0e6,   8192,     1920.0e6,        24,         8192};

  /*  DigConnectionsAwgParams digConnectionsAwgParams[] 
    {
        // hwType    SampleRate    samples decimation   LOOffset filterFreq           filterType 
        { "WDSPDIG",     80.0e6,      8192,        24,   -20.0e6,   400.0e6,    DSP_FILTER_BYPASS   },
        { "DIGHB"  ,     80.0e6,      8192,         4,   300.0e6,   300.0e6,    DSP_FILTER_BANDPASS },
    };*/
    DigConnectionsAwgParams digConnectionsAwgParams[] 
    {
        // hwType       digSettings
        { "WDSPDIG",     connectionAwgSettings_WDSP },
        { "DIGHB"  ,     connectionAwgSettings_DigHB },
    };
    
    

    //-------------------------------------
    // characterization parameters defaults
    //-------------------------------------
    
    IntS const      SELECTED_PORT_NUM_DEF(-1);
    IntS const      SELECTED_GEN_OPT_NUM_DEF(0);
    IntS const      SELECTED_CARRIER_FREQ_NUM_DEF(0);
    FloatS const    SELECTED_CARRIER_FREQ_DEF(0);

    BoolS const     PLOT_TO_SCREEN_DEF(false);
    BoolS const     PLOT_TO_FILE_DEF(true);
    BoolS const     PAUSE_FOR_SCREEN_PLOT_ZOOMING(false);

    BoolS const     ENABLE_EVM_DEF(true);
    BoolS const     ENABLE_NOISE_FLOOR_50OHM_DEF(true);
    BoolS const     ENABLE_NOISE_FLOOR_CW_DEF(true);
    BoolS const     ENABLE_NOISE_FLOOR_MOD_DEF(true);

    FloatS const    TIME_SKEW_RESOLUTION_DEF(10.0); // ps
    FloatS const    PHASE_SKEW_RESOLUTION_DEF(0.05); // degree
    FloatS const    AMPLITUDE_SKEW_RESOLUTION_DEF(0.1); // %
    IntS const      MEAS_PATH_INDEX_DEF(4);
    UnsignedS const AVERAGEUTPS_DEF(64);

    FloatS const    TARGET_DIG_LEVEL_DEF(-3.0); // dBm
    FloatS const    CHARATERIZATION_SOURCE_LEVEL(0.0); // dBm
    BoolS const     ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF(false);
    FloatS const    SOURCELEVEL_MAX_DEF(10.0); // dBm
    FloatS const    FREQ_SLOPE_DEF(-1.0); // dBm/GHz

 
}

void REDDRAGONCheckConnectionsAwg::InitParams() // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::InitParams", "ENTER");

    // Arrays of S2Ds
    ArrayOfTimeDomainS2D[0]=TimeDomainG1F1_S2D_EVM;
    ArrayOfTimeDomainS2D[1]=TimeDomainG2F1_S2D_EVM;
    ArrayOfTimeDomainS2D[2]=TimeDomainG1F2_S2D_EVM;
    ArrayOfTimeDomainS2D[3]=TimeDomainG2F2_S2D_EVM;
    ArrayOfTimeDomainS2D[4]=TimeDomainG1FX_S2D_EVM;
    ArrayOfTimeDomainS2D[5]=TimeDomainG2FX_S2D_EVM;

    ArrayOfTimeDomainS2D[6]=TimeDomainG1F1_S2D_NF50;
    ArrayOfTimeDomainS2D[7]=TimeDomainG2F1_S2D_NF50;
    ArrayOfTimeDomainS2D[8]=TimeDomainG1F2_S2D_NF50;
    ArrayOfTimeDomainS2D[9]=TimeDomainG2F2_S2D_NF50;
    ArrayOfTimeDomainS2D[10]=TimeDomainG1FX_S2D_NF50;
    ArrayOfTimeDomainS2D[11]=TimeDomainG2FX_S2D_NF50;

    ArrayOfTimeDomainS2D[12]=TimeDomainG1F1_S2D_NFCW;
    ArrayOfTimeDomainS2D[13]=TimeDomainG2F1_S2D_NFCW;
    ArrayOfTimeDomainS2D[14]=TimeDomainG1F2_S2D_NFCW;
    ArrayOfTimeDomainS2D[15]=TimeDomainG2F2_S2D_NFCW;
    ArrayOfTimeDomainS2D[16]=TimeDomainG1FX_S2D_NFCW;
    ArrayOfTimeDomainS2D[17]=TimeDomainG2FX_S2D_NFCW;

    ArrayOfTimeDomainS2D[18]=TimeDomainG1F1_S2D_NFMOD;
    ArrayOfTimeDomainS2D[19]=TimeDomainG2F1_S2D_NFMOD;
    ArrayOfTimeDomainS2D[20]=TimeDomainG1F2_S2D_NFMOD;
    ArrayOfTimeDomainS2D[21]=TimeDomainG2F2_S2D_NFMOD;
    ArrayOfTimeDomainS2D[22]=TimeDomainG1FX_S2D_NFMOD;
    ArrayOfTimeDomainS2D[23]=TimeDomainG2FX_S2D_NFMOD;

    ArrayOfFreqDomainS2D[0]=FreqDomainG1F1_S2D_EVM;
    ArrayOfFreqDomainS2D[1]=FreqDomainG2F1_S2D_EVM;
    ArrayOfFreqDomainS2D[2]=FreqDomainG1F2_S2D_EVM;
    ArrayOfFreqDomainS2D[3]=FreqDomainG2F2_S2D_EVM;
    ArrayOfFreqDomainS2D[4]=FreqDomainG1FX_S2D_EVM;
    ArrayOfFreqDomainS2D[5]=FreqDomainG2FX_S2D_EVM;

    ArrayOfFreqDomainS2D[6]=FreqDomainG1F1_S2D_NF50;
    ArrayOfFreqDomainS2D[7]=FreqDomainG2F1_S2D_NF50;
    ArrayOfFreqDomainS2D[8]=FreqDomainG1F2_S2D_NF50;
    ArrayOfFreqDomainS2D[9]=FreqDomainG2F2_S2D_NF50;
    ArrayOfFreqDomainS2D[10]=FreqDomainG1FX_S2D_NF50;
    ArrayOfFreqDomainS2D[11]=FreqDomainG2FX_S2D_NF50;

    ArrayOfFreqDomainS2D[12]=FreqDomainG1F1_S2D_NFCW;
    ArrayOfFreqDomainS2D[13]=FreqDomainG2F1_S2D_NFCW;
    ArrayOfFreqDomainS2D[14]=FreqDomainG1F2_S2D_NFCW;
    ArrayOfFreqDomainS2D[15]=FreqDomainG2F2_S2D_NFCW;
    ArrayOfFreqDomainS2D[16]=FreqDomainG1FX_S2D_NFCW;
    ArrayOfFreqDomainS2D[17]=FreqDomainG2FX_S2D_NFCW;

    ArrayOfFreqDomainS2D[18]=FreqDomainG1F1_S2D_NFMOD;
    ArrayOfFreqDomainS2D[19]=FreqDomainG2F1_S2D_NFMOD;
    ArrayOfFreqDomainS2D[20]=FreqDomainG1F2_S2D_NFMOD;
    ArrayOfFreqDomainS2D[21]=FreqDomainG2F2_S2D_NFMOD;
    ArrayOfFreqDomainS2D[22]=FreqDomainG1FX_S2D_NFMOD;
    ArrayOfFreqDomainS2D[23]=FreqDomainG2FX_S2D_NFMOD;


    //----------------------------
    // characterization parameters
    //----------------------------

    // Select Limited Task Scope 
    AddCharParameter("SelectedPortNum",         "-1=1st Port ONLY, 0=All, Num=1 to 32",                     SELECTED_PORT_NUM_DEF);
    AddCharParameter("SelectedGenOptNum",       "0=All, Num = GenOpt 1 to 2",                               SELECTED_GEN_OPT_NUM_DEF);
    AddCharParameter("SelectedCarrierFreqNum",  "0=All, 1= 2.40GHz, 2=5.8GHz",                              SELECTED_CARRIER_FREQ_NUM_DEF);
    AddCharParameter("SelectedCarrierFreq",     "0=NA, Frequency in Hz (overrides SelectedCarrierFreqNum)", SELECTED_CARRIER_FREQ_DEF);

    AddCharParameter("PlotToScreen", "Select one condition(GenOptNum and CarrierFreqNum or CarrierFreq): true plots to screen, false does not plot to screen", PLOT_TO_SCREEN_DEF);
    AddCharParameter("PlotToFile",   "Select any condition: true plots Enabled Tests to file, false does not plot to file",                                    PLOT_TO_FILE_DEF);
    AddCharParameter("PauseForScreenPlotZooming",   "true =  pause for zooming screen plots when gnuplot is in /user/tools/LINUX/bin/",                        PAUSE_FOR_SCREEN_PLOT_ZOOMING);

    // Test Enables
    AddCharParameter("Enable_EVM",              "true = enable Evm Test, for the selected conditions - Datalogs and Plots",                                                      ENABLE_EVM_DEF );
    AddCharParameter("Enable_NoiseFloor_50Ohm", "true = enable NoiseFloor Digitizer Input connected to 50 Ohm Termination Test, for the selected conditions - Plots Only", ENABLE_NOISE_FLOOR_50OHM_DEF );
    AddCharParameter("Enable_NoiseFloor_CW",    "true = enable NoiseFloor Continuous Wave Test, for the selected conditions - Plots Only",                         ENABLE_NOISE_FLOOR_CW_DEF );
    AddCharParameter("Enable_NoiseFloor_Mod",   "true = enable NoiseFloor No Pattern Modulation Test, for the selected conditions - Plots Only",                                 ENABLE_NOISE_FLOOR_MOD_DEF );

    // EVM Parameters
    AddCharParameter("TimeSkewResolution",      "EVM test: PicoSeconds 1.0 to 800.0",   TIME_SKEW_RESOLUTION_DEF);
    AddCharParameter("PhaseSkewResolution",     "EVM test: Degrees 0.01 to 1.0",        PHASE_SKEW_RESOLUTION_DEF);
    AddCharParameter("AmplitudeSkewResolution", "EVM test: Percent 0.01 to 5.0",        AMPLITUDE_SKEW_RESOLUTION_DEF);
    AddCharParameter("MeasurePathIndex",        "All tests: 1 to 7",                    MEAS_PATH_INDEX_DEF);
    AddCharParameter("AverageUTPs",             "All tests: 1 to 1024",                 AVERAGEUTPS_DEF);

    // Source Levels
    AddCharParameter("TargetDigLevel",           "All tests: Target Digitizer Level used to calculate the Generator Level, dBm", TARGET_DIG_LEVEL_DEF);
    AddCharParameter("GenLevelMax",              "Generator maximum level, dBm",        SOURCELEVEL_MAX_DEF);

    AddCharParameter("EnableCharacterizeLevelVsFreq",   "true = Enable Characterization of Level vs Frequency: 100MHz to 10GHz", ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF );
    AddCharParameter("CharacterizationGenLevel", "Generator level when Characterizing Level vs Frequency, dBm",                  CHARATERIZATION_SOURCE_LEVEL);
    

    // Handle DMDx vs PAX differences
    bool const isPhx(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
    
    //check an arbitrary non-RD6 port to check if the port license restriction is in place as well
    if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port(17))
        pairPortNames = (isPhx) ? pairPortNamesDmdxRD6 : pairPortNamesXseriesRD6;
    else
        pairPortNames = (isPhx) ? pairPortNamesDmdx : pairPortNamesXseries;

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::InitParams", "EXIT");
}

void REDDRAGONCheckConnectionsAwg::UpdateCharParams() // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::UpdateCharParams", "ENTER");
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input regValues for the characterization parameters.

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::UpdateCharParams", "EXIT");
}

void REDDRAGONCheckConnectionsAwg::TaskSetup() // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::TaskSetup", "ENTER");
    // Hardware setup should be done here.

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and IS_TESTER)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::TaskSetup", "EXIT");
        return;
    }

    // Clear the plot arrays
    REDDRAGON_TRACE("Clearing Time Domain Plot File Arrays", "DO");
    for( int genFreqIndex=0; genFreqIndex<gNumGenFreqPlotArrays; genFreqIndex++ )
    {
        for( int plotWidthIndex=0; plotWidthIndex<gPlotPortsWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gPlotTimeDomainLength; plotLenIndex++ )
                ArrayOfTimeDomainS2D[genFreqIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
    }

    REDDRAGON_TRACE("Clearing Frequency Domain Plot File Arrays", "DO");
    for( int genFreqIndex=0; genFreqIndex<gNumGenFreqPlotArrays; genFreqIndex++ )
    {
        for( int plotWidthIndex=0; plotWidthIndex<gPlotPortsWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gPlotFreqDomainLength; plotLenIndex++ )
                ArrayOfFreqDomainS2D[genFreqIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
    }

    // clear the write update flags
    G1F1Updated = false;
    G2F1Updated = false;
    G1F2Updated = false;
    G2F2Updated = false;
    G1FXUpdated = false;
    G2FXUpdated = false;

    // Char Parameters
    GET_CHAR_PARAM_INT  (SelectedPortNum,           SELECTED_PORT_NUM_DEF, -1, 32);
    GET_CHAR_PARAM_INT  (SelectedGenOptNum,         SELECTED_GEN_OPT_NUM_DEF, 0, 2);
    GET_CHAR_PARAM_INT  (SelectedCarrierFreqNum,    SELECTED_CARRIER_FREQ_NUM_DEF, 0, 2);
    GET_CHAR_PARAM_FLOAT(SelectedCarrierFreq,       SELECTED_CARRIER_FREQ_DEF, 0, 10.0e9);
    GET_CHAR_PARAM_BOOL (PlotToScreen, PLOT_TO_SCREEN_DEF);
    GET_CHAR_PARAM_BOOL (PlotToFile, PLOT_TO_FILE_DEF);
    GET_CHAR_PARAM_BOOL (PauseForScreenPlotZooming, PAUSE_FOR_SCREEN_PLOT_ZOOMING);
    GET_CHAR_PARAM_BOOL (Enable_EVM,              ENABLE_EVM_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_50Ohm, ENABLE_NOISE_FLOOR_50OHM_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_CW,    ENABLE_NOISE_FLOOR_CW_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_Mod,   ENABLE_NOISE_FLOOR_MOD_DEF);
    GET_CHAR_PARAM_FLOAT(TimeSkewResolution,        TIME_SKEW_RESOLUTION_DEF,       1.0, 800.0); // ps
    GET_CHAR_PARAM_FLOAT(PhaseSkewResolution,       PHASE_SKEW_RESOLUTION_DEF,      0.01, 1.0); // degree
    GET_CHAR_PARAM_FLOAT(AmplitudeSkewResolution,   AMPLITUDE_SKEW_RESOLUTION_DEF,  0.01, 5.0); // %
    GET_CHAR_PARAM_INT  (MeasurePathIndex,          MEAS_PATH_INDEX_DEF,            1, 7);
    GET_CHAR_PARAM_INT  (AverageUTPs,               AVERAGEUTPS_DEF,                1, 1024);
    GET_CHAR_PARAM_FLOAT(TargetDigLevel,            TARGET_DIG_LEVEL_DEF,           -100.0, 10.0); // dBm
    GET_CHAR_PARAM_FLOAT(GenLevelMax,               SOURCELEVEL_MAX_DEF,            -100.0, 18.0); // dBm
    GET_CHAR_PARAM_BOOL (EnableCharacterizeLevelVsFreq,   ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF);
    GET_CHAR_PARAM_FLOAT(CharacterizationGenLevel,  CHARATERIZATION_SOURCE_LEVEL,   -100.0, 18.0); // dBm

    // Task Parameters
    GET_TASK_PARAM_BOOL(UseExternalGenerator, false);

    if( 
        (SelectedGenOptNum>0) &&
        ( (SelectedCarrierFreqNum>0) || (SelectedCarrierFreq>0.0) )
      )
    {
        SinglePlotIsSelected = true;
        cout << "SinglePlotIsSelected = " << SinglePlotIsSelected << endl;
    }
    else
    {
        SinglePlotIsSelected = false;
    }

    // Single Plot Selection String
    if(!EnableCharacterizeLevelVsFreq)
    {
        NumFreqs = 2;
        RFFreqsS1D.Resize(NumFreqs);
        RFFreqsS1D[0] = 2.40e9;
        RFFreqsS1D[1] = 5.80e9;
    }
    else
    {
        NumFreqs = 12;
        RFFreqsS1D.Resize(NumFreqs);
        RFFreqsS1D[0] = 0.10e9;
        RFFreqsS1D[1] = 1.00e9;
        RFFreqsS1D[2] = 2.0e9;
        RFFreqsS1D[3] = 2.999e9;
        RFFreqsS1D[4] = 3.0e9;
        RFFreqsS1D[5] = 4.0e9;
        RFFreqsS1D[6] = 5.0e9;
        RFFreqsS1D[7] = 6.0e9;
        RFFreqsS1D[8] = 7.0e9;
        RFFreqsS1D[9] = 8.0e9;
        RFFreqsS1D[10] = 9.0e9;
        RFFreqsS1D[11] = 10.0e9;    
    }
    REDDRAGON_TRACE_VAL(NumFreqs)
    REDDRAGON_TRACE_VAL(RFFreqsS1D[0])
    REDDRAGON_TRACE_VAL(RFFreqsS1D[1])

    if(SelectedCarrierFreqNum>0)
    {
        SelectedFreqStr = FloatS(RFFreqsS1D[SelectedCarrierFreqNum-1]/1e9).GetText();
    }
    else
    {
        SelectedFreqStr = FloatS(RFFreqsS1D[0]/1e9).GetText();
    }
    REDDRAGON_TRACE_VAL(SelectedFreqStr)

    if( SelectedCarrierFreq)
    {
        SelectedFreqStr = FloatS(SelectedCarrierFreq/1e9).GetText();
    }
    REDDRAGON_TRACE_VAL(SelectedFreqStr)
    IntS dotIndex = SelectedFreqStr.Find(".");
    if(dotIndex>=0)
    {
        SelectedFreqGHzStr = SelectedFreqStr.Replace(dotIndex,1,"d");
    }
    else
    {
        SelectedFreqGHzStr = SelectedFreqStr;
    }


    // Trace Pins in Tester
    if (ReddragonTrace) 
    {
        utl_IPinML const &taskFilteredPins(GetTaskFilteredPins());
        for (utl_IPinMLIter pinItr(taskFilteredPins.Begin()); !pinItr.End(); ++pinItr)
            REDDRAGON_TRACE_VAL((*pinItr).GetPinName());
    }


    // Open the AutoCalLoadBoard for use if it is not open
    REDDRAGON_TRACE_VAL(AutoCalLbStatus);
    if (AutoCalLbStatus != RF_AUTOCAL_OK) 
    {
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        REDDRAGON_TRACE("AutoCalLbStatus = RF.OpenAutoCalLoadBoard()", AutoCalLbStatus);
    }
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
        throw TaskIncompleteException("REDDRAGONCheckConnectionsAwg Auto Cal Loadboard Not Open", __FILE__, __LINE__);

    // Common String
    TesterNameStrS = getenv("LTX_TESTER");
    TaskNameS = "RDChkConnectionsAwg";

    // Remove old Plot file
    PlotFilePathS = "/tmp/" + TaskNameS + "Plots/";
    if( PlotToScreen)
        cout << "Find Plot Files in " << PlotFilePathS << endl; 
    if( IO.Exist(PlotFilePathS) )
    {
        // Remove all plot file in directory
        REDDRAGON_TRACE_COUT << "Removing Old Plot Files from " << PlotFilePathS << endl;
        SYS.Command("rm -f " + PlotFilePathS + TaskNameS + "*" );
    }
    else
    {
        // Create directory and change permissions
        REDDRAGON_TRACE_COUT << "Creating Plot File Directory " << PlotFilePathS << endl;
        SYS.Command("mkdir " + PlotFilePathS );
        SYS.Command("chmod 777 " + PlotFilePathS );
    }
    PlotSuffixS = ".txt";

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::TaskSetup", "EXIT");
}

void REDDRAGONCheckConnectionsAwg::DCVTaskExecute() // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::DCVTaskExecute", "ENTER");

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle(GetInternalName());

    if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG(RF_DEBUG_INFO | RF_DEBUG_INFO));

    // Set All RF Hardware to a know default condition
    REDDRAGON_TRACE("RF.Initialize()", "CALL");
    RF.Initialize();
    IF_TESTER TIME.Wait(InitializeDelay);

    // Use Nominal Calfactors
    REDDRAGON_TRACE("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL)", "CALL");
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    // Read Waveform Files
    // could use S1D but arrays will be passed into RF APIs requiring M1D thus leave these as M1D
    FloatM1D iDataM1D, qDataM1D, refDataM1D;

    // TODO change location, common location? for now same as RF32, update makefile
    ReadDataFile(  iDataM1D, "/ltx/unison/dcv/misc/rf32/iData.bin");
    ReadDataFile(  qDataM1D, "/ltx/unison/dcv/misc/rf32/qData.bin");
    ReadDataFile(refDataM1D, "/ltx/unison/dcv/misc/rf32/refData.bin");

    // what is the size of datafiles
    IntS iDataSize = iDataM1D.GetSize();
    IntS qDataSize = qDataM1D.GetSize();
    IntS refDataSize = refDataM1D.GetSize();
    REDDRAGON_TRACE_VAL(iDataSize)
    REDDRAGON_TRACE_VAL(qDataSize)
    REDDRAGON_TRACE_VAL(refDataSize)

    // create sting for the LOOffset
    double sampleRate = 80.0e6;
    unsigned int numSamples = 0;
    unsigned int decimationRatio = 0;
    double LOOffset = 0;
    double filterFreq = 0;
    DSPFilterTypeS filterType;
    GetDigConnectAwgValues(sampleRate, numSamples, decimationRatio, LOOffset, filterFreq, filterType);
    REDDRAGON_TRACE_VAL(LOOffset)
    LOOffsetMHzStr = FloatS(LOOffset/1.0e6).GetText();
    REDDRAGON_TRACE_VAL(LOOffsetMHzStr)
    IntS dotIndex = LOOffsetMHzStr.Find(".");
    if(dotIndex>=0)
    {
        LOOffsetMHzStr = LOOffsetMHzStr.Replace(dotIndex,1,"d");

    }

    //---------
    // PLOTTING 
    //---------
 
   // Write Constellation Reference Points to File
    // Calculate EVM
    REDDRAGON_TRACE("  // Calculate EVM", 0);
    SITE const site(*(ActiveSites.Begin()));
    FloatS SymbolsS = 16;
    FloatS1D RefIdealS1D(refDataM1D[site]);
    FloatS2D ConstellationS2D(SymbolsS * 52, 2);

    FloatS1D rDataS1D(refDataM1D[site]);

    FloatS evmRef(EVM.OfdmEvm(RefIdealS1D, RefIdealS1D, sampleRate, SymbolsS, ConstellationS2D));
    REDDRAGON_TRACE_VAL(evmRef);

    // Plot Ref Constellation
    IntS precisionS = 9;
    if( Enable_EVM)
    {
        // Write a RefConstellation file 
        IntS headerSizeS = ConstellationS2D.GetSize(1);
        StringS1D headersS1D(headerSizeS, "");
        headersS1D[0] = "X";
        headersS1D[1] = "Y";
        StringS plotType = "Constellation";
        StringS PlotFileNameS = PlotFilePathS + TaskNameS +  "_"  + plotType + "_RefPoints" + PlotSuffixS;
        REDDRAGON_TRACE_COUT << "WriteSVArray(" << ConstellationS2D << ", " << headersS1D << ", " << PlotFileNameS << ");" << endl;
        WriteSVArray(ConstellationS2D, headersS1D, PlotFileNameS, "\t", false, 0, precisionS);
    }
            
    // Create Plots for I, Q & Ref Waveforms
    if (PlotToScreen && SinglePlotIsSelected) 
    {
        // Common Waveforms
        pI_Plot = new GNUPlotSV("EVMIDataWaveformPlotFile", "EVM IData Waveform ");
        pQ_Plot = new GNUPlotSV("EVMQDataWaveformPlotFile", "EVM QData Waveform ");
        pR_Plot = new GNUPlotSV("EVMRefDataWaveformPlotFile", "EVM RefData Waveform ");
        pI_Plot->SetPersist();
        pQ_Plot->SetPersist();
        pR_Plot->SetPersist();

        if(ExpandedDatalog)
        {
            pI_Plot->PlotYSeries(0, iDataM1D[site]);
            pQ_Plot->PlotYSeries(0, qDataM1D[site]);
        }

        // Time Domain, Frequency Domain and Constellation
        // create a different name based on GenOption, Carrier Frequency and LOOffse
        SelectionStrS = TesterNameStrS + " GenOpt" + SelectedGenOptNum.GetText() + " RF " + SelectedFreqGHzStr + "GHz LO " + LOOffsetMHzStr +"MHz"; // also used in MeasureEvm as part of plot file name

        pT_Plot =  new GNUPlotSV("EVMTimeDataWaveformPlotFile", "EVM Time Data Waveform: "    + SelectionStrS );
        pTD_Plot = new GNUPlotSV("EVMTimeDomainPlotFile",       "EVM Time Domain Waveform: "  + SelectionStrS );
        pFD_Plot = new GNUPlotSV("EVMFreqDomainPlotFile",       "EVM Freq Domain Waveform: "  + SelectionStrS );
        pC_Plot =  new GNUPlotSV("EVMConstellationPlotFile",    "EVM Constellation Pattern: " + SelectionStrS );
        pTD_Plot->SetBinaryDataFileMode(false);
        pFD_Plot->SetBinaryDataFileMode(false);
        pC_Plot->SetPersist();
        pC_Plot->SetLinesPointsStyle(1); // 0=line, 1=point, 2=linepoint(default)
        pT_Plot->SetPersist();
        pTD_Plot->SetPersist();
        pFD_Plot->SetPersist();

        pTD_NF_50Ohm_Plot = new GNUPlotSV("NF50OhmTimeDataWaveformPlotFile", "NF 50Ohm Time Data Waveform: "                + SelectionStrS );
        pTD_NF_CW_Plot    = new GNUPlotSV("NFCWTimeDataWaveformPlotFile",    "NF CW Time Data Waveform: "                   + SelectionStrS );
        pTD_NF_MOD_Plot   = new GNUPlotSV("NFMODTimeDataWaveformPlotFile",   "NF MOD(No Pattern) Time Data Waveform: "      + SelectionStrS );
        pFD_NF_50Ohm_Plot = new GNUPlotSV("NF50OhmFreqDomainPlotFile",       "NF 50Ohm Freq Domain Waveform: "              + SelectionStrS );
        pFD_NF_CW_Plot    = new GNUPlotSV("NFCWFreqDomainPlotFile",          "NF CW Freq Domain Waveform: "                 + SelectionStrS );
        pFD_NF_MOD_Plot   = new GNUPlotSV("NFMODFreqDomainPlotFile",         "NF MOD(No Pattern) Freq Domain Waveform: "    + SelectionStrS );

        pTD_NF_50Ohm_Plot->SetBinaryDataFileMode(false);
        pTD_NF_CW_Plot->SetBinaryDataFileMode(false);
        pTD_NF_MOD_Plot->SetBinaryDataFileMode(false);
        pFD_NF_50Ohm_Plot->SetBinaryDataFileMode(false);
        pFD_NF_CW_Plot->SetBinaryDataFileMode(false);
        pFD_NF_MOD_Plot->SetBinaryDataFileMode(false);

        pTD_NF_50Ohm_Plot->SetPersist();
        pTD_NF_CW_Plot->SetPersist();
        pTD_NF_MOD_Plot->SetPersist();
        pFD_NF_50Ohm_Plot->SetPersist();
        pFD_NF_CW_Plot->SetPersist();
        pFD_NF_MOD_Plot->SetPersist();

        // Write Constellation Reference Points to File

        // Plot Ref Constellation
        if( Enable_EVM)
        {
            REDDRAGON_TRACE_COUT << "pC_Plot->PlotXYSeries(0, ConstellationS2D, RefPoints );" << endl;
            pC_Plot->PlotXYSeries(0, ConstellationS2D, "Reference" ); 

        }

        // GNUPlotSV object are not reusable (segv in SetPersist() on 2nd call) thus must create/delete per DCVTaskExecute
    }

    FloatS dlogTarget, dlogLoLim, dlogHiLim;
    RFResourceModeS rfRsrcModeS((UseExternalGenerator) ? (RF_DEFAULT_MODE | RF_EXTERNAL) : RF_DEFAULT_MODE);
    REDDRAGON_TRACE_VAL(rfRsrcModeS);

    //---------
    // PIN LOOP
    //---------
    
    // Sequence through the RF Pins
    utl_IPinML const &taskFilteredPins(GetTaskFilteredPins());
    for (utl_IPinMLIter pinItr(taskFilteredPins.Begin()); !pinItr.End(); ++pinItr) 
    {
        // portIndex ( zero based in tester)
        utl_PinSRec const &pinsrec(*pinItr);
        int portIndex(pinsrec.GetBoardChannel() - 1);
        int portNum = pinsrec.GetBoardChannel();
        
        if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port(portNum))
            continue;
        
        REDDRAGON_TRACE_VAL(portIndex);
        REDDRAGON_TRACE_VAL(portNum);

        // Do 1stPort only, if SelectedPortNum is -1 (Skip other PortNums)
        utl_IPinMLIter firstPinItr(taskFilteredPins.Begin());
        utl_PinSRec const &firstpinsrec(*firstPinItr);
        int firstPortNum = firstpinsrec.GetBoardChannel();
        bool isFirstPort = (portNum == firstPortNum); 
        REDDRAGON_TRACE_VAL(firstPortNum);
        REDDRAGON_TRACE_VAL(isFirstPort);
        if( (SelectedPortNum==-1) && !isFirstPort )
        {
            REDDRAGON_TRACE_COUT << "Doing 1st Port Only: Skipping Port " << portNum << endl;
            continue;
        }
        
        // Skip Non-selected Pins
        bool isSelectedPort = (SelectedPortNum == portNum) || (SelectedPortNum == -1);
        REDDRAGON_TRACE_VAL(isSelectedPort);
        if (SelectedPortNum != 0  && !isSelectedPort) 
        {
            cout << "Skipping Non-Selected Port " << portNum << endl;
            continue;
        }

        // Get srcPortM and msrPinM out of arrays
        PinM srcPortM(pinsrec.GetPinName());
        PinM msrPortM(pairPortNames[portIndex]);
        REDDRAGON_TRACE_VAL(srcPortM);
        REDDRAGON_TRACE_VAL(msrPortM);

        // Connect pins on loadboard
        if (IS_TESTER) 
        { // TODO needed because previous call to RF.OpenAutoCalLoadBoard() sets AutoCalLbStatus to sim value RF_AUTOCAL_OK thus skip property call that sets internals
            REDDRAGON_TRACE("RF.ConnectAutoCalLoadBoard(srcPortM, msrPortM, RF_AUTOCAL_THRU_10DB);", "CALL");
            RF.ConnectAutoCalLoadBoard(srcPortM, msrPortM, RF_AUTOCAL_THRU_10DB);
            IF_TESTER TIME.Wait(ALBConnectDelay);
        }

        //----------------------
        // GEN OPTION LOOP
        //----------------------
        
        // Sequence through the Generators/AWGs on the Source Port
        for (UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption) 
        {
            REDDRAGON_TRACE_VAL(portIndex);
            REDDRAGON_TRACE_VAL(generatorOption);

            // Skip Non-Selected Generator Options
            bool isSelectedGenOptNum = (SelectedGenOptNum == generatorOption);
            REDDRAGON_TRACE_VAL(isSelectedGenOptNum);
            if (SelectedGenOptNum != 0  && !isSelectedGenOptNum) 
            {
                cout << "Skipping Non-Selected generatorOption " << generatorOption << endl;
                continue;
            }

            // Define Setup for CW mode for each generatorOption
            REDDRAGON_TRACE("RDefine NL50 Setup for GenOpt ", generatorOption);
            rfSetupCWS = "CW_Setup";
            RFDIAG.DefineSetup(rfSetupCWS, srcPortM, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
            RF.DefineSetup(rfSetupCWS, msrPortM, RF_MEASURE);
            RF.ResolveSetup(rfSetupCWS);
            if (!RFDIAG.GetSetupResolved() && IS_TESTER) 
            {
                REDDRAGON_TRACE("Skipping not resolved RF rfSetupCWS setup for generatorOption", generatorOption);
                continue;
            }

            // Define Setup for EVM and Modulation modes for each generatorOption
            REDDRAGON_TRACE("Define EVM Setup for GenOpt ", generatorOption);
            rfSetupMODS = "MOD_Setup";
            RFDIAG.DefineSetup(rfSetupMODS, srcPortM, RF_SOURCE_MOD, rfRsrcModeS, generatorOption);
            RF.DefineSetup(rfSetupMODS, msrPortM, RF_MEASURE);
            RF.ResolveSetup(rfSetupMODS);
            REDDRAGON_TRACE_VAL(RFDIAG.GetSetupResolved());
            if (!RFDIAG.GetSetupResolved() && IS_TESTER) 
            {
                string awgType = "";
                if (GetInternalName() == "REDDRAGONCheckConnectionsAWG")
                    awgType = "AWG";
                else
                    awgType = "AWGKS";
                string traceString = "No " + awgType + " for generatorOption";
                REDDRAGON_TRACE("Skipping not resolved RF rfSetupMODS setup for generatorOption", generatorOption);
                REDDRAGON_TRACE(traceString,  generatorOption);
                string dlogMessage = awgType + " is not present. Skipping.";
                RF_BRICK brickNum;
                RF_MODULE portModuleNum;
                GetBrickAndModule(msrPortM, brickNum, portModuleNum);
                IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
                TaskPass &= DCV::GenericDlog::DLogPassMessage((int)slotNum, 0/*chan*/, 0/*testId*/, dlogMessage.c_str(), "");;
                continue;
            }
            RF.SelectSetup(rfSetupMODS);
            
            // spr189733 - add AwgKS ext ref chk after KS setup is resolved
            if (GetInternalName() != "REDDRAGONCheckConnectionsAWG" && generatorOption==1 && IS_TESTER)
            {    // just check once, no need to do this for every genOption
                 BoolS noError = PollKSawgErrStatus(generatorOption);
                 RF_BRICK brickNum;
                 RF_MODULE portModuleNum;
                 GetBrickAndModule(msrPortM, brickNum, portModuleNum);                    
                 IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);                 
                 if(!noError)
                 {
                    string dlogMessage = "KSawg found with error(s)!";
                    TaskPass &= DCV::GenericDlog::DLogFailMessage((int)slotNum, 0/*chan*/, 0/*testId*/, dlogMessage.c_str(), "");;
                 }
                 else
                 {
                    // coherency check for extRef presence
                    FloatS rfFreq(5.8 * 1.0e+9);
                    FloatS srcLevel = GetGenLevel(rfFreq);
                    FloatM dynRange = MeasureModulatedTonePower(srcPortM, msrPortM, 
                                      srcLevel, rfFreq, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, RF_PORT_SRC_MODE_A);
                    if  (dynRange[SITE_1] < 50.0)  
                    {
                        // using 128 UTP avgs will drop main tone power to skirt ratio a lot if not coherent
                        string dlogMessage = "KSawg not coherent! Check 10MHz ext ref at the back of PXI cage.";
                        TaskPass &= DCV::GenericDlog::DLogFailMessage((int)slotNum, 0/*chan*/, 0/*testId*/, dlogMessage.c_str(), "");;
                    }                                
                 }
            } //end if (GetInternalName() != "REDDRAGONCheckConnectionsAWG"

            RFPortSrcModeS srcModeS((generatorOption == 2) ? RF_PORT_SRC_MODE_B : RF_PORT_SRC_MODE_A);

            //------------------
            // CARRIER FREQ LOOP
            //------------------

            // Frequencies and Source Levels
            FloatS1D srcLevelS1D(NumFreqs);
            srcLevelS1D[0] = GetGenLevel( RFFreqsS1D[0]);
            srcLevelS1D[1] = GetGenLevel( RFFreqsS1D[1]);
            int loopNumFreqs = NumFreqs;

            // Allow for any single Carrier Frequency
            if( SelectedCarrierFreq>0.0)
            {
                // hijack RFFreqsS1D[0] and set loopNumFreqs to 1
                double rfFreqRef = RFFreqsS1D[0];
                RFFreqsS1D[0]   = SelectedCarrierFreq;
                srcLevelS1D[0] = GetGenLevel(SelectedCarrierFreq);
                SelectedCarrierFreqNum = 1;
                loopNumFreqs = 1;
            }

            for( int fIndex = 0; fIndex<loopNumFreqs; fIndex++)
            {
                FloatS srcLevelS = 0.0;
                if(!EnableCharacterizeLevelVsFreq)
                {
                    srcLevelS = srcLevelS1D[fIndex];
                }
                else
                {
                    srcLevelS = CharacterizationGenLevel;
                }

                FloatS rfFreqS   = RFFreqsS1D[fIndex];
                FloatS fNumS     = fIndex + 1;
                REDDRAGON_TRACE_VAL(srcLevelS);
                REDDRAGON_TRACE_VAL(rfFreqS);

                // Skip Non-Selected SelectedCarrierFreqNum
                bool isTestSkipped(true);
                bool isSelectedCarrierFreqNum = (SelectedCarrierFreqNum == fNumS);
                REDDRAGON_TRACE_VAL(isSelectedCarrierFreqNum);
                if (SelectedCarrierFreqNum != 0  && !isSelectedCarrierFreqNum) 
                {
                    cout << "Skipping Non-Selected CarrierFreqNum " << fNumS << endl;;
                    continue;
                }
                isTestSkipped = false;

                // Set Is flags
                IsG1F1 = IsG2F1 = IsG1F2 = IsG2F2 = IsG1FX = IsG2FX = false;
                if(      generatorOption==1 && fNumS==1 && SelectedCarrierFreq<=0.0) IsG1F1 = true; 
                else if( generatorOption==2 && fNumS==1 && SelectedCarrierFreq<=0.0) IsG2F1 = true;
                else if( generatorOption==1 && fNumS==2 && SelectedCarrierFreq<=0.0) IsG1F2 = true; 
                else if( generatorOption==2 && fNumS==2 && SelectedCarrierFreq<=0.0) IsG2F2 = true; 
                else if( generatorOption==1 && SelectedCarrierFreq>0.0)              IsG1FX = true; 
                else if( generatorOption==2 && SelectedCarrierFreq>0.0)              IsG2FX = true; 

                // Set write Updated flags
                if( generatorOption==1 && fNumS==1 && SelectedCarrierFreq<=0.0) G1F1Updated = true; 
                if( generatorOption==2 && fNumS==1 && SelectedCarrierFreq<=0.0) G2F1Updated = true; 
                if( generatorOption==1 && fNumS==2 && SelectedCarrierFreq<=0.0) G1F2Updated = true; 
                if( generatorOption==2 && fNumS==2 && SelectedCarrierFreq<=0.0) G2F2Updated = true; 
                if( generatorOption==1 && SelectedCarrierFreq>0.0) G1FXUpdated = true; 
                if( generatorOption==2 && SelectedCarrierFreq>0.0) G2FXUpdated = true; 

                //debug
                REDDRAGON_TRACE_COUT << "Is    : " <<  IsG1F1 <<IsG2F1 << IsG1F2 << IsG2F2 << IsG1FX << IsG2FX << endl;
                REDDRAGON_TRACE_COUT << "Update: " <<  G1F1Updated << G2F1Updated << G1F2Updated << G2F2Updated << G1FXUpdated << G2FXUpdated << endl;

                StringS rfFreqGHzStr = FloatS(rfFreqS/1e9).GetText();
                IntS dotIndex = rfFreqGHzStr.Find(".");
                if(dotIndex>=0)
                {
                    rfFreqGHzStr = rfFreqGHzStr.Replace(dotIndex,1,"d");
                }

                LoopConditionStrS = "GenOpt" + generatorOption.GetText() + "_RF_" + rfFreqGHzStr + "GHz_" + "LO_" + LOOffsetMHzStr + "MHz_" + TesterNameStrS; // also used in MeasurEvm as part of plot file name

                StringS conditonStrS = "GenOpt=" + generatorOption.GetText() + ", GenFreq" + fNumS.GetText() + "=" + rfFreqS.GetText() + ", GenLevel" + fNumS.GetText() + "=" + srcLevelS.GetText(); // used in dlog comments

                //--------------------------------------------------------------------------------------------------
                // EVM TEST
                //--------------------------------------------------------------------------------------------------
                double optTimeSkew = 0.0; // seconds
                double optPhaseSkew = 0.0; // degrees
                double optAmplitudeSkew = 0.0; // percent

                if( Enable_EVM)
                {
                   if( !EnableCharacterizeLevelVsFreq)
                   {
                       StringS testStrS = "\n     EVM........................ " + conditonStrS + " ... Enabled";
                       pDatalogger->DLogTestMessage( 0, testStrS);
                   }

                    ///////////////////////////////////
                    // Determine the evm with 0 Skew
                    ///////////////////////////////////
                    REDDRAGON_TRACE("// No Skew EVM Value", 0);
                    FloatS evmS = 0.0;
                    IF_TESTER evmS = MeasureEvm(srcPortM, msrPortM, 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      optTimeSkew, optPhaseSkew, optAmplitudeSkew);
                    if (ExpandedDatalog) cout << "  evmS(no Skew) =" << evmS << endl;

                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        // Datalog Magnitude With No Skew Values
                        dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
                        GetTaskLimits("MagnitudeNoSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        IntS dlogTestID = 100 * generatorOption + 5000;
                        PinM dlogPort = srcPortM;
                        FloatS dlogValue((IS_SIM) ? dlogTarget : evmS);
                        StringS 
                        dlogComment = "Raw EVM Percent,                " + conditonStrS; 
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_PERCENT, dlogComment, 2, STDF_RATIO_LINEAR);

                        ///////////////////////////////////
                        // Determine the Optimal Time Skew
                        ///////////////////////////////////
                        REDDRAGON_TRACE("// Optimal Time Skew EVM Value", 0);
                        FloatS minEvmS(+1000.0);
                        FloatS optEvmS(0.0);
                        for (double timeSkew = -800e-12; timeSkew <= +800e-12; timeSkew += TimeSkewResolution * 1.0e-12) {
                            IF_TESTER evmS = MeasureEvm(srcPortM, msrPortM, 
                                              srcLevelS, rfFreqS, 
                                              iDataM1D, qDataM1D, refDataM1D, 
                                              portIndex, srcModeS, 
                                              timeSkew, optPhaseSkew, optAmplitudeSkew);

                            // find optimum evm value and timeSkew
                            if (evmS < minEvmS) {
                                minEvmS = evmS;
                                optEvmS = evmS;
                                optTimeSkew = timeSkew;
                            }
                            if (ExpandedDatalog)
                                cout << "  timeSkew=" << timeSkew << ", evmS=" << evmS << ", minEvmS=" << minEvmS << ", toptTimeSkew=" << optTimeSkew  << endl;
                        }

                        // Datalog Optimal Time Skew Values
                        dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
                        GetTaskLimits("TimeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogTestID = 100 * generatorOption + 1000;
                        dlogPort = srcPortM;
                        dlogValue = optTimeSkew;
                        dlogLoLim *= 1e-12; // in ps
                        dlogHiLim *= 1e-12; // in ps
                        dlogTarget *= 1e-12; // in ps
                        dlogComment = "IQ Skew Correction,             " + conditonStrS;
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_PICO, DLOG_UNIT_SEC, dlogComment, 2, STDF_RATIO_LINEAR);

                        ///////////////////////////////////
                        // Determine the Optimal Phase Skew
                        ///////////////////////////////////
                        REDDRAGON_TRACE("Optimal Phase Skew EVM Value", 0);
                        minEvmS = +1000.0;
                        for (double phaseSkew = -1.0; phaseSkew <= +1.0; phaseSkew += PhaseSkewResolution) {
                            IF_TESTER evmS = MeasureEvm(srcPortM, msrPortM, 
                                              srcLevelS, rfFreqS, 
                                              iDataM1D, qDataM1D, refDataM1D, 
                                              portIndex, srcModeS, 
                                              optTimeSkew, phaseSkew, optAmplitudeSkew);

                            // find optimum evm value and timeSkew
                            if (evmS < minEvmS) {
                                minEvmS = evmS;
                                optEvmS = evmS;
                                optPhaseSkew = phaseSkew;
                            }
                            if (ExpandedDatalog)
                                cout << "  phaseSkew=" << phaseSkew << ", evmS=" << evmS << ", minEvmS=" << minEvmS << ", optPhaseSkew=" << optPhaseSkew << endl;
                        }

                        // Datalog Optimal Phase Skew Values
                        dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
                        GetTaskLimits("PhaseSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogTestID = 100 * generatorOption + 2000;
                        dlogValue = optPhaseSkew;
                        dlogComment = "Quadrature Phase Correction,    " + conditonStrS;
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, dlogComment, 2, STDF_RATIO_LINEAR);

                        ///////////////////////////////////
                        // Determine the Optimal Amplitude Skew
                        ///////////////////////////////////
                        REDDRAGON_TRACE("Optimal Amplitude Skew EVM Value", 0);
                        minEvmS = +1000.0;
                        for (double amplitudeSkew = -5.0; amplitudeSkew<=+5.0; amplitudeSkew += AmplitudeSkewResolution) 
                        {
                            IF_TESTER evmS = MeasureEvm(srcPortM, msrPortM, 
                                              srcLevelS, rfFreqS, 
                                              iDataM1D, qDataM1D, refDataM1D, 
                                              portIndex, srcModeS, 
                                              optTimeSkew, optPhaseSkew, amplitudeSkew);

                            // find optimum evm value and timeSkew
                            if (evmS < minEvmS) {
                                minEvmS = evmS;
                                optEvmS = evmS;
                                optAmplitudeSkew = amplitudeSkew;
                            }
                            if (ExpandedDatalog)
                                cout << "  amplitudeSkew=" << amplitudeSkew << ", evmS=" << evmS << ", minEvmS=" << minEvmS << ", optAmplitudeSkew=" << optAmplitudeSkew << endl;
                        }

                        // Datalog Optimal Amplitude Skew Values
                        dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
                        GetTaskLimits("AmplitudeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogTestID = 100 * generatorOption + 3000;
                        dlogPort = srcPortM;
                        dlogValue = optAmplitudeSkew;
                        dlogComment = "Amplitude Imbalance Correction, " + conditonStrS;
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_PERCENT, dlogComment, 2, STDF_RATIO_LINEAR);

                        ///////////////////////////////////
                        // Determine the evm with optimum skews
                        ///////////////////////////////////
                        REDDRAGON_TRACE("Optimal EVM Value", 0);
                        bool doPlotData = true;
                        IF_TESTER evmS = MeasureEvm(srcPortM, msrPortM, 
                                          srcLevelS, rfFreqS, 
                                          iDataM1D, qDataM1D, refDataM1D, 
                                          portIndex, srcModeS, 
                                          optTimeSkew, optPhaseSkew, optAmplitudeSkew, 
                                          PlotToScreen && SinglePlotIsSelected, doPlotData);
                        if (ExpandedDatalog) cout << "  evmS(Optimal Skew)=" << evmS << endl;

                        // Datalog Magnitude Skew Values
                        dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
                        GetTaskLimits("MagnitudeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogTestID = 100 * generatorOption + 4000;
                        dlogPort = srcPortM;
                        dlogValue = (IS_SIM) ? dlogTarget : evmS;
                        dlogComment = "Corrected EVM Percent,          "  + conditonStrS; 
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_PERCENT, dlogComment, 2, STDF_RATIO_LINEAR);
 
                    } // if( !EnableCharacterizeLevelVsFreq)

                } // end if( Enable_EVM )
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     EVM ....................... " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage( 0, testStrS);
                    }
                }

                //--------------------------------------------------------------------------------------------------
                // NOISE FLOOR 50 OHM TEST 
                //--------------------------------------------------------------------------------------------------

                if( Enable_NoiseFloor_50Ohm)
                {
                   if( !EnableCharacterizeLevelVsFreq)
                   {
                       StringS testStrS = "     NoiseFloor_50Ohm .......... " + conditonStrS + " ... Enabled";
                       pDatalogger->DLogTestMessage( 0, testStrS);
                   }

                    // Connect the msrPortM to 50Ohm termination on the Loadboard ( time hit) 
                    REDDRAGON_TRACE("RF.ConnectAutoCalLoadBoard(msrPortM, RF_AUTOCAL_50OHM);", "CALL");
                    IF_TESTER RF.ConnectAutoCalLoadBoard(msrPortM, RF_AUTOCAL_50OHM);
                    IF_TESTER TIME.Wait(ALBConnectDelay);

                    FloatS1D SampleDataS1D( numSamples, 0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortM, msrPortM, 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      false /* doCW*/, false /* doModNoPat*/,
                                      iDataSize, qDataSize);

                    // Save Time Domain Data to Arrays
                    REDDRAGON_TRACE_COUT << "Write Time Domain to Array " << endl;
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NF50[portNum][i] = SampleDataS1D[i];
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NF50[portNum][i] = SampleDataS1D[i];
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NF50[portNum][i] = SampleDataS1D[i];
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NF50[portNum][i] = SampleDataS1D[i];
                        if( IsG1FX ) TimeDomainG1FX_S2D_NF50[portNum][i] = SampleDataS1D[i];
                        if( IsG2FX ) TimeDomainG2FX_S2D_NF50[portNum][i] = SampleDataS1D[i];
                    }
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NF50[0][i] = i/sampleRate;
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NF50[0][i] = i/sampleRate;
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NF50[0][i] = i/sampleRate;
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NF50[0][i] = i/sampleRate;
                        if( IsG1FX ) TimeDomainG1FX_S2D_NF50[0][i] = i/sampleRate;
                        if( IsG2FX ) TimeDomainG2FX_S2D_NF50[0][i] = i/sampleRate;
                    }

                    // Datalog Time Domain

                    // Plot Time Domain
                    IntS portNum = GetChanFromPinM( srcPortM );
                    REDDRAGON_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected ) pTD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if(PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_50Ohm_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Write Frequency Domain to  Array
                    REDDRAGON_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    REDDRAGON_TRACE_VAL(resFreq)

                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);

                    REDDRAGON_TRACE_VAL(FreqDomainData)
                    REDDRAGON_TRACE_VAL(FreqDomainData.GetSize())

                    // Save Frequency Domain Data to Arrays
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NF50[portNum][i] = FreqDomainData[i];
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NF50[portNum][i] = FreqDomainData[i];
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NF50[portNum][i] = FreqDomainData[i];
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NF50[portNum][i] = FreqDomainData[i];
                        if( IsG1FX ) FreqDomainG1FX_S2D_NF50[portNum][i] = FreqDomainData[i];
                        if( IsG2FX ) FreqDomainG2FX_S2D_NF50[portNum][i] = FreqDomainData[i];
                    }
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1FX ) FreqDomainG1FX_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2FX ) FreqDomainG2FX_S2D_NF50[0][i] = rfFreqS + LOOffset + i*resFreq;
                    }

                    // Plot Frequency Domain  
                    REDDRAGON_TRACE_COUT << "if (PlotToScreen && SinglePlotIsSelected) pFD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_50Ohm_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                    // Reconnect the loadboard to 10dB thru ( time hit)
                    REDDRAGON_TRACE("RF.ConnectAutoCalLoadBoard(srcPortM, msrPortM, RF_AUTOCAL_THRU_10DB);", "CALL");
                    IF_TESTER RF.ConnectAutoCalLoadBoard(srcPortM, msrPortM, RF_AUTOCAL_THRU_10DB);
                    IF_TESTER TIME.Wait(ALBConnectDelay);
                    
                } // end if( Enable_NoiseFloor_50Ohm)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_50Ohm .......... " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage( 0, testStrS);
                    }
                }

                //--------------------------------------------------------------------------------------------------
                // NOISE FLOOR CW MODE TEST
                //--------------------------------------------------------------------------------------------------

                if( Enable_NoiseFloor_CW)
                {
                  if( !EnableCharacterizeLevelVsFreq)
                  {
                      StringS testStrS = "     NoiseFloor_CW ............. " + conditonStrS + " ... Enabled";
                      pDatalogger->DLogTestMessage( 0, testStrS);
                  }

                    // Connect the msrPortM to srcPortM thru a 10dB pad the Loadboard( assume this is done)
                    FloatS1D SampleDataS1D( numSamples, 0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortM, msrPortM, 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      true /* doCW*/, false /* doModNoPat*/,
                                      iDataSize, qDataSize);

                    IntS portNum = GetChanFromPinM( srcPortM );

                    // Plot Time Domain
                    REDDRAGON_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pTD_NF_CW_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_CW_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Save Time Domain Data to Arrays
                    REDDRAGON_TRACE_COUT << "Write Time Domain to Array " << endl;
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                        if( IsG1FX ) TimeDomainG1FX_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                        if( IsG2FX ) TimeDomainG2FX_S2D_NFCW[portNum][i] = SampleDataS1D[i];
                    }
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NFCW[0][i] = i/sampleRate;
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NFCW[0][i] = i/sampleRate;
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NFCW[0][i] = i/sampleRate;
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NFCW[0][i] = i/sampleRate;
                        if( IsG1FX ) TimeDomainG1FX_S2D_NFCW[0][i] = i/sampleRate;
                        if( IsG2FX ) TimeDomainG2FX_S2D_NFCW[0][i] = i/sampleRate;
                    }

                    // Write Frequency Domain to Arrays
                    REDDRAGON_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    REDDRAGON_TRACE_VAL(resFreq)

                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
                    REDDRAGON_TRACE_VAL(FreqDomainData)
                    REDDRAGON_TRACE_VAL(FreqDomainData.GetSize())

                    // Save Frequency Domain Data to Arrays
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NFCW[portNum][i] = FreqDomainData[i];
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NFCW[portNum][i] = FreqDomainData[i];
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NFCW[portNum][i] = FreqDomainData[i];
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NFCW[portNum][i] = FreqDomainData[i];
                        if( IsG1FX ) FreqDomainG1FX_S2D_NFCW[portNum][i] = FreqDomainData[i];
                        if( IsG2FX ) FreqDomainG2FX_S2D_NFCW[portNum][i] = FreqDomainData[i];
                    }
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1FX ) FreqDomainG1FX_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2FX ) FreqDomainG2FX_S2D_NFCW[0][i] = rfFreqS + LOOffset + i*resFreq;
                    }

                    // Plot Frequency Domain  
                    REDDRAGON_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pFD_NF_CW_Plot->PlotdBm(0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_CW_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                    // Return to Mod Mode
                    IF_TESTER RF.SelectSetup(rfSetupMODS);

                } // end if( Enable_NoiseFloor_CW)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_CW ............. " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage( 0, testStrS);
                    }
                }

                //--------------------------------------------------------------------------------------------------
                // NOISE FLOOR MODULATION MOD TEST
                //--------------------------------------------------------------------------------------------------

                if( Enable_NoiseFloor_Mod)
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_Mod(No Pattern)  " + conditonStrS + " ... Enabled";
                        pDatalogger->DLogTestMessage( 0, testStrS);
                    }

                    // Connect the msrPortM to srcPortM thru a 10dB pad the Loadboard ( Assume this is done)

                    FloatS1D SampleDataS1D( numSamples, 0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortM, msrPortM, 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      false /* doCW*/, true /* doModNoPat*/,
                                      iDataSize, qDataSize);


                    // Plot Time Domain
                    IntS portNum = GetChanFromPinM( srcPortM );
                    REDDRAGON_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pTD_NF_MOD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_MOD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Save Time Domain data to Arrays
                    REDDRAGON_TRACE_COUT << "Write Time Domain to Array " << endl;
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                        if( IsG1FX ) TimeDomainG1FX_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                        if( IsG2FX ) TimeDomainG2FX_S2D_NFMOD[portNum][i] = SampleDataS1D[i];
                    }
                    for( int i = 0; i < SampleDataS1D.GetSize(); i++)
                    {
                        if( IsG1F1 ) TimeDomainG1F1_S2D_NFMOD[0][i] = i/sampleRate;
                        if( IsG2F1 ) TimeDomainG2F1_S2D_NFMOD[0][i] = i/sampleRate;
                        if( IsG1F2 ) TimeDomainG1F2_S2D_NFMOD[0][i] = i/sampleRate;
                        if( IsG2F2 ) TimeDomainG2F2_S2D_NFMOD[0][i] = i/sampleRate;
                        if( IsG1FX ) TimeDomainG1FX_S2D_NFMOD[0][i] = i/sampleRate;
                        if( IsG2FX ) TimeDomainG2FX_S2D_NFMOD[0][i] = i/sampleRate;
                    }

                    // Write Freq Domain to Array
                    REDDRAGON_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    REDDRAGON_TRACE_VAL(resFreq)

                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
                    REDDRAGON_TRACE_VAL(FreqDomainData)
                    REDDRAGON_TRACE_VAL(FreqDomainData.GetSize())

                    // Save Frequency Domain data to Arrays
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                        if( IsG1FX ) FreqDomainG1FX_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                        if( IsG2FX ) FreqDomainG2FX_S2D_NFMOD[portNum][i] = FreqDomainData[i];
                    }
                    for( int i = 0; i < FreqDomainData.GetSize(); i++)
                    {
                        if( IsG1F1 ) FreqDomainG1F1_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F1 ) FreqDomainG2F1_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1F2 ) FreqDomainG1F2_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2F2 ) FreqDomainG2F2_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG1FX ) FreqDomainG1FX_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                        if( IsG2FX ) FreqDomainG2FX_S2D_NFMOD[0][i] = rfFreqS + LOOffset + i*resFreq;
                    }

                    // Plot Freq Domain
                    REDDRAGON_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pFD_NF_MOD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_MOD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                } // end if( Enable_NoiseFloor_Mod)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_Mod(No Pattern)  " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage( 0, testStrS);
                    }
                }

                // fails only progress indicator
                cout << "." << flush;

                if (!isTestSkipped && !EnableCharacterizeLevelVsFreq )
                    pDatalogger->DLogTestMessage( 0, "");

            } // end of FIndex loop 

            RF.DeleteSetup(rfSetupMODS);

        } // end of generatorOption loop

    } // end RFPin loop

    // terminate the fails only progress indicator
    cout << endl;

    if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);


    if (PlotToScreen && SinglePlotIsSelected ) 
    {
        if( PauseForScreenPlotZooming)
        {
            // prompt for Zooming
            StringS keyboardStr;
            IO.Print(IO.Stdout, "\n\n ******** ATTENTION \n\n ******** PAUSED FOR ZOOMING PLOTS:\n ******** to CONTINUE press Return Key ******** \n");
            IO.ReadLine(IO.Stdin, keyboardStr);
            REDDRAGON_TRACE_VAL( keyboardStr)
            IO.Print(IO.Stdout, "\n ******** CONTINUING \n\n ");
        }
        
        pI_Plot->Close();
        pQ_Plot->Close();
        pR_Plot->Close();
        pC_Plot->Close();
        pT_Plot->Close();
        pTD_Plot->Close();
        pFD_Plot->Close();
        pTD_NF_50Ohm_Plot->Close();
        pTD_NF_CW_Plot->Close();
        pTD_NF_MOD_Plot->Close();
        pFD_NF_50Ohm_Plot->Close();
        pFD_NF_CW_Plot->Close();
        pFD_NF_MOD_Plot->Close();

        // GNUPlotSV object are not reusable (segv in SetPersist() on 2nd call) thus must create/delete per DCVTaskExecute
        delete pI_Plot;
        delete pQ_Plot;
        delete pR_Plot;
        delete pC_Plot;
        delete pT_Plot;
        delete pTD_Plot;
        delete pFD_Plot;
        delete pTD_NF_50Ohm_Plot;
        delete pTD_NF_CW_Plot;
        delete pTD_NF_MOD_Plot;
        delete pFD_NF_50Ohm_Plot;
        delete pFD_NF_CW_Plot;
        delete pFD_NF_MOD_Plot;
    }

    //-----------------
    // Write plot files
    //-----------------

    StringS1D seriesLabels(gPlotPortsWidth);
    for(IntS i=1; i<(gPlotPortsWidth); ++i)
        seriesLabels[i] = "RD" + i.GetText();

    // Replace "." with "d" because WriteSVArray parses for "."s
    dotIndex = StringS(FloatS(RFFreqsS1D[0]/1e9).GetText()).Find(".");
    StringS RFFreq0Str = FloatS(RFFreqsS1D[0]/1e9).GetText();
    if(dotIndex>=0)
    {
        RFFreq0Str = RFFreq0Str.Replace(dotIndex,1,"d");
    }

    dotIndex = StringS(FloatS(RFFreqsS1D[1]/1e9).GetText()).Find(".") ;
    StringS RFFreq1Str = FloatS(RFFreqsS1D[1]/1e9).GetText();
    if(dotIndex>=0)
    {
        RFFreq1Str = RFFreq1Str.Replace(dotIndex,1,"d");
    }

    dotIndex = SelectedFreqStr.Find(".");
    StringS RFFreqXStr = SelectedFreqStr;
    if(dotIndex>=0)
    {
        RFFreqXStr = RFFreqXStr.Replace(dotIndex,1,"d");
    }

    if( Enable_EVM && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_EVM, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
    }

    if( Enable_NoiseFloor_50Ohm && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NF50, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
    }

    if( Enable_NoiseFloor_CW && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
    }

    if( Enable_NoiseFloor_Mod && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RDChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS  );
    }


    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::DCVTaskExecute", "EXIT");
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckConnectionsAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::TaskCleanup", "ENTER");
    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::TaskCleanup", "EXIT");
}

BoolS REDDRAGONCheckConnectionsAwg::ReadDataFile(FloatM1D &dataM1D, StringS const &dataFileNameS)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::ReadDataFile", dataFileNameS + " ENTER");
    BoolS statusS = true;
    FloatS1D dataS1D;

    IntS FileHandle = IO.Open(dataFileNameS, "r");
    if (!FileHandle) {
        cout << "ERROR: Unable To Open File " << dataFileNameS << endl;
        throw TaskIncompleteException("Unable to Open Data File", __FILE__, __LINE__);
        statusS = false;
    }
    else {
        ConvertFromS conversion_type = NO_CONVERT;
        IntS bytesS = IO.Inquire(FileHandle);

        conversion_type = BIG_ENDIAN_FLOAT;
        IntS elements = bytesS/4;

        dataS1D.Resize(elements);
        statusS = IO.Read(FileHandle, dataS1D, conversion_type);
        IO.Close(FileHandle);

        dataM1D = dataS1D;
        statusS = true;
    }

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::ReadDataFile", dataFileNameS + " EXIT");
    return statusS;
}

FloatS REDDRAGONCheckConnectionsAwg::MeasureEvm(PinM &srcPortM, PinM &msrPortM,
                                                FloatS srcLevelS, FloatS rfFreqS,
                                                FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                                                int portIndex, RFPortSrcModeS const &srcModeS,
                                                double timeSkew, double phaseSkew, double amplitudeSkew,
                                                bool doPlot, bool doPlotData)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::MeasureEvm", "ENTER");

    // Disable Modulation and Disconnect AWG
    REDDRAGON_TRACE("  // Disable Modulation and Disconnect AWG", 0);
    RF.DisableModulation(srcPortM);
    RF.DisconnectAWG(srcPortM);
    RF.DeleteWaveform("SkewedWaveForm");

    // Skew the waveform
    REDDRAGON_TRACE("  // Skew the waveform", 0);
    FloatM1D iDataSkewedM1D = iDataM1D;
    FloatM1D qDataSkewedM1D = qDataM1D;
    double sampleRate = 80.0e6;
    unsigned int numSamples = 0;
    unsigned int decimationRatio = 0;
    double LOOffset = 0;
    double filterFreq = 0;
    DSPFilterTypeS filterType;
    GetDigConnectAwgValues(sampleRate, numSamples, decimationRatio, LOOffset, filterFreq, filterType);
    SkewWaveform(iDataM1D, qDataM1D, sampleRate, timeSkew, phaseSkew, amplitudeSkew, iDataSkewedM1D, qDataSkewedM1D);

    // Define the Skewed Waveform
    double const awgFilterValue = 49.0e6; //  9.0e6, 49.0e6, 99.0e6 ?;
    RFModulationModeS modulationMode = RF_MODULATION_I_Q;
    REDDRAGON_TRACE_COUT << "RF.DefineWaveform(\"SkewedWaveForm\", " << srcPortM << ", " << sampleRate << ", " << awgFilterValue << ", " << modulationMode << ");" <<  endl;
    RF.DefineWaveform("SkewedWaveForm", srcPortM, sampleRate, awgFilterValue, modulationMode);

    // Load the Waveform
    REDDRAGON_TRACE("  RF.LoadWaveform(\"SkewedWaveForm\", iDataM1D, qDataSkewedM1D,  RF_TONE_1);", "CALL");
    RF.LoadWaveform("SkewedWaveForm", iDataSkewedM1D, qDataSkewedM1D,  RF_TONE_1);
    RF.SelectWaveform("SkewedWaveForm", srcPortM, RF_MODULATION_I_Q);

    //---------
    // MEASURE
    //---------

    // Setup Digitizer
    FloatS const converterRate(sampleRate * decimationRatio); // 320MHz so that dighb chooses HS adc
    REDDRAGON_TRACE_COUT  << "RF.SetDigitizer(" << msrPortM << ", " << converterRate << ", " << decimationRatio << ", " << numSamples << ", DSP_FILTER_BANDPASS, " << filterFreq << ", RF_HIGH_PRECISION, " << AverageUTPs << ", RF_AVERAGE_UTP, 1, false);" <<  endl;
    RF.SetDigitizer(msrPortM, converterRate, decimationRatio, numSamples, filterType, filterFreq, RF_HIGH_PRECISION, AverageUTPs, RF_AVERAGE_UTP, 1, false);

    // Use Bypass Discriminator
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortRcvRFDiscriminator(" << msrPortM << ", " << discriminator << ");" <<  endl;
    RFDIAG.SetPortRcvRFDiscriminator(msrPortM, discriminator);

    // Setup to Measure RF Signal(2.4GHz or 5.8GHz, LOOffset for Digitizer from GetDigConnectAwgValues
    RFRcvPathS const path((2 == MeasurePathIndex) ? RF_RCV_PATH_2 : // +32dB
                          (3 == MeasurePathIndex) ? RF_RCV_PATH_3 : // +16dB
                          (4 == MeasurePathIndex) ? RF_RCV_PATH_4 : //  Thru
                          (5 == MeasurePathIndex) ? RF_RCV_PATH_5 : // -12dB
                          (6 == MeasurePathIndex) ? RF_RCV_PATH_6 : // -28dB
                                                    RF_RCV_PATH_4); //  Thru
    FloatS const msrLevel (+10.0);
    RFFilterTypeS const IFFilterType(RF_FILTER_LOW_PASS);
    FloatS const IFFilterFreq(1.0e9);
    FloatS const diplexFreq(400.0e6);

    REDDRAGON_TRACE_COUT  << "RFDIAG.SetMeasureUser(" << msrPortM << ", " << path << ", RF_SCALAR, " << msrLevel << ", " << rfFreqS<< ", " << LOOffset << ", " << IFFilterType << ", " << IFFilterFreq << ", " << diplexFreq << "); //Setup to Measure RF Signal(2.408GHz, LOOffset 300MHz)" <<  endl;
    RFDIAG.SetMeasureUser(msrPortM, path, RF_SCALAR, msrLevel, rfFreqS, LOOffset, IFFilterType, IFFilterFreq, diplexFreq);

    //---------
    // SOURCE
    //---------

    // Setup to Source RF
    REDDRAGON_TRACE_COUT  << "RF.SetSource(" << srcPortM << ", " << srcLevelS << ", " << rfFreqS << ");" <<  endl;
    RF.SetSource(srcPortM, srcLevelS, rfFreqS);

    // TODO???
    //RFSrcPathS   srcPath =  RF_SRC_PATH_1;       // RF_SRC_PATH_1..4
    //RFDIAG.SetSource(srcPortM, srcPath, srcLevelS, rfFreqS, -119.0, genFreq);  

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(srcPortM, brick, module);
    UnsignedS srcBrick = brick;
    UnsignedS srcModule = module;
    UnsignedS const srcModPort((portIndex >> 3) + 1); // port 1 to 4
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortSrc(" << srcBrick << ", " << srcModule << ", " << srcModeS << ", /*InDSA*/0.0, /*Gn*/false, " << srcModPort << ", /*OutDSA*/0.0);" << endl;
    RFDIAG.SetPortSrc(srcBrick, srcModule, srcModeS, /*InDSA*/0.0, /*Gn*/false, srcModPort, /*OutDSA*/0.0);

    // Setup and Connect AWG and Enable Modulation
    // needed because driver sets awggain to 1 for evm no skew test
    REDDRAGON_TRACE("  RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q)", "CALL");
    RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
    REDDRAGON_TRACE("  RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q)", "CALL");
    RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q);
    RF.ConnectAWG(srcPortM, RF_MODULATION_I_Q);
    RF.EnableModulation(srcPortM);

    //---------
    // DUMP TRACE
    //---------

    // Use IFDSA=0 and AMP=NoGn
    brick = RF_BRICK_NONE;
    module = RF_MODULE_NONE;
    GetBrickAndModule(msrPortM, brick, module);

    if (RFDumpTrace)
        for (unsigned brick(1); brick <= 2; ++brick)
            if (RFDIAG.GetBrickSlot((RF_BRICK)brick) != -1)
                RFDIAG.Dump(brick);

    //---------
    // PREPARE
    //---------

    REDDRAGON_TRACE("  RF.Prepare(); RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);", "CALL");
    RF.Prepare();
    RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
    IF_TESTER TIME.Wait(AwgDelay);

    //--------------
    // START MEASURE
    //--------------

    // Measure and Read TimeDomain data
    REDDRAGON_TRACE("  // Measure and Read TimeDomain data", 0);
    RF.StartMeasure(msrPortM);
    IF_TESTER TIME.Wait((IS_SIM) ? 0.0 : 0.100); //numSamples/sampleRate+100.0e06);

    //---------
    // READ
    //---------

    FloatM1D timeDataM1D(numSamples);
    RF.ReadTimeDomain(msrPortM, RF_DATA_RAW, timeDataM1D, UTL_VOID);
    REDDRAGON_TRACE_VAL(timeDataM1D);

    if(EnableCharacterizeLevelVsFreq)
    {
        FloatS peak = MATH.Max(timeDataM1D[SITE_1]);
        FloatS peakRMS = peak * 0.707;
        FloatS peakPwr = 10.0 * MATH.Log( peakRMS * peakRMS /50.0 /0.001 );

        FloatM powerM = 0;
        FloatM simM = 0;
        RF.ReadEnvelopePower(msrPortM, powerM, simM);
        FloatM envelopePowerDbm = powerM[SITE_1];
        cout << "*********************" << msrPortM << " timeDomain=" << timeDataM1D << " peakPwr=" << peakPwr << " srcLevelS=" << srcLevelS << " rfFreqS=" << rfFreqS << " gain=" << peakPwr-srcLevelS << "*****************" << endl;
        return 0.0;
    }

    SITE const site(*(ActiveSites.Begin()));
    FloatS1D SampleDataS1D(timeDataM1D[site]);
    if (ExpandedDatalog) cout << "  Time Domain Data =" << SampleDataS1D << endl;
    REDDRAGON_TRACE_VAL(SampleDataS1D);

    IntS portNum = GetChanFromPinM( srcPortM );

    // Plot Freq Domain
    REDDRAGON_TRACE_COUT << "if (doPlot) pFD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
    if (doPlot)
    {
        pFD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS);
    }
     
    // Write Freq Domain to Array
    if( doPlotData)
    {
        REDDRAGON_TRACE_COUT << "Write Freq Domain to Array " << endl;
        FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
        REDDRAGON_TRACE_VAL(resFreq)
        FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
        LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);

        REDDRAGON_TRACE_VAL(FreqDomainData)
        REDDRAGON_TRACE_VAL(FreqDomainData.GetSize())
        for( int i = 0; i < FreqDomainData.GetSize(); i++)
        {
            if( IsG1F1 ) FreqDomainG1F1_S2D_EVM[portNum][i] = FreqDomainData[i];
            if( IsG2F1 ) FreqDomainG2F1_S2D_EVM[portNum][i] = FreqDomainData[i];
            if( IsG1F2 ) FreqDomainG1F2_S2D_EVM[portNum][i] = FreqDomainData[i];
            if( IsG2F2 ) FreqDomainG2F2_S2D_EVM[portNum][i] = FreqDomainData[i];
            if( IsG1FX ) FreqDomainG1FX_S2D_EVM[portNum][i] = FreqDomainData[i];
            if( IsG2FX ) FreqDomainG2FX_S2D_EVM[portNum][i] = FreqDomainData[i];
        }
        for( int i = 0; i < FreqDomainData.GetSize(); i++)
        {
            if( IsG1F1 ) FreqDomainG1F1_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
            if( IsG2F1 ) FreqDomainG2F1_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
            if( IsG1F2 ) FreqDomainG1F2_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
            if( IsG2F2 ) FreqDomainG2F2_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
            if( IsG1FX ) FreqDomainG1FX_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
            if( IsG2FX ) FreqDomainG2FX_S2D_EVM[0][i] = rfFreqS + LOOffset + i*resFreq;
        }
    }

    // Calculate EVM
    REDDRAGON_TRACE("  // Calculate EVM", 0);
    FloatS SymbolsS = 16;
    FloatS1D RefIdealS1D(refDataM1D[site]);
    FloatS2D ConstellationS2D(SymbolsS * 52, 2);

    // Plot Ref Waveform
    FloatS1D rDataS1D(refDataM1D[site]);
    if (doPlot && ExpandedDatalog) pR_Plot->PlotYSeries(0, rDataS1D);

    FloatS evm(EVM.OfdmEvm(SampleDataS1D, RefIdealS1D, sampleRate, SymbolsS, ConstellationS2D));
    REDDRAGON_TRACE_VAL(evm);



    // Plot Time Data - here because Ofdm reorders the time domain so they all align 
    REDDRAGON_TRACE_COUT << "if( doPlot && ExpandedDatalog) pT_Plot->PlotYSeries(0, SampleDataS1D);" << endl;
    if( doPlot && ExpandedDatalog) pT_Plot->PlotYSeries(0, SampleDataS1D);

    // Plot Time Domain
    REDDRAGON_TRACE_COUT << "if( doPlot ) pTD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, RD +  portNum.GetText() );" << endl;
    if (doPlot)
    {
        pTD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "RD" +  portNum.GetText() ); //, PlotFileNameS );
    }

    // Write Time Domain to Array
    if( doPlotData)
    {
        REDDRAGON_TRACE_COUT << "Write Time Domain to Array " << endl;
        for( int i = 0; i < SampleDataS1D.GetSize(); i++)
        {
            if( IsG1F1 ) TimeDomainG1F1_S2D_EVM[portNum][i] = SampleDataS1D[i];
            if( IsG2F1 ) TimeDomainG2F1_S2D_EVM[portNum][i] = SampleDataS1D[i];
            if( IsG1F2 ) TimeDomainG1F2_S2D_EVM[portNum][i] = SampleDataS1D[i];
            if( IsG2F2 ) TimeDomainG2F2_S2D_EVM[portNum][i] = SampleDataS1D[i];
            if( IsG1FX ) TimeDomainG1FX_S2D_EVM[portNum][i] = SampleDataS1D[i];
            if( IsG2FX ) TimeDomainG2FX_S2D_EVM[portNum][i] = SampleDataS1D[i];
        }
        for( int i = 0; i < SampleDataS1D.GetSize(); i++)
        {
            if( IsG1F1 ) TimeDomainG1F1_S2D_EVM[0][i] = i/sampleRate;
            if( IsG2F1 ) TimeDomainG2F1_S2D_EVM[0][i] = i/sampleRate;
            if( IsG1F2 ) TimeDomainG1F2_S2D_EVM[0][i] = i/sampleRate;
            if( IsG2F2 ) TimeDomainG2F2_S2D_EVM[0][i] = i/sampleRate;
            if( IsG1FX ) TimeDomainG1FX_S2D_EVM[0][i] = i/sampleRate;
            if( IsG2FX ) TimeDomainG2FX_S2D_EVM[0][i] = i/sampleRate;
        }
    }

    // Plot Constellation
    REDDRAGON_TRACE_COUT << "if (doPlot) pC_Plot->PlotXYSeries(0, ConstellationS2D, RD + portNum.GetText() );" << endl;
    StringS plotType = "Constellation_EVM";
    if (doPlot)
    {
        pC_Plot->PlotXYSeries(0, ConstellationS2D, "RD" + portNum.GetText() ); //, PlotFileNameS);
    }

    // Write a Constellation file for each port
    IntS headerSizeS = ConstellationS2D.GetSize(1);
    StringS1D headersS1D(headerSizeS, "");
    headersS1D[0] = "X";
    headersS1D[1] = "Y";
    StringS PlotFileNameS = PlotFilePathS + TaskNameS +  "_"  + plotType + "_" + LoopConditionStrS + "_RD_" + portNum.GetText() + PlotSuffixS;
    if( PlotToFile)
        WriteSVArray(ConstellationS2D, headersS1D, PlotFileNameS);

    //-----------------
    // RESET CONDITIONS
    //----------------

    //set source very low so it doesn't affect next setup
    RF.SetSource(srcPortM, -119, rfFreqS);

    RF.DisableModulation(srcPortM);
    RF.StopAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::MeasureEvm", "EXIT");
    return evm;
} // end MeasureEvm()

void REDDRAGONCheckConnectionsAwg::SkewWaveform(FloatM1D &iDataM1D, FloatM1D &qDataM1D, double sampleRate, double timeSkew, double phaseSkew, double amplitudeSkew, FloatM1D &iDataSkewedM1D, FloatM1D &qDataSkewedM1D)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SkewWaveform", "ENTER");

    if (timeSkew == 0.0 && phaseSkew == 0.0 && amplitudeSkew == 0.0) {
        iDataSkewedM1D = iDataM1D;
        qDataSkewedM1D = qDataM1D;
    }
    else {
        // copy input arrays
        FloatM1D iDataWorkingM1D = iDataM1D;
        FloatM1D qDataWorkingM1D = qDataM1D;

        // deskew
        SkewIQ(iDataWorkingM1D, qDataWorkingM1D, sampleRate, timeSkew);
        QuadraturePhaseCorrection(iDataWorkingM1D, qDataWorkingM1D, phaseSkew);
        qDataWorkingM1D *= (100.0 + amplitudeSkew) / 100.0;
        //NormalizeToRss(iDataWorkingM1D, qDataWorkingM1D);

        // place in MS array
        iDataSkewedM1D = iDataWorkingM1D;
        qDataSkewedM1D = qDataWorkingM1D;
    }
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SkewWaveform", "EXIT");
}

/////////////////////////////////////
// A copy from Apps ModDemoLibrary
/////////////////////////////////////
void REDDRAGONCheckConnectionsAwg::SkewIQ(FloatM1D const &i_ary, FloatM1D &q_ary, FloatM const &sample_rate, FloatM const &skew_seconds)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SkewIQ", "ENTER");

    unsigned const array_size(i_ary.GetSize());
    UnsignedS const array_size_half(array_size / 2);
    FloatM slope(skew_seconds * (sample_rate / FloatM(array_size)) * 2.0 * MATH.Rad(180.0));

    FloatM offset = 0.0; //slope;
    FloatM1D phase_ramp(MATH.GenerateRamp(array_size_half, offset, slope * array_size_half + offset));

    FloatM1D cos_ary(MATH.Cos(phase_ramp));
    FloatM1D sin_ary(MATH.Sin(phase_ramp));
    FloatM1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size_half);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size_half);

    q_ary = MATH.FFT(q_ary);
    FloatM1D dc_nyq(2);
    dc_nyq.Slice(0,1) = FloatM1D(q_ary.Slice(0, 1));

    q_ary = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0,1) = dc_nyq;
    q_ary = MATH.InverseFFT(q_ary);

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SkewIQ", "EXIT");
}

void REDDRAGONCheckConnectionsAwg::QuadraturePhaseCorrection(FloatM1D &i_ary, FloatM1D &q_ary, FloatM phasedeg)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::QuadraturePhaseCorrection", "ENTER");

    if (phasedeg != 0.0) {
        FloatM const phasedegRad(MATH.Rad(phasedeg));
        i_ary -= q_ary * MATH.Sin(phasedegRad);
        q_ary *= MATH.Cos(phasedegRad);
    }

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::QuadraturePhaseCorrection", "EXIT");
}

void REDDRAGONCheckConnectionsAwg::GetDigConnectAwgValues(double& sampleRate, unsigned int& numSamples, unsigned int& decimation, double& loOffset, double& filterFreq, DSPFilterTypeS& filterType)
{
    bool isFound(false);
    for (auto const &digConnectionsAwgParam : digConnectionsAwgParams) {
      if (GetDigSlots(digConnectionsAwgParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          sampleRate = digConnectionsAwgParam.digSettings.ConverterRate / digConnectionsAwgParam.digSettings.DecimationRatio;
          numSamples = digConnectionsAwgParam.digSettings.Samples;
          decimation = digConnectionsAwgParam.digSettings.DecimationRatio;
          loOffset = digConnectionsAwgParam.digSettings.LOOffset;
          filterFreq = REDDRAGON::filterCombos[digConnectionsAwgParam.digSettings.FilterComboNumber].dspFilterFrequency;
          filterType = REDDRAGON::filterCombos[digConnectionsAwgParam.digSettings.FilterComboNumber].dspFilterType;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

FloatS1D REDDRAGONCheckConnectionsAwg::SpecialConditionMeasure(PinM &srcPortM, PinM &msrPortM,
                                                FloatS srcLevelS, FloatS rfFreqS,
                                                FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                                                int portIndex, RFPortSrcModeS const &srcModeS,
                                                double timeSkew, double phaseSkew, double amplitudeSkew,
                                                bool doPlot, bool doPlotData,
                                                bool doCW, bool doModNoPat,
                                                IntS iDataSize, IntS qDataSize)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SpecialConditionMeasure", "ENTER");

    // Select the setup
    if( doCW)
    {
        RF.SelectSetup( rfSetupCWS);
    }
    else
    {
        RF.SelectSetup( rfSetupMODS);
    }

    //---------
    // WAVEFORM
    //---------

    if( !doCW)
    {
        // Disable Modulation and Disconnect AWG
        REDDRAGON_TRACE("  // Disable Modulation and Disconnect AWG", 0);
        RF.DisableModulation(srcPortM);
        RF.DisconnectAWG(srcPortM);
        RF.DeleteWaveform("SkewedWaveForm");
    }
    // Skew the waveform
    REDDRAGON_TRACE("  // Skew the waveform", 0);
    FloatM1D iDataSkewedM1D = iDataM1D; 
    FloatM1D qDataSkewedM1D = qDataM1D; 

    double sampleRate = 80.0e6;
    unsigned int numSamples = 0;
    unsigned int decimationRatio = 0;
    double LOOffset = 0;
    double filterFreq = 0;
    DSPFilterTypeS filterType;
    GetDigConnectAwgValues(sampleRate, numSamples, decimationRatio, LOOffset, filterFreq, filterType);

    if( !doCW)
    {
        SkewWaveform(iDataM1D, qDataM1D, sampleRate, timeSkew, phaseSkew, amplitudeSkew, iDataSkewedM1D, qDataSkewedM1D);
    }

    if( doModNoPat)
    {
        FloatM1D iNoPatM1D( iDataSize, 0.0); 
        FloatM1D qNoPatM1D( qDataSize, 0.0); 
        iDataSkewedM1D = iNoPatM1D;
        qDataSkewedM1D = qNoPatM1D;
    }
    REDDRAGON_TRACE_VAL(iDataSkewedM1D);
    REDDRAGON_TRACE_VAL(qDataSkewedM1D);

    if( !doCW)
    {
        // Define the Skewed Waveform
        double const awgFilterValue = 49.0e6; //  9.0e6, 49.0e6, 99.0e6 ?;
        RFModulationModeS modulationMode = RF_MODULATION_I_Q;
        REDDRAGON_TRACE_COUT << "RF.DefineWaveform(\"SkewedWaveForm\", " << srcPortM << ", " << sampleRate << ", " << awgFilterValue << ", " << modulationMode << ");" <<  endl;
        RF.DefineWaveform("SkewedWaveForm", srcPortM, sampleRate, awgFilterValue, modulationMode);

        // Load the Waveform
        REDDRAGON_TRACE("  RF.LoadWaveform(\"SkewedWaveForm\", iDataM1D, qDataSkewedM1D,  RF_TONE_1);", "CALL");
        RF.LoadWaveform("SkewedWaveForm", iDataSkewedM1D, qDataSkewedM1D,  RF_TONE_1);
        RF.SelectWaveform("SkewedWaveForm", srcPortM, RF_MODULATION_I_Q);
    }

    //---------
    // MEASURE
    //---------

    // Setup Digitizer
    FloatS const converterRate(sampleRate * decimationRatio); // 320MHz so that dighb chooses HS adc
    REDDRAGON_TRACE_COUT  << "RF.SetDigitizer(" << msrPortM << ", " << converterRate << ", " << decimationRatio << ", " << numSamples << ", DSP_FILTER_BANDPASS, " << filterFreq << ", RF_HIGH_PRECISION, " << AverageUTPs << ", RF_AVERAGE_UTP, 1, false);" <<  endl;
    RF.SetDigitizer(msrPortM, converterRate, decimationRatio, numSamples, filterType, filterFreq, RF_HIGH_PRECISION, AverageUTPs, RF_AVERAGE_UTP, 1, false);

    // Use Bypass Discriminator
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortRcvRFDiscriminator(" << msrPortM << ", " << discriminator << ");" <<  endl;
    RFDIAG.SetPortRcvRFDiscriminator(msrPortM, discriminator);

    // Setup to Measure RF Signal(2.4GHz or 5.8GHz, LOOffset for Digitizer from GetDigConnectAwgValues
    RFRcvPathS const path((2 == MeasurePathIndex) ? RF_RCV_PATH_2 : // +32dB
                          (3 == MeasurePathIndex) ? RF_RCV_PATH_3 : // +16dB
                          (4 == MeasurePathIndex) ? RF_RCV_PATH_4 : //  Thru
                          (5 == MeasurePathIndex) ? RF_RCV_PATH_5 : // -12dB
                          (6 == MeasurePathIndex) ? RF_RCV_PATH_6 : // -28dB
                                                    RF_RCV_PATH_4); //  Thru
    FloatS const msrLevel (+10.0);
    RFFilterTypeS const IFFilterType(RF_FILTER_LOW_PASS);
    FloatS const IFFilterFreq(1.0e9);
    FloatS const diplexFreq(400.0e6);

    REDDRAGON_TRACE_COUT  << "RFDIAG.SetMeasureUser(" << msrPortM << ", " << path << ", RF_SCALAR, " << msrLevel << ", " << rfFreqS<< ", " << LOOffset << ", " << IFFilterType << ", " << IFFilterFreq << ", " << diplexFreq << "); //Setup to Measure RF Signal(2.408GHz, LOOffset 300MHz)" <<  endl;
    RFDIAG.SetMeasureUser(msrPortM, path, RF_SCALAR, msrLevel, rfFreqS, LOOffset, IFFilterType, IFFilterFreq, diplexFreq);
    // Use IFDSA=0 and AMP=NoGn

    //---------
    // SOURCE
    //---------

    // Setup to Source RF
    REDDRAGON_TRACE_COUT  << "RF.SetSource(" << srcPortM << ", " << srcLevelS << ", " << rfFreqS << ");" <<  endl;
    RF.SetSource(srcPortM, srcLevelS, rfFreqS);

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(srcPortM, brick, module);
    UnsignedS srcBrick = brick;
    UnsignedS srcModule = module;
    UnsignedS const srcModPort((portIndex >> 3) + 1); // port 1 to 4
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortSrc(" << srcBrick << ", " << srcModule << ", " << srcModeS << ", /*InDSA*/0.0, /*Gn*/false, " << srcModPort << ", /*OutDSA*/0.0);" << endl;
    RFDIAG.SetPortSrc(srcBrick, srcModule, srcModeS, /*InDSA*/0.0, /*Gn*/false, srcModPort, /*OutDSA*/0.0);

    if( !doCW)
    {
        // Setup and Connect AWG and Enable Modulation
        // needed because driver sets awggain to 1 for evm no skew test
        REDDRAGON_TRACE("  RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q)", "CALL");
        RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
        REDDRAGON_TRACE("  RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q)", "CALL");
        RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q);
        RF.ConnectAWG(srcPortM, RF_MODULATION_I_Q);
        RF.EnableModulation(srcPortM);
    }

    //---------
    // DUMP TRACE
    //---------

    brick = RF_BRICK_NONE;
    module = RF_MODULE_NONE;
    GetBrickAndModule(msrPortM, brick, module);

    if (RFDumpTrace)
        for (unsigned brick(1); brick <= 2; ++brick)
            if (RFDIAG.GetBrickSlot((RF_BRICK)brick) != -1)
                RFDIAG.Dump(brick);

    //---------
    // PREPARE
    //---------

    REDDRAGON_TRACE("  RF.Prepare(); RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);", "CALL");
    RF.Prepare();
    if( !doCW)
    {
        RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
        IF_TESTER TIME.Wait(AwgDelay);
    }

    //--------------
    // START MEASURE
    //--------------

    // Measure and Read TimeDomain data
    REDDRAGON_TRACE("  // Measure and Read TimeDomain data", 0);
    RF.StartMeasure(msrPortM);
    IF_TESTER TIME.Wait( 0.100); //numSamples/sampleRate+100.0e06) < 1ms;

    //---------
    // READ
    //---------

    FloatM1D timeDataM1D(numSamples);
    RF.ReadTimeDomain(msrPortM, RF_DATA_RAW, timeDataM1D, UTL_VOID);
    REDDRAGON_TRACE_VAL(timeDataM1D);

    SITE const site(*(ActiveSites.Begin()));
    FloatS1D SampleDataS1D(timeDataM1D[site]);
    if (ExpandedDatalog) cout << "  Time Domain Data =" << SampleDataS1D << endl;
    REDDRAGON_TRACE_VAL(SampleDataS1D);

    //-----------------
    // RESET CONDITIONS
    //----------------

    //set source very low so it doesn't affect next setup
    RF.SetSource(srcPortM, -119, rfFreqS);

    if( !doCW)
    {
        RF.DisableModulation(srcPortM);
        RF.StopAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
    }

    // Return to Mod Mode
    IF_TESTER RF.SelectSetup(rfSetupMODS);

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::SpecialConditionMeasure", "EXIT");

    return SampleDataS1D;
} // end SpecialConditionMeasure

FloatS REDDRAGONCheckConnectionsAwg::GetGenLevel( FloatS freq)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::GetGenLevel", "ENTER");

    FloatS genLevel = 0.0;
    REDDRAGON_TRACE_VAL(freq)

    // generator to digitizer gain table
    const int tableSize = 12;
    double freqs[tableSize]        = { 0.1e9, 1.0e9, 2.0e9, 2.999e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9, 7.0e9, 8.0e9, 9.0e9, 10.0e9};
    double gen2DigTable[tableSize] = { 6.5,   1.0,   -2.5,  -6.0,    8.5,   5.75,   -2.0,  -6.0, -11.5, -17.5, -26.75,-28.5 };

    // get the generator to digitizer gain at frequency from the table
    FloatS gen2DigGainS = 0.0;
    bool found =  false;
    for( int i=1; i<tableSize; i++)
    {
        if( freq<freqs[i] && freq>=freqs[i-1] )
        {
            double dFreq = freq - freqs[i-1];
            double spanFreq = freqs[i] - freqs[i-1];
            double spanGain = gen2DigTable[i] - gen2DigTable[i-1];
            gen2DigGainS = gen2DigTable[i-1] + (dFreq/spanFreq) * spanGain;
            REDDRAGON_TRACE_VAL(i)
            found = true;
            break;
        }
        if(found)
        {
            break;
        }
    }
    REDDRAGON_TRACE_VAL(gen2DigGainS)

    // calculate the generator level to achieve the target digitizer level from the gain
    REDDRAGON_TRACE_VAL( TargetDigLevel)

    genLevel = TargetDigLevel - gen2DigGainS;
    REDDRAGON_TRACE_VAL( genLevel)
 
    // do not exceed the max generator level
    FloatS maxGenLevel = GenLevelMax;
    if(genLevel > maxGenLevel)
    {
        genLevel = maxGenLevel;
        REDDRAGON_TRACE_VAL( genLevel)
    }

    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::GetGenLevel", "EXIT");

    return genLevel;
}

BoolS REDDRAGONCheckConnectionsAwg::PollKSawgErrStatus(int genNum)
{
        BoolS extRef(false);    
        int instance = genNum- 1;

            SCPI_SOCKET* socket = GetSocket(LTXC::UTL_M9336A_NAME, instance);
            if (socket)
            {
                //IntS sysSlotNo = GetSysSlot(LTXC::UTL_M9336A_NAME, instance);sysSlotNo.Print();
                //IntS pxiSlotNo = GetPxiSlot(sysSlotNo);pxiSlotNo.Print();

                socket->WriteStringFmt("SYST:ERR?");         //returns "0,No error" even w/o ext ref                     
                string state = socket->ReadString();
                if (state != "0,\"No error\"")         
                {                    
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (string(__PRETTY_FUNCTION__) + ": " + LTXC::UTL_M9336A_NAME + " responded with \"" + state + "\".").c_str());
                    return extRef;
                }
                else
                    extRef = true;
            } // end if (socket)

     
    return extRef;
}


FloatS REDDRAGONCheckConnectionsAwg::MeasureModulatedTonePower(PinM &srcPortM, PinM &msrPortM,
                                                FloatS srcLevelS, FloatS rfFreqS,
                                                FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                                                int portIndex, RFPortSrcModeS const &srcModeS)
{
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::MeasureBurstPower", "ENTER");

    // Disable Modulation and Disconnect AWG
    REDDRAGON_TRACE("  // Disable Modulation and Disconnect AWG", 0);
    RF.DisableModulation(srcPortM);
    RF.DisconnectAWG(srcPortM);
    RF.DeleteWaveform("SkewedWaveForm");

    // Skew the waveform
    REDDRAGON_TRACE("  // Skew the waveform", 0);
    FloatM1D iDataSkewedM1D = iDataM1D;
    FloatM1D qDataSkewedM1D = qDataM1D;
    double sampleRate = 81.92e6;
    unsigned int numSamples = 0;
    unsigned int decimationRatio = 0;
    double LOOffset = 0;
    double filterFreq = 0;
    int    numUTPs = 128;
    DSPFilterTypeS filterType;
    
    GetDigConnectAwgValues(sampleRate, numSamples, decimationRatio, LOOffset, filterFreq, filterType);
    numSamples*=40; //decr rbw
    sampleRate*=4;
    LOOffset*=4;
    filterFreq*=4;
    decimationRatio/=4;
    
    // Define the Skewed Waveform
    double const awgFilterValue = 49.0e6; //  9.0e6, 49.0e6, 99.0e6 ?;
    RFModulationModeS modulationMode = RF_MODULATION_I_Q;
    REDDRAGON_TRACE_COUT << "RF.DefineWaveform(\"SkewedWaveForm\", " << srcPortM << ", " << sampleRate << ", " << awgFilterValue << ", " << modulationMode << ");" <<  endl;
    RF.DefineWaveform("SkewedWaveForm", srcPortM, sampleRate, awgFilterValue, modulationMode);

    // load CW tone instead:
    iDataSkewedM1D = MATH.SineBin(UnsignedS(numSamples), FloatS(0.5), UnsignedS(numSamples/2), FloatS(MATH.Rad(90.0)));
    qDataSkewedM1D = MATH.SineBin(UnsignedS(numSamples), FloatS(0.5), UnsignedS(numSamples/2));

    // Load the Waveform
    REDDRAGON_TRACE("  RF.LoadWaveform(\"SkewedWaveForm\", iDataM1D, qDataSkewedM1D,  RF_TONE_1);", "CALL");
    RF.LoadWaveform("SkewedWaveForm", iDataSkewedM1D, qDataSkewedM1D,  RF_TONE_1);
    RF.SelectWaveform("SkewedWaveForm", srcPortM, RF_MODULATION_I_Q);

    //---------
    // MEASURE
    //---------

    // Setup Digitizer
    FloatS const converterRate(sampleRate * decimationRatio); // 320MHz so that dighb chooses HS adc
    REDDRAGON_TRACE_COUT  << "RF.SetDigitizer(" << msrPortM << ", " << converterRate << ", " << decimationRatio << ", " << numSamples << ", DSP_FILTER_BANDPASS, " << filterFreq << ", RF_HIGH_PRECISION, " << numUTPs << ", RF_AVERAGE_UTP, 1, false);" <<  endl;
    RF.SetDigitizer(msrPortM, converterRate, decimationRatio, numSamples, filterType, filterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1, false);

    // Use Bypass Discriminator
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortRcvRFDiscriminator(" << msrPortM << ", " << discriminator << ");" <<  endl;
    RFDIAG.SetPortRcvRFDiscriminator(msrPortM, discriminator);

    // Setup to Measure RF Signal(2.4GHz or 5.8GHz, LOOffset for Digitizer from GetDigConnectAwgValues
    RFRcvPathS const path((2 == MeasurePathIndex) ? RF_RCV_PATH_2 : // +32dB
                          (3 == MeasurePathIndex) ? RF_RCV_PATH_3 : // +16dB
                          (4 == MeasurePathIndex) ? RF_RCV_PATH_4 : //  Thru
                          (5 == MeasurePathIndex) ? RF_RCV_PATH_5 : // -12dB
                          (6 == MeasurePathIndex) ? RF_RCV_PATH_6 : // -28dB
                                                    RF_RCV_PATH_4); //  Thru
    FloatS const msrLevel (+10.0);
    RFFilterTypeS const IFFilterType(RF_FILTER_LOW_PASS);
    FloatS const IFFilterFreq(1.0e9);
    FloatS const diplexFreq(400.0e6);

    REDDRAGON_TRACE_COUT  << "RFDIAG.SetMeasureUser(" << msrPortM << ", " << path << ", RF_SCALAR, " << msrLevel << ", " << rfFreqS<< ", " << LOOffset << ", " << IFFilterType << ", " << IFFilterFreq << ", " << diplexFreq << "); //Setup to Measure RF Signal(2.408GHz, LOOffset 300MHz)" <<  endl;
    RFDIAG.SetMeasureUser(msrPortM, path, RF_SCALAR, msrLevel, rfFreqS, LOOffset, IFFilterType, IFFilterFreq, diplexFreq);

    //---------
    // SOURCE
    //---------

    // Setup to Source RF
    REDDRAGON_TRACE_COUT  << "RF.SetSource(" << srcPortM << ", " << srcLevelS << ", " << rfFreqS << ");" <<  endl;
    RF.SetSource(srcPortM, srcLevelS, rfFreqS);

    // TODO???
    //RFSrcPathS   srcPath =  RF_SRC_PATH_1;       // RF_SRC_PATH_1..4
    //RFDIAG.SetSource(srcPortM, srcPath, srcLevelS, rfFreqS, -119.0, genFreq);  

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(srcPortM, brick, module);
    UnsignedS srcBrick = brick;
    UnsignedS srcModule = module;
    UnsignedS const srcModPort((portIndex >> 3) + 1); // port 1 to 4
    REDDRAGON_TRACE_COUT  << "RFDIAG.SetPortSrc(" << srcBrick << ", " << srcModule << ", " << srcModeS << ", /*InDSA*/0.0, /*Gn*/false, " << srcModPort << ", /*OutDSA*/0.0);" << endl;
    RFDIAG.SetPortSrc(srcBrick, srcModule, srcModeS, /*InDSA*/0.0, /*Gn*/false, srcModPort, /*OutDSA*/0.0);

    // Setup and Connect AWG and Enable Modulation
    // needed because driver sets awggain to 1 for evm no skew test
    REDDRAGON_TRACE("  RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q)", "CALL");
    RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
    REDDRAGON_TRACE("  RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q)", "CALL");
    RF.SetAWGCommonModeOffset(srcPortM, 0.0, RF_MODULATION_I_Q);
    RF.ConnectAWG(srcPortM, RF_MODULATION_I_Q);
    RF.EnableModulation(srcPortM);

    //---------
    // DUMP TRACE
    //---------

    // Use IFDSA=0 and AMP=NoGn
    brick = RF_BRICK_NONE;
    module = RF_MODULE_NONE;
    GetBrickAndModule(msrPortM, brick, module);

    if (RFDumpTrace)
        for (unsigned brick(1); brick <= 2; ++brick)
            if (RFDIAG.GetBrickSlot((RF_BRICK)brick) != -1)
                RFDIAG.Dump(brick);

    //---------
    // PREPARE
    //---------

    REDDRAGON_TRACE("  RF.Prepare(); RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);", "CALL");
    RF.Prepare();
    RF.StartAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
    IF_TESTER TIME.Wait(AwgDelay);

    //--------------
    // START MEASURE
    //--------------

    // Measure and Read TimeDomain data
    REDDRAGON_TRACE("  // Measure and Read TimeDomain data", 0);
    RF.StartMeasure(msrPortM);
    IF_TESTER TIME.Wait((IS_SIM) ? 0.0 : 1.5*numUTPs*numSamples/sampleRate);

    //---------
    // READ
    //---------

    //FloatM envelopePowerDbm(-99.9), simM(srcLevelS);
    //RF.ReadEnvelopePower(msrPortM, envelopePowerDbm, simM);
    FloatM1D dBm_data(numSamples/2+1, 99.9), sim_data(dBm_data);
    RF.ReadFrequencyDomain(msrPortM, RF_POWER_FFT, RF_DATA_RAW, dBm_data, sim_data);
    // Vp^2
    FloatS tonePower = dBm_data[SITE_1][numSamples/4]; 
    FloatS1D skirtSlice = dBm_data[SITE_1].Slice(numSamples/4-2000, numSamples/4+2000);
    FloatS skirtPower = MATH.Sum(skirtSlice) - tonePower; // leakage power
    // conv to dBm
    tonePower = 10.0*MATH.Log(10.0*tonePower); //tonePower.Print();
    skirtPower = 10.0*MATH.Log(10.0*skirtPower); //skirtPower.Print();
    FloatS dynRange = tonePower - skirtPower; //dynRange.Print();
    
    //-----------------
    // RESET CONDITIONS
    //----------------
    if (0)
    {  // for TestTool debug
       FloatM1D dataDBM =  10.0*MATH.Log(10.0*dBm_data + 0.1e-12);
       VSAPlotter::PLOT.BasicLine ("CW", "CW"+rfFreqS.GetText(), "CW", dataDBM);    
    }
    
    //set source very low so it doesn't affect next setup
    RF.SetSource(srcPortM, -119, rfFreqS);

    RF.DisableModulation(srcPortM);
    RF.StopAWG(srcPortM, RF_MODULATION_I_Q, RF_TONE_1);
    RF.DeleteWaveform("SkewedWaveForm");
    REDDRAGON_TRACE("REDDRAGONCheckConnectionsAwg::MeasureBurstPower", "EXIT");
    
    return dynRange;
} // end MeasureModulatedTonePower()


UDSTASK_CLASS(REDDRAGONCheckConnectionsAwg)
// RFDIAG.SetDebug(RF_DEBUG_INFO);
// RFDIAG.Dump(1);
// RFDIAG.Dump(2);
// RFDIAG.SetDebug(RF_DEBUG_OFF);
