#include "NHNoiseVerify.h"
#include "RFCommon.h"


TMResultM NHNoiseVerify(PinML msrPins, StringS noiseSpecFile, IntS specNum, BoolS EnablePlots,BoolS AllFreqs)
{
   // OpVars
   StringS opvarStr = "APP_TRACE";
   APPTrace = NHGetBoolOpVar(opvarStr);

   opvarStr = "RF_TRACE";
   RFTrace = NHGetBoolOpVar(opvarStr);

   opvarStr = "EXPANDED_DATALOG";
   ExpandedDatalog = NHGetBoolOpVar(opvarStr); 

   opvarStr = "DEBUG_MEAS_DELAY";
   DebugMeasDelay = NHGetBoolOpVar( opvarStr);
   if(DebugMeasDelay<0.0)
   {
       DebugMeasDelay=0.0;
   }
   if(DebugMeasDelay>1.0e-9)
   {
       std::cout << "DebugMeasDelay = " << DebugMeasDelay << " seconds" << std::endl;
   }

   APP_TRACE("msrPins", msrPins)
   APP_TRACE("noiseSpecFile", noiseSpecFile)

   // Add the AppPath the SpecFile name
   noiseSpecFile = SYS.GetProgramPath() + noiseSpecFile;
   APP_TRACE("noiseSpecFile with path", noiseSpecFile)

   TMResultS tmRtn = TM_PASS;
   BoolS boolStat = true;

   TMResultM TestResult =   TM_PASS;;
   IntS numFreqs;
   FloatS1D frequencyList(80);
   FloatS2D cableCalData;
   StringS  frequencyFilename;
   StringS  cableCalFileName;
   IntS      numOfPins = 4;
   FloatM1D  LB_NoiseCalFactors(1, 13);
   FloatM1D  LBSimData(13);
   PinML pinList = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

   FloatS LBCalFactor;
   FloatS cableCalFactor =0;

   RF_FILTER_TYPE NoiseFilterType = RF_FILTER_LOW_PASS;
   FloatS NoiseFiltervalue = 25e6;
   FloatS NoiseDiplexerValue = 7e6;
   FloatS NoiseDigHsbFilter = 1e9;   //21.0e6;
   FloatS NoiseSampleRate = 100e6; //24.576e6;
   FloatS NoiseNumsamples = 16384; //4096;
   FloatS NoiseLOoffset =  25e6;
   IntS numaverages = 16;

   FloatM1D coldArray(NoiseNumsamples * numaverages);
   FloatM1D hotArray(NoiseNumsamples * numaverages);

   FloatM1D digSimData(NoiseNumsamples * numaverages);
   FloatM noisePower;   //Noise Power. Spurs removed
   FloatS measureLevel = -90.0;
   FloatS NoiseDelay = 0.010;
   FloatS NoiseMeasureTime = 1.1 * NoiseNumsamples / NoiseSampleRate;
   IntS base_dlogID = 300000000;
   IntS dlogID;
   BoolS using_sim =  SYS.TesterSimulated();
#if NH_PLOT
   Struct_PlotData Plot_NFSys;
   Struct_PlotData Plot_ColdNoise;
   Struct_PlotData Plot_HotNoise;
#endif

   DLOG.Text("NightHawk Verify Noise");

   //Get the Frequency List
   cableCalFileName = SYS.GetProgramPath() + "../DataFiles/FrequencyList.txt";

   frequencyFilename = SYS.GetProgramPath() + "../DataFiles/FrequencyList.txt";
   frequencyList = NHReadFrequencyFile(frequencyFilename);

   /*
         frequencyList[0] = 100e6;
     for (int n = 1; n<80; n++)
             frequencyList[n] = frequencyList[n-1] +100e6;
     
     */

   numFreqs = frequencyList.GetSize();


   if (APPTrace) std::cout << "Number of Frequencies: " << numFreqs << std::endl;
#if NH_PLOT
   FloatS2D NFsysPlotData(numOfPins, numFreqs);
#endif
   FloatS2D coldSpurFreeArray(numOfPins, numFreqs);
   FloatS2D hotSpurFreeArray(numOfPins, numFreqs);

#if NH_PLOT
   Plot_NFSys.Y_DataLabels.Resize(numOfPins + 1);                                      //Data Labels
   Plot_NFSys.Y_Data.Resize(numOfPins + 1, numFreqs);                                //2d array for pin

   Plot_ColdNoise.Y_Data.Resize(numOfPins + 1, numFreqs);
   Plot_ColdNoise.Y_DataLabels.Resize(numOfPins + 1);

   Plot_HotNoise.Y_Data.Resize(numOfPins + 1, numFreqs);
   Plot_HotNoise.Y_DataLabels.Resize(numOfPins + 1);
#endif
   //Turn on RF32 LoadBoard Power

   PinM DutPowerPin;
   DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
   if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
   DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
   if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
   DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
   if (DutPowerPin.Valid())
   {
      SYS.EnableDUTPower(DutPowerPin);
      std::cout << "Waiting for RF32 LoadBoard Power up(20 seconds)....." << std::endl;
      if (!using_sim) TIME.Wait(20.0);
   }


   RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);

   //Open the cable calibration File
   cableCalData = NHReadCalFile("");
   IntS calfileSize = cableCalData.GetSize() / 2;

   if (APPTrace)
   {
      std::cout << std::endl << "Cable Calibration Data" << std::endl;
      std::cout << "Freq\tFactor" << std::endl;
      for (int n = 0; n < calfileSize; ++n)
      {
         std::cout << cableCalData[0][n] << "\t" << cableCalData[1][n] << std::endl;
      }
   } //APPTrace

   for (IntS pinIndex = 0; pinIndex <  numOfPins; ++pinIndex)
   {

      std::cout << "Sampling";

      RF.Terminate(pinList);

      if (APPTrace)  std::cout << "in Pin Loop" << std::endl;
      PinML testPin = pinList[pinIndex];
      if (APPTrace)  std::cout << "Testing Pin:" << testPin << std::endl;

      if (APPTrace)  std::cout << "Define and Resolve Setup" << std::endl;
      RF.DefineSetup("Setup", testPin, RF_MEASURE);
      RF.ResolveSetup("Setup");
      RF.SelectSetup("Setup");

      if (APPTrace)  std::cout << "Connect Autocal" << std::endl;
      //Connect the LB and turn nooise Source off
      RF.ConnectAutoCalLoadBoard(pinList[pinIndex], RF_AUTOCAL_NOISE_SOURCE);
      RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);

      if (APPTrace)  std::cout << "Set Measure User" << std::endl;
      RFDIAG.SetMeasureUser(pinList[pinIndex], RF_RCV_PATH_1, RF_SCALAR, measureLevel, frequencyList[0], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);


      if (APPTrace)  std::cout << "Set Digitizer" << std::endl;
      RF.SetDigitizer(pinList[pinIndex], NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, true);

      //------------------------------------------------------------------------------------------
      //---------   Measurements First COLD then HOT  --------------------------
      //------------------------------------------------------------------------------------------
      for (int loopCount = 0;   loopCount < 2; ++loopCount)
      {
         if (APPTrace)  std::cout << "Connect Trigger" << std::endl;
         RFDIAG.ConnectTrigger(pinList[pinIndex]);
         if (APPTrace)  std::cout << "Prepare" << std::endl;



					
         if (APPTrace)  std::cout << "LoopCount: " << loopCount  << std::endl;
         for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
         {

            //only do 2.5Ghz unless allFreqs is enabled
            if ((!AllFreqs) &&  (frequencyList[freqIndex] != 2.5e9))
               continue;
			   
							//Skip freqs below 300Mhz
            if (frequencyList[freqIndex] < 300e6)
               continue;
			   
            
            std::cout << ".";
            if (APPTrace)  std::cout << "In Frequency Loop.Frequency: " << frequencyList[freqIndex] << std::endl;

            RF.ReadAutoCalLoadBoardFactors(pinList[pinIndex], RF_AUTOCAL_NOISE_SOURCE, frequencyList[freqIndex], LB_NoiseCalFactors, LBSimData);
            LBCalFactor = pow(LB_NoiseCalFactors[SITE_1][2], 2) + pow(LB_NoiseCalFactors[SITE_1][3], 2);
         
			IntM channel = pinList[pinIndex].GetSlotChannel();
			cableCalFactor = GetCableLoss(channel[SITE_1], frequencyList[freqIndex]); 
			LBCalFactor += cableCalFactor;
         
            if (APPTrace)  std::cout << "SetMeasureUser" << std::endl;
            RFDIAG.SetMeasureUser(pinList[pinIndex], RF_RCV_PATH_1, RF_SCALAR, measureLevel, frequencyList[freqIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
            RF.Prepare();

            if (APPTrace)  std::cout << "Setting Path. Isolaing others" << std::endl;
            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_RECV, IF_LPF_65_MHZ, pinIndex + 1);
            RFDIAG.SetNighthawkRecvDsa(RX_DSA, pinIndex + 1, 0);
            RFDIAG.SetNighthawkRecvDsa(IF_DSA, pinIndex + 1, 0);

            if (APPTrace)   RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);
            TIME.Wait(0.1);

            FloatM1D dataArray1(NoiseNumsamples*numaverages);
            
			
			
            FloatS noiseOn = 0;
            for (int n = 0; n < numaverages; n++)
            {
               RF.StartMeasure(pinList[pinIndex]);
               TIME.Wait(NoiseMeasureTime);
               // Debug Delay
               if(DebugMeasDelay>1.0e-9)
               {
                   TIME.Wait(DebugMeasDelay);
               }
               RF.ReadTimeDomain(pinList[pinIndex], RF_DATA_RAW, coldArray, digSimData);
               IntS start = n * NoiseNumsamples;
               IntS stop = start + NoiseNumsamples - 1;
               FloatS average = MATH.Average(coldArray[SITE_1]);
               coldArray[SITE_1] = coldArray[SITE_1] - average;
               noiseOn += MATH.SumOfSquares(coldArray[SITE_1]) / NoiseNumsamples;
               if (APPTrace) std::cout << "DCV Debug:LB Noise  " << MATH.SumOfSquares(coldArray[SITE_1]) / NoiseNumsamples << std::endl;
            }
            noisePower = noiseOn / numaverages;

/*
            for (int n = 0; n < numaverages; n++)
            {
               RF.StartMeasure(pinList[pinIndex]);
               TIME.Wait(NoiseMeasureTime);
               // Debug Delay
               if(DebugMeasDelay>1.0e-9)
               {
                   TIME.Wait(DebugMeasDelay);
               }
	    }	

            RF.ReadTimeDomain(pinList[pinIndex], RF_DATA_RAW, coldArray, digSimData);

            if (APPTrace) std::cout << "Read Time Domain: number of samples" << coldArray.GetSize() << std::endl;
            noisePower = RFDIAG.PowerAverage(coldArray, numaverages);
            if (APPTrace)  std::cout << "Noise Power" << noisePower << std::endl;
*/
#if NH_PLOT
            BoolS plotTimeDomain = false;
            if (plotTimeDomain)
            {
               StringS plotName = "ColdNosie_" + CONV.FloatToString(frequencyList[freqIndex]);
               GNUPlotSV NoiseFreqPlot(plotName);

               NoiseFreqPlot.SetBinaryDataFileMode(false);
               NoiseFreqPlot.SetPersist();
               NoiseFreqPlot.SetTitle(plotName);
               NoiseFreqPlot.PlotdBm(0, coldArray[SITE_1], NoiseSampleRate,  plotName,  "",  true);
            } //if plot Time Domain
#endif

            if (loopCount == 0)  //Cold data = Loop 0. Hot Data = Loop 1
            {
               if (APPTrace)  std::cout << "Save Cold Data. Pin Index: " << pinIndex  << "\tFreq Index: "   << freqIndex << std::endl;
               coldSpurFreeArray[pinIndex][freqIndex] = noisePower[SITE_1];
            } //Cold Data
            else //Hot Data
            {
               if (APPTrace)  std::cout << "Save Hot Data. Pin Index: " << pinIndex  << "\tFreq Index: "   << freqIndex << std::endl;
               hotSpurFreeArray[pinIndex][freqIndex] = noisePower[SITE_1];
            } //else hot data
         } //next frequency
         if (APPTrace)  std::cout << "Prep For Hot Noise" << std::endl;
         RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
         DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinList[pinIndex]), DSP_TRIGGER_START);
      } //Next loopCount Hot Or Cold



      //------------------------------------------------------------------------------------------
      //--------------------------    Calculations and Data Log     ------------------------------
      //------------------------------------------------------------------------------------------
      MATH.Randomize(0);
      for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
      {
            //only do 2.5Ghz unless allFreqs is enabled
            if ((!AllFreqs) &&  (frequencyList[freqIndex] != 2.5e9))
               continue;
			   							//Skip freqs below 300Mhz
            if (frequencyList[freqIndex] < 300e6)
               continue;
			   
         if (APPTrace)  std::cout << "In calculations. Pin Index: " << pinIndex  << "\tFreq Index: "   << freqIndex << std::endl;

         RF.ReadAutoCalLoadBoardFactors(pinList[pinIndex], RF_AUTOCAL_NOISE_SOURCE, frequencyList[freqIndex], LB_NoiseCalFactors, LBSimData);

         //LB Noise Source ENR
         FloatS LB_ENR = LB_NoiseCalFactors[SITE_1][8];

         //LB NS loss
         FloatS LB_S21_Abs = pow(LB_NoiseCalFactors[SITE_1][2], 2) + pow(LB_NoiseCalFactors[SITE_1][3], 2);
         FloatS LB_NS_Loss = 1 / LB_S21_Abs;  //loss = 1/ee
         if (APPTrace)  std::cout << "LB_NS_Loss: " << LB_NS_Loss  << std::endl;

         FloatS ENR_ALB = LB_ENR * LB_NS_Loss;

         if (coldSpurFreeArray[pinIndex][freqIndex] <= 0.0) coldSpurFreeArray[pinIndex][freqIndex] = 1e-9;

         FloatS Rx_Ycal = hotSpurFreeArray[pinIndex][freqIndex] / coldSpurFreeArray[pinIndex][freqIndex];

         FloatS Fsys;
         if (Rx_Ycal == 1)    //avoid divide by zero
            Fsys = 1e21;
         else
         {
            Fsys = ENR_ALB / (Rx_Ycal - 1.0);
         }

         FloatS NFSys_db = 10 * log10f(Fsys + 0);

         if (using_sim)
         {
            NFSys_db = MATH.Rnd();
            hotSpurFreeArray[pinIndex][freqIndex] = MATH.Rnd() / 10e8;
            coldSpurFreeArray[pinIndex][freqIndex] = MATH.Rnd() / 10e10;
         }

         FloatS target = 11.0;
         FloatS loLimit = 10.0;
         FloatS hiLimit = 13.0;
		 
		 target = 1.230754e-9*frequencyList[freqIndex] +9.17;
		 hiLimit = 1.230754e-9*frequencyList[freqIndex] +9.906;
		 loLimit = 8;
		 
         dlogID = base_dlogID  + int(frequencyList[freqIndex] / 1e6);

         StringS dlogString = "Nighthawk NFsys: " + pinList[pinIndex].GetName() + "\tFrequency: " + CONV.FloatToString(frequencyList[freqIndex]);

         TestResult |= DLOG.Value(pinList[pinIndex], NFSys_db, loLimit, hiLimit, "", dlogString, UTL_VOID, UTL_VOID, dlogID, ER_PASS, true);

         if (APPTrace)  std::cout << "Add Value To Plot Array " << pinIndex  << "\tFreq Index: "   << freqIndex << std::endl;
#if NH_PLOT
         Plot_ColdNoise.Y_Data[0][freqIndex] = frequencyList[freqIndex];
         Plot_ColdNoise.Y_Data[pinIndex + 1][freqIndex] = coldSpurFreeArray[pinIndex][freqIndex];
         Plot_ColdNoise.Y_DataLabels[pinIndex + 1] =  pinList[pinIndex].GetName();

         Plot_HotNoise.Y_Data[0][freqIndex] = frequencyList[freqIndex];
         Plot_HotNoise.Y_Data[pinIndex + 1][freqIndex] = hotSpurFreeArray[pinIndex][freqIndex];
         Plot_HotNoise.Y_DataLabels[pinIndex + 1] =  pinList[pinIndex].GetName();

         Plot_NFSys.Y_Data[0][freqIndex] = frequencyList[freqIndex];
         Plot_NFSys.Y_Data[pinIndex + 1][freqIndex] = NFSys_db;
         Plot_NFSys.Y_DataLabels[pinIndex + 1] =  pinList[pinIndex].GetName();
#endif

      } //for FreqIndex

      DLOG.Text("");

		std::cout << std::endl;
   } //next pin
#if NH_PLOT
   //Plot The data
   if (EnablePlots)
   {
      if (APPTrace)  std::cout << "In Plot Cal Data" << std::endl;

      //Plot The Cold Noise
      Plot_ColdNoise.Name = "Cold Noise";
      Plot_ColdNoise.X_DataLabel = "Frequency";
      PlotNoiseData(Plot_ColdNoise);

      //Plot The Hot N
      Plot_HotNoise.Name = "Hot Noise";
      Plot_HotNoise.X_DataLabel = "Frequency";
      PlotNoiseData(Plot_HotNoise);

      //Plot NFSys
      Plot_NFSys.Name = "NFSys";
      Plot_NFSys.X_DataLabel = "Frequency";
      PlotNoiseData(Plot_NFSys);
   } //If plot enabled
#endif
   return (TestResult);

} //Noise Verify



void PlotNoiseData(Struct_PlotData plotData)
{
#if NH_PLOT
   GNUPlotSV NoisePlot(plotData.Name);
   NoisePlot.SetBinaryDataFileMode(false);
   NoisePlot.SetPersist();
   NoisePlot.SetXLabel(plotData.X_DataLabel);
   NoisePlot.SetYLabel(plotData.Y_DataLabels[0]);
   NoisePlot.SetTitle(plotData.Name);
   NoisePlot.PlotXY(plotData.Y_Data, plotData.Y_DataLabels, "", "", true, true);
   WriteSVArray(plotData.Y_Data[0], "/tmp/" + plotData.Name + ".txt", ",");
   NoisePlot.Close();
#endif
}
