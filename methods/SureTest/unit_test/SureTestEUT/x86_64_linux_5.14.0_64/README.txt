List each HUT and EUT in this directory separately in this file:

EUT's
-----
SureTestEUT.ut

    Purpose: Tests the various SureTest methods.

    Owner: Niraj Rangwala
    Created: Sept 8, 2022

   History:
   Date:        Name               Description of change
   =================================================================================
   Sep  9 2022  Niraj Rangwala     Initial release.
   Nov 22 2022  Ian Harrison       Added Continuity.
   Nov 24 2022  Ian Harrison       Merged DCMeasure from Mahesh Dua delivery.
   Sep 14 2023  Niraj Rangwala     Updated for PD3x PatternBurst positive test.

   Supported Tester Model: DMDx with GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16,
                           PD3x and SDU instrument.
   Required HW: None
   Required Load Board Name: None
   Associated Adapter Board: my_bd
   Simulation Supported: Yes (matching unison_config)

   APIs/Model/SureTest interface Tested:
       SureTest executive,    Instrument supported
       ====================== ======================================================
       StaticIDD,             GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16, PD3x
       PatternBurst,          GX1x,                                  PD3x
       Leakage,               GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16, PD3x
       OpensShorts,           GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16, PD3x
       DCMeasure,             GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16, PD3x
       VoltageMeasureDiff,    GX1x, HDVI, DPS1x, DPS16, VI1x, VIS16, PD3x
       FrequencyMeasureAsync, GX1x

   Instructions: Execute SureTestEUT.ut from the command line.
                 There should be no error messages. All tests must pass.

   Note: To re-learn "gold file" if new coverage added use:
             setenv LTX_UT_ERROR_HANDLER Learn
         Remember to unset it when you have finished learning.
