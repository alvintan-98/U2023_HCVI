#include "Unison.h"
#include "DIGBBmeasure.h"
#include "SysTestFunctions.h"
#include <UnisonIncludeDiag.h>
#include <math.h>
#include "Generator.h"
#include "RFNHGlobals.h"
#include "DiagCommonSupport.h"
#include <iostream>
#include <iomanip>
#include "PowerMeter.h"
#include "PlotWrapper.h"
using namespace std;
#include "LCRF.h"
#include "Agilent34401A.h"
#define GpibAddr 8
#define WAVE_NAME "TestWaveform"
#define SOURCE_DEBUG_LEVEL 0


CalDmm hpDmm(true);

const char*     Source_Inputs[1] = {"J4"}; 
StringS MyString;


TMResultM TestMainBoard(void) {
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
   
   TestResult |= CheckFPGA();
   TestResult |= NighthawkReadPowerStats();
   //TestResult |= CheckBaseboardMemory(1,1);  //make variable
   TestResult |= CheckBaseboardMemory(256,512);  //make variables
   return TestResult;
}


void SourceAwgTone()
{

    FloatS      FS = 163.84MHz;
    UnsignedS   N = 65536;
    FloatS      FF = FS/N;

    FloatS ToneFrequency = 1MHz;
    UnsignedS bin = MATH.Round(ToneFrequency/FF);
    FloatS actualFrequency = bin*FF;

    FloatS1D iarray(N), qarray(N);
    iarray = MATH.SineBin(N, FloatS(1.0), bin);
    qarray = MATH.SineBin(N, FloatS(1.0), bin);

    // DSP.Initialize("AWGNH1");

    DSP.DefineWaveform(WAVE_NAME, "AWGNH1");
    DSP.LoadWaveform(WAVE_NAME, iarray, false);
    DSP.SetSampleRate(WAVE_NAME, FS);

    DSP.Connect("AWGNH1", DSP_TO_DUT, DSP_MODE_SE);
    //DSP.Connect("AWGNH1", DSP_TO_COAX2, DSP_MODE_SE);
    DSP.SetGain("AWGNH1", 1.0);
    DSP.Select(WAVE_NAME, "AWGNH1");
    DSP.Prepare();
    DSP.Start("AWGNH1");

}

TMResultM TestSourceFilters(IntS FreqIndexStep, BoolS Debug)

{
    TMResultM testResult = TM_PASS;
    BoolM     TestFailed = false;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    FloatS rfLevel = 3.0;
    FloatS rfFreq  = 200MHz;

    StringS1D           Headers(2);

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    FloatS2D            pathGain(0, 0);  

    const char* testNames[5] = {"LPF_105MHz",
                        "LPF_400MHz",
                        "LPF_900MHz",
                        "LPF_2500MHz",
                        "LPF_6000MHz"}; 
                    
    const char* Comment = "";

    Headers[0]  = "Freq [MHz]";

                        
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision);
    
    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[0]; 

    
    if(Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the Source under test\n");
    DLOG.Text("Switch 1 and Switch 2 are in the UP position\n");
    DLOG.Text("Switch 3 is in 1 position\n");
    //DLOG.Text("J14 of the FEM test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("Connect Signal Generator to Port 1\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
    
    }

    const char* source_paths[] = { "LPF_105MHz",
                           "LPF_400MHz",
                           "LPF_900MHz",
                           "LPF_2500MHz",
                           "LPF_6.0GHz"
                          };
                          
    StringS1D Source_Path_Names(source_paths);

    SOURCE_FILTER_PATH SourceFilters[] = {                  //these are not the filter paths 
                        SRC_PATH_105MHz_LP,      // We need independent control
                        SRC_PATH_400MHz_LP,      // of the filters
                        SRC_PATH_900MHz_LP,
                        SRC_PATH_2500MHz_LP,
                        SRC_PATH_6000MHz_LP,
                        
                        };                              

    StringS path = Globals::GetSavePath();

    //GNUPlotSV           FilterPlot("SOURCE PATH","");

    //FilterPlot.SetXLabel("Freq [MHz]");
    //FilterPlot.SetYLabel("Freq Response [dBm]");
    //FilterPlot.SetTitle("SRC Paths");
    //FilterPlot.SetPersist();

    IntS    PlotSeriesNum;

    //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, rfLevel);

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1,200mV, VoltsOutI, VoltsOutQ);                   
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_Q_FILTER_BYPASS);

    //Ser Source Dsa1 to 20dBm and Dsa2 to 0
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1, 80);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2, 0);

    RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_THRU_THRU);


    for(UnsignedS Source_Path_Index = 0; Source_Path_Index < Source_Path_Names.GetSize(); ++Source_Path_Index)
    
    {

        SOURCE_FILTER_PATH SourceFilter = SourceFilters[Source_Path_Index];
        
        StringS Source_Path_Name = Source_Path_Names[Source_Path_Index];
        
        if (SourceFilters[Source_Path_Index]== 0)
        {
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 105MHz);
            RFDIAG.SetNighthawkSrcLOFilter(nhBrick,110MHz);
            
        }
        
        if (SourceFilters[Source_Path_Index]== 1)
        {
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 400MHz);
            RFDIAG.SetNighthawkSrcLOFilter(nhBrick,440MHz);
        }
        
        if (SourceFilters[Source_Path_Index]== 2)
        {
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 900MHz);
            RFDIAG.SetNighthawkSrcLOFilter(nhBrick,930MHz);
        }
        
        if (SourceFilters[Source_Path_Index]== 3)
        {
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 2500MHz);
            RFDIAG.SetNighthawkSrcLOFilter(nhBrick,2600MHz);
        }
        
        if (SourceFilters[Source_Path_Index]== 4)
        {
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 6000MHz);
            RFDIAG.SetNighthawkSrcLOFilter(nhBrick,3000MHz);
        }

        //RFDIAG.SetNighthawkSrcFilter(nhBrick,SourceFilter);//Are these the correct paths????
        
        TIME.Wait(5msec); 

        FreqAndLimits = Globals::ReadSrcFile(freqFiles[Source_Path_Index]);

        Headers[1] = Source_Path_Names[Source_Path_Index];

        pathGain.Resize(FreqAndLimits.GetSize(2), 2);

        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)

        {
            FloatS SourceFrequency = FreqAndLimits[i][0];

            Generator_Set_Freq(GpibAddr, SourceFrequency);
            
            //RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, SourceFrequency );       
                     
            TIME.Wait(5msec);

            FloatM tempGain = MeasureCw(pinMsr, rfLevel - 40, SourceFrequency); 
            
            pathGain[i][0] = SourceFrequency;

            pathGain[i][1] =  tempGain[SITE_1] ;    

            //if (Plot){

            //  FResponseMag.Resize(i+1, tempGain[SITE_1]);
            //    FResponseFreq.Resize(i+1, SourceFrequency / 1e6);
            //    FResponse.Resize(2,i+1);
            //    FResponse[0] = FResponseFreq;
            //    FResponse[1] = FResponseMag;
            //    PlotSeriesNum = FilterPlot.PlotXYSeries(PlotSeriesNum, FResponse, Source_Path_Name);
                     
            //}

            testResult |= DLOG.Value(pathGain[i][1], FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dBm", "RF Measure Power @ "+ CONV.FloatToString(SourceFrequency/1.0e6)+" MHz Path = "+Source_Path_Names[Source_Path_Index], UTL_VOID, TestFailed, UTL_VOID);     

        }//Freq Loop
   
        StringS fname = "Source_"+ SrcSerialNumber +"_SRC_";
        StringS OutputFileName = path + fname + Source_Path_Names[Source_Path_Index]+ ".txt"; 
        WriteSVArray(pathGain,Headers, OutputFileName);

        TIME.Wait(50msec); 
        pathGain.Clear();
        
    } //Path Loop
    
     Generator_Set_RF_State(GpibAddr, false);

    //FilterPlot.Close(); 
    
    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS;   

return(testResult);

}


TMResultM TestSourceAdc(BoolS Debug)

{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    

    UnsignedS NUMAVG1   = 1;
    UnsignedS NUMAVG    = 1; //10;
    UnsignedS NUMAVG100 = 100;
    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;  
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS DSA = 0; 
    FloatS SrcLevel =  0; 
    StringS dlogString;


    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the Source under test\n");
    DLOG.Text("Switch 1 and Switch 2 are in the UP position\n");
    DLOG.Text("Switch 3 is in 1 position\n");
    //DLOG.Text("J14 of the FEM test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("Connect Signal Generator to Port 1\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
   /* StringS dlogString;
   FloatS  dlogValue;
   StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

     
	  RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision);
    DLOG.Text("Nighthawk Source      Part   Number " + SrcPartNumber);    
    DLOG.Text("Nighthawk Source      Serial Number " + SrcSerialNumber);    
    DLOG.Text("Nighthawk Source      Revision " + SrcRevision);
    
        DLOG.Text(" "); */
     
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1,200mV, VoltsOutI, VoltsOutQ);                   
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);

    FloatS SrcLO = 100MHz;

    /*Source ADC AWG Source on*/
    DLOG.Text(" ");
    DLOG.Text("NH Source " + nhBrick);

    //Set Source DSA
    DSA = 48; //127);//to prevent compression of source amplifiers LNA1 and LNA2 when measuring current
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , DSA);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , DSA); 
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , DSA);

    //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, 0);

    Generator_Set_Freq(GpibAddr, SrcLO);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SrcLO);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); 
    dlogString = " " + CONV.FloatToString(SrcLO);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, LG_DET_TEMP, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Source ADC LG_DET_TEMP", UTL_VOID, TestFailed, UTL_VOID);

    ADCtemp = ((ADCfloat-600mV)/2mV)+27.0; //600mV=27C, 2mV/C
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Source Temperature", UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_CM, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.6 , 1.7,  "V", "Source ADC IQ_CM", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P3_3V, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 3.135 , 3.465,  "V", "Source ADC P3_3V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_IQ_DIV2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.25,  "V", "Source ADC P5V_IQ", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.1,  "A", "Source ADC P5V_PA2 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    //check source bypass filter path
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter Bypass " + dlogString , UTL_VOID, TestFailed, UTL_VOID);

    //check source 50MHz Low Pass filter path 
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    //TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter 50MHz LPF " + dlogString, UTL_VOID, TestFailed, UTL_VOID);

    //check source harmonic filter
    Generator_Set_Freq(GpibAddr, 100MHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 100MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 100MHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 200MHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 200MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 200MHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 700MHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 700MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 600MHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 1GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 1GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 1GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 2.5GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2.5GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2.5GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 3GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 3GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 3GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 4GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 4GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 4GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 5.2GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5.2GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 5GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 6GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 6GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 6GHz", UTL_VOID, TestFailed, UTL_VOID);

    Generator_Set_Freq(GpibAddr, 2GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG);
    FloatS IQLogDetVol = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF);//<5GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG);
    dlogString = " " + CONV.FloatToString(SrcLO);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<5GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF);
    Generator_Set_Freq(GpibAddr, 5.2GHz);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5.2GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG);
    dlogString = " " + CONV.FloatToString((FloatS)5.2)+"GHz";
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.140 , 0.170,  "A", "Source ADC P5V_PA2  SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>5GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat/2, 0.140 , 0.170,  "A", "Source ADC P5V_PA2  SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    DLOG.Text("");
    DLOG.Text("");
    
     Generator_Set_RF_State(GpibAddr, false);
    
    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

return TestResult;
}

TMResultM TestReceiverSRC(IntS FreqIndexStep, FloatS SourceFreq, BoolS Plot, BoolS Debug, BoolS QuickMode, FloatS SinglePortNum, FloatS1D Freqs, BoolS SRCTest, BoolS DSATest, BoolS ISOL )

{

    TMResultM testResult = TM_PASS;
    BoolM     TestFailed = false;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    FloatS rfLevel = 0.0;

    StringS1D           Headers(5);

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    //FloatS2D            pathGain(0, 0);  

    const char* testNames[1] = {"FEM_SRC"};
                        
    StringS1D Source_Path_Names(testNames); 

    const char*     FEM_src_inputs[4] = {"J3","J5","J10","J13"}; 
    StringS1D       FEM_src_ins(FEM_src_inputs);

    const char*     FEM_outputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_outs(FEM_outputs);
                    

    const char* Comment = "";

    Headers[0] = "Freq [MHz]";
    Headers[1] = "J3 to J4";
    Headers[2] = "J5 to J6";
    Headers[3] = "J10 to J11";
    Headers[4] = "J13 to J14";
    
    FloatS PortNumStart = 5;
    FloatS PortNumStop = 9; 


    if(SinglePortNum)
    {
        cout << endl << "Single Port Measurement Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = SinglePortNum + 4;
        PortNumStop = SinglePortNum + 5;
    }
    else
        cout << "Measuring All Ports" << endl;


    if (QuickMode)
    {
        FreqIndexStep = 10;
        cout << endl << "QUICK MODE ENABLED, Using reduced list of frequencies" << endl;
    }
                 
    
    
    FloatS portNumber ; 
               
    FloatS2D	PathGain(0, 0);
    
    IntS testPort ;
                    
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    
    //PinM pinMsr = portNames[3];
     
    StringS path = Globals::GetSavePath();

    //GNUPlotSV           FilterPlot("RCV SRC","");

    //FilterPlot.SetXLabel("Freq [MHz]");
    //FilterPlot.SetYLabel("Freq Response [dBm]");
    //FilterPlot.SetTitle("SRC Paths");
    //FilterPlot.SetPersist();

    IntS    PlotSeriesNum;
    FloatS ExpectedLevel;

    FloatS SRC_DSA_3 = 0;
    UnsignedS EosChar, EosMode;
    //Setup Generator                                                              
    
   // GPIB.Detect(GpibAddr);
//    EosChar = GPIB.GetEosChar(GpibAddr);
//    EosMode = GPIB.GetEosMode(GpibAddr);
//    GPIB.Initialize(GpibAddr, EosMode, EosChar);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    //Generator_Reset(GpibAddr);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, 0); //Program SMIQ to 0 dB
    
    
    UnsignedS NUMAVG1   = 1;
    UnsignedS ADCword;
    FloatS    ADCfloat;
    UnsignedS PortNumIndex = 4;

    ADCfloat= 0;
    
    DLOG.Text(" FEM POWER SUPPLY TEST");
    
    for (portNumber = 5; portNumber < 9; portNumber+=1) {
    
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P7V, portNumber, NUMAVG1);
        //dlogString = "Recv ADC P7V"  + " " + CONV.UnsignedToString(PortNum);
        testResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.20,  "A","FEM Power Supply P7V", UTL_VOID, TestFailed, UTL_VOID);
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P5V, portNumber, NUMAVG1);
        //dlogString = "Recv ADC P5V"  + " " + CONV.UnsignedToString(PortNum);
        testResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.20,  "A","FEM Power Supply P5V" , UTL_VOID, TestFailed, UTL_VOID);
    } 

    
    DLOG.Text("\n");

    DLOG.Text(" FEM SOURCE TEST");

    for(unsigned path = RCV_SRC; path < RCV_SRC_ISOLATION; path+=1)

    {
        StringS Source_Path_Name = Source_Path_Names[path];
        FreqAndLimits = Globals::ReadSrcFile(freqFiles[path]);
           
        PathGain.Resize(5, FreqAndLimits.GetSize(2));
        
        DLOG.Text("");
        DLOG.Text("Make sure all these connections are made :\n");
        DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
        DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
        DLOG.Text("Switch 3 is in 2 position\n");
        //DLOG.Text("That SMIQ is connected to Port 2\n");
        //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
        //DLOG.Text("J3 of the Source test fixture is terminated with 50 Ohm \n");
        //DLOG.Text(""); 
        
        for (portNumber = PortNumStart; portNumber < PortNumStop; portNumber+=1) {
            
            testPort = int(8 - portNumber); //Port 1 of the receiver is actually wired to RFNH4
            PinM pinMsr = portNames[testPort]; //Port 1 of the receiver is actually wired to RFNH4
            
            DLOG.Text("");
            IO.Print(IO.Stdout,"Connect LB1 to " + FEM_src_ins[portNumber-5] + "\n");
            IO.Flush(IO.Stdout);
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            testResult= TM_NOTEST;
            return testResult;}
            
            if (SRCTest) {
            // 
            // 4 lines of Dummy Code to prevent first time ADC read error 
            FloatS ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, portNumber, 10);
            TIME.Wait(0.0);
            SetRcvSrcPathTest(portNumber, SRC_DSA_3, rfLevel, (RCV_SRC_PATH)path);
            TIME.Wait(0.0);
            //
            //
            for ( int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)

            {
            
                FloatS SourceFrequency = FreqAndLimits[i][0];

                Generator_Set_Freq(GpibAddr, SourceFrequency);
                TIME.Wait(50ms); 
                FloatS ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, portNumber, 10);

                //ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, portNumber, 10);
                testResult |= DLOG.Value(ADCfloat, 1.5 , 3.5,  "V", "FEM RMS Detector " + FEM_src_ins[portNumber-5] + " @ "+ CONV.FloatToString(SourceFrequency/1.0e6)+" MHz"  , UTL_VOID, TestFailed, UTL_VOID);

                FloatS ExpectedLevel = SetRcvSrcPathTest(portNumber, SRC_DSA_3, rfLevel, (RCV_SRC_PATH)path);
               

                FloatM tempGain = MeasureCw(pinMsr, ExpectedLevel, SourceFrequency);
                
                FloatS Corrected_Measure = tempGain[SITE_1] + 0.0; // + Measure_CalFactor = zero for now;
                FloatS Source_Gain = Corrected_Measure - rfLevel;  //Reference Measure

                   
        
                if (Plot){

                    FResponseMag.Resize(i+1, tempGain[SITE_1]);
                    FResponseFreq.Resize(i+1, SourceFrequency / 1e6);

                    FResponse.Resize(2,i+1);
                    FResponse[0] = FResponseFreq;
                    FResponse[1] = FResponseMag;
                    //PlotSeriesNum = FilterPlot.PlotXYSeries(PlotSeriesNum, FResponse, Source_Path_Name);
                    
                }

               testResult |= DLOG.Value(Source_Gain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dBm", "Port" + CONV.FloatToString(portNumber - 4 ) + " RF Measure Power @ "+ CONV.FloatToString(SourceFrequency/1.0e6)+" MHz Path = " + testNames[path], UTL_VOID, TestFailed, UTL_VOID);
               
                TIME.Wait(0.0);
                PathGain[0][i] = SourceFrequency /1e6; 
                PathGain[portNumber - 4][i] = Source_Gain; //gainA;                
                TIME.Wait(0.0);

            } //Freq Loop
            
            } //If loop
            
        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
            testResult= TM_PASS; 
                       
           TIME.Wait(0.0);
            
     if (ISOL) {

    FloatS    RmsDetPow, RmsDetPowIsol;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    FloatS MsrLevel  = P_5DBM;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLO     = SourceFreq + 41MHz;
    StringS dlogString, dlogSrcPathString, dlogSrcFilterString;
    UnsignedS MaxPortNum   = 4;
    FloatS    RmsDetectorVoltsToDb = 0.080; // rms detector 80mv/db
   
    DLOG.Text(" ");
    //DLOG.Text("NH Recv RMS Detector Source Frequency="+ CONV.FloatToString(SourceFreq));
    
    
    Generator_Set_Level(GpibAddr, -3.5); //Program SMIQ to 0 dB                                 
    Generator_Set_Freq(GpibAddr, SourceFreq);
    TIME.Wait(50ms); 
    
    //for (portNumber = PortNumStart; portNumber < PortNumStop; portNumber+=1) {
            
    testPort = int(8 - portNumber); //Port 1 of the receiver is actually wired to RFNH4
    pinMsr = portNames[testPort]; //Port 1 of the receiver is actually wired to RFNH4
                            
    Generator_Set_RF_State(GpibAddr, true);
    DLOG.Text("");
    IO.Print(IO.Stdout,"Connect LB1 to " + FEM_src_ins[portNumber-5] + "\n");
    IO.Flush(IO.Stdout);
    //IO.Scan (IO.Stdin,"%s", MyString);
                                    

    if(SourceFreq<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_GAIN_GAIN_LF);//<4.4GHz     
        dlogSrcPathString = " SRC_GAIN_GAIN_LF ";
    }
    else
    {
        RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_GAIN_GAIN_HF);//>4.4GHz   
        dlogSrcPathString = " SRC_GAIN_GAIN_HF ";
    }
    if((SourceFreq>=300MHz) && (SourceFreq<800MHz)){
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else if((SourceFreq>=800MHz) && (SourceFreq<1.6GHz))  {
        SetSourceDsaAttenuation(12.0, 12.0, 18.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.2GHz)){
        SetSourceDsaAttenuation(12.0, 12.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.2GHz) && (SourceFreq<3GHz)){
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=3GHz) && (SourceFreq<5.3GHz)){
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else{
        SetSourceDsaAttenuation(6.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
    
    //Set Receive Path
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 4+PortNumIndex);
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(20ms);
            

     
    ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, portNumber, NUMAVG1);
    RmsDetPow = CalculateRmsDetPow(ADCfloat);
    dlogString = "Recv ADC RMS DET SRC "+ dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum);
    testResult |= DLOG.Value(RmsDetPow, 10.0 , 30.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    

    Generator_Set_RF_State(GpibAddr, false);

    SetSourceDsaAttenuation(0.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_ISOL);  
    dlogSrcPathString = " SRC_ISOL ";
    TIME.Wait(20ms);
    //for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum){   
    ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, portNumber, NUMAVG1);
    //RmsDetPow = CalculateRmsDetPow(ADCfloat);
    RmsDetPowIsol = CalculateRmsDetPow(ADCfloat);
    dlogString = "Recv ADC RMS DET SRC " + dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum);
    //TestResult |= DLOG.Value(RmsDetPow, 0.0 , 10.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    testResult |= DLOG.Value(RmsDetPowIsol-RmsDetPow, -28.0 , -8.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    if (TestFailed == true)
    testResult= TM_FAIL;    
    else
    testResult= TM_PASS;   
        
    //} 
     } // if DSA Test
     
    if (DSATest) {
    
     testResult |= FEM_Src_DSA3Test(Freqs, portNumber);
    }
    
    //}Port Loop
        
            StringS OutputFileName = Globals::GetSavePath() + "FEMSourceTests_"+ RecvSerialNumber + ".txt";  
                              
            WriteSVArray(PathGain, Headers, OutputFileName);
            DLOG.Text("");
            DLOG.Text("FEM Source Gain saved ");
            DLOG.Text("");
            TIME.Wait(0.0);  
             
    }//Path Loop
    
    Generator_Set_RF_State(GpibAddr, false);

    //FilterPlot.Close();
    
    }
    
    return testResult;
}



TMResultM SourceDSA3Test(FloatS1D Freqs, BoolS Debug)

{

    TMResultM testResult = TM_PASS;
    BoolM     TestFailed = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS rfLevel = 0.0;
    UnsignedS RCV_SRC_3_DSA;
    FloatS DSA_STEP;
    IntS testPort ;

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    const char*     output_modes[] = {"J3"};
    StringS1D       Output_Modes(output_modes);

    const char*     FEM_src_inputs[4] = {"J3","J5","J10","J13"}; 
    StringS1D       FEM_src_ins(FEM_src_inputs);

    const char*     FEM_outputs[4] = {"J4","J4","J11","J14"}; 
    StringS1D       FEM_outs(FEM_outputs);
                    

    const unsigned  dsa_nums[] = {1};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_3_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);

    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
              
    const StringS portNames[4] = {"RFNH1","RFNH2","RFNH3","RFNH4"};
    //PinM pinMsr = portNames[3]; 

    FloatS ExpectedLevel;

    //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, rfLevel);
    
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
    DLOG.Text("Switch 3 is in 2 position\n");
    //DLOG.Text("That SMIQ is connected to Port 2\n");
    //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
    //DLOG.Text("J3 of the Source test fixture is terminated with 50 Ohm \n");
    //DLOG.Text(""); 

    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 

    {
                          
        FloatS SourceFrequency = Freqs[Freq_Index];

        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";

        Generator_Set_Freq(GpibAddr, SourceFrequency);  

        UnsignedS DSA_Setting_Index = 0;
            
        for (FloatS portNumber = 5; portNumber < 9; portNumber+=1) 

            {
            
            testPort = int(8 - portNumber); //Port 1 of the receiver is actually wired to RFNH4
            PinM pinMsr = portNames[testPort]; //Port 1 of the receiver is actually wired to RFNH4
            
            StringS MyString;
            DLOG.Text("");
            IO.Print(IO.Stdout,"Connect LB1 to " + FEM_src_ins[portNumber-5]  + "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            testResult= TM_NOTEST;
            return testResult;}
            
            

            ExpectedLevel = SetRcvSrcPathTest(portNumber, RCV_SRC_3_DSA, rfLevel, RCV_SRC);

            FloatM Measured_Power_Level = MeasureCw(pinMsr, ExpectedLevel, SourceFrequency); 
            
            FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
            DLOG.Text("");
            DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
            DLOG.Text("");

            for (DSA_Setting_Index = 0; DSA_Setting_Index < DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index) {

                FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
                
                Data[0][DSA_Setting_Index] = DSA_Setting;
                
                ExpectedLevel = SetRcvSrcPathTest(portNumber, DSA_Setting * 4, rfLevel, RCV_SRC);

                FloatM tempGain = MeasureCw(pinMsr, ExpectedLevel, SourceFrequency); 
                        
                FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor

                DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                TestName = "Port " + (portNumber - 4).GetText() + " SRC_3_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

                FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                
                FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                testResult |= DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
                
                Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value

            }//DSA Loop
            
            
        StringS OutputFileName = Globals::GetSavePath()+ "FEMSRC_3_DSA_" +(portNumber -4)+ "_" + RecvSerialNumber + ".txt";

            WriteSVArray(Data, Headers, OutputFileName);
            
        }//Port Loop  

        TIME.Wait(50msec);     

        DLOG.Text("");
        DLOG.Text(" End of SRC_3_DSA ");
        DLOG.Text("Result: " + testResult.GetText() );
        DLOG.Text(""); 

    } //Freq Loop
    
     Generator_Set_RF_State(GpibAddr, false);
    
    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS;   

return(testResult);

}


TMResultM SourceDsa2Test(FloatS1D Freqs, BoolS Debug)

{

    TMResultM   testResult     = TM_PASS;
    BoolM       TestFailed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;


    FloatS rfLevel  = 0;
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA ;
    FloatS DSA_STEP;
    
    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision); 

    const char*     output_modes[] = {"J3"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {1, 2};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_2_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
              
    IntS srcPortNum = 1;
    IntS msrPortNum = 1;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[0]; 
    
    if(Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the Source under test\n");
    DLOG.Text("Switch 1 and Switch 2 are in the UP position\n");
    DLOG.Text("Switch 3 is in 1 position\n");
    //DLOG.Text("J14 of the FEM test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("Connect Signal Generator to Port 1\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    DLOG.Text("");    
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
    
    }

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1, 200mV, VoltsOutI, VoltsOutQ);

    //connect AWG to BB
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);

    //Set Source Filter
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_Q_FILTER_BYPASS);
    
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, rfLevel);


    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index) // 

    {
                          
        FloatS SourceFrequency = Freqs[Freq_Index];

        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";

        Generator_Set_Freq(GpibAddr, SourceFrequency);
        
        RFDIAG.SetNighthawkSynthSrc(RF_BRICK_2, rfLevel, SourceFrequency);

        //Set Source Path
        if(Freqs<5GHz)
        {
            //RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_GAIN_GAIN_LF); //<5GHz  
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_THRU); //<5GHz 
            Src_SRC_1_DSA = 48; 
            Src_SRC_2_DSA = 0; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA); 
        }
        else
        { 
            //RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_GAIN_GAIN_HF); //5-6GHz
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_THRU); //5-6GHz
            Src_SRC_1_DSA = 48;
            Src_SRC_2_DSA = 0; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA);
        }

        FloatM Measured_Power_Level = MeasureCw(pinMsr, rfLevel, SourceFrequency); 
        FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
        
        FloatS Expected_Level = RF_Reference_Level;

        DLOG.Text("");
        DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
        DLOG.Text("");

        UnsignedS DSA_Setting_Index = 0;

        for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
        
        {
            FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
            Data[0][DSA_Setting_Index] = DSA_Setting;

            //FloatS Expected_Level = (RF_Reference_Level-DSA_Setting);
            
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , DSA_Setting*4);
            
            TIME.Wait(50msec); 

            FloatM tempGain = MeasureCw(pinMsr, Expected_Level, SourceFrequency); 
                    
            FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor

            DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

            TestName = "SRC_2_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

            FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
            FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

            testResult |= DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM,"dB", TestName, UTL_VOID, TestFailed, ++TNum);
            Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
            TIME.Wait(0.0);

        } //DSA Setting Loop

        TIME.Wait(50msec);      

         Generator_Set_RF_State(GpibAddr, false);
        
        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
            testResult= TM_PASS;  
        

        StringS OutputFileName = Globals::GetSavePath()+ "SRC_2_DSA" + "_" + SrcSerialNumber + ".txt";

            WriteSVArray(Data, Headers, OutputFileName);

        DLOG.Text("");
        DLOG.Text(" End of SRC_2_DSA ");
        DLOG.Text("Result: " + testResult.GetText() );
        DLOG.Text(""); 

    } //Freq Loop
 
return testResult;

}


TMResultM SourceDsa1Test(FloatS1D Freqs, BoolS Debug)

{

    TMResultM   testResult     = TM_PASS;
    BoolM       TestFailed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;


    FloatS rfLevel  = 0;
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    FloatS DSA_STEP;
 
    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision); 

    const char*     output_modes[] = {"J3"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {1, 2};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_1_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
    
    IntS srcPortNum;
    IntS msrPortNum;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[0];  
    
    if(Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the Source under test\n");
    DLOG.Text("Switch 1 and Switch 2 are in the UP position\n");
    DLOG.Text("Switch 3 is in 1 position\n");
    //DLOG.Text("J14 of the FEM test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("Connect Signal Generator to Port 1\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
    
    }

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1, 200mV, VoltsOutI, VoltsOutQ);

    //connect AWG to BB
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);

    //Set Source Filter
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_Q_FILTER_BYPASS);

    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, rfLevel);

    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index) // 

    {
                          
        FloatS SourceFrequency = Freqs[Freq_Index];

        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";

        Generator_Set_Freq(GpibAddr, SourceFrequency);
        
        RFDIAG.SetNighthawkSynthSrc(RF_BRICK_2, rfLevel, SourceFrequency);

        //Set Source Path
        if(Freqs<5GHz)
        {
            //RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_GAIN_LF); //<5GHz  
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_THRU); //<5GHz  
            Src_SRC_1_DSA = 0; 
            Src_SRC_2_DSA = 48; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA);
        }
        else
        { 
            //RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_GAIN_HF); //5-6GHz
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_THRU); //5-6GHz
            Src_SRC_1_DSA = 0;
            Src_SRC_2_DSA = 48; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA);
        }

        FloatM Measured_Power_Level = MeasureCw(pinMsr, rfLevel, SourceFrequency); 
        FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
        
        FloatS Expected_Level = RF_Reference_Level;
        
        DLOG.Text("");
        DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
        DLOG.Text("");

        UnsignedS DSA_Setting_Index = 0;

        for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
        
        {
        
            FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
            Data[0][DSA_Setting_Index] = DSA_Setting;

            //FloatS Expected_Level = (RF_Reference_Level-DSA_Setting );

            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , DSA_Setting*4);

            TIME.Wait(50msec); 

            //FloatM tempGain = 0;

            FloatM tempGain = MeasureCw(pinMsr, Expected_Level, SourceFrequency); 
                    
            FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor

            DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

            TestName = "SRC_1_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

            FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
            FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

            testResult |= DLOG.Value(DSA_Delta_dB,  -DSA_Setting + LLIM,  -DSA_Setting + HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
            Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
            TIME.Wait(0.0);
            
        } //DSA Settting loop

        TIME.Wait(50msec);      
        
         Generator_Set_RF_State(GpibAddr, false);

        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
         testResult= TM_PASS;   

        StringS OutputFileName = Globals::GetSavePath()+ "SRC_1_DSA" + "_" + SrcSerialNumber + ".txt";

            WriteSVArray(Data, Headers, OutputFileName);

        DLOG.Text("");
        DLOG.Text(" End of SRC_1_DSA ");
        DLOG.Text("Result: " + testResult.GetText() );
        DLOG.Text(""); 

    } //Freq Loop

return testResult;

}

TMResultM  TestAwgAdc(void) {

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    FloatS      AwgAdcWaitTime = 10ms;

    UnsignedS NUMAVG1   = 1;
    UnsignedS NUMAVG    = 10; //10;
    UnsignedS NUMAVG100 = 100;
    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS PortNum;
    UnsignedS MaxPortNum = 4;
    FloatS VoltsOut;

    RFBrickS nhBrick;

    nhBrick = RF_BRICK_2;
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J7 of the Synthesizer is connected to AWG J1 and \n");
    DLOG.Text("");
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    //IO.Print(IO.Stdout,"Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    

    /*Setup AWG*/

    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_CAL);
    RFDIAG.SetNighthawkAwgMode(nhBrick, DC);
    //Offset voltage is cached in driver and gets set when Gain is set.
    //So call SetNighthawkAwgOffset before calling SetNighthawkAwgGain

    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 0);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 0);    

    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);

    //Should be called after offset & Gain have been set
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);   

     /*AWG ADC*/
    DLOG.Text(" ");
    DLOG.Text("NH AWG ADC " + nhBrick);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_3V, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC IQ_DAC_3V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_1P8V_ANLG, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_ANLG", UTL_VOID, TestFailed, UTL_VOID);
        
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_1P8V_DIG, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_DIG", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_3V, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC CORR_DAC_3V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_1P8V_ANLG, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_ANLG", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_1P8V_DIG, NUMAVG);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_DIG", UTL_VOID, TestFailed, UTL_VOID);

    //check 0v offset
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148); //James equation for voltage
    TestResult |= DLOG.Value(VoltsOut, -0.020 , 0.020,  "V", "AWG ADC I_DAC_DC_OFFSET 0V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.020 , 0.020,  "V", "AWG ADC Q_DAC_DC_OFFSET 0V", UTL_VOID, TestFailed, UTL_VOID);

    //change awg offset
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change awg offset opposite
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC,  1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut,  0.10 , 0.20  ,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC,  1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.20 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    //set awg dc offset to 0
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 0);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 0);  

    //change static DC output
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output Correction DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);


    //change static DC Correction DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC,  1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC,  1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN MAX opposite 
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite AVG 1
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG1", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG1", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG1", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG1", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite AVG 100
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG100", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG100", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG100", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG100", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC  DACs to 0
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1, 200mV, VoltsOutI, VoltsOutQ);
    TestResult |= DLOG.Value(VoltsOutI, 0.130 , 0.150,  "V", "AWG ADC I_DAC Output Optimal SourceModV", UTL_VOID, TestFailed, UTL_VOID); // 200mV/sqrt(2)
    TestResult |= DLOG.Value(VoltsOutQ, 0.130 , 0.150,  "V", "AWG ADC Q_DAC Output Optimal SourceModV", UTL_VOID, TestFailed, UTL_VOID);

    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

return TestResult;
}

TMResultM TestDigitizer(void) {
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    RFBrickS nhBrick; 
    nhBrick = RF_BRICK_2;
    
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J8 of the Synthesizer is connected to DIG J4 and \n");
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    //IO.Print(IO.Stdout,"Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    TestResult |= CheckDigAdcBitsDiagR(125MHz , 128*1024, 1,  1); //check at max sampling rate   
    TestResult |= CheckDigAdcBitsDiagR(125MHz , 128*1024, 10, 1);  
    TestResult |= CheckDigAdcBitsDiagR(125MHz , 128*1024, 1,  256);    

    TestResult |= CheckDigAdcBitsDiagR(40MHz  , 128*1024, 1,  1); //check at min sampling rate   
    TestResult |= CheckDigAdcBitsDiagR(40MHz  , 128*1024, 10, 1);   
    TestResult |= CheckDigAdcBitsDiagR(40MHz  , 128*1024, 1,  256);   

    //TestResult |= CheckDigCalDac(); //check base-band and IF paths using calibration DAC

    UnsignedS MaxDigChan;
    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);

    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);

    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);
    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);
    TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);  

    TestResult |= CheckDigBBOffsetGain_IO(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
    
    TestResult |= CheckDigIF(102.4MHz, 64*1024, 1, 1); 

return TestResult;
}

TMResultM TestSynthAdc(void){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    UnsignedS DSA = 0;
    FloatS MsrLevel =  P_5DBM; 
    FloatS SrcLevel =  M_4DBM;
    StringS dlogString;
    
    UnsignedS NUMAVG1   = 1;
    UnsignedS NUMAVG10    = 10; //10;
    UnsignedS NUMAVG100 = 100;
    
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    StringS dlogNHBoxString = "RF_BRICK_2";
    
    /*Synthesizer ADC Source, Measure, RefClk on*/
  
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
    //IO.Print(IO.Stdout,"Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    //DLOG.Text(" ");    
    DLOG.Text("NH Synthesizer Measure LO 100MHz, Source LO 100MHz, RefClk 100MHz "+ nhBrick);
  
     ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P5VA,  NUMAVG1); //P5V_MSB_MON
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.55,  "V", "Synth ADC P5V_MSB_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P3V3A,  NUMAVG1); //P3V3A_PLL_MON
    //TestResult |= DLOG.Value(ADCfloat, 3.315 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(ADCfloat, 3.2 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    //change lower limit until synth 3.3v is fixed
    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P2V3A,  NUMAVG1); //P2V3A_MON, changed to 2.8v
    TestResult |= DLOG.Value(ADCfloat, 2.7 , 3.28,  "V", "Synth ADC P2V8A_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);  
     //TestResult |= DLOG.Value(ADCfloat, 2.6 , 2.94,  "V", "Synth ADC P2V8A_MON", UTL_VOID, TestFailed, UTL_VOID);
     
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P8VA,  NUMAVG1); //P8V3A_MON
    TestResult |= DLOG.Value(ADCfloat*4, 7.6 , 8.4,  "V", "Synth ADC P8VA_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN1,  NUMAVG1); //P7A_LNA1_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA1_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN2,  NUMAVG1); //P7A_LNA2_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA2_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN3,  NUMAVG1); //P7A_LNA3_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA3_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN4,  NUMAVG1); //P7A_LNA4_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA4_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN5,  NUMAVG1); //P7A_LNA5_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA5_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN6,  NUMAVG1); //P7A_LNA6_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA6_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN8,  NUMAVG1); //P7A_LNA8_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.07 , 0.09,  "A", "Synth ADC P7A_LNA8_MON " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
       
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_ADC,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_MUX1,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_MUX2_A,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TS,  NUMAVG1); //DET_TEMP_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_SRC " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);   
    
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth Source Temperature " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TM,  NUMAVG1); //DET_TEMP_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_MSR " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);   
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20.0 , 55.0,  "C", "Synth Measure Temperature " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TL,  NUMAVG1); //DET_TEMP_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_LJC " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    ADCtemp = CalculateLogDetectTemp(ADCfloat);  
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth LJC Temperature " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, VT_1074,  NUMAVG1); //VTUNE_1074
    TestResult |= DLOG.Value(ADCfloat, 0 , 0.2,  "mV", "Synth ADC VTUNE_1074 " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_2DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG10); //DET_RF_VOUT_SRC
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG10); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.7 , 1.4,  "V", "Synth ADC DET_RF_VOUT_SRC " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG10); //DET_RF_VOUT_MSR
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG10); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.75 , 1.25,  "V", "Synth ADC DET_RF_VOUT_MSR " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
      
    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_2DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_S,  NUMAVG10); //LCKDET_SOURCE
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_S,  NUMAVG10); //LCKDET_SOURCE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_SOURCE " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_M,  NUMAVG10); //LCKDET_MEASURE
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_M,  NUMAVG10); //LCKDET_MEASURE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_MEASURE " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG10); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.3 , 2.3,  "V", "Synth ADC DET_RF_VOUT_LJC " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    
    DLOG.Text(" ");    
    DLOG.Text("Check Sythesizer Power Levels... ");    
  
    //check source power levels
    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_5DBM, 78MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.7 , 1.5,  "V", "Synth Source power 78MHz  P_5DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.8 , 1.5,  "V", "Synth Source power 100MHz P_5DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_2DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz P_2DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, M_1DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_1DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, M_4DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_4DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
  
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 600MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 600MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 1GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 1GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2.5GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2.5GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 4GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 4GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 5GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 6GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 6GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    //check measure path using log detect
    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_5DBM, 76MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 78MHz  P_5DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_5DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_2DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_2DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, M_1DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_1DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, M_4DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_4DBM " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 1GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 1GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 2.5GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.5GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 3GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 3GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 4GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 4GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 5GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 5GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 6GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 6GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 2.0GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.0GHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

   
 	  DLOG.Text("NH DUT Reference Clock  "); // + CONV.FloatToString(DutClk));    
    //RFDIAG.SetNighthawkSynthDutClk(nhBrick, DutClk);
    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 26MHz);
    TIME.Wait(5ms);  

    //measure LJC min and max power levels
    DSA = 127; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 26MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    DSA = 0;  //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    //TestResult |= DLOG.Value(ADCfloat, 0.5 , 0.9,  "V", "Synth LJC Max Power 26MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 2MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, (26.0/3.0)*1.0e6);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 8.667MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 10MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 10MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 13MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 13MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 16MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 16MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 16.368MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 16.368MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 19.2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 19.2MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 20MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow20MHz = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 20MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 26MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 26MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 33.6MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 33.6MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 38.2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 38.2MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 40MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow40MHz = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 40MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 44MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 44MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 80MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 80MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 100MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 100MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 150MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 150MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 200MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 200MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 250MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow250MHz = ADCfloat;    
    TestResult |= DLOG.Value(ADCfloat, 0.75 , 1.75,  "V", "Synth LJC Max Power 250MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 300MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow300MHz = ADCfloat;     
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 300MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 400MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 400MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 400MHz);
    DSA = 127;  //48; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 400MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    FloatS FilterRollOff;
    FilterRollOff = Pow300MHz-Pow20MHz;
    TestResult |= DLOG.Value(FilterRollOff, 0.5 , 2.0,  "V", "Synth LJC 200MHz Filter RollOff @300MHz " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    
    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

return TestResult;
   
}


TMResultM TestAwgNco( FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue) {
        
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    StringS                 bin = "Fail";
    
    UnsignedS numPoints = 1024*128;
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    FloatS result1;
    //double power;
        FloatS power;
    FloatS1D powervalsAWG1;
    StringS1D   Headers(2); 
    //Headers[0]  = "Freq [MHz]";
   // Headers[1]  = "Power [dBm]";
    
    FloatS NumFreqs = 290;
    
    FloatS1D powervalsAWG2;
    FloatS2D	AwgIGain(0, 0);
    FloatS2D	AwgQGain(0, 0);
    
    //New stuff
     const char* testNames[1] = {"AWG_NCO"}; //NHAWG_Limits.txt
    //const char* testNames[1] = {"Power [dBm]"}; //NHAWG_Limits.txt
    StringS1D NCOtestNames(testNames);
                            
    const char* Comment = "";

    Headers[0]  = "Freq [MHz]";
    //Headers[1]  = "Power [dBm]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);

    Headers[1] = "Power [dBm]";
        
    //pathGain.Resize(6, FreqAndLimits.GetSize(2));
    AwgIGain.Resize(FreqAndLimits.GetSize(2),2);
    //
    //StringS AWGPartNumber, AWGSerialNumber, AWGRevision;
    //RFDIAG.GetNighthawkAWGBoardInfo(RF_BRICK_1, AWGPartNumber, AWGSerialNumber, AWGRevision);
    
    StringS AWGSerialNumber;
    
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J7 of the Synthesizer is connected to AWG J1\n");
    
    IO.Print(IO.Stdout,"Please Enter AWG Serial Number and Hit Enter to continue");
    DLOG.Text("");
    IO.Scan (IO.Stdin,"%s", AWGSerialNumber);
    DLOG.Text("");
    
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    //DLOG.Text("Testing AWG I/Q 200MHz Filters \n\n");
    
    NhPowerMeter meter;     //create meter instance
         
    //Check to see if meter is there
    if(!meter.isConnected())
    {
        int returnval = system("xmessage -buttons OK Please connect power meter to USB port and press OK when ready\n");

        fprintf(stdout, "Waiting 30 seconds for power meter\n");
        TIME.Wait(30s);
        returnval = meter.OpenPowerMeter();
        if(returnval != METER_OK)
        {
            printf("Error: Power meter connection error!\n");
            //return(TM_FAIL);
        }
        meter.Init();
        if(!meter.isConnected())
        {
            printf("Error: Power meter  not found!\n");
            //return(TM_FAIL);
         }
    }
     
    //std::string message = "xmessage -buttons OK Please connect power meter to J6\n";
    
    DLOG.Text("\nTesting AWG I Channel 200MHz Filters\n");
    DLOG.Text("\nPlease connect power meter to J6\n");
    
    std::string message;
    IntS Result1 = PromptUserForOk(message);
    if(!Result1){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    int returnval = system( message.c_str());
    
    
  ///////////  AwgIGain.Resize(NumFreqs, 2);  /// edited 8/15/13
    
    //for(FloatS i = 0; i < NumFreqs;i += 1)
    for (int i = 0; i < FreqAndLimits.GetSize(2); i+=1)
    {
    
        FloatS BBFreq = FreqAndLimits[i][0];
        //FloatS BBFreq = (i * 1MHz) + 1MHz;
        //RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);       
        LoadAwgMemNco(numPoints, IawgMemValue, QawgMemValue);
        RFDIAG.SetNighthawkAwgMode(nhBrick, UPCONVERSION);
        RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_DAC, BBFreq, awgFs);
        RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
        RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);  
        RFDIAG.StartNighthawkAwg(nhBrick, 0, numPoints, 0xffff); 
        TIME.Wait(5ms);
        
        //RFNH.AWG.SetUpconverter(freq, POS_USB);
        //TIME.Wait(1ms);
        power = meter.MeasurePowerDbm(BBFreq, 0.0);
  
        powervalsAWG1.Resize(powervalsAWG1.GetSize()+1, SV_CONTENT_KEEP);
        powervalsAWG1[powervalsAWG1.GetSize()-1] = power;
      
        //AwgIGain[i][0] = BBFreq /1e6; 
        AwgIGain[i][0] = BBFreq /1e6; 
        AwgIGain[i][1] = power;               
        
  
        //if (BBFreq < 220MHz){
        TestResult |= DLOG.Value( FloatS(power), FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]),  "dBm", "Spectrum Power @ : " +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
     //   }
      //  else {
     //   TestResult |= DLOG.Value( FloatS(power), (FloatS(FreqAndLimits[i][1])-20.0), (FloatS(FreqAndLimits[i][2])-6.0),  "dBm", "Spectrum Power @ :" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        
        //TestResult |= DLOG.Value( FloatS(power), -60 , -26,  "dBm", "Spectrum Power:" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
       // }
   
    
    }//Freq loop
    

    StringS path = Globals::GetSavePath();
    StringS fname = "AWG_I_FILTER_TEST_J6_" ;
    StringS OutputFileName = path + fname + "_"  + AWGSerialNumber + ".txt";
    WriteSVArray(AwgIGain, Headers, OutputFileName);
    
    powervalsAWG1-=MATH.Max(powervalsAWG1);
    PLOT.Basic("Awg Bandwidth Test", "Freq Response", "Ichan" ,powervalsAWG1, PLOT.GetConfigLine()); 
    //message = "xmessage -buttons OK Please connect power meter to J5\n";
    
    returnval = system( message.c_str());
    
    DLOG.Text("\nTesting AWG Q Channel 200MHz Filters\n");
    DLOG.Text("\nPlease connect power meter to J5\n");
    
    //std::string message;
    IntS Result2 = PromptUserForOk(message);
    if(!Result2){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    AwgQGain.Resize(FreqAndLimits.GetSize(2),2);
    //AwgQGain.Resize(NumFreqs, 2);
    
    //for(FloatS i = 0; i < NumFreqs;i += 1)
    for (int i = 0; i < FreqAndLimits.GetSize(2); i+=1)
    {
        FloatS BBFreq = FreqAndLimits[i][0];
        //FloatS BBFreq = (i * 1MHz) + 1MHz;
        //RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);       
        LoadAwgMemNco(numPoints, IawgMemValue, QawgMemValue);
        RFDIAG.SetNighthawkAwgMode(nhBrick, UPCONVERSION);
        RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_DAC, BBFreq, awgFs);
        RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
        RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);  
        RFDIAG.StartNighthawkAwg(nhBrick, 0, numPoints, 0xffff); 
        TIME.Wait(5ms);
        power = meter.MeasurePowerDbm(BBFreq, 0.0);
        
        powervalsAWG2.Resize(powervalsAWG2.GetSize()+1, SV_CONTENT_KEEP);
        powervalsAWG2[powervalsAWG2.GetSize()-1] = power;
        
        AwgQGain[i][0] = BBFreq /1e6; 
        AwgQGain[i][1] = power;  
        
        // if (BBFreq < 220MHz){
         
         TestResult |= DLOG.Value( FloatS(power), FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]),  "dBm", "Spectrum Power @ : " +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
      //  }
      //  else {
      //  TestResult |= DLOG.Value( FloatS(power), (FloatS(FreqAndLimits[i][1])-20.0), (FloatS(FreqAndLimits[i][2])-6.0),  "dBm", "Spectrum Power @ :" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        
        //TestResult |= DLOG.Value( FloatS(power), -60 , -26,  "dBm", "Spectrum Power:" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        //}
        /*
        TestResult |= DLOG.Value( FloatS(power), -26 , -23,  "dBm", "Spectrum Power:" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        }
        else {
        TestResult |= DLOG.Value( FloatS(power), -60 , -26,  "dBm", "Spectrum Power:" +CONV.FloatToString(BBFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        }
        
        */
    } //Freq loop
    
        fname = "AWG_Q_FILTER_TEST_J5_";
        OutputFileName = path + fname + "_"  + AWGSerialNumber + ".txt";
        WriteSVArray(AwgQGain, Headers, OutputFileName);
    
        powervalsAWG2-=MATH.Max(powervalsAWG2);
        PLOT.Basic("Awg Bandwidth Test", "Freq Response", "Qchan" ,powervalsAWG2, PLOT.GetConfigLine()); 
     
    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   


return( TestResult );

    
 }


TMResultM SetSynthSource( IntS FreqIndexStep, BoolS Plot, BoolS Debug)

{
      TMResultM testResult = TM_PASS;
    BoolM       TestFailed     = false;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    FloatS rfLevel = 0.0;
    FloatS rfFreq  = 200MHz;

    StringS1D           Headers(2);

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    FloatS2D            pathGain(0, 0);  

    const char* testNames[6] = {"LPF1",
                                "BPF1",
                                "BPF2",
                                "BPF3",
                                "LPF2",
                                "BPF4"}; 
                            
    const char* Comment = "";

    Headers[0]  = "Freq [MHz]";

                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    StringS SynPartNumber, SynSerialNumber, SynRevision;

    RFDIAG.GetNighthawkSynBoardInfo(RF_BRICK_2, SynPartNumber, SynSerialNumber, SynRevision);

    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[msrPortNum];  

    const char* synth_paths[] = { "LPF_0.5GHz",
                                  "BPF_1.0GHz",
                                  "BPF_1.5GHz",
                                  "BPF_3.0GHz",
                                  "LPF_6.0GHz"//,
                                  //"BPF_3.8HGz"
                                  };
    StringS1D Synth_Path_Names(synth_paths);

    RFNHSynthPathS SynthSrcFilters[] = {                  //these are not the filter paths 
                                RF_SYNTH_SRC_FILT_LOW_PATH_THRU,      // We need independent control
                                RF_SYNTH_SRC_FILT_LOW_MID_PATH_THRU,      // of the filters
                                RF_SYNTH_SRC_FILT_MID_HI_PATH_THRU,
                                RF_SYNTH_SRC_FILT_HI_PATH_THRU,
                                RF_SYNTH_SRC_FILT_THRU_PATH_THRU,
                                
                                };

    StringS path = Globals::GetSavePath();
         
    RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, rfFreq);

    //GNUPlotSV           FilterPlot("SynthSRC-LO","");

    //FilterPlot.SetXLabel("Freq [MHz]");
    //FilterPlot.SetYLabel("Freq Response [dBm]");
    //FilterPlot.SetTitle("Synth SRC Paths");
    //FilterPlot.SetPersist();

    IntS                PlotSeriesNum;
    StringS MyString;

    //RF.Initialize();
    
    if (Debug){    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
    DLOG.Text("");
    }

    DLOG.Text("");
    IO.Print(IO.Stdout,"\nConnect RFNH4 to J9 of the Syntesizer under test\n");
    DLOG.Text("");
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST; 
    return testResult;}
    
    //IO.Scan (IO.Stdin,"%s", MyString);
    //DLOG.Text("");


    for(UnsignedS Synth_Path_Index = 0; Synth_Path_Index < Synth_Path_Names.GetSize(); ++Synth_Path_Index)
    //for(UnsignedS Synth_Path_Index = 0; Synth_Path_Index < 1; Synth_Path_Index++)
    {
        
        RFNHSynthPathS  SynthSrcFilter = SynthSrcFilters[Synth_Path_Index];
        StringS Synth_Path_Name = Synth_Path_Names[Synth_Path_Index];
        
//        RFDIAG.SetNighthawkSynthPath(nhBrick,SynthSrcFilter);// Are these the correct paths????
        
//        TIME.Wait(5msec); 

        FreqAndLimits = Globals::ReadSrcFile(freqFiles[Synth_Path_Index]);

        Headers[1] = Synth_Path_Names[Synth_Path_Index];

        pathGain.Resize(FreqAndLimits.GetSize(2), 2);
            
        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
        
        {
            FloatS SourceFrequency = FreqAndLimits[i][0];
                
            RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, SourceFrequency);
        
            TIME.Wait(10msec); 

            RFDIAG.SetNighthawkSynthPath(nhBrick,SynthSrcFilter);

#if 0        
            switch (Synth_Path_Index)

            {
            case 0: 
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xAABA);
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
                break;
            case 1: 
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xAEFA);
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
                break;
            case 2: 
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xAFEA);
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
                break;
            case 3: 
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xABAA);
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
                break;
            case 4: 
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xAAAF);
                RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
                break;
            //case 5:
            //    RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xAAAF);
            //    RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xA000);
            //    break;
            default: 
                break;
            }
#endif
            //if (SourceFrequency < 4.4GHz)
            //{
            //    RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xF000);
            //}
            //else
            //{
            //    RFDIAG.WriteNighthawkSynthReg(nhBrick, 0x3, 0xA000);
            //}
        
            TIME.Wait(10msec); 
        
            FloatM tempGain = MeasureCw(pinMsr, rfLevel, SourceFrequency); 

            pathGain[i][0] = SourceFrequency;
            pathGain[i][1] =  tempGain[SITE_1] ;    
        
            if (Plot){
        
                FResponseMag.Resize(i+1, tempGain[SITE_1]);
                FResponseFreq.Resize(i+1, SourceFrequency / 1e6);

                FResponse.Resize(2,i+1);
                FResponse[0] = FResponseFreq;
                FResponse[1] = FResponseMag;
                //PlotSeriesNum = FilterPlot.PlotXYSeries(PlotSeriesNum, FResponse, Synth_Path_Name);
                     
            }
            
            testResult |= DLOG.Value(pathGain[i][1], FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dBm", "RF Measure Power @ "+ CONV.FloatToString(SourceFrequency/1.0e6)+" MHz Path = "+Synth_Path_Names[Synth_Path_Index], UTL_VOID, TestFailed, UTL_VOID);     
        
        }//Freq Loop
        
        StringS fname = "SynthSourceLO_"+ SynSerialNumber +"_SRC_";
        StringS OutputFileName = path + fname + Synth_Path_Names[Synth_Path_Index]+ ".txt"; 
        WriteSVArray(pathGain,Headers, OutputFileName);
       
       
        TIME.Wait(0.0); 
        pathGain.Clear();

      
    } //Path Loop
    
    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS;   

    
    //FilterPlot.Close(); 

return(testResult);

}

TMResultM SetSynthLJC(IntS FreqIndexStep, BoolS Plot, FloatS DSAStepSize, BoolS Debug)

{

    TMResultM testResult = TM_PASS;
     BoolM       TestFailed     = false;
    StringS MyString;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    FloatS refClkFreq = 200MHz;
    FloatS refClkAtten  = 0;
    FloatS rfLevel = 13.0;

    StringS1D           Headers(2);

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    FloatS2D            pathGain(0, 0);  
    FloatS2D            RF_Reference_Level(0,0);
    
    FloatS power;
    FloatS1D powervalsAWG1;
    FloatS1D powervalsAWG2;
    FloatS2D	AwgIGain(0, 0);
    
    StringS path = Globals::GetSavePath();

    StringS SynPartNumber, SynSerialNumber, SynRevision;

    RFDIAG.GetNighthawkSynBoardInfo(RF_BRICK_2, SynPartNumber, SynSerialNumber, SynRevision);

    IntS msrPortNum = 1;
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[3];  

    const char* testNames[1] = {"LowJitterClk"}; 

    StringS1D LJCtestNames(testNames);
                            
    const char* Comment = "";

    Headers[0]  = "Freq [MHz]";

                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
     
    TIME.Wait(10ms);
    
    if (Debug){    
        DLOG.Text("");
        DLOG.Text("Make sure all these connections are made :\n");
        DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
        DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
        DLOG.Text("");
    }

    DLOG.Text("");
    IO.Print(IO.Stdout,"Connect J12 of the Synthesizer to the power meter and Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    DLOG.Text("");
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
    
    NhPowerMeter meter;     //create meter instance
         
    //Check to see if meter is there
    if(!meter.isConnected())
    {
        int returnval = system("xmessage -buttons OK Please connect power meter to USB port and press OK when ready\n");

        fprintf(stdout, "Waiting 30 seconds for power meter\n");
        TIME.Wait(30s);
        returnval = meter.OpenPowerMeter();
        if(returnval != METER_OK)
        {
            printf("Error: Power meter connection error!\n");
            //return(TM_FAIL);
        }
        meter.Init();
        if(!meter.isConnected())
        {
            printf("Error: Power meter  not found!\n");
            //return(TM_FAIL);
         }
    }    
   

    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    //AwgIGain.Resize(FreqAndLimits.GetSize(2),2);

    Headers[1] = LJCtestNames[0];
        
    RF_Reference_Level.Resize(FreqAndLimits.GetSize(2),2);
    FloatSL powerValues;
    for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
        
    {
        FloatS SourceFrequency = FreqAndLimits[i][0];

        RFDIAG.SetNighthawkSynthDutClk(nhBrick, SourceFrequency);
        RFDIAG.SetNighthawkSynthDutDsa(nhBrick, refClkAtten*4);   //Set DSA to 0 dbAtten
        TIME.Wait(50msec); 
        
        power = meter.MeasurePowerDbm(SourceFrequency, 0.0);
        
        powerValues.PushBack(power);
        
        RF_Reference_Level[i][0] = SourceFrequency;
        
        RF_Reference_Level[i][1] = power;
        
        testResult |= DLOG.Value( FloatS(power), FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]),  "dBm", "Spectrum Power @ : " +CONV.FloatToString(SourceFrequency/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);         
        TIME.Wait(50msec);

    }
        PLOT.Basic("Awg Bandwidth Test", "Freq Response", "Ichan" ,powerValues, PLOT.GetConfigLine()); 
        
        StringS fname = "Synth_LJC_"+ SynSerialNumber;
        StringS OutputFileName = (path + fname + ".txt"); 
        WriteSVArray(RF_Reference_Level,Headers, OutputFileName);

        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
            testResult= TM_PASS;   

return(testResult);

}


TMResultM SetSynthMeasure(IntS SinglePortNum, IntS FreqIndexStep, BoolS Debug) 

{

    TMResultM testResult = TM_PASS;
    BoolM       TestFailed     = false;

    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 0;    

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    FloatS rfLevel = -4.0;
    FloatS rfFreq  = 3.2GHz;

    StringS             gainPath;
    StringS1D           Headers(5);

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    FloatS2D            PathGain(0, 0);  

    //FloatS1D            gainA(0,0);

    FloatM              result;

    Headers[0] = "Freq [MHz]";
    Headers[1] = "MSR_1";
    Headers[2] = "MSR_2";
    Headers[3] = "MSR_3";
    Headers[4] = "MSR_4";

    const char*     synth_LO_outputs[4] = {"J11","J6","J5","J4"}; 
    StringS1D       Synth_LO_Outputs(synth_LO_outputs);


    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    
    StringS SynPartNumber, SynSerialNumber, SynRevision;

    RFDIAG.GetNighthawkSynBoardInfo(RF_BRICK_2, SynPartNumber, SynSerialNumber, SynRevision);
    
    StringS path = Globals::GetSavePath();
    StringS fname = "SynthMeasureLO_" + SynSerialNumber;

    StringS     TestTypeName = "SynthMeasLO_";

    const char* synth_meas_paths[] = { "LowFreqPath",
                                       "HighFreqPath"
                                        };
                                        
    StringS1D Synth_MeasPath_Names(synth_meas_paths);

     // Read Freq File
    StringS1D freqFiles, testNamesS1D(StringS1D(1,TestTypeName));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
      
    

   // gainA.Resize(FreqAndLimits.GetSize(2));
    PathGain.Resize(FreqAndLimits.GetSize(2), 5);  
     //PathGain.Resize(5, FreqAndLimits.GetSize(2));      
          
    IntS MeasPortNumStart = 1;
    IntS MeasPortNumStop = 4; 

    if(SinglePortNum)
    {
        cout << endl << "Single Synth MeasPort Source Mode, Measuring ONLY port " << SinglePortNum << endl;
        MeasPortNumStart = MeasPortNumStop = SinglePortNum;
    }
    else
        cout << "Measuring All Ports" << endl;
                
        
    // for(UnsignedS Synth_Path_Index = 0; Synth_Path_Index < Synth_MeasPath_Names.GetSize(); Synth_Path_Index++)
    //  {
        
              
    for (IntS MeasPort = MeasPortNumStart;MeasPort  <= MeasPortNumStop; ++MeasPort)     
    {
        StringS OperatorString = " Please Verify cables are connected properly \n When Complete, Hit Enter to Continue or\n Q to Quit";
        BoolS PrevQuit = false;

        // const StringS portNames[4] = {"RFNH1","RFNH2","RFNH3","RFNH4"};
        PinM pinMsr = portNames[MeasPort-1]; 

        RFDIAG.SetNighthawkSynthMsr(nhBrick, rfLevel, rfFreq);

        StringS MyString;
        
        if (Debug){    
            DLOG.Text("");
            DLOG.Text("Make sure all these connections are made :\n");
            DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
            DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
            DLOG.Text("");
        }
        

        DLOG.Text("");
        IO.Print(IO.Stdout,"Connect " + Synth_LO_Outputs[MeasPort-1] + " to " + pinMsr + " Hit Enter to continue\n");
        //IO.Scan (IO.Stdin,"%s", MyString);
        DLOG.Text("");   
        
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        testResult= TM_NOTEST;
        return testResult;}
        
        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
        
             {
                FloatS Source_Frequency = FreqAndLimits[i][0];
                StringS Synth_MeasPath_Name;
                
                if (Source_Frequency < 4.4GHz){
                    Synth_MeasPath_Name = Synth_MeasPath_Names[0];
                    }
                else
                    Synth_MeasPath_Name = Synth_MeasPath_Names[1];
                
                RFDIAG.SetNighthawkSynthMsr(nhBrick, rfLevel, Source_Frequency);
                TIME.Wait(10ms);
                FloatM MeasuredLevel = 1.0; 
                FloatS Measured_Power_Level = -200.0;
                
                MeasuredLevel = MeasureCw(pinMsr, rfLevel, Source_Frequency);                   
               
                Measured_Power_Level = MeasuredLevel[SITE_1];
                
                //FloatS Corrected_Measure = Measured_Power_Level;
                
               // FloatS Source_Gain = Corrected_Measure - FloatS(rfLevel);  //Reference Measure
                
                //gainA[i] = Source_Gain;   
                
                PathGain[i][0] = Source_Frequency;
                PathGain[i][MeasPort] =  Measured_Power_Level; 
                
                DatalogString = "LO Meas Gain [" + Synth_LO_Outputs[MeasPort-1] + "],  " + Synth_MeasPath_Name
                    + " @ " + (Source_Frequency/1e6).GetText() + "MHz";

                //DLOG.Value(Source_Gain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, UTL_VOID, TestFailed, TNum++);
               DLOG.Value(PathGain[i][MeasPort], FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, UTL_VOID, TestFailed, ++TNum);
               
               TIME.Wait(0.0);  
                    
            }//Freq Loop
                
       
            TIME.Wait(0.0);

        }// Port loop
        
        StringS OutputFileName = path + fname +"_Msr.txt";
        WriteSVArray(PathGain,Headers, OutputFileName);
       // DLOG.Text("Test On Port " + IFPort + " Saved");
        
        TIME.Wait(0.0); 
        
    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS;           

return(testResult);

}

TMResultM TestSyntREF()

{
    TMResultM testResult = TM_PASS;
    BoolM       TestFailed     = false;

    RFBrickS nhBrick; 
    nhBrick = RF_BRICK_2;


    FloatS rfLevel = 0.0;
    FloatS rfFreq  = 1073.741824MHz;
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
    IO.Print(IO.Stdout,"\nConnect RFNH4 to J7 of the Syntesizer under test. Hit Enter to continue\n");
    DLOG.Text("");
    
    std::string message;
    IntS Result1 = PromptUserForOk(message);
    if(!Result1){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}


    //IO.Scan (IO.Stdin,"%s", MyString);

    //Program 1074Mhz
    RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 1200MHz);

    FloatM result = MeasureCw("Slot216_RF_4", rfLevel, rfFreq);

    testResult |= DLOG.Value(result, -4 , 1,  "dB", "RF Measure Power ", UTL_VOID, TestFailed, UTL_VOID);
    
    IO.Print(IO.Stdout,"\nConnect RFNH4 to J8 of the Syntesizer under test. Hit Enter to continue\n");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);

    IntS Result2 = PromptUserForOk(message);
    if(!Result2){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
    
    //Program 1074Mhz
    RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, 1200MHz);

    result = MeasureCw("Slot216_RF_4", rfLevel, rfFreq);

    testResult |= DLOG.Value(result, -4 , 1,  "dB", "RF Measure Power ", UTL_VOID, TestFailed, UTL_VOID);

return(testResult);

}


TMResultM Synth_LJC_DSA(FloatS1D Freqs, UnsignedS DSAStepSize, BoolS Debug)
{
    TMResultM       testResult = TM_PASS;    
    BoolM           TestFailed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    StringS MyString;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }
        
    FloatS rfFreq  = 200MHz;
    FloatS refClkAtten  = 0;
    FloatS rfLevel = 13.0;

    StringS SynPartNumber, SynSerialNumber, SynRevision;


    RFDIAG.GetNighthawkSynBoardInfo(RF_BRICK_2, SynPartNumber, SynSerialNumber, SynRevision); 

    const char*     output_modes[] = {"J12"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {5, 6};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "LJC_DSA_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;
    
    UnsignedS DSA_Setting_Index;

    UnsignedS       GainSelect;
       
                   
    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[3];
    
    if (Debug){    
        DLOG.Text("");
        DLOG.Text("Make sure all these connections are made :\n");
        DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer under test\n");
        DLOG.Text("The Data and Power Cable is connected to the Synthesizer under test\n");
        DLOG.Text("");
    }

    DLOG.Text("");
    IO.Print(IO.Stdout,"Connect J12 of the Synthesizer to " + pinMsr + " Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    DLOG.Text("");
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}
                        
    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index) // 
            
    {
                                      
        FloatS SourceFrequency = Freqs[Freq_Index];
        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";
            
        RFDIAG.SetNighthawkSynthDutClk(nhBrick, SourceFrequency);
        RFDIAG.SetNighthawkSynthDutDsa(nhBrick, refClkAtten*4);   //Set DSA to 0 dbAtten
        TIME.Wait(50msec); 
        FloatM Measured_Power_Level = MeasureCw(pinMsr, rfLevel, SourceFrequency); 
        FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
                   
        DLOG.Text("");
        DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
        DLOG.Text("");
        
        FloatS previous = RF_Reference_Level;
    
        for (DSA_Setting_Index = 1; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); DSA_Setting_Index+=DSAStepSize )
                
        {   
            FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
            Data[0][DSA_Setting_Index] = DSA_Setting;
            
            //for(refClkAtten = 0.0; refClkAtten <=32.0; refClkAtten +=DSAStepSize)
            // {
            //FloatS Expected_Level = (RF_Reference_Level-refClkAtten);
            FloatS Expected_Level = (RF_Reference_Level-DSA_Setting);
            //DSA_Setting = (DSA_Setting *4);
                    
                   
            RFDIAG.SetNighthawkSynthDutDsa(nhBrick, (DSA_Setting *4));   

            TIME.Wait(50msec); 
            FloatM tempGain = MeasureCw(pinMsr, Expected_Level, SourceFrequency); 

            FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor
            DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;
            
             FloatS deltaz = previous -  tempGain[SITE_1];
             
             previous = tempGain[SITE_1];

            TestName = "LowJitterClk_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

            FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
            FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

            //testResult |= DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
            //Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
            testResult |= DLOG.Value(deltaz, 0.14, 0.5, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
            TIME.Wait(0.0);
                    
         } //DSA Loop
        
        TIME.Wait(50msec);      
     

        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
            testResult= TM_PASS;   
            
            StringS OutputFileName = Globals::GetSavePath()+ "LowJitterClk_DSA" + "_" + SynSerialNumber + ".txt";

        WriteSVArray(Data, Headers, OutputFileName);

        DLOG.Text("");
        DLOG.Text(" End of LJC DSA Tests ");
        DLOG.Text("Result: " + testResult.GetText() );
        DLOG.Text(""); 

    } //Freq Loop

    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS;   

return (testResult);

}

void SetAwgBBOutput(UnsignedS nhBox, FloatS BBFreq){  

   //nsignedS nhBox = 1;
  //FloatS BBFreq = 1MHz;
  
    RFBrickS nhBrick;
    
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        UnsignedS PortNumIndex = 0;
        UnsignedS DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        UnsignedS PortNumIndex = 4;
        UnsignedS DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
        
    
    FloatS VoltsOutI, VoltsOutQ;   
    SetAwgDcOutput(nhBox, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator    
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS awgFs = 200MHz;
    SetAwgNco(nhBox, BBFreq, awgFs, 1, false, IawgMemValue, QawgMemValue);
}

TMResultM MeasureDigBBoutput(UnsignedS nhBox, FloatS BBFreq, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    FloatM llim = -3.0;
    FloatM hlim =  3.0;
    FloatM freqLowLimit  = BBFreq - 1KHz;
    FloatM freqHighLimit = BBFreq + 1KHz;    
    UnsignedS numPointsComplex = numPoints*2;
    
    RFBrickS nhBrick;
   
    nhBrick = RF_BRICK_2;
    PinML digPins = "DIGNH5+DIGNH6+DIGNH7+DIGNH8";
    
    UnsignedS PortNumIndex = 4;
    UnsignedS DigNumIndex  = 4;
    UnsignedS MaxDigChan   = 4;
    UnsignedS MaxPortNum   = 4;
    
    DLOG.Text("Measure NH BB  Freq=" + CONV.FloatToString(BBFreq) + " "+ nhBrick); 
           
    StringS dlogString;
    StringS dlogBBTermString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);  
    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS   measDigPowerComplex;
   
    //NH_BB_GND,
    //NH_BB_DUT,
    //NH_BB_INTERNAL  
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, Fs, numPoints, numUtpAvgs, numDecRatio);
    TIME.Wait(10ms);
   
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex); 
    //RFDIAG.DumpNighthawkDigConnections(nhBrick);
    DLOG.Text(" ");
 
    if(NcoFreq==0.0){
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, true);
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){          
            DigData[DigChan]/=digForwardGain[DigChan];
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, BBFreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
        
            dlogString = "DIG Power " + dlogBBTermString + CONV.FloatToString(BBFreq) + " " + "Fs " + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            dlogString = "DIG Freq  " + dlogBBTermString + CONV.FloatToString(BBFreq) + " " + "Fs " + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
        }
    }
               
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, true);  
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){ 
            DigDataComplex[DigChan]/=digForwardGain[DigChan];        
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, BBFreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 1);
    
            dlogString = "LB AWG to DIG Power "+ dlogBBTermString  + CONV.FloatToString(BBFreq) +" DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
        }                  
    }
    
    return TestResult;
}

TMResultS TestSourcePaths(FloatS LO_Level, BoolS Debug, BoolS QuickMode)

{
    
    const char*     Source_inputs[4] = {"J5","J10"}; 
    StringS1D       Source_Inputs(Source_inputs);

    StringS         NH_LO_Input = "J4";


    //This test will measure levels from NH Source 
    // The Lo will be provide by the External SIg Gen
    // The output is connected to the calibrated NH Box

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    FloatS                  MaxLOLevel = 4.0; //What  is the max LO Drive?
    BoolS                   LOLowFreq;
    FloatS                  set_Dsa;
    StringS1D               Headers(6); 

    FloatM                  tempGain, lowlim, highlim;
    FloatS                  srcLevel, expectedLevel;
    FloatM                  result1;

    double                  testFreq[1];   
    char                    tStr[200];
    int                     scalarVector;
    UnsignedS               TNum = 0;
    UnsignedS               NumFreqs = 0;
    UnsignedS               SRC_1_DSA ;
    UnsignedS               SRC_2_DSA ;
    PinM                    LOPort, IFInput, InputJ7;
    PinML                   rfSrcPins;


    const StringS portNames[4] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4"};
    PinM pinMsr = portNames[0];

    if(Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the Source under test\n");
    DLOG.Text("Switch 1 and Switch 2 are in the UP position\n");
    DLOG.Text("Switch 3 is in 1 position\n");
    //DLOG.Text("J14 of the FEM test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("Connect Signal Generator to Port 1\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
     std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    }
    
    IntS PortNumStart = 1;
    IntS PortNumStop = 1; 

    IntS FreqIndexStep = 1;

    if (QuickMode)
    {
        FreqIndexStep = 10;
        cout << endl << "QUICK MODE ENABLED, Using reduced list of frequencies" << endl;
        DLOG.Text("");
    }

    FloatS2D            FResponse(2,0,0.0);
    FloatS1D            FResponseFreq(1);
    FloatS1D            FResponseMag(1);
    FloatS2D            IF_ConvGain; 
    FloatS2D            pathGain(0, 0);

    const char* testNames[5] = {"SRC_PATH_THRU_THRU",
                                "SRC_PATH_GAIN_THRU",
                                "SRC_PATH_THRU_GAIN",
                                "SRC_PATH_GAIN_GAIN",
                                "SRC_PATH_ISOLATION"
                                };
                        
    StringS1D Source_Path_Names(testNames);                       
                    

    const char* Comment = "";

    Headers[0]  = "Freq [MHz]";

    StringS     TestTypeName = "NHSourceConversionGain_";
                        
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision);

    StringS path = Globals::GetSavePath();
    StringS fname = "NHSourceConversionGain_" + SrcSerialNumber + "_Port";

    FloatS2D convGain(0, 0);

    enum SOURCE_GAIN_PATH { SRC_PATH_THRU_THRU = 0, 
                            SRC_PATH_GAIN_THRU, 
                            SRC_PATH_THRU_GAIN, 
                            SRC_PATH_GAIN_GAIN, 
                            SRC_PATH_ISOLATION
                          };

    for (int SrcMode = 0; SrcMode  < 5; ++SrcMode)
        Headers[SrcMode+1] = testNamesS1D[SrcMode];
        
        //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    //Generator_Set_Level(GpibAddr, srcLevel);

    if(!SYS.TesterSimulated()){
        Generator_Set_RF_State(GpibAddr, true);  //initialize SMIQ
        Generator_Set_Ref(GpibAddr, false);

    if (LO_Level <= MaxLOLevel){
        srcLevel = LO_Level;
        Generator_Set_Level(GpibAddr, LO_Level); }  
    else{
        cout << " ****WARNING LO Level > Maximum***" << endl;
        cout << "     Setting LO Level to " << MaxLOLevel << "dBm" << endl;
        Generator_Set_Level(GpibAddr, MaxLOLevel);}
    }


    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1,200mV, VoltsOutI, VoltsOutQ);                   
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_Q_FILTER_BYPASS);

    for (IntS SrcPort_Index = PortNumStart; SrcPort_Index <= PortNumStop; ++SrcPort_Index)  

    {

        StringS OperatorString = " Please Verify cables are connected properly \n When Complete, Hit Enter to Continue or\n Q to Quit";
        BoolS PrevQuit = false;
        
        StringS SourcePort = Source_inputs[SrcPort_Index - 1];
        IntS DutTestPort = (SrcPort_Index + 4);
        

        for (int GainLoop = 0; GainLoop < 4; ++GainLoop)    //took out isolation

        {        
            
            FreqAndLimits = Globals::ReadSrcFile(freqFiles[GainLoop]);
            convGain.Resize(6, FreqAndLimits.GetSize(2));

            DLOG.Text("Measuring Conversion Gain of " + testNamesS1D[GainLoop] + " Path J3 ");

            TNum = TESTNUM_NH_MEAS_CONV_GAIN + (SrcPort_Index * (TESTNUM_BASE_INCREMENT * 10))
             + (GainLoop * TESTNUM_BASE_INCREMENT);
            
            TIME.Wait(0.0);
        

        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)

        {
            FloatS SourceFrequency = FreqAndLimits[i][0];
            FloatS Source_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
            FloatS LO_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");

            switch(GainLoop)

            {
            case 0: 
            { 
                SRC_1_DSA = 80;
                SRC_2_DSA = 0;
                expectedLevel = srcLevel - 40;
                RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_THRU_THRU);
                break;
            }
            case 1: 
            { 
                SRC_1_DSA = 80;
                SRC_2_DSA = 0;
                expectedLevel = srcLevel -20;
                RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_GAIN_THRU);
                break;
            }
            case 2: 
            { 
                SRC_1_DSA = 80;
                SRC_2_DSA = 0;
                expectedLevel = srcLevel -20;
                if(SourceFrequency > 4.4GHz)
                {
                    RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_THRU_GAIN_HF);             
                }
                else
                {         
                    RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_THRU_GAIN_LF);
                }
                break; 
            }
            case 3: 
            { 
                SRC_1_DSA = 80;
                SRC_2_DSA = 0;
                expectedLevel = srcLevel;
                if(SourceFrequency > 4.4GHz)
                {
                    RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_GAIN_GAIN_HF);     
                    
                }
                else
                {
                    RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_GAIN_GAIN_LF);
                }
                break;
            }
            case 4:
                RFDIAG.SetNighthawkSrcPath(nhBrick,  SRC_ISOL);
                expectedLevel = srcLevel;
                break;
            default: break;
           }

            //Ser Source Dsa1 to 20dBm and Dsa2 to 0
            RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1, SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2, SRC_2_DSA);

            Generator_Set_Freq(GpibAddr, SourceFrequency);
                    
            RFDIAG.SetNighthawkSynthSrc(nhBrick, srcLevel, SourceFrequency);

            TIME.Wait(50msec); 

            result1 = MeasureCw(pinMsr, expectedLevel, SourceFrequency); 

            tempGain =  (result1)- (srcLevel);
            convGain[GainLoop+1][i]= tempGain[SITE_1];
            if (GainLoop+1 == 1)
            convGain[0][i] = SourceFrequency / 1e6;

            if(SOURCE_DEBUG_LEVEL)

            {
                //DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                //DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                //DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                //DLOG.Text("       Measured_Power_Level(@ IF_1) = " + FloatS(result1).GetText());
                //DLOG.Text("                       LO_CalFactor = " + LO_CalFactor.GetText());
               // DLOG.Text("                 Generator_LO_Level = " + Generator_LO_Level.GetText());
            }


            DatalogString = "Gain RF [" + SourcePort + "],  " + testNamesS1D[GainLoop]
            + " @ RF Freq " + (SourceFrequency/1e6).GetText() + "MHz"; // +" Raw meas =  " +result1 ;

            DLOG.Value(tempGain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

            TIME.Wait(0.0);  
           
        } //freq loop
            
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(0.0);  
    }  //Gain Loop

        StringS OutputFileName = path + fname + ".txt";
        WriteSVArray(convGain,Headers, OutputFileName);
        DLOG.Text("Test On Port J3 Saved");
        //DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        TIME.Wait(0.0);  

}  //PathLoop

    Generator_Set_RF_State(GpibAddr, false);
       
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Front End Conversion Gain Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");

    
return TestResult;

}

TMResultM SourceDsa111Test(FloatS1D Freqs)

{

    TMResultM   testResult     = TM_PASS;
    BoolM       TestFailed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;


    FloatS rfLevel  = 0;
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    FloatS DSA_STEP;
    
    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }


    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;

    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_2, SrcPartNumber, SrcSerialNumber, SrcRevision); 

    const char*     output_modes[] = {"J3"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {1, 2};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_1_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
    
    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    const StringS portNames[4] = {"RFNH1","RFNH2","RFNH3","RFNH4"};
    PinM pinMsr = portNames[msrPortNum-3];  


    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(1, 200mV, VoltsOutI, VoltsOutQ);

    //connect AWG to BB
    RFDIAG.SetNighthawkAwgPath(RF_BRICK_1, OUTPUT_TO_BB);

    //Set Source Filter
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(RF_BRICK_1, RF_Q_FILTER_BYPASS);

    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index) // 

    {
                          
        FloatS SourceFrequency = Freqs[Freq_Index];

        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";

        Generator_Set_Freq(GpibAddr, SourceFrequency);
        
        RFDIAG.SetNighthawkSynthSrc(nhBrick, rfLevel, SourceFrequency);

        //Set Source Path
        if(Freqs<5GHz)
        {
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_GAIN_LF); //<5GHz  
            Src_SRC_1_DSA = 0; 
            Src_SRC_2_DSA = 48; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA);
        }
        else
        { 
            RFDIAG.SetNighthawkSrcPath(RF_BRICK_2, SRC_THRU_GAIN_HF); //5-6GHz
            Src_SRC_1_DSA = 0;
            Src_SRC_2_DSA = 48; 
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Src_SRC_1_DSA);
            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Src_SRC_2_DSA);
        }

        FloatM Measured_Power_Level = MeasureCw(pinMsr, rfLevel, SourceFrequency); 
        FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
        DLOG.Text("");
        DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
        DLOG.Text("");

        UnsignedS DSA_Setting_Index = 0;

        for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
        
        {
        
            FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
            Data[0][DSA_Setting_Index] = DSA_Setting;

            FloatS Expected_Level = (RF_Reference_Level-DSA_Setting / 4);

            RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , DSA_Setting);

            TIME.Wait(50msec); 

            //FloatM tempGain = 0;

            FloatM tempGain = MeasureCw(pinMsr, Expected_Level, SourceFrequency); 
                    
            FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor

            DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

            TestName = "SRC_1_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

            FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
            FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

            testResult |= DLOG.Value(DSA_Delta_dB,  LLIM,  HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
            Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
            TIME.Wait(0.0);
        }

            TIME.Wait(50msec);      


            if (TestFailed == true)
            testResult= TM_FAIL;    
            else
            testResult= TM_PASS;   

            StringS OutputFileName = Globals::GetSavePath()+ "SRC_1_DSA" + "_" + SrcSerialNumber + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

            DLOG.Text("");
            DLOG.Text(" End of SRC_1_DSA ");
            DLOG.Text("Result: " + testResult.GetText() );
            DLOG.Text(""); 

    } //Freq Loop

return testResult;

}


TMResultM CalibrateDigitizerBBPath(const unsigned &channel, const DIG_CAL_PATH &path, const DIG_TERM &termination)
{
    TMResultM   testResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS baseName = "DIG CAL: BB Chan "+CONV.UnsignedToString(UnsignedS(channel))+" :Path " +PathToString(path)+":Term "+TermToString(termination)+": ";
    
    
    unsigned nonZeroBasedChannel = channel+4;
    FloatS voltHigh, voltLow, voltNullMeas;
    FloatS voltMeterHigh, voltMeterLow;
    FloatS gainValue, offsetValue;
    FloatS gainCodePerVolt, offsetCode;
    unsigned offsetNullCode;
        
    RFNHDigBBGainS gain = PathToGain(path);;
    RFNHDigBBImpedanceS impedance = TermToImpedance(termination);
    
    //Setup codes for V+ and V-
    unsigned zeroCode  = 32767;
    unsigned deltaCode = 2048;   //4096;
    if(path == PATH_16)
        deltaCode/=16;
    if(path == PATH_4)
        deltaCode/=4;
        
        
    //Offset DAC Calibration
    RFDIAG.ConnectNighthawkDigCalBBOffset(gain, impedance, nonZeroBasedChannel);
    //RFDIAG.ConnectNighthawkDigIF(nonZeroBasedChannel);
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, channel, zeroCode+deltaCode);TIME.Wait(10ms);
    voltHigh = MeasureDcWithDig(nonZeroBasedChannel);
  
    
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, channel, zeroCode-deltaCode);TIME.Wait(10ms);
    voltLow = MeasureDcWithDig(nonZeroBasedChannel);
    
    gainValue   =  (voltHigh-voltLow)/(deltaCode*2)*65536/8.192; 
    offsetValue =  (gainValue*(deltaCode)*8.192/65536 - voltHigh)/gainValue; 
    
    gainCodePerVolt = (deltaCode*2)/(voltHigh-voltLow);    //Codes/Volt
    offsetCode= (deltaCode) - ( voltHigh * gainCodePerVolt); //Code
    offsetNullCode = MATH.Round(offsetCode);
    //printf("OffsetV = %f    %f\n", offsetCode.GetScalarValue(), MATH.Round(offsetCode).GetScalarValue());
    
    //calfactors.oDacGain = gainValue;
    //calfactors.oDacIntercept = offsetValue;
    //calfactors.oDacGainCodePerVolt = gainCodePerVolt;
    //calfactors.oDacNullCode = zeroCode+offsetNullCode;
 
     
    //Check DC Null
   // RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+((int)(offsetValue/8.192*65536)));TIME.Wait(10ms);
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, channel, zeroCode+offsetNullCode);TIME.Wait(10ms);
    voltNullMeas = MeasureDcWithDig(nonZeroBasedChannel);
//    DEBUGGIN printf("Offset Cal --> Channel %u      Path %u     Load = %u   Vhigh = %f  Vlow = %f  Gain = %f   Offset = %f     NullCheck = %f ", nonZeroBasedChannel, path, termination, voltHigh.GetScalarValue(), voltLow.GetScalarValue(), gainValue.GetScalarValue(), offsetValue.GetScalarValue(), voltNullMeas.GetScalarValue());
   
    
     //Measure Path Gains
     FloatS pathGain;
     FloatS pathOffset;
     RFDIAG.ConnectNighthawkDigCalBBGain(gain , nonZeroBasedChannel);
    
     if(termination != TERM_50OHM)
        RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,  0x017,0x0AA);
     else
     {  
        RFDIAG.WriteNighthawkDigReg(RF_BRICK_2, 0x017, 0x0FF);  //Set the 50OHM term. 
        //For the 50Ohm case, the termination loads down the DAC and the voltage measured is not what is expected ideally. 
        //To compensate for this we will force a connection to the DUT site and measure the voltage with the meter. 
       
     }
     RFDIAG.WriteNighthawkDigReg(RF_BRICK_2, 0x016, 0x0FF); //Force connection to the outside world for DMM measure

     unsigned calDacChannel = 2; //This is zero based
     if((channel - 1) & 0x2)
        calDacChannel = 1; //Also zero based
     unsigned nonZeroBasedCalDacChannel = calDacChannel+1; 
     
    //for(unsigned i = 1;i<=20;i++)
    //{
     
         RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, channel, zeroCode+offsetNullCode);  //Redundant, done above in the null check
         RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, channel, zeroCode+((int)(offsetValue/8.192*65536)));   
         RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, nonZeroBasedCalDacChannel, zeroCode+deltaCode); TIME.Wait(1ms);
         voltHigh = MeasureDcWithDig(nonZeroBasedChannel);
         voltMeterHigh = hpDmm.MeasureV(5);
         
         RFDIAG.SetNighthawkDigCalDac(RF_BRICK_2, DIG_2704_DAC, nonZeroBasedCalDacChannel, zeroCode-deltaCode); TIME.Wait(1ms);
         voltLow = MeasureDcWithDig(nonZeroBasedChannel);
         voltMeterLow = hpDmm.MeasureV(5);
         
         printf("\n");
         //printf("voltHigh = %f  voltMeterHigh = %f  voltLow = %f   voltMeterLow = %f", voltHigh.GetScalarValue(), voltMeterHigh.GetScalarValue(), voltLow.GetScalarValue(), voltMeterLow.GetScalarValue());  
         printf("\n");
     //}
     
    // if(termination != TERM_50OHM)
    //    pathGain = (voltHigh-voltLow)/(deltaCode*2)*65536/8.192;
    // else
     pathGain = (voltHigh-voltLow)/(voltMeterHigh-voltMeterLow);
               
               // Dig_Cald_Offset_Calc[bbGainPath][DigChan] = (BBGain_G2[bbGainPath][DigChan]*4096/65536*8.192 - BBv1[DigChan])/BBGain_G2[bbGainPath][DigChan];
          
     //calfactors.pathGain = pathGain;
     
    
        
     //DEBUGGIN printf(" Path Cal --> Vhi = %f   Vlo = %f PathGain = %f\n", voltHigh.GetScalarValue(), voltLow.GetScalarValue(), pathGain.GetScalarValue()); 
 
     DigBBLimits limz = GetDigBBLimits(path);
     
     testResult |= DLOG.Value(FloatS( ((int)(offsetValue/8.192*65536))), -800.0, +800.0,  UTL_VOID, baseName+"Offset DAC NullCode", UTL_VOID, TestFailed, UTL_VOID); 
     //testResult |= DLOG.Value(FloatS( ((int)(offsetValue/8.192*65536))), -800.0, +800.0,  "code", baseName + "Offset DAC NullCode", "FAIL");  
     testResult |= DLOG.Value(gainValue,limz.bbOffsetGainLlim, limz.bbOffsetGainHlim,  UTL_VOID, baseName+"Offset DAC Gain", UTL_VOID, TestFailed, UTL_VOID); 
     //testResult |= DLOG.Value(gainValue, limz.bbOffsetGainLlim , limz.bbOffsetGainHlim,  "V/V", baseName + "Offset DAC Gain", "FAIL");  
     testResult |= DLOG.Value(offsetValue, limz.bbOffsetOffsetLlim , limz.bbOffsetOffsetHlim,  UTL_VOID, baseName+"Offset DAC Offset", UTL_VOID, TestFailed, UTL_VOID); 
     //testResult |= DLOG.Value(offsetValue, limz.bbOffsetOffsetLlim , limz.bbOffsetOffsetHlim,  "V", baseName + "Offset DAC Offset", "FAIL");  
     testResult |= DLOG.Value(voltNullMeas, limz.bbOffsetCheckLlim , limz.bbOffsetCheckHlim,  UTL_VOID, baseName+"Offset DAC Null Check", UTL_VOID, TestFailed, UTL_VOID); 
     //testResult |= DLOG.Value(voltNullMeas, limz.bbOffsetCheckLlim , limz.bbOffsetCheckHlim,  "mV", baseName + "Offset DAC Null Check", "FAIL");  
     testResult |= DLOG.Value(pathGain, limz.bbPathGainLlim , limz.bbPathGainHlim,  UTL_VOID, baseName+"Path Gain", UTL_VOID, TestFailed, UTL_VOID); 
     //testResult |= DLOG.Value(pathGain, limz.bbPathGainLlim , limz.bbPathGainHlim,  "V/V", baseName + "Path Gain", "FAIL");  
   
 

    return(testResult);
}

 
TMResultM CalibrateDigitizerBB()
{
    TMResultM   testResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    unsigned startChannel = 1; 
    unsigned stopChannel = 4; 
    
    hpDmm.InitMeter();
    
    DSP.Initialize("Slot217_DIG_1");
    
    //RFNH.DIG.Initialize();
    for(unsigned DigChannel = startChannel;DigChannel<=stopChannel;DigChannel++)
    {
        //DEBUGGIN printf("\n");
        std::string message = "Please connect DMM to Digitizer Channel "+(std::string)CONV.UnsignedToString(DigChannel);
        //int returnval = system("xmessage -buttons OK PPlease connect DMM to Digitizer Channel" + CONV.UnsignedToString(DigChannel) );
        IntS Result = PromptUserForOk(message);
        if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        testResult= TM_NOTEST;
        return testResult;}
        if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        testResult= TM_NOTEST;
        return testResult;}

        
        
        for(unsigned path = (unsigned)PATH_16;path<PATH_END;path++)
        {
        
            //unsigned path = (unsigned)PATH_1P55;
            //DigBBCalfactors calf;
            
            testResult |= CalibrateDigitizerBBPath(DigChannel, (DIG_CAL_PATH)path, TERM_HIZ);
            //newCaltable.Digitizer.SetBBCalfactor(DigChannel, path,TERM_HIZ, calf);
            
            testResult |= CalibrateDigitizerBBPath(DigChannel, (DIG_CAL_PATH)path, TERM_50OHM);
            //newCaltable.Digitizer.SetBBCalfactor(DigChannel, path,TERM_50OHM, calf);
           
            
            //DigBBCalfactors checkCalf;
            //newCaltable.Digitizer.GetBBCalfactor(DigChannel, path, TERM_50OHM, checkCalf);
            
            //DEBUGGIN{
            //printf("%f  %f\n", checkCalf.oDacGain, calf.oDacGain);
            //printf("%f  %f\n", checkCalf.oDacIntercept, calf.oDacIntercept);
            //printf("%f  %f\n", checkCalf.oDacGainCodePerVolt, calf.oDacGainCodePerVolt);
            //printf("%f  %f\n", checkCalf.oDacNullCode, calf.oDacNullCode);
            //printf("%f  %f\n", checkCalf.pathGain, calf.pathGain);
            //}
 
        }
    } 

    return(testResult);

}



DigBBLimits GetDigBBLimits(const DIG_CAL_PATH &path)

{
    DigBBLimits limitz;
    if(path == PATH_16)
    {
        limitz.bbOffsetGainHlim = 17.5+1.0;
        limitz.bbOffsetGainLlim = 17.5-1.0;
        limitz.bbOffsetOffsetHlim =  0.01;
        limitz.bbOffsetOffsetLlim = -0.01;
        limitz.bbOffsetCheckHlim = 3mV;
        limitz.bbOffsetCheckLlim = -3mV;
        limitz.bbPathGainHlim = 14.0+1.5;
        limitz.bbPathGainLlim = 14.0-1.5;
    
        return(limitz);
    }
    if(path == PATH_4)
    {
        limitz.bbOffsetGainHlim = 3.5+1.0;
        limitz.bbOffsetGainLlim = 3.5-1.0;
        limitz.bbOffsetOffsetHlim =  0.03;
        limitz.bbOffsetOffsetLlim = -0.03;
        limitz.bbOffsetCheckHlim = 1mV;
        limitz.bbOffsetCheckLlim = -1mV;
        limitz.bbPathGainHlim = 3.5+0.5;
        limitz.bbPathGainLlim = 3.5-0.5;
        return(limitz);
    }
    
    limitz.bbOffsetGainHlim = 0.65+0.1;
    limitz.bbOffsetGainLlim = 0.65-0.1;
    limitz.bbOffsetOffsetHlim =  0.1;
    limitz.bbOffsetOffsetLlim = -0.1;
    limitz.bbOffsetCheckHlim = 1mV;
    limitz.bbOffsetCheckLlim = -1mV;
    limitz.bbPathGainHlim = 1.4+0.1;
    limitz.bbPathGainLlim = 1.4-0.1;


    return(limitz);
}
 RFNHDigBBGainS PathToGain(const DIG_CAL_PATH &path)
 {  
    if(path == PATH_16)
        return(NH_BB_GAIN_16);
    if(path == PATH_4)
        return(NH_BB_GAIN_4);
       
    return(NH_BB_GAIN_1P55);
 }
 
 StringS PathToString(const DIG_CAL_PATH &path)
 {
    if(path == PATH_16)
        return("x16 ");
    if(path == PATH_4)
        return("x4 ");
    return("x1.55 ");
 
 }
 RFNHDigBBImpedanceS TermToImpedance(const DIG_TERM &termination)
 {
    if(termination == TERM_HIZ)
        return(NH_BB_HIZ);
        
    return(NH_BB_LOZ);
 
 
}
StringS TermToString(const DIG_TERM &termination)
{
    if(termination == TERM_HIZ)
        return("HI-Z ");
    return("50 Ohm ");

}
FloatS MeasureDcWithDig(const unsigned &nonZeroBasedChannel)
{
    FloatS      Fs          = 102.4MHz;
    UnsignedS   numPoints   = 1024*64;
		FloatS      ResBW       = Fs/numPoints;
  
    FloatS1D dataArray(numPoints);
    double *dataStart, *dataEnd;
    dataArray.GetPointers(dataStart, dataEnd);
    RFDIAG.SetNighthawkDigSampleRate(RF_BRICK_2, Fs);
    RFDIAG.StartNighthawkDig(RF_BRICK_2,0, (unsigned)numPoints, 1);
    TIME.Wait(1/ResBW);
    TIME.Wait(1/ResBW);
    RFDIAG.ReadNighthawkWaveform(nonZeroBasedChannel,0, dataStart, numPoints, 1);

    return(MATH.Average(dataArray));
}

TMResultM NightHawkDigCalTest()
{
            
                TMResultM   testResult     = TM_PASS;
                BoolM       TestFailed     = false;
            
            testResult |=CalibrateDigitizerBB();
        
    return(testResult);
}

TMResultM FEM_Src_DSA3Test(FloatS1D Freqs, FloatS portNumber)

{

    TMResultM testResult = TM_PASS;
    BoolM     TestFailed = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS rfLevel = 0.0;
    UnsignedS RCV_SRC_3_DSA;
    FloatS DSA_STEP;
    IntS testPort ;

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    const char*     output_modes[] = {"J3"};
    StringS1D       Output_Modes(output_modes);

    const char*     FEM_src_inputs[4] = {"J3","J5","J10","J13"}; 
    StringS1D       FEM_src_ins(FEM_src_inputs);

    const char*     FEM_outputs[4] = {"J4","J4","J11","J14"}; 
    StringS1D       FEM_outs(FEM_outputs);
                    

    const unsigned  dsa_nums[] = {1};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_3_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);

    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
              
    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};

    //PinM pinMsr = portNames[3]; 

    FloatS ExpectedLevel;

    //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, rfLevel);
    
    
    //DLOG.Text("");
    //DLOG.Text("Make sure all these connections are made :\n");
    //DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    //DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
    //DLOG.Text("Switch 3 is in 2 position\n");
    //DLOG.Text("That SMIQ is connected to Port 2\n");
    //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
    //DLOG.Text("J3 of the Source test fixture is terminated with 50 Ohm \n");
    //DLOG.Text(""); 

    for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 

    {
                          
        FloatS SourceFrequency = Freqs[Freq_Index];

        DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

        Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";

        Generator_Set_Freq(GpibAddr, SourceFrequency);  

        UnsignedS DSA_Setting_Index = 0;
            
        //for (FloatS portNumber = 5; portNumber < 9; portNumber+=1) 

          //  {
            
            testPort = int(8 - portNumber); //Port 1 of the receiver is actually wired to RFNH4
            PinM pinMsr = portNames[testPort]; //Port 1 of the receiver is actually wired to RFNH4
            
            StringS MyString;
            DLOG.Text("");
            IO.Print(IO.Stdout,"Connect LB1 to " + FEM_src_ins[portNumber-5]  + "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            //std::string message;
            //IntS Result = PromptUserForOk(message);
            //if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            //testResult= TM_NOTEST;
            //return testResult;}
            
            

            ExpectedLevel = SetRcvSrcPathTest(portNumber, RCV_SRC_3_DSA, rfLevel, RCV_SRC);

            FloatM Measured_Power_Level = MeasureCw(pinMsr, ExpectedLevel, SourceFrequency); 
            
            FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
            DLOG.Text("");
            DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
            DLOG.Text("");

            for (DSA_Setting_Index = 0; DSA_Setting_Index < DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index) {

                FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
                
                Data[0][DSA_Setting_Index] = DSA_Setting;
                
                ExpectedLevel = SetRcvSrcPathTest(portNumber, DSA_Setting * 4, rfLevel, RCV_SRC);

                FloatM tempGain = MeasureCw(pinMsr, ExpectedLevel, SourceFrequency); 
                        
                FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor

                DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                TestName = "Port " + (portNumber - 4).GetText() + " SRC_3_DSA Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

                FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                
                FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                testResult |= DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
                
                Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value

            }//DSA Loop
            
            
        StringS OutputFileName = Globals::GetSavePath()+ "FEMSRC_3_DSA_" +(portNumber -4)+ "_" + RecvSerialNumber + ".txt";

        WriteSVArray(Data, Headers, OutputFileName);
            
        //}//Port Loop  

        TIME.Wait(50msec);     

        DLOG.Text("");
        DLOG.Text(" End of SRC_3_DSA ");
        DLOG.Text("Result: " + testResult.GetText() );
        DLOG.Text(""); 

    } //Freq Loop
    
        if (TestFailed == true)
            testResult= TM_FAIL;    
        else
            testResult= TM_PASS;   

        return testResult;
     //Generator_Set_RF_State(GpibAddr, false);

}
