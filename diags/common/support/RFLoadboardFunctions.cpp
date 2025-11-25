#include "RFCommonFunctions.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "common/support/RFMacrosFunctions.h"

using namespace std;

namespace RFFunctions
{

    RFAutoCalStatusS LBStatus = RF_AUTOCAL_NUM;
    
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) RFInitialize
    BoolS LoadboardOpen(BoolS openLB)
    {
        if(Trace) cout << "\nLoadBoardOpen( " << "openLB = " << openLB << " )" << endl;

        BoolS isSuccess = true;  
        PinM pin5V = "Slot0_P5V_1";
        PinM pin12V = "Slot0_P12V_1";
        PinM pin15V = "Slot0_P15V_1";
        PinM pin48V = "Slot0_P48V_1";
        PinML dutPins = pin5V + pin12V + pin15V + pin48V ;
        std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
        BoolS isDMDx = systemType.compare("PHX") == 0;
        TRACE_VAR(isDMDx)

        if( openLB && isDMDx)
        {
            //-----------------
            // Turn On LB Power
            //-----------------
            
            if( pin5V.Valid() || IS_SIM ) 
            {
                TRACE_COUT << "IF_TESTER SYS.EnableDUTPower(pin5V);" << endl;
                IF_TESTER SYS.EnableDUTPower(pin5V);
            }    
            else
            {
              cout << "Error: Slot0_P5V_1 not Valid." << endl;
              isSuccess = false;
            }
              
            if(  pin12V.Valid() || IS_SIM ) 
            {
         //       TRACE_COUT << "IF_TESTER SYS.EnableDUTPower(pin12V);" << endl;
         //       IF_TESTER SYS.EnableDUTPower(pin12V); 
            }
            else
            {
                cout << "Error: Slot0_P12V_1 not Valid." << endl;
                isSuccess = false;
            }
              
            if(  pin15V.Valid() || IS_SIM )  
            {
                TRACE_COUT << "IF_TESTER SYS.EnableDUTPower(pin15V);" << endl;
                IF_TESTER SYS.EnableDUTPower(pin15V);
            }
            else
            {
                cout << "Error: Slot0_P15V_1 not Valid." << endl;
                isSuccess = false;
            }
              
            if(  pin48V.Valid() || IS_SIM )
            {
                TRACE_COUT << "IF_TESTER SYS.EnableDUTPower(pin48V);" << endl;
                IF_TESTER SYS.EnableDUTPower(pin48V);
            }
            else
            {
                cout << "Error: Slot0_P48V_1 not Valid." << endl;
                isSuccess = false;
             }
             
            cout << "Waiting for LoadBoard Power up(10 seconds)....." << endl;
            IF_TESTER TIME.Wait(10.0);
        }
        else
        {
            //--------------
            // Turn Off Power
            //--------------
            
            TRACE_COUT << "IF_TESTER SYS.DisableDUTPower(" << dutPins << ");" << endl;
            IF_TESTER SYS.DisableDUTPower( dutPins);
        }

        //----------------------------
        // Open the Auto Cal Loadboard
        //----------------------------

        //RFAutoCalStatusS LBStatus = RF_AUTOCAL_OK;
        if( openLB )
        { 
            // open
            if( RFFunctions::LBStatus != RF_AUTOCAL_OK)
            {
                TRACE_COUT << "IF_TESTER LBStatus = RF.OpenAutoCalLoadBoard(" << openLB << ");" << endl;
                IF_TESTER LBStatus = RF.OpenAutoCalLoadBoard( openLB); 
                if(  LBStatus != RF_AUTOCAL_OK)
                    isSuccess = false;
            }          
        }
        else
        {
            // close
            TRACE_COUT << "IF_TESTER LBStatus = RF.OpenAutoCalLoadBoard(" << openLB << ");" << endl;
            IF_TESTER LBStatus = RF.OpenAutoCalLoadBoard( openLB);
            if(  LBStatus != RF_AUTOCAL_OK)
                isSuccess = false;
        }            

        TRACE_COUT <<  "return " << isSuccess << ";" << endl; 
        if(Trace) cout << "\nLoadBoardOpen(...) END" << endl;
        return isSuccess;
    } // LoadBoardOpen


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) RFInitialize
    // 2) LoadboardOpen

    // Prompt the user to install the TaskLoadBoardName, power it up and open it
    //GetTaskParameter( "TaskLoadboardName", TaskLoadboardName, 0);
    //CARDINAL_TRACE("CARDINALBase::InstallPowerOnAndOpenTaskLB(TaskLoadboardName)",  TaskLoadboardName)
    //TaskSetupPassed &= CARDINALBase::InstallPowerOnAndOpenTaskLB( TaskLoadboardName, UseAutoCalLoadboard, LoopOnSelectedPort&&(SelectedPort!=0));

    //-------------------
    // Manual Prompt APIs
    //-------------------

    //////////////////////////////////////////////////////////////////// 
    // void setLCDNumber (PinM, IntS) 
    // Takes i2cPin, and any number from 0 to 99
    // Sets the DMDx Autocal Loadboard LCD displays to the number given
    ///////////////////////////////////////////////////////////////////
    void manualLBSetLCDNumber (PinM i2cpin, IntS number)
    {

        UnsignedS ledDigitsSlave38[10] = 
        {
         0x02,//0, 0x02, 0000 0010
         0x3B,//1, 0x3B, 0011 1011
         0x05,//2, 0x05, 0000 0101
         0x11,//3, 0x11, 0001 0001
         0x38,//4, 0x38, 0011 1000
         0x50,//5, 0x50, 0101 0000
         0x40,//6, 0x40, 0100 0000
         0x1B,//7, 0x1B, 0001 1011
         0x00,//8, 0x00, 0000 0000
         0x10 //9, 0x10, 0001 0000
                       //hgfe dcba
        };

        //data for 0x18 is written serially so we need bit by bit
        UnsignedS ledDigitsSlave18[10][8] =
        {
        //{0,1, 1, 1, 1, 1, 0, 1},
        //{h,g, f, e, d, c, b, a}
        {0,1, 1, 1, 1, 1, 0, 1}, //0
        {0,1, 0, 0, 0, 1, 0, 0}, //1
        {0,1, 1, 1, 1, 0, 1, 0}, //2
        {0,1, 1, 0, 1, 1, 1, 0}, //3
        {0,1, 0, 0, 0, 1, 1, 1}, //4
        {0,0, 1, 0, 1, 1, 1, 1}, //5
        {0,0, 1, 1, 1, 1, 1, 1}, //6
        {0,1, 1, 0, 0, 1, 0, 0}, //7
        {0,1, 1, 1, 1, 1, 1, 1}, //8
        {0,1, 1, 0, 1, 1, 1, 1} //9
        };

        int num = (int)number;

        if (num < 0 || num > 99)
        {
            printf("Invalid Number, must be between 0 and 99");
            return;
        }
        int numLeft = 0;
        int numRight = 0;

        if (num < 10)
        {
            numRight = num;
        }
        else
        {
            numLeft = num / 10;
            numRight = num % 10;
        }

        SYSBusExtendedConfigInfoStruct Config;

        //right number
        Config.ClockFrequency = .4e9;
        Config.SlaveID = 0x38;
        Config.AddressLength = 0;
        SYS.ConfigDUTBus(i2cpin, Config);

        UnsignedS writeData = ledDigitsSlave38[numRight];

        SYS.WriteDUTBus(i2cpin, 0, writeData);


        //left number
        // 2nd LED, serial data
        // B     B     B   B           B   B    B    B
        // But  But   RST Out        Clk Data  CS   led  

        Config.ClockFrequency = .4e9;
        Config.SlaveID = 0x18;
        Config.AddressLength = 0;
        SYS.ConfigDUTBus(i2cpin, Config);

        UnsignedM currentData;
        UnsignedM expectedData = 0;
        SYS.ReadDUTBus(i2cpin, 0, currentData, expectedData);
        TIME.Wait(0.05);

        //save ledBit
        int ledBit = (currentData & 0x01) == 1? 1 : 0;
        //printf("led bit saved: %d", ledBit);
        //if numLeft is 0 (< 10), we don't write on the left LCD
        if (numLeft == 0)
        {
        //reset lcd display to blank
        SYS.WriteDUTBus(i2cpin, 0, currentData & 0xDF);
        return;
        }
        /////////////////////////////////////////

        for (int k = 0; k < 8; k++)
        {
        //take the single bit we are using from the table, and shift it to the data bit
        UnsignedS dataMask = ledDigitsSlave18[numLeft][k] << 2;


        //keeping the CS and Reset bit up, add the data bit above and PBR led status
        writeData = 0x28 | dataMask | ledBit;
        SYS.WriteDUTBus(i2cpin, 0, writeData);

        TIME.Wait(.0002);


        //0010 1010, clock up
        writeData = 0x2A | dataMask | ledBit;
        SYS.WriteDUTBus(i2cpin, 0, writeData);

        TIME.Wait(0.0002);

        //clock down, data bit is sent serially after this
        //0010 0100
        writeData = 0x24 | dataMask | ledBit;
        SYS.WriteDUTBus(i2cpin, 0, writeData);

        }

        writeData = 0x22 | ledBit; //CS up, finish data transfer
        SYS.WriteDUTBus(i2cpin, 0, writeData);
        TIME.Wait(.1);
    } // manualLBSetLCDNumber


    ////////////////////////////////////////////////////////////////////
    // void setPBR (PinM, BoolS) 
    // Takes i2cPin, and bool for on/off
    // Sets the DMDx Autocal Loadboard PBR led on or off
    ///////////////////////////////////////////////////////////////////
    void manualLBSetPBR (PinM i2cPin, BoolS on)
    {
        SYSBusExtendedConfigInfoStruct Config;

        Config.ClockFrequency = .4e9;
        Config.SlaveID = 0x18;
        Config.AddressLength = 0;
        SYS.ConfigDUTBus(i2cPin, Config);

        //read current i2c data
        UnsignedM currentData;
        UnsignedM expectedData = 0;
        SYS.ReadDUTBus(i2cPin, 0, currentData, expectedData);

        //change the last bit only On and Off to control the PBR light
        if (on)
        	currentData = currentData & 0xFE;
        else
        	currentData = currentData | 0x01;

        SYS.WriteDUTBus(i2cPin, 0, currentData);

        TIME.Wait(.1);
    } // manualLBSetPBR

    /////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////////
    // bool listenButton (PinM, IntS) 
    // Takes i2cPin, and IntS for timeout (about 100ms per unit, ex.when timeout = 10 = about 1sec)
    // Hangs the program waiting for a button press. Returns true if the button
    // is pressed, returns false if the timeout is reached. If no timeout or
    // timeout = -1 is specified, runs forever waiting for the button press
    //////////////////////////////////////////////////////////////////////////
    BoolS manualLBListenButton (PinM i2cPin, IntS timeout = -1)
    {

        UnsignedM buttonPressed;
        UnsignedM readData, origReadData;
        UnsignedM expectedData = 0;
        int timer;

        if (timeout > 0)
        timer = 0;
        else
        timer = -1;

        SYSBusExtendedConfigInfoStruct Config;

        Config.ClockFrequency = .4e9;
        Config.SlaveID = 0x18;
        Config.AddressLength = 0;
        SYS.ConfigDUTBus(i2cPin, Config);

        SYS.ReadDUTBus(i2cPin, 0, origReadData, expectedData);
        TIME.Wait(.05);

        //reset the button
        origReadData = origReadData & 0x3F;
        SYS.WriteDUTBus(i2cPin, 0, origReadData);
        TIME.Wait(.05);

        origReadData = origReadData | 0xC0;
        SYS.WriteDUTBus(i2cPin, 0, origReadData);

        SYS.ReadDUTBus(i2cPin, 0, origReadData, expectedData);

        while (timer <= timeout)
        {
        if (timer > -1)
        timer++;

        SYS.ReadDUTBus(i2cPin, 0, readData, expectedData);

        buttonPressed = ((readData & 0x80) >> 7) ^ 0x01;
        //printf("button pressed: ");
        //buttonPressed.Print();

        if (buttonPressed == 1)
        {
        return true;
        }


        TIME.Wait(.1);
        }
        return false;

    } // manualLBListenButton


} //namespace RFFunctions
