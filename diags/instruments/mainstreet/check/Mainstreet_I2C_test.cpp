#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"

TMResultS FingerI2CTest(IntS slot){
TMResultS TestResult = TM_PASS;
bool Pass = 1;
IntS test_id = 0;

unsigned int testPattern[4] = {0x00, 0xFF, 0xAA, 0x55};
const StringS I2C_TEST_NAME[4] = {"0x00", "0xFF", "0xAA", "0x55"};
UnsignedS readback = 0;

    if(isDxV()) return TM_PASS; //Test skipped on DxV

    RunTime.Breakpoint("MSBP", "Start of test");

    dutPowerEnable();
    TIME.Wait(300e-3);          

    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("I2C Bus Chk");    
        
    for(int patternSelect = 0; patternSelect < 4; patternSelect++){
        I2CDutWrite(FINGER_ID, testPattern[patternSelect]);
        RunTime.Breakpoint("MSBP", "U1 output = " + I2C_TEST_NAME[patternSelect]);
        TIME.Wait(10e-3);
        readback = I2CByteRead(FINGER_ID);
        TIME.Wait(10e-3);
          
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, readback, testPattern[patternSelect], testPattern[patternSelect], 
	                            testPattern[patternSelect], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "I2C to FingerBoard " + I2C_TEST_NAME[patternSelect]);

    } 
    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;
}


