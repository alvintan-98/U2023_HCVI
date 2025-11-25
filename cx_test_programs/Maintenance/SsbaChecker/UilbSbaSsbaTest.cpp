// tests SBA dut bus and dual eeprom bus
// tests SSBA dut bus, dut sync bus trigger, relay switched dut analog bus, and dual eeprom bus
// if within a DMX or poky with a DMX interconnect load board, tests that remote dut power indication 
// is working correctly.

#include "TestExecApi.h"
#include "Chicklet.h"
#include "LbSupport.h"
#include "UilbDutSiteChecker.h"

#undef  AUTONUM
#define AUTONUM (-10000)

// This function is specific to the LB_CX_ILB, 974-0223
// but should also work on the LB_AMX_DC_ILB, 974-0282

static bool TestDutBus (UINT slot)	
{
	STEPREG	dataR;			/* #define_trace STEPREG unsigned short */
	bool            passFlag = true;
 

/* offset W/R
    0	  R		OVI 2 cbits 1-6
	1	  R		V15_CHECK1,2,3,4,5
	2	  R		V-15_CHECK1,2,3,4,5
	3	  R		V5_CHECK1,2,3,4
	4	  R		VSPARE_CHECK1,2,3,4,5
	5	  R/W	unused testpoints, 8 bits
	6
	7
	8
	9
	a     R/W	unused testpoints, 8 bits
*/

	////////////////////////////////////////////////////////
	// Test the Dut Bus

	sba->WriteDutBusRegister(0x5, 0xAA);
	sba->WriteDutBusRegister(0xA, 0x55);

	sba->ReadDutBusRegister (0x5, &dataR);
	dataR &= 0xAA;
   	passFlag &= tester->DLog(abs(AUTONUM), "DUT bus", dataR, 0xAA, 0xAA, U_HEX16, "W/R register 0x5", slot, 0);

	sba->ReadDutBusRegister (0xA, &dataR);
	dataR &= 0x55;
   	passFlag &= tester->DLog(AUTONUM, "DUT bus", dataR, 0x55, 0x55, U_HEX16, "W/R register 0xA", slot, 0);

	////////////////////////////////////////////////////////
	// Test the Power supply pins

	/* Check analog supplies +15, -15, +5 */
	sba->ReadDutBusRegister (0x1, &dataR);	/* V15 */
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "Dut Power Supply, J10 +15V Connections", dataR, 0x1F, 0x1F, U_HEX16, "CPLD", slot, 0);
    
    sba->ReadDutBusRegister (0x2, &dataR);	/* V-15 */
	dataR = ~dataR;
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "Dut Power Supply, J10 -15V Connections", dataR, 0x1F, 0x1F, U_HEX16, "CPLD", slot, 0);
    
    sba->ReadDutBusRegister (0x3, &dataR);	/* V5 */
	dataR &= 0xF;
   	passFlag &= tester->DLog(AUTONUM, "Dut Power Supply, J10 +5V Connections", dataR, 0xF, 0xF, U_HEX16, "CPLD", slot, 0);
    
    sba->ReadDutBusRegister (0x1, &dataR);	/* VSPARE */
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "Dut Power Supply, J10 VSPARE Connections", dataR, 0x0, 0x1F, U_HEX16, "CPLD", slot, 0);

	return passFlag;
} // end of TestDutBus()	

// The Sba/Ssba test is called for all SBA/SSBA slots (1,33,65,97)
// but slots 33,65,97 are probably redundant.
trumped_result UilbSbaSsbaTest(int InstSlot)
{
	bool            passFlag = true;
	TESTHEAD_SLOT_TYPE	thisBoard;

	thisBoard = GetBoardType (InstSlot);
	const char *boardName = StiInstrumentConfig::GetBoardTypeString(thisBoard);

	char titleString[64];
	snprintf(titleString, sizeof(titleString), "%s DUT IO Test", boardName);
	tester->DLogTestTitle(titleString);

	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
#ifdef   WIN32
		tester->DLogFailMessage(slot,0,0, "Loadboard Compatibility", "Failed");
		return Fail_result;
#else  /* WIN32 */
#if 0 
		tester->DLogTestMessage(1, "  Skipping %s - Wrong or Missing Loadboard", titleString);
		return Skipped_result;
#endif
#endif /* WIN32 */
	}

	trumped_result power_result = UilbDutPowerTest(InstSlot);
	passFlag = (power_result != Fail_result); // Skipped_result == pass

	snprintf(titleString, sizeof(titleString), "%s DUT Bus Test", boardName);
	tester->DLogTestSubtitle(titleString);

	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	if((lbType == LB_CX_ILB) || (lbType == LB_AMX_DC_ILB))
	{
		passFlag &= TestDutBus(InstSlot);
		return passFlag ? Pass_result: Fail_result;
	}

	////////////////////////////////////////////////////////
	// DUT data bus test for Chicklet-style loadboards
	// This test only uses the CPLD, it does not require a chicklet.

	const unsigned short    DATAWALKER = 4;
	const unsigned short    ADDR_RB    = 0;
	unsigned short          dataBack;
	unsigned short          dataTo;
	unsigned short          i;
	UCHAR                   byteFromPort;
	BOOL                    triggered;
	int                     data_bit;

	int testID = abs(AUTONUM);
	for (data_bit = 0, dataTo = 1; data_bit <= 7; data_bit++, dataTo <<= 1)
	{	
		char dataBit[64];
		snprintf(dataBit, sizeof(dataBit), "Data bit A%d", data_bit);
		sba->WriteDutBusRegister(InstSlot,DATAWALKER, dataTo);
		sba->ReadDutBusRegister(InstSlot, DATAWALKER,&dataBack);
		dataBack &= 0x00FF;
		passFlag &= tester->DLog(testID, "DUT Bus", dataBack, dataTo, dataTo, U_HEX16, dataBit, InstSlot, 0);
		testID = AUTONUM;
	}

	// since there are no register writes, no need to save the old content
	for (int addr_bit = 0, dataTo = 1; addr_bit <= 3; addr_bit++, dataTo <<= 1)
	{
		char addressBit[64];
		snprintf(addressBit, sizeof(addressBit), "Address bit A%d", addr_bit);
		// dummy read just to set address bits on dut bus, they are acquired by register read below
		sba->ReadDutBusRegister(InstSlot, dataTo, &dataBack); 
		// read back address bits from this register
		sba->ReadDutBusRegister(InstSlot, ADDR_RB, &dataBack); 
		dataBack &= 0x000F;
		passFlag &= tester->DLog(AUTONUM, "Dut Bus",
			dataBack, dataTo, dataTo, U_HEX16, addressBit, InstSlot, 0);
	}
	////////////////////////////////////////////////////////
	//SPR185411 This part checks I2C buses if it's working.
	//Use SSBA/SB3 and UILB/UILB2 to verify whether the I2C aux line can work.
	//SPR190407 This part of testing can only use the UILB/UILB2.
	//The EE2 of UILB_DI has been tested under the HPRF_DI checker, and it checked eight ThorBoxes.
	//So this part of testing isn't tested when using the UILB_DI.
	if(lbType == LB_EX_UILB || lbType == LB_EX_UILBII)
	{
		snprintf(titleString, sizeof(titleString), "%s DUT I2C Test", boardName);
		tester->DLogTestSubtitle(titleString);
		
		StiFlashHeader readAuxDut;
		StiFlashHeader writeAuxDut;
		//write init data
		writeAuxDut.Init();
		sba->WriteEEPromHeader(0, writeAuxDut, INV_EEPROM_DUT_AUX);//Aux
		//write test data "1"
		writeAuxDut.SetCompany("1");
		sba->WriteEEPromHeader(0, writeAuxDut, INV_EEPROM_DUT_AUX);//Aux
		//read data and compare read company data with write company data "1"
		sba->ReadEEPromHeader(0, readAuxDut, INV_EEPROM_DUT_AUX);
		if((strcmp(readAuxDut.GetCompany(), "1")) == 0) {
			dataBack = 1;
			dataTo = 1;
		}
		else {
			dataBack = 0;
			dataTo = 1;
		}
		//write init data and check with read data
		writeAuxDut.Init();
		sba->WriteEEPromHeader(0, writeAuxDut, INV_EEPROM_DUT_AUX);//Aux
		sba->ReadEEPromHeader(0, readAuxDut, INV_EEPROM_DUT_AUX);//Aux
		if((strcmp(writeAuxDut.GetCompany(), readAuxDut.GetCompany())) == 0) {
			dataBack &= 1;
			dataTo = 1;
		}
		else {
			dataBack &= 0;
			dataTo = 1;
		}
		passFlag &= tester->DLog(AUTONUM, "Check AUX EEprom (CLK2/SDA2) I2C Bus lines",
				dataBack, dataTo, dataTo, U_HEX16, "", InstSlot, 0);
	}


	////////////////////////////////////////////////////////
	// Skip the systems that do not support the SSBA Master Trigger circuitry
	// (Back plane connection to the DUT connectors) to the DUT.
	SYS_TYPE sysType = GetSysType();
	if((sysType == SYS_CX) || (sysType == SYS_MX20C) || (sysType == SYS_RX))
	{
		return passFlag ? Pass_result: Fail_result;
	}

	// Sync Bus is SSBA only (does not exist on SBA).
	if (GetBoardType(InstSlot) == TH_SLOT_SSBA)
	{
		// Test the DUT sync bus
		tester->DLogTestSubtitle("DUT Sync Bus SSBA master trigger");

		int chickletSlot = instrumentSlotToLbSlot(InstSlot);
		bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
		if (!chickletOK) {
			tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
			return Fail_result;
		}

		Chicklet Ilbtm(chickletSlot);
		Ilbtm.WritePort(IO_BIT_0, OFF); // LED On

		SYNCBUS_LINE SyncLine = SYNCBUS_LINE_1;

		// Test the dut sync bus
		// Initialize the DUT sync bus in preparation for test
		// Cadence "initizalize cx sync..."
		for (i=0; i<OEM_CAGES; i++)
		{
			sba->SyncBusInit(SbaSlotForCageSlot(i * OEM_TESTHEAD_SLOTS));
		}

		Ilbtm.WritePort(IO_BIT_1, OFF); // switches on MAX9157E differential receiver

		// DUT SYNC SBA MASTER 
		Ilbtm.WritePort(IO_BIT_5, OFF); // switches on MAX9157E differential receiver
		Ilbtm.WritePort(IO_BIT_2, OFF); // Set direction of differential receiver so the SBA is master and ILBTm is slave

		// Cadence "connect cx system sync1 to drive dut line"
		sba->DutSiteReceiveSysSyncBusLine(InstSlot, SyncLine);

		Ilbtm.WritePort(IO_BIT_5, OFF); 
		Ilbtm.WritePort(IO_BIT_5, ON);			// clears indication on ILBTM
		Ilbtm.ReadPort (&byteFromPort); 		// check for no indication
		byteFromPort &= 0x40;
		passFlag &= tester->DLog(AUTONUM, "DUT Sync bus: expect no trigger",
			byteFromPort, 0x00, 0x00, U_HEX16, "", InstSlot, 0);

		if(0)	// Commented out until hardware modification - test works in hardware, software can't show it
		{
		  // Cadence "generate cx sync1 trigger"
		  // (perhaps Cadence "set cx seq output trigger sync1" and another statement or two)
		  sba->GenerateSysSyncBusCPUTrigger(SyncLine);
//		  sba->SyncBusCPUTrigger(InstSlot, SyncLine);	// maybe this, plus another call? (can't read port while sequencer runs)

		Ilbtm.ReadPort (&byteFromPort); 		// check for no indication
		byteFromPort &= 0x40;
		passFlag &= tester->DLog(AUTONUM, "DUT Sync Bus SSBA master CPU trigger",
			byteFromPort, 0x40, 0x40, U_HEX16, "", InstSlot, 0);
		} // end if(0)

		// DUT SYNC SBA SLAVE
		// SET SSBA upto be a slave
		// Cadence "initialize cx sync"
		for (i=0; i<OEM_CAGES; i++)
		{
			sba->SyncBusInit(SbaSlotForCageSlot(i * OEM_TESTHEAD_SLOTS));
		}

		// Cadence "disconnect cx cpu trigger from sync1"
		sba->CPUTriggerDisableSysSyncBusLine(SyncLine);

		// Cadence "connect cx sync..."
		sba->SeqTriggerReceiveSysSyncBusLine(SyncLine);

		// Cadence "connect cx [cage |0..3|] dut line to drive with clock system sync1"
		sba->DutSiteDriveSysSyncBusLine(InstSlot, SyncLine, SBA_DUT_TRIGGER_CLK);	// Expect DUT to provide SyncBus clock as well as trigger

		Ilbtm.WritePort(IO_BIT_2, ON);   	// Set direction of differential receiver so the SBA is Slave and ILBTM is master
		Ilbtm.WritePort(IO_BIT_3, OFF); 	// clear dut_sync_T

		// Be sure to clear trigger indication on SSBA
		// Cadence "reset cx sync1 trigger detect"
		sba->ResetSeqTrigger(InstSlot, SyncLine);

		Ilbtm.WritePort(IO_BIT_4, OFF); //  dut_sync_T 
		for (i=0; i<5; i++) // i don't know if there are pipelines, if there are not omit the loop later
		{	
			Ilbtm.WritePort(IO_BIT_4, ON); 
			Ilbtm.WritePort(IO_BIT_4, OFF); 
		}

		// Check to make sure no indication was indicated on the SSBA
		// Cadence "read cx sync1 trigger detect into detected..."
		// To be done in R14.2.1 - commented out for R14.1.0 (PTK)
		if(0)
		{
		triggered = sba->IsSyncBusTriggered(InstSlot, SyncLine);
		passFlag &= tester->DLog(AUTONUM, "Unexpected trigger from DUT Trig Line",
			triggered, FALSE, FALSE, U_BOOL, "", InstSlot, 0);
		}

		Ilbtm.WritePort(IO_BIT_3, ON); // set dut_sync_T 
		for (i=0; i<5; i++) // i don't know if there are pipelines, if there are not omit the loop later
		{	
			Ilbtm.WritePort(IO_BIT_4, ON); 
			Ilbtm.WritePort(IO_BIT_4, OFF); 
		}

		// Check to make sure indication was indicated on the SSBI
		// Cadence "read cx sync1 trigger detect into detected..."
		triggered = sba->IsSyncBusTriggered(InstSlot, SyncLine);
		passFlag &= tester->DLog(AUTONUM, "Expected trigger from DUT Trig Line",
			triggered, TRUE, TRUE, U_BOOL, "", InstSlot, 0);

		Ilbtm.WritePort(0xFF); // Disable all Instrument chicklet signals

		// Clean up SyncBus State before exiting
		// Cadence "initialize cx sync..."
		for (i=0; i<OEM_CAGES; i++)
		{
			sba->SyncBusInit(SbaSlotForCageSlot(i * OEM_TESTHEAD_SLOTS));
		}
	}

	// tests DUT power indication on DX systems for either SBA or SSBA only in factory mode
	// DUTPWR_BLACKOUT feature is only on LB_DX_DC_UILB (974-0076, 912-0266)

	if ((sysType == SYS_DMX) && (lbType == LB_DX_DC_UILB) && tester->GetModeVarBool("FactoryTestMode"))
	{
		tester->DLogTestMessage(0, "DUT Power Indicator Blackout Test");

		// Before writing to DUTPWR_BLACKOUT, DUTPWRDET should be high == DutSitePowerOn
		BOOL powerOn = !tester->IsDutSiteOff();

		bool testPass = tester->DLog(AUTONUM, "DUT power indicator Initial State",
			powerOn, TRUE, TRUE, U_BOOL, "", InstSlot, 0);
		if ( !testPass) {
			passFlag &= testPass;
			tester->DLogTestMessage(1, "Check that the SBA dut extender jumper is installed (set to remote sense)");
		}

		// Setting Set DUTPWR_BLACKOUT low should turn off the DUTPWRDET readback,
		// causing tester->IsDutSiteOff() to return true for 4 seconds.
		// (actual power does not go off, just the indicator).
		// This depends on the SBA extender card jumper which must be set to remote
		//
		Chicklet LbChicklet(0);
		LbChicklet.WritePort(IO_BIT_1, OFF); // DUTPWR_BLACKOUT on (low = blackout)

		powerOn = !tester->IsDutSiteOff();
		// End the blackout as soon as possible.
		LbChicklet.WritePort(IO_BIT_1, ON);  // DUTPWR_BLACKOUT off (high = normal)

		testPass = tester->DLog(AUTONUM, "DUT power indicator after DUTPWR_BLACKOUT",
			powerOn, FALSE, FALSE, U_BOOL, "", InstSlot, 0);
		if ( !testPass) {
			passFlag &= testPass;
			tester->DLogTestMessage(1, "DUT power indicator was shutdown by DUTPWR_BLACKOUT but the SBA still indicates power On");
			tester->DLogTestMessage(1, "Check that the SBA dut extender card is set to remote sense.");
		}

		// Wait up to 10 seconds for the indicator to come back on.
		int powerCount = 0;
		while ( !powerOn && (powerCount < 10000))
		{
			powerOn = !tester->IsDutSiteOff();
			WaitmSec(10);
			powerCount += 10;
		}

		// That should have been more than enough time to charge the capacitor.

		testPass = tester->DLog(AUTONUM, "DUT power indicator recovery",
			powerOn, TRUE, TRUE, U_BOOL, "", InstSlot, 0);
		if ( !testPass)
		{
			passFlag &= testPass;
			tester->DLogTestMessage(1, "DUT power indicator did not recover after DUTPWR_BLACKOUT");
			tester->DLogTestMessage(1, "Check loadboard DUTPWRDET circuit");
		}

		// Convert to double so that Cpk can be computed.
		double Count_in_seconds = powerCount / 1000.0;
		passFlag &= tester->DLog(AUTONUM, "Loadboard DUTPWRDET recovery time",
			Count_in_seconds, 0.2, 10.0, U_s, "", InstSlot, 0);

		// Wait another 4 seconds for the capacitor to fully recharge
		powerCount = 4000;
		WaitmSec(powerCount);

		LbChicklet.WritePort(0xFF);     // Turn off all chicklet signals
	}

	return passFlag ? Pass_result: Fail_result;

}	/* end UilbSbaSsbaTest() */

