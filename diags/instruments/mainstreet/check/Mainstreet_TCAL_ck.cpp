#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"

TMResultS TcalTest(IntS slotNumber){
TMResultS TestResult = TM_PASS;
bool Pass = 1;
IntS test_id = 0;

const UnsignedS TCAL_PATTERN [6] = { 0x1, 0x3, 0x2, 0x3, 0x1, 0x0}; 
const StringS TCAL_TEST_NAME[6] = {"TCAL low, REF rising edge", "TCAL high, REF high", "TCAL high, REF falling edge",
                                "TCAL high, REF rising edge", "TCAL low, REF high", "TCAL low, REF falling edge"};
const UnsignedS EXPECTED_RESULTS [6] = {0, 0, 0, 1, 1, 1};

const UnsignedS SYSCLK_PATTERN [4] = { 0x0, 0x2, 0x2, 0x0}; 
const StringS SYSCLK_TEST_NAME[4] = {"TCAL low", "TCAL high", "TCAL high", "TCAL low"};
const UnsignedS SYSCLK_REF_EXPECTED_RESULTS [4] = {0, 1, 1, 0};

BoolM CBITReadbackTemp = 0;
UnsignedS CBITReadback = 0;
UnsignedS PhaseReadback = 0;
BoolM simValue = true;
int temp = 0;

GenericDlog::useRegistry(Mainstreet_ck_Registry);
GenericDlog::DLogTestTitle("TCAL Chk");    

    FingerI2CSelect(slotNumber);
    dacSetVoltage(1, 0.3);

  RunTime.Breakpoint("MSBP", "Voltage Comparator Ref Voltage Set");

    I2CDutWrite(FINGER_ID, 0x0);
    I2CDutWrite(0x25, 0x9f);
    TIME.Wait(1e-3);
    
    selectTCAL(slotNumber.GetScalarValue());
    TIME.Wait(10e-3);
    selectRefClk(21);
    TIME.Wait(10e-3); 
    
    for(int loop = 0; loop < 4; loop++){

        I2CDutWrite(FINGER_ID, SYSCLK_PATTERN [loop]);
        TIME.Wait(1e-3); 
	if(isDxV()) 
             CBIT.ReadBooleanStatus("Slot0_CBIT_29", CBITReadbackTemp, simValue);
	else 
             CBIT.ReadBooleanStatus("Slot0_CBIT_43", CBITReadbackTemp, simValue);
	     
        CBITReadbackTemp = !CBITReadbackTemp;
        if(CBITReadbackTemp == true){
            CBITReadback = 1;
        }else{
            CBITReadback = 0;
        };
        RunTime.Breakpoint("MSBP", "Fingerboard GPIO pattern " + SYSCLK_TEST_NAME[loop]);
        
        temp = I2CByteRead(0x25);
        PhaseReadback = (temp >> 7) & 0x1;
        
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, CBITReadback, SYSCLK_REF_EXPECTED_RESULTS [loop], SYSCLK_REF_EXPECTED_RESULTS [loop], SYSCLK_REF_EXPECTED_RESULTS [loop], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "CBIT readback  " + SYSCLK_TEST_NAME[loop] + " 50MHz REF");
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, PhaseReadback, SYSCLK_REF_EXPECTED_RESULTS [loop], SYSCLK_REF_EXPECTED_RESULTS [loop], SYSCLK_REF_EXPECTED_RESULTS [loop], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "GPIO readback " + SYSCLK_TEST_NAME[loop] + " 50MHz REF");

    }     
    
   //test TCAL circuit using the Slotx_ref
   
    selectTCAL(slotNumber.GetScalarValue());
    TIME.Wait(10e-3);
    selectRefClk(slotNumber.GetScalarValue());
    TIME.Wait(10e-3); 
    
    for(int loop = 0; loop < 6; loop++){

        I2CDutWrite(FINGER_ID, TCAL_PATTERN [loop]);
        TIME.Wait(1e-3); 
        if (isDxV()) 
             CBIT.ReadBooleanStatus("Slot0_CBIT_29", CBITReadbackTemp, simValue);
        else 
             CBIT.ReadBooleanStatus("Slot0_CBIT_43", CBITReadbackTemp, simValue);
	     
        CBITReadbackTemp = !CBITReadbackTemp;
        if(CBITReadbackTemp == true){
            CBITReadback = 1;
        }else{
            CBITReadback = 0;
        };
        
        temp = I2CByteRead(0x25);
        PhaseReadback = (temp >> 7) & 0x1;
        
       
        RunTime.Breakpoint("MSBP", "Fingerboard GPIO pattern  " + TCAL_TEST_NAME[loop]);
                
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, CBITReadback, EXPECTED_RESULTS [loop], EXPECTED_RESULTS [loop], EXPECTED_RESULTS [loop], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "CBIT readback  "+ TCAL_TEST_NAME[loop]);        	
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, PhaseReadback, EXPECTED_RESULTS [loop], EXPECTED_RESULTS [loop], EXPECTED_RESULTS [loop], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "GPIO readback  " + TCAL_TEST_NAME[loop]); 
	
    }
    
    selectTCAL(21);
    TIME.Wait(10e-3);
    selectRefClk(21);
    TIME.Wait(10e-3); 
    
    
    //relay open test
    PhaseReadback = 0;
    CBITReadback = 0;
    if((isDxV()) && (slotNumber == 3)) 
         CBIT.Close("Slot0_CBIT_1"); 

    for(int loop = 0; loop < 6; loop++){

        I2CDutWrite(FINGER_ID, SYSCLK_PATTERN [loop]);
        TIME.Wait(1e-3); 
        if(isDxV()) 
             CBIT.ReadBooleanStatus("Slot0_CBIT_29", CBITReadbackTemp, simValue);
	else 
             CBIT.ReadBooleanStatus("Slot0_CBIT_43", CBITReadbackTemp, simValue);
	     
        CBITReadbackTemp = !CBITReadbackTemp;
        if(CBITReadbackTemp == true){
            CBITReadback = true;
        }
        
        temp = I2CByteRead(0x25);
        PhaseReadback |= (temp >> 7) & 0x1;
        
    }        
        
    Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, CBITReadback, 0, 0, 0, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "CBIT readback  open TCAL relay"); 
    Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, PhaseReadback, 0, 0, 0, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "GPIO readback  open TCAL relay"); 

    if((isDxV()) && (slotNumber == 3)) 
         CBIT.Open("Slot0_CBIT_1");  //TCAL circuitry is different for Slot 3 on the Mainstreet (reqyuires CBIT1 to be open)

    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;
}


void selectRefClk(int fingerSlot){
    
    if((isDxV()) && (fingerSlot != 21)) 
         --fingerSlot;
	 
    switch(fingerSlot){
    
        case 0:
            I2CDutWrite(0x24, 0x60);
            break;
        case 1:
            I2CDutWrite(0x24, 0x61);
            break;
        case 2:
            I2CDutWrite(0x24, 0x62);
            break;
        case 3:
            I2CDutWrite(0x24, 0x63);
            break;
        case 4:
            I2CDutWrite(0x24, 0x64);
            break;
        case 5:
            I2CDutWrite(0x24, 0x65);
            break;
        case 6:
            I2CDutWrite(0x24, 0x66);
            break;
        case 7:
            I2CDutWrite(0x24, 0x67);
            break;
        case 8:
            I2CDutWrite(0x24, 0x68);
            break;
        case 9:
            I2CDutWrite(0x24, 0x69);
            break;
        case 10:
            I2CDutWrite(0x24, 0x6A);
            break;
        case 11:
            I2CDutWrite(0x24, 0x6B);
            break;
        case 12:
            I2CDutWrite(0x24, 0x6C);
            break;
        case 13:
            I2CDutWrite(0x24, 0x6D);
            break;
        case 14:
            I2CDutWrite(0x24, 0x6E);
            break;
        case 15:
            I2CDutWrite(0x24, 0x6F);
            break;
        case 16:
            I2CDutWrite(0x24, 0x70);
            break;
        case 17:
            I2CDutWrite(0x24, 0x71);
            break;
        case 18:
            I2CDutWrite(0x24, 0x72);
            break;
        case 19:
            I2CDutWrite(0x24, 0x73);
            break;            
        case 20:  //EventA
            I2CDutWrite(0x24, 0x74);
            break;
        case 21:  //50MHz ref;
            if(isDxV()) 
                 I2CDutWrite(0x24, 0x7E);
            else 
                 I2CDutWrite(0x24, 0x75);
            break;
        }

}

void selectTCAL(int fingerSlot){
            CBIT.Open("Slot0_CBIT_23");
            CBIT.Open("Slot0_CBIT_25");
    
    if(isDxV()) --fingerSlot;
    switch(fingerSlot){
        case 0:
        if(isDxV()){
            CBIT.Close("Slot0_CBIT_2"); 
            CBIT.Close("Slot0_CBIT_4"); 
        }
        else{
            CBIT.Open("Slot0_CBIT_1");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
        }
            break;
        case 1:
        if(isDxV()){
            CBIT.Open("Slot0_CBIT_2"); 
            CBIT.Close("Slot0_CBIT_4"); 
        }
        else{
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
        }
            break;
        case 2:
        if(isDxV()){
            CBIT.Open("Slot0_CBIT_2"); 
            CBIT.Open("Slot0_CBIT_4"); 
        }
        else{
            CBIT.Close("Slot0_CBIT_1");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
        }
            break;
        case 3:
        if(isDxV()){
            CBIT.Close("Slot0_CBIT_2"); 
            CBIT.Open("Slot0_CBIT_4"); 
        }
        else{
            CBIT.Close("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
        }
            break;
        case 4:
        if(isDxV()){
	    CBIT.Open("Slot0_CBIT_2"); 
            CBIT.Open("Slot0_CBIT_4"); 
            CBIT.Close("Slot0_CBIT_5");
            CBIT.Close("Slot0_CBIT_6");
        }
        else{
            CBIT.Close("Slot0_CBIT_1");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
        }
            break;
        case 5:
            CBIT.Close("Slot0_CBIT_3");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 6:
            CBIT.Open("Slot0_CBIT_1");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 7:
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 8:
            CBIT.Open("Slot0_CBIT_5");
            CBIT.Close("Slot0_CBIT_13");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 9:
            CBIT.Open("Slot0_CBIT_7");
            CBIT.Close("Slot0_CBIT_13");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 10:
            CBIT.Close("Slot0_CBIT_5");
            CBIT.Close("Slot0_CBIT_13");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 11:
            CBIT.Close("Slot0_CBIT_7");
            CBIT.Close("Slot0_CBIT_13");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 12:
            CBIT.Close("Slot0_CBIT_5");
            CBIT.Open("Slot0_CBIT_13");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
         case 13:
            CBIT.Close("Slot0_CBIT_7");
            CBIT.Open("Slot0_CBIT_13");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 14:
            CBIT.Open("Slot0_CBIT_5");
            CBIT.Open("Slot0_CBIT_13");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 15:
            CBIT.Open("Slot0_CBIT_7");
            CBIT.Open("Slot0_CBIT_13");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 16:
            CBIT.Close("Slot0_CBIT_9");
            CBIT.Open("Slot0_CBIT_15");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Close("Slot0_CBIT_21");
            break;
        case 17:
            CBIT.Close("Slot0_CBIT_9");
            CBIT.Close("Slot0_CBIT_15");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Close("Slot0_CBIT_21");
            break;
        case 18:
            CBIT.Open("Slot0_CBIT_9");
            CBIT.Open("Slot0_CBIT_15");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Close("Slot0_CBIT_21");
            break;
        case 19:
            CBIT.Open("Slot0_CBIT_9");
            CBIT.Close("Slot0_CBIT_15");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Close("Slot0_CBIT_21");
            break;
        case 20: //s1 to JT_out
        if(isDxV()){
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_2"); 
            CBIT.Open("Slot0_CBIT_4"); 
            CBIT.Open("Slot0_CBIT_6"); 
            CBIT.Open("Slot0_CBIT_5"); 
        }
        else{
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            CBIT.Open("Slot0_CBIT_23");
            CBIT.Close("Slot0_CBIT_25");
        }
            break;
        case 21: //JT_in input
            CBIT.Close("Slot0_CBIT_23");
            CBIT.Open("Slot0_CBIT_25");
            break;
    }

}
