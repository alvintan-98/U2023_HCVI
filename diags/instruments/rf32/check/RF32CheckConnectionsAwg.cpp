// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckConnectionsAwg.cpp
// Description: RF32 DCV source file
//

#include "RF32CheckConnectionsAwg.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "testerbus/manager/TesterBusIf.h"
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "dspFunctionsSV.h"               // for LogdBm

using namespace DCV;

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

// characterization parameters defaults

IntS const      SELECTED_PORT_NUM_DEF(1);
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
IntS const      AVERAGEUTPS_DEF(64);
FloatS const    TARGET_DIG_LEVEL_DEF(-3.0); // dBm
FloatS const    CHARATERIZATION_SOURCE_LEVEL(-20.0); // dBm
BoolS const     ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF(false);
FloatS const    SOURCELEVEL_MAX_DEF(10.0); // dBm
FloatS const    FREQ_SLOPE_DEF(-1.0); // dBm/GHz


void RF32CheckConnectionsAwg::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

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

    // Selections
    AddCharParameter("SelectedPortNum", "0 = All Ports, Num = PortNum", SELECTED_PORT_NUM_DEF);
    AddCharParameter("SelectedGenOptNum", "0 = All, Num = GenOptioNum", SELECTED_GEN_OPT_NUM_DEF);
    AddCharParameter("SelectedCarrierFreqNum",  "0=All, 1= 2.40GHz, 2=5.8GHz",                              SELECTED_CARRIER_FREQ_NUM_DEF);
    AddCharParameter("SelectedCarrierFreq",     "0=NA, Frequency in Hz (overrides SelectedCarrierFreqNum)", SELECTED_CARRIER_FREQ_DEF);

    // Plot Enables
    AddCharParameter("PlotToScreen", "Select one condition(GenOptNum and CarrierFreqNum or CarrierFreq): true plots to screen, false does not plot to screen", PLOT_TO_SCREEN_DEF);
    AddCharParameter("PlotToFile",   "Select any condition: true plots Enabled Tests to file, false does not plot to file",                                    PLOT_TO_FILE_DEF);
    AddCharParameter("PauseForScreenPlotZooming",   "true =  pause for zooming screen plots when gnuplot is in /user/tools/LINUX/bin/",                  PAUSE_FOR_SCREEN_PLOT_ZOOMING);

    // Test Enables
    AddCharParameter("Enable_EVM",              "true = enable Evm Test, for the selected conditions - Datalogs and Plots",                                                      ENABLE_EVM_DEF );
    AddCharParameter("Enable_NoiseFloor_50Ohm", "true = enable NoiseFloor Digitizer Input connected to 50 Ohm Termination Test, for the selected conditions - Plots Only", ENABLE_NOISE_FLOOR_50OHM_DEF );
    AddCharParameter("Enable_NoiseFloor_CW",    "true = enable NoiseFloor Continuous Wave Test, for the selected conditions - Plots Only",                         ENABLE_NOISE_FLOOR_CW_DEF );
    AddCharParameter("Enable_NoiseFloor_Mod",   "true = enable NoiseFloor No Pattern Modulation Test, for the selected conditions - Plots Only",                                 ENABLE_NOISE_FLOOR_MOD_DEF );

    // EVM Parameters
    AddCharParameter("TimeSkewResolution", "PicoSeconds", TIME_SKEW_RESOLUTION_DEF);
    AddCharParameter("PhaseSkewResolution", "Degrees", PHASE_SKEW_RESOLUTION_DEF);
    AddCharParameter("AmplitudeSkewResolution", "Percent", AMPLITUDE_SKEW_RESOLUTION_DEF);
    AddCharParameter("MeasurePathIndex", "1 to 7", MEAS_PATH_INDEX_DEF);
    AddCharParameter("AverageUTPs", "", AVERAGEUTPS_DEF);

    // Source Levels
    AddCharParameter("TargetDigLevel",           "All tests: Target Digitizer Level used to calculate the Generator Level, dBm", TARGET_DIG_LEVEL_DEF);
    AddCharParameter("GenLevelMax",              "Generator maximum level, dBm",        SOURCELEVEL_MAX_DEF);

    // Characterize Gain vs Freq
    AddCharParameter("EnableCharacterizeLevelVsFreq",   "true = Enable Characterization of Level vs Frequency: 100MHz to 10GHz", ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF );
    AddCharParameter("CharacterizationGenLevel", "Generator level when Characterizing Level vs Frequency, dBm",                  CHARATERIZATION_SOURCE_LEVEL);

}

void RF32CheckConnectionsAwg::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;


    // Clear the plot arrays
    TASK_TRACE("Clearing Time Domain Plot File Arrays", "DOING");
    for( int genFreqIndex=0; genFreqIndex<gNumGenFreqPlotArrays; genFreqIndex++ )
    {
        for( int plotWidthIndex=0; plotWidthIndex<gPlotPortsWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gPlotTimeDomainLength; plotLenIndex++ )
                ArrayOfTimeDomainS2D[genFreqIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
    }

    TASK_TRACE("Clearing Frequency Domain Plot File Arrays", "DOING");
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
    GET_CHAR_PARAM_INT  (SelectedPortNum,           SELECTED_PORT_NUM_DEF,          0, 32);
    GET_CHAR_PARAM_INT  (SelectedGenOptNum,         SELECTED_GEN_OPT_NUM_DEF,       0, 2);
    GET_CHAR_PARAM_INT  (SelectedCarrierFreqNum,    SELECTED_CARRIER_FREQ_NUM_DEF,  0, 2);
    GET_CHAR_PARAM_FLOAT(SelectedCarrierFreq,       SELECTED_CARRIER_FREQ_DEF,      0, 6.0e9);
    GET_CHAR_PARAM_BOOL (PlotToScreen,              PLOT_TO_SCREEN_DEF);
    GET_CHAR_PARAM_BOOL (PlotToFile,                PLOT_TO_FILE_DEF);
    GET_CHAR_PARAM_BOOL (PauseForScreenPlotZooming, PAUSE_FOR_SCREEN_PLOT_ZOOMING);
    GET_CHAR_PARAM_BOOL (Enable_EVM,                ENABLE_EVM_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_50Ohm,   ENABLE_NOISE_FLOOR_50OHM_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_CW,      ENABLE_NOISE_FLOOR_CW_DEF);
    GET_CHAR_PARAM_BOOL (Enable_NoiseFloor_Mod,     ENABLE_NOISE_FLOOR_MOD_DEF);
    GET_CHAR_PARAM_FLOAT(TimeSkewResolution,        TIME_SKEW_RESOLUTION_DEF,       1.0, 800.0); // ps
    GET_CHAR_PARAM_FLOAT(PhaseSkewResolution,       PHASE_SKEW_RESOLUTION_DEF,      0.01, 1.0); // degree
    GET_CHAR_PARAM_FLOAT(AmplitudeSkewResolution,   AMPLITUDE_SKEW_RESOLUTION_DEF,  0.01, 5.0); // %
    GET_CHAR_PARAM_INT  (MeasurePathIndex,          MEAS_PATH_INDEX_DEF,            1, 7);
    GET_CHAR_PARAM_INT  (AverageUTPs,               AVERAGEUTPS_DEF,                1, 1024);
    GET_CHAR_PARAM_FLOAT(TargetDigLevel,            TARGET_DIG_LEVEL_DEF,           -100.0, 10.0); // dBm
    GET_CHAR_PARAM_FLOAT(GenLevelMax,               SOURCELEVEL_MAX_DEF,            -100.0, 25.0); // dBm
    GET_CHAR_PARAM_BOOL (EnableCharacterizeLevelVsFreq, ENABLE_CHARACTERIZATION_LEVEL_VS_FREQ_DEF);
    GET_CHAR_PARAM_FLOAT(CharacterizationGenLevel,  CHARATERIZATION_SOURCE_LEVEL,   -100.0, 18.0); // dBm

    // Single Plot variables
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
        // match with GetGenLevel() frequencies 
        // double freqs[tableSize] = { 0.1e9, 0.2e9, 0.5e9, 1.0e9, 2.0e9, 2.999e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9};
        NumFreqs = 11;
        RFFreqsS1D.Resize(NumFreqs);
        RFFreqsS1D[0] = 0.10e9; // Path 12
        RFFreqsS1D[1] = 0.20e9;
        RFFreqsS1D[2] = 0.50e9;
        RFFreqsS1D[3] = 1.00e9;
        RFFreqsS1D[4] = 1.999e9;
        RFFreqsS1D[5] = 2.0e9; // path 11
        RFFreqsS1D[6] = 3.0e9; 
        RFFreqsS1D[7] = 4.0e9;
        RFFreqsS1D[8] = 4.999e9;
        RFFreqsS1D[9] = 5.0e9; // path 1
        RFFreqsS1D[10] = 6.0e9;
   
    }
    TASK_TRACE_VAL(NumFreqs)
    TASK_TRACE_VAL(RFFreqsS1D[0])
    TASK_TRACE_VAL(RFFreqsS1D[1])

    if(SelectedCarrierFreqNum>0)
    {
        SelectedFreqStr = FloatS(RFFreqsS1D[SelectedCarrierFreqNum-1]/1e9).GetText();
    }
    else
    {
        SelectedFreqStr = FloatS(RFFreqsS1D[0]/1e9).GetText();
    }
    TASK_TRACE_VAL(SelectedFreqStr)

    if( SelectedCarrierFreq)
    {
        SelectedFreqStr = FloatS(SelectedCarrierFreq/1e9).GetText();
    }
    TASK_TRACE_VAL(SelectedFreqStr)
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
    if (TaskTrace) 
    {
        utl_IPinML const &taskFilteredPins(GetTaskFilteredPins());
        for (utl_IPinMLIter pinItr(taskFilteredPins.Begin()); !pinItr.End(); ++pinItr)
            TASK_TRACE_VAL((*pinItr).GetPinName());
    }

    // Open the AutoCalLoadBoard for use if it is not open
    TASK_TRACE_VAL(AutoCalLbStatus);
    if (AutoCalLbStatus != RF_AUTOCAL_OK) 
    {
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        TASK_TRACE("AutoCalLbStatus = RF.OpenAutoCalLoadBoard()", AutoCalLbStatus);
    }
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
        throw TaskIncompleteException("RF32CheckConnectionsAwg Auto Cal Loadboard Not Open", __FILE__, __LINE__);

    // Common String
    TesterNameStrS = getenv("LTX_TESTER");
    TaskNameS = "RF32ChkConnectionsAwg";

    // Remove old Plot file
    PlotFilePathS = "/tmp/" + TaskNameS + "Plots/";
    if( PlotToScreen)
        cout << "Find Plot Files in " << PlotFilePathS << endl; 
    if( IO.Exist(PlotFilePathS) )
    {
        // Remove all plot file in directory
        TASK_TRACE_COUT << "Removing Old Plot Files from " << PlotFilePathS << endl;
        SYS.Command("rm -f " + PlotFilePathS + TaskNameS + "*"  );
    }
    else
    {
        // Create directory and change permissions
        TASK_TRACE_COUT << "Creating Plot File Directory " << PlotFilePathS << endl;
        SYS.Command("mkdir " + PlotFilePathS );
        SYS.Command("chmod 777 " + PlotFilePathS );
    }
    PlotSuffixS = ".txt";

    RFFreqS = CarrierFreq;
    //NomMinGentoDigGain = 2.0; // nominally 6-4=2dBm

}

void RF32CheckConnectionsAwg::DCVTaskExecute() // Used to execute a Task
{
    if(DCVTrace) cout << "Executing -> RF32CheckConnectionsAwg::DCVTaskExecute " << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        TASK_TRACE("RF32CheckConnectionsAwg::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    // Local variables
    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    
    double evm = 0;

    // Skip if the Setup Task fails and directed to not continue on failure
    if(TaskSetupPassed == false && ContinueOnCheckSetupFail == false)  return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RF32CheckConnectionsAwg");

    if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG(RF_DEBUG_INFO |  RF_DEBUG_INFO) );

    // Set All RF Hardware to a know default condition
    TASK_TRACE("RF.Initialize()", "CALL");
    RF.Initialize();
    IF_TESTER TIME.Wait(InitializeDelay);

    // Use Nominal Calfactors
    TASK_TRACE("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL)", "CALL");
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
    TASK_TRACE_VAL(iDataSize)
    TASK_TRACE_VAL(qDataSize)
    TASK_TRACE_VAL(refDataSize)
    
    // Create a list of input and output ports
    TASK_TRACE_COUT << "\tnumBricks = RFDIAG.GetNumBricks();"  <<  endl;
    int numBricks = RFDIAG.GetNumBricks();
    TASK_TRACE_COUT << "\tnumBricks = " << numBricks <<  endl;
    const int max1BrickPorts = 16;
    const int max2BrickPorts = 32;
    int numPorts = 0; 
    IntS portIncr = 0;   
    if( numBricks==1)
    {
        numPorts = max1BrickPorts;
        portIncr = 2;

    }
    else
    {
         numPorts = max2BrickPorts;
         portIncr = 1;
    }
    TASK_TRACE_COUT << "\tnumPorts = " << numPorts <<  endl;
    TASK_TRACE_COUT << "\tportIncr = " << portIncr <<  endl;

    PinML srcPortsML[max2BrickPorts];
    PinML msrPortsML[max2BrickPorts];
    IntS srcIdxs[max2BrickPorts]        = { 1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16, 17,18,19,20, 21,22,23,24, 25,26,27,28, 29,30,31,32 };
    IntS msrIdxs[max2BrickPorts]        = { 3,4,1,2, 7,8,5,6, 11,12,9,10, 15,16,13,14, 19,20,17,18, 23,24,21,22, 27,28,25,26, 31,32,29,30 };
    IntS srcModPrtIdxs[max2BrickPorts]  = { 1,1,2,2, 3,3,4,4, 1,1,2,2,    3,3,4,4,     1,1,2,2,     3,3,4,4,     1,1,2,2,     3,3,4,4     };
    IntS msrModPrtIdxs[max2BrickPorts]  = { 2,2,1,1, 4,4,3,3, 2,2,1,1,    4,4,3,3,     2,2,1,1,     4,4,3,3,     2,2,1,1,     4,4,3,3     };

    bool isDMDx = systemType.compare("PHX") == 0;
    
    StringS rfPinPrefixOddBrick = isDMDx ? StringS("Slot20_RF_") : StringS("Slot228_RF_");
    StringS rfPinPrefixEvenBrick = isDMDx ? StringS("Slot21_RF_") : StringS("Slot229_RF_");

    // OFDM variables
    double sampleRate = 80.0e6;
    FloatS sampleRateS = sampleRate;
    FloatS ifFreqS = 20.0e6;
    FloatM2D timeDataM2D;

    // create sting for the LOOffset
    unsigned int numSamples = 8192;
    unsigned int decimationRatio = 4;
    double LOOffset = -20.0e6;
    double filterFreq = 50.0e6;
    RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
    TASK_TRACE_VAL(LOOffset)
    LOOffsetMHzStr = FloatS(LOOffset/1.0e6).GetText();
    TASK_TRACE_VAL(LOOffsetMHzStr)
    IntS dotIndex = LOOffsetMHzStr.Find(".");
    if(dotIndex>=0)
    {
        LOOffsetMHzStr = LOOffsetMHzStr.Replace(dotIndex,1,"d");

    }

    // Make array of PinML by port index
    for( IntS portIndex=0; portIndex<max2BrickPorts; portIndex += portIncr)
    {
        TASK_TRACE_COUT << "\tportIndex = " << portIndex <<  endl;

        if( (int)(srcIdxs[portIndex]) % 2 )
        {
            srcPortsML[portIndex] = rfPinPrefixOddBrick + srcIdxs[portIndex].GetText();
        }
        else
        {
            srcPortsML[portIndex] = rfPinPrefixEvenBrick + srcIdxs[portIndex].GetText();
        }
        TASK_TRACE_COUT << "\tsrcPortsML[" << portIndex << "] = " << srcPortsML[portIndex] <<  endl;

        if( (int)(msrIdxs[portIndex]) % 2)
        {
            msrPortsML[portIndex] = rfPinPrefixOddBrick + msrIdxs[portIndex].GetText();
        }
        else
        {
            msrPortsML[portIndex] = rfPinPrefixEvenBrick + msrIdxs[portIndex].GetText();
        }
        TASK_TRACE_COUT << "\tmsrPortsML[" << portIndex << "] = " << msrPortsML[portIndex] <<  endl;
    }
    TASK_TRACE_COUT << "\tsrcPortsML = " << srcPortsML <<  endl;
    TASK_TRACE_COUT << "\tmsrPortsML = " << msrPortsML <<  endl;


    //---------
    // PLOTTING 
    //---------

    // Write Constellation Reference Points to File
    // Calculate EVM
    TASK_TRACE("  // Calculate EVM", 0);
    SITE const site(*(ActiveSites.Begin()));
    FloatS SymbolsS = 16;
    FloatS1D RefIdealS1D(refDataM1D[site]);
    FloatS2D ConstellationS2D(SymbolsS * 52, 2);

    FloatS1D rDataS1D(refDataM1D[site]);

    FloatS evmRef(EVM.OfdmEvm(RefIdealS1D, RefIdealS1D, sampleRate, SymbolsS, ConstellationS2D));
    TASK_TRACE_VAL(evmRef);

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
        TASK_TRACE_COUT << "WriteSVArray(" << ConstellationS2D << ", " << headersS1D << ", " << PlotFileNameS << ");" << endl;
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
        SelectionStrS = TesterNameStrS + " GenOpt" + SelectedGenOptNum.GetText() + " RF " + SelectedFreqGHzStr + "GHz LO " + LOOffsetMHzStr +"MHz";
        TASK_TRACE_VAL(SelectionStrS)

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
            TASK_TRACE_COUT << "pC_Plot->PlotXYSeries(0, " << ConstellationS2D << ", RefPoints );" << endl;            
            pC_Plot->PlotXYSeries(0, ConstellationS2D, "Reference" ); 

        }

        // GNUPlotSV object are not reusable (segv in SetPersist() on 2nd call) thus must create/delete per DCVTaskExecute
    }

    //---------
    // PIN LOOP
    //---------

    // Sequence through the RF Pins
    for( int portIndex=0; portIndex<max2BrickPorts; portIndex += portIncr)
    {
        // Skip non-selected Pins
        int portNum = portIndex+1;
        bool isSelectedPort = (SelectedPortNum == portNum);
        TASK_TRACE_COUT << "isSelectedPort = " << isSelectedPort << endl;
        if(SelectedPortNum != 0  && !isSelectedPort)
        {
            TASK_TRACE_COUT << "Skipping Non-Selected Port " << portNum << endl;
            continue;
        }

        // Set All RF Hardware to a know default condition
        TASK_TRACE_COUT << "\tRF.Initialize();" << endl; 
        RF.Initialize();
        TIME.Wait(InitializeDelay);
        TASK_TRACE_COUT << "\tRFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL);" <<  endl;
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL); 

        // Get srcPortML and msrPin out of arrays
        PinML srcPortML = srcPortsML[ portIndex ];
        PinML msrPortML = msrPortsML[ portIndex ];
        TASK_TRACE_COUT << "\tsrcPortML = " << srcPortML <<  endl;
        TASK_TRACE_COUT << "\tmsrPortML = " << msrPortML <<  endl;

        //Connect pins on loadboard
        TASK_TRACE_COUT << "\tRF.ConnectAutoCalLoadBoard(srcPortML, msrPortML, RF_AUTOCAL_THRU);" << endl;
        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPortML, msrPortML, RF_AUTOCAL_THRU);
        IF_TESTER TIME.Wait(ALBConnectDelay);

        //----------------------
        // GEN OPTION LOOP
        //----------------------

        UnsignedS numGenOptsS = RFDIAG.GetNumGeneratorOptions();
        TASK_TRACE_VAL(numGenOptsS);

        // Sequence through the Generators/AWGs on the Source Port
        for( UnsignedS generatorOption = 1; generatorOption <= numGenOptsS; ++generatorOption )
        {
            TASK_TRACE_VAL(generatorOption);

            TASK_TRACE_COUT << "\tportIndex=" << portIndex <<  endl;
            TASK_TRACE_COUT << "\tgeneratorOption=" << generatorOption <<  endl;
            TASK_TRACE_COUT << "\tportIndex%2=" << portIndex%2 <<  endl;

            // skip no-slected genoption
            if( (SelectedGenOptNum != 0) && (SelectedGenOptNum != generatorOption) )
            {
                cout << "Skipping Non-Selected GenOptNum " << generatorOption << endl;
                continue;
            }

            RFPortSrcModeS srcModeS((generatorOption == 2) ? RF_PORT_SRC_MODE_B : RF_PORT_SRC_MODE_A);
            TASK_TRACE_VAL(srcModeS);
            RFResourceModeS rfRsrcModeS = RF_DEFAULT_MODE;

            // Define Setup for CW mode for each generatorOption
            TASK_TRACE("Define NL50 Setup RF_SOURCE_CW for GenOpt ", generatorOption);
            rfSetupCWS = "CW_Setup";
            RFDIAG.DefineSetup(rfSetupCWS, srcPortML, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
            TASK_TRACE("Define NL50 Setup RF_MEASURE for GenOpt ", generatorOption);
            RF.DefineSetup(rfSetupCWS, msrPortML, RF_MEASURE);
            RF.ResolveSetup(rfSetupCWS);
            TASK_TRACE_VAL(RFDIAG.GetSetupResolved());
            if (!RFDIAG.GetSetupResolved() && IS_TESTER ) 
            {
                TASK_TRACE("Skipping not resolved RF rfSetupCWS setup for generatorOption", generatorOption);
                continue;
            }

            // Define Setup for EVM and Modulation modes for each generatorOption
            TASK_TRACE("Define EVM Setup RF_SOURCE_MOD for GenOpt ", generatorOption);
            rfSetupMODS = "MOD_Setup";
            RFDIAG.DefineSetup(rfSetupMODS, srcPortML, RF_SOURCE_MOD, rfRsrcModeS, generatorOption);
            TASK_TRACE("Define EVM Setup RF_MEASURE for GenOpt ", generatorOption);
            RF.DefineSetup(rfSetupMODS, msrPortML, RF_MEASURE);
            RF.ResolveSetup(rfSetupMODS);
            TASK_TRACE_VAL(RFDIAG.GetSetupResolved());
            if (!RFDIAG.GetSetupResolved() && IS_TESTER) 
            {
                TASK_TRACE("Skipping not resolved RF rfSetupMODS setup for generatorOption", generatorOption);
                continue;
            }
            RF.SelectSetup(rfSetupMODS);

            //------------------
            // CARRIER FREQ LOOP
            //------------------

            // Frequencies and Source Levels
            FloatS1D srcLevelS1D(NumFreqs);
            srcLevelS1D[0] = GetGenLevel( RFFreqsS1D[0]);
            srcLevelS1D[1] = GetGenLevel( RFFreqsS1D[1]);
            int loopNumFreqs = NumFreqs;

            // Allow for any single Carrier Frequency
            TASK_TRACE_VAL(SelectedCarrierFreq)
            if( SelectedCarrierFreq>0.0)
            {
                // hijack RFFreqsS1D[0] and set loopNumFreqs to 1
                //double rfFreqRef = RFFreqsS1D[0];
                RFFreqsS1D[0]  = SelectedCarrierFreq;
                srcLevelS1D[0] = GetGenLevel(SelectedCarrierFreq);
                SelectedCarrierFreqNum = 1;
                loopNumFreqs = 1;
            }
            TASK_TRACE_VAL(srcLevelS1D[0])
            TASK_TRACE_VAL(srcLevelS1D[1])
            TASK_TRACE_VAL(SelectedCarrierFreqNum)
            TASK_TRACE_VAL(loopNumFreqs)

            for( int fIndex = 0; fIndex<loopNumFreqs; fIndex++)
            {
                TASK_TRACE_VAL(fIndex)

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
                TASK_TRACE_VAL(srcLevelS)
                TASK_TRACE_VAL(rfFreqS)
                TASK_TRACE_VAL(fNumS)

                // Skip Non-Selected SelectedCarrierFreqNum
                bool isTestSkipped = false;
                bool isSelectedCarrierFreqNum = (SelectedCarrierFreqNum == fNumS);
                TASK_TRACE_VAL(isSelectedCarrierFreqNum);
                if (SelectedCarrierFreqNum != 0  && !isSelectedCarrierFreqNum) 
                {
                    cout << "Skipping Non-Selected CarrierFreqNum " << fNumS << endl;;
                    isTestSkipped = true;
                    continue;
                }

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
                TASK_TRACE_COUT << "Is    : " <<  IsG1F1 <<IsG2F1 << IsG1F2 << IsG2F2 << IsG1FX << IsG2FX << endl;
                TASK_TRACE_COUT << "Update: " <<  G1F1Updated << G2F1Updated << G1F2Updated << G2F2Updated << G1FXUpdated << G2FXUpdated << endl;

                StringS rfFreqGHzStr = FloatS(rfFreqS/1e9).GetText();
                IntS dotIndex = rfFreqGHzStr.Find(".");
                if(dotIndex>=0)
                {
                    rfFreqGHzStr = rfFreqGHzStr.Replace(dotIndex,1,"d");
                }

                LoopConditionStrS = "GenOpt" + generatorOption.GetText() + "_RF_" + rfFreqGHzStr + "GHz_" + "LO_" + LOOffsetMHzStr + "MHz_" + TesterNameStrS; // also used in MeasurEvm as part of plot file name

                StringS conditonStrS = "GenOpt=" + generatorOption.GetText() + ", GenFreq" + fNumS.GetText() + "=" + rfFreqS.GetText() + ", GenLevel" + fNumS.GetText() + "=" + srcLevelS.GetText(); // used in dlog comments

            double optTimeSkew = 0.0; // seconds
            double optPhaseSkew = 0.0; // degrees
            double optAmplitudeSkew = 0.0; // percent

                //--------------------------------------------------------------------------------------------------
                // EVM TEST
                //--------------------------------------------------------------------------------------------------

            FloatS evmS = 0.0;
            FloatS minEvmS = 0.0;
            FloatS optEvmS = 0.0;
                if( Enable_EVM)
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     EVM........................ " + conditonStrS + " ... Enabled";
                        pDatalogger->DLogTestMessage(0, testStrS);
                    }

            ///////////////////////////////////
            // Determine the evm with 0 Skew
            ///////////////////////////////////

                    if( IS_TESTER) evmS = MeasureEvm( srcPortML, msrPortML, 
                                       srcLevelS, rfFreqS,
                                       iDataM1D, qDataM1D, refDataM1D, 
                                       portIndex, &srcModPrtIdxs[0], &msrModPrtIdxs[0], 
                                       optTimeSkew, optPhaseSkew, optAmplitudeSkew );
                    else evmS =0.0;

            if( ExpandedDatalog) cout << "\t evmS ( no Skew ) =" << evmS << endl;

                    if( !EnableCharacterizeLevelVsFreq)
                    {

            // Datalog Magnitude With No Skew Values
            TASK_TRACE_COUT << "\t//Datalog No Skew EVM Values" <<  endl;
            IntS dlogTestID = 100*generatorOption+5000;
            PinM dlogPort = srcPortML[0];
            FloatS dlogValue=evmS;
            FloatS dlogTarget=0.0, dlogLoLim=-10.0, dlogHiLim=10.0;
            GetTaskLimits("MagnitudeNoSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        StringS
                        dlogComment = "Raw EVM Percent,                " + conditonStrS; 
            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogValue,
                                          dlogTarget,
                                          dlogLoLim,
                                          dlogHiLim,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_NONE,
                                          dlogComment,
                                          2,
                                          STDF_RATIO_LINEAR);

            ///////////////////////////////////
            // Determine the Optimal Time Skew
            ///////////////////////////////////
            
            TASK_TRACE_COUT << "\tDetermine the Optimal Time Skew" << endl;
            minEvmS = +1000.0;
            for( double timeSkew = -800e-12; timeSkew<=+800e-12; timeSkew += TimeSkewResolution*1.0e-12)
            {
                // measure evm
                            if( IS_TESTER) evmS = MeasureEvm( srcPortML, msrPortML, 
                                               srcLevelS, rfFreqS,
                                               iDataM1D, qDataM1D, refDataM1D, 
                                               portIndex, &srcModPrtIdxs[0], &msrModPrtIdxs[0], 
                                               timeSkew, optPhaseSkew, optAmplitudeSkew );
                            else evmS = 0.0;
 
                // find optimum evm value and timeSkew
                if(  evmS < minEvmS )
                {
                    minEvmS = evmS;
                    optEvmS = evmS;
                    optTimeSkew = timeSkew;
                }
                if( ExpandedDatalog) 
                {
                    cout << "\t\ttimeSkew=" << timeSkew
                        << ",\t evmS=" << evmS 
                        << ",\t minEvmS=" << minEvmS  
                        << ",\t toptTimeSkew=" << optTimeSkew  << endl; 
                } 
            } // for( double timeSkew

            // Datalog Optimal Time Skew Values
            TASK_TRACE_COUT << "\t//Datalog Optimal Time Skew Values" <<  endl;
            dlogTestID = 100*generatorOption + 1000;
            dlogPort = srcPortML[0];
            dlogValue=optTimeSkew*1.0e12; // picoseconds
            dlogTarget=0.0, dlogLoLim=-800.0, dlogHiLim=+800.0;
            GetTaskLimits("TimeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogComment = "IQ Skew Correction,             " + conditonStrS;
            TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dlogComment, 2, STDF_RATIO_LINEAR);

            ///////////////////////////////////
            // Determine the Optimal Phase Skew
            ///////////////////////////////////

            TASK_TRACE_COUT << "\tDetermine the Optimal Phase Skew" << endl;
            minEvmS = +1000.0;
            for( double phaseSkew = -1.0; phaseSkew<=+1.0; phaseSkew += PhaseSkewResolution )
            {
                // measure evm
                            if( IS_TESTER) evmS = MeasureEvm( srcPortML, msrPortML, 
                                               srcLevelS, rfFreqS,
                                               iDataM1D, qDataM1D, refDataM1D, 
                                               portIndex, &srcModPrtIdxs[0], &msrModPrtIdxs[0], 
                                               optTimeSkew, phaseSkew, optAmplitudeSkew );
                            else evmS = 0.0;

                // find optimum evm value and timeSkew
                if(  evmS < minEvmS )
                {
                    minEvmS = evmS;
                    optEvmS = evmS;
                    optPhaseSkew = phaseSkew;
                }
                if( ExpandedDatalog) 
                {
                    cout << "\t\tphaseSkew=" << phaseSkew
                        << ",\t evmS=" << evmS 
                        << ",\t minEvmS=" << minEvmS   
                        << ",\t optPhaseSkew=" << optPhaseSkew  << endl; 
                } 

            } // for( double phaseSkew 

            // Datalog Optimal Phase Skew Values
            TASK_TRACE_COUT << "\t//Datalog Optimal Phase Skew Values" <<  endl;
            dlogTestID = 100*generatorOption + 2000;
            dlogValue=optPhaseSkew;
            dlogTarget=0.0, dlogLoLim=-1.0, dlogHiLim=+1.0;
            GetTaskLimits("PhaseSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogComment = "Quadrature Phase Correction,    " + conditonStrS;
            TaskPass &= pDatalogger->DLog( dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dlogComment, 2, STDF_RATIO_LINEAR);
 
            ///////////////////////////////////
            // Determine the Optimal Amplitude Skew
            ///////////////////////////////////

            TASK_TRACE_COUT << "\tDetermine the Optimal Amplitude Skew" << endl;
            minEvmS = +1000.0;
            for( double amplitudeSkew = -5.0; amplitudeSkew<=+5.0; amplitudeSkew += AmplitudeSkewResolution )
            {
                // measure evm
                            if( IS_TESTER) evmS = MeasureEvm( srcPortML, msrPortML, 
                                               srcLevelS, rfFreqS, 
                                               iDataM1D, qDataM1D, refDataM1D, 
                                               portIndex, &srcModPrtIdxs[0], &msrModPrtIdxs[0], 
                                               optTimeSkew, optPhaseSkew, amplitudeSkew );
                            else evmS = 0.0;

                // find optimum evm value and timeSkew
                if(  evmS < minEvmS )
                {
                    minEvmS = evmS;
                    optEvmS = evmS;
                    optAmplitudeSkew = amplitudeSkew;
                }
                if( ExpandedDatalog) 
                {
                    cout << "\t\tamplitudeSkew=" << amplitudeSkew
                        << ",\t evmS=" << evmS 
                        << ",\t minEvmS=" << minEvmS   
                        << ",\t optAmplitudeSkew=" << optAmplitudeSkew  << endl; 
                }            
            } // for( double phaseSkew
                    
            // Datalog Optimal Amplitude Skew Values
            TASK_TRACE_COUT << "\t//Datalog Optimal Amplitude Skew Values" <<  endl;
            dlogTestID = 100*generatorOption + 3000;
            dlogPort = srcPortML[0];
            dlogValue=optAmplitudeSkew;
            dlogTarget=0.0, dlogLoLim=-5.0, dlogHiLim=+5.0;
            GetTaskLimits("AmplitudeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogComment = "Amplitude Imbalance Correction, " + conditonStrS;
            TaskPass &= pDatalogger->DLog( dlogTestID, dlogPort, dlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dlogComment, 2, STDF_RATIO_LINEAR);                    

            ///////////////////////////////////
            // Determine the evm with optimum skews
            ///////////////////////////////////

                        bool doPlotData = true;
                        if( IS_TESTER) evmS = MeasureEvm( srcPortML, msrPortML, 
                                           srcLevelS, rfFreqS, 
                                           iDataM1D, qDataM1D, refDataM1D, 
                                           portIndex, &srcModPrtIdxs[0], &msrModPrtIdxs[0], 
                                           optTimeSkew, optPhaseSkew, optAmplitudeSkew, 
                                           PlotToScreen && SinglePlotIsSelected, doPlotData );
                        else evmS = 0.0;

            if( ExpandedDatalog) cout << "\t evmS ( Optimal Skew ) =" << evmS << endl;

            // Datalog Magnitude Skew Values
            TASK_TRACE_COUT << "\t//Datalog Optimal EVM Values" <<  endl;
            dlogTestID = 100*generatorOption+4000;
            dlogPort = srcPortML[0];
            dlogValue=evmS;
            dlogTarget=0.0, dlogLoLim=-2.0, dlogHiLim=2.0;
            GetTaskLimits("MagnitudeSkewLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogComment = "Corrected EVM Percent,          "  + conditonStrS; 
            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogValue,
                                          dlogTarget,
                                          dlogLoLim,
                                          dlogHiLim,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_NONE,
                                          dlogComment,
                                          2,
                                          STDF_RATIO_LINEAR);

                    } // if( !EnableCharacterizeLevelVsFreq)

                } // end if( Enable_EVM )
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     EVM ....................... " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage(0, testStrS);
                    }
                }

                if (!isTestSkipped && !EnableCharacterizeLevelVsFreq )
                    pDatalogger->DLogTestMessage( 0, "");


                //--------------------------------------------------------------------------------------------------
                // NOISE FLOOR 50 OHM TEST 
                //--------------------------------------------------------------------------------------------------

                if( Enable_NoiseFloor_50Ohm)
                {
                   if( !EnableCharacterizeLevelVsFreq)
                   {
                       StringS testStrS = "     NoiseFloor_50Ohm .......... " + conditonStrS + " ... Enabled";
                       pDatalogger->DLogTestMessage(0, testStrS);
                   }

                    // Connect the msrPortM to 50Ohm termination on the Loadboard ( time hit) 
                    TASK_TRACE("RF.ConnectAutoCalLoadBoard(msrPortML, RF_AUTOCAL_50OHM);", "CALL");
                    IF_TESTER RF.ConnectAutoCalLoadBoard(msrPortML, RF_AUTOCAL_50OHM);
                    IF_TESTER TIME.Wait(ALBConnectDelay);

                    FloatS1D SampleDataS1D(numSamples,0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortML[0], msrPortML[0], 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      false /* doCW*/, false /* doModNoPat*/,
                                      iDataSize, qDataSize);

                    // Save Time Domain Data to Arrays
                    TASK_TRACE_COUT << "Write Time Domain to Array " << endl;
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

                    // Plot Time Domain
                    IntS portNum = GetChanFromPinM( srcPortML[0] );
                    TASK_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected ) pTD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if(PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_50Ohm_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Read Frequency Domain
                    TASK_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    TASK_TRACE_VAL(resFreq)
                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
                    TASK_TRACE_VAL(FreqDomainData)
                    TASK_TRACE_VAL(FreqDomainData.GetSize())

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
                    TASK_TRACE_COUT << "if (PlotToScreen && SinglePlotIsSelected) pFD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_50Ohm_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                    // Reconnect the loadboard to 10dB thru ( time hit)
                    TASK_TRACE("RF.ConnectAutoCalLoadBoard(srcPortML, msrPortML, RF_AUTOCAL_THRU);", "CALL");
                    IF_TESTER RF.ConnectAutoCalLoadBoard(srcPortML, msrPortML, RF_AUTOCAL_THRU);
                    IF_TESTER TIME.Wait(ALBConnectDelay);
                    
                } // end if( Enable_NoiseFloor_50Ohm)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_50Ohm .......... " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage(0, testStrS);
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
                      pDatalogger->DLogTestMessage(0, testStrS);
                  }

                    // Connect the msrPortML to srcPortML[0] thru a 10dB pad the Loadboard( assume this is done)
                    FloatS1D SampleDataS1D(numSamples,0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortML[0], msrPortML[0], 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      true /* doCW*/, false /* doModNoPat*/,
                                      iDataSize, qDataSize);

                    IntS portNum = GetChanFromPinM( srcPortML[0] );

                    // Plot Time Domain
                    TASK_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pTD_NF_CW_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_CW_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Save Time Domain Data to Arrays
                    TASK_TRACE_COUT << "Write Time Domain to Array " << endl;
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

                    // Read Frequency Domain
                    TASK_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    TASK_TRACE_VAL(resFreq)
                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
                    TASK_TRACE_VAL(FreqDomainData)
                    TASK_TRACE_VAL(FreqDomainData.GetSize())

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
                    TASK_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pFD_NF_CW_Plot->PlotdBm(0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_CW_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                    // Return to Mod Mode
                    IF_TESTER RF.SelectSetup(rfSetupMODS);

                } // end if( Enable_NoiseFloor_CW)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_CW ............. " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage(0, testStrS);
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
                        pDatalogger->DLogTestMessage(0, testStrS);
                    }

                    // Connect the msrPortM to srcPortML[0] thru a 10dB pad the Loadboard ( Assume this is done)

                    FloatS1D SampleDataS1D(numSamples,0.0);
                    IF_TESTER SampleDataS1D = SpecialConditionMeasure(srcPortML[0], msrPortML[0], 
                                      srcLevelS, rfFreqS, 
                                      iDataM1D, qDataM1D, refDataM1D, 
                                      portIndex, srcModeS, 
                                      0.0 /*optTimeSkew*/, 0.0 /*optPhaseSkew*/, 0.0 /*optAmplitudeSkew*/, 
                                      false /*doPlot not used*/, false /*doPlotData not used*/,
                                      false /* doCW*/, true /* doModNoPat*/,
                                      iDataSize, qDataSize);


                    // Plot Time Domain
                    IntS portNum = GetChanFromPinM( srcPortML[0] );
                    TASK_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pTD_NF_MOD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pTD_NF_MOD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS );
                    }

                    // Save Time Domain data to Arrays
                    TASK_TRACE_COUT << "Write Time Domain to Array " << endl;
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
                    TASK_TRACE_COUT << "Write Freq Domain to Array " << endl;
                    FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
                    TASK_TRACE_VAL(resFreq)
                    FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
                    LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
                    TASK_TRACE_VAL(FreqDomainData)
                    TASK_TRACE_VAL(FreqDomainData.GetSize())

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
                    TASK_TRACE_COUT << "if( PlotToScreen && SinglePlotIsSelected) pFD_NF_MOD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, DRF +  portNum.GetText() );" << endl;
                    if( PlotToScreen && SinglePlotIsSelected)
                    {
                        pFD_NF_MOD_Plot->PlotdBm(0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText() ); //, PlotFileNameS);
                    }

                } // end if( Enable_NoiseFloor_Mod)
                else
                {
                    if( !EnableCharacterizeLevelVsFreq)
                    {
                        StringS testStrS = "     NoiseFloor_Mod(No Pattern)  " + conditonStrS + " ... Disabled";
                        pDatalogger->DLogTestMessage(0, testStrS);
                    }
                }

                // fails only progress indicator
                cout << "." << flush;
                if (!isTestSkipped && !EnableCharacterizeLevelVsFreq )
                    pDatalogger->DLogTestMessage( 0, "");

            } // end of FIndex loop 

            RF.DeleteSetup(rfSetupMODS);

        } // generatorOption

    } // for( portIndex 

    // terminate the fails only progress indicator
    cout << endl;

    if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF );

    if (PlotToScreen && SinglePlotIsSelected) 
    {
        if( PauseForScreenPlotZooming)
        {
            // prompt for Zooming
            StringS keyboardStr;
            IO.Print(IO.Stdout, "\n\n ******** ATTENTION \n\n ******** PAUSED FOR ZOOMING PLOTS:\n ******** to CONTINUE press Return Key ******** \n");
            IO.ReadLine(IO.Stdin, keyboardStr);
            TASK_TRACE_VAL( keyboardStr)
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
        seriesLabels[i] = "DRF" + i.GetText();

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
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_EVM_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_EVM, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_EVM_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
    }

    if( Enable_NoiseFloor_50Ohm && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NF50_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NF50, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NF50_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
    }

    if( Enable_NoiseFloor_CW && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFCW_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NFCW, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFCW_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
    }

    if( Enable_NoiseFloor_Mod && PlotToFile)
    {
        seriesLabels[0] = "Time";
        if(G1F1Updated) WriteSVArray(TimeDomainG1F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(TimeDomainG2F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(TimeDomainG1F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(TimeDomainG2F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(TimeDomainG1FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(TimeDomainG2FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_TimeDomain_NFMOD_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );

        seriesLabels[0] = "Freq";
        if(G1F1Updated) WriteSVArray(FreqDomainG1F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F1Updated) WriteSVArray(FreqDomainG2F1_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreq0Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1F2Updated) WriteSVArray(FreqDomainG1F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2F2Updated) WriteSVArray(FreqDomainG2F2_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreq1Str + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G1FXUpdated) WriteSVArray(FreqDomainG1FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt1_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
        if(G2FXUpdated) WriteSVArray(FreqDomainG2FX_S2D_NFMOD, seriesLabels, PlotFilePathS + "RF32ChkConnectionsAwg_FreqDomain_NFMOD_GenOpt2_RF_" + RFFreqXStr + "GHz_LO_" + LOOffsetMHzStr + "MHz_"+ TesterNameString  + ".txt", "\t", false, 0, precisionS );
    }


} // RF32CheckConnectionsAwg::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckConnectionsAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

} // RF32CheckConnectionsAwg::TaskCleanup

void RF32CheckConnectionsAwg::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input regValues for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameter("SelectedPortNum", SelectedPortNum);
} // RF32CheckConnectionsAwg::UpdateCharParams

 BoolS RF32CheckConnectionsAwg::ReadDataFile( FloatM1D& dataM1D, const StringS& dataFileNameS)
 {
     BoolS statusS = true;
	 FloatS1D dataS1D;

     IntS FileHandle = IO.Open( dataFileNameS, "r");
     if(FileHandle)
     {
        ConvertFromS conversion_type = NO_CONVERT;
        IntS bytesS = IO.Inquire(FileHandle);

        conversion_type = BIG_ENDIAN_FLOAT;
        IntS elements = bytesS/4;
 
        dataS1D.Resize(elements);
        statusS = IO.Read( FileHandle, dataS1D, conversion_type);
        IO.Close(FileHandle); 

        dataM1D = dataS1D;
        statusS = true;        
     }
     else
     {
         cout << "\tERROR: Unable To Open File " << dataFileNameS << endl;
         throw TaskIncompleteException("Unable to Open Data File", __FILE__, __LINE__);
         statusS = false;
     }

     return( statusS );
 } // RF32CheckConnectionsAwg::ReadDataFile


 FloatS RF32CheckConnectionsAwg::MeasureEvm( PinML& srcPortML, PinML& msrPortML, 
                                             FloatS& srcLevelS, FloatS rfFreqS, 
                                             FloatM1D& iDataM1D, FloatM1D& qDataM1D, FloatM1D& refDataM1D,   
                                             int portIndex, IntS* srcModPrtIdxs, IntS* msrModPrtIdxs,   
                                             double timeSkew, double phaseSkew, double amplitudeSkew,
                                             bool doPlot, bool doPlotData )
 {
     TASK_TRACE("RF32CheckConnectionsAwg::MeasureEvm", "ENTER");
     FloatS evm = 0.0;

     //-----------
     // Modulation
     //-----------

            // Disable Modulation and Disconnect AWG
            TASK_TRACE_COUT << "\t//Disable Modulation and Disconnect AWG" <<  endl;
            RF.DisableModulation(srcPortML);
            RF.DisconnectAWG(srcPortML);
            RF.DeleteWaveform("SkewedWaveForm");

            // Skew the waveform
            TASK_TRACE_COUT << "\t//Skew the waveform" <<  endl;
            FloatM1D iDataSkewedM1D = iDataM1D;
            FloatM1D qDataSkewedM1D = qDataM1D;

//HIJACK START
            IntS iDataSize = iDataM1D.GetSize();
            IntS qDataSize = qDataM1D.GetSize();
            FloatM1D iNoPatM1D( iDataSize, 1.0); // 1  gives CW TEMPORARY CHANGE
            FloatM1D qNoPatM1D( qDataSize, 0.0); 
            if(0)
            {
                iDataSkewedM1D = iNoPatM1D;
                qDataSkewedM1D = qNoPatM1D;
                cout << "HIJACK WAVEFORM" << " I=" << iDataSkewedM1D << " Q=" << qDataSkewedM1D << endl;
                timeSkew = 0.0;
                phaseSkew = 0.0;
                amplitudeSkew = 0.0;
            }
//HIJACK END

            double sampleRate = 80.0e6; 
            double ifFreq = -20.0e6;           
            double LOOffset = ifFreq;          
            SkewWaveform( iDataM1D, qDataM1D, sampleRate, timeSkew, phaseSkew, amplitudeSkew, iDataSkewedM1D, qDataSkewedM1D );

            // Define the Skewed Waveform
            TASK_TRACE_COUT << "\t//Define the Waveform" <<  endl;
            double awgFilterValue = 49.0e6; //  9.0e6, 49.0e6, 99.0e6 ?;

            RFModulationModeS modulationMode = RF_MODULATION_I_Q;
            TASK_TRACE_COUT << "\tRF.DefineWaveform( \"SkewedWaveForm\", " << srcPortML << ", " << sampleRate << ", " << awgFilterValue << ", " << modulationMode << ");" <<  endl;
            RF.DefineWaveform( "SkewedWaveForm", srcPortML, sampleRate, awgFilterValue, modulationMode);

            // Load the Waveform
            TASK_TRACE_COUT << "\t//Load the Waveform" <<  endl;
            TASK_TRACE_COUT << "\tRF.LoadWaveform(\"SkewedWaveForm\", iDataM1D, qDataSkewedM1D,  RF_TONE_1);" <<  endl;
            RF.LoadWaveform("SkewedWaveForm", iDataSkewedM1D, qDataSkewedM1D,  RF_TONE_1);
            RF.SelectWaveform("SkewedWaveForm", srcPortML, RF_MODULATION_I_Q);


            //--------
            // Measure
            //--------
    
            // Setup Digitizer 
            TASK_TRACE_COUT << "\t//Setup Digitizer" <<  endl;
            int numSymbols = 16;
            int numSamples = 8192;//(numSymbols + 5) * 320;
            IntS numSamplesS = numSamples; // 8192;

            int numUTPs = AverageUTPs;
            TASK_TRACE_COUT << "\tRF.SetDigitizer( " << msrPortML << ", " << sampleRate << ", " << numSamples << ");" <<  endl;
            if( !using_sim )
            RF.SetDigitizer(msrPortML, sampleRate, numSamples, numUTPs, RF_AVERAGE_UTP);

            FloatS1D SampleDataS1D( numSamplesS); 

            // Use Bypass Discriminator
            RF_PORT_DISCRIMINATOR discriminator=RF_PORT_DISCRIMINATOR_BYPASS;
            TASK_TRACE_COUT << "\tRFDIAG.SetPortRcvRFDiscriminator( " << msrPortML << ", " << discriminator << ");" <<  endl;           
            RFDIAG.SetPortRcvRFDiscriminator( msrPortML, discriminator); 

            // Setup to Measure RF Signal
            double msrLevel = +10.0;
            RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
            double diplexFreq = 50.0e6;
            double filterFreq = 50.0e6;
            RF_RCV_PATH path = RF_RCV_PATH_4;  // PATH_4 THRU  PATH_5 -12DB
            int msrPathIndex = MeasurePathIndex;
            switch( msrPathIndex)
            {
            case 2:
                path = RF_RCV_PATH_2;  // +32dB
                break;
            case 3:
                path = RF_RCV_PATH_3;  // +16dB
                break;
            case 4:
                path = RF_RCV_PATH_4;  // Thru
                break;
            case 5:
                path = RF_RCV_PATH_5;  // -12dB
                break;
            case 6:
                path = RF_RCV_PATH_6;  // -28dB
                break;
            default:
                path = RF_RCV_PATH_4;  // Thru
                break;
            }
    TASK_TRACE_COUT << "\tRFDIAG.SetMeasureUser( " << msrPortML << ", " << path << ", RF_SCALAR, " << msrLevel << ", " << rfFreqS << ", " << ifFreq << ", " <<filterType<< ", " <<filterFreq<< ", " <<diplexFreq<< ");" <<  endl;
    RFDIAG.SetMeasureUser( msrPortML, path, RF_SCALAR, msrLevel, rfFreqS, ifFreq, filterType, filterFreq, diplexFreq);

    //-------
    // Source
    //-------

    // Setup to Source RF
    TASK_TRACE_COUT << "\t//Setup to Source RF" <<  endl;

    // Pick path based on frequency  RF_SRC_PATH_12=RF_SRC_PATH__0DB_THRU_0DB_THRU__0DB    RF_SRC_PATH_11=RF_SRC_PATH__0DB_THRU_0DB_GAIN__0DB    RF_SRC_PATH_1=RF_SRC_PATH__0DB_GAIN_0DB_GAIN__0DB
    RFSrcPathS srcPathS = (rfFreqS<2.0e9) ? ( RF_SRC_PATH_12 ) : ( (rfFreqS<5.0e9) ? (RF_SRC_PATH_11) : (RF_SRC_PATH_1) ); // match to tables in GetGenLevel()

    //lower srcLevelS if peak meaurement is overranging
    bool peakIsOverranged = false;
    int numMsrAttempts = 0;
    int maxNumMsrAttempts = EnableCharacterizeLevelVsFreq ? 1 : 3; // 1 attempt when characterizing
    double srcLevelStep = 2.0; // dB
    do
    {
        // reset overranged boolean 
        peakIsOverranged = false;

        // set source and measure

        TASK_TRACE_COUT << "\tRF.SetSource( " << srcPortML << ", " << srcPathS << ", " << srcLevelS << ", " << rfFreqS << ");" <<  endl;
        RFDIAG.SetSource(srcPortML, srcPathS, srcLevelS, rfFreqS);  

        RF_BRICK brick = RF_BRICK_NONE;
        RF_MODULE module = RF_MODULE_NONE; 
        GetBrickAndModule( srcPortML, brick, module );

        // Setup and Connect AWG and Enable Modulation
        TASK_TRACE_COUT << "\t//Setup and Connect AWG and Enable Modulation" <<  endl;
        RF.SetAWGGain( srcPortML, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
        RF.SetAWGCommonModeOffset(srcPortML, 0.0, RF_MODULATION_I_Q);
        RF.ConnectAWG(srcPortML, RF_MODULATION_I_Q);
        RF.EnableModulation(srcPortML);

        //-----------
        // Dump Trace
        //-----------

        // Use IFDSA=0 and AMP=NoGn
        brick = RF_BRICK_NONE;
        module = RF_MODULE_NONE; 
        GetBrickAndModule( msrPortML, brick, module );
        UnsignedS msrBrick = brick;
        UnsignedS msrModule = module;
        RFPortRcvModeS msrModeS = RF_PORT_RCV_MODE_SCALAR; 

        if(RFDumpTrace) 
            for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
             RFDIAG.Dump(brick);

        //--------
        // Prepare
        //--------

        TASK_TRACE_COUT << "\tRF.Prepare();" <<  endl;
        RF.Prepare();
        RF.StartAWG(srcPortML, RF_MODULATION_I_Q, RF_TONE_1);
        TIME.Wait(AwgDelay);
     
        //--------------
        // Start Measure
        //--------------
             
        // Measure and Read TimeDomain data
        TASK_TRACE_COUT << "\t//Measure and Read TimeDomain data" <<  endl;
        RF.StartMeasure(msrPortML);
        TIME.Wait(0.100); //numSamples/sampleRate+100.0e06);

        //-----
        // Read
        //-----

        FloatM1D timeDataM1D( numSamplesS);
        RF.ReadTimeDomain(msrPortML[0], RF_DATA_RAW, timeDataM1D, UTL_VOID);
        SampleDataS1D = timeDataM1D[SITE_1];
        TASK_TRACE_COUT << "\tSampleDataS1D = " <<  SampleDataS1D << endl;

        FloatS maxpeak = MATH.Max(timeDataM1D[SITE_1]);
        FloatS minpeak = MATH.Min(timeDataM1D[SITE_1]);
        if(maxpeak<0.0) maxpeak= -maxpeak;
        if(minpeak>0.0) minpeak= -minpeak; 
        FloatS peak    = MATH.Max(maxpeak,-minpeak);
        FloatS peakRMS = peak * 0.707;
        FloatS peakPwr = 10.0 * MATH.Log( peakRMS * peakRMS /50.0 /0.001 );

        if(EnableCharacterizeLevelVsFreq)
        {
            RFSrcPathM1D sourcePaths = RFDIAG.GetSourcePath(srcPortML);
            cout << "********************* " << msrPortML[0] << " timeDomain=" << timeDataM1D << " peakPwr=" << peakPwr << " srcLevelS=" << srcLevelS << " rfFreqS=" << rfFreqS << " gain=" << peakPwr-srcLevelS << " SrcPath=" << sourcePaths << " *****************" << endl;
            return 0.0;
        }

        numMsrAttempts++;
        if( peak > 0.95)
            peakIsOverranged = true;

        // prepare to measure again if overranged
        if(peakIsOverranged)
        {
            srcLevelS -= srcLevelStep;
            TASK_TRACE_COUT << "Stepping Source Level Down " << srcLevelStep << " to " << srcLevelS << "dBm" << endl;
        }
    }
    while( peakIsOverranged && (numMsrAttempts < maxNumMsrAttempts ) );


    IntS portNum = GetChanFromPinM( srcPortML[0] );

    //-----------------
    // Plot Freq Domain
    //-----------------

    if(doPlot) 
    {
        pFD_Plot->PlotdBm(  0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText());
    }

    //---------------------------
    // Write Freq Domain to Array
    //---------------------------

    if( doPlotData)
    {
        TASK_TRACE_COUT << "Write Freq Domain to Array " << endl;
        FloatS  resFreq = sampleRate / SampleDataS1D.GetSize();
        TASK_TRACE_VAL(resFreq)
        FloatS1D FreqDomainData(SampleDataS1D.GetSize() / 2);
        LogdBm(SampleDataS1D.GetSize(), 50.0, SampleDataS1D,  FreqDomainData);
        TASK_TRACE_VAL(FreqDomainData)
        TASK_TRACE_VAL(FreqDomainData.GetSize())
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

    //--------------
    // Calculate EVM
    //--------------

    TASK_TRACE_COUT << "\t//Calculate EVM" <<  endl;
    FloatS SymbolsS = 16;
    FloatS1D RefIdealS1D( numSamplesS); 
    RefIdealS1D = refDataM1D[SITE_1];
    FloatS2D ConstellationS2D( SymbolsS * 52, 2);

    TASK_TRACE_COUT << "\t//evm = EVM.OfdmEvm( SampleDataS1D, RefIdealS1D, sampleRate, SymbolsS, ConstellationS2D);" <<  endl;
    evm = EVM.OfdmEvm( SampleDataS1D, RefIdealS1D, sampleRate, SymbolsS, ConstellationS2D);
    TASK_TRACE_COUT << "\tevm = " <<  evm << endl;

    //------------------
    // Plot Ref Waveform
    //------------------

    FloatS1D rDataS1D = refDataM1D[SITE_1];
    if(doPlot && ExpandedDatalog) 
    {
        pR_Plot->PlotYSeries( 0, rDataS1D);
    }

    //-----------------------------------------
    // Plot Time Domain (reordered by OfdmEvm()
    //-----------------------------------------

    if(doPlot && ExpandedDatalog) 
    {
        pT_Plot->PlotYSeries( 0, SampleDataS1D);
    }
    if(doPlot)
    {
        pTD_Plot->PlotTimeDomain( 0, SampleDataS1D, sampleRate, "DRF" +  portNum.GetText());
    }

    //---------------------------
    // Write Time Domain to Array
    //---------------------------

    if( doPlotData)
    {
        TASK_TRACE_COUT << "Write Time Domain to Array " << endl;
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


    //-------------------
            // Plot Constellation
    //-------------------
             
    TASK_TRACE_COUT << "if (doPlot) pC_Plot->PlotXYSeries(0, ConstellationS2D, DRF + portNum.GetText() );" << endl;
    StringS plotType = "Constellation_EVM";
    if(doPlot)
    {
        pC_Plot->PlotXYSeries( 0, ConstellationS2D, "DRF" +  portNum.GetText());
    }
  
    //-----------------------------------------
    // Write a Constellation file for each port
    //-----------------------------------------

    IntS headerSizeS = ConstellationS2D.GetSize(1);
    StringS1D headersS1D(headerSizeS, "");
    headersS1D[0] = "X";
    headersS1D[1] = "Y";
    StringS PlotFileNameS = PlotFilePathS + TaskNameS +  "_"  + plotType + "_" + LoopConditionStrS + "_DRF_" + portNum.GetText() + PlotSuffixS;
    if( PlotToFile)
    {
        WriteSVArray(ConstellationS2D, headersS1D, PlotFileNameS);
    }

    //-----------------
    // RESET CONDITIONS
    //----------------

    //set source very low so it doesn't affect next setup
    RF.SetSource(srcPortML, -119, rfFreqS);

    RF.DisableModulation(srcPortML);
    RF.StopAWG(srcPortML, RF_MODULATION_I_Q, RF_TONE_1);
    TASK_TRACE("RF32CheckConnectionsAwg::MeasureEvm", "EXIT");

     return( evm );

 } // RF32CheckConnectionsAwg::MeasureEvm


void RF32CheckConnectionsAwg::SkewWaveform( FloatM1D& iDataM1D, FloatM1D& qDataM1D, double sampleRate, double timeSkew, double phaseSkew, double amplitudeSkew, FloatM1D& iDataSkewedM1D, FloatM1D& qDataSkewedM1D )
{
        if( timeSkew==0.0 && phaseSkew==0.0 && amplitudeSkew==0.0)
        {
            iDataSkewedM1D = iDataM1D;
            qDataSkewedM1D = qDataM1D;
        }
        else        
        {
            // copy input arrays            
            FloatM1D iDataWorkingM1D = iDataM1D;
            FloatM1D qDataWorkingM1D = qDataM1D;

            // deskew
            SkewIQ( iDataWorkingM1D, qDataWorkingM1D, sampleRate, timeSkew );  
               
            QuadraturePhaseCorrection( iDataWorkingM1D, qDataWorkingM1D, phaseSkew );

            qDataWorkingM1D *=   (100.0 + amplitudeSkew)/100.0; 
                
            //NormalizeToRss( iDataWorkingM1D, qDataWorkingM1D);  

            // place in MS array           
            iDataSkewedM1D = iDataWorkingM1D;
            qDataSkewedM1D = qDataWorkingM1D;
        }



} // RF32CheckConnectionsAwg::SkewWaveform


/////////////////////////////////////
// A copy from Apps ModDemoLibrary
/////////////////////////////////////

void RF32CheckConnectionsAwg::SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatM slope = skew_seconds * (sample_rate/FloatM((unsigned)array_size))*2.0*MATH.Rad(FloatM(180.0));
    FloatM offset = 0.0  ;  //slope;
    FloatM1D phase_ramp(array_size/2);

    phase_ramp = MATH.GenerateRamp(array_size/2,offset,slope*array_size/2 + offset);

    FloatM1D cos_ary = MATH.Cos(phase_ramp);
    FloatM1D sin_ary = MATH.Sin(phase_ramp);
    FloatM1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size/2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size/2);

    q_ary = MATH.FFT(q_ary);
    FloatM1D dc_nyq(2);
    dc_nyq.Slice(0,1) = FloatM1D(q_ary.Slice(0, 1));

    q_ary = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0,1) = dc_nyq;
    q_ary = MATH.InverseFFT(q_ary);
} //  RF32CheckConnectionsAwg::SkewIQ

void RF32CheckConnectionsAwg::QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg)
{
    if(phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary*MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary*MATH.Cos(MATH.Rad(phasedeg));
    }
} // RF32CheckConnectionsAwg::QuadraturePhaseCorrection

FloatS1D RF32CheckConnectionsAwg::SpecialConditionMeasure(PinM &srcPortM, PinM &msrPortM,
                                                FloatS srcLevelS, FloatS rfFreqS,
                                                FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                                                int portIndex, RFPortSrcModeS const &srcModeS,
                                                double timeSkew, double phaseSkew, double amplitudeSkew,
                                                bool doPlot, bool doPlotData,
                                                bool doCW, bool doModNoPat,
                                                IntS iDataSize, IntS qDataSize)
{
    TASK_TRACE("RF32CheckConnectionsAwg::SpecialConditionMeasure", "ENTER");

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
        TASK_TRACE("  // Disable Modulation and Disconnect AWG", 0);
        RF.DisableModulation(srcPortM);
        RF.DisconnectAWG(srcPortM);
        RF.DeleteWaveform("SkewedWaveForm");
    }
    // Skew the waveform
    TASK_TRACE("  // Skew the waveform", 0);
    FloatM1D iDataSkewedM1D = iDataM1D; 
    FloatM1D qDataSkewedM1D = qDataM1D; 

    double sampleRate = 80.0e6;
    unsigned int numSamples = 8192;
    unsigned int decimationRatio = 4;
    double LOOffset = -20.0e6;
    double filterFreq = 50.0e6;
    //RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
    DSPFilterTypeS filterType = DSP_FILTER_BYPASS;
    if( !doCW)
    {
        SkewWaveform(iDataM1D, qDataM1D, sampleRate, timeSkew, phaseSkew, amplitudeSkew, iDataSkewedM1D, qDataSkewedM1D);
    }

    if( doModNoPat)
    {
        FloatM1D iNoPatM1D( iDataSize, 0.0); 
        //HIJACK FloatM1D iNoPatM1D( iDataSize, 1.0); // same as CW amplitude
        FloatM1D qNoPatM1D( qDataSize, 0.0); 
        iDataSkewedM1D = iNoPatM1D;
        qDataSkewedM1D = qNoPatM1D;
    }
    TASK_TRACE_VAL(iDataSkewedM1D);
    TASK_TRACE_VAL(qDataSkewedM1D);

    if( !doCW)
    {
        // Define the Skewed Waveform
        double const awgFilterValue = 49.0e6; //  9.0e6, 49.0e6, 99.0e6 ?;
        RFModulationModeS modulationMode = RF_MODULATION_I_Q;
        TASK_TRACE_COUT << "RF.DefineWaveform(\"SkewedWaveForm\", " << srcPortM << ", " << sampleRate << ", " << awgFilterValue << ", " << modulationMode << ");" <<  endl;
        RF.DefineWaveform("SkewedWaveForm", srcPortM, sampleRate, awgFilterValue, modulationMode);

        // Load the Waveform
        TASK_TRACE("  RF.LoadWaveform(\"SkewedWaveForm\", iDataM1D, qDataSkewedM1D,  RF_TONE_1);", "CALL");
        RF.LoadWaveform("SkewedWaveForm", iDataSkewedM1D, qDataSkewedM1D,  RF_TONE_1);
        RF.SelectWaveform("SkewedWaveForm", srcPortM, RF_MODULATION_I_Q);
    }

    //---------
    // MEASURE
    //---------

    // Setup Digitizer
    int numUTPs = AverageUTPs;
    if(!using_sim) RF.SetDigitizer(msrPortM, sampleRate, numSamples, numUTPs, RF_AVERAGE_UTP);

    // Use Bypass Discriminator
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    TASK_TRACE_COUT  << "RFDIAG.SetPortRcvRFDiscriminator(" << msrPortM << ", " << discriminator << ");" <<  endl;
    RFDIAG.SetPortRcvRFDiscriminator(msrPortM, discriminator);

    // Setup to Measure RF Signal Path
    RFRcvPathS const path((2 == MeasurePathIndex) ? RF_RCV_PATH_2 : // +32dB
                          (3 == MeasurePathIndex) ? RF_RCV_PATH_3 : // +16dB
                          (4 == MeasurePathIndex) ? RF_RCV_PATH_4 : //  Thru
                          (5 == MeasurePathIndex) ? RF_RCV_PATH_5 : // -12dB
                          (6 == MeasurePathIndex) ? RF_RCV_PATH_6 : // -28dB
                                                    RF_RCV_PATH_4); //  Thru
    FloatS const msrLevel (+10.0);
    RFFilterTypeS const IFFilterType(RF_FILTER_LOW_PASS);
    FloatS const IFFilterFreq(50.0e6);
    FloatS const diplexFreq(50.0e6);

    TASK_TRACE_COUT  << "RFDIAG.SetMeasureUser(" << msrPortM << ", " << path << ", RF_SCALAR, " << msrLevel << ", " << rfFreqS<< ", " << LOOffset << ", " << IFFilterType << ", " << IFFilterFreq << ", " << diplexFreq << "); //Setup to Measure RF Signal(2.408GHz, LOOffset 300MHz)" <<  endl;
    RFDIAG.SetMeasureUser(msrPortM, path, RF_SCALAR, msrLevel, rfFreqS, LOOffset, IFFilterType, IFFilterFreq, diplexFreq);
    // Use IFDSA=0 and AMP=NoGn

    //---------
    // SOURCE
    //---------

    // Pick path based on frequency  RF_SRC_PATH_12=RF_SRC_PATH__0DB_THRU_0DB_THRU__0DB    RF_SRC_PATH_11=RF_SRC_PATH__0DB_THRU_0DB_GAIN__0DB    RF_SRC_PATH_1=RF_SRC_PATH__0DB_GAIN_0DB_GAIN__0DB
    RFSrcPathS srcPathS = (rfFreqS<2.0e9) ? ( RF_SRC_PATH_12 ) : ( (rfFreqS<5.0e9) ? (RF_SRC_PATH_11) : (RF_SRC_PATH_1) ); // match to tables in GetGenLevel()

    TASK_TRACE_COUT << "\tRF.SetSource( " << srcPortM << ", " << srcPathS << ", " << srcLevelS << ", " << rfFreqS << ");" <<  endl;
    RFDIAG.SetSource(srcPortM, srcPathS, srcLevelS, rfFreqS); 

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(srcPortM, brick, module);

    if( !doCW)
    {
        // Setup and Connect AWG and Enable Modulation
        // needed because driver sets awggain to 1 for evm no skew test
        TASK_TRACE("  RF.SetAWGGain(srcPortML[0], 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q)", "CALL");
        RF.SetAWGGain(srcPortM, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
        TASK_TRACE("  RF.SetAWGCommonModeOffset(srcPortML[0], 0.0, RF_MODULATION_I_Q)", "CALL");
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

    TASK_TRACE("  RF.Prepare(); RF.StartAWG(srcPortML[0], RF_MODULATION_I_Q, RF_TONE_1);", "CALL");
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
    TASK_TRACE("  // Measure and Read TimeDomain data", 0);
    RF.StartMeasure(msrPortM);
    IF_TESTER TIME.Wait( 0.100); //numSamples/sampleRate+100.0e06) < 1ms;

    //---------
    // READ
    //---------

    FloatM1D timeDataM1D(numSamples);
    RF.ReadTimeDomain(msrPortM, RF_DATA_RAW, timeDataM1D, UTL_VOID);
    TASK_TRACE_VAL(timeDataM1D);

    SITE const site(*(ActiveSites.Begin()));
    FloatS1D SampleDataS1D(timeDataM1D[site]);
    if (ExpandedDatalog) cout << "  Time Domain Data =" << SampleDataS1D << endl;
    TASK_TRACE_VAL(SampleDataS1D);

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

    TASK_TRACE("RF32CheckConnectionsAwg::SpecialConditionMeasure", "EXIT");

    return SampleDataS1D;
} // end SpecialConditionMeasure

FloatS RF32CheckConnectionsAwg::GetGenLevel( FloatS freq)
{
    TASK_TRACE("RF32CheckConnectionsAwg::GetGenLevel", "ENTER");

    FloatS genLevel = 0.0;
    TASK_TRACE_VAL(freq)

    // generator to digitizer gain table
    const int tableSize = 11;
    double freqs[tableSize]            = { 0.1e9, 0.2e9, 0.5e9, 1.0e9, 1.999e9, 2.0e9, 3.0e9, 4.0e9, 4.999e9, 5.0e9, 6.0e9 }; // match with RFFreqsS1D frequencies
    double gen2DigTablePAX[tableSize]  = {  23.0,  10.0,   6.0,   5.0,    -2.0,  14.0,   7.0,    0.0,   -5.0,   0.0,  -2.0 }; // PAX  12-16-20  
    double gen2DigTableDMDx[tableSize] = {  18.0,   7.0,   3.0,   2.0,    -5.0,  11.0,   4.0,   -3.0,   -8.0,   3.0,  -5.0 }; // DMDx 12-16-20

    // get the generator to digitizer gain at frequency from the table
    FloatS gen2DigGainS = 0.0;
    bool found =  false;
    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    bool isDMDx = systemType.compare("PHX") == 0;
    for( int i=1; i<tableSize; i++)
    {
        if( freq<freqs[i] && freq>=freqs[i-1] )
        {
            double dFreq = freq - freqs[i-1];
            double spanFreq = freqs[i] - freqs[i-1];
            double spanGain = 0.0;
            if( isDMDx)
            {
                spanGain = gen2DigTableDMDx[i] - gen2DigTableDMDx[i-1];
                gen2DigGainS = gen2DigTableDMDx[i-1] + (dFreq/spanFreq) * spanGain;
            }
            else
            {
                spanGain = gen2DigTablePAX[i] - gen2DigTablePAX[i-1];
                gen2DigGainS = gen2DigTablePAX[i-1] + (dFreq/spanFreq) * spanGain;
            }
            TASK_TRACE_VAL(i)
            found = true;
            break;
        }
        if(found)
        {
            break;
        }
    }
    TASK_TRACE_VAL(gen2DigGainS)

    // calculate the generator level to achieve the target digitizer level from the gain
    TASK_TRACE_VAL( TargetDigLevel)

    genLevel = TargetDigLevel - gen2DigGainS;
    TASK_TRACE_VAL( genLevel)
 
    // do not exceed the max generator level
    FloatS maxGenLevel = GenLevelMax;
    if(genLevel > maxGenLevel)
    {
        genLevel = maxGenLevel;
        TASK_TRACE_VAL( genLevel)
    }

    TASK_TRACE("RF32CheckConnectionsAwg::GetGenLevel", "EXIT");

    return genLevel;
}


UDSTASK_CLASS(RF32CheckConnectionsAwg)


// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.Dump(2);
// RFDIAG.SetDebug( RF_DEBUG_OFF );

