
List each HUT in this directory separately in this file:

HUT's
-----
1. pixelHUT.ut

   Purpose: Test all pixel addon APIs on Diamondx, including defaults
   Owner:   Denise Nguyen
   Created: 03/25/2018

   History:
   Date:       Name     Description of change
   ================================================
   03/25/2018  dnguyen    Created
   05/18/2022  ME	  SPR187307 - pixelHUT has a load error
   			  - Changed bracket placement in pixel.una so that adapterboard
			  two_pixels_per_site is no longer inside the pgAll pin group code

   Supported Tester: Phoenix
   Required HW: 1 PD1x or PD2x on DMDx system using default my_lb adapter board
                2 combine PDx on tester for using two_pixels_per_site adapter board
                 

   Supported Tester Models: DMDx
   Required Load Board: none

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (pixelLib.cpp)
     in the following tests:
     - Defaults
     - NoOp
     - Constraints
     - NegativeTests
     - VohVol: verify set and get vol/voh values
     - Pattern: test and verify all pattern related API works as expected
     - Fail: Force test pass and fail then compare expected with true hardware results
     - SPR181940: test force fail some pins on one pixel board out of 2 per site

   API's Tested:
     PDADD.SetVohVol()
     PDADD.SetVoh()
     PDADD.GetVoh()
     PDADD.SetVol()
     PDADD.GetVol()
     PDADD.AllocatePattern()
     PDADD.DeallocatePattern()
     PDADD.LoadPattern()
     PDADD.EnablePattern()
     PDADD.GetPatternResult()
     PDADD.ReadDatalogStates()
     PDADD.ReadDatalogString()
     PDADD.ReadFailCounter()
     PDADD.ReadExecCount()
     
   Limitations:

   Instructions:
     run pixelHUT.ut on tester
     There should be no error messages. All tests must pass.
