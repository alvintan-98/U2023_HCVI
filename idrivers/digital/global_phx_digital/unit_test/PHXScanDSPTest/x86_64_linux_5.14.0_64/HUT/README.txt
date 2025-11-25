List each HUT and AUT in this directory separately in this file:

HUT's
-----
 PHXScanDSPTestHUT.ut

   Purpose: Tests combining Scan and DSP in the same test program. This is being done because both
            scan and DSP use the VMC_SCAN_ID/VMC_SCAN_CFG_BUS and VMC_SCAN_CSR registers to setup
            the scan hardware. This test makes sure the setup of Scan/DSP do not interact with eachother.
            and cause the other to fail.
            PHXScanDSPTestHUT.cpp.

   Owner:   Gary Tellgren
   Created: Jan 15, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar 16, 2015 TDL     Updated to allow DPin96 in any slot
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Jan 26  2015  GLT   Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Aug 06, 2013 GLT     Updated for UDIG.
   Jan 13, 2013 GLT     Initial release.

   Supported Tester Model: Diamondx with DPIN96-32M instruments

        Required HW: One DPIN96 in any slot.  Site 1: pins 0-31.  Site 2: pins 32-63.

        Required Load Board Name: Single Sot OddEven fingercard on the first DPin96
        Associated Adapter Board:
        Simulation Supported: No. 

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL DSP Send: 

            DIGITAL.DefineParallelSend(Pins, SendName, SendRefName, MaxWords);
            DIGITAL.DefineSerialSend(Pins, SendName, SendRefName, SendGroupName, MaxWords, WordSize, Orientation);
            DIGITAL.GetSendNames();
            DIGITAL.GetSendInfo(SendName);
            DIGITAL.ClearSend(SendName);
            DIGITAL.ClearAllSends();
            DIGITAL.LoadSend(SendName, Data)
            DIGITAL.StartSend(SendNames)

   Instructions: Execute PHXScanDSPTestHUT.ut from command line.





