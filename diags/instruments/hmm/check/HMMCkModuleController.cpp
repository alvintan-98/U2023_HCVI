/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////
//
// Module: HMMCkModuleController.cpp
//
// Purpose: Checks the functionality of the Module Support Board (MSB)
//          including communication between the CPU and each of the 4 modules,
//          power monitors and temperature monitors.
//
// History:
//   20140905 - Created
//
///////////////////////////////////////////////////////////////////////////////////

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCkModuleController::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkModuleController::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkModuleController::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);
	TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here
	const int 		HmmBrick = 3;
	PinML			hmmPins("ALL_HMM"); // All pins from adapter board.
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
    int             numTestCycles = 100; //(int)ModuleControllerSerialBusTestNumCycles;

	// serial bus tests
	enum HMM_SERIAL_BUS_TEST
	{
		HMM_SERIAL_BUS_TEST_DATA_BOUNDARY,
		HMM_SERIAL_BUS_TEST_DATA_CROSS_COUPLE,
		HMM_SERIAL_BUS_TEST_NUM,
	};

    struct SerialBusTest
    {
        StringS         name;
        unsigned short  pattern[2];
        StringS         limitsNameStringArray[2];
    }
    SerialBusTest[2] =
    {
        { "Serial Bus Data Boundary",       { 0x8001,   0x7FFE},   { "HMMCkModuleController_DataBoundaryPattern1",    "HMMCkModuleController_DataBoundaryPattern2"}},
        { "Serial Bus Data Cross Couple",   { 0xF7EF,   0x0810},   { "HMMCkModuleController_DataCrossCouplePattern1", "HMMCkModuleController_DataCrossCouplePattern2"}},
    };

    unsigned testRegister[] = { 0x020, 0x051, 0x052, 0x054, 0x058 }; //, 0x100, 0x120, 0x140, 0x180};

	testID = HmmBrick*10000;
	//UnsignedS testerBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)HmmBrick );
	//std::cout << "HmmBrick : " << HmmBrick << ", Slot : " << testerBusSlot << std::endl;
	//std::cout << hmmPins << std::endl;

	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// SCB data bus test, brick module
	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	pDatalogger->DLogTestTitle( "HMMCkModuleController_SCBBus_DataBus" );

	testID = HmmBrick*10000;
	for( unsigned short dataPattern = 1; dataPattern != 0; dataPattern <<= 1 )
	{
		test_val = dataPattern;
		RFDIAG.WriteRegister( HmmBrick, testRegister[0], test_val);
		regValue = RFDIAG.ReadRegister( HmmBrick, testRegister[0]);
		//IO.Print(limitsNameString, "HMMCkModuleController_SCBBus_Data%u", test_val );
		GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
		IO.Print(commentString, "SCB Data Bus Test, Pattern = %4x, Brick%i ", test_val, (UnsignedS)HmmBrick );
		expected = test_val;
		loLimit = test_val;
		hiLimit = test_val;
		if ( IS_SIM)
		{
			regValue = test_val;
		}
		TaskPass &= pDatalogger->DLog( testID++, hmmPins[0], regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

	} // for dataPattern

	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// SCB address bus test, brick module
	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	pDatalogger->DLogTestTitle( "HMMCkModuleController_SCBBus_AddressBus" );

	testID = HmmBrick*10000;
	// write unique data patern to test registers
	for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister)/sizeof(unsigned) ; addressIndex++ )
	{
		test_val = addressIndex + 1;
		RFDIAG.WriteRegister( HmmBrick, testRegister[addressIndex], test_val);
	} // for addressIndex

	// read back unique data patern from test registers
	for( unsigned short addressIndex = 0; addressIndex < sizeof(testRegister)/sizeof(unsigned) ; addressIndex++ )
	{
		test_val = addressIndex + 1;
		regValue = RFDIAG.ReadRegister( HmmBrick, testRegister[addressIndex]);
		//IO.Print(limitsNameString, "HMMCkModuleController_SCBBus_Address%u", test_val );
		//GetTaskLimits(limitsNameString, expected, loLimit, hiLimit, expected, loLimit, hiLimit);
		IO.Print(commentString, "SCB Address Bus Test, Register Address = %4x, Pattern = %4x, Brick%i ", (UnsignedS)testRegister[addressIndex], (UnsignedS)test_val, (UnsignedS)HmmBrick );
		expected = test_val;
		loLimit = test_val;
		hiLimit = test_val;
		if (IS_SIM)
		{
			regValue = test_val;
		}
		TaskPass &= pDatalogger->DLog( testID++, hmmPins[0], regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

	} // for dataPattern

	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Serial bus communications tests
	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	for( HMM_SERIAL_BUS_TEST sbTestIndex = HMM_SERIAL_BUS_TEST_DATA_BOUNDARY; sbTestIndex < HMM_SERIAL_BUS_TEST_NUM; sbTestIndex = HMM_SERIAL_BUS_TEST(sbTestIndex + 1) )
	{
		pDatalogger->DLogTestTitle( (sbTestIndex==HMM_SERIAL_BUS_TEST_DATA_BOUNDARY ? "HMMCkModuleController_FPGAtoCPLD_DataBoundary":"HMMCkModuleController_FPGAtoCPLD_CrossCoupling") );

		//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
		// Serial communications test to HMM modules
		//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
		int numModules = hmmPins.GetNumPins() / 2;
		for( int moduleNum = 1; moduleNum <= numModules; moduleNum++ )
		{
			testID = HmmBrick*10000 + moduleNum*100;
			for( int patternIndex = 0; patternIndex < sizeof(SerialBusTest[sbTestIndex].pattern)/sizeof(unsigned short); patternIndex++ )
			{
				test_val = SerialBusTest[sbTestIndex].pattern[patternIndex];
				for( testCycleNum = 1; testCycleNum <= numTestCycles; testCycleNum++ )
				{
					RFDIAG.WriteHmmTestRegister (HmmBrick, moduleNum, test_val);
					regValue = RFDIAG.ReadHmmTestRegister (HmmBrick, moduleNum);
					if( regValue!= test_val ) break;
				}
				//GetTaskLimits(SerialBusTest[sbTestIndex].limitsNameStringArray[patternIndex], expected, loLimit, hiLimit, expected, loLimit, hiLimit);
				IO.Print(commentString, "%s, Pattern = %4x, Test Cycles = %i, Module%i, Brick%i ", SerialBusTest[sbTestIndex].name, (UnsignedS)test_val, (UnsignedS)(testCycleNum-1), (UnsignedS)moduleNum, (UnsignedS)HmmBrick );
				expected = test_val;        
				loLimit = test_val;         
				hiLimit = test_val;         
				if (IS_SIM)
				{
					regValue = test_val;
				}
				TaskPass &= pDatalogger->DLog( ++testID, hmmPins[0], regValue, expected, loLimit, hiLimit, displayScaling, baseUnit, commentString );

			} // for patternIndex

		} // For moduleNum

	} // for sbTestIndex


    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkModuleController::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    // Undo your hardware here. 
    if( is_reset )
    {
    }
    else
    {
    }

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMCkModuleController::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMCkModuleController)

