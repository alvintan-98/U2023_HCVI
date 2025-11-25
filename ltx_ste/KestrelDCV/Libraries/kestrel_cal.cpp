/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/




#include "kestrel_cal.h"
//#include "gpib_N1914.h"




TMResultM KestrelCalibration(void)  
{



   TMResultM   TestResult     = TM_PASS;
	bool retVal = true;
	StringS returnString;

	DLOG.Text(" ");

	DLOG.Text("*************************************************************************************************************************************************");
	DLOG.Text("****************************************************                                 ************************************************************");
	DLOG.Text("****************************************************        Kestrel Calibration      ************************************************************");
	DLOG.Text("****************************************************                                 ************************************************************");
	DLOG.Text("*************************************************************************************************************************************************");



 //    KestrelOpenCalfiles();
 //    frequencyList = KestrelReadFrequencyFile(frequencyFilename);
     TestResult |= CalibrateEBandSources();
     TestResult |= CalibrateEBandMeasure();
     TestResult |= CalibrateQBandSource();
     TestResult |= CalibrateQBandMeasure();

     //Close Calfiles to ensure no memory leaks
    // KestrelCloseCalfiles();

	return TestResult;
}








TMResultM CalibrateEBandSources(UnsignedS port)
{
bool plotData = false;
TMResultM   TestResult     =  TM_PASS;
UnsignedS startPort,stopPort;
int testID = 1000000;
StringS dlogString;
FloatS calValue;
PinML allCbits;
FloatS firstPassSourceLevel = -40.0;
FloatS TargetPowerLevel = 0;

PinM pinEBandSource  = "EBandSrc";  
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
int maxEBandChannels = 4;
int maxQBandChannels =1;




        //Get the size of Frequency List
        KestrelOpenCalfiles(EBandPins, QBandPins);
				 KestrelOpenCableCalfiles(EBandPins, QBandPins);
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);
        if (frequencyList !=UTL_VOID)
        {
        
        int numFreqs = frequencyList.GetSize();

        //Arrays for plotting
        FloatS2D EBandSourceOutPlotArray1(maxEBandChannels,numFreqs);

        
        FloatS  powerMeterVal;
        UnsignedS N1914Channel = 1;

        //TODO setup EBand Source and Measure Modules

        //Setup the N1914 power meter
        Initalise_N1914();
        CheckStatus_N1914();
        ClearErrors_N1914();

   
        //Setup the Source and resolve it
        RF.DefineSetup("SrcSetup", pinEBandSource, RF_SOURCE_CW);
        RF.ResolveSetup("SrcSetup");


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

	//Pin Loop
	for (UnsignedS  sourceIndex = startPort; sourceIndex <= stopPort; ++sourceIndex)
	{

		//TODO Prompt user to move Power meter to next EBand Source Output


            allCbits = EBandSrcCtrlPins[sourceIndex-1] + EBandSrcLOCtrlPins[sourceIndex-1];
            KestrelCloseCBits(allCbits);

            KestrelSetEBandSource(pinEBandSource, sourceIndex, 80.0e9, firstPassSourceLevel,false,false,false);
            Configure_N1914(EBandBaseFreq, 1, 4);

            //Frequency Loop
            for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
            {
                  FloatS srcFrequency = frequencyList[freqListIter];
                  FloatS srcLevel = firstPassSourceLevel;
                  Configure_N1914(srcFrequency, 1, 4);


                  //only process the frequencies sutiable for the EBand range    
                  if (( srcFrequency < 76e9) ||  ( srcFrequency > 81e9))
                      continue;        


                 //LOCK SRC to Highest possible Kestrel Range
                 KestrelSetEBandSource(pinEBandSource, sourceIndex, srcFrequency, -15.0,false,false,false);   // Set to Max power out of Kestrel with only Module Calfactors
                 //RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);


                  //Pass 1      
                  KestrelSetEBandSource(pinEBandSource, sourceIndex, srcFrequency, firstPassSourceLevel,false,false,false);

                 //Configure_N1914(srcFrequency, 1, 4);

                  //Set source pin to freq and Level
                  if (debugPrint)  cout << "Setting Source Pin " << pinEBandSource   <<  " to Frequency " << srcFrequency   << "and Level " << srcLevel  << endl;
                  //settle time for the N1914 RF Power meter
                  TIME.Wait(2);

                  StringS powerMeterValString = ReadPower_N1914(N1914Channel);
                  if (debugPrint)  cout << "Power Meter Reading: " << powerMeterValString << endl;

                  //Convert String To FloatS
                  powerMeterVal = powerMeterValString;
                  srcLevel = srcLevel - powerMeterVal + TargetPowerLevel;
                       
                       
                       
                  //pass 2   
                  KestrelSetEBandSource(pinEBandSource, sourceIndex, srcFrequency, srcLevel,false,false,false);

                 //Configure_N1914(srcFrequency, 1, 4);

                  //Set source pin to freq and Level
                  if (debugPrint)  cout << "Setting Source Pin " << pinEBandSource   <<  " to Frequency " << srcFrequency   << "and Level " << srcLevel  << endl;
                  //settle time for the N1914 RF Power meter
                  TIME.Wait(2);

                  powerMeterValString = ReadPower_N1914(N1914Channel);
                  if (debugPrint)  cout << "Power Meter Reading: " << powerMeterValString << endl;


                   powerMeterVal = powerMeterValString;





                  //calculate Cal Value
                  calValue = MATH.Pow(10.0, (powerMeterVal - srcLevel)/20.0); 


                  FloatS target = 30.0;
                  FloatS loLimit = 10.0;
                  FloatS hiLimit = 50.0;

                  dlogString = "Eband Source Gain: " + sourceIndex + "\tFrequency: " + srcFrequency;
                  TestResult |= Kestrel_Dlog(++testID, pinEBandSource, powerMeterVal - srcLevel, target, loLimit, hiLimit, "", dlogString);


                  KestrelSetRIPairEBandSource ( sourceIndex,srcFrequency,calValue);

                  EBandSourceOutPlotArray1[sourceIndex-1][freqListIter] = calValue;         
                  RF.SetPathMode(pinEBandSource, RF_PATH_NORMAL);       
               
             } //Frequency Loop

             KestrelWriteFileEBand ();

	} //EBandSource Loop
	//shut RF off
	//RF.Terminate(pinEBandSource);
	//TODO put Eband Modules in to the reset state

 
 
	//Plot Data
	if (plotData == true)
	{
		DataPlot EBandSourcePlot("EBand Source Calibration");
		PlotWS workspace;

		EBandSourcePlot.AddToFinder("WS1");
		workspace.AddPlot(EBandSourcePlot); // add plot to workspace

		EBandSourcePlot.SetData("EBand Source 1", EBandSourceOutPlotArray1[0]);
		EBandSourcePlot.SetData("EBand Source 2", EBandSourceOutPlotArray1[1]);
		EBandSourcePlot.SetData("EBand Source 3", EBandSourceOutPlotArray1[2]);
		EBandSourcePlot.SetData("EBand Source 4", EBandSourceOutPlotArray1[3]);
    }
    KestrelCloseCalfiles();

    
	return TestResult;
   } //If freq File exists
   else //no freq File
   return  TM_FAIL;
   
   
   
}






TMResultM CalibrateEBandMeasure(UnsignedS port)
{
bool plotData = false;
TMResultM   TestResult     =  TM_PASS;
UnsignedS measureAverages = 32;
UnsignedS startPort,stopPort;
int testID = 2000000;
StringS dlogString;
FloatS calValue;
FloatS1D Real_Imag;
PinML allCbits;
FloatS startWait = 0.03;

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



	RF.Initialize(RF_INITIALIZE_PARTIAL);

	     //Get the size of Frequency List
        KestrelOpenCalfiles(EBandPins, QBandPins);
						 KestrelOpenCableCalfiles(EBandPins, QBandPins);
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);
     if (frequencyList != UTL_VOID)
     {
        
        
        
           
           
           int numFreqs = frequencyList.GetSize();
           //Arrays for plotting
           FloatS2D EBandMeasureInPlotArray1(maxEBandChannels,numFreqs);

           FloatS srcLevel =  -20.0;  // Was -10.0
           FloatS msrLevel =  0.0;   // was  -30.0
           FloatM MySimMeasData =0.0;
           FloatM powerMeasurerVal;


           //Setup the Source and measure and resolve it
           RF.DefineSetup("EbandSetup", pinEBandSource, RF_SOURCE_CW);
           RF.DefineSetup("EbandSetup", pinEBandMeasure, RF_MEASURE);
           RF.ResolveSetup("EbandSetup");
           RF.SelectSetup("EbandSetup");
          
          
           //RF.SetDigitizer (pinEBandMeasure, 4.096e6, 4096, measureAverages, RF_AVERAGE_POWER);
           FloatS RBW = 1.0KHz;
           RF.SetMeasure (pinEBandMeasure, RF_SCALAR, msrLevel, 6.0GHz , RBW, measureAverages, RF_AVERAGE_POWER);
           RF.Prepare();
           TIME.Wait(10.0);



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


           //Pin Loop
           for (UnsignedS  measureIndex = startPort; measureIndex <= stopPort; ++measureIndex)
           {

                   //TODO Prompt user to move Power meter to next EBand Source Output
     
                   allCbits = EBandSrcCtrlPins[measureIndex-1] + EBandSrcLOCtrlPins[measureIndex-1] + EBandMsrCtrlPins[measureIndex-1] + EBandMsrLOCTRLPins[measureIndex-1];
                   KestrelCloseCBits(allCbits);

   		        //Frequency Loop
                   UnsignedS plotIndex =0;         
                   for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
                   {
                           FloatS srcFrequency = frequencyList[freqListIter];
                           //only process the frequencies sutiable for the EBand range    
                           if (( srcFrequency < 76e9) ||  ( srcFrequency > 81e9))
                              continue;        

                           FloatS RFFrequency =  EBandBaseFreq- srcFrequency;

                           KestrelSetEBandSource(pinEBandSource,measureIndex, srcFrequency, -15.0, false, false, false);          // Set to Max power out of Kestrel with only Module Calfactors

                           //Apply Kestrel Source CalFactor. Do not Apply DUT Cal Factors. Apply Cable Calfactors.
                           RF.SetPathMode(pinEBandSource, RF_PATH_LOCKED);


                           KestrelSetEBandSource(pinEBandSource,measureIndex, srcFrequency, srcLevel, true,false,true);
															TIME.Wait(0.100);

                           RF.SetMeasure  (pinEBandMeasure, RF_SCALAR,msrLevel ,  RFFrequency  , RBW,measureAverages, RF_AVERAGE_POWER);
                           RF.Prepare();

                           TIME.Wait(startWait);
                           RF.StartMeasure (pinEBandMeasure);
                           FloatM simValue = srcLevel;
                           //Read Power. Remove the Cable cal factors from Source to Measure
                           powerMeasurerVal =   KestrelMeasureEBand (pinEBandMeasure, measureIndex,srcFrequency  ,false,false,false);

                           if (debugPrint)  cout << "RF Pin Measure: " << powerMeasurerVal[SITE_1] << endl;
    
                           //calculate Cal Value
                           calValue = MATH.Pow(10.0, ( powerMeasurerVal[SITE_1]- srcLevel  )  /20.0 );  

                           FloatS target = -15.0;
                           FloatS loLimit = -30.0;
                           FloatS hiLimit  =0.0;

                           dlogString = "Eband Measure Gain: " + CONV.UnsignedToString(measureIndex) + "\tFrequency: " + srcFrequency;
                           TestResult |= Kestrel_Dlog(++testID, pinEBandSource,  powerMeasurerVal[SITE_1]- srcLevel , target, loLimit, hiLimit, "", dlogString);

                           //Save the value to the cal object
                           KestrelSetRIPairEBandMeasure ( measureIndex,srcFrequency, calValue);
                           EBandMeasureInPlotArray1[measureIndex-1] [plotIndex]= calValue;
                           ++plotIndex;
                           RF.SetPathMode(pinEBandSource, RF_PATH_NORMAL);
                   } //Frequency Loop        
                   KestrelWriteFileEBand ();            
           } //EBandSource Loop
   	     //shut RF off
       //    RF.Terminate(pinEBandSource);
       //    RF.Terminate(pinEBandMeasure);

   	
           //Plot Data
           plotData =false;
           if (plotData == true)
           {
                   DataPlot EBandSourcePlot("EBand  Measure Calibration");
                   PlotWS workspace;

                   EBandSourcePlot.AddToFinder("WS1");
                   workspace.AddPlot(EBandSourcePlot); // add plot to workspace
                   EBandSourcePlot.SetData("EBand Source 1", EBandMeasureInPlotArray1[0]);
                   EBandSourcePlot.SetData("EBand Source 2", EBandMeasureInPlotArray1[1]);
                   EBandSourcePlot.SetData("EBand Source 3", EBandMeasureInPlotArray1[2]);
                   EBandSourcePlot.SetData("EBand Source 4", EBandMeasureInPlotArray1[3]);

           }
           KestrelCloseCalfiles();
           return TestResult;
        } //If Frequency List
        else
        return (TM_FAIL);
}





TMResultM CalibrateQBandSource(void)
{


TMResultM   TestResult     =  TM_PASS;

int testID = 1000000;
StringS dlogString;
FloatS calValue;
IntS freqCountQBand =0;
FloatS srcLevel = -20.0;
FloatS  powerMeterVal;
UnsignedS N1914Channel = 1;    

PinM pinQBandSource  = "QBandSrc";   
PinM pinQBandMeasure  = "QBandMeasure"; 
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";

int maxQBandChannels =1;


        //Get the size of Frequency List
        KestrelOpenCalfiles(EBandPins, QBandPins);
						 KestrelOpenCableCalfiles(EBandPins, QBandPins);
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);  
        if (frequencyList != UTL_VOID)
        {        
        
        
        int numFreqs = frequencyList.GetSize();
   
        //Frequency Loop
        for (int freqListIter = 0; freqListIter < numFreqs; ++freqListIter)
        {
                if (( frequencyList[freqListIter] >= 38e9) &&  ( frequencyList[freqListIter] <= 41e9))
                ++freqCountQBand;
        }



        //Arrays for plotting
        FloatS1D QBandSourceOutPlotArray1(freqCountQBand);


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

                        //Check Valid Frequency for QBand
                        if (( srcFrequency < 38e9) ||  ( srcFrequency >41e9))
                           continue;      

                        KestrelSetQBandSource(pinQBandSource, srcFrequency, 0.0, false, false, false);
                        RF.SetPathMode(pinQBandSource, RF_PATH_LOCKED);

                        FloatS rfFrequency =  QBandBaseFreq-srcFrequency;          
                        KestrelSetQBandSource(pinQBandSource,srcFrequency, srcLevel, false,false,false);

                        Configure_N1914(srcFrequency, N1914Channel, 4);

                        //Set source pin to freq and Level
                        if (debugPrint)  cout << "Setting Source Pin " << pinQBandSource   <<  " to Frequency " << srcFrequency   << "and Level " << srcLevel  << endl;
                        //settle time for the N1914 RF Power meter
                        TIME.Wait(5);

                        StringS powerMeterValString = ReadPower_N1914(N1914Channel);
                        if (debugPrint)  cout << "Power Meter Reading: " << powerMeterValString << endl;

                        //Convert String To FloatS
                        powerMeterVal = powerMeterValString;

                        //calculate Cal Value
                        calValue = MATH.Pow(10.0, (powerMeterVal - srcLevel)/20.0);  //TODO fix this calculation

                        FloatS target = 18.0;
                        FloatS loLimit = 10.0;
                        FloatS hiLimit = 25.0;

                        dlogString = "QBand Source Gain: " + sourceIndex + "\tFrequency: " + srcFrequency;
                        TestResult |= Kestrel_Dlog(testID, pinQBandSource, powerMeterVal - srcLevel, target, loLimit, hiLimit, "", dlogString);

                        KestrelSetRIPairQBandSource (srcFrequency,calValue);

                        //Save the data to the plot array
                        QBandSourceOutPlotArray1[freqListIter] = powerMeterVal - srcLevel;

			RF.SetPathMode(pinQBandSource, RF_PATH_LOCKED);
                } //Frequency Loop
        } //QBandSource Loop
        //shut RF off
       // RF.Terminate(pinQBandSource);
        
        //Save Calfiles
        KestrelWriteFileQBand ();

        //Plot Data
        bool plotData = false;
        if (plotData == true)
        {
                DataPlot QBandSourcePlot("QBand Source Calibration");
                PlotWS workspace;
                QBandSourcePlot.AddToFinder("WS1");
                workspace.AddPlot(QBandSourcePlot); // add plot to workspace
                QBandSourcePlot.SetData("QBand Source 1", QBandSourceOutPlotArray1);
        }

        KestrelCloseCalfiles();
        return TestResult;
        } //if freq File exists
        else
        return TM_FAIL;
}









TMResultM CalibrateQBandMeasure(void)
{
bool plotData = false;
TMResultM   TestResult     =  TM_PASS;
UnsignedS measureAverages = 16;

int testID = 2000000;
StringS dlogString;
FloatS calValue;
FloatS1D Real_Imag(2);
FloatS startWait = 0.03;


PinM pinQBandSource  = "QBandSrc";   
PinM pinQBandMeasure  = "QBandMeasure"; 
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
int maxQBandChannels =1;


        //Get the size of Frequency List
        KestrelOpenCalfiles(EBandPins, QBandPins);
				 KestrelOpenCableCalfiles(EBandPins, QBandPins);
        frequencyList = KestrelReadFrequencyFile(frequencyFilename);    
        if (frequencyList !=UTL_VOID)
        {        
        
        int numFreqs = frequencyList.GetSize();

        //Arrays for plotting
        FloatS1D QBandMeasureInPlotArray1(numFreqs);

        FloatS srcLevel = 0.0;
        FloatS  powerMeasurerVal;


        //TODO setup QBand Source and Measure Modules


        //Setup the Source and measure and resolve it
        RF.DefineSetup("QbandSetup", pinQBandSource, RF_SOURCE_CW);
        RF.DefineSetup("QbandSetup", pinQBandMeasure, RF_MEASURE);
        RF.ResolveSetup("QbandSetup");

        RF.SetMeasure (pinQBandMeasure, RF_SCALAR, srcLevel, 6e9, 1kHz, measureAverages, RF_AVERAGE_POWER);
       RF.Prepare();
       TIME.Wait(10);
        //Pin Loop
        for (UnsignedS  measureIndex = 0; measureIndex < maxQBandChannels; ++measureIndex)
        {

        //TODO Prompt user to move Power meter to next QBand Source Output

        //TODO configure QBand Source Module to select correct source output


        //Frequency Loop
                for (int freqListIter = 0; freqListIter < numFreqs; freqListIter++)
                {
                        FloatS srcFrequency = frequencyList[freqListIter];

                        //only preocess QBand Frequencies
                        if (( srcFrequency < 38e9) ||  ( srcFrequency >41e9))
                                continue;      
					 KestrelSetQBandSource(pinQBandSource, srcFrequency, 0.0, false, false, false);

                        FloatS rfFrequency  =   QBandBaseFreq -   srcFrequency;   

                        if (debugPrint) cout<<"QBand Module " << measureIndex +1  <<" Calfile Value." <<  "\t Frequency: "<< srcFrequency <<"\tReal-Imag: " <<Real_Imag <<endl;
                        //setup the measure
                        RF.SetMeasure (pinQBandMeasure, RF_SCALAR, srcLevel, rfFrequency, 1kHz, measureAverages, RF_AVERAGE_POWER);
                        TIME.Wait(0.02);
                        RF.Prepare();
                        TIME.Wait(0.02);

                        if (debugPrint)  cout << "Setting Source Pin " << pinQBandSource   <<  " to Frequency " << srcFrequency   << "and Level " << srcLevel  << endl;

                        KestrelSetQBandSource(pinQBandSource,srcFrequency, srcLevel, true,false,true);


                        //Wait for Source to settle
                        TIME.Wait(startWait);

                        RF.StartMeasure(pinQBandMeasure);
                        FloatM simValue = srcLevel;

                        //Read Power
                        powerMeasurerVal = KestrelMeasureQBand (pinQBandMeasure, srcFrequency ,false,false,false);


                        if (debugPrint)  cout << "RF Pin Measure: " << powerMeasurerVal<< endl;

                        //calculate Cal Value
                        calValue = MATH.Pow(10.0,(powerMeasurerVal- srcLevel )/20.0);  

                        FloatS target = -30.0;
                        FloatS loLimit = -45.0;
                        FloatS hiLimit = -0.0;

                        dlogString = "Qband Measure Gain: " + measureIndex + "\tFrequency: " + srcFrequency;
                        TestResult |= Kestrel_Dlog(testID, pinQBandSource, powerMeasurerVal- srcLevel, target, loLimit, hiLimit, "", dlogString);

                        //Save the value to the cal object
                        KestrelSetRIPairQBandMeasure (srcFrequency, calValue);

                        //Save The Value to the Plot Array
                        QBandMeasureInPlotArray1[freqListIter] = powerMeasurerVal- srcLevel;
			RF.SetPathMode(pinQBandSource, RF_PATH_NORMAL);

                } //Frequency Loop
        } //QBandSource Loop
        //shut RF off
       

        //Save Calfiles
        KestrelWriteFileQBand ();

        //Plot Data
        if (plotData == true)
        {
             DataPlot QBandSourcePlot("QBand  Measure Calibration");
             PlotWS workspace;
             QBandSourcePlot.AddToFinder("WS1");
             workspace.AddPlot(QBandSourcePlot); // add plot to workspace
             QBandSourcePlot.SetData("QBand Measure 1", QBandMeasureInPlotArray1);
        }
        KestrelCloseCalfiles();
        return TestResult;
        }//If Freq File Exists
        else
        return (TM_FAIL);
        
}






























































































































