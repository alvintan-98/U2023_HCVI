#include <UnisonDiag.h>
#include <Unison.h>
#include "Testcase.h"

#include "dspFunctionsSV.h"
#include "dspMeasurementSV.h"

using namespace std;
//#include "Unison_SXP.h"
//#include "DiagCommonSupport.h"
//FloatS sampleArray[17] = {104.858e6, 75.5e6, 81.92e6, 91e6, 102.47e6, 104.856e6, 105e6, 180e6, 258e6, 290.68e6, 393.68e6, 290.69e6, 75e6, 104.858e6, 105e6, 104.858e6, 393.68e6};
//FloatS sampleArray[17] = {75e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 393.68e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 258e6, 91e6, 80e6, 75e6, 104.8576e6, 80.96e6};
//FloatS sampleArray[8] = {104.858e6, 104.865e6, 104.856e6, 104.867e6, 104.863e6, 104.871e6, 104.861e6, 104.859e6};
//FloatS sampleArray[2] = {102.4e6, 393.68e6};
FloatS sampleArray[16] = {75e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 393.68e6, 81.92e6, 75.5e6, 225e6, 81.92e6, 91e6, 258e6, 91e6, 80e6, 75e6,  80.96e6};


//FloatS sampleArray[17] = {75.0e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 105e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 105e6, 91e6, 80e6, 75e6, 104.8576e6, 80.96e6};
IntS   arraySize = 16;
IntS   maxNum    = 1024*1024;
//========================================================================2000000
TMResultS RuntPulse (   PinML InputPin,
                        DSPConnectPathS Connect, 
                        FloatS FilterFreq,
                        StringS WaveformName, 
                        FloatS Range, 
                        FloatS Offset,
                        UnsignedS NumAverages,
                        BoolS  Utp,
                        StringS Tester,                    
                        BoolS debugPlot,
                        BoolS MMCX,
                        BoolS OperInteractive,
                        BoolS Factory
                     ) 
{
   
   FloatS loLimit      = 1;      FloatS hiLimit      = 5;  
   FloatS loLimitTHD   = -100;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 45;     FloatS hiLimitSINAD = 100;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 100;
   
   //PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
   IntS   M                = 10000;
   FloatS binRes           = 400;
   FloatS SampleRate       = 50MHz;
   unsigned int NumSamples = 1024;  
   FloatS clkRate = SampleRate; 
   
   FloatS2D Results(6,NumSamples,0.0);
   FloatS2D Results2(6,(NumSamples/2),0.0);
   FloatS2D ACResults(6,arraySize,0.0);
   StringS1D Header(6,"");
   StringS1D Header2(6,"");
   Header[0] = "SampleFreq(MHz)";
   Header[1] = "dBm";
   Header[2] = "THD"; 
   Header[3] = "SINAD";
   Header[4] = "SNHR";
   Header[5] = "SFDR"; 
  
    FloatS1D FreqLevel(2,0.0); 
    
    
    
//--Read Limit file into Aray------------------------------------------------
    FloatS2D FreqAndTHDLimits; 
    FloatS2D FreqAndSINADLimits; 
    FloatS2D FreqAndSNHRLimits; 
    FloatS2D FreqAndSFDRLimits; 
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    StringS limitFile = folderPath +"../"+ "Limits/RuntPulse_THD_Limits.txt";
    FreqAndTHDLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../" + "Limits/RuntPulse_SINAD_Limits.txt";
    FreqAndSINADLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../"+ "Limits/RuntPulse_SNHR_Limits.txt";
    FreqAndSNHRLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../"+ "Limits/RuntPulse_SFDR_Limits.txt";
    FreqAndSFDRLimits = Globals::ReadSrcFile(limitFile);    

//---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
//--------------------------------------------------------------------------------------------------------------------------
    BoolM1D timedOut   (InputPin.GetNumPins(), true);
    BoolM1D notTimedOut(InputPin.GetNumPins(), false);


    
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING RUNTPULSE ON DIGHB**********");
    DLOG.Text("");
//----------------------------------------------------------------------------------------------------------------------------   

    DSP.Initialize (InputPin);
    // Establish DIGHSB connections to input pins
    
    if(MMCX != true){  
    DSP.Connect(InputPin, Connect, DSP_MODE_SE);}
    //DSP.SetOffsetMode      (InputPin, DSP_OFFSET_GROUND);
    //DSP.SetCommonModeOffset(InputPin, 0.0);  
    PinM pinslot1;
    StringS JConn;
    PinM pinslot = JConnections(InputPin,  MMCX,  Connect, JConn);
    
    IntS digSlotNum;

    for( PinMLIter pinIter = InputPin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
    
   StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
       
    if(OperInteractive){
        std::string message;
        
        IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}}
       
       
   if(MMCX == true){
    ConnectMMCX( InputPin,  Connect);
    }    
       
  /****************************     
   if(MMCX == true)
  {
    if(Connect == DSP_TO_COAX1){
    DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077                                                                                                       //pin21 and pin 23   //
    DSPDIAG.CloseRelay(pinslot,0x060);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)  
    
    if(InputPin.GetNumPins() >=2){
    //if(channel >1){
    DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    DSPDIAG.CloseRelay(pinslot,0x060);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)  
    DSPDIAG.OpenRelay(pinslot1,0x100); //open K022 K056  
    DSPDIAG.CloseRelay(pinslot1,0x060);  //Close relays K018(K063), K019(K059) (mmcx COAX IFD) 
    }}
    else if (Connect == DSP_TO_COAX2){  
    DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    DSPDIAG.CloseRelay(pinslot,0x050);  //Close relays K013(K082), K035(K080)  (mmcx COAX IFC)  
    
    if(InputPin.GetNumPins() >=2){
    //if(channel >1){
    DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    DSPDIAG.CloseRelay(pinslot,0x050);  //Close relays K013,(K082) K035(K019)  (mmcx COAX IFC)  
    DSPDIAG.OpenRelay(pinslot1,0x100); //open K022 K056  
    DSPDIAG.CloseRelay(pinslot1,0x050);  //Close relays K017(K061), K019(K059) (mmcx COAX IFC) 
    }
    }
    
  }  
  *********************/
  
		int index = 0;
		for(index = 0; index < arraySize; index++) 
	  {    
      
        loLimitTHD   = FreqAndTHDLimits[index][1];
        hiLimitTHD   = FreqAndTHDLimits[index][2];
        loLimitSINAD = FreqAndSINADLimits[index][1];
        hiLimitSINAD = FreqAndSINADLimits[index][2];
        loLimitSNHR  = FreqAndSNHRLimits[index][1];
        hiLimitSNHR  = FreqAndSNHRLimits[index][2];
        loLimitSFDR  = FreqAndSFDRLimits[index][1];
        hiLimitSFDR  = FreqAndSFDRLimits[index][2];
        
        SampleRate  = sampleArray[index];
        NumSamples  = (SampleRate/binRes);
        if(SampleRate<50e6)
        {        
            //DSP.EnableLowSamplingMode(InputPin);  
        }
        else
        {
            //DSP.DisableLowSamplingMode(InputPin);               
        }
        // Define a waveform to contain the digitized input signal
        DSP.DefineWaveform (WaveformName, InputPin ); 
        DSP.SetSampleRate  (WaveformName, SampleRate); 
 
       // DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, FilterFreq); //FilterFreq =50e6;
        DSP.SetRange       (WaveformName, Range     );	
        FloatS SamplePerPoint = DSP.GetSamplesPerPoint (WaveformName);
 
        //TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need
        if(Utp == true)
        {
            if(NumSamples>maxNum)
            {
              cout<< "MaxMem size with UTP is 1M"<<endl;
              return TestResult;             
            }
            
            else
            {
                DSP.SetUTPAveraging (WaveformName, NumAverages);
            }
        }
 
        DSP.SetPoints(WaveformName, NumSamples); 
        // Select and prepare waveform
        DSP.Select(WaveformName, InputPin);
        DSP.Prepare();
 
        FreqLevel[0] = 10.0e6;
        FreqLevel[1] = 10.8; // I added 3dB pads to teh splitter was 7.8;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
        //setup external coax filter with ovi control here
        ExtCoaxControl(FreqLevel[0], true, false, Factory);
        
        
        // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
        TIME.Wait(0.05);														                                  
    	
        // Start the digitizer and wait for capture to finish
        //float tout = ((float)(NumSamples)/(float)(SampleRate)) *(float)(NumAverages)* 1.1 ;//10e-3;
        DSP.SetTimeout(((float)NumSamples/(float)SampleRate) *(float)NumAverages);
        FloatS timeoutVal = DSP.GetTimeout();
       /////// do we need this ?? timeoutVal.Print();
        DSP.Start(InputPin);
        BoolM1D waitStatus = DSP.Wait(InputPin);
       // TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need

        FloatM2D simData(InputPin.GetNumPins(), NumSamples);

        // Read back data using sized SV array
        FloatM2D waveData(InputPin.GetNumPins(), NumSamples);
        FloatS1D data(NumSamples);
        FloatS1D data2(NumSamples,0.0);
        FloatS1D MagTempSV(NumSamples);
        FloatS1D MagTempSV2(NumSamples);
        
        if(waitStatus == notTimedOut)
        {
            DSP.ReadWaveform(WaveformName, InputPin, waveData, simData); 
        }
        else
        {   
            DLOG.Text("!!!!!!!!!!!!!Dig is Timeout Abort Test Function!!!!!!!!!!!!!!!!");
            cout<<"timeOut"<<endl;        

            //abort();  
            return TestResult;
        }
        data = waveData[SITE_1][0];
        if(InputPin.GetNumPins() >=2)
        {
            data2= waveData[SITE_1][1];
        }
       
         double chFreq = 10.0e6;
         FloatS outTHD_dB1, outTHD_dB2 = 0;
         FloatS outSINAD_dB1, outSINAD_dB2 = 0;
         FloatS outSNHR_dB1, outSNHR_dB2 = 0;
         FloatS outSFDR_dB1, outSFDR_dB2 = 0;
         FloatS fundAmp1 , fundAmp2   = -999.9;
         
         AC(NumSamples, data, SampleRate, chFreq, outTHD_dB1, outSINAD_dB1, outSNHR_dB1, outSFDR_dB1, fundAmp1); 
         TIME.Wait(0.05);
         
         AC(NumSamples, data2, SampleRate, chFreq, outTHD_dB2, outSINAD_dB2, outSNHR_dB2, outSFDR_dB2, fundAmp2); 
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, data, SampleRate);   
            //myPlot.Close();  
            
            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);    
            my2ndPlot.PlotdBm(mySeries, data, SampleRate);
            //my2ndPlot.Close();
            
            if(InputPin.GetNumPins() >=2)
            {
                myPlot.SetPersist(Persist_Mode);
                myPlot.PlotTimeDomain(mySeries, data2, SampleRate);   //plot second channel timedomain overlay chan1
               
                my2ndPlot.SetPersist(Persist_Mode);    
                my2ndPlot.PlotdBm(mySeries, data2, SampleRate); //plot second channel freq domain overlay chan1         
            }
            
        }
        
 
        //save DATA to file 
        int Mtemp = (int)(10e6/binRes);
        M = Mtemp;
        LogdBm(NumSamples, 50.0, data,  MagTempSV);
        LogdBm(NumSamples, 50.0, data2, MagTempSV2);
        Results2[0][index] = SampleRate;         
        FloatS c1result = Results2[1][index] = MagTempSV[M]; //chan1 data
        FloatS c2result = Results2[2][index] = MagTempSV2[M];//chan2 data        
        
        ACResults[0][index] = SampleRate/1e6; 
        ACResults[1][index] = c1result; 
        ACResults[2][index] = outTHD_dB1;
        ACResults[3][index] = outSINAD_dB1; 
        ACResults[4][index] = outSNHR_dB1; 
        ACResults[5][index] = outSFDR_dB1; 
        
        if (MMCX && SampleRate>250e6){
            loLimit =0.9;}
            else{
            loLimit =1.0;}
            
      
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas Amp @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(c1result, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas THD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outTHD_dB1, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SINAD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSINAD_dB1, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SNHR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSNHR_dB1, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SFDR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSFDR_dB1, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        
        //2nd Chan
       // DLOG.Text("-------------------------------------------------------------------------------");
       if(InputPin.GetNumPins() >=2)  {
       
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas Amp @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(c2result, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas THD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outTHD_dB2, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SINAD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSINAD_dB2, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SNHR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSNHR_dB2, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SFDR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSFDR_dB2, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        }
           
        TIME.Wait(0.001); 
    }
    ACResults = S2D_Transpose(ACResults);
    
    //if(!MMCX){
   //   testName = "MCX-CoaxPathFlatness";}
   //   else {
      StringS testName = "RuntPulse";
      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+JConn+"_"+InputPin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(ACResults, Header, OutputFileName );  //save FreqDomain*/

   
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;
    
}  
 
//==========================================================================================================
//--------------------------------------------------------------------------------------------------------------------------
// Functional testing of the trigger statements.
//--------------------------------------------------------------------------------------------------------------------------

TMResultS SynTrigger(   FloatS loLimit,
                        FloatS hiLimit, 
                        BoolS debugPlot
                        //PinML     inputPins, 
                        //PinML     outputPins,
                        //PinML     trigOutPins
                    )
{
    // run on hardware only
    int loops   = 1;
    IntS Points = 2048;
    unsigned int   Samples = Points;
    FloatS1D data(Samples*loops);
    FloatS1D data2(Samples*loops,0.0);
    FloatS1D MagTempSV(Samples*loops);
    FloatS1D MagTempSV2(Samples*loops);
    FloatS SampleRate       = 81.92MHz;
    
    DLOG.Text("Begin TRIGGER_STATEMENTS_FUNCTIONAL test\n");

    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    PinML     inputPins       = "MsrPins"; //dighsb at slot12
    PinML     outputPins      = "SrcPins"; //awghsb at slot 9
    PinML     trigOutPins     = "TrigOutPins";//
   
    // initialize dighsb
    DSP.Initialize(inputPins);

    // Prepare synref
    SYS.ConnectSyncRef(trigOutPins, "MySyncRef");
    //SYS.ConnectSyncRef(trigOutPins, "SyncOut1");
    BoolM1D timedOut   (inputPins.GetNumPins(), true);
    BoolM1D notTimedOut(inputPins.GetNumPins(), false);

    // measure
    //DSP.ConnectTrigger            (inputPins, DSP_TRIGGER_START, "MySyncRef");
    //DSP.Connect                   (inputPins, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect                   (inputPins, DSP_TO_COAX1, DSP_MODE_SE);
    //DSP.DisableLowSamplingMode    (inputPins);
    //DSP.EnableDownconversionMode  (inputPins,  1.1e6, 0.0);
    //DSP.DisableDownconversionMode  (inputPins);
    DSP.SetOffsetMode             (inputPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (inputPins, 0.0);              

    //DSP.DefineComplexWaveform ("MeasureWave", inputPins);
    DSP.DefineWaveform ("MeasureWave", inputPins);
    //DSP.SetLoopCount          ("MeasureWave", loops);
    DSP.SetSampleRate         ("MeasureWave", SampleRate);//3.2e6);
    DSP.SetPoints             ("MeasureWave", Samples);//16);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MeasureWave", 1.0);

    DSP.Select                ("MeasureWave", inputPins);
    DSP.Prepare               ();
    DSP.Start                 (inputPins);

    // should time out here; no trigger
    DSP.SetTimeout(3.0);
    if(DSP.Wait(inputPins) == timedOut);    

    for (int idx=0; idx<loops; idx++)
    {
	        // force a trigger
	        SYS.GenerateTrigger(trigOutPins);
	        TIME.Wait(0.5);
    }

    // should NOT time out; trigger was forced in previous stmt
    BoolM1D waitStatus = DSP.Wait(inputPins);
    
    if (waitStatus == notTimedOut);
    {
	        // Read the waveform 
	        FloatM2D simData(inputPins.GetNumPins(), Samples*loops);
	        FloatM2D waveData(inputPins.GetNumPins(),Samples*loops);
	        simData  = 0.0;
	        waveData = 0.0;
	        DSP.ReadWaveform("MeasureWave", inputPins, waveData, simData);
          data = waveData[SITE_1][0];
          if(debugPlot == true)
          {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, data, SampleRate);   
            //myPlot.Close();  
            
            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);    
            my2ndPlot.PlotdBm(mySeries, data, SampleRate);
          }
    }
    DSP.Stop(inputPins);
    //SYS.DisconnectSyncRef(trigOutPins);
    DLOG.Text("Begin TRIGGER_STATEMENTS_FUNCTIONAL test\n");
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
    RFDIAG.ResetPort(1, 4);    
    return TestResult;
   
} 
//========================================================================================
TMResultS LoopBack (   PinML DigPins,
                       DSPConnectPathS DigConnect, 
                       FloatS DigFilterFreq,
                       FloatS DigRange, 
                       FloatS DigSampleRate, 
                       UnsignedS BinRes, 
                       UnsignedS DigNumAvg,
                       BoolS  DigUtp,
                       PinML swgPins, 
                       DSPConnectPathS SwgConnect, 
                       FloatS SwgRange, 
                       FloatS SwgSampleRate, 
                       FloatS1D SwgStartStepStopFreq,
                       FloatS SwgWaveAmpl,
                       StringS Tester,                                      
                       BoolS debugPlot
                     ) 
{
    //-----Dlog and return test result variable--------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS   TNum            = 0;
    
    
    StringS1D pinText(2,"");
    pinText = DigPins.GetText(); 

   
    //---- Limit variable-------------------------------------------------------------
    FloatS loLimitFund  = -1.0;   FloatS hiLimitFund  = 10;
    FloatS loLimitTHD   = -100;   FloatS hiLimitTHD   = -50;
    FloatS loLimitSINAD = 45;     FloatS hiLimitSINAD = 100;
    FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
    FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 100;
    
    //--Read Limit file into Aray------------------------------------------------
    FloatS2D FreqAndTHDLimits; 
    FloatS2D FreqAndSINADLimits; 
    FloatS2D FreqAndSNHRLimits; 
    FloatS2D FreqAndSFDRLimits; 
    
    StringS folderPath =  SYS.GetProgramPath() ;  //get folder path
   // StringS folderPath = "/vobs/ltx_ste/HBird_mod_test/"; // SYS.GetProgramPath() ;  //get folder path
    
    StringS limitFile = folderPath + "Limits/LoopBack_THD_Limits.txt";
    FreqAndTHDLimits = Globals::ReadSrcFile(limitFile);
    IntS arrSize  = FreqAndTHDLimits.GetSize(2); 
    
    limitFile = folderPath + "Limits/LoopBack_SINAD_Limits.txt";
    FreqAndSINADLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath + "Limits/LoopBack_SNHR_Limits.txt";
    FreqAndSNHRLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath + "Limits/LoopBack_SFDR_Limits.txt";
    FreqAndSFDRLimits = Globals::ReadSrcFile(limitFile);    
    
    //-----Swg waveform and Dig meas variable------------------------------------------- 
    UnsignedS DigNumSamples = (DigSampleRate/BinRes);
    UnsignedS SwgNumSamples = (SwgSampleRate/BinRes); 
    FloatS1D DigData(DigNumSamples);
    FloatS1D DigData2(DigNumSamples);
    StringS DigWaveName = "DigMeasData";  
    StringS SwgWaveName = "SwgWaveform"; 
    FloatS  DigOffset   = 0;
    FloatM2D DigMeasData(DigPins.GetNumPins(), DigNumSamples);
    
    //-----Input frequencies for loop and search limit file index to match input frequencies------------------------------------
    FloatS FindFreq     = 0;
    FloatS SwgFrequency = 10.0e6;
    FloatS StartFreq    = SwgStartStepStopFreq[0];
    FloatS StepFreq     = SwgStartStepStopFreq[1];
    FloatS StopFreq     = SwgStartStepStopFreq[2];
    SwgFrequency = StartFreq;
     
    int index = 0;
    int startIndexFound = 0;
    int stepIndexFound  = 0;
	 //----Look for start freq index in limit file 
    for(index = 0; index < arrSize;) 
	 {
       if(FreqAndTHDLimits[index][0] == StartFreq)
       {
            startIndexFound = index;  //found startFreq in file
            index = arrSize;
       }
       else
       {
        index++;
       }
     }
    //----Look for step freq index in limit file
    for(index = 0; index < arrSize;) 
	 {
       if(FreqAndTHDLimits[index][0] == StepFreq)
       {
            stepIndexFound = index;  //found startFreq in file
            index = arrSize;
       }
       else
       {
        index++;
       }
     }
   
   index = startIndexFound;
   for(SwgFrequency = StartFreq; SwgFrequency <= StopFreq; SwgFrequency = SwgFrequency + StepFreq)
   {    
        loLimitTHD   = FreqAndTHDLimits[index][1];
        hiLimitTHD   = FreqAndTHDLimits[index][2];
        loLimitSINAD = FreqAndSINADLimits[index][1];
        hiLimitSINAD = FreqAndSINADLimits[index][2];
        loLimitSNHR  = FreqAndSNHRLimits[index][1];
        hiLimitSNHR  = FreqAndSNHRLimits[index][2];
        loLimitSFDR  = FreqAndSFDRLimits[index][1];
        hiLimitSFDR  = FreqAndSFDRLimits[index][2];
        index = index + stepIndexFound;
   
        //----Start source and measure -----------------------------------------------------------
        DigFilterFreq = SwgFrequency;
        SwgSource(swgPins, SwgConnect, SwgRange, SwgSampleRate, SwgNumSamples, SwgFrequency, SwgWaveAmpl);
        DigMeasData = DigMeas(DigPins, DigConnect, DigFilterFreq, DigRange, DigOffset,
                                DigSampleRate, DigNumSamples, DigNumAvg, DigUtp, debugPlot) ;
        DigData = DigMeasData[SITE_1][0];  //1 site data FloaM2D to FloatS1D
        DigData2 = DigMeasData[SITE_1][1]; //added 20140827 bring
        //----Result variable----------------------------------------------------------------
        double chFreq = SwgFrequency;//10.0e6;
        FloatS outTHD_dB = 0;
        FloatS outSINAD_dB = 0;
        FloatS outSNHR_dB = 0;
        FloatS outSFDR_dB = 0;
        FloatS fundAmp    = 999.99;
        
        
        
        AC(DigNumSamples, DigData, DigSampleRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);                         
               
        DlogTestName = "Chan1 LoopBack Meas Fund @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(fundAmp, (loLimitFund) , (hiLimitFund), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan1 LoopBack Meas THD @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = "Chan1 LoopBack Meas SINAD @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan1 loopBack Meas SNHR @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan1 loopBack Meas SFDR @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
    
        IntS pincount = DigPins.GetNumPins();
        if(pincount >1)
        {
        outTHD_dB = 0;
        outSINAD_dB = 0;
        outSNHR_dB = 0;
        outSFDR_dB = 0;
        fundAmp    = 999.99;
        
        
        AC(DigNumSamples, DigData2, DigSampleRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);                         
               
        DlogTestName = "Chan2 LoopBack Meas Fund @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(fundAmp, (loLimitFund) , (hiLimitFund), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan2 LoopBack Meas THD @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = "Chan2 LoopBack Meas SINAD @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan2 loopBack Meas SNHR @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = "Chan2 loopBack Meas SFDR @Freq " + SwgFrequency.GetText() + "MHz";
        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        }
    
        //----------------------Debug Plot----------------------------------------------------
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, DigData, DigSampleRate);   
            //myPlot.Close();  
            
            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);    
            my2ndPlot.PlotdBm(mySeries, DigData, DigSampleRate);
            //my2ndPlot.Close();
            
            if(DigPins.GetNumPins() >=2)
            {
                myPlot.SetPersist(Persist_Mode);
                myPlot.PlotTimeDomain(mySeries, DigData2, DigSampleRate);   //plot second channel timedomain overlay chan1
               
                my2ndPlot.SetPersist(Persist_Mode);    
                my2ndPlot.PlotdBm(mySeries, DigData2, DigSampleRate); //plot second channel freq domain overlay chan1         
             }       
           }//end debug plot section
  TIME.Wait(1.0ms);
    } //end freq for loop  
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
    
    return TestResult;
}



//#include <UnisonDiag.h>
//#include <Unison.h>
//#include "Testcase.h"
//using namespace std;
////#include "Unison_SXP.h"
////#include "DiagCommonSupport.h"
//FloatS sampleArray[17] = {75.0e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 393.68e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 258e6, 91e6, 80e6, 75e6, 104.8576e6, 80.96e6};
////FloatS sampleArray[17] = {75.0e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 105e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 105e6, 91e6, 80e6, 75e6, 104.8576e6, 80.96e6};
//IntS   arraySize = 17;
//IntS   maxNum    = 1024*1024;
//========================================================================2000000
TMResultS CoaxCalTest ( PinML InputPin,
                        DSPConnectPathS Connect, 
                        FloatS FilterFreq,
                        StringS WaveformName, 
                        FloatS Range, 
                        FloatS Offset,
                        UnsignedS NumAverages,
                        BoolS  Utp,
                        StringS Tester,                    
                        BoolS debugPlot
                        
                     ) 
{
FloatS sampleArray[17] = {75.0e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 105e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 105e6, 91e6, 80e6, 75e6, 104.8576e6, 80.96e6};
IntS   arraySize = 17;
IntS   maxNum    = 1024*1024;


   
   FloatS loLimit      = 2.0;      FloatS hiLimit      = 4.0;   // determine correct limits bring 10/10/16
   FloatS loLimitTHD   = -100;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 45;     FloatS hiLimitSINAD = 100;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 100;
    
   
   
  // IntS   M                = 30000;
   IntS   M                = 10000;
   FloatS binRes           = 400;
   FloatS SampleRate       = 50MHz;
   unsigned int NumSamples = 1024;  
   FloatS clkRate = SampleRate; 
   
   FloatS2D Results(6,NumSamples,0.0);
   FloatS2D Results2(6,(NumSamples/2),0.0);
   FloatS2D ACResults(6,arraySize,0.0);
   StringS1D Header(6,"");
   StringS1D Header2(6,"");
   Header[0] = "SampleFreq(MHz)";
   Header[1] = "dBm";
   Header[2] = "THD"; 
   Header[3] = "SINAD";
   Header[4] = "SNHR";
   Header[5] = "SFDR"; 
   
   FloatS1D FreqLevel(2,0.0); 
   UnsignedS FpgaRev;
   
 
   
   
 
        PinM pinslot = InputPin[0].GetPinM();

    
//--Read Limit file into Aray------------------------------------------------
    FloatS2D FreqAndTHDLimits; 
    FloatS2D FreqAndSINADLimits; 
    FloatS2D FreqAndSNHRLimits; 
    FloatS2D FreqAndSFDRLimits; 
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    StringS limitFile = folderPath +"../"+ "Limits/RuntPulse_THD_Limits.txt";
    FreqAndTHDLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../" + "Limits/RuntPulse_SINAD_Limits.txt";
    FreqAndSINADLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../"+ "Limits/RuntPulse_SNHR_Limits.txt";
    FreqAndSNHRLimits = Globals::ReadSrcFile(limitFile);
    
    limitFile = folderPath +"../"+ "Limits/RuntPulse_SFDR_Limits.txt";
    FreqAndSFDRLimits = Globals::ReadSrcFile(limitFile);    

//---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
//--------------------------------------------------------------------------------------------------------------------------
    BoolM1D timedOut   (InputPin.GetNumPins(), true);
    BoolM1D notTimedOut(InputPin.GetNumPins(), false);
    
     
//--------------------------------------------------------------------------------------------------------------------------
    //PinML     trigOutPins     = "SYSTRIGOUT1";
    //SYS.ConnectSyncRef(trigOutPins, "MySyncRef");
//--------------------------------------------------------------------------------------------------------------------------    
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING COAX CAL PATH**********");
    DLOG.Text(""); 
//----------------------------------------------------------------------------------------------------------------------------   

    DSP.Initialize (InputPin);
    // Establish DIGHSB connections to input pins
    DSP.Connect(InputPin, Connect, DSP_MODE_SE);
        
    IntS digSlotNum;

    for( PinMLIter pinIter = InputPin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }

    
   StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
       
//    if(OperInteractive){
//        std::string message;
//        
//        IntS Result = PromptUserForOk(message);
//       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
//       TestResult= TM_NOTEST;
//       return TestResult;}}
   BoolS alreadyConnect = false;   
		int index = 0;
		for(index = 0; index < arraySize; index++) 
	  {    //ContinueMessagePrompt("Connect MCX Cables to J21 and J25", false, UserQuit);
        
      // PromptUserForOk(message);
      
        loLimitTHD   = FreqAndTHDLimits[index][1];
        hiLimitTHD   = FreqAndTHDLimits[index][2];
        loLimitSINAD = FreqAndSINADLimits[index][1];
        hiLimitSINAD = FreqAndSINADLimits[index][2];
        loLimitSNHR  = FreqAndSNHRLimits[index][1];
        hiLimitSNHR  = FreqAndSNHRLimits[index][2];
        loLimitSFDR  = FreqAndSFDRLimits[index][1];
        hiLimitSFDR  = FreqAndSFDRLimits[index][2];
        
        SampleRate  = sampleArray[index];
        NumSamples  = (SampleRate/binRes);
        if(SampleRate<50e6)
        {        
            //DSP.EnableLowSamplingMode(InputPin);  
        }
        else
        {
            //DSP.DisableLowSamplingMode(InputPin);               
        }
        // Define a waveform to contain the digitized input signal
        DSP.DefineWaveform (WaveformName, InputPin ); 
        DSP.SetSampleRate  (WaveformName, SampleRate); 
 
        DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, FilterFreq); //FilterFreq =50e6;
        DSP.SetRange       (WaveformName, Range     );	
        FloatS SamplePerPoint = DSP.GetSamplesPerPoint (WaveformName);
 
        //TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need
        if(Utp == true)
        {
            if(NumSamples>maxNum)
            {
              cout<< "MaxMem size with UTP is 1M"<<endl;
              return TestResult;             
            }
            
            else
            {
                DSP.SetUTPAveraging (WaveformName, NumAverages);
            }
        }
 
        DSP.SetPoints(WaveformName, NumSamples); 
        // Select and prepare waveform
        DSP.Select(WaveformName, InputPin);
        DSP.Prepare();
        //////
       
         
        
        if((Connect == DSP_TO_COAX3)||(Connect == DSP_TO_COAX4)){ //&& (InputPin == DIGHB21||InputPin == DIGHB22 )){
        //if((Connect == DSP_TO_COAX3)){ 
        if(!alreadyConnect){
                 if((Connect == DSP_TO_COAX3)){
                    IO.Print(IO.Stdout,"Connect SMP Cable from 10MHz Xtal with InLine Filter to J005 \n");}
                else if (Connect == DSP_TO_COAX4){
                    IO.Print(IO.Stdout,"Connect SMP Cable from 10MHz Xtal with InLine Filter to J004 \n");}
               std::string message;
               IntS Result = PromptUserForOk(message);
               alreadyConnect = true;
               if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
               TestResult= TM_NOTEST;
               return TestResult;}}
         
           // DSPDIAG.OpenRelay(pinslot,0x4000);     //Open relay K007                                                                                                  //pin21 and pin 23   //
          //  DSPDIAG.CloseRelay(pinslot,0x80000);    //Close Relay K042 
             TIME.Wait(0.1);	
        }

        // Start the digitizer and wait for capture to finish
        //float tout = ((float)(NumSamples)/(float)(SampleRate)) *(float)(NumAverages)* 1.1 ;//10e-3;
        DSP.SetTimeout(((float)NumSamples/(float)SampleRate) *(float)NumAverages);
        FloatS timeoutVal = DSP.GetTimeout();
       /////// do we need this ?? timeoutVal.Print();
        DSP.Start(InputPin);
        BoolM1D waitStatus = DSP.Wait(InputPin);
        //TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need

        FloatM2D simData(InputPin.GetNumPins(), NumSamples);

        // Read back data using sized SV array
        FloatM2D waveData(InputPin.GetNumPins(), NumSamples);
        FloatS1D data(NumSamples);
        FloatS1D data2(NumSamples,0.0);
        FloatS1D MagTempSV(NumSamples);
        FloatS1D MagTempSV2(NumSamples);
        IntS loops =1;
        if(waitStatus == notTimedOut)
        {
            DSP.ReadWaveform(WaveformName, InputPin, waveData, simData); 

         }
        else
        {   
            DLOG.Text("!!!!!!!!!!!!!Dig is Tiemout Abort Test Function!!!!!!!!!!!!!!!!");
            cout<<"timeOut"<<endl;        

            //abort();  
            return TestResult;
        }
        data = waveData[SITE_1][0];
        if(InputPin.GetNumPins() >=2)
        {
            data2= waveData[SITE_1][1];
        }
       
         double chFreq = 10.0e6;
         FloatS outTHD_dB1, outTHD_dB2 = 0;
         FloatS outSINAD_dB1, outSINAD_dB2 = 0;
         FloatS outSNHR_dB1, outSNHR_dB2 = 0;
         FloatS outSFDR_dB1, outSFDR_dB2 = 0;
         FloatS fundAmp1 , fundAmp2   = -999.9;
         
         AC(NumSamples, data, SampleRate, chFreq, outTHD_dB1, outSINAD_dB1, outSNHR_dB1, outSFDR_dB1, fundAmp1); 
         TIME.Wait(0.05);
         
         AC(NumSamples, data2, SampleRate, chFreq, outTHD_dB2, outSINAD_dB2, outSNHR_dB2, outSFDR_dB2, fundAmp2); 
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, data, SampleRate);   
            //myPlot.Close();  
            
            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);    
            my2ndPlot.PlotdBm(mySeries, data, SampleRate);
            //my2ndPlot.Close();
            
            if(InputPin.GetNumPins() >=2)
            {
                myPlot.SetPersist(Persist_Mode);
                myPlot.PlotTimeDomain(mySeries, data2, SampleRate);   //plot second channel timedomain overlay chan1
               
                my2ndPlot.SetPersist(Persist_Mode);    
                my2ndPlot.PlotdBm(mySeries, data2, SampleRate); //plot second channel freq domain overlay chan1         
            }
            
        }
        
 
        //save DATA to file 
        int Mtemp = (int)(10e6/binRes); //bring 3/2/15
        //int Mtemp = (int)(30e6/binRes);
        M = Mtemp;
        LogdBm(NumSamples, 50.0, data,  MagTempSV);
        LogdBm(NumSamples, 50.0, data2, MagTempSV2);
        Results2[0][index] = SampleRate;         
        FloatS c1result = Results2[1][index] = MagTempSV[M]; //chan1 data
        FloatS c2result = Results2[2][index] = MagTempSV2[M];//chan2 data        
        //cout<<"Chan1 10MHz input Amplitue " << MagTempSV[M]<<"dBm at sampleRate " <<SampleRate<<endl; 
        //cout<<"Chan2 10MHz input Amplitue " << MagTempSV2[M]<<"dBm at sampleRate " <<SampleRate<<endl;  
       
        ACResults[0][index] = SampleRate/1e6; 
        ACResults[1][index] = c1result; 
        ACResults[2][index] = outTHD_dB1;
        ACResults[3][index] = outSINAD_dB1; 
        ACResults[4][index] = outSNHR_dB1; 
        ACResults[5][index] = outSFDR_dB1; 
        
      
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas Amp @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(c1result, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas THD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outTHD_dB1, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SINAD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSINAD_dB1, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SNHR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSNHR_dB1, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[0].GetText() + " 10MHz Meas SFDR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSFDR_dB1, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        
        //2nd Chan
       // DLOG.Text("-------------------------------------------------------------------------------");
       if(InputPin.GetNumPins() >=2)  {
       
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas Amp @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(c2result, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas THD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outTHD_dB2, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SINAD @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSINAD_dB2, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SNHR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSNHR_dB2, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = InputPin[1].GetText() + " 10MHz Meas SFDR @ClkRate " + (SampleRate/1e6).GetText() + "MHz";
        DLOG.Value(outSFDR_dB2, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        }
        //TestName = "Chan2 10MHz Meas Amp @ClkRate " + SampleRate.GetText() + "MHz";
       // DLOG.Value(c2result, loLimit , hiLimit, "dBm", TestName, bin, Test_Failed, ++TNum);
        
        
        
        
        
        //DLOG.Value(measuredEVM, (loLimit) , (hiLimit),  "", TestName,bin, Test_Failed, ++TNum);;    
        TIME.Wait(0.001); 
    }
    ACResults = S2D_Transpose(ACResults);
    
    //if(!MMCX){
   //   testName = "MCX-CoaxPathFlatness";}
   //   else {
      StringS testName = "CoaxCal";
      StringS date = DateTimeStamp();
      StringS Jconnection;
      if((Connect == DSP_TO_COAX3)){
                    Jconnection = "J005";}
               // else if (Connect == DSP_TO_COAX4){
                //    Jconnection = "J004" ;}
      
      
        StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+Jconnection+"_"+InputPin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

        WriteSVArray(ACResults, Header, OutputFileName );  //save FreqDomain*/

    
    
   // WriteSVArray(Results2, Header, "/tmp/" + testName+ "_dBm.txt");  //save FreqDomain*/
    //cout<<"===============TestFunction Done============================================================"<<endl;
    //cout<<" "<<endl;
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;
    
}  

TMResultS ExternalClkTest(PinML pin, 
                               DSPConnectPathS Connect, 
                               FloatS ClkRate, 
                               UnsignedS avg, 
                               BoolS debugPlot, 
                               FloatS1D inputStartStepStop,
                               BoolS extClk,
                               BoolS OperInteractive,
                               BoolS Factory
                             )
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS inputStart = inputStartStepStop[0];
   FloatS inputStep  = inputStartStepStop[1];
   FloatS inputStop  = inputStartStepStop[2];
   FloatS inputFreq  = inputStart;
   FloatS startLevel = 11.0; //12.0; //8.0; //9.0;  
   FloatS testLevel  = 11.0; //12.0 ; //8.0; //9.0; 
   FloatS levelComp; //= 0.0625; //dBm
   FloatS tilt = 2.0; //Account for 
   StringS1D               Headers(3);
   StringS                 testName; 
   TMResultS TestResult      = TM_FAIL;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "Pass";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            = 0;
    //FloatS sinadLLimit = 57.0;
   //PinM pinslot;
   PinM pinslot1;
   IntS channel;
   IntS sIZE =(((inputStop-inputStart)+1)/inputStep +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(3, sIZE);
   
   StringS programPath = SYS.GetProgramPath();
   StringS JConn;
   PinM pinslot = JConnections(pin,  FALSE,  Connect, JConn);
   
       Headers[0]  = "Freq [MHz]";     
       Headers[1] = "1st DigHB CH";
       Headers[2] = "2nd DigHB CH";
       
   PinML awghsbpins("ALL_SWGHSB + ALL_AWGHSB"); // All pins from adapter board    
   PinM  awghsbslot ;
   PinM  awghsbslot1;
   IntS  awghsbSlotNum;
   
   for( PinMLIter pinIter = awghsbpins.Begin(); !pinIter.End(); pinIter += 1)
        {
            awghsbSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }

StringS PartNumber =SYSTEMDIAG.ReadPartNumber(awghsbSlotNum);
   
   
      
   for( PinMLIter pinIter = awghsbpins.Begin(); !pinIter.End(); pinIter += 1)
        {
            channel = (*pinIter).GetSlotChannel()[SITE_1];
        }
       
        if(awghsbpins.GetNumPins() >=2){
        
        //if(channel > 1 ){
        awghsbslot = awghsbpins[0].GetPinM();
        awghsbslot1 = awghsbpins[1].GetPinM();}
        else{
            awghsbslot = awghsbpins[0].GetPinM();
            }
       
 //   SwgSource( "AWGHSB3AP", DSP_TO_COAX2, 0.75, 245.76e6, 245760 , 245.76e6, 1.0);     
     SwgSource(awghsbslot , DSP_TO_COAX2, 0.75, 245.76e6, 245760 , 245.76e6, 1.0);    
    TIME.Wait(0.01);   
    
    
IntS digSlotNum;

for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
 
      
       StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
       
    
    //********************************************************
   
    
    testName = "ExternalClkTest_"+ClkRate/1e6+"MHz";
          
    StringS date = DateTimeStamp();
          
    const char* testNames[2] = {"CoaxPathFlatness_250",
                                "CoaxPathFlatness_400"
                                }; 
      
      
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits_250,FreqAndLimits_400 ; // Index 0 -> Etc Freq, LowLim, HighLim  
    if(ClkRate<= 250e6){
    FreqAndLimits_250 = Globals::ReadSrcFile(freqFiles[0]); }
    else
    FreqAndLimits_400 = Globals::ReadSrcFile(freqFiles[1]);   
  
   IntS loopIndex = 0;
   //levelComp = tilt/((inputStop-inputStart)/inputStep);
   levelComp =tilt/1000.0;
        
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  //BoolS extClk = false;
 
  PinM pinNext  ;
  
  DSP.Initialize(pin);
  
  
  DSP.Connect(pin, Connect, DSP_MODE_SE);

  
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, inputFreq); //for HSB
     DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  
   //BoolS extClk = false;
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    //DSPDIAG.SetDDS(pinslot, ddsClk);  
    StringS testSlot ;
    StringS testerType= SYS.GetTestHeadType();

    if (testerType == "DMDx"){
          testSlot = "Slot15";}
    else if ((testerType == "DX") && (digSlotNum == 8)){
          testSlot = "Slot8";}
    else 
          testSlot = "Slot7";
        
    //if(digSlotNum == 15){
    DSPDIAG.Write(testSlot+"_DIG_1", 0x210, 0x700); //ext
 // }
//    }
//    
//    DSPDIAG.Write("DIGHB21", 0x210, 0x700); //ext
//    }
    
//    if(digSlotNum == 8){
//    
//    DSPDIAG.Write("DIGHB21", 0x210, 0x700); //ext
//    }
//    else 
//    DSPDIAG.Write("DIGHB17", 0x210, 0x700); //ext
//    
//    TIME.Wait(0.05); 
  }

     IO.Print(IO.Stdout,"\n\n\t\tConnect MCX Cable from AwgHsb J10 to HummingBird J026  ");
     IO.Print(IO.Stdout,"\n\n\t\tConnect SMP Cable from External Coax Relay to J017\n\n");
     IO.Print(IO.Stdout,"\t\tUsing a Spectrum Analyzer Verify Signal @ J027 of 245.76MHz \n");
       
    if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }
       
        //DSPDIAG.OpenRelay(pinslot,0x4000);     //Open relay K007          //Used to bypass XFMR                                                                                       //pin21 and pin 23   //
        //    DSPDIAG.CloseRelay(pinslot,0x80000);    //Close Relay K042 
        //     TIME.Wait(0.1);	
       
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING EXTERNAL CLOCK PATH**********");
    DLOG.Text("");
  
   for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel)// = testLevel + levelComp)
   
   //for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel = testLevel + levelComp)
   {  
               
        FreqLevel[0] = inputFreq;
        FreqLevel[1] = testLevel+  ((inputStart/1e6)*levelComp) +((levelComp*inputStep/1e6)*loopIndex);
        //FreqLevel[1] = testLevel;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
       
        //setup external coax filter with ovi control here
        ExtCoaxControl(inputFreq, false, false, Factory ); //use bypass only
   
//  //BoolS extClk = false;
//  if(extClk == true)
//  {
//    ddsClk = ClkRate;//100.0e6;
//    //DSPDIAG.SetDDS(pinslot, ddsClk);  
//    DSPDIAG.Write("DIGHB21", 0x210, 0x700); //ext
//  }
  
  TIME.Wait(0.05);
  DSP.Start(pin);
 
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
 ///// 
//DSPDIAG.DumpRegisters(pinslot);
  //IntS readdata = DSPDIAG.Read( pinslot, 0x0304);
  
  /////
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  //FloatS2D FundAMP(0.0,0.0);
  
 //  FundAMP.Resize(2, 100);
  
  /////////////////////////////////////////  
   FloatS loLimit      = -10;      FloatS hiLimit      = 10;
   FloatS loLimitTHD   = -140;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 57;     FloatS hiLimitSINAD = 120;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 120; 
  /////////////////////////////////////////  
   FloatS loLim = 3.0;
   FloatS hiLim = 6.0;  //limit changed 8/25/15
  
                
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
  FundAMP[0][loopIndex] = inputFreq;
  FundAMP[1][loopIndex] = fundAmp;
    if(ClkRate > 250e6)
    //{sinadLLimit = 50;}
    {loLimitSINAD = 50;
     loLimitSINAD = 45;}
    FloatS templevel = FreqLevel[1];
    
    
    //New DLOGGING
        DlogTestName = pin[0].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz RFlevel = "  +templevel;
        //DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        if(ClkRate <=250e6){
        
                DLOG.Value(fundAmp, loLim, hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
        }
        else
        DLOG.Value(fundAmp, loLim, hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
      
        
       // FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2])
//        DlogTestName = pin[0].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
//        DlogTestName = pin[0].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[0].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[0].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        
    
 
  if(pincount >1)
  {
  
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);  
      FundAMP[2][loopIndex] = fundAmp;
      //2nd Chan
       // DLOG.Text("-------------------------------------------------------------------------------");
        DlogTestName = pin[1].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
//        DlogTestName = pin[1].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
    

    }
  ++loopIndex;
  
  
 TIME.Wait(1msec); 
 
   
}

//if(!MMCX){
//      testName = "MCX-CoaxPathFlatness_"+ClkRate/1e6+"MHz";}
//      else {
//      testName = "MMCX-CoaxPathFlatness_"+ClkRate/1e6+"MHz";}
//      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_J026_"+pin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(FundAMP, Headers, OutputFileName );  //save FreqDomain*/

    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;   
       
       //**********************************************************************
       //*********************Try insert end sptest_dual here ********************
  
}   




