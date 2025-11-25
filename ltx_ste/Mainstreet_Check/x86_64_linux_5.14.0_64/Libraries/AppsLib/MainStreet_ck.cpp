
#include "MainStreet_ck.h"

void datalogInput(){ 
StringS  myString = "";

IO.Flush(IO.Stdout);
IO.Flush(IO.Stdin);


int testint = 0;
//cout << "well, cout works" << endl;
IO.Scan(IO.Stdin, "%s", myString);
//cout << endl << myString << endl;
//cout << CONV.StringToInt(myString) + 5 << endl;

}

IntS FingerBoardTest(IntS StartSlot, IntS EndSlot){
bool Pass = 1;
StringS myString = "";
    
    printf("Start of test\n\n");
    if(isDxV()) EndSlot = 5;

    for (IntS slotNumber = StartSlot; slotNumber <= EndSlot; ++slotNumber){
    
        IO.Print(IO.Stdout, "Install test fingerboard into slot %d\n", slotNumber);
        IO.Print(IO.Stdout, "Continue? (y/n) > ");
        IO.Scan(IO.Stdin, "%s", myString);
        
        if(myString == "y" || myString == "Y"){
            dutPowerEnable();
            TIME.Wait(300e-3);            
            
            FingerI2CSelect(slotNumber);
            TIME.Wait(50e-3);  
            
            FingerI2CTest(slotNumber);                        
            Pass = Pass & ABUS_ck();
            Pass = Pass & TcalTest(slotNumber);            
            FingerPowerTest(slotNumber);
            
            
        }else{
            IO.Print(IO.Stdout, "\nTest ended by user\n\n");
            break;
        }
        dutPowerDisable();        

    }
    FingerI2CDeselectAll();
   // dutPowerEnable();
    return Pass;
}
