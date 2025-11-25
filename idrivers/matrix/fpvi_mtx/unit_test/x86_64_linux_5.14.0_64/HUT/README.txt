HUT's
-----
1. matrixFpviHUT.ut

   Purpose: Test negative, generic GDT properties, supported MATRIX APIs, 
   VI instrument connect, VI gang/stacking, and process events for FPVI.

   Created: 06/15/2023

   History:
   Date:      Name     Description of change
   ========== ======== =========================================================
   06/15/23   azunino  Created and updated for FPVI smart matrix
   06/27/23   azunino  Updated TestNegativeUnsupported and rewrote 
                       TestViStackGang to properly test MATRIX.
   
   Supported Tester: DMDx
   Required HW: FPVI in any supported slot
   Required Load Board (DMDx): N/A

   Instructions: run matrixFpviHUT.ut on tester
   There should be no error messages. All tests must pass.
