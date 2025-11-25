List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. digitalFxhvEUT.ut

   Purpose: Test all digital APIs on X series FXHV, including defaults
   Owner:   Armen Khachatryan
   Created: 01/29/2012

   History:
   Date:    Name    Description of change
   ================================================
   01/29/2012 armkhach    Created
   06/01/2012 jimosley    Updated to test that non-existent resources are being
                          handled consistently between different digital instruments.
   06/20/2012 jimosley    SPR 126288: Updated to prove that software prevents min separation
                          violations from ever being programmed to hardware. This prevents the
                          issue from the SPR from ever occuring.
   08/25/2012 fnguyen     Enhanced system reset/initialize test coverage. Also removed redundant 'Defaults' test.
   11/20/2012 jimosley    SPR 145745: Updated to test change to non-existent resources use model where non-existent minimum
                          constraint values are set to large magnitude negative number -UTL_VOID_VALUE to get them out of 
                          the way for Hardware Pin Type Constraint calculations.
   11/14/2012 arhovsep    SPR 137113: Remove FAPFMSK usage from FXHV compare modes Read methods.
   01/07/2013 pkoike	  SPR 145933: Move files to unit_test/FXHVMiscTest directory and rename to FXHVMiscTestHUT.*.
   01/25/2012 jimosley    SPR 145933: Added settling delays to Compare States Test to provide enough time for instrument to slew and settle
                                      at programmed values before performing DIGITAL.ReadCompareState(), which performs a comparator test to
				      determine the DIGITAL_COMPARE_STATE.
   05/22/2013 jimosley    Added DIGITAL_DRV_MODE_ON tests, and updated Testcase for changes to DIGITAL_CMP_MODE and DIGITAL_LD_MODE.
   03/03/2015 vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
   12/04/2015 mdeome      Moved HUT to /vobs/idrivers/digital/global_xs_digital/unit_test/XSPinMiscTestHUT
   

	Supported Tester Models		: Any X series with FXHV pins
	Required HW			: FXHV[ 0..121 ]
	Required Load Board		: None
	Associated Adapter Board(s)	: defined in FXHVMiscTestHUT.una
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
       DIGITAL.GetVoh
       DIGITAL.SetVohVol
       DIGITAL.SetIoh
       DIGITAL.GetIoh
       DIGITAL.SetIol
       DIGITAL.GetIoh
       DIGITAL.SetVref
       DIGITAL.GetVref
       DIGITAL.SetIohIol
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
	   Levels Object on FXHV instrument	
	   PatternSetup pin modes in MSDI mode	

   Instructions: run FXHVMiscTestHUT.ut on FXHV tester (TBD - Cannot run on ca-dcvlx with FXHV [0 - 63])
     There should be no error messages. All tests must pass.

AUT's
-----
None
