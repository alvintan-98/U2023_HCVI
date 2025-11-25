// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperVrfTx.cpp
// Description: ViperVrfTx DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperVrfTx.h"
#include "ViperGnuPlot.h"
#include "ViperGNUplotSV.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperVrfTx::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperVrfTx::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   GetTaskParameter("StartTestID", StartTestID, StartTestID);
   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter plotEnabled not found, defaulting to False" << endl;


   VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperVrfTx::Execute(const utl_IPinML& ipins)
{
   VIPER_TRACE("Execute", "Begin");



   if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
   ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);

   //Plotting
   plotStruct  plotCalFactor;
   plotCalFactor.name = "Viper TX Verify";
   plotCalFactor.yLabel = "Frequency";
   plotCalFactor.xLabel = "dBm";

   plotCalFactor.yDataArray.Resize(1000);
   plotCalFactor.xDataArray.Resize(1000);
   plotCalFactor.dataLables.Resize(1000);




   FloatS1D freqArray;

   if (ViperTrace) cout<<"Setup Viper Freq List"<<endl;
   for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
   {

      PinM pinMsr = (*ViperFreqListIterator).Ports[0];
      IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
      freqArray.Resize(numFreqs);
      freqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
   }








   if (ViperTrace) cout << "Number of frequencies: " << freqArray.GetSize() << endl;

   if (SetupTaskPassed == false) return (DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle("ViperVrfTx", StartTestID, EndTestID);

   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid());
   cout<<"Viper Pins: "<< Pins  <<endl;
   int numPins = Pins.GetNumPins();

   if (ViperTrace) cout<<"Number of Pins: "<< numPins  <<endl;


   VIPER_TRACE("Open Viper Coupler Cal Files", "");
   OpenCouplerCalFiles(Pins);


   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();


      if (ViperTrace) cout<<"Viper Slot: "<< slot  <<endl;
      if (ViperTrace) cout<<"Viper channel: "<< channel  <<endl;



      if (channel > 1) continue; //TODO remove when second channel available

      // Test Pin
      //DSP.Initialize(swgPins);
      VIPER.Initialize();
      UnsignedS N1914Channel = 1;
      Initalise_N1914();
      CheckStatus_N1914();
      ClearErrors_N1914();

      FloatS levelStart = -12;
      FloatS levelStop = 5;
      FloatS levelStep = 1;




      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_2);
      VIPER.TerminateClock(Pins[0], VIPER_TX);
      VIPER.TerminateClock(Pins[0], VIPER_RX);
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_2);
      VIPER.TerminateClock(Pins[1], VIPER_TX);
      VIPER.TerminateClock(Pins[1], VIPER_RX);



      FloatM1D filter (2,0.00);
      filter[SITE_1][0] = 100e6;
      filter[SITE_1][1] = 100e6;
      for (int filterIndex = 0; filterIndex < filter.GetSize(); ++filterIndex)
      {
         for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
         {
            for (FloatS  level = levelStart; level <= levelStop; level = level + levelStep)
            {


               double loOffset = 1e6;//CalLOOffset;
ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();

               FloatS1D 	I_Array;
               FloatS1D 	Q_Array;

               FloatS tone(calSettings.CalAWGTone);
              // FloatS tone(40e6);

               I_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone);
               Q_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone, MATH.Rad(-90.0));

               FloatM freq = freqArray[freqIndex];
               FloatM sampleRate(CalAwgSampleRate);
               //FloatM1D filter(100e6);


               

               UnsignedS loops(0);
               PinM testPin;
               testPin = Pins[0];
               VIPER_TRACE("level: ", level);
               //Set up the power meter
               Configure_N1914(freq[SITE_1], 1, 1, 4);


               VIPER_TRACE("Set Source Carrier Freq", freq[SITE_1]);
               VIPERDIAG.SetCarrierFrequency(testPin, freq[SITE_1]);

               VIPER_TRACE("Set Measure Freq", freq[SITE_1]);
               VIPERDIAG.SetLOFrequency(testPin, freq[SITE_1]);



               VIPER.Connect(testPin,  VIPER_AWG_TO_TX);
               VIPER.Connect(testPin,  VIPER_DIG_TO_RX);


               VIPER_TRACE("Set source. Level: ", -100);
               Viper::SetSource(testPin, freq, -200, I_Array, Q_Array, sampleRate, filter[filterIndex], true, "waveForm", loops);
               Viper::StartSource(testPin);
               TIME.Wait(0.5);





               FloatS refPowerMeterVal;
               refPowerMeterVal = FloatS(ReadPower_N1914(N1914Channel));

               FloatS refPowermw = MATH.Pow(10, refPowerMeterVal / 10);








               FloatM testFreq = freq ;
               VIPER_TRACE("Set source. Level: ", level);
               Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter[filterIndex], true, "waveForm", loops);


               
               //Viper::SetCWSource(testPin,testFreq,level,filter[filterIndex]);
               //testFreq = freq - tone;



               Viper::StartSource(testPin);
               TIME.Wait(0.5);

               VIPER_TRACE("Set Measure. Level: ", level - 20);
               Viper::SetMeasure(testPin, testFreq, level - 20, CalDigSampleRate, loOffset, CalDigNumSamples, 100e6, 256, 0);


               VIPER_TRACE("Start Measure. ", "");
               Viper::StartMeasure(testPin);



               VIPER_TRACE("ReadRFCalFactor. freq: ", testFreq);
               FloatM rfCalFactors = Viper::ReadRFCalFactor(testPin, testFreq);
               if (ViperTrace) cout << "RF Cal Factor: " << rfCalFactors << endl;


               FloatM1D data;
               FloatS1D fftData;
               FloatM1D simData;


               data.Resize(CalDigNumSamples);
               simData.Resize(CalDigNumSamples);

               fftData.Resize(CalDigNumSamples / 2 + 1);
               TIME.Wait((CalDigNumSamples / CalDigSampleRate) * 256 * 1.1);
               Viper::ReadTimeDomain(testPin, data, simData);
               fftData = MATH.MagFFT(data[SITE_1]);

               FloatS1D powerData;
               powerData.Resize(CalDigNumSamples / 2 + 1);
               powerData = 20 * MATH.Log(fftData + 1e-21);



               if (plotEnabled)
               {
                  VIPER_TRACE("Plot setup", " Begin");
                  plotStruct plotFFT;
                  plotFFT.xDataArray.Resize(powerData.GetSize() + 1);

                  VIPER_TRACE("xDataArray[0] = 0", "");
                  plotFFT.xDataArray[0] = 0.0;
                  plotFFT.yDataArray.Resize(powerData.GetSize() + 1);
                  for (int n = 1; n < powerData.GetSize(); ++n)
                  {
                     plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (powerData.GetSize() - 1));
                     plotFFT.yDataArray[n + 1] = powerData[n];
                  }
                  plotFFT.name = "RxCal. Power FFT. RFFreq: " + CONV.FloatToString(freq) + "\tLevel: " + CONV.FloatToString(level);
                  plotFFT.dataLables.Resize(1);
                  plotFFT.dataLables[0] = "Measure WaveForm";
                  plotFFT.xLabel = "Frequency";
                  plotFFT.yLabel = "dB";
                  plotData(plotFFT);
                  VIPER_TRACE("Plot setup", " End");
               } //If plot Enabled








   //cout<<"After read Time Domain"<<endl;
               double upperSideBand = loOffset + tone;
               double lowerSideBand = loOffset - tone;
               double carrierBand = loOffset;


            IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
            IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideBand),  FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
            IntS carrierBin  = BinNumberReal(FloatS(carrierBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));


/*
               IntS upperSBBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &upperSideBand);
               IntS lowerSBBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &lowerSideBand);
               IntS carrierBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &carrierBand);
*/
               FloatS upperSBPower = powerData[upperSBBin];
               FloatS lowerSBPower = powerData[lowerSBBin];
               FloatS carrierPower = powerData[carrierBin];

               //cout <<"Level: " << level  <<"\tUpper SB: " << upperSBPower   << "\tSideBand Suppress: " << upperSBPower - lowerSBPower << "\tCarrier Suppression: " << upperSBPower - carrierPower <<endl;



   //Viper::SetCWSource(testPin, freq, level ,filter);

               FloatS powerMeterVal;
               powerMeterVal = FloatS(ReadPower_N1914(N1914Channel));
               FloatS powerMeterValmw = MATH.Pow(10, powerMeterVal / 10);


               FloatS compPowerMeterVal(0);
               //Prevent Log Calc error
               if ((powerMeterValmw - refPowermw) <= 0) 
                  compPowerMeterVal = 10 * MATH.Log(powerMeterValmw);
               else 
                  compPowerMeterVal = 10 * MATH.Log(powerMeterValmw - refPowermw);

if (ViperTrace) 
               cout<< "Freq: "<< tone << " \\Power Meter: " <<compPowerMeterVal <<endl;
               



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



               if (ViperTrace)   cout <<"level: " << level <<"\tPowerMeterValue: " << compPowerMeterVal << "\tsrcCopulerCalFactor: "<<srcCouplerCalFactor<<endl;

               //FloatS error = level - compPowerMeterVal + srcCouplerCalFactor;


               FloatS error = level - compPowerMeterVal;
               VIPER_TRACE("Measure: Setting Cal Factor Mux Line", "2");
               ViperCouplerCalObject->SelectMuxLine(2);
               VIPER_TRACE("Measure: Getting Cal Factor", "");
               tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, freq[SITE_1], RF_S21);
               if (ViperTrace)   cout << "Frequency: " << freq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
               FloatS msrCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
               VIPER_TRACE("msrCouplerCalFactor ", msrCouplerCalFactor);



               FloatS calMeasureLevel = upperSBPower + msrCouplerCalFactor + rfCalFactors[SITE_1];
               FloatS digerror = level - calMeasureLevel;

               StringS limitName;



               limitName = "ViperVrfTxLimit1";

               double expected = 0.0;
               double loLimit = -1.0;
               double hiLimit = +1.0;
               GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
               char baseLimitName[100] = "ViperVrfTxLimit";
               double xVal = 23.7;


               StringS dLogString = "Viper Tx Verify. AWG Filter: " + CONV.IntToString(filterIndex) + "\tLevel: " +  CONV.FloatToString(level) + ". Freq: "  + CONV.FloatToString(freq);
               UnsignedS testIdNumber =  100000000 * filterIndex  + (50 - level)* 1000000  +  int(freqArray[freqIndex] / 1e6);

               TaskPassed &= DLOG::DLog(testIdNumber,  slot, channel, error, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
            } //for Level
            cout << endl;
         } //For Frequency
      }//for Filter

      //cout << "Next Pin" << endl;
   } //For Pin

   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperVrfTx::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
   ViperBase::CloseCouplerCalFiles();
   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperVrfTx::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}
void ViperVrfTx::plotData(plotStruct plotFFT)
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
   ViperGNUPlotSV  plotSV("Viper Source Calibration");
   plotSV.SetTitle(plotFFT.name);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetXLabel(plotFFT.xLabel);
   plotSV.SetYLabel("dBm");
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data
