#include <UnisonDiag.h>
#include "RF32.h"
#include "DiagCommonSupport.h"
//#include "TesterApi.h"
#include "RF32_Registers.h"

#include "LabBrick/labbrick.h"
#include <iostream>
#include <iomanip>
using namespace std;
#define QP_RECEIVE_DEBUG_LEVEL 0
#define DEBUG_QP_DSA 0

const char*     QP_receive_inputs[4] = {"J1","J4","J2","J3"};
StringS1D       QP_Receive_Inputs(QP_receive_inputs);

StringS         QP_LO_Input = "J6";


//This test will source a level from the RF test rack to the RF32 Measure inputs 
//There are multiple paths(ranges) to test. Direct, Amp, Incident, Reflect
//When doing the Incident it is setup to source from J7. The Reflect sources from J1,2,3,4
//and sets its respective DSA value to 31.75dB. 
//Use a source port J7(8) and then terminate the BiDirectional port with the RF32 

TMResultS QPMeasConversionGain(FloatS ifFreq, BoolS useDigHSB, BoolS Debug, BoolS QuickMode, IntS SinglePortNum)
{
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";

    BoolS                   LOLowFreq;
    FloatS                  set_Dsa;
    StringS1D               Headers(7);
    UnsignedS               Brick, Module, Slot;

    float                   result1 ,srcLevel, expectedLevel, tempGain, lowlim, highlim;
    FloatS                  LO_Level = -200.0;
    double                  testFreq[1];   
    char                    tStr[200];
    bool                    gain1, gain2, gain3;
    int                     scalarVector;
    UnsignedS               TNum = 0;
    UnsignedS               NumFreqs = 0;

    PinM               LOPort, IFInput, InputJ7;
    PinML                 rfSrcPins;
    //Connection for LO input at RF32 Qport J6
    IFInput = Globals::GetTesterPortPin("J5");   // J5 //Connect to RF32_
    LOPort = Globals::GetTesterPortPin("J6");    // J6 //Connect to RF32_
    
    rfSrcPins = Globals::GetTesterPortPins("J1,J4,J2,J3");
    
    cout << "Starting QPMeasConversionGain";
    
    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 
    StringS             NewPAString ="30";
    
    
    if(SinglePortNum)
    {
        cout << endl << "Single Port Measurement Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = PortNumStop = SinglePortNum;
    }
    else
        cout << "Measuring All Ports" << endl;

    IntS FreqIndexStep = 1;
    if (QuickMode)
    {
        FreqIndexStep = 10;
        cout << endl << "QUICK MODE ENABLED, Using reduced list of frequencies" << endl;
    }

    const char* testNames[6] = {"Gain-Gain-Gain",
                                "Gain-Gain-Thru",
                                "Gain-Thru-Thru",
                                "Thru-Thru-Thru",
                                "Incident-Gain-Thru", 
                                "Reflect-Gain-Thru"};
                                
                            
    const char* Comment = "";
    
    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    
    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();
    StringS ModuleVariantNum = Globals::GetBoardVer();
    FloatS Variation = CONV.StringToFloat(ModuleVariantNum);

    StringS path = Globals::GetSavePath();
    StringS fname = "QPMeasConversionGain_" + Globals::GetSerialNum() + "_Port";
    
    FloatS2D convGain(0, 0);

    testFreq[0] = ifFreq;
    
    srcLevel = -80.0; 
    expectedLevel = 0.0;

    RFPortRcvModeS PortRcvModes[6] = {  RF_PORT_RCV_MODE_SCALAR, 
                                        RF_PORT_RCV_MODE_SCALAR, 
                                        RF_PORT_RCV_MODE_SCALAR, 
                                        RF_PORT_RCV_MODE_SCALAR, 
                                        RF_PORT_RCV_MODE_INCIDENT, 
                                        RF_PORT_RCV_MODE_REFLECTED  };

    for (int RcvMode = 0; RcvMode  < 6; ++RcvMode)
        Headers[RcvMode+1] = testNamesS1D[RcvMode];

    // Test Reset Port
    RFDIAG.ResetPort(Brick, Module);
    RF_ModTest_Reset_RF32Tester();
     
    FloatS LO_Freq = -1.0;
    
    for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index)  
    {
        StringS ReceivePort = QP_Receive_Inputs[RecvPort_Index - 1];
        
        for (int GainLoop = 0; GainLoop < 6; ++GainLoop)
        {        

            PinM RF_Tester_Source_Port = (GainLoop == 4 ? Globals::GetTesterPortPin("J7") : rfSrcPins[RecvPort_Index-1]);
            PinM LO_Tester_Source_Port = LOPort;
            RF.DefineSetup("QP_RECV",LO_Tester_Source_Port,RF_SOURCE_CW); 
            RF.DefineSetup("QP_RECV",RF_Tester_Source_Port,RF_SOURCE_CW); 
            RF.ResolveSetup("QP_RECV");

            FreqAndLimits = Globals::ReadSrcFile(freqFiles[GainLoop]);
            convGain.Resize(7, FreqAndLimits.GetSize(2));

            DLOG.Text("Measuring Conversion Gain of " + testNamesS1D[GainLoop] + " Path From RF Port ["
                       + ReceivePort + "] to IF Port [J5]");

            TNum = TESTNUM_QP_MEAS_CONV_GAIN + (RecvPort_Index * (TESTNUM_BASE_INCREMENT * 10))
             + (GainLoop * TESTNUM_BASE_INCREMENT);
            //RF_ModTest_Reset_RFTester();
            TIME.Wait(0.0);
            
 


            for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
            {
                FloatS SourceFrequency = FreqAndLimits[i][0];
                QP_Get_LO_Settings(SourceFrequency, ifFreq, LO_Freq, LO_Level, LOLowFreq);

                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency
                FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency

                switch(GainLoop)
                {
                    case 0: 
                    { 
                        gain1 = true;
                        gain2 = true;
                        gain3 = true;
                        srcLevel = -55.0;  // AEL: was -80.0  4/28/2011
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 1: 
                    { 
                        gain1 = true;
                        gain2 = true;
                        gain3 = false;
                        srcLevel = -40.0;  // AEL: was -65.0   4/28/2011
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 2: 
                    { 
                        gain1 = true;
                        gain2 = false;
                        gain3 = false;
                        srcLevel = -20.0;  // AEL: was -50.0   4/28/2011
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 3: 
                    { 
                        gain1 = false;
                        gain2 = false;
                        gain3 = false;
                        srcLevel = -5.0;  // AEL: was -35.0   4/28/2011
                        scalarVector = 1;  // scalar
                        set_Dsa = 0.0;
                        break;
                    }
                    case 4: 
                    { 
                        gain1 = false;
                        gain2 = true;   //AEL 12/14/10:  Changed to true
                        gain3 = false;
                        
                        if (Variation >= 30.0){
                       // if (ModuleVariantNum == NewPAString){
                        srcLevel = -10.0 ; } 
                        else{
                        srcLevel = 0.0 ; }

                        //srcLevel = 0.0;  // AEL: was -30.0   4/28/2011
                        scalarVector = 2;  // incident
                        set_Dsa = 0.0;
                        break;
                    }
                    case 5: 
                    { 
                        gain1 = false;
                        gain2 = true;
                        gain3 = false;
                        srcLevel = 0.0;  // AEL: was -30.0   4/28/2011
                        scalarVector = 3; //refelected
                        set_Dsa = 31.75;
                        break;
                    }
                    default: break;
                }

                FloatS Generator_Source_Level = FloatS(srcLevel) + Source_CalFactor;    
                FloatS Generator_LO_Level = LO_Level + LO_CalFactor;
                      
                
                
                
                RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);    
                
                RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);

                RFDIAG.SetPortRcv (
                    Brick,
                    Module,
                    RecvPort_Index ,                        // RF DUT Port
                    RF_PORT_RCV_MODE(scalarVector ) ,       // Scalar or Vector
                    set_Dsa,                                // Output DSA
                    gain1,                                  // LNA1                    
                    gain2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                    gain3,                                  // LNA3
                    false,                                  // LOTerminated
                    LOLowFreq,                              // LOFrequency
                    RF_PORT_DIPLEXER_7MHZ,                  // IFDiplexer    
                    0.0,                                    // IFDSA
                    RF_PORT_FILTER_BP_1MHZ);                // IFFilter
                if(scalarVector == 2)
                {
                    // sets up the source path (other ports are terminated if not in measure mode)
                    RF.Terminate(rfSrcPins[RecvPort_Index-1]);
                    
                    RFDIAG.SetPortSrc(Brick,Module, RF_PORT_SRC_MODE_A,0.0, false, RecvPort_Index, 0.0);
                    if(SourceFrequency >6.0e9){
                     break; //RF.SetSource(InputJ7, Generator_Source_Level -1.0, SourceFrequency);  
                    }
                    //else
                    //RF.SetSource(InputJ7, Generator_Source_Level , SourceFrequency);
                    
                }
                //Connect RF Port to measure RF32 QuadPort at J5
                if(!useDigHSB)
                {                
                                     
                    TIME.Wait(25msec);
                    
                    result1 ; 
                } 
                else 
                    // Use DigHsb for measurement
                    result1 = hsbDigMeasure(testFreq);                         
                
                    tempGain = FloatS(result1)-FloatS(srcLevel);
                    convGain[GainLoop+1][i]= tempGain;
                    if (GainLoop+1 == 1)
                        convGain[0][i] = SourceFrequency / 1e6;

                if(QP_RECEIVE_DEBUG_LEVEL)
                {
                    DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                    DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                    DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                    DLOG.Text("     Measured_Power_Level(@ HSBDIG) = " + FloatS(result1).GetText());
                    DLOG.Text("                           LO_Level = " + LO_Level.GetText());
                    DLOG.Text("                       LO_CalFactor = " + LO_CalFactor.GetText());
                    DLOG.Text("                 Generator_LO_Level = " + Generator_LO_Level.GetText());
                }

                DatalogString = "Gain RF [" + ReceivePort + "] -> [J5] IF(1MHz BPF),  " + testNamesS1D[GainLoop]
                    + " @ " + (SourceFrequency/1e6).GetText() + "MHz";

                DLOG.Value(tempGain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, bin, Test_Failed, ++TNum);

                TIME.Wait(0.0);  
            } //freq loop
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(0.0);  
        }  //Gain Loop

        StringS OutputFileName = path + fname + ReceivePort + ".txt";
        WriteSVArray(convGain,Headers, OutputFileName);
        DLOG.Text("Test On Port " + ReceivePort + " Saved");
        DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        TIME.Wait(0.0);  

    }  //PathLoop
       
    RFDIAG.ResetPort (Brick, Module);
    

//    if(UsingDirectGenerators)
//        LabBrick_close_bricks();

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port Measure Conversion Gain Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
    RF.SetSource(LOPort, -120.0, LO_Freq);
    
    return TestResult;
    
}




//This test will source a level from the RF test rack to the RF32 Measure inputs. The RF test rack also 
//provides the LO drive to the DUT
// 
//There are multiple IF filter paths to test. The DUT QuadPort IF measure connects to the Dighsb to 
//measure. The tone bin is based on Ft/Fs = M/N
//The RF tone is set to 1.0GHz and the LO frequency is varied based on the IF filters.
//The Lo freq is set as the 1.0GHz + ifFreq( read from a text file)

TMResultS QPIFPaths(UnsignedS ReceivePort, FloatS Receive_Input_Level, FloatS Freq_RF_Receive, BoolS Gain1, BoolS Gain2, BoolS Gain3, BoolS DigPlot)
{
    TMResultS           TestResult        = TM_PASS;
    BoolM               Test_Failed       = false;
    StringS             bin = "Fail";
    StringS             TestName = "";
    BoolS               UserQuit = false;
    UnsignedS           TNum = 0;

    StringS1D           Headers(2);

    FloatS2D            IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1);
    FloatS1D            IFResponseMag(1);
    FloatS2D            IF_ConvGain; 

    // The arrays IF_Path_Names, IF_Diplexers & IF_Filters define the IF paths that are being tested.
    // an common index will be used to get the mode settings from these arrays inside the main loop

    const char* if_paths[] = {  "1MHz_BPF",
                                "7MHz_Diplexer",
                                "25MHz_LPF",
                                "50MHz_LPF",
                                "50MHz_Diplexer",
                                "100MHz_LPF",
                                "200MHz_LPF",
                                "200MHz_Diplexer",
                                "Bypass_Path"
                                };
    StringS1D  IF_Path_Names(if_paths);

    RFPortDiplexerS IF_Diplexers[] = { 
                                RF_PORT_DIPLEXER_7MHZ,
                                RF_PORT_DIPLEXER_7MHZ,
                                RF_PORT_DIPLEXER_200MHZ,
                                RF_PORT_DIPLEXER_200MHZ,
                                RF_PORT_DIPLEXER_50MHZ,
                                RF_PORT_DIPLEXER_200MHZ,
                                RF_PORT_DIPLEXER_200MHZ,
                                RF_PORT_DIPLEXER_200MHZ,
                                RF_PORT_DIPLEXER_BYPASS,
                                };

    RFPortFilterS IF_Filters[] = { 
                                RF_PORT_FILTER_BP_1MHZ,
                                RF_PORT_FILTER_LP_200MHZ,
                                RF_PORT_FILTER_LP_25MHZ,
                                RF_PORT_FILTER_LP_50MHZ,
                                RF_PORT_FILTER_LP_200MHZ,
                                RF_PORT_FILTER_LP_100MHZ,
                                RF_PORT_FILTER_LP_200MHZ,
                                RF_PORT_FILTER_LP_200MHZ,
                                RF_PORT_FILTER_LP_200MHZ,
                                };

    Headers[0] = "Freq[Hz]";

    UnsignedS Brick = Globals::GetBrick(); 
    UnsignedS Module = Globals::GetModule(); 

    RFDIAG.ResetPort(Brick, Module);
    RF_ModTest_Reset_RF32Tester();

    StringS     QP_Receive_Input = QP_Receive_Inputs[ReceivePort - 1];
    PinM   RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Receive_Input);

    PinM   RF_Tester_Source_Port_LO = Globals::GetTesterPortPin(QP_LO_Input);

    FloatS      IF_Freq     = 1.101e6;
    FloatS      LO_Level    = -200.0;
    FloatS      LO_Freq     = 0.0;
    BoolS       LOLowFreq   = true;
    BoolS       LOTerm      = false;

    //
    // Make a reference measurement at the HSBDIG to which all other tests will be referenced to
    // This will calibrate out any variation in the RF receive path and to focus on the IF paths.
    // 
    TNum        = TESTNUM_QP_IF_PATHS;

    DLOG.Text("Making Reference Measurement using 1MHz BPF at " + (IF_Freq/1e6).GetText() + "MHz");
    QP_Get_LO_Settings(Freq_RF_Receive, IF_Freq, LO_Freq, LO_Level, LOLowFreq);

    FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq_RF_Receive, QP_Receive_Input);
    FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq_RF_Receive, QP_LO_Input);

    FloatS Corrected_Source_Level = Receive_Input_Level + Source_CalFactor;
    FloatS Corrected_LO_Level = LO_Level + LO_CalFactor;
    
                
                RF.DefineSetup("QP_IF",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
                RF.DefineSetup("QP_IF",RF_Tester_Source_Port_LO, RF_SOURCE_CW,RF_DEFAULT_MODE);
                //RF.DefineSetup("QP_RECV",RF_Tester_Measure_Port, RF_MEASURE);
        
					       RF.ResolveSetup("QP_IF");
                           
        	        if (!RFDIAG.GetSetupResolved())
                    {
                        cout << "bad setup" << endl;
                        throw std::exception();
                    }                           
                           
                RF.SelectSetup( "QP_IF"); 
                
                //RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);          
                //RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);
   
    RFDIAG.SetPortRcv (Brick,
                       Module,
                       ReceivePort, 
                       RF_PORT_RCV_MODE_SCALAR, 
                       0.0, 
                       Gain1, 
                       Gain2, 
                       RF_PORT_DISCRIMINATOR_BYPASS,  
                       Gain3, 
                       LOTerm, 
                       LOLowFreq, 
                       RF_PORT_DIPLEXER_7MHZ, 
                       0.0, 
                       RF_PORT_FILTER_BP_1MHZ);

 
    RF.SetSource(RF_Tester_Source_Port, Corrected_Source_Level, Freq_RF_Receive);
    RF.SetSource(RF_Tester_Source_Port_LO, Corrected_LO_Level, LO_Freq);
    
    StringS1D FreqFiles, TestNames(IF_Path_Names);
    FreqFiles = Globals::SearchSrcFiles(TestNames);
    FloatS2D FreqAndLimits; // Index 0 -> X Freq, LowLim, HighLim ...
    
    TIME.Wait(25msec);

    double    iffreq[1];   
    iffreq[0] = IF_Freq;
    FloatS Reference_Power_Level = hsbDigMeasure(iffreq); // get value of tone in dBm

    TestName = "IF Reference Measurement, 1MHz BPF, IF Freq = " + (IF_Freq/1e6).GetText() + "MHz, RF Freq = " 
        + (Freq_RF_Receive/1e6).GetText() + "MHz, RF Level = " + Receive_Input_Level.GetText() + "dBm";

    DLOG.Value(Reference_Power_Level, -2.0, 10.0, "dB", TestName, bin, Test_Failed, ++TNum);

    GNUPlotSV           IFPlot("QP_IF","");
    IFPlot.SetXLabel("Freq [MHz]");
    IFPlot.SetYLabel("IF Response [dBm]");
    IFPlot.SetTitle("IF Paths");
    IFPlot.SetPersist();

    IntS                PlotSeriesNum;

    for (UnsignedS IF_Path_Index = 0; IF_Path_Index < IF_Path_Names.GetSize(); ++IF_Path_Index)
    {
        TNum = TESTNUM_QP_IF_PATHS + ((1 + IF_Path_Index) * TESTNUM_BASE_INCREMENT);

        StringS IF_Path_Name = IF_Path_Names[IF_Path_Index];
        RFPortDiplexerS  IF_Diplexer = IF_Diplexers[IF_Path_Index];
        RFPortFilterS  IF_Filter = IF_Filters[IF_Path_Index];

        FreqAndLimits = Globals::ReadSrcFile(FreqFiles[IF_Path_Index]);

        IF_ConvGain.Resize(FreqAndLimits.GetSize(2), 2);
        PlotSeriesNum = 0;
        IFResponseMag.Resize(0);
        IFResponseFreq.Resize(0);
        IFResponse.Resize(2,0);

        Headers[1] = IF_Path_Names[IF_Path_Index];
        
        RFDIAG.SetPortRcvIF(Brick, Module, IF_Diplexer, 0.0, IF_Filter);

        DLOG.Text("");
        DLOG.Text("Measuring IF Response of " + IF_Path_Name + " From RF Port ["
                   + QP_Receive_Input + "] to IF Port [J5]");
        DLOG.Text("Diplexer Setting: [" + IF_Diplexer.GetText() + "]");
        DLOG.Text("  Filter Setting: [" + IF_Filter.GetText() + "]");
        DLOG.Text("");

        for (int i = 0; i < FreqAndLimits.GetSize(2); ++i)
        {
            IF_Freq = FreqAndLimits[i][0];
            QP_Get_LO_Settings(Freq_RF_Receive, IF_Freq, LO_Freq, LO_Level, LOLowFreq);

            //
            // Using the same cal factors as the reference measurements
            // the RF teester is not calibrated to the fine freq grid required for the IF tests
            // & the output level from the RF tester should not vary much, so the calfactors from the
            // reference measurement should be very close
            // 
            Corrected_Source_Level = Receive_Input_Level + Source_CalFactor;
            Corrected_LO_Level = LO_Level + LO_CalFactor;

            if(!LOLowFreq)
            {
                    cout << "WARNING: LO SET ABOVE THRESHOLD FOR HIGH BAND AMPLIFIER, WHILE LOW BAND LO AMP IS ACTIVE" << endl;
            }

            RF.SetSource(RF_Tester_Source_Port, Corrected_Source_Level, Freq_RF_Receive);
            RF.SetSource(RF_Tester_Source_Port_LO, Corrected_LO_Level, LO_Freq);
            //TIME.Wait(150msec); 
            //Make sure there is a physical connection from the QuadPort IF (J5) to the DigHsb User(Sys) Coax.
            double    iffreq[1];   
            iffreq[0] = IF_Freq;
            FloatS Measured_IF = hsbDigMeasure(iffreq); // get value of tone in dBm
            Measured_IF -= Reference_Power_Level;

            IF_ConvGain[i][0] = IF_Freq;
            IF_ConvGain[i][1] = Measured_IF;  
                
            IFResponseMag.Resize(i+1, Measured_IF);
            IFResponseFreq.Resize(i+1, IF_Freq / 1e6);

            IFResponse.Resize(2,i+1);
            IFResponse[0] = IFResponseFreq;
            IFResponse[1] = IFResponseMag;
            PlotSeriesNum = IFPlot.PlotXYSeries(PlotSeriesNum, IFResponse, IF_Path_Name);

            TestName = "Measured IF of " + IF_Path_Name + " @ IF Freq: " + (IF_Freq/1.0e6).GetText() + "MHz";

            DLOG.Value(Measured_IF, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", TestName, bin, Test_Failed, ++TNum);

            TIME.Wait(0.0);  
        }

        DLOG.Text("");
        StringS OutputFileName = Globals::GetSavePath() + "QPIFPaths_" + IF_Path_Name + "_" + Globals::GetSerialNum() + ".txt";
        WriteSVArray(IF_ConvGain, Headers, OutputFileName);
        DLOG.Text("Test: " + IF_Path_Name + " Saved");
        DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");

        IF_ConvGain.Clear();

        TIME.Wait(0.0);  
    }   

    IFPlot.Close();

    RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port IF Paths Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
    RF.SetSource(RF_Tester_Source_Port_LO, -120.0, LO_Freq);
    
    return TestResult;
}


//This test will source a level from the RF test rack to the RF32 Measure inputs. The RF test rack also 
//provides the LO drive to the DUT
// 
//There are two RF High Pass filter paths to test. The DUT QuadPort IF measure connects to the Dighsb to 
//measure. The tone bin is based on Ft/Fs = M/N
//The RF frequency will be increased along with the LO Frequency to verify the HPF response of the 1.6 and 3.2 GHz discriminators 
//The Lo freq is set as the RF Freq + ifFreq where the ifFreq will be at 10MHz.

TMResultS QPRFDiscriminator(IntS receivePort, FloatS inputLevel, FloatS IF_Freq, BoolS Gain1, BoolS Gain2, BoolS Gain3, BoolS LOLowFreq, BoolS LOTerm, BoolS Debug, BoolS DigPlot)
{
    TMResultS           TestResult        = TM_PASS;
    BoolM               Test_Failed     = false;
    StringS             bin = "Fail";
    StringS             TestName = "";
    BoolS               UserQuit = false;
    StringS             OperatorString = "";
    StringS             DatalogString = "";

    UnsignedS           TNum = TESTNUM_QP_DISCRIM;
    GNUPlotSV           DiscrimPlot("QP_discriminators", "");

    IntS                PlotSeriesNum;
    FloatS2D            ifConvGain, IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1), IFResponseMag(1);
    UnsignedS           Brick, Module, Slot;
    StringS1D           Headers(2);

    float               srcLevel, toneMag;
    FloatS				LO_Level = -100.0;
    FloatS				LO_Freq  = 0.0;
//    double              ifFreq; 

    char                tStr[200];

    PinM           LOPort;
    //vector<PinM>   rfSrcPort;
    PinML           rfSrcPorts;
    PinM            rfSrcPort;
	  UnsignedS				NumFreqs = 0;


    rfSrcPorts = Globals::GetTesterPortPins("J1,J6");
    const char* StrDiscriminator[2] =	{"3.2 GHz Discriminator",
												                  "1.6 GHz Discriminator"};
    const char* Strfname[2] =   {   "3_2GHz",
                                    "1_6GHz"    };
    const char* Comment = "";

    Headers[0] = "Freq[Hz]";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPRFDiscriminator_" + Globals::GetSerialNum() + "_";

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule();
    Slot = Globals::GetSlot();

//    loLevel  = -10.0;
    srcLevel = inputLevel;
//    ifFreq   = inputIFFreq;

    if (Debug)
    {
        cout << "The revision of The Port CPLD is "<< RFDIAG.GetPortCPLDRevision(Brick,Module) <<endl;

        cout << "VDD LO   = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_VDD_LO) << endl;
        cout << "+10V LNA = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_LNA) << endl;
        cout << "+10V IF  = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_IF) << endl;
        cout << "+10V LO  = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_LO) << endl;
    }
    // Testing ResetPort
    RFDIAG.ResetPort(Brick, Module);

    //Set port to default setting
    //RFDIAG.SetPortRcv (Brick, Module, receivePort, RF_PORT_RCV_MODE_SCALAR, 0.0, Gain1, Gain2, RF_PORT_DISCRIMINATOR_BYPASS,  Gain3, LOTerm, LOLowFreq, RF_PORT_DIPLEXER_200MHZ, 0.0, RF_PORT_FILTER_LP_200MHZ);
    RFDIAG.SetPortRcv (
        Brick,
        Module,
        receivePort,                            // RFDUTPORT
        RF_PORT_RCV_MODE_SCALAR,                // Scalar or Vector
        0.0,                                    // Output DSA
        Gain1,                                  // LNA1                    
        Gain2,                                  // LNA2
        RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
        Gain3,                                  // LNA3
        LOTerm,                                 // LOTerminated
        LOLowFreq,                              // LOFrequency
        RF_PORT_DIPLEXER_7MHZ,                  // IFDiplexer    
        0.0,                                    // IFDSA
        RF_PORT_FILTER_BP_1MHZ);                // IFFilter
    //TIME.Wait(50msec);

    StringS1D freqFiles, testNamesS1D(Strfname);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    DiscrimPlot.SetXLabel("Freq [MHz]");
    DiscrimPlot.SetYLabel("RF Response [dBm]");
    DiscrimPlot.SetTitle("Discriminators");
    DiscrimPlot.SetPersist();
    
                RF.DeleteSetup("QP_Discrim");
                RF.DefineSetup("QP_Discrim",rfSrcPorts,RF_SOURCE_CW,RF_DEFAULT_MODE);           
                //RF.DefineSetup("QP_Discrim",LOPort, RF_SOURCE_CW,RF_DEFAULT_MODE);
                RF.ResolveSetup("QP_Discrim");
                           
        	        if (!RFDIAG.GetSetupResolved())
                    {
                        cout << "bad setup" << endl;
                        throw std::exception();
                    }                           
                           
                RF.SelectSetup( "QP_Discrim");    
 

    for (int discriminator = 0; discriminator <= 1; discriminator++)
    {
        TNum = TESTNUM_QP_DISCRIM + (discriminator * TESTNUM_BASE_INCREMENT);

        // Read Freq File For Freqs And Limits
        FreqAndLimits = Globals::ReadSrcFile(freqFiles[static_cast<int>(discriminator)]);
        ifConvGain.Resize(FreqAndLimits.GetSize(2), 2);

        PlotSeriesNum = 0;

        IFResponseMag.Resize(0);
        IFResponseFreq.Resize(0);
        IFResponse.Resize(2,0);
        //Setup Main RF path to Mixer first then set the IF filters in the loop
        

        if(discriminator == 0)
            NumFreqs = 51;
        else if (discriminator == 1)
            NumFreqs = 35;

        Headers[1] = StrDiscriminator[discriminator];

        DLOG.Text("Measuring RF Response of " + StringS(StrDiscriminator[discriminator]) + " From RF Port ["
                   + QP_Receive_Inputs[receivePort - 1] + "] to IF Port [J5]");
               
        for(int i = 0; i < NumFreqs; ++i)
        {
            FloatS Receive_RF_Freq = FreqAndLimits[i][0];

            QP_Get_LO_Settings(Receive_RF_Freq, IF_Freq, LO_Freq, LO_Level, LOLowFreq);

            FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Receive_RF_Freq, QP_Receive_Inputs[receivePort - 1]);
            /// Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency
            FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(Receive_RF_Freq, "J6");
            /// Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency

            FloatS Generator_Source_Level = FloatS(srcLevel) + Source_CalFactor;   // 
            FloatS Generator_LO_Level = LO_Level + LO_CalFactor;

            RF.SetSource(rfSrcPorts[receivePort - 1], Generator_Source_Level, Receive_RF_Freq);
            RF.SetSource(rfSrcPorts[1], Generator_LO_Level, LO_Freq);
   
            RFDIAG.SetPortRcvRF(Brick, Module, Gain1, RF_PORT_DISCRIMINATOR(discriminator),Gain2,LOTerm, LOLowFreq);
    
            //TIME.Wait(50msec);
            double    iffreq[1];   
            iffreq[0] = IF_Freq;
            toneMag = hsbDigMeasure(iffreq); 
         
            //ifConvGain[i][0] = srcFreq[i];
            ifConvGain[i][0] = Receive_RF_Freq;
            ifConvGain[i][1] = toneMag;
        
            IFResponseMag.Resize(i+1,toneMag);
            IFResponseFreq.Resize(i+1,Receive_RF_Freq/1e6);
        
            IFResponse.Resize(2,i+1);
            IFResponse[0] = IFResponseFreq;
            IFResponse[1] = IFResponseMag; 
            PlotSeriesNum = DiscrimPlot.PlotXYSeries(PlotSeriesNum, IFResponse, StrDiscriminator[discriminator]);

            DatalogString = "Measured IF of " + StringS(StrDiscriminator[discriminator]) + " @ IF Freq: " + (Receive_RF_Freq/1e6).GetText() + "MHz";

            DLOG.Value(toneMag, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, bin, Test_Failed, ++TNum);
                
            //sprintf(tStr, "Measured IF of %s @ %4.2f MHz" , StrDiscriminator[discriminator], (FreqAndLimits[i][0] / 1e6)); //filterLimit[LOWLIM][i],filterLimit[HIGHLIM][i]);
            //StiTesterApi::DLog(TNum++, tStr, toneMag, FreqAndLimits[i][1], FreqAndLimits[i][2], U_dB, Comment, 231, 1, SITE1);
        
            TIME.Wait(0.0);
        }                 

        StringS OutputFileName = path + fname + Strfname[discriminator] + ".txt";
        WriteSVArray(ifConvGain, Headers, OutputFileName);
        DLOG.Text("Test: " + StringS(Strfname[discriminator]) + " Saved");
        DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);

        ifConvGain.Clear();
        TIME.Wait(0.0);
    }   

    DiscrimPlot.Close();

    RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port Discriminator HPF Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester(); 
    
    RF.SetSource(rfSrcPorts[1], -120.0, LO_Freq);

    return TestResult;
}



TMResultS QPVector()
{   
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";

    UnsignedS       TNum = TESTNUM_MUX_VECTOR;

    const char*     QP_termination_modes_str[] = {"Terminated", "Amp_On", "Amp_Off"};
    StringS1D       QP_Termination_Modes_Str(QP_termination_modes_str);

    RFPortRcvModeS	QP_Termination_Modes[] = {RF_PORT_RCV_MODE_ISOLATED, RF_PORT_RCV_MODE_SCALAR, RF_PORT_RCV_MODE_SCALAR };
    
    const bool      QP_termination_gain_modes[] = {false, true, false};
    BoolS1D         QP_Termination_Gain_Modes(QP_termination_gain_modes);

    StringS1D TestNames(1);
    TestNames = "QPVector_";

    StringS1D FreqFiles;
    FreqFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    FreqAndLimits = Globals::ReadSrcFile(FreqFiles[0]);    // Get Limits file to get number of freqs to build other arrays

    FloatS2D        Output_Return_Loss(FreqAndLimits.GetSize(2), QP_Receive_Inputs.GetSize()+1, 0.0);
    StringS1D       Headers(QP_Receive_Inputs.GetSize() + 1);
    Headers[0] = "Freq [MHz]";
    
    UnsignedS Brick = Globals::GetBrick();//4;  
    UnsignedS Module = Globals::GetModule();//1; 
    
    RF_ModTest_Reset_RF32Tester();
    RFDIAG.ResetPort (Brick, Module);

//	      // sets up the input section of the measure path (coupler mode, output dsa and gain stage - other ports are terminated if not sourcing)
//      static void SetPortRcvInput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSA, const BoolS& Gain);

    
    for (UnsignedS QP_Termination_Mode_Index = 0;  QP_Termination_Mode_Index < QP_Termination_Modes_Str.GetSize(); ++QP_Termination_Mode_Index )	
    {
        StringS                 QP_Termination_Mode_Str = QP_Termination_Modes_Str[QP_Termination_Mode_Index];
        RFPortRcvModeS          QP_Termination_Mode = QP_Termination_Modes[QP_Termination_Mode_Index];
        BoolS                   QP_Termination_Gain_Mode = QP_Termination_Gain_Modes[QP_Termination_Mode_Index];

        for (UnsignedS QP_Receive_Input_Index = 0;  QP_Receive_Input_Index < QP_Receive_Inputs.GetSize(); ++QP_Receive_Input_Index )
        {
            StringS QP_Receive_Input = QP_Receive_Inputs[QP_Receive_Input_Index];
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(QP_Receive_Input);
            UnsignedS   RF_QP_Measure_Port = QP_Receive_Input_Index + 1;
            
                RF.DefineSetup("QP_Vector",RF_Tester_Measure_Port,RF_MEASURE_VECTOR);           
              
					       RF.ResolveSetup("QP_Vector");
                           
        	        if (!RFDIAG.GetSetupResolved())
                    {
                        cout << "bad setup" << endl;
                        throw std::exception();
                    }                           
                           
                RF.SelectSetup( "QP_Vector");               
            

            TNum = TESTNUM_QP_VECTOR + (QP_Termination_Mode_Index * 10 * TESTNUM_BASE_INCREMENT)
                + (QP_Termination_Mode_Index * TESTNUM_BASE_INCREMENT) ;

            Headers[QP_Receive_Input_Index + 1] = QP_Receive_Input;

            DLOG.Text("");
            DLOG.Text("Testing Return Loss of Quad-Port Receive Input [" + QP_Receive_Input + "], with Output Mode: "
                      + QP_Termination_Mode_Str);
            DLOG.Text("");

            RFDIAG.SetPortRcvInput(Brick, Module, RF_QP_Measure_Port, QP_Termination_Mode, 0.0, QP_Termination_Gain_Mode);
            if(QP_RECEIVE_DEBUG_LEVEL)
            {
                DLOG.Text("     QP_Termination_Mode = " + QP_Termination_Mode.GetText());
                DLOG.Text("QP_Termination_Gain_Mode = " + QP_Termination_Gain_Mode.GetText());
                DLOG.Text("      RF_QP_Measure_Port = " + RF_QP_Measure_Port.GetText());
                ReadModuleRegisters(Brick, 2, true) ;

                //DLOG.Text("  RF_Tester_Measure_Port = " + RF_Tester_Measure_Port);
                RFDIAG.DumpPort(Brick, Module);
            }

            for (UnsignedS Freq_Index = 0;  Freq_Index < FreqAndLimits.GetSize(2); ++Freq_Index )
            {
                FloatS      Freq  = FreqAndLimits[Freq_Index][0];
                Output_Return_Loss[Freq_Index][0] = Freq;
 
                RF.SetMeasure1PortVector(RF_Tester_Measure_Port, -15.0,Freq ,0, 512);
                               
                RF.Prepare();
                RF.StartMeasure (RF_Tester_Measure_Port);
                TIME.Wait(25msec);
               
               
                FloatM1D S11;
                
                RF.Read1PortVector(RF_Tester_Measure_Port, RF_VECTOR_LOG_POLAR, S11, UTL_VOID);
                FloatS ReturnLoss = S11[SITE_1][0];
                
                Output_Return_Loss[Freq_Index][QP_Receive_Input_Index+1] = ReturnLoss;

                TestName = "[" + QP_Receive_Input + "] Return Loss Test @ " + (Freq/1e6).GetText() + "MHz, " + QP_Termination_Mode_Str;

                FloatS LLIM = FreqAndLimits[Freq_Index][1];
                FloatS HLIM = FreqAndLimits[Freq_Index][2];

                DLOG.Value(ReturnLoss, LLIM, HLIM, "dB",TestName, bin, Test_Failed, ++TNum);
                TIME.Wait(0.0);
            }
            TIME.Wait(0.0);
        }

        StringS OutputFileName = "";
        OutputFileName = Globals::GetSavePath() + TestNames[0] + QP_Termination_Mode_Str + "_" + Globals::GetSerialNum() + ".txt";
        WriteSVArray(Output_Return_Loss, Headers, OutputFileName);
        DLOG.Text("");
        DLOG.Text("Quad Port Vector Data Saved");
        DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");
    }
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;
    
    DLOG.Text("");
    DLOG.Text(" End of Quad Port Vector Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RFDIAG.ResetPort(Brick, Module);
    RF_ModTest_Reset_RF32Tester();
    return TestResult;
}

TMResultS QPIFDSA(FloatS1D Freqs, FloatS ifFreq)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    BoolS           LOLowFreq;
    FloatS          Source_Level = -60.0;   
    FloatS          LO_Level = -200.0;

    double          testFreq[1]; 
    const char*     output_modes[1] = {"J5"};
    StringS1D       Output_Modes(output_modes);

    const char*     input_modes[4] = {"J1", "J4", "J2", "J3"};
    StringS1D       Input_Modes(input_modes);

    const unsigned  dsa_nums[] = {7};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;
    
    PinM               LOPort, IFInput;
    PinML               rfSrcPins;
    IFInput = Globals::GetTesterPortPin("J5");   // J5 //Connect to RF32_
    LOPort = Globals::GetTesterPortPin("J6");    // J6 //Connect to RF32_
    
    const char*     QP_receive_inputs[4] = {"J1","J4","J2","J3"};
    StringS1D       QP_Receive_Inputs(QP_receive_inputs);

 
    rfSrcPins = Globals::GetTesterPortPins("J1,J4,J2,J3");

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       QPModule = Globals::GetModule();//1; 
    const char* testNames[1] = {"DSA_"};

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);
    
    IntS FreqIndexStep = 1;
    TNum = TESTNUM_QP_IF_DSA;

    Headers[0]      = "DSA_Setting";
    
        
    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                               
    FloatS ExpectedMeas = 0.0;
    testFreq[0] = ifFreq;
    
    FloatS LO_Freq = -1.0;
    
    UnsignedS       GainSelect;
    
    
  
   RFDIAG.ResetPort(BRICK, QPModule);
    for (UnsignedS InputMode_Index = 0; InputMode_Index < 1; ++InputMode_Index)
    {
        StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Source_Input);
        UnsignedS DSA_Num = DSA_Nums[InputMode_Index];

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
                     
                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index )  
                {
                FloatS SourceFrequency = Freqs[Freq_Index];
                QP_Get_LO_Settings(SourceFrequency, ifFreq, LO_Freq, LO_Level, LOLowFreq);
                
                 //StringS ReceivePort = QP_Receive_Inputs[RecvPort_Index - 1];  
                 StringS ReceivePort = QP_Receive_Inputs[1 - 1];  
                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency
                FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
                
                
                    TNum = TESTNUM_QP_IF_DSA + (InputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                                   

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    PinM LO_Tester_Source_Port = LOPort;
                    RF.DefineSetup("QP_IF_DSA",LO_Tester_Source_Port,RF_SOURCE_CW); 
                    RF.DefineSetup("QP_IF_DSA",RF_Tester_Source_Port,RF_SOURCE_CW); 
                    RF.ResolveSetup("QP_IF_DSA");       
                            
                   
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_IF_DSA");  
                    
                    FloatS Generator_Source_Level = FloatS(Source_Level) + Source_CalFactor;    
                    FloatS Generator_LO_Level = LO_Level + LO_CalFactor;
                      
                
                
                
                RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);    
                
                RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);
                RFDIAG.SetPortRcv (
                                    BRICK,
                                    QPModule,
                                    InputMode_Index +1,                  // RFDUTPORT
                                    RF_PORT_RCV_MODE_SCALAR,                // Scalar or Vector
                                    0.0,                                    // Output DSA
                                    true,                                  // LNA1                    
                                    true,                                  // LNA2
                                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                                    true,                                  // LNA3
                                    false,                                 // LOTerminated
                                    true,                              // LOFrequency
                                    RF_PORT_DIPLEXER_7MHZ,                  // IFDiplexer    
                                    0.0,                                    // IFDSA
                                    RF_PORT_FILTER_BP_1MHZ);                // IFFilter
                


                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
               
                    Measured_Power_Level = hsbDigMeasure(testFreq);  //use Dighsb User coax connection
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing QP IF DSA [" + DSA_Num.GetText() + "]"  + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Text("");
                    //DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];
                        
                       // Generator_Source_Level = Generator_Source_Level; // + DSA_Setting;
                       // RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);
                       // TIME.Wait(50msec);

                        //if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        RFDIAG.SetPortRcvIF(BRICK,QPModule , RF_PORT_DIPLEXER_7MHZ,DSA_Setting, RF_PORT_FILTER_BP_1MHZ);
                        
                        TIME.Wait(25msec);
                        
                        RF_Measure_Level[SITE_1] = hsbDigMeasure(testFreq); 
                        
                           //TIME.Wait(25msec);
                        

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [" + Output_Modes[0] + "]  ";
                        TestName += "IF_DSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() +  " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "QPIFDSA" + "_" + Globals::GetSerialNum()
                    + "_" + QP_Source_Input + "_to_" + Output_Modes[0] + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
                  
     
    }    // Input loop 
    RF.SetSource(LOPort, -100.0, LO_Freq);
    RFDIAG.ResetPort (BRICK, QPModule);
    if(!SYS.TesterSimulated())

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port IF DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RF.DeleteSetup("QP_IF_DSA");
    
    RF_ModTest_Reset_RF32Tester();
    
    return TestResult;
}

