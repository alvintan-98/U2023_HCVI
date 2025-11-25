
// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifySourceLowLevel.cpp
// Description: RAVEN DCV source file
//

#include "RAVENVerifySourceLowLevel.h"

using namespace DCV;
using namespace LTXC;
using namespace DCVAPI;

// Used to initialize Task data
void RAVENVerifySourceLowLevel::InitParams()
{
   // characterization parameters added here.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
   AddCharParameter("RAVEN_PLOT_ENABLE", "RAVEN_PLOT_ENABLE", BoolS(false));

   AddCharParameter("SELECTED_PORT", "SELECTED_PORT", IntS(0));

   AddCharParameter("SELECTED_FREQUENCY", "SELECTED_FREQUENCY", FloatS(0));

   AddCharParameter("RAVEN_START_LEVEL", "RAVEN_START_LEVEL", FloatS(-40.0));
   AddCharParameter("RAVEN_STOP_LEVEL", "RAVEN_START_LEVEL", FloatS(-70.0));
   AddCharParameter("RAVEN_STEP_LEVEL", "RAVEN_STEP_LEVEL", FloatS(10.0));

   RAVEN_TRACE("RAVENCalModulationAwg::InitParams", "EXIT")

}

// Hardware setup should be done here.
void RAVENVerifySourceLowLevel::TaskSetup()
{
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENVerifySourceLowLevel::DCVTaskExecute()        // Used to execute a Task
{

   plotEnable = false;
   StringS OpvarString  = "RAVEN_PLOT_ENABLE";
   if (!GetCharParameter("RAVEN_PLOT_ENABLE", plotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("plotEnable = ",  plotEnable)



   selectedPort = 0;
   OpvarString  = "SELECTED_PORT";
   if (!GetCharParameter("SELECTED_PORT", selectedPort)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("selectedPort = ",  selectedPort)

   selectedFrequency = 0;
   OpvarString  = "SELECTED_FREQUENCY";
   if (!GetCharParameter("SELECTED_FREQUENCY", selectedFrequency)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("selectedFrequency = ",  selectedFrequency)





   levelStart = 0;
   OpvarString  = "RAVEN_START_LEVEL";
   if (!GetCharParameter("RAVEN_START_LEVEL", levelStart)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_START_LEVEL = ",  levelStart)


   levelStop = -120;
   OpvarString  = "RAVEN_STOP_LEVEL";
   if (!GetCharParameter("RAVEN_STOP_LEVEL", levelStop)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_STOP_LEVEL = ",  levelStop)


   levelStep = 10;
   OpvarString  = "RAVEN_STEP_LEVEL";
   if (!GetCharParameter("RAVEN_STEP_LEVEL", levelStep)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_STEP_LEVEL = ",  levelStep)









   // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
   if (TaskSetupPassed == false) return;

   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;


   //Set to Serial measurement mode
   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

   pDatalogger->useRegistry(localRegistry);
   // Use generic datalogger
   StringS rfTitle = "RAVENVerifySourceLowLevel";
   pDatalogger->DLogTestTitle(rfTitle);

   RAVEN_SourceLowLevelVerify();

   // mark task end time
   EndTaskTimeTrace();
} //DCVTaskExecute




// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENVerifySourceLowLevel::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

   DSP.DeleteAllWaveforms();
   
   // restore cal mode
   pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RAVENVerifySourceLowLevel::UpdateCharParams()         // Used to update Char parameters
{
   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



void RAVENVerifySourceLowLevel::RAVEN_SourceLowLevelVerify()
{
   //dLog Parameters
   FloatS          limitTarget;
   FloatS          limitLow;
   FloatS          limitHigh;
   unsigned        testID;
   StringS         commentString = "";
   int             numDigits = 4;
   PinM            msrPin;
   PinM            srcPin;
   FloatS          RfFreq;
   BoolS           DlogBool;

   FloatS2D plotArray(500, 500);
   FloatS1D levelArray(500);
   int levelIndex;


   if (RavenTrace) cout << "Getting Port List" << endl;
   pCalList = pRAVENCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); // TODO: new MapFFFfunction
   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();

   RF.Initialize();
   TIME.Wait(InitializeDelay);

   //frequency list
   TestFreqPortStructure calStruct = (*calListIter);
   FloatM1D msrFreqsM1D = calStruct.FrequencyList;
   int numFreqs = msrFreqsM1D.GetSize();
   RAVEN_TRACE("numFreqs",  numFreqs)



   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {


      //For looping first pin only (quick cpk)
      //if (calListIter != pCalList->begin()) continue;






      TestFreqPortStructure calStruct = (*calListIter);
      PinML srcPorts = calStruct.Ports;
      PinML msrPorts = calStruct.PairedPort;
      UnsignedS numSrcPorts = srcPorts.GetNumPins();
      srcPin = srcPorts[0];
      msrPin = msrPorts[0];
      IntS portNum = GetChanFromPinM( srcPin ); 

      //only run port from char parameters if not 0
      //cout <<"Selected Port: " << selectedPort  <<  "\tPort Num: " << portNum   <<endl;
      if ((selectedPort != 0) && (selectedPort != portNum)) continue;


      for (int freqIndex = 0; freqIndex  < numFreqs; ++freqIndex)
      {

         FloatS srcFrequency = msrFreqsM1D[SITE_1][freqIndex];

         if (RavenTrace) 
            cout <<"Selected Frequency: " << selectedFrequency  <<  "\tFrequency: " << srcFrequency   <<endl;
         if ((selectedFrequency != 0) && (selectedFrequency != srcFrequency)) continue;



         FloatS1D srcLevelMsrVal = MeasureSourceLowLevels(srcPin, msrPin, srcFrequency, levelStart, levelStop, levelStep);

         //DataLog
         levelIndex = 0;
         for (FloatS level = levelStart; level >= levelStop; level = level - levelStep, levelIndex++)
         {
            levelArray[levelIndex] = level;
            plotArray[freqIndex][levelIndex] = srcLevelMsrVal[levelIndex];

            if (RavenTrace)
                cout <<"Source Frequency: " << srcFrequency   <<"\tSource Level: " << levelArray[levelIndex]  << "\tLevel Error:" <<  srcLevelMsrVal[levelIndex]  <<endl;


            testID =   100000 * int(MATH.Sqrt(level*level)) + int(srcFrequency/1e6) ;
            limitTarget = 0;
            limitLow = -1;
            limitHigh = 1;


            if (level <= -100)
               GetTaskLimits("SourceLowLevel", limitTarget, limitLow, limitHigh, 0.0, -2.0, 2.0);
            else if (level <= -70)
               GetTaskLimits("SourceLowLevel1", limitTarget, limitLow, limitHigh, 0.0, -1.0, 1.0);
            else 
               GetTaskLimits("SourceLowLevel2", limitTarget, limitLow, limitHigh, 0.0, -1.0, 1.0);






            IO.Print(commentString, "Source Level Absolute Error. Port: %d, Freq: %.4e Hz, Level: %.4e dB", portNum ,srcFrequency, level);
            DlogBool &= pDatalogger->DLog(testID, srcPin, plotArray[freqIndex][levelIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits, STDF_RATIO_LINEAR);
            
         } //For LevelIndex
      } //For frequency
      pDatalogger->DLogTestMessage(0, "\n");
      levelArray.Resize(levelIndex);
      plotArray.Resize(numFreqs, levelIndex);
   } //For calListIter

} //RAVEN_AwgVerify()



FloatS1D RAVENVerifySourceLowLevel::MeasureSourceLowLevels(PinML srcPin, PinML msrPin, FloatS srcFrequency, FloatS levelStart, FloatS levelStop, FloatS levelStep)
{
   //Put Function here




   FloatM RefLevel1 = -15;
   FloatM RefLevel2 = -50;
   FloatM RefLevel3 = -75;

   FloatS digSampleRate = 102.4e6;; //4.096e6; //204.8e6;
   IntS digNumSamples = 102400;
   IntS numAverages = 64;
   FloatS  digFilter = 45e6;



   FloatS  msrFilter = 45e6;
   FloatS  LoOffset = 1.101e6;
   IntS loBin = BinNumberReal(LoOffset, digSampleRate,digNumSamples);





   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

   //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);


   FloatS correction1;
   FloatS correction1Rel;
   FloatS correction2;
   FloatS correction3;

   FloatS PSRef;
   FloatM digRef1;
   FloatM digRef2;
   FloatM digRef3;
   FloatM digRef4;
   FloatM digRef5;

   FloatM simVal;
   FloatM powerMeterValM;


   FloatM  msrPower;
   FloatM  simData;



   FloatS1D errorArray(500);
   FloatS1D levelArray(500);

   IntS freqIndex = 0;
   IntS levelIndex = 0;



      RF.DefineSetup("SetupCW1", srcPin, RF_SOURCE_CW);
      RF.DefineSetup("SetupCW1", msrPin, RF_MEASURE);
      RF.ResolveSetup("SetupCW1");
      RF.SelectSetup("SetupCW1");


      PinM srcPinM = srcPin[0];
      PinM msrPinM = msrPin[0];
      IntS portNum = GetChanFromPinM( srcPinM ); 

      RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);

      RF_PERFORMANCE performance = RF_PERFORMANCE_HIGH_LINEARITY; //RF_PERFORMANCE_HIGH_SNR;
      RF.SetSource(srcPin, RefLevel1, srcFrequency, performance);
      TIME.Wait(0.1);
      FloatM srcFrequencyM = srcFrequency;
      RFDIAG.MeasureAutoCalLoadBoardPower(srcPinM, RefLevel1, srcFrequencyM, powerMeterValM, simVal);
      PSRef = powerMeterValM[SITE_1];

      if (RavenTrace)
         std::cout << "Power Sensor measurement. Port: "<< portNum <<"\tFrequency: "<< srcFrequency <<"\tPower Sensor: " <<PSRef  << std::endl;



      //Move to dig
      RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);


      numAverages = 512;
      RF.SetDigitizer(msrPin, digSampleRate, digNumSamples,  numAverages, RF_AVERAGE_UTP);



      RF_RCV_PATH msrPath = RF_RCV_PATH_4; //High
      FloatM msrLevel = RefLevel2;
      RF_MEASURE_MODE msrType = RF_SCALAR;
      FloatS msrLoOffset = LoOffset;
      RF_FILTER_TYPE msrFilterType = RF_FILTER_LOW_PASS;





      RFDIAG.SetMeasureUser(msrPin, msrPath, msrType, msrLevel, srcFrequency, msrLoOffset, msrFilterType, msrFilter, UTL_VOID);
      RF.Prepare();


    RF_PORT_FILTER ifFilter = RF_PORT_FILTER_LP_45MHZ;
    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(msrPin, brick, module);

    FloatS dsaAtten = 26;
    //RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);




    //FloatM1D dsaAttenM1D(1);
    //RFDIAG.SetPortOutputDSA(msrPin, dsaAtten);







      TIME.Wait(0.05);
      RF.StartMeasure(msrPin);
      TIME.Wait(0.05);
      //RF.ReadPower(msrPinM, digRef1, simData);

      FloatM1D dataArray;
      FloatM1D freqArray;
      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef1 = 10.0*MATH.Log(freqArray[loBin]);

      correction1 = PSRef - digRef1[SITE_1];   //Path 1 correction use this for absolute Error down to -120
      correction1Rel = RefLevel1[SITE_1] - digRef1[SITE_1];   //Path 1 correction  use this for relaitive Error -120


      if (RavenTrace)
         std::cout <<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency <<"\tDig Level 1 Path 1: " << digRef1[SITE_1] << "\tCorrection 1: " << correction1 << std::endl;

      
//Power Reference done









      //Set Next Source Level for this path
      RF.SetSource(srcPin, RefLevel2, srcFrequency, performance);
      TIME.Wait(0.1);
      RF.StartMeasure(msrPin);
      TIME.Wait(0.05);
      //RF.ReadPower(msrPinM, digRef2, simData);



      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef2 = 10.0*MATH.Log(freqArray[loBin]);





      digRef2[SITE_1] += correction1;
      if (RavenTrace)
         std::cout<<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency  << "\tDig Level 2 Path 1: " << digRef2[SITE_1] << std::endl;


      //Move to second path same sourve level
      msrPath = RF_RCV_PATH_2;  //Mid
      RFDIAG.SetMeasureUser(msrPin, msrPath, msrType, msrLevel, srcFrequency, msrLoOffset, msrFilterType, msrFilter, UTL_VOID);
      RF.Prepare();
      dsaAtten = 0;
      //RFDIAG.SetPortOutputDSA(msrPin, dsaAtten);
      //RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);
      TIME.Wait(0.05);


      RF.StartMeasure(msrPin);
      TIME.Wait(0.05);
      //RF.ReadPower(msrPinM, digRef3, simData);

      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef3 = 10.0*MATH.Log(freqArray[loBin]);



      correction2 = digRef2[SITE_1] - digRef3[SITE_1];    //for path 2 correction
      if (RavenTrace)
         std::cout<<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency   << "\tDig Level 1 Path 2: " << digRef3[SITE_1] << "\tCorrection 2: " << correction2 << std::endl;









      //Second level Path2
      RF.SetSource(srcPin, RefLevel3, srcFrequency, performance);
      TIME.Wait(0.1);
      RF.StartMeasure(msrPin);
      TIME.Wait(0.05);
      //RF.ReadPower(msrPinM, digRef4, simData);


      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef4 = 10.0*MATH.Log(freqArray[loBin]);




      digRef4[SITE_1] += correction2;
      if (RavenTrace)
         std::cout<<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency   << "\tDig Level 2 Path 2: " << digRef4[SITE_1] << std::endl;


      //Move to Third path
      msrPath = RF_RCV_PATH_1; //Low Level < -65db
      RFDIAG.SetMeasureUser(msrPin, msrPath, msrType, msrLevel, srcFrequency, msrLoOffset, msrFilterType, msrFilter, UTL_VOID);
      RF.Prepare();

      dsaAtten = 0;
      //RFDIAG.SetPortOutputDSA(msrPin, dsaAtten);
      //RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);


      TIME.Wait(0.05);
      RF.StartMeasure(msrPin);
      TIME.Wait(0.05);
      //RF.ReadPower(msrPinM, digRef5, simData);

      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef5 = 10.0*MATH.Log(freqArray[loBin]);



      correction3 = digRef4[SITE_1] - digRef5[SITE_1];    //for path 3 correction
      if (RavenTrace)
         std::cout<<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency   << "\tDig Level 1 Path 3: " << digRef5[SITE_1] << "\tCorrection 3: " << correction3 << std::endl;






      //Sweep the Level
      levelIndex = 0;
      for (FloatS level = levelStart; level >= levelStop; level = level - levelStep, ++levelIndex)
      {



   FloatM RefLevel1 = -15;
   FloatM RefLevel2 = -50;
   FloatM RefLevel3 = -70;



         FloatS msrLevel;
         FloatS correction = 0;
         if (level < RefLevel3[SITE_1])   
         {
            dsaAtten = 0;
            msrPath = RF_RCV_PATH_1; //Low
            correction = correction3;
         } 
         else if (level < RefLevel2[SITE_1])
         {
            dsaAtten = 0;
            msrPath = RF_RCV_PATH_2; //Med
            correction = correction2;
         } 
         else
         {
            dsaAtten = 26;
            msrPath = RF_RCV_PATH_4; //high
            correction = correction1;
         }

         if (level < -90)
            numAverages = 512;
         else if (level < -60)
             numAverages = 128;
         else 
            numAverages = 64;


         msrLevel = 0;





         RF.SetDigitizer(msrPin, digSampleRate, digNumSamples,  numAverages, RF_AVERAGE_UTP);
         RFDIAG.SetMeasureUser(msrPin, msrPath, RF_SCALAR, msrLevel, srcFrequency, LoOffset, RF_FILTER_LOW_PASS, msrFilter, UTL_VOID);
         RF.Prepare();

         //RFDIAG.SetPortOutputDSA(msrPin, dsaAtten);
         //RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);

         RF.SetSource(srcPin, level, srcFrequency, performance);
         TIME.Wait(0.05);

         RF.SendGeneratorCommand(srcPin, ":SOUR:POW:LEV:IMM:AMPL?");
         StringM1D genResp = RF.ReadGeneratorResponse(srcPin);





         RF.StartMeasure(msrPin);
         TIME.Wait(0.05);
         //RF.ReadPower(msrPinM, digRef5, simData);

      RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, UTL_VOID);

      freqArray = MATH.PowerFFT(dataArray);
      digRef5 = 10.0*MATH.Log(freqArray[loBin]);




         FloatS correctedVal = digRef5[SITE_1] + correction;


         levelArray[levelIndex] = level;
         errorArray[levelIndex] = level - correctedVal;





         if (RavenTrace)
            std::cout<<"Port: "<< portNum <<"\tFrequency: "<< srcFrequency   << "\tVerify Level: " << level <<"\tGenerator Level: " <<  CONV.StringToFloat(genResp[SITE_1][0])    << "\tMeasured Level: " <<   digRef5[SITE_1] << "\tCorrection: " << correction << "\tcorrected Dig Reading: " << correctedVal << "\tError: " <<  level - 	correctedVal   <<  std::endl;

      } //for Level


levelArray.Resize(levelIndex);
errorArray.Resize(levelIndex);
return errorArray;

} //MeasureSourceLowLevels




IntS RAVENVerifySourceLowLevel::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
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








UDSTASK_CLASS(RAVENVerifySourceLowLevel)

