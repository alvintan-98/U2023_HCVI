//#include <Unison.h>
#include <UnisonDiag.h>
#include <UnisonIncludeDiag.h>
//#include <UnisonBIFs.h>
#include <math.h>
//#include "RF32.h"
//#include "StepBusIo.h"
#include <DiagCommonSupport.h>
//#include "signalGeneration.h"
#include "HmmGlobals.h"
#include "HMM_Registers.h"
#include "SpectrumAnalyzer.h"
#include <stdio.h>

#include "dspFunctionsSV.h"
#include "dspMeasurementSV.h"

using namespace std;
using namespace UTL;

const unsigned short RF32_REG_MSB_ID            = 0x00;
const unsigned short RF32_REG_MSB_REV_EEPROM    = 0x01;
const unsigned short RF32_REG_MSB_RESET         = 0x09;
const unsigned short RF32_REG_MSB_TEST_1        = 0x20;
const unsigned short RF32_REG_MSB_DIG           = 0x30;
const unsigned short RF32_REG_MSB_DIG_MUX_IN    = 0x31;
const unsigned short RF32_REG_MSB_DIG_MUX_OUT   = 0x32;
const unsigned short RF32_REG_MSB_POWER_MONITOR = 0x33;
const unsigned short RF32_REG_MSB_DIG_GAIN      = 0x34;
const unsigned short RF32_REG_MSB_ADC           = 0x40;
const unsigned short RF32_REG_MSB_ADC_DATA      = 0x41;
const unsigned short RF32_REG_MSB_TEST_2        = 0x51;
const unsigned short RF32_REG_MSB_TEST_3        = 0x52;
const unsigned short RF32_REG_MSB_TEST_4        = 0x54;
const unsigned short RF32_REG_MSB_TEST_5        = 0x58;
const unsigned short RF32_REG_MSB_CLOCK_STATUS  = 0xD0;
const unsigned short RF32_REG_MSB_MOD_BROADCAST = 0xDF;

// module register address
const unsigned short RF32_REG_MOD_TEST      = 0x00;
const unsigned short RF32_REG_MOD_REV_RESET = 0x01;
const unsigned short RF32_REG_MOD_UFM_SETUP = 0x02;
const unsigned short RF32_REG_MOD_UFM_WRITE = 0x03;
const unsigned short RF32_REG_MOD_UFM_READ  = 0x04;
const unsigned short RF32_REG_MOD_ATTEN     = 0x05;
const unsigned short RF32_REG_MOD_DET_ENA   = 0x06;
const unsigned short RF32_REG_MOD_PWR_ENA   = 0x08;
const unsigned short RF32_REG_MOD_ADC_CONF  = 0x09;
const unsigned short RF32_REG_MOD_ADC_DATA  = 0x0A;
const unsigned short RF32_REG_MOD_IF_FILTER = 0x17;
const unsigned short RF32_REG_MOD_DP1       = 0x18;
const unsigned short RF32_REG_MOD_DP2       = 0x19;
const unsigned short RF32_REG_MOD_ANA_MUX   = 0x1A;

FloatS AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,
   	FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm); 
    FloatS Power(int numPoints, FloatS1D inArray, double clkFreq, double chFreq);
    
TMResultM  HmmModuleDumpRegisters(UnsignedS Brick, UnsignedS Module, BoolS Debug)
{
    DumpModuleRegisters( Brick, Module, Debug);
  
    return TM_PASS;
}
//======================


//======================
TMResultM  HmmModuleTestRegisterTest(UnsignedS Brick, UnsignedS Module, BoolS Debug)
{
    UnsignedS AddressOffset=0;  //test register
    UnsignedS readback;
    UnsignedS writeData=0;
    printf("HMM Module %d Test Register Test\n", Module.GetScalarValue());
    
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Initial Test Register Value: 0x%x\n", readback.GetScalarValue());
    
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    writeData=0x5555;
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    writeData=0xAAAA;
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    return TM_PASS;
}

TMResultM  HmmModuleRegisterWrite(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, UnsignedS writeData, BoolS Debug)
{
    UnsignedS readback;
    printf("HMM Module %d Register 0x%x Write 0x%x \n", Module.GetScalarValue(), AddressOffset.GetScalarValue(),
               writeData.GetScalarValue());
    
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Initial Register Value: 0x%x\n", readback.GetScalarValue());
    
   // printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
        
    return TM_PASS;
}
TMResultS ReadHmmMonitors(UnsignedS Brick, UnsignedS Module)
//void ReadHmmMonitors(UnsignedS Brick, UnsignedS Module)
//TMResultS QPMonitor(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum, BoolS Eeprom)
{


	  UnsignedS TNum = TESTNUM_HMM_MONITORS;
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "fail";
    StringS                 TestName = ""; 
    StringS		TestString = "";
    FloatS		LowLim = -1000.0;
	  FloatS		HighLim = 1000.0;
    //RFDIAG.ReadHmmMonitor
    FloatS    RegReadFloatValue;
    FloatS MeasValue = 0.0;
    FloatS MonitorWait = 1.0e-3;
    
    LowLim = 0.150;
    HighLim = 0.180;
    printf("\nTesting RFDIAG.ReadHmmMonitor()\n");
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH1_PWR, MonitorWait);
   	TestString = "  RF_HMM_7_0V_CH1_PWR ";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);  
	   
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH2_PWR, MonitorWait);
   	TestString = "  RF_HMM_7_0V_CH2_PWR ";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 2.0;
    HighLim = 2.2;

    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
    TestString = "  RF_HMM_RF_VOUT_CH1";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
    TestString = "  RF_HMM_RF_VOUT_CH2";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
  
    LowLim = 0.080;
    HighLim = 0.100;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
    TestString = "  RF_HMM_LO_MON_CH1";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
    TestString = "  RF_HMM_LO_MON_CH2";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 2.6;
    HighLim = 2.8;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_2_7V_CH2_PWR, MonitorWait);
    TestString = "  RF_HMM_2_7V_CH2_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 4.9;
    HighLim = 5.1;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_5_0V_PWR, MonitorWait);
    TestString = "  RF_HMM_5_0V_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 2.8;
    HighLim = 3.1;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_0V_CH1_PWR, MonitorWait);
    TestString = "  RF_HMM_3_0V_CH1_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 3.1;
    HighLim = 3.4;
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_3V_CH1_PWR, MonitorWait);
    TestString = "  RF_HMM_3_3V_CH1_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, bin, Test_Failed, ++TNum);
    
    LowLim = 30.0;
    HighLim = 50.0;   
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH1_TEMP, MonitorWait);
    TestString = "  RF_HMM_CH1_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH2_TEMP, MonitorWait);
    TestString = "  RF_HMM_CH2_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LNA_TEMP, MonitorWait);
    TestString = "  RF_HMM_LNA_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, bin, Test_Failed, ++TNum);
    
    
    
    TIME.Wait(100msec);

    TMResultS           tst_rslt        = TM_FAIL;

	        
        
   if (Test_Failed == true)
        tst_rslt= TM_FAIL;    
    else
        tst_rslt= TM_PASS;      
        
        

	return tst_rslt;
}

TMResultM  PowerUpModule(UnsignedS Brick, UnsignedS Module)
{
            RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
            RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
            //RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
            RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20 GHz SGS PCIe
            //RF.SetAutoCalLoadBoardExternalSourceOn();
            printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);
            RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
            RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
    return TM_PASS;
}

TMResultM  PowerDownModule(UnsignedS Brick, UnsignedS Module)
{

RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20GHz SGS bench
//    RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
            printf("Powering Down Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xAA);
                RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);

    RFDIAG.CloseAutoCalLoadBoard(false);
    return TM_PASS;
}


TMResultM  SetDigiPots(UnsignedS Brick, UnsignedS Module, UnsignedS Setting)
{
    printf("Setting Digi-Pots to 0x%x\n", Setting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, Setting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+Setting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, Setting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+Setting);  //RF Port 2, digi-pot chan 1

    return TM_PASS;
}

TMResultM  SetLOMux(FloatS Freq, FloatS Level)
{
    printf("Setting LO Mux for HMM\n");
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=Freq;
    FloatS      loLevel=Level;
    loFreqLevel[0] = loFreq;
    loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
    RFDIAG.SetMuxInput(1, 3, RF_MUX_HMM, 31.75);

    return TM_PASS;
}

TMResultM  ReadModuleMonitors(UnsignedS Brick, UnsignedS Module)
{
    //RFDIAG.ReadHmmMonitor
   // printf("Reading Brick %d, Module %d Monitors:\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    //ReadHmmMonitors(Brick, Module);
    //return TM_PASS;
    //////
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
      UnsignedS TNum = TESTNUM_HMM_MONITORS;
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "fail";
    StringS                 TestName = ""; 
    StringS		TestString = "";
    FloatS		LowLim = -1000.0;
	  FloatS		HighLim = 1000.0;
    //RFDIAG.ReadHmmMonitor
    FloatS    RegReadFloatValue;
    FloatS MeasValue = 0.0;
    FloatS MonitorWait = 1.0e-3;
    
    LowLim = 0.151;
    HighLim = 0.181;
    printf("\nTesting RFDIAG.ReadHmmMonitor()\n");
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH1_PWR, MonitorWait);
   	TestString = "  RF_HMM_7_0V_CH1_PWR ";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, UTL_VOID, Test_Failed, ++TNum);
	   
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH2_PWR, MonitorWait);
   	TestString = "  RF_HMM_7_0V_CH2_PWR ";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, UTL_VOID, Test_Failed, ++TNum);

    
    LowLim = 2.0;
    HighLim = 2.2;

    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
    TestString = "  RF_HMM_RF_VOUT_CH1";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
    TestString = "  RF_HMM_RF_VOUT_CH2";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);

    
    LowLim = 0.050;
    HighLim = 0.125;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
    TestString = "  RF_HMM_LO_MON_CH1";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, UTL_VOID, Test_Failed, ++TNum);

    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
    TestString = "  RF_HMM_LO_MON_CH2";
    DLOG.Value(MeasValue, LowLim, HighLim, " A", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    LowLim = 2.45;
    HighLim = 3.050;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_2_7V_CH2_PWR, MonitorWait);
    TestString = "  RF_HMM_2_7V_CH2_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);

    LowLim = 4.7;
    HighLim = 5.3;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_5_0V_PWR, MonitorWait);
    TestString = "  RF_HMM_5_0V_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);
  
    LowLim = 2.7;
    HighLim = 3.3;
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_0V_CH1_PWR, MonitorWait);
    TestString = "  RF_HMM_3_0V_CH1_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    LowLim = 3.0;
    HighLim = 3.6;
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_3V_CH1_PWR, MonitorWait);
    TestString = "  RF_HMM_3_3V_CH1_PWR";
    DLOG.Value(MeasValue, LowLim, HighLim, " V", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    LowLim = 0.0;
    HighLim = 60.0;   
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH1_TEMP, MonitorWait);
    TestString = "  RF_HMM_CH1_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, UTL_VOID, Test_Failed, ++TNum);

    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH2_TEMP, MonitorWait);
    TestString = "  RF_HMM_CH2_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    MeasValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LNA_TEMP, MonitorWait);
    TestString = "  RF_HMM_LNA_TEMP";
    DLOG.Value(MeasValue, LowLim, HighLim, " deg C", TestString, UTL_VOID, Test_Failed, ++TNum);
    
    
    TIME.Wait(100msec);

    TMResultS           tst_rslt        = TM_FAIL;

	        
        
   if (Test_Failed == true)
        tst_rslt= TM_FAIL;    
    else
        tst_rslt= TM_PASS;      
        
        

	return tst_rslt;
    /////
}

double dsptest_dual(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
{
  //rev(pin);
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
  PinM pinslot = pin.GetPinM();//"DIGHB45";
  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
  double maxLevel = 0.0;
  
  //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
  //DSP.Initialize(otherpin);
  DSP.Initialize(pin);
  
 // DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
  DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
   //  DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
   //  DSP.SetCommonModeOffset(pin, 0.0);               //for HSB
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 50e6); //for HSB
  DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
  //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
  }
  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  TIME.Wait(0.1);
  DSP.Start(pin);
 // DSPDIAG.DumpRegisters(pinslot);
 // DSPDIAG.DumpRegisters(pinNext);
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
//  cout << DSP.Wait(pin) <<endl;
  DSP.Wait(pin);
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
  maxLevel = fundAmp.GetScalarValue();
  //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;

#if 0
  //---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {sinadLLimit = 50;}
    DlogTestName = pin.GetText() + " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
#endif
  if(pincount >1)
  {
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
      std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  }
  //std::cout << "--------------------------------------------"<<endl;
  
  return maxLevel;
}
//==

double dsptest_dual_raven_2(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
{

    //rev(pin);
    UnsignedS loops = 1;
    FloatS Res = 1000;
    FloatM rate = ClkRate;
    FloatS ddsClk = ClkRate;
    UnsignedS point = ClkRate/Res;
    //point = 4096;
    BoolS extClk = false;
    PinM pinslot = pin.GetPinM();//"DIGHB45";
    PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
    double maxLevel = 0.0;

    //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
    //DSP.Initialize(otherpin);
    //DSP.Initialize(pin);
    
    

    //DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    //DSPDIAG.OpenRelay(pin[0], 0x03);
    //DSPDIAG.OpenRelay(pin[0], 0x03);
    //DSPDIAG.CloseRelay(pin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    //DSPDIAG.CloseRelay(pin[0],0x064);
    
    // DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
    //  DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
    //  DSP.SetCommonModeOffset(pin, 0.0);               //for HSB
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
    

    //DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
    //   DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
    //   DSP.SetCommonModeOffset(pin, 0.0);               //for HSB

    //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
    if (loops > 1)
        DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
    DSP.DefineWaveform("wave", pin);
    DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6); //for HSB
    DSP.SetRange("wave", 1.0); //for HSB
    DSP.SetSampleRate("wave", rate); //163.84e6

// DSP.SetUTPAveraging("wave", avg);
    DSP.SetPoints("wave", point*loops);
    DSP.Select("wave", pin);
    DSP.Prepare();
    //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
    //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
    if(extClk == true)
    {
        ddsClk = ClkRate;//100.0e6;
        DSPDIAG.SetDDS(pinslot, ddsClk);
        DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
    }
    //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
    //DSPDIAG.SetDDS(pinslot, ddsClk);
    //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
    TIME.Wait(0.1);
    DSP.Start(pin);
// DSPDIAG.DumpRegisters(pinslot);
// DSPDIAG.DumpRegisters(pinNext);
    TIME.Wait(avg/Res);
    FloatM2D data, data_sim(2, point*loops);
//  cout << DSP.Wait(pin) <<endl;
    DSP.Wait(pin);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    //FloatS1D data(DigNumSamples);
    FloatS1D c1(point*loops);
    FloatS1D c2(point*loops);
    c1= data[SITE_1][0];
    //c2= data[SITE_1][1];

    if(debugPlot == true)
    {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        myPlot.PlotTimeDomain(mySeries, c1, ClkRate);
        //myPlot.Close();

        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);
        my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
        //my2ndPlot.Close();
    }
    IntS pincount = pin.GetNumPins();
    if(pincount >1)
    {
        c2= data[SITE_1][1];
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, c2, ClkRate);
            //myPlot.Close();

            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);
            my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
            //my2ndPlot.Close();
        }

    }
    double chFreq = inputFreq;//10.0e6;
//  FloatS outTHD_dB = 0;
//  FloatS outSINAD_dB = 0;
//  FloatS outSNHR_dB = 0;
//  FloatS outSFDR_dB = 0;
//  FloatS fundAmp    = 999.99;
    FloatS powerVal = Power(point, c1, ClkRate, chFreq);
    maxLevel = powerVal.GetScalarValue();
    //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
    //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;



    //std::cout << "--------------------------------------------"<<endl;

    return maxLevel;
}


FloatS Power(int numPoints, FloatS1D inArray, double clkFreq, double chFreq)
{

    char timeStamp[200];
    struct tm* t;
// char filename[512];

    time_t curTime;
    curTime=time(0);
    t=localtime(&curTime);
    sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

    int index = 7;
// Allocate Data Array Memory
    int *binArray    = new int [index];
    float *harmArray = new float[index];
    int fundBin = 1101;
    int numHarms = 2;
    bool inDB    = true;

    int lowerInBandBin = 1;
    int UpperInBandBin = (int)(numPoints/2.0) - 2;
    bool avgPwr  = false;
    bool rmsBool = false;
    float percent = 10.0;
    double *fundTone = new double[1];
    FloatS1D MagTempSV(numPoints);
    FloatS1D outHarmArray(numHarms);
    fundTone[0]= chFreq;
    if(clkFreq != 0)
    {
        fundBin = CalculateBin (numPoints, clkFreq, fundTone);
    }
//printf("Fund Bin = %i  Size = %i\n", fundBin, MagTempSV.GetSize());
    LogdBm(numPoints, 50.0, inArray,  MagTempSV);

    return MagTempSV[fundBin];
}


void  ConnectMap(UnsignedS Channel, StringS &testChan, StringS &sourceChan, StringS &LOChan, BoolS DRF)
{
//StringS     testChan, sourceChan, LOChan;

const char* test_chan[2] = {"J1004",
                             "J2004"};
                             
 const char* source_chan[2] = {"J1003",
                               "J2003"}; 
                               
 const char* LO_chan[2] = {"J1001",
                           "J2001"};                            
                              
   switch(Channel)
                {
                    case 1: 
                    { 
                      if (!DRF){
                      testChan =  test_chan[0];}
                      else testChan ="J1002";
                       sourceChan = source_chan[0]; 
                       LOChan = LO_chan[0];
                        break;
                    }
                    case 2:
                    { 
                       if (!DRF){
                      testChan =  test_chan[1];}
                      else testChan ="J2002";
                       sourceChan = source_chan[1];
                       LOChan = LO_chan[1];
                        break;
                    }
                    default: break;
                } 

   
}



TMResultM ReadCPLDRev(UnsignedS Brick)
{
    UnsignedS RegisterReadValue;
    
    RegisterReadValue = RFDIAG.GetFPGARevision(Brick);
    printf("Reading Brick FPGA Revision: 0x%x\n",RegisterReadValue.GetScalarValue());
    if(0x8 == RegisterReadValue)
    {
        printf("  Test Passed!\n");
    }
    else
    {
        printf("  Test Failed! Expected Revision 0x08\n");
        return TM_FAIL;
    }
    
    for(UnsignedS Module = 1; Module <=4; Module=Module+1)
    {
        BoolS hmmValid = false;
        
        hmmValid = RFDIAG.IsHmmValid(Brick, Module);
        printf("\n**** Hmm Module %d is %spresent *****\n",Module.GetScalarValue(), hmmValid?"":"not ");
        
        if(hmmValid)
        {
            printf("\nGetHmmCPLDRevision Test\n");
            RegisterReadValue = RFDIAG.GetHmmCPLDRevision(Brick, Module);
            printf("   CPLD revision 0x%x\n", RegisterReadValue.GetScalarValue());
            if(0x6 != RegisterReadValue)
            {
                printf("   Test Failed! Expected CPLD Rev 0x6\n");
                return TM_FAIL;
            }
            else
                printf("   Test Passed!\n");
        }
    }        
    return TM_PASS;
}

TMResultM  SetIFFilter(UnsignedS Brick, UnsignedS Module, UnsignedS Filter)
{
    if(0 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to GND\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x3DE);  //RF Filter = GND
    }
    else if (1 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to 45MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 45MHz
    }
    else if (2 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to 190MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 190MHz
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
    }
    return TM_PASS;
}

TMResultM SetDSA(UnsignedS Brick, UnsignedS Module, FloatS DSA)
{
    UnsignedS RegisterReadValue;
    FloatS readDSA;

    if(DSA > 31.75)
        DSA = 31.75;
    
    if(DSA < 0.0)
        DSA=0.0;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_ATTEN, DSA);
    readDSA = (FloatS)((RegisterReadValue & 0x7f)/4.0);

    if((0x300 & RegisterReadValue) != 0x300)
        printf("SetDSA Failed to set both channels! reg value: 0x%x\n", RegisterReadValue.GetScalarValue());
        
    if(DSA != readDSA)
    {
        printf("SetDSA Failed! Expected %.2f, readback %.2f (reg value:0x%x)\n",  DSA.GetScalarValue(), readDSA.GetScalarValue(), RegisterReadValue.GetScalarValue());
        return TM_FAIL;
    }

    return TM_PASS;
}
#define GEN_SETTLING_TIME 0.1
#define ANALYZER_WAIT 3.0 
TMResultM SetIFDSA(UnsignedS Brick, UnsignedS Module, UnsignedS Channel, FloatS DSA,  FloatS DSAStepSize, BoolS DsaAll, FloatS LOOffset, BoolS OperInteractive, UnsignedS DigiPotSetting,BoolS CorrectGen, BoolS UseAnalyzer)
{
    
    RF.CloseAutoCalLoadBoard();
    RF.OpenAutoCalLoadBoard();
    
    UnsignedS RegisterReadValue;
    FloatS readDSA;
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=(10.0e9+LOOffset)/2;
    FloatS      loLevel=4;
    FloatS      rfFreq=10.0e9;
    FloatS      rfLevel=-6.0;
    FloatS      PadSize=64;
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;
    StringS DatalogString  = " ";
    
    //FloatS2D cableLoss = ReadSVArray("/u/wyu/projects/hmm/data/20200113/SourceCableCal.txt");
    FloatS2D cableLoss = ReadSVArray("/opt/ltx_nic/calfiles/SourceCableCal.txt");
    IntS row=cableLoss.GetSize(2);  //row number
    
    rfFreq=cableLoss[20][0];
    rfLevel=rfLevel-cableLoss[20][1];
    
    int         AnalyzerAddr = 18;
    double      AnalyzerCenterFreq = LOOffset;
    double      AnalyzerMaxLevel=0.0;
    double      lastAnalyzerMaxLevel=0.0;
    STISTATUS status;
    StringS     testChan, sourceChan, LOChan;
    
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20 GHz SGS bench
    //RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
    StringS       testName; 
    IntS   arraySize = 16;
    //IntS sIZE = 128;
    //IntS sIZE =(((LOFreqStop-LOFreqStart)+1)/LOFreqStepSize +1);
    IntS sIZE = ((32/ DSAStepSize));
    
    FloatS2D FundAMP(0.0,0.0);
    FundAMP.Resize(sIZE, 3);
    
    FloatS2D FundAMP1(0.0,0.0);
    FundAMP1.Resize(sIZE, 3);
   
    StringS1D Header(3);
    Header[0]="DSA";
    Header[1]="Attenuation";
    Header[2]="IF monitor";
    
   /* FloatS2D Results(3,arraySize,0.0);
    StringS1D Header(3,"");
    Header[0] = "DSA";
    Header[1] = "Power";  */

    
    
      //
   TMResultS TestResult      = TM_PASS;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "fail";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            =TESTNUM_HMM_IF_DSA; 
        
   FloatS1D FreqLevel(2,0.0); 
   FloatS LoLim, HiLim;
   
   ConnectMap(Channel,testChan,sourceChan,LOChan,false);  // get J numbers to connect
   
   PinML msrPin;
  
	
	if (!UseAnalyzer)
	    {
		        //msrPin="DIGHSB5AP";  
                msrPin="Slot8_DIG_2";
            printf("Using Digitizer Measure Pin %s\n", (const char *)msrPin.GetName());
			}
		

    if(DSA > 31.75)
        DSA = 31.75;
    
    if(DSA < 0.0)
        DSA=0.0;
    //RFDIAG.OpenAutoCalLoadBoard(false);

    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1
    int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);

    
    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());

	std::string	modulePartNum = (const char*)SYSTEMDIAG.ReadPartNumber(slot, (0x10+Module));
	std::string	moduleVersion = (const char*)SYSTEMDIAG.ReadBoardVersion(slot, (0x10+Module));

	printf("Module Part Number: %s-%s \n", modulePartNum.c_str(), moduleVersion.c_str()); 


   StringS	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
 


	std::string	moduleRevsion = (const char*)SYSTEMDIAG.ReadBoardRevision(slot, (0x10+Module));
	printf("Module Revision: %s \n", moduleRevsion.c_str()); 



       if(LOOffset<50e6)
    {
        printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
    }
    else if (LOOffset<200e6)
    {
        printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
    }   
    
      rfFreqLevel[0] = rfFreq;
      rfFreqLevel[1] = ceil(rfLevel); //+ (CorrectGen?GetGeneratorCorrection(rfFreq):0.0); NEED TO ADD THIS BACK IN

    printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
    TIME.Wait(GEN_SETTLING_TIME);
    
    loFreqLevel[0] = loFreq;
	  loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, -10.0);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
        TIME.Wait(ANALYZER_WAIT);

    }
    if(UseAnalyzer)
    {
    
    IO.Print(IO.Stdout,"\n\n -----> Connect SA to port "+testChan+" \n        Connect Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        Connect LO Cable to "+LOChan+"\n");
    }
    else
        IO.Print(IO.Stdout,"\n\n -----> Connect DigHsb J016 to port "+testChan+" \n        Connect Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        Connect LO Cable to "+LOChan+"\n");
 
       if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }

    
    
    rfFreqLevel[0] = rfFreq;
		rfFreqLevel[1] = ceil(rfLevel);// + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);

//		printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
        RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
        //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
        
        TIME.Wait(0.05);
        RFDIAG.SetHmmIFDSA(Brick, Module, 0.0,Channel);
        //RFDIAG.SetHmmIFDSA(Brick, Module, 0.0);
        RFDIAG.SetHmmIFFilter( Brick, Module, RF_HMM_IF_FILTER_50MHz);
            //TIME.Wait(3);
            
           
     
     if(UseAnalyzer)
            {
                TIME.Wait(0.5);
                //Read the Analyzer Power
                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                TIME.Wait(ANALYZER_WAIT);
           
           
           }
			else
			{
            TIME.Wait(0.05);
				        //Read power using the HB Dig
				       AnalyzerMaxLevel = dsptest_dual(msrPin, 102.4e6, 16, false, (FloatS)AnalyzerCenterFreq);
                //AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);       
                TIME.Wait(0.05);
			}
      
            
                    
        
        FloatS RefMeas=AnalyzerMaxLevel;
      DLOG.Text("Reference Measurement with DSA set to "+DSA+" dB = "+RefMeas);
     // cout<<"Reference Measurement with DSA set to "<<DSA<<" dB="<<RefMeas<<endl;
      IntS index;  
      FloatS MeasValue;   
      //FloatS1D LoopLevel(6,0.0);
      
	  for(unsigned short bitVal = 1, index=0; bitVal <= 128; (DsaAll ? bitVal++ : bitVal<<=1), ++index)
      {
 
          //                     // Sets the mux input dsa corresponding to the passed input.
          //                     DSAvalue = 0.25*bitVal; // 0.25 dBm per bit
          DSA =0.25*bitVal; // 0.25 dBm per bit
          if(DSA > 31.75)
             DSA = 31.75;
          //for (DSA =0.25, index=0; DSA<=31.75;DSA+=DSAStepSize, ++index){
          
            RFDIAG.SetHmmIFDSA(Brick, Module,DSA,Channel);
            //RFDIAG.SetHmmIFFilter( Brick, Module, RF_HMM_IF_FILTER_50MHz);
            
              //
     if(UseAnalyzer)
            {
                TIME.Wait(1);
                //Read the Analyzer Power
                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                TIME.Wait(ANALYZER_WAIT);
           
           
           }
			else
			{
				        //Read power using the HB Dig
                        TIME.Wait(0.05);
				       //AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);
                       AnalyzerMaxLevel = dsptest_dual(msrPin, 102.4e6, 16, false, (FloatS)AnalyzerCenterFreq);
			}
      //
      
      if(1==Channel)
        {
           
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
        }
        else
        {
       
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
        }
      
      
               
               //FloatS attenValue = RefMeas -MATH.Average(LoopLevel);
               FloatS attenValue = RefMeas -AnalyzerMaxLevel;
               
               
               // TIME.Wait(0.5);
                FundAMP[index][0] = index;  //rfFreq;
                FundAMP[index][1] = attenValue;
                FundAMP[index][2] = ifMonitor;
                
                FundAMP1[index][0] = index;  //rfFreq;
                FundAMP1[index][1] = attenValue;
                FundAMP1[index][2] = ifMonitor;
                
                FloatS expected = DSA ; 
                 
               // if(index!=0){
              //  MeasValue = FundAMP[1][index]- FundAMP[1][index-1];}
             //   else 
                MeasValue = FundAMP[index][1];
                
                //FundAMP1[1][index] = MeasValue; /////????
              //if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
              
              FloatS loLimit = (expected*0.9) - 0.15;         
              FloatS hiLimit = (expected*1.1) + 0.15;     //DSAStepSize-0.25) 
          
                     
           //testName = "IFDSA @ "+DSA+" dB"; 
          
          //DatalogString = testName+rfFreq.GetText()+"MHz";
          DatalogString = "IFDSA @ "+DSA+" dB " + rfFreq.GetText()+ " MHz";
          DLOG.Value(MeasValue, loLimit, hiLimit, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

          //DLOG.Value(MeasValue,loLimit , hiLimit, "dB", DlogTestName, bin, Test_Failed,++TNum);
          //DLOG.Value(MeasValue, 0.0 , 0.3, "dB", DlogTestName, bin, Test_Failed,++TNum);                       
          
          //cout<<loLimit<<"  "<<MeasValue<<"  "<<hiLimit<<endl;
            }
      //}
        

    testName = "IFDSA";
    StringS date = DateTimeStamp();
    //StringS OutputFileName = "/HMM_DATA/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+"_"+date+".txt";
//StringS OutputFileName = "/HMM_DATA/"+testName+".txt";
    StringS OutputFileName = "/RF_DATA/temp_data/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+".txt";
    

    WriteSVArray(FundAMP1, Header, OutputFileName );
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);

    RF.CloseAutoCalLoadBoard();

    
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;

}

TMResultM GetDSA(UnsignedS Brick, UnsignedS Module)
{
    UnsignedS RegisterReadValue;    
    FloatS readDSA;

    RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_ATTEN, UTL_VOID);
    readDSA = (FloatS)((0x7f&RegisterReadValue)/4.0);

    printf("Readback of last DSA setting: Brick %d, Module %d DSA: %.2f (reg value:0x%x)\n", Brick.GetScalarValue(),  Module.GetScalarValue(), readDSA.GetScalarValue(), RegisterReadValue.GetScalarValue());
    return TM_PASS;
}


TMResultM GeneratorInit(UnsignedS Generator, FloatS RfFreq, FloatS RfLevel)
{
    FloatS1D freqLevel(2);
    
    freqLevel[0] = RfFreq;
    freqLevel[1] = RfLevel;
    
    switch(Generator)
    {
        case 1:
            RFDIAG.SendGeneratorCommand(RF_GENERATOR_1,RF_GENERATOR_FREQUENCY_AND_LEVEL,freqLevel);
            break;
        default:
        case 5:
            RFDIAG.SendGeneratorCommand(RF_GENERATOR_5,RF_GENERATOR_FREQUENCY_AND_LEVEL,freqLevel);
            break;
     }

    return TM_PASS;
}

TMResultM AnalyzerInit(IntS AnalyzerAddr, FloatS CenterFreq)
{
    double maxLevel;
    Read_max_level_from_spectrum(AnalyzerAddr, &maxLevel, CenterFreq.GetScalarValue());
    printf("Reading Max Level at %f Hz of %f dB\n", CenterFreq.GetScalarValue(), maxLevel);

    return TM_PASS;
}

#define LO_AMP_CURRENT_MAX 0.130  //130 mA
#define ANALYZER_WAIT 3.0   //3 secs for analyzer to sweep and find peak

//======================================================================
int CalculateBin (int N, double Fs, double *Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (*Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}

 //float THD (int numPoints, int toneBin, int nHarmonics, float *powerSpec, int *outBinHarm, float *outHarmArray)
 //FloatS measureTHD  (int numPoints, int toneBin, int nHarmonics, BoolS , int *outBinHarm, float *outHarmArray)
 //(numPoints, toneBin, inmHarms, inArray, inDB, lowerInBandBin , UpperInBandBin);
 FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin)
 {
  FloatS harmonicPwr = 0.0;
  FloatS local_THD_dB = 0;
  int index = 0;
  int bin   = 0;
  int i     = 0;
  int imageBand = 0;
  int image = 0;
  int tempBin = 0;
  int toneBin = fundBin;
  FloatS1D powerSpec(inPoints);
  Pwrfft (inPoints, false, timeArray , powerSpec);
  for(index = 2, i = 0; index <= numHarms; index++, i++)  //number of harmonic is 7  
  { 
	bin = ((index*toneBin)%inPoints);
	if(bin > inPoints/2)
    {
		bin = inPoints - bin;
		imageBand = (int)(2*bin/inPoints - 0.5);
		image = (int)(bin - imageBand*inPoints/2);
		if ((imageBand%2) == 0)
		{
			bin = image;
		}
		else
		{
			bin = inPoints/2 - image;
		}
	}
	if(bin == inPoints)
	{
		harmonicPwr = harmonicPwr + (0.5*powerSpec[bin]);
	}
	//if((bin != 0)&&(bin != toneBin)&&(bin != tempBin))
		if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(inPoints/2)))
	{
		harmonicPwr = harmonicPwr + powerSpec[bin];
		outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
		tempBin = bin;
	}
	else
	{
		;
	}
	//outBinHarm[i] = bin;
  }
  local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]); 
  return (local_THD_dB);
}

FloatS AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,
   	FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm)
{

//  FloatS2D FreqAndTHDLimits; 
//  FloatS2D FreqAndSINADLimits; 
//  FloatS2D FreqAndSNHRLimits; 
//  FloatS2D FreqAndSFDRLimits; 
//  StringS folderPath = SYS.GetProgramPath() ;  //get folder path
//  StringS limitFile = folderPath + "Limits/THD_Limits.txt";
//  FreqAndTHDLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SINAD_Limits.txt";
//  FreqAndSINADLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SNHR_Limits.txt";
//  FreqAndSNHRLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SFDR_Limits.txt";
//  FreqAndSFDRLimits = Globals::ReadSrcFile(limitFile);    
// FILE *outputFile1;
 char timeStamp[200];
 struct tm* t;
// char filename[512];
 
 time_t curTime;
 curTime=time(0);
 t=localtime(&curTime);
 sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

 int index = 7;
 // Allocate Data Array Memory
 int *binArray    = new int [index];
 float *harmArray = new float[index];
 int fundBin = 1101;
 int numHarms = 2;
 bool inDB    = true;
 
 int lowerInBandBin = 1;
 int UpperInBandBin = (int)(numPoints/2.0) - 2;
 bool avgPwr  = false;
 bool rmsBool = false;
 float percent = 10.0;
 double *fundTone = new double[1];
 FloatS1D MagTempSV(numPoints);
 FloatS1D outHarmArray(numHarms);
 fundTone[0]= chFreq;
 if(clkFreq != 0)
 {
  fundBin = CalculateBin (numPoints, clkFreq, fundTone);
 }
 LogdBm(numPoints, 50.0, inArray,  MagTempSV);
 fundAmp_dBm = MagTempSV[fundBin];
 FloatS noiseBin = MagTempSV[fundBin-2];
 if(fundAmp_dBm > MagTempSV[fundBin+2])
  {
 //Pwrfft (numPoints, avgPwr, inArray ,pwrSpec); //get powerspectrum    
 //Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
// outTHD_dB      = THD  (numPoints, numCyclesIn, index,pwrSpec, binArray, harmArray);  		
   // outTHD_dB   = measureTHD  (numPoints, fundBin, numHarms, inArray, inDB, lowerInBandBin , UpperInBandBin);
    outSNHR_dB  = measureSNHR (numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
    outSINAD_dB = measureSINAD(numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
    outSFDR_dB  = measureSFDR (numPoints, fundBin, inArray, percent);
    outTHD_dB   = measureTHDLocal(numPoints, fundBin, numHarms, inArray, outHarmArray, inDB, lowerInBandBin, UpperInBandBin);
  }
  else
  {
    outTHD_dB   = -999.99;
    outSNHR_dB  = 999.99;
    outSINAD_dB = 999.99;
    outSFDR_dB  = 999.99;
  }
 //Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
 //outSINAD_dB    = SINAD(numPoints, numCyclesIn, pwrSpec);
// outSNHR_dB     = SNHR (numPoints, numCyclesIn, pwrSpec, 1);
// outSFDR_dB     = SFDR (numPoints, numCyclesIn, 10.0,pwrSpec);
 
//FloatS  measureTHD  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D &timeArray, bool inDB, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureSNHR (IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS startBin = NULL, IntS UpperInBandBin = 0);
//FloatS  measureSINAD(IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureSFDR (IntS inPoints, IntS fundBin, FloatS1D &timeDomain, FloatS percent);
//FloatS  measureNoiseRms(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureNoisePk2Pk(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS loFreq , FloatS sampleFreq ,FloatS1D &timeArray);
//FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS sampleFreq ,FloatS1D &timeArray);
 //cout << "Test Result"<<endl;
 //cout << "Measure THD   = "<<outTHD_dB<<endl;
 //cout << "Measure SNHR  = "<<outSNHR_dB<<endl;
 //cout << "Measure SINAD = "<<outSINAD_dB<<endl;
 //cout << "Measure SFDR  = "<<outSFDR_dB<<endl;
 // clean up
 delete [] binArray;
 delete [] harmArray;
  return noiseBin;	
}

//double dsptest_dual(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
//{
//  //rev(pin);
//  UnsignedS loops = 1;
//  FloatS Res = 1000;
//  FloatM rate = ClkRate;
//  FloatS ddsClk = ClkRate;
//  UnsignedS point = ClkRate/Res;
//  //point = 4096;
//  BoolS extClk = false;
//  PinM pinslot = pin.GetPinM();//"DIGHB45";
//  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
//  double maxLevel = 0.0;
//  
//  //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
//  //DSP.Initialize(otherpin);
//  DSP.Initialize(pin);
//  
// // DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
//  DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
//     DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
//     DSP.SetCommonModeOffset(pin, 0.0);               //for HSB
//  
//  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
//  if (loops > 1)
//    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
//  DSP.DefineWaveform("wave", pin);
//  DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 50e6); //for HSB
//  DSP.SetRange("wave", 1.0); //for HSB
//  DSP.SetSampleRate("wave", rate); //163.84e6
//
//  DSP.SetUTPAveraging("wave", avg);
//  DSP.SetPoints("wave", point*loops);
//  DSP.Select("wave", pin);
//  DSP.Prepare();
//  //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
//  //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
//  if(extClk == true)
//  {
//    ddsClk = ClkRate;//100.0e6;
//    DSPDIAG.SetDDS(pinslot, ddsClk);  
//    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
//  }
//  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
//  //DSPDIAG.SetDDS(pinslot, ddsClk);
//  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
//  TIME.Wait(0.1);
//  DSP.Start(pin);
// // DSPDIAG.DumpRegisters(pinslot);
// // DSPDIAG.DumpRegisters(pinNext);
//  TIME.Wait(avg/Res);
//  FloatM2D data, data_sim(2, point*loops);
////  cout << DSP.Wait(pin) <<endl;
//  DSP.Wait(pin);
//  DSP.ReadWaveform("wave", pin, data, data_sim);
//   //FloatS1D data(DigNumSamples);
//  FloatS1D c1(point*loops);
//  FloatS1D c2(point*loops);
//  c1= data[SITE_1][0];
//  //c2= data[SITE_1][1];
//  if(debugPlot == true)
//  {
//    BoolS Persist_Mode = true;
//    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
//    myPlot.SetPersist(Persist_Mode);
//    IntS mySeries = 0;
//    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
//    //myPlot.Close();  
//    
//    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
//    my2ndPlot.SetPersist(Persist_Mode);    
//    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
//    //my2ndPlot.Close();
//  }
//  IntS pincount = pin.GetNumPins();
//  if(pincount >1)
//  {
//  c2= data[SITE_1][1];
//  if(debugPlot == true)
//  {
//    BoolS Persist_Mode = true;
//    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
//    myPlot.SetPersist(Persist_Mode);
//    IntS mySeries = 0;
//    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
//    //myPlot.Close();  
//    
//    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
//    my2ndPlot.SetPersist(Persist_Mode);    
//    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
//    //my2ndPlot.Close();
//  }
//  
//  }
//  double chFreq = inputFreq;//10.0e6;
//  FloatS outTHD_dB = 0;
//  FloatS outSINAD_dB = 0;
//  FloatS outSNHR_dB = 0;
//  FloatS outSFDR_dB = 0;
//  FloatS fundAmp    = 999.99;
//  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
//  maxLevel = fundAmp.GetScalarValue();
//  //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
//  //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;
//
//#if 0
//  //---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
//    TMResultS TestResult      = TM_FAIL;
//    BoolM     Test_Failed     = false;
//    StringS 		bin             = "Pass";
//    BoolS			UserQuit        = false;  
//    StringS		OperatorString  = "";
//    StringS		DlogTestName    = "";
//    UnsignedS TNum            = 0;
//    FloatS sinadLLimit = 57.0;
//    FloatS sinadHLimit = 120.0;
//    if(ClkRate > 250e6)
//    {sinadLLimit = 50;}
//    DlogTestName = pin.GetText() + " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
//    DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
//    DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
//    DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
//#endif
//  if(pincount >1)
//  {
//      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
//      std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
//  }
//  //std::cout << "--------------------------------------------"<<endl;
//  
//  return maxLevel;
//}

//=================================================================================
double GetGeneratorCorrection(double freq)
{
	//This table was determined from bench top measurements for the R&S 20GHz SGS generator - use with caution
	//freq starts at 8e9 in 50MHz steps to include 20e9
#if 0
	double levelCorrrection [241] = {
		0.95,  0.85,  0.33, -0.46, -0.10,  0.98,  1.22,  0.84,  0.10, -0.55,		//8.00e9 - 8.45e8
	   -0.60,  1.38,  1.65,  0.64, -0.85, -1.58, -0.36,  0.52,  1.10, -0.72,		//8.50e9 - 8.95e8
	   -1.56, -1.62, -0.47,  0.67,  1.12,  0.35, -0.31, -0.17,  0.12,  0.07,
		0.69, -0.08, -0.40, -0.74, -0.82, -0.83, -0.61,  0.36,  1.19,  0.27,
	   -0.44, -0.51, -0.30,  0.09,  0.85,  0.27, -0.44, -1.88, -0.88,  0.44,
		1.07,  0.66, -0.94, -1.16, -0.94, -0.03,  0.41, -0.36, -0.69, -1.06,
	   -0.58, -0.66, -0.30, -0.13,  0.18, -0.28, -0.57, -1.01, -0.57, -0.51,
		0.53,  0.08, -0.40, -1.22, -1.29,  0.22,  0.76,  0.65, -0.58, -1.63,
	   -1.39, -0.43, -0.74, -1.38, -0.87, -0.82, -0.98, -0.59, -1.20, -1.05,
	   -0.74, -0.77, -0.53, -0.74, -1.12, -1.45, -1.38, -1.30, -0.58, -1.09,
	   -0.89, -1.14, -1.06, -0.90, -0.69, -0.91, -0.86, -1.21, -1.07, -0.87,
	   -0.87, -0.99, -1.13, -0.96, -1.17, -1.10, -1.31, -1.27, -1.07, -1.18,
	   -1.17, -1.55, -1.41, -1.51, -1.25, -0.87, -0.94, -1.26, -1.90, -1.39,
	   -1.46, -1.27, -1.33, -1.76, -1.36, -1.87, -1.47, -1.46, -1.58, -1.17,
	   -1.38, -1.04, -1.27, -1.18, -1.17, -1.56, -0.81, -0.95, -0.89, -1.40,
	   -1.45, -1.23, -1.35, -1.16, -1.00, -1.17, -1.37, -1.49, -1.42, -1.47,
	   -1.79, -1.69, -1.53, -1.34, -1.40, -1.82, -1.76, -2.01, -1.58, -1.34,
	   -1.50, -1.27, -1.85, -1.86, -1.51, -1.59, -1.27, -1.72, -1.49, -1.88,
	   -2.14, -1.47, -2.20, -1.51, -1.68, -1.53, -1.35, -2.15, -1.40, -1.85,
	   -1.47, -1.51, -1.97, -1.84, -2.73, -1.92, -1.83, -1.91, -1.69, -2.15,
	   -1.78, -2.24, -1.86, -1.41, -1.39, -1.65, -1.98, -1.86, -2.03, -2.40,
	   -2.27, -2.72, -2.80, -3.06, -2.80, -2.43, -2.54, -2.42, -2.68, -2.51,
	   -2.01, -2.08, -2.07, -2.63, -2.90, -2.57, -2.81, -2.36, -2.55, -3.09,
	   -3.18, -3.20, -2.42, -2.51, -2.77, -3.55, -3.39, -2.53, -2.38, -2.70, -3.16};
#endif
	double levelCorrrection [241] = {
		0.33, 0.47, 0.88, 1.56, 1.22, 0.26, 0.19, 0.76, 1.44, 2.11,
		1.94,-0.01,-0.60, 0.28, 1.76, 2.11, 0.79,-0.33,-1.03, 0.61,
		1.45, 1.42, 0.44,-0.70,-1.06,-0.30, 0.34, 0.31, 0.08, 0.02,
		-0.49,0.31,0.68,1.04,1.1,1.16,1,0.05,-0.68,0.2,
		0.88,1.04,0.72,0.26,-0.32,0.23,1.06,2.39,1.49,0.17,
		-0.67,-0.11,1.31,1.49,1.25,0.44,-0.2,0.64,1.08,1.4,
		0.95,0.96,0.61,0.49,0.06,0.65,0.86,1.35,1.02,0.76,
		-0.22,0.18,0.7,1.58,1.6,0.12,-0.5,-0.38,0.87,2,
		1.78,0.57,0.92,1.45,1.03,0.89,1.05,0.75,1.3,1.14,
		0.89,0.77,0.59,0.8,1.22,1.59,1.47,1.42,0.68,1.1,
		0.89,1.15,1.13,1.05,1,0.92,1.01,1.36,1.31,1.08,
		1.1,1.17,1.32,0.96,1.17,1.23,1.5,1.5,1.1,1.21,
		1.32,1.61,1.57,1.48,1.3,0.99,0.85,1.3,1.84,1.39,
		1.42,1.16,1.36,1.67,1.28,1.67,1.41,1.36,1.48,1.04,
		1.18,0.89,1.23,1.1,0.95,1.35,0.65,0.85,0.81,1.31,
		1.43,1.16,1.23,1.06,0.98,0.94,1.25,1.27,1.2,1.27,
		1.55,1.64,1.44,1.32,1.29,1.65,1.51,1.74,1.61,1.15,
		1.36,1.06,1.73,1.89,1.47,1.66,1.17,1.64,1.36,1.83,
		2.13,1.49,2.36,1.57,1.71,1.57,1.43,2.32,1.65,2.08,
		1.62,1.65,2.03,1.74,2.77,1.86,1.8,1.98,1.65,2.09,
		1.71,2.12,1.77,1.34,1.39,1.62,1.94,1.69,1.97,2.3,
		2.15,2.47,2.52,2.7,2.32,2.1,2.24,2.28,2.49,2.27,
		1.93,2.07,2.02,2.51,2.75,2.43,2.62,2.09,2.22,2.78,
		2.89,2.82,2.17,2.12,2.45,3.24,3.03,2.25,2.19,2.45,
		2.85};

	unsigned index = (unsigned)((freq-8e9)/50e6);

	if (index <= 241)
	{
//		printf("GetGeneratorCorrection freq %.2f, index %d, correction %.2f\n", freq, index, levelCorrrection[index]);
		return levelCorrrection[index];
	}
	else
	{
		printf("GetGeneratorCorrection freq %.2f, index %d is out of range, returning correction 0.0\n", freq, index);
		return 0.0;
	}
}

void CableCal(FloatS RFFreqStart,  FloatS RFFreqStop,  FloatS RFFreqStepSize, FloatS Level)
{
  // RF.CloseAutoCalLoadBoard();
  // RF.OpenAutoCalLoadBoard();
   STISTATUS status;
   IntS StepNum=(RFFreqStop-RFFreqStart)/RFFreqStepSize+1;
   IntS i=0;
   FloatS Freq;
   
   FloatS1D rfFreqLevel(2);
   RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20 GHz SGS bench
   
   FloatS2D DataArray(StepNum, 2);
   StringS1D Header(2);
   Header[0]="Frequency (Hz)";
   Header[1]="loss (dB)";
   
   double AnalyzerMaxLevel=0;
   double AnalyzerCenterFreq;
   int    AnalyzerAddr = 18;
   printf("Initializing Analyzer\n"); 
   if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

   status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
   status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

   status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
   
    status = Set_spectrum_analyzer_sweep_time (AnalyzerAddr, 0.239);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

    status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 10);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
   TIME.Wait(ANALYZER_WAIT);
   
   for(i=0; i<StepNum;i=i+1)
   {
    Freq=RFFreqStart+i*RFFreqStepSize;
    Freq=RFFreqStart+i*RFFreqStepSize;
    AnalyzerCenterFreq=Freq;
    
   // RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
    rfFreqLevel[0] = Freq;
    rfFreqLevel[1] = Level;
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
           
    TIME.Wait(ANALYZER_WAIT);
    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
    
    
    cout<<Freq<<"  "<<AnalyzerMaxLevel<<endl;
    
    DataArray[i][0]=Freq;
    DataArray[i][1]=AnalyzerMaxLevel-Level; 
    
   }
   
   //WriteSVArray(DataArray, Header, "/u/wyu/projects/hmm/data/20200113/SourceCableCal.txt");
   WriteSVArray(DataArray, Header, "/opt/ltx_nic/calfiles/SourceCableCal.txt");
   RFDIAG.SetRFSystem(RF_SYSTEM_HMM); 

}

void SrcCableCalFund(FloatS RFFreqStart,  FloatS RFFreqStop,  FloatS RFFreqStepSize, FloatS Level)
{
   RF.CloseAutoCalLoadBoard();
   RF.OpenAutoCalLoadBoard();
   
   TMResultS TestResult      = TM_PASS;
   STISTATUS status;
   IntS StepNum=(RFFreqStop-RFFreqStart)/RFFreqStepSize+1;
   IntS i=0;
   FloatS Freq;
   
   FloatS2D DataArray(StepNum, 2);
   StringS1D Header(2);
   Header[0]="Frequency (Hz)";
   Header[1]="loss (dB)";
   
   double AnalyzerMaxLevel=0;
   double AnalyzerCenterFreq;
   int    AnalyzerAddr = 18;
   printf("Initializing Analyzer\n"); 
   if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

   status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
   status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

   status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0);
   if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
   TIME.Wait(ANALYZER_WAIT);
   
   for(i=0; i<StepNum;i=i+1)
   {
    Freq=RFFreqStart+i*RFFreqStepSize;
    Freq=RFFreqStart+i*RFFreqStepSize;
    AnalyzerCenterFreq=Freq;
    
    RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
    
    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0.0);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
    
    TIME.Wait(ANALYZER_WAIT);
    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
    
    
    cout<<Freq<<"  "<<AnalyzerMaxLevel<<endl;
    
    DataArray[i][0]=Freq;
    DataArray[i][1]=AnalyzerMaxLevel-Level;
    
   }
   
   //WriteSVArray(DataArray, Header, "/u/wyu/projects/hmm/data/20200113/SourceCableCalFund.txt");
   WriteSVArray(DataArray, Header, "/opt/ltx_nic/calfiles/SourceCableCalFund.txt");
   
   //DataArray=ReadSVArray("/u/wyu/projects/hmm/data/20200113/SourceCableCalFund.txt");
   DataArray=ReadSVArray("/opt/ltx_nic/calfiles/SourceCableCalFund.txt");
   
   cout<<"please connect the msr cable, thanks"<<endl;
     if(true){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       //TestResult= TM_NOTEST;
       //return TestResult;
       }
       }
       
   FloatS2D DataArrayMsr(StepNum, 2);
   
   for(i=0; i<StepNum;i=i+1)
   {
    Freq=RFFreqStart+i*RFFreqStepSize;
    Freq=RFFreqStart+i*RFFreqStepSize;
    AnalyzerCenterFreq=Freq;
    
    RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
    
    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0.0);
    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
    
    TIME.Wait(ANALYZER_WAIT);
    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
    
    
    cout<<Freq<<"  "<<AnalyzerMaxLevel<<endl;
    
    DataArrayMsr[i][0]=Freq;
    DataArrayMsr[i][1]=AnalyzerMaxLevel-(Level+DataArray[i][1]);
    
   }
   
   //WriteSVArray(DataArrayMsr, Header, "/u/wyu/projects/hmm/data/20200113/MeasureCableCalFund.txt");
   WriteSVArray(DataArrayMsr, Header, "/opt/ltx_nic/calfiles/MeasureCableCalFund.txt");


   
  

}


void openautocal()

{
RF.OpenAutoCalLoadBoard();
}

void closeautocal()
{
RF.CloseAutoCalLoadBoard();
}

TMResultM HMMRFSweep (UnsignedS Brick, UnsignedS Module, UnsignedS Channel, 
                        FloatS LOLevelStart, FloatS LOLevelStop, IntS LOLevelStepSize, FloatS LOOffset,
                        FloatS RFFreqStart,  FloatS RFFreqStop,  IntS RFFreqStepSize, FloatS RFLevel, FloatS DSA, UnsignedS DigiPotSetting,
                        BoolS OperInteractive, IntS PadSize, BoolS PlateauStopEnabled, FloatS PlateauMinLevel, FloatS PlateauTolerance, IntS PlateauStopCount, BoolS UseAnalyzer, BoolS CorrectGen)
{
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    RF.CloseAutoCalLoadBoard();
    RF.OpenAutoCalLoadBoard();
    RF.Initialize(RF_INITIALIZE_FULL);

    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=(RFFreqStart+LOOffset)/2;
    FloatS      loLevel=LOLevelStart;
    FloatS      rfFreq=RFFreqStart;
    FloatS      rfLevel=RFLevel;
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;
    int         AnalyzerAddr = 18;
    double      AnalyzerCenterFreq = LOOffset;
    double      AnalyzerMaxLevel=0.0;
    double      lastAnalyzerMaxLevel=0.0;
    StringS     testChan, sourceChan, LOChan;
    STISTATUS status;
    
    FloatS2D FreqAndLimits;
    StringS folderPath = SYS.GetProgramPath() ; 
    StringS                 DatalogString = "";
    
 
    //FloatS2D cableLoss = ReadSVArray("/u/wyu/projects/hmm/data/20200113/SourceCableCal.txt");
    FloatS2D cableLoss = ReadSVArray("/opt/ltx_nic/calfiles/SourceCableCal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/HMMRFSweepLimits.txt");
    IntS row=cableLoss.GetSize(2);  //row number
    
    IntS   arraySize = 16;
    StringS       testName; 
   
   IntS sIZE =(((RFFreqStop-RFFreqStart)+1)/RFFreqStepSize +1);
   FloatS2D FundAMP(0.0,0.0);
   //FundAMP.Resize(3, sIZE);  //original
   FundAMP.Resize(row, 5);
   
   FloatS2D FundAMP1(0.0,0.0);
   //FundAMP1.Resize(3, sIZE);   original
   FundAMP1.Resize(row, 5);
   
   //FloatS2D Results(3,arraySize,0.0);  //original
   StringS1D Header(5,"");
   Header[0] = "RF Freq(MHz)";
   Header[1] = "ConvGain (dB)";
   Header[2] = "Power";
   Header[3] = "LO monitor";
   Header[4] = "IF monitor";
   
   TMResultS TestResult      = TM_PASS;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "fail";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum = TESTNUM_HMM_RF_SWEEP;
  // UnsignedS TNum            = 20000000; 
    
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20 GHz SGS bench
    //RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
   
 
 
 ConnectMap(Channel,testChan,sourceChan,LOChan,false);  // get J numbers to connect

	int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);

	if (!UseAnalyzer)
	{
		//Set the MUX module to route the LO to the HMM
		//RFDIAG.SetMuxInput(1, 3, RF_MUX_HMM, 31.75);
	}

PinML msrPin;

#if 1
	
	if (!UseAnalyzer)
	{
		if (1==Module)
		{
			if (1 == Channel)
			{
				
        //msrPin="DIGHSB5AP";    
        msrPin="Slot8_DIG_2";
			}
			else
			{
				//PinML rfPin = "RF32_9";
				//msrPin="DIGHB45";
        //msrPin="DIGHSB5AP";
        msrPin="Slot8_DIG_2";
			}
		}
		else
		{
			if (1 == Channel)
			{
				//PinML rfPin = "RF32_11";
				//msrPin="DIGHB46";
        //msrPin="DIGHSB5AP";      
        msrPin="Slot8_DIG_2";//
			}
			else
			{
				//PinML rfPin = "RF32_15";
				//msrPin="DIGHB48";
        //msrPin="DIGHSB5AP";      
        msrPin="Slot8_DIG_2";
			}
		}

		printf("Using Digitizer Measure Pin %s\n", (const char *)msrPin.GetName());
	}
#endif


    //RFDIAG.OpenAutoCalLoadBoard(false);

    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1

    if(LOOffset<50e6)
    {
        printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
    }
    else if (LOOffset<200e6)
    {
        printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
    }

    //Initialize DSAs
    if(DSA > 31.75) DSA = 31.75;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);
    
    
    //Initializing RF Generator
    rfFreqLevel[0] = rfFreq;
    rfFreqLevel[1] = ceil(rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0));

    printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
    
    
    loFreqLevel[0] = loFreq;
	  loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, -10.0);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
        TIME.Wait(ANALYZER_WAIT);
    }
    

    
    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());

	std::string	modulePartNum = (const char*)SYSTEMDIAG.ReadPartNumber(slot, (0x10+Module));
	std::string	moduleVersion = (const char*)SYSTEMDIAG.ReadBoardVersion(slot, (0x10+Module));

	printf("Module Part Number: %s-%s \n", modulePartNum.c_str(), moduleVersion.c_str()); 
	 StringS	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
  
	std::string	moduleRevsion = (const char*)SYSTEMDIAG.ReadBoardRevision(slot, (0x10+Module));
	printf("Module Revision: %s \n", moduleRevsion.c_str()); 

    if(UseAnalyzer)
    {
    
    IO.Print(IO.Stdout,"\n\n -----> Connect SA to port "+testChan+" \n        Connect Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        Connect LO Cable to "+LOChan+"\n");
    }
    else
        IO.Print(IO.Stdout,"\n\n -----> Connect DigHsb J016 to port "+testChan+" \n        Connect Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        Connect LO Cable to "+LOChan+"\n");
 
    if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }

    
    
    IntS index; 
    //for(rfFreq  = RFFreqStart, index=0;  rfFreq <= RFFreqStop; rfFreq += RFFreqStepSize, ++index)  original
    for(index=0; index<row; index=index+1)
    {
        //Initializing RF Generator
       // rfFreqLevel[0] = rfFreq;  Original
	//	rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);  original
    
     rfFreqLevel[0]=cableLoss[index][0]; //frequency
     rfFreqLevel[1]=ceil(rfLevel-cableLoss[index][1]);
     rfFreq=rfFreqLevel[0];

//		printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
     RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
     RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
     RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
     //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);

        int plateauCount =0;
        lastAnalyzerMaxLevel = PlateauMinLevel;
   //Latest LO table from driver 4/6/2016    
//    const double hmm_levels[HMM_LO_LEVELS+1] = {  
//                                               23	,23	,23	,23	,23	,23	,18	,12	,12	,10,    //8Ghz - 8.9Ghz
//                                               15	,15	,15	,15	,15	,17	,17	,15	,15	,15,    //9Ghz
//                                               15	,15	,15	,15	,15	,15	,15	,15	,10	,10,    //10GHZ
//                                               12	,13	,13	,13	,11	,11	,11	,17	,17	,17,    //11Ghz
//                                               12	,12	,12	,12	,12	,12	,12	,13	,14	,15,   //12Ghz         
//                                               16	,16	,16	,16	,16	,16	,16	,16	,17	,20,   //13Ghz     
//                                               16	,16	,16	,16	,16	,18	,18	,18	,18	,18,   //14Ghz    
//                                               20	,20	,20	,20	,20	,20	,20	,20	,20	,20,   //15Ghz    
//                                               20	,20	,20	,20	,20	,20	,20	,20	,20	,20,   //16Ghz
//                                               20	,20	,20	,20	,21	,21	,21	,21	,21	,21,   //17Ghz
//                                      	       21 };        
        
        
        if (rfFreq <= 8.5e9){
            loLevel = 23.0;}
            else if (rfFreq == 8.6e9){
            loLevel = 18.0;}
            else if (rfFreq <= 8.8e9){
            loLevel = 12.0;}
            else if (rfFreq == 8.9e9){
           loLevel = 10.0;}
            else if (rfFreq <= 9.4e9){
            loLevel = 15.0;}
            else if (rfFreq <= 9.6e9){
            loLevel = 17.0;}
            else if (rfFreq <= 10.7e9){
            loLevel = 15.0;}
            else if (rfFreq <= 10.9e9){
            loLevel = 10.0;}
            else if (rfFreq == 11.0e9){
            loLevel = 12.0;}
            else if (rfFreq <= 11.3e9){
            loLevel = 13.0;}
            else if (rfFreq <= 11.6e9){
            loLevel = 11.0;}
            else if (rfFreq <= 11.9e9){
            loLevel = 17.0;}
            else if (rfFreq <= 12.6e9){
            loLevel = 12.0;}
            else if (rfFreq == 12.7e9){
            loLevel = 13.0;}
            else if (rfFreq == 12.8e9){
            loLevel = 14.0;}
            else if (rfFreq == 12.9e9){
            loLevel = 15.0;}
            else if (rfFreq <= 13.7e9){
            loLevel = 16.0;}
            else if (rfFreq == 13.8e9){
            loLevel = 17.0;}
            else if (rfFreq == 13.9e9){
            loLevel = 20.0;}
            else if (rfFreq <= 14.4e9){
            loLevel = 16.0;}
            else if (rfFreq <= 14.9e9){
            loLevel = 18.0;}
            else if (rfFreq <= 17.3e9){
            loLevel = 20.0;}
                        
            else 
           loLevel = 21.0;
        
  
            //Initializing LO Generator
            loFreq = (rfFreq+LOOffset)/2;
            loFreqLevel[0] = loFreq;
            //loFreqLevel[1] = loLevel;   original
            loFreqLevel[1] = loLevel-6;  //bench only   WY
            

            RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
            

            //Read the LO and IF Monitors
            if(1==Channel)
            {
                loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1);
                ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1);
            }
            else
            {
                loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2);
                ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2);
            }

            if(UseAnalyzer)
            {
                //Read the Analyzer Power
                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
               
               if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }
			else
			{
				        //Read power using the HB Dig
                        

				       AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);
			}


            FundAMP[index][0] = rfFreq;
            FundAMP[index][1] = AnalyzerMaxLevel;
            FundAMP[index][3]=loMonitor;
            FundAMP[index][4]=ifMonitor;
            FloatS MeasValue = FundAMP[index][1];
            
            MeasValue = (MeasValue-(rfFreqLevel[1]-PadSize));
            FundAMP1[index][0] = rfFreq;
            //FundAMP1[1][index] = AnalyzerMaxLevel-(rfFreqLevel[1]-PadSize);   //conversion gain
            FundAMP1[index][1] = AnalyzerMaxLevel-(rfLevel-PadSize);   //conversion gain
            FundAMP1[index][2] = AnalyzerMaxLevel;
            FundAMP1[index][3]=loMonitor;
            FundAMP1[index][4]=ifMonitor;
            
            //cout<<rfFreq<<"  "<<FundAMP1[index][1]<<endl;
            
            FloatS TempResult;
            TempResult = FundAMP1[index][1];
            DatalogString = "HMMRFSweep = " + rfFreq.GetText()+ " GHz";
            
            DLOG.Value(TempResult, FreqAndLimits[index][1], FreqAndLimits[index][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

            
            if(rfFreq==12e9)
            {
            //cout<<"debug"<<endl;
            }


            if(loMonitor >= LO_AMP_CURRENT_MAX +0.03)  // bring 4/6/16
            {
                printf("LO Monitor Current is maxed out. Terminating test case\n");
                break;
            }
            
        
    if (false) {           
            if(AnalyzerMaxLevel >= PlateauMinLevel)
            {
                if(AnalyzerMaxLevel < lastAnalyzerMaxLevel + PlateauTolerance && AnalyzerMaxLevel > lastAnalyzerMaxLevel - PlateauTolerance)
                {
                  plateauCount++;
                  lastAnalyzerMaxLevel = AnalyzerMaxLevel;
                  if(plateauCount == PlateauStopCount)
                    if (PlateauStopEnabled)
                    {
                        printf("Plateau Detected, Terminating test case\n");
                       
                        break;
                    }
                    else
                    {
                        printf("Plateau Detected, but AutoStop is Disabled\n");
                    
                    }
                }
                else
                {
                   lastAnalyzerMaxLevel = AnalyzerMaxLevel;
                   plateauCount=1; 
                }
            }
            else
            {
                plateauCount=0; 
                lastAnalyzerMaxLevel = PlateauMinLevel;
            }
          TIME.Wait(0.001);              
    }
         // testName = "RFConversionGain";
        testName = "HMMRFSweep"+sourceChan+"_to_"+testChan; 

     DlogTestName = testName + " @ "+(rfFreq/1e9).GetText()+"GHz";
     //DLOG.Value(MeasValue, 35.0 , 60.0, "dB", DlogTestName, bin, Test_Failed,++TNum);  
     
    }
    
      
     
      
    
    StringS date = DateTimeStamp();
    //StringS OutputFileName = "/HMM_DATA/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+"_"+date+".txt";
    StringS OutputFileName = "/RF_DATA/temp_data/"+testName+"_"+moduleSerialNum+".txt";


WriteSVArray(FundAMP1, Header, OutputFileName );
    
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);

  //  RF.CloseAutoCalLoadBoard();
 
    
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;
    
}

///////////Modified to check corrected RF Level over frequency
TMResultM HMMRFSweepCheck (UnsignedS Brick, UnsignedS Module, UnsignedS Channel, 
                        FloatS LOLevelStart, FloatS LOLevelStop, IntS LOLevelStepSize, FloatS LOOffset,
                        FloatS RFFreqStart,  FloatS RFFreqStop,  IntS RFFreqStepSize, FloatS RFLevel, FloatS DSA, UnsignedS DigiPotSetting,
                        BoolS PlateauStopEnabled, FloatS PlateauMinLevel, FloatS PlateauTolerance, IntS PlateauStopCount, BoolS UseAnalyzer, BoolS CorrectGen)
{
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=(RFFreqStart+LOOffset)/2;
    FloatS      loLevel=LOLevelStart;
    FloatS      rfFreq=RFFreqStart;
    FloatS      rfLevel=RFLevel;
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;
    FloatS      CorrectedRFLevel;
    int         AnalyzerAddr = 18;
    double      AnalyzerCenterFreq = LOOffset;
    double      AnalyzerMaxLevel=0.0;
    double      lastAnalyzerMaxLevel=0.0;
    STISTATUS status;
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
//    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //12 GHz SGS bench
    RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
    
 

	int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);

	if (!UseAnalyzer)
	{
		//Set the MUX module to route the LO to the HMM
		RFDIAG.SetMuxInput(1, 3, RF_MUX_HMM, 31.75);
	}

PinML msrPin;

#if 0
	
	if (!UseAnalyzer)
	{
		if (1==Module)
		{
			if (1 == Channel)
			{
				//PinML rfPin = "RF32_13";
				msrPin="DIGHB47";
			}
			else
			{
				//PinML rfPin = "RF32_9";
				msrPin="DIGHB45";
			}
		}
		else
		{
			if (1 == Channel)
			{
				//PinML rfPin = "RF32_11";
				msrPin="DIGHB46";
			}
			else
			{
				//PinML rfPin = "RF32_15";
				msrPin="DIGHB48";
			}
		}

		printf("Using Digitizer Measure Pin %s\n", (const char *)msrPin.GetName());
	}
#endif


    RFDIAG.OpenAutoCalLoadBoard(false);

    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1

    if(LOOffset<50e6)
    {
        printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
    }
    else if (LOOffset<200e6)
    {
        printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
    }

    //Initialize DSAs
    if(DSA > 31.75) DSA = 31.75;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    //Initializing RF Generator
    rfFreqLevel[0] = rfFreq;
    rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);


    printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    TIME.Wait(GEN_SETTLING_TIME);
    
    loFreqLevel[0] = loFreq;
	  loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
AnalyzerCenterFreq = rfFreqLevel[0];
    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, -10.0);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
        TIME.Wait(ANALYZER_WAIT);
    }
    

    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());
 
	std::string	modulePartNum = (const char*)SYSTEMDIAG.ReadPartNumber(slot, (0x10+Module));
	std::string	moduleVersion = (const char*)SYSTEMDIAG.ReadBoardVersion(slot, (0x10+Module));

	printf("Module Part Number: %s-%s \n", modulePartNum.c_str(), moduleVersion.c_str()); 

	std::string	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
	printf("Module Serial Number: %s\n", moduleSerialNum.c_str()); 
	
	std::string	moduleRevsion = (const char*)SYSTEMDIAG.ReadBoardRevision(slot, (0x10+Module));
	printf("Module Revision: %s \n", moduleRevsion.c_str()); 

    for(rfFreq  = RFFreqStart;  rfFreq <= RFFreqStop; rfFreq += RFFreqStepSize)
    {
        //Initializing RF Generator
        rfFreqLevel[0] = rfFreq;
		rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
/////
//temp add to check source
AnalyzerCenterFreq = rfFreqLevel[0];

CorrectedRFLevel = rfFreqLevel[1];
    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");

        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, -10.0);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
        TIME.Wait(ANALYZER_WAIT);
    }

/////
//		printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

        int plateauCount =0;
        lastAnalyzerMaxLevel = PlateauMinLevel;
   //Latest LO table from driver 4/6/2016    
//    const double hmm_levels[HMM_LO_LEVELS+1] = {  
//                                               23	,23	,23	,23	,23	,23	,18	,12	,12	,10,    //8Ghz - 8.9Ghz
//                                               15	,15	,15	,15	,15	,17	,17	,15	,15	,15,    //9Ghz
//                                               15	,15	,15	,15	,15	,15	,15	,15	,10	,10,    //10GHZ
//                                               12	,13	,13	,13	,11	,11	,11	,17	,17	,17,    //11Ghz
//                                               12	,12	,12	,12	,12	,12	,12	,13	,14	,15,   //12Ghz         
//                                               16	,16	,16	,16	,16	,16	,16	,16	,17	,20,   //13Ghz     
//                                               16	,16	,16	,16	,16	,18	,18	,18	,18	,18,   //14Ghz    
//                                               20	,20	,20	,20	,20	,20	,20	,20	,20	,20,   //15Ghz    
//                                               20	,20	,20	,20	,20	,20	,20	,20	,20	,20,   //16Ghz
//                                               20	,20	,20	,20	,21	,21	,21	,21	,21	,21,   //17Ghz
//                                      	       21 };        
        
        
        if (rfFreq <= 8.5e9){
            loLevel = 23.0;}
            else if (rfFreq == 8.6e9){
            loLevel = 18.0;}
            else if (rfFreq <= 8.8e9){
            loLevel = 12.0;}
            else if (rfFreq == 8.9e9){
           loLevel = 10.0;}
            else if (rfFreq <= 9.4e9){
            loLevel = 15.0;}
            else if (rfFreq <= 9.6e9){
            loLevel = 17.0;}
            else if (rfFreq <= 10.7e9){
            loLevel = 15.0;}
            else if (rfFreq <= 10.9e9){
            loLevel = 10.0;}
            else if (rfFreq == 11.0e9){
            loLevel = 12.0;}
            else if (rfFreq <= 11.3e9){
            loLevel = 13.0;}
            else if (rfFreq <= 11.6e9){
            loLevel = 11.0;}
            else if (rfFreq <= 11.9e9){
            loLevel = 17.0;}
            else if (rfFreq <= 12.6e9){
            loLevel = 12.0;}
            else if (rfFreq == 12.7e9){
            loLevel = 13.0;}
            else if (rfFreq == 12.8e9){
            loLevel = 14.0;}
            else if (rfFreq == 12.9e9){
            loLevel = 15.0;}
            else if (rfFreq <= 13.7e9){
            loLevel = 16.0;}
            else if (rfFreq == 13.8e9){
            loLevel = 17.0;}
            else if (rfFreq == 13.9e9){
            loLevel = 20.0;}
            else if (rfFreq <= 14.4e9){
            loLevel = 16.0;}
            else if (rfFreq <= 14.9e9){
            loLevel = 18.0;}
            else if (rfFreq <= 17.3e9){
            loLevel = 20.0;}
                        
            else 
           loLevel = 21.0;
        
        //for(IntS i = 0; i <= 1; loLevel += i)
        //for(loLevel = LOLevelStart; loLevel <= LOLevelStop; loLevel += LOLevelStepSize)
       // {
            //Initializing LO Generator
            loFreq = (rfFreq+LOOffset)/2;
            loFreqLevel[0] = loFreq;
            loFreqLevel[1] = loLevel;

            RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
            
			if(UseAnalyzer)
			{
				TIME.Wait(GEN_SETTLING_TIME); //wait so Generator can settle and Analyzer can sweep
			}

            //Read the LO and IF Monitors
            if(1==Channel)
            {
                loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
                ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
            }
            else
            {
                loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
                ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
            }

            if(UseAnalyzer)
            {
                //Read the Analyzer Power
                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
               
               if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }
			else
			{
				        //Read power using the HB Dig
				       AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);
			}

            printf("loFreq: %.9e, loLevel: %.2f, rfFreq: %.3e, CorrectedrfLevel: %.2f, loMonitor: %.4f, ifMonitor: %.2f, analyzerPow: %.2f",  //removed newline bring 4/6/16
            
           //printf("loFreq: %.9e, loLevel: %.2f, rfFreq: %.3e, rfLevel: %.2f, loMonitor: %.4f, ifMonitor: %.2f, analyzerPow: %.2f\n",
                            loFreq.GetScalarValue(),
                            loLevel.GetScalarValue(),
                            rfFreq.GetScalarValue(),
                            CorrectedRFLevel.GetScalarValue(),
                            //rfLevel.GetScalarValue(),
                            loMonitor.GetScalarValue(),
                            ifMonitor.GetScalarValue(),
                            AnalyzerMaxLevel);

            if(loMonitor >= LO_AMP_CURRENT_MAX +0.03)  // bring 4/6/16
            {
                printf("LO Monitor Current is maxed out. Terminating test case\n");

                break;
            }
                
            if(AnalyzerMaxLevel >= PlateauMinLevel)
            {
                if(AnalyzerMaxLevel < lastAnalyzerMaxLevel + PlateauTolerance && AnalyzerMaxLevel > lastAnalyzerMaxLevel - PlateauTolerance)
                {
                  plateauCount++;
                  lastAnalyzerMaxLevel = AnalyzerMaxLevel;
                  if(plateauCount == PlateauStopCount)
                    if (PlateauStopEnabled)
                    {
                        printf("Plateau Detected, Terminating test case\n");

                        break;
                    }
                    else
                    {
                        printf("Plateau Detected, but AutoStop is Disabled\n");

                    }
                }
                else
                {
                   lastAnalyzerMaxLevel = AnalyzerMaxLevel;
                   plateauCount=1; 
                }
            }
            else
            {
                plateauCount=0; 
                lastAnalyzerMaxLevel = PlateauMinLevel;
            }
          TIME.Wait(0.001);              
       // }
        printf("\n");
      
    }
    
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);

    RFDIAG.CloseAutoCalLoadBoard(false);
  
    return TM_PASS;
}


/////////////End Modified to check corrected RF Level over frequency
TMResultM CloseAutocalLoadboard()
{

  RFDIAG.CloseAutoCalLoadBoard(false);
  return TM_PASS;

}

TMResultM HMMIFSweepWithRF (UnsignedS Brick, UnsignedS Module, UnsignedS Channel, 
                        FloatS LOFreq, FloatS LOLevel,
                        FloatS RFFreqStart, FloatS RFFreqStop, IntS RFFreqStepSize, FloatS RFLevel, 
                        FloatS DSA, UnsignedS DigiPotSetting, BoolS UseAnalyzer, BoolS CorrectGen)
{
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=(LOFreq)/2;
    FloatS      loLevel=LOLevel;
    FloatS      rfFreq=RFFreqStart;
    FloatS      rfLevel=RFLevel;
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;

    int         AnalyzerAddr = 18;
    double      ifFreq = fabs((double)(RFFreqStart - LOFreq));
    double      AnalyzerCenterFreq = ifFreq;
    double      AnalyzerMaxLevel=0.0;
    double      ifFilter = 0.0;
    STISTATUS status;
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
//    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //12 GHz SGS bench
    RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
    
    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1

    if(ifFreq<50e6)
    {
        printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
        ifFilter = 50e6;
    }
    else if (ifFreq<200e6)
    {
        printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
        ifFilter = 200e6;
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
        ifFilter = 800e6;
    }

    //Initialize DSAs
    if(DSA > 31.75) DSA = 31.75;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    //Initializing RF Generator
    rfFreqLevel[0] = rfFreq;
	rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
	printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
    RFDIAG.OpenAutoCalLoadBoard(false);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    TIME.Wait(1);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    TIME.Wait(GEN_SETTLING_TIME);
    
    loFreqLevel[0] = loFreq;
    loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
        TIME.Wait(ANALYZER_WAIT);
    }
    
 
    
    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());
    

    for(rfFreq  = RFFreqStart;  rfFreq <= RFFreqStop; rfFreq += RFFreqStepSize)
    {
        //Initializing RF Generator
        rfFreqLevel[0] = rfFreq;
		rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);

//		printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
        ifFreq= fabs((double)(rfFreq - LOFreq));
//          ifFreq=rfFreq;

        AnalyzerCenterFreq = ifFreq;

        
        if(ifFreq<50e6)
        {
            //printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
            ifFilter = 50e6;
        }
        else if (ifFreq<200e6)
        {
            //printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
            ifFilter = 200e6;
        }
        else
        {
            //printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
            ifFilter = 800e6;
        }

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            TIME.Wait(ANALYZER_WAIT); //wait so Generator can settle and Analyzer can sweep
        }

        //Read the LO and IF Monitors
        if(1==Channel)
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
        }
        else
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
        }

        if(UseAnalyzer)
        {
            //Read the Analyzer Power
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
            if(status != STISTATUS_OK) printf("Error reading max level from analyzer. Status 0x%x \n", status);
       }

        printf("loFreq: %.3e, loLevel: %.2f, rfFreq: %.3e, rfLevel: %.2f, ifFreq: %.6e ifFilter: %.3e, loMonitor: %.4f, ifMonitor: %.2f, analyzerPow: %.2f\n",
                        loFreq.GetScalarValue(),
                        loLevel.GetScalarValue(),
                        rfFreq.GetScalarValue(),
                        rfLevel.GetScalarValue(),
                        ifFreq, ifFilter,
                        loMonitor.GetScalarValue(),
                        ifMonitor.GetScalarValue(),
                        AnalyzerMaxLevel);
 

        if(loMonitor >= LO_AMP_CURRENT_MAX)
            break;
    }

    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    RFDIAG.CloseAutoCalLoadBoard(false);

    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);


    return TM_PASS;
}
///////////////////////////////////////////
TMResultM HMMIFSweepWithLO (UnsignedS Brick, UnsignedS Module, UnsignedS Channel, 
                        FloatS LOFreqStart, FloatS LOFreqStop, IntS LOFreqStepSize, FloatS LOLevel,
                        FloatS RFFreq, FloatS RFLevel, UnsignedS Filter, FloatS DSA, UnsignedS DigiPotSetting, BoolS OperInteractive, IntS PadSize, BoolS UseAnalyzer, BoolS CorrectGen)

{
    RF.CloseAutoCalLoadBoard();
    RF.OpenAutoCalLoadBoard();
    
    //FloatS2D cableLoss = ReadSVArray("/u/wyu/projects/hmm/data/20200113/SourceCableCal.txt");
    FloatS2D cableLoss = ReadSVArray("/opt/ltx_nic/calfiles/SourceCableCal.txt");
    IntS row=cableLoss.GetSize(2);  //row number
    
    
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=LOFreqStart/2;
    FloatS      loLevel=LOLevel;
    FloatS      rfFreq=cableLoss[10][0]; //RFFreq;
    FloatS      rfLevel=RFLevel;//RFLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;

    int         AnalyzerAddr = 18;
    double      ifFreq = fabs((double)(RFFreq - LOFreqStart));
    FloatS      AnalyzerCenterFreq = ifFreq;
    double      AnalyzerMaxLevel=0.0;
    double      ifFilter = 0.0;
    StringS     testChan, sourceChan, LOChan;
    STISTATUS status;
    IntS   arraySize = 16;
    StringS       testName; 
   
   IntS sIZE =(((LOFreqStop-LOFreqStart)+1)/LOFreqStepSize +1);
//   FloatS2D FundAMP(0.0,0.0);
//   FundAMP.Resize(3, sIZE);
// 
//   FloatS2D FundAMP1(0.0,0.0);
//   FundAMP1.Resize(3, sIZE);
   
   FloatS2D Results(3,arraySize,0.0);
   StringS1D Header(3);
   Header[0] = "LO Freq";
   Header[1] = "ConvGain";
   Header[2] = "IF Mon";
     
    //
   TMResultS TestResult      = TM_PASS;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "fail";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            = TESTNUM_HMM_LO_IF; 
        
   FloatS1D FreqLevel(2,0.0); 
   FloatS LoLim, HiLim;
   
   StringS     TestTypeName = "";

   const char* gain_mode_names[] = { "45LPFLimits",
                                     "190LPFLimits",
                                     "BypassLimits"};
   StringS1D   Gain_Mode_Names(gain_mode_names);

   StringS1D   LimitsFileNames(Gain_Mode_Names.GetSize(), TestTypeName);
   LimitsFileNames += Gain_Mode_Names;

   //StringS1D freqFiles, testNamesS1D(LimitsFileNames);
   //freqFiles = Globals::SearchSrcFiles(testNamesS1D);
                                                                
   FloatS2D FreqAndLimits;
   StringS folderPath = SYS.GetProgramPath() ; 
   StringS                 DatalogString = "";
   
   
   //FreqAndLimits = ReadSVArray("/u/wyu/projects/hmm/HMM_Mod_Test_WY/Limits/45LPFLimits.txt");
   
   if(Filter == 0 ){ 
     FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/45LPFLimits.txt");
      }

   
    else if (Filter == 1 ) {

      FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/190LPFLimits.txt");
      }
   
    else
    {
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/BYPASSLimits.txt");
    }
   
   
   FloatS NumFreqs = FreqAndLimits.GetSize(2);
   
   //IntS sIZE =(((LOFreqStop-LOFreqStart)+1)/LOFreqStepSize +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(NumFreqs, 3);
 
   FloatS2D FundAMP1(0.0,0.0);
   FundAMP1.Resize(NumFreqs, 3);
   
    ConnectMap(Channel,testChan,sourceChan,LOChan, false);  // get J numbers to connect
   PinML msrPin;

#if 1
	
	if (!UseAnalyzer)
	    {
		        //msrPin="DIGHSB5AP";    
           msrPin="Slot8_DIG_2";
			}
		

		printf("Using Digitizer Measure Pin %s\n", (const char *)msrPin.GetName());
	
#endif 
    
    
 
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //20 GHz SGS bench
    //RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
        
    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1
    
    int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);
    
   // std::string	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
    StringS	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));


    if(Filter == 0)
    {
        printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
        ifFilter = 50e6;
    }
    else if (Filter == 1)
    {
        printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
        ifFilter = 200e6;
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
        ifFilter = 800e6;
    }

    //Initialize DSAs
    if(DSA > 31.75) DSA = 31.75;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    //Initializing RF Generator
    rfFreqLevel[0] = rfFreq;
    rfFreqLevel[1] = ceil(rfLevel-cableLoss[10][1]);// + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0); 
    printf("Initializing RF Generator level: %f dB, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreq.GetScalarValue()); 
    //RFDIAG.OpenAutoCalLoadBoard(false);
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
    
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //TIME.Wait(1);
    
    loFreqLevel[0] = loFreq;
    loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    if(UseAnalyzer)
    {
        printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
        TIME.Wait(ANALYZER_WAIT);
        IO.Print(IO.Stdout,"\n\n -----> Connect SA to HMM port "+testChan+" \n        Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        LO Cable to "+LOChan+"\n");
    }
    else
    {
        IO.Print(IO.Stdout,"\n\n -----> Connect DigHsb J016 to HMM port "+testChan+" \n        Source Cable with 60dB SMA Pad to "+sourceChan+"\n"+"        LO Cable to "+LOChan+"\n");
    }
     
    
    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());
    

   
 
       if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }

  
   

   // IntS index = 0;
   // FreqAndLimits[i][0]
   for (IntS index = 0; index < NumFreqs; ++index) 
   //for(loFreq  = LOFreqStart/2, index =0 ;  loFreq <= LOFreqStop/2; loFreq += LOFreqStepSize/2, ++index)
    {
        //Initializing LO Generator
        loFreqLevel[0] = (FreqAndLimits[index][0]/2); //loFreq;
        loFreqLevel[1] = loLevel;// -12;  Wei to change back 

        RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
 //       ifFreq= fabs((double)(rfFreq - loFreq*2));
 
        //ifFreq= fabs((double)(  loFreq*2 - rfFreq));
        ifFreq= FreqAndLimits[index][0] - rfFreq;
       // ifFreq= fabs((double)(  ((FreqAndLimits[index][0]*2)) - rfFreq));
        AnalyzerCenterFreq = ifFreq;
        
       // DSP.EnableDownconversionMode (msrPin, rfFreq, AnalyzerCenterFreq);
 
        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            TIME.Wait(ANALYZER_WAIT); //wait so Generator can settle and Analyzer can sweep
        }
        
        		else
			{
				        //Read power using the HB Dig
              //AnalyzerMaxLevel = dsptest_dual(msrPin, 102.4e6, 16, false, (FloatS)AnalyzerCenterFreq);
				       AnalyzerMaxLevel = dsptest_dual_raven_2(msrPin, 302.4e6, 10, false, (FloatS)AnalyzerCenterFreq);
                       
			}
           
        //Read the LO and IF Monitors
        if(1==Channel)
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
        }
        else
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
        }

        if(UseAnalyzer)
        {
            //Read the Analyzer Power
            status = Read_max_level_from_spectrum_Ref(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq,0.0);
            if(status != STISTATUS_OK) printf("Error reading max level from analyzer. Status 0x%x \n", status);
        }
        
        else
			{
				        //Read power using the HB Dig
				       //AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);
			        	AnalyzerMaxLevel = dsptest_dual_raven_2(msrPin, 302.4e6, 10, false, (FloatS)AnalyzerCenterFreq);
        
            }
        
            FundAMP[index][0] = AnalyzerCenterFreq;//FreqAndLimits[index][0]; 
            //FundAMP[0][index] = loFreq;
            FundAMP[index][1] = AnalyzerMaxLevel-(RFLevel-PadSize);
            FloatS MeasValue = FundAMP[index][1];

            FundAMP[index][2]= ifMonitor;   //IF monitor


    if(Filter ==2 ){
      testName = "BYPASS";}
    else if (Filter == 0 ) {
      testName = "50MHzLPF";}
    else if (Filter == 1 ) {
      testName = "190MHzLPF";}
     // DlogTestName = testName + " @ "+(AnalyzerCenterFreq/1e6).GetText()+"MHz";
      DlogTestName = testName + " @ "+(AnalyzerCenterFreq/1e6).GetText()+" MHz IF";
     if (AnalyzerCenterFreq <=50.0e6){
        LoLim = -15.0;
        HiLim = -10.0;}
     else if (AnalyzerCenterFreq <=300.0e6){
        LoLim = -100.0;
        HiLim = -70.0;}
        
     //LOG.Value(MeasValue, LoLim , HiLim, "dB", DlogTestName, bin, Test_Failed,++TNum);  
     FloatS TempResult;
     TempResult = FreqAndLimits[index][1];
     DLOG.Value(MeasValue, TempResult , FreqAndLimits[index][2], "dB", DlogTestName, UTL_VOID, Test_Failed,++TNum);
     //cout<<AnalyzerCenterFreq<<"  "<<FundAMP[index][1]<<"  "<<ifMonitor<<endl;
         

        if(loMonitor >= LO_AMP_CURRENT_MAX)
            break;
    }
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
    RFDIAG.CloseAutoCalLoadBoard(false);

    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    
    StringS date = DateTimeStamp();
   // StringS OutputFileName = "/HMM_DATA/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+"_"+date+".txt";
    StringS OutputFileName = "/RF_DATA/temp_data/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+".txt";

 
WriteSVArray(FundAMP, Header, OutputFileName );

    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;

 
    return TM_PASS;
}


///////////////////////////////////

TMResultM HMMRFtoDRF (UnsignedS Brick, UnsignedS Module, UnsignedS Channel, 
                        FloatS RFFreqStart, FloatS RFFreqStop, IntS RFFreqStepSize, FloatS LOLevel,
                        FloatS RFFreq, FloatS RFLevel, UnsignedS Filter, FloatS DSA, UnsignedS DigiPotSetting, FloatS PadSize, BoolS UseAnalyzer, BoolS CorrectGen, BoolS OperInteractive, BoolS DRF)
{
    
    RF.CloseAutoCalLoadBoard();
    RF.OpenAutoCalLoadBoard();
    
    //FloatS2D SrcCable = ReadSVArray("/u/wyu/projects/hmm/data/20200113/SourceCableCalFund.txt");
    FloatS2D SrcCable = ReadSVArray("/opt/ltx_nic/calfiles/SourceCableCalFund.txt");
    IntS row=SrcCable.GetSize(2);  //row number
    
    //FloatS2D MsrCable = ReadSVArray("/u/wyu/projects/hmm/data/20200113/MeasureCableCalFund.txt");
    FloatS2D MsrCable = ReadSVArray("/opt/ltx_nic/calfiles/MeasureCableCalFund.txt");
   
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
   // FloatS      loFreq=LOFreqStart/2;
    FloatS      loLevel=LOLevel;
    FloatS      rfFreq=RFFreq;
    FloatS      rfLevel=RFLevel ; //+ (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;
    double      ExpectedLevel = (rfLevel -70.0);
    StringS     testChan, sourceChan, LOChan;

    int         AnalyzerAddr = 18;
   // double      ifFreq = fabs((double)(RFFreq - LOFreqStart));
    FloatS      AnalyzerCenterFreq = rfFreq;
    double      AnalyzerMaxLevel=0.0;
    double      ifFilter = 0.0;
    STISTATUS status;
    IntS   arraySize = 16;
    StringS      testName ;  
    //
   TMResultS TestResult      = TM_PASS;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "fail";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            = TESTNUM_HMM_RF_DRF;
    //
    
   
   IntS sIZE =(((RFFreqStop-RFFreqStart)+1)/RFFreqStepSize +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(72, 3);
   
   FloatS2D Results(72, 3);
   StringS1D Header(3,"");
   Header[0] = "RF Freq";
   Header[1] = "loss";
   
   ConnectMap(Channel,testChan,sourceChan,LOChan,DRF);  // get J numbers to connect
 
    FloatS1D FreqLevel(2,0.0); 
    
    
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
//    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //12 GHz SGS bench
   // RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard
        
    //printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    //RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    //printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    //RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    //RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    //RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    //RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1
    
    int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);
    
   // std::string	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
    StringS	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));


    if(Filter == 1)
    {
        //printf("Setting Brick %d, Module %d Filters to 50MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        //RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 50MHz
        //ifFilter = 50e6;
    }
    else if (Filter == 2)
    {
        //printf("Setting Brick %d, Module %d Filters to 200MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 200MHz
        ifFilter = 200e6;
    }
    else
    {
        //printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
        ifFilter = 800e6;
    }

    //Initialize DSAs
    if(DSA > 31.75) DSA = 31.75;
    
    //printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    //Initializing RF Generator
   rfFreqLevel[0] = SrcCable[0][0]; //rfFreq;
   rfFreqLevel[1] = rfLevel- SrcCable[0][1];
    printf("Initializing RF Generator level: %f dB, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreq.GetScalarValue()); 
    //RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
    //RFDIAG.OpenAutoCalLoadBoard(false);
   //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    //TIME.Wait(1);
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //TIME.Wait(1);
    
    if(UseAnalyzer)
    {
        //printf("Initializing Analyzer\n"); 
        if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
        TIME.Wait(ANALYZER_WAIT);
    }
    
   

    
    //printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());
   
    IO.Print(IO.Stdout,"\n");
    IO.Print(IO.Stdout,"\n");
    IO.Print(IO.Stdout,"*******************************************\n");
    IO.Print(IO.Stdout,"This Test will need to be run on the VNA\n");
    IO.Print(IO.Stdout,"See instructions on how to run it\n");
    IO.Print(IO.Stdout,"*******************************************\n");

    if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }
    
    /*
    IntS index;
    
    //for(rfFreq  = RFFreqStart, index =0 ;  rfFreq <= RFFreqStop; rfFreq += RFFreqStepSize, ++index)
    //{
       for(index=0; index<72; index=index+1)
       {
        
        rfFreqLevel[0] = SrcCable[index][0]; //rfFreq;
        rfFreqLevel[1] = rfLevel- SrcCable[index][1]; //+ (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);

        //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
        RF.SetAutoCalLoadBoardExternalSource(rfFreqLevel[1], rfFreqLevel[0]);
 //       ifFreq= fabs((double)(rfFreq - loFreq*2));
        //ifFreq= fabs((double)(  loFreq*2 - rfFreq));
        //ifFreq= loFreq; // this is the code as it was

        AnalyzerCenterFreq = rfFreqLevel[0];//rfFreq;
        TIME.Wait(0.05);
 
        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            TIME.Wait(ANALYZER_WAIT); //wait so Generator can settle and Analyzer can sweep
        }
           
        //Read the LO and IF Monitors
        if(1==Channel)
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
        }
        else
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
        }

        if(UseAnalyzer)
        {
            //Read the Analyzer Power
            
            status = Set_spectrum_analyzer_ref_level (AnalyzerAddr, -20);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
            if(status != STISTATUS_OK) printf("Error setting max level from analyzer. Status 0x%x \n", status);
            //status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
            //if(status != STISTATUS_OK) printf("Error setting max level from analyzer. Status 0x%x \n", status);
            
            TIME.Wait(ANALYZER_WAIT);
            
            
           // AnalyzerMaxLevel = Get_Max_Level(AnalyzerAddr,AnalyzerCenterFreq );
            
        }
        
        FundAMP[index][0] = rfFreqLevel[0];
        FundAMP[index][1] = AnalyzerMaxLevel-(rfLevel-PadSize);
        FloatS MeasValue = FundAMP[index][1];

   

       
      testName = sourceChan+"_to_"+testChan; 

     DlogTestName = testName + " @ "+(rfFreq/1e6).GetText()+"MHz";
     //DLOG.Value(MeasValue, -40.0 , -20.0, "dB", DlogTestName, bin, Test_Failed,++TNum);  
    // DLOG.Value(MeasValue, (ExpectedLevel-5.0) , (ExpectedLevel+5.0), "dB", DlogTestName, bin, Test_Failed,++TNum);  
    cout<<FundAMP[index][0]<<"  "<<FundAMP[index][1]<<endl;
    
        if(loMonitor >= LO_AMP_CURRENT_MAX)
            break;
    }

   // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.CloseAutoCalLoadBoard(false);

   // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    
       
      
    
    StringS date = DateTimeStamp();
   // StringS OutputFileName = "/HMM_DATA/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+"_"+date+".txt";
    StringS OutputFileName = "/RF_DATA/temp_data/"+testName+"_Mod"+Module+"_Chan"+Channel+"_"+moduleSerialNum+".txt";

WriteSVArray(FundAMP, Header, OutputFileName );

*/
    
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;

    
}
//==========================
TMResultM MinRFLevel (UnsignedS Brick, UnsignedS Module, UnsignedS Channel,
                        FloatS LOOffset, FloatS RFFreqStart,  FloatS RFFreqStop,  IntS RFFreqStepSize, FloatS RFLevel,
                        UnsignedS DigiPotSetting)
{
    FloatS1D    rfFreqLevel(2);
    FloatS1D    loFreqLevel(2);
    FloatS      loFreq=(RFFreqStart+LOOffset)/2;
    FloatS      loLevel;  //=LOLevelStart;
    FloatS      rfFreq=RFFreqStart;
    FloatS      rfLevel=RFLevel;
    FloatS      loMonitor = 0.0;
    FloatS      ifMonitor = 0.0;
    FloatS      MonitorWait = 1.0e-3;
    FloatS      MaxDSA = 31.75;
    
    PinM        msrPin;
    
    DSPConnectPathS DigConnect = DSP_TO_COAX1;	
 
    int slot = RFDIAG.GetBrickSlot(Brick==1?RF_BRICK_1:Brick==2?RF_BRICK_2:RF_BRICK_3);    
 
    FloatS Res = 1000;
    FloatS ClkRate = 4.096e6;
    UnsignedS N = ClkRate/Res;
    FloatM sampleRate = ClkRate; 
    //Set the MUX module to route the LO to the HMM
		RFDIAG.SetMuxInput(1, 3, RF_MUX_HMM, 31.75);
    
    STISTATUS status;
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;
//    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;  //12 GHz SGS bench
    RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;  //20 GHz SGS on HMM Autocal loadboard

    if (1==Module)
    {
        if (1 == Channel)
        {
            //PinML rfPin = "RF32_13";
            msrPin="DIGHB47";
        }
        else
        {
            //PinML rfPin = "RF32_9";
            msrPin="DIGHB45";   
        }
    }
    else
    {
        if (1 == Channel)
        {
            //PinML rfPin = "RF32_11";
            msrPin="DIGHB46";
        }
        else
        {
            //PinML rfPin = "RF32_15";
            msrPin="DIGHB48";
        }
    }
    printf("Using Digitizer Measure Pin %s\n", (const char *)msrPin.GetName());

    RFDIAG.OpenAutoCalLoadBoard(false);
 
    printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 8, 0xFF);

    printf("Setting Digi-Pots to 0x%x\n", DigiPotSetting.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, DigiPotSetting);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+DigiPotSetting);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, DigiPotSetting);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+DigiPotSetting);  //RF Port 2, digi-pot chan 1

    printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass

    FloatS DSA = MaxDSA;
    
    printf("Setting Brick %d, Module %d DSAs to %.2f \n", Brick.GetScalarValue(),  Module.GetScalarValue(), DSA.GetScalarValue());
    RFDIAG.SetHmmIFDSA(Brick, Module, DSA);

    //Initializing RF Generator
    rfFreqLevel[0] = rfFreq;
//    rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
    rfFreqLevel[1] = rfLevel + (GetGeneratorCorrection(rfFreq));

    printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    TIME.Wait(1);
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    TIME.Wait(GEN_SETTLING_TIME);

    loFreqLevel[0] = loFreq;
    loFreqLevel[1] = loLevel;
    printf("Initializing LO Generator level: %f dB, frequency: %.9e Hz \n", loLevel.GetScalarValue(), loFreq.GetScalarValue()); 
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

   
    
    printf("Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());
//    fprintf(logfile, "Brick: %d, Module: %d, Channel: %d\n", Brick.GetScalarValue(), Module.GetScalarValue(), Channel.GetScalarValue());

    std::string	modulePartNum = (const char*)SYSTEMDIAG.ReadPartNumber(slot, (0x10+Module));
    std::string	moduleVersion = (const char*)SYSTEMDIAG.ReadBoardVersion(slot, (0x10+Module));

    printf("Module Part Number: %s-%s \n", modulePartNum.c_str(), moduleVersion.c_str()); 
//    fprintf(logfile,"Module Part Number: %s-%s, ", modulePartNum.c_str(), moduleVersion.c_str()); 

    std::string	moduleSerialNum = (const char*)SYSTEMDIAG.ReadSerialNumber(slot, (0x10+Module));
    printf("Module Serial Number: %s\n", moduleSerialNum.c_str()); 
 //   fprintf(logfile, "Serial Number: %s, ", moduleSerialNum.c_str()); 

    std::string	moduleRevsion = (const char*)SYSTEMDIAG.ReadBoardRevision(slot, (0x10+Module));
    printf("Module Revision: %s \n", moduleRevsion.c_str()); 
 //   fprintf(logfile, "Revision: %s \n", moduleRevsion.c_str()); 

//    fprintf(logfile, "loFreq,loLevel,rfFreq,rfLevel,loMonitor,ifMonitor,analyzerPow\n");
    
    FloatM2D      data;
    FloatM2D      data_sim;
    
    DSP.Initialize;
    DSP.DefineWaveform("wave", msrPin);
    DSP.Connect(msrPin, DigConnect, DSP_MODE_SE);
    DSP.SetSampleRate("wave", sampleRate);
    DSP.SetPoints("wave", N);
    DSP.Select("wave", msrPin);
    DSP.Prepare();
    TIME.Wait(1);
    IntS Index = 0;
    int size = ((RFFreqStop-RFFreqStart)/RFFreqStepSize)+1;
    FloatS1D MinNoiseArray(size);
    FloatS1D    FreqArray(size);
    FloatS1D    BinArray(size);
    for(rfFreq  = RFFreqStart;  rfFreq <= RFFreqStop; rfFreq += RFFreqStepSize, Index=Index+1)
    {
        //Initializing RF Generator
        rfFreqLevel[0] = rfFreq;
//        rfFreqLevel[1] = rfLevel + (CorrectGen?GetGeneratorCorrection(rfFreq):0.0);
        rfFreqLevel[1] = rfLevel + (GetGeneratorCorrection(rfFreq));

//        printf("Initializing RF Generator level: %f, corrected to %f, frequency: %.3e Hz \n", rfLevel.GetScalarValue(), rfFreqLevel[1], rfFreq.GetScalarValue()); 
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

//        for(loLevel = LOLevelStart; loLevel <= LOLevelStop; loLevel += LOLevelStepSize)
//        {
            
	

        //Initializing LO Generator
        loFreq = (rfFreq+LOOffset)/2;
        loFreqLevel[0] = loFreq;
        loFreqLevel[1] = loLevel;
        TIME.Wait(0.2);
        RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        DSP.Start(msrPin);
        DSP.Wait(msrPin);
        DSP.ReadWaveform("wave", msrPin, data, data_sim);
  
        FloatS1D  c1(N);
        c1= data[SITE_1][0];
        FloatS Max = -999;
        FloatS MaxBin;
    

        FloatS      startBin;
        int         bin;
        int         numPoints = N;
        int         toneBin;
        
        
        FloatS1D    FFTArray = MATH.PowerFFT(10*MATH.Log(data[SITE_1][0])-10*MATH.Log(Res));

        
        if(startBin == NULL){startBin = 1;}           //start searching all Bins except DC
          
        for(bin = startBin; bin < numPoints/2; bin=bin+1)
        {
            if(bin % toneBin != 0)						//do not look at the fundamental and harmonic
            {
                if((((numPoints) - bin) % toneBin) !=0) //do not look at alias harmonic
                {
                    if(FFTArray[bin]>Max)
                    {
                        Max = FFTArray[bin];
                        MaxBin = bin;
                    }
                }
            }
        }
    
        MinNoiseArray[Index] = Max;
        FreqArray[Index] = rfFreq;
        BinArray[Index] = MaxBin;

        //Read the LO and IF Monitors
        if(1==Channel)
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
        }
        else
        {
            loMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
            ifMonitor = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
        }

        FloatS      AnalyzerCenterFreq = LOOffset;
        double      AnalyzerMaxLevel=0.0;


        //Read power using the HB Dig
        AnalyzerMaxLevel = dsptest_dual(msrPin, 4.096e6, 16, false, (FloatS)AnalyzerCenterFreq);


        printf("loFreq: %.9e, loLevel: %.2f, rfFreq: %.3e, rfLevel: %.2f, loMonitor: %.4f, ifMonitor: %.2f, analyzerPow: %.2f\n",
        loFreq.GetScalarValue(),
        loLevel.GetScalarValue(),
        rfFreq.GetScalarValue(),
        rfLevel.GetScalarValue(),
        loMonitor.GetScalarValue(),
        ifMonitor.GetScalarValue(),
        AnalyzerMaxLevel);
 

        if(loMonitor >= LO_AMP_CURRENT_MAX)
        {
            printf("LO Monitor Current is maxed out. Terminating test case\n");
            break;
        }

    }
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);

    RFDIAG.CloseAutoCalLoadBoard(false);
    
    return TM_PASS;
    
}

    



void HMMLBPowerSweep(FloatS FreqStart, FloatS FreqStop, FloatS FreqStep, FloatS LevStart, FloatS LevStop, FloatS LevStep)

{    
     //RF.CloseAutoCalLoadBoard();
     //RF.OpenAutoCalLoadBoard();
     STISTATUS status;
     int AnalyzerAddr=18;
     FloatS AnalyzerCenterFreq;
     double AnalyzerMaxLevel;
     RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
     FloatS1D    rfFreqLevel(2);
     
     
     IntS FreqNum=(FreqStop-FreqStart)/FreqStep+1;
     IntS LevNum=(LevStop-LevStart)/LevStep+1;
     
     FloatS2D PowerSweep(LevNum, 2);
     StringS1D Header(2);
     Header[0]="Program Level (dBm)";
     Header[1]="Output Level (dBm)";
     
     FloatS Freq, level; 
     
     IntS i, j;
     
     for(i=0; i<FreqNum; i=i+1)
     {
      Freq=FreqStart+i*FreqStep;
      cout<<Freq<<" Hz"<<endl;
      AnalyzerCenterFreq=Freq;
      
      //RF.SetAutoCalLoadBoardExternalSource(-20, Freq);
      
      RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
      rfFreqLevel[0] = Freq;
      rfFreqLevel[1] = -20;
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
      
      if(true)
       {
      
        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, AnalyzerCenterFreq);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
        
        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, AnalyzerCenterFreq-0.05e3, AnalyzerCenterFreq+0.05e3);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, -40);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
        
        status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
        TIME.Wait(ANALYZER_WAIT);
              }
      
        for(j=0; j<LevNum; j=j+1)
          {
            level=LevStart+j*LevStep;
            //RF.SetAutoCalLoadBoardExternalSource(level, Freq);
            rfFreqLevel[0] = Freq;
            rfFreqLevel[1] = level;
            RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, AnalyzerCenterFreq);
            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            TIME.Wait(ANALYZER_WAIT);
               
            PowerSweep[j][0]=level;
            PowerSweep[j][1]=AnalyzerMaxLevel;
            
            cout<<level<<"  "<<AnalyzerMaxLevel<<endl;

          }
        
      WriteSVArray(PowerSweep, Header, "/u/wyu/projects/hmm/data/20200221/HMM_LB_PowerSweep_"+Freq.GetText()+".txt" );

     }
     RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
     RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

}


void HMMIFFilterCheck(IntS Brick)

{
    UnsignedS Reg;
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_50MHz, 1);
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_50MHz, 2);
    Reg=RFDIAG.ReadHmmRegister(Brick, 1, 0x17, 0);
    cout<<Reg<<endl;
    
 
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_200MHz, 1);
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_200MHz, 2);
    Reg=RFDIAG.ReadHmmRegister(Brick, 1, 0x17, 0);
    cout<<Reg<<endl;
 
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_BYPASS, 1);
    RFDIAG.SetHmmIFFilter(Brick, 1, RF_HMM_IF_FILTER_BYPASS, 2);
    Reg=RFDIAG.ReadHmmRegister(Brick, 1, 0x17, 0);
    cout<<Reg<<endl;
 
    cout<<"done"<<endl;



}

