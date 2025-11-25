List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. DMDMicroInstrTestHUT.ut

   Purpose: Tests all the micro instructions.

   Owner: Chi Jones
   Created: Aug 15, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Jan 26  2015 GLT     Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Aug 15, 2013 CJ      Initial implementation - not 100% complete
   Aug 28, 2018 DN      Implement Match loop test using DSPSend, and create the new adapter board
                        EvenOdd_Generic_18Sites_Slot0_1_3_Slot10_11_13_Slot20_21_23 defined in 
                        DMDMicroInstructionTestHUT.una to perform the perform the test on either
                        IMA or non IMA system

   Supported Tester Model: Diamond with DPIN96-16M or DPIN96-32M instruments

        Required HW: One DPIN96 16/32/64M

        Required Load Board Name: odd-even
        Associated Adapter Board: EvenOdd_Generic_Site1_0000_Site2_0032   or
                                  EvenOdd_Generic_Site1_0096_Site2_0128   or
                                  EvenOdd_Generic_18Sites_Slot0_1_3_Slot10_11_13_Slot20_21_23

   Instructions: Execute DMDMicronInstrTestHUT.ut from command line.
   
   Following Micro Instructions tests are implemented
   --------------------------------------------------

        LOOPB <count>
        ENDLOOPB
        
        CLOOPA <count>
        "CENDLOOPA <condition>
        where <condition> :
        - F1, F2, F3, or SEQF"
        
        CENDLOOPB <count>
        "CENDLOOPB <condition>
        where <condition> :
        - F1, F2, F3, or SEQF"
        
        "COND <condition>
        where <condition>:
        - F1, F2, F3, or SEQF"
        JMP <label>
        CJMP <label>
        
        STOP_IDLE
        
        MATCHVECTOR <count>
        
        FAIL_ON
        FAIL_OFF
        
        TC_ON
        TC_OFF
        
        "SETFLAG (<flag> [, ... <flag> ] )
        Valid <flag> are:
          - F1, F2, F3, SEQF"
        
        "RESETFLAG (<flag> [, ... <flag> ] )
        Valid <flag> are:
          - F1, F2, F3, SEQF"
        
        RPT_CPU
        LOOP_CPU
        ENDLOOP_CPU
        
        NEXT <SendRef>
        NEXT <CaptureRef>
        HOLD <SendRef>
        HOLD <CaptureRef>
        SELECT <instance>
        
   Following Micro Instructions tests are NOT implemented
   ------------------------------------------------------
   
        TRIG 

   NOTES:
   *  This test will required to have DPIN96 on at least one of these slots: 0, 1, 3
   and as long as you have any DPIN96 on any of these slots, you must have an oddeven 
   DPIN finger card installed on that DPIN96 for the tests to be pass.
   * For IMA testing, we are using the same adapterboard, with the above requirement
   on all MODULEs (slot 10, 11, 13 for MODULE 1 and 20, 21, 22 for MODULE 2)
   
