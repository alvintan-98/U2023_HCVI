// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalIF.cpp
// Description: ViperCalIF DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalIF.h"
#include "ViperGnuPlot.h"


using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalIF::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalIF::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   GetTaskParameter("StartTestID", StartTestID, StartTestID);
   VIPER_TRACE("StartTestID", StartTestID);

   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter CP_GainSweepStep not found, defaulting to False" << endl;
   if (!GetCharParameter("CP_CalLevel", calLevel))   cout << "Internal Error: Characaterization Parameter StartTestID not found, defaulting to -5" << endl;

   VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalIF::Execute(const utl_IPinML& ipins)
{
   VIPER_TRACE("Execute", "Begin");

   PinM swgPinI = "Slot2_AWG_1_BP";
   PinM swgPinQ = "Slot2_AWG_2_BP";
   PinML   swgPins = swgPinI + swgPinQ;
   PinM digPin = "Slot3_DIG_1_BP";




   if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
   ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);
   FloatS1D rfFreqArray;
   for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
   {
      PinM pinMsr = (*ViperFreqListIterator).Ports[0];
      IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
      rfFreqArray.Resize(numFreqs);
      rfFreqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
   }

   //Set the rfRefFreq
   FloatS rfRefFreq = rfFreqArray[0];

   if (SetupTaskPassed == false) return (DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle("ViperCalIF", StartTestID, EndTestID);

   UnsignedS N1914Channel = 1;
   Initalise_N1914();
   CheckStatus_N1914();
   ClearErrors_N1914();
   DSP.Initialize(swgPins);
   DSP.Initialize(digPin);
   VIPER.Initialize();

   FloatM sampleRate(CalAwgSampleRate);
   UnsignedS loops(0);
   FloatM awgFilter(100e6);
   FloatS dighsbFilter(100e6);
   FloatM1D capture;
   FloatS maxFilters = 4;
   FloatS1D digHsbFilter(maxFilters);
   digHsbFilter[0] = 21e6;    //22Mhz
   digHsbFilter[1] = 27e6;    //28Mhz
   digHsbFilter[2] = 39e6;    //40Mhz
   digHsbFilter[3] = 100e6;   //bypass

   UnsignedS testIDNumber;
   



   ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();
   FloatS testTone = calSettings.CalAWGTone;

   FloatS startFreq(calSettings.CalAWGTone - 1e6);
   FloatS stopFreq(-100e6 -startFreq );
   FloatS stepFreq(-1e6);



   FloatS1D freqArray(1000);
   freqArray[0] = 0;
   int freqIndex = 1;
   FloatS testFreq;
   FloatS refPower = 0;
   for (testFreq = startFreq; testFreq >= stopFreq; testFreq += stepFreq)
   {
      freqArray[freqIndex] = testFreq;
      if (ViperTrace)  
         cout << "Cal Freq: " << freqArray[freqIndex] << endl;
      ++freqIndex;
   }
   freqArray.Resize(freqIndex);

   // loop through pins 
   PinML viperPins = UTL_GetPinMLFromPgid(ipins.GetPgid());
   int numPins = viperPins.GetNumPins();
   int pinIndex = 0;
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();

      //TODO remove this when we can cal both channels
      if (ipinIter != ipins.Begin()) continue;

      VIPER_TRACE("Viper RX IF Cal", "Connect AWG");
      VIPER.Connect(viperPins[pinIndex],  VIPER_AWG_TO_TX);
      VIPER.Connect(viperPins[pinIndex],  VIPER_DIG_TO_RX);

      VIPER_TRACE("Open Viper Coupler Cal Files", "");
      OpenCouplerCalFiles(viperPins);

      VIPER_TRACE("Get Viper Measure Paths", "");
      GetViperMsrPaths();

      for (int pathIndex = 0; pathIndex < VIPER_MAX_MSR_PATHS; ++pathIndex)
      {
         VIPER_TRACE("Viper Set The Receive Path", "");
         VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], rxIFAttenPaths[pathIndex]);
         VIPERDIAG.SetRxIfFilterIndex(viperPins[pinIndex], rxIFFilterPaths[pathIndex]);
         VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], rxBBHPFilterPaths[pathIndex], rxBBLPFilterPaths[pathIndex]);
         VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndex], rxBBAttenCoarsePaths2[pathIndex]);
         VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndex], rxBBAttenFinePaths[pathIndex]);

         for (int filterIndex = 2; filterIndex < maxFilters; ++filterIndex)
         {
            dighsbFilter = digHsbFilter[filterIndex];

            Configure_N1914(rfRefFreq, 1, 1, 4);

            double *refRxCalfactor = GetCalFactor(VIPER_COEFFICIENT_MSR_RF, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)rfRefFreq);
            if (ViperTrace) cout << "refRxCalfactor: " << refRxCalfactor << endl;



            // Test Pin
            for (freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
            {


               if (ViperTrace)  cout << "freqIndex = " << freqIndex << endl;

               testFreq = freqArray[freqIndex];

               //skip frequencies > 10% Greater than passband
               if ((testTone - testFreq) > digHsbFilter[filterIndex] * 1.1)  continue;




               FloatS1D 	I_Array;
               FloatS1D 	Q_Array;
               I_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, testTone);
               Q_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, testTone, MATH.Rad(-90.0));
               MD_MATH.NormalizeToRss(I_Array, Q_Array);


               if (ViperTrace) cout << "calLevel: " << calLevel << endl;
               Viper::SetSource(viperPins[pinIndex], rfRefFreq, calLevel, I_Array, Q_Array, sampleRate, awgFilter, true, "waveForm", loops);
               Viper::StartSource(viperPins[pinIndex]);

               

               //Set the RF frequency
               VIPER_TRACE("Set Measure Freq",  rfRefFreq + testFreq);
               VIPERDIAG.SetLOFrequency(viperPins[pinIndex],  rfRefFreq + testFreq );



               TIME.Wait(0.1);
               BoolM srcLocked;
               srcLocked = VIPERDIAG.IsSourceLocked(viperPins[pinIndex]);
               if (!srcLocked[SITE_1]) cout << "Source PLL not Locked" << endl;

               BoolM msrLocked;

               msrLocked = VIPERDIAG.IsMeasureLocked(viperPins[pinIndex]);
               if (!msrLocked[SITE_1]) cout << "Msr PLL not Locked" << endl;

               TIME.Wait(0.1);

               capture = Capture(digPin, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages,  dighsbFilter,  0);
               FloatS1D fdallI = 10.0 * MATH.Log(MATH.PowerFFT(capture[SITE_1]) *10); //Power FFT returns the square of each sample
               //double usbTone = testFreq;
               //cout<<"test Freq: " <<  testFreq  <<endl;
               IntS usbBin = BinNumberReal(FloatS(testFreq - testTone), FloatS(CalDigSampleRate), UnsignedS(CalDigNumSamples));
               double usbpower = fdallI[usbBin];


               //Read the Power meter
               FloatS N1914PowerReading = FloatS(ReadPower_N1914(N1914Channel));

               if (ViperTrace) cout << testFreq << "\t"  << usbpower << "\tN1914PowerReading: " << N1914PowerReading << endl;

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
                  plotFFT.name = "Viper Cal Tx Power Sensor Zero Power. Power FFT. Path: " + CONV.IntToString(pathIndex) + ". IF Freq: " + CONV.FloatToString(testFreq);
                  plotFFT.dataLables.Resize(1);
                  plotFFT.dataLables[0] = "Measure WaveForm";
                  plotFFT.xLabel = "Frequency";
                  plotFFT.yLabel = "dBm";
                  plotData(plotFFT);
                  VIPER_TRACE("Plot setup", " End");
               } //If plot Enabled


               //TODO Check this
               double calFactor = usbpower;
  if (ViperTrace)  cout << "freqIndex = " << freqIndex << endl;
               //Reference Condition
               if (freqIndex == 0)
               {


                  if (ViperTrace)  cout << "refValue = " << usbpower << endl;

                  refPower = usbpower;
                  // Get Limits
                  StringS limitName;

                  if (pathIndex == 0) limitName = "ViperCalIFRefLimitP0";
                  else if (pathIndex == 1) limitName = "ViperCalIFRefLimitP1";
                  else if (pathIndex == 2) limitName = "ViperCalIFRefLimitP2";

                  double expected = 0.0;
                  double loLimit = -65.0;
                  double hiLimit = -40.0;
                  GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit);

                  int testIDNumber = StartTestID + filterIndex * 1000000 + pathIndex * 100000 + int(testFreq / 1e3);

                  // Datalog
                  StringS dLogString = "Viper RX IF Cal. Reference. Msr Path: " + CONV.IntToString(pathIndex) + ". Filter:" + CONV.IntToString(digHsbFilter[filterIndex]) + ". Freq: "  + CONV.FloatToString(testTone - testFreq);
                  TaskPassed &= DLOG::DLog(testIDNumber,  slot, channel, calFactor, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
               } 
               else  //Calculate cal Factor
               {
                  calFactor = refPower - usbpower;
                  if (ViperTrace)  cout << "calValue = refPower - usbpower = " << calFactor << endl;


                  // Get Limits
                  char limitName[100] = "ViperCalIFLimit";
                  double expected = 0.0;
                  double loLimit = -20.0;
                  double hiLimit = +10.0;
                  GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit);

                  int testIDNumber = StartTestID + 10000000 + filterIndex * 1000000 + pathIndex * 100000 + int(testFreq / 1e3);

                  // Datalog
                  StringS dLogString = "Viper RX IF Cal. Msr Path: " + CONV.IntToString(pathIndex) + ". Filter:" + CONV.IntToString(digHsbFilter[filterIndex]) + ". Freq: "  + CONV.FloatToString(testTone - testFreq);
                  TaskPassed &= DLOG::DLog(testIDNumber,  slot, channel, calFactor, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

                  //Set the Cal Factor
                  SetCalFactor(VIPER_COEFFICIENT_MSR_IF, int(channel), pathIndex + 1, filterIndex + 1, 0, 0, 0, 0, 0, testTone - testFreq, &calFactor);
               } //Else calculate cal factor

            } //For IF Freq
            DLOG::DLogTestMessage(0, "");
         } //For DigHsbFilter

      } //for pathIndex

      VIPER.Disconnect(viperPins[pinIndex]);
      pinIndex++;

   } //For pin

   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalIF::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
   CalObj->Save(true, CalPassed, true);
   ViperBase::CloseCouplerCalFiles();
   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalIF::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}




void ViperCalIF::plotData(plotStruct plotFFT)
{

   FloatS2D plotArray;
   StringS1D plotArrayLables;

   VIPER_TRACE("Viper TX Cal", "Begin Plot Data");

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


   VIPER_TRACE("Viper TX Cal", "Generate the plot");
   StringS TesterNameString = getenv("LTX_TESTER");
   ViperGNUPlotSV  plotSV("Viper Msr IF Calibration");
   plotSV.SetTitle(plotFFT.name);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetXLabel(plotFFT.xLabel);
   plotSV.SetYLabel("dBm");
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data
