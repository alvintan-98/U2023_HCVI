// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckConnectionsAwg.h
// Description: RF32 DCV source file
// 

#pragma once

#include "RF32Base.h"
#include "GNUplotSV.h"                    // GNU Plot Structured Variable Class

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------



class RF32CheckConnectionsAwg : public RF32Base
{
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
     
private:

    //----------------------------
    // Characterization Parameters
    //----------------------------

    IntS SelectedPortNum;
    IntS SelectedGenOptNum;
    IntS SelectedCarrierFreqNum;
    FloatS SelectedCarrierFreq;

    BoolS PlotToScreen;
    BoolS PlotToFile;
    BoolS PauseForScreenPlotZooming;

    BoolS Enable_EVM;
    BoolS Enable_NoiseFloor_50Ohm;
    BoolS Enable_NoiseFloor_CW;
    BoolS Enable_NoiseFloor_Mod;


    FloatS InitialSourceLevel;
    FloatS PeakEnvelopPower;
    BoolS Fix1, Fix2, Fix3;
    FloatS SourceLevelIncrement;
    BoolS EnablePlots;
    FloatS CarrierFreq;

    IntS MeasurePathIndex;
    IntS AverageUTPs;

    FloatS TimeSkewResolution;
    FloatS PhaseSkewResolution;
    FloatS AmplitudeSkewResolution;

    IntS DebugFindRepeat;
    BoolS DebugInitLevel;

    FloatS TargetDigLevel;
    FloatS CharacterizationGenLevel;
    FloatS GenLevelMax;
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


    //-------------------
    // Task Variables
    //-------------------

    FloatS RFFreqS;
    FloatS NomMinGentoDigGain;
    int NumFreqs;
    FloatS1D RFFreqsS1D; 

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

    FloatS FindBestSourceLevel( PinML& srcPortML, PinML& msrPortML,  
                                FloatS& initialSourcelLevelS, FloatS stopPeakEnvelopPower, FloatS sourceLevelIncrementS,  FloatM1D& iDataM1D, FloatM1D& qDataM1D, FloatM1D& refDataM1D,   int portIndex, IntS* srcModPrtIdxs, IntS* msrModPrtIdxs,    double timeSkew, double phaseSkew, double amplitudeSkew, bool doPlot=false );

    BoolS ReadDataFile( FloatM1D& dataM1D, const StringS& dataFileNameS);
    FloatS MeasureEvm( PinML& srcPortML, PinML& msrPortML,  
                       FloatS& srcLevelS, FloatS rfFreqS, 
                       FloatM1D& iDataM1D, FloatM1D& qDataM1D, FloatM1D& refDataM1D,   
                       int portIndex, IntS* srcModPrtIdxs, IntS* msrModPrtIdxs,    
                       double timeSkew, double phaseSkew, double amplitudeSkew, 
                       bool doPlot=false, bool doPlotData=false );

    void SkewWaveform( FloatM1D& iDataM1D, FloatM1D& qDataM1D, double sampleRate, double timeSkew, double PhaseSkew, double AmplitudeSkew, FloatM1D& iDataSkewedM1D, FloatM1D& qDataSkewedM1D );

    // From Apps Mod Demo Library as is
    void SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds);
    void QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg);
    FloatS1D SpecialConditionMeasure(PinM &srcPortM, PinM &msrPortM,
                            FloatS srcLevelS, FloatS rfFreqS,
                            FloatM1D &iDataM1D, FloatM1D &qDataM1D, FloatM1D &refDataM1D,
                            int portIndex, RFPortSrcModeS const &srcModeS,
                            double timeSkew, double phaseSkew, double amplitudeSkew,
                            bool doPlot, bool doPlotData,
                            bool doCW, bool doModNoPat,
                            IntS iDataSize, IntS qDataSize);

    FloatS GetGenLevel( FloatS freq);



};


