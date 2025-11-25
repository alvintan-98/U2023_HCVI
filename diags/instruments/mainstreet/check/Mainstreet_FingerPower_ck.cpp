#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"

//Test voltages on the fingerboard using the ADC on the custom fingerboard

TMResultS FingerPowerTest(IntS slot){
TMResultS TestResult = TM_PASS;
bool Pass = 1;
IntS test_id = 0;

unsigned const int ADC_CHANNEL_COMMAND [8] = {0x8C, 0xCC, 0x9C, 0xDC, 0xAC, 0xEC, 0XBC, 0xFC};
unsigned const int FINGER_ADC_ID = 0x48;
unsigned int ADCReadbacktemp = 0;
unsigned int ADCReadback = 0;
FloatS mVoltage = 0;

FingerI2CSelect(slot.GetScalarValue());
I2CDutWrite(FINGER_ADC_ID,  ADC_CHANNEL_COMMAND[0]);

if(isDxV()) return TM_PASS; //Test Skipped on VTAP

    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("FingerBoard Voltage Chk");
    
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
            Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, 3.3, 3.13, 3.47, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Finger Board 3.3V");
            break;
        case 1:
            mVoltage = 2.0 * ADCReadback * (2.5/4096);
            Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, 3.6, 3.42, 3.78, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Finger Board 3.6V");
            break;
        case 2:
            mVoltage = 3.0 * ADCReadback * (2.5/4096);
            Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, 5.0, 4.75, 5.25, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Finger Board 5V");
            break;
        case 3:
            mVoltage = 6.1 * ADCReadback * (2.5/4096);
            Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, 15.0, 14.25, 15.75, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Finger Board 15V");
            break;
        case 4:
            mVoltage = (10.0 * ADCReadback * (2.5/4096))-29.7;
            Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, -15.0, -15.75, -14.25, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Finger Board -15V");
            break;
        }
     
   
    }
    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;
}


