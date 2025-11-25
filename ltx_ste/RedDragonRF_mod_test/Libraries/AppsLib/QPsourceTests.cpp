#include <UnisonDiag.h>
#include "RF32.h"
#include "DiagCommonSupport.h"
#include <iostream>
#include <iomanip>
using namespace std;
//This test will source a -20dBm level from the RF32 test rack over frequency to determine the path gain. 
// For both A & B inputs. The DSA's are defaulted to no Attenuation.

#define QP_SOURCE_DEBUG_LEVEL 0

const char*     qp_source_outputs[4] = {"J1","J4","J2","J3"};
StringS1D       QP_Source_Outputs(qp_source_outputs);


TMResultS QPSourceTests( FloatS dsa_in, BoolS Gain, BoolS Bypass, FloatS dsa_out, BoolS Debug,IntS SinglePortNum, BoolS NoFixtureCal)
{
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 0;

    StringS             gainPath;
    StringS1D           Headers(5);
    UnsignedS           Brick, Module, Slot;

    float               result , result1, result2, srcLevel, expectedMeas;    
    bool			            gain, gain_on, gain_off;
    char			            tStr[200];
    int				            tNum;

    PinM                InputJ7, InputJ8;
    PinML               rfSrcPort;
    
    PinML               rfMeasPort;
    StringS             NewPAString ="30";
    
    rfSrcPort = Globals::GetTesterPortPins("J7,J8");
    rfMeasPort = Globals::GetTesterPortPins("J1,J4,J2,J3");

    const char* qp_source_inputs[2] = {
        "J7",
        "J8"	};
    StringS1D QP_Source_Inputs(qp_source_inputs);

    const char* Comment = "";

    Headers[0] = "Freq [MHz]";
    Headers[1] = "Port 1";
    Headers[2] = "Port 2";
    Headers[3] = "Port 3";
    Headers[4] = "Port 4";

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();
    StringS ModuleVariantNum = Globals::GetBoardVer();
    FloatS Variation = CONV.StringToFloat(ModuleVariantNum);
    
  

	if (Debug)
        cout << RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_PA_I) << endl;

    FloatS1D gainA(0,0);

    //Source a signal at J7 input. 
    // The paths tested will be thru the NBB400 -> PA and out the coupler at J1,2,3,4 

    RFPortSrcModeS SrcInputModes[2] =  {RF_PORT_SRC_MODE_A, RF_PORT_SRC_MODE_B};

    FloatS2D	PathGain(0, 0);

    //FloatS1D	Freqs(numFreqs,0.0);

    tNum = 0;

	if (Variation >= 30.0){
  //  if (ModuleVariantNum == NewPAString){
        srcLevel = -30.0 ; } 
    else{
        srcLevel = -20.0 ; }

   
    gain_on = Gain;
    gain_off = Bypass;

    StringS     TestTypeName = "QPSource_";

    const char* gain_mode_names[] = { "Amp_On",
                                     "Amp_Off" };
    StringS1D   Gain_Mode_Names(gain_mode_names);

    StringS1D   LimitsFileNames(Gain_Mode_Names.GetSize(), TestTypeName);
    LimitsFileNames += Gain_Mode_Names;

    StringS1D freqFiles, testNamesS1D(LimitsFileNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    while(true)
    {
        if (gain_on)
        {
            gain_on = false;
            gainPath = "Amp_On";
            gain = true;

            cout << "\nPre-Amp ON Source Test\n" << endl;

            FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);           
        }
        else if (gain_off)
        {
            tNum = 0;

            gain_off = false;
            gainPath = "Amp_Off";
            gain = false;

            cout << "\nPre-Amp OFF Source Test\n" << endl;
            FreqAndLimits = Globals::ReadSrcFile(freqFiles[1]);
            
        }
        else
            break;

        FloatS NumFreqs = FreqAndLimits.GetSize(2);

		    // Test Reset Port
        RFDIAG.ResetPort(Brick, Module);

        gainA.Resize(FreqAndLimits.GetSize(2));
        PathGain.Resize(5, FreqAndLimits.GetSize(2));  
        
    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 

    
    if(SinglePortNum)
    {
        cout << endl << "Single Port Source Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = PortNumStop = SinglePortNum;
    }
    else
        cout << "Measuring All Ports" << endl;
        //PathGain[0] = FreqAndLimits[0];
        
        for (IntS srcInputPath = 1; srcInputPath <= 2; ++srcInputPath)   // RF32 SRCA and SRCB J7,J8
        {
            StringS QP_Source_Input = QP_Source_Inputs[srcInputPath-1];
            
            
            for (IntS RF32MyMeasPort = PortNumStart; RF32MyMeasPort  <= PortNumStop; ++RF32MyMeasPort)
            //for (int RF32MyMeasPort = 1; RF32MyMeasPort <= 4; ++RF32MyMeasPort ) // loop J1,J4,J2,J3
            {
                StringS QP_Source_Output = QP_Source_Outputs[RF32MyMeasPort-1];

                TNum = TESTNUM_QP_SOURCE + ((srcInputPath-1) * (TESTNUM_BASE_INCREMENT * 10))
                 + ((RF32MyMeasPort-1) * TESTNUM_BASE_INCREMENT);

                for (int i = 0; i < NumFreqs; ++i) 
                {
                
                RF.DeleteSetup("QPSrc");
                RF.DefineSetup("QPSrc", rfSrcPort[srcInputPath-1],RF_SOURCE_CW,RF_DEFAULT_MODE);
                RF.DefineSetup("QPSrc",rfMeasPort[RF32MyMeasPort-1],RF_MEASURE);
                RF.ResolveSetup("QPSrc");
                                        
                            if (!RFDIAG.GetSetupResolved())
                            {
                                cout << "bad setup" << endl;
                                throw std::exception();
                            }
                RF.SelectSetup("QPSrc");

                    FloatS Source_Frequency = FreqAndLimits[i][0];
                    FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Source_Frequency, QP_Source_Input);
                    FloatS Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Source_Frequency, QP_Source_Output);

                if (NoFixtureCal){
                           Source_CalFactor = 0.0;
                           Measure_CalFactor = 0.0;
                           }
                


                    FloatS Generator_Source_Level = FloatS(srcLevel) + Source_CalFactor;   // 

                    if (srcInputPath == 1 && RF32MyMeasPort == 1)
                        PathGain[0][i] = Source_Frequency;

                    if(QP_Source_Input == "J7")
                    {
                       
                     RF.SetSource(rfSrcPort[srcInputPath-1],Generator_Source_Level, Source_Frequency); 
    
                    }
                    else
                    {
                       
                        RF.SetSource(rfSrcPort[srcInputPath-1],Generator_Source_Level, Source_Frequency);
                    }
                    
                    RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(static_cast<int>(srcInputPath)), dsa_in, gain, RF32MyMeasPort, dsa_out);

                    
                    if(!gain) 
                    {
                        expectedMeas = (-16.0 - (i * 0.17));
                        
                        
                        if(Source_Frequency>=600MHz)
                        {
                        
                               RF.SetMeasure(rfMeasPort[RF32MyMeasPort-1] ,RF_SCALAR, expectedMeas + 14, Source_Frequency,1e3);
                        }else
                        {
                            FloatM LoOffset = 1.125e6;
                            FloatS sampleRate = 3.2768MHz;
                            FloatS FF = 0.1KHz;
                            UnsignedS numSamples = sampleRate/FF;
                            FloatS dspFiltFreq = 200MHz;
                            RF.SetDigitizer (rfMeasPort[RF32MyMeasPort-1],sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                            RF.SetMeasureUser (rfMeasPort[RF32MyMeasPort-1], RF_SCALAR, expectedMeas + 14 , Source_Frequency, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                        
                        
                        }
                        
                        
                    }
                    else 
                    {
                        expectedMeas = (0.0 - (i * 0.17));
                        
                        if(Source_Frequency >= 600MHz)
                        {
                            RF.SetMeasure(rfMeasPort[RF32MyMeasPort-1],RF_SCALAR, expectedMeas + 14, Source_Frequency,1e3);
                        }
                        else
                        {
                            FloatM LoOffset = 1.125e6;
                            FloatS sampleRate = 3.2768MHz;
                            FloatS FF = 0.1KHz;
                            UnsignedS numSamples = sampleRate/FF;
                            FloatS dspFiltFreq = 200MHz;
                            RF.SetDigitizer (rfMeasPort[RF32MyMeasPort-1],sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);  //, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                            RF.SetMeasureUser (rfMeasPort[RF32MyMeasPort-1], RF_SCALAR, expectedMeas + 14 , Source_Frequency, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                        
                        
                        }
                       
                    }
                    TIME.Wait(25msec);

                    FloatM MeasuredLevel ; 
                    FloatS Measured_Power_Level = -200.0;
                    const FloatM SimData;
                    RF.Prepare();
                    RF.StartMeasure(rfMeasPort[RF32MyMeasPort-1]);
                    TIME.Wait(0.01);
                    RF.ReadPower(rfMeasPort[RF32MyMeasPort-1], MeasuredLevel,SimData);
                    Measured_Power_Level = MeasuredLevel[SITE_1];
                    
                    
                    FloatM1D timeDomainDebug;
                    RF.ReadTimeDomain(rfMeasPort[RF32MyMeasPort-1], RF_DATA_RAW, timeDomainDebug, UTL_VOID);
                    
                    //FloatM1D fftOut = MATH.ComplexPowerFFT(timeDomainDebug);
                    FloatM1D fftOut = MATH.PowerFFT(timeDomainDebug);
                    fftOut = 10.0*MATH.Log(fftOut + 1e-20);
                    
                    
                    FloatS Corrected_Measure = Measured_Power_Level + Measure_CalFactor;
                    FloatS Source_Gain = Corrected_Measure - FloatS(srcLevel);  //Reference Measure

                    gainA[i] = Source_Gain;  

                    if(QP_SOURCE_DEBUG_LEVEL)
                    {
                        DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                        DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                        DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                        DLOG.Text("    Measured_Power_Level(@ RF Port) = " + Measured_Power_Level.GetText());
                        DLOG.Text("                  Measure_CalFactor = " + Measure_CalFactor.GetText());
                    }

                    DatalogString = "Source Gain [" + QP_Source_Input + "] -> [" + QP_Source_Output + "],  " + gainPath
                        + " @ " + (Source_Frequency/1e6).GetText() + "MHz";
                    
                    if (Variation >= 30.0){
                   // if (ModuleVariantNum == NewPAString){
                        DLOG.Value(Source_Gain, FloatS(FreqAndLimits[i][1]), (FloatS(FreqAndLimits[i][2])+5.0), "dB", DatalogString, bin, Test_Failed, ++TNum);}
                    else{                 
                        DLOG.Value(Source_Gain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, bin, Test_Failed, ++TNum);
                        }
                    TIME.Wait(0.0);  

                    //sprintf(tStr, "Input = %s Output = Port #%d @ %4.2f MHz", str1[srcInputPath - 1], RF32MyMeasPort, (FreqAndLimits[i][0] / 1e6));
                    //StiTesterApi::DLog(++tNum, tStr, result, FreqAndLimits[i][1], FreqAndLimits[i][2], U_dB, Comment, Slot, Module, SITE1);
                }
                PathGain[RF32MyMeasPort] = gainA;                
                TIME.Wait(0.0);
            }

            StringS OutputFileName = Globals::GetSavePath() + "QPSourceTests_" + gainPath + "_" 
                + Globals::GetSerialNum() + "_" + QP_Source_Input + ".txt";
            WriteSVArray(PathGain, Headers, OutputFileName);
            DLOG.Text("");
            DLOG.Text("Source Gain Test Saved");
            DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
            DLOG.Text("");
            TIME.Wait(0.0);  

            //WriteSVArray(PathGain, Headers, path + fname + srcInputPath.GetText() + gainPath + ".txt", "\t",  false,  0);
            //			cout << "Test Saved As " << path + fname + srcInputPath.GetText() + gainPath + ".txt" << endl;        
            }
        TIME.Wait(0.0);
    }

    RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of QuadPort Source Tests ");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    RF.DeleteSetup("QPSrc");
    
    RF_ModTest_Reset_RF32Tester();
    
    return TestResult;
}


