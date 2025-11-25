
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. DPIN96MiscTestHUT.ut

   Purpose: Test all digital APIs on Diamond DPIN96, including defaults
   Owner:   Gagik S Hakobyan
   Created: 11/16/2009

   History:
   Date:    Name    Description of change
   ================================================
   10/16/2009 dlam        Created
   01/15/2010 jabbate     Added Set/GetVref to list of API's since they are being tested in this HUT
   01/28/2010 hsun        Changed the Read syntax to passing by reference.
   03/26/2010 gshakoby    Added pin modes / pin state dependancy checkes.
   03/29/2010 gshakoby    Testing of Set/GetDriveState for non scalars in sim mode skiped, see comment in DPIN96MiscTestLIB.cp:432
   05/21/2010 jabbate     New API coverage added by Gagik on 05/01/10 but not listed in this README.txt document
   06/29/2010 hsun        Remove obsolete enum for Load mode.
   10/01/2010 tpetrov     Fixed a bogus constraints test. It doesn't affect execution on HW.
   06/14/2011 bwhite      Add this HUT to Phoenix HUT set.
   08/04/2011 gshakoby    Added per pin test for newly added PinM version of DIGITAL.GetConnectState(), ERT136642.
   02/12/2012 wfritzsc    Restore per-pin tests after simulator capability restored. SPR136667
   03/12/2012 fnguyen     Added variations of CompareState tests (ReadCompareState(), TestCompareState(), TestCompareStateSequential())
   06/01/2012 jimosley    Updated to test that non-existent resources are handled consistently between digital instruments.
   08/12/2012 fnguyen     Modified to use two DPIN96s (pin offset mapping test - ERT144001)
   09/12/2012 fnguyen     Added CompareState reverse tests.  Also removed debug prints.
   11/20/2012 jimosley    SPR 145745: Updated to test change to non-existent resources use model where non-existent minimum
                          constraint values are set to large magnitude negative number -UTL_VOID_VALUE to get them out of 
                          the way for Hardware Pin Type Constraint calculations.
   01/17/2013 jimosley	  Added CompareState Float test.
   04/25/2013 jimosley	  Added test to ensure load mode is update state of current range caches correctly (SPR 147778).
   06/02/2013 jimosley    Added DIGITAL_DRV_MODE_ON tests, and updated Testcase for changes to DIGITAL_CMP_MODE and DIGITAL_LD_MODE.
                          SPR 148050: Removed DIGITAL_CMP_STATE test form DEFAULTs Test since state is not defined on all DMD / DMDx testers.
   06/19/2013 jimosley    Verifying working with UDIG syntax.
   07/11/2013 jimosley    Fixed new tests added with DIGITAL_DRV_MODE_ON changes to work with change to defaults for DIGTIAL
                          DRV_MODE, DIGITAL_CMP_MODE, and DIGTAL_LOAD_MODE
   Apr 14, 2015 KG        Updated .una file to use Standard cal

   Supported Tester Models: D10
   Required HW: Two (2) DD1096_16 or DD1096_32 boards
   Required Load Board: None
   Associated Adapter Board(s): using "my_bd"
   Simulation Supported:

   API's Tested:
     /vobs/idrivers/digital/apps/DIGITAL.h
     Pin Modes
       DIGITAL.SetDriveMode
       DIGITAL.GetDriveMode
       DIGITAL.SetCompareMode
       DIGITAL.GetLoadMode
       DIGITAL.SetLoadMode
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
       DIGITAL.GetIohRange
       DIGITAL.SetIol
       DIGITAL.GetIol
       DIGITAL.GetIolRange
       DIGITAL.SetIohIol
       DIGITAL.SetVref (including VIHH)
       DIGITAL.GetVref (including VIHH)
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
     Connect
       DIGITAL.Connect
       DIGITAL.Disconnect
       DIGITAL.GetConnectState
     Miscellaneous
       DIGITAL.Initialize
       DIGITAL.GetConstraints 

   Instructions: run DPIN96MiscTestHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
