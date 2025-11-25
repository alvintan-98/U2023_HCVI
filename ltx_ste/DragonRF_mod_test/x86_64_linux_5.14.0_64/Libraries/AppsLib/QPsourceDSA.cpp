#include <UnisonDiag.h>

#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"
#include "TesterApi.h"
#include "StiUnits.h"
#include <iostream>
#include <iomanip>
#include "ds1621.h"

#include "DiagCommonSupport.h"

//This test will source a -20dBm level from the RF16 test rack and adjust the DSA's.
//The increment can be passed in. The default is 1dB.As the input DSA is increasing, the output DSA is decrementing.
//The measured value should stay the same. 
 

FloatS QPsourceDSATests(FloatS DSA_InIncrement, FloatS DSA_OutIncrement)
{
    BoolS               gain;
    FloatS              result, result1,result2,srcLevel;  
    UnsignedS		        Brick, Module, Slot;

    char                tStr[200];
    int				            tNum, count, sizeArray;
    float               dsa_in, dsa_out, expectedMeas;
    double              startFreq, stepFreq, firstStepFreq, stopFreq;

    PinM           InputJ7, InputJ8;
    PinML          rfMeasPort;
    //PinM   rf16MeasPort[4] = {GlobalPorts[0], GlobalPorts[3], GlobalPorts[1], GlobalPorts[2]}; // J1, J4, J2, J3

    InputJ7 = Globals::GetTesterPortPin("J7");												
    InputJ8 = Globals::GetTesterPortPin("J8");
    
    rfMeasPort = Globals::GetTesterPortPins("J1,J4,J2,J3");

    const char* str1[2] = {	"J7 -->",
                            "J8 -->"};

    const char* str2[4] = {"J1   ", "J4   ","J2   ","J3   "};

    const char* Headers[8] = {	"Freq[MHz]",
                                "DSAIn",
                                "DSAOut",
                                "J7 --> J1",
                                "J7 --> J4",
                                "J7 --> J2",
                                "J7 --> J3",
                                "J8 --> J1"	};
    const char* Comment = "";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPsourceDSATests_" + Globals::GetSerialNum() + ".txt"; 

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();

    tNum			= 100;
    startFreq		= 10.0e6;
    stepFreq		= 100.0e6;
    firstStepFreq	= 40.0e6;
    stopFreq		= 2.1e9;

    //sizeArray = int (((stopFreq - startFreq) / stepFreq) + 1);// just checking size  // + 1 to round Up??
    sizeArray = static_cast<int>((stopFreq - startFreq) / stepFreq + (stepFreq - 1) / stepFreq); // Rounded Up

    double  cgFreq[sizeArray];
    readSRCFrequencies(sizeArray, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies (build)

    // Determine Length Of Array
    FloatS increment = DSA_InIncrement;
    if(DSA_InIncrement < DSA_OutIncrement)
        increment = DSA_OutIncrement;

    FloatS2D    DSAvalue(/*(8 - 3) * */int(32 / increment) *sizeArray/*int(sizeArray / 10.0 + 9.0 / 10.0)*/, 8, 0); // 8 = Length of Headers.. 32 = dsa_out + dsa_in (default).. 10 = step in freqs

    gain = true;
    dsa_in = 0.0;
    dsa_out = 0.0;

    //Source a signal at J7 input. 
    // The paths tested will be thru the NBB400 -> PA and out the coupler at J1,2,3,4 

    //RFDIAG.CalibratePA(Brick, Module);   //Note the Triquint PA needs to be set to 180mA. 

    //Connect RF16 source to J7 , Connect RF16 measure ports to J1,2,3,4
    //
    //Using the following for dlogging
    double HLIM = -5.0;
    double LLIM = -11.0;

    srcLevel = -20.0;

    StiTesterApi::DLogTestTitle ("Start Source DSA In/Out Testing"); 

    // Test Port Reset
    RFDIAG.ResetPort(Brick, Module);
    BreakpointHere();

    for (int srcInputPath = 1; srcInputPath <= 2; ++srcInputPath)   // RF32 SRCA and SRCB J7,J8
    {
        for (int RF32MyMeasPort = 1; RF32MyMeasPort <= 4; ++RF32MyMeasPort ) // loop J1,J4,J2,J3
        {
            count = 0;
            for (int i = 0; i < sizeArray; i+=10 ) // Correct num freqs later  // DMS: Corrected To Fit 10Mhz..1010MHz..2010Mhz.....5010Mhz             
            {                    
                if(srcInputPath == 1)
                {
                    //Rf16ConnectSource(RF16_SOURCEA, InputJ7);  //connects RF16 Source port 2 to QuadPort Input J7
                   // Rf16SourceA(InputJ7, srcLevel, cgFreq[i]); 
               }
                else
                {
                    //Rf16ConnectSource(RF16_SOURCEA, InputJ8);  //connects RF16 Source port 4 to QuadPort Input J8
                    //Rf16SourceA(InputJ8, srcLevel, cgFreq[i]); 
                    gain = false;
                }
                expectedMeas = (-26.0-(i*0.17));
				expectedMeas = 0.0;
				//Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],expectedMeas,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR );                        

				dsa_in = 0.0;
				dsa_out = 0.0;
				RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
				TIME.Wait(25msec); 
				FloatS RefGain ; //= Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
				cout << "Expected Meas = " << expectedMeas << "    Actual Reference Power Measured = " << RefGain << endl;

				for(dsa_in = 0.25, dsa_out = 31.75; dsa_in <= 31.75, dsa_out >=0.25; dsa_in+=DSA_InIncrement, dsa_out -=DSA_OutIncrement)
                {                     
					HLIM = -(dsa_in + dsa_out) + 0.5;
					LLIM = -(dsa_in + dsa_out) - 0.5;

					RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
                    TIME.Wait(1msec);

					result1 = 1; //Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);
					result = result1-RefGain;

                    if (RF32MyMeasPort == 1)
                    {
                        DSAvalue[count][0] = cgFreq[i];
                        DSAvalue[count][1] = dsa_in;
                        DSAvalue[count][2] = dsa_out;
                    }
                    DSAvalue[count][4*(srcInputPath -1) + RF32MyMeasPort + 2] = result;
                    ++count;

                    sprintf(tStr,"%s %s DSAIn =  %8.2f DSAOut =  %8.2f %8.3f  MHz", str1[srcInputPath-1], str2[RF32MyMeasPort-1],dsa_in,dsa_out,cgFreq[i]/1e6);
                    StiTesterApi::DLog(tNum++, tStr, result, LLIM, HLIM, U_dB, Comment, Slot, 1, SITE1);                  
                }                
            }
            if((srcInputPath == 2) && (RF32MyMeasPort == 1)) //Only need to do one path to check DSA6
                break;
        }
		expectedMeas = -12.0;   // lower the range for Source B input, not using pre-amp

        //TIME.Wait(100msec); 
    }

    //Rf16SourceA(srcPort1, -100.0, 10.0e6); 
    //Rf16SourceA(srcPort2, -100.0, 10.0e6);
    WriteSVArray(DSAvalue, Headers, path + fname,"\t", false,  0);
    sprintf(tStr, " End of QuadPort Source DSA Tests");
    cout<<tStr<<endl;

    return UTL_VOID;
}


TMResultS QPsourceDSARamp(FloatS DSA_InIncrement, FloatS DSA_OutIncrement, BoolS PlotRamp)
{
    TMResultS           tst_rslt        = TM_FAIL;
	BoolS 				DSA_BIN 		= true;

    BoolS               gain;
    FloatS              result, result1,result2,srcLevel;  
    UnsignedS		    Brick, Module, Slot;

    char                tStr[200];
    int				            tNum, count, sizeArray;
    float               dsa_in, dsa_out, expectedMeas;
    double              startFreq, stepFreq, firstStepFreq, stopFreq;

    PinM           InputJ7, InputJ8;
    PinML          rfMeasPort;
    //PinM   rf16MeasPort[4] = {GlobalPorts[0], GlobalPorts[3], GlobalPorts[1], GlobalPorts[2]}; // J1, J4, J2, J3

    InputJ7 = Globals::GetTesterPortPin("J7");												
    InputJ8 = Globals::GetTesterPortPin("J8");
    
    rfMeasPort = Globals::GetTesterPortPins("J1,J4,J2,J3");

    const char* str1[2] = {	"J7 -->",
                            "J8 -->"};

    const char* str2[4] = {"J1   ", "J4   ","J2   ","J3   "};

    const char* Headers[8] = {	"Freq[MHz]",
                                "DSAIn",
                                "DSAOut",
                                "J7 --> J1",
                                "J7 --> J4",
                                "J7 --> J2",
                                "J7 --> J3",
                                "J8 --> J1"	};
    const char* Comment = "";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPsourceDSATests_" + Globals::GetSerialNum() + ".txt"; 

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();

    tNum			= 100;
    startFreq		= 10.0e6;
    stepFreq		= 100.0e6;
    firstStepFreq	= 40.0e6;
    stopFreq		= 2.1e9;

    //sizeArray = int (((stopFreq - startFreq) / stepFreq) + 1);// just checking size  // + 1 to round Up??
    sizeArray = static_cast<int>((stopFreq - startFreq) / stepFreq + (stepFreq - 1) / stepFreq); // Rounded Up

    double  cgFreq[sizeArray];
    readSRCFrequencies(sizeArray, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies (build)

    // Determine Length Of Array
    FloatS increment = DSA_InIncrement;
    if(DSA_InIncrement < DSA_OutIncrement)
        increment = DSA_OutIncrement;

    FloatS2D    DSAvalue(/*(8 - 3) * */int(32 / increment) *sizeArray/*int(sizeArray / 10.0 + 9.0 / 10.0)*/, 8, 0); // 8 = Length of Headers.. 32 = dsa_out + dsa_in (default).. 10 = step in freqs

    gain = true;
    dsa_in = 0.0;
    dsa_out = 0.0;

    //Source a signal at J7 input. 
    // The paths tested will be thru the NBB400 -> PA and out the coupler at J1,2,3,4 

    //RFDIAG.CalibratePA(Brick, Module);   //Note the Triquint PA needs to be set to 180mA. 

    //Connect RF16 source to J7 , Connect RF16 measure ports to J1,2,3,4
    //
    //Using the following for dlogging
    double HLIM = 0.0;
    double LLIM = 0.0;

	expectedMeas = 0.0;
    srcLevel = -20.0;

    StiTesterApi::DLogTestTitle ("Start Source DSA Ramp Testing"); 

    // Test Port Reset
    RFDIAG.ResetPort(Brick, Module);
    BreakpointHere();

    for (int srcInputPath = 1; srcInputPath <= 2; ++srcInputPath)   // RF32 SRCA and SRCB J7,J8
    {
        for (int RF32MyMeasPort = 1; RF32MyMeasPort <= 4; ++RF32MyMeasPort ) // loop J1,J4,J2,J3
        {
            count = 0;
            for (int i = 0; i < sizeArray; i+=10 ) // Correct num freqs later  // DMS: Corrected To Fit 10Mhz..1010MHz..2010Mhz.....5010Mhz             
            {                    
                if(srcInputPath == 1)
                {
                   // Rf16ConnectSource(RF16_SOURCEA, InputJ7);  //connects RF16 Source port 2 to QuadPort Input J7
                   // Rf16SourceA(InputJ7, srcLevel, cgFreq[i]); 
               }
                else
                {
                   // Rf16ConnectSource(RF16_SOURCEA, InputJ8);  //connects RF16 Source port 4 to QuadPort Input J8
                   // Rf16SourceA(InputJ8, srcLevel, cgFreq[i]); 
                    gain = false;
                }

                //Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],expectedMeas,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR );                        
				dsa_in = 0.0;
				dsa_out = 0.0;
				RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
				TIME.Wait(25msec); 
				FloatS RefGain ; //= Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
				cout << "Expected Meas = " << expectedMeas << "    Actual Reference Power Measured = " << RefGain << endl;
                for(dsa_in = 0.25; dsa_in <= 31.75; dsa_in+=DSA_InIncrement)
				{
					HLIM = -(dsa_in + dsa_out) + 0.5;
					LLIM = -(dsa_in + dsa_out) - 0.5;

					RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
					//expectedMeas = (-26.0-(i*0.17));

					TIME.Wait(1msec);
					result1 = 1 ;//Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
					result = result1-RefGain;

					if (RF32MyMeasPort == 1)
					{
						DSAvalue[count][0] = cgFreq[i];
						DSAvalue[count][1] = dsa_in;
						DSAvalue[count][2] = dsa_out;
					}
					DSAvalue[count][4*(srcInputPath -1) + RF32MyMeasPort + 2] = result;
					++count;

					sprintf(tStr,"%s %s DSAIn =  %8.2f DSAOut =  %8.2f %8.3f  MHz", str1[srcInputPath-1], str2[RF32MyMeasPort-1],dsa_in,dsa_out,cgFreq[i]/1e6);
					DSA_BIN &= StiTesterApi::DLog(tNum++, tStr, result, LLIM, HLIM, U_dB, Comment, Slot, 1, SITE1);
					cout << DSA_BIN;

				}
				dsa_in = 0.0;
				for(dsa_out = 31.75; dsa_out >=0.25;dsa_out -=DSA_OutIncrement)
				{
					HLIM = -(dsa_in + dsa_out) + 0.5;
					LLIM = -(dsa_in + dsa_out) - 0.5;
					RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
					//expectedMeas = (-26.0-(i*0.17));
						   
					TIME.Wait(1msec);
					result1 = 1; //Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
					result = result1-RefGain;

					if (RF32MyMeasPort == 1)
					{
						DSAvalue[count][0] = cgFreq[i];
						DSAvalue[count][1] = dsa_in;
						DSAvalue[count][2] = dsa_out;
					}
					DSAvalue[count][4*(srcInputPath -1) + RF32MyMeasPort + 2] = result;
					++count;

					sprintf(tStr,"%s %s DSAIn =  %8.2f DSAOut =  %8.2f %8.3f  MHz", str1[srcInputPath-1], str2[RF32MyMeasPort-1],dsa_in,dsa_out,cgFreq[i]/1e6);
					DSA_BIN &= StiTesterApi::DLog(tNum++, tStr, result, LLIM, HLIM, U_dB, Comment, Slot, 1, SITE1);                  
					cout << DSA_BIN;
				}
            }
            if((srcInputPath == 2) && (RF32MyMeasPort == 1)) //Only need to do one path to check DSA6
                break;
        }
        HLIM = -21.0;
        LLIM = -28.0;
		expectedMeas = -10.0;

        //TIME.Wait(100msec); 
    }

    //Rf16SourceA(srcPort1, -100.0, 10.0e6); 
    //Rf16SourceA(srcPort2, -100.0, 10.0e6);
    //WriteSVArray(DSAvalue, Headers, path + fname,"\t", false,  0);
    sprintf(tStr, " End of QuadPort Source DSA Ramp Tests");
    cout<<tStr<<endl;

	if (DSA_BIN)
        tst_rslt = TM_PASS;
	else
        tst_rslt = TM_FAIL;

	if(PlotRamp)
	{
		FloatS2D TempArray = S2D_Transpose(DSAvalue);
		GNUPlotSV       RampPlot("dsa_ramp","DSA Ramp");
		RampPlot.SetXLabel("DSA Setting");
		RampPlot.SetYLabel("Attenuation [dB]");
		RampPlot.SetPersist();

		FloatS2D PlotArray(5,128,0.0);
		PlotArray[0] = TempArray[1];

		RampPlot.PlotXY(PlotArray, Headers);

		RampPlot.Close();
	}

    return tst_rslt;
}

#if 0
TMResultS QPsourceDSA_Ramp(FloatS DSA_Increment, BoolS PlotRamp)
{
    TMResultS           tst_rslt        = TM_FAIL;
	BoolS 				DSA_BIN 		= true;

    FloatS              RefPower, DSA_MeasAttenution,srcLevel;  
    UnsignedS		    Brick, Module, Slot;

    char                tStr[200];
    int				    tNum, count, sizeArray;
    float               dsa_in, dsa_out, expectedMeas;
    double              startFreq, stepFreq, firstStepFreq, stopFreq;

	FloatS3D 			PlotArray(10,5,128,0.0);   // major dim is freq
												   // second dim is dsa
												   // third dim is dsa setting

    PinM           InputJ7, InputJ8;
    vector<PinM>   rf16MeasPort;
    //PinM   rf16MeasPort[4] = {GlobalPorts[0], GlobalPorts[3], GlobalPorts[1], GlobalPorts[2]}; // J1, J4, J2, J3

    InputJ7 = Globals::GetPort("J7");												
    InputJ8 = Globals::GetPort("J8");
    
    rf16MeasPort = Globals::GetPorts("J1,J4,J2,J3");

    const char* str1[2] = {	"J7 -->",
                            "J8 -->"};

    const char* str2[4] = {"J1   ", "J4   ","J2   ","J3   "};

    const char* Headers[8] = {	"Freq[MHz]",
                                "DSAIn",
                                "DSAOut",
                                "J7 --> J1",
                                "J7 --> J4",
                                "J7 --> J2",
                                "J7 --> J3",
                                "J8 --> J1"	};
    const char* Comment = "";

    StringS path = Globals::GetSavePath();
    StringS fname = "QPsourceDSATests_" + Globals::GetSerialNum() + ".txt"; 

    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();

    tNum			= 100;
    startFreq		= 10.0e6;
    stepFreq		= 100.0e6;
    firstStepFreq	= 40.0e6;
    stopFreq		= 2.1e9;

    //sizeArray = int (((stopFreq - startFreq) / stepFreq) + 1);// just checking size  // + 1 to round Up??
    sizeArray = static_cast<int>((stopFreq - startFreq) / stepFreq + (stepFreq - 1) / stepFreq); // Rounded Up

    double  cgFreq[sizeArray];
    readSRCFrequencies(sizeArray, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies (build)

    // Determine Length Of Array
    FloatS increment = DSA_InIncrement;
    if(DSA_InIncrement < DSA_OutIncrement)
        increment = DSA_OutIncrement;

    FloatS2D    DSAvalue(/*(8 - 3) * */int(32 / increment) *sizeArray/*int(sizeArray / 10.0 + 9.0 / 10.0)*/, 8, 0); // 8 = Length of Headers.. 32 = dsa_out + dsa_in (default).. 10 = step in freqs

    gain = true;
    dsa_in = 0.0;
    dsa_out = 0.0;

    //Source a signal at J7 input. 
    // The paths tested will be thru the NBB400 -> PA and out the coupler at J1,2,3,4 

    //RFDIAG.CalibratePA(Brick, Module);   //Note the Triquint PA needs to be set to 180mA. 

    //Connect RF16 source to J7 , Connect RF16 measure ports to J1,2,3,4
    //
    //Using the following for dlogging
    double HLIM = 0.0;
    double LLIM = 0.0;

	expectedMeas = 0.0;
    srcLevel = -20.0;

    StiTesterApi::DLogTestTitle ("Start Source DSA Ramp Testing"); 

    // Test Port Reset
    RFDIAG.ResetPort(Brick, Module);
    BreakpointHere();
	IntS PlotColCount = 0;

    for (int srcInputPath = 1; srcInputPath <= 2; ++srcInputPath)   // RF32 SRCA and SRCB J7,J8
    {
        for (int RF32MyMeasPort = 1; RF32MyMeasPort <= 4; ++RF32MyMeasPort ) // loop J1,J4,J2,J3
        {
            count = 0;
            for (int i = 0; i < sizeArray; i+=10 ) // Correct num freqs later  // DMS: Corrected To Fit 10Mhz..1010MHz..2010Mhz.....5010Mhz             
            {                    
                if(srcInputPath == 1)
                {
                    Rf16ConnectSource(RF16_SOURCEA, InputJ7);  //connects RF16 Source port 2 to QuadPort Input J7
                    Rf16SourceA(InputJ7, srcLevel, cgFreq[i]); 
               }
                else
                {
                    Rf16ConnectSource(RF16_SOURCEA, InputJ8);  //connects RF16 Source port 4 to QuadPort Input J8
                    Rf16SourceA(InputJ8, srcLevel, cgFreq[i]); 
                    gain = false;
                }

                Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],expectedMeas,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR );                        
				dsa_in = 0.0;
				dsa_out = 0.0;
				RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
				TIME.Wait(25msec); 
				FloatS RefGain = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
				cout << "Expected Meas = " << expectedMeas << "    Actual Reference Power Measured = " << RefGain << endl;
                for(dsa_in = 0.25; dsa_in <= 31.75; dsa_in+=DSA_InIncrement)
				{
					HLIM = -(dsa_in + dsa_out) + 0.5;
					LLIM = -(dsa_in + dsa_out) - 0.5;

					RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
					//expectedMeas = (-26.0-(i*0.17));

					TIME.Wait(1msec);
					result1 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
					result = result1-RefGain;

					if (RF32MyMeasPort == 1)
					{
						DSAvalue[count][0] = cgFreq[i];
						DSAvalue[count][1] = dsa_in;
						DSAvalue[count][2] = dsa_out;
					}
					DSAvalue[count][4*(srcInputPath -1) + RF32MyMeasPort + 2] = result;
					++count;

					sprintf(tStr,"%s %s DSAIn =  %8.2f DSAOut =  %8.2f %8.3f  MHz", str1[srcInputPath-1], str2[RF32MyMeasPort-1],dsa_in,dsa_out,cgFreq[i]/1e6);
					DSA_BIN &= StiTesterApi::DLog(tNum++, tStr, result, LLIM, HLIM, U_dB, Comment, Slot, 1, SITE1);
					//cout << DSA_BIN;

				}
				dsa_in = 0.0;
				for(dsa_out = 31.75; dsa_out >=0.25;dsa_out -=DSA_OutIncrement)
				{
					HLIM = -(dsa_in + dsa_out) + 0.5;
					LLIM = -(dsa_in + dsa_out) - 0.5;
					RFDIAG.SetPortSrc(Brick, Module, RF_PORT_SRC_MODE(srcInputPath), dsa_in, gain, RF32MyMeasPort, dsa_out);
					//expectedMeas = (-26.0-(i*0.17));
						   
					TIME.Wait(1msec);
					result1 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
					result = result1-RefGain;

					if (RF32MyMeasPort == 1)
					{
						DSAvalue[count][0] = cgFreq[i];
						DSAvalue[count][1] = dsa_in;
						DSAvalue[count][2] = dsa_out;
					}
					DSAvalue[count][4*(srcInputPath -1) + RF32MyMeasPort + 2] = result;
					++count;

					sprintf(tStr,"%s %s DSAIn =  %8.2f DSAOut =  %8.2f %8.3f  MHz", str1[srcInputPath-1], str2[RF32MyMeasPort-1],dsa_in,dsa_out,cgFreq[i]/1e6);
					DSA_BIN &= StiTesterApi::DLog(tNum++, tStr, result, LLIM, HLIM, U_dB, Comment, Slot, 1, SITE1);                  
					cout << DSA_BIN;
				}
            }
            if((srcInputPath == 2) && (RF32MyMeasPort == 1)) //Only need to do one path to check DSA6
                break;
        }
        HLIM = -21.0;
        LLIM = -28.0;
		expectedMeas = -10.0;

        //TIME.Wait(100msec); 
    }

    //Rf16SourceA(srcPort1, -100.0, 10.0e6); 
    //Rf16SourceA(srcPort2, -100.0, 10.0e6);
    //WriteSVArray(DSAvalue, Headers, path + fname,"\t", false,  0);
    sprintf(tStr, " End of QuadPort Source DSA Ramp Tests");
    cout<<tStr<<endl;

	if (DSA_BIN)
        tst_rslt = TM_PASS;
	else
        tst_rslt = TM_FAIL;

	if(PlotRamp)
	{
		FloatS2D TempArray = S2D_Transpose(DSAvalue);
		GNUPlotSV       RampPlot("dsa_ramp","DSA Ramp");
		RampPlot.SetXLabel("DSA Setting");
		RampPlot.SetYLabel("Attenuation [dB]");
		RampPlot.SetPersist();

		FloatS2D PlotArray(5,128,0.0);
		PlotArray[0] = TempArray[1];

		IFPlot.PlotXY(PlotArray, Headers);

		RampPlot.Close();
	}

    return tst_rslt;
}
#endif 
