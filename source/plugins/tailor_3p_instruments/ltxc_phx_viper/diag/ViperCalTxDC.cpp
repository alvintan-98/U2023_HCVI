// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalTxDC.cpp
// Description: ViperCalTxDC DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"
#include "ViperHardware.h"

#include "ViperCalTxDC.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalTxDC::InitParams(const utl_IPinML& ipins)
{
  VIPER_TRACE("InitParams", "Begin");

  VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalTxDC::TaskSetup(const utl_IPinML& ipins)
{
  VIPER_TRACE("TaskSetup", "Begin");

  if (!GetCharParameter("CP_plotEnabled", plotEnabled))
    cout << "Internal Error: Characaterization Parameter CP_plotEnabled not found, defaulting to " << false << endl;
  if (!GetTaskParameter("StartTestID", StartTestID, StartTestID))
    cout << "Internal Error: Characaterization Parameter StartTestID not found, defaulting to " << StartTestID << endl;

  VIPER_TRACE("StartTestID", StartTestID);
  VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalTxDC::Execute(const utl_IPinML& ipins)
{
  VIPER_TRACE("Execute", "Begin");

  if (SetupTaskPassed == false)
    return (DIAGSTATUS_FAIL);
  TaskPassed = true;



  DLOG::DLogTestTitle("ViperCalTxDC", StartTestID, EndTestID);
  DSP.Initialize(swgPins);
  DSP.Initialize(digPin);
  VIPER.Initialize();

  // loop through pins
  PinML viperPins = UTL_GetPinMLFromPgid(ipins.GetPgid());


  int numPins = viperPins.GetNumPins();
  int pinIndex = 0;
  for (utl_IPinMLIter ipinIter = ipins.Begin() ; !ipinIter.End() ; ++ipinIter)
  {
    int slot = (*ipinIter).GetBoardSlot();
    int channel = (*ipinIter).GetBoardChannel();
    VIPER_TRACE("Slot", slot);
    VIPER_TRACE("Channel", channel);

    if (channel > 1)
      continue; //TODO remove when second channel available
    ViperDiag::Cal_SETTINGS calSettings = VIPERDIAG.GetCalSettings();
    FloatS toneFrequency = 5e6;
    VIPER_TRACE("toneFrequency", toneFrequency);

    if (ViperTrace)
      cout << "Getting Port List RF_SOURCE_NOISE" << endl;
    ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);

    FloatS1D freqArray;

    FloatS1D tempfreqArray;


    if (ViperTrace)
      cout << "After Getting Port List RF_SOURCE_NOISE" << endl;
    for (ViperFreqListIterator = ViperFreqList.begin() ; ViperFreqListIterator != ViperFreqList.end() ; ++ViperFreqListIterator)
    {
      PinM pinMsr = (*ViperFreqListIterator).Ports[0];
      IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
      tempfreqArray.Resize(numFreqs);
      if (channel == 1)
        tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
      else
        tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_2];
    }

    freqArray.Resize(tempfreqArray.GetSize() + 1);
    freqArray[0] = tempfreqArray[0] - calSettings.CalAWGTone;
    for (int n = 1 ; n <= tempfreqArray.GetSize() ; ++n)
    {

      freqArray[n] = tempfreqArray[n - 1];
      if (ViperTrace)
        cout << "Frequency:" << freqArray[n] << endl;
    }



    VIPER_TRACE("Viper TX DC Cal. Num freqs", freqArray.GetSize());
    FloatM1D capture;

    FloatS dcStart = -0.10;
    FloatS dcStop = +0.10;
    FloatS dcStep = 0.0005;
    FloatS tonepower;
    FloatS usbpower;
    FloatS lsbpower;

    FloatS IOffsetCoarse = 0;
    FloatS IOffsetFine = 0;
    FloatS QOffsetCoarse = 0;
    FloatS QOffsetFine = 0;
    FloatS dspGain = 1.0;
    FloatS IBalanceOffset = 0;
    FloatS QBalanceOffset = 0;

    PinM swgPinI;
    PinM swgPinQ;
    PinML swgPinIs;
    PinML swgPinQs;
    PinML digPins;


    if (!SYS.TesterSimulated())
    {
      // Tester code
      VIPER_TRACE("Viper Get Pins", "");
      swgPinIs = VIPERDIAG.GetSrcDspPinI();
      swgPinQs = VIPERDIAG.GetSrcDspPinQ();
      swgPinI = swgPinIs[channel - 1];
      swgPinQ = swgPinQs[channel - 1];
      swgPins = swgPinI + swgPinQ;
      digPins = VIPERDIAG.GetMsrDspPinI();
      digPin = digPins[channel - 1];
    }
    else
    {
      // Simulator code
      PinM swgPinI = "Slot2_AWG_1_AP";
      PinM swgPinQ = "Slot2_AWG_1_AN";
      digPin = "Slot3_DIG_1_BP";

    }


    FloatS level = 1;
    FloatS dighsbFilter;


    VIPER_TRACE("Awg I Pin", swgPinI.GetName());
    VIPER_TRACE("Awg Q Pin", swgPinQ.GetName());

    IntS testID;
    IntS baseTestID = StartTestID;
    StringS dLogString;
    StringS limitStr;
    double limitTarget = 0.0;
    double lowLimit = -1.0;
    double highLimit = 1.0;
    char limitName[100] = "ViperVrfTxDCLimit";

    //Plotting
    plotStruct plotCalFactor;
    FloatS1D plotdataArray;



    VIPER.Disconnect(viperPins[pinIndex]);

    VIPER_TRACE("Viper TX DC Cal", "Connect AWG");
    VIPER.Connect(viperPins[pinIndex], VIPER_AWG_TO_TX);
    VIPER.Connect(viperPins[pinIndex], VIPER_DIG_TO_RX);

    VIPER_TRACE("Create Waveforms", "");
    FloatS1D iArray, qArray;
    iArray = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, toneFrequency);
    qArray = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, toneFrequency, MATH.Rad(-90.0));
    MD_MATH.NormalizeToRss(iArray, qArray);

    //GetViperSrcPaths();
    GetViperMsrPaths();
    ViperDiag::SOURCE_SETTINGS sourceSettings;
    double calLevel = -30; //-10;
    for (int pathIndex = 0 ; pathIndex < VIPER_MAX_SRC_PATHS ; ++pathIndex)
    {


      sourceSettings = ViperDiag::GetSourceSettings(pathIndex + 1);

      VIPER_TRACE("Viper Set The Transmit Path", "");
      VIPERDIAG.SetTxIfAttenIndex(viperPins[pinIndex], sourceSettings.IFAttenuator);
      VIPERDIAG.SetTxIfFilterIndex(viperPins[pinIndex], sourceSettings.IFFilter);
      FloatS awgRange = sourceSettings.AWGRange;
      FloatS awgFilter = sourceSettings.AWGFilter;
      FloatS awgWaveFormGain = sourceSettings.AWGWaveformGain;
      awgWaveFormGain = awgWaveFormGain * MATH.Pow(FloatS(10.0), FloatS(calLevel / 20));

      VIPER_TRACE("Viper Set The Receive Path", "");
      int pathIndexReceive = 1;
      //VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], rxIFAttenPaths[pathIndexReceive]);
      VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], 0);
      VIPERDIAG.SetRxIfFilterIndex(viperPins[pinIndex], rxIFFilterPaths[pathIndexReceive]);



      //VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], rxBBHPFilterPaths[pathIndexReceive], rxBBLPFilterPaths[pathIndexReceive]);
      VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], 2, 3);


      //VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndexReceive], rxBBAttenCoarsePaths2[pathIndexReceive]);
      VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndexReceive], 0);


      //VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndexReceive], rxBBAttenFinePaths[pathIndexReceive]);
      VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndexReceive], 0);

      dighsbFilter = 40e6;

      IntS index = 0;
      for (int freqIndex = 0 ; freqIndex < freqArray.GetSize() ; ++freqIndex)
      {

        VIPER_TRACE("Test Frequency", freqArray[freqIndex]);
        if (freqArray[freqIndex] < 5.7e10 || freqArray[freqIndex] > 6.6e10)
          continue;

        double rffreq = freqArray[freqIndex];


        VIPER_TRACE("Set Source Carrier Freq", rffreq);
        VIPERDIAG.SetCarrierFrequency(viperPins[pinIndex], rffreq);

        VIPER_TRACE("Set Measure Freq", rffreq - CalLOOffset);
        VIPERDIAG.SetLOFrequency(viperPins[pinIndex], rffreq - CalLOOffset);

        TIME.Wait(0.005);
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




        FloatS1D IBalanceOffSetArray;
        FloatS1D QBalanceOffSetArray;





        IntS bestIBalanceIndex;
        IntS bestQBalanceIndex;




        FloatS bestIBalanceOffset = 0;
        FloatS bestQBalanceOffset = 0;
        double minpow = 9999.9;
        double ofpow = 0.0;

        IntS numSteps = 20;
        FloatS IStart = -0.1;
        FloatS IStop = +0.1;
        FloatS IStep = (IStop - IStart) / (numSteps);
        FloatS QStart = -0.1;
        FloatS QStop = +0.1;
        FloatS QStep = (QStop - QStart) / (numSteps);
        IBalanceOffSetArray.Resize(numSteps + 1);
        QBalanceOffSetArray.Resize(numSteps + 1);




        for (int loop = 0 ; loop < 5 ; ++loop)
        {




          //for I and Q
          for (int IQ = 0 ; IQ < 2 ; IQ++)
          {
            if (IQ == 0)
            {
              dcStart = IStart;
              dcStop = IStop;
              dcStep = IStep;
            }
            else
            {
              dcStart = QStart;
              dcStop = QStop;
              dcStep = QStep;
            }

            if (dcStep == 0)
              continue;

            IntS dcIndex = 0;
            IBalanceOffSetArray = 0;
            QBalanceOffSetArray = 0;


            minpow = 9999.9;
            for (double dc = dcStart ; dc <= dcStop ; dc += dcStep)
            {


              if (IQ == 0)
              {
                IBalanceOffset = dc;
                IBalanceOffSetArray[dcIndex] = dc;
                QBalanceOffset = bestQBalanceOffset;
              }
              else
              {
                IBalanceOffset = bestIBalanceOffset;
                QBalanceOffset = dc;
                QBalanceOffSetArray[dcIndex] = dc;
              }




              VIPER_TRACE("SourceWaveForm", "");
              SourceWaveForm(swgPins, iArray, qArray, CalAwgSampleRate, awgRange, awgFilter, awgWaveFormGain, IBalanceOffset, QBalanceOffset);


              FloatS1D pwrFFT;
              FloatS1D tempPwrFFT;
              tempPwrFFT.Resize(5121);


              // for (int n = 0; n < 16; ++n)
              {
                VIPER_TRACE("CaptureWaveForm", "");
                capture = Capture(digPin, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages, dighsbFilter, level);
                pwrFFT = MATH.PowerFFT(capture[SITE_1]);
                // tempPwrFFT = tempPwrFFT + pwrFFT;
              }

              // pwrFFT = tempPwrFFT/16;





              FloatS1D fdallI = 10.0 * MATH.Log(pwrFFT + 1e-21);


              //plotEnabled = true;
              if ((plotEnabled) && (dc == dcStart) && (loop == 0))
              {
                VIPER_TRACE("Plot setup", " Begin");
                plotStruct plotFFT;
                plotFFT.xDataArray.Resize(fdallI.GetSize() + 1);

                VIPER_TRACE("xDataArray[0] = 0", "");
                plotFFT.xDataArray[0] = 0.0;
                plotFFT.yDataArray.Resize(fdallI.GetSize() + 1);
                for (int n = 1 ; n < fdallI.GetSize() ; ++n)
                {
                  //VIPER_TRACE("xDataArray[n] = 0", n );
                  plotFFT.xDataArray[n + 1] = plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (fdallI.GetSize() - 1));
                  plotFFT.yDataArray[n + 1] = fdallI[n];
                  //cout << n << " " << fdallI[n] <<endl;
                }
                plotFFT.name = "Viper Cal Tx DC Before. Power FFT. Path: " + CONV.IntToString(pathIndex) + ".  RFFreq: " + CONV.FloatToString(rffreq);
                plotFFT.dataLables.Resize(1);
                plotFFT.dataLables[0] = "Measure WaveForm";
                plotFFT.xLabel = "Frequency";
                plotFFT.yLabel = "dBm";
                plotData(plotFFT);
                VIPER_TRACE("Plot setup", " End");
              } //If plot Enabled


              double loOffset = CalLOOffset;
              double usbTone = CalLOOffset + toneFrequency;
              double lsbTone = CalLOOffset - toneFrequency;


              IntS toneBin = CalculateBin(CalDigNumSamples, CalDigSampleRate, &loOffset);
              IntS usbBin = CalculateBin(CalDigNumSamples, CalDigSampleRate, &usbTone);
              IntS lsbBin = CalculateBin(CalDigNumSamples, CalDigSampleRate, &lsbTone);

              tonepower = fdallI[toneBin];
              usbpower = fdallI[usbBin];
              lsbpower = fdallI[lsbBin];

              //cout<< "Offset: " <<dc <<"\tIOffset: " << IOffsetFine << "\tQOffset: " << QOffsetFine  <<  "\tUSB: "  <<  usbpower  <<  "\tCarrier: "  <<tonepower <<"\tSuppression: "<< usbpower - tonepower <<endl;


              double topower = tonepower;
              double uspower = usbpower;
              double lspower = lsbpower;


              //cout<<"dcIndex: "<< dcIndex << "\tOffset: " <<dc <<"\tIOffset: " << IBalanceOffset << "\tQOffset: " << QBalanceOffset  <<  "\tUSB: "  <<  usbpower  <<  "\tCarrier: "  <<tonepower <<"\tSuppression: "<< usbpower - tonepower <<endl;

              VIPER_TRACE("Carrier Power ", topower);
              VIPER_TRACE("USB Power ", uspower);
              VIPER_TRACE("LSB Power ", lspower);

              //best suppression yet?
              if (topower < minpow)
              {

                //cout<< "Offset: " <<dc <<"\tIOffset: " << IOffsetFine << "\tQOffset: " << QOffsetFine  <<  "\tUSB: "  <<  usbpower  <<  "\tCarrier: "  <<tonepower <<"\tSuppression: "<< usbpower - tonepower <<endl;
                minpow = topower;
                //Save the result appropiately

                if (IQ == 0)
                {
                  bestIBalanceOffset = dc;
                  bestIBalanceIndex = dcIndex;
                }
                else
                {
                  bestQBalanceOffset = dc;
                  bestQBalanceIndex = dcIndex;
                }


                //Save the plot data for best suppression yet
                plotdataArray = fdallI;
              } //if (topower < minpow)

              dcIndex = dcIndex + 1;
            } //for dc
            dcIndex = 0;

            if (IQ == 0)
            {
              //cout<<"SetUP Next I Iteration. Best Index: " << bestIBalanceIndex <<endl;

              if ((bestIBalanceIndex - 2) < 0)
                IStart = IBalanceOffSetArray[0];
              else
                IStart = IBalanceOffSetArray[bestIBalanceIndex - 2];

              if ((bestIBalanceIndex + 2) > IBalanceOffSetArray.GetSize() - 1)
                IStop = IBalanceOffSetArray[IBalanceOffSetArray.GetSize() - 1];
              else
                IStop = IBalanceOffSetArray[bestIBalanceIndex + 2];

              IStep = (IStop - IStart) / numSteps;
            }
            else
            {
              //cout<<"SetUP Next Q Iteration. Best Index: " << bestQBalanceIndex <<endl;

              if ((bestQBalanceIndex - 2) < 0)
                QStart = QBalanceOffSetArray[0];
              else
                QStart = QBalanceOffSetArray[bestQBalanceIndex - 2];

              if ((bestQBalanceIndex + 2) > QBalanceOffSetArray.GetSize() - 1)
                QStop = QBalanceOffSetArray[QBalanceOffSetArray.GetSize() - 1];
              else
                QStop = QBalanceOffSetArray[bestQBalanceIndex + 2];
              QStep = (QStop - QStart) / numSteps;
            }

            // cout<< "IStart:" << IStart      <<  "\tIStop: " << IStop << "\tQStart:" << QStart      <<  "\tQStop: " << QStop << endl;

          } //For I and Q

        } //For Loop
        if (plotEnabled)
        {
          VIPER_TRACE("Plot setup", " Begin");
          plotStruct plotFFT;
          plotFFT.xDataArray.Resize(plotdataArray.GetSize() + 1);

          VIPER_TRACE("plotdata.GetSize()", plotdataArray.GetSize());

          VIPER_TRACE("xDataArray[0] = 0", "");
          plotFFT.xDataArray[0] = 0.0;
          plotFFT.yDataArray.Resize(plotdataArray.GetSize() + 1);
          for (int n = 1 ; n < plotdataArray.GetSize() ; ++n)
          {
            plotFFT.xDataArray[n + 1] = plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (plotdataArray.GetSize() - 1));
            plotFFT.yDataArray[n + 1] = plotdataArray[n];
          }
          plotFFT.name = "Viper Cal Tx DC After. Power FFT. Path: " + CONV.IntToString(pathIndex) + ".  RFFreq: " + CONV.FloatToString(rffreq);
          plotFFT.dataLables.Resize(1);
          plotFFT.dataLables[0] = "Measure WaveForm";
          plotFFT.xLabel = "Frequency";
          plotFFT.yLabel = "dBm";
          plotData(plotFFT);
          VIPER_TRACE("Plot setup", " End");
        } //If plot Enabled

        //Dlog I DC
        testID = pathIndex * 10000000 + int(freqArray[freqIndex] / 1e6);
        dLogString = "Viper TX DC Cal IOffset. Src Path: " + CONV.IntToString(pathIndex) + ". Freq: " + CONV.FloatToString(freqArray[freqIndex] / 1e6);
        limitStr = "ViperTxDCCal";
        GetTaskLimits(limitName, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
        TaskPassed &= DLOG::DLog(testID, slot, channel, bestIBalanceOffset, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR


        //Dlog Q DC
        testID = 10000000 + pathIndex * 1000000 + int(freqArray[freqIndex] / 1e6);
        dLogString = "Viper TX DC Cal QOffset. Src Path: " + CONV.IntToString(pathIndex) + ". Freq: " + CONV.FloatToString(freqArray[freqIndex] / 1e6);
        limitStr = "ViperTxDCCal";
        GetTaskLimits(limitName, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
        TaskPassed &= DLOG::DLog(testID, slot, channel, bestQBalanceOffset, limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

        double calFactors[2];
        calFactors[0] = bestIBalanceOffset;
        calFactors[1] = bestQBalanceOffset;

        VIPER_TRACE("SetCalFactor IBalanceOffset", IOffsetFine);
        VIPER_TRACE("SetCalFactor QBalanceOffset", QOffsetFine);

        //save CalFactror
        SetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex], calFactors);
        //For CW
        calFactors[0] = IOffsetFine;
        calFactors[1] = QOffsetFine;
        SetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex] - calSettings.CalAWGTone, calFactors);


      } //freqIndex

      DLOG::DLogTestMessage(0, "");

      if (plotEnabled)
      {
        plotData(plotCalFactor);
      }
    } //For path
    pinIndex++;
  } //pin index

  // Trace
  VIPER_TRACE("TaskPassed", TaskPassed);
  VIPER_TRACE("Execute", "End");
  // save cal file
  CalObj->Save(true, CalPassed, true);
  return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalTxDC::TaskCleanup(const utl_IPinML& ipins)
{
  VIPER_TRACE("TaskCleanup", "Begin");

  DSP.Initialize(swgPins);
  DSP.Initialize(digPin);
  VIPER.Initialize();

  VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalTxDC::UpdateCharParams(const utl_IPinML& ipins)
{
  VIPER_TRACE("UpdateCharParams", "Begin");

  VIPER_TRACE("UpdateCharParams", "End");

}



void ViperCalTxDC::plotData(plotStruct plotFFT)
{

  FloatS2D plotArray;
  StringS1D plotArrayLables;

  VIPER_TRACE("Viper TX Cal", "Begin Plot Data");

  plotArray.Resize(2, plotFFT.yDataArray.GetSize() + 1);
  plotArrayLables.Resize(2);

  //for multiline plots use nested for
  plotArrayLables[0] = plotFFT.xLabel;
  plotArrayLables[1] = plotFFT.yLabel;
  for (int x = 0 ; x < plotFFT.yDataArray.GetSize() ; ++x)
  {
    plotArray[0][x] = plotFFT.xDataArray[x];         //col 0 always x axis data
    plotArray[1][x] = plotFFT.yDataArray[x];
  }


  VIPER_TRACE("Viper TX Cal", "Generate the plot");
  StringS TesterNameString = getenv("LTX_TESTER");
  ViperGNUPlotSV plotSV("Viper Source Calibration");
  plotSV.SetTitle(plotFFT.name);
  plotSV.SetBinaryDataFileMode(false);
  plotSV.SetPersist(true);
  plotSV.SetXLabel(plotFFT.xLabel);
  plotSV.SetYLabel(plotFFT.yLabel);
  plotSV.SetLinesPointsStyle(0);
  plotSV.PlotXY(plotArray, plotArrayLables);
  plotSV.Close();

} //Plot data

