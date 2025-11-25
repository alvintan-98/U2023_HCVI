// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalTx.cpp
// Description: ViperCalTx DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalTx.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalTx::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalTx::TaskSetup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskSetup", "Begin");

   const char mystring[100] = "CP_GainSweepStart";

   if (!GetCharParameter("CP_plotEnabled",   plotEnabled))   cout << "Internal Error: Characaterization Parameter CP_plotEnabled not found, defaulting to " << stepSizePhase << endl;
   if (!GetTaskParameter("StartTestID", StartTestID, StartTestID))   cout << "Internal Error: Characaterization Parameter StartTestID not found, defaulting to " << StartTestID << endl;
   VIPER_TRACE("StartTestID", StartTestID);


   VIPER_TRACE("TaskSetup", "End");
}




//-----------------------------------------------------------------------------
// Execute the Cal
DiagStatus ViperCalTx::Execute(const utl_IPinML& ipins)
{
   VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return (DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle("Viper Cal Tx", StartTestID, EndTestID);

   // loop through pins
   PinML viperPins  = UTL_GetPinMLFromPgid(ipins.GetPgid());

   FloatS awgFilter;
   FloatS awgRange;

   if (ViperTrace) cout << "Getting Port List RF_SOURCE_NOISE" << endl;
   ViperFreqList = *CalObj->GetPortList(RF_SOURCE_NOISE);

   FloatS quadratureError = 0.0;
   FloatS gainImbalance = 1.0;
   FloatS gainImb;
   FloatS timeskew = 0.0;

   FloatS level = 1;

   FloatS1D phases;
   FloatS1D gains;
   FloatS1D tones;


   double bestPhaseCorrection = 0;
   FloatS IBalanceOffset = 0.0;
   FloatS QBalanceOffset = 0.0;
   FloatS bestGain;
   FloatS maxSupression;
   FloatS dighsbFilter = 40e6;
   FloatS1D calToneArray (2);
   FloatS1D calPhaseArray (2);
   FloatS1D calGainArray (2);

   UnsignedS baseTestIDGainImbalance = StartTestID;
   UnsignedS baseTestIDQuadratureError = StartTestID + 10000000;
   UnsignedS baseTestIDIQSqew = StartTestID + 20000000;

   PinM swgPinI;
   PinM swgPinQ;
   PinML  swgPinIs;
   PinML  swgPinQs;
   PinML digPins;

   int numPins = viperPins.GetNumPins();
   int pinIndex = 0;
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();

      if (channel > 1) continue; //TODO remove when second channel available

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


      VIPER_TRACE("swgPinI Pin Name", swgPinI.GetName());
      VIPER_TRACE("swgPinQ Pin Name", swgPinQ.GetName());
      VIPER_TRACE("digPinI Pin Name", digPinI.GetName());

      VIPER_TRACE("Viper Pin Name", viperPins[pinIndex].GetName());
      DSP.Initialize(swgPins);
      DSP.Initialize(digPinI);
      VIPER.Initialize();
      VIPER_TRACE("Slot", slot);
      VIPER_TRACE("Channel", channel);
ViperDiag::Cal_SETTINGS calSettings = ViperDiag::GetCalSettings();

      FloatS1D freqArray;
      FloatS1D tempfreqArray;
      for (ViperFreqListIterator = ViperFreqList.begin(); ViperFreqListIterator != ViperFreqList.end(); ++ViperFreqListIterator)
      {
         PinM pinMsr = (*ViperFreqListIterator).Ports[0];
         IntS numFreqs = (*ViperFreqListIterator).FrequencyList.GetSize();
         tempfreqArray.Resize(numFreqs);
         if (channel == 1) tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_1];
         else tempfreqArray = (*ViperFreqListIterator).FrequencyList[SITE_2];
      }



   freqArray.Resize(tempfreqArray.GetSize()+1);
   freqArray[0] = tempfreqArray[0]- calSettings.CalAWGTone; 
   for (int n = 1; n<= tempfreqArray.GetSize();++n)
   {
      freqArray[n] = tempfreqArray[n-1];
   }








      VIPER_TRACE("Viper TX DC Cal. Num freqs", freqArray.GetSize());


      if (ViperTrace)
      {
         VIPER_TRACE("Tx registers", "");
         VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], true);
         VIPER_TRACE("Rx registers", "");
         VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], false);
      }
ViperDiag::SOURCE_SETTINGS sourceSettings ; 
      GetViperMsrPaths();

      for (int pathIndex = 0; pathIndex < VIPER_MAX_SRC_PATHS; ++pathIndex)
      {


         double calLevel = -10;

         sourceSettings = ViperDiag::GetSourceSettings(pathIndex+1);

         VIPER_TRACE("Viper Set The Transmit Path", pathIndex);


         VIPER_TRACE("Viper Set The IF VGA: ", sourceSettings.IFAttenuator);
         VIPERDIAG.SetTxIfAttenIndex(viperPins[pinIndex], sourceSettings.IFAttenuator);

         VIPER_TRACE("Viper Set The IF VGA: ", sourceSettings.IFFilter);
         VIPERDIAG.SetTxIfFilterIndex(viperPins[pinIndex], sourceSettings.IFFilter);


         VIPER_TRACE("Viper Set The AWG Range: ", sourceSettings.AWGRange);
         FloatS awgRange = sourceSettings.AWGRange;
         VIPER_TRACE("Viper Set The AWG Filter: ", sourceSettings.AWGFilter);
         FloatS awgFilter = sourceSettings.AWGFilter;


         VIPER_TRACE("Viper Set The AWG Waveform Gain: ", sourceSettings.AWGWaveformGain);
         FloatS awgWaveFormGain = sourceSettings.AWGWaveformGain;
         awgWaveFormGain  = awgWaveFormGain * MATH.Pow(FloatS(10.0), FloatS(calLevel / 20));







         VIPER_TRACE("Viper Set The Receive Path", "");
         int pathIndexReceive = 1;
         VIPERDIAG.SetRxIfAttenIndex(viperPins[pinIndex], rxIFAttenPaths[pathIndexReceive]);
         VIPERDIAG.SetRxIfFilterIndex(viperPins[pinIndex], rxIFFilterPaths[pathIndexReceive]);
         VIPERDIAG.SetRxBBFilterIndex(viperPins[pinIndex], rxBBHPFilterPaths[pathIndexReceive], rxBBLPFilterPaths[pathIndexReceive]);
         VIPERDIAG.SetRxBBAttenCoarseIndex(viperPins[pinIndex], rxBBAttenCoarsePaths1[pathIndexReceive], rxBBAttenCoarsePaths2[pathIndexReceive]);
         VIPERDIAG.SetRxBBAttenFineIndex(viperPins[pinIndex], rxBBAttenFinePaths[pathIndexReceive], rxBBAttenFinePaths[pathIndexReceive]);
         dighsbFilter = digHsbFilterPaths[pathIndexReceive];

         if (ViperTrace)
         {
            VIPER_TRACE("Tx registers After Path Set", "");
            VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], true);
            VIPER_TRACE("Rx registers After Path Set", "");
            VIPERDIAG.DumpVTHATRegisters(viperPins[pinIndex], false);

         }

         TIME.Wait(0.005);
         FloatS1D maxSupressionData;

         VIPER.Connect(viperPins[pinIndex],  VIPER_AWG_TO_TX);
         VIPER.Connect(viperPins[pinIndex],  VIPER_DIG_TO_RX);

FloatS CalTxLoOffset = calSettings.CalTxLoOffset;
         for (int freqIndex = 0; freqIndex < freqArray.GetSize(); ++freqIndex)
         {

            if (freqArray[freqIndex] < 5.6e10 || freqArray[freqIndex] >  6.6e10) continue;

            FloatS rfFreq = freqArray[freqIndex];
            VIPER_TRACE("RF Frequency", rfFreq);

            double startTone = 5e6;
            double stopTone = 45e6;
            double toneStep = 5e6;
            int NumTones = (stopTone - startTone) / toneStep + 1;

            IntS1D bins(1);  //for a single tone waveform only

//Clear the Tone Vectors


            phases.Resize(NumTones);
            tones.Resize(NumTones);
            gains.Resize(NumTones);

            



            FloatS tone = 5e6;
            int toneIndex = 0;
            for (tone = startTone; tone <= stopTone; tone += toneStep)
            {
               if (ViperTrace) cout<<"Tone: " <<  tone <<endl;
               VIPER_TRACE("Create Waveforms", "");

               FloatS1D iat, qat;
               FloatS1D retArray;
               iat = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone);
               qat = MATH.SineFrequency(CalAwgSampleRate, CalAwgNumSamples, 1.0, tone, MATH.Rad(-90.0));

               VIPER_TRACE("NormalizeToRss ", "");
               MD_MATH.NormalizeToRss(iat, qat);

               FloatS1D isave, qsave;

               VIPER_TRACE("Set Source Carrier Freq", rfFreq);
               VIPERDIAG.SetCarrierFrequency(viperPins[pinIndex], rfFreq);







               VIPER_TRACE("Set Measure Freq", rfFreq - CalTxLoOffset);
               VIPERDIAG.SetLOFrequency(viperPins[pinIndex], rfFreq - CalTxLoOffset);

               TIME.Wait(1.0);
               BoolM srcLocked;
               BoolM msrLocked;

               srcLocked = VIPERDIAG.IsSourceLocked(viperPins[pinIndex]);
               msrLocked = VIPERDIAG.IsMeasureLocked(viperPins[pinIndex]);

               if (!srcLocked[SITE_1]) cout << "Source PLL not Locked" << endl;

               if (!msrLocked[SITE_1]) cout << "Measure PLL not Locked" << endl;

               double phaseStart = -10.0;
               double phaseStop =   10.0;
               double phaseStep = 1;

               isave = iat;
               qsave = qat;

               maxSupression = 0.0;
               for (double phaseError = phaseStart; phaseError <= phaseStop; phaseError += phaseStep)
               {

                  VIPER_TRACE("Phase ", phaseError);
                  iat = isave;
                  qat  = qsave;

   
                  iat *= awgWaveFormGain;
                  qat *= awgWaveFormGain;

//                  VIPER_TRACE("QuadraturePhaseCorrection ", "");
//                  MD_MATH.QuadraturePhaseCorrection(iat, qat, phaseError);



calToneArray[0] = 0;
calToneArray[1] = tone;
calPhaseArray[0] = MATH.Rad(phaseError);
calPhaseArray[1] = MATH.Rad(phaseError);
calGainArray[0] = 1;
calGainArray[1] = 1;

FloatS1D beforeModCal;
beforeModCal = iat;



                  retArray = VIPERDIAG.ApplyModCalFactors(iat,qat, calToneArray, calPhaseArray,calGainArray,  CalAwgSampleRate );
/*
                  for (int n = 0; n < iat.GetSize(); ++n)
                  {
                     cout<<"TD Points\t"<< beforeModCal[n] << "\t" << retArray[n] << endl;
                  }

*/
iat = retArray;



                  FloatM1D  cplxTime;
                  //GETDCOFFSET calfactors
                  VIPER_TRACE("GetCalFactor ", "VIPER_COEFFICIENT_SRC_DC_OFFSET");

                  double  *calFactors = GetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex]);

                  IBalanceOffset = calFactors[0];
                  QBalanceOffset = calFactors[1];


                  VIPER_TRACE("Source", "");
                  SourceWaveForm(swgPins, iat, qat, CalAwgSampleRate, awgRange, awgFilter, .5, IBalanceOffset, QBalanceOffset);
                  TIME.Wait(0.02);
                  VIPER_TRACE("Capture", "");
                  cplxTime = Capture(digPinI, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages, dighsbFilter, level);

                  FloatS1D pwrFFT = MATH.PowerFFT(cplxTime[SITE_1]);
                  FloatS1D fdallI = 10.0 * MATH.Log(pwrFFT + 1e-21);






                  if (plotEnabled && ((phaseError == phaseStart))) // || (phaseError == phaseStop)))
                  {
                     VIPER_TRACE("Plot setup", " Begin");
                     plotStruct plotFFT;
                     plotFFT.xDataArray.Resize(fdallI.GetSize() + 1);
                     VIPER_TRACE("xDataArray[0] = 0", "");
                     plotFFT.xDataArray[0] = 0.0;

                     plotFFT.yDataArray.Resize(fdallI.GetSize() + 1);
                     for (int n = 0; n < fdallI.GetSize(); ++n)
                     {
                        plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (fdallI.GetSize() - 1));
                        plotFFT.yDataArray[n + 1] = fdallI[n];
                     }
                     plotFFT.name = "Viper Tx Cal.Before. Power FFT. Path: " + CONV.IntToString(pathIndex) + ". RFFreq: " + CONV.FloatToString(rfFreq) + ". Tone: " + CONV.FloatToString(tone);
                     plotFFT.dataLables.Resize(1);
                     plotFFT.dataLables[0] = "Measure WaveForm";
                     plotFFT.xLabel = "Frequency";
                     plotFFT.yLabel = "dBm";
                     plotData(plotFFT);
                     VIPER_TRACE("Plot setup", " End");
                  } //If plot Enabled

                  double lowerSideband = CalTxLoOffset - tone;
                  double upperSideBand = CalTxLoOffset + tone;
                  double loTone = CalTxLoOffset;

                  IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("upperSBBin", upperSBBin);

                  IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideband), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("lowerSBBin", lowerSBBin);

                  IntS loBin  = BinNumberReal(FloatS(loTone), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("loBin", loBin);

                  double upperSBPower = fdallI[upperSBBin];
                  VIPER_TRACE("upperSBPower", upperSBPower);
                  double lowerSBPower = fdallI[lowerSBBin];
                  VIPER_TRACE("lowerSBPower", lowerSBPower);
                  double loPower = fdallI[loBin];
                  VIPER_TRACE("loPower", loPower);

                  VIPER_TRACE("Supression", upperSBPower - lowerSBPower);
                  if (ViperTrace) 
                     cout << "Phase Error: \t" << phaseError << ". \tloPower: \t" << loPower << "\tupperSBPower: \t" << upperSBPower << "\tlowerSBPower: \t" << lowerSBPower << "\tSupression: \t" << upperSBPower - lowerSBPower << endl;


                  if ((upperSBPower - lowerSBPower) > maxSupression)
                  {
                     bestPhaseCorrection = phaseError;
                     maxSupression = upperSBPower - lowerSBPower;
                     if (ViperTrace) 
                        cout << "bestPhaseCorrection : \t" << bestPhaseCorrection  << "\tmaxSupression: "<< maxSupression <<endl;
                     maxSupressionData = fdallI;
                  } //if ((upperSBPower - lowerSBPower) > maxSupression)
               } //Phase Error


               double gainStart =2.0;
               double gainStop = 0.5;
               double gainStep = 0.005;
               FloatS1D gainImbArray;
               FloatS1D supressionArray;

               for (int loop = 0; loop <2; ++loop)
               {
               
               int index =0;
               int bestGainIndex = 0;
               maxSupression = 0.0;

               for (double gainImb = gainStart; gainImb >= gainStop; gainImb -= gainStep)
               {


               IntS  arraySize = IntS ((gainStart - gainStop)/gainStep + 4);

               gainImbArray.Resize(arraySize);
               supressionArray.Resize(arraySize);

                  VIPER_TRACE("gainImb", gainImb);
                  iat = isave;
                  qat  = qsave;
                  //VIPER_TRACE("bestPhaseCorrection", bestPhaseCorrection);
                  //MD_MATH.QuadraturePhaseCorrection(iat, qat, bestPhaseCorrection);
/*
                  MD_MATH.AdjustPhase(iat, calToneArray,  calPhaseArray, CalAwgSampleRate);
*/



                  iat *=  awgWaveFormGain;
                  qat *=  awgWaveFormGain;
                  



calToneArray[0] = 0;
calToneArray[1] = tone;
calPhaseArray[0] = MATH.Rad(bestPhaseCorrection);
calPhaseArray[1] = MATH.Rad(bestPhaseCorrection);;
calGainArray[0] = gainImb;
calGainArray[1] = gainImb;


                  FloatM1D  cplxTime;
                  retArray =  VIPERDIAG.ApplyModCalFactors(iat,qat,calToneArray, calPhaseArray,calGainArray,  CalAwgSampleRate );

iat = retArray;




                  VIPER_TRACE("SourceWaveForm", "");
                  SourceWaveForm(swgPins, iat, qat, CalAwgSampleRate,  awgRange, awgFilter, 1, IBalanceOffset, QBalanceOffset);
                  TIME.Wait(0.01);

                  VIPER_TRACE("Capture", "");
                  cplxTime = Capture(digPinI, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages, dighsbFilter, level);
                  //FloatS1D fdallI = 10.0 * MATH.Log(MATH.PowerFFT(cplxTime[SITE_1]));

                  FloatS1D pwrFFT = MATH.PowerFFT(cplxTime[SITE_1]);
                  FloatS1D fdallI = 10.0 * MATH.Log(pwrFFT + 1e-21);

                  double lowerSideband = CalTxLoOffset - tone;
                  double upperSideBand = CalTxLoOffset + tone;
                  double loTone = CalTxLoOffset;
                  VIPER_TRACE("NumPoints", CalDigNumSamples);

                  IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));

                  VIPER_TRACE("upperSBBin", upperSBBin);
                  IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideband), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("lowerSBBin", lowerSBBin);

                  IntS loBin  = BinNumberReal(FloatS(loTone), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("loBin", loBin);

                  double upperSBPower = fdallI[upperSBBin];
                  VIPER_TRACE("upperSBPower", upperSBPower);
                  double lowerSBPower = fdallI[lowerSBBin];
                  VIPER_TRACE("lowerSBPower", lowerSBPower);
                  double loPower = fdallI[loBin];
                  VIPER_TRACE("loPower", loPower);


                  gainImbArray[index] = gainImb;
                  supressionArray[index]= upperSBPower - lowerSBPower;

                  if (ViperTrace) 
                     cout << "Gain Imbal: \t" << gainImb << ". \tloPower:\t " << loPower << ". \tupperSBPower:\t " << upperSBPower << ". \tlowerSBPower: \t" << lowerSBPower << ". \tSupression:\t " << upperSBPower - lowerSBPower << endl;
                  if ((upperSBPower - lowerSBPower) > maxSupression)
                  {
                     bestGain = gainImb;
                     maxSupression = upperSBPower - lowerSBPower;
                     bestGainIndex = index;

                   if (ViperTrace)   
                      cout << "bestGain : " << bestGain  << "\tmaxSupression: "<< maxSupression <<endl;
                  }
                  index++;
                  } //gainImb
               if (bestGainIndex == 0)
                 bestGainIndex = index-2;

               FloatS1D line1X(3,0);
               FloatS1D line1Y(3,0);
               FloatS1D line2X(3,0);
               FloatS1D line2Y(3,0);


//cout<<"BestGain Index:" << bestGainIndex  <<endl;
               if (loop == 0) 
               {
                  line1X[0] = gainImbArray[bestGainIndex -3];
                  line1X[1] = gainImbArray[bestGainIndex -2];
                  line1X[2] = gainImbArray[bestGainIndex -1];
                  line1Y[0] = supressionArray[bestGainIndex -3];
                  line1Y[1] = supressionArray[bestGainIndex -2];
                  line1Y[2] = supressionArray[bestGainIndex -1];

                  line2X[0] = gainImbArray[bestGainIndex +3];
                  line2X[1] = gainImbArray[bestGainIndex +2];
                  line2X[2] = gainImbArray[bestGainIndex +1];
                  line2Y[0] = supressionArray[bestGainIndex +3];
                  line2Y[1] = supressionArray[bestGainIndex +2];
                  line2Y[2] = supressionArray[bestGainIndex +1];



                  FloatS interceptPoint = GetInterceptPoint(line1X,line1Y,line2X,line2Y);
                  
                  //cout<<" Intercept point: " <<  interceptPoint << endl;
                  bestGain = interceptPoint;
                  }
                //set up the loop parameters for next loop
               if (loop == 0) 
               {
                gainStop = gainImbArray[bestGainIndex + 2];
                gainStart = gainImbArray[bestGainIndex - 2];
                gainStep = gainStep/10;
               }

               }//for loop






                 //set up the loop parameters
               phaseStart = bestPhaseCorrection - 3 * phaseStep;
               phaseStop = bestPhaseCorrection + 3 * phaseStep;
               phaseStep = phaseStep / 5;

               maxSupression = 0.0;

               for (double phaseError = phaseStart; phaseError <= phaseStop; phaseError += phaseStep)
               {


                  VIPER_TRACE("Phase ", phaseError);
                  iat = isave;
                  qat  = qsave;

                  //VIPER_TRACE("QuadraturePhaseCorrection ", "");
                  //MD_MATH.QuadraturePhaseCorrection(iat, qat, phaseError);



calToneArray[0] = 0;
calToneArray[1] = tone;
calPhaseArray[0] = MATH.Rad(phaseError);
calPhaseArray[1] = MATH.Rad(phaseError);
calGainArray[0] = bestGain;
calGainArray[1] = bestGain;


                 iat *=  awgWaveFormGain;
                 qat *=  awgWaveFormGain;


                  retArray = VIPERDIAG.ApplyModCalFactors(iat,qat ,calToneArray, calPhaseArray,calGainArray,  CalAwgSampleRate );
                  iat = retArray;

                  FloatM1D  cplxTime;



                  //GETDCOFFSET calfactors
                  VIPER_TRACE("GetCalFactor ", "VIPER_COEFFICIENT_SRC_DC_OFFSET");
                  double  *calFactors = GetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, (double)freqArray[freqIndex]);

                  SourceWaveForm(swgPins, iat, qat, CalAwgSampleRate,  awgRange, awgFilter, 1, IBalanceOffset, QBalanceOffset);
                  TIME.Wait(0.01);
                  cplxTime = Capture(digPinI, CalDigSampleRate, CalDigNumSamples, CalNumberOfAverages, dighsbFilter, level);
                  //FloatS1D fdallI = 10.0 * MATH.Log(MATH.PowerFFT(cplxTime[SITE_1]));

                  FloatS1D pwrFFT = MATH.PowerFFT(cplxTime[SITE_1]);
                  FloatS1D fdallI = 10.0 * MATH.Log(pwrFFT + 1e-21);







                  double lowerSideband = CalTxLoOffset - tone;
                  double upperSideBand = CalTxLoOffset + tone;
                  double loTone = CalTxLoOffset;

                  VIPER_TRACE("NumPoints", CalDigNumSamples);
                  IntS upperSBBin  = BinNumberReal(FloatS(upperSideBand), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("upperSBBin", upperSBBin);

                  IntS lowerSBBin  = BinNumberReal(FloatS(lowerSideband), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("lowerSBBin", lowerSBBin);

                  IntS loBin  = BinNumberReal(FloatS(loTone), FloatS(CalDigSampleRate),UnsignedS( CalDigNumSamples));
                  VIPER_TRACE("loBin", loBin);
                  double upperSBPower = fdallI[upperSBBin];
                  VIPER_TRACE("upperSBPower", upperSBPower);
                  double lowerSBPower = fdallI[lowerSBBin];
                  VIPER_TRACE("lowerSBPower", lowerSBPower);
                  double loPower = fdallI[loBin];
                  VIPER_TRACE("loPower", loPower);

                  if (ViperTrace)
                     cout << "Fine Phase:\t" << phaseError << "\tloPower\t: " << loPower << "\tupperSBPower\t: " << upperSBPower << "\tlowerSBPower\t: " << lowerSBPower << "\tSupression: " << upperSBPower - lowerSBPower << endl;

                  if ((upperSBPower - lowerSBPower) > maxSupression)
                  {
                     bestPhaseCorrection = phaseError;
                     maxSupression = upperSBPower - lowerSBPower;
                    if (ViperTrace)
                       cout << "bestPhaseCorrection : " << bestPhaseCorrection  << "\tmaxSupression: "<< maxSupression <<endl;
                     maxSupressionData = fdallI;
                  }

               } //Phase Error

               if (plotEnabled)
               {
                  VIPER_TRACE("Plot setup", " Begin");
                  plotStruct plotFFT;
                  plotFFT.xDataArray.Resize(maxSupressionData.GetSize() + 1);

                  VIPER_TRACE("xDataArray[0] = 0", "");
                  plotFFT.xDataArray[0] = 0.0;
                  plotFFT.yDataArray.Resize(maxSupressionData.GetSize() + 1);
                  for (int n = 1; n < maxSupressionData.GetSize(); ++n)
                  {
                     //VIPER_TRACE("xDataArray[n] = 0", n );
                     plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + CalDigSampleRate / (2 * (maxSupressionData.GetSize() - 1));
                     plotFFT.yDataArray[n + 1] = maxSupressionData[n];
                     //cout << n << " " << maxSupressionData[n] <<endl;
                  }
                  plotFFT.name = "Viper Tx Cal.After. Power FFT. Path: " + CONV.IntToString(pathIndex) + ".RFFreq: " + CONV.FloatToString(rfFreq) + ". Tone: " + CONV.FloatToString(tone);
                  plotFFT.dataLables.Resize(1);
                  plotFFT.dataLables[0] = "Measure WaveForm";
                  plotFFT.xLabel = "Frequency";
                  plotFFT.yLabel = "dBm";
                  plotData(plotFFT);
                  VIPER_TRACE("Plot setup", " End");
               } //If plot Enabled

               phases[toneIndex]= bestPhaseCorrection;
               gains[toneIndex] = bestGain; 
               tones[toneIndex]= tone;






            double lowLimit, highLimit, limitTarget;
            //Dlog Gain Imbalance
            UnsignedS testID =        pathIndex * 10000000 +      int(freqArray[freqIndex] / 1e6);
            StringS dLogString = "Viper IF Source Cal.Gain. Path: " + CONV.IntToString(pathIndex) + "Tone: " + CONV.FloatToString(tone) + ".  Freq: " + CONV.FloatToString(freqArray[freqIndex]);
            StringS limitStr = "ViperGainImb";
            GetTaskLimits(limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
            TaskPassed &= DLOG::DLog(testID,  slot, channel, gains[toneIndex], limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_NONE, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

            //Dlog Quadrature error
            testID =    10000000  + pathIndex * 1000000   +    int(freqArray[freqIndex] / 1e6);
            dLogString = "Viper IF Source Cal.Phase Error. Path: " + CONV.IntToString(pathIndex) + "Tone: " + CONV.FloatToString(tone) +  ".  Freq: " + CONV.FloatToString(freqArray[freqIndex]);
            limitStr = "ViperQuadErr";
            GetTaskLimits(limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
            TaskPassed &= DLOG::DLog(testID,  slot, channel, phases[toneIndex], limitTarget, lowLimit, highLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, dLogString); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
/*
            //Dlog IQSqew
            testID =    20000000 +   pathIndex * 10000000 +  int(freqArray[freqIndex] / 1e6);
            dLogString = "Viper IF Source Cal.IQSkew. Path: " + CONV.IntToString(pathIndex) + ".  Freq: " + CONV.FloatToString(freqArray[freqIndex]);
            limitStr = "ViperSkew";
            GetTaskLimits(limitStr, limitTarget, lowLimit, highLimit, limitTarget, lowLimit, highLimit);
            TaskPassed &= DLOG::DLog(testID,  slot, channel, skewSeconds, limitTarget, lowLimit, highLimit, DLOG_SCALE_PICO, DLOG_UNIT_SEC, dLogString);
*/
/*
            double calFactors[2];
            calFactors[0] = gainImbalance;
            calFactors[1] =  quadratureError;
            
*/






/*
            //save CalFactror based on tone
            SetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex + 1, Ints(tone/1e6), 0, 0, 0, 0,0, freqArray[freqIndex], calFactors);

            //Save dummy calfactor so interpolation will work for lowest frequency   
            if (freqIndex ==0)
               SetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex + 1, Ints(tone/1e6), 0, 0, 0, Keys[0], Keys[1], 50e9, calFactors);
*/
            






            ++toneIndex;

            }//for tone

double calArray[NumTones*3+1];



int index =0;
            for (int n = 0; n < NumTones;++n) 
            {
               //cout<<"Tone: " << tones[n]  <<"\tGain: " <<gains[n]  << "\tPhase: "<< phases[n]  <<endl;
               calArray[index] = tones[n];
               ++index;
               calArray[index] = gains[n];
               index++;
               calArray[index] = phases[n];
               ++index;
            }
calArray[index] = -1; //terminate string


            //save CalFactror based on tone
            SetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex + 1, 0, 0, 0, 0, 0,0, freqArray[freqIndex], calArray);
            //For CW
            SetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex + 1, 0, 0, 0, 0, 0, 0, freqArray[freqIndex] - calSettings.CalAWGTone, calArray);





         } //freqIndex
      } //for path
      ++pinIndex;
   } //pin Index

   // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

   CalObj->Save(true, CalPassed, true);
   return (TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL);
}




















//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalTx::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   CalObj->Save(true, CalPassed, true);
   DSP.Initialize(swgPins);
   DSP.Initialize(digPinI);
   VIPER.Initialize();


   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalTx::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}


void ViperCalTx::plotData(plotStruct plotFFT)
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


FloatS ViperCalTx::GetInterceptPoint(FloatS1D line1X,FloatS1D line1Y,FloatS1D line2X,FloatS1D line2Y)
{

FloatS slope1,slope2,intercept1,intercept2;

MD_MATH.LeastSquaresFit(line1Y, line1X, slope1, intercept1);
MD_MATH.LeastSquaresFit(line2Y, line2X,  slope2, intercept2);

FloatS retVal =  (intercept1 - intercept2)/(slope2-slope1);

return retVal;

}






