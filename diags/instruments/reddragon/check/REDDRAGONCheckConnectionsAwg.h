#pragma once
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
// inspired from rf32/check/RF32CheckConnectionsAwg.h@@/main/UTL_integration/U1909_integration/2

#include "REDDRAGONBase.h"
#include "GNUplotSV.h" 

class REDDRAGONCheckConnectionsAwg : public REDDRAGONBase
{
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();           // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

private:
    //----------------
    // Task Parameters
    //----------------

    BoolS UseExternalGenerator;

    //----------------------------
    // Characterization Parameters
    //----------------------------

    IntS SelectedPortNum;
    IntS SelectedGenOptNum;
    IntS SelectedCarrierFreqNum;
    FloatS SelectedCarrierFreq;

    int NumFreqs;
    FloatS1D RFFreqsS1D; 

    BoolS Enable_EVM;
    BoolS Enable_NoiseFloor_50Ohm;
    BoolS Enable_NoiseFloor_CW;
    BoolS Enable_NoiseFloor_Mod;
 
    BoolS PlotToScreen;
    BoolS PlotToFile;
    BoolS PauseForScreenPlotZooming;

    FloatS TimeSkewResolution;
    FloatS PhaseSkewResolution;
    FloatS AmplitudeSkewResolution;
    IntS MeasurePathIndex;
    UnsignedS AverageUTPs;

    FloatS TargetDigLevel;

    FloatS CharacterizationGenLevel;
    FloatS GenLevelMax;

    IntS DebugFindRepeat;
    BoolS DebugInitLevel;

    BoolS SinglePlotIsSelected;
    BoolS EnableCharacterizeLevelVsFreq;

    //-------------------
    // GNU Plot Variables
    //-------------------
    GNUPlotSV* pI_Plot;
    GNUPlotSV* pQ_Plot;
    GNUPlotSV* pR_Plot;
    GNUPlotSV* pT_Plot;

    GNUPlotSV* pTD_Plot;
    GNUPlotSV* pFD_Plot;
    GNUPlotSV* pC_Plot;

    GNUPlotSV* pTD_NF_50Ohm_Plot;
    GNUPlotSV* pTD_NF_CW_Plot;
    GNUPlotSV* pTD_NF_MOD_Plot;

    GNUPlotSV* pFD_NF_50Ohm_Plot;
    GNUPlotSV* pFD_NF_CW_Plot;
    GNUPlotSV* pFD_NF_MOD_Plot;

    StringS TesterNameStrS;
    StringS SelectionStrS;
    StringS TaskNameS;
    StringS PlotFilePathS;
    StringS PlotSuffixS;
    StringS SelectedFreqStr;
    StringS LoopConditionStrS;
    StringS LOOffsetMHzStr;
    StringS SelectedFreqGHzStr;

    BoolS IsG1F1;
    BoolS IsG2F1;
    BoolS IsG1F2;
    BoolS IsG2F2;
    BoolS IsG1FX;
    BoolS IsG2FX;

    BoolS G1F1Updated;
    BoolS G2F1Updated;
    BoolS G1F2Updated;
    BoolS G2F2Updated;
    BoolS G1FXUpdated;
    BoolS G2FXUpdated;


    //----
    // EVM 
    //----

    StringS rfSetupMODS;
    StringS rfSetupCWS;

    BoolS ReadDataFile(FloatM1D &dataM1D, StringS const &dataFileNameS);
    FloatS MeasureEvm(PinM &srcPortM, PinM &msrPortM,
                      FloatS srcLevelS, FloatS rfFreqS,
                      FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                      int portIndex, RFPortSrcModeS const &srcModeS,
                      double timeSkew, double phaseSkew, double amplitudeSkew, 
                      bool doPlot=false, bool doPlotData=false);

    FloatS MeasureModulatedTonePower(PinM &srcPortM, PinM &msrPortM,
                      FloatS srcLevelS, FloatS rfFreqS,
                      FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                      int portIndex, RFPortSrcModeS const &srcModeS);


    void SkewWaveform(FloatM1D &iDataM1D, FloatM1D &qDataM1D,
                      double sampleRate, double timeSkew, double PhaseSkew, double AmplitudeSkew,
                      FloatM1D &iDataSkewedM1D, FloatM1D &qDataSkewedM1D);

    // From Apps Mod Demo Library as is
    void SkewIQ(FloatM1D const &i_ary, FloatM1D &q_ary, FloatM const &sample_rate, FloatM const &skew_seconds);
    void QuadraturePhaseCorrection(FloatM1D &i_ary, FloatM1D &q_ary, FloatM phasedeg);

    void GetDigConnectAwgValues(double& converterRate, unsigned int& numSamples, unsigned int& decimation, 
                                double& loOffset, double& filterFreq, DSPFilterTypeS& filterType);

    FloatS1D SpecialConditionMeasure(PinM &srcPortM, PinM &msrPortM,
                            FloatS srcLevelS, FloatS rfFreqS,
                            FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                            int portIndex, RFPortSrcModeS const &srcModeS,
                            double timeSkew, double phaseSkew, double amplitudeSkew,
                            bool doPlot, bool doPlotData,
                            bool doCW, bool doModNoPat,
                            IntS iDataSize, IntS qDataSize);

    FloatS GetGenLevel( FloatS freq);
       
    BoolS PollKSawgErrStatus(int genNum);

};
