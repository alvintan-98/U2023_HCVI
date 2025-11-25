// Copyright (C) LTX-Credence Corporation 2022
//               All Rights Reserved
// Author: Daniel Crawley
// Date: Jun 29, 2022
// File: REDDRAGONCheckSetup.cpp
// Description: REDDRAGON DCV source file

#include "REDDRAGONCheckPXISwitch.h"
#include "REDDRAGONCheckTestIDRegistry.h" 
#include "DcvDlogControl.h"
#include "../REDDRAGONSourceFunctions.h"

using namespace DCV;
using namespace REDDRAGON;
using namespace REDDRAGONFunctions;

void REDDRAGONCheckPXISwitch::InitParams() // Used to initialize Task data
{
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    AddCharParameter("SelectedGenOpt", "0=All, Num = GenOpt 1 to 2", IntS(0));
    // RF Carrier
    AddCharParameter("RFCarrier","Float of RF Freq",FloatS(5e9));
    //Baseband Frequency
    AddCharParameter("SWGBasebandFreq","Float of SWG Baseband Frequency", FloatS(40e6));
    AddCharParameter("AWGKSBasebandFreq","Float of AWGKS Baseband Frequency", FloatS(160e6));
    //Total Number of Switch Cycles
    AddCharParameter("TotNumCycles","Total Number of Switch Cycles", IntS(1));
    //Number of Switch Cycles before next measurement
    AddCharParameter("NumCyclesBetween","Number of Switch Cycles before the next measurement",IntS(64));
    
    AddCharParameter("MeasureSWG", "Take SWG measurements on given cycles", BoolS(true));
    AddCharParameter("MeasureAWGKS", "Take AWGKS measurements on given cycles", BoolS(true));
}


void REDDRAGONCheckPXISwitch::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
    
    GET_CHAR_PARAM_FLOAT(RFCarrier, 5e9, 1e9, 12e9);
    GET_CHAR_PARAM_FLOAT(SWGBasebandFreq, 40e6, 1e6, 1e9);
    GET_CHAR_PARAM_FLOAT(AWGKSBasebandFreq, 160e6, 1e6, 1e9);
    GET_CHAR_PARAM_INT(TotNumCycles, 1, 1, 100000);
    GET_CHAR_PARAM_INT(NumCyclesBetween, 64, 1, 100000);
    GET_CHAR_PARAM_INT(SelectedGenOpt, 0, 0, 2);
    GET_CHAR_PARAM_BOOL(MeasureSWG, true);
    GET_CHAR_PARAM_BOOL(MeasureAWGKS, true);
    
    if (AutoCalLbStatus != RF_AUTOCAL_OK) 
    {
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        REDDRAGON_TRACE("AutoCalLbStatus = RF.OpenAutoCalLoadBoard()", AutoCalLbStatus);
    }
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
        throw TaskIncompleteException("REDDRAGONCheckConnectionsAwg Auto Cal Loadboard Not Open", __FILE__, __LINE__);
    
}

void REDDRAGONCheckPXISwitch::DCVTaskExecute() // Used to execute a Task
{

    REDDRAGON_TRACE("REDDRAGONCheckPXISwitch::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckPortModule::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    msrLvl = -30.0;
    LOOffset = -40e6;
    DigSampleRate = 819.2e6;
    numSamples = 8192;
    digFres = DigSampleRate/ numSamples;
    utpAvgs = 1;

    setupName = "ModSetup";
    swgSetup   = setupName + "Swg";
    awgksSetup = setupName + "Awgks";    
    swgWvName = "swgWave";
    awgksName = "awgksWave";
    
    
    // Basic task attributes
    if(DCVTrace)
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;

        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    StringS     commentString;
    int         dlogTestID = 0;
    pDatalogger->DLogTestTitle(GetInternalName());

    bool awgksResourcesAreValid, swgResourcesAreValid;
    LTXC::Core::Resource awgksresources("AWGKS", &awgksResourcesAreValid);
    LTXC::Core::Resource swgresources("SWGHSB", &swgResourcesAreValid);
    if (!awgksResourcesAreValid && !swgResourcesAreValid)
    {
        pDatalogger->DLogTestTitle("REDDRAGONCheckPXISwitch");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
            if(!isBrickSelected(brickNum))
                continue;

            UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
             if (slot != -1)
            {
                StringS dlogMessage;
                dlogMessage = "AWGKS and SWG are not present. Skipping.";
                TaskPass &= DCV::GenericDlog::DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, dlogMessage, "");
            }
        }
        return;
    }
    
    // Set All RF Hardware to a know default condition
    RF.Initialize();
    IF_TESTER TIME.Wait(InitializeDelay);

    // Use Nominal Calfactors
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    //loop gen options
    UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
    
    utl_IPinML const &taskFilteredPins(GetTaskFilteredPins());
    for (utl_IPinMLIter pinItr(taskFilteredPins.Begin()); !pinItr.End(); ++pinItr) 
    {
        // portIndex ( zero based in tester)
        utl_PinSRec const &pinsrec(*pinItr);
        int portIndex(pinsrec.GetBoardChannel() - 1);
        int portNum = pinsrec.GetBoardChannel();
        
        REDDRAGON_TRACE("Port Number", portNum);
        // Do 1stPort only, if SelectedPortNum is -1 (Skip other PortNums)
        utl_IPinMLIter firstPinItr(taskFilteredPins.Begin());
        utl_PinSRec const &firstpinsrec(*firstPinItr);
        int firstPortNum = firstpinsrec.GetBoardChannel();
        bool isFirstPort = (portNum == firstPortNum); 
        REDDRAGON_TRACE_COUT << "first port num: " << firstPortNum << endl;
        if( !isFirstPort )
        {
            REDDRAGON_TRACE_COUT << "Doing 1st Port Only: Skipping Port " << portNum << endl;
            continue;
        }
        
        PinM srcPin(pinsrec.GetPinName());
        PinM msrPin = srcPin;
        
        REDDRAGON_TRACE_COUT << "connecting ALB" << endl;
        RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_50OHM);
        
        for( UnsignedS genOptS = 1; genOptS <= numGenOpt; ++genOptS ){      
            
            FloatS srcNomGain = getSrcPathNomGain( RF_SRC_PATH_1, RFCarrier, RF_SOURCE_MOD, genOptS);
            FloatS msrNomGain = getMsrIncidentPathNomGain( RF_RCV_PATH_7, RFCarrier);
    
            msrLvl = -5 - srcNomGain - (msrNomGain - 15);
            
            if (SelectedGenOpt != 0 && SelectedGenOpt != genOptS) {
                cout << "Skipping non-selected Generator Option " << + CONV.UnsignedToString(genOptS) << endl;
                continue;
            }
            
            REDDRAGON_TRACE_COUT << "defining setups" << endl;
            RFDIAG.DefineSetup ( awgksSetup, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT_EXTERNAL, genOptS);
            RF.DefineSetup (awgksSetup, msrPin, RF_MEASURE);
            RF.ResolveSetup( awgksSetup );
            bool awgksSetupResolved = RFDIAG.GetSetupResolved();
        
            if(awgksSetupResolved) {
                RF.SelectSetup( awgksSetup);
                FloatM1D iAry = MATH.SineFrequency(DigSampleRate, numSamples, 1.0, AWGKSBasebandFreq, MATH.Rad(90.0)); 
                FloatM1D qAry = MATH.SineFrequency(DigSampleRate, numSamples, 1.0, AWGKSBasebandFreq, 0.0);
                RF.DefineWaveform(awgksName, srcPin, DigSampleRate, 200e6, RF_MODULATION_I_Q, RF_TONE_1  );
                RF.LoadWaveform (awgksName, iAry, qAry, false, RF_TONE_1);
            }
            RFDIAG.DefineSetup ( swgSetup, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT, genOptS);
            RF.DefineSetup (swgSetup, msrPin, RF_MEASURE);
            RF.ResolveSetup( swgSetup );
            bool swgSetupResolved = RFDIAG.GetSetupResolved();
            if(swgSetupResolved) {
                RF.SelectSetup( swgSetup);
                
                RF.DefineSineWaveform(swgWvName, srcPin, 100e6, SWGBasebandFreq, MATH.Rad(90.0) , RF_MODULATION_I);
                RF.DefineSineWaveform(swgWvName, srcPin, 100e6, SWGBasebandFreq, 0.0  , RF_MODULATION_Q);
                RF.LoadWaveform (swgWvName, RF_TONE_1);
            }
            FloatS dlogTarget = 0.0, dlogLoLim = 0.0, dlogHiLim = 0.0; // to enforce a fail in case GetTaskLimits do not find limits in xml
            //loop switch legs? i, q, swg, awgks             
            for(IntS i = 0; i < TotNumCycles; ++i) {
                REDDRAGON_TRACE_COUT << "loop " << i << endl;
                if (i == 0) {
                
                    //baseline measurements
                    GetTaskLimits("PXIBaseline", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                    IntS dlogTestID = 10000 * genOptS + 1000;
                    PinM dlogPort = srcPin;
                    
                    if(MeasureSWG && swgSetupResolved) {
                        swgBaseline   = measureSWG  (srcPin, msrPin);
                        FloatS dlogSwgValue((IS_SIM) ? dlogTarget : swgBaseline[SITE_1]);
                        StringS swgbase = "SWGBaseline, GenOpt " + CONV.UnsignedToString(genOptS); 
                        TaskPass &= pDatalogger->DLog(dlogTestID     , srcPin, dlogSwgValue,    dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_AUTO, DLOG_UNIT_DBM, swgbase, 2); 
                    }
                    
                    if(MeasureAWGKS && awgksSetupResolved) {
                        awgksBaseline = measureAWGKS(srcPin, msrPin);
                        FloatS dlogAwgksValue((IS_SIM) ? dlogTarget : awgksBaseline[SITE_1]);
                        StringS awgksbase = "AWGKSBaseline, GenOpt" + CONV.UnsignedToString(genOptS); 
                        TaskPass &= pDatalogger->DLog(dlogTestID + 1 , srcPin, dlogAwgksValue,  dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_AUTO, DLOG_UNIT_DBM, awgksbase, 2); 
                    }
  
                } else if ( i % NumCyclesBetween == 0 ) {    
                    GetTaskLimits("PXIDiffVsBaseline", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                    IntS dlogTestID = 10000 * genOptS + 2000;
                    PinM dlogPort = srcPin;
                    
                    if(MeasureSWG && swgSetupResolved) {
                        StringS swgComment = "SWG Diff vs Baseline, GenOpt" + CONV.UnsignedToString(genOptS); 
                        FloatM swgMeasurement = measureSWG(srcPin, msrPin);
                        FloatS swgdlogValue((IS_SIM) ? (FloatS)0.0 : MATH.Abs(swgMeasurement[SITE_1] - swgBaseline[SITE_1]));
                        TaskPass &= pDatalogger->DLog(dlogTestID, dlogPort, swgdlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_MILLI, DLOG_UNIT_DB, swgComment, 2, STDF_RATIO_LINEAR);
                    }
                    
                    if(MeasureAWGKS && awgksSetupResolved) {
                        StringS awgksComment = "AWGKS Diff vs Baseline, GenOpt" + CONV.UnsignedToString(genOptS);
                        FloatM awgksMeasurement = measureAWGKS(srcPin, msrPin);
                        FloatS awgksdlogValue((IS_SIM) ? (FloatS)0.0 : MATH.Abs(awgksMeasurement[SITE_1] - awgksBaseline[SITE_1]));
                        TaskPass &= pDatalogger->DLog(dlogTestID+1, dlogPort, awgksdlogValue, dlogTarget, dlogLoLim, dlogHiLim, DLOG_SCALE_MILLI, DLOG_UNIT_DB, awgksComment, 2, STDF_RATIO_LINEAR);
                    }
                    
                } else {
                    CycleSwitch( srcPin );
                }
            } 
        }
        
        RFDIAG.SetSource(srcPin, RF_SRC_PATH_1, -119.0, RFCarrier);
        TIME.Wait(3e-3);
        
        RF.Terminate(srcPin);
        RF.Terminate(msrPin);  
    }
}



void REDDRAGONCheckPXISwitch::CycleSwitch(PinM srcPin)
{
    RF.SelectSetup ( awgksSetup );
    RF.SelectWaveform ( awgksName, srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    RF.ConnectAWG     ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );

    RF.Prepare();
    RF.EnableModulation ( srcPin );  //Expect to see a tone @ rfCarrierFreq + bbFreq
    RF.StartAWG         ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    TIME.Wait(3e-3);
    RF.StopAWG        ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    
    RF.SelectSetup ( swgSetup );

    RF.SelectWaveform ( swgWvName, srcPin, RF_MODULATION_I_Q, RF_TONE_1 );    
    RF.ConnectAWG     ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
   
    RF.Prepare();
    RF.EnableModulation ( srcPin );  //Expect to see a tone @ rfCarrierFreq + bbFreq
    RF.StartAWG         ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    TIME.Wait(3e-3);
    RF.StopAWG          ( srcPin, RF_MODULATION_I_Q, RF_TONE_1 );
}

FloatM REDDRAGONCheckPXISwitch::measureSWG(PinM srcPin, PinM msrPin) {
    RF.SelectSetup ( swgSetup );

    RF.SelectWaveform    (swgWvName, srcPin, RF_MODULATION_I_Q, RF_TONE_1);    
    RF.ConnectAWG   (srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetDigitizer(msrPin, DigSampleRate, numSamples, 900e6, RF_HIGH_PRECISION, utpAvgs, RF_AVERAGE_UTP, 1, false);
    RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_7, RF_INCIDENT, msrLvl, RFCarrier, LOOffset, RF_FILTER_LOW_PASS, 1e9, UTL_VOID);

    RF.SetAWGCommonModeOffset(srcPin, 0.0, RF_MODULATION_I_Q);
    RF.SetAWGGain(srcPin, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1);

    RF.Prepare();
    RF.EnableModulation(srcPin);  //Expect to see a tone @ rfCarrierFreq + bbFreq
    RF.StartAWG( srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    return getMeasurement( srcPin, msrPin, SWGBasebandFreq );
}

FloatM REDDRAGONCheckPXISwitch::measureAWGKS(PinM srcPin, PinM msrPin) {
    RF.SelectSetup ( awgksSetup );
    
    RF.SelectWaveform    (awgksName, srcPin, RF_MODULATION_I_Q, RF_TONE_1);    
    RF.ConnectAWG   (srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetDigitizer(msrPin, DigSampleRate, numSamples, 900e6, RF_HIGH_PRECISION, utpAvgs, RF_AVERAGE_UTP, 1, false);
    RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_7, RF_INCIDENT, msrLvl, RFCarrier, LOOffset, RF_FILTER_LOW_PASS, 1e9, UTL_VOID); 
    
    RF.SetAWGCommonModeOffset(srcPin, 0.0, RF_MODULATION_I_Q);
    RF.SetAWGGain(srcPin, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1);

    RF.Prepare();
    RF.EnableModulation(srcPin);  //Expect to see a tone @ rfCarrierFreq + bbFreq
    RF.StartAWG( srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    return getMeasurement( srcPin, msrPin, AWGKSBasebandFreq );
}

FloatM REDDRAGONCheckPXISwitch::getMeasurement(PinM srcPin, PinM msrPin, FloatS bbFreq) {
    RFDIAG.SetSource(srcPin, RF_SRC_PATH_1, msrLvl, RFCarrier);
    TIME.Wait(3e-3);
    RF.StartMeasure(msrPin);
    RF.Wait(msrPin);
    FloatM1D TimeDomain, FreqDomain;
    RF.ReadTimeDomain(msrPin, RF_DATA_RAW, TimeDomain, UTL_VOID);
    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, FreqDomain, UTL_VOID);
    
    UnsignedS bin = (MATH.Abs(LOOffset)+ bbFreq)/ digFres; 
   
    FloatM val = FreqDomain[bin];
    return val;  
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckPXISwitch::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void REDDRAGONCheckPXISwitch::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    GET_CHAR_PARAM_FLOAT(RFCarrier, 5e9, 1e9, 12e9);
    GET_CHAR_PARAM_FLOAT(SWGBasebandFreq, 40e6, 1e6, 1e9);
    GET_CHAR_PARAM_FLOAT(AWGKSBasebandFreq, 160e6, 1e6, 1e9);
    GET_CHAR_PARAM_INT(TotNumCycles, 1, 1, 100000);
    GET_CHAR_PARAM_INT(NumCyclesBetween, 64, 1, 100000);
    GET_CHAR_PARAM_INT(SelectedGenOpt, 0, 0, 2);
    GET_CHAR_PARAM_BOOL(MeasureSWG, true);
    GET_CHAR_PARAM_BOOL(MeasureAWGKS, true);
    
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

UDSTASK_CLASS(REDDRAGONCheckPXISwitch)
