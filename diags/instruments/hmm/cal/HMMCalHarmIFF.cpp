// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCalHarmIFF.cpp
// Description: HMM DCV source file
//

#include "HMMCalHarmIFF.h"
#include "HMMCalHarmTestIDRegistry.h"      // for localRegistry[]

#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace DCV;
using namespace LTXC::Xseries;

// This method is where parameters are initialized.
void HMMCalHarmIFF::InitParams()
{
   HMM_TRACE_BEGIN("InitParams")
   AddCharParameter("SELECTED_PORT", "Select Port. 0 = All Ports", IntS(0));
   AddCharParameter("SELECTED_FILTER", "Select Filter. 0 = All Filters", IntS(0));
   AddCharParameter("SELECTED_DSA_VALUE", "Select DSA Value(0..-32). 1 = Use Default Value", FloatS(1.0));
   AddCharParameter("NUMBER_OF_TEST_FREQUENCIES", "Select DSA Value. 128 = Use Default Value", IntS(128));
   AddCharParameter("ENABLE_DETECTOR_CALIBRATION", "Calibrate IF Detector", BoolS(false));
   AddCharParameter("PLOT_CALIBRATION_FACTORS", "Plot Cal Factors", BoolS(false));
   AddCharParameter("PLOT_FREQUENCY_DOMAIN", "Plot the Frequency Domain at Selected Frequency", BoolS(false));
   AddCharParameter("PLOT_TIME_DOMAIN", "Plot the Time Domain at Selected Frequency", BoolS(false));
   AddCharParameter("IF_FREQUENCY_FOR_PLOTS", "Selected Frequency", FloatS(1101000));

   HMM_TRACE_END("InitParams")
}


void HMMCalHarmIFF::TaskSetup()
{
   HMM_TRACE_BEGIN("TaskSetup")

   RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

   // Get TaskParameters, CharParameters and Opvars here
   selectedPort = 0;
   StringS OpvarString = "SELECTED_PORT";
   if (!GetCharParameter(OpvarString, selectedPort)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) selectedPort = GetInt_OpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< selectedPort << endl;
   HMM_TRACE(OpvarString, selectedPort)

   selectedFilter = 0;
   OpvarString = "SELECTED_FILTER";
   if (!GetCharParameter(OpvarString, selectedFilter)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) selectedFilter = GetInt_OpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< selectedFilter << endl;
   HMM_TRACE(OpvarString, selectedFilter)

   selectedDSAValue = 0.0;
   OpvarString = "SELECTED_DSA_VALUE";
   if (!GetCharParameter(OpvarString, selectedDSAValue)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) selectedDSAValue = GetFloatOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< selectedDSAValue << endl;
   HMM_TRACE(OpvarString, selectedDSAValue)

   numberOfTestFrequencies = 128;
   OpvarString = "NUMBER_OF_TEST_FREQUENCIES";
   if (!GetCharParameter(OpvarString, numberOfTestFrequencies)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) numberOfTestFrequencies = GetInt_OpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< numberOfTestFrequencies << endl;
   HMM_TRACE(OpvarString, numberOfTestFrequencies)


   bEnableDetectorCal = false;
   OpvarString = "ENABLE_DETECTOR_CALIBRATION";
   if (!GetCharParameter(OpvarString, bEnableDetectorCal)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bEnableDetectorCal = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString<<  " = " << bEnableDetectorCal << endl;
   HMM_TRACE(OpvarString, bEnableDetectorCal)


   bPlotCalData = false;
   OpvarString = "PLOT_CALIBRATION_FACTORS";
   if (!GetCharParameter(OpvarString, bPlotCalData)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotCalData = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString<<  " = " << bPlotCalData << endl;
   HMM_TRACE(OpvarString, bPlotCalData)



   bPlotFrequencyDoamin = false;
   OpvarString = "PLOT_FREQUENCY_DOMAIN";
   if (!GetCharParameter(OpvarString, bPlotFrequencyDoamin)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotFrequencyDoamin = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString<<  " = " << bPlotFrequencyDoamin << endl;
   HMM_TRACE(OpvarString, bPlotFrequencyDoamin)


   bPlotTimeDoamin = false;
   OpvarString = "PLOT_TIME_DOMAIN";
   if (!GetCharParameter(OpvarString, bPlotTimeDoamin)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotTimeDoamin = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString<<  " = " << bPlotTimeDoamin << endl;
   HMM_TRACE(OpvarString, bPlotTimeDoamin)


   plotFrequencyValue = 1e6;
   OpvarString = "IF_FREQUENCY_FOR_PLOTS";
   if (!GetCharParameter(OpvarString, plotFrequencyValue)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) plotFrequencyValue = GetFloatOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< plotFrequencyValue << endl;
   HMM_TRACE(OpvarString, plotFrequencyValue)

   HMM_TRACE_END("TaskSetup")
}

void HMMCalHarmIFF::DCVTaskExecute()
{

   int startFilter;
   int stopFilter;
   int filterIndex;

   const PinM TemperaturePin = "Slot228_RF_1";

   FloatS1D frequencyList;
   UnsignedS numOfFreqs;
   FloatS testFrequency;
   StringS1D filterNames(4);
 

   FloatS srcLevel = -10.0;
   const FloatS measureTestLevel = 0.0;
   FloatS refDsaValue = 12.0;
   FloatM measureValue;
   FloatM refValue=0;
   FloatS calValue;
   const FloatM simValue(0.0);
   FloatS limitTarget;
   FloatS lowLimit;
   FloatS highLimit;
   StringS limitName;
   StringS refLimitName;
   IntS testID;
   int temperatureTestID = 0;

//Plotting

   FloatM1D timeDomainData;
   FloatM1D simTimeDomain(4096);
   StringS plotTitle;
   IntS plotIndex = 0;
   FloatS2D plotArray(52, 1000);
   StringS1D plotLablesArray(52);
   FloatS2D limitArray(2, 1000);
   IntS maxFreqIndex = 0.0;
   const IntS measureAverages = 16;



   filterNames[0] = "None";
   filterNames[1] = "50Mhz Filter";
   filterNames[2] = "200Mhz Filter";
   filterNames[3] = "BYPASS Filter";



   const struct monitors
   {
          RFHmmMonitorS monitorEnum;    
          StringS       nameStr;
          StringS       limitStr;
   }
   monitors [] =
   {
          { RF_HMM_CH1_TEMP, "CH1_TEMP", "HMMCkTemperature_Channel" },
          { RF_HMM_CH2_TEMP, "CH2_TEMP", "HMMCkTemperature_Channel" },
          { RF_HMM_LNA_TEMP, "LNA_TEMP", "HMMCkTemperature_LNA"     },
   };



   const std::string digType(getDigType());

   HMM_TRACE_BEGIN("DCVTaskExecute")
   if (TaskSetupPass == false) return;


   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   HMM_TRACE_STR("load Engineering Mode")
   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
   HMM_TRACE_STR("Use Nominal cal Factors")
   IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
   IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

   // Use generic datalogger
   pDatalogger->useRegistry(localRegistry);
   pDatalogger->DLogTestTitle("HMMCalHarmIFF");
   pDatalogger->DLogTestMessage(1, "SERIAL" );  
   pDatalogger->DLogTestMessage(1, "Non-DDC");  
   TaskPass = true; // and with DLog return value to keep track of Pass/Fail status


   //Process the filter task parameter
   if ((selectedFilter == 0) ||  (selectedFilter < 0) || (selectedFilter > 3))
   {
      startFilter = 1;
      stopFilter = 3;
   } 
   else
   {
      startFilter = selectedFilter;
      stopFilter = selectedFilter;
   }        




   //Read Temperature and dlog it. use brick 1 module 1 temp 1 for now
   HMM_TRACE_STR("Read HMM Module Temperature")

   double temp = 30.0;
   IF_TESTER temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
   HMM_TRACE_STR("Dlog HMM Module Temperature")

   //--------------------------------------------------------------------------------------------------------
   // Read each power monitor to see that it is within expected levels.
   //--------------------------------------------------------------------------------------------------------
   PinML hmmPins("ALL_HMM"); // All pins from adapter board.
   PinM hmmPin;
   constexpr int HmmBrick = 3;
   const int numModules= hmmPins.GetNumPins() / 2;
   for (int moduleNum = 1; moduleNum <= numModules; ++moduleNum )
   {
          hmmPin = hmmPins[(moduleNum - 1) * 2];
          for (int idx = 0; idx < sizeof(monitors)/sizeof(monitors[0]); ++idx)
          {
                  temp = 30.0;
                  IF_TESTER temp = RFDIAG.ReadHmmMonitor( HmmBrick, moduleNum, monitors[idx].monitorEnum);
                  // Dlog
                  GetTaskLimits(monitors[idx].limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
                  if (IS_SIM) temp = limitTarget;

                  IO.Print(dLogString, "%s, Module%i, Brick%i", monitors[idx].nameStr, (UnsignedS)moduleNum, (UnsignedS)HmmBrick );
                  TaskPass &= pDatalogger->DLog( ++temperatureTestID, hmmPin, temp, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, dLogString, 4 );
          }
   }







   pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
   UnsignedS numPinSets = pCalList->size();
   HMM_TRACE("Number of Pin Sets  ", numPinSets);



   FloatS fRes, freqC0, freqC1, fNom, fStep;
   IntS numC0, numC1, plan = 0;
   bool hasConverter1(false);
   GetSamplingPlan(plan, fRes, freqC0, numC0, freqC1,  numC1, hasConverter1, fNom,  fStep);

    // valid source levels
    if(srcLevel>MaxSourceLevel)
    {
     srcLevel=MaxSourceLevel;
    }         
    if(srcLevel<MinSourceLevel)
    {
     srcLevel=MinSourceLevel;
    }

   //Set the External Source
   if (DCVTrace)   cout << "Set LoadBoard Source." << "\t Level = " << srcLevel   << ".\t Frequency =  " << RefRFFreq << endl;

   IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcLevel, RefRFFreq);
   TIME.Wait(0.1);

   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {
      HMM_TRACE_STR("Inside Port Loop")
      pinHmmMeasure = (*calListIter).Ports[0];
      HMM_TRACE("Calibrating Pin", pinHmmMeasure)
      //only run the selected port
      HMM_TRACE_STR("Getting Port number for Pin  " + pinHmmMeasure)

      const utl_IPinML     tempPin =  UTL_GetInternalPinML(pinHmmMeasure);
      const utl_IPinMLIter iter_ipins = tempPin.Begin();
      const RF_PORT msrPortNum = (RF_PORT)(1+(*iter_ipins).GetInstance());
      const RF_PORT    hmmChan = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
      const int calPortIndex = hmmPinToCalPort(*iter_ipins);

      HMM_TRACE("Measure port Number ", msrPortNum);
      if (selectedPort != 0  && (msrPortNum != selectedPort)) continue;

      const int hmmPort(GetChanFromPinM(pinHmmMeasure));
      if (!hmmPortValid(hmmPort)) continue;


      //Setup the measure and resolve it
      IF_TESTER RF.DefineSetup("HMMCalHarmRF", pinHmmMeasure, RF_MEASURE_EXTENDED);
      IF_TESTER RF.ResolveSetup("HMMCalHarmRF");
      IF_TESTER RF.SelectSetup("HMMCalHarmRF");

      HMM_TRACE_STR("Get Frequency List")
      // frequencyList = GetIFFFrequencyList(1e6, 1.101e6);

      frequencyList = GetIFFFrequencyList(fStep, fNom);
      numOfFreqs = frequencyList.GetSize();
      HMM_TRACE("Number of Frequencies", numOfFreqs)

      plotArray.Resize(51, numOfFreqs);
      limitArray.Resize(2, numOfFreqs);


      RF_MODULE hmmModule;
      RF_BRICK hmmBrick;
      RF_HMM_MONITOR hmmMonitor;
      GetBrickModuleMonitor(pinHmmMeasure, hmmBrick, hmmModule, hmmMonitor);

      IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  measureTestLevel, 3e9, 1.101e6, RF_FILTER_LOW_PASS, 50.0e6, 7e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 3);

      // Loop Through the Filter Options
      for (UnsignedS filterIndex = startFilter; filterIndex <= stopFilter; ++filterIndex)
      {

            constexpr unsigned int harm = 3;
            const double fundamentalFreq = double(RefRFFreq) / double(harm);
            HMM_TRACE("SetMeasureUser fundamentalFreq ",fundamentalFreq)
            IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  measureTestLevel, fundamentalFreq, 1e6, RF_FILTER_LOW_PASS,  7.0e6, 1.101e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);




               RF_HMM_IF_FILTER filterType = RF_HMM_IF_FILTER_BYPASS;
               constexpr double diplexFreq = 0.0;
               double filterFreq(800e6);
               switch (filterIndex)
               {
               case 0:
                  filterType = RF_HMM_IF_FILTER_GND;
                  filterFreq = 50.0e6;
                  break;
               case 1:
                  filterType = RF_HMM_IF_FILTER_50MHz;
                  filterFreq = 50.0e6;
                  limitName = "Filter_50MHZ_LP";
                  refLimitName = "Filter_50MHZ_LP_REF";
                  break;
               case 2:
                  filterType = RF_HMM_IF_FILTER_200MHz;
                  filterFreq = 200.0e6;
                  limitName = "Filter_200MHZ_LP";
                  if (getDigType().find("WDSP") != std::string::npos)
                     limitName += "_WDSP";
                  refLimitName = "Filter_200MHZ_LP_REF";
                  break;
               case 3:
                  filterType = RF_HMM_IF_FILTER_BYPASS;
                  limitName = "Filter_800MHZ_BP";
                  if (getDigType().find("WDSP") != std::string::npos)
                     limitName += "_WDSP";
                  refLimitName = "Filter_800MHZ_BP_REF";
                  break;
               default:
                  filterType = RF_HMM_IF_FILTER_BYPASS;
                  break;
               }

               HMM_TRACE("Setting HHM DSA to ", refDsaValue);
               IF_TESTER RFDIAG.SetHmmRcvIF(hmmBrick, hmmModule, refDsaValue, filterType, hmmChan);
               IF_TESTER TIME.Wait(0.1);

               // loop through the Converters Options
               for (UnsignedS converterOption = 0; converterOption < 2; ++converterOption)
               {
                  HMM_TRACE("Converter Option", converterOption);


                 if (digType.find("DIGHB") != std::string::npos)
                 {
                   if (converterOption == 0)
                   {
                     HMM_TRACE_STR("DIGHBLS Sampling plan")
                     //DIGHBLS
                     HMM_TRACE_STR("RF.SetDigitizer(pinHmmMeasure, freqC0, numC0, measureAverages, RF_AVERAGE_UTP);")
                     HMM_TRACE("freqC0 ", freqC0)
                     HMM_TRACE("numC0 ", numC0)
                     IF_TESTER RF.SetDigitizer(pinHmmMeasure, freqC0, numC0, measureAverages, RF_AVERAGE_UTP);
                     numSamples = numC0;
                     sampleFrequency = freqC0;
                   }
                   else
                   {
                     HMM_TRACE_STR("DIGHBHS Sampling plan 1")
                     HMM_TRACE_STR("RF.SetDigitizer(pinHmmMeasure, freqC1, numC1, measureAverages, RF_AVERAGE_UTP);")
                     HMM_TRACE("freqC1 ", freqC1)
                     HMM_TRACE("numC1 ", numC1)
                     IF_TESTER RF.SetDigitizer(pinHmmMeasure, freqC1, numC1, measureAverages, RF_AVERAGE_UTP);
                     numSamples = numC1;
                     sampleFrequency = freqC1;
                   }
                 }
                 else if (digType.find("WDSP") != std::string::npos)
                 {
                   HMM_TRACE_STR("WDSP Sampling Plan")
                   HMM_TRACE_STR("RF.SetDigitizer(pinHmmMeasure, freqC0, numC0, 1, RF_AVERAGE_UTP);")
                   HMM_TRACE("freqC0", freqC0)
                   HMM_TRACE("numC0", numC0)
                   IF_TESTER RF.SetDigitizer(pinHmmMeasure, freqC0, numC0, measureAverages, RF_AVERAGE_UTP);
                   numSamples = numC0;
                   sampleFrequency = freqC0;
                 }
                 
                 TIME.Wait(0.1);

                 for (IntS freqIndex = converterOption; freqIndex < numOfFreqs; ++freqIndex)
                 {
                   HMM_TRACE("Inside Frequency Loop Frequency ", frequencyList[freqIndex])
                   testFrequency =  frequencyList[freqIndex];

                   // Verify only frequencies <= cut off frequency
                   constexpr double cutoffFreqs[4] =  { 0, 75.0e6, 300.0e6, 800.0e6 };
                   if (testFrequency > cutoffFreqs[filterIndex]) continue;

                   //Set Up The HMM Reference Path
                   if (DCVTrace)
                   {
                      cout << "Setup Measure." << endl;
                      cout << "\tPort = " << pinHmmMeasure.GetName() << endl;
                      cout << "\tRF Reference Frequency =  " << RefRFFreq  << endl;
                      cout << "\tLO Offset = " << frequencyList[freqIndex] << endl;
                      cout << "\tIF Filter = " << filterNames[filterIndex] << endl;
                      cout << "\tIF DSA = " << selectedDSAValue << endl;
                   }

                   HMM_TRACE("Measuring Harmonic ", harm)
                   HMM_TRACE("Fundamental Freq ", fundamentalFreq)

                   IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  measureTestLevel, fundamentalFreq, testFrequency, RF_FILTER_LOW_PASS, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);


                   HMM_TRACE("Setting HHM DSA to ", refDsaValue);
                   IF_TESTER RFDIAG.SetHmmRcvIF(hmmBrick, hmmModule, refDsaValue, filterType, hmmChan);

                   IF_TESTER RF.Prepare();
                   TIME.Wait(10 * FilterDelay);

                   //Start the Digitizer
                   HMM_TRACE_STR("Start measure")
                   IF_TESTER RF.StartMeasure(pinHmmMeasure);

                   IF_TESTER RF.ReadPower(pinHmmMeasure,  measureValue, simValue);
                   IF_SIM measureValue = simValue;
                   HMM_TRACE("Measured Power ", measureValue)

                   // check overrangeM1D
                   BoolM1D overrangeM1D;
                   const PinML hmmPorts = (*calListIter).Ports;
                   IF_TESTER RF.ReadDigitizerOverrangeFlag(hmmPorts, overrangeM1D, UTL_VOID);
                   if(overrangeM1D.AnyEqual(true))
                   {
                      int overRangeCount = 0;
                      for( int i = 0; i < overrangeM1D.GetSize(); ++i )
                      {
                          if(overrangeM1D[i] == true) ++overRangeCount;
                      }
                      cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
                   }
    
                   // Read Time domain
                   FloatM2D dataM2D; // (numMsrPorts,numSamples, 0.0);
                   IF_TESTER RF.ReadTimeDomain(hmmPorts, RF_DATA_RAW, dataM2D, UTL_VOID);
                   DCV_TRACE_VAR("Time Domain: dataM2D",  dataM2D)
    
                   // measure frequency domain
                   FloatM2D frequency_domain;
                   IF_TESTER RF.ReadFrequencyDomain (hmmPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
                   DCV_TRACE_VAR("frequency_domain", frequency_domain)
    
                   //Plot Time Domain
                   if ((bPlotTimeDoamin) && (testFrequency== plotFrequencyValue))
                   {
                      if (IS_SIM)
                      {
                         HMM_TRACE_STR("Stuffing Time Domain for sim")
                         for (int n = 0; n < 4096; ++n)
                         {
                            simTimeDomain[SITE_1][n] = MATH.Sin(6.2831 * n / 4096);
                         }
                      }
                      HMM_TRACE_STR("In Plot Time Domain")
                      IF_TESTER RF.ReadTimeDomain(pinHmmMeasure, RF_DATA_RAW, timeDomainData, simTimeDomain);
                      IF_SIM timeDomainData = simTimeDomain;
                      plotTitle = "Time Doamin Plot: RF Frequency = " + CONV.FloatToString(RefRFFreq) + "\tIF Frequency = " + CONV.FloatToString(testFrequency);
                      PlotTimeDomain(timeDomainData, plotTitle);
                   } //Plot Time Domain
    
                   //Plot Frequency Domain
                   if ((bPlotFrequencyDoamin) && (testFrequency == plotFrequencyValue))
                   {
    
                     PlotFrequencyDomain();
                   }
    

               // reference to converterOption==0 at freqIndex0 for this filter
               const bool isReference = (converterOption == 0) && (freqIndex == 0);
               if (isReference)
               {
                  // reference
                  refValue[SITE_1] = measureValue[SITE_1];
                  calValue = 0.0;
               }
               else
               {
                  // calValue
                  calValue = measureValue[SITE_1] - refValue[SITE_1];
               }


               if (IS_SIM) calValue = ((MATH.Rnd() * 2) - 1) / 2;
               HMM_TRACE("Cal Value  ", calValue)

               //Dlog
               if (bPlotCalData)
               {
                  plotArray[0][freqIndex] = frequencyList[freqIndex];
                  plotArray[plotIndex + 1][freqIndex] = calValue;

                  if (IS_SIM) plotArray[plotIndex + 1][freqIndex] = ((MATH.Rnd() * 2) - 1) / 2;

                  plotLablesArray[plotIndex + 1] = pinHmmMeasure.GetName() + " " + filterNames[filterIndex] + ". Converter: " + converterOption;
                  limitArray[0][freqIndex] = highLimit;
                  limitArray[1][freqIndex] = lowLimit;
               }
               
               int isWDSP = (getDigType().find("WDSP") != std::string::npos) ? 1 : 0;
               int isBP = (filterType == RF_HMM_IF_FILTER_BYPASS) ? 1 : 0;
               int is200 = (filterType == RF_HMM_IF_FILTER_200MHz) ? 1 : 0;

               //Dlog
               if (!isReference)
               {
                  // CalVal measurement dlog
                  testID = isWDSP*(isBP+is200)*30000000 + (IntS(converterOption.GetText())+2)*10000000 + IntS(filterIndex*1000000) + IntS(frequencyList[freqIndex]/1000); // max frequencyList[freqIndex] is 800e6/1e3 = 800000
                  dLogString = "\tHMM IFF Cal , Filter: " + filterNames[filterIndex] + ", Con Option: " +  converterOption.GetText() + ", DSA Value: " + CONV.FloatToString(selectedDSAValue) + ", Frequency: " + CONV.FloatToString(testFrequency);
                  HMM_TRACE_STR("Get Task Limits")
                  GetPWLTaskLimits(limitName, frequencyList[freqIndex], limitTarget, lowLimit, highLimit, 0, 0, 0);
                  if (IS_SIM) calValue = limitTarget;
                  HMM_TRACE_STR("Dlog Result")
                  TaskPass &= pDatalogger->DLog(testID, pinHmmMeasure, calValue, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);
               }
               else  //Ref Measurement dlog
               {
                  testID = (IntS(converterOption.GetText())+4)*10000000 + IntS(filterIndex * 1000000) + IntS(frequencyList[freqIndex] / 1000); // max frequencyList[freqIndex] is 800e6/1e3 = 800000
                  dLogString = "\tHMM IFF Cal Reference, Filter: " +  filterNames[filterIndex] + ", Con Option: " +  converterOption.GetText() + ", DSA Value: " + CONV.FloatToString(selectedDSAValue) + ", Frequency: " + CONV.FloatToString(testFrequency);
                  HMM_TRACE_STR("Get Task Limits")
                  GetTaskLimits( refLimitName , limitTarget, lowLimit, highLimit, 0, 0, 0);
                  if (IS_SIM) calValue = limitTarget;
                  HMM_TRACE_STR("Dlog Result")
                  TaskPass &= pDatalogger->DLog(testID, pinHmmMeasure, calValue, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);
               }

                  //Save the Cal Factor
                  int unUsed = 0;                                                
                  const double Factors[] = { calValue };
                  const double *pSetFactor = Factors;
                  HMM_TRACE("Saving Calfactor ", *pSetFactor)
                  IF_TESTER getHMMCalObj()->Set(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, calPortIndex, int(filterIndex), int(converterOption), unUsed, unUsed, unUsed, unUsed, unUsed, double(frequencyList[freqIndex]), pSetFactor);
        


               if (freqIndex > maxFreqIndex) maxFreqIndex = freqIndex;

            } //For Freq index

            ++plotIndex;

            // Seperate filters in dataviewer
            pDatalogger->DLogTestMessage(0, "");

         } //For converter option

      } //For filter index

      IF_TESTER RF.Terminate(pinHmmMeasure);
      RF.DeleteSetup("HMMCalHarmRF");

   } //For PrtFrequencyIterator
   if (bPlotCalData)
   {
      HMM_TRACE_STR("Plotting HMM IFF Calibration Data")
      plotArray.Resize(plotIndex + 3, maxFreqIndex);
      plotLablesArray.Resize(plotIndex + 3);

      HMM_TRACE_STR("Getting the limit values for Plotting")
      for (int n = 0; n < maxFreqIndex; ++n)
      {
         plotArray[plotIndex + 1][n] = limitArray[1][n];
         plotArray[plotIndex + 2][n] = limitArray[0][n];
         cout << plotArray[0][n] << "/t" << plotArray[plotIndex + 1][n] << "\t" <<  plotArray[plotIndex + 2][n] << endl;
      }

      StringS TesterNameString = getenv("LTX_TESTER");
      GNUPlotSV  plotSV("HMM_IFF_Calibration" + StringS("_") + TesterNameString);
      plotSV.SetTitle("HMM IFF Calibration");
      plotSV.SetBinaryDataFileMode(false);
      plotSV.SetPersist(true);
      plotSV.SetXLabel("Frequency");
      plotSV.SetYLabel("dBm");
      plotSV.SetLinesPointsStyle(0);

      HMM_TRACE_STR("Getting the Lables for Plotting")
      plotLablesArray[0] = "Frequency";
      plotLablesArray[plotIndex + 1] = "High Limit";
      plotLablesArray[plotIndex + 2] = "Low Limit";

      HMM_TRACE_STR("Generate the Plot Plotting")
      plotSV.PlotXY(plotArray, plotLablesArray);
      plotSV.Close();

   } //If bPlotCalData

   //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
   testID += 10;
   dlogHmmSlot( TaskPass, testID);

   HMM_TRACE_END("DCVTaskExecute")
}//Task Execute

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCalHarmIFF::TaskCleanup(bool is_reset)
{
   HMM_TRACE_BEGIN("TaskCleanup")
   HMM_TRACE("is_reset", is_reset)

   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(PreviousCalMode);

   HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMCalHarmIFF::UpdateCharParams()
{
   HMM_TRACE_BEGIN("UpdateCharParams")

   // Validate and respond to Characterization Parameter updates

   HMM_TRACE_END("UpdateCharParams")
}

//Geneate the frequency list for the test
FloatS1D HMMCalHarmIFF::GetIFFFrequencyList(FloatS fStep, FloatS fNom)
{
   FloatS offFreq = 102.76e3;
   IntS numIfFreqs = 1035;
   FloatS incFreq = fStep;
   FloatS1D frequencyList(numIfFreqs + 1);
   frequencyList[0] = fNom;
   for (IntS f = 1; f <= numIfFreqs; ++f)
   {
      frequencyList[f] = offFreq + (f-1) * incFreq;
      HMM_TRACE("f", f)
      HMM_TRACE("ifFreqs[f]", frequencyList[f])
   }
   return frequencyList;
}


void HMMCalHarmIFF::PlotTimeDomain(FloatM1D timeDomainData, StringS plotTitle)
{

   HMM_TRACE_STR("Plotting HMM IFF Time Domain Data")
   StringS TesterNameString = getenv("LTX_TESTER");
   GNUPlotSV  plotSV("HMM_IFF_Calibration" + StringS("_") + TesterNameString);
   plotSV.SetTitle("HMM_IFF_Calibration");
   plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
   plotSV.SetPersist(true);
   plotSV.SetXLabel("Samples");
   plotSV.SetYLabel("Amplitude");
   plotSV.SetLinesPointsStyle(0); // 0=line, 1=point, 2=linepoint
   plotSV.PlotYSeries(0, timeDomainData[SITE_1],  -0.25, "Time Doamin",  "", true);
   plotSV.Close();

} //End Plot Time Doamin

void HMMCalHarmIFF::PlotFrequencyDomain()
{
              HMM_TRACE_STR("Plotting Frequency Domain")

               FloatM1D freqArray((numSamples / 2) + 1);
               FloatM1D simFreqArray((numSamples / 2) + 1);
               FloatS2D plotFreqDomainArray(4,(numSamples / 2) + 1);
               
               HMM_TRACE("Number of Frequency Plot Points ",freqArray[SITE_1].GetSize())

               for (int n = 0; n< freqArray[SITE_1].GetSize(); ++n)
               {
                  simFreqArray[SITE_1] = -80;
               }

               HMM_TRACE_STR("Stuffing Sim Array")
               simFreqArray[SITE_1][1098] = -40 ;
               simFreqArray[SITE_1][1099] = -30 ;
               simFreqArray[SITE_1][1100] = -20 ;
               simFreqArray[SITE_1][1101] = -10 ;
               simFreqArray[SITE_1][1102] = -20 ;
               simFreqArray[SITE_1][1103] = -30 ;
               simFreqArray[SITE_1][1104] = -40 ;

               HMM_TRACE_STR("Read Frequency Domain")
               IF_TESTER RF.ReadFrequencyDomain(pinHmmMeasure,RF_LOG_DBM,RF_DATA_RAW,freqArray,simFreqArray);
               UnsignedS arraySize = freqArray[SITE_1].GetSize();

               HMM_TRACE("Stuffing Plot Array. Number of Points ", arraySize)
               for (int n = 0; n< arraySize; ++n)
               {
                  plotFreqDomainArray[0][n] =  (sampleFrequency/(arraySize*2)) * n;
               }
               plotFreqDomainArray[1] = freqArray[SITE_1];
               plotFreqDomainArray[2] = 0;
               plotFreqDomainArray[3] = -100;


               HMM_TRACE_STR("Stuffing Plot Lables Array")
               StringS1D plotLables(4);
               plotLables[0] = "Frequency";
               plotLables[1] =  pinHmmMeasure.GetName();
               plotLables[2] = "High Limit";
               plotLables[3] = "Low Limit";

               StringS TesterNameString = getenv("LTX_TESTER");
               GNUPlotSV  plotSV("HMM_IF_Frequency_Domain" + StringS("_") + TesterNameString); 
               plotSV.SetTitle(dLogString);
               plotSV.SetBinaryDataFileMode(false);  
               plotSV.SetPersist(true);
               plotSV.SetXLabel("Frequency");
               plotSV.SetYLabel("dBm");
               plotSV.SetLinesPointsStyle(0); 
               plotSV.PlotXY(plotFreqDomainArray, plotLables);
               plotSV.Close();

} //End Plot Freq Doamin

UDSTASK_CLASS(HMMCalHarmIFF)
