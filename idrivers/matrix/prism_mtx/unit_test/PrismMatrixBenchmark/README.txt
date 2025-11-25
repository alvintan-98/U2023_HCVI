
Benchmark UT's
--------------
1. prismMatrixBenchmarkHUT.ut

   Purpose: Test the performance of all MATRIX APIs on PRISM for internal purposes
   Owner:   Raya Young
   Created: 03/18/2019

   History:
   Date:    Name     Description of change
   ================================================
   03/18/19 ryoung   Created

   Supported Tester: Diamondx (can also be run on simulator)
   Required HW:      1 or 2 PRISM instrument in any slot

   Supported Tester Models: DMDx, DxV
   Required Load Board: None

   API's Tested:
     MATRIX.Connect(PinA, PinB)
     MATRIX.Connect(Pins)
     MATRIX.Disconnect(Pins)
     MATRIX.GetConnectState(PinA, PinB)
     MATRIX.GetConnectState(Pins)

   Instructions: run prismMatrixBenchmarkHUT.ut on tester or simulator
     There should be no error messages. All tests must pass.
     The dataviewer will have comma separated data that can be exported into a CSV file for analysis.

   Debug support:
   'setenv PRISM_DEBUG' enables output of basic debug messages
   'setenv PRISM_DEBUG level' enables output of more detailed debug messages.
      When level is greater than the value 1, the contents of captured/measured sample buffers is displayed.
