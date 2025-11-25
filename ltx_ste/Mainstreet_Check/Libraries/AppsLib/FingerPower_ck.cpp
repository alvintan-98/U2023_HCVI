#include "MainStreet_ck.h"

//Test voltages on the fingerboard using the ADC on the custom fingerboard

TMResultS FingerPowerTest(IntS slot){
TMResultS TestResult = TM_PASS;
BoolM Test_Fail = false;
IntS testID = 0;

unsigned const int ADC_CHANNEL_COMMAND [8] = {0x8C, 0xCC, 0x9C, 0xDC, 0xAC, 0xEC, 0XBC, 0xFC};
unsigned const int FINGER_ADC_ID = 0x48;
unsigned int ADCReadbacktemp = 0;
unsigned int ADCReadback = 0;
FloatS mVoltage = 0;

FingerI2CSelect(slot.GetScalarValue());
I2CDutWrite(FINGER_ADC_ID,  ADC_CHANNEL_COMMAND[0]);

if(isDxV()) return TM_PASS; //Test Skipped on VTAP

    DLOG.Text("FingerBoard Voltage Test");
      RunTime.Breakpoint("MSBP", "Start of test");
    dutPowerEnable();
      RunTime.Breakpoint("MSBP", "DUT power enabled");
    for(int i = 0; i < 5; i++){
        //select ADC input to be measured
        I2CDutWrite(FINGER_ADC_ID,  ADC_CHANNEL_COMMAND[i]);
        
        ADCReadbacktemp = I2CDutRead(FINGER_ADC_ID);
        ADCReadback = ((ADCReadbacktemp & 0xF) << 8) | ((ADCReadbacktemp & 0xFF00) >> 8);
        switch(i){

        case 0:
            mVoltage = 2.0 * ADCReadback * (2.5/4096);
            DLOG.Value( mVoltage, 3.13, 3.47, "V", "Finger Board 3.3V", "Fail", Test_Fail, testID+=10);
            break;
        case 1:
            mVoltage = 2.0 * ADCReadback * (2.5/4096);
            DLOG.Value( mVoltage, 3.42, 3.78, "V", "Finger Board 3.6V", "Fail", Test_Fail, testID+=10);
            break;
        case 2:
            mVoltage = 3.0 * ADCReadback * (2.5/4096);
            DLOG.Value( mVoltage, 4.75, 5.25, "V", "Finger Board 5V", "Fail", Test_Fail, testID+=10);
            break;
        case 3:
            mVoltage = 6.1 * ADCReadback * (2.5/4096);
            DLOG.Value( mVoltage, 14.25, 15.75, "V", "Finger Board 15V", "Fail", Test_Fail, testID+=10);
            break;
        case 4:
            mVoltage = (10.0 * ADCReadback * (2.5/4096))-29.7;
            DLOG.Value( mVoltage, -15.75, -14.25, "V", "Finger Board -15V", "Fail", Test_Fail, testID+=10);
            break;
        }
     
   
    }
    if(Test_Fail == true) TestResult = TM_FAIL;
    
    return TestResult;
}


