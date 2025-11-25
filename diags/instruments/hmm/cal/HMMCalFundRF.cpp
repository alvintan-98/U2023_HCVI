// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCalFundRF.cpp
// Description: HMM DCV source file
//

#include "HMMCalFundRF.h"
#include "HMMCalHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCalFundRF::InitParams()               
{
   HMM_TRACE_BEGIN("InitParams")

   //Add characterization parameters here.
   AddCharParameter("SELECTED_PORT", "Select Port. 0 = all ports", IntS(0));
   AddCharParameter("PLOT_CALIBRATION_FACTORS", "Plot Cal Factors", BoolS(false));
   AddCharParameter("PLOT_FREQUENCY_DOMAIN", "Plot the Frequency Domain of each capture", BoolS(false));

   HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCalFundRF::TaskSetup()               
{
   HMM_TRACE_BEGIN("TaskSetup")
   if (TaskSetupPass == false) return;

   RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

   selectedPort = 0;
   StringS OpvarString = "SELECTED_PORT";
   if (!GetCharParameter(OpvarString, selectedPort)) if (HMMTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) selectedPort = GetInt_OpVar(OpvarString);
   //if( HMMTrace) cout << OpvarString << " = "<< selectedPort << endl;
   HMM_TRACE(OpvarString, selectedPort)



   bPlotCalData = false;
   OpvarString = "PLOT_CALIBRATION_FACTORS";
   if (!GetCharParameter(OpvarString, bPlotCalData)) if (HMMTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotCalData = GetBoolOpVar(OpvarString);
   // if( HMMTrace) cout << OpvarString<<  " = " << bPlotCalData << endl;
   HMM_TRACE(OpvarString, bPlotCalData)


   bPlotFrequencyDomain = false;
   OpvarString = "PLOT_FREQUENCY_DOMAIN";
   if (!GetCharParameter(OpvarString, bPlotFrequencyDomain)) if (HMMTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   //if (UseOpToolOpVars) bPlotFrequencyDomain = GetBoolOpVar(OpvarString);
   //if( HMMTrace) cout << OpvarString << " = "<< bPlotFrequencyDomain << endl;
   HMM_TRACE(OpvarString, bPlotFrequencyDomain)

   HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCalFundRF::DCVTaskExecute()
{
   HMM_TRACE_BEGIN("DCVTaskExecute")
   if (TaskSetupPass == false) return;




   PinM pinMeasure;
   int temperatureTestID = 0; //100000000;

   FloatM1D frequencyList;
   UnsignedS numOfFreqs;
   FloatS testFrequency;
   constexpr int numPorts = 10;
   FloatS2D plotArray(numPorts, 1000);         //Four Ports + 2 for Limits
   StringS1D plotLablesArray(numPorts);
   FloatS2D limitArray(2, 1000);


   int plotIndex(0);
   constexpr double msrLevel = -40;   //TODO find Optimium Value without compression
   FloatS srcLevel = 0;   //TODO find Optimium Value without compression

   FloatM measureVal;
   const FloatM simVal(0.0);
   FloatS calFactor;
   FloatM1D LBCalFactor(8,0.0);
   const FloatM1D LBSimData(8,0.0);

   IntS testID;
   StringS dLogString;



   const StringS limitName = "HmmFundLimit";
   FloatS  limitTarget;
   FloatS  lowLimit;
   FloatS  highLimit;


   const struct monitors
   {
      RFHmmMonitorS 	monitorEnum;    
      StringS			nameStr;
      StringS			limitStr;
   }
   monitors [] =
   {
      { RF_HMM_CH1_TEMP, "CH1_TEMP", "HMMCkTemperature_Channel" },
      { RF_HMM_CH2_TEMP, "CH2_TEMP", "HMMCkTemperature_Channel" },
      { RF_HMM_LNA_TEMP, "LNA_TEMP", "HMMCkTemperature_LNA"     },
   };




   PreviousCalMode = EngineeringCalMode;
   HMM_TRACE_STR("load Engineering Mode")
   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

   HMM_TRACE_STR("Use Nominal cal Factors")
   IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);





   // Use generic datalogger
   pDatalogger->useRegistry(localRegistry);
   pDatalogger->DLogTestTitle("HMMCalFundRF");
   TaskPass = true; // and with DLog return value to keep track of Pass/Fail status
   pDatalogger->DLogTestMessage(1, "SERIAL");
   pDatalogger->DLogTestMessage(1, "Non-DDC");

   //Read Temperature and dlog it. use brick 1 module 1 temp 1 for now
   HMM_TRACE_STR("Read HMM Module Temperature")
   double temp = 30.0;
   IF_TESTER temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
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
                  temp = 30;
                  IF_TESTER temp = RFDIAG.ReadHmmMonitor( HmmBrick, moduleNum, monitors[idx].monitorEnum);

                  // Dlog
                  GetTaskLimits(monitors[idx].limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
                  if (IS_SIM) temp = limitTarget;

                  IO.Print(dLogString, "%s, Module%i, Brick%i", monitors[idx].nameStr, (UnsignedS)moduleNum, (UnsignedS)HmmBrick );
                  TaskPass &= pDatalogger->DLog( ++temperatureTestID, hmmPin, temp, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, dLogString, 4 );
          }
   }



   HMM_TRACE_STR("pHMMCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow50MHzAbove8Ghz)")
   pCalList = getHMMCalObj()->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow50MHzAbove8Ghz);
   const UnsignedS numPinSets = pCalList->size();
   HMM_TRACE("Number of Pin Sets  ", numPinSets)

   const std::string rfType(getRfType());

   plotIndex = 0;
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {
      HMM_TRACE_STR("Inside Port Loop")
      pinMeasure = (*calListIter).Ports[0];
      HMM_TRACE("Calibrating Pin", pinMeasure)

      //only run the selected port
      HMM_TRACE_STR("Getting Port number for Pin  " + pinMeasure)
      const IntS msrPortNum = IntS(GetChanFromPinM(pinMeasure));
      HMM_TRACE("Measure port Number ", msrPortNum);
      const int calPortIndex = msrPortNum + 8; // offset from HMM_Port to RF_Port number
      if (selectedPort != 0  && (msrPortNum != selectedPort)) continue;
      if (!hmmPortValid((int)msrPortNum)) continue;



      numOfFreqs = (*calListIter).FrequencyList.GetSize();
      HMM_TRACE("Number of Frequencies ", numOfFreqs)
      frequencyList = (*calListIter).FrequencyList;
      plotArray.Resize(numPorts + 3, numOfFreqs);
      limitArray.Resize(2, numOfFreqs);

      //Setup the measure and resolve it
      IF_TESTER RF.DefineSetup("HMMCalFundamentalRF", pinMeasure, RF_MEASURE);
      IF_TESTER RF.ResolveSetup("HMMCalFundamentalRF");
      IF_TESTER RF.SelectSetup("HMMCalFundamentalRF");

      // Make sure pins are de-selected
      const PinML hmmPinML("Slot230_HMM_1 + Slot230_HMM_3 + Slot230_HMM_5 + Slot230_HMM_7");

      IF_TESTER RF.Terminate(hmmPinML);

      HMM_TRACE_STR("Set Measure")
      for (UnsignedS freqIndex = 0; freqIndex < numOfFreqs; ++freqIndex)
      {
         HMM_TRACE("Inside Frequency Loop Frequency ", frequencyList[freqIndex])
         testFrequency =  frequencyList[SITE_1][freqIndex];
      
         if (rfType.find("RED_DRAGON") != std::string::npos)
         {
             if (testFrequency < 600e6 || testFrequency > 8.5e9) continue;
         }
         else
         {
             if (testFrequency > 8e9) continue;
         }
         HMM_TRACE_STR("Set Measure User")
         IF_TESTER RF.SetMeasure( pinMeasure, RF_SCALAR, msrLevel, testFrequency, 1e3, 16);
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
      
         HMM_TRACE("Set External Source Level:", srcLevel)
         HMM_TRACE("Set External Source Frequency:", testFrequency)
         IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcLevel, testFrequency);
      
         //Get HMM LoadBoard Cal Factors
         HMM_TRACE_STR("Read AutoCal LoadBoard Cal Factors")
         IF_TESTER RF.ReadAutoCalLoadBoardFactors(pinMeasure, RF_AUTOCAL_EXTERNAL_SOURCE, testFrequency, LBCalFactor, UTL_VOID);
         IF_SIM LBCalFactor = LBSimData;
         HMM_TRACE("HMM Cal Factor =", LBCalFactor);
      
         if (HMMTrace)
         {
            cout << "LB Cal Factors" << endl;
            for (int n = 0; n < 8; ++n)
            {
               cout << LBCalFactor[n] << "\t";
            }
            cout << endl;
         } //If HMMTrace
      
         //Protect against Log(0) Error
         HMM_TRACE_STR("Calculate Mangnitude");
         if (LBCalFactor[SITE_1][2] == 0) LBCalFactor[SITE_1][2] = 1e-50;
         if (LBCalFactor[SITE_1][3] == 0) LBCalFactor[SITE_1][3] = 1e-50;
         FloatS lbCalFactor =   10 * MATH.Log((LBCalFactor[SITE_1][2] * LBCalFactor[SITE_1][2]) +  (LBCalFactor[SITE_1][3] * LBCalFactor[SITE_1][3]));
         HMM_TRACE("HMM LB Cal Factor Mag = ", lbCalFactor);
      
         IF_TESTER TIME.Wait(0.2);
         IF_TESTER RF.StartMeasure(pinMeasure);
      
         HMM_TRACE_STR("Read Power")
         IF_TESTER RF.ReadPower(pinMeasure,  measureVal, simVal);
         IF_SIM measureVal = simVal;
      
         HMM_TRACE_COUT << "Cal Factor Calculation. Measured: " << measureVal  << "\tLB CalFactor: " << lbCalFactor  << "\tSrc Level: " << srcLevel << endl;
      
         calFactor = measureVal[SITE_1] - lbCalFactor - srcLevel;
      
         testID = plotIndex * 100000  +  int(testFrequency / 1e6);
      
         dLogString = "\tHMM Fund Cal, Freq: " + testFrequency.GetText();
      
         HMM_TRACE("Get Task Limits", limitName)
         GetTaskLimits(limitName, limitTarget, lowLimit, highLimit, 0, 0, 0);
         HMM_TRACE("High Limit ", highLimit)
         HMM_TRACE("Low Limit ", lowLimit)
         HMM_TRACE("Target Limit ", limitTarget)
      
         if (IS_SIM) calFactor = limitTarget;
         HMM_TRACE_STR("Dlog Value")
         TaskPass &= pDatalogger->DLog(testID, pinMeasure, calFactor, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);
         HMM_TRACE_STR("Dlog Done")
      
      
            int unUsed = 0;
         const double Factors[] = { calFactor };
         const double *pSetFactor = Factors;
         HMM_TRACE("Saving Calfactor ", *pSetFactor)
         IF_TESTER getHMMCalObj()->Set(HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN, calPortIndex, unUsed, unUsed, unUsed, unUsed, unUsed, unUsed, unUsed, double(testFrequency), pSetFactor);
      
         //Dlog
         if (bPlotCalData)
         {
            plotArray[0][freqIndex] = testFrequency;
            plotArray[plotIndex + 1][freqIndex] = calFactor;
      
            if (IS_SIM)   plotArray[plotIndex + 1][freqIndex] = ((MATH.Rnd() * 2) - 1) / 2;
      
            plotLablesArray[plotIndex + 1] = pinMeasure.GetName();
            limitArray[0][freqIndex] = highLimit;
            limitArray[1][freqIndex] = lowLimit;
      
         } //if bPlotCalData
      } //For Frequency

      RF.Terminate(pinMeasure);
      RF.DeleteSetup("HMMCalFundamentalRF");
      ++plotIndex;
   } //For calListIter

   //Plot Cal Factors Here
   if (bPlotCalData)
   {
      HMM_TRACE_STR("Plotting HMM Fundamental Calibration Data")
      plotArray.Resize(plotIndex + 3, numOfFreqs);
      plotLablesArray.Resize(plotIndex + 3);

      HMM_TRACE("Number of Plots", plotIndex + 3)
      HMM_TRACE("Number of Points",numOfFreqs)

      for (int n = 0; n < numOfFreqs; ++n)
      {
         plotArray[plotIndex + 1][n] = limitArray[1][n];
         plotArray[plotIndex + 2][n] = limitArray[0][n];
      }

      const StringS TesterNameString = getenv("LTX_TESTER");
      GNUPlotSV  plotSV("HMM_Fundamental_Calibration" + StringS("_") + TesterNameString);
      plotSV.SetTitle("HMM Fundamental Calibration");
      plotSV.SetBinaryDataFileMode(false);
      plotSV.SetPersist(true);
      plotSV.SetXLabel("Frequency");
      plotSV.SetYLabel("dBm");
      plotSV.SetLinesPointsStyle(0);

      plotLablesArray[0] = "Frequency";
      plotLablesArray[plotIndex + 1] = "High Limit";
      plotLablesArray[plotIndex + 2] = "Low Limit";


      plotSV.PlotXY(plotArray, plotLablesArray);
      plotSV.Close();
   } //if bPlotCalData

   //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
   testID += 10;
   dlogHmmSlot( TaskPass, testID);

   HMM_TRACE_END("DCVTaskExecute")
}//Execute

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCalFundRF::TaskCleanup(bool is_reset) 
{
   HMM_TRACE_BEGIN("TaskCleanup")
   HMM_TRACE("is_reset", is_reset)

   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(PreviousCalMode);
   IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);
   HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMCalFundRF::UpdateCharParams()         
{
   HMM_TRACE_BEGIN("UpdateCharParams")

   // Validate and respond to Characterization Parameter updates

   HMM_TRACE_END("UpdateCharParams")
}




















UDSTASK_CLASS(HMMCalFundRF)




