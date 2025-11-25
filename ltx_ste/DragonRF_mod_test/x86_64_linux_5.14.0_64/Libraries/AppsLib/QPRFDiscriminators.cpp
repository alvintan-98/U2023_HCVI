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
//There are two RF High Pass filter paths to test. The DUT QuadPort IF measure connects to the Dighsb to 
//measure. The tone bin is based on Ft/Fs = M/N
//The RF frequency will be increased along with the LO Frequency to verify the HPF response of the 1.6 and 3.2 GHz discriminators 
//The Lo freq is set as the RF Freq + ifFreq where the ifFreq will be at 10MHz.

FloatS QPRFDiscriminator(IntS receivePort, FloatS inputLevel, FloatS inputIFFreq, BoolS Gain1, BoolS Gain2, BoolS Gain3, BoolS LOLowFreq, BoolS LOTerm, BoolS Debug, BoolS DigPlot)
{
    BreakpointHere();

    GNUPlotSV           IFPlot("if", "");

    IntS                PlotSeriesNum;
    FloatS2D            ifConvGain, IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1), IFResponseMag(1);
    UnsignedS           Brick, Module, Slot;
    StringS1D           Headers(2);

    float               srcLevel, loLevel, toneMag; 
    double              ifFreq; 

    char                tStr[200];

    RF16_PORT           LOPort;
    vector<RF16_PORT>   rf16SrcPort;

    LOPort = Globals::GetPort("J6");    // J6
    //InputJ1 = Globals::GetPort("J1");   // J1
    rf16SrcPort = Globals::GetPorts("J1,J4,J2,J3");
 
    const char* StrDiscriminator[2] =	{"3.2 GHz Discriminator",
												                  "1.6 GHz Discriminator"};
												                  //"Bypass Discriminator"};
    const char* Strfname[2] =   {   "3_2GHz",
                                    "1_6GHz"    };
                                    //"Bypass"    };
    const char* Comment = "";

    Headers[0] = "Freq[Hz]";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPRFDiscriminator_" + Globals::GetSerialNum() + "_";

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule();
    Slot = Globals::GetSlot();

    loLevel  = -10.0;
    srcLevel = inputLevel;
    ifFreq   = inputIFFreq;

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

    IFPlot.SetXLabel("Freq [MHz]");
    IFPlot.SetYLabel("RF Response [dBm]");
    IFPlot.SetTitle("Discriminators");
    IFPlot.SetPersist();

    for (int discriminator = 0; discriminator <= 1; discriminator++)
    {
        // Read Freq File For Freqs And Limits
        FreqAndLimits = Globals::ReadSrcFile(freqFiles[static_cast<int>(discriminator)]);
        ifConvGain.Resize(FreqAndLimits.GetSize(2), 2);

        PlotSeriesNum = 0;

        IFResponseMag.Resize(0);
        IFResponseFreq.Resize(0);
        IFResponse.Resize(2,0);
            
        //Setup Main RF path to Mixer first then set the IF filters in the loop
        Rf16ConnectSource(RF16_SOURCEA, rf16SrcPort[receivePort - 1]);  //connects RF16 Source port 2 to QuadPort Input J1
        Rf16ConnectSource(RF16_SOURCEA, LOPort);  //connects RF16 port to RF32 LO at J6

        if(discriminator == 0)
            numFreqs = 51;
        else if (discriminator == 1)
            numFreqs = 35;

		    // Resize To Freqs
        //ifConvGain.Resize(numFreqs, 2);
        Headers[1] = StrDiscriminator[discriminator];
               
        for(int i = 0; i < numFreqs; ++i)
        {                
            if(FreqAndLimits[i][0] > 3.5e9) //LOCutOFFFreq 3.5
            {
                LOLowFreq = false;
                loLevel = 0.0;
            }
            else
            {
                LOLowFreq = true;
                loLevel = -10.0;
            }
            Rf16SourceA(rf16SrcPort[receivePort - 1], srcLevel, FreqAndLimits[i][0]);
            Rf16SourceA(LOPort, loLevel, (FreqAndLimits[i][0] + ifFreq));

            if (Debug)
            {
                sprintf(tStr," LO Gen =  %8.3f MHz",((FreqAndLimits[i][0] + ifFreq)/1.0e6));
                cout<<tStr;
            }
            RFDIAG.SetPortRcvRF(Brick, Module, Gain1, RF_PORT_DISCRIMINATOR(discriminator),Gain2,LOTerm, LOLowFreq);

            //TIME.Wait(50msec);
                 
            double testFreq[1];
            testFreq[0] = inputIFFreq;
            toneMag = hsbDigMeasure(testFreq); 
         
            //ifConvGain[i][0] = srcFreq[i];
            ifConvGain[i][0] = FreqAndLimits[i][0];
            ifConvGain[i][1] = toneMag;
        
            IFResponseMag.Resize(i+1,toneMag);
            IFResponseFreq.Resize(i+1,FreqAndLimits[i][0]/1e6);
        
            IFResponse.Resize(2,i+1);
            IFResponse[0] = IFResponseFreq;
            IFResponse[1] = IFResponseMag; 
            PlotSeriesNum = IFPlot.PlotXYSeries(PlotSeriesNum, IFResponse, StrDiscriminator[discriminator]);
                
            sprintf(tStr, "Measured IF of %s @ %4.2f MHz" , StrDiscriminator[discriminator], (FreqAndLimits[i][0] / 1e6)); //filterLimit[LOWLIM][i],filterLimit[HIGHLIM][i]);
            StiTesterApi::DLog(1, tStr, toneMag, FreqAndLimits[i][1], FreqAndLimits[i][2], U_dB, Comment, 231, 1, SITE1);
        
            //TIME.Wait(50msec);  
        }                 
        //TIME.Wait(50msec);

        WriteSVArray(ifConvGain, Headers, path + fname + Strfname[discriminator] + ".txt", "\t", false, 0);
        ifConvGain.Clear();

        cout << endl << Headers[1] << " Test Saved As " << path + fname + Strfname[discriminator] + ".txt" << endl << endl;
    }   

    cout<<"End of Discriminator HPF Tests"<<endl;  

    IFPlot.Close();

    return UTL_VOID;
}


