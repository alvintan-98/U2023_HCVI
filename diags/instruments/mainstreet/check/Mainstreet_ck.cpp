#include "Mainstreet_ck.h"
#include "include/UnisonDlog.h"

IntS FingerBoardTest(IntS StartSlot, IntS EndSlot){
bool Pass = 1;
StringS myString = "";
    
    printf("Start of test\n\n");
    if(isDxV()) EndSlot = 5;

    for (IntS slotNumber = StartSlot; slotNumber <= EndSlot; ++slotNumber){
    
        IO.Print(IO.Stdout, "Install test fingerboard into slot %d\n", slotNumber);
        IO.Print(IO.Stdout, "Continue? (y/n) > ");
	TIME.Wait(10e-3); 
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
            //IO.Print(IO.Stdout, "\nTest ended by user\n\n");
            DCV::GenericDlog::DLogAbortMessage(TR_NO_INT,TR_NO_INT,0, "Test ended by user", "Abort");
            break;
        }
        dutPowerDisable();        

    }
    FingerI2CDeselectAll();
   // dutPowerEnable();
    return Pass;
}
