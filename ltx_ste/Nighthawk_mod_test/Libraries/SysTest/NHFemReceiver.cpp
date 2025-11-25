#include "Unison.h"
#include "SysTestFunctions.h"
#include <UnisonIncludeDiag.h>
#include <math.h>
#include "RFNHGlobals.h"
#define WAVE_NAME "TestWaveform"
#include "DiagCommonSupport.h"
#include "Generator.h"
#include <iostream>
#include <iomanip>
#include "LCRF.h"
using namespace std;
#define GpibAddr 8
#define FEM_RECEIVE_DEBUG_LEVEL 0
#define DEBUG_QP_DSA 0

const char*     FEM_receive_inputs[4] = {"J4","J6","J11","J14"}; 
StringS1D       FEM_Receive_Inputs(FEM_receive_inputs);

const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
StringS1D       FEM_IF_Outputs(FEM_if_outputs);

IntS            dsa;  // 0 or 1


StringS         NH_LO_Input = "J6";


//This test will source levels from the NH test box to the FEM Measure inputs 
// The Lo will be provide by the External SIg Gen thru a 4 way splitter
// The IF outputs are connected to the Baseband IFs on the NH Box
TMResultS NHFemConversionGain(FloatS ifFreq, BoolS Debug, BoolS QuickMode, IntS SinglePortNum)

{
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    FloatS                  MaxLOLevel = 14.0; //What  is the max LO Drive?
    BoolS                   LOLowFreq;
    FloatS                  set_Dsa;
    StringS1D               Headers(6); 

    float                   srcLevel, expectedLevel, tempGain, lowlim, highlim;
    FloatS                  result1;

    double                  testFreq[1];   
    char                    tStr[200];
    int                     scalarVector;
    UnsignedS               TNum = 0;
    UnsignedS               NumFreqs = 0;
    UnsignedS               IfDSA ;
    UnsignedS               RfDSA ;
    PinM                    LOPort, IFInput, InputJ7;
    PinML                   rfSrcPins;

    const char*     FEM_rf_inputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_rf_Inputs(FEM_rf_inputs);

    const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
    StringS1D       FEM_if_Outputs(FEM_if_outputs);

    const char*     FEM_lo_inputs[4] = {"J2","J7","J17","J15"}; 
    StringS1D       FEM_lo_Inputs(FEM_lo_inputs);

    cout << "Starting NHFemConversionGain" << endl;

    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 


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


    const char* testNames[5] = { "Thru-Thru",
                                 "Gain-Thru",
                                 "Thru-Gain",
                                 "Gain-Gain",
                                 "Isolation-Thru" 
                                };                            
                                
    StringS1D MeasPath_Names(testNames);                                 
                            
    const char* Comment = "";

    StringS     TestTypeName = "FemConversionGain_";

    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);

    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
         
    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    StringS path = Globals::GetSavePath();

    StringS fname = "NHFemConversionGain_" + RecvSerialNumber + "_Port";

    FloatS2D convGain(0, 0);

    testFreq[0] = ifFreq;

    srcLevel = -80.0; 
    expectedLevel = 0.0;

    RFNHRecvGainS PortRcvModes[5] = {  RECV_THRU_THRU,
                                        RECV_GAIN_THRU,     //RX Stage 1
                                        RECV_THRU_GAIN,     //RX Stage 2
                                        RECV_GAIN_GAIN,     //RX Stage 1 & Stage 2
                                        RECV_ISOL };
                                                                          

    for (int RcvMode = 0; RcvMode  < 5; ++RcvMode)
        Headers[RcvMode+1] = testNamesS1D[RcvMode];

    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};

    //PinM pinSrc = portNames[3]; 
    //PinM pinMsr = digbbNames[3];

    if(!SYS.TesterSimulated()){
    
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);  //initialize SMIQ
    Generator_Set_Ref(GpibAddr, false);
    }
    
    StringS MyString;

    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
    DLOG.Text("Switch 3 is in 3 position\n");
    //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
    //DLOG.Text("That J3 of the Source test fixture is terminated with 50 Ohm \n");
    //IO.Print(IO.Stdout,"Connect SMIQ to Port 3");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}

                        

    for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index)  
    {

        StringS OperatorString = " Please Verify cables are connected properly \n When Complete, Hit Enter to Continue or\n Q to Quit";
        BoolS PrevQuit = false;
        
        PinM pinSrc = portNames[4 - RecvPort_Index]; 
        PinM pinMsr = digbbNames[4 - RecvPort_Index];
        
        StringS ReceivePort = FEM_Receive_Inputs[RecvPort_Index - 1];
        StringS IFPort = FEM_IF_Outputs[RecvPort_Index - 1];
        IntS DutTestPort = (RecvPort_Index + 4);
        
        for (int GainLoop = 0; GainLoop < 4; ++GainLoop)    //took out isolation
        
        {        
            
            FreqAndLimits = Globals::ReadSrcFile(freqFiles[GainLoop]);
            convGain.Resize(6, FreqAndLimits.GetSize(2));

            DLOG.Text("Measuring Conversion Gain of " + testNamesS1D[GainLoop] + " Path From RF Port ["
                       + ReceivePort + "] to IF Port ["+IFPort +"]" + "  IF Freq = " + (ifFreq/1.0e6)+ " MHz");

            TNum = TESTNUM_NH_MEAS_CONV_GAIN + (RecvPort_Index * (TESTNUM_BASE_INCREMENT * 10))
             + (GainLoop * TESTNUM_BASE_INCREMENT);
            
            for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
            
            {         
                FloatS SourceFrequency = FreqAndLimits[i][0];
                
                if (SourceFrequency < 4200MHz)
                    Generator_Set_Level(GpibAddr, 10);
                else
                    Generator_Set_Level(GpibAddr, 12);
                
                FloatS Source_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                FloatS LO_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
               
                switch(GainLoop)
                {
                    case 0: 
                    { 
                        srcLevel = -40;  // Thru-Thru was -10
                        IfDSA = 40;
                        RfDSA = 0;
                        break;
                    }
                    case 1: 
                    { 
                        srcLevel = -40.0;  // Gain-Thru
                        IfDSA = 40;
                        RfDSA = 0;
                        break;
                    }
                    case 2: 
                    { 
                        srcLevel = -40.0;  // Thru-Gain
                        IfDSA = 40;
                        RfDSA = 0;
                        break;
                    }
                    case 3: 
                    { 
                        srcLevel = -40.0;  //Gain-Gain
                        IfDSA = 40;
                        RfDSA = 0;
                        break;
                    }
                    case 4: 
                    { 
                        srcLevel = 6.0;  // Isolate state What is switched??
                        IfDSA = 40;
                        RfDSA = 0;
                        break;
                    }
                    
                    default: break;
                }

                SetCwSource(pinSrc, srcLevel, SourceFrequency); //Source comes from NH cal'ed Box 
                Generator_Set_Freq(GpibAddr, SourceFrequency + ifFreq); // Set SMIQ for LO Freq
               
                 RFDIAG.SetNighthawkRecvPath(
                                PortRcvModes[GainLoop], 
                                DISC_NO_FILTER, 
                                FE_RECV, 
                                IF_LPF_65_MHZ, 
                                DutTestPort); // Receive port is in the DUT so iPinM pinMsrDUT = portNames[RecvPort_Index - 1];  t is + 4
                    
                 RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);  
                 RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);  
                  
                 TIME.Wait(15msec);   
                 
                //ADD DIGITIZER BASE BAND MEASUREMENT HERE
                            
                if(!SYS.TesterSimulated()) {
                    TIME.Wait(15msec); 
                    result1 = DIGBBmeasure(pinMsr,pinSrc,ifFreq, 0.5);
                }
                
                tempGain = FloatS(result1)-FloatS(srcLevel);
                convGain[GainLoop+1][i]= tempGain;
                if (GainLoop+1 == 1)
                convGain[0][i] = SourceFrequency / 1e6;
                
                if(FEM_RECEIVE_DEBUG_LEVEL)
                {
                    //DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                    //DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                    //DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                    //DLOG.Text("       Measured_Power_Level(@ IF_1) = " + FloatS(result1).GetText());
                    //DLOG.Text("                       LO_CalFactor = " + LO_CalFactor.GetText());
                   // DLOG.Text("                 Generator_LO_Level = " + Generator_LO_Level.GetText());
                }
                

                DatalogString = "Gain RF [" + ReceivePort + "] -> [" +IFPort +"],  " + testNamesS1D[GainLoop]
                    + " @ RF Freq " + (SourceFrequency/1e6).GetText() + "MHz" +" Raw meas =  " +result1 ;

                DLOG.Value(tempGain, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

                TIME.Wait(0.0); 
                
            } //freq loop
            
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(0.0);  
        }  //Gain Loop

        StringS OutputFileName = path + fname + IFPort + ".txt";
        WriteSVArray(convGain,Headers, OutputFileName);
        DLOG.Text("Test On Port " + IFPort + " Saved");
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

//This test will source a level from the NH Calibrated box to the FEM Measure inputs. The External
//RF Generator provides the LO drive to the DUT
// 
//There are two RF High Pass filter paths to test. The FEM IF measure connects to the Dig BB measure 
//in the NH box
//The tone bin is based on Ft/Fs = M/N
//The RF frequency will be increased along with the LO Frequency to verify the HPF response of the 1.6 and 3.2 GHz discriminators 
//The Lo freq is set as the RF Freq + ifFreq where the ifFreq will be at 41MHz.

TMResultS FemDiscriminator(FloatS ifFreq,  FloatS LO_Level, BoolS Debug, BoolS QuickMode, IntS SinglePortNum)

{
    TMResultS           TestResult        = TM_PASS;
    BoolM               Test_Failed     = false;
    StringS             bin = "Fail";
    StringS             TestName = "";
    BoolS               UserQuit = false;
    StringS             OperatorString = "";
    StringS             DatalogString = "";

    UnsignedS           TNum = TESTNUM_NH_DISCRIM;
    //GNUPlotSV           DiscrimPlot("NH_discriminators", "");

    IntS                PlotSeriesNum;
    FloatS2D            ifConvGain, IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1), IFResponseMag(1);
    StringS1D           Headers(2);

    float               srcLevel= -34.0; 
    float               toneMag;
    char                tStr[200];

    UnsignedS               IfDSA = 0;
    UnsignedS               RfDSA = 40; // 10dB atten

    const char*     FEM_rf_inputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_rf_Inputs(FEM_rf_inputs);

    const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
    StringS1D       FEM_if_Outputs(FEM_if_outputs);

    const char*     FEM_lo_inputs[4] = {"J2","J7","J17","J15"}; 
    StringS1D       FEM_lo_Inputs(FEM_lo_inputs);


    PinM           LOPort;

    UnsignedS				NumFreqs = 0;

    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 

    FloatS Source_CalFactor = 0.0; 
    FloatS LO_CalFactor = 0.0;

    //rfSrcPorts = Globals::GetTesterPortPins("J1,J6");
    const char* StrDiscriminator[2] =	{"1.6 GHz Discriminator",
                                                                  "3.1 GHz Discriminator"};
    const char* Strfname[2] =   {   "1_6GHz",
                                    "3_1GHz"    };
    const char* Comment = "";

    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};

    RFNHRecvDiscS PortDiscModes[2] = {  DISC_HPF_1_6_GHZ,  //DISC_NO_FILTER,
                                        DISC_HPF_3_1_GHZ};

    Headers[0] = "Freq[Hz]";

    StringS path = Globals::GetSavePath();

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    StringS fname = "FEMDiscriminator_" + RecvSerialNumber + "_";

    StringS1D freqFiles, testNamesS1D(Strfname);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    //DiscrimPlot.SetXLabel("Freq [MHz]");
    //DiscrimPlot.SetYLabel("RF Response [dBm]");
    //DiscrimPlot.SetTitle("Discriminators");
    //DiscrimPlot.SetPersist();

    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);  //initialize SMIQ
    Generator_Set_Ref(GpibAddr, false);

    Generator_Set_Level(GpibAddr, LO_Level);
    
    StringS MyString;
    if (Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
    DLOG.Text("Switch 3 is in 3 position\n");
    //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
    //DLOG.Text("That J3 of the Source test fixture is terminated with 50 Ohm \n");
    //IO.Print(IO.Stdout,"Connect SMIQ to Port 3\n");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}
    
    }    
    
    IntS FreqIndexStep = 1;
    for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index)  
    
    {

        StringS OperatorString = " Please Verify cables are connected properly \n When Complete, Hit Enter to Continue or\n Q to Quit";
        BoolS PrevQuit = false;

        /*        if(!ContinueMessagePrompt(OperatorString, false, PrevQuit))
        {
        TIME.Wait(0.0);
        }*/


        StringS ReceivePort = FEM_Receive_Inputs[RecvPort_Index - 1];
        StringS IFPort = FEM_IF_Outputs[RecvPort_Index - 1];
        IntS DutTestPort = (RecvPort_Index + 4);

        PinM pinSrc = portNames[4 - RecvPort_Index]; 
        PinM pinMsr = digbbNames[4 - RecvPort_Index];
        //PinM pinSrc = portNames[3]; 
        //PinM pinMsr = digbbNames[3];


        for (int discriminator = 0; discriminator <= 1; discriminator++)
    
        {

            TNum = TESTNUM_NH_DISCRIM + (discriminator * TESTNUM_BASE_INCREMENT);

            // Read Freq File For Freqs And Limits
            FreqAndLimits = Globals::ReadSrcFile(freqFiles[static_cast<int>(discriminator)]);
            ifConvGain.Resize(FreqAndLimits.GetSize(2), 2);

            PlotSeriesNum = 0;

            IFResponseMag.Resize(0);
            IFResponseFreq.Resize(0);
            IFResponse.Resize(2,0);
            //Setup Main RF path to Mixer first then set the IF filters in the loop
                     
            if(discriminator == 0)
                NumFreqs = 40;
            else if (discriminator == 1)
                NumFreqs = 45;

            Headers[1] = StrDiscriminator[discriminator];

            DLOG.Text("Measuring RF Response of " + StringS(StrDiscriminator[discriminator]) + " From FEM Port ["
                      + FEM_Receive_Inputs[RecvPort_Index - 1] + "] to IF Port "+ FEM_IF_Outputs[RecvPort_Index - 1]);
                   
           // for(int i = 0; i < NumFreqs; ++i)
            for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
                {
            
                FloatS Receive_RF_Freq = FreqAndLimits[i][0];
                
               // if (SourceFrequency < 4200MHz)
                //    Generator_Set_Level(GpibAddr, 10);
               // else
               //     Generator_Set_Level(GpibAddr, 12);
                
                
               if (Receive_RF_Freq > 4000MHz){
                    Generator_Set_Level(GpibAddr, LO_Level + 3.0);
                    TIME.Wait(25ms);}
               else
                    Generator_Set_Level(GpibAddr, LO_Level );
                    TIME.Wait(25ms);
                
                
               // }

                //QP_Get_LO_Settings(Receive_RF_Freq, IF_Freq, LO_Freq, LO_Level, LOLowFreq);

                //FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Receive_RF_Freq, QP_Receive_Inputs[receivePort - 1]);
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency
                //FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(Receive_RF_Freq, "J6");
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency

                //FloatS Generator_Source_Level = FloatS(srcLevel) + Source_CalFactor;   // 
                // FloatS Generator_LO_Level = LO_Level + LO_CalFactor;

                SetCwSource(pinSrc, srcLevel, Receive_RF_Freq); //Source comes from NH cal'ed Box 
                Generator_Set_Freq(GpibAddr,  Receive_RF_Freq + ifFreq);  //
                TIME.Wait(50ms);
                //DLOG.Text("Selected Discriminator = "+ PortDiscModes[discriminator]);

                RFDIAG.SetNighthawkRecvPath(
                                RECV_GAIN_GAIN, 
                                PortDiscModes[discriminator], 
                                FE_RECV, 
                                IF_LPF_65_MHZ, 
                                DutTestPort); 

                                
                //          RFDIAG.SetNighthawkRecvPath(
                //                    RECV_GAIN_GAIN, 
                //                     DISC_NO_FILTER,  
                //                    FE_RECV, 
                //                    IF_LPF_65_MHZ, 
                //                    DutTestPort); 
                                
                 RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);  
                 RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);  
                    TIME.Wait(5ms); 
                         
                if(!SYS.TesterSimulated()) {
                toneMag = DIGBBmeasure(pinMsr,pinSrc,ifFreq, 0.5);
                }

                ifConvGain[i][0] = Receive_RF_Freq;
                ifConvGain[i][1] = toneMag;

                IFResponseMag.Resize(i+1,toneMag);
                IFResponseFreq.Resize(i+1,Receive_RF_Freq/1e6);

                IFResponse.Resize(2,i+1);
                IFResponse[0] = IFResponseFreq;
                IFResponse[1] = IFResponseMag; 
                //PlotSeriesNum = DiscrimPlot.PlotXYSeries(PlotSeriesNum, IFResponse, StrDiscriminator[discriminator]);

                DatalogString = "Measured IF of " + StringS(StrDiscriminator[discriminator]) + " @ IF Freq: " + (Receive_RF_Freq/1e6).GetText() + "MHz";

                DLOG.Value(toneMag, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", DatalogString,  UTL_VOID, Test_Failed, ++TNum);

                TIME.Wait(0.0);
                
        } //Freq Loop              

        StringS OutputFileName = path + fname + Strfname[discriminator] + "_" + FEM_IF_Outputs[RecvPort_Index - 1] +".txt";
        WriteSVArray(ifConvGain, Headers, OutputFileName);
        DLOG.Text("Test: " + StringS(Strfname[discriminator]) + " Saved");
       

        ifConvGain.Clear();
        TIME.Wait(0.0);
        
    }//Discriminator Loop

    TIME.Wait(0.0);

} //Port Loop

//DiscrimPlot.Close();

Generator_Set_RF_State(GpibAddr, false);


if (Test_Failed == true)
    TestResult= TM_FAIL;    
else
    TestResult= TM_PASS;        

DLOG.Text("");
DLOG.Text(" End of FEM Discriminator Tests");
DLOG.Text(" Result: " + TestResult.GetText());
DLOG.Text("");

return TestResult;

}


//This test will check the DSA's on the Front End Module (FEM) receiver side RX DSA and IF DSA for all 4 chan
//The receiver will be set up in the Gain-Gain mode and one DSA will be set for minmum attenuation. With 
//the other set to max.
//Each DSA will be adjusted one at a time to verify the settings. 

TMResultM FEM_DSA(FloatS1D Freqs, FloatS ifFreq, UnsignedS DSAStepSize, IntS PortNumStart, IntS PortNumStop, BoolS Debug)

{
    TMResultM       testResult = TM_PASS;    
    BoolM           TestFailed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    UnsignedS               IfDSA = 0;
    UnsignedS               RfDSA = 0;

    RFBrickS nhBrick; 

    UnsignedS nhBox = 2;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);

    StringS fname = "FEM-DSA_" + RecvSerialNumber + "_";


    const char*     output_modes[] = {"J12"};
    StringS1D       Output_Modes(output_modes);

    const char*     dsa_num[] = {"DSA_RX","DSA_IF"};
    StringS1D       DSA_num(dsa_num);

    const char*     FEM_rf_inputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_rf_Inputs(FEM_rf_inputs);

    const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
    StringS1D       FEM_if_Outputs(FEM_if_outputs);

    const char*     FEM_lo_inputs[4] = {"J2","J7","J17","J15"}; 
    StringS1D       FEM_lo_Inputs(FEM_lo_inputs);

    const           FloatM SimData;

    float           srcLevel= -22.0; 
    //float           srcLevel= -10.0; 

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

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    //UnsignedS       GainSelect;
       
    //IntS PortNumStart = 3;
    //IntS PortNumStop = 3;  

    
    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};

    //Setup Generator                                                              
    //Generator_Reset(GpibAddr);
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);
    Generator_Set_Ref(GpibAddr, false);
    Generator_Set_Level(GpibAddr, 7.0); //increase drive for LO
    //Generator_Set_Level(GpibAddr, 0);
    //PinM pinMsr = digbbNames[3];
    //PinM pinSrc = portNames[3];
    
    StringS MyString;

    if (Debug){
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the UP position\n");
    DLOG.Text("Switch 3 is in 3 position\n");
    //DLOG.Text("That J3 of the Source test fixture is terminated with 50 Ohm \n");
    //DLOG.Text("That LB2 is terminated with 50 Ohm\n");
    //IO.Print(IO.Stdout,"Connect SMIQ to Port 3 on the fixture\n");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);
   
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    testResult= TM_NOTEST;
    return testResult;}

   
    }
    for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index)  
    
    {

        StringS OperatorString = " Please Verify cables are connected properly \n When Complete, Hit Enter to Continue or\n Q to Quit";
        BoolS PrevQuit = false;
        
        PinM pinSrc = portNames[4 - RecvPort_Index]; 
        PinM pinMsr = digbbNames[4 - RecvPort_Index];
        
        StringS ReceivePort = FEM_Receive_Inputs[RecvPort_Index - 1];
        StringS IFPort = FEM_IF_Outputs[RecvPort_Index - 1];
        IntS DutTestPort = (RecvPort_Index + 4);

        for (dsa = 0; dsa <=1; ++dsa)
        
        {
            DLOG.Text("Receive Port "+ReceivePort+" "+ "FEM_"+DSA_num[dsa]);          
            
            for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
            {
                                
                FloatS SourceFrequency = Freqs[Freq_Index];
                DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);
           
                Headers[Freq_Index + 1] = (SourceFrequency/1e6).GetText() + "MHz";
                if(!SYS.TesterSimulated()) {
                SetCwSource(pinSrc, srcLevel, SourceFrequency); //Source comes from NH cal'ed Box 
                Generator_Set_Freq(GpibAddr,  SourceFrequency + ifFreq);  //
                TIME.Wait(1msec); 
                }   
                RFDIAG.SetNighthawkRecvPath(
                                RECV_THRU_THRU, 
                                DISC_NO_FILTER, 
                                FE_RECV, 
                                IF_LPF_200_MHZ, 
                                DutTestPort); 
                                
                RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);  
                RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);  


                TIME.Wait(15msec); 


                //pinMsr = digbbNames[RecvPort_Index - 1];
                //pinMsr = digbbNames[0];
                FloatM Measured_Power_Level = DIGBBmeasure(pinMsr, pinSrc, ifFreq, 0.5);
                //FloatM Measured_Power_Level = DIGBBmeasure(pinMsr, pinSrc, ifFreq, 0.5);

                FloatS RF_Reference_Level = (Measured_Power_Level[SITE_1]);  //Reference Measure DIGFactor is FudgeFactor
                      
                //FloatS Expected_Level = RF_Reference_Level; //comment 11/14
                
                DLOG.Text("");
                DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                DLOG.Text("");
            
      
                //                RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,0);  
                //                RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,0);
                //                TIME.Wait(5msec); 
      
                UnsignedS DSA_Setting_Index = 0;
                FloatS previous = RF_Reference_Level;        
                //   for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); DSA_Setting_Index+=DSAStepSize )
                for (DSA_Setting_Index = 1; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); DSA_Setting_Index+=DSAStepSize )
                
                {   
                    FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0] ;
                    Data[0][DSA_Setting_Index] = DSA_Setting;

                    //DSA_Setting= DSA_Setting*4;
                    FloatS Expected_Level = (RF_Reference_Level-DSA_Setting); //comment 11/14

                    if( dsa == 0){
                    //DSA_Setting = 0.25;
                    // if( DSA_Setting_Index == 0){
                    RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,DSA_Setting*4); 
                    //RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,24);
                    RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);
                    TIME.Wait(1msec); 
                    // }
                    }
                    else 
                    {
                    RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,DSA_Setting*4);  
                    RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);
                    TIME.Wait(1msec); 
                    } 
                    //                
                    TIME.Wait(1msec); 
                    TIME.Wait(15msec); 
          
                    FloatM tempGain = DIGBBmeasure(pinMsr, pinSrc, ifFreq, 0.5);

                    //MeasureCw(pinMsr, Expected_Level, SourceFrequency); 

                    FloatS DSA_Delta_dB = (tempGain[SITE_1]) - RF_Reference_Level;  //DIGFactor fudge factor
                    DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;
                     
                   FloatS deltaz = previous -  tempGain[SITE_1];
                  // deltaz.Print();
                    
                    previous = tempGain[SITE_1];
                    TestName = "Receive_Port_"+ReceivePort+"_"+ "FEM_"+DSA_num[dsa]+" Set to " + DSA_Setting.GetText() +  " @ " + (SourceFrequency/1e6).GetText() + "MHz";

                    FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                    FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                  //   testResult |= DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, UTL_VOID, TestFailed, ++TNum);
                   testResult |= DLOG.Value(deltaz, 0.15, 0.5, "dB", TestName, UTL_VOID, TestFailed, ++TNum);

                    /*if(testResult.AnyEqual(TM_FAIL))
                    {
                    printf("blah\n");
                    testResult= TM_PASS;

                    }
                    */
                    Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                    
                    TIME.Wait(0.0);
                
                } //DSA Setting Loop
                
                TIME.Wait(0.0);
                
            }  // Freq Loop
            
            StringS path = Globals::GetSavePath();

            StringS OutputFileName = path +"Receive_Port_"+ReceivePort+"_"+ "FEM_DSA" + "_" +DSA_num[dsa]+"_" + RecvSerialNumber + ".txt";
            //StringS OutputFileName = path +"Receive_Port_"+ReceivePort+"_"+ "FEM_DSA" + "_" + RecvSerialNumber + ".txt";

            WriteSVArray(Data, Headers, OutputFileName);

            TIME.Wait(0.0);

        } //DSA Sweep
        
    }//Port Loops
    
     Generator_Set_RF_State(GpibAddr, false);

    if (TestFailed == true)
        testResult= TM_FAIL;    
    else
        testResult= TM_PASS; 
        
    DLOG.Text("");
    DLOG.Text(" End of FEM DSA Tests ");
    DLOG.Text("Result: " + testResult.GetText() );
    DLOG.Text(""); 

return (testResult);
}
    
//This test will source levels from the NH test box to the FEM Measure inputs 
// The Lo will be provide by the External SIg Gen thru a 4 way splitter
// The IF outputs are connected to the Baseband IFs on the NH Box
TMResultS NHFemLoopbackConversionGain(FloatS ifFreq, BoolS Debug, BoolS QuickMode, IntS SinglePortNum, FloatS IFrequency, BoolS LoopBTest, BoolS FilterTest)

{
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
    StringS1D               Headers(2); 

    float                   srcLevel, expectedLevel, tempGain, lowlim, highlim;
    FloatS                  result1;

    double                  testFreq[1];   
    char                    tStr[200];
    int                     scalarVector;
    UnsignedS               TNum = 0;
    UnsignedS               NumFreqs = 0;
    UnsignedS               IfDSA ;
    UnsignedS               RfDSA ;
    UnsignedS               SrcDSA ;
    PinM                    LOPort, IFInput, InputJ7;
    PinML                   rfSrcPins;
    FloatS                  ADCfloat;
    
    const char*     FEM_src_inputs[4] = {"J3","J5","J10","J13"}; 
    StringS1D       FEM_src_ins(FEM_src_inputs);

    //const char*     FEM_outputs[4] = {"J4","J6","J11","J14"}; 
    //StringS1D       FEM_outs(FEM_outputs);

    const char*     FEM_rf_inputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_rf_Inputs(FEM_rf_inputs);

    const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
    StringS1D       FEM_if_Outputs(FEM_if_outputs);

    const char*     FEM_lo_inputs[4] = {"J2","J7","J17","J15"}; 
    StringS1D       FEM_lo_Inputs(FEM_lo_inputs);


    cout << "Starting NHFemLoopBackConversionGain" << endl;

    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 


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


    const char* testNames[1] = { "Loopback-Thru"};
                                                           
                                
    StringS1D MeasPath_Names(testNames);                                 
                            
    const char* Comment = "";

    StringS     TestTypeName = "FemConversionGain_";

    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    //StringS1D freqFiles, testNamesS1D(1,StringS1D(TestTypeName));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
       

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);


    StringS path = Globals::GetSavePath();
    
    StringS MyString;
    
    if(!SYS.TesterSimulated()){
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);  //initialize SMIQ
    Generator_Set_Ref(GpibAddr, false);
    }
    
   
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the DOWN position\n");
    DLOG.Text("Switch 3 is in 3 position\n");
    //DLOG.Text("That J3 of the Source test fixture is terminated with 50 Ohm \n");
    //IO.Print(IO.Stdout,"Connect SMIQ to Port 3 on the fixture\n");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    //std::string message;
    //IntS Result = PromptUserForOk(message);
    //if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    //TestResult= TM_NOTEST;
    //return TestResult;}
    
    
    StringS fname = "NHFemLoopBackConversionGain_" + RecvSerialNumber + "_Port";  //Make the fname loopback
                                                                          //NHFemLoopbackConversionGain
    FloatS2D convGain(0, 0);

    testFreq[0] = ifFreq;

    srcLevel = -80.0; 
    expectedLevel = 0.0;


    RFNHRecvGainS PortRcvModes[5] = {  RECV_THRU_THRU,
                                        RECV_GAIN_THRU,     //RX Stage 1
                                        RECV_THRU_GAIN,     //RX Stage 2
                                        RECV_GAIN_GAIN,     //RX Stage 1 & Stage 2
                                        RECV_ISOL };
                                      
                                        

    for (int RcvMode = 0; RcvMode  < 1; ++RcvMode)       // changed < 1 to < 4 to set up array correctly 
    //for (int RcvMode = 0; RcvMode  < 1; ++RcvMode)     // bring 8/9/13
        Headers[RcvMode+1] = testNamesS1D[RcvMode];

    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};

    
    for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index) 
    
    {
        if (LoopBTest) {

        //PinM pinSrc = portNames[RecvPort_Index - 1]; 
        PinM pinMsr = digbbNames[4 - RecvPort_Index];
        PinM pinSrc = portNames[3]; 
        //PinM pinMsr = digbbNames[3];
        
        BoolS PrevQuit = false;

        DLOG.Text("");
        IO.Print(IO.Stdout,"Connect LB2 to " + FEM_src_ins[RecvPort_Index-1]);
        DLOG.Text("\n");
        IO.Flush(IO.Stdout);
        //IO.Scan (IO.Stdin,"%s", MyString);
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;} 

        StringS ReceivePort = FEM_src_inputs[RecvPort_Index - 1];
        StringS IFPort = FEM_IF_Outputs[RecvPort_Index - 1];

        IntS DutTestPort = (RecvPort_Index + 4);        
        
        for (int GainLoop = 0; GainLoop < 1; ++GainLoop)    //Loopback Thru //bring 10/14/13
                
            {        
            
                FreqAndLimits = Globals::ReadSrcFile(freqFiles[GainLoop]);
               // convGain.Resize(6, FreqAndLimits.GetSize(2));
                convGain.Resize(2, FreqAndLimits.GetSize(2));
                DLOG.Text("Measuring Conversion Gain of " + testNamesS1D[GainLoop] + " Path From RF Port ["
                           + ReceivePort + "] to IF Port ["+IFPort +"]" + "  IF Freq = " + (ifFreq/1.0e6)+ " MHz");

                TNum = TESTNUM_NH_MEAS_CONV_GAIN + (RecvPort_Index * (TESTNUM_BASE_INCREMENT * 10))
                 + (GainLoop * TESTNUM_BASE_INCREMENT);

                TIME.Wait(0.0);
            
                for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
                
                {
                    FloatS SourceFrequency = FreqAndLimits[i][0];
                    FloatS Source_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                    FloatS LO_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
                    
                    if (SourceFrequency < 4200MHz)
                        Generator_Set_Level(GpibAddr, 10);
                    else
                        Generator_Set_Level(GpibAddr, 12);
                    
                    //switch(GainLoop)
                    switch(0) //Loopback Thru //bring 10/14/13
                    {
                        case 0: 
                        { 
                            srcLevel = -40;  // was -10     0.0 dBm for Thru-Thru 
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 0; //was 127
                            break;
                        }
                        case 1: 
                        { 
                            srcLevel = -25.0;  // Gain-Thru
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 2: 
                        { 
                            srcLevel = -25.0;  // Thru-Gain
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 3: 
                        { 
                            srcLevel = -40.0;  //Gain-Gain
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 4: 
                        { 
                            srcLevel = 0.0;  // Isolate state What is switched??
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        
                        default: break;
                    }
                               
                
                SetCwSource(pinSrc, srcLevel, SourceFrequency); //Source comes from NH cal'ed Box 
                
                 
                Generator_Set_Freq(GpibAddr,  SourceFrequency + ifFreq);  // Set SMIQ for LO freq
                    //////Generator_Set_Level(GpibAddr, 0);                // Set SMIQ Level
                
                TIME.Wait(50ms);
               
                 RFDIAG.SetNighthawkRecvPath(
                                PortRcvModes[GainLoop], 
                                DISC_NO_FILTER, 
                                FE_LOOPBACK, 
                                IF_LPF_65_MHZ, 
                                DutTestPort); // Receive port is in the DUT so iPinM pinMsrDUT = portNames[RecvPort_Index - 1];  t is + 4
                    
                 RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DutTestPort, SrcDSA);
                 RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);  
                 RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);  
                 
                TIME.Wait(50ms);

                //ADD DIGITIZER BASE BAND MEASUREMENT HERE
                                
                if(!SYS.TesterSimulated()) {
                result1 = DIGBBmeasure(pinMsr,pinSrc,ifFreq, 0.5);
                ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, RecvPort_Index, 10);
                }
                tempGain = FloatS(result1)-FloatS(srcLevel);
                convGain[GainLoop+1][i]= tempGain;
                if (GainLoop+1 == 1)
                    convGain[0][i] = SourceFrequency / 1e6;
                
                if(FEM_RECEIVE_DEBUG_LEVEL)
                {
                    //DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                    //DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                    //DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                    //DLOG.Text("       Measured_Power_Level(@ IF_1) = " + FloatS(result1).GetText());
                    //DLOG.Text("                       LO_CalFactor = " + LO_CalFactor.GetText());
                   // DLOG.Text("                 Generator_LO_Level = " + Generator_LO_Level.GetText());
                }
                

                DatalogString = "Gain RF [" + ReceivePort + "] -> [" +IFPort +"],  " + testNamesS1D[GainLoop]
                    + " @ RF Freq " + (SourceFrequency/1e6).GetText() + "MHz" +" Raw meas =  " +result1 ;

                //Fix Limit Tables for Loopback conversiongain....hard coded -40 for now
                
                DLOG.Value(tempGain, FloatS(FreqAndLimits[i][1]) , FloatS(FreqAndLimits[i][2] ), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                
                //DLOG.Value(ADCfloat, 0.010 , 0.060,  "RMS", DatalogString, UTL_VOID, Test_Failed, TNum++);
                
                TIME.Wait(0.0);
                
            } //freq loop
            
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(0.0);  
        
        }  //Gain Loop
        
        StringS OutputFileName = path + fname + IFPort + ".txt";
        WriteSVArray(convGain,Headers, OutputFileName);
        DLOG.Text("Test On Port " + IFPort + " Saved");
        //DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        TIME.Wait(0.0);
        
        }
        
        if (FilterTest) {
        
            TestResult |= NHFemLoopbackConversionGainFilterFlatness(IFrequency, RecvPort_Index, Debug, QuickMode, SinglePortNum);
        
        }
    }  //PortLoop
    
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


TMResultS NHFemLoopbackConversionGainFilterFlatness(FloatS ifFreq, IntS RecvPort_Index, BoolS Debug, BoolS QuickMode, IntS SinglePortNum)

{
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
    StringS1D               Headers(2); 

    float                   srcLevel, expectedLevel, tempGain, lowlim, highlim;
    FloatS                  result1;

    double                  testFreq[1];   
    char                    tStr[200];
    int                     scalarVector;
    UnsignedS               TNum = 0;
    UnsignedS               NumFreqs = 0;
    UnsignedS               IfDSA ;
    UnsignedS               RfDSA ;
    UnsignedS               SrcDSA ;
    PinM                    LOPort, IFInput, InputJ7;
    PinML                   rfSrcPins;
    FloatS                  ADCfloat;
    
    const char*     FEM_src_inputs[4] = {"J3","J5","J10","J13"}; 
    StringS1D       FEM_src_ins(FEM_src_inputs);

    //const char*     FEM_outputs[4] = {"J4","J6","J11","J14"}; 
    //StringS1D       FEM_outs(FEM_outputs);

    const char*     FEM_rf_inputs[4] = {"J4","J6","J11","J14"}; 
    StringS1D       FEM_rf_Inputs(FEM_rf_inputs);

    const char*     FEM_if_outputs[4] = {"J1","J8","J12","J16"}; 
    StringS1D       FEM_if_Outputs(FEM_if_outputs);

    const char*     FEM_lo_inputs[4] = {"J2","J7","J17","J15"}; 
    StringS1D       FEM_lo_Inputs(FEM_lo_inputs);

    cout << "" << endl;
    cout << "" << endl;
    cout << "Starting IF Filter Test" << endl;

    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 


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


    const char* testNames[1] = { "Loopback-Thru"};
                                                           
                                
    StringS1D MeasPath_Names(testNames);                                 
                            
    const char* Comment = "";

    StringS     TestTypeName = "FemConversionGain_";

    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    //StringS1D freqFiles, testNamesS1D(1,StringS1D(TestTypeName));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
       

    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;

    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_2, RecvPartNumber, RecvSerialNumber, RecvRevision);


    StringS path = Globals::GetSavePath();
    
    StringS MyString;
    
    if(!SYS.TesterSimulated()){
    GPIB.Initialize(GpibAddr, GPIB_EOS_DEFAULT, 0x0A);
    Generator_Set_RF_State(GpibAddr, true);  //initialize SMIQ
    Generator_Set_Ref(GpibAddr, false);
    }
    
   
    //DLOG.Text("");
    //DLOG.Text("Make sure all these connections are made :\n");
    //DLOG.Text("The Data and Power Cable is connected to the FEM under test\n");
    //DLOG.Text("Switch 1 is in the DOWN position and Switch 2 is in the DOWN position\n");
    //DLOG.Text("Switch 3 is in 3 position\n");
    //DLOG.Text("That J3 of the Source test fixture is terminated with 50 Ohm \n");
    //IO.Print(IO.Stdout,"Connect SMIQ to Port 3 on the fixture\n");
    DLOG.Text("");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    //std::string message;
    //IntS Result = PromptUserForOk(message);
    //if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
    //TestResult= TM_NOTEST;
    //return TestResult;}
    
    
    StringS fname = "NHFemLoopBackConversionGain_" + RecvSerialNumber + "_Port";  //Make the fname loopback
                                                                          //NHFemLoopbackConversionGain
    FloatS2D convGain(0, 0);

    testFreq[0] = ifFreq;

    srcLevel = -80.0; 
    expectedLevel = 0.0;


    RFNHRecvGainS PortRcvModes[5] = {  RECV_THRU_THRU,
                                        RECV_GAIN_THRU,     //RX Stage 1
                                        RECV_THRU_GAIN,     //RX Stage 2
                                        RECV_GAIN_GAIN,     //RX Stage 1 & Stage 2
                                        RECV_ISOL };
                                      
                                        

    for (int RcvMode = 0; RcvMode  < 1; ++RcvMode)       // changed < 1 to < 4 to set up array correctly 
    //for (int RcvMode = 0; RcvMode  < 1; ++RcvMode)     // bring 8/9/13
        Headers[RcvMode+1] = testNamesS1D[RcvMode];

    const StringS portNames[8] = {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};

    
    //for (IntS RecvPort_Index = PortNumStart; RecvPort_Index <= PortNumStop; ++RecvPort_Index) 
    
    //{

        
        //PinM pinSrc = portNames[RecvPort_Index - 1]; 
        PinM pinMsr = digbbNames[4 - RecvPort_Index];
        PinM pinSrc = portNames[3]; 
        //PinM pinMsr = digbbNames[3];
        
        BoolS PrevQuit = false;

        DLOG.Text("");
        IO.Print(IO.Stdout,"Connect LB2 to " + FEM_src_ins[RecvPort_Index-1]);
        DLOG.Text("\n");
        IO.Flush(IO.Stdout);
        //IO.Scan (IO.Stdin,"%s", MyString);
        //std::string message;
        //IntS Result = PromptUserForOk(message);
        //if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        //TestResult= TM_NOTEST;
        //return TestResult;} 

        StringS ReceivePort = FEM_src_inputs[RecvPort_Index - 1];
        StringS IFPort = FEM_IF_Outputs[RecvPort_Index - 1];

        IntS DutTestPort = (RecvPort_Index + 4);        
        
        for (int GainLoop = 0; GainLoop < 1; ++GainLoop)    //Loopback Thru //bring 10/14/13
                
            {        
            
                FreqAndLimits = Globals::ReadSrcFile(freqFiles[GainLoop]);
               // convGain.Resize(6, FreqAndLimits.GetSize(2));
                convGain.Resize(2, FreqAndLimits.GetSize(2));
                DLOG.Text("Measuring Conversion Gain of " + testNamesS1D[GainLoop] + " Path From RF Port ["
                           + ReceivePort + "] to IF Port ["+IFPort +"]" + "  IF Freq = " + (ifFreq/1.0e6)+ " MHz");

                TNum = TESTNUM_NH_MEAS_CONV_GAIN + (RecvPort_Index * (TESTNUM_BASE_INCREMENT * 10))
                 + (GainLoop * TESTNUM_BASE_INCREMENT);

                TIME.Wait(0.0);
                
                //for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
     
                for (int i = 0; i < 200; i+=1)
                {
                                    
                    //FloatS SourceFrequency = FreqAndLimits[i][0];
                    //int i = 0;
                    FloatS SourceFrequency = 700MHz;
                    //FloatS Source_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                    //FloatS LO_CalFactor = 0.0; //Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
                    
                    if (SourceFrequency < 4200MHz)
                        Generator_Set_Level(GpibAddr, 10);
                    else
                        Generator_Set_Level(GpibAddr, 12);
                    
                    //switch(GainLoop)
                    switch(0) //Loopback Thru //bring 10/14/13
                    {
                        case 0: 
                        { 
                            srcLevel = -40;  // was -10     0.0 dBm for Thru-Thru 
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 0; //was 127
                            break;
                        }
                        case 1: 
                        { 
                            srcLevel = -25.0;  // Gain-Thru
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 2: 
                        { 
                            srcLevel = -25.0;  // Thru-Gain
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 3: 
                        { 
                            srcLevel = -40.0;  //Gain-Gain
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        case 4: 
                        { 
                            srcLevel = 0.0;  // Isolate state What is switched??
                            IfDSA = 40;
                            RfDSA = 0;
                            SrcDSA = 127;
                            break;
                        }
                        
                        default: break;
                    }
                               
                
                SetCwSource(pinSrc, srcLevel, SourceFrequency); //Source comes from NH cal'ed Box 
                
                 
                Generator_Set_Freq(GpibAddr,  SourceFrequency + ifFreq + i*1e6);  // Set SMIQ for LO freq
                    //////Generator_Set_Level(GpibAddr, 0);                // Set SMIQ Level
                
                TIME.Wait(50ms);
               
                 RFDIAG.SetNighthawkRecvPath(
                                PortRcvModes[GainLoop], 
                                DISC_NO_FILTER, 
                                FE_LOOPBACK, 
                                IF_LPF_65_MHZ, 
                                DutTestPort); // Receive port is in the DUT so iPinM pinMsrDUT = portNames[RecvPort_Index - 1];  t is + 4
                    
                 RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DutTestPort, SrcDSA);
                 RFDIAG.SetNighthawkRecvDsa( RX_DSA ,DutTestPort,RfDSA);  
                 RFDIAG.SetNighthawkRecvDsa( IF_DSA ,DutTestPort,IfDSA);  
                 
                TIME.Wait(50ms);

                //ADD DIGITIZER BASE BAND MEASUREMENT HERE
                                
                if(!SYS.TesterSimulated()) {
                result1 = DIGBBmeasure(pinMsr,pinSrc,ifFreq + i*1e6, 0.5);
                ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, RecvPort_Index, 10);
                }
                tempGain = FloatS(result1)-FloatS(srcLevel);
                //convGain[GainLoop+1][i]= tempGain;
                //if (GainLoop+1 == 1)
                //    convGain[0][i] = SourceFrequency / 1e6;
                
                if(FEM_RECEIVE_DEBUG_LEVEL)
                {
                    //DLOG.Text("                           srcLevel = " + FloatS(srcLevel).GetText());
                    //DLOG.Text("                   Source_CalFactor = " + Source_CalFactor.GetText());
                    //DLOG.Text("             Generator_Source_Level = " + Generator_Source_Level.GetText());
                    //DLOG.Text("       Measured_Power_Level(@ IF_1) = " + FloatS(result1).GetText());
                    //DLOG.Text("                       LO_CalFactor = " + LO_CalFactor.GetText());
                   // DLOG.Text("                 Generator_LO_Level = " + Generator_LO_Level.GetText());
                }
                

                DatalogString = "Gain RF [" + ReceivePort + "] -> [" +IFPort +"],  " + testNamesS1D[GainLoop]
                    + " @ RF Freq " + (SourceFrequency/1e6).GetText() + "MHz" +" Raw meas =  " +result1 ;

                //Fix Limit Tables for Loopback conversiongain....hard coded -40 for now
                
                //DLOG.Value(tempGain, FloatS(FreqAndLimits[1][1]) , FloatS(FreqAndLimits[1][2] ), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                
                if (ifFreq + i*1e6 < 70MHz)
                    DLOG.Value(tempGain, FloatS(-8) , FloatS(-1), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                else if ((ifFreq + i*1e6) > 70MHz  && (ifFreq + i*1e6) < 100MHz)
                    DLOG.Value(tempGain, FloatS(-40) , FloatS(-3), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                else if ((ifFreq + i*1e6) > 100MHz)
                    DLOG.Value(tempGain, FloatS(-120) , FloatS(-30), "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                                
                //DLOG.Value(ADCfloat, 0.010 , 0.060,  "RMS", DatalogString, UTL_VOID, Test_Failed, TNum++);
                
                TIME.Wait(0.0);
                
            } //freq loop
            
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(0.0);  
        
        }  //Gain Loop

        StringS OutputFileName = path + fname + IFPort + ".txt";
        WriteSVArray(convGain,Headers, OutputFileName);
        DLOG.Text("Test On Port " + IFPort + " Saved");
        //DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
        TIME.Wait(0.0);  

   // } Loop
    
     //Generator_Set_RF_State(GpibAddr, false);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of IF Filter Test");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");

    
return TestResult;
    
}
