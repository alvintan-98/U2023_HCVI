// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalTxPowerSensor.cpp
// Description: ViperCalTxPowerSensor DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalTxPowerSensor.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalTxPowerSensor::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");


   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalTxPowerSensor::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter CP_GainSweepStep not found, defaulting to " << stepSizePhase << endl;
   if (!GetTaskParameter("StartTestID", StartTestID, StartTestID))   cout << "Internal Error: Characaterization Parameter StartTestID not found, defaulting to " << StartTestID << endl;

   VIPER_TRACE("StartTestID", StartTestID);

   VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalTxPowerSensor::Execute(const utl_IPinML& ipins)
{
   VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return (DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status
                      // test Title
   DLOG::DLogTestTitle("ViperCalTxPowerSensor", StartTestID, EndTestID);

   // loop through pins
   PinML viperPins  = UTL_GetPinMLFromPgid(ipins.GetPgid());

   int numPins = viperPins.GetNumPins();
   int pinIndex = 0;
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();
      VIPER_TRACE("Slot", slot);
      VIPER_TRACE("Channel", channel);
      if (channel > 1) continue;   //TODO remove when second channel available

      DSP.Initialize(swgPins);
      DSP.Initialize(digPinI);
      VIPER.Initialize();


      PinM swgPinI;
      PinM swgPinQ;
      PinML  swgPinIs;
      PinML  swgPinQs;
      PinML digPins;

      if (!SYS.TesterSimulated())
      {
         // Tester code
         VIPER_TRACE("Viper Get Pins", "");
         swgPinIs =  VIPERDIAG.GetSrcDspPinI();
         swgPinQs =  VIPERDIAG.GetSrcDspPinQ();
         swgPinI =  swgPinIs[channel - 1];
         swgPinQ =  swgPinQs[channel - 1];
         swgPins = swgPinI + swgPinQ;
         digPins = VIPERDIAG.GetMsrDspPinI();
         digPinI = digPins[channel - 1];
      } else
      {
         // Simulator code
         PinM swgPinI =   "Slot2_AWG_1_AP";
         PinM swgPinQ =   "Slot2_AWG_1_AN";
         digPinI = "Slot3_DIG_1_BP";

      }


      FloatS1D      pwrSenArray(1000);
      FloatS1D      levelArray(1000);
      FloatS1D      digLevelArray(1000);

      FloatS1D IWaveForm;
      FloatS1D QWaveForm;
      FloatS IGain = 1;
      FloatS QGain = 1;
      FloatS IPhase = 0.0;
      FloatS QPhase = -90.0;
      FloatS modLevel = 1;

FloatS LOOffset = 1e6;
ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();
      FloatS modFrequency = calSettings.CalAWGTone;

      FloatS dighsbFilter;
      FloatS IQGainImbalance;
      FloatS IQQuadrature;
      FloatS IQSqew;
      FloatS digLevel = -60;
      FloatS msrCalFactor = 0;

      double upperSBPower;

      GetTaskParameter("StartTestID", StartTestID, StartTestID);
      VIPER_TRACE("StartTestID", StartTestID);

      IntS testID;
      IntS baseTestID = StartTestID;
      StringS dLogString;
      StringS limitStr;
      double limitTarget = 0;
      double lowLimit = -5.0;
      double highLimit = +5.0;
      char limitName[100] = "ViperPSSourceCal";

      UnsignedS N1914Channel = 1;
      Initalise_N1914();
      CheckStatus_N1914();
      ClearErrors_N1914();

      GetViperMsrPaths();

      if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
      ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);

      FloatS1D freqArray;
      FloatS1D tempfreqArray;

      for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
      {
         PinM pinMsr = (*ViperFreqListIterator).Ports[0];
         IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
         tempfreqArray.Resize(numFreqs);
         if (channel == 1) 
            tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
         else 
            tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_2];
      }
      freqArray.Resize(tempfreqArray.GetSize()+1);
      freqArray[0] = tempfreqArray[0] - calSettings.CalAWGTone; 
      for (int n = 1; n<= tempfreqArray.GetSize();++n)
      {
         freqArray[n] = tempfreqArray[n-1];
      }


      VIPER_TRACE("Viper TX DC Cal. Num freqs", freqArray.GetSize());




      FloatS1D pwrMeterArray(1000);

//freqArray[3] = 58.32e9;


      //freqArray.Resize(Viper_Freq_N);

      //Plotting
      plotStruct  plotCalFactor;
      plotCalFactor.name = "Viper TX Power Sensor Cal";
      plotCalFactor.yLabel = "Frequency";
      plotCalFactor.xLabel = "dBm";

      plotCalFactor.yDataArray.Resize(1000);
      plotCalFactor.xDataArray.Resize(1000);
      plotCalFactor.dataLables.Resize(1000);





      VIPER.Connect(viperPins[pinIndex],  VIPER_AWG_TO_TX);
      VIPER.Connect(viperPins[pinIndex],  VIPER_DIG_TO_RX);
//TODO Remove
// VIPER.Disconnect(viperPins[pinIndex]);
//  DSP.Disconnect(swgPins,  DSP_TO_DUT, DSP_MODE_DIFF);

OpenCouplerCalFiles(viperPins);
ViperDiag::SOURCE_SETTINGS sourceSettings ; 
      for (int pathIndex = 0; pathIndex < VIPER_MAX_SRC_PATHS; ++pathIndex)
      {

/*
         //SetUp the transmitter
         VIPERDIAG.SetTxIfAttenIndex(viperPins[pinIndex], txVgaAttenPaths[pathIndex]);
         VIPERDIAG.SetTxIfFilterIndex(viperPins[pinIndex], txVgaFilterPaths[pathIndex]);
         FloatS awgRange = awgRangePaths[pathIndex];
         FloatS awgFilter = awgFilterPaths[pathIndex];
         FloatS awgWaveFormGain = awgWaveFormGainPaths[pathIndex];
         VIPER_TRACE("awgWaveFormGain", awgWaveFormGain);
*/

         sourceSettings = ViperDiag::GetSourceSettings(pathIndex+1);
         VIPER_TRACE("Viper Set The Transmit Path", "");
         VIPERDIAG.SetTxIfAttenIndex(viperPins[pinIndex], sourceSettings.IFAttenuator);
         VIPERDIAG.SetTxIfFilterIndex(viperPins[pinIndex], sourceSettings.IFFilter);
         FloatS awgRange = sourceSettings.AWGRange;
         FloatS awgFilter = sourceSettings.AWGFilter;
         FloatS awgWaveFormGain = sourceSettings.AWGWaveformGain;


         //cout<< "AwgRange: " <<  sourceSettings.AWGRange << "\tIF Atten: " << sourceSettings.IFAttenuator <<endl; 





         if (ViperTrace)
         {
            VIPER_TRACE("Tx registers After Set receive Path", "");
            VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], true);
         }


         VIPER_TRACE("Viper Set The Receive Path", "");
         int pathIndexReceive  = 1;
         VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], rxIFAttenPaths[pathIndexReceive]);
         VIPERDIAG.SetRxIfFilterIndex(viperPins[pinIndex], rxIFFilterPaths[pathIndexReceive]);
         VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], rxBBHPFilterPaths[pathIndexReceive], rxBBLPFilterPaths[pathIndexReceive]);
         VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndexReceive], rxBBAttenCoarsePaths2[pathIndexReceive]);
         VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndexReceive], rxBBAttenFinePaths[pathIndexReceive]);
         dighsbFilter = digHsbFilterPaths[pathIndexReceive];

         FloatS startLevel = 1;
         FloatS stopLevel = -1;
         FloatS stepSize = .25;

         IntS index = 0;
         IntS pindex = 0;
         for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
         {
            double level = 1;
            IntS levelIndex = 0;
               double *IQImbalance = GetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex] );
               FloatS1D toneArray(calSettings.MaxTones+1);
               FloatS1D gainArray(calSettings.MaxTones+1);
               FloatS1D phaseArray(calSettings.MaxTones+1);
               int numTones;
               toneArray[0] = 0;
               gainArray[0] = IQImbalance[1];
               phaseArray[0] = MATH.Rad(IQImbalance[2]);
               int index = 0;
               for (int n = 1; n < calSettings.MaxTones+1; ++n)
               {
                  if (IQImbalance[index] == -1)
                  {
                     numTones = n;
                     n = calSettings.MaxTones; //Kill the Loop
                     continue;
                  }                  
                  toneArray[n] = IQImbalance[index];
                  ++index;
                  gainArray[n] = IQImbalance[index];
                  ++index;
                  phaseArray[n] = MATH.Rad(IQImbalance[index]);
                  ++index;
               }
               toneArray.Resize(numTones);
               gainArray.Resize(numTones);
               phaseArray.Resize(numTones);
/*
               cout<<"Dump CalFactors. Number:"<<  numTones <<endl;
               for (int n = 0; n < numTones;  ++n)
               {
                  cout<< toneArray[n] << "\t " <<    gainArray[n]  << "\t" <<phaseArray[n]<<endl;
               }
*/
               double calFactors[toneArray.GetSize()];
               for (int toneIndex = 1; toneIndex < toneArray.GetSize(); ++toneIndex) 
               {






               
/*
            IWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, calSettings.CalAWGTone, MATH.Rad(IPhase));
            QWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, calSettings.CalAWGTone, MATH.Rad(QPhase));
*/

            IWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, toneArray[toneIndex], MATH.Rad(IPhase));
            QWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, toneArray[toneIndex], MATH.Rad(QPhase));

            MD_MATH.NormalizeToRss(IWaveForm, QWaveForm);

            FloatS1D iSave = IWaveForm;
            FloatS1D qSave = QWaveForm;

            //Set up the power meter
            Configure_N1914(freqArray[freqIndex], 1, 64, 4);

            FloatS powerMeterVal = 0;
            FloatS gain = 0;
            FloatS sourceLevel = 0;

               level = MATH.Pow(10, sourceLevel / 20);
               VIPER_TRACE("Test Frequency", freqArray[freqIndex]);
               if (freqArray[freqIndex] < 5.7e10 || freqArray[freqIndex] >  6.6e10) continue;

               IWaveForm = iSave;
               QWaveForm = qSave;

               //Set the RF frequency
               VIPERDIAG.SetCarrierFrequency(viperPins[pinIndex], freqArray[freqIndex]);
               VIPER_TRACE("Set Measure Freq", freqArray[freqIndex]);
               VIPERDIAG.SetLOFrequency(viperPins[pinIndex], freqArray[freqIndex] + LOOffset);

               TIME.Wait(0.1);
               BoolM srcLocked;
               srcLocked = VIPERDIAG.IsSourceLocked(viperPins[pinIndex]);
               if (!srcLocked[SITE_1]) cout << "Source PLL not Locked" << endl;

               BoolM msrLocked;

               msrLocked = VIPERDIAG.IsMeasureLocked(viperPins[0]);
               if (!msrLocked[SITE_1]) cout << "Msr PLL not Locked" << endl;



               VIPER_TRACE("CalAwgSampleRate", CalAwgSampleRate);
               VIPER_TRACE("CalAwgNumSamples", CalAwgNumSamples);
               VIPER_TRACE("modFrequency", modFrequency);

               double  *OffsetCalFactors = GetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex] );

               FloatS IBalanceOffset = OffsetCalFactors[0];
               FloatS QBalanceOffset = OffsetCalFactors[1];

               VIPER_TRACE("IBalanceOffset: ", IBalanceOffset);
               VIPER_TRACE("QBalanceOffset: ", QBalanceOffset);

               //get CalFactror


             FloatS1D retArray;
             retArray = VIPERDIAG.ApplyModCalFactors(IWaveForm, QWaveForm, toneArray, phaseArray, gainArray,  CalAwgSampleRate );
             IWaveForm = retArray; 

         FloatS maxVal = MATH.Max(IWaveForm);
         if (maxVal > 1)
         {
            IWaveForm = IWaveForm / (maxVal + 0.00001);
            QWaveForm = QWaveForm / (maxVal + 0.00001);
         }

         maxVal = MATH.Max(QWaveForm);
         if (maxVal > 1)
         {
            IWaveForm = IWaveForm / (maxVal + 0.00001);
            QWaveForm = QWaveForm / (maxVal + 0.00001);
         }





               //Ref Measurement. awg digital gain =0
               VIPER_TRACE("Source WaveForm", "");
               SourceWaveForm(swgPins, IWaveForm, QWaveForm, CalAwgSampleRate, awgRange, awgFilter, 0,  IBalanceOffset, QBalanceOffset);
               TIME.Wait(1);
               FloatS refPower = FloatS(ReadPower_N1914(N1914Channel));
               FloatS refPowermw = MATH.Pow(10, refPower / 10);

//cout<<"Awg WaveForm Gain: " << awgWaveFormGain << endl;
               FloatS dspGain = awgWaveFormGain * level;

               //Start the Waveform
               VIPER_TRACE("Source WaveForm. DSP gain: ", dspGain);
               SourceWaveForm(swgPins, IWaveForm, QWaveForm, CalAwgSampleRate, awgRange, awgFilter, dspGain,  IBalanceOffset, QBalanceOffset);
               TIME.Wait(1);


               bool enableDigCapture = true;
               if (enableDigCapture)
               {
                  VIPER_TRACE("CaptureWaveForm", "");
                  FloatM1D capture = Capture(digPinI, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages,  dighsbFilter,  digLevel);

                  FloatS1D pwrFFT = MATH.PowerFFT(capture[SITE_1]);
                  FloatS1D fdallI = 10.0 * MATH.Log(pwrFFT + 1e-21);



                  
                  double lowerSideband =  LOOffset + toneArray[toneIndex];
                  double upperSideBand =  LOOffset - toneArray[toneIndex];
                  double loTone =  LOOffset;
                  IntS upperSBBin  =  BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("upperSBBin", upperSBBin);
                  IntS lowerSBBin = BinNumberReal(FloatS(lowerSideband),  FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("lowerSBBin", lowerSBBin);
                  IntS loBin = BinNumberReal(FloatS(loTone), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("loBin", loBin);
                  upperSBPower = fdallI[upperSBBin];
                  VIPER_TRACE("upperSBPower", upperSBPower);
                  double lowerSBPower = fdallI[lowerSBBin];
                  VIPER_TRACE("lowerSBPower", lowerSBPower);
                  double loPower = fdallI[loBin];
                  VIPER_TRACE("loPower", loPower);



                  //cout <<"Level: " << level  <<"\tUpper SB: " << upperSBPower  << "\tSideBand Suppress: " << upperSBPower - lowerSBPower << "\tCarrier Suppression: " << upperSBPower - loPower <<endl;


                  //plotEnabled = true;
                  if (plotEnabled)
                  {
                     VIPER_TRACE("Plot setup", " Begin");
                     plotStruct plotFFT;
                     plotFFT.xDataArray.Resize(fdallI.GetSize() + 1);

                     VIPER_TRACE("xDataArray[0] = 0", "");
                     plotFFT.xDataArray[0] = 0.0;
                     plotFFT.yDataArray.Resize(fdallI.GetSize() + 1);
                     for (int n = 1; n < fdallI.GetSize(); ++n)
                     {
                        //VIPER_TRACE("xDataArray[n] = 0", n );
                        plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (fdallI.GetSize() - 1));
                        plotFFT.yDataArray[n + 1] = fdallI[n];
                        //cout << n << " " << fdallI[n] <<endl;
                     }
                     plotFFT.name = "Viper Cal Tx Power Sensor Zero Power. Power FFT. Path: " + CONV.IntToString(pathIndex) + ". RFFreq: " + CONV.FloatToString(freqArray[freqIndex]);
                     plotFFT.dataLables.Resize(1);
                     plotFFT.dataLables[0] = "Measure WaveForm";
                     plotFFT.xLabel = "Frequency";
                     plotFFT.yLabel = "dBm";
                     plotData(plotFFT);
                     VIPER_TRACE("Plot setup", " End");
                  } //If plot Enabled

               } //If enable dig capture

               //Read the power meter
               powerMeterVal = FloatS(ReadPower_N1914(N1914Channel));

if (ViperTrace) cout<<"ref power: "<< refPower      <<"power meter: "<<  powerMeterVal   << endl;
               FloatS powerMeterValmw = MATH.Pow(10, powerMeterVal / 10);

               //avoid divide by 0
               if ((powerMeterValmw - refPowermw) > 0)
               {
                  powerMeterValmw = powerMeterValmw - refPowermw;
               }

               powerMeterVal = 10 * MATH.Log(powerMeterValmw + 1e-21);
              if (ViperTrace) 
               cout<<"Adjusted powerMeterVal: " <<powerMeterVal  << "dBm" <<endl;

               //cout<<"Level: " << level << "\tpowerMeterVal: " << powerMeterVal  << "\tDiff: " << powerMeterVal - lastPowerMeterVal    << "\tUSB: "  << upperSBPower <<endl;

            FloatS1D tempData(2);
            tempData[0] = 0;
            tempData[1] = 0;
            VIPER_TRACE("Source: Setting Cal Factor Mux Line (source)", "1");
            ViperCouplerCalObject->SelectMuxLine(1);
            VIPER_TRACE("Source: Getting Source Coupler Cal Factor", "");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, freqArray[freqIndex], RF_S21);
            if (ViperTrace)   cout << "Frequency: " << freqArray[freqIndex]  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS srcCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
            VIPER_TRACE("srcCouplerCalFactor ", srcCouplerCalFactor);




            //gain =  level / MATH.Pow(10, (powerMeterVal- srcCouplerCalFactor) / 20);

            gain =  level / MATH.Pow(10, (powerMeterVal) / 20);


            if (ViperTrace) cout << endl << "gain: " << gain  << endl;
            //Dlog
            VIPER_TRACE("Dlog ", "");
            testID =    pathIndex * 100000 +    int(freqArray[freqIndex] / 1e6);
            dLogString = "Viper RF Source Cal Gain. Path: " + CONV.FloatToString(pathIndex) +  ". Freq: "  + CONV.FloatToString(freqArray[freqIndex]) + " Tone: "  + CONV.FloatToString(toneArray[toneIndex]);
            GetTaskLimits(limitName, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
            TaskPassed &= DLOG::DLog(testID,  slot, channel, gain, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR


            calFactors[toneIndex] = gain;




           }//toneIndex


            





            calFactors[0] = calFactors[1]; //for interpolation 

/*
               for (int n = 0; n < numTones;  ++n)
               {
                  std::cout<<"RF Source Cal. Tone: "<< toneArray[n]   << "\tGain: " <<  calFactors[n]  <<std::endl;
                  
               }
*/





            //save CalFactror
            SetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, freqArray[freqIndex], calFactors);
            //save CalFactror For CW
            SetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(channel),  pathIndex + 1, 0, 0, 0, 0, 0, 0, freqArray[freqIndex] - calSettings.CalAWGTone, calFactors);



         } //freqIndex

         plotCalFactor.yDataArray.Resize(index);
         plotCalFactor.xDataArray.Resize(index);
         plotCalFactor.dataLables.Resize(index);

         DLOG::DLogTestMessage(0, "");
         if (plotEnabled)
         {
            plotData(plotCalFactor);
         }
      } //pathIndex
      pinIndex++;
   } //pin index




   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   CalObj->Save(true, CalPassed, true);
   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalTxPowerSensor::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
      DSP.Initialize(swgPins);
      DSP.Initialize(digPinI);
      VIPER.Initialize();
      CloseCouplerCalFiles();
      VIPER_TRACE("TaskCleanup", "End");
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalTxPowerSensor::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}



void ViperCalTxPowerSensor::plotData(plotStruct plotFFT)
{

   FloatS2D plotArray;
   StringS1D plotArrayLables;

   VIPER_TRACE("Viper TX Power Sensor Cal", "Begin Plot Data");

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


   VIPER_TRACE("Viper TX Power Sensor Cal", "Generate the plot");
   StringS TesterNameString = getenv("LTX_TESTER");
   ViperGNUPlotSV  plotSV("Viper TX Power Sensor Calibration");
   plotSV.SetTitle(plotFFT.name);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetXLabel(plotFFT.xLabel);
   plotSV.SetYLabel(plotFFT.yLabel);
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data


