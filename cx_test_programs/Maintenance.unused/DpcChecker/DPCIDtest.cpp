// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCIDtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to read the board ID.
// |
// |				The test simply reads and verifies the board ID.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCIDtest(int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Board ID");

    char            test_name_buff[128];
    unsigned short  reg_read, 
                    board_id;
    int			    test_status = CCV_PASSED;
    PBoardRegDef	regAddr;

    sprintf (test_name_buff, "DPC Board ID");

	reg_read = GETREG (dpc, slot, DPC_SBI_BDID);
	board_id = (reg_read & 0x03FFF);

    regAddr  = GETADDR ( dpc, slot, DPC_SBI_BDID );
    test_status &= tester->DLog(DPCCK_AUTONUM, test_name_buff, board_id, 
                       DPC_BOARD_ID, DPC_BOARD_ID, U_INT, NULL, slot, 0);

	return test_status ? CCV_PASSED : CCV_FAILED;
} // Board_id_test
