#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"

const FloatS DAC_LEVEL_LOW_LIMIT[5] = {-10.5, -5.55, -0.1, 4.55, 9.0};
const FloatS DAC_LEVEL_HIGH_LIMIT[5] = {-9.0, -4.55, 0.1, 5.55, 10.5};
const FloatS DAC_LEVEL_EXPECT_LIMIT[5] = {-9.75, -5.05, 0, 5.05, 9.75};
const StringS DAC_LEVEL_TEST_NAME[5] = {"DAC -10V test", "DAC -5V test", "DAC 0V test", 
                                        "DAC 5V test", "DAC 10V test"};

TMResultS dacLevelTest(){ 
TMResultS TestResult = TM_PASS;

IntS test_id = 0;
bool Pass = 1;

double mResult =0;
FloatS testV[5] = {-10, -5, 0, 5, 10};

if(isDxV()) return TM_PASS;

    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("MainStreet DAC Chk");
    
    RunTime.Breakpoint("MSBP", "Start of test");

    //connect DAC to abus
    CBIT.Close("Slot0_CBIT_27");
       
    //Close SDU analog relays
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1,0xF0);
    //THCTL connect abus to HF and HS
    UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2,0xF00);
    //THCTL open backplane to Vmeter
    UTL_SYSTEMDIAG::WriteRegister(0x424, THCTL, SEG2,0xF);
    //THCTL connect LF to GND
    UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2,0xc03);
    
    RunTime.Breakpoint("MSBP", "Mainstreet DAC connected to THCtl meter through ABUS3 and ABUS4");
    
    TIME.Wait(1e-3);
    dutPowerEnable();
    TIME.Wait(20e-3);
    
    RunTime.Breakpoint("MSBP", "DUT power enable");
    
    for (int i = 0; i <5; i++){    
        dacSetVoltage(0, testV[i]);
        TIME.Wait(100e-3);
        RunTime.Breakpoint("MSBP", "Before measurement");
        mResult = thctl_Vmsr(THCTL, 10, 0);   
    
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mResult, DAC_LEVEL_EXPECT_LIMIT[i], DAC_LEVEL_LOW_LIMIT[i],
                               DAC_LEVEL_HIGH_LIMIT[i], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, DAC_LEVEL_TEST_NAME[i]);
                   
        RunTime.Breakpoint("MSBP", "After Measurement");   
    }
    
    dacSetVoltage(0, 0);
    TIME.Wait(1e-3);
    dutPowerDisable();
    TIME.Wait(1e-3);
    RunTime.Breakpoint("MSBP", "DUT power disable");
    
    CBIT.Open("Slot0_CBIT_27");
       
    //open SDU analog relays
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1,0xA0);
    //THCTL open abus to HF and HS
    UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2,0xA00);
    //THCTL open backplane to Vmeter
    UTL_SYSTEMDIAG::WriteRegister(0x424, THCTL, SEG2,0xA);
    //THCTL open LF to GND
    UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2,0x802);
    TIME.Wait(1e-3); 
    
    RunTime.Breakpoint("MSBP", "Relays opened");
    
    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;

}


//Set voltage out for mainstreet DAC
//outputSelect 0 = outputA, outputSelect 1 = outputB
void dacSetVoltage(bool outputSelect, float voltage){

short programVoltage =  (short) (3276.7 * voltage);
unsigned int data = 0;

    if (voltage < -10 || voltage > 10){
        printf("\nvoltage out of range for DAC!!!\n\n");
    }else{
        //format for DAC data  |sdu setup| 7:0 | 8:15| 23:16
            //setup SPI bus for mode 2 @ 3.125MHz
            UTL_SYSTEMDIAG::WriteRegister(0x2b8, SDU, SEG1,0x30dd7);
            data = data | programVoltage | (programVoltage << 16);
            data = data & 0x00ffff00;
            data = data | outputSelect | 0x0F000010;
          
            //program voltage for DAC
            UTL_SYSTEMDIAG::WriteRegister(0x2bc, SDU, SEG1, data);
            
            //update Aout of dac
            UTL_SYSTEMDIAG::WriteRegister(0x2bc, SDU, SEG1, 0x00000000);
            UTL_SYSTEMDIAG::WriteRegister(0x2bc, SDU, SEG1,0x0F000005); 
            UTL_SYSTEMDIAG::WriteRegister(0x2bc, SDU, SEG1, 0x00000000);
   
    }
}
