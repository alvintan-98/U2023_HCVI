// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalRx.cpp
// Description: ViperCalRx DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalRx.h"
#include "ViperGnuPlot.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalRx::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalRx::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   GetTaskParameter("StartTestID", StartTestID, StartTestID);
   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter CP_GainSweepStep not found, defaulting to False" << endl;
   VIPER_TRACE("TaskSetup", "End");
}


//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalRx::Execute(const utl_IPinML& ipins)
{

   VIPER_TRACE("Execute", "Begin");

   // test Title
   DLOG::DLogTestTitle("ViperCalRx", StartTestID, EndTestID);

   // loop through pins
   PinML viperPins  = UTL_GetPinMLFromPgid(ipins.GetPgid());


   if (ViperTrace) std::cout << "s2pPins: " << viperPins[0].GetName() << ",  " <<  viperPins[1].GetName() << std::endl;


   VIPER_TRACE("Open Viper Coupler Cal Files", "");
   OpenCouplerCalFiles(viperPins);



   int numPins = viperPins.GetNumPins();
   int pinIndex = 0;
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();
      VIPER_TRACE("Slot", slot);
      VIPER_TRACE("Channel", channel);



      if (channel > 1) continue; //TODO remove when second channel available


      ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();


      FloatS toneFrequency = calSettings.CalAWGTone;
      VIPER_TRACE("toneFrequency", toneFrequency);

      if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
      ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);


      FloatS1D freqArray;

      for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
      {

         PinM pinMsr = (*ViperFreqListIterator).Ports[0];
         IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
         freqArray.Resize(numFreqs);
         freqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
      }

      VIPER_TRACE("Viper TX DC Cal. Num freqs", freqArray.GetSize());

      FloatM1D capture;
      FloatS tonepower;
      FloatS usbpower;
      FloatS lsbpower;

      FloatS IOffsetCoarse = 0;
      FloatS IOffsetFine = 0;
      FloatS QOffsetCoarse = 0;
      FloatS QOffsetFine = 0;
      FloatS IBalanceOffset = 0;
      FloatS QBalanceOffset = 0;

      PinMLIter PinIter = viperPins.Begin();
      PinM swgPinI = "Slot2_AWG_1_BP";
      PinM swgPinQ = "Slot2_AWG_2_BP";
      PinML   swgPins = swgPinI + swgPinQ;
      PinM digPin = "Slot3_DIG_1_BP";

      FloatS level = 1;
      FloatS dighsbFilter;
      VIPER_TRACE("Awg I Pin", swgPinI.GetName());
      VIPER_TRACE("Awg Q Pin", swgPinQ.GetName());

      GetTaskParameter("StartTestID", StartTestID, StartTestID);
      VIPER_TRACE("StartTestID", StartTestID);


      IntS testID;
      IntS baseTestID = 300000000; //StartTestID;
      StringS dLogString;
      StringS limitStr;
      double limitTarget = 0.0;
      double lowLimit = -1.0;
      double highLimit = 1.0;
      char limitName[100] = "ViperCalTxDCLimit";


      //Plotting
      FloatS1D plotdata;

      UnsignedS N1914Channel = 1;
      Initalise_N1914();
      CheckStatus_N1914();
      ClearErrors_N1914();

      DSP.Initialize(swgPins);
      DSP.Initialize(digPin);
      VIPER.Initialize();
      VIPER_TRACE("Viper TX DC Cal", "Connect AWG");
      VIPER.Connect(viperPins[0],  VIPER_AWG_TO_TX);
      VIPER.Connect(viperPins[0],  VIPER_DIG_TO_RX);


      VIPER_TRACE("Create Waveforms", "");
      FloatS1D IWaveForm, QWaveForm;
      IWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1, toneFrequency);
      QWaveForm = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1, toneFrequency, MATH.Rad(-90.0));
      MD_MATH.NormalizeToRss(IWaveForm, QWaveForm);


      GetViperMsrPaths();
/*
cout << "rxBBAttenCoarsePaths2[0]: " <<rxBBAttenCoarsePaths2[0] << endl;
cout << "rxBBAttenCoarsePaths2[1]: " <<rxBBAttenCoarsePaths2[1] << endl;
cout << "rxBBAttenCoarsePaths2[2]: " <<rxBBAttenCoarsePaths2[2] << endl;
*/

      for (int pathIndex = 0; pathIndex < VIPER_MAX_MSR_PATHS; ++pathIndex)
      {

         FloatS sourceLevel;
         switch (pathIndex)
         {
         case 0:
            sourceLevel = -10;
            limitStr = "ViperRxRFCalP0";
            break;
         case 1:
            sourceLevel = -20;
            limitStr = "ViperRxRFCalP1";
            break;
         case 2:
            sourceLevel = -30;
            limitStr = "ViperRxRFCalP2";
            break;
         default:
            sourceLevel = 0;
            limitStr = "ViperRxRFCalP2";
         }


         VIPER_TRACE("Viper Set The Receive Path. Path Index", pathIndex);
         VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], rxIFAttenPaths[pathIndex]);
         VIPER_TRACE("Viper Set The Receive Path. rxIFAttenPaths",  rxIFAttenPaths[pathIndex]);
         VIPERDIAG.SetRxIfFilterIndex(viperPins[pinIndex], rxIFFilterPaths[pathIndex]);
         VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], rxBBHPFilterPaths[pathIndex], rxBBLPFilterPaths[pathIndex]);
         VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndex], rxBBAttenCoarsePaths2[pathIndex]);
         VIPER_TRACE("Viper Set The Receive Path. rxBBAttenCoarsePaths1",  rxBBAttenCoarsePaths1[pathIndex]);
         VIPER_TRACE("Viper Set The Receive Path. rxBBAttenCoarsePaths2",  rxBBAttenCoarsePaths2[pathIndex]);



         VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndex], rxBBAttenFinePaths[pathIndex]);
         VIPER_TRACE("Viper Set The Receive Path. rxBBAttenFinePaths",  rxBBAttenFinePaths[pathIndex]);

         dighsbFilter = digHsbFilterPaths[pathIndex];



         int srcPathIndex =  1;

         ViperDiag::SOURCE_SETTINGS sourceSettings = ViperDiag::GetSourceSettings(srcPathIndex);
         FloatS awgFilter = sourceSettings.AWGFilter;









         IntS index = 0;
         for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
         {
            VIPER_TRACE("Test Frequency", freqArray[freqIndex]);

            if (freqArray[freqIndex] < 5.7e10 || freqArray[freqIndex] >  6.6e10) continue;

            double rffreq = freqArray[freqIndex];




            if (ViperTrace) cout << endl << "Frequency: "  << freqArray[freqIndex] << endl;


            //Set up the power meter
            IntS pmAverages = 4;
            Configure_N1914(rffreq, 1, pmAverages, 4);


            //Getting cable calfactors
            FloatS1D tempData(2);
            tempData[0] = 0;
            tempData[1] = 0;
            VIPER_TRACE("Source: Setting Cal Factor Mux Line", "");
            ViperCouplerCalObject->SelectMuxLine(1);
            VIPER_TRACE("Source: Getting Cal Factor", "1");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, rffreq, RF_S21);
            if (ViperTrace)   cout << "Frequency: " << rffreq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS srcCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));
               VIPER_TRACE("srcCouplerCalFactor", srcCouplerCalFactor);


            VIPER_TRACE("Measure: Setting Cal Factor Mux Line", "2");
            ViperCouplerCalObject->SelectMuxLine(2);
            VIPER_TRACE("Measure: Getting Cal Factor", "");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, rffreq, RF_S21);
            if (ViperTrace)   cout << "Frequency: " << rffreq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS msrCouplerCalFactor = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));



            VIPER_TRACE("Measure: Setting Cal Factor Mux Line", "3");
            ViperCouplerCalObject->SelectMuxLine(3);
            VIPER_TRACE("Measure: Getting Cal Factor", "");
            tempData = ViperCouplerCalObject->GetRIPair(SITE_1, 0, rffreq, RF_S21);
            if (ViperTrace)   cout << "Frequency: " << rffreq  << "\tReal: " << tempData[0] << "\tImag: " << tempData[1] << endl;
            FloatS msrCouplerCalFactor1 = 20 * log10(MATH.Sqrt(tempData[0] * tempData[0] + tempData[1] * tempData[1]));



            //FloatS msrCouplerCalFactor = 10 * log10(((tempData[0] * tempData[0] + tempData[1] * tempData[1])/50) *1000); //dBm






            VIPER_TRACE("msrCouplerCalFactor ", msrCouplerCalFactor);
            VIPER_TRACE("msrCouplerCalFactor1 ", msrCouplerCalFactor1);


            VIPER_TRACE("Set Source Carrier Freq", rffreq);
            VIPERDIAG.SetCarrierFrequency(viperPins[pinIndex], rffreq);

            VIPER_TRACE("Set Measure Freq", rffreq);
            VIPERDIAG.SetLOFrequency(viperPins[pinIndex], rffreq); 

            TIME.Wait(0.25);
            BoolM srcLocked;
            BoolM msrLocked;

            srcLocked = VIPERDIAG.IsSourceLocked(viperPins[pinIndex]);
            msrLocked = VIPERDIAG.IsMeasureLocked(viperPins[pinIndex]);

            if (!srcLocked[SITE_1])
            {
               cout << "Source PLL not Locked" << endl;
            }

            if (!msrLocked[SITE_1])
            {
               cout << "Measure PLL not Locked" << endl;
            }

            //Ref measurement

            //set source to -100dB
            Viper::SetSource(viperPins[pinIndex], rffreq, -100, IWaveForm, QWaveForm, CalAwgSampleRate, awgFilter, true, "waveForm", 0);
            //SetCalibratedSource(viperPins[pinIndex], IWaveForm, QWaveForm, CalAwgSampleRate, rffreq, awgFilter, -100);
            FloatS refPowerMeterdB = FloatS(ReadPower_N1914(N1914Channel));
            FloatS refPowerMetermw = MATH.Pow(10, refPowerMeterdB / 10);


            VIPER_TRACE("Set Calibrated Source", "");
            Viper::SetSource(viperPins[pinIndex], rffreq, sourceLevel, IWaveForm, QWaveForm, CalAwgSampleRate, awgFilter, true, "waveForm", 0);
            Viper::StartSource(viperPins[pinIndex]);
            TIME.Wait(1);

            FloatS powerMeterdB;
            FloatS powerMeterdBraw = FloatS(ReadPower_N1914(N1914Channel));
            FloatS powerMeterdBrawmw = MATH.Pow(10, powerMeterdBraw / 10);
            FloatS adjustedPowermw = powerMeterdBrawmw - refPowerMetermw;
            if (adjustedPowermw > 0) powerMeterdB = 10 * MATH.Log(adjustedPowermw  + 1e-21);
            else powerMeterdB = powerMeterdBraw;



            VIPER_TRACE("CaptureWaveForm", "");

            IntS NumberOfAverages;
            if (sourceLevel < -30) NumberOfAverages = 512;
            else NumberOfAverages = CalNumberOfAverages;

            if (ViperTrace)
            {
               VIPER_TRACE("Tx registers After Path Set", "");
               VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], true);
               VIPER_TRACE("Rx registers After Path Set", "");
               VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], false);

            }

            capture = Capture(digPin, CalDigSampleRate, CalDigNumSamples, NumberOfAverages,  dighsbFilter,  level);

            FloatS1D pwrFFT = MATH.PowerFFT(capture[SITE_1]); 

            FloatS1D fdallI = 10.0 * MATH.Log((pwrFFT +1e-21) * 10 ); //dBm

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
                  plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (fdallI.GetSize() - 1));
                  plotFFT.yDataArray[n + 1] = fdallI[n];
               }
               plotFFT.name = "RxCal. Power FFT. RFFreq: " + CONV.FloatToString(rffreq);
               plotFFT.dataLables.Resize(1);
               plotFFT.dataLables[0] = "Measure WaveForm";
               plotFFT.xLabel = "Frequency";
               plotFFT.yLabel = "dBm";
               plotData(plotFFT);
               VIPER_TRACE("Plot setup", " End");
            } //If plot Enabled

            IntS usbBin = BinNumberReal(FloatS(toneFrequency), FloatS(CalDigSampleRate), UnsignedS(CalDigNumSamples));

            if (ViperTrace)  cout << "usbBin: " <<  usbBin <<  endl;
            usbpower = fdallI[usbBin]; //dBm

            if (ViperTrace)  cout << "Source Level: " <<  sourceLevel << "\tusbpower: " << usbpower   << "\tmsrCouplerCalFactor: " << msrCouplerCalFactor << endl;


            //sourceLevel in dBm. calfactor in dBm
            double srcLevelAtRx = sourceLevel + msrCouplerCalFactor - srcCouplerCalFactor;   //dBm

            if (ViperTrace)  cout << "srcLevelAtRx dBm:  " << srcLevelAtRx  <<  endl;



            

            double calFactordBM = srcLevelAtRx - usbpower;  //dBm

            double calFactordBMTestPort = calFactordBM - msrCouplerCalFactor + msrCouplerCalFactor1;




            double calFactor = 20*MATH.Log(MATH.Pow(FloatS(10.0),FloatS((calFactordBMTestPort+1e-21)/10)/20));   //dB
            


//cout<< "Source Level: " <<  sourceLevel << "\tusbPower dBm: " << usbpower << "\tmsrCouplerCalFactor:  " << msrCouplerCalFactor << "\tcalFactordBM: " << calFactordBM << "\tcalFactor: " << calFactor <<endl; 




            //Dlog
            testID =    baseTestID +   pathIndex * 10000000 +    int(freqArray[freqIndex] / 1e6);
            dLogString = "Viper RX RF Cal. Msr Path: " + CONV.IntToString(pathIndex) + ". Freq: "  + CONV.FloatToString(freqArray[freqIndex] / 1e6);
            GetTaskLimits(limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
            TaskPassed &= DLOG::DLog(testID,  slot, channel, calFactordBMTestPort, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR



            VIPER_TRACE("SetCalFactor: ", calFactor);
            //save CalFactor
            SetCalFactor(VIPER_COEFFICIENT_MSR_RF, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, freqArray[freqIndex], &calFactordBMTestPort);
         } //freqIndex

         DLOG::DLogTestMessage(0, "");
      } //For path
      ++pinIndex;
   } //pin index








   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");
   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}












//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalRx::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");
   CalObj->Save(true, CalPassed, true);
   ViperBase::CloseCouplerCalFiles();
   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalRx::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}











void ViperCalRx::plotData (plotStruct plotFFT)
{

FloatS2D plotArray;
StringS1D plotArrayLables;

VIPER_TRACE("Viper TX Cal", "Begin Plot Data");

         plotArray.Resize(2,plotFFT.yDataArray.GetSize()+1);
         plotArrayLables.Resize(2);

         //for multiline plots use nested for
         plotArrayLables[0] = plotFFT.xLabel;
         plotArrayLables[1] = plotFFT.yLabel;
         for (int x = 0; x < plotFFT.yDataArray.GetSize();++x)
         {
            plotArray[0][x]= plotFFT.xDataArray[x];         //col 0 always x axis data
            plotArray[1][x]= plotFFT.yDataArray[x];
         }


         VIPER_TRACE("Viper TX Cal", "Generate the plot");
         StringS TesterNameString = getenv("LTX_TESTER");
         ViperGNUPlotSV  plotSV("Viper Source Calibration");
         plotSV.SetTitle(plotFFT.name );
         plotSV.SetBinaryDataFileMode(false);
         plotSV.SetPersist(true);
         plotSV.SetXLabel(plotFFT.xLabel);
         plotSV.SetYLabel("dBm");
         plotSV.SetLinesPointsStyle(0);
         plotSV.PlotXY(plotArray, plotArrayLables);
         plotSV.Close();

}//Plot data

