#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"
#include "Mainstreet_Check_TestID_Registry.h"
 
using namespace LTXC;
using namespace DCV;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;

// PinML pwrPins = "ALL_SDUP5V+ALL_SDUN5V+ALL_SDUR5V+ALL_SDUP12V+ALL_SDUP15V+ALL_SDUN15V";
  //  SYS.EnableDUTPower(pwrPins);


BoolM I2C3V3Test(){
UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1, 0xAA);
const FloatS I2C3V3LOWLIMIT = 3.1;
const FloatS I2C3V3HIGHLIMIT = 3.5;
bool Pass = 1;
FloatS stdInput = 0;

IO.Print(IO.Stdout, "Measure TP_3V3_I2C with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < I2C3V3LOWLIMIT) || (stdInput > I2C3V3HIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;
        
    }else{
        printf("    Pass\n");    
    }
    
    return Pass;
}


BoolS LBM15VTest (){

const FloatS N15VLOWLIMIT = -15.5;
const FloatS N15VHIGHLIMIT = -14.5;
const FloatS N5VLOWLIMIT = -5.25;
const FloatS N5VHIGHLIMIT = -4.75;
bool Pass = 1;
FloatS stdInput = 0;

fingerPowerDisable();
SYS.EnableDUTPower("ALL_SDUN15V");

IO.Print(IO.Stdout, "\nLB N15V enabled\n\n");
IO.Print(IO.Stdout, "Measure TP_N15V with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < N15VLOWLIMIT) || (stdInput > N15VHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
    
IO.Print(IO.Stdout, "Measure TP_N5V with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < N5VLOWLIMIT) || (stdInput > N5VHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }  
    
SYS.DisableDUTPower("ALL_SDUN15V"); 
TIME.Wait(10e-3);   
fingerPowerEnable();

return Pass;

}

BoolS LB15VTest(){
const FloatS P15VLOWLIMIT = 14.5;
const FloatS P15VHIGHLIMIT = 15.5;
bool Pass = 1;
FloatS stdInput = 0;

fingerPowerDisable();
SYS.EnableDUTPower("ALL_SDUP15V");

IO.Print(IO.Stdout, "\nLB 15V enabled\n\n");
IO.Print(IO.Stdout, "Measure TP_P15V with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P15VLOWLIMIT) || (stdInput > P15VHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
    
SYS.DisableDUTPower("ALL_SDUP15V"); 
TIME.Wait(10e-3);   
fingerPowerEnable();


return Pass;

}

BoolS LB5VTest(){
const FloatS P5VLOWLIMIT = 4.75;
const FloatS P5VHIGHLIMIT = 5.25;
const FloatS P3V3LOWLIMIT = 3.1;
const FloatS P3V3HIGHLIMIT = 3.5;
const FloatS P3V6LOWLIMIT = 3.4;
const FloatS P3V6HIGHLIMIT = 3.8;
bool Pass = 1;
FloatS stdInput = 0;
//Turn off finger voltage
fingerPowerDisable();
SYS.EnableDUTPower("ALL_SDUP5V");

IO.Print(IO.Stdout, "\nLB 5V enabled\n\n");
IO.Print(IO.Stdout, "Measure TP_P5V with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P5VLOWLIMIT) || (stdInput > P5VHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
    
IO.Print(IO.Stdout, "Measure TP_P5V_RLY with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P5VLOWLIMIT) || (stdInput > P5VHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }

IO.Print(IO.Stdout, "Measure TP_P3V6 with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P3V6LOWLIMIT) || (stdInput > P3V6HIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }  
    
IO.Print(IO.Stdout, "Measure TP_P3V3 with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P3V3LOWLIMIT) || (stdInput > P3V3HIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }    
    
SYS.DisableDUTPower("ALL_SDUP5V"); 
TIME.Wait(10e-3);   
fingerPowerEnable();

return Pass;
}

BoolS FingerBoardVTest(){
const FloatS P15VFLOWLIMIT = 14.5;
const FloatS P15VFHIGHLIMIT = 15.5;
const FloatS P5VFLOWLIMIT = 4.75;
const FloatS P5VFHIGHLIMIT = 5.25;
const FloatS P3V3FLOWLIMIT = 3.1;
const FloatS P3V3FHIGHLIMIT = 3.5;
const FloatS P3V6FLOWLIMIT = 3.4;
const FloatS P3V6FHIGHLIMIT = 3.8;
const FloatS N15VFLOWLIMIT = -15.5;
const FloatS N15VFHIGHLIMIT = -14.5;

bool Pass = 1;

if(isDxV()) return TM_PASS; //Test skipped on VTAP

FloatS stdInput = 0;
fingerPowerEnable();
dutPowerEnable();
TIME.Wait(10e-3);


IO.Print(IO.Stdout, "\nFingerBoard Power enabled\n\n");
IO.Print(IO.Stdout, "Measure TP_P15V_F with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P15VFLOWLIMIT) || (stdInput > P15VFHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
    
IO.Print(IO.Stdout, "Measure TP_P5V_F0 with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P5VFLOWLIMIT) || (stdInput > P5VFHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
IO.Print(IO.Stdout, "Measure TP_P5V_F10 with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P5VFLOWLIMIT) || (stdInput > P5VFHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }

IO.Print(IO.Stdout, "Measure TP_P3V6_F with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P3V6FLOWLIMIT) || (stdInput > P3V6FHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }  
    
IO.Print(IO.Stdout, "Measure TP_P3V3_F with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < P3V3FLOWLIMIT) || (stdInput > P3V3FHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }    
IO.Print(IO.Stdout, "Measure TP_N15V_F with hand held DVM\n");
IO.Print(IO.Stdout, "Measured value > ");

IO.Scan(IO.Stdin, "%f", stdInput);

if ((stdInput < N15VFLOWLIMIT) || (stdInput > N15VFHIGHLIMIT)){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }
    
dutPowerDisable();
        TIME.Wait(500e-3);
return Pass;

}

TMResultS MainstreetPowerTest(){
TMResultS TestResult = TM_PASS;
IntS test_id = 0;
double mVoltage = 0;
bool Pass = 1;

unsigned int byte0 = 0;
unsigned int byte1 = 0;
unsigned int ADCValue[12];

if(isDxV()) return TM_PASS; //Test skipped on VTAP

    //Reset Latching Power Monitor

    PinML pwrPins = "Slot0_P5V_1";
    SYS.EnableDUTPower(pwrPins);
    TIME.Wait(20e-3);
    pwrPins = "Slot0_P5V_1";
    SYS.DisableDUTPower(pwrPins);

    dutPowerEnable();
    fingerPowerDisable();
    TIME.Wait(500e-3);
    fingerPowerEnable();
    TIME.Wait(500e-3);

    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("Mainstreet Power Chk");
    	
    I2CDutWrite(PM_MUX_ADDRESS, PM_MUX_SELECT);
    TIME.Wait(10e-3);

    I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_OFF);
    TIME.Wait(10e-3);
    I2CDutWrite(PM_SLAVE_ID, PM_EXTENDED_PAGE_ON);
    TIME.Wait(10e-3);    
    for(int i = 0; i <0x18; i+=2){

        I2CDutWrite(PM_SLAVE_ID, i);
        TIME.Wait(10e-3);

        byte0 = I2CByteRead(PM_SLAVE_ID);
        TIME.Wait(10e-3);

        I2CDutWrite(PM_SLAVE_ID, i+1);
        TIME.Wait(10e-3);

        byte1 = I2CByteRead(PM_SLAVE_ID);
        TIME.Wait(10e-3);

        ADCValue[i/2] = 0x000003ff & ((byte0 << 2) | (byte1 >> 6 ));    
    }
    
    I2CDutWrite(PM_SLAVE_ID, PM_EXTENDED_PAGE_OFF);
    TIME.Wait(10e-3);
    
    for(int i = 0; i < 12; i++){
        switch((int)PM_VOLTAGE_LEVEL[i]){
        case 15:
            mVoltage = ADCValue[i] * 5.46e-3 * 3;
            break;        
        case -5:
            mVoltage = 3.495*(ADCValue[i]*(5.46e-3)-2.356);
            break;
        case -15:
            mVoltage = 6*(ADCValue[i]*(2.73e-3)-2.75);
            break;
        default:
            mVoltage = ADCValue[i]*(5.46e-3);
            break;         
        }    
        
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, PM_EXPECT_LIMIT[i], PM_LOWER_LIMIT[i], PM_UPPER_LIMIT[i],
	                           DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, PM_TEST_NAME[i]);
    
    }
        if(!Pass) TestResult = TM_FAIL;
        dutPowerDisable();
    return TestResult;
}

TMResultS PowerCycleTest(){
TMResultS TestResult = TM_PASS;
bool Pass = 1;
IntS test_id = 0;

const UnsignedS DUT_OFF = 0x20;
const UnsignedS DUT_ON = 0x60;
const UnsignedS FINGER_OFF = 0x00;
const UnsignedS FINGER_ON = 0x60;

UnsignedS readback = 0;    
if(isDxV()) return TM_PASS; //Test skipped on VTAP
    
    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("Dut Power Cycle Chk");

    for(int i = 0; i < 5 ; i++){
        dutPowerEnable();
        TIME.Wait(500e-3);
        readback = I2CByteRead(0x24);
        readback = readback & 0x60;
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, readback, 0x60, 0x60, 0x60, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "DUT power on");        
        RunTime.Breakpoint("MSBP", "SDU Dut Power on");

        dutPowerDisable();
        TIME.Wait(500e-3);
        readback = I2CByteRead(0x24);
        readback = readback & 0x60;
        
	Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, readback, 0x20, 0x20, 0x20, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "DUT power off");        
                   
        RunTime.Breakpoint("MSBP", "SDU Dut Power off");
     
    }
    dutPowerEnable();
    TIME.Wait(500e-3);

    GenericDlog::useRegistry(Mainstreet_ck_Registry);
    GenericDlog::DLogTestTitle("Finger Power Cycle Disable Pin Chk");
    
    for(int i = 0; i < 5 ; i++){
        I2CDutWrite(0x24, 0x5F);
        TIME.Wait(500e-3);
        readback = I2CByteRead(0x24);
        readback = readback & 0x60;
	
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, readback, 0x00, 0x00, 0x00, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "Finger power off");        
               
        RunTime.Breakpoint("MSBP", "Finger Power off");
  
        I2CDutWrite(0x24, 0x7F);
        TIME.Wait(500e-3);
        readback = I2CByteRead(0x24);
        readback = readback & 0x60;
	
        Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, readback, 0x60, 0x60, 0x60, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_HEX16, "Finger power on");        
                    
       RunTime.Breakpoint("MSBP", "Finger Power on");
       
    }
 
    if(!Pass) TestResult = TM_FAIL;
    
    return TestResult;
}

void PMFaultRead(){
bool Pass = 1;
IntS test_id = 0;
double mVoltage = 0;

unsigned int byte0 = 0;
unsigned int byte1 = 0;
unsigned int faultBits = 0;
unsigned int ADCValue[12];

dutPowerEnable();
TIME.Wait(500e-3);

I2CDutWrite(PM_MUX_ADDRESS, PM_MUX_SELECT);
TIME.Wait(50e-3);
I2CDutWrite(PM_SLAVE_ID, PM_EXTENDED_PAGE_OFF);
TIME.Wait(50e-3);
I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_ON);
TIME.Wait(50e-3);
//I2CDutWrite(PM_SLAVE_ID, 0x97);
TIME.Wait(50e-3);

   for(int i = 0x03; i <= 0x0E; i++){

        I2CDutWrite(PM_SLAVE_ID, i);
        TIME.Wait(10e-3);

        byte0 = I2CByteRead(PM_SLAVE_ID);
        TIME.Wait(10e-3);

        byte1 = 0x00;

        ADCValue[i] = 0x000003ff & ((byte0 << 2) | (byte1 >> 6 ));        
    }
    
        I2CDutWrite(PM_SLAVE_ID, 0x01);
        TIME.Wait(10e-3);

        byte0 = I2CByteRead(PM_SLAVE_ID);
        TIME.Wait(10e-3);

        I2CDutWrite(PM_SLAVE_ID, 0x02);
        TIME.Wait(10e-3);

        byte1 = I2CByteRead(PM_SLAVE_ID);
        TIME.Wait(10e-3);
        
        faultBits = 0x00000fff & ((byte0) | (byte1 << 8 ));
        printf("fault = %X", faultBits);
    
    I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_OFF);
    TIME.Wait(10e-3);
    
    for(int i = 0; i < 12; i++){
    
        if (((faultBits >> i) & 0x1) == 0x0)
            continue;
    
        switch((int)PM_VOLTAGE_LEVEL[i]){
        case 15:
            mVoltage = ADCValue[i] * 5.46e-3 * 3;
            break;        
        case -5:
            mVoltage = 3.495*(ADCValue[i]*(5.46e-3)-2.356);
            break;
        case -15:
            mVoltage = 6*(ADCValue[i]*(2.73e-3)-2.75);
            break;
        default:
            mVoltage = ADCValue[i]*(5.46e-3);
            break;         
        }    
        
       Pass &= GenericDlog::DLog( test_id += 10, TR_NO_INT, TR_NO_INT, mVoltage, PM_EXPECT_LIMIT[i], PM_LOWER_LIMIT[i], PM_UPPER_LIMIT[i], DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, PM_TEST_NAME[i]);
    
    }
    
}
void PMFaultReset(){

unsigned int byte = 0;

dutPowerEnable();
TIME.Wait(500e-3);

I2CDutWrite(PM_MUX_ADDRESS, PM_MUX_SELECT);
TIME.Wait(50e-3);
I2CDutWrite(PM_SLAVE_ID, PM_EXTENDED_PAGE_OFF);
TIME.Wait(50e-3);
I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_ON);
TIME.Wait(50e-3);

    I2CDutWrite(PM_SLAVE_ID, 0x5d);
    TIME.Wait(10e-3);

    byte = I2CByteRead(PM_SLAVE_ID);
    TIME.Wait(10e-3);
    
    printf("%x\n", byte);
    
  //  I2CDutWrite(PM_SLAVE_ID, 0x5d, 0x02);
    TIME.Wait(30e-3);
    byte = UTL_SYSTEMDIAG::ReadRegister(0x2a8, SDU, SEG1, 0x003f0754);
    printf("%X\n", byte);

    I2CDutWrite(PM_SLAVE_ID, 0x5d);
    TIME.Wait(10e-3);

    byte = I2CByteRead(PM_SLAVE_ID);
    TIME.Wait(10e-3);
    
    printf("%x\n", byte);
    
    for(int i = 0x03; i <= 0x0E; i++){

        I2CDutWrite(PM_SLAVE_ID, i, 0xFF);
        TIME.Wait(10e-3);
                
    }
        I2CDutWrite(PM_SLAVE_ID, 0x00, 0xFF);
        TIME.Wait(20e-3);
        
        I2CDutWrite(PM_SLAVE_ID, 0x01, 0x00);
        TIME.Wait(20e-3);       

        I2CDutWrite(PM_SLAVE_ID, 0x02, 0x00);
        TIME.Wait(10e-3);
          
    I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_OFF);
    TIME.Wait(10e-3);
    

}
