#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"

#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"
#include "mathConstants.h"
#include <iostream>
#include <iomanip>
#include "DiagCommonSupport.h"

#include "TesterApi.h"
#include "StiUnits.h"



//This test will source a level from the RF16 test rack to the RF32 Measure inputs. The RF16 also 
//provides the LO drive to the DUT
// 
//There are multiple IF filter paths to test. The DUT QuadPort IF measure connects to the Dighsb to 
//measure. The tone bin is based on Ft/Fs = M/N
//The RF tone is set to 1.0GHz and the LO frequency is varied based on the IF filters.
//The Lo freq is set as the 1.0GHz + ifFreq( read from a text file)

double* filterLimit[2];
double* filterFreq;
//int     numFreqs;

FloatS QPIFPaths(IntS receivePort, FloatS inputLevel, FloatS inputFreq, BoolS Gain1, BoolS Gain2, BoolS Gain3, BoolS LOLowFreq, BoolS LOTerm, BoolS Debug, BoolS DigPlot)
{
    GNUPlotSV       TimePlot("time","Time Domain"), FreqPlot("freq","Freq Domain"), IFPlot("if","");

    IntS			    PlotSeriesNum;
    IntS                IF_BaseTestNum = 200000;
    IntS                TestNum = 0;
    StringS1D           Headers(2);
    UnsignedS           Brick, Module, Slot;

    FloatS2D            IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1);
    FloatS1D            IFResponseMag(1);

    vector<RF16_PORT>   rf16SrcPort;

    float               srcLevel, toneMag, tOut;
	FloatS				LO_Level = -200.0;
    double              freq;
    char                tStr[200];

    RF16_PORT           LOPort;

    LOPort = Globals::GetPort("J6");    // J6
    //InputJ1 = Globals::GetPort("J1");   // J1
    rf16SrcPort = Globals::GetPorts("J1,J4,J2,J3");

    const char* StrDiplexer[9] = { "7MHz_Diplexer",
                                    "50MHz_Diplexer",
                                    "200MHz_Diplexer",
                                    "Bypass_Path",
                                    "1MHz_BPF",
                                    "25MHz_LPF",
                                    "50MHz_LPF",
                                    "100MHz_LPF",
                                    "200MHz_LPF"    };


    Headers[0] = "Freq[Hz]";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPIFPaths_" + Globals::GetSerialNum() + "_";

    const char* Comment = "";	

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();

    FloatS2D	   ifConvGain; 
	
    srcLevel = inputLevel;
    freq = inputFreq;  //1.0e9;	


    if (Debug)
    {
        cout << "The revision of The Port CPLD is "<< RFDIAG.GetPortCPLDRevision(Brick,Module) <<endl;
        
        cout << "VDD LO   = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_VDD_LO) << endl;
        cout << "+10V LNA = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_LNA) << endl;
        cout << "+10V IF  = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_IF) << endl;
        cout << "+10V LO  = " << (double)RFDIAG.ReadPortMonitor(Brick,Module, RF_PORT_P10V_LO) << endl;
    }

    //Test ResetPort
    RFDIAG.ResetPort(Brick, Module);
    //Set port to default setting
    RFDIAG.SetPortRcv (Brick, Module, receivePort, RF_PORT_RCV_MODE_SCALAR, 0.0, Gain1, Gain2, RF_PORT_DISCRIMINATOR_BYPASS,  Gain3, LOTerm, LOLowFreq, RF_PORT_DIPLEXER_BYPASS, 0.0, RF_PORT_FILTER_LP_200MHZ);

    TIME.Wait(25msec); //Was 50

    IFPlot.SetXLabel("Freq [MHz]");
    IFPlot.SetYLabel("IF Response [dBm]");
    IFPlot.SetTitle("IF Paths");
    IFPlot.SetPersist();
    
    StringS1D freqFiles, testNamesS1D(StrDiplexer);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
    
    FloatS2D FreqAndLimits; // Index 0 -> X Freq, LowLim, HighLim ...

    for (int filterLPF = 0; filterLPF <= 8; ++filterLPF)
    {
        TestNum = IF_BaseTestNum + (filterLPF * 1000); 
        FreqAndLimits = Globals::ReadSrcFile(freqFiles[filterLPF]);
        ifConvGain.Resize(FreqAndLimits.GetSize(2), 2);

        BreakpointHere();
        PlotSeriesNum = 0;

        IFResponseMag.Resize(0);
        IFResponseFreq.Resize(0);
        IFResponse.Resize(2,0);

        //readFilterFrequencies(RF32_IF_FILTER (filterLPF));
              
        //Setup Main RF path to Mixer first then set the IF filters in the loop		
        Rf16ConnectSource(RF16_SOURCEA, rf16SrcPort[receivePort - 1]);  //connects RF16 Source port 2 to QuadPort Input J1
        Rf16ConnectSource(RF16_SOURCEA, LOPort);  //connects RF16 port to RF32 LO at J6
        
        //ifConvGain.Resize(numFreqs, 2);
        Headers[1] = StrDiplexer[filterLPF];
        
        //for (int i = 0; i < numFreqs; ++i)

		FloatS LO_Freq = -1.0;
        for (int i = 0; i < FreqAndLimits.GetSize(2); ++i)
        {
				QP_Get_LO_Settings(inputFreq, FreqAndLimits[i][0], LO_Freq, LO_Level, LOLowFreq);
                if(!LOLowFreq)
                {
                        cout << "WARNING: LO SET ABOVE THRESHOLD FOR HIGH BAND AMPLIFIER, WHILE LOW BAND LO AMP IS ACTIVE" << endl;
                }

            Rf16SourceA(rf16SrcPort[receivePort - 1], srcLevel, freq);
            //Rf16SourceA(LOPort, loLevel, (freq + filterFreq[i]));
            Rf16SourceA(LOPort, LO_Level, LO_Freq);

            if (filterLPF <= 3)
            {
                RFDIAG.SetPortRcvIF(Brick, Module, RF_PORT_DIPLEXER(filterLPF), 0.0, RF_PORT_FILTER_LP_200MHZ);
                //TIME.Wait(50msec);
            }
            else
                RFDIAG.SetPortRcvIF(Brick,Module, RF_PORT_DIPLEXER_200MHZ,0.0,RF_PORT_FILTER(filterLPF-4));

            //Make sure there is a physical connection from the QuadPort IF (J5) to the DigHsb User(Sys) Coax.
            //Add DigHsb code here to make the IF measurements

            //TIME.Wait(50msec);
            double    iffreq[1];   
            //iffreq[0] = filterFreq[i];
            iffreq[0] = FreqAndLimits[i][0];
            toneMag = hsbDigMeasure(iffreq); // get value of tone in dBm

            //ifConvGain[i][0] = filterFreq[i];
            ifConvGain[i][0] = FreqAndLimits[i][0];
            ifConvGain[i][1] = toneMag;  
                
            IFResponseMag.Resize(i+1, toneMag);
            //IFResponseFreq.Resize(i+1, filterFreq[i] / 1e6);
            IFResponseFreq.Resize(i+1, FreqAndLimits[i][0] / 1e6);

            IFResponse.Resize(2,i+1);
            IFResponse[0] = IFResponseFreq;
            IFResponse[1] = IFResponseMag;
            PlotSeriesNum = IFPlot.PlotXYSeries(PlotSeriesNum, IFResponse, StrDiplexer[filterLPF]);

            //sprintf(tStr, "Measured IF of %s @ %4.2f MHz" , StrDiplexer[filterLPF], (filterFreq[i] / 1e6));
            sprintf(tStr, "Measured IF of %s @ %4.2f MHz" , StrDiplexer[filterLPF], (FreqAndLimits[i][0] / 1e6));
            StiTesterApi::DLog(TestNum++, tStr, toneMag, FreqAndLimits[i][1], FreqAndLimits[i][2], U_dB, Comment, Slot, 1, SITE1);

        }
        //TIME.Wait(50msec);
        PlotSeriesNum = 0;

        WriteSVArray(ifConvGain, Headers, path + fname + StrDiplexer[filterLPF] + ".txt", "\t", false, 0);
        ifConvGain.Clear();

        cout << endl << Headers[1] << " Test Saved As " << path + fname + StrDiplexer[filterLPF] + ".txt" << endl << endl;
    }   

    cout << "End of Diplexer / LPF Tests" << endl;  

    TimePlot.Close();
    FreqPlot.Close();
    IFPlot.Close();	

    return UTL_VOID;
    }

