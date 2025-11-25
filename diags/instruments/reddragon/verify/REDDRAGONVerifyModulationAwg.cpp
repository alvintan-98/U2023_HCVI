
// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONVerifyModulationAwg.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONVerifyModulationAwg.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DcvDlogControl.h"
#include "reddragon_cal_object.h"
#include "support_lib/rf/rf_math.h"
#include "dev/PinGroupFilter.h"

using namespace DCV;
using namespace LTXC;
using namespace DCVAPI;
using namespace REDDRAGON;

// Used to initialize Task data
void REDDRAGONVerifyModulationAwg::InitParams()
{
  // characterization parameters added here.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   AddCharParameter("SelectedGenOpt",    "0=All, Num=GenOpt", IntS(0));
   AddCharParameter("SelectedAWGFilter", "0=All, Num=AWGFilter", IntS(0));
   AddCharParameter("SelectedFreq",      "0=All, Num=Freq", IntS(0));

   AddCharParameter("REDDRAGON_AWG_PLOT_ENABLE", "Enable Plotting for RF Spectrum", BoolS(false));
   AddCharParameter("REDDRAGON_AWG_PLOT_RESULTS", "Plot Results", BoolS(false));
 
   AddCharParameter("REDDRAGON_AWG_CAL_TONE", "Calibration Tone", FloatS(1e6));
   AddCharParameter("REDDRAGON_AWG_SAMPLERATE", "Awg SampleRate", FloatS(128e6));
   AddCharParameter("REDDRAGON_AWG_NUMSAMPLES", "Number of AWG Samples", IntS(128000));
   AddCharParameter("REDDRAGON_AWG_FILTER", "AWG Filter Frequency", FloatS(100e6));

   /*bool isFound(false);
   //for (auto const &digParam : digParams) 
   for (int i = 0; i<2; i++) 
   {
      DigParams digParam = digParams[i];
      if (GetDigSlots(digParam.hwTypeName).any()) {
         if (isFound)
            throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
         else {
            isFound = true;
            AddCharParameter("REDDRAGON_DIG_SAMPLERATE", "Digitizer Samplerate", FloatS(digParam.awgModDigSettings.ConverterRate));
            AddCharParameter("REDDRAGON_DIG_NUMSAMPLES", "Digitizer Number of samples", UnsignedS(digParam.awgModDigSettings.Samples));
            
            StringS filterTypeString;
            DSP_FILTER_TYPE filterType = REDDRAGON::filterCombos[digParam.awgMod_DigSettings.FilterComboNumber - 1].dspFilterType;
            
            if (filterType == DSP_FILTER_LOW_PASS)
                filterTypeString = "LOWPASS";
            else if (filterType == DSP_FILTER_BYPASS)
                filterTypeString = "BANDPASS";
            else
                filterTypeString = "BYPASS";
            
            AddCharParameter("REDDRAGON_DIG_FILTER_TYPE", "Digitizer Filter Type: BYPASS, LOWPASS, BANDPASS, NOISE, BANDREJECT", filterTypeString);

            calParameters.digDecimationRatio = digParam.awgModDigSettings.DecimationRatio;
         }
      }
   }*/
   
   REDDRAGON::FCDigSettings digSettings = GetAllDigParams().awgMod_DigSettings[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS - 1];
   
   AddCharParameter("REDDRAGON_DIG_SAMPLERATE", "Digitizer Samplerate", FloatS(digSettings.ConverterRate));
   AddCharParameter("REDDRAGON_DIG_NUMSAMPLES", "Digitizer Number of samples", UnsignedS(digSettings.Samples));

   StringS filterTypeString;
   DSP_FILTER_TYPE filterType = REDDRAGON::filterCombos[digSettings.FilterComboNumber - 1].dspFilterType;

   if (filterType == DSP_FILTER_LOW_PASS)
       filterTypeString = "LOWPASS";
   else if (filterType == DSP_FILTER_BANDPASS)
       filterTypeString = "BANDPASS";
   else
       filterTypeString = "BYPASS";

   AddCharParameter("REDDRAGON_DIG_FILTER_TYPE", "Digitizer Filter Type: BYPASS, LOWPASS, BANDPASS, NOISE, BANDREJECT", filterTypeString);

   calParameters.digDecimationRatio = digSettings.DecimationRatio;

   AddCharParameter("REDDRAGON_DIG_NUM_AVERAGES", "Digitizer Number of Averages", UnsignedS(16));
   AddCharParameter("REDDRAGON_DIG_FILTER_TYPE", "Digitizer Filter Type: BYPASS, LOWPASS, BANDPASS, NOISE, BANDREJECT", StringS("BANDPASS"));
   AddCharParameter("REDDRAGON_DIG_FILTER_FREQ", "Digitizer Filter Frequency", FloatS(300e6));

}








// Hardware setup should be done here.
void REDDRAGONVerifyModulationAwg::TaskSetup()
{
   REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::TaskSetup", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::TaskSetup", "EXIT");
      return;
   }

   GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 4)
   GET_CHAR_PARAM_INT( SelectedAWGFilter, 0, 0, 14)
   GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 1000)

   StringS OpvarString  = "REDDRAGON_AWG_PLOT_ENABLE";
   if (!GetCharParameter("REDDRAGON_AWG_PLOT_ENABLE", calParameters.plotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotEnable = ",  calParameters.plotEnable)


   if (!GetCharParameter("REDDRAGON_AWG_PLOT_RESULTS", calParameters.plotResultsBool)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.plotResultsBool)


   OpvarString = "REDDRAGON_AWG_CAL_TONE";
   if (!GetCharParameter(OpvarString, calParameters.awgTone)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_AWG_CAL_TONE = ",  calParameters.awgTone)

   OpvarString = "REDDRAGON_AWG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.awgSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_AWG_SAMPLERATE = ",  calParameters.awgSampleRate)

   OpvarString = "REDDRAGON_AWG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.awgNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_AWG_NUMSAMPLES = ",  calParameters.awgNumSamples)

   OpvarString = "REDDRAGON_AWG_FILTER";
   if (!GetCharParameter(OpvarString, calParameters.awgFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_AWG_FILTER = ",  calParameters.awgFilter)

//Digitizer
   OpvarString = "REDDRAGON_DIG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.digSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_DIG_SAMPLERATE = ",  calParameters.digSampleRate)

   OpvarString = "REDDRAGON_DIG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.digNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_DIG_NUMSAMPLES = ",  calParameters.digNumSamples)


   OpvarString = "REDDRAGON_DIG_NUM_AVERAGES";
   if (!GetCharParameter(OpvarString, calParameters.digNumAverages)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_DIG_NUM_AVERAGES = ",  calParameters.digNumAverages)

   OpvarString = "REDDRAGON_DIG_FILTER_TYPE";
   if (!GetCharParameter(OpvarString, calParameters.hbFilterTypeS)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   if (calParameters.hbFilterTypeS == "BANDPASS") // DIGHB
     calParameters.hbFilterType =  DSP_FILTER_BANDPASS;
   else if (calParameters.hbFilterTypeS == "LOWPASS")
     calParameters.hbFilterType =  DSP_FILTER_LOW_PASS;
   else // WDSP
     calParameters.hbFilterType =  DSP_FILTER_BYPASS;
   REDDRAGON_TRACE("REDDRAGON_DIG_FILTER_TYPE = ",  calParameters.hbFilterTypeS)

   OpvarString = "REDDRAGON_DIG_FILTER_FREQ";
   if (!GetCharParameter(OpvarString, calParameters.hbFilterFreq)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("REDDRAGON_DIG_FILTER_FREQ = ",  calParameters.hbFilterFreq)

   REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::TaskSetup", "EXIT")
}

void REDDRAGONVerifyModulationAwg::DCVTaskExecute()        // Used to execute a Task
{
   REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::DCVTaskExecute", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::DCVTaskExecute", "EXIT");
      TaskPass = false;
      return;
   }


   if (RFDIAG.GetNumAWGs() != 0)
   {

      REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

      // task start time
      StartTaskTimeTrace();

      //Set to Serial measurement mode
      PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
      pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

      pDatalogger->useRegistry(localRegistry);
      // Use generic datalogger
      StringS rfTitle = "REDDRAGONVerifyModulationAwg";
      pDatalogger->DLogTestTitle(rfTitle);

      REDDRAGON_AwgVerify();



   }
   // mark task end time
   EndTaskTimeTrace();
   REDDRAGON_TRACE("REDDRAGONVerifyModulationAwg::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyModulationAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

   // restore cal mode
   pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void REDDRAGONVerifyModulationAwg::UpdateCharParams()         // Used to update Char parameters
{
   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}












void REDDRAGONVerifyModulationAwg::REDDRAGON_AwgVerify()
{
   FloatS          limitTarget;
   FloatS          limitLow;
   FloatS          limitHigh;
   unsigned        testID;
   StringS         commentString = "";
   int             numDigits = 4;
   PinM            msrPin;
   PinM            srcPin;
   FloatS          RfFreq;
   BoolS           DlogBool = true;

   //for FFT Plots
   FloatS1D        plotArray;

   //For results Plots
   FloatS2D        carrierArray;
   FloatS2D        imageArray;
   FloatS2D        levelArray;
   StringS1D       plotLables;

   REDDRAGON_TRACE_COUT  << "Getting Port List" << endl;
   pCalList = pREDDRAGONCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);


   //SPR178645 many ways to do this
   if (pCalList->size() < 1) return;

   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();

   RF.Initialize(RF_INITIALIZE_PARTIAL);
   TIME.Wait(InitializeDelay);

   //frequency list
   TestFreqPortStructure calStruct = (*calListIter);
   FloatM1D msrFreqsM1D = calStruct.FrequencyList;
   int numFreqs = msrFreqsM1D.GetSize();
   REDDRAGON_TRACE("numFreqs",  numFreqs)

      int numPlots = 4;
   carrierArray.Resize(numPlots, numFreqs);
   imageArray.Resize(numPlots, numFreqs);
   levelArray.Resize(numPlots, numFreqs);
   plotLables.Resize(numPlots);
   plotLables[0] = "Frequency";
   plotLables[1] = "10 Mhz AWG  Filter";
   plotLables[2] = "50 Mhz AWG  Filter";
   plotLables[3] = "100 Mhz AWG  Filter";


   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_BUT_MOD);

   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {

      TestFreqPortStructure calStruct = (*calListIter);

//**************** this limits testing to 1 port which should be ok   *************
      if (calListIter != pCalList->begin()) continue;
//***************************** ***************************************************


      PinML   srcPorts = calStruct.Ports;
      UnsignedS numMsrPorts = srcPorts.GetNumPins();
      srcPin = srcPorts[0];
      PinML srcPinMl = srcPin;
      
      int portNum = GetChanFromPinM(srcPin);
      if (!isPortSelected(portNum)) {
          cout << "Source Port " << portNum << " not selected, skipping." << endl;
          continue;
      }

      PinML msrPorts;
      msrPorts = calStruct.PairedPort;
      msrPin = msrPorts[0];

      for (calParameters.generatorOption = 1; calParameters.generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++calParameters.generatorOption)
      {

          // skip non-selected ports
          bool isSelectedGenOpt = ( SelectedGenOpt==calParameters.generatorOption );
          if( SelectedGenOpt!=0  &&  !isSelectedGenOpt )
          {
              cout << "Skipping Non-slected GenOpt " << calParameters.generatorOption << endl;
              continue;
          }

         calParameters.awgType = 1;
         for (calParameters.awgType = 1; calParameters.awgType <= 2; ++calParameters.awgType)
         {

            FloatS1D awgFilterArray(1);
            if (calParameters.awgType  == 2)
            {
               awgFilterArray[0] = 540e6;
            } else //AwgHsb
            {
               awgFilterArray.Resize(3);
               awgFilterArray[0] = 10e6;
               awgFilterArray[1] = 50e6;
               awgFilterArray[2] = 100e6;
            }


            //external AWG
            if (calParameters.awgType == 1) RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT, calParameters.generatorOption);
            else RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);

            RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);

            REDDRAGON_TRACE_COUT  << "Resolve Setup." << endl;
            RF.ResolveSetup("AWG_Setup");

            if (RFDIAG.GetSetupResolved() == false)
            {
               continue;
            }
            
            for (int awgFilterIndex = 0; awgFilterIndex < awgFilterArray.GetSize(); awgFilterIndex++)
            {
               calParameters.awgFilter = awgFilterArray[awgFilterIndex];
               REDDRAGON_TRACE_COUT  << "Awg filter: " << calParameters.awgFilter  << endl;

               // skip non-selected ports
               bool isSelectedAWGFilter = ( SelectedAWGFilter==awgFilterIndex+1 );
               if( SelectedAWGFilter!=0  &&  !isSelectedAWGFilter )
               {
                  cout << "Skipping Non-slected AWG Filter " << awgFilterIndex+1 << endl;
                  continue;
               }

               for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
               {
                  RfFreq = msrFreqsM1D[SITE_1][freqIndex];
                  REDDRAGON_TRACE("Inside Freq Loop: ", RfFreq)

                  // Skip non-selected frequencies
                  bool isSelectedFreq = (SelectedFreq==freqIndex+1);
                  if( SelectedFreq!=0 && !isSelectedFreq)
                  {
                     cout << "Skipping Freq " << (freqIndex+1) << endl;
                     continue; 
                  }
                  if(RfFreq < REDDRAGON_MIN_MODULATION_FREQ)
                  {
                    REDDRAGON_TRACE_COUT << "Skipping frequencies below min supportted modulation ferquency" << endl;
                    continue;
                  }
                  if((REDDRAGONBase::IsDIGHB) && (RfFreq < REDDRAGON_DIGHB_MIN_FC8_FREQ)) 
                  {
                    REDDRAGON_TRACE_COUT << "Skipping frequencies below 600MHz for AWG Modulation when using DIGHB" << endl;
                    continue;
                  }

                  Updatefiltercombo_Mod(RfFreq);
                  GetSrcMsrParameters(RfFreq);

                  REDDRAGON_TRACE_COUT  << "RFFReq: " <<  RfFreq  << "\tPath: " <<   calParameters.sourcePath    << "\tSource Level: " <<  calParameters.sourceLevel   << "\tMeasure Level: " << calParameters.msrLevel << endl;

                  FloatS1D  verifyValues(4, 0);
                  verifyValues = REDDRAGON_AWGTest(srcPin, msrPin, RfFreq, calParameters);

                  //retrieve Verify results
                  FloatS refPower = verifyValues[0];
                  FloatS lsbPower = verifyValues[1];
                  FloatS carrierPower = verifyValues[2];
                  FloatS usbPower = verifyValues[3];

                  // calculate
                  FloatS carrierSupression = -(usbPower - carrierPower);
                  FloatS imageSupression = -(usbPower - lsbPower);
                  FloatS levelError = refPower - usbPower;

                  // simulate
                  IF_SIM carrierSupression = -50;
                  IF_SIM imageSupression = -50;
                  IF_SIM levelError = 0.0;


                  //set plot data
                  carrierArray[0][freqIndex] = RfFreq;
                  imageArray[0][freqIndex] = RfFreq;
                  levelArray[0][freqIndex] = RfFreq;
                  carrierArray[awgFilterIndex + 1][freqIndex] = carrierSupression;
                  imageArray[awgFilterIndex + 1][freqIndex] = imageSupression;
                  levelArray[awgFilterIndex + 1][freqIndex] = levelError;

                  //--------
                  // datalog and save data
                  //--------

                  // levelError
                  UnsignedS portNum = GetChanFromPinM(srcPin);
                  testID =  10000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.awgTone / 1e6);
                  GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                  IO.Print(commentString, "AWG Mod Vrf USB Level Error:          Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, AWG Type: %d", portNum, calParameters.generatorOption, FloatS(RfFreq), calParameters.awgTone, (IntS)(awgFilterIndex+1), (IntS)calParameters.awgType);
                  if (RfFreq > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                  {
                    limitTarget  = TR_NO_FLOAT;
                    limitLow = TR_NO_FLOAT;
                    limitHigh = TR_NO_FLOAT;
                  }   
                  DlogBool &= pDatalogger->DLog(testID, srcPin, levelError,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                  testID = 20000000   +   1000000 * (awgFilterIndex + 1) +  int(RfFreq / 1e5) + int(calParameters.awgTone / 1e6);
                  GetTaskLimits("AWG_Carrier_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                  IO.Print(commentString, "AWG Mod Vrf Carrier Suppression:      Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, AWG Type: %d", portNum, calParameters.generatorOption, FloatS(RfFreq), calParameters.awgTone, (IntS)(awgFilterIndex+1), (IntS)calParameters.awgType);

                  // carrierSupression - disable STDF
                  DcvDlogControl::SetStdfEnable(false);
                  if (RfFreq > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                  {
                    limitTarget  = TR_NO_FLOAT;
                    limitLow = TR_NO_FLOAT;
                    limitHigh = TR_NO_FLOAT;
                  }                   
                  DlogBool &= pDatalogger->DLog(testID, srcPin, carrierSupression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                  // carrierSupression - enable STDF
                  DcvDlogControl::SetStdfEnable(true);
                  IO.Print(commentString, "AWG Mod Vrf Carrier Suppression STDF: Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, AWG Type: %d", portNum, calParameters.generatorOption, FloatS(RfFreq), calParameters.awgTone, (IntS)(awgFilterIndex+1), (IntS)calParameters.awgType);
                  // DlogBool &= pDatalogger->DLog(testID, srcPin, carrierSupressionStdf,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);


                  testID = 30000000   +   1000000 * (awgFilterIndex + 1) +  int(RfFreq / 1e5) + int(calParameters.awgTone / 1e6);
                  GetTaskLimits("AWG_LSB_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                  IO.Print(commentString, "AWG Mod Vrf ImageSupression:          Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, AWG Type: %d", portNum, calParameters.generatorOption,  FloatS(RfFreq), calParameters.awgTone, (IntS)(awgFilterIndex+1), (IntS)calParameters.awgType);

                  // imageSupression - disable STDF - TODO reenable when Modultor issues are gone
                  DcvDlogControl::SetStdfEnable(false);
                  if (RfFreq > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                  {
                    limitTarget  = TR_NO_FLOAT;
                    limitLow = TR_NO_FLOAT;
                    limitHigh = TR_NO_FLOAT;
                  }                   
                  DlogBool &= pDatalogger->DLog(testID, srcPin, imageSupression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                  // imageSupression - enable STDF
                  DcvDlogControl::SetStdfEnable(true);
                  IO.Print(commentString, "AWG Mod Vrf ImageSupression STDF:     Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, AWG Type: %d", portNum, calParameters.generatorOption, FloatS(RfFreq), calParameters.awgTone, (IntS)(awgFilterIndex+1), (IntS)calParameters.awgType);
                  //  DlogBool &= pDatalogger->DLog(testID, srcPin, lSBSupressionStdf,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                  pDatalogger->DLogTestMessage(0, "\n");
               } //For Carrier Index
            } //For AWG Filter

            //-----
            // Plot
            //-----

            if (calParameters.plotResultsBool)
            {
               StringS testerName = getenv("LTX_TESTER");
               plotInfo.xLabel = "Frequency";
               plotInfo.yLabel = "dBm";
               plotInfo.plotLimitString = "set yrange [-100:0];";

               plotInfo.name = testerName + ".Reddragon_Modulation_Verify.CarrierSuppression_Tone" + CONV.FloatToString(calParameters.awgTone) + "_Gen_Option_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, carrierArray, plotLables);

               plotInfo.name = testerName + ".ReddragonModulationVerify.ImageSuppression_Tone." + CONV.FloatToString(calParameters.awgTone) + "_Gen_Option_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, imageArray, plotLables);

               plotInfo.plotLimitString = "set yrange [-1:1];";
               plotInfo.name = testerName + ".ReddragonModulationVerify.LevelError_Tone." + CONV.FloatToString(calParameters.awgTone) + "_Gen_Option_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, levelArray, plotLables);
            } //If plot Enable
         } //For awgType
      } //for generator option
   } //For calListIter

   // All generators are tested using the first brick only. That means that the datalog shows "untested" for the second brick.
   // To prevent confusion, copy the test result to the other bricks.
   for( int brickNum = 1; brickNum <= 2; ++brickNum )
   {
      IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
      if (slotNum < 0)
         continue;
      if (DlogBool && TaskPass)
         pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
      else
         pDatalogger->DLogFailMessage((int)slotNum, 0, 0, "", "");
   }
}


FloatS1D  REDDRAGONVerifyModulationAwg::REDDRAGON_AWGTest(PinM srcPin, PinM msrPin, FloatS RfFreq,  structCalParameters calParameters)
{

   BoolS overRange;
   FloatS bestIter;
   FloatS errorVal;
   FloatS bestError(100);
   StringS plotText;
   IntS noImproveCount = 0;
   FloatM1D freqArray(calParameters.digNumSamples / 2 + 1);
   FloatM1D simData(calParameters.digNumSamples / 2 + 1);

   FloatS LOoffset(calParameters.loOffset);
   if (RfFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
        LOoffset*=-1;

   int usbBin = BinNumberReal(LOoffset + calParameters.awgTone, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int carrierBin = BinNumberReal(LOoffset, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int lsbBin = BinNumberReal(LOoffset - calParameters.awgTone, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int refBin = carrierBin;


   RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU_10DB; //RF_AUTOCAL_THRU;


   //Connect loadboard and get the Loadboard calfactors
   REDDRAGON_TRACE_COUT  << "Connecting Autocal Loadboard. srcPin:  " << srcPin   << "\tmsrPort: " <<  msrPin << endl;
   IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, autocalConnect);

   FloatM1D LB_CalFactors(13);
   FloatM1D LBSimData(13, 0.1); // in sim ReadAutoCalLoadBoardFactors returns cal factors values of 0.0
   RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, autocalConnect, RfFreq, LB_CalFactors, LBSimData);
   FloatS carrierLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));

   RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, autocalConnect, RfFreq + calParameters.awgTone, LB_CalFactors, LBSimData);
   FloatS usbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));

   RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, autocalConnect, RfFreq - calParameters.awgTone, LB_CalFactors, LBSimData);
   FloatS lsbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));
   REDDRAGON_TRACE_COUT  << "LSB LB Loss: " << lsbLBLoss  << "\tCarrier LB Loss: " << carrierLBLoss  << "\tUSB LB Loss: " << usbLBLoss << endl;
   //End connect loadboard and get the Loadboard calfactors





//**********************************************************************************
//*****************************    Reference  Measurement   *******************************
//**********************************************************************************
   REDDRAGON_TRACE_COUT  << "DefineSetup. AWG_Setup_CW  srcPorts: " <<  srcPin  <<  "\tGenerator Option: " << calParameters.generatorOption      << endl;
   RFDIAG.DefineSetup("AWG_Setup_CW", srcPin, RF_SOURCE_CW, RF_GEN_PER_PORT, calParameters.generatorOption);

   REDDRAGON_TRACE_COUT  << "DefineSetup. AWG_Setup_CW  msrPorts: " <<  msrPin    << endl;
   RF.DefineSetup("AWG_Setup_CW", msrPin, RF_MEASURE);

   REDDRAGON_TRACE_COUT  << "Resolve Setup. AWG_Setup_CW" << endl;
   RF.ResolveSetup("AWG_Setup_CW");

   if (RFDIAG.GetSetupResolved() == false)
   {
      cout << "Resolve Failed. Port: " << srcPin  << "\tGenerator Option: " << calParameters.generatorOption   << endl;
   }

//TODO
   FloatS  usbFrequency = RfFreq;
   
   REDDRAGON_TRACE_COUT  << "SelectSetup: AWG_Setup_CW." << endl;
   RF.SelectSetup("AWG_Setup_CW");

   REDDRAGON_TRACE_COUT  << "Set Source. Level: " << calParameters.sourceLevel << "\tusbFrequencyq: " << usbFrequency << endl;
   //RF.SetSource(srcPin, calParameters.sourceLevel, usbFrequency);

   RFDIAG.SetSource(srcPin, calParameters.sourcePath, calParameters.sourceLevel, usbFrequency);


   REDDRAGON_TRACE_COUT  << "SetDigitizer. msrPin: " <<  msrPin << endl;
   RF.SetDigitizer(msrPin, calParameters.digSampleRate, calParameters.digDecimationRatio, calParameters.digNumSamples, calParameters.hbFilterType, calParameters.hbFilterFreq, RFPrecisionS(RF_HIGH_PRECISION), calParameters.digNumAverages, RFAverageModeS(RF_AVERAGE_UTP), UnsignedS(1), BoolS(false), BoolS(false), BoolS(false));

   REDDRAGON_TRACE_COUT  << "SetMeasureUser. msrPin: " <<  msrPin << endl;
   RFDIAG.SetMeasureUser(msrPin, calParameters.msrPath, RF_INCIDENT, calParameters.msrLevel, usbFrequency, calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);


   REDDRAGON_TRACE_COUT  << "RF.Prepare();"  << endl;
   RF.Prepare();
   TIME.Wait(0.03); //Give source and measure setups time to settle




   REDDRAGON_TRACE_COUT  << "Start Measure" << endl;
   RF.StartMeasure(msrPin);

   REDDRAGON_TRACE_COUT  << "ReadFrequencyDomain. Pin: " <<  msrPin << endl;
   RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);

   REDDRAGON_TRACE_COUT  << "Check OverRange. Pin: " <<  msrPin << endl;
   overRange = CheckOverRange(msrPin);
   // doesn't matter if we clip above 8.5Ghz (we don't clip, but if we do for some reason don't fail above 8.5GHz)
   if (overRange && !(RfFreq > REDDRAGON_MAX_FREQUENCY_SPEC)) 
        TaskPass &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Digitizer Over Range.", "");

   FloatS refPower = freqArray[SITE_1][refBin];
   REDDRAGON_TRACE_COUT  << "Ref Freq: " << usbFrequency << "\tRef Power: " << refPower << endl;


   RF.DeleteSetup("AWG_Setup_CW");

   if (calParameters.plotEnable)
   {
      StringS plotName = " Reddragon AWG Cal.Reference Measurement. RFFreq: " + CONV.FloatToString(usbFrequency);
      plotData(freqArray, calParameters.digSampleRate/calParameters.digDecimationRatio, plotName);
   }

//**********************************************************************************
//*************************    End Reference Measurement    ************************
//**********************************************************************************
   PinML srcPinMl = srcPin;
   REDDRAGON_TRACE_COUT  << "Defining Setup. srcPin: " <<  srcPin    << "\t Msr Pin: " << msrPin   << "\tGenerator Option: " << calParameters.generatorOption   << endl;
   //RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT, calParameters.generatorOption);


   //external AWG
   if (calParameters.awgType == 1) RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT, calParameters.generatorOption);
   else RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);


   RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);

   REDDRAGON_TRACE_COUT  << "Resolve Setup." << endl;
   RF.ResolveSetup("AWG_Setup");

   if (RFDIAG.GetSetupResolved() == false)
   {
      cout << "Resolve Failed. Port: " << srcPin  << "\tGenerator Option: " << calParameters.generatorOption  << endl;
   }

   REDDRAGON_TRACE_COUT  << "Select Setup." << endl;
   RF.SelectSetup("AWG_Setup");


   RF_TONE rfToneMode =  RF_TONE_1;


   REDDRAGON_TRACE_COUT  << "DisconnectAWG" << endl;
   RF.DisconnectAWG(srcPinMl, RF_MODULATION_I_Q, rfToneMode);


//***********************     Create Waveform    ****************************
   FloatS1D iat = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.awgTone, MATH.Rad(0.0));
   FloatS1D qat = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.awgTone, MATH.Rad(90.0));
   NormalizeToRss(iat, qat);
   FloatM1D iatM1D(iat);
   FloatM1D qatM1D(qat);
   REDDRAGON_TRACE_COUT  << "Tone: " << calParameters.awgTone << "\tI WaveForm max: " << MATH.Max(iatM1D) << "\tI WaveForm min: " << MATH.Min(iatM1D) << "\tQ WaveForm max: " << MATH.Max(qatM1D) << "\tQ WaveForm min: " << MATH.Min(qatM1D) << endl;
//***********************   End Create Waveform    **************************



//***************************************************************************
//****************     Setup For the Iteration Loop    **********************
//***************************************************************************
   REDDRAGON_TRACE_COUT  << "Setup The Measure." << endl;
   RFDIAG.SetMeasureUser(msrPin, calParameters.msrPath, RF_INCIDENT, calParameters.msrLevel, RfFreq, calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);

   RF.SetDigitizer(msrPin, calParameters.digSampleRate, calParameters.digDecimationRatio, calParameters.digNumSamples, calParameters.hbFilterType, calParameters.hbFilterFreq, RFPrecisionS(RF_HIGH_PRECISION), calParameters.digNumAverages, RFAverageModeS(RF_AVERAGE_UTP), UnsignedS(1), BoolS(false), BoolS(false), BoolS(false));
   RF.EnableModulation(srcPinMl);

   REDDRAGON_TRACE_COUT  << "Define Waveform." << "Sample rate: " << calParameters.awgSampleRate   << "\tFilter: " << calParameters.awgFilter << endl;
   RF.DefineWaveform("WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);

   REDDRAGON_TRACE_COUT  << "Load Waveform." << endl;
   RF.LoadWaveform("WaveForm", iatM1D, qatM1D, RFToneS(rfToneMode));

   REDDRAGON_TRACE_COUT  << "Select WaveForm " << endl;
   RF.SelectWaveform("WaveForm", srcPinMl, RF_MODULATION_I_Q, rfToneMode);

   REDDRAGON_TRACE_COUT  << "Set Source." << endl;
   RFDIAG.SetSource(srcPin, calParameters.sourcePath, calParameters.sourceLevel, RfFreq);

   RF.StopAWG(srcPinMl, RF_MODULATION_I_Q);

   REDDRAGON_TRACE_COUT  << "Connect AWG." << endl;

   RF.ConnectAWG(srcPinMl, RF_MODULATION_I_Q, rfToneMode);

   //TODO This is FU
   //Set The AWG Gains to a known Value(Take the KS out on composition mode where analog and digital gain are used together
   RF.SetAWGGain(srcPinMl, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
   RF.SetAWGGain(srcPinMl, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);

   REDDRAGON_TRACE_COUT  << "Prepare." << endl;
   RF.Prepare();

//******************************************************************************
//****************   End  Setup For the Iteration Loop    **********************
//******************************************************************************




//******************************************************************************
//****************           Get and Set Calfactors             ****************
//******************************************************************************

   /*
   RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)14;
//cout <<"CalFactor ENUM. RF_CALIBRATION_COEFFICIENT_TYPE: " <<  (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_AWG_MODULATION<<"\tREDDRAGON_AWG_MODULATION:" << REDDRAGON_AWG_MODULATION << endl;
   int portNum = GetChanFromPinM(srcPin);
   int filterIndex;
   if (calParameters.awgFilter <= 10e6) filterIndex = 1;
   else if (calParameters.awgFilter <= 50e6) filterIndex = 2;
   else filterIndex = 3;
   RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(srcPin);
   REDDRAGON_TRACE_COUT  << "RD Mod Verify. Getting mod CalFactos." << "Port: " <<  portNum << "\t Generator Option: " << (UnsignedS)generatorID[SITE_1][0]<< "\tFiler Index: " << filterIndex <<"\tRF Freq: " <<RfFreq <<endl;
   double  *modCalFactors = pREDDRAGONCalObj->Get(factorTypeS,  portNum, (UnsignedS)generatorID[SITE_1][0], filterIndex, 0, 0, 0, 0, 0,  RfFreq);
   cout << "I Offset: " << modCalFactors[1] <<  "\tQ Offset: " << modCalFactors[2] << "\tIGain: " << modCalFactors[3] << "\tQGain: " << modCalFactors[4] << endl;
   //Set the calfactors
   RF.SetAWGCommonModeOffset(srcPin, modCalFactors[1], RF_MODULATION_I);
   RF.SetAWGCommonModeOffset(srcPin, modCalFactors[2], RF_MODULATION_Q); 
   RF.SetAWGGain(srcPin, modCalFactors[3], DSP_ANALOG_GAIN, RF_MODULATION_I);   
   RF.SetAWGGain(srcPin, modCalFactors[4], DSP_ANALOG_GAIN, RF_MODULATION_Q);
*/
//******************************************************************************

   if (ReddragonTrace) DumpModCalParameters();

   REDDRAGON_TRACE_COUT  << plotText << ". Start AWG " << endl;
   RF.StartAWG(srcPinMl, RF_MODULATION_I_Q);
   TIME.Wait(0.1); //TODO is this optimised

   REDDRAGON_TRACE_COUT  <<  plotText << ". Start Measure" << endl;
   RF.StartMeasure(msrPin);
   RF.Wait(msrPin);

   REDDRAGON_TRACE_COUT  << plotText << ". ReadFrequencyDomain. msrPin: " <<  msrPin << endl;
   RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
   overRange = CheckOverRange(msrPin);
   // if (overRange) TaskPass &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot( (RF_BRICK)1), 0, 0, "FAILED: Digitizer Over Range.", "");


//TODO Get Modulation SRC CW  Calfactors and the Modulation Msr CW Calfactors and apply to the Bins here
   FloatS upperSBPower = freqArray[SITE_1][usbBin] - usbLBLoss;
   FloatS carrierSBPower = freqArray[SITE_1][carrierBin] - carrierLBLoss;
   FloatS lowerSBPower = freqArray[SITE_1][lsbBin] - lsbLBLoss;
   FloatS refPowerCal = refPower - carrierLBLoss;    //TODO do I really need this should be the same as carrier Power
   REDDRAGON_TRACE_COUT  << plotText << ". Ref Power: " << refPowerCal  << "\tLower Sideband Power: " << lowerSBPower << "\tCarrier Power: " << carrierSBPower << "\tUpper Sideband Power: " << upperSBPower  << endl;

   FloatS1D retVal(4, 0);
   retVal[0] = refPowerCal;
   retVal[1] = lowerSBPower;
   retVal[2] = carrierSBPower;
   retVal[3] = upperSBPower;

   REDDRAGON_TRACE_COUT  << "Cal Type: " << plotText << "\tTone: " << calParameters.awgTone  << "\tBest iter Value: " << bestIter << " \tBest Supression: " << bestError   << endl;
//******************************************************************************
//**************         End of     Iteration Loop        **********************
//******************************************************************************

   //Plot Captured data
   if (calParameters.plotEnable)
   {
      StringS plotName = " Reddragon AWG Cal Test. " + plotText + ". Power FFT. RFFreq: " + CONV.FloatToString(RfFreq) + ". Tone: " + CONV.FloatToString(calParameters.awgTone);
      plotData(freqArray, calParameters.digSampleRate/calParameters.digDecimationRatio, plotName);
   }


   REDDRAGON_TRACE_COUT  << "Iterator Clean up " << endl;
   //Cleanup
   RF.StopAWG(srcPin, RF_MODULATION_I_Q);
   RF.DisableModulation(srcPin);
   RF.DisconnectAWG(srcPin);
   RF.DeleteSetup("AWG_Setup");
   REDDRAGON_TRACE_COUT  << "Returning results " << retVal << endl;

   return (retVal);
} //REDDRAGON_AWGTest










/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void REDDRAGONVerifyModulationAwg::plotData(FloatM1D freqArray, FloatS digSampleRate,  StringS  plotName)
{
   GNUPlotSV   plotSV("RedDragon AWG Cal");
   FloatS2D plotArray(2, freqArray.GetSize());
   plotArray[0][0] = 0.0;
   plotArray[1][0] = freqArray[SITE_1][0];

   for (int x = 1; x < freqArray.GetSize(); ++x)
   {
      plotArray[0][x] =  plotArray[0][x - 1] + digSampleRate / (2 * (freqArray.GetSize() - 1));   //col 0 always x axis data ie frequency
      plotArray[1][x] = freqArray[SITE_1][x];
      //cout<<"Plot Arry Freq : " << plotArray[0][x]    <<   "\tValues:" << plotArray[1][x] <<endl;
   }

   plotName = getenv("LTX_TESTER") + plotName;
   StringS1D plotArrayLables(2);
   plotArrayLables[0] = "Frequency";
   plotArrayLables[1] = "dBm";
   plotSV.SetXLabel("Frequency");    //TODO Do I need this if I have set plotArrayLables
   plotSV.SetYLabel("dBm");          //TODO Do I need this if I have set plotArrayLables

   plotSV.SetTitle(plotName);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data





void REDDRAGONVerifyModulationAwg::NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array)
{
   FloatS peak;
   peak = MATH.Max(MATH.Sqrt((I_Array * I_Array) + (Q_Array * Q_Array)));
   I_Array = I_Array / peak;
   Q_Array = Q_Array / peak;

}





UDSTASK_CLASS(REDDRAGONVerifyModulationAwg)

