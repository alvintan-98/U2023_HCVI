#include <UnisonDiag.h>

#include "RF32.h"
#include "RF32Globals.h"

#include "DiagCommonSupport.h"

#include "StepBusIo.h"
#include "MeterMan.h"
#include "InitTester.h"
#include "TesterApi.h"

#include "Generator.h"
#include "SpectrumAnalyzer.h"
#include "LabBrick/labbrick.h"
#include <iostream>
#include <iomanip>
using namespace std;

#define MUX_GAIN_DEBUG 0
#define USE_MODTEST_CALFACTORS_VECTOR 0
#define USE_MODTEST_CALFACTORS_SCALAR 1
#define USE_DDC_SWEEP_MODE 1

TMResultS MUXGain_Vector()
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    BoolS           UserQuit = false;
    UnsignedS       TNum = 0;

	UnsignedS 		Averages = 512;

    GNUPlotSV       MuxGainPlot_AMP_ON ("mux_gain_amp_on_vector", "MuxGain - AMP_ON - Vector");
    MuxGainPlot_AMP_ON.SetPersist();

    GNUPlotSV       MuxGainPlot_AMP_OFF("mux_gain_amp_off_vector", "MuxGain - AMP_OFF - Vector");
    MuxGainPlot_AMP_OFF.SetPersist();

    FloatS          Source_Level = 0.0;
    
    const char*     headers[] = {"Freq [MHz]", "J1", "J2", "J3", "J4" };
    StringS1D       Headers(headers);

    const char*     mux_source_inputs[] = {"J6","J8"};
    StringS1D       MUX_Source_Inputs(mux_source_inputs);
    
    const char*     MUX_gain_modes[] = {"Amp_Off","Amp_On"};
    StringS1D       MUX_Gain_Modes(MUX_gain_modes);
    
    const char*     MUX_source_outputs[] = {"J1","J2","J3","J4"};
    StringS1D       MUX_Source_Outputs(MUX_source_outputs);
    
	BoolS Persist_Mode = false;  // Keeps GNU plot window open after closing pipe

    StringS1D TestNames(MUX_Gain_Modes.GetSize());
    TestNames = "MUXGainVector_";

    TestNames += MUX_Gain_Modes;
    TestNames += "_";

    StringS1D FreqFiles;
    FreqFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    FreqAndLimits = Globals::ReadSrcFile(FreqFiles[0]);    // Get Limits file to get number of freqs to build other arrays

    FloatS2D        MUXGain_AMP_ON(5, FreqAndLimits.GetSize(2), 0.0), MUXGain_AMP_OFF(5, FreqAndLimits.GetSize(2), 0.0);
    FloatS1D        Freqs;
    FloatS1D        MUX_PathGain(FreqAndLimits.GetSize(2), 0.0);

    UnsignedS       BRICK = Globals::GetBrick();
    UnsignedS       MUX = Globals::GetModule();  
    
    BoolS           MUX_Gain = true;  //false;
    UnsignedS       GainSelect;
    
    UnsignedS Freq_Index_Start = 0;
    UnsignedS Freq_Index_Stop = FreqAndLimits.GetSize(2); //[Freq_Index][0]Freqs.GetSize();

	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
    Freq_Index_Stop = 120;
    Freq_Index_Start = 1;
    MUX_Source_Inputs.Resize(1);
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations
	//  HACK to limit vector tests to 6GHz  & Input A Only  due to vector calibration limitations


	Freqs = S2D_Transpose(FreqAndLimits)[0] / 1.0e6;
    MUXGain_AMP_ON[0]       = Freqs;
    MUXGain_AMP_OFF[0]      = Freqs;
    
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";

	RFDIAG.ResetMux (BRICK, MUX);
				 
	for (UnsignedS MUX_Source_Input_Index = 0; MUX_Source_Input_Index < MUX_Source_Inputs.GetSize() ; ++MUX_Source_Input_Index)
	{
		StringS MUX_Source_Input = MUX_Source_Inputs[MUX_Source_Input_Index];
		
		PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
		RF.DeleteSetup ("MuxGainVector");

					
		for (UnsignedS MUX_Source_Output_Index = 0; MUX_Source_Output_Index < MUX_Source_Outputs.GetSize(); ++MUX_Source_Output_Index)
		{
			StringS MUX_Source_Output = MUX_Source_Outputs[MUX_Source_Output_Index];

			PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);

			RF.DefineSetup("MuxGainVector",RF_Tester_Source_Port, RF_Tester_Measure_Port, RF_MEASURE_VECTOR);
			
			RF.ResolveSetup("MuxGainVector");
				
			if (!RFDIAG.GetSetupResolved())
			{
				cout << "MuxGainVector Setup:  bad setup" << endl;
				throw std::exception();
			}

			RF.SelectSetup("MuxGainVector");

			for (UnsignedS MUX_Gain_Mode_Index = 0; MUX_Gain_Mode_Index < MUX_Gain_Modes.GetSize(); ++MUX_Gain_Mode_Index)
			{
				TNum = TESTNUM_MUX_GAIN + (MUX_Source_Input_Index * 100 * TESTNUM_BASE_INCREMENT)
					+ (MUX_Source_Output_Index * 10 * TESTNUM_BASE_INCREMENT)
					+ (MUX_Gain_Mode_Index * TESTNUM_BASE_INCREMENT) ;

				StringS MUX_Gain_Mode = MUX_Gain_Modes[MUX_Gain_Mode_Index];
			
				if (MUX_Gain_Mode == "Amp_On")
					MUX_Gain = true;
				else
					MUX_Gain = false;

				FreqAndLimits = Globals::ReadSrcFile(FreqFiles[MUX_Gain_Mode_Index]);

				RFDIAG.ResetMux (BRICK, MUX);

				if(MUX_Source_Input == "J5")
					RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
				else
					RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_B, 0.0);

				RFDIAG.SetMuxOutput (BRICK, MUX, MUX_Source_Output_Index + 1, 0.0, BoolS(MUX_Gain_Mode_Index));

				FloatS1D Mux_Out_DSAs(4,31.75);
				Mux_Out_DSAs = 31.75;
				Mux_Out_DSAs[MUX_Source_Output_Index] = 0.0;
				RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);

				if(MUX_GAIN_DEBUG)
					RFDIAG.DumpMux(BRICK, MUX);

				TIME.Wait(1msec);

				DLOG.Text("");
				DLOG.Text("Testing MUX Input Path using 2-Port Vector  [" + MUX_Source_Input + "] -> [" + MUX_Source_Output 
						  + "] with Gain Mode [" + MUX_Gain_Mode + "]");
				DLOG.Text("");

				FloatS      Max_Expected_Gain = MATH.Max(S2D_Transpose(FreqAndLimits)[2]);
                
       if(USE_DDC_SWEEP_MODE)
       {
		 	FloatS1D DDC_Freqs = Freqs.Slice(Freq_Index_Start, Freq_Index_Stop-1) * 1e6;
            RF.SetMeasure2PortVector ( RF_Tester_Source_Port, RF_Tester_Measure_Port, Source_Level, DDC_Freqs, 0.0, Averages);
            RF.Prepare();
            
            TIME.Wait(1msec);

            RF.StartMeasure(RF_Tester_Source_Port);

            TIME.Wait(1msec);

            FloatM2D My2PortData, My2PortSimData;

            RF.Read2PortVector( RF_Tester_Source_Port, RF_Tester_Measure_Port, RF_VECTOR_CARTESIAN, My2PortData, My2PortSimData);

     UnsignedS S_Param_Index = 0;
			for (UnsignedS Freq_Index = Freq_Index_Start; Freq_Index < Freq_Index_Stop; ++Freq_Index)
			{
				FloatS      Freq  = FreqAndLimits[Freq_Index][0];
				FloatS      Measured_Power_Level = -200.0;
				FloatM      MeasuredLevel = -200;
				
				FloatS      Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
				FloatS      Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Output);
				
				FloatS1D S_Params = My2PortData[SITE_1][0].Slice(S_Param_Index*8, (S_Param_Index*8) + 7);
				
				FloatS   S11_R = S_Params[0];
				FloatS   S11_I = S_Params[1];
				FloatS   S11_MAG = MATH.Sqrt((S11_R*S11_R) + (S11_I*S11_I));
				FloatS   S11_ANG = MATH.ATan2(S11_I, S11_R);
				FloatS   S11_dB = 20.0 * MATH.Log(S11_MAG);
				
				FloatS   S21_R = S_Params[2];
				FloatS   S21_I = S_Params[3];
				FloatS   S21_MAG = MATH.Sqrt((S21_R*S21_R) + (S21_I*S21_I));
				FloatS   S21_ANG = MATH.ATan2(S21_I, S21_R);
				FloatS   S21_dB = 20.0 * MATH.Log(S21_MAG);
				
				FloatS   S12_R = S_Params[4];
				FloatS   S12_I = S_Params[5];
				FloatS   S12_MAG = MATH.Sqrt((S12_R*S12_R) + (S12_I*S12_I));
				FloatS   S12_ANG = MATH.ATan2(S12_I, S12_R);
				FloatS   S12_dB = 20.0 * MATH.Log(S12_MAG);
				
				FloatS   S22_R = S_Params[6];
				FloatS   S22_I = S_Params[7];
				FloatS   S22_MAG = MATH.Sqrt((S22_R*S22_R) + (S22_I*S22_I));
				FloatS   S22_ANG = MATH.ATan2(S22_I, S22_R);
				FloatS   S22_dB = 20.0 * MATH.Log(S22_MAG);
				
				FloatS   Fixture_and_DUT_Gain = S21_dB;
				
        if(!USE_MODTEST_CALFACTORS_VECTOR)
        {
            Source_CalFactor = 0.0;
            Measure_CalFactor = 0.0;
            //cout << "**********WARNING: USING ZERO MODTEST CALFACTORS**********" << endl;
        }
        
       FloatS	 Fixture_Loss = Measure_CalFactor + Source_CalFactor;

				FloatS   Measured_Gain = Fixture_and_DUT_Gain  + Fixture_Loss;
				
				//sprintf(tStr,"%s    %s    %s    %8.3f  MHz", inMode[inputPath-1],portMode[RF32MyMeasPort-1],gainMode[GainSelect-1],cgFreq[i]/1e6);
				TestName = "Path Gain [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "], " + MUX_Gain_Mode + ", Freq = " + (Freq/1e6).GetText() + "MHz";
				MUX_PathGain[Freq_Index] = Measured_Gain;
				
				if(MUX_GAIN_DEBUG)
				{
					DLOG.Text("            Source_Level = " + Source_Level.GetText());
					DLOG.Text("        Source_CalFactor = " + Source_CalFactor.GetText());
					DLOG.Text("       Measure_CalFactor = " + Measure_CalFactor.GetText());
					DLOG.Text("    Fixture_and_DUT_Gain = " + Fixture_and_DUT_Gain.GetText());
					DLOG.Text("            Fixture_Loss = " + Fixture_Loss.GetText());
					DLOG.Text("           Measured_Gain = " + Measured_Gain.GetText());
					DLOG.Text("       Max_Expected_Gain = " + Max_Expected_Gain.GetText());
				}
				
				FloatS LLIM = FreqAndLimits[Freq_Index][1];
				FloatS HLIM = FreqAndLimits[Freq_Index][2];
				
				DLOG.Value(MUX_PathGain[Freq_Index],LLIM,HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                
       ++S_Param_Index;

				TIME.Wait(0.0);
			}    // Frequency Loop
       
       }   // if USE_DDC_SWEEP_MODE
       else
       {
                    for (UnsignedS Freq_Index = Freq_Index_Start; Freq_Index < Freq_Index_Stop; ++Freq_Index)
                    {
                        FloatS      Freq  = FreqAndLimits[Freq_Index][0];
                        FloatS      Measured_Power_Level = -200.0;
                        FloatM      MeasuredLevel = -200;

                        FloatS      Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
                        FloatS      Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Output);

                        RF.SetMeasure2PortVector ( RF_Tester_Source_Port, RF_Tester_Measure_Port, Source_Level, Freq, 0.0, Averages);
                        RF.Prepare();
                        
                        TIME.Wait(1msec);

                        RF.StartMeasure(RF_Tester_Source_Port);

                        TIME.Wait(1msec);

                        FloatM2D My2PortData, My2PortSimData;

                        RF.Read2PortVector( RF_Tester_Source_Port, RF_Tester_Measure_Port, RF_VECTOR_CARTESIAN, My2PortData, My2PortSimData);

                        FloatS1D S_Params = My2PortData[SITE_1][0];

                        FloatS   S11_R = S_Params[0];
                        FloatS   S11_I = S_Params[1];
                        FloatS   S11_MAG = MATH.Sqrt((S11_R*S11_R) + (S11_I*S11_I));
                        FloatS   S11_ANG = MATH.ATan2(S11_I, S11_R);
                        FloatS   S11_dB = 20.0 * MATH.Log(S11_MAG);

                        FloatS   S21_R = S_Params[2];
                        FloatS   S21_I = S_Params[3];
                        FloatS   S21_MAG = MATH.Sqrt((S21_R*S21_R) + (S21_I*S21_I));
                        FloatS   S21_ANG = MATH.ATan2(S21_I, S21_R);
                        FloatS   S21_dB = 20.0 * MATH.Log(S21_MAG);

                        FloatS   S12_R = S_Params[4];
                        FloatS   S12_I = S_Params[5];
                        FloatS   S12_MAG = MATH.Sqrt((S12_R*S12_R) + (S12_I*S12_I));
                        FloatS   S12_ANG = MATH.ATan2(S12_I, S12_R);
                        FloatS   S12_dB = 20.0 * MATH.Log(S12_MAG);

                        FloatS   S22_R = S_Params[6];
                        FloatS   S22_I = S_Params[7];
                        FloatS   S22_MAG = MATH.Sqrt((S22_R*S22_R) + (S22_I*S22_I));
                        FloatS   S22_ANG = MATH.ATan2(S22_I, S22_R);
                        FloatS   S22_dB = 20.0 * MATH.Log(S22_MAG);

                        FloatS   Fixture_and_DUT_Gain = S21_dB;
                        
                        if(!USE_MODTEST_CALFACTORS_VECTOR)
                        {
                            Source_CalFactor = 0.0;
                            Measure_CalFactor = 0.0;
                            //cout << "**********WARNING: USING ZERO MODTEST CALFACTORS**********" << endl;
                        }

                        FloatS	 Fixture_Loss = Measure_CalFactor + Source_CalFactor;

                        FloatS   Measured_Gain = Fixture_and_DUT_Gain  + Fixture_Loss;
                        
                        //sprintf(tStr,"%s    %s    %s    %8.3f  MHz", inMode[inputPath-1],portMode[RF32MyMeasPort-1],gainMode[GainSelect-1],cgFreq[i]/1e6);
                        TestName = "Path Gain [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "], " + MUX_Gain_Mode + ", Freq = " + (Freq/1e6).GetText() + "MHz";
                        MUX_PathGain[Freq_Index] = Measured_Gain;

                        if(MUX_GAIN_DEBUG)
                        {
                            DLOG.Text("            Source_Level = " + Source_Level.GetText());
                            DLOG.Text("        Source_CalFactor = " + Source_CalFactor.GetText());
                            DLOG.Text("       Measure_CalFactor = " + Measure_CalFactor.GetText());
                            DLOG.Text("    Fixture_and_DUT_Gain = " + Fixture_and_DUT_Gain.GetText());
                            DLOG.Text("            Fixture_Loss = " + Fixture_Loss.GetText());
                            DLOG.Text("           Measured_Gain = " + Measured_Gain.GetText());
                            DLOG.Text("       Max_Expected_Gain = " + Max_Expected_Gain.GetText());
                        }

                        FloatS LLIM = FreqAndLimits[Freq_Index][1];
                        FloatS HLIM = FreqAndLimits[Freq_Index][2];

                        DLOG.Value(MUX_PathGain[Freq_Index],LLIM,HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                        TIME.Wait(0.0);
                    }    // Frequency Loop
       
       }   // if USE_DDC_SWEEP_MODE else
				
				if(MUX_Gain_Mode == "Amp_On")
					MUXGain_AMP_ON[MUX_Source_Output_Index + 1] = MUX_PathGain;
				else
					MUXGain_AMP_OFF[MUX_Source_Output_Index + 1] = MUX_PathGain;
					
				TIME.Wait(0.0);
			}     // Gain Mode Loop
			TIME.Wait(0.0);
		} 		//Output Loop

		StringS OutputFileName = "";
		OutputFileName = Globals::GetSavePath() + TestNames[0] + "Vector_" + Globals::GetSerialNum() 
			+ "_" + MUX_Source_Input + "_" + GetDateTimeString() + ".txt";
		MuxGainPlot_AMP_OFF.PlotXY(MUXGain_AMP_OFF, Headers + "/" + MUX_Source_Input);
		WriteSVArray(MUXGain_AMP_OFF, Headers, OutputFileName);
		DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
		
		OutputFileName = Globals::GetSavePath() + TestNames[1] + "Vector_" + Globals::GetSerialNum() 
			+ "_" + MUX_Source_Input + "_" + GetDateTimeString() + ".txt";
		MuxGainPlot_AMP_ON.PlotXY(MUXGain_AMP_ON, Headers + "/" + MUX_Source_Input );
		WriteSVArray(MUXGain_AMP_ON, Headers, OutputFileName);
		DLOG.Text("\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);

		TIME.Wait(0.0);
	}    // Input loop 
    

    TIME.Wait(0.0);

    MUXGain_AMP_OFF = S2D_Transpose(MUXGain_AMP_OFF);
    MUXGain_AMP_ON  = S2D_Transpose(MUXGain_AMP_ON);

    for(RWFloatS2DIter GainRow = MUXGain_AMP_OFF.Begin(); !GainRow.End(); ++GainRow)   // iterate through each freq
    {
        FloatS MinGain = MATH.Min((*GainRow).Slice(1,4));   // find the min gain among all 4 ports
        for (RWFloatS1DIter PortGain = (*GainRow).Slice(1,4).Begin(); !PortGain.End(); ++PortGain)
        {
            *PortGain -= MinGain;      // subtract out the min gain to get the gain deltas (one port in this row  should now be zero)
        }
    }

    for(RWFloatS2DIter GainRow = MUXGain_AMP_ON.Begin(); !GainRow.End(); ++GainRow)
    {
        FloatS MinGain = MATH.Min((*GainRow).Slice(1,4));
        for (RWFloatS1DIter PortGain = (*GainRow).Slice(1,4).Begin(); !PortGain.End(); ++PortGain)
        {
            *PortGain -= MinGain;
        }
    }
//    Filename += "DSA_Codes_";
    StringS OutputFileName = "";
    OutputFileName = Globals::GetSavePath() + TestNames[0] + "DSACodes_" + Globals::GetSerialNum() + ".txt";
    UnsignedS2D AMP_OFF_DSA_Codes_T = (MUXGain_AMP_OFF+0.124) * 4;
    UnsignedS2D AMP_OFF_DSA_Codes = S2D_Transpose(AMP_OFF_DSA_Codes_T);
    AMP_OFF_DSA_Codes[0] = Freqs;
    WriteSVArray(AMP_OFF_DSA_Codes, Headers, OutputFileName);
    UnsignedS2D AMP_OFF_DSA_Codes_Write = AMP_OFF_DSA_Codes.Slice(1,4);
    TIME.Wait(0.0);

    OutputFileName = Globals::GetSavePath() + TestNames[1] + "DSACodes_" + Globals::GetSerialNum() + ".txt";
    UnsignedS2D AMP_ON_DSA_Codes_T = (MUXGain_AMP_ON+0.124) * 4;
    UnsignedS2D AMP_ON_DSA_Codes = S2D_Transpose(AMP_ON_DSA_Codes_T);
    AMP_ON_DSA_Codes[0] = Freqs;
    WriteSVArray(AMP_ON_DSA_Codes, Headers, OutputFileName);
    UnsignedS2D AMP_ON_DSA_Codes_Write = AMP_ON_DSA_Codes.Slice(1,4);
    TIME.Wait(0.0);

    TNum = TESTNUM_MUX_GAIN + 900 * TESTNUM_BASE_INCREMENT;

    DLOG.Value(MATH.Max(AMP_OFF_DSA_Codes_Write),0,7, "", "Mux AMP OFF Cal Factors Max Code ", bin, Test_Failed, ++TNum);
    DLOG.Value(0.25*MATH.Max(AMP_OFF_DSA_Codes_Write),0.0,1.8, "dB", "Mux AMP OFF Cal Factors Max Value", bin, Test_Failed, ++TNum);

    DLOG.Value(MATH.Max(AMP_ON_DSA_Codes_Write),0,7, "", "Mux AMP ON Cal Factors Max Code ", bin, Test_Failed, ++TNum);
    DLOG.Value(0.25*MATH.Max(AMP_ON_DSA_Codes_Write),0.0,1.8, "dB", "Mux AMP ON Cal Factors Max Value", bin, Test_Failed, ++TNum);

	RFDIAG.WriteMuxDSACalFactors(BRICK, MUX, AMP_OFF_DSA_Codes_Write, AMP_ON_DSA_Codes_Write);

	UnsignedS2D     DSA_Codes_AmpOff_ReadBack(4,160,8);
	UnsignedS2D     DSA_Codes_AmpOn_ReadBack(4,160,8);

	RFDIAG.ReadMuxDSACalFactors(BRICK, MUX, DSA_Codes_AmpOff_ReadBack, DSA_Codes_AmpOn_ReadBack);

	BoolS DSA_Codes_AmpOff_Check = (AMP_OFF_DSA_Codes_Write == DSA_Codes_AmpOff_ReadBack);
	BoolS DSA_Codes_AmpOn_Check = (AMP_ON_DSA_Codes_Write == DSA_Codes_AmpOn_ReadBack);

	DLOG.Value(IntS(DSA_Codes_AmpOff_Check),1,1, " Boolean", "Mux AMP OFF ReadBack Compare", bin, Test_Failed, ++TNum);
	DLOG.Value(IntS(DSA_Codes_AmpOn_Check),1,1, " Boolean", "Mux AMP ON ReadBack Compare", bin, Test_Failed, ++TNum);

    RFDIAG.ResetMux (BRICK, MUX);
    
    MuxGainPlot_AMP_OFF.Close();
    MuxGainPlot_AMP_ON.Close();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Vector Gain Tests ");
    DLOG.Text(" Result: " + Test_Failed.GetText());
    DLOG.Text("");

    return TestResult;
}


TMResultS MUXGain(RFModTestPowerSensorTypeS PowerSensorType, BoolS UsingDirectGenerators, BoolS UsingSGSGens)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    BoolS           UserQuit = false;
    UnsignedS       TNum = 0;

    GNUPlotSV       MuxGainPlot_AMP_ON ("mux_gain_amp_on_scalar", "MuxGain - AMP_ON - Scalar");
    MuxGainPlot_AMP_ON.SetPersist();

    GNUPlotSV       MuxGainPlot_AMP_OFF("mux_gain_amp_off_scalar", "MuxGain - AMP_OFF - Scalar");
    MuxGainPlot_AMP_OFF.SetPersist();

    FloatS          Source_Level = 0.0;
    
    const char*     headers[] = {"Freq [MHz]", "J1", "J2", "J3", "J4" };
    StringS1D       Headers(headers);

    const char*     mux_source_inputs[] = {"J6","J8"};
    StringS1D       MUX_Source_Inputs(mux_source_inputs);
    
    const char*     MUX_gain_modes[] = {"Amp_Off","Amp_On"};
    StringS1D       MUX_Gain_Modes(MUX_gain_modes);
    
    const char*     MUX_source_outputs[] = {"J1","J2","J3","J4"};
    StringS1D       MUX_Source_Outputs(MUX_source_outputs);
    
    BoolS Persist_Mode = false;  // Keeps GNU plot window open after closing pipe
    
    const FloatM SimData;

    StringS1D TestNames(MUX_Gain_Modes.GetSize());
    TestNames = "MUXGain_";

    //if(UsingDirectGenerators)
    if(UsingSGSGens)
        TestNames += "8GHz_";

    TestNames += MUX_Gain_Modes;
    TestNames += "_";

    StringS1D FreqFiles;
    FreqFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    FreqAndLimits = Globals::ReadSrcFile(FreqFiles[0]);    // Get Limits file to get number of freqs to build other arrays

    FloatS2D        MUXGain_AMP_ON(5, FreqAndLimits.GetSize(2), 0.0), MUXGain_AMP_OFF(5, FreqAndLimits.GetSize(2), 0.0);
    FloatS1D        Freqs;
    FloatS1D        MUX_PathGain(FreqAndLimits.GetSize(2), 0.0);

    UnsignedS       BRICK = Globals::GetBrick();
    UnsignedS       MUX = Globals::GetModule();  
    
    BoolS           MUX_Gain = true;  //false;
    UnsignedS       GainSelect;
    
    UnsignedS Freq_Index_Start = 0;
    UnsignedS Freq_Index_Stop = FreqAndLimits.GetSize(2); //[Freq_Index][0]Freqs.GetSize();
    
    if(UsingDirectGenerators)
    {
        Freq_Index_Start = 100;
        Freq_Index_Stop = FreqAndLimits.GetSize(2);
    }
    else
    {
    
        //if(UsingSGSGens)
        //Freq_Index_Start = 0; Limit array to 120 elements for flash DSA
        //Freq_Index_Stop = 120; //Limit array to 120 elements for flash DSA
    }
    
    Freqs = S2D_Transpose(FreqAndLimits)[0] / 1.0e6;
    MUXGain_AMP_ON[0]       = Freqs;
    MUXGain_AMP_OFF[0]      = Freqs;
    
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";

    unsigned		power_sensor_type = 0;
    StiMeterMan *meterMan;
    if(UsingDirectGenerators)
    {
        //Initialize Power Meter
    
        if(PowerSensorType ==  RF_MODTEST_URV5)
        {
            power_sensor_type = RF_URV5_METER;
            cout << "Using URV5 Power Sensor" << endl;
            meterMan = (StiMeterMan*) GetIDriverPointer(BOX_METERMAN);
            meterMan->BoxInit(power_sensor_type); 
        }
        if(PowerSensorType == RF_MODTEST_NRPZ311)
        {
            power_sensor_type = RF_NRPZ11_METER;
            cout << "Using NRP-Z311 Power Sensor" << endl;
            meterMan = (StiMeterMan*) GetIDriverPointer(BOX_METERMAN);
            meterMan->BoxInit(power_sensor_type); 
        }
        if(PowerSensorType == RF_MODTEST_SPECAN)
        {
            Gpib0Init();
            TIME.Wait(100msec);
            power_sensor_type = RF_MODTEST_SPECAN;
            cout << "Using Spectrum Analyzer" << endl;
            Reset_spectrum_analyzer (SPEC_AN_GPIB_ADDR);
            Set_spectrum_analyzer_freq_span (SPEC_AN_GPIB_ADDR, 1.0e6); 
            Set_spectrum_analyzer_ref_level (SPEC_AN_GPIB_ADDR, 0.0);
        }
        LabBrick_initialize_labbricks();
    }

    OperatorString  = "Starting 8GHz MUX Gain Tests, Power Sensor should be disconnected -- Press Enter to Continue or Q to quit";
    if(ContinueMessagePrompt(OperatorString, !UsingDirectGenerators, UserQuit))
    {
        RFDIAG.ResetMux (BRICK, MUX);
                     
        
        for (UnsignedS MUX_Source_Input_Index = 0; MUX_Source_Input_Index < MUX_Source_Inputs.GetSize() ; ++MUX_Source_Input_Index)
        {
            StringS MUX_Source_Input = MUX_Source_Inputs[MUX_Source_Input_Index];
            UnsignedS Source_Gen_GPIB_Addr = Globals::GetGPIBAddr_6_to_8GHz_Generator(MUX_Source_Input);
            
            PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
             //RF.DeleteSetup ("MuxGainMode");
                        
            OperatorString  = "Connect generator [" + Source_Gen_GPIB_Addr.GetText() + 
                    "] to MUX Module input [" + MUX_Source_Input + "]  -- Press Enter to Continue or Q to quit";

            if(ContinueMessagePrompt(OperatorString, !UsingDirectGenerators, UserQuit))
            {
                for (UnsignedS MUX_Source_Output_Index = 0; MUX_Source_Output_Index < MUX_Source_Outputs.GetSize(); ++MUX_Source_Output_Index)
                {
                    StringS MUX_Source_Output = MUX_Source_Outputs[MUX_Source_Output_Index];
        
                    OperatorString  = "Connect [" + PowerSensorType + 
                            "] to MUX Module Output [" + MUX_Source_Output + "]  -- Press Enter to Continue or Q to quit";

         PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);
                    
         RF.DefineSetup("MuxGainMode",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
         RF.DefineSetup("MuxGainMode",RF_Tester_Measure_Port, RF_MEASURE);
        
					RF.ResolveSetup("MuxGainMode");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
					RF.SelectSetup("MuxGainMode");
					RF_ModTest_Reset_RF32Tester();

				//	RFDIAG.SetDigitizer (RF_Tester_Measure_Port, digSampleRate[SITE_1], UTL_VOID, CaptureSize, 50e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, UTL_VOID, UTL_VOID, UTL_VOID, false, false); 
                    if(!UsingDirectGenerators)
                    {
                        //RF_ModTest_Reset_RFTester();
                       // Rf16ConnectSource(RF16_SOURCEA, TesterSourcePort);  //connects RF16 Source port 4 to Split Mux Input A
                    }
    
                    if(ContinueMessagePrompt(OperatorString, !UsingDirectGenerators, UserQuit))
                    {
                        for (UnsignedS MUX_Gain_Mode_Index = 0; MUX_Gain_Mode_Index < MUX_Gain_Modes.GetSize(); ++MUX_Gain_Mode_Index)
                        {
                            TNum = TESTNUM_MUX_GAIN + (MUX_Source_Input_Index * 100 * TESTNUM_BASE_INCREMENT)
                                + (MUX_Source_Output_Index * 10 * TESTNUM_BASE_INCREMENT)
                                + (MUX_Gain_Mode_Index * TESTNUM_BASE_INCREMENT) ;

                            StringS MUX_Gain_Mode = MUX_Gain_Modes[MUX_Gain_Mode_Index];
                            if(UsingDirectGenerators)
                                DLOG.Text("Measuring Gain using Source Generator @ GPIB ADDR [" 
                                          + Source_Gen_GPIB_Addr.GetText() + "] to " + MUX_Source_Output + ", " + MUX_Gain_Mode);
                        
                            if (MUX_Gain_Mode == "Amp_On")
                                MUX_Gain = true;
                            else
                                MUX_Gain = false;

                            FreqAndLimits = Globals::ReadSrcFile(FreqFiles[MUX_Gain_Mode_Index]);

                            if(UsingDirectGenerators)
                                LabBrick_SetLevel(Source_Gen_GPIB_Addr, Source_Level);

                            RFDIAG.ResetMux (BRICK, MUX);
    
                            if(MUX_Source_Input == "J6")
                                RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
                            else
                                RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_B, 0.0);
    
                            RFDIAG.SetMuxOutput (BRICK, MUX, MUX_Source_Output_Index + 1, 0.0, BoolS(MUX_Gain_Mode_Index));
    
                            FloatS1D Mux_Out_DSAs(4,31.75);
                            Mux_Out_DSAs = 31.75;
                            Mux_Out_DSAs[MUX_Source_Output_Index] = 0.0;
                            RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);
    
                            if(MUX_GAIN_DEBUG)
                                RFDIAG.DumpMux(BRICK, MUX);
    
                            TIME.Wait(1msec);

                            DLOG.Text("");
                            DLOG.Text("Testing MUX Input Path using Scalar Source & Measure [" + MUX_Source_Input + "] -> [" + MUX_Source_Output 
                                      + "] with Gain Mode [" + MUX_Gain_Mode + "]");
                            DLOG.Text("");

                            FloatS      Max_Expected_Gain = MATH.Max(S2D_Transpose(FreqAndLimits)[2]);

                            for (UnsignedS Freq_Index = Freq_Index_Start; Freq_Index < Freq_Index_Stop; ++Freq_Index)
                            {
                                FloatS      Freq  = FreqAndLimits[Freq_Index][0];
                                FloatS      Measured_Power_Level = -200.0;
                                FloatM      MeasuredLevel = -200;
                                FloatS      Measure_CalFactor = 0.0;    // 0.0 for measure cal factor when using power meter directly
                                if(UsingDirectGenerators)
                                {
                                    LabBrick_SetFreq(Source_Gen_GPIB_Addr, Freq);
                                    TIME.Wait(25msec);
                                    if(PowerSensorType == RF_MODTEST_SPECAN)
                                        Measured_Power_Level = Get_Max_Level(SPEC_AN_GPIB_ADDR, Freq);
                                    else
                                        Measured_Power_Level = meterMan->MeasureDbm(power_sensor_type, Freq, Source_Level + Max_Expected_Gain );
                                }
                                else
                                {
                                    RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                                    TIME.Wait(5msec);
                                    Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Output);
                                    
                                if(Freq >= 600MHz)
                                {

                                    RF.SetMeasure(RF_Tester_Measure_Port ,RF_SCALAR, 10.0, Freq,1e3);
                                }else
                                {
                                    FloatM LoOffset = 1.125e6;
                                    FloatS sampleRate = 3.2768MHz;
                                    FloatS FF = 0.1KHz;
                                    UnsignedS numSamples = sampleRate/FF;
                                    FloatS dspFiltFreq = 200MHz;
                                    RF.SetDigitizer (RF_Tester_Measure_Port,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                                    RF.SetMeasureUser (RF_Tester_Measure_Port, RF_SCALAR, 10 , Freq, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                                }
                                    
                                    //RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, 10.0, Freq, 1e3);
                                     
                                    //RF.SetMeasureUser(RF_Tester_Measure_Port, RF_SCALAR, 0.0, Freq, IFfreq, RF_FILTER_BAND_PASS, 1e6);
                                    RF.Prepare();
                                    
                                    RF.StartMeasure(RF_Tester_Measure_Port);
                                    TIME.Wait(0.1);
                                    RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                    Measured_Power_Level = MeasuredLevel[SITE_1];
                                                                       
                                   /****
                                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
                                    fArraySV = dArraySV[SITE_1];
                                    LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                                    
                                    BoolS DigPlot = false;
                                    if(DigPlot)  // get time and frequency domain plots of a digHsb acquisition
                                    {
                     
                                    GNUPlotSV  my1stPlot("timeDomaindata", "IF Capture Time Domain");
                                    my1stPlot.SetPersist(Persist_Mode);
                                    IntS mySeries = 0;
                                    my1stPlot.PlotTimeDomain(mySeries, fArraySV, sampleFreq);   
                                    my1stPlot.Close();

                                    GNUPlotSV  my2ndPlot("logdBmdata", "IF Capture Freq Domain");
                                    my2ndPlot.SetPersist(Persist_Mode);    
                                    my2ndPlot.PlotdBm(mySeries, fArraySV, sampleFreq);
                                    my2ndPlot.Close();
                                    }                            
                                    Measured_Power_Level = MagTempSV[digM];  // get value of tone in dBm
                                    

                                   // Measured_Power_Level = Rf16Measure(TesterMeasurePort); 	
                                   ****/
                                }
                                
                                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
                                if(!USE_MODTEST_CALFACTORS_SCALAR)
                                {
                                    Source_CalFactor = 0.0;
                                    Measure_CalFactor = 0.0;
                                    cout << "**********WARNING: ZEROED OUT MODTEST CALFACTORS**********" << endl;
                                }
                                FloatS          Measured_Gain = (Measured_Power_Level + Measure_CalFactor)  - (Source_Level - Source_CalFactor);
                                
                                //sprintf(tStr,"%s    %s    %s    %8.3f  MHz", inMode[inputPath-1],portMode[RF32MyMeasPort-1],gainMode[GainSelect-1],cgFreq[i]/1e6);
                                TestName = "Path Gain [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "], " + MUX_Gain_Mode + ", Freq = " + (Freq/1e6).GetText() + "MHz";
                                MUX_PathGain[Freq_Index] = Measured_Gain;
    
                                if(MUX_GAIN_DEBUG)
                                {
                                    DLOG.Text("            Source_Level = " + Source_Level.GetText());
                                    DLOG.Text("        Source_CalFactor = " + Source_CalFactor.GetText());
                                    DLOG.Text("Source Level @ MUX Input = " + (Source_Level - Source_CalFactor).GetText());
                                    DLOG.Text("    Measured_Power_Level = " + Measured_Power_Level.GetText());
                                    DLOG.Text("       Measure_CalFactor = " + Measure_CalFactor.GetText());
                                    DLOG.Text("      Level @ MUX Output = " + (Measured_Power_Level + Measure_CalFactor).GetText());
                                    DLOG.Text("           Measured_Gain = " + Measured_Gain.GetText());
                                    DLOG.Text("       Max_Expected_Gain = " + Max_Expected_Gain.GetText());
                                }

                                FloatS LLIM = FreqAndLimits[Freq_Index][1];
                                FloatS HLIM = FreqAndLimits[Freq_Index][2];
    
                                DLOG.Value(MUX_PathGain[Freq_Index],LLIM,HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                                TIME.Wait(0.0);
                            }    // Frequency Loop
                            
                            if(MUX_Gain_Mode == "Amp_On")
                                MUXGain_AMP_ON[MUX_Source_Output_Index + 1] = MUX_PathGain;
                            else
                                MUXGain_AMP_OFF[MUX_Source_Output_Index + 1] = MUX_PathGain;
                                
                            TIME.Wait(0.0);
                        }     // Gain Mode Loop
                        TIME.Wait(0.0);
                    }  // If Continue Output Port Message
                    TIME.Wait(0.0);
                } 		//Output Loop
    
                StringS OutputFileName = "";
                OutputFileName = Globals::GetSavePath() + TestNames[0] + Globals::GetSerialNum() 
                    + "_" + MUX_Source_Input + "_" + ".txt";
                    
                    
                MuxGainPlot_AMP_OFF.PlotXY(MUXGain_AMP_OFF, Headers + "/" + MUX_Source_Input);
                WriteSVArray(MUXGain_AMP_OFF, Headers, OutputFileName);
                DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
                
                OutputFileName = Globals::GetSavePath() + TestNames[1] + Globals::GetSerialNum() 
                    + "_" + MUX_Source_Input + "_" + ".txt";
                MuxGainPlot_AMP_ON.PlotXY(MUXGain_AMP_ON, Headers + "/" + MUX_Source_Input );
                WriteSVArray(MUXGain_AMP_ON, Headers, OutputFileName);
                DLOG.Text("\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
    
                TIME.Wait(0.0);
    
            } // If Continue Input Port Message
            TIME.Wait(0.0);
        }    // Input loop 
    
        TIME.Wait(0.0);
    }// If Continue Power Sensor Disconnected Message

    TIME.Wait(0.0);
    
    /*********************Now using Vector Gain to load DSA values into Flash  Memory Bring 5/09/2012

    MUXGain_AMP_OFF = S2D_Transpose(MUXGain_AMP_OFF);
    MUXGain_AMP_ON  = S2D_Transpose(MUXGain_AMP_ON);

    for(RWFloatS2DIter GainRow = MUXGain_AMP_OFF.Begin(); !GainRow.End(); GainRow ++)   // iterate through each freq
    {
        FloatS MinGain = MATH.Min((*GainRow).Slice(1,4));   // find the min gain among all 4 ports
        for (RWFloatS1DIter PortGain = (*GainRow).Slice(1,4).Begin(); !PortGain.End(); PortGain++)
        {
            *PortGain -= MinGain;      // subtract out the min gain to get the gain deltas (one port in this row  should now be zero)
        }
    }

    for(RWFloatS2DIter GainRow = MUXGain_AMP_ON.Begin(); !GainRow.End(); GainRow ++)
    {
        FloatS MinGain = MATH.Min((*GainRow).Slice(1,4));
        for (RWFloatS1DIter PortGain = (*GainRow).Slice(1,4).Begin(); !PortGain.End(); PortGain++)
        {
            *PortGain -= MinGain;
        }
    }
//    Filename += "DSA_Codes_";
    StringS OutputFileName = "";
    OutputFileName = Globals::GetSavePath() + TestNames[0] + "DSACodes_" + Globals::GetSerialNum() + ".txt";
    UnsignedS2D AMP_OFF_DSA_Codes_T = (MUXGain_AMP_OFF+0.124) * 4;
    UnsignedS2D AMP_OFF_DSA_Codes = S2D_Transpose(AMP_OFF_DSA_Codes_T);
    AMP_OFF_DSA_Codes[0] = Freqs;
    WriteSVArray(AMP_OFF_DSA_Codes, Headers, OutputFileName);
    UnsignedS2D AMP_OFF_DSA_Codes_Write = AMP_OFF_DSA_Codes.Slice(1,4);
    TIME.Wait(0.0);

    OutputFileName = Globals::GetSavePath() + TestNames[1] + "DSACodes_" + Globals::GetSerialNum() + ".txt";
    UnsignedS2D AMP_ON_DSA_Codes_T = (MUXGain_AMP_ON+0.124) * 4;
    UnsignedS2D AMP_ON_DSA_Codes = S2D_Transpose(AMP_ON_DSA_Codes_T);
    AMP_ON_DSA_Codes[0] = Freqs;
    WriteSVArray(AMP_ON_DSA_Codes, Headers, OutputFileName);
    UnsignedS2D AMP_ON_DSA_Codes_Write = AMP_ON_DSA_Codes.Slice(1,4);
    TIME.Wait(0.0);

    TNum = TESTNUM_MUX_GAIN + 900 * TESTNUM_BASE_INCREMENT;

    DLOG.Value(MATH.Max(AMP_OFF_DSA_Codes_Write),0,7, "", "Mux AMP OFF Cal Factors Max Code ", bin, Test_Failed, TNum++);
    DLOG.Value(0.25*MATH.Max(AMP_OFF_DSA_Codes_Write),0.0,1.8, "dB", "Mux AMP OFF Cal Factors Max Value", bin, Test_Failed, TNum++);

    DLOG.Value(MATH.Max(AMP_ON_DSA_Codes_Write),0,7, "", "Mux AMP ON Cal Factors Max Code ", bin, Test_Failed, TNum++);
    DLOG.Value(0.25*MATH.Max(AMP_ON_DSA_Codes_Write),0.0,1.8, "dB", "Mux AMP ON Cal Factors Max Value", bin, Test_Failed, TNum++);

    if(UsingDirectGenerators)
    {
        DLOG.Text("******************************************************************************");
        DLOG.Text("****************Running 5-8GHz tests using external generators****************");
        DLOG.Text("****************Mux Module DSA cal factors not saved to flash memory**********");
        DLOG.Text("******************************************************************************");
    }
    else
    {
        RFDIAG.WriteMuxDSACalFactors(BRICK, MUX, AMP_OFF_DSA_Codes_Write, AMP_ON_DSA_Codes_Write);

        UnsignedS2D     DSA_Codes_AmpOff_ReadBack(4,160,8);
        UnsignedS2D     DSA_Codes_AmpOn_ReadBack(4,160,8);

        RFDIAG.ReadMuxDSACalFactors(BRICK, MUX, DSA_Codes_AmpOff_ReadBack, DSA_Codes_AmpOn_ReadBack);

        BoolS DSA_Codes_AmpOff_Check = (AMP_OFF_DSA_Codes_Write == DSA_Codes_AmpOff_ReadBack);
        BoolS DSA_Codes_AmpOn_Check = (AMP_ON_DSA_Codes_Write == DSA_Codes_AmpOn_ReadBack);

        DLOG.Value(IntS(DSA_Codes_AmpOff_Check),1,1, " Boolean", "Mux AMP OFF ReadBack Compare", bin, Test_Failed, TNum++);
        DLOG.Value(IntS(DSA_Codes_AmpOn_Check),1,1, " Boolean", "Mux AMP ON ReadBack Compare", bin, Test_Failed, TNum++);
    }
**********************************************************/
    RFDIAG.ResetMux (BRICK, MUX);
    
    if(UsingDirectGenerators)
        LabBrick_close_bricks();
    
    MuxGainPlot_AMP_OFF.Close();
    MuxGainPlot_AMP_ON.Close();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Gain Tests Scalar");
    DLOG.Text(" Result: " + Test_Failed.GetText());
    DLOG.Text("");

    return TestResult;
}




//This test will just verify the connections from J5 to J6, J7, and J8
//Source a tone on J5 verify the tone on J6, J7, J8
//Also check the isolation of the switch in the N.O. postion


TMResultS MUXInputModes(RFModTestPowerSensorTypeS PowerSensorType, BoolS UsingDirectGenerators)

{ 
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    
    UnsignedS       BRICK = Globals::GetBrick(); //4; // RFDIAG.ProbeTestModule();
    UnsignedS       MUX = Globals::GetModule(); //1;

    //const char*     input_modes[] = {"J5", "J5", "J5", "J5"};
    const char*     input_modes[] = {"J6", "J6", "J6"};
    StringS1D       Input_Modes(input_modes);
    
    //const char*     output_modes[] = {"J6", "J7", "J8", "J8"};
    const char*     output_modes[] = {"J7", "J8", "J8"};
    StringS1D       Output_Modes(output_modes);
    
    //RFMuxModeS      MuxInputModes[] =  {RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_2TONE };
    RFMuxModeS      MuxInputModes[] =  {RF_MUX_OTHER_BRICK, RF_MUX_OTHER_MUX, RF_MUX_2TONE };
    //const char*     mux_modes[] = {"RF_MUX_OTHER_BRICK", "RF_MUX_LO_MUX", "RF_MUX_OTHER_MUX", "RF_MUX_2TONE"};
    const char*     mux_modes[] = {"RF_MUX_OTHER_BRICK", "RF_MUX_OTHER_MUX", "RF_MUX_2TONE"};
    StringS1D      MuxInputModes_Strings(mux_modes);

    StringS1D TestNames(Input_Modes.GetSize());
    TestNames = "";

    if(UsingDirectGenerators)
        TestNames = "8GHz_";
    else
        TestNames = "6GHz_";

    TestNames += MuxInputModes_Strings + "_";

    StringS1D FreqFiles;
    FreqFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim

    FreqAndLimits = Globals::ReadSrcFile(FreqFiles[0]);    // Get Limits file to get number of freqs to build other arrays

    UnsignedS Freq_Index_Start = 0;
    UnsignedS Freq_Index_Stop = FreqAndLimits.GetSize(2); //[Freq_Index][0]Freqs.GetSize();

    if(UsingDirectGenerators)
    {
        Freq_Index_Start = 100;
        Freq_Index_Stop = FreqAndLimits.GetSize(2);
    }
    else
    {
        Freq_Index_Start = 0;
        Freq_Index_Stop = FreqAndLimits.GetSize(2);;
    }

    StringS1D       Headers(4);
    Headers[0] = "Freq [MHz]";

    FloatS Source_Level = -20.0;
    
    FloatS2D	    PathGains(Input_Modes.GetSize() + 1, FreqAndLimits.GetSize(2), 0.0);

    PathGains[0] = S2D_Transpose(FreqAndLimits)[0] / 1.0e6;
       
   
    const FloatM SimData;
    FloatM MeasuredLevel = -200;
          
    for (int isolation_mode = 0; isolation_mode < 2; isolation_mode++)
    {
        StringS IsolationModeString;
        if(isolation_mode == 1)
            IsolationModeString = "Isolation";
        else
            IsolationModeString = "Thru";
    
        RWFloatS2DIter PathGain = PathGains.Begin();
        ++PathGain;  //First 1D Array in PathGains is Freqs
        
        for (UnsignedS MuxPath_Index = 0; MuxPath_Index < 3; ++MuxPath_Index)
        {
            IntS TNum = TESTNUM_MUX_MODES + (isolation_mode * 10 * TESTNUM_BASE_INCREMENT)
                + (MuxPath_Index * TESTNUM_BASE_INCREMENT) ;

           //RF_ModTest_Reset_RFTester();
           RF_ModTest_Reset_RF32Tester();
            RFDIAG.ResetMux (BRICK, MUX);
            StringS MUX_Source_Input = Input_Modes[MuxPath_Index];
            StringS MUX_Source_Output = Output_Modes[MuxPath_Index];
    
            PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);
         
           
    RF.DefineSetup("MuxInMode", RF_Tester_Measure_Port, RF_MEASURE);
    
    RF.DefineSetup("MuxInMode",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);
    RF.ResolveSetup("MuxInMode");
    
        if (!RFDIAG.GetSetupResolved())
    {
        cout << "bad setup" << endl;
        throw std::exception();
    }
       
  
     TIME.Wait(50msec);               

              
            RFMuxModeS MuxMode = MuxInputModes[MuxPath_Index];
    
            Headers[MuxPath_Index+1] = MuxInputModes_Strings[MuxPath_Index];

            FreqAndLimits = Globals::ReadSrcFile(FreqFiles[MuxPath_Index]);
    
            if (isolation_mode){
                if(MUX_Source_Output == "J7") 
                    MuxMode = RF_MUX_2TONE;
                else
                    MuxMode = RF_MUX_ISOLATED;
                }
            RWFloatS1DIter Gain = (*PathGain).Begin();
    
   
            RFDIAG.SetMuxInput(BRICK, MUX, MuxMode,0.0);
            //RFDIAG.FlipMuxSwitches(BRICK,MUX,RF_MUX_U12);
            
            RF.SelectSetup("MuxInMode");
    
          //  Rf16ConnectSource(RF16_SOURCEA, RF_Tester_Source_Port);
    
            DLOG.Text("");
            DLOG.Text("Testing MUX Input Path [" + StringS(MuxMode.GetText()) + "]" + " with Isolation Mode [" + IsolationModeString + "]");
            DLOG.Text("");
    
            for (UnsignedS Freq_Index = Freq_Index_Start; Freq_Index < Freq_Index_Stop; ++Freq_Index)
            {
                FloatS      Freq  = FreqAndLimits[Freq_Index][0];
                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
                FloatS Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Output);
                FloatS RF_Tester_Source_Level = Source_Level + Source_CalFactor;
                
                //RFDIAG.SetDebug(RF_DEBUG_INFO);                
                RF.SetSource(RF_Tester_Source_Port, RF_Tester_Source_Level, Freq);
                //RFDIAG.SetDebug(RF_DEBUG_OFF); 
                //RFDIAG.Dump(1);    
                
                TIME.Wait(50msec); 
                
                if(Freq >= 600MHz)
                    {
                                
                    RF.SetMeasure(RF_Tester_Measure_Port ,RF_SCALAR, RF_Tester_Source_Level+2.0, Freq,1e3);
                     }else
                     {
                    FloatM LoOffset = 1.125e6;
                    FloatS sampleRate = 3.2768MHz;
                    FloatS FF = 0.1KHz;
                    UnsignedS numSamples = sampleRate/FF;
                    FloatS dspFiltFreq = 200MHz;
                    RF.SetDigitizer (RF_Tester_Measure_Port,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                    RF.SetMeasureUser (RF_Tester_Measure_Port, RF_SCALAR, RF_Tester_Source_Level+2.0 , Freq, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                                
                                
                                }
                //RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, RF_Tester_Source_Level+2.0, Freq,1e3);
                RF.Prepare();
                
    
              //  Rf16SourceA(RF_Tester_Source_Port, RF_Tester_Source_Level, Freq);
              //  Rf16MeasureSetup( RF_Tester_Measure_Port, Source_Level+2.0, Freq, RF16_3KHZ_BW,RF16_SCALAR );
                TIME.Wait(25msec);
    
                FloatS Measured_Power_Level;
                TIME.Wait(50msec);
                RF.StartMeasure(RF_Tester_Measure_Port);
                TIME.Wait(0.01);
             
                RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                     Measured_Power_Level = MeasuredLevel[SITE_1];
                                    
                *Gain = (Measured_Power_Level + Measure_CalFactor) - Source_Level;
    
                TestName = "Path Gain [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "], Freq = " + (Freq/1e6).GetText() + "MHz";
                
                if(MUX_GAIN_DEBUG)
                {
                    DLOG.Text("  Source_Level@MUX Input = " + Source_Level.GetText());
                    DLOG.Text("        Source_CalFactor = " + Source_CalFactor.GetText());
                    DLOG.Text("  RF_Tester_Source_Level = " + RF_Tester_Source_Level.GetText());
                    DLOG.Text("    Measured_Power_Level = " + Measured_Power_Level.GetText());
                    DLOG.Text("       Measure_CalFactor = " + Measure_CalFactor.GetText());
                    DLOG.Text("      Level @ MUX Output = " + (Measured_Power_Level + Measure_CalFactor).GetText());
                    DLOG.Text("           Measured_Gain = " + FloatS(*Gain).GetText());
                }

                FloatS LLIM = FreqAndLimits[Freq_Index][1];
                FloatS HLIM = FreqAndLimits[Freq_Index][2];
    
                if (isolation_mode)
                {
                    LLIM = -190.0;
                    HLIM = -30.0;
                }

                DLOG.Value(FloatS(*Gain), LLIM, HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                
                ++Gain;
                TIME.Wait(0.0);
            }
            ++PathGain;
            TIME.Wait(0.0);
        }
        StringS OutputFileName = "";
        //OutputFileName = Globals::GetSavePath()+ "MUXInputModes_" + IsolationModeString + "_"  + Globals::GetSerialNum() + "_" + GetDateTimeString() + ".txt";
        OutputFileName = Globals::GetSavePath()+ "MUXInputModes_" + IsolationModeString + "_"  + Globals::GetSerialNum() + "_" + ".txt";
        WriteSVArray(PathGains, Headers, OutputFileName);
        DLOG.Text("");
        DLOG.Text("Source Gain Test Saved");
        DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");
        
        TIME.Wait(0.0);
    }
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of MUX Input Modes Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}




TMResultS MUXGainTest_8GHz(RFModTestPowerSensorTypeS PowerSensorType, BoolS UsingSimulator) // .cpp
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    FloatS          HLIM;
    FloatS          LLIM;
    StringS         TestName = "";
    BoolS           UserQuit = false;
    
    GNUPlotSV       MuxGainPlot_AMP_ON ("mux_gain_amp_on_direct_gen", "MuxGain - AMP_ON  - Direct Generators");
    MuxGainPlot_AMP_ON.SetPersist();
    
    GNUPlotSV       MuxGainPlot_AMP_OFF("mux_gain_amp_off_direct_gen", "MuxGain - AMP_OFF - Direct Generators");	
    MuxGainPlot_AMP_OFF.SetPersist();
    
    FloatS          Freq_Start = 5000.0e6;
    FloatS          Freq_Step = 50.0e6;
    FloatS          Freq_Stop = 10.0e9; 
    
    int             sizeArray = int (((Freq_Stop-Freq_Start)/Freq_Step)+1);
    
    FloatS          Source_Level = -200.0;
    FloatS          Measured_Power_Level;
    FloatS          Measured_Gain;
    FloatS          Freq = 0.0;
    
    FloatS2D        MUXGain_AMP_ON(5, sizeArray,0.0), MUXGain_AMP_OFF(5, sizeArray, 0.0);
    FloatS1D        Freqs(sizeArray,0.0);
    FloatS1D        MUX_PathGain(sizeArray,0.0);

    const char*     headers[5] = {"Freq [MHz]", "J1", "J2", "J3", "J4" };
    StringS1D       Headers(headers);

    const char*     mux_source_inputs[2] = {"J5","J8"};
    StringS1D       MUX_Source_Inputs(mux_source_inputs);
    
    const char*     MUX_gain_modes[2] = {"Amp_Off","Amp_On"};
    StringS1D       MUX_Gain_Modes(MUX_gain_modes);
    
    const char*     MUX_source_outputs[4] = {"J1","J2","J3","J4"};
    StringS1D       MUX_Source_Outputs(MUX_source_outputs);
    
    StringS         Filename = Globals::GetSavePath() + "MUXGainTest_8GHz_"  + Globals::GetSerialNum() + "_";
    
    UnsignedS       BRICK = Globals::GetBrick();
    UnsignedS       MUX = Globals::GetModule();  
    
    BoolS           MUX_Gain = true;  //false;
    UnsignedS       GainSelect;
    
    FloatS          expectedMeas = -28.0;
    
    UnsignedS       Freq_Index = 0;
    for (RWFloatS1DIter it1 = Freqs.Begin(); !it1.End(); ++it1)
    {
        *it1 = Freq_Start + (Freq_Index * Freq_Step);
        ++Freq_Index;
    }
    
    MUXGain_AMP_ON[0]       = Freqs;
    MUXGain_AMP_OFF[0]      = Freqs;
    Source_Level            = 0.0;
    
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    
    //Initialize Power Meter
    unsigned		power_sensor_type = 0;
    StiMeterMan *meterMan;

    if(PowerSensorType ==  RF_MODTEST_URV5)
    {
        power_sensor_type = RF_URV5_METER;
        cout << "Using URV5 Power Sensor" << endl;
        meterMan = (StiMeterMan*) GetIDriverPointer(BOX_METERMAN);
        meterMan->BoxInit(power_sensor_type); 
    }
    if(PowerSensorType == RF_MODTEST_NRPZ311)
    {
        power_sensor_type = RF_NRPZ11_METER;
        cout << "Using NRP-Z311 Power Sensor" << endl;
        meterMan = (StiMeterMan*) GetIDriverPointer(BOX_METERMAN);
        meterMan->BoxInit(power_sensor_type); 
    }
    if(PowerSensorType == RF_MODTEST_SPECAN)
    {
        Gpib0Init();
        TIME.Wait(100msec);
        power_sensor_type = RF_MODTEST_SPECAN;
        cout << "Using Spectrum Analyzer" << endl;
        Reset_spectrum_analyzer (SPEC_AN_GPIB_ADDR);
        Set_spectrum_analyzer_freq_span (SPEC_AN_GPIB_ADDR, 1.0e6); 
        Set_spectrum_analyzer_ref_level (SPEC_AN_GPIB_ADDR, 0.0);
    }
    
    LabBrick_initialize_labbricks();

    OperatorString  = "Starting 8GHz MUX Gain Tests, Power Sensor should be disconnected -- Press Enter to Continue or Q to quit";
    if(ContinueMessagePrompt(OperatorString, false, UserQuit))
    {
        RFDIAG.ResetMux (BRICK, MUX);
        
        for (UnsignedS MUX_Source_Input_Index = 0; MUX_Source_Input_Index < MUX_Source_Inputs.GetSize(); ++MUX_Source_Input_Index)
        {
            StringS MUX_Source_Input = MUX_Source_Inputs[MUX_Source_Input_Index];
            UnsignedS Source_Gen_GPIB_Addr = Globals::GetGPIBAddr_6_to_8GHz_Generator(MUX_Source_Input);
        
            OperatorString  = "Connect generator [" + Source_Gen_GPIB_Addr.GetText() + 
                    "] to MUX Module input [" + MUX_Source_Input + "]  -- Press Enter to Continue or Q to quit";
            if(ContinueMessagePrompt(OperatorString, false, UserQuit))
            {
                for (UnsignedS MUX_Source_Output_Index = 0; MUX_Source_Output_Index < MUX_Source_Outputs.GetSize(); ++MUX_Source_Output_Index)
                {
                    StringS MUX_Source_Output = MUX_Source_Outputs[MUX_Source_Output_Index];
        
                    OperatorString  = "Connect [" + PowerSensorType + 
                            "] to MUX Module Output [" + MUX_Source_Output + "]  -- Press Enter to Continue or Q to quit";
                    if(ContinueMessagePrompt(OperatorString, false,  UserQuit))
                    {
                    for (UnsignedS MUX_Gain_Mode_Index = 0; MUX_Gain_Mode_Index < MUX_Gain_Modes.GetSize(); ++MUX_Gain_Mode_Index)
                    {
                        StringS MUX_Gain_Mode = MUX_Gain_Modes[MUX_Gain_Mode_Index];
                        DLOG.Text("Measuring Gain using Source Generator @ GPIB ADDR [" + Source_Gen_GPIB_Addr.GetText() + "] to " + MUX_Source_Output + ", " + MUX_Gain_Mode);
                    
                            if (MUX_Gain_Mode == "Amp_On")
                            { 
                                MUX_Gain = true;
                                HLIM = -4.0;
                                LLIM = -14.0;
                            }
                            else
                            {
                                MUX_Gain = false;
                                HLIM = -16.0;
                                LLIM = -24.0;
                            }
                            LabBrick_SetLevel(Source_Gen_GPIB_Addr, Source_Level);
    
                            RFDIAG.ResetMux (BRICK, MUX);
    
                            if(MUX_Source_Input == "J5")
                                RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
                            else
                                RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_B, 0.0);
    
                            RFDIAG.SetMuxOutput (BRICK, MUX, MUX_Source_Output_Index + 1, 0.0, BoolS(MUX_Gain_Mode_Index));
    
                            FloatS1D Mux_Out_DSAs(4,31.75);
                            Mux_Out_DSAs = 31.75;
                            Mux_Out_DSAs[MUX_Source_Output_Index] = 0.0;
                            RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);
    
                            if(MUX_GAIN_DEBUG)
                                RFDIAG.DumpMux(BRICK, MUX);
    
                            TIME.Wait(1msec);
                            for (UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index)
                            {
                                FloatS  Freq  = Freqs[Freq_Index];
                                
                                LabBrick_SetFreq(Source_Gen_GPIB_Addr, Freq);
                                
                                if(PowerSensorType == RF_MODTEST_SPECAN)
                                    Measured_Power_Level = Get_Max_Level(SPEC_AN_GPIB_ADDR, Freq);
                                else
                                    Measured_Power_Level = meterMan->MeasureDbm(power_sensor_type, Freq, Source_Level + LLIM );
                                
                                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
    
                                Measured_Gain = Measured_Power_Level - (Source_Level - Source_CalFactor);
                                //sprintf(tStr,"%s    %s    %s    %8.3f  MHz", inMode[inputPath-1],portMode[RF32MyMeasPort-1],gainMode[GainSelect-1],cgFreq[i]/1e6);
                                TestName = "Path Gain " + MUX_Source_Input + " -> " + MUX_Source_Output + ", " + MUX_Gain_Mode + ", Freq = " + (Freq/1e6).GetText() + "MHz";
                                MUX_PathGain[Freq_Index] = Measured_Gain;
    
                                if(MUX_GAIN_DEBUG)
                                {
                                    DLOG.Text("        Source_Level = " + Source_Level.GetText());
                                    DLOG.Text("    Source_CalFactor = " + Source_CalFactor.GetText());
                                    DLOG.Text("Measured_Power_Level = " + Measured_Power_Level.GetText());
                                    DLOG.Text("       Measured_Gain = " + Measured_Gain.GetText());
                                }
    
                                DLOG.Value(MUX_PathGain[Freq_Index],LLIM,HLIM, "dB", TestName, bin, Test_Failed);
                                TIME.Wait(0.0);
                            }    // Frequency Loop
                            
                            if(MUX_Gain_Mode == "Amp_On")
                                MUXGain_AMP_ON[MUX_Source_Output_Index + 1] = MUX_PathGain;
                            else
                                MUXGain_AMP_OFF[MUX_Source_Output_Index + 1] = MUX_PathGain;
                                
                            TIME.Wait(0.0);
                        }     // Gain Mode Loop
                        TIME.Wait(0.0);
                    }  // If Continue Output Port Message
                    TIME.Wait(0.0);
                } 		//Output Loop
    
                StringS OutputFileName = "";
                OutputFileName = Filename + MUX_Gain_Modes[0] + "_" + MUX_Source_Input + ".txt";
                MuxGainPlot_AMP_OFF.PlotXY(MUXGain_AMP_OFF, Headers + "/" + MUX_Source_Input);
                WriteSVArray(MUXGain_AMP_OFF, Headers, OutputFileName);
                DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
                
                OutputFileName = Filename + MUX_Gain_Modes[1] + "_" + MUX_Source_Input + ".txt";
                MuxGainPlot_AMP_ON.PlotXY(MUXGain_AMP_ON, Headers + "/" + MUX_Source_Input );
                WriteSVArray(MUXGain_AMP_ON, Headers, OutputFileName);
                DLOG.Text("\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
    
                TIME.Wait(0.0);
    
            } // If Continue Input Port Message
            TIME.Wait(0.0);
        }    		// Input loop 
    
        TIME.Wait(0.0);
    }// If Continue Power Sensor Disconnected Message

    RFDIAG.ResetMux (BRICK, MUX);
    DLOG.Text(" End of Split/Mux Gain Tests ");
    
    LabBrick_close_bricks();
    
    MuxGainPlot_AMP_OFF.Close();
    MuxGainPlot_AMP_ON.Close();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    return TestResult;
}

