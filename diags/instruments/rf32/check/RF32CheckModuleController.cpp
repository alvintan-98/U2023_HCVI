// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckModuleController.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckModuleController.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "UDSDiagSupport.h"
#include "DcvDlogControl.h"
#include "libdiags/DcvUtils/DcvRelayCounterUtil.h"
using namespace LTXC;
using namespace DCV;
using namespace Core;
using namespace DcvRlyCntUtil;

void RF32CheckModuleController::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "ModuleControllerEnableAllTests", "TRUE=Enable, FALSE=Allow Selected Sub-tests.", BoolS(true));
    AddCharParameter( "ModuleControllerEnableSCBBusTest", "TRUE=Enable SCB Address and Data Bus Test.", BoolS(false));
    AddCharParameter( "ModuleControllerEnableSerialBusTest", "TRUE=Enable FPGA to CPLD Serial Bus Test.", BoolS(false));
    AddCharParameter( "ModuleControllerSerialBusTestNumCycles", "Number of Test Cycles, Min = 1, Max = 1000000.", UnsignedS(100));
    AddCharParameter( "ModuleControllerEnableMonitorsTest", "TRUE=Enable Temp and Voltage Monitors Test.", BoolS(false));
    AddCharParameter( "ModuleControllerEnableSwitchCount", "TRUE=Enable Relay Switch Count Check.", BoolS(true));
    AddCharParameter( "ModuleControllerEnableSwitchCountReset", "TRUE=Enable Resetting Relay Switch Counts.", BoolS(false));
    AddCharParameter( "FilesDirectoryPath", "Path to Save Switch counts.",  StringS("/tmp/"));                                                                                    
    AddCharParameter( "BrickNumber", "Brick Number.", IntS(1));
}

void RF32CheckModuleController::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

}

void RF32CheckModuleController::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Basic task attributes
    if( DCVTrace )
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    GetCharParameters();   

    CheckFPGA();
    if( ModuleControllerEnableAllTests || ModuleControllerEnableMonitorsTest )   
        CheckMonitors();

    if( ModuleControllerEnableAllTests || ModuleControllerEnableRelayCount)
       CheckRelayCount();

    if(ModuleControllerEnableRelayReset)
    {
        ResetRelayCount(); 
        CheckRelayCount();   //Run the Relay count check after restting the counts
    }
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckModuleController::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RF32CheckModuleController::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input regValues for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32CheckModuleController::CheckFPGA() 
{

    //UTL_RFDIAG      RFDIAG;
    UnsignedS       FPGA_Revision;
    UnsignedS       test_val;
    int             testID = 1000;             
    UnsignedS       regValue;          
    UnsignedS       expected;        
    UnsignedS       loLimit;         
    UnsignedS       hiLimit;         
    StringS         expectedString;        
    StringS         loLimitString;         
    StringS         hiLimitString;         
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_INT; 
    StringS         commentString = "DLOGCOMMENT";
    StringS         limitsNameString = "";
    StringS         readString = "";
    int             testCycleNum;
    int             numTestCycles = (int)ModuleControllerSerialBusTestNumCycles;
    PinM            rfPin;

    StringS muxNameStringArray[3] = {
        "MuxA",
        "MuxB",
        "LO Mux",
    };

    struct SerialBusTest
    {
        StringS         name;
        unsigned short  pattern[2];
        StringS         limitsNameStringArray[2];
    }
    SerialBusTest[2] =
    {
        { "Serial Bus Data Boundary",       { 0x8001,   0x7FFE},   { "RF32CheckModuleController_DataBoundaryPattern1",    "RF32CheckModuleController_DataBoundaryPattern2"}},
        { "Serial Bus Data Cross Couple",   { 0xF7EF,   0x0810},   { "RF32CheckModuleController_DataCrossCouplePattern1", "RF32CheckModuleController_DataCrossCouplePattern2"}},
    };

    unsigned testRegister[] = { 0x020, 0x051, 0x052, 0x054, 0x058, 0x100, 0x120, 0x140, 0x180};


    int numBricks = RFDIAG.GetNumBricks();


    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        pDatalogger->DLogTestTitle( "RF32CheckModuleController_BoardIdentification" );

        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);
        testID = BrickNum*10000;
        UnsignedS testerBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)BrickNum );

        //FPGA Revision
        regValue = FPGA_Revision = RFDIAG.GetFPGARevision(BrickNum);
        GetTaskLimits("RF32CheckModuleController_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
        IO.Print(commentString, "FPGA Revision %u, Brick%i ", regValue, (UnsignedS)BrickNum );
        TaskPass &= pDatalogger->DLog( testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );


        if( ModuleControllerEnableAllTests || ModuleControllerEnableSCBBusTest )
        {
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // SCB data bus test, brick module
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle( "RF32CheckModuleController_SCBBus_DataBus" );

            testID = BrickNum*10000;
            for( unsigned short dataPattern = 1; dataPattern != 0; dataPattern <<= 1 )
            {
                test_val = dataPattern;
                RFDIAG.WriteRegister( BrickNum, testRegister[0], test_val);
                regValue = RFDIAG.ReadRegister( BrickNum, testRegister[0]);
                IO.Print(limitsNameString, "RF32CheckModuleController_SCBBus_Data%u", test_val );
                GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                IO.Print(commentString, "SCB Data Bus Test, Pattern = %4x, Brick%i ", test_val, (UnsignedS)BrickNum );
                TaskPass &= pDatalogger->DLog( testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

                // Check each time through the loop to determine if the user has pressed Reset
                if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
            } // for dataPattern

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // SCB address bus test, brick module
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            pDatalogger->DLogTestTitle( "RF32CheckModuleController_SCBBus_AddressBus" );

            testID = BrickNum*10000;
            // write unique data patern to test registers
            for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister)/sizeof(unsigned) ; addressIndex++ )
            {
                test_val = addressIndex + 1;
                RFDIAG.WriteRegister( BrickNum, testRegister[addressIndex], test_val);
                // Check each time through the loop to determine if the user has pressed Reset
                if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
            } // for addressIndex

            // read back unique data patern from test registers
            for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister)/sizeof(unsigned) ; addressIndex++ )
            {
                test_val = addressIndex + 1;
                regValue = RFDIAG.ReadRegister( BrickNum, testRegister[addressIndex]);
                IO.Print(limitsNameString, "RF32CheckModuleController_SCBBus_Address%u", test_val );
                GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                IO.Print(commentString, "SCB Address Bus Test, Register Address = %4x, Pattern = %4x, Brick%i ", (UnsignedS)testRegister[addressIndex], (UnsignedS)test_val, (UnsignedS)BrickNum );
                TaskPass &= pDatalogger->DLog( testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

                // Check each time through the loop to determine if the user has pressed Reset
                if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
            } // for dataPattern
        } // if( ModuleControllerEnableAllTests || ModuleControllerEnableSCBBusTest )

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Serial bus communications tests
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        if( ModuleControllerEnableAllTests || ModuleControllerEnableSerialBusTest )
        {
            for( RFD_SERIAL_BUS_TEST sbTestIndex = RFD_SERIAL_BUS_TEST_DATA_BOUNDARY; sbTestIndex < RFD_SERIAL_BUS_TEST_NUM; sbTestIndex = RFD_SERIAL_BUS_TEST(sbTestIndex + 1) )
            {
                pDatalogger->DLogTestTitle( (sbTestIndex==RFD_SERIAL_BUS_TEST_DATA_BOUNDARY ? "RF32CheckModuleController_FPGAtoCPLD_DataBoundary":"RF32CheckModuleController_FPGAtoCPLD_CrossCoupling") );

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Serial communications test to mux modules
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                for( int muxModuleNum = 1; muxModuleNum <= 3 ; muxModuleNum++ )
                {
                    testID = BrickNum*10000 + muxModuleNum*1000;

                    for( int patternIndex = 0; patternIndex < sizeof(SerialBusTest[sbTestIndex].pattern)/sizeof(unsigned short); patternIndex++ )
                    {
                        test_val = SerialBusTest[sbTestIndex].pattern[patternIndex];
                        for( testCycleNum = 1; testCycleNum <= numTestCycles; testCycleNum++ )
                        {
                            RFDIAG.WriteMuxTestRegister (BrickNum, muxModuleNum, test_val);
                            regValue = RFDIAG.ReadMuxTestRegister (BrickNum, muxModuleNum);
                            if( regValue!= test_val ) break;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                        }
                        //expected = test_val;        
                        //loLimit = test_val;         
                        //hiLimit = test_val;         
                        GetTaskLimits(SerialBusTest[sbTestIndex].limitsNameStringArray[patternIndex], expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                        IO.Print(commentString, "%s, Pattern = %4x, Test Cycles = %i, Brick%i, %s, ", SerialBusTest[sbTestIndex].name, (UnsignedS)test_val, (UnsignedS)(testCycleNum-1), (UnsignedS)BrickNum, muxNameStringArray[muxModuleNum-1] );
                        TaskPass &= pDatalogger->DLog( ++testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                    } // for patternIndex
                    // Check each time through the loop to determine if the user has pressed Reset
                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                } // For muxModuleNum

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Serial communications test to port modules
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                for( int portModuleNum = 1; portModuleNum <= 4 ; portModuleNum++ )
                {
                    testID = BrickNum*10000 + portModuleNum*100;
                    for( int patternIndex = 0; patternIndex < sizeof(SerialBusTest[sbTestIndex].pattern)/sizeof(unsigned short); patternIndex++ )
                    {
                        test_val = SerialBusTest[sbTestIndex].pattern[patternIndex];
                        for( testCycleNum = 1; testCycleNum <= numTestCycles; testCycleNum++ )
                        {
                            RFDIAG.WritePortTestRegister (BrickNum, portModuleNum, test_val);
                            regValue = RFDIAG.ReadPortTestRegister (BrickNum, portModuleNum);
                            if( regValue!= test_val ) break;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                        }
                        //expected = test_val;        
                        //loLimit = test_val;         
                        //hiLimit = test_val;         
                        GetTaskLimits(SerialBusTest[sbTestIndex].limitsNameStringArray[patternIndex], expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                        IO.Print(commentString, "%s, Pattern = %4x, Test Cycles = %i, Brick%i, PortModule%i, ", SerialBusTest[sbTestIndex].name, (UnsignedS)test_val, (UnsignedS)(testCycleNum-1), (UnsignedS)BrickNum, (UnsignedS)portModuleNum );
                        TaskPass &= pDatalogger->DLog( ++testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                    } // for patternIndex

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
                } // For portModuleNum

                // Check each time through the loop to determine if the user has pressed Reset
                if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
            } // for sbTestIndex
        } // if( ModuleControllerEnableAllTests || ModuleControllerEnableSerialBusTest )

        // Check each time through the loop to determine if the user has pressed Reset
        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
    } // For BrickNum

} // RF32CheckModuleController::CheckFPGA()



void RF32CheckModuleController::CheckMonitors() 
{

    //UTL_RFDIAG      RFDIAG;
    int             testID = 2000;             
    FloatS          regValue;          
    FloatS          expected;        
    FloatS          loLimit;         
    FloatS          hiLimit;         
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    StringS         commentString = "DLOGCOMMENT";           
    int             numDigits = 3;
    PinM            rfPin;

    int numBricks = RFDIAG.GetNumBricks();

    struct monitors
    {
        StringS   name;
        DLOG_UNIT_ENUM  baseUnit; 
    }
    monitors [] =
    {
        { "RF_BRICK_P3_3V",         DLOG_UNIT_VOLT},
        { "RF_BRICK_P2_5V_FPGA",    DLOG_UNIT_VOLT},
        { "RF_BRICK_P1_2V_FPGA",    DLOG_UNIT_VOLT},
        { "RF_BRICK_P10V_GALI",     DLOG_UNIT_AMP},
    };


    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        // TODO: Phoenix system driver has not been implemented for the DS1621 Digital Thermometer that uses I2C communications.  This test will be disabled until the driver is written.
        // pDatalogger->DLogTestTitle( "RF32CheckModuleController_BoardTemperatureMonitor" );
        // 
        // testID = 10000*BrickNum;
        // UnsignedS testerBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)BrickNum );
        // 
        // regValue = SYSTEMDIAG.ReadTemperature( testerBusSlot );
        // GetTaskLimits ("RF_BRICK_TEMP", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
        // IO.Print(commentString, "RF_BRICK_Temperature, Brick%i ", (UnsignedS)BrickNum );
        // TaskPass &= pDatalogger->DLog( testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, DLOG_UNIT_DEGREE, commentString, numDigits );

        pDatalogger->DLogTestTitle( "RF32CheckModuleController_PowerSupplyMonitors" );

        for( int monitorIndex = 0; monitorIndex < sizeof(monitors)/sizeof(monitors[0]); ++monitorIndex )
        {
            testID = 1000*BrickNum + 10*monitorIndex;
            //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
            regValue = RFDIAG.ReadBrickMonitor (BrickNum, (RF_BRICK_MONITOR)monitorIndex);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            GetTaskLimits (monitors[monitorIndex].name, expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "%s, Brick%i ", monitors[monitorIndex].name, (UnsignedS)BrickNum );
            DcvDlogControl::SetStdfEnable(false);
            TaskPass &= pDatalogger->DLog( testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits );
            DcvDlogControl::SetStdfEnable(true);
            TaskPass &= pDatalogger->DLog( testID, rfPin, regValue, expected, loLimit-0.1, hiLimit+0.1, displayScaling, monitors[monitorIndex].baseUnit, commentString, numDigits );
        } // end for monitors
    } // for brick

} // RF32CheckModuleController::CheckMonitors()









void RF32CheckModuleController::GetCharParameters()
{
    // ModuleControllerEnableAllTests
    ModuleControllerEnableAllTests = true;
    if( !GetCharParameter ("ModuleControllerEnableAllTests", ModuleControllerEnableAllTests) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableAllTests not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "MODULE_CONTROLLER_RF_ENABLE_ALL_TESTS"; ModuleControllerEnableAllTests = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableAllTests = " << ModuleControllerEnableAllTests <<  endl;

    // ModuleControllerEnableSCBBusTest
    ModuleControllerEnableSCBBusTest =false;
    if( !GetCharParameter ("ModuleControllerEnableSCBBusTest", ModuleControllerEnableSCBBusTest) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableSCBBusTest not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "MODULE_CONTROLLER_RF_ENABLE_SCB_BUS_TEST"; ModuleControllerEnableSCBBusTest = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableSCBBusTest = " << ModuleControllerEnableSCBBusTest <<  endl;

    // ModuleControllerEnableSerialBusTest
    ModuleControllerEnableSerialBusTest = false;
    if( !GetCharParameter ("ModuleControllerEnableSerialBusTest", ModuleControllerEnableSerialBusTest) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableSerialBusTest not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "MODULE_CONTROLLER_RF_ENABLE_SERIAL_BUS_TEST"; ModuleControllerEnableSerialBusTest = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableSerialBusTest = " << ModuleControllerEnableSerialBusTest <<  endl;

    // ModuleControllerSerialBusTestNumCycles
    ModuleControllerSerialBusTestNumCycles = 100;
    if( !GetCharParameter ("ModuleControllerSerialBusTestNumCycles", ModuleControllerSerialBusTestNumCycles) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerSerialBusTestNumCycles not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "MODULE_CONTROLLER_RF_SERIAL_BUS_TEST_NUM_CYCLES"; ModuleControllerSerialBusTestNumCycles = GetInt_OpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( ModuleControllerSerialBusTestNumCycles<1 || ModuleControllerSerialBusTestNumCycles>1000000 ) ModuleControllerSerialBusTestNumCycles = 100;
    if( TaskTrace ) cout << "ModuleControllerSerialBusTestNumCycles = " << ModuleControllerSerialBusTestNumCycles <<  endl;

    // ModuleControllerEnableMonitorsTest
    ModuleControllerEnableMonitorsTest = false;
    if( !GetCharParameter ("ModuleControllerEnableMonitorsTest", ModuleControllerEnableMonitorsTest) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableMonitorsTest not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "MODULE_CONTROLLER_RF_ENABLE_MONITORS_TEST"; ModuleControllerEnableMonitorsTest = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableMonitorsTest = " << ModuleControllerEnableMonitorsTest <<  endl;




    // ModuleControllerEnableRelayReset
    ModuleControllerEnableRelayReset = false;
    if( !GetCharParameter ("ModuleControllerEnableSwitchCountReset", ModuleControllerEnableRelayReset) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableSwitchCountReset not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "Module_Controller_Enable_Switch_Count_Reset"; ModuleControllerEnableRelayReset = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableSwitchCountReset = " << ModuleControllerEnableRelayReset <<  endl;



    // ModuleControllerEnableRelayCount
    ModuleControllerEnableRelayCount = false;
    if( !GetCharParameter ("ModuleControllerEnableSwitchCount", ModuleControllerEnableRelayCount) )
    {
        cout<<"Internal Error: Characaterization Parameter ModuleControllerEnableSwitchCount not found" << endl;
    }
    if( UseOpToolOpVars )
    {
        OpVarName = "Module_Controller_Enable_Switch_Count"; 
        ModuleControllerEnableRelayCount = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "ModuleControllerEnableSwitchCount = " << ModuleControllerEnableRelayCount <<  endl;

} // GetCharParameters()



// ************************************************************************************
// ********************       Relay Count Functions      ******************************
// ************************************************************************************
struct relayDataMSB 
{
 string relayName;
 string ctrlName;
 unsigned reg;
 unsigned ctrlBit;
 unsigned wrEnableBit;
 unsigned eePromIndex;
};

const int MSB_NUM_RELAYS = 16;
relayDataMSB msbRelayData[MSB_NUM_RELAYS] =  
//0x030  
{//Relay,   Ctrl name,    register, Bit, WrEnablebit,  eepromIndex
{ "K1",  "ANA_MOD_B",       0x030,  12,     13,          0},
{ "K2",  "SYS_COAX_1",      0x030,   6,      7,          1},
{ "K3",  "ANA_MOD_A",       0x030,  14,     15,          2},
{ "K4",  "USER_COAX2",      0x030,   8,      9,          3},
{ "K5",  "USER_COAX1",      0x030,  10,     11,          4},
{ "K6",  "SYS_COAX2",       0x030,   4,      5,          5},
{ "K7",  "SYS_COAX4",       0x030,   0,      1,          6},
{ "K8",  "SYS_COAX3",       0x030,   2,      3,          7},
//0x034
{ "K9",  "GALI1",           0x034,  12,     15,          8},
{ "K10", "OPAMP1",          0x034,  13,     15,          9},
{ "K11", "GALI2",           0x034,   8,     11,         10},        
{ "K12", "OPAMP2",          0x034,   9,     11,         11},
{ "K13", "GALI3",           0x034,   4,      7,         12},
{ "K14", "OPAMP3",          0x034,   5,      7,         13},
{ "K15", "GALI4",           0x034,   0,      3,         14},
{ "K16", "OPAMP4",          0x034,   1,      3,         15}};


void RF32CheckModuleController::CheckRelayCount()
{
    pDatalogger->DLogTestTitle( "RF32CheckModuleController_RelayCount" );
    for (int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum )
    {
        UnsignedS1D relayCounts(MSB_NUM_RELAYS, 0);
        RFDIAG.GetRelayCount(RF_BRICK(brickNum), relayCounts);   //Get all relay switch Counts
        for (int relayIndex = 0; relayIndex < MSB_NUM_RELAYS; ++relayIndex)
        {
            int testID = 300000 + relayIndex;
            UnsignedS slot = RFDIAG.GetBrickSlot( RF_BRICK(brickNum) );
            StringS commentString;
            IO.Print(commentString, "Brick%i, %s, %s.", (IntS)brickNum,  StringS(msbRelayData[relayIndex].ctrlName.c_str()), StringS(msbRelayData[relayIndex].relayName.c_str()));
            TaskPass &= GenericDlog::DLog(testID, slot, 0, relayCounts[relayIndex], TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, commentString);
        }//for relayIndex
    }//for brickNum
}//CheckRelayCount()


// Reset the relay counts
void RF32CheckModuleController::ResetRelayCount()
{
    pDatalogger->DLogTestTitle("RF32MSB Relay Count Reset.");
    int brickNum;
    DiagSupportLib::GetCharParameter("BrickNumber", brickNum);

    UnsignedS slot = RFDIAG.GetBrickSlot( RF_BRICK(brickNum) );
    if (brickNum > RFDIAG.GetNumBricks())
    {
        pDatalogger->DLogFailMessage(int(slot), TR_NO_INT, 0, "Aborting, Invalid Brick Number", CONV.IntToString(brickNum));
        return;
    }

    UnsignedS1D relayCounts(MSB_NUM_RELAYS, 99);  //TODO MC Dummy Value for relay count
    RFDIAG.GetRelayCount(RF_BRICK(brickNum), relayCounts);   //TODO MC Get all relay switch Counts
    vector <RelayInfo> inputFileData;

    for ( int index =0;  index < MSB_NUM_RELAYS; ++index)
    {
        RelayInfo relayInfo = {.name = msbRelayData[index].relayName, .count = relayCounts[msbRelayData[index].eePromIndex]};
        inputFileData.push_back(relayInfo);
    }

    const char *filesDirectoryPathStr;
    DiagSupportLib::GetCharParameter("FilesDirectoryPath", filesDirectoryPathStr);
    std::string filesDirectoryPath = std::string(filesDirectoryPathStr);
    std::string inputFileTitle, inputFileName, outputFileName;
    getInputFileNameTitle(int(slot), inputFileName, inputFileTitle);
    outputFileName = filesDirectoryPath + "Output_" + inputFileName;
    inputFileName = filesDirectoryPath + "Input_" + inputFileName;
    
    if (createInputFile(inputFileName, inputFileTitle, inputFileData))
    {
        pDatalogger->DLogFailMessage(int(slot), TR_NO_INT, 0, "A problem occured reading instrument relay data input file: ", inputFileName.c_str());
        return;
    }

    launchRelayCountGUI(inputFileName, outputFileName);

    std::vector<RelayInfo> outputFileData;
    if (readOutputFile(outputFileName, outputFileData))
    {
        pDatalogger->DLogTestMessage(0, "No relay selected to be reset. Window exited");
    }
    else //Some relays need resetting
    {
        for (auto it = outputFileData.begin(); it != outputFileData.end(); ++it) 
            for (int index = 0; index < MSB_NUM_RELAYS; ++index)
                if(it->name == msbRelayData[index].relayName)
                    relayCounts[msbRelayData[index].eePromIndex] = 0;

        RFDIAG.SetRelayCount(RF_BRICK(brickNum), relayCounts);
    }//else reset
} //ResetRelayCount


UDSTASK_CLASS(RF32CheckModuleController)


