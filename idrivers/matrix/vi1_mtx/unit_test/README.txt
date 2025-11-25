
HUT's
-----
1. matrixVi1HUT.ut

   Purpose: Test MATRIX APIs for VI1x

   Created: 05/15/2018

   History:
   Date:      Name     Description of change
   ========== ======== =========================================================
   05/15/18   aday     Created and updated for VI1x matrix checks
   11/16/18   tlamson  SPR174166 Add workaround for MATRIX.GetConnectState and mtxPM->ReadProperty for UTL_MATRIX_RELAY_STATE_STRUCT
   
   Supported Tester: DxV, DMDx (for engineering, non-SQA configs)
   Required HW: VI1x in any supported slot
   Required Load Board (DxV): SQA DxV Fixture; Part Number 979-1706 
                              (containing 974-1717 Shark Fin VI1x SQA Jig)
   Required Load Board (DMDx): 974-1717 Shark Fin VI1x SQA Jig (for engineering, non-SQA configs)

   Instructions: run matrixVi1HUT.ut on tester
   There should be no error messages. All tests must pass.

HUT's
-----
1. matrixVi1Gang2HUT.ut

   Purpose: Test MATRIX APIs for VI1x in ganged by 2 mode

   Created: 06/04/2018

   History:
   Date:      Name     Description of change
   ========== ======== =========================================================
   06/04/2018 dlam     Created
   
   Supported Tester: DxV, DMDx (for engineering, non-SQA configs)
   Required HW: VI1x in any supported slot
   Required Load Board (DxV): SQA DxV Fixture; Part Number 979-1706 
                              (containing 974-1717 Shark Fin VI1x SQA Jig)
   Required Load Board (DMDx): 974-1717 Shark Fin VI1x SQA Jig (for engineering, non-SQA configs)

   Instructions: run matrixVi1Gang2HUT.ut on tester
   There should be no error messages. All tests must pass.
