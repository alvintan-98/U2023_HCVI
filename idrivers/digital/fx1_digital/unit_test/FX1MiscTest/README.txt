List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. FX1MiscTestEUT.ut

   Purpose: Test all digital APIs on X series FX1, including defaults
   Owner:   Armen Khachatryan
   Created: 04/16/2012

   History:
   Date:    Name    Description of change
   ================================================
   04/16/2012 armkhach    Created
   06/01/2012 jimosley    Updated to test that non-existent resources are being
                          handled consistently between different digital instruments.
   06/20/2012 jimosley    SPR 126288: Updated to prove that software prevents min separation
                          violations from ever being programmed to hardware for all digital instruments. This prevents the
                          issue from the SPR from ever occurring.
   08/12/2012 fnguyen     Added digital syntax to program Vref for proper level setup
   08/25/2012 fnguyen     Enhanced system reset/initialize test coverage. Also removed redundant 'Defaults' test.
   10/24/2012 jabbate     Removed the execution of the utso from the UT framework. It was causing failures when running the secomd time without doing an EOT/SOT. See: SPR145255.
   11/14/2012 arhovsep    SPR 137113: Remove FAPFMSK usage from FX1 compare modes Read methods.
   11/20/2012 jimosley    SPR 145745: Updated to test change to non-existent resources use model where non-existent minimum
                          constraint values are set to large magnitude negative number -UTL_VOID_VALUE to get them out of 
                          the way for Hardware Pin Type Constraint calculations.
   05/22/2013 jimosley    Added DIGITAL_DRV_MODE_ON tests, and updated Testcase for changes to DIGITAL_CMP_MODE and DIGITAL_LD_MODE.
   03/03/2015 vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
   12/04/2015 mdeome      Moved HUT to /vobs/idrivers/digital/global_xs_digital/unit_test/XSPinMiscTestHUT.
 
	Supported Tester Models		: Any X series with FX1 pins
	Required HW					: FX1[ 0..121 ]
	Required Load Board			: None
	Associated Adapter Board(s)	: defined in FX1MiscTestHUT.una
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
       DIGITAL.GetVih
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
       DIGITAL.GetRlv
       DIGITAL.SetRlv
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
	   Levels Object on FX1 instrument	
	   PatternSetup pin modes in MSDI mode	

   Instructions: run FX1MiscTestHUT.ut on FX1 tester (checked to pass on ca-ldell390)
     There should be no error messages. All tests must pass.

AUT's
-----
None
