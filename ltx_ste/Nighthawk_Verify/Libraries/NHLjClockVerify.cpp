#include "NHLjClockVerify.h"
#include "NHVerifyLibrary.h"
#include "BBLjClockVerify.h"
#include "BBCommon.h"
#include "RFCommon.h"


TMResultM NHLjClockVerify( PinML ljcPins, StringS ljcSpecFile, IntS specNum, BoolS EnablePlots , FloatS freqStart, FloatS freqStop, FloatS freqStep, FloatS levelStart, FloatS levelStop, FloatS levelStep ) 
{
BoolS testPassed = true;
    // OpVars
    StringS opvarStr = "APP_TRACE";
    APPTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "RF_TRACE";
    RFTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "EXPANDED_DATALOG";
    ExpandedDatalog = NHGetBoolOpVar( opvarStr);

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

    APP_TRACE( "ljcPins", ljcPins )
    APP_TRACE( "ljcSpecFile", ljcSpecFile )
    
    // Add the AppPath the SpecFile name
    ljcSpecFile = SYS.GetProgramPath() + ljcSpecFile;
    APP_TRACE( "awgSpecFile with path", ljcSpecFile )
	
	  TMResultM TestResult =   TM_PASS;
  
   
    
   (freqStop - freqStart) /freqStep  +1;
   
   FloatS1D freqList((freqStop - freqStart) /freqStep  +1); 
   FloatS1D levelList((levelStop - levelStart) /levelStep  +1); 
  
  
  IntS freqIndex =0;
  for(FloatS freq = freqStart; freq <= freqStop; freq = freq + freqStep,++freqIndex  )
		freqList[freqIndex] = freq;
  
    IntS levelIndex =0;
  for(FloatS level = levelStart; level >= levelStop; level = level + levelStep,++levelIndex  )
		levelList[levelIndex] = level;
  
  
  
  lbOpen = false;
  
  
     if (!lbOpen)
    {
        // open loadboard
        printf("Opening Autocal Loadboard\n");
            
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if(RF_AUTOCAL_OK != LBStatus)
        {
            printf("Test FAIL: Could not open Autocal Loadboard\n");
            return TM_FAIL;
        }
        else
            lbOpen = true;
    }
  
  
  
  
  
  
  
  
		IntS numPins = ljcPins.GetNumPins();
		for (UnsignedS pinIndex = 0; pinIndex < numPins; ++pinIndex) 		
		{
				testPassed &= VerifyLJCLevel ( ljcPins [pinIndex], freqList ,levelList, EnablePlots);
			//	testPassed &= VerifyLJCSpectral (ljcPins [pinIndex], freqList , levelList, EnablePlots);	
		}

		if (testPassed) 
			return( TM_PASS);
		else 
			return( TM_FAIL);
	
}



BoolS VerifyLJCLevel(PinM testPin, FloatS1D freqList, FloatS1D levelList,BoolS EnablePlots)
{

FloatM msrPower;
FloatM msrPowerSim = 10.0;
IntS numLevels = 0;
IntS numFreqs; 
FloatS loLimit;
FloatS hiLimit;
FloatS tolenence = 0.5;
StringS dlogString;
IntS base_dlogID = 600000000;
IntS dlogID;
PinML msrPin;
FloatS levelStart = 10;
FloatS levelStop = -20;
FloatS levelStep = -1;

BoolS testPassed = true;
BoolS using_sim =  SYS.TesterSimulated();

msrPin = testPin;

PinM dummyPin = "Slot216_RF_1";

numFreqs = freqList.GetSize();
numLevels = levelList.GetSize();
#if NH_PLOT
Struct_PlotData Plot_LJC;
Plot_LJC.Y_Data.Resize(numFreqs , numLevels+1);
Plot_LJC.Y_DataLabels.Resize(numLevels+1);
#endif 

    TMResultM TestResult =   TM_PASS;
#if 0
    FloatS2D plotLevelData(numFreqs,numLevels); 
#endif
    //Connect the LJC to the Dig throught the Autocal LB
    RF.ConnectAutoCalLoadBoard(dummyPin, RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);
    RF.ConnectDutClk(dummyPin);       //any port in brick will connect it


    //Level Accuracy
    for (IntS freqIndex =0; freqIndex < numFreqs; ++freqIndex)
    {
       for (IntS levelIndex = 0; levelIndex < numLevels; ++levelIndex)
       {

						//if in simulation mode generate psudo random data
						if (using_sim)
							msrPowerSim = levelList[levelIndex] + MATH.Rnd() - 0.5;
							
						loLimit = levelList[levelIndex] - tolenence;
						hiLimit = levelList[levelIndex] + tolenence;
						
						dlogID = base_dlogID + levelIndex*1000 + IntS(freqList[freqIndex]/10e6);
						
					FloatM1D lbCalf;
					FloatS lbCalFactor =0;
					FloatS cableCalFactor =0;
					if( !SYS.TesterSimulated() ) // TODO: fix RF.ReadAutoCalLoadBoardFactors?
					{
						RF.ReadAutoCalLoadBoardFactors(dummyPin, RF_AUTOCAL_CLOCK_TO_POWER_SENSOR, freqList[freqIndex], lbCalf, UTL_VOID);
						lbCalFactor = MATH.Log(FloatS(lbCalf[SITE_1][2] * lbCalf[SITE_1][2] + lbCalf[SITE_1][3] * lbCalf[SITE_1][3] + 1e-21)) * 10.0;
						cableCalFactor = GetCableLoss(5, freqList[freqIndex]); //use rf port 5 for ljc
						lbCalFactor += cableCalFactor;
					}
					else
					{
						cableCalFactor = GetCableLoss(5, freqList[freqIndex]); //use rf port 5 for ljc
						lbCalFactor += cableCalFactor;
					}
						
						dlogString = "Freq: " + CONV.FloatToString(freqList[freqIndex]) + ", Level: " + CONV.FloatToString( levelList[levelIndex]); 
						RF.SetSourceDutClk(dummyPin, levelList[levelIndex], freqList[freqIndex]);
						RF.MeasureAutoCalLoadBoardPower (dummyPin, levelList[levelIndex], freqList[freqIndex], msrPower, msrPowerSim);

                                                //Apply the LB Cal Factor
                                                msrPower =msrPower-lbCalFactor;

						TestResult = DLOG.Value(testPin, msrPower, loLimit, hiLimit, "", dlogString, UTL_VOID, UTL_VOID, dlogID, ER_PASS, true);
#if NH_PLOT
						Plot_LJC.Y_Data[freqIndex][0] =     freqList[freqIndex];
						Plot_LJC.Y_Data[freqIndex][levelIndex+1] = levelList[levelIndex] - msrPower[SITE_1];
						
						Plot_LJC.Y_DataLabels[0] =  "Level: ";
						Plot_LJC.Y_DataLabels[levelIndex+1] =  "Level: " + CONV.FloatToString( levelList[levelIndex]);
#endif
	   }//For Level
	   DLOG.Text("\n" );
    }//for freq
	
	
#if NH_PLOT
	
	Plot_LJC.Y_DataLabels[0] = "Level Error";
	
		if (EnablePlots)
		{	
			      //Plot The Cold Noise
      Plot_LJC.Name = "LJC";
      Plot_LJC.X_DataLabel = "Frequency";
      PlotData(Plot_LJC);
			
		
		
		
		
		
		
		}	
#endif	
		if (TestResult == TM_PASS)
	    return( true);
		else
			return( false);
}    //end Level Accuracy


BoolS VerifyLJCSpectral(PinM testPin, FloatS1D freqList, FloatS1D levelList, BoolS EnablePlots)
{

FloatM LOOffset = 10e6;
FloatM FilterFrequency = 15e6;
FloatS sampleRate = 40e6;
FloatS numSamples = 4096;
FloatS filterFreq = 200e6;
FloatS numAverages = 16;
FloatM msrPower;
FloatM msrPowerSim = 10.0;
FloatS numLevels;
FloatS numFreqs;
PinML msrPin = "Slot216_RF_1";


FloatS loLimit;
FloatS hiLimit;




StringS dlogString;
UnsignedS dlogID;


TMResultM TestResult =   TM_PASS;
BoolS testPassed = true;
numFreqs = freqList.GetSize();
numLevels = levelList.GetSize();


#if NH_PLOT
FloatS2D plotData(numLevels,numFreqs);
#endif
		//connect LJC to NH Port 1
		RFDIAG.ConnectNighthawkLJCToPort(1);	
		TIME.Wait(1e-3);

	
	
    RF.ConnectDutClk        (msrPin);       //any port in brick will connect it
    RF.SetDigitizer (msrPin, sampleRate, numSamples, filterFreq,RF_HIGH_PRECISION, numAverages, RF_AVERAGE_POWER, 1, false);
    RF.Prepare();
    TIME.Wait(0.05);


    IntS levelIndex = 0;
    IntS freqIndex = 0;

    // Test
    //Level Accuracy
    for (IntS freqIndex =0; freqIndex < freqList.GetSize(); ++freqIndex)
    {
       for (IntS levelIndex = 0; levelIndex < levelList.GetSize(); ++levelIndex)
       {

					  RF.DefineSetup  ( "NhSourceLjc",     testPin, RF_SOURCE_CW  );
					  RF.ResolveSetup ( "NhSourceLjc" );
					  RF.SelectSetup ("NhSourceLjc");

           RF.SetSourceDutClk(testPin, levelList[levelIndex], freqList[freqIndex]);

						RF.SetMeasureUser (msrPin, RF_SCALAR, levelList[levelIndex], freqList[freqIndex], LOOffset, RF_FILTER_LOW_PASS, FilterFrequency);
						RF.Prepare();
						TIME.Wait(0.01);
           
           // Debug Delay
           if(DebugMeasDelay>1.0e-9)
           {
               TIME.Wait(DebugMeasDelay);
           }

           RF.StartMeasure(msrPin);
           RF.ReadPower(testPin,msrPower,msrPowerSim);
#if NH_PLOT
           plotData[levelIndex][freqIndex] = msrPower[SITE_1];
#endif
           TestResult |= DLOG.Value(testPin, msrPower, loLimit, hiLimit, "", dlogString, UTL_VOID, UTL_VOID, dlogID, ER_PASS, true);

           ++levelIndex;

       }//For Level
       ++freqIndex;
    }//for freq
    //end Level Accuracyf
		if (EnablePlots)
		{	
			
			
		}	

		if (TestResult == TM_PASS)
	    return( true);
		else
			return( false);
}




void PlotData(Struct_PlotData plotData)
{
#if NH_PLOT
   FloatS2D plotArray;
  
	 IntS arraySize = plotData.Y_Data.GetSize(1);
	 plotArray.Resize(2,arraySize);
  
   
  
  
   
   
   
   GNUPlotSV Plot(plotData.Name);
   Plot.SetBinaryDataFileMode(false);
   Plot.SetPersist();
   Plot.SetXLabel(plotData.X_DataLabel);
   Plot.SetYLabel(plotData.Y_DataLabels[0]);
   Plot.SetTitle(plotData.Name);
   Plot.PlotXY(plotData.Y_Data, plotData.Y_DataLabels, "", "", true, true);
  
  
  
  
  
  
  
  
  
  
  
  
   Plot.PlotXY(plotData.Y_Data, plotData.Y_DataLabels, "/tmp/" + plotData.Name + ".txt", ",");
   Plot.Close();
#endif
}






