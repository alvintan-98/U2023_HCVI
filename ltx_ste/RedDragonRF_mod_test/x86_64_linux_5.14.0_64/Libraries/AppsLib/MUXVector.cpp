#include <UnisonDiag.h>
#include "RF32.h"
//#include <iostream>
//#include <iomanip>
//#include "TesterApi.h"
//#include "StiUnits.h"
//#include "Common_Utils.h"
#include "DiagCommonSupport.h"
//#include "NetworkAnalyzer.h"
#include <iostream>
#include <iomanip>
using namespace std;

TMResultS MUXVector()
{   
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";

    UnsignedS       TNum = TESTNUM_MUX_VECTOR;

    const char*     MUX_termination_modes[] = {"Terminated", "Amp_On", "Amp_Off"};
    StringS1D       MUX_Termination_Modes(MUX_termination_modes);

    const char*     MUX_source_outputs[] = {"J1", "J2", "J3", "J4"};
    StringS1D       MUX_Source_Outputs(MUX_source_outputs);

    StringS1D TestNames(1);
    TestNames = "MUXVector_";

    StringS1D FreqFiles;
    FreqFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    FreqAndLimits = Globals::ReadSrcFile(FreqFiles[0]);    // Get Limits file to get number of freqs to build other arrays

    FloatS2D        Output_Return_Loss(FreqAndLimits.GetSize(2), MUX_Source_Outputs.GetSize()+1, 0.0);
    StringS1D       Headers(MUX_Source_Outputs.GetSize() + 1);
    Headers[0] = "Freq [MHz]";
    
    UnsignedS BRICK = Globals::GetBrick();//4;  
    UnsignedS MUX = Globals::GetModule();//1; 
    
    RF_ModTest_Reset_RF32Tester();
    RFDIAG.ResetMux (BRICK, MUX);
    
    RFDIAG.SetMuxOutputTerminated(BRICK, MUX, BoolS1D(4, true));
    
    for (UnsignedS MUX_Termination_Mode_Index = 0;  MUX_Termination_Mode_Index < MUX_Termination_Modes.GetSize(); ++MUX_Termination_Mode_Index )	
    {
        StringS MUX_Termination_Mode = MUX_Termination_Modes[MUX_Termination_Mode_Index];
        if (MUX_Termination_Mode == "Terminated")
            RFDIAG.SetMuxOutputTerminated (BRICK, MUX, BoolS1D(4,true));
        else if (MUX_Termination_Mode == "Amp_On")
            RFDIAG.SetMuxOutput (BRICK, MUX, BoolS1D(4,true), 0.0, true);
        else if (MUX_Termination_Mode == "Amp_Off")
            RFDIAG.SetMuxOutput (BRICK, MUX, BoolS1D(4,true), 0.0, false);
        RFDIAG.DumpMux(BRICK, MUX);
        for (UnsignedS MUX_Source_Output_Index = 0;  MUX_Source_Output_Index < MUX_Source_Outputs.GetSize(); ++MUX_Source_Output_Index )
        {
            StringS MUX_Source_Output = MUX_Source_Outputs[MUX_Source_Output_Index];
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);

            TNum = TESTNUM_MUX_VECTOR + (MUX_Termination_Mode_Index * 10 * TESTNUM_BASE_INCREMENT)
                + (MUX_Source_Output_Index * TESTNUM_BASE_INCREMENT) ;

            Headers[MUX_Source_Output_Index + 1] = MUX_Source_Output;

            DLOG.Text("");
            DLOG.Text("Testing Return Loss of MUX Output Path [" + MUX_Source_Output_Index + "], with Output Mode: "
                      + MUX_Termination_Mode);
            DLOG.Text("");

            for (UnsignedS Freq_Index = 0;  Freq_Index < FreqAndLimits.GetSize(2); ++Freq_Index )
            {
                FloatS      Freq  = FreqAndLimits[Freq_Index][0];
                Output_Return_Loss[Freq_Index][0] = Freq;
                
                
                RF.DefineSetup("QP_Vector",RF_Tester_Measure_Port,RF_MEASURE_VECTOR);           
              
					       RF.ResolveSetup("QP_Vector");
                           
        	        if (!RFDIAG.GetSetupResolved())
                    {
                        cout << "bad setup" << endl;
                        throw std::exception();
                    }                           
                           
                RF.SelectSetup( "QP_Vector");    

//                Rf16MeasureReturnLossSetup(RF_Tester_Measure_Port, -15.0, Freq, RF16_1KHZ_BW, false);


                RF.SetMeasure1PortVector(RF_Tester_Measure_Port, -15.0,Freq ,0, 512);
                               
                RF.Prepare();
                RF.StartMeasure (RF_Tester_Measure_Port);
                TIME.Wait(25msec);
               
               
                FloatM1D S11;
                
                RF.Read1PortVector(RF_Tester_Measure_Port, RF_VECTOR_LOG_POLAR, S11, UTL_VOID);
                FloatS ReturnLoss = S11[SITE_1][0];
                TIME.Wait(25msec);
                //float returnloss[2];
                
                
//                Rf16MeasureReturnLoss(RF_Tester_Measure_Port, RF16_RLDB, returnloss, false);

                //FloatS ReturnLoss = returnloss[0];

                Output_Return_Loss[Freq_Index][MUX_Source_Output_Index+1] = ReturnLoss;

                TestName = "[" + MUX_Source_Output + "] @ " + (Freq/1e6).GetText() + "MHz, " + MUX_Termination_Mode;

                FloatS LLIM = FreqAndLimits[Freq_Index][1];
                FloatS HLIM = FreqAndLimits[Freq_Index][2];
                
            if (MUX_Termination_Mode_Index == 1)
            {
            if(Freq > 6e9)
            {
                LLIM = -200;
                HLIM = -6;
             }
             }
                DLOG.Value(ReturnLoss, LLIM, HLIM, "dB",TestName, bin, Test_Failed, ++TNum);
                TIME.Wait(0.0);
            }
            TIME.Wait(0.0);
        }

        StringS OutputFileName = "";
        OutputFileName = Globals::GetSavePath() + TestNames[0] + MUX_Termination_Mode + "_" + Globals::GetSerialNum() + ".txt";
        WriteSVArray(Output_Return_Loss, Headers, OutputFileName);
        DLOG.Text("");
        DLOG.Text("Split/Mux Vector Data Saved");
        DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");
    }
    
    RFDIAG.ResetMux (BRICK, MUX);
    RF_ModTest_Reset_RF32Tester();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;
    
    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Vector Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}

TMResultS MUXVector_old(FloatS startFreq, FloatS stepFreq, FloatS firstStepFreq, FloatS stopFreq)
{   
	TMResultS       TestResult        = TM_PASS;
	BoolM           Test_Failed     = false;
	StringS 		bin = "Fail";

    UnsignedS       TNum = TESTNUM_MUX_VECTOR;

	double	result1;
	char	tStr[200];
	int		i = 0;  // Initialized to avoid array index error
	//int		tNum =8000;
	int numCWFreqs = int (((stopFreq-startFreq)/stepFreq)+1);// just checking size
	float rl[2];
	double  cgFreq[numCWFreqs];
	const char* Comment = "Return Loss";
	vector<RF_PORT> port;
	
	FloatS2D	s11Term(numCWFreqs,4,0);
	FloatS2D	s11Save;
	FloatS2D	s11Gain(numCWFreqs,4,0);
	FloatS2D	s11Bypass(numCWFreqs,4,0);
	
	UnsignedS BRICK = Globals::GetBrick();//4;  
	UnsignedS MUX = Globals::GetModule();//1; 
	s11Save.Resize(numCWFreqs, 5);
	
	
	RFMuxModeS	MuxInputModes[4] =  {RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_2TONE };
	readSRCFrequencies(numCWFreqs, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies
	RFDIAG.SetMuxOutputTerminated(BRICK, MUX, BoolS1D(4, true));
	
	StringS		FilenameRoot = Globals::GetSavePath() + "MUXVector_" + Globals::GetSerialNum() + "_";
	StringS		Filename;
	StringS1D	Headers(5);
	Headers[0]  = "Freq [MHz]Freq [MHz]";

	for (IntS MuxInputMode = 0; MuxInputMode < 4; ++MuxInputMode)
	{
		Headers[MuxInputMode+1] = MuxInputModes[MuxInputMode].GetText();
	}

	port = Globals::GetPorts("J1,J2,J3,J4");

	// MUX TERMINATED //


	for ( i = 0; i < numCWFreqs; i++ )	
	{	
		s11Save[i][0] = cgFreq[i];
		for (short p = 1 ; p <= 4 ; p++)
		{
			
			//RF_PORT port[] = { RF_PORT1, RF_PORT3, RF_PORT5, RF_PORT7 };
			//RF_PORT port[]= Globals::GetPorts("J1,J4,J2,J3");
//			Rf16MeasureReturnLossSetup(port[p-1], -15.0, cgFreq[i],RF16_1KHZ_BW,false);
			TIME.Wait(25msec);
			
//			Rf16MeasureReturnLoss(port[p-1], RF16_RLDB, rl,false);
			
			s11Term[i][p-1] = rl[0];
			result1 = rl[0];
			s11Save[i][p] = rl[0];
			
			sprintf(tStr,"(J%d) S11  @ %8.3f MHz (Terminated)   ", p, cgFreq[i]/1e6 );
			
			//StiTesterApi::DLog(tNum++,tStr,result1,-80.0,-12.0,U_dB, Comment,231,1,SITE1);
			DLOG.Value(FloatS(result1),-200.0,-12.0, "dB", StringS(tStr), bin, Test_Failed, ++TNum);
		
		
		}
		if(cgFreq[i] >=6.0e9)  //don't go above 6Ghz 
		break;
		// cout << endl;
		
	}
            
	Filename = FilenameRoot + "Terminated.txt";
	if(1)
		cout << "To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " << Filename << endl;
	WriteSVArray(s11Save, Headers, Filename,"\t", false,  0);

	// MUX WITH GAIN//


	for ( i = 0; i < numCWFreqs; i++ )	
	{	
		s11Save[i][0] = cgFreq[i];
		for (short p = 1 ; p <= 4 ; p++)
		{
			RFDIAG.SetMuxOutput(BRICK, MUX, p, 30, TRUE);  //Gain Setting
			
			//RF_PORT port[] = { RF_PORT1, RF_PORT3, RF_PORT5, RF_PORT7 };
//			Rf16MeasureReturnLossSetup(port[p-1], -15.0, cgFreq[i],RF16_1KHZ_BW,false);
			TIME.Wait(25msec);
			
//			Rf16MeasureReturnLoss(port[p-1], RF16_RLDB, rl,false);
			
			s11Gain[i][p-1] = rl[0];
			result1 = rl[0];
			s11Save[i][p] = rl[0];
			
			
			sprintf(tStr,"(J%d) S11  @ %8.3f MHz  (Gain)  ", p, cgFreq[i]/1e6 );
			//StiTesterApi::DLog(tNum++,tStr,result1,-80.0,-12.0,U_dB, Comment,231,1,SITE1);
			DLOG.Value(FloatS(result1),-200.0,-12.0, "dB", StringS(tStr), bin, Test_Failed, ++TNum);
		
	
		}
			if(cgFreq[i] >=6.0e9)  //don't go above 6Ghz 
			break;
	
	
	}
			Filename = FilenameRoot + "Gain.txt";
			if(1)
				cout << "To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " << Filename << endl;
			WriteSVArray(s11Save, Headers, Filename,"\t", false,  0);

	// MUX BYpass //


	for ( i = 0; i < numCWFreqs; i++ )	
	{	
		s11Save[i][0] = cgFreq[i];
		for (short p = 1 ; p <= 4 ; p++)
		{
			RFDIAG.SetMuxOutput(BRICK, MUX, p, 30, FALSE);  //Bypass Setting
			
			//RF_PORT port[] = { RF_PORT1, RF_PORT3, RF_PORT5, RF_PORT7 };
//			Rf16MeasureReturnLossSetup(port[p-1], -15.0, cgFreq[i],RF16_1KHZ_BW,false);
			TIME.Wait(25msec);
			
//			Rf16MeasureReturnLoss(port[p-1], RF16_RLDB, rl,false);
			
			s11Bypass[i][p-1] = rl[0];
			result1 = rl[0];
			s11Save[i][p] = rl[0];
			
			
			sprintf(tStr,"(J%d) S11  @ %8.3f MHz  (Bypass)  ", p, cgFreq[i]/1e6 );
			//StiTesterApi::DLog(tNum++,tStr,result1,-80.0,-12.0,U_dB, Comment,231,1,SITE1);
			DLOG.Value(FloatS(result1),-200.0,-12.0, "dB", StringS(tStr), bin, Test_Failed, ++TNum);
			
		
		}
		if(cgFreq[i] >=6.0e9)  //don't go above 6Ghz 
		break;
	}
	Filename = FilenameRoot + "Bypass.txt";
	if(1)
		DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + Filename );
	WriteSVArray(s11Save, Headers, Filename);
	
	DLOG.Text("\n----End of Vector Tests----\n");

	if (Test_Failed == true)
		TestResult= TM_FAIL;    
	else
		TestResult= TM_PASS;

    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Vector Tests ");
    DLOG.Text(" Result: " + Test_Failed.GetText());
    DLOG.Text("");

	return TestResult;
}

