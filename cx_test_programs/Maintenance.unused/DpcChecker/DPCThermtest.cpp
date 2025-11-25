// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCThermtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module simply reads the thermometer and verifies the temperature is between 1C and 100C.
// |
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B  Created template  
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCThermtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Temperature");

    char	test_name_buff[128];
    BOOL	testPassed = TRUE;
    double 	temperature,
            min_temp_value = 1.0,
            max_temp_value = 100.0;

    sprintf ( test_name_buff, "DPC Temperature Test");

    temperature = ddp->ReadTemperature(slot);
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, temperature, min_temp_value, max_temp_value, U_deg_C, NULL, slot, 0);

    return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCThermtest

