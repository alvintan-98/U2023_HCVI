#include <UnisonDiag.h>
#include "RF32.h"
#include <iostream>
#include <iomanip>
using namespace std;
#include "DiagCommonSupport.h"
#include "StepBusIo.h"
#include "MeterMan.h"
#include "InitTester.h"
#include "TesterApi.h"
#include "StiUnits.h"

#include "Generator.h"
#include "SpectrumAnalyzer.h"
#include "LabBrick/labbrick.h"

//static const char* testnames[1] = { "ModTest_CalFactorsSparse_LabBrick" };
//static const char* testnames[1] = { "RF32_ModTest_CalFactors_LabBrick_5_to_10GHz" };

//static const char* testnames[1] = { "RF32_ModTest_CalFactors_6_to_8GHz" };
//static const char* testnames[1] = { "ModTest_CalFactorsSparse" };
static const char* testnames[1] = { "ModTest_CalFactors8GHz" };
//static const char* testnames[1] = { "ModTest_CalFactors6GHz" };

static IntS RF_ModTest_Cal_Verify_DebugLevel = 0;

TMResultS TestFixtureSourceCalibration(RFModTestPowerSensorTypeS PowerSensorType, BoolS Using_Direct_Generators, FloatS SourceLevel)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS 		bin = "Fail";
    BoolS			UserQuit = false;
    
    StringS			OperatorString = "";
    StringS			DatalogString = "";
    
    //    const StringS portNames[32] = {"RF32_1","RF32_2","RF32_3","RF32_4","RF32_5","RF32_6","RF32_7","RF32_8","RF32_9","RF32_10","RF32_11","RF32_12","RF32_13","RF32_14","RF32_15","RF32_16","RF32_17","RF32_18","RF32_19","RF32_20","RF32_21","RF32_22","RF32_23","RF32_24","RF32_25","RF32_26","RF32_27","RF32_28","RF32_29","RF32_30","RF32_31","RF32_32"};
    //PinM pinSrc = portNames[0];

    OperatorString  = "Starting ModTest Calibration, Power Sensor should be disconnected -- Press Enter to Continue or Q to quit";
    if(!ContinueMessagePrompt(OperatorString, false, UserQuit))
        return TM_FAIL;
    
    StringS CalFileName = testnames[0];//"RF32_ModTest_Source_Calfactors_6Ghz";

    if (SourceLevel >= 0.0)
        CalFileName += "_Level_P" + MATH.Truncate(MATH.Abs(SourceLevel)).GetText() + "dBm"; 
    else
        CalFileName += "_Level_M" + MATH.Truncate(MATH.Abs(SourceLevel)).GetText() + "dBm"; 

    if(Using_Direct_Generators)
        CalFileName = CalFileName + "_Using_DirectGenerator_";
    else
        CalFileName = CalFileName + "_Using_RF_Tester_";
    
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

	if(Using_Direct_Generators)
        LabBrick_initialize_labbricks();
    
    char			tStr[200];
    int				tNum;
    
    tNum = 10000;
    
    
    // Get Frequencies from File and Limits
    StringS1D freqFiles, testNamesS1D(testnames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                    
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]); 
    UnsignedS num_Freqs = FreqAndLimits.GetSize(2);
    FreqAndLimits.Print();
    
    FloatS2D ModTestCalFactors(9,num_Freqs,-1000.0);
    
    ModTestCalFactors[0] =  S2D_Transpose(FreqAndLimits)[0];
    
    FloatS CurrentCalFactor = -200.0;
    FloatS Measured_Power_Level = -300.0;
    
    // Get List of TesterPorts and ModulePorts from Globals
    StringS2D Cal_PortList_Array = Globals::GetCalibrationPortList();
    
    //Loop Thru List of Ports
    StringS FixturePort = "";
    UnsignedS RFPortNum = -1;
    UnsignedS Gen_GPIB_Addr = 0;
    
    
    for (UnsignedS CalFactorColumn = 0; CalFactorColumn < Cal_PortList_Array.GetSize(2); ++CalFactorColumn)
    {
    
        RFPortNum = CONV.StringToUnsigned(Cal_PortList_Array[CalFactorColumn][0]);
        
	//        PinM rfSrcPort = portNames[RFPortNum-1];//(RF_PORT)(unsigned)(RFPortNum - 1);
        PinM rfSrcPort = Globals::GetGabPin(RFPortNum);
        
        Gen_GPIB_Addr = CONV.StringToUnsigned(Cal_PortList_Array[CalFactorColumn][1]);
        FixturePort = Cal_PortList_Array[CalFactorColumn][2];
    
        DLOG.Text("RF Port(if calibrating RF Tester) = " + RFPortNum.GetText());
        DLOG.Text("      Source GPIB or LabBrick S/N = " + Gen_GPIB_Addr.GetText());
    
        OperatorString = "Connect Power Probe to " + FixturePort + " on Fixture -- Press Enter to Continue or Q to quit";
        if(ContinueMessagePrompt(OperatorString, false, UserQuit))
        {
            if (Using_Direct_Generators)
            {
                /*
                FOR GPIB GENERATORS
                Generator_Reset (Gen_GPIB_Addr);
                Generator_Set_RF_State(Gen_GPIB_Addr, true);
                Generator_Set_Ref(Gen_GPIB_Addr, false);
                Generator_Set_Level(Gen_GPIB_Addr, SourceLevel);
                TIME.Wait(0.0);
                FOR GPIB GENERATORS
                */
                                TIME.Wait(0.0);
            }
            else

    
            for (int i = 0; i < num_Freqs; i++)
            {
                if (Using_Direct_Generators)
                {
                    /*
                    FOR GPIB GENERATORS
                    TIME.Wait(10msec);
                    Generator_Set_Freq(Gen_GPIB_Addr, FreqAndLimits[i][0]);
                    TIME.Wait(10msec);
                    Generator_Set_Level(Gen_GPIB_Addr, SourceLevel);
                    TIME.Wait(0.0);
                    FOR GPIB GENERATORS
                    */
                    LabBrick_SetFreq(Gen_GPIB_Addr, FreqAndLimits[i][0]);
                    LabBrick_SetLevel(Gen_GPIB_Addr, SourceLevel);
                }
                else
                
                RF.DefineSetup("SrcCalMode",rfSrcPort,RF_SOURCE_CW,RF_DEFAULT_MODE);
                RF.ResolveSetup("SrcCalMode");
                
                //Need to add if resolve is OK
                if (!RFDIAG.GetSetupResolved())
                {
                    cout << "bad setup" << endl;
                    throw std::exception();
                }
                
                RF.SelectSetup("SrcCalMode");
                
                RF.SetSource(rfSrcPort, SourceLevel, FreqAndLimits[i][0]);
                
                TIME.Wait(50msec); 
                //ADD RF32 source setup
                
     
                TIME.Wait(25msec);

                if(PowerSensorType == RF_MODTEST_SPECAN)
                    Measured_Power_Level = Get_Max_Level(SPEC_AN_GPIB_ADDR, FreqAndLimits[i][0]);
                else
                    Measured_Power_Level = meterMan->MeasureDbm(power_sensor_type, FreqAndLimits[i][0], SourceLevel );

                if (Using_Direct_Generators)
                    DatalogString = "Generator at GPIB Address [" + Gen_GPIB_Addr + "] ";
                else
                    DatalogString = "RF Port [" + RFPortNum + "] ";
                    
                CurrentCalFactor = SourceLevel - Measured_Power_Level;
                DatalogString += "-> Fixture Port [" + FixturePort + "] @ " + FloatS((FreqAndLimits[i][0] / 1e6)).GetText() + "MHz";
                DLOG.Value(CurrentCalFactor,FreqAndLimits[i][1],FreqAndLimits[i][2], "dB", DatalogString, bin, Test_Failed);
    
                ModTestCalFactors[CalFactorColumn+1][i] = CurrentCalFactor;
    
                TIME.Wait(0.0);
            }
            TIME.Wait(0.0);
        }
        else
        {
            break;
            Test_Failed = true;
        }
        TIME.Wait(0.0);
    }
    
    if(!UserQuit)
    {
        Globals::SaveSourceCalFactors(ModTestCalFactors, CalFileName);
    }

	if(Using_Direct_Generators)
       //LabBrick_close_bricks();

    cout << endl << " RF ModTest Source Calibration Completed" << endl;
    TIME.Wait(25msec);
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    return TestResult;
}


TMResultS TestFixtureSourceCal_Verify(RFModTestPowerSensorTypeS PowerSensorType, BoolS Using_Direct_Generators, FloatS SourceLevel)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS 		bin = "Fail";
    BoolS			UserQuit = false;
    
    int				tNum;
    tNum = 			11000;
    
    StringS			OperatorString = "";
    StringS			DatalogString = "";
    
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
    
	if(Using_Direct_Generators)
        LabBrick_initialize_labbricks();
    
    Globals::SetModuleType(RF_MODTEST_NO_MODULE);
    
    // Get Frequencies from File and Limits
    StringS1D freqFiles, testNamesS1D(testnames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                    
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]); 
    UnsignedS num_Freqs = FreqAndLimits.GetSize(2);
    
    FloatS   CurrentLevel = -200.0;
    
    // Get List of TesterPorts and ModulePorts from Globals
    StringS2D Cal_PortList_Array = Globals::GetCalibrationPortList();
    
    //    const StringS portNames[32] = {"RF32_1","RF32_2","RF32_3","RF32_4","RF32_5","RF32_6","RF32_7","RF32_8","RF32_9","RF32_10","RF32_11","RF32_12","RF32_13","RF32_14","RF32_15","RF32_16","RF32_17","RF32_18","RF32_19","RF32_20","RF32_21","RF32_22","RF32_23","RF32_24","RF32_25","RF32_26","RF32_27","RF32_28","RF32_29","RF32_30","RF32_31","RF32_32"};
    //Loop Thru List of Ports
    StringS FixturePort = "";
    UnsignedS RFPortNum = 999;
    FloatS CurrentFreq = 0.0;
    FloatS CorrectedSourceLevel = -200.0;
    FloatS CalFactor = -200.0;
    FloatS ExpectedLevel = -200.0;
    FloatS Level_Error = -200.0;
    
    for (RWStringS2DIter it2 = Cal_PortList_Array.Begin(); !it2.End(); ++it2)
    {
        RFPortNum = CONV.StringToUnsigned((*it2)[0]);
	//        PinM rfSrcPort = portNames[RFPortNum-1];
        PinM rfSrcPort = Globals::GetGabPin(RFPortNum);
       
        FixturePort = (*it2)[2];
    
        UnsignedS Gen_GPIB_Addr = 0;
    
        Gen_GPIB_Addr = Globals::GetGPIBAddr_6_to_8GHz_Generator(FixturePort);
    
        DLOG.Text("RF Port(if calibrating RF Tester) = " + RFPortNum.GetText());
        DLOG.Text("      Source GPIB or LabBrick S/N = " + Gen_GPIB_Addr.GetText());

        OperatorString = "";
    
        OperatorString = "Connect Power Probe to " + FixturePort + " on Fixture -- Press Enter to Continue or Q to quit";
    
        if(ContinueMessagePrompt(OperatorString, false, UserQuit))
        {
            if (Using_Direct_Generators)
            {
                /*
                FOR GPIB GENERATORS
                Generator_Reset (Gen_GPIB_Addr);
                Generator_Set_RF_State(Gen_GPIB_Addr, true);
                Generator_Set_Ref(Gen_GPIB_Addr, false);
                Generator_Set_Level(Gen_GPIB_Addr, SourceLevel);
                TIME.Wait(0.0);
                FOR GPIB GENERATORS
                */
                LabBrick_SetLevel(Gen_GPIB_Addr, SourceLevel);

                TIME.Wait(0.0);
            }
            else
     
            for (int i = 0; i < num_Freqs; i++)
            {
                CurrentFreq = FreqAndLimits[i][0];
                
                if (Using_Direct_Generators)
                {
                    /*
                    FOR GPIB GENERATORS
                    TIME.Wait(10msec);
                    Generator_Set_Freq(Gen_GPIB_Addr, FreqAndLimits[i][0]);
                    TIME.Wait(10msec);
                    Generator_Set_Level(Gen_GPIB_Addr, SourceLevel);
                    TIME.Wait(0.0);
                    FOR GPIB GENERATORS
                    */
                    LabBrick_SetFreq(Gen_GPIB_Addr, CurrentFreq);
                }
                else
                
                RF.DefineSetup("SrcCalMode",rfSrcPort,RF_SOURCE_CW,RF_DEFAULT_MODE);
                RF.ResolveSetup("SrcCalMode");
                
                //Need to add if resolve is OK
                if (!RFDIAG.GetSetupResolved())
                {
                    cout << "bad setup" << endl;
                    throw std::exception();
                }
                
                RF.SelectSetup("SrcCalMode");
                
                RF.SetSource(rfSrcPort, SourceLevel, CurrentFreq);
                
                TIME.Wait(50msec); 
                
                if(PowerSensorType == RF_MODTEST_SPECAN)
                    CurrentLevel = Get_Max_Level(SPEC_AN_GPIB_ADDR, FreqAndLimits[i][0]);
                else
                    CurrentLevel = meterMan->MeasureDbm(power_sensor_type, FreqAndLimits[i][0], SourceLevel );

                if (Using_Direct_Generators)
                    DatalogString = "Verify ModTest Source Cal, Generator at GPIB Address [" 
                        + Gen_GPIB_Addr.GetText() + "]";
                else
                    DatalogString = "Verify ModTest Source Cal, RF Port [" + RFPortNum.GetText() + "]";

                DatalogString += " -> Fixture Port [" + FixturePort + "] @ " + (CurrentFreq/1e6).GetText() + "MHz";
                CalFactor = Globals::Get_Modtest_SourceCalFactor(CurrentFreq, FixturePort);
                ExpectedLevel = SourceLevel - CalFactor;
                Level_Error = CurrentLevel - ExpectedLevel;

                if(RF_ModTest_Cal_Verify_DebugLevel)
                {
                    DLOG.Text("  SourceLevel = " + SourceLevel.GetText());
                    DLOG.Text("    CalFactor = " + CalFactor.GetText());
                    DLOG.Text("ExpectedLevel = " + ExpectedLevel.GetText());
                    DLOG.Text(" CurrentLevel = " + CurrentLevel.GetText());
                }
                DLOG.Value(Level_Error, FreqAndLimits[i][1],FreqAndLimits[i][2], "dB", DatalogString, bin, Test_Failed);
                
                TIME.Wait(0.0);
            }
            TIME.Wait(0.0);
        }
        else
        {
            break;
        }
    }

	if(Using_Direct_Generators)
      //  LabBrick_close_bricks();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    return TestResult;
}

