/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

extern	Hvdp		*hvdp;

// Local Utilities

//BOOL HVDP_Bus_Relay_Test (DDP_PIN_RELAY	relay, DDP_RELAY_STATE state, UINT slot);
//BOOL HVDP_Bus_RelayState_Test (int PinNum, DDP_PIN_STATE relay_state, UINT slot);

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
void TestRelay_Control_Reg( UINT slot, int dlogNumber)
{
	//		Test BUS Relay Control Register
  char			*testName = "Hvdp BUS Relay Control Register";
  char			buff[128];
  char			comment[128];
  STEPREG		regWrite, regRead, temp;
  int			passFlag  = TRUE;
  int			pinNum;
  int			i, channel, offset;
  HVDP_MODE		Mode;

	tester->DLog (AUTONUM, testName, "Test Started...");
	hvdp->ReadRegister ( slot, OUTPUT_ENABLE_REGISTER, &regRead);
	sprintf (buff, "Verify Register Output Enable");
	passFlag &= tester->DLog (AUTONUM, buff, regRead,0x0001,0x0001,U_HEX16,"Register OK for Read/Write");
	hvdp->WriteRegister ( slot, RELAY_CONTROL_REGISTER, CONNECT_RELAY_OPEN); // Open  all relays

	//	Test individual bits in Register 0x0011
	sprintf (buff, "Testing Relay Control Register @ Address");
	passFlag &= tester->DLog (AUTONUM, buff, RELAY_CONTROL_REGISTER,0x0011,0x0011,U_HEX16,"Analog & Cal Bus Relays Addr Verified.");
	hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regRead);	// Read Original Content in 0x0011
	temp = regRead;
	regWrite = 0xFEFF;
	for (i = 7; i >= 0; i = i - 1) {
		sprintf (buff, "      - Testing Bit %d in Reg 0x%X",i,RELAY_CONTROL_REGISTER);
		sprintf (comment, "      - Data Bit %d in Reg 0x%X OK",i,RELAY_CONTROL_REGISTER);
		regWrite = regWrite >>= 1;
		hvdp->WriteRegister( slot, RELAY_CONTROL_REGISTER, regWrite);
		hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regRead);
		passFlag &= tester->DLog (AUTONUM, buff, regRead,regWrite&0xFF,regWrite&0xFF,U_HEX16, comment);
	}
	hvdp->WriteRegister ( slot, RELAY_CONTROL_REGISTER, temp); // Restore Original Contents.
	sprintf (buff, "Test Relay Control Register @ Address");
	passFlag &= tester->DLog (AUTONUM, buff, RELAY_CONTROL_REGISTER,0x0011,0x0011,U_HEX16,"Test Completed.");

	//	Test individual bits in Registers 0x0100 to 0x010F
	channel = 1;
	offset	= 0x0100;
	for (channel = 1; channel <= 16; channel = channel + 1) {
		sprintf (buff, "Test CH %d Relays Control Register @ Address", channel);
		sprintf (comment, "Start Testing Channel %d Relay Control Register", channel);
		passFlag &= tester->DLog (AUTONUM, buff, offset,offset,offset,U_HEX16,comment);
		hvdp->ReadRegister ( slot, offset, &regRead);	// Read Original Content in Register
		temp = regRead;
		regWrite = 0xFEFF;
		for (i = 7; i >= 0; i = i - 1) {
			sprintf (buff, "      - Testing Bit %d in Reg 0x%X, ( CH %d )",i,offset,channel);
			sprintf (comment, "      - Data Bit %d in Reg 0x%X OK",i,offset);
			regWrite = regWrite >>= 1;
			hvdp->WriteRegister( slot, offset, regWrite);
			hvdp->ReadRegister ( slot, offset, &regRead);
			passFlag &= tester->DLog (AUTONUM, buff, regRead,regWrite&0xFF,regWrite&0xFF,U_HEX16, comment);
		}
		hvdp->WriteRegister ( slot, offset, temp); // Restore Original Contents.
		sprintf (buff, "Test CH %d Relays Control Register @ Address", channel);
		passFlag &= tester->DLog (AUTONUM, buff, offset,offset,offset,U_HEX16,"Test Completed.");
		offset = offset + 1;
	}

/*	// Test API call
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_DUT_LOAD, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS4, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS4, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS3, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS3, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS2, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS2, DDP_RELAY_OPEN, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS1, DDP_RELAY_CLOSE, slot);
	passFlag &= HVDP_Bus_Relay_Test (HVDP_CONNECT_ABUS1, DDP_RELAY_OPEN, slot);
	hvdp->BoardInit (slot);
	for (pinNum = 0; pinNum < NUMBER_OF_PINS;pinNum++) {
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_DRV_CLOSE, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_DRV_OPEN, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_ABUS1_CLOSE, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_ABUS1_OPEN, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_ABUS3_CLOSE, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_ABUS3_OPEN, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_PMU_CLOSE, slot);
		passFlag &= HVDP_Bus_RelayState_Test (pinNum+1,DDP_DUT_PMU_OPEN, slot);
	}
	ddp->ClearRelays();
	hvdp->BoardInit (slot);
}

BOOL HVDP_Bus_Relay_Test (DDP_PIN_RELAY	relay, DDP_RELAY_STATE state, UINT slot)
{
  char				buff[128];
  BOOL				passFlag = TRUE;
  unsigned short	reg_check;
  STEPREG			regRead;

	if (state == DDP_RELAY_CLOSE)
		ddp->PinRelay ("AllPins", relay, DDP_RELAY_CLOSE);
	else
		ddp->PinRelay ("AllPins", relay, DDP_RELAY_OPEN);
	hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regRead);
	switch (relay) {
	case HVDP_CONNECT_DUT_LOAD:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_DUT_LOAD;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_CAL_FORCEL:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_CAL_FORCEL;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_CAL_FORCEH:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_CAL_FORCEH;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_ABUS4:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_ABUS4;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_ABUS3:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_ABUS3;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_ABUS2:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_ABUS2;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	case HVDP_CONNECT_ABUS1:
		if (state == DDP_RELAY_CLOSE)
			reg_check = CONNECT_ABUS1;
		else
			reg_check = CONNECT_RELAY_OPEN;
		break;
	default:
		break;
	}
	sprintf (buff, "    REGISTER At 0x%x", RELAY_CONTROL_REGISTER);
	passFlag = tester->DLog (AUTONUM, buff, regRead,reg_check,reg_check,U_HEX16);
	hvdp->WriteRegister ( slot, RELAY_CONTROL_REGISTER, CONNECT_RELAY_OPEN); // Open  all relays
	return passFlag;
}

// HVDP Mode is set to BYPASS
BOOL HVDP_Bus_RelayState_Test (int PinNum, DDP_PIN_STATE relay_state, UINT slot)
{
  char				buff[128];
  BOOL				passFlag = TRUE;
  unsigned short	reg_check;
  STEPREG			regReadCtrl,regReadPin;

	sprintf (buff,"%d",PinNum);
	ddp->PinRelayState (buff, relay_state);
	hvdp->ReadRegister ( slot, RELAY_CONTROL_REGISTER, &regReadCtrl);
	hvdp->ReadRegister ( slot, PIN_CONTROL_BASE + (PinNum-1), &regReadPin);
	regReadPin = (regReadPin << 8) + regReadCtrl;
	switch (relay_state) {
	case DDP_DUT_DRV_CLOSE:
		reg_check = 0xF9FF;
		break;
	case DDP_DUT_DRV_OPEN:
		reg_check = 0xFFFF;
		break;
	case DDP_DUT_ABUS1_CLOSE:
		reg_check = 0xEBFE;
		break;
	case DDP_DUT_ABUS1_OPEN:
		reg_check = 0x3FFF;
		break;
	case DDP_DUT_ABUS3_CLOSE:
		reg_check = 0xEBFB;
		break;
	case DDP_DUT_ABUS3_OPEN:
		reg_check = 0x3FFF;
		break;
	case DDP_DUT_PMU_CLOSE:
		reg_check = 0x39FF;
		break;
	case DDP_DUT_PMU_OPEN:
		reg_check = 0x3FFF;
		break;
	default:
		break;
	}
	sprintf (buff, "    REGISTER At 0x%x", RELAY_CONTROL_REGISTER);
	passFlag = tester->DLog (AUTONUM, buff, regReadPin,reg_check,reg_check,U_HEX16);
	hvdp->WriteRegister ( slot, RELAY_CONTROL_REGISTER, CONNECT_RELAY_OPEN); // Open  all relays
	return passFlag;
*/
}
