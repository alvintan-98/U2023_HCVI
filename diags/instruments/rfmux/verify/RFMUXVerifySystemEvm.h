// Copyright (C) Xcerra 2023
//               All Rights Reserved
// Author: MK
// Date: May 22, 2023
// File: RFMUXVerifySystemEvm.h
// Description: RFMUX DCV header file
//

#pragma once

#include "RFMUXBase.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#include "UTL_ModDemod.h"

class RFMUXVerifySystemEvm : public RFMUXBase
{
    //opVars
    IntS    SelectedSrcMode, SelectedGenOpt, SelectedRFPort, utpAvgs, SelectedAWG; //SWG/KS;
    FloatS  SelectedFreq, SrcLevelStart, SrcLevelStop, SrcLevelStep;
    StringS DemodInfoPath;
    BoolS   RunIQcal, UseDot11ax160;
    
    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    void RFMUX_AwgVerify160ax();

    void DeleteIQcalfile();

    void PrepareSrc(PinM srcPin, StringS rfSetupName, StringS waveID, FloatS RfFreq, FloatM levelPk, FloatM1D &iArray, FloatM1D &qArray, FloatS bbSampleRate, FloatS awgFilterFreq = 100_MHz, BoolS reloadWf = false, UnsignedS numLoops = 1);
    
    bool IsSetupSupported(PinM srcPin, StringS waveID);
    
    FloatS1D  RFMUX_DEVMTest(PinM srcPin, PinM msrPin, FloatS RfFreq, FloatS levelAvg, int srcMode);
    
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
