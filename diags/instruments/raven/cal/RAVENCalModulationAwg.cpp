// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalModulationAwg.cpp
// Description: RAVEN DCV source file

/* 
 
    //+++DIGHSB temperature sensor+++++++++++++++++++++++++++++++++++
    FloatS temp1 = SYSTEMDIAG.GetTempSensor(Slot, 0, 35.0); 
    TestResult |= DLOG.Value( Pin, temp1, LoTemp, HiTemp, "degC", "Temp Sensor1 DigSlot "+Slot, "FAIL" );
    TIME.Wait(50e-6);
    FloatS temp2 = SYSTEMDIAG.GetTempSensor(Slot, 1, 35.0);
    TestResult |= DLOG.Value( Pin, temp2, LoTemp, HiTemp, "degC", "Temp Sensor2 DigSlot "+Slot, "FAIL" ); 
 
 
 
 
 
  //+++Raven portModule temperature sensor+++++++++++++++++++++++++
    int  ravenBrick = rfBrick;
    IntS ModuleNum  = 1;
    IntS ravenPort  = ModuleNum*2;
    for(ModuleNum = 1 ; ModuleNum<=4; ModuleNum= ModuleNum+1)
    {
        ravenPort  = ModuleNum*2;
        FloatS value = RFDIAG.ReadPortMonitor(ravenBrick, ModuleNum, RF_PORT_TEMP_1); 
        TestResult |= DLOG.Value( Pin, value, LoTemp, HiTemp, "degC", "Temp Sensor1 PortModule "+ModuleNum, "FAIL" );
    }
*/


#include "RAVENCalModulationAwg.h"
#include "GNUplotSV.h"                  // for GNUPlotSV

using namespace DCV;
using namespace RAVEN;  // RAVEN idriver Namespace


void RAVENCalModulationAwg::InitParams() 
{               // Used to initialize Task data
   RAVEN_TRACE("RAVENCalModulationAwg::InitParams", "ENTER")


   AddCharParameter("RAVEN_AWG_NOMINAL_CAL", "RAVEN_AWG_NOMINAL_CAL", BoolS(true));    // characterization parameters added here.

   AddCharParameter("RAVEN_AWG_PLOT_ENABLE", "RAVEN_AWG_PLOT_ENABLE", BoolS(false));    // characterization parameters added here.
   
   AddCharParameter("RAVEN_AWG_CAL_GEN_LEVEL", "RAVEN_AWG_CAL_GEN_LEVEL", FloatS(-20));

   AddCharParameter("RAVEN_AWG_CAL_TONE", "RAVEN_AWG_CAL_TONE", FloatS(10e3));

   AddCharParameter("RAVEN_AWG_SAMPLERATE", "RAVEN_AWG_SAMPLERATE", FloatS(16.384e6));
   AddCharParameter("RAVEN_AWG_NUMSAMPLES", "RAVEN_AWG_NUMSAMPLES", IntS(16384));

   AddCharParameter("RAVEN_DIG_SAMPLERATE", "RAVEN_DIG_SAMPLERATE", FloatS(16.384e6));
   AddCharParameter("RAVEN_DIG_NUMSAMPLES", "RAVEN_DIG_NUMSAMPLES", IntS(16384));
   AddCharParameter("RAVEN_DIG_NUM_AVERAGES", "RAVEN_DIG_NUM_AVERAGES", IntS(64));
   AddCharParameter("RAVEN_DIG_FILTER", "RAVEN_DIG_FILTER", FloatS(100e6));

   
   AddCharParameter("RAVEN_MSR_LOOFFSET", "RAVEN_MSR_LOOFFSET", FloatS(5e6));
   AddCharParameter("RAVEN_MSR_FILTER", "RAVEN_MSR_FILTER", FloatS(40e6));



   /*
   AddCharParameter("RAVEN_AWG_SWEEP_ENABLE", "RAVEN_AWG_SWEEP_ENABLE", BoolS(false));    // characterization parameters added here.
   AddCharParameter("RAVEN_AWG_SWEEP_START_TONE", "RAVEN_AWG_SWEEP_START_TONE", FloatS(400e3));
   AddCharParameter("RAVEN_AWG_SWEEP_STOP_TONE", "RAVEN_AWG_SWEEP_STOP_TONE", FloatS(100e6));
   AddCharParameter("RAVEN_AWG_SWEEP_STEP_TONE", "RAVEN_AWG_SWEEP_STEP_TONE", FloatS(400e3));
*/

   AddCharParameter("RAVEN_ENABLE_PHASE", "RAVEN_ENABLE_PHASE", BoolS(false));


   RAVEN_TRACE("RAVENCalModulationAwg::InitParams", "EXIT")


}

void RAVENCalModulationAwg::TaskSetup() 
{                // Hardware setup
   RAVEN_TRACE("RAVENCalModulationAwg::TaskSetup", "ENTER")
   // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) throw TaskIncompleteException("Raven Modulation Auto Cal Loadboard Not Open");

   RF.Initialize(RF_INITIALIZE_PARTIAL);

   RAVEN_TRACE("RAVENCalModulationAwg::TaskSetup", "EXIT")
}

void RAVENCalModulationAwg::DCVTaskExecute() {        // Used to execute a Task
   RAVEN_TRACE("RAVENCalModulationAwg::DCVTaskExecute", "ENTER")

//RavenTrace = false;

   GetCharParameters();
   // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
   if (TaskSetupPassed == false) return;
   // task start time
   StartTaskTimeTrace();
   BoolS DlogBool;

   //Set to Serial measurement mode
   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

   // Use generic datalogger
   StringS rfTitle = "RAVENCalModulationAwg";
   pDatalogger->useRegistry(localRegistry);
   pDatalogger->DLogTestTitle(rfTitle);
   // Set RF Hardware to a know default condition
   // SPR175917 if (RavenTrace) cout << "Entering Reset Muxs and Ports" << endl;
   // SPR175917 ResetMuxesAndPorts();
   
   if (RavenTrace) cout << "Entering AWG Calibration" << endl;
   RAVEN_AwgCalibration();


  // if (RavenTrace) cout << "Entering Calibrate Power" << endl;
  // CalibratePowerLevel();

   // restore cal mode
   pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

   //mark task end time
   EndTaskTimeTrace();

   RAVEN_TRACE("RAVENCalModulationAwg::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalModulationAwg::TaskCleanup(bool /*is_reset*/) { // Cleanup hardware setup
   RAVEN_TRACE("RAVENCalModulationAwg::TaskCleanup", "ENTER")

   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   RF.Initialize();
   DSP.DeleteAllWaveforms();
   
   if(!IsTesterSimulated) TIME.Wait(InitializeDelay);
   // restore cal mode
   pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

   RAVEN_TRACE("RAVENCalModulationAwg::TaskCleanup", "EXIT")
}

void RAVENCalModulationAwg::UpdateCharParams() {         // Used to update Char parameters
   RAVEN_TRACE("RAVENCalModulationAwg::UpdateCharParams", "ENTER")

   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   /* StringS OpvarString  = "RAVEN_AWG_PLOT_ENABLE";
    if(!GetCharParameter("RAVEN_AWG_PLOT_ENABLE", bAWGCAL_PlotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
    RAVEN_TRACE("bAWGCAL_PlotEnable = ",  bAWGCAL_PlotEnable)
*/
   RAVEN_TRACE("RAVENCalModulationAwg::UpdateCharParams", "EXIT")
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  AWG gain and offset calibration
//                  maximize carrier and sideband suppression
//-------------------------------------------------------------------------------------------------------------------------------------------------------

void RAVENCalModulationAwg::RAVEN_AwgCalibration()
{
   if (RavenTrace) cout << "Entering RAVEN_AwgCalibration" << endl;
               //Create arrays of calfactors

int numFreqs ;

FloatS1D awgFilterArray(3);
awgFilterArray[0] = 10e6;
awgFilterArray[1] = 50e6;
awgFilterArray[2] = 100e6;


FloatS RfFreq = 12.1e9; 
int filterIndex = 1;
FloatS msrLevel = calParameters.genLevel - 10; //account for LB Loss


   if (RavenTrace) cout << "RF_NOMINAL_CAL_FACTOR_ALL." << endl;
   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
   if (RavenTrace) cout << "GetPortList." << endl;
   pCalList = pRAVENCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); 

   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();

   BoolS alreadyCalibrated = false;
   //PinM srcPortCal;
   bool firstPin = true;

   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {
         //**** only calibrate the first pin  **
       if (!firstPin)
       {
          if (RavenTrace) cout<<"Not First Pin. continue." << endl; 
          continue;   
       }



      TestFreqPortStructure calStruct = (*calListIter);
      PinML   srcPorts = calStruct.Ports;
      PinML   msrPorts;
      msrPorts = calStruct.PairedPort;

      PinM srcPort = srcPorts[0]; 
      PinM msrPort = msrPorts[0]; 
     
      if (RavenTrace) cout << "srcPort: " << srcPort << "\tmsrPort: " << msrPort << endl;


      for (filterIndex = 0; filterIndex < 3; filterIndex = filterIndex + 1)
      {

         RF.Initialize();
         BoolS offsetDone = false;

         calParameters.awgFilter = awgFilterArray[filterIndex];
         if (RavenTrace) cout << "Awg filter: " << calParameters.awgFilter  << endl;
         if (RavenTrace) cout << endl << "Inside PortListIterator" << endl;

         //frequency list
         FloatM1D msrFreqsM1D = calStruct.FrequencyList;
         numFreqs = msrFreqsM1D.GetSize();
         RAVEN_TRACE("numFreqs",  numFreqs)
         RAVEN_TRACE("msrFreqsM1D",  msrFreqsM1D)



      if (RavenTrace) cout << "Connecting Autocal Loadboard. srcPort:  " << srcPort   << "\tmsrPort: " <<  msrPort << endl;
      RF.ConnectAutoCalLoadBoard(srcPort, msrPort, RF_AUTOCAL_THRU_10DB);

      if (RavenTrace) cout << "DefineSetup. AWG_Setup_CW  srcPorts: " <<  srcPorts    << endl;
      RF.DefineSetup("AWG_Setup_CW", srcPorts, RF_SOURCE_CW);

      if (RavenTrace) cout << "DefineSetup. AWG_Setup_CW  msrPorts: " <<  msrPorts    << endl;
      RF.DefineSetup("AWG_Setup_CW", msrPort, RF_MEASURE);

      if (RavenTrace) cout << "Resolve Setup. AWG_Setup_CW" << endl;
      RF.ResolveSetup("AWG_Setup_CW");

      if (RavenTrace) cout << "SelectSetup: AWG_Setup_CW." << endl;
      RF.SelectSetup("AWG_Setup_CW");

      if (RavenTrace) cout << "Set Source. Level: " << calParameters.genLevel << "\tRfFreq: " << RfFreq << endl;
      RF.SetSource(srcPort, calParameters.genLevel , RfFreq);
        
      if (RavenTrace) cout << "SetDigitizer. msrPin: " <<  msrPort << endl;
      RF.SetDigitizer(msrPort, calParameters.digSampleRate, calParameters.digNumSamples, calParameters.digFilter, RF_HIGH_PRECISION, calParameters.digNumAverages, RF_AVERAGE_UTP, 1, false);

      RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevel, msrFreqency,calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.LoOffset, UTL_VOID);",  "CALL")
      RF.SetMeasureUser(msrPort, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY);

      if (RavenTrace) cout << "RF.Prepare();"  << endl;
      RF.Prepare();
      TIME.Wait(0.01);

      // Add Read Delay specified in Setup task, zero otherwise
      DoDebugReadDelay();

      if (RavenTrace) cout << "Start Measure" << endl;
      RF.StartMeasure(msrPort);

      freqArray.Resize(calParameters.digNumSamples / 2 + 1);
      simData.Resize(calParameters.digNumSamples / 2 + 1);

      if (RavenTrace) cout << "ReadFrequencyDomain. msrPin: " <<  msrPort << endl;
      RF.ReadFrequencyDomain(msrPort, RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, simData);
      //RF.ReadFrequencyDomain(msrPort, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);


      //cout<<"Max FFT Val: " << MATH.Max(freqArray[SITE_1]) << "\tMin FFT Val: " << MATH.Min(freqArray[SITE_1])  <<endl;



      // check overrangeM1D
      BoolM1D overrangeM1D;
      RF.ReadDigitizerOverrangeFlag(msrPort, overrangeM1D, UTL_VOID);
      if(overrangeM1D.AnyEqual(true))
      {
          int overRangeCount = 0;
          for( int i = 0; i < overrangeM1D.GetSize(); ++i )
          {
              if(overrangeM1D[i] == true) ++overRangeCount;
          }

          cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
      }//if OverRange

          RF.DeleteSetup("AWG_Setup_CW");

         if (bAWGCAL_PlotEnable)
         {
            if (RavenTrace) cout << "In Plot Freq domain." << endl;
            plotArray = freqArray;
            RAVEN_TRACE("Plot setup", " Begin");
            plotStruct plotFFT;
            plotFFT.xDataArray.Resize(plotArray.GetSize() + 1);
            RAVEN_TRACE("xDataArray[0] = 0", "");
            plotFFT.xDataArray[0] = 0.0;

            plotFFT.yDataArray.Resize(plotArray.GetSize() + 1);
            for (int n = 0; n < plotArray.GetSize(); ++n)
            {
               plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + calParameters.digSampleRate / (2 * (plotArray.GetSize() - 1));
               plotFFT.yDataArray[n + 1] = plotArray[SITE_1][n];
            }
            plotFFT.name = "Raven AWG Cal.Ref Test. Power FFT. RFFreq: " + CONV.FloatToString(12.1);
            plotFFT.dataLables.Resize(1);
            plotFFT.dataLables[0] = "Measure WaveForm";
            plotFFT.xLabel = "Frequency";
            plotFFT.yLabel = "dBm";
            plotData(plotFFT);
            RAVEN_TRACE("Plot setup", " End");
         } //If plot Enabled


         //Reenable when all RF Freqs need be to cal
         BoolS hiFreqDone = false;
         for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
         {
            RfFreq = msrFreqsM1D[SITE_1][freqIndex];
            if (RavenTrace) cout << endl << "Inside Frequency Loop. Freq: " << RfFreq << endl;
            //Limit to  test frequencies within range
            if ((RfFreq < RAVENBase::minFrequency) || (RfFreq > RAVENBase::maxFrequency))
            {  
               cout<<"Raven Modulation Cal. RF Frequency Outside of Range, " << RAVENBase::minFrequency << "Hz to " << RAVENBase::maxFrequency << "Hz, Passed in Value: " << RfFreq  << "Hz." << endl;
               continue;
            }

               //GetTemps();
               calFactors.awgLevel = 0.5;
               calFactors.iOffset = 0.0;
               calFactors.qOffset =0.0;
               calFactors.iGainImbalance =   calFactors.awgLevel;
               calFactors.qGainImbalance =   calFactors.awgLevel;
               calFactors.phaseError = 0.0; 

              


                  if (RavenTrace) cout << endl << "Inside Tone Loop. Tone: " << calParameters.awgTone << endl;
                  // dont calibrate tones that are outside filter pass band
                  if (calParameters.awgTone  >  awgFilterArray[filterIndex]) continue;

                  FloatS Start;
                  FloatS Stop;
                  FloatS Step;
                  StringS commentString;
                  FloatS limitHigh;
                  FloatS limitLow;
                  FloatS limitTarget;
                  IntS testID = 0;

                  /*
                     if (RavenTrace)  cout << "PHASE. Tone: " << calParameters.awgTone  << "\tiOffset: " << calFactors.iOffset << "\tqOffset: " << calFactors.qOffset << "\tI Gain: " << calFactors.iGainImbalance << "\tQ Gain: " << calFactors.qGainImbalance << "\tPhase: " << calFactors.phaseError  << endl;


                     //Phase
                     Start = -0.2;
                     Stop = 0.2;
                     Step = 0.01;
                     limitHigh = 0.2;
                     limitLow = -0.2;
                     limitTarget = 0.0;
                     calFactors.phaseError = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, tone, Start,  Stop,  Step, PHASE, &calFactors, calParameters);
                     testID =  30000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(tone / 1e6);
                     IO.Print(commentString, "Raven Phase.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(tone), calParameters.awgFilter);
                     DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.phaseError,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DEGREE,  commentString, 8);

                     //Second round Phase
                     Start  =  -0.5; //calFactors.phaseError  -  0.01;
                     Stop = 0.5; //calFactors.phaseError  + 0.01;
                     Step = 0.01;
                     limitHigh = 0.5;
                     limitLow = -0.5;
                     limitTarget = 0.0;
                     if (RavenTrace) cout << "Fine Phase. Start: " << Start << "\tStop: " << Stop << "\tStep: " << Step   << endl;

                     if (!nominalCal) calFactors.phaseError =   RAVEN_AWGIterator(srcPort, msrPort, RfFreq, tone, Start,  Stop,  Step, PHASE, &calFactors, calParameters);
                     else calFactors.phaseError = 0;

                     testID =  30000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(tone / 1e6);
                     IO.Print(commentString, "Raven Phase.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(tone),  FloatS(calParameters.awgFilter));
                     DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.phaseError,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DEGREE,  commentString, 8);
                     */
                     


                  if (RavenTrace)  cout << "GAIN. Tone: " << calParameters.awgTone  << "\tiOffset: " << calFactors.iOffset << "\tqOffset: " << calFactors.qOffset << "\tI Gain: " << calFactors.iGainImbalance << "\tQ Gain: " << calFactors.qGainImbalance << "\tPhase: " << calFactors.phaseError  << endl;

                  
                  Start = 0.5;//0.50; 
                  Stop = 0.8;//0.8 
                  Step = .0005;
                  limitHigh = .8; //calFactors.awgLevel + 0.15;
                  limitLow = .4;
                  limitTarget = .5;

                  //IGain
                  calFactors.iGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, IGAIN, &calFactors, calParameters);
/*
                  testID =  40000000 +   1000000 *(filterIndex + 1)+ int(RfFreq / 1e5)+ int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven I GainImb.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone),  FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.iGainImbalance,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);
*/

                  //QGain
                  calFactors.qGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, QGAIN, &calFactors, calParameters);
/*
                  testID =  50000000 +   1000000 *(filterIndex + 1)+ int(RfFreq / 1e5)+ int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven Q GainImb.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone), FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.qGainImbalance,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);
*/




                     //Offset Rough Cal
                     Start = -0.02;
                     Stop = +0.02;
                     Step = 0.001;
                     if (!alreadyCalibrated) calFactors.iOffset = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, IOFFSET, &calFactors, calParameters);

                     if (!alreadyCalibrated) calFactors.qOffset = RAVEN_AWGIterator(srcPort, msrPort,  RfFreq, calParameters.awgTone, Start,  Stop,  Step, QOFFSET, &calFactors, calParameters);

                     //IOffset focused cal
                     Start = calFactors.iOffset - 0.02;
                     Stop =  calFactors.iOffset + 0.02;
                     Step = 0.0001;

                     //if (!alreadyCalibrated) calFactors.iOffset = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, IOFFSET, &calFactors, calParameters);

                  limitHigh = 0.1;
                  limitLow = -0.1;
                  limitTarget = 0.0;
                  testID =  10000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven IOffset.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone),  FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.iOffset,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, 8);

                  //QOffset focused cal
                  Start = calFactors.qOffset - 0.01;
                  Stop = calFactors.qOffset + 0.01;
                  Step = 0.0001;

                  //if (!alreadyCalibrated) calFactors.qOffset = RAVEN_AWGIterator(srcPort, msrPort,  RfFreq, calParameters.awgTone, Start,  Stop,  Step, QOFFSET, &calFactors, calParameters);


                  testID =  20000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven QOffset.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone),  FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.qOffset,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, 8);

                  Start =  calFactors.iGainImbalance; 
                  Stop = 0.8; //calFactors.iGainImbalance + 0.0025; //+.005; 
                  Step = .0005;
                  limitHigh = .8; //calFactors.awgLevel + 0.15;
                  limitLow = .3;
                  limitTarget = .5;
                  calFactors.iGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, IGAIN, &calFactors, calParameters);


                  Start =  calFactors.qGainImbalance;
                  calFactors.qGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, QGAIN, &calFactors, calParameters);



                  //IGain third round
                  Start =  calFactors.iGainImbalance; 
                  calFactors.iGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, IGAIN, &calFactors, calParameters);
                  testID =  40000000 +   1000000 *(filterIndex + 1)+ int(RfFreq / 1e5)+ int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven I GainImb.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone),  FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.iGainImbalance,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);

                  //QGain second round
                  Start =  calFactors.qGainImbalance; 
                  calFactors.qGainImbalance = RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, QGAIN, &calFactors, calParameters);
                  testID =  50000000 +   1000000 *(filterIndex + 1)+ int(RfFreq / 1e5)+ int(calParameters.awgTone / 1e6);
                  IO.Print(commentString, "Raven Q GainImb.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(calParameters.awgTone), FloatS(calParameters.awgFilter));
                  DlogBool &= pDatalogger->DLog(testID, srcPort,  calFactors.qGainImbalance,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);

                pDatalogger->DLogTestMessage(0, "\n");
                if (RavenTrace)  cout<<"i gain cal factor: "<<  calFactors.iGainImbalance  << "\tq gain cal factor: "<< calFactors.qGainImbalance <<endl;







               if(phaseEnabled)
               {//Second round Phase
                   Start  =  -0.5; //calFactors.phaseError  -  0.01;
                   Stop = 0.5; //calFactors.phaseError  + 0.01;
                   Step = 0.01;
                   if (RavenTrace) cout << "Phase. Start: " << Start << "\tStop: " << Stop << "\tStep: " << Step   << endl;
                   calFactors.phaseError =   RAVEN_AWGIterator(srcPort, msrPort, RfFreq, calParameters.awgTone, Start,  Stop,  Step, PHASE, &calFactors, calParameters);
               }





               //interleve all of the calfactors in one array
               double calArray[7];
               calArray[0] = calParameters.awgTone;   
               calArray[1] = calFactors.iOffset;
               calArray[2] = calFactors.qOffset;
               calArray[3] = calFactors.iGainImbalance;
               calArray[4] = calFactors.qGainImbalance;
               calArray[5] = 0; //Phase
               calArray[6] = -100;



   
            
            if (RavenTrace)
               for (int n = 0; n < 7;++n) 
                  cout<<"CalFactorArray n: " << n  <<"\tCalFactor: " <<  calArray[n] <<endl;


          //saving RF Modulator Calfactors
         int portNum = GetChanFromPinM(srcPort);
         RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_AWG_MODULATION;

         if (RavenTrace) cout << "Saving calFactors. srcPort: " << srcPorts << "\tFilter: " << filterIndex   <<"\tRFfreq: " << RfFreq <<endl;
         pRAVENCalObj->Set(factorTypeS, portNum, filterIndex+1, 0, 0, 0, 0, 0, 0,RfFreq, calArray);

    } //for RFfreq





   } //for filter index.
   //alreadyCalibrated = true; 
   firstPin = false;
    
    // Currently only the first slot is datalogged but on a 2 brick system we get untested slot in summary and yellow triangle in SMC+
    // Need to datalog 2nd brick for a 2 brick system to avoid untested slot in summary and yellow triangle in SMC+ 
    if(2 == RFDIAG.GetNumBricks())
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)2);
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }
   
   } //for callist iter













   int firstPortNum;
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {

      TestFreqPortStructure calStruct = (*calListIter);
      FloatM1D msrFreqsM1D = calStruct.FrequencyList;

      PinML   srcPorts = calStruct.Ports;
      if (RavenTrace) cout << "srcPorts: " << srcPorts << endl;
      PinM srcPort = srcPorts[0]; 
      int portNum = GetChanFromPinM(srcPort);


      if (calListIter == pCalList->begin())   //first Port
         firstPortNum = portNum;

      for (filterIndex = 0; filterIndex < 3; filterIndex = filterIndex + 1)
      {
          for (int i = 0; i < msrFreqsM1D.GetSize(); ++i)
          {
            RfFreq = msrFreqsM1D[SITE_1][i];
            
            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_AWG_MODULATION;
            double  *modCalFactors = pRAVENCalObj->Get(factorTypeS, firstPortNum, filterIndex+1, 0, 0, 0,0,0,0, RfFreq);

            if (RavenTrace) 
               cout << "Copying calFactors. From Port: "<< firstPortNum << "\tTo Port: "<< portNum <<".\tFilter: " << filterIndex   <<".\tRFfreq: " << RfFreq <<".\tiOffSet: "<< modCalFactors[1] <<".\tqOffset: " << modCalFactors[2] <<".\tiGain: "<< modCalFactors[3] <<".\tqGain: " << modCalFactors[4]   <<endl;

            pRAVENCalObj->Set(factorTypeS, portNum, filterIndex+1, 0, 0, 0, 0, 0, 0,RfFreq, modCalFactors);

          }//for freq
      }//for filter index
   }//for calListIter



} //RAVEN_AwgCalibration


FloatS RAVENCalModulationAwg::RAVEN_AWGIterator(PinM srcPin, PinM msrPin, FloatS RfFreq, FloatS Tone, FloatS Start, FloatS Stop, FloatS Step, IterType Type, structCalFactor *calFactors, structCalParameters calParameters)
{
//std::cout << "******************** ITERATOR ********************" << std::endl;
FloatS upperSBPower;

   if (RavenTrace) cout << "Entering RAVEN_AWGIterator :" <<  Type << endl;
   IntS numOfIter = (Stop - Start) / Step + 1;
   if (RavenTrace) cout << "Number of iters: " << numOfIter <<  endl;

   FloatS bestIter;
   FloatS bestSuppression(-100);
   FloatS errorVal;
   FloatS bestError(100);
   FloatS bestIndex;
   FloatS suppression;
   FloatS1D suppressionArray;
   FloatS1D iterArray;
   int targetBin;
   int upperSBBin;
   int lowerSBBin;
   int carrierBin;
   unsigned int numTones = 3;
   FloatS1D calToneArray(numTones);
   calToneArray[0] = 0; //Min tone
   calToneArray[1] = 50e6; 
   calToneArray[2] = 100e6; 

   double calArray[numTones*6 +1];

   FloatS1D iOffsetArray(numTones);
   FloatS1D qOffsetArray(numTones);
   FloatS1D iGainArray(numTones);
   FloatS1D qGainArray(numTones);
   FloatS1D calPhaseArray(numTones);
   FloatS    iatDouble[(int)calParameters.awgNumSamples];
   FloatS    qatDouble[(int)calParameters.awgNumSamples];

   FloatS msrLevel = calParameters.genLevel - 10; //account for LB Loss

   IntS numPoints = 6;
   FloatS1D offsetArray(numPoints);
   FloatS1D carrierSuppressArray(numPoints);
   FloatS slope;
   FloatS intercept;

   StringS plotText;

   FloatS PSCorrection;
   BoolS foundBestSupression = false;
   IntS noImproveCount = 0; 

   suppressionArray.Resize(numOfIter);
   iterArray.Resize(numOfIter);
   FloatS1D iat, qat, iat0, qat0;


//Ref MeasureMent

   if (RavenTrace) cout << "Connecting Autocal Loadboard. srcPin:  " << srcPin   << "\tmsrPort: " <<  msrPin << endl;
   RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU_10DB);

   if (RavenTrace) cout << "DefineSetup. AWG_Setup_CW  srcPorts: " <<  srcPin    << endl;
   RF.DefineSetup("AWG_Setup_CW", srcPin, RF_SOURCE_CW);

   if (RavenTrace) cout << "DefineSetup. AWG_Setup_CW  msrPorts: " <<  msrPin    << endl;
   RF.DefineSetup("AWG_Setup_CW", msrPin, RF_MEASURE);

   if (RavenTrace) cout << "Resolve Setup. AWG_Setup_CW" << endl;
   RF.ResolveSetup("AWG_Setup_CW");

   if (RavenTrace) cout << "SelectSetup: AWG_Setup_CW." << endl;
   RF.SelectSetup("AWG_Setup_CW");

   if (RavenTrace) cout << "Set Source. Level: " << calParameters.genLevel << "\tRfFreq: " << RfFreq << endl;
   RF.SetSource(srcPin, calParameters.genLevel , RfFreq);

   if (RavenTrace) cout << "SetDigitizer. msrPin: " <<  msrPin << endl;
   RF.SetDigitizer(msrPin, calParameters.digSampleRate, calParameters.digNumSamples, calParameters.digFilter, RF_HIGH_PRECISION, calParameters.digNumAverages, RF_AVERAGE_UTP, 1, false);

   RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevel, msrFreqency,calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.LoOffset, UTL_VOID);",  "CALL")
   //RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_1, RF_SCALAR, 0.0, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID);


   RF.SetMeasureUser(msrPin, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY);





   if (RavenTrace) cout << "RF.Prepare();"  << endl;
   RF.Prepare();
   TIME.Wait(0.01);

   // Add Read Delay specified in Setup task, zero otherwise
   DoDebugReadDelay();

   if (RavenTrace) cout << "Start Measure" << endl;
   RF.StartMeasure(msrPin);

   freqArray.Resize(calParameters.digNumSamples / 2 + 1);
   simData.Resize(calParameters.digNumSamples / 2 + 1);

   if (RavenTrace) cout << "ReadFrequencyDomain. msrPin: " <<  msrPin << endl;

   RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, simData);

   //RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);

   // check overrangeM1D
   BoolM1D overrangeM1D;
   RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
   if(overrangeM1D.AnyEqual(true))
   {
       int overRangeCount = 0;
       for( int i = 0; i < overrangeM1D.GetSize(); ++i )
       {
           if(overrangeM1D[i] == true) ++overRangeCount;
       }
       //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
       cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
   }//if OverRange

       RF.DeleteSetup("AWG_Setup_CW");

      if (bAWGCAL_PlotEnable)
      {
         if (RavenTrace) cout << "In Plot Freq domain." << endl;
         plotArray = freqArray;
         RAVEN_TRACE("Plot setup", " Begin");
         plotStruct plotFFT;
         plotFFT.xDataArray.Resize(plotArray.GetSize() + 1);
         RAVEN_TRACE("xDataArray[0] = 0", "");
         plotFFT.xDataArray[0] = 0.0;

         plotFFT.yDataArray.Resize(plotArray.GetSize() + 1);
         for (int n = 0; n < plotArray.GetSize(); ++n)
         {
            plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + calParameters.digSampleRate / (2 * (plotArray.GetSize() - 1));
            plotFFT.yDataArray[n + 1] = plotArray[SITE_1][n];
         }
         plotFFT.name = "Raven AWG Cal.Ref Measurement. Power FFT. RFFreq: " + CONV.FloatToString(12.1);
         plotFFT.dataLables.Resize(1);
         plotFFT.dataLables[0] = "Measure WaveForm";
         plotFFT.xLabel = "Frequency";
         plotFFT.yLabel = "dBm";
         plotData(plotFFT);
         RAVEN_TRACE("Plot setup", " End");
      } //If plot Enabled


      FloatS refFreq = calParameters.LoOffset;
      if (RavenTrace) 
         cout<<"Ref Freq: " << refFreq <<endl;

      IntS refBin = BinNumberReal(refFreq, calParameters.digSampleRate, calParameters.digNumSamples);

      FloatS refPower = freqArray[SITE_1][refBin];
      if (RavenTrace) 
         cout<<"Ref Power Raw: " << refPower <<endl;





//End Ref Measurement





















      if (RavenTrace) cout<<"Awg SampleRate: " << calParameters.awgSampleRate  <<".\tNumber of Awg Samples: " << calParameters.awgNumSamples    <<endl;   
      //set Max Tone to awgSampleRate/2
      calToneArray[2] = calParameters.awgSampleRate /2; 


      if (RavenTrace) cout << "Create Waveform." << "Tone: " << Tone <<"\tSample rate: " << calParameters.awgSampleRate   << "\tawgNumSamples: " << calParameters.awgNumSamples << endl;
      iat0 = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, Tone, MATH.Rad(0.0));
      qat0 = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, Tone, MATH.Rad(90.0));
      NormalizeToRss(iat0, qat0);
      if (RavenTrace) cout << "iat0 max: " << MATH.Max(iat0) << "\tiat min: " << MATH.Min(iat0) << endl;
      if (RavenTrace) cout << "qat0 max: " << MATH.Max(qat0) << "\tqat min: " << MATH.Min(qat0) << endl;

      RF_RCV_PATH path = RF_RCV_PATH_3;
      RFFilterTypeS  filterType = RF_FILTER_LOW_PASS;
      
      PinML msrPorts;
      msrPorts = msrPin;
      PinML srcPinMl = srcPin;

      if (RavenTrace) cout << "Defining Setup. srcPin: " <<  srcPin    << "\t Msr Pin: " << msrPin   << endl;
      RF.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD);
      RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);

      if (RavenTrace) cout << "Resolve Setup." << endl;
      RF.ResolveSetup("AWG_Setup");
      if (RavenTrace) cout << "Setup Resolved" << endl;

      if (RavenTrace) cout << "Select Setup." << endl;
      RF.SelectSetup("AWG_Setup");

      if (RavenTrace) cout << "DisconnectAWG" << endl;
      RF.DisconnectAWG(srcPinMl, RF_MODULATION_I_Q, RF_TONE_1);

      int filterIndex = 0;
      if ( calParameters.awgFilter <=10e6)
         filterIndex = 0;
      else if (calParameters.awgFilter <=50e6)
         filterIndex = 1;
      else if (calParameters.awgFilter <=100e6)
         filterIndex = 2;
      else
         filterIndex = 3;
      if (RavenTrace) cout << "filterIndex:" <<  filterIndex << endl;

   int index = 0;
   for (FloatS iter = Start; iter <= Stop; iter += Step)
   {
      if (RavenTrace) cout << endl << "Inside Modulation Iteration Loop." << endl;


      if (RavenTrace) cout << "Set Source. Level: " << calParameters.genLevel << "\tRfFreq: " << RfFreq << endl;
      RF.SetSource(srcPinMl, calParameters.genLevel  , RfFreq);
      

      //reload waveforms
      iat = iat0;
      qat = qat0;

      //set up which one we are going to do and adjust the WaveForm or the Offset
      switch (Type)
      {
      case PHASE:
         {
            if (RavenTrace) 
               cout << "Adjusting Phase. I Gain: " <<  calFactors->iGainImbalance  << "\tQ Gain: " <<  calFactors->qGainImbalance <<"\tPhase: " << iter <<"\tiOffset: " << calFactors->iOffset  << "\tqOffset: " << calFactors->qOffset <<  endl;

            int j=0;
            for (int i =0; i<numTones; ++i)
            {  
               calArray[j] = calToneArray[i];
               calArray[++j] = FloatS (calFactors->iOffset);
               calArray[++j] = FloatS (calFactors->qOffset);
               calArray[++j] = FloatS (calFactors->iGainImbalance);
               calArray[++j] = FloatS (calFactors->qGainImbalance);
               calArray[++j] = (iter);
               ++j;//for next tone
            }
            calArray[j] = -100;
            plotText = "Phase";
            break;
         }


      case IGAIN:
         {
            if (RavenTrace) 
               cout << "Adjusting I Gain: " <<  iter  <<"\tQ Gain: " <<  calFactors->qGainImbalance << "\tPhase: " << calFactors->phaseError <<"\tiOffset: " << calFactors->iOffset  << "\tqOffset: " << calFactors->qOffset <<  endl;
              //fill cal array
            int j=0;
            for (int i =0; i<numTones; ++i)
            {  
               calArray[j] = calToneArray[i];
               calArray[++j] = FloatS (calFactors->iOffset);
               calArray[++j] = FloatS (calFactors->qOffset);
               calArray[++j] = FloatS (iter);
               calArray[++j] = FloatS (calFactors->qGainImbalance);
               calArray[++j] = FloatS (calFactors->phaseError);
               ++j;//for next tone
            }
            calArray[j] = -100;
            plotText = "I Gain";
            qat = 0; //Not Quadrature so Q waveform = 0;
            break;
         }

      case QGAIN:
         {
            if (RavenTrace) 
               cout << "Adjusting Q Gain. I Gain: " <<  calFactors->iGainImbalance  <<"\tQ Gain: " << iter  << "\tPhase: " << calFactors->phaseError <<"\tiOffset: " << calFactors->iOffset  << "\tqOffset: " << calFactors->qOffset <<  endl;
              //fill cal array
            int j=0;
            for (int i =0; i<numTones; ++i)
            {  
               calArray[j] = calToneArray[i];
               calArray[++j] = FloatS (calFactors->iOffset);
               calArray[++j] = FloatS (calFactors->qOffset);
               calArray[++j] = FloatS (calFactors->iGainImbalance);
               calArray[++j] = FloatS (iter); 
               calArray[++j] = FloatS (calFactors->phaseError);
               ++j;//for next tone
            }
            calArray[j] = -100;
            plotText = "Q Gain";
            iat = 0; //Not Quadrature so I waveform = 0;
            break;
         }


      case IOFFSET:
         {
           if (RavenTrace) 
               cout << "Adjusting I Offset. I Gain: " <<  calFactors->iGainImbalance  << "\tQ Gain: " <<  calFactors->qGainImbalance << "\tPhase: " << calFactors->phaseError <<"\tiOffset: " << iter  << "\tqOffset: " << calFactors->qOffset <<  endl;

            //fill cal array
            int j=0;
            for (int i =0; i<numTones; ++i)
            {  
               calArray[j] = calToneArray[i];
               calArray[++j] = FloatS (iter);
               calArray[++j] = FloatS (calFactors->qOffset);
               calArray[++j] = FloatS (calFactors->iGainImbalance);
               calArray[++j] = FloatS (calFactors->qGainImbalance);
               calArray[++j] = FloatS (calFactors->phaseError);
               ++j;//for next tone
            }
            calArray[j] = -100;
            plotText = "IOffset";
            break;
         }

      case QOFFSET:
         {
            if (RavenTrace) 
               cout << "Adjusting Q Offset. Gain: " <<  calFactors->iGainImbalance  <<"\tQ Gain: " <<  calFactors->qGainImbalance << "\tPhase: " << calFactors->phaseError <<"\tiOffset: " << calFactors->iOffset  << "\tqOffset: " << iter <<  endl;
               //fill cal array
            int j=0;
            for (int i =0; i<numTones; ++i)
            {  
               calArray[j] = calToneArray[i];
               calArray[++j] = FloatS (calFactors->iOffset);
               calArray[++j] = FloatS (iter);
               calArray[++j] = FloatS (calFactors->iGainImbalance);
               calArray[++j] = FloatS (calFactors->qGainImbalance);
               calArray[++j] = FloatS (calFactors->phaseError);
               ++j;//for next tone
            }
            calArray[j] = -100;
            plotText = "QOffset";
            break;
         }

      } //Switch




      if (Type == PHASE)
      {
         iat = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, Tone, MATH.Rad(iter));
         NormalizeToRss(iat, qat);
      }


      if (RavenTrace) 
         cout << "Before Adj. iat Span: " << MATH.Max(iat) - MATH.Min(iat) << endl;
      if (RavenTrace) 
         cout << "Before Adj. qat Span: " << MATH.Max(qat) - MATH.Min(qat) << endl;
      if (RavenTrace) 
         cout << "Before Adj. iat Average: " << MATH.Average(iat)  << endl;
      if (RavenTrace) 
         cout << "Before Adj. qat Average: " << MATH.Average(qat)  << endl;



      if (RavenTrace) cout << "Saving RF Modulator Calfactors." << endl;
      int portNum = GetChanFromPinM(srcPin);

       if (RavenTrace) cout<< "Port num " <<  portNum << "\tFilter Index: " << filterIndex <<"\tRF Freq: " << RfFreq <<endl;
      RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_AWG_MODULATION;
      pRAVENCalObj->Set(factorTypeS, portNum, filterIndex+1, 0, 0, 0, 0, 0, 0,RfFreq, calArray);


      RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, 100e6, UTL_VOID);",  "CALL")
      //RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevel , RfFreq, calParameters.LoOffset , RF_FILTER_LOW_PASS, calParameters.msrFilter , UTL_VOID);


      RF.SetMeasureUser(msrPorts, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY);

      if (RavenTrace) cout << "SetDigitizer. msrPorts: " <<  msrPorts << endl;
      RF.SetDigitizer(msrPorts, calParameters.digSampleRate, calParameters.digNumSamples,  calParameters.digFilter, RF_HIGH_PRECISION, calParameters.digNumAverages, RF_AVERAGE_UTP, 1, false);
               
      RAVEN_TRACE("AWG Load and Play Zero Waveform",  "")
      FloatM1D zeroWave;
      zeroWave.Resize(calParameters.awgNumSamples);
      zeroWave=0.0;

      //put Zero V on the output before starting
      RF.DefineWaveform("Zero WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
      RF.LoadWaveform("Zero WaveForm", zeroWave, zeroWave, RFToneS (RF_TONE_1));
      RF.SelectWaveform("Zero WaveForm", srcPinMl, RF_MODULATION_I_Q);
      RAVEN_TRACE("AWG Prepare Zero Waveform",  "")
      RF.Prepare();
      RF.StartAWG(srcPinMl, RF_MODULATION_I_Q); 
      TIME.Wait(0.01);
      RF.StopAWG(srcPinMl, RF_MODULATION_I_Q);

      StringS waveName;
      waveName = "WaveForm";

      FloatM1D iatM1D(iat);
      FloatM1D qatM1D(qat);

      RF.EnableModulation(srcPinMl);

      if (RavenTrace) cout << "Define Waveform." << "Sample rate: " << calParameters.awgSampleRate   << "\tFilter: " << calParameters.awgFilter << endl;
      RF.DefineWaveform("WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);

      if (RavenTrace) cout << "Load Waveform.In iteration Loop." << endl;
      RF.LoadWaveform("WaveForm",iatM1D , qatM1D, RFToneS (RF_TONE_1));

      if (RavenTrace) cout << "SelectWaveForm " << endl;
      RF.SelectWaveform("WaveForm", srcPinMl, RF_MODULATION_I_Q, RF_TONE_1);

      if (RavenTrace) cout << "Enable modulation " << endl;

      if (RavenTrace) cout << "Set Source " << endl;
      RF.SetSource(srcPinMl, calParameters.genLevel , RfFreq);

      RF.StopAWG(srcPinMl, RF_MODULATION_I_Q);

      if (RavenTrace) cout << "Connect AWG" << endl;
      RF.ConnectAWG(srcPinMl, RF_MODULATION_I_Q, RF_TONE_1);
      TIME.Wait(0.01);

      if (RavenTrace) cout << "Prepare " << endl;
      RF.Prepare();
      TIME.Wait(0.01);

      if (RavenTrace) cout << "Start AWG " << endl;
      RF.StartAWG(srcPinMl, RF_MODULATION_I_Q);
      TIME.Wait(0.01);

      // Add Read Delay specified in Setup task, zero otherwise
      DoDebugReadDelay();

      if (RavenTrace) cout << "Start Measure" << endl;
      RF.StartMeasure(msrPin);
      TIME.Wait(0.01);

      freqArray.Resize(calParameters.digNumSamples / 2 + 1);
      simData.Resize(calParameters.digNumSamples / 2 + 1);

      if (RavenTrace) cout << "ReadFrequencyDomain. msrPin: " <<  msrPin << endl;
      RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, simData);


      //RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);

      // check overrangeM1D
      BoolM1D overrangeM1D;
      RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
      if(overrangeM1D.AnyEqual(true))
      {
          int overRangeCount = 0;
          for( int i = 0; i < overrangeM1D.GetSize(); ++i )
          {
              if(overrangeM1D[i] == true) ++overRangeCount;
          }
          //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
          cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
      }


      //Get the Loadboard calfactors
      FloatM1D LB_CalFactors(13);
      FloatM1D LBSimData(13);
      RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq, LB_CalFactors, LBSimData);
      FloatS carrierLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));
      if (RavenTrace)  cout << "Carrier LB Loss: " << carrierLBLoss  << endl;

      RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq + Tone, LB_CalFactors, LBSimData);
      FloatS usbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));  
      if (RavenTrace)  cout << "USB LB Loss: " << usbLBLoss  << endl;

      RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq - Tone, LB_CalFactors, LBSimData);
      FloatS lsbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));  
      if (RavenTrace)  cout << "LSB LB Loss: " << lsbLBLoss  << endl;

      int usbBin = BinNumberReal(calParameters.LoOffset + calParameters.awgTone, calParameters.digSampleRate, calParameters.digNumSamples);
      int carrierBin = BinNumberReal(calParameters.LoOffset, calParameters.digSampleRate, calParameters.digNumSamples);
      int lsbBin = BinNumberReal(calParameters.LoOffset-calParameters.awgTone, calParameters.digSampleRate, calParameters.digNumSamples);

      FloatS upperSBPower = freqArray[SITE_1][usbBin] - usbLBLoss;
      FloatS carrierSBPower = freqArray[SITE_1][carrierBin] - carrierLBLoss;
      FloatS lowerSBPower = freqArray[SITE_1][lsbBin] - lsbLBLoss;
      FloatS refPowerCal = refPower - carrierLBLoss;


      if (RavenTrace)  
         cout <<"Ref Power: " << refPowerCal  << "\tLower Sideband Power: " << lowerSBPower << "\tCarrier Power: " << carrierSBPower<< "\tUpper Sideband Power: " << upperSBPower  << endl;

      if ( (Type == IOFFSET) || (Type == QOFFSET))
      {
         errorVal = carrierSBPower - upperSBPower;  //this will be a negative number the more negetive the better
         iterArray[index] = iter;

      }//if (Type == IOFFSET) || (Type == QOFFSET)  

      else if ( (Type == IGAIN) || (Type == QGAIN))
      {

         FloatS targetSBPower = -6; 

         if (RavenTrace) cout <<plotText << ". iter Value:" << iter << ".\tref power: " << refPowerCal   << endl;
         errorVal = MATH.Abs (refPowerCal + targetSBPower - lowerSBPower); //in I or Q Mod 2  both -6dB down. Want the error val here to be 0.
         iterArray[index] = iter;

         
         FloatS predictedVal =    iter *  MATH.Pow(10, (refPowerCal + targetSBPower - lowerSBPower)/20);
         if (RavenTrace)  
            cout <<plotText << ". iter Value:" << iter << "\tError Val: "<< errorVal  << ".\tpredicted Value: " << predictedVal   <<"\tImage Supression: " <<  upperSBPower - lowerSBPower  <<endl;


         iter = Stop +  100;
         bestIter = predictedVal;
         bestError = errorVal;
         bestIndex = index;
         plotArray = freqArray;

      } //IGAIN or QGAIN



      else if (Type == PHASE)
      {
         cout <<plotText << ". iter Value:" << iter << "\tUSB: "<< upperSBPower << "\tCarrier: "<< carrierSBPower  << ".\tLSB: " << lowerSBPower   <<".\tImage Supression: " << upperSBPower - lowerSBPower<<"\tCarrier Supression: " << upperSBPower - carrierSBPower <<endl;
      }
      //Are we still improving
      if ((Type == IOFFSET) || (Type == QOFFSET))
      {
         if (errorVal < bestError)
         {
            if (RavenTrace) 
               cout << plotText << " .Tone: " << calParameters.awgTone << ".\t" << plotText << ". Best iter Value:" << iter << ".\tBest Supression: " << errorVal   << "\tLine errorVal: "<< MATH.Pow(10,(errorVal/20))   <<endl;

            offsetArray[index] = iter;
            carrierSuppressArray[index]=MATH.Pow(10,(errorVal/20)) ; 

            bestIter = iter;
            bestError = errorVal;
            bestIndex = index;
            plotArray = freqArray;
            noImproveCount = 0;

            if (index == numPoints-1)
            {
               if (RavenTrace) 
                  for (int i =0; i< numPoints; ++i)
                     cout<<"offsetArray: " << offsetArray[i] <<"\tcarrierSuppressArray: " << carrierSuppressArray[i] << endl;


               LeastSquaresFit(offsetArray, carrierSuppressArray, slope, intercept);
               if (RavenTrace) 
                  cout<< "Coefficeints Slope: "<<  slope<< "\tOffset" << intercept <<endl;
               bestIter = intercept;
               iter = Stop +  100; //kill the loop
            }
         } else
         {
            if (noImproveCount > 5) 
               iter = Stop +  100; //Kill the iter Loop
            ++noImproveCount;
         }
      }

      index++;
   } //for iter


   if (RavenTrace) 
      cout << "Cal Type: " <<plotText<<"\tTone: " << Tone  <<"\tBest iter Value: " << bestIter << " \tBest Supression: " << bestError   << endl;





   if (bAWGCAL_PlotEnable)
   {
      if (RavenTrace) cout << "In Plot Freq domain." << endl;

      RAVEN_TRACE("Plot setup", " Begin");
      plotStruct plotFFT;
      plotFFT.xDataArray.Resize(plotArray.GetSize() + 1);
      RAVEN_TRACE("xDataArray[0] = 0", "");
      plotFFT.xDataArray[0] = 0.0;

      plotFFT.yDataArray.Resize(plotArray.GetSize() + 1);
      for (int n = 0; n < plotArray.GetSize(); ++n)
      {
         plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + calParameters.digSampleRate / (2 * (plotArray.GetSize() - 1));
         plotFFT.yDataArray[n + 1] = plotArray[SITE_1][n];
      }
      plotFFT.name = "Raven AWG Cal. " + plotText + ". Power FFT. RFFreq: " + CONV.FloatToString(RfFreq) + ". Tone: " + CONV.FloatToString(Tone);
      plotFFT.dataLables.Resize(1);
      plotFFT.dataLables[0] = "Measure WaveForm";
      plotFFT.xLabel = "Frequency";
      plotFFT.yLabel = "dBm";
      plotData(plotFFT);
      RAVEN_TRACE("Plot setup", " End");
   } //If plot Enabled

      RF.StopAWG(srcPin, RF_MODULATION_I_Q);
      RF.DisableModulation(srcPin);
      RF.DisconnectAWG(srcPin);
      RF.DeleteSetup("AWG_Setup");
   return (bestIter);
} //RAVEN_AWGIterator




void RAVENCalModulationAwg::CalibratePowerLevel()
{
FloatS RfFreq;
FloatS tone;

   if (RavenTrace) cout << "CalibratePowerLevel: GetPortList." << endl;
   pCalList = pRAVENCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP);

   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();

   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {

      TestFreqPortStructure calStruct = (*calListIter);
      PinML   srcPorts = calStruct.Ports;
      PinML   srcPinMl = srcPorts[0]; 
      PinM    srcPort = srcPorts[0];
      UnsignedS numMsrPorts = srcPorts.GetNumPins();

      PinML msrPorts = calStruct.PairedPort;
      PinM msrPort = msrPorts[0];

      //frequency list
      FloatM1D msrFreqsM1D = calStruct.FrequencyList;
      int numFreqs = msrFreqsM1D.GetSize();
      RAVEN_TRACE("numFreqs",  numFreqs)
      RAVEN_TRACE("msrFreqsM1D",  msrFreqsM1D)

      FloatS1D toneArray(500);
      FloatS1D rfArray(500);



      FloatS1D awgFilterArray(3);
      awgFilterArray[0] = 10e6;
      awgFilterArray[1] = 50e6; //compatiable with driver
      awgFilterArray[2] = 100e6;

      FloatS limitHigh;
      FloatS limitLow;
      FloatS limitTarget;
      IntS testID;
      StringS commentString;

         IntS toneIndex = 0;
         IntS freqIndex = 0;

         if (bAWGVER_SweepEnable) //tone Sweep
         {
            for (FloatS  i = toneStart; i <= toneStop; i = i + toneStep)
            {
               toneArray[toneIndex] = i;
               toneIndex = toneIndex+1;
            }
         }
         else//use FFF
         {
            toneArray[toneIndex] = 400e3;
            ++toneIndex;
            for (int i = 0; i < numFreqs; ++i)
            {
               if (!bAWGVER_SweepEnable)
               {
                  toneArray[0] = 400e3;
               
                  //using Focused freq file
                  if (msrFreqsM1D[SITE_1][i] <= 100e6 )
                  {
                     toneArray[toneIndex] = msrFreqsM1D[SITE_1][i];
                     if (RavenTrace) cout <<"Port List Tone freq: " << toneArray[toneIndex]   << endl;
                     toneIndex = toneIndex+1;
                  }// if freq <=100e6
               }//if Sweep enable
             }//for numFreqs
          }//else use FFF

         //use all cal factors
         if (RavenTrace) cout << "RF_NOMINAL_CAL_FACTOR_NONE." << endl;
         RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

         for (int i = 0; i < numFreqs; ++i)
         {
            if ((msrFreqsM1D[SITE_1][i] >= RAVENBase::minFrequency) & (msrFreqsM1D[SITE_1][i] <= RAVENBase::maxFrequency))
            {
               rfArray[freqIndex] = msrFreqsM1D[SITE_1][i];
               if (RavenTrace) cout << "Port List RF freq: " << rfArray[freqIndex] << endl;
               freqIndex = freqIndex + 1;
            }
         } //for numFreqs

         IntS numTones = toneIndex;
         toneArray.Resize(numTones);
         rfArray.Resize(freqIndex);
         numFreqs = freqIndex;


      int filterIndex = 2;
      for (filterIndex = 0; filterIndex < 3; filterIndex = filterIndex + 1)
      {
         calParameters.awgFilter = awgFilterArray[filterIndex];

         for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
         {
            if (RavenTrace) cout << endl << "Inside Frequency Loop. Freq: " << RfFreq << endl;
            RfFreq = rfArray[freqIndex];
            //Limit to  test frequencies within range
            if ((RfFreq < RAVENBase::minFrequency) || (RfFreq > RAVENBase::maxFrequency))
            {  
               cout<<"Raven Modulation Cal. RF Frequency Outside of Range, " << RAVENBase::minFrequency << "Hz to " << RAVENBase::maxFrequency << "Hz, Passed in Value: " << RfFreq  << "Hz." << endl;
               continue;
            }

            if (RavenTrace)  cout << "Raven Modulation Power Cal. Number of tones: " << numTones  << endl;
            for (toneIndex = 0; toneIndex < numTones; ++toneIndex)
            {
             tone = toneArray[toneIndex];

             if (nominalCal)
             {
               tone = 100e3;
             }
             if  (toneIndex < 1)
             {







             if (tone  >  awgFilterArray[filterIndex]) 
             {
                if (RavenTrace) cout << "Raven Modulation Cal. Tone outside filter response. Skipping Tone: " << tone  << endl;
                continue;
             }


               FloatS1D iat0, qat0;

               RF.ConnectAutoCalLoadBoard(srcPort, msrPort, RF_AUTOCAL_THRU_10DB);


               if (RavenTrace) cout << "Create Waveform." << "Tone: " << tone << "\tSample rate: " << calParameters.awgSampleRate   << "\tawgNumSamples: " << calParameters.awgNumSamples << endl;
               iat0 = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, tone, MATH.Rad(0.0));
               qat0 = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, tone, MATH.Rad(90.0));
               NormalizeToRss(iat0, qat0);
               if (RavenTrace) cout << "iat0 max: " << MATH.Max(iat0) << "\tiat min: " << MATH.Min(iat0) << endl;
               if (RavenTrace) cout << "qat0 max: " << MATH.Max(qat0) << "\tqat min: " << MATH.Min(qat0) << endl;
              
               if (RavenTrace) cout << "Defining Setup. srcPort: " <<  srcPort    << "\t Msr Pin: " << msrPort   << endl;
               RF.DefineSetup("AWG_PowerSetup", srcPort, RF_SOURCE_MOD);
               RF.DefineSetup("AWG_PowerSetup", msrPort, RF_MEASURE);

               if (RavenTrace) cout << "Resolve PowerSetup." << endl;
               RF.ResolveSetup("AWG_PowerSetup");
               if (RavenTrace) cout << "PowerSetup Resolved" << endl;

               if (RavenTrace) cout << "PowerSelect Setup." << endl;
               RF.SelectSetup("AWG_PowerSetup");




FloatS msrLevel = 0.0;




               RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, RF_RCV_PATH_1, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter , UTL_VOID);",  "CALL")
               RFDIAG.SetMeasureUser(msrPort, RF_RCV_PATH_3, RF_SCALAR, msrLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID);

               if (RavenTrace) cout << "SetDigitizer. msrPorts: " <<  msrPorts << endl;
               RF.SetDigitizer(msrPort, calParameters.digSampleRate, calParameters.digNumSamples,  calParameters.digFilter, RF_HIGH_PRECISION, calParameters.digNumAverages, RF_AVERAGE_UTP, 1, false);

               if (RavenTrace) cout << "Set Source." << endl;
               FloatS psSrcLevel = 0;
               RF.SetSource(srcPinMl, psSrcLevel, RfFreq);


               //put Zero V on the output before starting
               FloatM1D zeroWave;
               zeroWave.Resize(calParameters.awgNumSamples);
               zeroWave=0.0;
               RF.DefineWaveform("Zero WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
               RF.LoadWaveform("Zero WaveForm", zeroWave, zeroWave, RFToneS (RF_TONE_1));
               RF.SelectWaveform("Zero WaveForm", srcPinMl, RF_MODULATION_I_Q);
               RF.Prepare();
               RF.StartAWG(srcPinMl, RF_MODULATION_I_Q); 
               TIME.Wait(0.01);
               RF.StopAWG(srcPinMl, RF_MODULATION_I_Q);


               //Create and load Tone Waveform
               FloatM1D iatM1D(iat0);
               FloatM1D qatM1D(qat0);
               if (RavenTrace) cout << "Define Waveform." << "Sample rate: " << calParameters.awgSampleRate   << "\tFilter: " << calParameters.awgFilter << endl;
               RF.DefineWaveform("WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
               if (RavenTrace) cout << "Load Waveform." << endl;
               RF.LoadWaveform("WaveForm", iatM1D, qatM1D, RFToneS(RF_TONE_1));
               if (RavenTrace) cout << "SelectWaveForm " << endl;
               RF.SelectWaveform("WaveForm", srcPinMl, RF_MODULATION_I_Q, RF_TONE_1);
               if (RavenTrace) cout << "Prepare " << endl;
               if (RavenTrace) cout << "Enable modulation " << endl;
               RF.EnableModulation(srcPinMl);

               if (RavenTrace) cout << "Connect AWG" << endl;
               RF.ConnectAWG(srcPinMl, RF_MODULATION_I_Q, RF_TONE_1);

               TIME.Wait(0.03);
               RF.Prepare();
               TIME.Wait(0.03);


               if (RavenTrace) cout << "Start AWG " << endl;
               RF.StartAWG(srcPinMl, RF_MODULATION_I_Q);
               TIME.Wait(0.03);

               if (RavenTrace) cout << "Set Source " << endl;
               RF.SetSource(srcPinMl, psSrcLevel, RfFreq);


               if (RavenTrace) cout << "Start Measure" << endl;
               RF.StartMeasure(msrPort);

               freqArray.Resize(calParameters.digNumSamples / 2 + 1);
               simData.Resize(calParameters.digNumSamples / 2 + 1);

               TIME.Wait(0.03);

               if (RavenTrace) cout << "ReadFrequencyDomain. msrPort: " <<  msrPort << endl;
               RF.ReadFrequencyDomain(msrPort, RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, simData);

               int upperSBBin;
               int lowerSBBin;
               int carrierBin;
               
               
               FloatS USBFreq = calParameters.LoOffset + tone;
               FloatS LSBFreq = calParameters.LoOffset - tone;
               FloatS carrierFreq = calParameters.LoOffset;

               upperSBBin = BinNumberReal(USBFreq, calParameters.digSampleRate, calParameters.digNumSamples);
               lowerSBBin = BinNumberReal(LSBFreq, calParameters.digSampleRate, calParameters.digNumSamples);
               carrierBin = BinNumberReal(carrierFreq, calParameters.digSampleRate, calParameters.digNumSamples);

               if (RavenTrace) cout << "Getting the Target and USB powers" << endl;
               FloatS upperSBPower = freqArray[SITE_1][upperSBBin];
               FloatS lowerSBPower = freqArray[SITE_1][lowerSBBin];
               FloatS carrierPower = freqArray[SITE_1][carrierBin];
               if (RavenTrace) cout << "USB Power: " << upperSBPower << "\t Carrier Power: " << carrierPower << "\t LSB Power: " << lowerSBPower << endl;
               if (RavenTrace) cout << "Carrier Supression: " << upperSBPower - carrierPower  << "\t LSB Supression: " << upperSBPower - lowerSBPower << "\t USB Power: " << upperSBPower << endl;

               FloatM power;
               FloatM SimData;
               RFDIAG.ConnectAutoCalLoadBoard(srcPinMl, RF_AUTOCAL_POWER_SENSOR);
               RF.SetSource(srcPinMl, psSrcLevel, RfFreq);
               TIME.Wait(0.1);
               RF.MeasureAutoCalLoadBoardPower(srcPort, psSrcLevel, RfFreq, power, SimData);
               cout << "RF Freq: " << RfFreq  << "\tTone: " << tone  << "\tPower Sensor: " << power   << endl;

               if (RavenTrace) cout << "Before Gain correction. RF Freq: " << RfFreq  << ".\tSet Source Level: " << psSrcLevel << ".\tUpper SideBand: " << upperSBPower << "\tPower Sensor: " << power   << endl;


               //todo remove this when we can drive the I/Q inputs full scale
               //Level target is used to change the target for the absolute value
               //this will create an error in the Absolute measurement = levelTarget
               //This is to prevent overranging the I/Q inputs into the Generator
               FloatS levelTarget = 0.0; 
               FloatS PSCorrection = MATH.Pow(10, (power[SITE_1] - levelTarget - psSrcLevel) / 20);


               int portNum = GetChanFromPinM(srcPort);
               RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_AWG_MODULATION;
               double  *modCalFactors = pRAVENCalObj->Get(factorTypeS, portNum, filterIndex+1, 0, 0, 0,0,0,0, RfFreq);

               if (RavenTrace) 
                  cout<<"Before Apply Gain Cal Factor To 0Hz: " << tone <<"\tI Gain : " <<  modCalFactors[3]  << "\tQ Gain : " <<  modCalFactors[4] <<endl;

               modCalFactors[3] /= PSCorrection;   //IGain
               modCalFactors[4] /= PSCorrection;   //QGain

               if (modCalFactors[3] > 0.625) 
               {
                  cout<<"Error. Setting AWGHSB Analog I gain above 0.625. Setting to 0.625" <<endl;
                  modCalFactors[3] = .625;
               }

               if (modCalFactors[4] > 0.625) 
               {
                  cout<<"Error. Setting AWGHSB Analog Q gain above 0.625. Setting to 0.625" <<endl;
                  modCalFactors[4] = .625;
               }


               if (RavenTrace) 
                  cout<<"After Apply Gain Cal Factor To Tone: " << tone <<"\tI Gain: " <<  modCalFactors[3]  << "\tQ Gain: " <<  modCalFactors[4] <<endl;



            limitHigh = 1;
            limitLow = 0.2;
            limitTarget = 0.5;
            testID =  60000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(tone / 1e6);
            IO.Print(commentString, "Raven I Gain Corrected.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(tone), FloatS(calParameters.awgFilter));
            DlogBool &= pDatalogger->DLog(testID, srcPort,  modCalFactors[3],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);

            testID =  70000000 +   1000000 * (filterIndex + 1) + int(RfFreq / 1e5) + int(tone / 1e6);
            IO.Print(commentString, "Raven Q Gain Corrected.Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %.2eHz", RfFreq, FloatS(tone),  FloatS(calParameters.awgFilter));
            DlogBool &= pDatalogger->DLog(testID, srcPort,  modCalFactors[4],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);

            pDatalogger->DLogTestMessage(0, "\n");


            if (RavenTrace) cout<<"Setting Cal Factors." <<endl;
            pRAVENCalObj->Set(factorTypeS, portNum, filterIndex+1, 0, 0, 0, 0, 0, 0,RfFreq, modCalFactors);

       
            if (RavenTrace)
            {
               RF.EnableModulation(srcPinMl);
               RF.SetSource(srcPinMl, psSrcLevel, RfFreq);
               TIME.Wait(0.1);
               RF.MeasureAutoCalLoadBoardPower(srcPort, psSrcLevel, RfFreq, power, SimData);
               cout << "Raven Mod Cal. After Gain Correction. SetSource Level: " << psSrcLevel << ".\tPower Sensor: " << power << endl;
               cout << "LSBand: " << freqArray[SITE_1][lowerSBBin] << "\tUSBand: " << freqArray[SITE_1][upperSBBin] << ".\tCarrier: " << freqArray[SITE_1][carrierBin] << endl;
               cout << "Carrier Supresssion: " << freqArray[SITE_1][upperSBBin] - freqArray[SITE_1][carrierBin] << ".\tSideband Supresssion: " << freqArray[SITE_1][upperSBBin] - freqArray[SITE_1][lowerSBBin] << endl;
            }

            RF.ConnectAutoCalLoadBoard(srcPort, msrPort, RF_AUTOCAL_THRU_10DB);
            RF.SetSource(srcPort, calParameters.genLevel, RfFreq);

         }//if toneIndex>1 

         } //For Tone
       } //For RF Frequency
         RF.StopAWG(srcPort, RF_MODULATION_I_Q);
         RF.DisableModulation(srcPort);
         RF.DisconnectAWG(srcPort);
         RF.DeleteSetup("AWG_PowerSetup");
      } //For Filter Index
   } //for Cal List Iterator
} //Calibrate Power


/*

void RAVENCalModulationAwg::GetSampleParameters(FloatS tone,structCalParameters& calParameters)
{
   //From Char Parameters
   calParameters.awgSampleRate = awgSampleRate;
   calParameters.awgNumSamples = awgNumSamples;
   calParameters.digNumberAvgs = digNumAverages;
   calParameters.digFilter = digFilter;
   calParameters.genLevel = 0.0;
   calParameters.digSampleRate = digSampleRate;
   calParameters.digNumSamples = digNumSamples;
   calParameters.LoOffset = LoOffset;
   calParameters.msrFilter = msrFilter;
   calParameters.refLevel = 0.0;

   if (RavenTrace)
   {
      cout<<"Awg Sample Rate: " << calParameters.awgSampleRate   <<endl;
      cout<<"Awg Num of Samples: " << calParameters.awgNumSamples  <<endl;
      cout<<"Dig Sample Rate: " << calParameters.digSampleRate  <<endl;
      cout<<"Dig Num of Samples: " << calParameters.digNumSamples  <<endl;
      cout<<"Dig Filter: " << calParameters.digFilter  <<endl;
      cout<<"Dig Num of Averages: " << calParameters.digNumberAvgs  <<endl;
      cout<<"LO Offset: " << calParameters.LoOffset  <<endl;
      cout<<"Msr Filter: " << calParameters.msrFilter  <<endl;
   }
} 
*/


void RAVENCalModulationAwg::GetTemps()
{
    // Mux Info
    int ravenBrick = 2;
    for(IntS ModuleNum = 1 ; ModuleNum<=4; ModuleNum= ModuleNum+1)
    {
        FloatS value = RFDIAG.ReadPortMonitor(ravenBrick, ModuleNum, RF_PORT_TEMP_1); 
        cout<<"Brick: " <<  ravenBrick <<"\tPort Module: " <<   ModuleNum << "\tTemp: " <<  value <<endl;
    }

}//Get DigHB Temperature





void RAVENCalModulationAwg::NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array)
{
   FloatS peak;
   peak = MATH.Max(MATH.Sqrt((I_Array * I_Array) + (Q_Array * Q_Array)));
   I_Array = I_Array / peak;
   Q_Array = Q_Array / peak;

}


IntS RAVENCalModulationAwg::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
   double Nyquist = sample_rate / 2.0;
   double Fourier = sample_rate / FloatS((double)num_samples);
   double aliasfreq;
   //int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));

   int NyquistBand =  ((int)(MATH.Abs(signal_freq) / Nyquist));

   if ((NyquistBand % 2) == 0)
      //aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
      aliasfreq = MATH.Abs(signal_freq.GetScalarValue()) - (((double)NyquistBand) * Nyquist);
   else
      //aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());
      aliasfreq = (((double)NyquistBand + 1) * Nyquist) - MATH.Abs(signal_freq.GetScalarValue());

   return (MATH.Round(FloatS(aliasfreq / Fourier)));
}



void RAVENCalModulationAwg::GetCharParameters()
{
   bAWGCAL_PlotEnable = false;
   RAVEN_TRACE("RAVENCalModulationAwg::GetCharParameters", "ENTER")


      StringS OpvarString  = "RAVEN_AWG_NOMINAL_CAL";
      if (!GetCharParameter("RAVEN_AWG_NOMINAL_CAL", nominalCal)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
      RAVEN_TRACE("nominalCal = ",  nominalCal)


   OpvarString  = "RAVEN_AWG_PLOT_ENABLE";
   if (!GetCharParameter("RAVEN_AWG_PLOT_ENABLE", bAWGCAL_PlotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("bAWGCAL_PlotEnable = ",  bAWGCAL_PlotEnable)






   OpvarString = "RAVEN_AWG_CAL_GEN_LEVEL";
   if(!GetCharParameter(OpvarString, calParameters.genLevel)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_CAL_GEN_LEVEL = ",  calParameters.genLevel)



   OpvarString = "RAVEN_AWG_CAL_TONE";
   if(!GetCharParameter(OpvarString, calParameters.awgTone)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_CAL_TONE = ",  calParameters.awgTone)

   OpvarString = "RAVEN_AWG_SAMPLERATE";
   if(!GetCharParameter(OpvarString, calParameters.awgSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_SAMPLERATE = ",  calParameters.awgSampleRate)

   OpvarString = "RAVEN_AWG_NUMSAMPLES";
   if(!GetCharParameter(OpvarString, calParameters.awgNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_NUMSAMPLES = ",  calParameters.awgNumSamples)


   OpvarString = "RAVEN_DIG_SAMPLERATE";
   if(!GetCharParameter(OpvarString, calParameters.digSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_SAMPLERATE = ",  calParameters.digSampleRate)

   OpvarString = "RAVEN_DIG_NUMSAMPLES";
   if(!GetCharParameter(OpvarString, calParameters.digNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_NUMSAMPLES = ",  calParameters.digNumSamples)


   OpvarString = "RAVEN_DIG_NUM_AVERAGES";
   if(!GetCharParameter(OpvarString, calParameters.digNumAverages)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_NUM_AVERAGES = ",  calParameters.digNumAverages)

   OpvarString = "RAVEN_DIG_FILTER";
   if(!GetCharParameter(OpvarString, calParameters.digFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_FILTER = ",  calParameters.digFilter)



   OpvarString = "RAVEN_MSR_LOOFFSET";
   if(!GetCharParameter(OpvarString, calParameters.LoOffset)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_MSR_LOOFFSET = ",  calParameters.LoOffset)

   OpvarString = "RAVEN_MSR_FILTER";
   if(!GetCharParameter(OpvarString, calParameters.msrFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_MSR_FILTER = ",  calParameters.msrFilter)


   OpvarString = "RAVEN_ENABLE_PHASE";
   if(!GetCharParameter(OpvarString, phaseEnabled)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_ENABLE_PHASE = ",  phaseEnabled)







   RAVEN_TRACE("RAVENCalModulationAwg::GetCharParameters", "EXIT")
} // GetCharParameters()




/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RAVENCalModulationAwg::plotData(plotStruct plotFFT)
{

   FloatS2D plotArray;
   StringS1D plotArrayLables;

   RAVEN_TRACE("Raven TX Cal", "Begin Plot Data");

   plotArray.Resize(2, plotFFT.yDataArray.GetSize() + 1);
   plotArrayLables.Resize(2);

   //for multiline plots use nested for
   plotArrayLables[0] = plotFFT.xLabel;
   plotArrayLables[1] = plotFFT.yLabel;
   for (int x = 0; x < plotFFT.yDataArray.GetSize(); ++x)
   {
      plotArray[0][x] = plotFFT.xDataArray[x];         //col 0 always x axis data
      plotArray[1][x] = plotFFT.yDataArray[x];
   }


   RAVEN_TRACE("Raven AWG Cal", "Generate the plot");
   StringS TesterNameString = getenv("LTX_TESTER");
   GNUPlotSV   plotSV("Raven AWG Cal");
   plotSV.SetTitle(plotFFT.name);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetXLabel(plotFFT.xLabel);
   plotSV.SetYLabel("dBm");
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data








void RAVENCalModulationAwg::LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept)
{
    unsigned long size = y_values.GetSize();
    if(size!=x_values.GetSize())
    {
        fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
        return;
    }

    FloatS sum_x=0;
    FloatS sum_x_squared = 0;
    FloatS sum_xy = 0;
    FloatS sum_y = 0;

    FloatS D;
    sum_x = MATH.Sum(x_values);
    sum_y = MATH.Sum(y_values);
    sum_xy = MATH.Sum(x_values*y_values);
    sum_x_squared = MATH.SumOfSquares(x_values);

    D = FloatS(size)*sum_x_squared - sum_x*sum_x;

    slope = (FloatS(size)*sum_xy - sum_x*sum_y)/D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;



}































UDSTASK_CLASS(RAVENCalModulationAwg)









