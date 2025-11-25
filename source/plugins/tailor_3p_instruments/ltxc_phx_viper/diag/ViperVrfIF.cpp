// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperVrfIF.cpp
// Description: ViperVrfIF DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperVrfIF.h"
#include "ViperGnuPlot.h"
#include "ViperGNUplotSV.h"
//#include "GNUplotSV.h"
                                       



using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperVrfIF::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperVrfIF::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   GetTaskParameter("StartTestID", StartTestID, StartTestID);
   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter plotEnabled not found, defaulting to False" << endl;


   VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperVrfIF::Execute(const utl_IPinML& ipins)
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
   DLOG::DLogTestTitle("ViperVrfIF", StartTestID, EndTestID);

   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid());
   int numPins = Pins.GetNumPins();

   VIPER_TRACE("Open Viper Coupler Cal Files", "");
   OpenCouplerCalFiles(Pins);


   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();

      if (channel > 1) continue; //TODO remove when second channel available

      // Test Pin
      //DSP.Initialize(swgPins);
      VIPER.Initialize();
      UnsignedS N1914Channel = 1;
   //   Initalise_N1914();
  //    CheckStatus_N1914();
  //    ClearErrors_N1914();

      FloatS levelStart = 0;
      FloatS levelStop = -10;
      FloatS levelStep = -1;
      FloatS level(0);

      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_1);






      for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
      {
            double loOffset = 5e6; //CalLOOffset;


            FloatS1D 	I_Array;
            FloatS1D 	Q_Array;
            FloatS1D 	I_Array2;
            FloatS1D 	Q_Array2;



            FloatS tone(5e6);

            //for (int loOffset = 0; loOffset < 80e6; loOffset +=5e6) 
            {

               FloatS startTone(6e6);
               FloatS stopTone(30e6);
               FloatS stepTone(2e6);
            
            for (tone = startTone; tone <= stopTone; tone = tone + stepTone) 
            {

            I_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone);
            Q_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone, MATH.Rad(-90.0));

            I_Array2 = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone+5e6);
            Q_Array2 = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone+5e6, MATH.Rad(-90.0));

            FloatS twoTone = false;

            if (twoTone) 
            {
               I_Array = I_Array + I_Array2;
               Q_Array = Q_Array + Q_Array2;
               //cout<<" Average IArray: " << MATH.Average(I_Array) <<   "\tAverage QArray: "  <<  MATH.Average(Q_Array)   <<endl;;
               MD_MATH.NormalizeToRss(I_Array, Q_Array);

            }


            FloatM freq = freqArray[freqIndex];
            FloatM sampleRate(CalAwgSampleRate);
            FloatM filter(100e6);
            UnsignedS loops(0);
            PinM testPin;
            testPin = Pins[0];
            VIPER_TRACE("level: ", level);
            //Set up the power meter
         //   Configure_N1914(freq[SITE_1], 1, 1, 4);


            VIPER.Connect(testPin,  VIPER_AWG_TO_TX);
            VIPER.Connect(testPin,  VIPER_DIG_TO_RX);


            VIPER_TRACE("Set source. Level: ", -100);
            Viper::SetSource(testPin, freq, -200, I_Array, Q_Array, sampleRate, filter, true, "waveForm", loops);
            Viper::StartSource(testPin);
            TIME.Wait(0.5);

           FloatS refPowerMeterVal;
           // refPowerMeterVal = FloatS(ReadPower_N1914(N1914Channel));

            FloatS refPowermw = MATH.Pow(10, refPowerMeterVal / 10);

            level = 0;

            VIPER_TRACE("Set source. Level: ", level);
            Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter, true, "waveForm", loops);

            Viper::StartSource(testPin);
            TIME.Wait(0.5);

            VIPER_TRACE("Set Measure. Level: ", level - 20);
            Viper::SetMeasure(testPin, freq, level - 20, CalDigSampleRate, loOffset, CalDigNumSamples, 100e6, 256, 0);

            VIPER_TRACE("Start Measure. ", "");
            Viper::StartMeasure(testPin);


            VIPER_TRACE("ReadRFCalFactor. freq: ", freq);
            FloatM rfCalFactor = Viper::ReadRFCalFactor(testPin, freq);
            if (ViperTrace) cout << "RF Cal Factor: " << rfCalFactor << endl;

            FloatM ifCalfactor = Viper::ReadIFCalFactor(testPin, tone + loOffset );
            if (ViperTrace) cout << "IF Cal Factor.IF Frequency: " << tone  <<"\tIF Cal Factor: "<< ifCalfactor  << endl;


            FloatM1D data;
            FloatS1D fftData;
            FloatM1D simData;



            data.Resize(CalDigNumSamples);
            simData.Resize(CalDigNumSamples);

            fftData.Resize(CalDigNumSamples / 2 + 1);
            TIME.Wait((CalDigNumSamples / CalDigSampleRate) * 256 * 1.1);
            Viper::ReadTimeDomain(testPin, data, simData);
            fftData = MATH.PowerFFT(data[SITE_1]); 

            FloatS1D powerData;
            powerData.Resize(CalDigNumSamples / 2 + 1);
            powerData = 10 * MATH.Log((fftData + 1e-21 )*10);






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
               plotFFT.name = "IF Verify. Power FFT. RFFreq: " + CONV.FloatToString(freq) + ".  Tone: " + CONV.FloatToString(tone);
               plotFFT.dataLables.Resize(1);
               plotFFT.dataLables[0] = "Measure WaveForm";
               plotFFT.xLabel = "Frequency";
               plotFFT.yLabel = "dBm";
               plotData(plotFFT);
               VIPER_TRACE("Plot setup", " End");
            } //If plot Enabled








//cout<<"After read Time Domain"<<endl;
            double upperSideBand = loOffset + tone;
            double lowerSideBand = loOffset - tone;
            double carrierBand = loOffset;

            //IntS upperSBBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &upperSideBand);
            IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));

            //IntS lowerSBBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &lowerSideBand);
            IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideBand),  FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));

            //IntS carrierBin  = CalculateBin((int)CalDigNumSamples, CalDigSampleRate, &carrierBand);
            IntS carrierBin  = BinNumberReal(FloatS(carrierBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));

            FloatS upperSBPower = powerData[upperSBBin];
            FloatS lowerSBPower = powerData[lowerSBBin];
            FloatS carrierPower = powerData[carrierBin];

           // cout<<"USB: " << upperSBPower << "\tImage Suppression: " << upperSBPower -  lowerSBPower   << "\tCarrier Supression: " << upperSBPower - carrierPower  <<endl;

            FloatS carrierSupression = upperSBPower - carrierPower;
            FloatS imageSupression = upperSBPower - lowerSBPower;




            if (ViperTrace) 
               cout <<"LO: " << loOffset  <<"\tTone: " << tone + loOffset  <<"\tUpper SB: " << upperSBPower   << "\tLower SB : " << lowerSBPower << "\tCarrier: " << carrierPower <<"\tSuppression: "<<  upperSBPower - lowerSBPower << endl;

            FloatS powerMeterVal;
           // powerMeterVal = FloatS(ReadPower_N1914(N1914Channel));
            FloatS powerMeterValmw = MATH.Pow(10, powerMeterVal / 10);

           // cout<<"Power Meter: " << powerMeterVal  <<endl;



            FloatS compPowerMeterVal(0);
            //Prevent Log Calc error
            if ((powerMeterValmw - refPowermw) <= 0) 
               compPowerMeterVal = 10 * MATH.Log(powerMeterValmw);
            else 
               compPowerMeterVal = 10 * MATH.Log(powerMeterValmw - refPowermw);

            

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


            VIPER_TRACE("Measure: Setting Cal Factor Mux Line", "2");
            ViperCouplerCalObject->SelectMuxLine(2);
            VIPER_TRACE("Measure: Getting Cal Factor", "");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, freq[SITE_1], RF_S21);
            if (ViperTrace)   cout << "Frequency: " << freq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS msrCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
            VIPER_TRACE("msrCouplerCalFactor ", msrCouplerCalFactor);

            VIPER_TRACE("Measure: Setting Cal Factor Mux Line", "3");
            ViperCouplerCalObject->SelectMuxLine(3);
            VIPER_TRACE("Measure: Getting Cal Factor", "");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, freq[SITE_1], RF_S21);
            if (ViperTrace)   cout << "Frequency: " << freq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS msrCouplerCalFactor1 = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
            VIPER_TRACE("msrCouplerCalFactor1 ", msrCouplerCalFactor1);


            //cout<<"RF CalFactor: " << rfCalFactor[SITE_1]  << "\tIF Cal Factor: "<< ifCalfactor[SITE_1] <<endl;

            FloatS calMeasureLevel = upperSBPower  + rfCalFactor[SITE_1] + ifCalfactor[SITE_1] + msrCouplerCalFactor - msrCouplerCalFactor1;


            FloatS levelAtRX = level - srcCouplerCalFactor + msrCouplerCalFactor;

            FloatS error = levelAtRX - calMeasureLevel;








            //Get Limits
            char limitName[100] = "ViperVrfIFLimit";
            double expected = 0.0;
            double loLimit = -1.0;
            double hiLimit = +1.0;
            GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            char baseLimitName[100] = "ViperVrfIFLimit";


            if (twoTone)
            {
                  expected = expected+6;
                  loLimit = loLimit+6;
                  hiLimit = hiLimit+6;
            }


            StringS dLogString = "Viper IF Verify. Level: " +  CONV.FloatToString(level) + ". Freq: "  + CONV.FloatToString(freq) + ". Tone: " + CONV.FloatToString(tone + loOffset);
            UnsignedS testIdNumber =  10000000   +  int(tone/1e6) * 100000 +  int(freqArray[freqIndex] / 1e6);
            TaskPassed &= DLOG::DLog(testIdNumber,  slot, channel, error, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR





            expected = 65.0;
            loLimit =  40.0;
            hiLimit = 150.0;
            dLogString = "Viper IF Verify. Carrier Supression. Freq: "  + CONV.FloatToString(freq) + ". Tone: " + CONV.FloatToString(tone + loOffset);
            testIdNumber =  11000000   +  int(tone/1e6) * 10000 +  int(freqArray[freqIndex] / 1e5);
            TaskPassed &= DLOG::DLog(testIdNumber,  slot, channel, carrierSupression, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR


            dLogString = "Viper IF Verify. Image Supression. Freq: "  + CONV.FloatToString(freq) + ". Tone: " + CONV.FloatToString(tone + loOffset);
            testIdNumber =  12000000   +  int(tone/1e6) * 10000 +  int(freqArray[freqIndex] / 1e5);
            TaskPassed &= DLOG::DLog(testIdNumber,  slot, channel, imageSupression, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR








            }//for tone
             cout << endl;
            }//for LOOffset

         cout << endl;
      } //For Frequency

      cout << "Next Pin" << endl;
   } //For Pin

   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperVrfIF::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
   ViperBase::CloseCouplerCalFiles();
   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperVrfIF::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}
void ViperVrfIF::plotData(plotStruct plotFFT)
{

   FloatS2D plotArray;
   StringS1D plotArrayLables;

   VIPER_TRACE("Viper IF Verify", "Begin Plot Data");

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


   VIPER_TRACE("Viper IF Verify", "Generate the plot");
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
