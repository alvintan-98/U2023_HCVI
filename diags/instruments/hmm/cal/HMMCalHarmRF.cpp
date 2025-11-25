// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCalHarmRF.cpp
// Description: HMM DCV source file
//

#include "HMMCalHarmRF.h"
#include "HMMCalHarmTestIDRegistry.h"      // for localRegistry[]
#include "HMMBase.h"
#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace DCV;
using namespace LTXC::Xseries;

// This method is where parameters are initialized.
void HMMCalHarmRF::InitParams()
{
   HMM_TRACE_BEGIN("InitParams")

   // Add characterization parameters here.
   AddCharParameter("SELECTED_PORT", "Select Port. 0 = all ports", IntS(0));
   AddCharParameter("PLOT_CALIBRATION_FACTORS", "Plot Cal Factors", BoolS(false));
   AddCharParameter("PLOT_FREQUENCY_DOMAIN", "Plot the Frequency Domain of each capture", BoolS(false));
   AddCharParameter("PLOT_SAMPLES", "Plot the Samples that make up each measurement", BoolS(false));

   //Custom Frequency set
   HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCalHarmRF::TaskSetup()
{
   HMM_TRACE_BEGIN("TaskSetup")

   RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

   selectedPort = 0;
   StringS OpvarString = "SELECTED_PORT";
   if (!GetCharParameter(OpvarString, selectedPort)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   HMM_TRACE(OpvarString, selectedPort)

   bPlotCalData = false;
   OpvarString = "PLOT_CALIBRATION_FACTORS";
   if (!GetCharParameter(OpvarString, bPlotCalData)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   HMM_TRACE(OpvarString, bPlotCalData)

   bPlotFrequencyDomain = false;
   OpvarString = "PLOT_FREQUENCY_DOMAIN";
   if (!GetCharParameter(OpvarString, bPlotFrequencyDomain)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   HMM_TRACE(OpvarString, bPlotFrequencyDomain)

   bPlotSamples = false;
   OpvarString = "PLOT_SAMPLES";
   if (!GetCharParameter(OpvarString, bPlotSamples)) if (DCVTrace) cout << "Error Getting char Parameter " << OpvarString   << endl;
   HMM_TRACE(OpvarString, bPlotSamples)

   HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCalHarmRF::DCVTaskExecute()
{
   HMM_TRACE_BEGIN("DCVTaskExecute")
   if (TaskSetupPass == false) return;
   TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

   StringS dLogString;
   constexpr unsigned int baseTestID(0);            //the frequency/1e6 will be used to generate unique test ids for each dlog
   int temperatureTestID = 0;
   UnsignedS testID;
   FloatS limitTarget, lowLimit, highLimit;
   
   StringS limitName = "HMMCalHarmRF";
   if (getDigType().find("WDSP") != std::string::npos)
      limitName = limitName + "_WDSP";
   

   const PinM TemperaturePin = "Slot228_RF_1";


   UnsignedS module;
   FloatS dsaRefValue = 30.0;
   RFHmmIFFilterS filterRefValue = RF_HMM_IF_FILTER_BYPASS;


   FloatS msrLevel = 0.0;
   FloatS srcLevel = -10.0;
   FloatM1D measureVal;
   FloatM1D simMeasureValue;

   FloatS lbCalFactor;

   IntS frequencyArraySize;
   FloatM1D frequencyArray(8, 10000);
   FloatS2D plotArray(11, 10000);
   StringS1D plotArrayLables(11);

   PinML pinHmmMeasure;
   FloatS calValue;
   FloatS sampleFrequency = 4.096e6;
   IntS numSamples = 4096;
   IntS measureAverages = 1;
   FloatM1D HMMCalFactors(8);
   FloatS1D HMMSimData(8);
   FloatM LOOffset = 1.101e6;
   IntS LObin;
   FloatM1D freqArray(numSamples / 2 + 1);
   FloatM1D simFreqArray(numSamples / 2 + 1);
   FloatS2D limitArray(2, 10000);

   StringS debugString;

   FloatM fundamentalFrequency;
   FloatM harmonicFrequency;
   FloatM filterFreq = 45.0e6; // 1e6;    DSL
   FloatM diplexFreq = 7e6;
   UnsignedM  harmonic = 3;


   struct monitors 
   {
      RFHmmMonitorS monitorEnum;
      StringS       nameStr;
      StringS       limitStr;
   }
   monitors[] =
   {
      { RF_HMM_CH1_TEMP, "CH1_TEMP", "HMMCkTemperature_Channel" },
      { RF_HMM_CH2_TEMP, "CH2_TEMP", "HMMCkTemperature_Channel" },
      { RF_HMM_LNA_TEMP, "LNA_TEMP", "HMMCkTemperature_LNA"     },
   };




   RF_HMM_IF_FILTER refFilter = RF_HMM_IF_FILTER_50MHz;
   FloatS refDsaValue = 12.0; //6.0;  //was 6.0, changed by Wei;

   pDatalogger->useRegistry(localRegistry);
   pDatalogger->DLogTestTitle("HMMCalHarmRF");


   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   HMM_TRACE_STR("load Engineering Mode")
   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

   HMM_TRACE_STR("Use Nominal cal Factors")
   IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
   IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

   pDatalogger->DLogTestMessage(1, "SERIAL");
   pDatalogger->DLogTestMessage(1, "Non-DDC");



/*

        HMM_TRACE_STR("RF.OpenAutoCalLoadBoard")
        CalLbStatus = RF.OpenAutoCalLoadBoard();
        HMM_TRACE("CalLbStatus", CalLbStatus);

*/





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
   int HmmBrick = 3;
   int numModules = hmmPins.GetNumPins() / 2;
   for (int moduleNum = 1; moduleNum <= numModules; ++moduleNum) 
   {
      hmmPin = hmmPins[(moduleNum - 1) * 2];
      for (int idx = 0; idx < sizeof(monitors) / sizeof(monitors[0]); ++idx) 
      {
         temp = 30.0;
         IF_TESTER temp = RFDIAG.ReadHmmMonitor(HmmBrick, moduleNum, monitors[idx].monitorEnum);
         // Dlog
         GetTaskLimits(monitors[idx].limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
         if (IS_SIM) temp = limitTarget;

         IO.Print(dLogString, "%s, Module%i, Brick%i", monitors[idx].nameStr, (UnsignedS)moduleNum, (UnsignedS)HmmBrick);
         TaskPass &= pDatalogger->DLog(++temperatureTestID, hmmPin, temp, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, dLogString, 4);
      }
   }



   HMM_TRACE_STR("pHMMCalObj->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz)")
   pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz);
   HMM_TRACE("GetPortList ", "DONE")
   HMM_TRACE("pCalList ", pCalList)   
   UnsignedS numPinSets = pCalList->size();
   HMM_TRACE("Number of Pin Sets  ", numPinSets)


   //Get Number of Pins To Plot
   HMM_TRACE_STR("Get The Number of Plot Lines")
   int numPlotPins = 0;
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++) 
   {
      pinHmmMeasure = (*calListIter).Ports[0];
      UnsignedS numMsrPorts =  pinHmmMeasure.GetNumPins();
      numPlotPins = numPlotPins + numMsrPorts;

   }


   numPlotPins = numPlotPins + 1/*Xvalues*/ + 2 /*Limit Values*/;
   HMM_TRACE("Number of Plot Lines Including Frequency and 2 Limits ", numPlotPins);

   HMM_TRACE_STR("Entering Port Loop")

   UnsignedS portIndex = 0;



   // Loop through list of ports (there is one per port module and only one port in the list)
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++) 
   {
      

        IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

/*
   HMM_TRACE_STR("Use Nominal cal Factors")
   RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
*/



      HMM_TRACE_STR("Inside Port Loop")
      pinHmmMeasure = (*calListIter).Ports[0];
      UnsignedS numMsrPorts =  pinHmmMeasure.GetNumPins();
      HMM_TRACE("HMM Pin ", pinHmmMeasure.GetName());


      //only run the selected port

      HMM_TRACE_STR("Getting Port number for Pin  " + pinHmmMeasure)

       
        utl_IPinML     tempPin =  UTL_GetInternalPinML(pinHmmMeasure);
        utl_IPinMLIter iter_ipins = tempPin.Begin();
        RF_PORT msrPortNum = (RF_PORT)(1+(*iter_ipins).GetInstance());
        RF_PORT    hmmChan = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModChan((*iter_ipins).GetInstance());
        int calPortIndex = hmmPinToCalPort(*iter_ipins);




    int hmmPort(0);
    {
        PinM tempPinMHmmMeasure((*calListIter).Ports[0]);
        hmmPort = GetChanFromPinM(tempPinMHmmMeasure);
    }
    if (selectedPort != 0  && (msrPortNum != selectedPort)) continue;
    if (!hmmPortValid(hmmPort)) continue;




      //Set the simValues
      if (IS_SIM) 
      {
         HMM_TRACE_STR("Setting Sim Values")
         simMeasureValue.Resize(numMsrPorts);
         for (int n = 0; n < numMsrPorts; ++n) 
         {
            simMeasureValue[SITE_1][n] = 1.0;
         }

         //Fill Up th eFrequency Domain array
         for (int n = 0; n < (numSamples / 2 + 1); ++n) 
         {
            simFreqArray[SITE_1][n] = 1e-6;
         }

         //Give a pulse in Bin 1101
         simFreqArray[SITE_1][1097] = 0.35;
         simFreqArray[SITE_1][1098] = 0.45;
         simFreqArray[SITE_1][1099] = 0.55;
         simFreqArray[SITE_1][1100] = 0.65;
         simFreqArray[SITE_1][1101] = 0.75;
         simFreqArray[SITE_1][1102] = 0.65;
         simFreqArray[SITE_1][1103] = 0.55;
         simFreqArray[SITE_1][1104] = 0.45;
         simFreqArray[SITE_1][1105] = 0.35;
      }




      //Setup the measure and resolve it
      HMM_TRACE_STR("Define and Resolve Setup")
      IF_TESTER RF.DefineSetup("HMMCalHarmRF", pinHmmMeasure, RF_MEASURE_EXTENDED);
      IF_TESTER RF.ResolveSetup("HMMCalHarmRF");
      IF_TESTER RF.SelectSetup("HMMCalHarmRF");


      //Set Digitizer sampling parameters

      HMM_TRACE_STR("Set Digitizer. Pin: " + pinHmmMeasure)
      IF_TESTER RF.SetDigitizer(pinHmmMeasure, sampleFrequency, numSamples, measureAverages, RF_AVERAGE_UTP);

      HMM_TRACE_STR("Prepare")
      IF_TESTER RF.Prepare();



      frequencyArraySize = (*calListIter).FrequencyList.GetSize();
      HMM_TRACE("Number of Frequencies ", frequencyArraySize)
      frequencyArray = (*calListIter).FrequencyList;

      RF_MODULE hmmModule;
      RF_BRICK hmmBrick;
      RF_HMM_MONITOR hmmMonitor;
      GetBrickModuleMonitor(pinHmmMeasure, hmmBrick, hmmModule, hmmMonitor);

      HMM_TRACE("HMM Brick ", hmmBrick)
      HMM_TRACE("HMM Module ", hmmModule)

      HMM_TRACE("Setting HHM DSA to ", refDsaValue);
      HMM_TRACE("Setting HMM Filter to ", refFilter);
      HMM_TRACE("HMM Port Number ", msrPortNum);

      IF_TESTER RFDIAG.SetHmmRcvIF(hmmBrick, hmmModule, refDsaValue, refFilter, hmmChan);
      limitArray.Resize(2, frequencyArraySize);


//TODO Remove
//frequencyArraySize = 5;


      for (UnsignedS frequencyIndex  = 0; frequencyIndex < frequencyArraySize; ++frequencyIndex) 
      {

         harmonicFrequency = frequencyArray[SITE_1][frequencyIndex];
         if (frequencyArray[SITE_1][frequencyIndex] <= 8.5e9) 
           {
            srcLevel = 0.0; // -6;//0; 
            //measureAverages=512;// added by wei
            }
         else
            {
            srcLevel = -10.0; //-6.0;   //was -16, changed by Wei to -6
            //measureAverages=1;
            }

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
         HMM_TRACE("Setting External Source Frequency ", harmonicFrequency);
         HMM_TRACE("Setting External Source Level ", srcLevel); 
         IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcLevel, harmonicFrequency);

         //Fundamental frequency
         fundamentalFrequency = harmonicFrequency / harmonic;
         HMM_TRACE_STR("Set measure User");
         HMM_TRACE("msrLevel ", msrLevel);
         HMM_TRACE("fundamentalFrequency ", fundamentalFrequency);
         HMM_TRACE("LOOffset ", LOOffset);
         HMM_TRACE("filterFreq ", filterFreq);
         HMM_TRACE("diplexFreq ", diplexFreq);
         HMM_TRACE("harmonic ", harmonic);

         HMM_TRACE_COUT << "RF.SetMeasureUser( " << pinHmmMeasure << ",  RF_REFLECTED, " << msrLevel << ", " << fundamentalFrequency << ", " << LOOffset << ", "
                        << " RF_FILTER_LOW_PASS, " << filterFreq << ", " << diplexFreq << ", RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS, " << harmonic << ");" << endl;
         // DSL   IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  msrLevel, fundamentalFrequency, LOOffset, RF_FILTER_BAND_PASS, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS, harmonic);
         IF_TESTER RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  msrLevel, fundamentalFrequency, LOOffset, RF_FILTER_LOW_PASS, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS, harmonic);

         HMM_TRACE_COUT << "RFDIAG.SetHmmRcvIF( " << hmmBrick << ", " << hmmModule << ", " << refDsaValue << ", " << refFilter << ",  " << hmmChan << ");" << endl;
         RFDIAG.SetHmmRcvIF(hmmBrick, hmmModule, refDsaValue, refFilter ,hmmChan);

         TIME.Wait(0.2);
         if( DRVTrace ) 
            for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick ) 
               IF_TESTER RFDIAG.Dump(brick);

         FloatS maxVal = -1000;
         FloatS minVal = 1000;
         constexpr int myAverages = 16;
         FloatS1D PlotSampleArray(myAverages);
         FloatS totalVal = 0;
         for (int n = 0; n<myAverages;++n) 
         {
               IF_TESTER RF.StartMeasure(pinHmmMeasure);
               IF_TESTER RF.ReadPower(pinHmmMeasure, measureVal, simMeasureValue);
               IF_SIM measureVal = simMeasureValue;
               HMM_TRACE("Read Power = ", measureVal);
               totalVal = totalVal + measureVal[SITE_1][0];
               PlotSampleArray[n] = measureVal[SITE_1][0];
               if (measureVal[SITE_1][0] > maxVal)
                  maxVal = measureVal[SITE_1][0];
               if (measureVal[SITE_1][0] < minVal)
                  minVal = measureVal[SITE_1][0];
         }

         measureVal[SITE_1][0] = totalVal/myAverages;
         HMM_TRACE("Range ", maxVal -minVal);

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

         if (bPlotSamples)
         {
               HMM_TRACE_STR("In Plot Samples");

               StringS plotName;
               plotName =  pinHmmMeasure.GetName();


               StringS TesterNameString = getenv("LTX_TESTER");
               GNUPlotSV  plotSV("HMM_Harmonic_Calibration" + StringS("_") + TesterNameString + " " + CONV.FloatToString(harmonicFrequency));
               plotSV.SetTitle("HMM Harmonis Samples :"  + CONV.FloatToString(harmonicFrequency) );
               plotSV.SetBinaryDataFileMode(false);
               plotSV.SetPersist(true);
               plotSV.SetXLabel("Samples");
               plotSV.SetYLabel("dBm");
               plotSV.SetLinesPointsStyle(0);
               //plotSV.PlotXY(PlotSampleArray,plotName);

plotSV.PlotYSeries(0, PlotSampleArray, 1,plotName);

               plotSV.Close();


         }

         //Get the HMM Loadboard cal factors
         HMM_TRACE_STR("Get HMM Cal Factors");

         const FloatM1D LBSimData(8,0.0);
         FloatM1D calFactorArray;
         const PinM LBPin =   pinHmmMeasure[0];
         IF_TESTER RF.ReadAutoCalLoadBoardFactors(LBPin, RF_AUTOCAL_EXTERNAL_SOURCE, harmonicFrequency, HMMCalFactors, LBSimData);
         IF_SIM HMMCalFactors = LBSimData;
         HMM_TRACE_STR("HMM Cal Factor");
         if (DCVTrace) 
         {
            cout<<"LB Cal Factors" <<endl;
            for (int n = 0; n < 8; ++n  ) 
            {
               cout << HMMCalFactors[n]<<"\t";
            }
            cout<<endl;
         }

         //Protect against Log(0) Error
         HMM_TRACE_STR("Calculate Mangnitude");
         if (HMMCalFactors[SITE_1][2] == 0) HMMCalFactors[SITE_1][2] = 1e-10;
         if (HMMCalFactors[SITE_1][3] == 0) HMMCalFactors[SITE_1][3] = 1e-10;
         lbCalFactor =   10 * MATH.Log(HMMCalFactors[SITE_1][2] * HMMCalFactors[SITE_1][2] +  HMMCalFactors[SITE_1][3] * HMMCalFactors[SITE_1][3]);
         HMM_TRACE("HMM Cal Factor Mag = ", lbCalFactor);

         //calculate Cal Value
         //TODO Check application of cal factors.
         calValue = measureVal[SITE_1][0] - srcLevel - lbCalFactor;

         HMM_TRACE("Calibration Value = ", calValue);

         //dlog
         testID = baseTestID + int(harmonicFrequency[SITE_1] / 1e6) + 100000*(getDigType().find("WDSP") != std::string::npos);
         HMM_TRACE("testId = ", testID);
         dLogString = StringS("\tHMM Cal Harmonic, Freq:")  + CONV.FloatToString(harmonicFrequency / 1e9) + "GHz";

         //GetTaskLimits( limitName, limitTarget, lowLimit, highLimit, 0, 0, 0 );
         HMM_TRACE("Get test limts ", limitName);
         const BoolS rtnBool = GetPWLTaskLimits(limitName, harmonicFrequency[SITE_1], limitTarget, lowLimit, highLimit, 0, 0, 0);

         //Set the calvalue = Limit Target if in sim
         if (IS_SIM) calValue = limitTarget;

         HMM_TRACE_STR("Dlog Result");
         TaskPass &= pDatalogger->DLog(testID, pinHmmMeasure[0], calValue, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString, 4);

         //set the value in the cal object
         int unUsed = 0;
         const double Factors[] = { calValue };
         const double *pSetFactor = Factors;
         HMM_TRACE("Saving Calfactor ", *pSetFactor)

         IF_TESTER getHMMCalObj()->Set(HMM_HARMONIC_MEASURE_RF_PATH_GAIN, calPortIndex, unUsed, unUsed, unUsed, unUsed, unUsed, unUsed, unUsed, double(harmonicFrequency[SITE_1]), pSetFactor);

         //Store data for plotting
         HMM_TRACE_STR("Setting Plot Values");
         plotArray[portIndex + 1][frequencyIndex] = calValue;
         plotArray[0][frequencyIndex] = harmonicFrequency[SITE_1];
         plotArrayLables[portIndex + 1] = pinHmmMeasure[0].GetName();

         //uses limits from the XML file
         plotArray[numPlotPins - 1][frequencyIndex] = highLimit; //highLimit;
         plotArray[numPlotPins - 2][frequencyIndex] = lowLimit; //lowLimit;


         limitArray[0][frequencyIndex] = highLimit;
         limitArray[1][frequencyIndex] = lowLimit;

         //dump frequency domain if selected
         if (bPlotFrequencyDomain)
         {
               HMM_TRACE_STR("In Plot Frequency Domain");

               for (int n = 0; n < (numSamples/2 +1); ++n)
               {
                  simFreqArray[SITE_1][n] =  -100.0;
               }//for
               simFreqArray[SITE_1][1098] =  -40;
               simFreqArray[SITE_1][1099] =  -30;
               simFreqArray[SITE_1][1100] =  -20;
               simFreqArray[SITE_1][1101] =  0.0;
               simFreqArray[SITE_1][1102] =  -20;
               simFreqArray[SITE_1][1103] =  -30;
               simFreqArray[SITE_1][1104] =  -40;

               freqArray = simFreqArray;
               IF_TESTER RF.StartMeasure(pinHmmMeasure);
               IF_TESTER RF.ReadFrequencyDomain(pinHmmMeasure[0],RF_LOG_DBM,RF_DATA_RAW,freqArray,simFreqArray);
               IF_SIM freqArray = simFreqArray;
               UnsignedS arraySize = freqArray[SITE_1].GetSize();
               FloatS2D plotArray(4, arraySize);

             

            for (int n = 0; n < arraySize; ++n)
            {
               plotArray[0][n] = n * 1000;    //frequencies for x-axis
               plotArray[1][n] =  freqArray[SITE_1][n];
               plotArray[2][n] =  1;
               plotArray[3][n] = -100;
            }//for

         HMM_TRACE_STR("Plotting HMM Fundamental Calibration Data")

         StringS1D plotLablesArray(4);
         plotLablesArray[0] = "Frequency";
         plotLablesArray[1] =  pinHmmMeasure[0].GetName();
         plotLablesArray[2] = "High Limit";
         plotLablesArray[3] = "Low Limit";

         StringS TesterNameString = getenv("LTX_TESTER");
         GNUPlotSV  plotSV("HMM_Harmonic_Calibration" + StringS("_") + TesterNameString);



         StringS plotTitle;
         plotTitle = "HMM Harmonic Calibrationn" + CONV.FloatToString (harmonicFrequency / 1e9) + " GHz" ;
         plotSV.SetTitle(plotTitle);




         plotSV.SetBinaryDataFileMode(false);
         plotSV.SetPersist(true);
         plotSV.SetXLabel("Frequency");
         plotSV.SetYLabel("dBm");
         plotSV.SetLinesPointsStyle(0);
         plotSV.PlotXY(plotArray, plotLablesArray);
         plotSV.Close();


         } //If Plot Frequency Domain
      } //for frequencyIndex


      //Set the plot label
      HMM_TRACE_STR("Set Plot Lables");
      pDatalogger->DLogTestMessage(1, "");  //Add a line feed between ports
      //plotArrayLables[portIndex] = pinHmmMeasure.GetName();

      ++portIndex;

      IF_TESTER RF.Terminate(pinHmmMeasure);
      RF.DeleteSetup("HMMCalHarmRF");

   } //for port


   if (bPlotCalData)
   {
         HMM_TRACE_STR("In Plot Cal Data");

         HMM_TRACE("Plot Num Freqs",frequencyArraySize);
         plotArray.Resize(portIndex+3,frequencyArraySize);

         HMM_TRACE("Plot Num Lables",portIndex+3);
         plotArrayLables.Resize(portIndex+3);

         HMM_TRACE_STR("Adding Limits to Plot");
         //for (int n = 0; n < frequencyArraySize) 
         {
             plotArray[portIndex+1] =limitArray[0];
             plotArray[portIndex+2] =limitArray[1];
         }

         plotArrayLables[0] = "Frequency";
         plotArrayLables[portIndex+1] = "High Limit";
         plotArrayLables[portIndex+2] = "Low Limit";

         StringS TesterNameString = getenv("LTX_TESTER");
         GNUPlotSV  plotSV("HMM_Harmonic_Calibration" + StringS("_") + TesterNameString);
         plotSV.SetTitle("HMM Harmonic Calibrationn" );
         plotSV.SetBinaryDataFileMode(false);
         plotSV.SetPersist(true);
         plotSV.SetXLabel("Frequency");
         plotSV.SetYLabel("dBm");
         plotSV.SetLinesPointsStyle(0);
         plotSV.PlotXY(plotArray, plotArrayLables);
         plotSV.Close();
   } //If plot enabled

   // dummy exception with __FILE__ and __LINE__
   bool somethingHappenedThatYouCantProceed = false;
   if (somethingHappenedThatYouCantProceed)
   {
      throw TaskIncompleteException("Something Happened, Can Not Proceed", __FILE__, __LINE__);
   }

   //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
   testID += 10;
   dlogHmmSlot( TaskPass, testID);

   HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCalHarmRF::TaskCleanup(bool is_reset)
{
   HMM_TRACE_BEGIN("TaskCleanup")
   HMM_TRACE("is_reset", is_reset)

   //Restore Calibration Mode
   IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(PreviousCalMode);

   IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

   HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMCalHarmRF::UpdateCharParams()
{
   HMM_TRACE_BEGIN("UpdateCharParams")

   // Validate and respond to Characterization Parameter updates

   HMM_TRACE_END("UpdateCharParams")
}


UDSTASK_CLASS(HMMCalHarmRF)



