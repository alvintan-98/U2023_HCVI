/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

#include "CheckHvdp.h"

BOOL TestRelay_Control_Reg( UINT slot);

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		HVDP TestFPGA
//
// PARAMETERS:		Slot Number
//
// RETURN VALUE:	None
//
// PURPOSE:			Verifies that the FPGA revision number is within acceptable range 
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
CCV_STATE TestFPGA (UINT slot)
{
  STEPREG fpgaRev;

	bool testPassed = true;
	hvdp->ReadRegister (slot, HVDP_INVENTORY_EEPROM, &fpgaRev);
	testPassed &= tester->DLog(AUTONUM, "HVDP CPLD Revision", fpgaRev, 0x0001, 0x00FF, U_HEX16,"",slot,0);
	testPassed &= TestRelay_Control_Reg(slot);

	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		HVDP TestRelay_Control_Reg
//
// PARAMETERS:		Slot Number and Dlog Number
//
// RETURN VALUE:	None
//
// PURPOSE:			Test BUS Relay Control Register
//					Verifies that data written into the BUS Relay Control 
//					register can be correctly read
//					- 0 is pass through each bit starting from the lsb
//					- all connection modes are tested
//					- patterns are written and read
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
BOOL TestRelay_Control_Reg( UINT slot)
{
	//		Test BUS Relay Control Register
  char			buff[128];
  char			comment[128];
  STEPREG		regWrite, regRead, temp;
  BOOL			passFlag  = TRUE;
  int			i, channel, offset;

	hvdp->ReadRegister ( slot, OUTPUT_ENABLE_REGISTER, &regRead);
	sprintf (buff, "Output Enable Register");
	sprintf (comment, "Address 0x%04X", OUTPUT_ENABLE_REGISTER);
	int testID = AUTONUM;
	passFlag &= tester->DLog (testID, buff, regRead,0x0001,0x0001,U_HEX16,comment,slot,0);

	//	Test individual bits in Register 0x0011
	sprintf (buff, "Cal and Analog Relay Control Register");
	sprintf (comment, "Address 0x%04X", RELAY_CONTROL_REGISTER);
	hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regRead);	// Read Original Content in 0x0011
	temp = regRead;
	regWrite = 0xFEFF;
	testID = abs(2*AUTONUM);
	for (i = 7; i >= 0; i = i - 1)
	{
		regWrite = (regWrite >> 1);
		hvdp->WriteRegister( slot, RELAY_CONTROL_REGISTER, regWrite);
		hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regRead);
		passFlag &= tester->DLog (testID, buff,
			regRead, regWrite&0xFF, regWrite&0xFF, U_HEX16, comment,slot,0);
		testID = AUTONUM;
	}
	hvdp->WriteRegister ( slot, RELAY_CONTROL_REGISTER, temp); // Restore Original Contents.

	//	Test individual bits in Registers 0x0100 to 0x010F
	sprintf (buff, "Channel Relay Control Register");
	for (channel = 1, offset = 0x0100; channel <= 16; channel = channel + 1, offset++)
	{
		sprintf (comment, "Address 0x%04X",offset);
		hvdp->ReadRegister( slot, offset, &regRead);	// Read Original Content in Register
		temp = regRead;
		regWrite = 0xFEFF;
		testID = abs(10*AUTONUM);
		for (i = 7; i >= 0; i = i - 1) {
			regWrite = (regWrite >> 1);
			hvdp->WriteRegister( slot, offset, regWrite);
			hvdp->ReadRegister ( slot, offset, &regRead);
			passFlag &= tester->DLog (testID, buff, regRead, regWrite&0xFF, regWrite&0xFF, U_HEX16, "", slot,channel);
			testID = AUTONUM;
		}
		hvdp->WriteRegister ( slot, offset, temp); // Restore Original Contents.
	}

	return passFlag;
}
