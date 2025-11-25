// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCalHarmIF.cpp
// Description: HMM DCV source file
//

#include "HMMCalHarmIF.h"
#include "HMMCalHarmTestIDRegistry.h"      // for localRegistry[]

#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace DCV;
using namespace LTXC::Xseries;

// This method is where parameters are initialized.
void HMMCalHarmIF::InitParams()
{ 
   HMM_TRACE_BEGIN("InitParams")

   // Add characterization parameters here.
   AddCharParameter("SELECTED_PORT", "Select Port. 0 = All Ports", IntS(0));
   AddCharParameter("SELECTED_FILTER", "Select Filter. 0 = All Filters", IntS(0));
   AddCharParameter("SELECTED_DSA_VALUE", "Select DSA Value(0..-32). -1 = Cal All DSA values", FloatS(-1.0));
   AddCharParameter("PLOT_CALIBRATION_FACTORS", "Plot Cal Factors", BoolS(false));
   AddCharParameter("PLOT_FREQUENCY_DOMAIN", "Plot the Frequency Domain of each capture", BoolS(false));


   HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCalHarmIF::TaskSetup()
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


   selectedDSAValue = -1;
   OpvarString = "SELECTED_DSA_VALUE";
   if (!GetCharParameter(OpvarString, selectedDSAValue)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
  // if (UseOpToolOpVars) selectedDSAValue = GetFloatOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< selectedDSAValue << endl;
   HMM_TRACE(OpvarString, selectedDSAValue)


   bPlotCalData = false;
   OpvarString = "PLOT_CALIBRATION_FACTORS";
   if (!GetCharParameter(OpvarString, bPlotCalData)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotCalData = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString<<  " = " << bPlotCalData << endl;
   HMM_TRACE(OpvarString, bPlotCalData)


   bPlotFrequencyDomain = false;
   OpvarString = "PLOT_FREQUENCY_DOMAIN";
   if (!GetCharParameter(OpvarString, bPlotFrequencyDomain)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotFrequencyDomain = GetBoolOpVar(OpvarString);
   //if( DCVTrace) cout << OpvarString << " = "<< bPlotFrequencyDomain << endl;
   HMM_TRACE(OpvarString, bPlotFrequencyDomain)

   HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCalHarmIF::DCVTaskExecute()
{
   HMM_TRACE_BEGIN("DCVTaskExecute")



   int startFilterIndex;
   int stopFilterIndex;
   int filterIndex;

   FloatS dsaValue;
   FloatS dsaStart;
   FloatS dsaStop;
   const FloatS dsaStepSize = 0.25;


   int temperatureTestID = 0;
   const PinM TemperaturePin = "Slot228_RF_1";
   PinML pinHmmMeasure;
   UnsignedS plotIndex;
   //RF_HMM_IF_FILTER filter;

   const FloatM LOOffset = 1.101e6;
   constexpr double sampleFrequency(4.096e6);
   constexpr int numSamples(4096);
   const IntS measureAverages = 16;

   StringS limitName;
   FloatS limitTarget;
   FloatS highLimit;
   FloatS lowLimit;
   StringS dLogString;

   FloatS srcLevel = -10.0;        //TODO Get max level without Compression
   const FloatM msrLevel = 0;       //TODO Get max level without Compression
   const FloatM filterFreq = 1e6;;
   const FloatM  diplexFreq = 7e6;
   const FloatM refRFFrequency = 4e9; //4Ghz third harmonis = 12Ghz ///2.8e9; //gives a 3rd harmonic of 8.4Ghz
   const FloatS refDsaValue = 12.0;
   constexpr RF_HMM_IF_FILTER refFilter = RF_HMM_IF_FILTER_50MHz;
   StringS filterName;

 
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










   const IntM  harm = 3;  //Third Harmonid puts us at 9 Ghz
   FloatM1D refVal(1);  

   FloatM1D simVal(8,0.0);
   FloatS calValue;

   FloatM1D measureVal;
   IntS testID;

   FloatS2D  plotFreqArray(10, 150);
   StringS1D plotLablesArray(10);
   IntS plotSize;
   IntS dsaPlotIndex;

   HMM_TRACE_STR("Initalize Sim Value")
   simVal[SITE_1] = 0;


   if (TaskSetupPass == false) return;

   // Use generic datalogger
   pDatalogger->useRegistry(localRegistry);
   pDatalogger->DLogTestTitle("HMMCalHarmIF");
   TaskPass = true; // and with DLog return value to keep track of Pass/Fail status
   pDatalogger->DLogTestMessage(1, "SERIAL" );  
   pDatalogger->DLogTestMessage(1, "Non-DDC");  
   //Set Calibration mode to Serial
   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   HMM_TRACE_STR("load Engineering Mode")
   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

   HMM_TRACE_STR("Use Nominal cal Factors")
   IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
   IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);


   //Read Temperature and dlog it. use brick 1 module 1 temp 1 for now
   HMM_TRACE_STR("Read HMM Module Temperature")
   double temp = 30;
   IF_TESTER  temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
   HMM_TRACE_STR("Dlog HMM Module Temperature")

   //--------------------------------------------------------------------------------------------------------
   // Read each power monitor to see that it is within expected levels.
   //--------------------------------------------------------------------------------------------------------
   const PinML hmmPins("ALL_HMM"); // All pins from adapter board.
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

   //Process the Filter Char parameter
   if ((selectedFilter == 0) ||  (selectedFilter < 0) || (selectedFilter > 3))
   {
      startFilterIndex = 1;
      stopFilterIndex = 3;
   } else
   {
      startFilterIndex = selectedFilter;
      stopFilterIndex = selectedFilter;
   }




   //Process the Char parameter
   HMM_TRACE("Char Parameter selectedDSAValue = ", selectedDSAValue)
   if ((selectedDSAValue < 0) || (selectedDSAValue > 31.75))
   {
      HMM_TRACE_STR("Calibrate All DSA levels")
      dsaStart = 0.0;
      dsaStop = 31.75;
   } 
   else
   {
      HMM_TRACE("Calibrate DSA Level ", selectedDSAValue)
      dsaStart = selectedDSAValue;
      dsaStop = selectedDSAValue;
   }


   pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
   UnsignedS numPinSets = pCalList->size();
   HMM_TRACE("Number of Pin Sets  ", numPinSets);



   plotIndex = 0;

   HMM_TRACE_STR("Entering Port Loop")
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {
      refVal[SITE_1] = 0.0;


      HMM_TRACE_STR("In Port Loop")
      pinHmmMeasure = (*calListIter).Ports[0];
      HMM_TRACE("Measure Pins ", pinHmmMeasure)

      UnsignedS numMsrPorts =  pinHmmMeasure.GetNumPins();
      HMM_TRACE("Number of Ports = ", numMsrPorts);


      //only run the selected port
      HMM_TRACE_STR("Getting Port number for Pin  " + pinHmmMeasure)
      const PinM tempPin = pinHmmMeasure[0];
      const int msrPortNum = GetChanFromPinM(tempPin);
      HMM_TRACE("Measure port Number ", msrPortNum);
      if (selectedPort != 0  && (msrPortNum != selectedPort)) continue;
      if (!hmmPortValid((RF_PORT)(int)msrPortNum)) continue;


      //Setup the measure and resolve it
      IF_TESTER RF.DefineSetup("HMMCalHarmRF", pinHmmMeasure, RF_MEASURE_EXTENDED);
      IF_TESTER RF.ResolveSetup("HMMCalHarmRF");
      IF_TESTER RF.SelectSetup("HMMCalHarmRF");


      //sampleFrequency = 4.096e6;
      //numSamples = 4096;
      IntS planNum, numC0, numC1;
      FloatS fRes, freqC0, freqC1, fNom, fStep;
      bool hasConverter1(false);
      GetSamplingPlan(planNum, fRes, freqC0, numC0, freqC1, numC1, hasConverter1, fNom, fStep);

            //Set Digitizer sampling parameters
      HMM_TRACE_STR("RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  msrLevel, RefRFFreq/harm, LOOffset, RF_FILTER_LOW_PASS, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);")
      IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  msrLevel, RefRFFreq/harm, LOOffset, RF_FILTER_LOW_PASS, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);
      HMM_TRACE_STR("RF.SetDigitizer(pinHmmMeasure, freqC0,  numC0, measureAverages, RF_AVERAGE_UTP);")
      IF_TESTER RF.SetDigitizer(pinHmmMeasure, freqC0, numC0, measureAverages, RF_AVERAGE_UTP);
      HMM_TRACE_STR("RF.Prepare();")
      IF_TESTER RF.Prepare();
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
      HMM_TRACE("Set External Source Level: ", srcLevel)
      HMM_TRACE("Set External Source Frequency: ", RefRFFreq)
      IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcLevel, RefRFFreq);
      TIME.Wait(0.1); //let Generator settle
      //Filter Loop
      HMM_TRACE_STR("Entering Filter Loop")
      for (filterIndex = startFilterIndex; filterIndex <= stopFilterIndex; ++filterIndex)
      {

         HMM_TRACE("Resize Plot arrays with plotIndex(+2) ", plotIndex + 2)
         plotLablesArray.Resize(plotIndex + 3);
         plotFreqArray.Resize(plotIndex + 3, 128);


         switch (filterIndex)
         {
         case 1:
            HMM_TRACE("Calibrating Filter ", RF_HMM_IF_FILTER_50MHz)
            filterName = "RF_HMM_IF_FILTER_50MHz";
            break;
         case 2:
            HMM_TRACE("Calibrating Filter ", RF_HMM_IF_FILTER_200MHz)
            filterName = "RF_HMM_IF_FILTER_200MHz";
            break;
         case 3:
            HMM_TRACE("Calibrating Filter ", RF_HMM_IF_FILTER_BYPASS)
            filterName = "RF_HMM_IF_FILTER_BYPASS";
            break;
         default:
            HMM_TRACE("Calibrating Filter ", RF_HMM_IF_FILTER_BYPASS)
            filterName = "RF_HMM_IF_FILTER_BYPASS";
            break;
         } //Switch Case


        RF_MODULE hmmModule;
        RF_BRICK hmmBrick;
        RF_HMM_MONITOR hmmMonitor;
        GetBrickModuleMonitor(pinHmmMeasure, hmmBrick, hmmModule, hmmMonitor);
        HMM_TRACE("HMM Brick ", hmmBrick)
        HMM_TRACE("HMM Module ", hmmModule)


        const utl_IPinML tempPin =  UTL_GetInternalPinML(pinHmmMeasure);
        utl_IPinMLIter iter_ipins = tempPin.Begin();
        const RF_PORT msrPortNum = (RF_PORT)(1+(*iter_ipins).GetInstance());
        const RF_PORT    hmmChan = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
        const int calPortIndex = hmmPinToCalPort(*iter_ipins);



         //*********************************************************************
         //**************     Get The Reference  Measurement    ****************
         //*********************************************************************


         //reference Measurement performed 
         if (filterIndex == 1)
         {
            HMM_TRACE("Setting HHM DSA to ", refDsaValue);
            IF_TESTER RFDIAG.SetHmmRcvIF(hmmBrick, hmmModule, refDsaValue, refFilter,hmmChan);

            TIME.Wait(ExtSourceDelay);
            HMM_TRACE_STR("Start Measure")
            IF_TESTER RF.StartMeasure(pinHmmMeasure);

            IF_TESTER RF.ReadPower(pinHmmMeasure, refVal, simVal);
            IF_SIM refVal = simVal;
            HMM_TRACE("Reference value Read Power = ", refVal);

            // check overrangeM1D
            BoolM1D overrangeM1D;
            PinML hmmPorts = (*calListIter).Ports;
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

            //dlog
            testID = 1e7 + 1e6 + filterIndex * 100000  + 1;

            dLogString = "\tHMM IF Cal Reference, Filter: " + filterName + ", \tDSA Value: " + CONV.FloatToString(refDsaValue);

            HMM_TRACE_STR("Get Task Limits")
            GetTaskLimits("HMMCalHarmIF_Ref", limitTarget, lowLimit, highLimit, 0, 0, 0);


            HMM_TRACE_STR("Dlog Reference Reasurement")
            TaskPass &= pDatalogger->DLog(testID, pinHmmMeasure[0], refVal[SITE_1][0], limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);
            
            //*********************************************************************
            //**************     End of reference measurement    ******************
            //*********************************************************************

         }

         dsaPlotIndex = 0;
         HMM_TRACE_STR("Entering DSA Loop")
         for (dsaValue = dsaStart; dsaValue <= dsaStop; dsaValue = dsaValue + dsaStepSize)
         {

            //Set The HMM IF DSA
            HMM_TRACE("Set HMM IF DSA to ", dsaValue)
            IF_TESTER RFDIAG.SetHmmIFDSA(hmmBrick, hmmModule, dsaValue);

            //Do the Measure;TODO  ExtSourceDelay can probable be removed or reduced.
            TIME.Wait(ExtSourceDelay);
            HMM_TRACE_STR("Start Measure")
            IF_TESTER RF.StartMeasure(pinHmmMeasure);

            HMM_TRACE_STR("Read Power")
            IF_TESTER RF.ReadPower(pinHmmMeasure,  measureVal, simVal);
            IF_SIM measureVal = simVal;
            HMM_TRACE("Measured Power", measureVal[SITE_1][0])

            // check overrangeM1D
            BoolM1D overrangeM1D;
            IF_TESTER RF.ReadDigitizerOverrangeFlag((*calListIter).Ports, overrangeM1D, UTL_VOID);
            if(overrangeM1D.AnyEqual(true))
            {
                int overRangeCount = 0;
                for( int i = 0; i < overrangeM1D.GetSize(); ++i )
                {
                    if(overrangeM1D[i] == true) ++overRangeCount;
                }
                cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
            }

            // Calculate the Calibration Value
            if( dsaValue== refDsaValue)
            {
                calValue = 0.0; // by definition
            }
            else
            {
                calValue = measureVal[SITE_1][0] - refVal[SITE_1][0];      
            }

            // limits
            limitName = "HMMCalHarmIF";
            BoolS rtnBool = GetPWLTaskLimits(limitName, dsaValue, limitTarget, lowLimit, highLimit, 0, 0, 0);

            // handle simulation
            if (IS_SIM) calValue = limitTarget;

            // dlog
            testID = IntS(1e6) + filterIndex * 100000  + dsaPlotIndex;
            dLogString = "\tHMM IF Cal , Filter: " +  filterName + ", \tDSA Value: " + dsaValue.GetText();

            HMM_TRACE("Get Task Limits", limitName)
            HMM_TRACE("High Limit ", highLimit)
            HMM_TRACE("Low Limit ", lowLimit)
            HMM_TRACE("Target Limit ", limitTarget)

            HMM_TRACE_STR("Dlog Value")
            TaskPass &= pDatalogger->DLog(testID, pinHmmMeasure[0], calValue, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);
            HMM_TRACE_STR("Dlog Done")

            //Save the Cal Factor
            int unUsed = 0;
            const int dsaByteValue = int(dsaValue *4);
            const double Factors[] = { calValue };
            const double *pSetFactor = Factors;
            HMM_TRACE("Saving Calfactor ", *pSetFactor)
            IF_TESTER getHMMCalObj()->Set(HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN, calPortIndex, dsaByteValue, int(filterIndex), unUsed, unUsed, unUsed, unUsed, unUsed, 0.0, pSetFactor);


            // plot freq domain
            if (bPlotFrequencyDomain)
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

               IF_TESTER RF.ReadFrequencyDomain(pinHmmMeasure[0],RF_LOG_DBM,RF_DATA_RAW,freqArray,simFreqArray);
               IF_SIM freqArray = simFreqArray;
               const int arraySize(freqArray[SITE_1].GetSize());

               HMM_TRACE("Stuffing Plot Array. Number of Points ", arraySize)
               for (int n = 0; n< arraySize; ++n)
               {
                  plotFreqDomainArray[0][n] =  (sampleFrequency/arraySize) * n;
               }


               plotFreqDomainArray[1] = freqArray[SITE_1];
               plotFreqDomainArray[2] = 0;
               plotFreqDomainArray[3] = -100;

               HMM_TRACE_STR("Stuffing Plot Lables Array")
               StringS1D plotLables(4);
               plotLables[0] = "Frequency";
               plotLables[1] =  pinHmmMeasure[0].GetName();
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

            } // if plot frequency domain

            // plot cal data
            if (bPlotCalData)
            {
               HMM_TRACE_STR("Plotting Cal Factors")
               const int plotFreqArraySize(plotFreqArray[0].GetSize());
               plotFreqArray[0][dsaPlotIndex] = highLimit;
               plotFreqArray[1][dsaPlotIndex] = lowLimit;
               const int plotLablesArraySize(plotLablesArray.GetSize());
               plotLablesArray[0] = "High Limit";
               plotLablesArray[1] = "Low Limit";
               plotLablesArray[plotIndex + 2] = pinHmmMeasure[0].GetName() + " " + filterName;
               plotFreqArray[plotIndex + 2][dsaPlotIndex] = calValue;
            } // if bPlotCalData

            ++dsaPlotIndex;

         } //For DSA

         pDatalogger->DLogTestMessage(0, "");
         ++plotIndex;

      } //For Filter

      IF_TESTER RF.Terminate(pinHmmMeasure);
      RF.DeleteSetup("HMMCalHarmRF");

   } //For PortFrequencyStructurelistIterator



   if (bPlotCalData)
   {
      HMM_TRACE_STR("Plotting Calibration Data")
      StringS TesterNameString = getenv("LTX_TESTER");
      GNUPlotSV  plotSV("HMM_IF_Calibration" + StringS("_") + TesterNameString);
      plotSV.SetTitle("HMM_IF_Calibration");
      plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
      plotSV.SetPersist(true);
      plotSV.SetXLabel("DSA Value dB");
      plotSV.SetYLabel("Error dB");
      plotSV.SetLinesPointsStyle(0); // 0=line, 1=point, 2=linepoint
      for (int n = 0; n < plotIndex + 2; ++n)
      {
         plotSV.PlotYSeries(0, plotFreqArray[n],  -0.25, plotLablesArray[n],  "", true);
      }
      plotSV.Close();
   } //If bPlotCalData

   //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
   testID += 10;
   dlogHmmSlot( TaskPass, testID);

//CharacterizeGenerator();

   HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCalHarmIF::TaskCleanup(bool is_reset)
{
   HMM_TRACE_BEGIN("TaskCleanup")
   HMM_TRACE("is_reset", is_reset)

   IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(PreviousCalMode);

   HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMCalHarmIF::UpdateCharParams()
{
   HMM_TRACE_BEGIN("UpdateCharParams")

   // Validate and respond to Characterization Parameter updates

   HMM_TRACE_END("UpdateCharParams")
}

UDSTASK_CLASS(HMMCalHarmIF)
