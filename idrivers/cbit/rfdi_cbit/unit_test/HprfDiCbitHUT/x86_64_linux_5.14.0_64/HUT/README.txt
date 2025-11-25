HUT
-----
1. hprfDiCbitHUT.ut

   Purpose: Test Read Cbit APIs on HPRF_DI
   Owner:  Nicholas Scheele
   Created: 09/06/2020

   History:
   Date:    Name       Description of change
   ================================================
   09/06/20 nscheele    Created the hprf_di HUT

   Supported Tester: PAX
   Required HW: HPFR_DI

   Supported Tester Models:
   Required Load Board: UILB_DI
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     StatusCheck
       CBIT.ReadBooleanStatus
       CBIT.ReadUnsignedStatus
    (Other APIs are tested fully in the EUT)

   Instructions: run hprfDiCbitHUT.ut on tester
     There should be no error messages. All tests must pass.
     Note: By default TEST(GDT_Test) is disabled as it requires manual validation.
           To enable the GDT test, load the test program from OperatorTool and enable the operator variables "GDT_Test".
           Run the test once to load the breakpoints
           Select "GDT" and "TEST(GDT_Test)" in the break points menu and turn on breakpoints
           When the first breakpoint in GDT_Test is hit, select Graphical Debug and choose GDT_TestObj
           The pin pairs shown in the GDT should match the expected results that are described in the data viewer at each breakpoint.