HUT's
-------------------
1. viHcviHUT.ut

  Purpose: Test the VI APIs on HCVI.
           Note that the test of the defaults, the negative test, and all other
           applicable APIs not mentioned here is done in the EUT.
  Owner:   Kevin Wu
  Created: 07/24/2025

  History:
  Date:       Name      Description of changes
  ==================================================
  07/24/2025  kwu       Created


  Supported Tester: Phoenix (can also be run on simulator)
  Supported Tester Models: Diamondx
  Required HW: 1 or 2 HCVI in any slot
  Required Load Board Name: N/A

  Tests and the API's tested are briefly described below,
  More information can be found in SharePoint Group, Proj HCVI, Documents > General > SW > Unit Tests > viHcvi_testplan_hut.docx
  
  API's Tested:
    Config

    Connect
      VI.Connect
      VI.Disconnect
      VI.Gate

    Clamp

    Force
      VI.Force

    Measure
      VI.SetMeasureVRange
      VI.SetMeasureSamples
      VI.MeasureVSamples

    Waveform

    Compensation

    Miscellaneous
      VI.SetRailsV

2. viHcviSharkfinHUT.ut

   Purpose: Test all VI APIs which need sharkfin jig to be installed on Diamondx VI100
   Owner:   YT Huang
   Created: 10/16/2025

   History:
   Date:      Name     Description of change
   ================================================
   10/16/2025 yhuang   Created and added TEST(Connect)

   Supported Tester: Phoenix
   Supported Tester Models: DxV
   Required HW: 1 HCVI on any slot.
                SDU on slot 1 // FIXME: SDU or SDU3 in DxV system?
   Required Load Board Name: Shark Fin Jig; Part Number #???-????

   Additional Supported Tester Models: DMDx
   Required HW: 1 HCVI on any slot.
                SDU on slot 0 as HCVI in cage1; SDU on slot 32 as HCVI in cage2;
   Required Load Board Name: Shark Fin Jig; Part Number #???-????

   Tests and the API's tested are briefly described below,
   More information can be found in SharePoint Group, STG HCVI PRJ, Documents > General > SW > Unit Tests > viHcvi_testplan_hut.docx

   API's Tested:
     Connect
       VI.Connect
       VI.Disconnect

   Tests for Regression Testing:
     InitializeAdapterBoard
        Identify HCVI boards on the testhead crate and initialize the adapterboard which will be used in the reset of the tests.
        Display Loadboard information. It also performs some environment settings for all other tests.
        PowerOn the skarkfin.
        This must be first test and cannot be bypassed.
     InstrumentBoardInfo
        Display and validate HCVI boards' FPGA revisions including CPin and VIC which should be at least the minimum revision required to run this HUT.
     TestConnect
        Test VI.Connect behaviors with multiple senarios and validate the measure results.
     LastTest
        poweroff the sharkfin.
        This must be the last test and cannot be bypassed.

   Instructions: run viHcviSharkfinHUT.ut on tester
     There should be no error messages. All tests must pass.
