#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"

#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"

#include <iostream>
#include <iomanip>
#include "GNUplotSV.h"
#include "DiagCommonSupport.h" 

#include "TesterApi.h"
#include "StiUnits.h"

#include "dirent.h"

//This test will source a level from the RF16 test rack to the RF32 Measure inputs 
//Same as MeasureFunctionality except it covers frequency 
//There are multiple paths(ranges) to test. Direct, Amp, Incident, Reflect
//When doing the Incident it is setup to source from J7. The Reflect sources from J1,2,3,4
//and sets its respective DSA value to 31.75dB. Try flipping U31,34,26 or 7 to 
//terminate to get better results 
//Use a source port J7(8) and then terminate the BiDirectional port with the RF16 by
//using the isolate port syntax. This is more in line with the way it was done in RF16

FloatS QPMeasConversionGain(FloatS ifFreq, BoolS useDigHSB, BoolS Debug, BoolS QuickMode, IntS SinglePortNum)
{
    BoolS                   LOLowFreq;
    FloatS                  set_Dsa;
    StringS1D               Headers(7);
    UnsignedS               Brick, Module, Slot;

    float                   result1 ,srcLevel, expectedLevel, tempGain, lowlim, highlim;
	FloatS					LO_Level = -200.0;
    double                  testFreq[1];   
    char                    tStr[200];
    bool                    gain1, gain2, gain3;
    int                     scalarVector, tNum;

    RF16_PORT               LOPort, IFInput, InputJ7;
    vector<RF16_PORT>       rf16SrcPort;

    //Connection for LO input at RF32 Qport J6
    IFInput = Globals::GetPort("J5");   // J5
    InputJ7 = Globals::GetPort("J7");	  // J7											
    LOPort = Globals::GetPort("J6");    // J6
    
    rf16SrcPort = Globals::GetPorts("J1,J4,J2,J3");
 
    
    cout << "Starting QPMeasConversionGain";
    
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
    

    tNum = 0;   // Test Number

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();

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

	FloatS LO_Freq = -1.0;

	for (IntS RecvPort = PortNumStart; RecvPort <= PortNumStop; RecvPort++)  
    {
        for (int GainLoop = 1; GainLoop <= 6; ++GainLoop)
        {        
            FreqAndLimits = Globals::ReadSrcFile(freqFiles[static_cast<int>(GainLoop) - 1]);
//            convGain.Resize(7, static_cast<int>(ceil(FreqAndLimits.GetSize(2) / static_cast<double>(FreqIndexStep))));
            convGain.Resize(7, FreqAndLimits.GetSize(2));

            BreakpointHere();
            for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)
            {
				QP_Get_LO_Settings(FreqAndLimits[i][0], ifFreq, LO_Freq, LO_Level, LOLowFreq);
                switch(GainLoop)
                {
                    case 1: 
                    { 
                        gain1 = true;
                        gain2 = true;
                        gain3 = true;
                        srcLevel = -80.0;
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 2: 
                    { 
                        gain1 = true;
                        gain2 = true;
                        gain3 = false;
                        srcLevel = -65.0;
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 3: 
                    { 
                        gain1 = true;
                        gain2 = false;
                        gain3 = false;
                        srcLevel = -50.0;
                        scalarVector = 1;
                        set_Dsa = 0.0;
                        break;
                    }
                    case 4: 
                    { 
                        gain1 = false;
                        gain2 = false;
                        gain3 = false;
                        srcLevel = -35.0;
                        scalarVector = 1;  // scalar
                        set_Dsa = 0.0;
                        break;
                    }
                    case 5: 
                    { 
                        gain1 = false;
                        gain2 = true;   //AEL 12/14/10:  Changed to true
                        gain3 = false;
                        srcLevel = -30.0;
                        scalarVector = 2;  // incident
                        set_Dsa = 0.0;
                        break;
                    }
                    case 6: 
                    { 
                        gain1 = false;
                        gain2 = true;
                        gain3 = false;
                        srcLevel = -30.0;
                        scalarVector = 3; //refelected
                        set_Dsa = 31.75;
                        break;
                    }
                    default: break;
                }

                Rf16ConnectSource(RF16_SOURCEA, rf16SrcPort[RecvPort-1]);  // J1 To J4 //connects RF16 Source port 1 to QuadPort Input J1
                //Rf16SourceA(rf16SrcPort[RecvPort-1], srcLevel, srcFreq[i]);
                Rf16SourceA(rf16SrcPort[RecvPort-1], srcLevel, FreqAndLimits[i][0]);  

                Rf16ConnectSource(RF16_SOURCEB, LOPort);  //connects RF16 port to RF32 LO at J6
                //Rf16SourceB(LOPort, LO_Level, (srcFreq[i] + testFreq[0]));
                Rf16SourceB(LOPort, LO_Level, LO_Freq);

                RFDIAG.SetPortRcv (
												Brick,
												Module,
												RecvPort,                               // RF DUT Port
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
                    // Connect RF16 Source port2 to RF32 SrcInput J7
                    // Terminate port that is being measured using RF16 Isolate syntax
                    // SetPortRcvRF
                    // sets up the source path (other ports are terminated if not in measure mode)
                    RFDIAG.SetPortSrc(Brick,Module, RF_PORT_SRC_MODE_A,0.0, false, RecvPort, 0.0);
                    Rf16ConnectSource(RF16_SOURCEA, InputJ7);  //connects RF16 Source port 2 to QuadPort Input J7
                    //Rf16SourceA(InputJ7, srcLevel, srcFreq[i]);
                    Rf16SourceA(InputJ7, srcLevel, FreqAndLimits[i][0]);
                    Rf16IsolatePort(rf16SrcPort[RecvPort-1]); //terminate port for coupler measure
                }
                //Connect RF16 Port 8 to measure RF32 QuadPort at J5
                if(!useDigHSB)
                {                
                    //Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort],expectedLevel,testFreq[0],RF16_3KHZ_BW,RF16_SCALAR);  
                    Rf16MeasureSetup(IFInput, expectedLevel,testFreq[0], RF16_3KHZ_BW,RF16_SCALAR);  //Connect To J5                    

                    TIME.Wait(25msec);
                    //result1 = Rf16Measure(rf16MeasPort[RF32MyMeasPort]); 
                    result1 = Rf16Measure(IFInput); // Connect To J5
                } 
                else 
                    // Use DigHsb for measurement
                    result1 = hsbDigMeasure(testFreq);                         
                
                tempGain = result1-srcLevel;
                convGain[GainLoop][i]= tempGain;
                if (GainLoop == 1)
                    convGain[0][i] = FreqAndLimits[i][0] / 1e6;

           
                sprintf(tStr," Measured Wideband IF  %s   RF Port %d @ %8.1f MHz\t ", static_cast<string>(testNamesS1D[GainLoop-1]).c_str(), static_cast<int>(RecvPort), FreqAndLimits[i][0] / 1e6);               
                StiTesterApi::DLog(++tNum, tStr, tempGain, FreqAndLimits[i][1], FreqAndLimits[i][2], U_dB, Comment, Slot, Module, SITE1);

                TIME.Wait(1fsec);  
            } //freq loop
            if (Debug)
                result1 = result1 -1.0;   //simulation data only
            else
                TIME.Wait(1fsec);
        }  //Gain Loop
        TIME.Wait(1fsec);

        WriteSVArray(convGain,Headers, path + fname + RecvPort.GetText() + ".txt", "\t",false, 0);
        cout << "Test On Port " << RecvPort << " Saved As " << path + fname + RecvPort.GetText() + ".txt" << endl;
    }  //PathLoop
       
    TIME.Wait(1fsec);
    cout<<"End of Conversion Gain Tests"<<endl; 
 
    return UTL_VOID;
}


