#include "MainStreet_ck.h"

int regcount = 0;
void onLoadVar(){
RunTime.RegisterBreakpoint("MSBP");

}

void dutPowerEnable(){
/*
    PinML pwrPins = "Slot0_P5V_1+Slot0_N5V_1+Slot0_R5V_1+Slot0_P12V_1+Slot0_P15V_1+Slot0_N15V_1";
    SYS.EnableDUTPower(pwrPins);

    
//////////////////////////////////////////////////////////////////////
 //Reset Power Monitor due to latching mode


   PinML pwrPins = "Slot0_P5V_1";
    SYS.EnableDUTPower(pwrPins);

    TIME.Wait(50e-3);

    pwrPins = "Slot0_P5V_1";
    SYS.DisableDUTPower(pwrPins);

///////////////////////////////////////////////////////////////////// 
 
*/ 
    PinML pwrPins;
    
    if(isDxV()) 
         pwrPins = "Slot0_P5V_1+Slot0_P15V_1+Slot0_N15V_1";
    else 
         pwrPins = "Slot0_P15V_1+Slot0_N15V_1+Slot0_P12V_1+Slot0_N5V_1+Slot0_R5V_1";
    
    SYS.EnableDUTPower(pwrPins);

    TIME.Wait(10e-3);

    pwrPins = "Slot0_P5V_1";
    SYS.EnableDUTPower(pwrPins);


}


void dutPowerDisable(){
  //  PinML pwrPins = "Slot0_P5V_1+Slot0_N5V_1+Slot0_R5V_1+Slot0_P12V_1+Slot0_P15V_1+Slot0_N15V_1";
  //  SYS.DisableDUTPower(pwrPins);


    PinML pwrPins = "Slot0_P5V_1";
    SYS.DisableDUTPower(pwrPins);

    if(isDxV()){
         PinML pwrPins = "Slot0_P5V_1+Slot0_P15V_1+Slot0_N15V_1";
         SYS.DisableDUTPower(pwrPins);
    }
    else{
         pwrPins = "Slot0_N5V_1+Slot0_R5V_1+Slot0_P12V_1+Slot0_P15V_1+Slot0_N15V_1";
         SYS.DisableDUTPower(pwrPins);

        //Reset Power Monitor due to latching mode

         TIME.Wait(50e-3);

         pwrPins = "Slot0_P5V_1";
         SYS.EnableDUTPower(pwrPins);

         TIME.Wait(50e-3);

         pwrPins = "Slot0_P5V_1";
         SYS.DisableDUTPower(pwrPins);

 //   pwrPins = "Slot0_N5V_1+Slot0_R5V_1+Slot0_P12V_1+Slot0_P15V_1+Slot0_N15V_1";
 //   SYS.DisableDUTPower(pwrPins);
    }


 

}

void fingerPowerEnable(){
I2CDutWrite(0x24, 0x7F);
TIME.Wait(10e-3);
}

void fingerPowerDisable(){
I2CDutWrite(0x24, 0x5F);
TIME.Wait(10e-3);
}

void FingerI2CSelect(int slot){
int test = 0;

unsigned int I2C_MUX0_ID = 0x70;
unsigned int I2C_MUX1_ID = 0x71;
unsigned int I2C_MUX2_ID = 0x72;
unsigned int I2C_SLOT_SELECT[8] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};     
     
     FingerI2CDeselectAll();
     TIME.Wait(10e-3);
     if(slot < 8){
         if(isDxV()) 
              I2CDutWrite(I2C_MUX0_ID, I2C_SLOT_SELECT[slot-1]);
         else 
              I2CDutWrite(I2C_MUX0_ID, I2C_SLOT_SELECT[slot]);  
     }else{
         if(slot < 16){
             I2CDutWrite(I2C_MUX1_ID, I2C_SLOT_SELECT[slot-8]);         
         }else{
             I2CDutWrite(I2C_MUX2_ID, I2C_SLOT_SELECT[slot-16]);         
         } 
     }    

}

void FingerI2CDeselectAll(){

unsigned int I2C_MUX0_ID = 0x70;
unsigned int I2C_MUX1_ID = 0x71;
unsigned int I2C_MUX2_ID = 0x72;

     I2CDutWrite(I2C_MUX0_ID, 0);  
     TIME.Wait(10e-3);
     I2CDutWrite(I2C_MUX1_ID, 0);
     TIME.Wait(10e-3);
     I2CDutWrite(I2C_MUX2_ID, 0);
     TIME.Wait(10e-3);
}

void I2CDutWrite(int slaveID,  int data){
    unsigned int writeData = 0;
    writeData = writeData | data;
    writeData = (writeData << 8) | (slaveID << 1)| 0x3d000000;

//clear all error and set up for write
    UTL_SYSTEMDIAG::WriteRegister(0x2a8, SDU, SEG1, 0x003f0754);
TIME.Wait(1e-3);
//Write to I2C device byte 0 address and byte 1 data
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData);
TIME.Wait(1e-3);

}

void I2CDutWrite(int slaveID,  int data0, int data1){

    unsigned int writeData0 = 0;
    unsigned int writeData1 = 0;
    
    writeData0 = writeData0 | data0;
    writeData0 = (writeData0 << 8) | (slaveID << 1)| 0x35000000;

//clear all error and set up for write
    UTL_SYSTEMDIAG::WriteRegister(0x2a8, SDU, SEG1, 0x003f0754);
    TIME.Wait(1e-3);
//Write to I2C device byte 0 address and byte 1 data
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData0);
    TIME.Wait(20e-3);

    writeData1 = writeData1 | data1;
    writeData1 = writeData1 | 0x0c000000;
    
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData1);
    TIME.Wait(1e-3);


}

int I2CDutRead(int slaveID){
unsigned int writeData = 0;
unsigned int readData=0;
unsigned int writeSetting= 0x3f07D4;
unsigned int readStatement= 0x2B000000;
    writeData = writeData | (slaveID << 1);
    writeData = writeData | 0x34000001;

UTL_SYSTEMDIAG::WriteRegister(0x2b0, SDU, SEG1, 0x0);
//clear all error and set up for write
    UTL_SYSTEMDIAG::WriteRegister(0x2a8, SDU, SEG1, writeSetting);
    TIME.Wait(1e-3);

//Write to I2C device byte 0 address 
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData);
    TIME.Wait(1e-3);

//read from I2C device 
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, readStatement);
TIME.Wait(1e-3);

//data from read back reg
    readData = UTL_SYSTEMDIAG::ReadRegister(0x2b0, SDU, SEG1, 0x101010);
    return readData;
}

int I2CByteRead(int slaveID){
unsigned int writeData = 0;
unsigned int readData=0;
unsigned int writeSetting= 0x3f07D4;
unsigned int readStatement= 0x28000000;
    writeData = writeData | (slaveID << 1);
    writeData = writeData | 0x34000001;

UTL_SYSTEMDIAG::WriteRegister(0x2b0, SDU, SEG1, 0x0);
//clear all error and set up for write
    UTL_SYSTEMDIAG::WriteRegister(0x2a8, SDU, SEG1, writeSetting);
    TIME.Wait(1e-3);

//Write to I2C device byte 0 address 
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData);
    TIME.Wait(1e-3);

//read from I2C device 
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, readStatement);
TIME.Wait(1e-3);

//data from read back reg
    readData = UTL_SYSTEMDIAG::ReadRegister(0x2b0, SDU, SEG1, 0x101010);
    return readData;
}


void forceVoltage (IntS THCTL, FloatS voltage, FloatS vrange) {
    
    UTL_SYSTEMDIAG::SetVoltageForceConfig(THCTL, voltage, vrange);
    UTL_SYSTEMDIAG::ForceVoltageDAC(THCTL,  voltage, vrange);

    /*
     * SetVoltageForceRelays() sets up the  Vsrc with local connections
     * including ground reference.
     */
   // UTL_SYSTEMDIAG::SetVoltageForceRelays(THCTL, true);
}

FloatS thctl_Vmsr(IntS THCTL, IntS Samples, BoolS debug) {
    int idx;
    double mValues, sum, max, min;
 
    for (min=12.0,max=-12.0,sum=0.0, idx=0;idx < Samples; idx++)
        {
        mValues = UTL_SYSTEMDIAG::MeasureVoltage(THCTL, 0.0);
        min = mValues < min?mValues:min;
        max = mValues > max?mValues:max;
        sum += mValues;
        if (debug) printf("  Sample %d\t%f\n", idx+1, mValues);
        }
        if (debug) {
            printf("===============================\n");
            printf("  Sample maximum = %f\n", max);
            printf("  Sample minimum = %f\n", min);
            printf("  Sample average = %f\n",sum/(double)Samples);
            printf("===============================\n\n");
            }

     return ((FloatS) (sum / (double)Samples) );
}

void PMreset(){
unsigned int const PM_MUX_ADDRESS = 0x72;
unsigned int const PM_MUX_SELECT = 0x40;
unsigned int const PM_SLAVE_ID = 0x50;
unsigned int const PM_EEPROM_OFF = 0x9B;
unsigned int const PM_REBOOT = 0X96;
unsigned int const PM_EXTENDED_PAGE_OFF = 0x99;

    I2CDutWrite(PM_MUX_ADDRESS, PM_MUX_SELECT);
    TIME.Wait(10e-3);
    I2CDutWrite(PM_SLAVE_ID, PM_EXTENDED_PAGE_OFF);
    TIME.Wait(10e-3);
    I2CDutWrite(PM_SLAVE_ID, PM_EEPROM_OFF);
    TIME.Wait(10e-3);
    I2CDutWrite(PM_SLAVE_ID, PM_REBOOT);
    TIME.Wait(10e-3);
}

bool isDxV(){
     StringS TestHeadType = SYS.GetTestHeadType();
     if(TestHeadType == "DxV") 
         return true;
     else
         return false;
}
