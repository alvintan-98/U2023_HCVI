#include "MainStreet_ck.h"

TMResultS FingerI2CTest(IntS slot){
TMResultS TestResult = TM_PASS;
BoolM Test_Fail = false;
IntS testID = 0;

unsigned int testPattern[4] = {0x00, 0xFF, 0xAA, 0x55};
const StringS I2C_TEST_NAME[4] = {"0x00", "0xFF", "0xAA", "0x55"};
UnsignedS readback = 0;

    if(isDxV()) return TM_PASS; //Test skipped on DxV

    RunTime.Breakpoint("MSBP", "Start of test");

    dutPowerEnable();
    TIME.Wait(300e-3);          
    
    DLOG.Text("I2C Bus Test");
    
        
    for(int patternSelect = 0; patternSelect < 4; patternSelect++){
        I2CDutWrite(FINGER_ID, testPattern[patternSelect]);
        RunTime.Breakpoint("MSBP", "U1 output = " + I2C_TEST_NAME[patternSelect]);
        TIME.Wait(10e-3);
        readback = I2CByteRead(FINGER_ID);
        TIME.Wait(10e-3);
          
        DLOG.Value( readback, testPattern[patternSelect], testPattern[patternSelect], UTL_VOID, 
                    "I2C to FingerBoard " + I2C_TEST_NAME[patternSelect], "Fail", Test_Fail, testID+=10);
        

    } 
    if(Test_Fail == true) TestResult = TM_FAIL;
    
    return TestResult;
}


