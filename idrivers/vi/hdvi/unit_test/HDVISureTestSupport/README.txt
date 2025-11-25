HUT's
-----
HDVISureTestSupportHUT.ut

    Purpose: Test SureTest Support tasks/propetries on Diamondx HDVI.
    Owner:   Anatoly Yurtsev
    Created: 09/13/2022

    History:
    Date:    Name     Description of change
    ================================================
    10/30/22 ayurtsev Created

    Supported Tester Model: Diamondx
    Required HW: HDVI in slot 8.

    Required Load Board:
        PPMU Fixture (650-6433-00) loadboard  with HDVI ODD/EVEN Jig 974-1658-00 (Slot 8) 

    Simulation Supported: Yes

    Propetries/Tasks s Tested:

   	VI_PR_SURETEST_SUPPORT, 
   	UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK,
   	UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK
    
            
    Instructions: Execute HDVISureTestSupportHUT.ut from command line.
        There should be no error message. All tests must pass.
   
