List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. XSPinMiscTestHUT.ut

   Purpose: Test digital APIs on X series FX1, FX2, FXHV, and FXHS, including defaults
   Owner:   Gagik S Hakobyan
   Created: 06/28/2011

   History:
   Date:    Name    Description of change
   ================================================
   06/28/2011 gshakoby    Created
   08/02/2011 gshakoby    Updated FX2_CMPSTATES test to set delay between
                          SetVohVol() and ReadCompareState().
                          Updated Defaults test to include DIGITAL.Initialize().
   08/30/2011 gshakoby    Added TEST(FX2_DiferentionMode) for Differntial mode APIs verification.
                          Updated TEST(PatternSetup_PinModes) to include verification of differential 
                          modes set via PatternSetup object.  
   03/12/2012 fnguyen     Updated simulated results for DIGITAL.TestCompareState() and DIGITAL.TestCompareStateSequential()
   06/01/2012 jimosley    Updated to test that non-existent resources are handled consistently between digital instruments.
   06/20/2012 jimosley    SPR 126288: Updated to prove that software prevents min separation
                          violations from ever being programmed to hardware for all digital instruments. This prevents the
                          issue from the SPR from ever occuring.
   08/12/2012 fnguyen     Added digital syntax to program Vref for proper level setup
   08/25/2012 fnguyen     Enhanced system reset/initialize test coverage. Also removed redundant 'Defaults' test.
   10/24/2012 jabbate     Removed the execution of the utso from the UT framework. It was causing failures when running the secomd time without doing an EOT/SOT. See: SPR145656.
   11/19/2012 tcanup    Updated hardware requirements to reflect that the test must have FX2 pins as specified
   11/14/2012 arhovsep    SPR 137113: Remove FAPFMSK usage from FX2 compare modes Read methods.
   11/20/2012 jimosley    SPR 145745: Updated to test change to non-existent resources use model where non-existent minimum
                          constraint values are set to large magnitude negative number -UTL_VOID_VALUE to get them out of 
                          the way for Hardware Pin Type Constraint calculations.
   05/22/2013 jimosley    Added DIGITAL_DRV_MODE_ON tests, and updated Testcase for changes to DIGITAL_CMP_MODE and DIGITAL_LD_MODE.
   03/03/2015 vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
   12/04/2015 mdeome      Combined FX1MiscTest, FX2MiscTest, FXHVMiscTest, and FXHSMiscTest HUTs into this HUT. Modified to single
                          board approach and added automatic Adapterboard board selection. Removed simulate specific tests.
   1/15/2016  mdeome      Updated API tested section to reflect tests moved to SUTs. It should be noted to some of these calls
                          through substitution macros (CheckMode macro);
                        

                          
        Supported Tester Models       : Any X series with the required FX digital pins
        Required HW                   : Atleast 1 FX1, FXHV, FXHS board or atleast 2 FX2 boards. Any combination.
        Required Load Board           : None
        Associated Adapter Board(s)   : defined in XSPinMiscTestHUT.una
        Simulation Supported          : Yes but functionality is limited and it will pass only single time. Requires HW.


   API's Tested:
     /vobs/idrivers/digital/apps/DIGITAL.h
     Pin Modes
       DIGITAL.SetDriveMode (called via CheckMode macro)
       DIGITAL.GetDriveMode (called via CheckMode macro)
       DIGITAL.SetCompareMode (called via CheckMode macro)
       DIGITAL.GetCompareMode (called via CheckMode macro)
       DIGITAL.SetLoadMode (called via CheckMode macro)
       DIGITAL.GetLoadMode (called via CheckMode macro)
       DIGITAL SetDifferentialMode property (DIGITAL_PR_DIFFMODE)
       DIGITAL GetDifferentialMode property (DIGITAL_PR_DIFFMODE)
     Levels
       DIGITAL.GetVih
       DIGITAL.GetVil
       DIGITAL.GetVoh
       DIGITAL.GetVol
       DIGITAL.GetIoh
       DIGITAL.GetIol
       DIGITAL.GetVref
       DIGITAL.GetVch
       DIGITAL.GetVcl
     Pin States
       DIGITAL.SetDriveState
       DIGITAL.GetDriveState
       DIGITAL.ReadCompareState
       DIGITAL.TestCompareState

   Objects Tested:
           Levels Object
           PatternSetup pin modes

   Instructions: run XSPinMiscTestHUT.ut on any XS (validated on ca-ldell390, ca-sqa-ex1 and ca-sqa-ex2)
     There should be no error messages. All tests must pass.

AUT's
-----
None
