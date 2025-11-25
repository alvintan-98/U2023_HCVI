List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. PHXMicroInstrTestHUT.ut

   Purpose: Tests all the micro instructions.

   Owner: Chi Jones
   Created: Aug 28, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Mar 09, 2015  GLT   Updated Readme.txt Supported Tester Model to DiamondX instead of Diamond.
   Jan 26  2015  GLT   Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Jan 12, 2014 KGong   Added "JMP ." and "CJMP ." tests
   Dec 02, 2013 GLT     Fixed Project with CJMP destination
   Aug 28, 2013 CJ      Initial implementation - not 100% complete

   Supported Tester Model: DiamondX with DPIN96-16M or DPIN96-32M instruments

        Required HW: One DPIN96 16/32/64M

        Required Load Board Name: odd-even
        Associated Adapter Board: EvenOdd_Generic_Site1_0000_Site2_0032   or
                                  EvenOdd_Generic_Site1_0096_Site2_0128
                                  

   Instructions: Execute PHXMicronInstrTestHUT.ut from command line.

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
        JMP .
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
