/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/




#include "kestrel_verify.h"
//#include "gpib_N1914.h"

 



TMResultM KestrelVerify(void)
{
TMResultM   TestResult     = TM_PASS;
bool retVal = true;
StringS returnString;

        DLOG.Text(" ");
        DLOG.Text("*************************************************************************************************************************************************");
        DLOG.Text("****************************************************                                 ************************************************************");
        DLOG.Text("****************************************************        Kestrel Verify           ************************************************************");
        DLOG.Text("****************************************************                                 ************************************************************");
        DLOG.Text("*************************************************************************************************************************************************");


        TestResult |= VerifyEBandSources();
        TestResult |= VerifyEBandMeasure();
        TestResult |= VerifyQBandSources();
        TestResult |= VerifyQBandMeasure();

        return TestResult;
}


TMResultM VerifyEBandSources(UnsignedS port,FloatS startLevel,FloatS stopLevel, FloatS stepSize)
{
RF.Initialize(RF_INITIALIZE_PARTIAL);
TMResultM   TestResult     =  TM_PASS;
FloatS1D Real_Imag;

PinM pinEBandSource  = "EBandSrc";  
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";    


PinML allCbits;


int maxEBandChannels = 4;
int maxQBandChannels =1;


int testID = 1000000;
StringS dlogString;
FloatS verifyValue;
FloatS srcLevel = -0.0;
StringS  powerMeterVal;
UnsignedS N1914Channel = 1;
 
UnsignedS startPort;
UnsignedS stopPort;




        if ((port ==0) || (port > 4)) 
        {
                startPort =1;
                stopPort = 4;
        }
        else
        {
                startPort =port;
                stopPort = port;
        }


        KestrelOpenCalfiles(EBandPins, QBandPins);
						 KestrelOpenCableCalfiles(EBandPins, QBandPins);

        bool plotData = false;

        //Get the size of Frequency List size
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);    
        int numFreqs = frequencyList.GetSize();

        //Arrays for plotting
        FloatS2D   EBandSopurcePlotArray(maxEBandChannels,numFreqs);

        //Setup the N1914 power meter
        Initalise_N1914();
        CheckStatus_N1914();
        ClearErrors_N1914();
        
        //Setup the Source and resolve it
        RF.DefineSetup("SrcSetup", pinEBandSource, RF_SOURCE_CW);
        RF.ResolveSetup("SrcSetup");

	//Pin Loop
        for (UnsignedS  sourceIndex = startPort; sourceIndex <= stopPort; ++sourceIndex)
        {

		//TODO Prompt user to move Power meter to next EBand Source Output

		//TODO configure EBand Source Module to select correct source output

		//Frequency Loop
                for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
                {
                        FloatS srcFrequency = frequencyList[freqListIter];
                        if (( srcFrequency < 76e9) ||  ( srcFrequency > 81e9))
                          continue;        



            allCbits = EBandSrcCtrlPins[sourceIndex-1] + EBandSrcLOCtrlPins[sourceIndex-1];
            KestrelCloseCBits(allCbits);
			KestrelSetEBandSource(pinEBandSource,sourceIndex, srcFrequency, -15.0, true, false, false);          // Set to Max power out of Kestrel with only Module Calfactors
			TIME.Wait(0.100);

			
			RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);


                        for (srcLevel = startLevel; srcLevel <= stopLevel; srcLevel = srcLevel + stepSize)
                        {

                                                
                        KestrelSetEBandSource(pinEBandSource,sourceIndex, srcFrequency, srcLevel,true,false,false);

                        
                        
                     //   RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);
                        Configure_N1914(srcFrequency, 1, 4);
                        //settle time for the N1914 RF Power meter
                        TIME.Wait(5);
                        powerMeterVal = ReadPower_N1914(N1914Channel);


                        //calculate Verify Value
                        verifyValue = powerMeterVal;  //TODO fix this calculation
                        FloatS error  = verifyValue - srcLevel;

                        FloatS target = 0.0;
                        FloatS loLimit = -1.0;
                        FloatS hiLimit = +1.0;

                        dlogString = "Eband Source: " + sourceIndex + "\tFrequency: " + srcFrequency +"\tLevel: " + srcLevel;
                        TestResult |= Kestrel_Dlog(testID, pinEBandSource, error, target, loLimit, hiLimit, " dBM", dlogString);


			RF.SetPathMode(pinEBandSource, RF_PATH_NORMAL);

                        //Save the value to the Plot object
                        //EBandSopurcePlotArray[sourceIndex][freqListIter] = error;
                     }//Loop Level

                } //Frequency Loop
        } //EBandSource Loop
        
        //shut RF off
        //RF.Terminate(pinEBandSource);

        //Plot Data
        if (plotData == true)
        {
                DataPlot EBandPlot("EBand  Source Verify");
                

                PlotAxisConfig PlotxAxisConfig;
                PlotxAxisConfig  = EBandPlot.GetAxisConfig 	( 	X_PLOT_AXIS ,0);
                PlotxAxisConfig.Label="GHZ";
                PlotxAxisConfig.Min = 76;
                PlotxAxisConfig.Max = 81;
                PlotxAxisConfig.Mode = PLOT_NO_AUTO_SCALE ;
                
                PlotAxisConfig PlotyAxisConfig;
                PlotyAxisConfig  = EBandPlot.GetAxisConfig 	( 	Y_PLOT_AXIS ,0);
                PlotyAxisConfig.Label="dBm";
                
                
                
                
                
                EBandPlot.ConfigureAxis( 	X_PLOT_AXIS,0,PlotxAxisConfig);
                EBandPlot.ConfigureAxis( 	Y_PLOT_AXIS,0,PlotyAxisConfig);
               
               
               PlotWS workspace;
               EBandPlot.AddToFinder("WS1");
                workspace.AddPlot(EBandPlot); // add plot to workspace



 
        
        
        
        
        


                EBandPlot.SetData("EBand Source 1", EBandSopurcePlotArray[0]);
                EBandPlot.SetData("EBand Source 2", EBandSopurcePlotArray[1]);
                EBandPlot.SetData("EBand Source 3", EBandSopurcePlotArray[2]);
                EBandPlot.SetData("EBand Source 4", EBandSopurcePlotArray[3]);

           
        }
        KestrelCloseCalfiles();
        return TestResult;
}
 





TMResultM VerifyEBandMeasure(UnsignedS srcPort,UnsignedS msrPort,FloatS startLevel,FloatS stopLevel, FloatS stepSize, BoolS ApplyCableCalFactor_SRC, BoolS ApplyCableCalFactor_MEAS,    BoolS ApplyDUTCalFactor_SRC,BoolS ApplyDUTCalFactor_MEAS,FloatS MsrLevel, BoolS plotData, StringS DataFileNote)
{

TMResultM   TestResult     =  TM_PASS;
UnsignedS measureAverages = 32;
PinML allCbits;

int testID = 2000000;
StringS dlogString;
FloatS verifyValue;
FloatS1D srcRealImag;
FloatS1D msrRealImag;
FloatS srcLevel =-20.0;
//FloatS msrLevel = -20.0;
UnsignedS startSrcPort;
UnsignedS stopSrcPort;

UnsignedS startMsrPort;
UnsignedS stopMsrPort;


FloatS startWait = 0.030;

PinM pinEBandSource  = "EBandSrc";  
PinM pinEBandMeasure  = "EBandMeasure";
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";

PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
int maxEBandChannels = 4;
int maxQBandChannels =1;





        KestrelOpenCalfiles(EBandPins, QBandPins);
				 KestrelOpenCableCalfiles(EBandPins, QBandPins);

        frequencyList = KestrelReadFrequencyFile(frequencyFilename);
        if (frequencyList != UTL_VOID)
        {
        
        //Get the size of Frequency List
        int numFreqs = frequencyList.GetSize();
        //Arrays for plotting
        
        
        IntS EFreq_Start_Index = 0;
        
        for (int freq_index = 0; freq_index < numFreqs; freq_index ++)
        {
                if (frequencyList[freq_index] > 76.0GHz)
                {
                        EFreq_Start_Index = freq_index;
                        break;
                }
        }
        
        FloatS1D E_frequencyList = frequencyList.Slice(EFreq_Start_Index -1, numFreqs -1 );
        
        UnsignedS NumEFreqs = E_frequencyList.GetSize();
        
        StringS1D Headers(NumEFreqs + 1, "");

        
        
       UnsignedS NumLevels = MATH.Truncate((startLevel - stopLevel) / MATH.Abs(stepSize));
       
       FloatS2D Results(NumEFreqs + 1, NumLevels + 1, -100.0);

        for (int freq_index = 0; freq_index < NumEFreqs; freq_index ++)
        {
                Headers[freq_index + 1] = "Freq_" + FloatS(E_frequencyList[freq_index]/1.0e9).GetText() + "GHz";
        }



       IntS numEBandFreqs = 0;
       for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
        {
                FloatS srcFrequency = frequencyList[freqListIter];       
                if (( srcFrequency >= 76e9) &&  ( srcFrequency <= 81e9))
                {
                        ++numEBandFreqs;
                }
        }
     
       
        
       FloatS2D EBandMeasureInPlotArray(maxEBandChannels,numEBandFreqs);	
       FloatS  powerMeasurerVal;

cout<<"SrcPort = " <<msrPort << "\tMeasure Port = " <<msrPort << endl;
        //TODO setup EBand Source and Measure Modules

        if ((srcPort ==0) || (srcPort > 4)) 
        {
                startSrcPort =1;
                stopSrcPort = 4;
        }
        else
        {
                startSrcPort =srcPort;
                stopSrcPort = srcPort;
        }

        if ((msrPort ==0) || (msrPort > 4)) 
        {
                startMsrPort =1;
                stopMsrPort = 4;
        }
        else
        {
                startMsrPort =msrPort;
                stopMsrPort = msrPort;
        }














testID = 10000; 

	//Setup the Source and measure and resolve it
	RF.DefineSetup("EbandSetup", pinEBandSource, RF_SOURCE_CW);
        RF.DefineSetup("EbandSetup", pinEBandMeasure, RF_MEASURE);
        RF.ResolveSetup("EbandSetup");
        
        FloatS SetMsrLevel = MsrLevel;
        if (MsrLevel > 50.0)      //   Shorthand: SET MsrLevel very high in testtool to allow for varying MsrLevel based on sourcelevel setting
                SetMsrLevel = 10.0;
        
       // RF.SetDigitizer (pinEBandMeasure, 4.096e6, 4096, measureAverages, RF_AVERAGE_POWER);
        FloatS RBW = 1.0KHz;
        RF.SetMeasure (pinEBandMeasure, RF_SCALAR, SetMsrLevel, 6.0GHz , RBW, measureAverages, RF_AVERAGE_POWER);
        RF.Prepare();
        TIME.Wait(10.0);

UnsignedS srcIndex =0;

	//Pin Loop
	for (UnsignedS  measureIndex = startMsrPort; measureIndex <= stopMsrPort; ++measureIndex)
	{

		//TODO Prompt user to move Power meter to next EBand Source Output

       
        
        if (srcPort == 0)
                srcIndex = measureIndex;
        else         
                 srcIndex = srcPort;
                
         cout<<"In Module Loop.  Measure Index "<<measureIndex    << "\t Src Port  " << srcPort << endl;        
        
        
        allCbits = EBandSrcCtrlPins[srcIndex-1] + EBandSrcLOCtrlPins[srcIndex-1] + EBandMsrCtrlPins[measureIndex-1] + EBandMsrLOCTRLPins[measureIndex-1];
        KestrelCloseCBits(allCbits);

        BoolS firstFreq = true;









		//Frequency Loop
        IntS plotIndex=0;        
        UnsignedS EFreqIndex = 1;
        for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
        {
                FloatS srcFrequency = frequencyList[freqListIter];
                FloatS rfFrequency = EBandBaseFreq -  srcFrequency;            
                if (( srcFrequency < 76e9) ||  ( srcFrequency > 81e9))
                {
                        continue;   
                }
                
                if (MsrLevel > 50.0)      //   Shorthand: SET MsrLevel very high in testtool to allow for varying MsrLevel based on sourcelevel setting
                        SetMsrLevel = 10.0;

                 KestrelSetEBandSource(pinEBandSource,srcIndex, srcFrequency, -15.0, true, false, false);       // Set to Max power out of Kestrel with only Module Calfactors  

                 RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);


                RF.SetMeasure (pinEBandMeasure, RF_SCALAR, SetMsrLevel, rfFrequency , RBW, measureAverages, RF_AVERAGE_POWER);
                TIME.Wait(.02);
                RF.Prepare();
                TIME.Wait(.02);
                
                



                UnsignedS LevelIndex = NumLevels;
                for (srcLevel = startLevel; srcLevel >= stopLevel; srcLevel = srcLevel + stepSize)
                {
                        Results[0][LevelIndex] = srcLevel;

                        //Set Kestrel Source, apply source Cal factors, dont apply DUT Calfactors. apply Cable Calfactors
                        //KestrelSetEBandSource(pinEBandSource,srcIndex, srcFrequency, 15, true,false,ApplyCableCalFactor_SRC);        
                        //TIME.Wait(0.005);
                        //Set Kestrel Source, apply source Cal factors, dont apply DUT Calfactors. apply Cable Calfactors
                        KestrelSetEBandSource(pinEBandSource,srcIndex, srcFrequency, srcLevel, true, ApplyDUTCalFactor_SRC, ApplyCableCalFactor_SRC);        
                         //setup the measure
                    //     RF.SetMeasure (pinEBandMeasure, RF_SCALAR, -30.0 + srcLevel, rfFrequency ,1KHz, measureAverages, RF_AVERAGE_POWER);
                    //     RF.Prepare();

                        if (MsrLevel > 50.0)      //   Shorthand: SET MsrLevel very high in testtool to allow for varying MsrLevel based on sourcelevel setting
                        {
                                SetMsrLevel = srcLevel - 16.0;
                                RF.SetMeasure (pinEBandMeasure, RF_SCALAR, SetMsrLevel, rfFrequency , RBW, measureAverages, RF_AVERAGE_POWER);
                                TIME.Wait(.02);
                                RF.Prepare();
                                TIME.Wait(.02);
                        }
                        
                        //Wait for Source to settle
                        //First time 
                        if((srcLevel == startLevel) && (firstFreq == true))
                        {
                                TIME.Wait(0.5);
                                firstFreq = false;
                        }
                        else
                                TIME.Wait(startWait);
                                
                        if (srcFrequency > 81.9e9)
                                TIME.Wait(0.5);


                        RF.StartMeasure(pinEBandMeasure);
                        FloatM simValue = srcLevel;

                        //Read Power. Only apply the module cal factor. the Source will take care of the Cable
                        powerMeasurerVal = KestrelMeasureEBand (pinEBandMeasure,measureIndex,srcFrequency, true, ApplyDUTCalFactor_MEAS, ApplyCableCalFactor_MEAS);



                        if (debugPrint)  cout << "RF Pin Measure: " << powerMeasurerVal << endl;

                        verifyValue = powerMeasurerVal-srcLevel;

                        FloatS target = 0.0;
                        FloatS loLimit = -1.5;
                        FloatS hiLimit = +1.5;
                        

                        
                        testID = 0;
                        testID += 10000000 * measureIndex;
                        testID += 100000 * MATH.Abs(srcLevel -20);
                        testID += (int)(double)(srcFrequency/1.0e6);
                        
                        dlogString = "Eband Measure Gain: " + measureIndex + "\tFrequency: " + CONV.FloatToString(srcFrequency) + "\t Level: " + CONV.FloatToString(srcLevel) ;
                        TestResult |= Kestrel_Dlog(testID, pinEBandSource, verifyValue, target, loLimit, hiLimit, "", dlogString);

               //         dlogString = "RF16 Measure Value: " + measureIndex + "\tFrequency: " + CONV.FloatToString(srcFrequency) + "\t Level: " + CONV.FloatToString(srcLevel) ;
               //         TestResult |= Kestrel_Dlog(++testID, pinEBandSource, Rf16MeasureVal[SITE_1], target, loLimit, hiLimit, "", dlogString);

                        Results[EFreqIndex][LevelIndex] = verifyValue;
                        LevelIndex = LevelIndex -  1;
                        TIME.Wait(0.0);

                        RF.SetPathMode(pinEBandSource, RF_PATH_NORMAL);

                }//level Loop
                EFreqIndex = EFreqIndex + 1;

                //DLOG.Text(" ");
                EBandMeasureInPlotArray[measureIndex-1][plotIndex] = verifyValue;
                ++plotIndex;
                
         } //Frequency Loop
         DLOG.Text(" ");  
        } //EBandSource Loop

        //shut RF off
        //RF.Terminate(pinEBandSource);  
        //RF.Terminate(pinEBandMeasure);  


	//Plot Data
        
        if (plotData == true)
        {
                DataPlot EBandSourcePlot("EBand  Measure Verify");
                PlotWS workspace;

                EBandSourcePlot.AddToFinder("WS1");
                workspace.AddPlot(EBandSourcePlot); // add plot to workspace

                EBandSourcePlot.SetData("EBand Measure 1", EBandMeasureInPlotArray[0]);
                EBandSourcePlot.SetData("EBand Measure 2", EBandMeasureInPlotArray[1]);
                EBandSourcePlot.SetData("EBand Measure 3", EBandMeasureInPlotArray[2]);
                EBandSourcePlot.SetData("EBand Measure 4", EBandMeasureInPlotArray[3]);
        }
/*
        if (1)
        {
            StringS PlotTitle = "";
            if (ApplyCableCalFactor_SRC)
                PlotTitle = "Kestrel E-Band Measure Linearity: EM" + msrPort.GetText();
            if (ApplyCableCalFactor_MEAS)
                PlotTitle = "Kestrel E-Band Source Linearity: ES" + srcPort.GetText();
            GNUPlotSV  LevelErrorPlot("level_error_plot", PlotTitle);
            LevelErrorPlot.SetPersist(true);
            LevelErrorPlot.SetXLabel("Programmed Level @ WR12");
            LevelErrorPlot.SetYLabel("Level Compression [dBm]");
            LevelErrorPlot.PlotXY(Results, Headers);
            LevelErrorPlot.Close();
            StringS fname_str = "/tmp/level_error_";
            if (ApplyCableCalFactor_SRC)     // If apply cable calfactor to src side only, then sourelevel is the level at the Msr Input
                fname_str = fname_str + "RFMeasRange_" + DataFileNote + "M" + MATH.Abs(MsrLevel).GetText() + "dBm_Kestrel_EM" + msrPort.GetText() + "_" + GetDateTimeString() + ".txt";
            if (ApplyCableCalFactor_MEAS)     // If apply cable calfactor to msr side only, then sourelevel is the level at the source output
                fname_str = fname_str + "RFSrcRange_" + DataFileNote + "M" + MATH.Abs(MsrLevel).GetText() + "dBm_Kestrel_ES" + srcPort.GetText() + "_" + GetDateTimeString() + ".txt";
            WriteSVArray(Results,  Headers, fname_str);
            cout << "Saved File:" << endl << fname_str << endl << endl;

        }
        
*/


        KestrelCloseCalfiles();
        return TestResult;
        }//If Freq File Exists
        else
        return TM_FAIL;
        
        
       
}




TMResultM VerifyQBandSources(void)
{



bool plotData = false;
TMResultM   TestResult     =  TM_PASS;
FloatS1D Real_Imag;

int testID = 1000000;
StringS dlogString;
FloatS verifyValue;
FloatS srcLevel = 0.0;
FloatS  powerMeterVal;
UnsignedS N1914Channel = 1;

PinM pinQBandSource  = "QBandSrc";   
PinM pinQBandMeasure  = "QBandMeasure"; 

PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
int maxQBandChannels =1;


        KestrelOpenCalfiles(EBandPins, QBandPins);
						 KestrelOpenCableCalfiles(EBandPins, QBandPins);
         //Get the size of Frequency List Size
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);   
        int numFreqs = frequencyList.GetSize();
        //Arrays for plotting
        FloatS1D QBandSourceOutPlotArray1(numFreqs);



        //Setup the N1914 power meter
        Initalise_N1914();
        CheckStatus_N1914();
        ClearErrors_N1914();

        //Setup the Source and resolve it
        RF.DefineSetup("SrcSetup", pinQBandSource, RF_SOURCE_CW);
        RF.ResolveSetup("SrcSetup");

        //Pin Loop
        for (UnsignedS  sourceIndex = 0; sourceIndex < maxQBandChannels; ++sourceIndex)
        {

        //TODO Prompt user to move Power meter to next QBand Source Output

        //TODO configure QBand Source Module to select correct source output


        //Frequency Loop
                for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
                {
                        FloatS srcFrequency = frequencyList[freqListIter];
                        if (( srcFrequency < 38e9) ||  ( srcFrequency >41e9))
                                continue;     
                        
                        RF.SetPathMode(pinQBandSource, RF_PATH_LOCKED);
                        KestrelSetQBandSource(pinQBandSource,srcFrequency, srcLevel, true,false,false);
                        Configure_N1914(srcFrequency, N1914Channel, 4);

                        //settle time for the N1914 RF Power meter
                        TIME.Wait(10);
                        RF.SetPathMode(pinQBandSource, RF_PATH_LOCKED);

                        StringS powerMeterValString = ReadPower_N1914(N1914Channel);

                        if (debugPrint)  cout << "Power Meter Reading: " << powerMeterVal << endl;
                        powerMeterVal = powerMeterValString;

                        //calculate Verify Value
                        verifyValue = srcLevel - powerMeterVal;  //TODO fix this calculation

                        FloatS target = 0.0;
                        FloatS loLimit = -1.0;
                        FloatS hiLimit = +1.0;

                        dlogString = "QBand Source: " + sourceIndex + "\tFrequency: " + srcFrequency;
                        TestResult |= Kestrel_Dlog(testID, pinQBandSource, verifyValue, target, loLimit, hiLimit, " dBM", dlogString);

                        //Save the value to the Plot object
                        QBandSourceOutPlotArray1[freqListIter] = verifyValue;
                        RF.SetPathMode(pinQBandSource, RF_PATH_NORMAL);
                } //Frequency Loop
        } //QBandSource Loop

        //shut RF off
        //RF.Terminate(pinQBandSource);

        //Plot Data
        if (plotData == true)
        {
                DataPlot QBandPlot("QBand Source Verify");
                PlotWS workspace;
                QBandPlot.AddToFinder("WS1");
                workspace.AddPlot(QBandPlot); // add plot to workspace
                QBandPlot.SetData("QBand Source 1", QBandSourceOutPlotArray1);
        }
        KestrelCloseCalfiles();
        return TestResult;
}



TMResultM VerifyQBandMeasure(
        FloatS startLevel,
        FloatS stopLevel,
        FloatS stepSize,
        BoolS ApplyCableCalFactor_SRC,
        BoolS ApplyCableCalFactor_MEAS,
        FloatS MsrLevel,
        BoolS plotData,
        StringS DataFileNote
        )
{

TMResultM   TestResult     =  TM_PASS;
int maxQBandMeasure = 1;
UnsignedS measureAverages = 16;

        
int testID = 2000000;
StringS dlogString;
FloatS verifyValue;
FloatS1D srcRealImag;
FloatS1D msrRealImag;

FloatS startWait = 0.030;

PinM pinQBandSource  = "QBandSrc";   
PinM pinQBandMeasure  = "QBandMeasure"; 
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
int maxQBandChannels =1;

        KestrelOpenCalfiles(EBandPins, QBandPins);
						 KestrelOpenCableCalfiles(EBandPins, QBandPins);
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);    



if (frequencyList != UTL_VOID)
{



//Get the size of Frequency List size
int numFreqs = frequencyList.GetSize();

        IntS QFreq_Stop_Index = 0;
        for (int freq_index = 0; freq_index < numFreqs; freq_index ++)
        {
                if (frequencyList[freq_index] > 50.0GHz)
                {
                        QFreq_Stop_Index = freq_index;
                        break;
                }
        }
        
        FloatS1D Q_frequencyList = frequencyList.Slice(0, QFreq_Stop_Index - 1);
        UnsignedS NumQFreqs = Q_frequencyList.GetSize();
        StringS1D Headers(NumQFreqs + 1, "");
        
       UnsignedS NumLevels = MATH.Truncate((startLevel - stopLevel) / MATH.Abs(stepSize));
       
       FloatS2D Results(NumQFreqs + 1, NumLevels + 1, -100.0);

        for (int freq_index = 0; freq_index < NumQFreqs; freq_index ++)
        {
                Headers[freq_index + 1] = "Q_" + FloatS(Q_frequencyList[freq_index]/1.0e9).GetText() + "GHz";
        }



       IntS numQBandFreqs = 0;
     


//Arrays for plotting
FloatS1D QBandMeasureInPlotArray1(numFreqs);
FloatS  powerMeasurerVal;

   //TODO setup QBand Source and Measure Modules


        //Setup the Source and measure and resolve it
        RF.DefineSetup("QbandSetup", pinQBandSource, RF_SOURCE_CW);
        RF.DefineSetup("QbandSetup", pinQBandMeasure, RF_MEASURE);
        RF.ResolveSetup("QbandSetup");

        
      RF.SetMeasure (pinQBandMeasure, RF_SCALAR, 0.0,6e9 , 1kHz, measureAverages, RF_AVERAGE_POWER);
      RF.Prepare();
      TIME.Wait(10);

        //Pin Loop
        
        

        
        for (UnsignedS  measureIndex = 0; measureIndex < maxQBandChannels; ++measureIndex)
        {

        //TODO Prompt user to move Power meter to next QBand Source Output
                //Frequency Loop
                UnsignedS QFreqIndex = 1;
                for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
                {
                        FloatS srcFrequency = frequencyList[freqListIter];
                        if (( srcFrequency < 38e9) ||  ( srcFrequency >41e9))
                        continue;     
                            
      
                        
                                UnsignedS LevelIndex = NumLevels;
                                for (FloatS srcLevel = startLevel; srcLevel >= stopLevel; srcLevel = srcLevel + stepSize)                               
                                {
                                        Results[0][LevelIndex] = srcLevel;    // At Coax
                                        //Results[0][LevelIndex] = srcLevel + 8.0;    // Extrapolation at DUT for MSR RANGE

//                                        RF.SetMeasure (pinQBandMeasure, RF_SCALAR, srcLevel,QBandBaseFreq - srcFrequency , 1kHz, measureAverages, RF_AVERAGE_POWER);
                                        RF.SetMeasure (pinQBandMeasure, RF_SCALAR, MsrLevel ,QBandBaseFreq - srcFrequency , 1kHz, measureAverages, RF_AVERAGE_POWER);
                                        //RF.SetMeasure (pinQBandMeasure, RF_SCALAR, 0.0,QBandBaseFreq - srcFrequency , 1kHz, measureAverages, RF_AVERAGE_POWER);
                                        RF.Prepare();
                                        RF.SetPathMode(pinQBandSource, RF_PATH_LOCKED);
                                        KestrelSetQBandSource(pinQBandSource, srcFrequency, srcLevel, true,false,true);



                                        //Wait for Source to settle
                                        TIME.Wait(startWait);

                                        RF.StartMeasure(pinQBandMeasure);
                                        FloatM simValue = srcLevel;

                                        //Read Power
                                        powerMeasurerVal = KestrelMeasureQBand (pinQBandMeasure, srcFrequency ,true,false,false);
                                        if (debugPrint)  cout << "RF Pin Measure: " << powerMeasurerVal << endl;

                                        //correct the measure value with the measure cal factor
                                        if (debugPrint)      cout << "Cal Factor Calibration:  Src Val: " << srcLevel <<"\t - Measured Val: "  <<powerMeasurerVal << endl;
                                        verifyValue = powerMeasurerVal - srcLevel;

                                        FloatS target = 0.0;
                                        FloatS loLimit = -1.5;
                                        FloatS hiLimit = +1.5;

                                        dlogString = "QBand Measure Gain: " +  CONV.IntToString(measureIndex+1) + "\tFrequency: " + CONV.FloatToString(srcFrequency) + "\tLevel " + CONV.FloatToString(srcLevel);
                                        TestResult |= Kestrel_Dlog(++testID, pinQBandSource, verifyValue, target, loLimit, hiLimit, "", dlogString);

                                        //Save the value to the cal object
                                        QBandMeasureInPlotArray1[freqListIter] = verifyValue;
                                        
                                        Results[QFreqIndex][LevelIndex] = verifyValue;
                                        LevelIndex = LevelIndex -  1;
                                        TIME.Wait(0.0);
                                }//Level Loop

                        cout<<endl;
                        QFreqIndex = QFreqIndex + 1;
                        TIME.Wait(0.0);
                        RF.SetPathMode(pinQBandSource, RF_PATH_NORMAL);
                } //Frequency Loop
        } //QBandSource Loop
        //shut RF off
       // RF.Terminate(pinQBandSource);
       // RF.Terminate(pinQBandMeasure);
       /*
       
       
        if (plotData)
        {
            StringS PlotTitle = "";
            if (ApplyCableCalFactor_SRC)
                PlotTitle = "Kestrel Q-Band Measure Linearity";
            if (ApplyCableCalFactor_MEAS)
                PlotTitle = "Kestrel Q-Band Source Linearity";
            GNUPlotSV  LevelErrorPlot("level_error_plot", PlotTitle);
            LevelErrorPlot.SetPersist(true);
            LevelErrorPlot.SetXLabel("Programmed Level @ Coax");
            LevelErrorPlot.SetYLabel("Level Compression [dBm]");
            LevelErrorPlot.PlotXY(Results, Headers);
            LevelErrorPlot.Close();
            StringS fname_str = "/tmp/level_error_";
            if (ApplyCableCalFactor_SRC)     // If apply cable calfactor to src side only, then sourelevel is the level at the Msr Input
                fname_str = fname_str + "RFMeasRange_" + DataFileNote + "M" + MATH.Abs(MsrLevel).GetText() + "dBm_Kestrel_QM_";
            if (ApplyCableCalFactor_MEAS)     // If apply cable calfactor to msr side only, then sourelevel is the level at the source output
                fname_str = fname_str + "RFSrcRange_" + DataFileNote + "M" + MATH.Abs(MsrLevel).GetText() + "dBm_Kestrel_QS_";
            fname_str = fname_str + GetDateTimeString() + ".txt";
            WriteSVArray(Results,  Headers, fname_str);
            cout << "Saved File:" << endl << fname_str << endl << endl;

        }
        
*/
        //Plot Data
        if (plotData == true)
        {
                DataPlot QBandSourcePlot("QBand  Measure Verify");
                PlotWS workspace;
                QBandSourcePlot.AddToFinder("WS1");
                workspace.AddPlot(QBandSourcePlot); // add plot to workspace
                QBandSourcePlot.SetData("QBand Measure 1", QBandMeasureInPlotArray1);
        }
        KestrelCloseCalfiles();
        return TestResult;
        }// If Freq File Exists
        else 
        return TM_FAIL;
}



TMResultM VerifyHMMLB()
{

        FloatS testLevel = 0;
        FloatM1D LBCalFactor(8);


        RF.OpenAutoCalLoadBoard();
        //Setup the N1914 power meter
        Initalise_N1914();
        CheckStatus_N1914();
        ClearErrors_N1914();

        cout << "testFrequency\tresult\tlbCalFactor\terror"<<endl;
        for (FloatS testFrequency = 8e9; testFrequency <= 18e9; testFrequency = testFrequency+100e6) 
        {

                Configure_N1914(testFrequency, 1, 4);
                RF.SetAutoCalLoadBoardExternalSource(testLevel,testFrequency);
                //settle time for the N1914 RF Power meter
                TIME.Wait(5);
                StringS powerMeterVal = ReadPower_N1914(1);
                FloatS result = FloatS(powerMeterVal) - testLevel;
                
                RF.ReadAutoCalLoadBoardFactors("HMM_9", RF_AUTOCAL_EXTERNAL_SOURCE, testFrequency, LBCalFactor, UTL_VOID);

               //Protect against Log(0) Error
               if (LBCalFactor[SITE_1][2] == 0) LBCalFactor[SITE_1][2] = 1e-50;
               if (LBCalFactor[SITE_1][3] == 0) LBCalFactor[SITE_1][3] = 1e-50;
               FloatS lbCalFactor =   10 * MATH.Log((LBCalFactor[SITE_1][2] * LBCalFactor[SITE_1][2]) +  (LBCalFactor[SITE_1][3] * LBCalFactor[SITE_1][3]));
               FloatS error = result - lbCalFactor;

               cout << testFrequency  <<"\t" << result  <<  "\t" << lbCalFactor << "\t" << result<<endl;
        
        }//for frequency        


        return TM_PASS;





}








TMResultM VerifyEBandContacter(UnsignedS srcPort,UnsignedS msrPort,FloatS startLevel,FloatS stopLevel, FloatS stepSize, BoolS plotData)
{

TMResultM   TestResult     =  TM_PASS;
UnsignedS measureAverages = 16;
PinML allCbits;

int testID = 2000000;
StringS dlogString;
FloatS verifyValue;
FloatS1D srcRealImag;
FloatS1D msrRealImag;
FloatS srcLevel =0.0;
FloatS msrLevel = -30.0;
UnsignedS startSrcPort;
UnsignedS stopSrcPort;

UnsignedS startMsrPort;
UnsignedS stopMsrPort;


FloatS startWait = 0.030;

PinM pinEBandSource  = "EBandSrc";  
PinM pinEBandMeasure  = "EBandMeasure";
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";

PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
int maxEBandChannels = 4;
int maxQBandChannels =1;




        KestrelOpenCalfiles(EBandPins, QBandPins);

        frequencyList = KestrelReadFrequencyFile(frequencyFilename);
        if (frequencyList != UTL_VOID)
        {
        
        //Get the size of Frequency List
        int numFreqs = frequencyList.GetSize();
        //Arrays for plotting
       
       
       
       IntS numEBandFreqs = 0;
       for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
        {
                FloatS srcFrequency = frequencyList[freqListIter];       
                if (( srcFrequency >= 76e9) &&  ( srcFrequency <= 81e9))
                {
                        ++numEBandFreqs;
                }
        }
     
       
        
       FloatS2D EBandMeasureInPlotArray(maxEBandChannels,numEBandFreqs);	
       FloatS  powerMeasurerVal;

cout<<"SrcPort = " <<msrPort << "\tMeasure Port = " <<msrPort << endl;
        //TODO setup EBand Source and Measure Modules

        if ((srcPort ==0) || (srcPort > 4)) 
        {
                startSrcPort =1;
                stopSrcPort = 4;
        }
        else
        {
                startSrcPort =srcPort;
                stopSrcPort = srcPort;
        }

        if ((msrPort ==0) || (msrPort > 4)) 
        {
                startMsrPort =1;
                stopMsrPort = 4;
        }
        else
        {
                startMsrPort =msrPort;
                stopMsrPort = msrPort;
        }














testID = 10000; 

	//Setup the Source and measure and resolve it
	RF.DefineSetup("EbandSetup", pinEBandSource, RF_SOURCE_CW);
        RF.DefineSetup("EbandSetup", pinEBandMeasure, RF_MEASURE);
        RF.ResolveSetup("EbandSetup");
        
        
       // RF.SetDigitizer (pinEBandMeasure, 4.096e6, 4096, measureAverages, RF_AVERAGE_POWER);
        FloatS RBW = 1KHz;
        RF.SetMeasure (pinEBandMeasure, RF_SCALAR, -30.0 /*srcLevel*/, 6.0GHz , RBW, measureAverages, RF_AVERAGE_POWER);
        RF.Prepare();
        TIME.Wait(10.0);

UnsignedS srcIndex =0;

	//Pin Loop
	for (UnsignedS  measureIndex = startMsrPort; measureIndex <= stopMsrPort; ++measureIndex)
	{

		//TODO Prompt user to move Power meter to next EBand Source Output

       
        
        if (srcPort == 0)
                srcIndex = measureIndex;
        else         
                 srcIndex = srcPort;
                
         cout<<"In Module Loop.  Measure Index "<<measureIndex    << "\t Src Port  " << srcPort << endl;        
        
        
        allCbits = EBandSrcCtrlPins[srcIndex-1] + EBandSrcLOCtrlPins[srcIndex-1] + EBandMsrCtrlPins[measureIndex-1] + EBandMsrLOCTRLPins[measureIndex-1];
        KestrelCloseCBits(allCbits);

        BoolS firstFreq = true;









		//Frequency Loop
        IntS plotIndex=0;        
        for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
        {
                FloatS srcFrequency = frequencyList[freqListIter];
                FloatS rfFrequency = EBandBaseFreq -  srcFrequency;            
                if (( srcFrequency < 76e9) ||  ( srcFrequency > 81e9))
                {
                        continue;   
                }
                
                
                RF.SetMeasure (pinEBandMeasure, RF_SCALAR, -20, rfFrequency , RBW, measureAverages, RF_AVERAGE_POWER);
                TIME.Wait(.02);
                RF.Prepare();
                TIME.Wait(.02);




                for (srcLevel = startLevel; srcLevel >= stopLevel; srcLevel = srcLevel + stepSize)
                {
                       
                       

                        //Set Kestrel Source, apply source Cal factors, dont apply DUT Calfactors. apply Cable Calfactors
                        KestrelSetEBandSource(pinEBandSource,srcIndex, srcFrequency, 15, true,true,false);        
                        TIME.Wait(0.005);
                        //Set Kestrel Source, apply source Cal factors, dont apply DUT Calfactors. apply Cable Calfactors
                        KestrelSetEBandSource(pinEBandSource,srcIndex, srcFrequency, srcLevel, true,true,false);        
                         //setup the measure
                    //     RF.SetMeasure (pinEBandMeasure, RF_SCALAR, -30.0 + srcLevel, rfFrequency ,1KHz, measureAverages, RF_AVERAGE_POWER);
                    //     RF.Prepare();
                        RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);
                        
                        
                        //Wait for Source to settle
                        //First time 
                        if((srcLevel == startLevel) && (firstFreq == true))
                        {
                                TIME.Wait(0.5);
                                firstFreq = false;
                        }
                        else
                                TIME.Wait(startWait);


                        RF.StartMeasure(pinEBandMeasure);
                        FloatM simValue = srcLevel;

                        //Read Power. Only apply the module cal factor. the Source will take care of the Cable
                        powerMeasurerVal = KestrelMeasureEBand (pinEBandMeasure,measureIndex,srcFrequency,true,true,false);



                        if (debugPrint)  cout << "RF Pin Measure: " << powerMeasurerVal << endl;

                        verifyValue = powerMeasurerVal-srcLevel;

                        FloatS target = 0.0;
                        FloatS loLimit = -1.5;
                        FloatS hiLimit = +1.5;
                        

                        
                        testID = 0;
                        testID += 10000000 * measureIndex;
                        testID += 100000 * MATH.Abs(srcLevel -20);
                        testID += (int)(double)(srcFrequency/1.0e6);
                        
                        dlogString = "Eband Measure Gain: " + measureIndex + "\tFrequency: " + CONV.FloatToString(srcFrequency) + "\t Level: " + CONV.FloatToString(srcLevel) ;
                        TestResult |= Kestrel_Dlog(testID, pinEBandSource, verifyValue, target, loLimit, hiLimit, "", dlogString);

               //         dlogString = "RF16 Measure Value: " + measureIndex + "\tFrequency: " + CONV.FloatToString(srcFrequency) + "\t Level: " + CONV.FloatToString(srcLevel) ;
               //         TestResult |= Kestrel_Dlog(++testID, pinEBandSource, Rf16MeasureVal[SITE_1], target, loLimit, hiLimit, "", dlogString);




                }//level Loop
                //DLOG.Text(" ");
                EBandMeasureInPlotArray[measureIndex-1][plotIndex] = verifyValue;
                ++plotIndex;
                
         } //Frequency Loop
         DLOG.Text(" ");  
        } //EBandSource Loop

        //shut RF off
        //RF.Terminate(pinEBandSource);  
        //RF.Terminate(pinEBandMeasure);  


	//Plot Data
        
        if (plotData == true)
        {
                DataPlot EBandSourcePlot("EBand  Measure Verify");
                PlotWS workspace;

                EBandSourcePlot.AddToFinder("WS1");
                workspace.AddPlot(EBandSourcePlot); // add plot to workspace

                EBandSourcePlot.SetData("EBand Measure 1", EBandMeasureInPlotArray[0]);
                EBandSourcePlot.SetData("EBand Measure 2", EBandMeasureInPlotArray[1]);
                EBandSourcePlot.SetData("EBand Measure 3", EBandMeasureInPlotArray[2]);
                EBandSourcePlot.SetData("EBand Measure 4", EBandMeasureInPlotArray[3]);
        }


        KestrelCloseCalfiles();
        return TestResult;
        }//If Freq File Exists
        else
        return TM_FAIL;
        
        
       
}





















