#include "MainStreet_ck.h"

bool TcalTest(IntS slotNumber){
BoolM PhaseReadback ;
BoolM simValue = true ;

BoolM lastBit = 0;
BoolM newBit = 0;
int edgeCount = 0;
bool Pass = 0;

selectTCAL(slotNumber.GetScalarValue());
TIME.Wait(10e-3);
selectRefClk(slotNumber.GetScalarValue());
TIME.Wait(10e-3); 

RunTime.Breakpoint("MSBP", "Relays closed");

for (FloatS i = 0; i < 2; i+=0.1){
dacSetVoltage(1, i);
TIME.Wait(1e-3);
RunTime.Breakpoint("MSBP", "Voltage Comparator Ref Voltage Set");

CBIT.ReadBooleanStatus("Slot0_CBIT_43", PhaseReadback, simValue);
IO.Print(IO.Stdout, "%f = %i\n", i, PhaseReadback);
}

printf("\nEdge cout = %i\n", edgeCount);

if(edgeCount > 400) {
    Pass = 1;
    printf ("Pass\n\n");
 }else{
    Pass = 0;
    printf("FAIL!!!!\n\n");
}

return Pass;
}

//dual free running clock test

/*bool TcalTest(IntS slotNumber){

BoolM PhaseReadback[1000] ;
BoolM simValue = true ;

BoolM lastBit = 0;
BoolM newBit = 0;
int edgeCount = 0;
bool Pass = 0;


selectTCAL(slotNumber.GetScalarValue());
TIME.Wait(10e-3);
selectRefClk(slotNumber.GetScalarValue());
TIME.Wait(10e-3); 

RunTime.Breakpoint("MSBP", "Relays closed");

//selectTCAL(1);
dacSetVoltage(1, 1.9);
RunTime.Breakpoint("MSBP", "Voltage Comparator Ref Voltage Set");

for(int i = 0; i < 1000; i++){
    CBIT.ReadBooleanStatus("Slot0_CBIT_43", PhaseReadback[i], simValue);
}

lastBit = PhaseReadback[0];
for(int i = 1; i < 1000; i++){
    newBit = PhaseReadback[i];
    if(newBit != lastBit) edgeCount++;
    lastBit =  newBit;
}

printf("\nEdge cout = %i\n", edgeCount);

if(edgeCount > 400) {
    Pass = 1;
    printf ("Pass\n\n");
 }else{
    Pass = 0;
    printf("FAIL!!!!\n\n");
}

return Pass;
}*/

/*int I2CDutInput(char slaveID){
unsigned int writeData = 0;
unsigned int readData=0;
    writeData = writeData | (slaveID << 1);
    writeData = writeData | 0x34000000;
    
 UTL_SYSTEMDIAG::WriteRegister(0x2b0, SDU, SEG1, 0x0);
//clear all error and set up for write
    UTL_SYSTEMDIAG::WriteRegister(0x2a8, SDU, SEG1, 0x3f0754);

//Write to I2C device byte 0 address and read back data
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, writeData);
    
    UTL_SYSTEMDIAG::WriteRegister(0x2ac, SDU, SEG1, 0x0b000000);

//data from read back reg
    readData = UTL_SYSTEMDIAG::ReadRegister(0x2b0, SDU, SEG1, 0x101010);
    return readData;
}*/

void selectRefClk(int fingerSlot){
    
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
        case 21:  //50MHz ref;
            I2CDutWrite(0x24, 0x75);
        }

}

void selectTCAL(int fingerSlot){
            CBIT.Open("Slot0_CBIT_23");
            CBIT.Open("Slot0_CBIT_25");

    switch(fingerSlot){
        case 0:
            CBIT.Open("Slot0_CBIT_1");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 1:
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 2:
            CBIT.Close("Slot0_CBIT_1");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 3:
            CBIT.Close("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 4:
            CBIT.Close("Slot0_CBIT_1");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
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
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 9:
            CBIT.Open("Slot0_CBIT_7");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 10:
            CBIT.Close("Slot0_CBIT_5");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 11:
            CBIT.Close("Slot0_CBIT_7");
            CBIT.Close("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 12:
            CBIT.Close("Slot0_CBIT_5");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
         case 13:
            CBIT.Close("Slot0_CBIT_7");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 14:
            CBIT.Open("Slot0_CBIT_5");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Close("Slot0_CBIT_17");
            CBIT.Close("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            break;
        case 15:
            CBIT.Open("Slot0_CBIT_7");
            CBIT.Open("Slot0_CBIT_11");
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
            CBIT.Open("Slot0_CBIT_3");
            CBIT.Open("Slot0_CBIT_11");
            CBIT.Open("Slot0_CBIT_17");
            CBIT.Open("Slot0_CBIT_19");
            CBIT.Open("Slot0_CBIT_21");
            CBIT.Open("Slot0_CBIT_23");
            CBIT.Close("Slot0_CBIT_25");
            break;
        case 21: //JT_in input
            CBIT.Close("Slot0_CBIT_23");
            CBIT.Open("Slot0_CBIT_25");
            break;
    }

}
