List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. FX2MiscTestEUT.ut

   Purpose: Test all digital APIs on X series FX2, including defaults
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
   12/04/2015 mdeome      Moved HUT to /vobs/idrivers/digital/global_xs_digital/unit_test/XSPinMiscTestHUT

                          
	Supported Tester Models		: Any X series with the required FX2 pins
	Required HW			: FX2[ 0..121 ] (all are required)
	Required Load Board		: None
	Associated Adapter Board(s)	: defined in FX2MiscTestHUT.una
	Simulation Supported		: Yes


   API's Tested:
     /vobs/idrivers/digital/apps/DIGITAL.h
     Pin Modes
       DIGITAL.SetDriveMode
       DIGITAL.GetDriveMode
       DIGITAL.SetCompareMode
       DIGITAL.GetLoadMode
       DIGITAL.SetLoadMode
       DIGITAL.GetLoadMode
       DIGITAL SetDifferentialMode property (DIGITAL_PR_DIFFMODE)
       DIGITAL GetDifferentialMode property (DIGITAL_PR_DIFFMODE)
     Levels
       DIGITAL.SetVih
       DIGITAL.GetVih
       DIGITAL.SetVil
       DIGITAL.GetVil
       DIGITAL.SetVihVil
       DIGITAL.SetVoh
       DIGITAL.GetVoh
       DIGITAL.SetVol
       DIGITAL.GetVol
       DIGITAL.SetVohVol
       DIGITAL.SetIoh
       DIGITAL.GetIoh
       DIGITAL.SetIol
       DIGITAL.GetIol
       DIGITAL.SetIohIol
       DIGITAL.SetVref
       DIGITAL.GetVref
       DIGITAL.SetRlv
       DIGITAL.GetRlv
       DIGITAL.SetVch
       DIGITAL.GetVch
       DIGITAL.SetVcl
       DIGITAL.GetVcl
       DIGITAL.SetVchVcl
     Pin States
       DIGITAL.SetDriveState
       DIGITAL.GetDriveState
       DIGITAL.ReadCompareState
       DIGITAL.TestCompareState
     Miscellaneous
       DIGITAL.Initialize
       DIGITAL.GetConstraints 

   Objects Tested:
	   Levels Object on FX2 instrument	
	   PatternSetup pin modes in MSDI mode	

   Instructions: run FX2MiscTestHUT.ut on FX2 tester (checked to pass on s40010)
     There should be no error messages. All tests must pass.

AUT's
-----
None
