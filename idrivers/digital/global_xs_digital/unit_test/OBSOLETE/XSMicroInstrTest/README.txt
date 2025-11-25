List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. DMDMicroInstrTestHUT.ut

   Purpose: Tests all the micro instructions.

   Owner: Gary Tellgren
   Created: March 18, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   March 18, 2014 GLT      Initial implementation

   Supported Tester Model: X-Series tester

        Required HW: 128 pins (for all 4 sites)

        Required Load Board Name: FVLB2
        Associated Adapter Board: FVLB2_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096

   Instructions: Execute XSMicronInstrHUT.ut from command line.
   
   Following Micro Instructions tests are implemented
   --------------------------------------------------

Conitional Instructions

  CJSR,                                JsrTest.uno (jump to subroutine in the same pattern uno file)
                                         Jsr pass cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD
                                         Jsr fail cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD

		                       JsrExternalPat.uno (Jump to subroutine in external uno file)
                                         Jsr pass cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD
                                         Jsr fail cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD
  CJSRI,                               
                                         CJsr pass cond (using F2 flag for condition)
                                         CJsr fail cond (using F2 flag for condition)
  CRET,
                                         CRET pass cond using F1, F2 and F3 for the condition
                                         CRET fail cond using F1, F2 and F3 for the condition

  CJMP,                                CjmpInternalTest.uno (contitional jump label contained in source uno file)
                                         Jmp pass cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD
                                         Jmp fail cond for the followind conditions F1, F2, F3, NZCA, NZCB, NZCC, NZCD
	                                 user loop using all counters (CA, CB, CC, CD and   cjmp (lca, cond, cjmp, ca--)
                                         nested user loop using 2 counters (lca, lcb ...)
                                         
   
 
  CJMP,                                CJmpExternalPat.uno (conditional jump to label contained in external uno file.
	                                 Jmp external pattern (condition pass)


Condition instruction Support:          These instructions are tested in the CjmpInternalTest and FlagTest patterns.
    LCA, LCB, LCC, LCD
    CA--, CB--, CC--, CD--
    SETFLAG,
    RESETFLAG,
    COND,


Loop Instructions                      LoopTest.uno
                                         Individual loops for all counters (LoopA, LoopB, LoopC, LoopD)
                                         Nest Loops 2 levels deep
                                         Individual CLoops all counters (CLoopA, CLoopB, CLoopC, CLoopD)
                                         Nested CLoops 2 levels deep
                                         loop CPU (verify looping, reset cpu flag, verify loop end)

Flag instructions                      FlagTest.uno
  SETFLAG                                Verify we can set the flags from the Test and from the pattern
  RESETFLAG                              and do conditioal micro instructions based on these flags.
  COND 
  

RPT Instructions

  RPT                                
				       CPMRptTest.uno  - cpm only pattern (do not allow split in the cpm/dpm, test rpt and virutal rpt in cpm)
                                         verify rpt 1, rpt2 and max 65535, virtual rpts > 65535, etc. check with count executed
				       DPMRptTest.uno  - dpm only pattern (do not allow split, test rpt and virtual rpt for dpm)
                                         verify rpt 1, rpt2 and max 65535, virtual rpts > 65535, etc. check with count executed

				       SplitPatRptTest.uno  - Split between cpm and dpm test rpt and virtual repeats.
                                         verify rpt 1, rpt2 and max 65535, virtual rpts > 65535, etc. check with count executed

  RPT_CPU                              verify pattern busy, reset cpu flag, verify pattern running/stopped.


Flow Control Instructions

  JMP                                 JmpInternalTest.uno
                                        Jump to labels inside that pattern and verify the count

  JMP                                 JmpExternalTest.uno
                                        Jump to external label and verify the count

Mode instructions
                                      ModeTest.uno 
  FAIL_OFF,                             Test disabling fails
  FAIL_ON,                              Test enabling fails
  TC_OFF,                               Test turning the counter off (inhibit count)
  TC_ON,                                Test turning the counter back on.


Misc intructions                      ModeTest.uno
STOP_FAIL                               Verify the pattern fails when ended in a STOP_FAIL instruction



Micro-Instructions not covered in this HUT include:

  DSP Send     - these instructions are being tested in the XSDSPTest HUT
  DSP Capture  - these instructions are being tested in the XSDSPTest HUT
  Reg Send     - these instructions will be tested in the XSDSPTest HUT or a new HUT for RegSend

  SyncRef (TRIG/INIT)  - these instructions are being tested in the XSSyncRefTest HUT
  MatchLoop    - Need to come up with a way to test this with the FVLB2 adaterboard

The following micro-instructions are not support on X-Series and are not being tested.

  MatchVector
  LoopE, LoopF, LoopG, LoopH
  EndLoopE, EndLoopF, EndLoopG, EndLoopH
  CLoopE, CLoopF, CLoopG, CLoopH
  CEndLoopE, CEndLoopF, CEndLoopG, CEndLoopH
  USEQ, ENDUSEQ, SPMATCH, ARM
