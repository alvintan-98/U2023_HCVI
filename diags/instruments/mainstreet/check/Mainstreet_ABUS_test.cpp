#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"

//Test creates a HS loop back to the THCtl though two opto switches on the custom fingerboard.
//The THCtl connects to the pair of ABUS lines , either ABUS1 and ABUS2 or ABUS3 and ABUS4 and forces 5V.
//The THCtl then measures the resulting voltage to determin if the ABUS loop is open or closed.
//The CBIT44_RST_N line is used to close the opto switches.

TMResultS ABUS_ck(){
TMResultS TestResult = TM_PASS;
bool Pass = 1;
IntS test_id = 0;
double mResult =0;

const StringS ABUS_TEST_NAME[2] = {"ABUS1 to ABUS2", "ABUS3 to ABUS4"};

if(isDxV()) return TM_PASS; //Test skipped on VTAP

GenericDlog::useRegistry(Mainstreet_ck_Registry);
GenericDlog::DLogTestTitle("ABUS Chk");    

RunTime.Breakpoint("MSBP", "Test Start");

for (int i = 1; i <= 2; i++){       
    
    closeABUSRelays(i);
    TIME.Wait(1);            
    
    //close ABUS loop 
    CBIT.Close("Slot0_CBIT_45");
    TIME.Wait(100e-3);
    RunTime.Breakpoint("MSBP", "THCtl to DUT Relays closed.  Closed loop  " + ABUS_TEST_NAME[i-1]);
    forceVoltage (THCTL, 5.0, 16.0);  
    RunTime.Breakpoint("MSBP", "THCtl force 5V");
    TIME.Wait(500e-3);
    mResult = thctl_Vmsr(THCTL, 10, 0);
    
    Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mResult, 5.0, 4.9, 5.1, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Relay Closed  " + ABUS_TEST_NAME[i-1]);
            
    forceVoltage (THCTL, 0, 16.0);
    TIME.Wait(200e-3);
            
    //open ABUS loop
    /*CBIT.Open("Slot0_CBIT_45");
    TIME.Wait(100e-3);
    forceVoltage (THCTL, 5.0, 16.0);
    RunTime.Breakpoint("MSBP", "THCtl to DUT Relays closed.  Open loop  " + ABUS_TEST_NAME[i-1]);
    TIME.Wait(500e-3);    
    mResult = thctl_Vmsr(THCTL, 10, 0);
    DLOG.Value( mResult, 5.1, 4.9, "V", "Relay Open  " + ABUS_TEST_NAME[i-1], "Fail", Test_Fail, testID+=10);
*/
    
   // forceVoltage (THCTL, 0, 16.0);
    RunTime.Breakpoint("MSBP", "THCtl force 0V");
    
    TIME.Wait(10e-3);
    openABUSRelays(i);
    TIME.Wait(50e-3);
    RunTime.Breakpoint("MSBP", "THCtl to DUT Relays opened");       
    } 
    
    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;
}

void closeABUSRelays(int abus){

unsigned int sduData = 0;
unsigned int thctlAbusData = 0;

    switch(abus){
        case 1:
            sduData = 0xF;
            thctlAbusData = 0x3c;
            break;
        case 2:
            sduData = 0xF0;
            thctlAbusData = 0xF00;     
            break;            
    }
    
    //close abus1 on sdu
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1, sduData);
                 //close low force cal relays to GND on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2, 0x3);    
    //close abus1 on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2, thctlAbusData);
         //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x418, THCTL, SEG2, 0x3C00);
     //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x424, THCTL, SEG2, 0xF);
     //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x464, THCTL, SEG2, 0x3C000);
 
}

void openABUSRelays(int abus){

unsigned int sduData = 0;
unsigned int thctlAbusData = 0;

    switch(abus){
        case 1:
            sduData = 0xA;
            thctlAbusData = 0x28;
            break;
        case 2:
            sduData = 0xA0;
            thctlAbusData = 0xA00;     
            break;   
    }
    
    //close abus1 on sdu
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1, sduData);
                 //close low force cal relays to GND on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2, 0x2);    
    //close abus1 on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2, thctlAbusData);
         //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x418, THCTL, SEG2, 0x2800);
     //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x424, THCTL, SEG2, 0xA);
     //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x464, THCTL, SEG2, 0x28000); 
}

