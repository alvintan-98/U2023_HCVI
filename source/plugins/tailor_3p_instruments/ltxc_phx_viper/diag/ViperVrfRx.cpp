// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperVrfRx.cpp
// Description: ViperVrfRx DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperVrfRx.h"
#include "ViperGnuPlot.h"
#include "ViperGNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperVrfRx::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperVrfRx::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   GetTaskParameter("StartTestID", StartTestID, StartTestID);
   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter plotEnabled not found, defaulting to False" << endl;
   VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperVrfRx::Execute(const utl_IPinML& ipins)
{
   VIPER_TRACE("Execute", "Begin");


   //Plotting
   plotStruct  plotCalFactor;
   plotCalFactor.name = "Viper TX Verify";
   plotCalFactor.yLabel = "Frequency";
   plotCalFactor.xLabel = "dBm";

   plotCalFactor.yDataArray.Resize(1000);
   plotCalFactor.xDataArray.Resize(1000);
   plotCalFactor.dataLables.Resize(1000);


   if (SetupTaskPassed == false) return (DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle("ViperVrfRx", StartTestID, EndTestID);



   DSP.DeleteAllWaveforms();


   if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
   ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);



   if (ViperTrace) cout<<"Setup Viper Freq List"<<endl;
   FloatS1D freqArray;
   for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
   {

      PinM pinMsr = (*ViperFreqListIterator).Ports[0];
      IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
      freqArray.Resize(numFreqs);
      freqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
   }

   if (ViperTrace) cout << "Number of frequencies: " << freqArray.GetSize() << endl;




   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();
      if (ViperTrace) cout<<"Viper Slot: "<< slot  <<endl;
      if (ViperTrace) cout<<"Viper channel: "<< channel  <<endl;



   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid());
   if (ViperTrace) cout<<"Viper Pins: "<< Pins  <<endl;

   int numPins = Pins.GetNumPins();
   if (ViperTrace) cout<<"Number of Pins: "<< numPins  <<endl;


   VIPER_TRACE("Open Viper Coupler Cal Files", "");
   OpenCouplerCalFiles(Pins);

      if (channel > 1) continue; //TODO remove when second channel available


      VIPER.Initialize();
      UnsignedS N1914Channel = 1;
      Initalise_N1914();
      CheckStatus_N1914();
      ClearErrors_N1914();

      FloatS levelStart = 5;
      FloatS levelStop = -40;
      FloatS levelStep = -5;

      if (ViperTrace) cout<<"Terminate Clock Pins, Pin 1"  <<endl;
      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[0], VIPER_REFCLK_2);
      VIPER.TerminateClock(Pins[0], VIPER_TX);
      VIPER.TerminateClock(Pins[0], VIPER_RX);

      if (ViperTrace) cout<<"Terminate Clock Pins, Pin 2"  <<endl;
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_1);
      VIPER.TerminateClock(Pins[1], VIPER_REFCLK_2);
      VIPER.TerminateClock(Pins[1], VIPER_TX);
      VIPER.TerminateClock(Pins[1], VIPER_RX);


      for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
      {
         for (FloatS  level = levelStart; level >= levelStop; level = level + levelStep)
         {

            FloatS1D 	I_Array;
            FloatS1D 	Q_Array;

ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();

FloatS tone(calSettings.CalAWGTone);
double loOffset = 1e6;//CalLOOffset;





            I_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone);
            Q_Array = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone, MATH.Rad(-90.0));


            FloatM freq = freqArray[freqIndex];
            FloatM sampleRate(CalAwgSampleRate);
            FloatM filter(100e6);
            UnsignedS loops(0);
            PinM testPin;
            testPin = Pins[0];


            if (ViperTrace) cout<<"Viper TestPin: "<< testPin  <<endl;

            VIPER_TRACE("Set Source Carrier Freq", freq[SITE_1]);
            VIPERDIAG.SetCarrierFrequency(testPin, freq[SITE_1]);

            VIPER_TRACE("Set Measure Freq", freq[SITE_1]);
            VIPERDIAG.SetLOFrequency(testPin, freq[SITE_1] - loOffset);

            VIPER.Connect(testPin,  VIPER_AWG_TO_TX);
            VIPER.Connect(testPin,  VIPER_DIG_TO_RX);

            VIPER_TRACE("Set source. Level: ", level);
            Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter, true, "waveForm", loops);



/*Test reload waveform
            cout<<endl<<endl;
            Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter, false, "waveForm", loops);
            cout<<endl<<endl;

            Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter, true, "waveForm", loops);
            cout<<endl<<endl;

FloatM myFreq = freqArray[1];
            Viper::SetSource(testPin, myFreq, level, I_Array, Q_Array, sampleRate, filter, true, "waveForm", loops);
            cout<<endl<<endl;

                    Viper::SetSource(testPin, myFreq, level, I_Array, Q_Array, sampleRate, filter, false, "waveForm", loops);    
            cout<<endl<<endl;

            Viper::SetSource(testPin, freq, level, I_Array, Q_Array, sampleRate, filter, false, "waveForm", loops);
cout<<endl<<endl;

*/

            if (ViperTrace) cout<<"start_source"<<endl;
            Viper::StartSource(testPin);
            TIME.Wait(0.5);


/*Test cal factor retrevial
            for (FloatS testLevel = 10; testLevel > -70; testLevel = testLevel-5)
            {
               cout<<"Set Measure. Level: "<< testLevel  <<endl;
               Viper::SetMeasure(testPin, freq,testLevel, CalDigSampleRate, loOffset, CalDigNumSamples, 150e6, 256, 0);
               FloatM rfCalFactor = Viper::ReadRFCalFactor(testPin, freq);
               cout << "RF Cal Factor. Frequency: "<<freq <<"\tRF CalFactor: " << rfCalFactor << endl;
            }
*/




            VIPER_TRACE("Set Measure. Level: ", level - 20);
            Viper::SetMeasure(testPin, freq, level - 20, CalDigSampleRate, loOffset, CalDigNumSamples, 150e6, 256, 0);
            Viper::StartMeasure(testPin);

            FloatM rfCalFactor = Viper::ReadRFCalFactor(testPin, freq);
            if (ViperTrace) 
               cout << "RF Cal Factor. Frequency: "<<freq <<"\tRF CalFactor: " << rfCalFactor << endl;

            FloatM ifCalfactor = Viper::ReadIFCalFactor(testPin, tone + loOffset);
            if (ViperTrace) 
               cout << "IF Cal Factor.IF Frequency: " << tone + loOffset <<"\tIF Cal Factor: "<< ifCalfactor  << endl;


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
            powerData = 10 * MATH.Log((fftData +1e-21) * 10);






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
               plotFFT.yLabel = "dBm";
               plotData(plotFFT);
               VIPER_TRACE("Plot setup", " End");
            } //If plot Enabled


            double upperSideBand = loOffset + tone;
            double lowerSideBand = loOffset - tone;
            double carrierBand = loOffset;


            IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
            IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideBand),  FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
            IntS carrierBin  = BinNumberReal(FloatS(carrierBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));

            FloatS upperSBPower = powerData[upperSBBin];
            FloatS lowerSBPower = powerData[lowerSBBin];
            FloatS carrierPower = powerData[carrierBin];


            if (ViperTrace) 
               cout <<"Level: " << level  <<"\tUpper SB: " << upperSBPower   << "\tlowerSBPower: " << lowerSBPower << "\tCarrier: " <<  carrierPower <<endl;
/*
            FloatS powerMeterVal;
            powerMeterVal = FloatS(ReadPower_N1914(N1914Channel));
            FloatS powerMeterValmw = MATH.Pow(10, powerMeterVal / 10);
*/
            FloatS1D tempData;


            VIPER_TRACE("Source: Setting Cal Factor Mux Line", "1");
            ViperCouplerCalObject->SelectMuxLine(1);
            VIPER_TRACE("Source: Getting Cal Factor", "1");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, freq[SITE_1], RF_S21);
            if (ViperTrace)   cout << "Frequency: " << freq[SITE_1]  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS srcCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
            VIPER_TRACE("srcCouplerCalFactor", srcCouplerCalFactor);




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




                                                                                                  //these are needed to relate cal factor of the test port to the cal port.
            FloatS calMeasureLevel = upperSBPower  + rfCalFactor[SITE_1]  + ifCalfactor[SITE_1] + msrCouplerCalFactor - msrCouplerCalFactor1 ;

            

            //Get the source level at the RX
            FloatS levelatRX =   level - srcCouplerCalFactor + msrCouplerCalFactor;

            FloatS error = levelatRX - calMeasureLevel;

             if (ViperTrace)           
                cout << "Src Level: " <<  level  <<  "\tusb Power: " << upperSBPower<<"\tsrcCouplerCalFactor: "<< srcCouplerCalFactor     << "\tmsrCouplerCalFactor: " << msrCouplerCalFactor << "\tmsrCouplerCalFactor1: " << msrCouplerCalFactor1 << "\tMeasure RF Cal Factor: " << rfCalFactor[SITE_1]  << "\tIf cal Factor: "<<ifCalfactor[SITE_1] <<"\terror: " << error << endl;

            // Determine Value
            double value = 0.1; 
            VIPER_TRACE("value", value);

            // Get Limits
            StringS limitName;

            if (level > 0)
               limitName = "ViperVrfRxLimit2";
            else
               limitName = "ViperVrfRxLimit1";


            double expected = 0.0;
            double loLimit = -1.0;
            double hiLimit = +1.0;
            GetTaskLimits(limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit);

            // Datalog
            DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
            DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_DB;
            StringS comment = "ViperVrfRx. Level: " + level + "\tFreq: " +  freq[SITE_1];

            UnsignedS testIdNumber =  10000000   + int(60 -level)*100000 +   int(freqArray[freqIndex] / 1e6);
            TaskPassed &= DLOG::DLog(testIdNumber,  slot, channel, error, expected, loLimit, hiLimit, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

         } //Level
      } //Frequency
   } //Pin

   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperVrfRx::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
   ViperBase::CloseCouplerCalFiles();
   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperVrfRx::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}
void ViperVrfRx::plotData(plotStruct plotFFT)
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

