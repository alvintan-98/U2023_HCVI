// Copyright (C) Xcerra 2022
//               All Rights Reserved
// Author: MK
// Date: Mar 30, 2022
// File: REDDRAGONVerifySystemEvm.h
// Description: REDDRAGON DCV header file
//

#pragma once

#include "REDDRAGONBase.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "UTL_ModDemod.h"

class REDDRAGONVerifySystemEvm : public REDDRAGONBase
{
    //opVars
    IntS    SelectedGenOpt, SelectedRFPort, utpAvgs, SelectedAWG, SelectedMeasureSetup; //SWG/KS;
    FloatS  SelectedFreq, SrcLevelStart, SrcLevelStop, SrcLevelStep;
    StringS DemodInfoPath;
    BoolS   RunIQcal, UseDot11ax160, TrackSymbolTiming;
    
    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    void REDDRAGON_AwgVerify160ax();

    void DeleteIQcalfile();

    void PrepareSrc(PinM srcPin, StringS rfSetupName, StringS waveID, FloatS RfFreq, FloatM levelPk, FloatM1D &iArray, FloatM1D &qArray, FloatS bbSampleRate, FloatS awgFilterFreq = 100_MHz, BoolS reloadWf = false, UnsignedS numLoops = 1);
    
    bool IsSetupSupported(PinM srcPin, StringS waveID);
    
    FloatS1D  REDDRAGON_DEVMTest(PinM srcPin, PinM msrPin, FloatS RfFreq, FloatS levelAvg, IntS measSetupNum);
    
    // for VSA lib
    Dot11AxWaveformData mywave;      
    StringS waveID;     //changes with AWG type
    FloatM dutyCycle;   //compute from wf
    
    // for plots
    void SavePlot(FloatS1D arrayToSave, StringS SeriesName, StringS pinNameS, StringS xLabel="", StringS yLabel="", BoolS saveTxt = false);
      
};

///\brief This trigger object overwrites operation of the Envelope trigger feature of the VSA lib
class EnvTriggerMsr: public RfTriggerSource
{

    public:
        EnvTriggerMsr(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,  const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE);
        ~EnvTriggerMsr();
         
        BoolS ConnectsRfMeasureTrigger(){return(true);}; 
        void ExecBeforeMeasurePrepare(const PinM &pin); // this one is different to make it work with wdsp driver
        
        void Disconnect();
     
 
    private:
        PinM m_pin;
        FloatM m_rfTriggerLevel;
        FloatS m_filterPeriod;
        FloatM m_triggerDelay;
        RfTriggerEdgeMode m_triggerEdge;

}; 