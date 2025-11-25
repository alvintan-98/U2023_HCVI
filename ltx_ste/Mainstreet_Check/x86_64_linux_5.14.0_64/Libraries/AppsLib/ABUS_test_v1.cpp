#include "MainStreet_ck.h"

void closeABUSRelays(int abus); 
void openABUSRelays(int abus);

bool ABUS_ck(){

bool Pass = 1;
FloatM dmmResult =0;
StringS debugString = "";
FloatM voltageTested [4] = {-15, 3.6, 5, 15};
FloatM voltageTestedAbs [4] = {15, 3.6, 5, 15};
PinM myDMM = "DMM";

dutPowerEnable();
TIME.Wait(200e-3);
fingerPowerDisable();
TIME.Wait(20e-3);

for (int i = 1; i <= 4; i++){

    RunTime.Breakpoint("MSBP", "Test Start");
    
    closeABUSRelays(i);
    TIME.Wait(100e-3);
        RunTime.Breakpoint("MSBP", "Relays closed");    
      
    fingerPowerEnable();
    TIME.Wait(500e-3);
        RunTime.Breakpoint("MSBP", "Dut Power on"); 
    
    DMM.Initialize(myDMM);
    DMM.SetMeasureMode(myDMM, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(myDMM , 1);
    DMM.Measure(myDMM , 20, 103-3, dmmResult, 9999);
    
    
    
    printf("Expected voltage = ");
    voltageTested[i-1].Print();
    printf("Measure = ");
    dmmResult.Print();
    
    
    if ((dmmResult < (voltageTested[i-1]-((voltageTestedAbs[i-1])*0.1))) ||
        (dmmResult > (voltageTested[i-1]+((voltageTestedAbs[i-1])*0.1)))){
        printf("    FAIL!!!\n");
        Pass = 0;        
    }else{
        printf("    Pass\n");    
    }

        RunTime.Breakpoint("MSBP", "End of DMM Measurement");    
    
    fingerPowerDisable();
    TIME.Wait(100e-3);

        RunTime.Breakpoint("MSBP", "Dut Power off");    

    openABUSRelays(i);
    TIME.Wait(100e-3);

        RunTime.Breakpoint("MSBP", "Relays opened");    

    }
 return Pass;
}

void closeABUSRelays(int abus){


unsigned int sduData = 0;
unsigned int thctlAbusData = 0;
unsigned int thctlBPData = 0;
unsigned int thctlGlblData = 0;

    switch(abus){
        case 1:
            sduData = 0x3;
            thctlAbusData = 0xc;
            thctlBPData = 0xF00;
            thctlGlblData = 0x3;
            break;
        case 2:
            sduData = 0xc;
            thctlAbusData = 0x30;
            thctlBPData = 0xF00;
            thctlGlblData = 0xc03;
            break;
        case 3:
            sduData = 0x30;
            thctlAbusData = 0x300;
            thctlBPData = 0xF00;
            thctlGlblData = 0x3;
            break;
        case 4:
            sduData = 0xc0;
            thctlAbusData = 0xc00;
            thctlBPData = 0xF00;
            thctlGlblData = 0xc03;
            break;    
    }
    
    //close abus1 on sdu
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1, sduData);
    
    //close abus1 on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2, thctlAbusData);
         //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x40c, THCTL, SEG2, thctlBPData);
             //close low force cal relays to GND on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2, thctlGlblData); 


}

void openABUSRelays(int abus){

unsigned int sduData = 0;
unsigned int thctlAbusData = 0;
unsigned int thctlBPData = 0;
unsigned int thctlGlblData = 0;

    switch(abus){
        case 1:
            sduData = 0x2;
            thctlAbusData = 0x8;
            thctlBPData = 0xA00;
            thctlGlblData = 0x2;
            break;
        case 2:
            sduData = 0x8;
            thctlAbusData = 0x20;
            thctlBPData = 0xA00;
            thctlGlblData = 0x802;
            break;
        case 3:
            sduData = 0x20;
            thctlAbusData = 0x200;
            thctlBPData = 0xA00;
            thctlGlblData = 0x2;
            break;
        case 4:
            sduData = 0x80;
            thctlAbusData = 0x800;
            thctlBPData = 0xA00;
            thctlGlblData = 0x802;
            break;    
    }
    
    //close abus on sdu
    UTL_SYSTEMDIAG::WriteRegister(0x210, SDU, SEG1, sduData);
    
    //close abus on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x414, THCTL, SEG2, thctlAbusData);
         //close force cal relays on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x40c, THCTL, SEG2, thctlBPData);
             //close low force cal relays to GND on thctl
     UTL_SYSTEMDIAG::WriteRegister(0x410, THCTL, SEG2, thctlGlblData); 
}

