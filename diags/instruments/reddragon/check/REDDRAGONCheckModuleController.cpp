// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCheckModuleController.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCheckModuleController.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "SYSTEMDiag.h"                   // for SYSTEMDIAG
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DiagCommonSupport.h"            // for mathConstants
#include "DcvDlogControl.h"

using namespace DCV;

void REDDRAGONCheckModuleController::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("ModuleControllerEnableAllTests", "TRUE=Enable, FALSE=Allow Selected Sub-tests.", BoolS(true));
    AddCharParameter("ModuleControllerEnableSCBBusTest", "TRUE=Enable SCB Address and Data Bus Test.", BoolS(false));
    AddCharParameter("ModuleControllerEnableSerialBusTest", "TRUE=Enable FPGA to CPLD Serial Bus Test.", BoolS(false));
    AddCharParameter("ModuleControllerSerialBusTestNumCycles", "Number of Test Cycles, Min = 1, Max = 1000000.", UnsignedS(100));
}

void REDDRAGONCheckModuleController::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckModuleController::TaskSetup", "EXIT");
        return;
    }

}

void REDDRAGONCheckModuleController::DCVTaskExecute() // Used to execute a Task
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckModuleController::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Basic task attributes
    if(DCVTrace)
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
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckModuleController::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void REDDRAGONCheckModuleController::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input regValues for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONCheckModuleController::CheckFPGA()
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
    PinML	        reddragonPins("ALL_RED_DRAGON"); // All pins from adapter board. 

    struct SerialBusTest
    {
        StringS         name;
        unsigned short  pattern[2];
        StringS         limitsNameString[2];
    }
    SerialBusTest[2] =
    {
        { "Serial Bus Data Boundary",       { 0x8001,   0x7FFE },   { "REDDRAGONCheckModuleController_DataBoundaryPattern1",    "REDDRAGONCheckModuleController_DataBoundaryPattern2" } },
        { "Serial Bus Data Cross Couple",   { 0xF7EF,   0x0810 },   { "REDDRAGONCheckModuleController_DataCrossCouplePattern1", "REDDRAGONCheckModuleController_DataCrossCouplePattern2" } },
    };

//    unsigned testRegister[] = { 0x020, 0x051, 0x052, 0x054, 0x058, 0x120, 0x140, 0x180 };
    unsigned testRegister[] = { 0x020, 0x051, 0x120, 0x140, 0x160, 0x180, 0x1A0, 0x1C0 };


    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        pDatalogger->DLogTestTitle("REDDRAGONCheckModuleController_BoardIdentification");

        
        rfPin = GetFirstPinForBrick(brickNum);

        testID = brickNum * 10000;

        //FPGA Revision
        regValue = FPGA_Revision = RFDIAG.GetFPGARevision(brickNum);
        GetTaskLimits("REDDRAGONCheckModuleController_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
        if(using_sim) regValue = expected;
        IO.Print(commentString, "FPGA Revision %u, Brick%i ", regValue, (UnsignedS)brickNum);
        TaskPass &= pDatalogger->DLog(testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);


        if(ModuleControllerEnableAllTests || ModuleControllerEnableSCBBusTest)
        {
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // SCB data bus test, brick module
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle("REDDRAGONCheckModuleController_SCBBus_DataBus");

            testID = brickNum * 10000;
            for( unsigned short dataPattern = 1; dataPattern != 0; dataPattern <<= 1 )
            {
                test_val = dataPattern;
                RFDIAG.WriteRegister(brickNum, testRegister[0], test_val);
                regValue = RFDIAG.ReadRegister(brickNum, testRegister[0]);
                IO.Print(limitsNameString, "REDDRAGONCheckModuleController_SCBBus_Data%u", test_val);
                GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                if(using_sim) regValue = expected;
                IO.Print(commentString, "SCB Data Bus Test, Pattern = %4x, Brick%i ", test_val, (UnsignedS)brickNum);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
            } // for dataPattern

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // SCB address bus test, brick module
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            pDatalogger->DLogTestTitle("REDDRAGONCheckModuleController_SCBBus_AddressBus");

            testID = brickNum * 10000;
            // write unique data patern to test registers
            for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister) / sizeof(unsigned); addressIndex++ )
            {
                test_val = addressIndex + 1;
                RFDIAG.WriteRegister(brickNum, testRegister[addressIndex], test_val);
                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
            } // for addressIndex

            // read back unique data patern from test registers
            for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister) / sizeof(unsigned); addressIndex++ )
            {
                test_val = addressIndex + 1;
                regValue = RFDIAG.ReadRegister(brickNum, testRegister[addressIndex]);
                IO.Print(limitsNameString, "REDDRAGONCheckModuleController_SCBBus_Address%u", test_val);
                GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                if(using_sim) regValue = expected;
                IO.Print(commentString, "SCB Address Bus Test, Register Address = %4x, Pattern = %4x, Brick%i ", (UnsignedS)testRegister[addressIndex], (UnsignedS)test_val, (UnsignedS)brickNum);
                TaskPass &= pDatalogger->DLog(testID++, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
            } // for dataPattern
        } // if( ModuleControllerEnableAllTests || ModuleControllerEnableSCBBusTest )

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Serial bus communications tests
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        if(ModuleControllerEnableAllTests || ModuleControllerEnableSerialBusTest)
        {
            for( RFD_SERIAL_BUS_TEST sbTestIndex = RFD_SERIAL_BUS_TEST_DATA_BOUNDARY; sbTestIndex < RFD_SERIAL_BUS_TEST_NUM; sbTestIndex = RFD_SERIAL_BUS_TEST(sbTestIndex + 1) )
            {
                pDatalogger->DLogTestTitle((sbTestIndex == RFD_SERIAL_BUS_TEST_DATA_BOUNDARY ? "REDDRAGONCheckModuleController_FPGAtoCPLD_DataBoundary" : "REDDRAGONCheckModuleController_FPGAtoCPLD_CrossCoupling"));

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Serial communications test to mux modules
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                for( int muxModuleNum = 1; muxModuleNum <= 3 ; muxModuleNum++ )
                {
                    testID = brickNum * 10000 + muxModuleNum * 1000;

                    for( int patternIndex = 0; patternIndex < sizeof(SerialBusTest[sbTestIndex].pattern) / sizeof(unsigned short); patternIndex++ )
                    {
                        test_val = SerialBusTest[sbTestIndex].pattern[patternIndex];
                        for( testCycleNum = 1; testCycleNum <= numTestCycles; testCycleNum++ )
                        {
                            RFDIAG.WriteMuxTestRegister(brickNum, muxModuleNum, test_val);
                            regValue = RFDIAG.ReadMuxTestRegister(brickNum, muxModuleNum);
                            if(regValue != test_val) break;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                        }
                        GetTaskLimits(SerialBusTest[sbTestIndex].limitsNameString[patternIndex], expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                        if(using_sim) regValue = expected;
                        IO.Print(commentString, "%s, Pattern = %4x, Test Cycles = %i, Brick%i, SrcMux, ", SerialBusTest[sbTestIndex].name, (UnsignedS)test_val, (UnsignedS)(testCycleNum - 1), (UnsignedS)brickNum );
                        TaskPass &= pDatalogger->DLog(++testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

                        // Check each time through the loop to determine if the user has pressed Reset
                        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                    } // for patternIndex
                } // for( int muxModuleNum

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Serial communications test to port modules
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                for( int portModuleNum = 1; portModuleNum <= 4; portModuleNum++ )
                {
                    testID = brickNum * 10000 + portModuleNum * 100;
                    for( int patternIndex = 0; patternIndex < sizeof(SerialBusTest[sbTestIndex].pattern) / sizeof(unsigned short); patternIndex++ )
                    {
                        test_val = SerialBusTest[sbTestIndex].pattern[patternIndex];
                        for( testCycleNum = 1; testCycleNum <= numTestCycles; testCycleNum++ )
                        {
                            RFDIAG.WritePortTestRegister(brickNum, portModuleNum, test_val);
                            regValue = RFDIAG.ReadPortTestRegister(brickNum, portModuleNum);
                            if(regValue != test_val) break;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                        }
                        GetTaskLimits(SerialBusTest[sbTestIndex].limitsNameString[patternIndex], expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                        if(using_sim) regValue = expected;
                        IO.Print(commentString, "%s, Pattern = %4x, Test Cycles = %i, Brick%i, PortModule%i, ", SerialBusTest[sbTestIndex].name, (UnsignedS)test_val, (UnsignedS)(testCycleNum - 1), (UnsignedS)brickNum, (UnsignedS)portModuleNum);
                        TaskPass &= pDatalogger->DLog(++testID, rfPin, regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString);

                        // Check each time through the loop to determine if the user has pressed Reset
                        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                    } // for patternIndex

                    // Check each time through the loop to determine if the user has pressed Reset
                    if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                } // For portModuleNum

                // Check each time through the loop to determine if the user has pressed Reset
                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
            } // for sbTestIndex
        } // if( ModuleControllerEnableAllTests || ModuleControllerEnableSerialBusTest )

        // Check each time through the loop to determine if the user has pressed Reset
        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
    } // For brickNum

} // REDDRAGONCheckModuleController::CheckFPGA()




void REDDRAGONCheckModuleController::GetCharParameters()
{
    // ModuleControllerEnableAllTests
    ModuleControllerEnableAllTests = true;
    if(!GetCharParameter("ModuleControllerEnableAllTests", ModuleControllerEnableAllTests))
    {
        cout << "Internal Error: Characaterization Parameter ModuleControllerEnableAllTests not found" << endl;
    }
    REDDRAGON_TRACE("ModuleControllerEnableAllTests = ",  ModuleControllerEnableAllTests)

    // ModuleControllerEnableSCBBusTest
    ModuleControllerEnableSCBBusTest = false;
    if(!GetCharParameter("ModuleControllerEnableSCBBusTest", ModuleControllerEnableSCBBusTest))
    {
        cout << "Internal Error: Characaterization Parameter ModuleControllerEnableSCBBusTest not found" << endl;
    }
    REDDRAGON_TRACE("ModuleControllerEnableSCBBusTest = ",  ModuleControllerEnableSCBBusTest)

    // ModuleControllerEnableSerialBusTest
    ModuleControllerEnableSerialBusTest = false;
    if(!GetCharParameter("ModuleControllerEnableSerialBusTest", ModuleControllerEnableSerialBusTest))
    {
        cout << "Internal Error: Characaterization Parameter ModuleControllerEnableSerialBusTest not found" << endl;
    }
    REDDRAGON_TRACE("ModuleControllerEnableSerialBusTest = ",  ModuleControllerEnableSerialBusTest)

    // ModuleControllerSerialBusTestNumCycles
    ModuleControllerSerialBusTestNumCycles = 100;
    if(!GetCharParameter("ModuleControllerSerialBusTestNumCycles", ModuleControllerSerialBusTestNumCycles))
    {
        cout << "Internal Error: Characaterization Parameter ModuleControllerSerialBusTestNumCycles not found" << endl;
    }
    if(ModuleControllerSerialBusTestNumCycles < 1 || ModuleControllerSerialBusTestNumCycles > 1000000) ModuleControllerSerialBusTestNumCycles = 100;
    REDDRAGON_TRACE("ModuleControllerSerialBusTestNumCycles = ",  ModuleControllerSerialBusTestNumCycles)
} // GetCharParameters()


UDSTASK_CLASS(REDDRAGONCheckModuleController)


