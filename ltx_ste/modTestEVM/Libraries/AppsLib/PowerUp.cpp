#include <UnisonDiag.h>

//#include "RF32.h"

static BoolS  PowerOn = false;

void powerUp(BoolS ForcePowerUp, IntS waitTime)
{
        if(!PowerOn  || ForcePowerUp)
        {
                RFDIAG.SetIFMatrix	(4,1,1,0,1);     //Power for +11.5V, +5V, & -7.5V
                RFDIAG.SetIFMatrix	(4,2,2,0,1);    // 
                RFDIAG.SetIFMatrix	(4,3,3,0,1);   //
                TIME.Wait(1sec);
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                UnsignedS BrickNum = RFDIAG.ProbeTestModule ();  // Is module present?
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
                
                cout << "Enabling DUT Power -- Wait "+ waitTime + "  second(s) for PA Bias", cout << endl;

                TIME.Wait(waitTime);
                
                if (BrickNum != 0)
                        {
                        
                        cout << "DUT Power turned ON ", cout << endl;
                        PowerOn = true;
                        }
                
                else {
                        RFDIAG.DisconnectIFMatrixOutput (4, 1);   //Power Down MSB Fixture
                        RFDIAG.DisconnectIFMatrixOutput (4, 2);
                        RFDIAG.DisconnectIFMatrixOutput (4, 3); 
                        cout << "DUT Power turned OFF ( from powerUp function)", cout << endl;
                        }
         }
         else
         {
                       cout << "DUT Power Already ON", cout << endl;
         }
 return;              
}



void powerDown()
{

            RFDIAG.DisconnectIFMatrixOutput (4, 1);   //Power Down MSB Fixture
            RFDIAG.DisconnectIFMatrixOutput (4, 2);
            RFDIAG.DisconnectIFMatrixOutput (4, 3);  
            PowerOn = false;

            cout << "DUT Power turned OFF", cout << endl;
                        
            TIME.Wait(100msec);  
                
                
        
 return ;              
}

