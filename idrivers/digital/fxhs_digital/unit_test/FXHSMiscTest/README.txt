List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. FXHSMiscTestEUT.ut

   Purpose: Test all digital APIs on X series FXHS, including defaults
   Owner:   Davit Baghdasaryan
   Created: 03/18/2011

   History:
   Date:    Name    Description of change
   ================================================
   03/18/2011 dbaghdas    Created
   10/24/2012 jabbate     Removed the execution of the utso from the UT framework. 
                          It was causing failures when running the secomd time without 
                          doing an EOT/SOT. See: SPR145656.
   10/29/2012 tcanup      Updated Makefile, fixed minor min sep. loevels isue
   10/29/2012 tcanup      Added note about HVTT mode not being supported SPR???
   11'20/2012 tcanup      Reduced the required pin count to run on s50016
   11/20/2012 jimosley    SPR 145745: Updated to test change to non-existent resources use model where non-existent minimum
                          constraint values are set to large magnitude negative number -UTL_VOID_VALUE to get them out of 
                          the way for Hardware Pin Type Constraint calculations.
   01/22/2013 jimosley    SPR 146001: Update HUT for reconfigure of S50016 tester.
   05/22/2013 jimosley    Added DIGTIAL_DRV_MODE_ON tests and updated DIGITAL_LOAD_MODE and DIGITAL_CMP_MODE for encum changes.                        
   03/03/2015 vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
   12/04/2015 mdeome      Moved HUT to /vobs/idrivers/digital/global_xs_digital/unit_test/XSPinMiscTestHUT

	Supported Tester Models		: Any X series with required FXHS pins
	Required HW			: FXHS[ 64..95, 192..255 ]
	Required Load Board 		: None
	Associated Adapter Board(s)	: defined in FXHSMiscTestHUT.una
	Simulation Supported		: Yes


   API's Tested:
     /vobs/idrivers/digital/apps/DIGITAL.h
     Pin Modes
       DIGITAL.SetDriveMode
       DIGITAL.GetDriveMode
       DIGITAL.SetCompareMode
       DIGITAL.GetLoadMode
       DIGITAL.SetLoadMode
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
	   Levels Object on FXHS instrument	
	   PatternSetup pin modes in MSDI mode	

   Instructions: run FXHSMiscTestHUT.ut on FXHS tester (checked to pass on s50016)
     There should be two error messages. HVTT mode not supported, All other tests must pass.

AUT's
-----
None

