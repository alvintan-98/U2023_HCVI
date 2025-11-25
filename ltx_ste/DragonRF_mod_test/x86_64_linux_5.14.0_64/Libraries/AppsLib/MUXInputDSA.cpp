#include <UnisonDiag.h>
//#include "Rf16IDriver.h"
//#include "IDriver.h"
//#include "GpibIDriver.h"
#include "RF32.h"
//#include "mathConstants.h"
//#include <iostream>
//#include <iomanip>
//#include "TesterApi.h"
//#include "StiUnits.h"


#include "DiagCommonSupport.h"

#define DEBUG_MUX_DSA 0

//This test will source on one port and then vary the input DSA to verify the attenuation

TMResultS MUXInputDSA()
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    float           srcLevel;    
//    char			tStr[200];
//    int				i, k;
    UnsignedS       tNum = 7000;
    vector<RF16_PORT>       rf16MeasPort;
    
    RF16_PORT		srcPort, srcPort1, srcPort2;
    
    //RF16_PORT 		rf16MeasPort[4] = {RF16_PORT1, RF16_PORT3, RF16_PORT5, RF16_PORT7};
    
    rf16MeasPort = Globals::GetPorts("J1,J2,J3,J4");
    
    
    UnsignedS 		BRICK = Globals::GetBrick();//4; 
    UnsignedS 		MUX = Globals::GetModule();//1; 
    
    float  			DSAOut, dsaOut1,dsaOut2,dsaOut3,dsaOut4, deltaMeas;
    
    RFDIAG.ResetMux (BRICK, MUX);
    
    srcPort1 = Globals::GetPort("J5");//RF16_PORT2;												
    srcPort2 = Globals::GetPort("J8");//RF16_PORT8;
    srcLevel = -20.0;
    
    FloatS1D 		dsadB(128,0);
    FloatS1D 		OutDSA(4,-31.75);  //need a 4 element array to represent the 4 mux outdsa's 
    FloatS1D 		InDSA(2,-31.75);   //need a 2 element array to represent the 2 mux indsa's 
    FloatS1D        DSA_Settings(128,0.0);
    
    
    short 			RF32MyMeasPort;
    BoolS 			gain = true;  
    UnsignedS 		GainSelect;
    int 			inputPath; 
    IntS 			dsaIn; 
    FloatS 			setDsa;
    
    FloatS1D 		myfreqs(4,0.0);
    FloatS2D 		Data(5, 128, 0.0);
    
    StringS1D 		Headers(myfreqs.GetSize()+1);
    Headers[0]  	= "DSA_Setting";
    
    myfreqs[0] 		= 100.0e6;
    myfreqs[1] 		= 1000.0e6;
    myfreqs[2] 		= 2000.0e6;
    myfreqs[3] 		= 3000.0e6;
    
//    myfreqs[0] 		= 2950.0e6;
//    myfreqs[1] 		= 2999.0e6;
//    myfreqs[2] 		= 3001.0e6;
//    myfreqs[3] 		= 3050.0e6;
    
    double LLIM = -0.75;
    double HLIM = 0.75;
    
    FloatS ExpectedMeas = 0.0;

    for (UnsignedS DSA_Setting_Index = 0; DSA_Setting_Index < 128; DSA_Setting_Index++)
        DSA_Settings[DSA_Setting_Index] = 0.25 * DSA_Setting_Index;
    
    for (inputPath = 1, dsaIn =5 ; inputPath <=2, dsaIn <=6; inputPath++, dsaIn++)   // RF_MUX_INPUT_A 
    {
        
        for ( RF32MyMeasPort = 1; RF32MyMeasPort < 2; RF32MyMeasPort++ ) // loop J1 to J2
        {
            //DLOG.Text("Testing MUX DSA [" + dsaIn.GetText() + "]");

            for (GainSelect = 1; GainSelect <3; GainSelect++)
            {
                StringS GainModeStr;

                for ( UnsignedS Freq_Index = 0; Freq_Index < 4; Freq_Index++ ) // 
                {
                    TNum = TESTNUM_MUX_INPUT_DSA + ((inputPath-1) * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = myfreqs[Freq_Index];
                    RFDIAG.ResetMux (BRICK, MUX);
                    RF_ModTest_Reset_RFTester();
                    
                    FloatS1D Mux_Out_DSAs(4,31.75);
                    Mux_Out_DSAs = 31.75;
                    RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);
                    
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(1), 31.75);
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(2), 31.75);
                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);

                    //Data[i][0] = (myfreqs[i]/1.0e6);
                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";

                    if(inputPath == 1)
                    {
                        Rf16ConnectSource(RF16_SOURCEA, srcPort1);  //connects RF16 Source port 4 to Split Mux Input A
                        Rf16SourceA(srcPort1, srcLevel, Freq); 
                    }
                    else
                    {
                        Rf16ConnectSource(RF16_SOURCEA, srcPort2);  //connects RF16 Source port 2 to Split Mux Input A
                        Rf16SourceA(srcPort2, srcLevel, Freq); 
            
                    }
                    if (GainSelect == 2)
                    { 
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, TRUE);
                        ExpectedMeas = srcLevel;
                        GainModeStr = "Amp_On";
                    }
                    else
                    {
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, FALSE);
                        ExpectedMeas = srcLevel - 15.0;
                        GainModeStr = "Amp_Off";
                    }

                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);

                    Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],ExpectedMeas,Freq,RF16_3KHZ_BW,RF16_SCALAR );                        
                    
                    TIME.Wait(25msec);
                    FloatS RF_Measure_Level = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
                    
                    FloatS RF_Reference_Level = RF_Measure_Level;  //Reference Measure

                    DLOG.Text("");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Text("Testing MUX DSA [" + dsaIn.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <128; DSA_Setting_Index++)
                    {   
                        setDsa = DSA_Settings[DSA_Setting_Index];
                        if (RF32MyMeasPort == 1 && GainSelect == 1) 
                            Data[0][DSA_Setting_Index] = setDsa;
//                            Headers[k+1] = setDsa.GetText() + " dBm";
                        
                        RFDIAG.SetMuxInputDSA(BRICK, MUX, RF_MUX_MODE(inputPath), setDsa);
                        TIME.Wait(2msec);

                        RF_Measure_Level = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]); //Measure at J1 
                        
                        //gainB[DSA_Setting_Index] = result2-srcLevel;
                        deltaMeas = RF_Measure_Level - RF_Reference_Level;
                        dsadB[DSA_Setting_Index] = deltaMeas; 
                        TestName = "InputDSA [" + dsaIn.GetText() + "] Set to " + setDsa.GetText() + " @ " + (Freq/1e6).GetText() + "MHz";
                        //sprintf(tStr,"InputDSA(%d) Set to%8.3fdB @ %8.3f  MHz", static_cast<int>(dsaIn), static_cast<float>(setDsa),myfreqs[Freq_Index]/1.0e6);
                        //const char* Comment = "";
                        //StiTesterApi::DLog(tNum++,tStr,fabs(dsadB[k]),(setDsa+LLIM),(setDsa+HLIM),U_dB, Comment,231,1,SITE1);
                        DLOG.Value(FloatS(dsadB[DSA_Setting_Index]),FloatS(-setDsa+LLIM),FloatS(-setDsa+HLIM), "dB", TestName, bin, Test_Failed, TNum++);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = dsadB[DSA_Setting_Index] + setDsa;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "MUXInputDSA_" + GainModeStr + "_" + dsaIn.GetText() + "_"  + Globals::GetSerialNum() + ".txt";
                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("Source Gain Test Saved");
                DLOG.Text("To Plot:\n /u/alonks/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            }    //Gain Loop
            TIME.Wait(0.0);
        
        } // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 

    RFDIAG.ResetMux (BRICK, MUX);
    Rf16SourceA(srcPort1, -100.0, 10.0e6); 
    Rf16SourceA(srcPort2, -100.0, 10.0e6);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Input DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}



TMResultS MUXDsaRange()
{       
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS 		bin = "Fail";
    
    float	result, result1,result2,srcLevel,expected = -27.0;    
    char	tStr[200];
    int		i, k;
    int		tNum = 6000;
    double 	startFreq = 10.0e6;
    double 	stepFreq = 100.0e6;
    double 	firstStepFreq = 40.0e6;
    double 	stopFreq = 6.1e9;  //6.0e9;
    int 	sizeArray = int (((stopFreq-startFreq)/stepFreq)+1);// just checking size
    double  cgFreq[sizeArray];
    
    RF16_PORT	srcPort, measPort, termPort, srcPort1, srcPort2;
    
    //RF16_PORT 	rf16MeasPort[4] = {RF16_PORT1, RF16_PORT3, RF16_PORT5, RF16_PORT7};
    vector<RF16_PORT>       rf16MeasPort;
    rf16MeasPort = Globals::GetPorts("J1,J2,J3,J4");
    
    
    FloatS1D  	gainA(sizeArray,0),gainB(128,0), onedbA(sizeArray,0);
    FloatS2D 	dsadB(128,4,0);
    FloatS2D 	error(128,4,0);
    FloatS1D 	OutDSA(4,-31.75);	//need a 4 element array to represent the 4 mux outdsa's 
    UnsignedS 	BRICK = Globals::GetBrick();//4; 
    UnsignedS 	MUX = Globals::GetModule();//1; 
                                //UnsignedS RF32MyMeasPort;
    short 	RF32MyMeasPort;
    int 	inputPath; 
    float 	setDsa;
    BoolS 	gain = true;  
    UnsignedS GainSelect;
    
    StringS1D 		Headers(4);
    Headers[0]  = "";
    Headers[0]  = "Port 1";
    Headers[1]  = "Port 2";
    Headers[2]  = "Port 3";
    Headers[3]  = "Port 4";
    
    const char* 	inPath[2] = {"Input (J5)","Input (J8)"}; 
    const char* 	outPath[4] = {"(J1)","(J2)","(J3)","(J4)"};
    double 			LLIM = -0.5;
    double 			HLIM = 0.5;
    float 			dsaIn, DSAOut, dsaOut1,dsaOut2,dsaOut3,dsaOut4, deltaMeas;
    
    readSRCFrequencies(sizeArray, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies
    RFDIAG.ResetMux (BRICK, MUX);
    srcPort1 = Globals::GetPort("J5");//RF16_PORT2;												
    srcPort2 = Globals::GetPort("J8");//RF16_PORT8;
    srcLevel = -20.0;
    
    for (inputPath = 1; inputPath <2; inputPath++)   // RF_MUX_INPUT_A 
    {
    
        for ( RF32MyMeasPort = 1; RF32MyMeasPort <= 4; RF32MyMeasPort++ ) // loop J1 to J2
        {
            for (GainSelect = 1; GainSelect <2; GainSelect++)
            {
            
                for ( i = 11; i < 12; i++ ) // ~1.0 GHz 
                {
                    if(inputPath == 1)
                    {
                        Rf16ConnectSource(RF16_SOURCEA, srcPort1);  //connects RF16 Source port 4 to Split Mux Input A
                        Rf16SourceA(srcPort1, srcLevel, cgFreq[i]); 
                    }
                    else
                    {
                        Rf16ConnectSource(RF16_SOURCEA, srcPort2);  //connects RF16 Source port 2 to Split Mux Input A
                        Rf16SourceA(srcPort2, srcLevel, cgFreq[i]); 
                    }
                    
                    if (GainSelect == 2)
                    { 
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, TRUE);
                    }
                    else
                    
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, FALSE);
                                        
                        Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],srcLevel,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR );                        
                        
                        TIME.Wait(25msec);
                        result1 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);   //Connect RF16 meas port 3 to RF32 J1
                        
                        result = result1-srcLevel;  //Reference Measure
                    
                    for (setDsa =31.75, k = 0 ; setDsa<=0.25, k<128; setDsa-=0.25, k ++)
                    {
    
                        RFDIAG.SetMuxOutputDSA(BRICK, MUX, RF32MyMeasPort, setDsa);
                        Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],(expected-setDsa),cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR ); 
                        TIME.Wait(25msec);
                        result2 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]); //Measure at J1 
                        gainB[k] = result2-srcLevel;
                        deltaMeas = (result2-srcLevel)-result;
                        dsadB[k][RF32MyMeasPort-1] = deltaMeas; 
                        error[k][RF32MyMeasPort-1]= setDsa + deltaMeas;
                        
                        sprintf(tStr,"OutputDSA(%d) Set to%8.3fdB @ %8.3f  MHz", RF32MyMeasPort,setDsa,cgFreq[i]/1.0e6);
                        
                        const char* Comment = "";
                        //StiTesterApi::DLog(tNum++,tStr,abs(dsadB[k][RF32MyMeasPort-1]),(setDsa+LLIM),(setDsa+HLIM),U_dB, Comment,231,1,SITE1);
                        FloatS OutputDSAResult = abs(dsadB[k][RF32MyMeasPort-1]);
                        DLOG.Value(OutputDSAResult,FloatS(setDsa+LLIM),FloatS(setDsa+HLIM), "dB", StringS(tStr), bin, Test_Failed);
                        
                    }
                
                
                
                }// Frequency Loop
                
            } 	//Gain Loop
        
        }  	// Port Loop
    
    }    // Input loop 
    
    WriteSVArray(dsadB,Headers,Globals::GetSavePath()+ "MUXDsaRangeValue_" + Globals::GetSerialNum() + ".txt", "\t", false, 0);
    WriteSVArray(error,Headers,Globals::GetSavePath()+ "MUXDsaRangeError_" + Globals::GetSerialNum() + ".txt", "\t", false, 0);
    RFDIAG.ResetMux (BRICK, MUX);
    Rf16SourceA(srcPort1, -100.0, 10.0e6); 
    Rf16SourceA(srcPort2, -100.0, 10.0e6); 
    sprintf(tStr," End of Split/Mux DSA Atten Tests ");
    cout<<tStr<<endl;
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    return TestResult;
}

