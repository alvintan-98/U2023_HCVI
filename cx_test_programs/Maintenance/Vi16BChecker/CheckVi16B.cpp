// Copyright (c) 2005 LTX Inc.
// All Rights Reserved



#include "LbSupport.h"
#include "CheckVi16B.h"

#include "Ovi/OviIDriver.h"

#ifndef    WIN32
#include <Multipliers.h>        // For mA, uA, etc.  Should be last #include
#endif /* !WIN32 */


static CCV_STATE g_calibrationState = CCV_NONE;

bool g_passFlag = FALSE;

static double g_gB;  // global guard band

bool TestBEEProm (UINT slot)
{
	BOOL passFlag = TRUE;
//	int minRev = 5;  // VI16 only, not the VI16B

//	tester->DLogTestTitle("Vi16B EEPROM Test");
	ovi->BoardInit (slot);
	WaitmSec (10);

	StiFlashHeader eeprom;
	if (ovi->ReadEEPromHeader (slot, eeprom) == STISTATUS_ERROR)
	{
		tester->DLogFailMessage(slot, 0, AUTONUM, "ID EEPROM", "NOT PROGRAMMED");
		passFlag = FALSE;
	}
	else 
	{
		LbLogHeader(slot, "Vi16B", eeprom);
//		passFlag &= tester->DLog (AUTONUM, "Hardware Revision", atoi(eeprom.GetBoardRevision ()), minRev, 99, U_INT, NULL, slot, 0);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBThermometer (UINT slot)
{
	BOOL passFlag = TRUE;
	double l_lim = 10.0, u_lim = 70.0;

	tester->DLogTestTitle("Vi16B Temperature Check");
	if (tester->GetGParmBool ("FactoryTestMode"))
	{
		l_lim = 18.0;
		u_lim = 30.0;
	}

	ovi->InitDtt (slot);

	double temp = ovi->ReadTemperature (slot); 
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Temperature", temp, l_lim, u_lim, U_deg_C, NULL, slot, 0);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBFPGA (UINT slot)
{
	BOOL passFlag = TRUE;
    int minRev = 13, maxRev = 255;

	STEPREG fpgaRev = ovi->ReadInterfaceFpgaRev (slot);

	tester->DLogTestTitle("Vi16B FPGA Revision");
    passFlag &= tester->DLog (VI16BCHK_AUTONUM, "FPGA", fpgaRev, minRev, maxRev, U_INT, "Revision Test", slot, 0);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBReadbackRegs (UINT slot)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata, waddr;
	int i, j, k, num_bits[13], tst_reset[13];
	const char* reg_name[13];
	WORD addr[13];           

    tester->DLogTestTitle("Vi16B Readback Reg Diagnostics (Factory)");

	reg_name[0] = "Step Sync Bus Reg";
	addr[0] = VI_SYNCBUS_CONTROL;  // 0x08
	num_bits[0] = 16;
	tst_reset[0] = 1;

	reg_name[1] = "Delay Value Reg";
	addr[1] = AVERAGE_DELAY;  // 0x0b
	num_bits[1] = 16;
	tst_reset[1] = 0;

	reg_name[2] = "Average Number Reg";
	addr[2] = AVERAGE_NUMBER;  // 0x0c
	num_bits[2] = 16;
	tst_reset[2] = 0;

	reg_name[3] = "Data Acquisition Reg";
	addr[3] = MUX_CONTROL_REGISTER;  // 0x0e
	num_bits[3] = 16;
	tst_reset[3] = 1;

	reg_name[4] = "Board Power Test Reg";
	addr[4] = TMUX_DIAG;  // 0x4f
	num_bits[4] = 16;
	tst_reset[4] = 0;

//

	reg_name[5] = "Force Relay Control Reg";
	addr[5] = FORCE_RELAYS;  // 0x48;
	num_bits[5] = 16;
	tst_reset[5] = 1;

	reg_name[6] = "Sense Relay Control Reg";
	addr[6] = SENSE_RELAYS;  // 0x49;
	num_bits[6] = 16;
	tst_reset[6] = 1;

	reg_name[7] = "Cal Bus Relay Control Reg";
	addr[7] = CALIBRATION_RELAYS;  // 0x4a;
	num_bits[7] = 16;
	tst_reset[7] = 1;

	reg_name[8] = "Analog Bus Relay Control Reg";
	addr[8] = ANALOG_BUS_RELAYS;  // 0x4c;
	num_bits[8] = 7;
	tst_reset[8] = 1;

//

	reg_name[9] = "Chans 1-4 Clamp Reg";
	addr[9] = CLAMP_DAC_BASE;  // 0x70;
	//num_bits[11] = 16;
	//tst_reset[11] = 0;

	reg_name[10] = "Chans 5-8 Clamp Reg";
	addr[10] = CLAMP_DAC_BASE + 0x1;  // 0x71;
	//num_bits[12] = 16;
	//tst_reset[12] = 0;

	reg_name[11] = "Chans 9-12 Clamp Reg";
	addr[11] = CLAMP_DAC_BASE + 0x2;  // 0x72;
	//num_bits[13] = 16;
	//tst_reset[13] = 0;

	reg_name[12] = "Chans 13-16 Clamp Reg";
	addr[12] = CLAMP_DAC_BASE + 0x3;  // 0x73;
	//num_bits[14] = 16;
	//tst_reset[14] = 0;

	ovi->BoardInit (slot);
	WaitmSec (10);

	ovi->WriteRegister (slot, BOARD_ID, ~0x0401);
	ovi->ReadRegister (slot, BOARD_ID, &rdata);
	sprintf (comment, "Addr 0x%x", BOARD_ID);
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Board ID Reg", rdata, 0x0401, 0x0401, U_HEX16, comment, slot, 0);

	sprintf (comment, "Addr 0x%x, Reset", VI_CONTROL_STATUS); 
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata);  // 0x9
	rdata &= 0x05ff;  // mask out non registered bits except for Meas Busy 
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Board Control and Status Reg", rdata, 0x0003, 0x0003, U_HEX16, comment, slot, 0);

	WORD c_s_reg[9] = {0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080, 0x0100};	
	for (i = 0; i < 9; i++)  // Board Control and Status Register
	{
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, c_s_reg[i]);  // 0x9
		ovi->ReadRegister  (slot, VI_CONTROL_STATUS, &rdata);  // 0x9
		rdata &= 0x45ff;  // mask out unregistered bits except for Clamp Dac Busy and Meas Busy
		sprintf (comment, "Slot %d, Addr 0x%x", slot, VI_CONTROL_STATUS);  // 0x9, %d 
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Board Control and Status Reg", rdata, c_s_reg[i], c_s_reg[i], U_HEX16, comment, slot, 0);
	}

	ovi->BoardInit (slot);
	WaitmSec (10);

	for (i = 0; i < 5; i++)  // for each non-relay R/W register
	{
		sprintf (comment, "Addr 0x%x", addr[i]);

		for (j = 0, wdata = 0x1; j < num_bits[i]; j++, wdata = wdata<<1) // for each bit
		{
			ovi->WriteRegister (slot, addr[i], wdata);
			ovi->WaituSec (10);  // needed for Force DAC Chan 1/2 registers
			ovi->ReadRegister (slot, addr[i], &rdata);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, wdata, wdata, U_HEX16, comment, slot, 0);
		}

		if (tst_reset[i] == 1)
		{
			sprintf (comment, "Addr 0x%x, Reset", addr[i]); 
			ovi->WriteRegister (slot, addr[i], 0xffff);
			ovi->WaituSec (10);  // needed for Force DAC Chan 1/2 registers
			ovi->BoardInit (slot);
			WaitmSec (10);
			ovi->ReadRegister (slot, addr[i], &rdata);

            // Need 2 different test id's, one for each case
            if (addr[i] == MUX_CONTROL_REGISTER)
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, 0x8E00, 0x8E00, U_HEX16, comment, slot, 0);
			else
				passFlag &= tester->DLog (VI16BCHK_AUTONUM*2, reg_name[i], rdata, 0, 0, U_HEX16, comment, slot, 0);
		}
		else
			ovi->WriteRegister (slot, addr[i], 0);
	}

	WORD c_c_reg[8] = {0xf9e8, 0xf9ee, 0xf9e2, 0xf96a, 0xf8ea, 0xfbea, 0xb9ea, 0x79ea};	
	for (i = 0, waddr = CHANNEL_CONTROL_BASE; i < 16; i++, waddr++)  // Channel Control (1:16) Registers, 0x50-0x5f
	{
		sprintf (comment, "Addr 0x%x", waddr);

		for (j = 0; j < 8; j++) // for all 8 bits
		{
			ovi->WriteRegister (slot, waddr, c_c_reg[j]);
			ovi->ReadRegister (slot, waddr, &rdata);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Channel Control (1:16) Reg", rdata, c_c_reg[j], c_c_reg[j], U_HEX16, comment, slot, i+1);
		}

		sprintf (comment, "Addr 0x%x, Reset", waddr);
		ovi->BoardInit (slot);
		ovi->ReadRegister (slot, waddr, &rdata);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Channel Control (1:16) Reg", rdata, 0xF9EA, 0xF9EA, U_HEX16, comment, slot, i+1);
	}

	for (i = 0, waddr = 0x60; i < 16; i++, waddr++)  // Force DAC Channel (1:16) Registers
	{
		sprintf (comment, "Addr 0x%x", waddr);

		for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for all 16 bits
		{
			ovi->WriteRegister (slot, waddr, wdata);
			ovi->ReadRegister (slot, waddr, &rdata);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Force DAC Channel (1:16) Reg", rdata, wdata, wdata, U_HEX16, comment, slot, i+1);
		}

		ovi->WriteRegister (slot, waddr, 0x7fff);
		ovi->BoardInit (slot);
		ovi->ReadRegister (slot, waddr, &rdata);
		sprintf (comment, "Addr 0x%x, Reset", waddr);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Force DAC Channel (1:16) Reg", rdata, 0x8000, 0x8000, U_HEX16, comment, slot, i+1);
	}

	// address bus testing
	for (i = 0, waddr = 0x60, wdata = 0; i < 16; i++, waddr++, wdata++)  // Force DAC Channel (1:16) Registers
		ovi->WriteRegister (slot, waddr, wdata);

	for (i = 0, waddr = 0x60, wdata = 0; i < 16; i++, waddr++, wdata++)  // Force DAC Channel (1:16) Registers
	{
		sprintf (comment, "Addr 0x%x, Addr Test", waddr);
		ovi->ReadRegister (slot, waddr, &rdata);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Force DAC Channel (1:16) Reg", rdata, wdata, wdata, U_HEX16, comment, slot, i+1);
	}

	ovi->BoardInit (slot);

	for (i = 0, waddr = 0x80; i < 16; i++, waddr++)  // Common Mode DAC Channel (1:16) Registers
	{
		sprintf (comment, "Addr 0x%x", waddr);

		for (j = 0, wdata = 0x10; j < 12; j++, wdata = wdata<<1) // for 12 upper bits
		{
			ovi->WriteRegister (slot, waddr, wdata);
			ovi->ReadRegister (slot, waddr, &rdata);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "CM DAC Channel (1:16) Reg", rdata, wdata, wdata, U_HEX16, comment, slot, i+1);
		}

		ovi->WriteRegister (slot, waddr, 0x7fff);
		ovi->BoardInit (slot);
		ovi->ReadRegister (slot, waddr, &rdata);
		sprintf (comment, "Addr 0x%x, Reset", waddr);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "CM DAC Channel (1:16) Reg", rdata, 0x8000, 0x8000, U_HEX16, comment, slot, i+1);
	}

	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0082);  // turn off Relay Enable

	for (i = 5; i < 9; i++)  // for each relay R/W register
	{
		for (j = 0, wdata = 0x1; j < num_bits[i]; j++, wdata = wdata<<1) // for each bit
		{
			ovi->WriteRegister (slot, addr[i], ~wdata);
			WaitmSec (10);
			ovi->ReadRegister (slot, addr[i], &rdata);
		    sprintf (comment, "Addr 0x%x", addr[i]); 
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, ~wdata & 0xffff, ~wdata & 0xffff, U_HEX16, comment, slot, 0);
		}

		if (tst_reset[i] == 1)
		{
			sprintf (comment, "Addr 0x%x, Reset", addr[i]); 
			ovi->WriteRegister (slot, addr[i], 0x0000);
			ovi->BoardInit (slot);
			ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0082);  // turn off Relay Enable
			ovi->ReadRegister (slot, addr[i], &rdata);

			if (addr[i] == ANALOG_BUS_RELAYS)
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, 0x007f, 0x007f, U_HEX16, comment, slot, 0);
			else
				passFlag &= tester->DLog (VI16BCHK_AUTONUM*2, reg_name[i], rdata, 0xffff, 0xffff, U_HEX16, comment, slot, 0);
            //passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, addr[i] == ANALOG_BUS_RELAYS ? 0x007f : 0xffff, 
            //                          addr[i] == ANALOG_BUS_RELAYS ? 0x007f : 0xffff, U_HEX16, comment, slot, 0);
		}
		else
			ovi->WriteRegister (slot, addr[i], 0xffff);
	}

	for (i = 9; i < 13; i++)  // for each clamp dac data register
	{
		for (j = 0, waddr = 0x0000; j < 11 ; j++, waddr = waddr + 0x1000) // for each address offset
		{
			sprintf (comment, "Addr 0x%x", addr[i]);

			for (k = 0, wdata = 0x1; k < 12 ; k++, wdata = wdata<<1) // for each of 12 bits
			{
				ovi->WriteRegister (slot, addr[i], waddr + wdata);
				ovi->WaituSec (10);  // serial data input
				ovi->ReadRegister (slot, addr[i], &rdata);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, reg_name[i], rdata, waddr + wdata, waddr + wdata, U_HEX16, comment, slot, 0);
			}
		}
	}

	// use to design verify only
	//for (wdata = 0x2; wdata <= 0x7; wdata++) // Read Only Zero Registers
	//{
	//	fcs->WriteRegister (slot, wdata, 0xffff);
	//	fcs->ReadRegister (slot, wdata, &rdata);
	//	sprintf (comment, "Slot %d, Addr 0x%x", slot, wdata); 
	//	passFlag &= tester->DLog (AUTONUM, "Interrupt and Reserved Regs", rdata, 0, 0, U_HEX16, comment);
	//}

	sprintf (comment, "Addr 0x%x", SAMPLE_COUNT);  // 0xd
	ovi->BoardInit (slot);
	WaitmSec (10);

	for (i = 0, wdata = 0x1; i < 13; i++, wdata = wdata<<1)  // Read only Sample Count Register
	{
		ovi->MeasureAverageVoltage (slot, 1, wdata, 5.04e-6);
		ovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd 
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Sample Count Reg", rdata, wdata, wdata, U_HEX16, comment, slot, 0);
	}

	// Clear Sample Count
	ovi->MeasureAverageVoltage (slot, 1, 0x0fff, 5.04e-6);
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0083);
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x2083);
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0083);
	ovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Clear Sample Count Reg", rdata, 0, 0, U_HEX16, comment, slot, 0);

	ovi->BoardInit (slot);
	WaitmSec (10);	

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBDiagRegisters (UINT slot)
{
//  FIFO readback
//	(W) FIFO Empty(reset), FIFO Not Empty, FIFO Not Full, FIFO Full
//	(R) FIFO Not Empty, FIFO Empty

	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
	int i, error_count = 0;

    tester->DLogTestTitle("Vi16B Register Diagnostics");
	ovi->BoardInit (slot);
	WaitmSec (10);
      
	// start of pattern readback testing
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x1140);  // reset FIFO 
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);

	for (i = 0, wdata = 0x0 ; i < 4096 ; i++, wdata++)  // address = data 
	{
		ovi->WriteRegister (slot, ADC_DIAGNOSTICS, wdata);	
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	}

	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0040); // disable diag reg
    ovi->ClearPipeLine(slot, DATAFIFO);  // First Piped read throw away
	sprintf (comment, "Addr 0x%x", DATAFIFO);  // 0x20

	for (i = 0, wdata = 0x0 ; i < 4095 ; i++, wdata++) 
	{
		ovi->ReadRegister (slot, DATAFIFO, &rdata, FALSE);
		if ((wdata != rdata) && (error_count < 20))
        {
			error_count++;
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "FIFO Readback", rdata, wdata, wdata, U_HEX16, comment, slot, 0);          
		}
	}

	if (passFlag)
	{
        tester->DLogTestMessage(0, "FIFO 4K ReadBack, Slot %d", slot);
	}

	// start of FIFO control testing
	sprintf (comment, "Addr 0x9");	
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x1140);  // reset FIFO 
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata);  //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Write FIFO Empty", rdata, 0x2140, 0x2140, U_HEX16, comment, slot, 0);

	ovi->WriteRegister (slot, ADC_DIAGNOSTICS, 0x0);	
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0000)
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata);  //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Write FIFO Not Empty", rdata, 0x0140, 0x0140, U_HEX16, comment, slot, 0);

	for (i = 0; i < 4094; i++)
	{
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0001 - 0x4094)
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	}
	ovi->ReadRegister( slot, VI_CONTROL_STATUS, &rdata);  //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Write FIFO Not Full", rdata, 0x0140, 0x0140, U_HEX16, comment, slot, 0);
	
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x4095)
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata);  //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Write FIFO Full", rdata, 0x1140, 0x1140, U_HEX16, comment, slot, 0);

	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0040); // disable diag reg
	for (i = 0, wdata = 0x0 ; i < 4095; i++, wdata++) 
	{
		ovi->ReadRegister(slot, DATAFIFO, &rdata, FALSE);
	}
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata);  //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Read FIFO Not Empty", rdata, 0x1040, 0x1040, U_HEX16, comment, slot, 0);

	ovi->ReadRegister (slot, DATAFIFO, &rdata, FALSE);
	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &rdata); //, FALSE);
	rdata &= 0xf5ff;  // mask out alarms (D11) and temp shutdown (D9)
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Read FIFO Empty", rdata, 0x3040, 0x3040, U_HEX16, comment, slot, 0);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestB10VRef (UINT slot)
{
    double voltage, unitsPerBit, hi, lo, tmp_v;
    int i, m_time = 5;
    STEPREG data, a_data[100];
	short signed_offset;  // spr 104552
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("Vi16B 10V Reference");

    ovi->BoardInit (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF) * 10357.0 / 10000.0 * 2.55 / 2.50;

	// GND to GND
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0000);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	signed_offset = (short) data;
	voltage = (short) data * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "GND to GND", voltage, -0.1 * g_gB, 0.1 * g_gB, U_V, NULL, slot, 0);

	// GND to BUF_GS
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0800);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = ((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "GND to BUF GND SENSE", voltage, -0.05 * g_gB, 0.05 * g_gB, U_V, NULL, slot, 0);

	// +10V Ref
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0200);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = ((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+10V Ref", voltage, 10.2 - (0.4 * g_gB), 10.2 + (0.4 * g_gB), U_V, NULL, slot, 0);

	// +2.5V Ref
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x1000);
	ovi->WriteRegister (slot, TMUX_DIAG, 0xc);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+2.5V Ref", voltage, 2.55 - (0.1 * g_gB), 2.55 + (0.1 * g_gB), U_V, NULL, slot, 0);

	// +1.2V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x8);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+1.2V", voltage, 1.2 - (0.12 * g_gB), 1.2 + (0.12 * g_gB), U_V, NULL, slot, 0);

	// +2.5V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x7);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+2.5V", voltage, 2.5 - (0.25 * g_gB), 2.5 + (0.25 * g_gB), U_V, NULL, slot, 0);

	// +3.3V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x6);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+3.3V", voltage, 3.3 - (0.33 * g_gB), 3.3 + (0.33 * g_gB), U_V, NULL, slot, 0);

	// +5.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x5);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+5.0V", voltage, 5.0 - (0.5 * g_gB), 5.0 + (0.5 * g_gB), U_V, NULL, slot, 0);

	// +12.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x4);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+12V", voltage * 2.0, 12.0 - (1.2 * g_gB), 12.0 + (1.2 * g_gB), U_V, NULL, slot, 0);

	// +15.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x2);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+15V", voltage * 2.0, 15.0 - (1.5 * g_gB), 15.0 + (1.5 * g_gB), U_V, NULL, slot, 0);

	// -15.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x3);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "-15V", voltage * 2.0, -15.0 - (1.5 * g_gB), -15.0 + (1.5 * g_gB), U_V, NULL, slot, 0);

	// +20.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0x1);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+20V", voltage * 4.01, 20.0 - (2.0 * g_gB), 20.0 + (2.0 * g_gB), U_V, NULL, slot, 0);

	// -20.0V
	ovi->WriteRegister (slot, TMUX_DIAG, 0xd);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "-20V", voltage * 4.01, -20.0 - (2.0 * g_gB), -20.0 + (2.0 * g_gB), U_V, NULL, slot, 0);

	// +10V Ref
	ovi->WriteRegister (slot, TMUX_DIAG, 0xb);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+10V Ref (diag)", voltage * 2.0, 10.2 - (0.4 * g_gB), 10.2 + (0.4 * g_gB), U_V, NULL, slot, 0);

	// +10V Ref FDAC
	ovi->WriteRegister (slot, TMUX_DIAG, 0x9);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+10.2V Ref FDAC", voltage * 2.0, 10.2 - (0.4 * g_gB), 10.2 + (0.4 * g_gB), U_V, NULL, slot, 0);

	// -10V Ref FDAC
	ovi->WriteRegister (slot, TMUX_DIAG, 0xa);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "-10.2V Ref FDAC", voltage * 2.0, -10.2 - (0.4 * g_gB), -10.2 + (0.4 * g_gB), U_V, NULL, slot, 0);

	// +60.0V ON, CONNECT OFF
	ovi->WriteRegister (slot, TMUX_DIAG, 0x0);
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x83);
	WaitmSec (150);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;                                  // ????
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+60V ON, CONN OFF", voltage * 11.0, 18.8 - (2.0 * g_gB), 18.8 + (2.0 * g_gB), U_V, NULL, slot, 0);

	// +60.0V ON, CONNECT ON
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0xa3);
	WaitmSec (m_time);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+60V ON, CONN ON", voltage * 11.0, 60.0 - (6.0 * g_gB), 60.0 + (6.0 * g_gB), U_V, NULL, slot, 0);

	if (tester->GetGParmBool("FactoryTestMode"))  // check dc-dc ripple voltage (peak to peak)
	{
		WaitmSec (m_time);
		ovi->ReadData (slot, a_data, 100, 20e-6);  // 10e-6

		hi = lo = (-((short) a_data[0]) * unitsPerBit) * 11.0;

		for (i = 1; i < 100; i++)
		{
			tmp_v = (-((short) a_data[i]) * unitsPerBit) * 11.0;

			if (tmp_v < lo)
				lo = tmp_v;
			else if (tmp_v > hi)
				hi = tmp_v;
		}

		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+60V, Ripple Vp-p", hi - lo, -0.0001, 0.05, U_V, NULL, slot, 0);
	}
	else  //test run only in factory test mode, otherwise pass true to keep test id's the same
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Factory Test Mode Test Skipped", TRUE, TRUE, TRUE, U_BOOL, NULL, slot, 0);


	// +60.0V SHUT OFF
	ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x83);
	WaitmSec (50);
	ovi->ReadData (slot, &data);
	voltage = -((short) data - signed_offset) * unitsPerBit;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "+60V ON, CONN OFF", voltage * 11.0, 18.8 - (2.0 * g_gB), 18.8 + (2.0 * g_gB), U_V, NULL, slot, 0);

	if (tester->GetGParmBool("FactoryTestMode"))  // checks all ADC bits
	{
		ovi->WriteRegister (slot, TMUX_DIAG, 0x3);
		ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x5000);
		WaitmSec (m_time);
		ovi->ReadData (slot, &data);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "ADC Bus, +Vsat, -15V X2", data, 0x7fff, 0x7fff, U_HEX16, NULL, slot, 0);

		ovi->WriteRegister (slot, TMUX_DIAG, 0x2);
		WaitmSec (m_time);
		ovi->ReadData (slot, &data);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "ADC Bus, -Vsat, +15V X2", data, 0x8000, 0x8000, U_HEX16, NULL, slot, 0);
	}
    else
    {
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Factory Test Mode Test Skipped", TRUE, TRUE, TRUE, U_BOOL, NULL, slot, 0);
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Factory Test Mode Test Skipped", TRUE, TRUE, TRUE, U_BOOL, NULL, slot, 0);
    }

	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0000);
	ovi->WriteRegister (slot, TMUX_DIAG, 0x0);
	WaitmSec (10);  // added 7-19-05

	const int samples = 4096;
	STEPREG rawResults[samples];
	double results[4096];
	double min=20.0, max=-20.0, delta;
	ovi->ReadData (slot, rawResults, samples, SAMPLE_PERIOD_MINIMUM);
	for (i = 0 ; i < 4096 ; i++)
	{
		results[i] = (short) rawResults[i] * unitsPerBit;
		if (results[i] > max) 
			max = results[i];
		if (results[i] < min) 
			min = results[i];
	}
	delta = max - min;
	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "ADC Delta 4096", delta, -0.0001 * g_gB, 0.004 * g_gB, U_mV, NULL, slot, 0);


	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBForceVMeasV (UINT slot)
{
	double offset, voltage, mv_ng = 10357.0 / 10000.0, m40v_ng = mv_ng * 48.0 / 44.0;
    int i, j, m_time = 10;
	BOOL passFlag = TRUE;
	STEPREG waddr;
	int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16B Force Voltage, Measure Voltage");

    ovi->BoardInit (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	{
	    for (i = startChannel ; i <= lastChannel ; i++)
		{
			ovi->GateOn (slot);
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_2V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &offset, 1, 1);
	 		offset *= mv_ng;
	    	passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Frc  0.0V Rng 4V, Mea Rng 2V", offset, -0.0375 * g_gB, 0.0375 * g_gB, U_V, NULL, slot, i);
            
			ovi->SetVoltage (slot, i, 1.8, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
	    	WaitmSec (m_time);	
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  1.8V Rng 4V, Mea Rng 2V", voltage - offset, 1.8 - (0.18 * g_gB), 1.8 + (0.18 * g_gB), U_V, NULL, slot, i);
    
			ovi->SetVoltage (slot, i, -1.8, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -1.8V Rng 4V, Mea Rng 2V", voltage - offset, -1.8 - (0.18 * g_gB), -1.8 + (0.18 * g_gB), U_V, NULL, slot, i);

			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_4V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &offset, 1, 1);
	 		offset *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  0.0V Rng 4V, Mea Rng 4V", offset, -0.05 * g_gB, 0.05 * g_gB, U_V, NULL, slot, i);
            
			ovi->SetVoltage (slot, i, 3.6, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
	    	WaitmSec (m_time);	
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  3.6V Rng 4V, Mea Rng 4V", voltage - offset, 3.6 - (0.36 * g_gB), 3.6 + (0.36 * g_gB), U_V, NULL, slot, i);
    
			ovi->SetVoltage (slot, i, -3.6, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -3.6V Rng 4V, Mea Rng 4V", voltage - offset, -3.6 - (0.36 * g_gB), -3.6 + (0.36 * g_gB), U_V, NULL, slot, i);

			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_8V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_8V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &offset, 1, 1);
	 		offset *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  0.0V Rng 8V, Mea Rng 8V", offset, -0.10 * g_gB, 0.10 * g_gB, U_V, NULL, slot, i);
            
			ovi->SetVoltage (slot, i, 7.2, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_8V);
	    	WaitmSec (m_time);	
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  7.2V Rng 8V, Mea Rng 8V", voltage - offset, 7.2 - (0.72 * g_gB), 7.2 + (0.72 * g_gB), U_V, NULL, slot, i);
    
			ovi->SetVoltage (slot, i, -3.6, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_8V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -3.6V Rng 8V, Mea Rng 8V", voltage - offset, -3.6 - (0.36 * g_gB), -3.6 + (0.36 * g_gB), U_V, NULL, slot, i);

			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &offset, 1, 1);
	 		offset *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  0.0V Rng 16V, Mea Rng 16V", offset, -0.20 * g_gB, 0.20 * g_gB, U_V, NULL, slot, i);
            
			ovi->SetVoltage (slot, i, 14.4, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);
	    	WaitmSec (m_time);	
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc 14.4V Rng 16V, Mea Rng 16V", voltage - offset, 14.4 - (1.44 * g_gB), 14.4 + (1.44 * g_gB), U_V, NULL, slot, i);
    
			ovi->SetVoltage (slot, i, -3.6, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= mv_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -3.6V Rng 16V, Mea Rng 16V", voltage - offset, -3.6 - (0.36 * g_gB), -3.6 + (0.36 * g_gB), U_V, NULL, slot, i);
			
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);
			ovi->GateOff (slot);
			ovi->SetVi16BExtended (slot, TRUE);	
			ovi->GateOn (slot);
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_44V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_44V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &offset, 1, 1);
	 		offset *= m40v_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  0.0V Rng 44V, Mea Rng 44V", offset, -0.6 * g_gB, 0.6 * g_gB, U_V, NULL, slot, i);
            
			ovi->SetVoltage (slot, i, 44.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_44V);
	    	WaitmSec (m_time);	
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= m40v_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc 44.0V Rng 44V, Mea Rng 44V", voltage - offset, 44.0 - (4.4 * g_gB), 44.0 + (4.4 * g_gB), U_V, NULL, slot, i);
    
			ovi->SetVoltage (slot, i, -4.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_44V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &voltage, 1, 1);
	 		voltage *= m40v_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -4.0V Rng 44V, Mea Rng 44V", voltage - offset, -4.0 - (0.4 * g_gB), -4.0 + (0.4 * g_gB), U_V, NULL, slot, i);
			
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);  // initialize channel
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);  // initialize channel
			ovi->GateOff (slot);
			ovi->SetVi16BExtended (slot, FALSE);	
		}	   
	}
				
	if (tester->GetGParmBool("FactoryTestMode"))  // force dac bit weight testing
	{
        tester->DLogTestTitle("Vi16B Force Voltage, Measure Voltage (Factory)");

        ovi->BoardInit (slot);
		ovi->GateOn (slot);
		ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
		WaitmSec (10);

	    for (i = startChannel, waddr = 0x60 ; i <= lastChannel ; i++, waddr++)
		{
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_2V);
			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);
			ovi->WriteRegister (slot, waddr, 0x8000);
	    	WaitmSec (m_time);
			voltage = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

			ovi->WriteRegister (slot, waddr, 0x7fff);
	    	WaitmSec (m_time);
			offset = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
			voltage = (voltage - offset) * mv_ng;

			// test limits are 1.0 bit +/-2 bits of the ovi's dac, 0.500mV +/- 1.000mV, DAC7744E 16 bit monotonic
			passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Force DAC [0x8000 - 0x7FFF]", voltage, -0.00050, 0.00150, U_mV, NULL, slot, i);
		}
	}
							
	//if (1 == 2)  //if (tester->GetGParmBool("FactoryTestMode"))  // use newer version below!
	//{ //Should probably delete this block
	//    double result[100], hi, lo;

	//	ovi->BoardInit (slot);
	//	ovi->GateOn (slot);
	//	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	//	WaitmSec (10);

	//    for (i = startChannel ; i <= lastChannel ; i++)
	//	{
	//		ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_2V);
	//		ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_4V);
	//    	WaitmSec (m_time);
    	//	ovi->MeasureVoltage (slot, i, result, 100, 100e-6);
	//		hi = result[0];
	//		lo = result[0];

	//	    for (j = 1; j < 100; j++)
	//		{
	//			if (result[j] < lo)
	//				lo = result[j];
	//			else if (result[j] > hi)
	//				hi = result[j];
	//		}

			// test limits are from VI16 16V/16V Frc/Mea Ranges
	//   		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Noise Test, Max Dev", (hi - lo) * mv_ng, 0.0, 0.010, U_V, NULL, slot, i);
	//	}
	//}
							
	if (tester->GetGParmBool("FactoryTestMode"))  // noise testing, spr 104222
	{
		double meas_voltage[1000], calc_voltage[1000];
		double meas_ave_voltage;
		double sumV, aveV, rmsV;

		ovi->BoardInit (slot);
		ovi->GateOn (slot);
		ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
		WaitmSec (10);

	    for (i = startChannel ; i <= lastChannel ; i++)
		{
			meas_ave_voltage = 0.0;
			sumV = 0.0;

			ovi->SetVoltage (slot, i, 1.8, 0.1, -0.1, OVI_RANGE_AUTO);
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_2V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, meas_voltage, 1000, 7e-5);  // 70uSec

			for (j = 20; j < 1000; j++)
				meas_ave_voltage = meas_ave_voltage + meas_voltage[j];
			
			meas_ave_voltage = meas_ave_voltage / 980.0;

			for (j = 20; j < 1000; j++)			
			{
				calc_voltage[j] = meas_voltage[j] - meas_ave_voltage;
				sumV = sumV + (calc_voltage[j] * calc_voltage[j]);
			}	
			
			aveV = sumV / 980.0;
			rmsV = sqrt (aveV);                                     
	   		passFlag &= tester->DLog (i==startChannel ? VI16BCHK_AUTONUM : TR_NO_INT, 
                                                  "Noise Test (rms)", rmsV * mv_ng, 0.0, 0.00075, U_V, NULL, slot, i);
		}
	}

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBADCSampling (UINT slot)
{
	tester->DLogTestTitle("Vi16B ADC Sampling");

	// Ramp for Vi16B (-3 to +15) is shorter than Vi16/OVI (-15 to +15)
	const int numSamples     =  4000; // Number of samples to collect
	const int testCount      =   500; // Number we actually look at
	double rampLow           =  -3.0;
	double rampHigh          =  15.0;
	double iclamp            = 1.21 uA; // Clamp value controls the ramp rate
	double target            = 12.0 mV; // deltaV for one step
	double sample_tolerance  = 11.5 mV;

    double result[numSamples];
    char seqName[10] = "seqADC";
	BOOL passFlag = TRUE;

	double samplePeriod = SAMPLE_PERIOD_MINIMUM;

	ovi->BoardInit (slot);
	ovi->GateOn (slot, 1);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);

	ovi->SetVoltage (slot, 1, rampLow, 50 uA, -50 uA, VI_RANGE_50UA, VI_RANGE_16V);
	ovi->SetMeasure (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V);
	WaitmSec(20);
	ovi->SetVoltage (slot, 1, rampLow, iclamp, -iclamp, VI_RANGE_5UA, VI_RANGE_16V);
	WaitmSec(2);

	//sequencer used for spr 120182 which stems back to spr 103841
	StiIDriver::ClearSequencer();       
	tester->StartSequenceRecording(seqName);
	ovi->SetVoltage (slot, 1, rampHigh, iclamp, -iclamp, VI_RANGE_5UA, VI_RANGE_16V);
	WaituSec(100);
	ovi->MeasureSetup(slot, 1, VI_MODE_VOLTAGE, VI_INTERNAL, numSamples, samplePeriod, SYNCBUS_LINE_DISABLED, TRUE);
	tester->EndSequenceRecording();
	tester->StartSequence(seqName);
	tester->WaitForSequencer();
	StiIDriver::AbortSequence();

	ovi->ReadMeasured(slot, result, numSamples);

	double stepDelta[testCount];
	double lo_limit          = target - sample_tolerance;
	double hi_limit          = target + sample_tolerance;

	bool logADCSamples = tester->GetModeVarBool("logADCSampleValues");
	int risingSamples = 0;
	int identicalSamples = 0;
	for (int i = 0 ; i < testCount ; i++)
	{
		double delta = result[i+1] - result[i];
		stepDelta[i] = delta;
		if (delta == 0.0) {
			identicalSamples++;
		}
		if (delta > 0) {
			risingSamples++;
		}
		if (logADCSamples)
		{
			char comment[256];
			sprintf(comment, "Sample %d to %d delta", i, i+1);
			passFlag &= tester->DLog(1, comment, delta, lo_limit, hi_limit, U_V, NULL, slot, 0);
		}
	}

	passFlag &= tester->DLog (10, "Num of Rising Steps" ,
		risingSamples, testCount, testCount, U_NULL, NULL, slot, 0);

	double stepSize; // Depends on uncalibrated current limit
	double variance; // Noise in the step size
	ComputeMeanAndStddev(stepDelta, testCount, &stepSize, &variance);

	bool logNoise = tester->GetModeVarBool("logADCSampleNoise");
	if (logNoise || logADCSamples)
	{
		passFlag &= tester->DLog (20, "Num of Identical Samples",
			identicalSamples, 0, 0, U_NULL, NULL, slot, 0);

		passFlag &= tester->DLog (90, "Average Step",
			stepSize, lo_limit, hi_limit, U_V, NULL, slot, 0);
	}

	// This logs noise in the samples.
	// It is an info-only test, with extremely loose limits.
	// (Set the mode variable below, to enable it)
	//
	// The typical value here is observed; once we have a large sample set,
	// the typical noise can be adjusted to match the mean of the noise.
	//
	// This test will fail if the ramp has more than 37 times the typical amount of noise,
	// therefore it will have low Cpk (under 2.0) if the instrument has more than 7 times
	// the typical amount of noise.
	//
	// The low-limit is negative to keep the histogram centered.

	if (logNoise) {
		double typical_noise      = 0.9 mV;
		double variance_tolerance = 36.0 * typical_noise;
		double hi_noise = typical_noise + variance_tolerance;
		double lo_noise = typical_noise - variance_tolerance;

		passFlag &= tester->DLog (91, "Noise", variance, lo_noise, hi_noise, U_V, NULL, slot, 0);
	}

	ovi->SetVoltage (slot, 1, 0.0, 5.0e-6, -5.0e-6, OVI_RANGE_5UA);
	WaitmSec(1);
	ovi->BoardInit (slot);
	WaitmSec(10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBForceIMeasClampV (UINT slot)
{
    double measured1, mea1, mea2, mv_ng = 10357.0 / 10000.0 * 48.0 / 44.0;
    int m_time = 10;
	BOOL passFlag = TRUE;
	STEPREG clmp_dac[16][2] = {{0x70, 0x0000}, {0x70, 0x2000}, {0x70, 0x4000}, {0x70, 0x6000},\
                               {0x71, 0x0000}, {0x71, 0x2000}, {0x71, 0x4000}, {0x71, 0x6000},\
                               {0x72, 0x0000}, {0x72, 0x2000}, {0x72, 0x4000}, {0x72, 0x6000},\
                               {0x73, 0x0000}, {0x73, 0x2000}, {0x73, 0x4000}, {0x73, 0x6000}};

	int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16B Force Current, Clamp Voltage");

    ovi->BoardInit (slot);
	ovi->SetVi16BExtended (slot, TRUE);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	{
       	for (int i = startChannel ; i <= lastChannel ; i++)
		{
			ovi->SetCurrent (slot, i, 0.0001, 2.2, -2.2, OVI_RANGE_500UA, VI_RANGE_44V);
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_44V);
	    	WaitmSec (m_time);
		    ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			measured1 *= mv_ng;
			passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Frc +100uA, Pos Clamp V  5%", measured1, 2.2 - (0.885 * g_gB), 2.2 + (0.885 * g_gB), U_V, NULL, slot, i);

			ovi->SetCurrent (slot, i, -0.0001, 2.2, -2.2, OVI_RANGE_500UA, VI_RANGE_44V);
	    	WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			measured1 *= mv_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -100uA, Neg Clamp V 55%", measured1, -2.2 - (0.885 * g_gB), -2.2 + (0.885 * g_gB), U_V, NULL, slot, i);

			ovi->SetCurrent (slot, i, 0.0001, 44.0, -4.0, OVI_RANGE_500UA, VI_RANGE_44V);
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			measured1 *= mv_ng;
	    	passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc +100uA, Pos Clamp V 100%", measured1, 44.0 - (4.7 * g_gB), 44.0 + (4.7 * g_gB), U_V, NULL, slot, i);
				
			if (tester->GetGParmBool("FactoryTestMode"))  // pos clamp dac bit weight testing
			{
				ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x1000 | 0x800);
	    		WaitmSec (m_time);
				mea1 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

				ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x1000 | 0x7fc);
	    		WaitmSec (m_time);
				mea2 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
				mea1 = (mea1 - mea2) * mv_ng;
				// test limits are 1.0 bit (10 bit res) +/-1.5 bits of the dac 
	    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Pos Clamp DAC [0x800 - 0x7FC]", mea1, 0.044 - 0.066, 0.044 + 0.066, U_mV, NULL, slot, i);
			}
            //else
            //    passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Factory Test Mode Test Skipped", TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);


			ovi->SetCurrent (slot, i, -0.0001, 44.0, -4.0, OVI_RANGE_500UA, VI_RANGE_44V);
    		WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			measured1 *= mv_ng;
            // Autonum * 5 to account for up to 5 possible previous tests (one might be skipped but this id must be the same)
			passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM)*5, "Frc -100uA, Neg Clamp V 100%", 
                                                  measured1, -4.0 - (0.95 * g_gB), -4.0 + (0.95 * g_gB), U_V, NULL, slot, i);
				
			if (tester->GetGParmBool("FactoryTestMode"))  // neg clamp dac bit weight testing
			{
				ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x080);
	    		WaitmSec (m_time);
				mea1 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

				ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x07c);
	    		WaitmSec (m_time);
				mea2 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
				mea1 = (mea1 - mea2) * mv_ng;
				// test limits are 1.0 bit (10 bit res) +/-1.5 bits of the dac 
	    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Neg Clamp DAC [0x080 - 0x07C]", mea1, -0.044 - 0.066, -0.044 + 0.066, U_mV, NULL, slot, i);
    		}
            //else
            //    passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Factory Test Mode Test Skipped", TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);  // initialize channel
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);  // initialize channel
		}
	}

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBForceVMeasZeroI (UINT slot)
{
    double meas1, meas2, meas3, meas4, cmr_min, cmr_max, mi_ng = 10357.0 / 10000.0;
    int i, j, k, m_time, cmr_val;
    char test_desc[512];
	const char* rng_name[6] = {"1A", "100mA", "5mA", "500uA", "50uA", "5uA"};
	BOOL passFlag = TRUE;
	STEPREG cmr_addr;
	int startChannel = 1;
	int lastChannel  = 16;

	tester->DLogTestTitle("Vi16B Force Voltage, Measure Zero Current");

    ovi->BoardInit (slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	{
		for (i = startChannel, cmr_addr = 0x80 ; i <= lastChannel ; i++, cmr_addr++)
		{
            for (j = OVI_RANGE_1A, k = 1; j < VI_RANGE_MAX ; j++)  // OVI_RANGE_1A, k++ below
                if (ovi->IsRangeValid (slot, (VI_RANGES) j))
                {
                    double maxRange = ovi->RangeMaximum ((VI_RANGES) j);
            		m_time = 10;

                    if (j == OVI_RANGE_5UA)
                        m_time = 50;

		            sprintf (test_desc, "Frc +16V, Mea Rng %s", rng_name[k]);
                    ovi->SetVoltage (slot, i, 16.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);
					
					WaitmSec (m_time);
					meas1 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
					meas1 *= mi_ng;
    		        passFlag &= tester->DLog (k==1 ? abs(VI16BCHK_AUTONUM) : VI16BCHK_AUTONUM, test_desc, meas1, -maxRange / 40.0 * g_gB, maxRange / 40.0 * g_gB, U_A, NULL, slot, i);
					sprintf (test_desc, "Frc  -4V, Mea Rng %s", rng_name[k]);
				    ovi->SetVoltage (slot, i,  -4.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);

					WaitmSec (m_time);
					meas2 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
					meas2 *= mi_ng;
	    	        passFlag &= tester->DLog (VI16BCHK_AUTONUM, test_desc, meas2, -maxRange / 40.0 * g_gB, maxRange / 40.0 * g_gB, U_A, NULL, slot, i);

					if (k == 1)  // check CMR DAC
					{
						ovi->SetVoltage (slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);
						ovi->WriteRegister (slot, cmr_addr, 0x0000);
						WaitmSec (m_time);
						meas1 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
						meas1 *= mi_ng;

						ovi->SetVoltage (slot, i, 16.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);
						WaitmSec (m_time);
						meas2 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
						meas2 *= mi_ng;
					
						ovi->SetVoltage (slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);
						ovi->WriteRegister (slot, cmr_addr, 0xffff);
						WaitmSec (m_time);
						meas3 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
						meas3 *= mi_ng;

						ovi->SetVoltage (slot, i, 16.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V);
						WaitmSec (m_time);
						meas4 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
						meas4 *= mi_ng;

						cmr_min = meas2 - meas1;
						cmr_max = meas4 - meas3;

						cmr_val = int ((cmr_max / (cmr_max - cmr_min)) * 0xffff);
						cmr_val = 0xffff - cmr_val;

						ovi->WriteRegister (slot, cmr_addr, 0x8000);

						if (cmr_val > 0xffff)
							cmr_val = 0xffff;

						if (tester->GetGParmBool("FactoryTestMode"))
						{
							passFlag &= tester->DLog (VI16BCHK_AUTONUM, "CMR DAC Value", cmr_val, 0x1000, 0xf000, U_HEX16, NULL, slot, i);
						}
						else
							passFlag &= tester->DLog (VI16BCHK_AUTONUM, "CMR DAC Value", cmr_val, 0x0100, 0xff00, U_HEX16, NULL, slot, i);
					}

					k++;
				}

			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);  // initialize channel
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);  // initialize channel
	    }

		ovi->GateOff (slot);
		ovi->SetVi16BExtended (slot, TRUE);
		ovi->GateOn (slot);

        tester->DLogTestTitle("Vi16B Force +44V,-4V Measure Zero Current"); // No slashes

        for (i = startChannel ; i <= lastChannel ; i++)
		{
			ovi->SetVoltage (slot, i, 44.0, 0.050, -0.050, VI_RANGE_100MA, VI_RANGE_44V);
            WaitmSec (m_time);
            //ovi->MeasureCurrent (slot, i, &meas1, 1, 1);
			meas1 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
			meas1 *= mi_ng;
    		passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Frc +44V, Mea Rng 50mA", meas1, -0.050 / 20.0 * 3.0 * g_gB, 0.050 / 20.0 * 3.0 * g_gB, U_A, NULL, slot, i);

			ovi->SetVoltage (slot, i, -4.0, 0.050, -0.050, VI_RANGE_100MA, VI_RANGE_44V);
            WaitmSec (m_time);
            //ovi->MeasureCurrent (slot, i, &meas2, 1, 1);
			meas2 = ovi->MeasureAverageCurrent (slot, i, 1000, 10e-6);
			meas2 *= mi_ng;
    		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc  -4V, Mea Rng 50mA", meas2, -0.050 / 20.0 * g_gB, 0.050 / 20.0 * g_gB, U_A, NULL, slot, i);

			ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_16V);  // initialize channel
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);  // initialize channel
		}
    }

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBChanneltoChannel (UINT slot)
{
    double   measured1;
	double   mi_ng = 10357.0 / 10000.0;;
    double maxRange, setValue, minCheck, maxCheck;
    int i, j, m_time;
    char comment[512], test_desc[512];
	BOOL passFlag = TRUE;
	UINT sbaSlot;

	int num_ranges = 5;  // was  6? 
	const char* rng_name[6] = {"100mA", "5mA",   "500uA", "50uA", "5uA",   "50mA"};
	const char* val_name[6] = {"90mA",  "4.5mA", "450uA", "45uA", "4.5uA", "45mA"};
	double rng_val[6] = {0.1, 0.005, 0.0005, 0.00005, 0.000005, 0.05};
	VI_RANGES vi_range[6] = {VI_RANGE_100MA, VI_RANGE_5MA, VI_RANGE_500UA,\
                             VI_RANGE_50UA,  VI_RANGE_5UA, VI_RANGE_50MA};

	int chan_pr[16][2] = {{1,9}, {2,10}, {3,11}, {4,12}, {5,13}, {6,14}, {7,15}, {8,16},\
                          {9,1}, {10,2}, {11,3}, {12,4}, {13,5}, {14,6}, {15,7}, {16,8}}; 

    int channels = 16;
	int halfChannels = channels / 2;

	tester->DLogTestTitle("Vi16B Channel to Channel");

    ovi->BoardInit (slot);
	ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

    { 
   	    for (i = 0; i < channels; i++)
        {
			if (i == 0)  // setup for the first 8 channels under test
			{
   				for (j = 1 ; j <= halfChannels ; j++)
					ovi->SetVoltage (slot, j, 0.0, 0.000005, -0.000005, OVI_RANGE_5UA, VI_RANGE_16V);

    			for (j = halfChannels + 1 ; j <= channels ; j++)
					ovi->SetCurrent (slot, j, -4.5e-6, 3.0, -3.0, OVI_RANGE_5UA, VI_RANGE_16V);
			}

			if (i == 8)  // setup for the last 8 channels under test
			{
    			for (j = halfChannels + 1 ; j <= channels ; j++)
					ovi->SetVoltage (slot, j, 0.0, 0.000005, -0.000005, OVI_RANGE_5UA, VI_RANGE_16V);

       			for (j = 1 ; j <= halfChannels ; j++)
					ovi->SetCurrent (slot, j, -4.5e-6, 3.0, -3.0, OVI_RANGE_5UA, VI_RANGE_16V);
			}

			for (j = 0; j < num_ranges; j++)
			{
				maxRange = rng_val[j];
				setValue = rng_val[j] - (rng_val[j] / 10);
				minCheck = setValue - (rng_val[j] / 10 * g_gB);
				maxCheck = setValue + (rng_val[j] / 10 * g_gB);

				sprintf (comment, "Chan %d to Chan %d", chan_pr[i][0], chan_pr[i][1]);

				if (j == 4)  // 5uA range
					m_time = 40;
				else
					m_time = 10;
	
    			/* close relays */
				ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
				ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    		WaitmSec (m_time);

				ovi->SetCurrent (slot, chan_pr[i][1], -setValue, 3.0, -3.0, vi_range[j], VI_RANGE_16V); // was 16.0, -16.0
				ovi->SetVoltage (slot, chan_pr[i][0], 0.0, maxRange, -maxRange, vi_range[j], VI_RANGE_16V);

    			WaitmSec (m_time);
				ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
				measured1 *= mi_ng;
				sprintf (test_desc, "Frc +%s, Mea Rng %s", val_name[j], rng_name[j]);
				passFlag &= tester->DLog (j==0 ? abs(VI16BCHK_AUTONUM) : VI16BCHK_AUTONUM, test_desc, measured1, minCheck, maxCheck, U_A, comment, slot, i+1);

				ovi->SetCurrent (slot, chan_pr[i][1], setValue, 3.0, -3.0, vi_range[j], VI_RANGE_16V);
				WaitmSec (m_time);
			    ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
				measured1 *= mi_ng;
				sprintf (test_desc, "Frc -%s, Mea Rng %s", val_name[j], rng_name[j]);
	        	passFlag &= tester->DLog (VI16BCHK_AUTONUM, test_desc, measured1, -maxCheck, -minCheck, U_A, comment, slot, i+1);

				ovi->SetCurrent (slot, chan_pr[i][1], 0.0, 3.0, -3.0, OVI_RANGE_5UA, VI_RANGE_16V);
			    WaitmSec (m_time);
				ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
				ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
			}
    	}

		// Test 44V/50MA
		ovi->BoardInit (slot);
		ovi->SetVi16BExtended (slot, TRUE);
		ovi->GateOn (slot);
		ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
		WaitmSec (10);
        m_time = 10;

        tester->DLogTestTitle("Vi16B Channel to Channel, Force +-44mA"); // No slashes

        for (i = 0; i < channels; i++)
        {
			if (i == 0)  // setup for the first 8 channels under test
			{
   				for (j = 1 ; j <= halfChannels ; j++)
					ovi->SetVoltage (slot, j, 0.0, 0.05, -0.05, VI_RANGE_100MA, VI_RANGE_44V);

    			for (j = halfChannels + 1 ; j <= channels ; j++)
					ovi->SetCurrent (slot, j, -0.045, 9.0, -4.0, VI_RANGE_100MA, VI_RANGE_44V);
			}

			if (i == 8)  // setup for the last 8 channels under test
			{
    			for (j = halfChannels + 1 ; j <= channels ; j++)
					ovi->SetVoltage (slot, j, 0.0, 0.05, -0.05, VI_RANGE_100MA, VI_RANGE_44V);

       			for (j = 1 ; j <= halfChannels ; j++)
					ovi->SetCurrent (slot, j, -0.045, 9.0, -4.0, VI_RANGE_100MA, VI_RANGE_44V);
			}

			sprintf (comment, "Chan %d to Chan %d", chan_pr[i][0], chan_pr[i][1]);
	
    		/* close relays */
			ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
			ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    	WaitmSec (m_time);

			ovi->SetCurrent (slot, chan_pr[i][1], -0.045, 9.0, -4.0, VI_RANGE_100MA, VI_RANGE_44V);
			ovi->SetVoltage (slot, chan_pr[i][0], 0.0, 0.050, -0.050, VI_RANGE_100MA, VI_RANGE_44V);

    		WaitmSec (m_time);
			ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
			measured1 *= mi_ng;
			passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Frc +45mA, Mea Rng 50mA", 
                                                  measured1, 0.045 - (0.005 * g_gB), 0.045 + (0.005 * g_gB), U_A, comment, slot, i+1);

			ovi->SetCurrent (slot, chan_pr[i][1], 0.045, 9.0, -4.0, VI_RANGE_100MA, VI_RANGE_44V);
			WaitmSec (m_time);
			ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
			measured1 *= mi_ng;
	        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -45mA, Mea Rng 50mA", measured1, -0.045 - (0.005 * g_gB), -0.045 + (0.005 * g_gB), U_A, comment, slot, i+1);

			ovi->SetCurrent (slot, chan_pr[i][1], 0.0, 9.0, -4.0, VI_RANGE_5UA, VI_RANGE_16V);  // initialize channel
			ovi->SetVoltage (slot, chan_pr[i][0], 0.0, 0.0005, -0.0005, VI_RANGE_500UA, VI_RANGE_16V);  // initialize channel
			WaitmSec (m_time);
			ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
			ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
    	}

        // Test Current Clamps
		sbaSlot = SbaSlotForCageSlot (slot);
		sba->BoardInit (sbaSlot);
		ovi->BoardInit (slot);
		ovi->GateOn (slot);
		ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
		WaitmSec (10);
        m_time = 10;

		// short FORCEH_CAL to GND using the SBA
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_CAL,  SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_CAL,  SBA_RELAY_CLOSE);

        tester->DLogTestTitle("Vi16B Channel to Channel, Current Clamps");

        for (i = 1; i <= channels; i++)
		{
			ovi->SetVoltage (slot, i, 1.0, 0.0045, -0.0045, VI_RANGE_5MA, VI_RANGE_4V);
			ovi->SetRelays (slot, i, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    	WaitmSec (m_time);
			ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
			measured1 *= mi_ng;
			passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Frc +1V, Rng 5mA, Pos Clamp I 90%", measured1, 0.0045 - (0.00045 * g_gB), 0.0045 + (0.00045 * g_gB), U_A, NULL, slot, i);

			ovi->SetVoltage (slot, i, -1.0, 0.0045, -0.0045, VI_RANGE_5MA, VI_RANGE_4V);
	    	WaitmSec (m_time);
			ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
			measured1 *= mi_ng;
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Frc -1V, Rng 5mA, Neg Clamp I 90%", measured1, -0.0045 - (0.00045 * g_gB), -0.0045 + (0.00045 * g_gB), U_A, NULL, slot, i);

			ovi->SetVoltage (slot, i, 0.0, 0.0045, -0.0045, VI_RANGE_5MA, VI_RANGE_4V);
			ovi->SetRelays (slot, i, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
		}
    }

	sba->BoardInit (sbaSlot);
	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}	

bool TestBSyncBus (UINT slot)
{
	char tst_des[100];
    int j, k, chan = 1;
    BOOL passFlag = TRUE;
	int m_time = 10;
	double exp_val, results[5], mv_ng = 10357.0 / 10000.0, voltage;
	int samples = 5;

    UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("Vi16B Synchronous Bus");

    ovi->BoardInit (slot);
	sba->BoardInit (sbaSlot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	{
		for (j = 1 ; j <= 8 ; j++)
		{
			if ((j == 1) || (j == 3) || (j == 5) || (j == 7))
				exp_val = -4.0;
			else
				exp_val = 4.0;

			ovi->SetMeasure (slot, chan, VI_MODE_VOLTAGE, VI_RANGE_8V);
			ovi->SetVoltage (slot, chan, exp_val, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_8V);
			ovi->MeasureSetup (slot, chan, VI_MODE_VOLTAGE, VI_ASYNC_TRIGGER, 1, 5.04e-6, (SYNCBUS_LINE)(j-1), TRUE);
			WaitmSec (m_time);                             
			tester->TriggerSyncBus (sbaSlot, (SYNCBUS_LINE)(j-1));
			sba->WaitWithSlotWrite(5, sbaSlot);
			ovi->ReadMeasured (slot, &voltage, 1);
			voltage *= mv_ng;
	        sprintf (tst_des,"SyncBus Mode 2, Line %d", j);    
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, tst_des, voltage, exp_val - (0.45 * g_gB), exp_val + (0.45 * g_gB), U_V, NULL, slot, chan);
		}

		for (j = 1 ; j <= 8 ; j++)
		{
			if ((j == 1) || (j == 3) || (j == 5) || (j == 7))
				exp_val = -4.0;
			else
				exp_val = 4.0;

			ovi->SetVoltage (slot, chan, exp_val, 0.0005, -0.0005, OVI_RANGE_500UA, VI_RANGE_8V);
			ovi->MeasureSetup (slot, chan, VI_MODE_VOLTAGE, VI_SYNC, samples, 5.04e-6, (SYNCBUS_LINE)(j-1), TRUE);
			WaitmSec (m_time);                   

			for (k = 1 ; k <= samples ; k++) 
			{
				tester->TriggerSyncBus (sbaSlot, (SYNCBUS_LINE)(j-1));
				sba->WaitWithSlotWrite(5, sbaSlot);
			}

			ovi->ReadMeasured (slot, results, samples);
			ovi->WaituSec (10);										 
			ovi->MeasureSetup (slot, chan, VI_MODE_VOLTAGE, VI_ASYNC_TRIGGER, 1, 5.04e-6, (SYNCBUS_LINE)(j-1), TRUE);
	        sprintf (tst_des,"SyncBus Mode 3, Line %d", j);    
			results[4] *= mv_ng;
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, tst_des, results[4], exp_val - (0.45 * g_gB), exp_val + (0.45 * g_gB), U_V, NULL, slot, chan);
		}
	}

	ovi->BoardInit (slot);
	sba->BoardInit (sbaSlot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBAlarms (UINT slot)
{
	BOOL passFlag = TRUE;
	int i;
    char comment[512];
	STEPREG controlRegister, alarmRegister, e_data, lw_e_data, up_e_data;
	OVI_ALARM_STATE state;
	UINT sbaSlot;
	int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16B Alarms");

    ovi->BoardInit (slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

    {
		for (i = startChannel ; i <= lastChannel ; i++)
    	{
		    ovi->MeasureSetup (slot, i , VI_MODE_VOLTAGE, VI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
			ovi->SetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);
			ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA, VI_RANGE_16V);
		}

		WaitmSec (10);
    	ovi->ClearClampAlarms (slot);
		WaitmSec (1);

		sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
	    ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Lw Alarm Error Reg, Clear", alarmRegister, 0x0, 0x0, U_HEX16, comment, slot, 0);
			
		sprintf (comment, "Addr 0x%x", ALARM_REGISTER2);
		ovi->ReadRegister (slot, ALARM_REGISTER2, &alarmRegister);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Up Alarm Error Reg, Clear", alarmRegister, 0x0, 0x0, U_HEX16, comment, slot, 0);

	    ovi->ReadRegister (slot, VI_CONTROL_STATUS, &controlRegister);

	    sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Alarm Error Bit, Clear", controlRegister & 0x0800, 0x0, 0x0, U_HEX16, comment, slot, 0);

        tester->DLogTestTitle("Vi16B Alarms, Pos V");

       	for (i = startChannel, e_data = 0x1 ; i <= lastChannel ; i++, e_data = e_data<<2)
    	{
			if (i == 9)
				e_data = 0x1;

            ovi->SetCurrent (slot, i, 0.000300, 1.0, -1.0);
			ovi->WaituSec (100);
			ovi->ClearClampAlarms (slot);
			WaitmSec (1);
			state = ovi->ClampAlarms (slot, i);

			sprintf (comment, " ");
			//passFlag &= tester->DLog (AUTONUM, "Pos Alarm, Fault", state, TRUE, TRUE, U_BOOL, comment);
            // ? : conditional here is to pass the value to be tested
            passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Pos V Alarm, Fault", state != OVI_ALARM_POSITIVE ? FALSE : TRUE, 
                                      TRUE, TRUE, U_BOOL, NULL, slot, i);

			sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
			ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Alarm Error Bit, Pos V Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, comment, slot, i);
			
			if (tester->GetGParmBool("FactoryTestMode"))  // read register directly
			{
				if (i < 9)
				{
					lw_e_data = e_data;
					up_e_data = 0;
				}
				else
				{
					lw_e_data = 0;
					up_e_data = e_data;
				}

				sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
				ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Lw Alarm Error Reg, Pos V Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, comment, slot, i);

				sprintf (comment, "Addr 0x%x", ALARM_REGISTER2);
				ovi->ReadRegister (slot, ALARM_REGISTER2, &alarmRegister);  // ALARM_REGISTER2 
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Up Alarm Error Reg, Pos V Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, comment, slot, i);
			}
			ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100);
		}


        tester->DLogTestTitle("Vi16B Alarms, Neg V");

        for (i = startChannel, e_data = 0x2 ; i <= lastChannel ; i++, e_data = e_data<<2)
    	{
			if (i == 9)
				e_data = 0x2;

            ovi->SetCurrent (slot, i, -0.000300, 1.0, -1.0);
			ovi->WaituSec (100);
			ovi->ClearClampAlarms (slot);
    		WaitmSec (1);
			state = ovi->ClampAlarms (slot, i);

			sprintf (comment, " ");
			//passFlag &= tester->DLog (AUTONUM, "Neg Alarm, Fault", state, TRUE, TRUE, U_BOOL, comment, slot, i);
           passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Neg V Alarm, Fault", state != OVI_ALARM_NEGATIVE ? FALSE : TRUE, 
                                      TRUE, TRUE, U_BOOL, NULL, slot, i);
   	    
			sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
			ovi->ReadRegister (slot, VI_CONTROL_STATUS, &controlRegister);
			passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Alarm Error Bit, Neg V Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, comment, slot, i);
			
			if (tester->GetGParmBool("FactoryTestMode"))  // read register directly
			{
				if (i < 9)
				{
					lw_e_data = e_data;
					up_e_data = 0;
				}
				else
				{
					lw_e_data = 0;
					up_e_data = e_data;
				}

				sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
				ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Lw Alarm Error Reg, Neg V Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, comment, slot, i);

				sprintf (comment, "Addr 0x%x", ALARM_REGISTER2);
				ovi->ReadRegister (slot, ALARM_REGISTER2, &alarmRegister);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Up Alarm Error Reg, Neg V Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, comment, slot, i);
			}

			ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100);
		}
	
		// Current Alarms
		{
		    sbaSlot = SbaSlotForCageSlot (slot);
			sba->BoardInit (sbaSlot);
			ovi->BoardInit (slot);
			ovi->GateOn (slot);
			ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
			WaitmSec (10);

			for (i = startChannel ; i <= lastChannel ; i++)
    		{
				ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA, VI_RANGE_16V);
			}

			// short FORCEH_CAL to GND using the SBA
			sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_CAL,  SBA_RELAY_CLOSE);
			sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
			sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
			sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_CAL,  SBA_RELAY_CLOSE);

            tester->DLogTestTitle("Vi16B Alarms, Pos I");

            for (i = startChannel, e_data = 0x1 ; i <= lastChannel ; i++, e_data = e_data<<2)
    		{
				if (i == 9)
					e_data = 0x1;

				ovi->SetRelays (slot, i, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
				WaitmSec (10);
				ovi->SetVoltage (slot, i, 1.0, 0.00000100, -0.00000100, OVI_RANGE_5UA, VI_RANGE_4V);
				WaitmSec (1);
				ovi->ClearClampAlarms (slot);
				WaitmSec (1);
				state = ovi->ClampAlarms (slot, i);

				sprintf (comment, " ");
				//passFlag &= tester->DLog (AUTONUM, "Pos Alarm, Fault", state, TRUE, TRUE, U_BOOL, comment, slot, i);
                passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Pos I Alarm, Fault", state != OVI_ALARM_POSITIVE ? FALSE : TRUE, 
                                          TRUE, TRUE, U_BOOL, NULL, slot, i);

				sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
				ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Alarm Error Bit, Pos I Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, comment, slot, i);
			
				if (tester->GetGParmBool("FactoryTestMode"))  // read register directly
				{
					if (i < 9)
					{
						lw_e_data = e_data;
						up_e_data = 0;
					}
					else
					{
					lw_e_data = 0;
					up_e_data = e_data;
					}

					sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
					ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
					passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Lw Alarm Error Reg, Pos I Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, comment, slot, i);

					sprintf (comment, "Addr 0x%x", ALARM_REGISTER2);
					ovi->ReadRegister (slot, ALARM_REGISTER2, &alarmRegister);
					passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Up Alarm Error Reg, Pos I Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, comment, slot, i);
				}
				ovi->SetVoltage (slot, i, 0.0, 0.00000100, -0.00000100, OVI_RANGE_5UA, VI_RANGE_4V);
				ovi->SetRelays (slot, i, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
				WaitmSec (10);
			}

            tester->DLogTestTitle("Vi16B Alarms, Neg I");

            for (i = startChannel, e_data = 0x2 ; i <= lastChannel ; i++, e_data = e_data<<2)
    		{
				if (i == 9)
					e_data = 0x2;

				ovi->SetRelays (slot, i, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
				WaitmSec (10);
				ovi->SetVoltage (slot, i, -1.0, 0.00000100, -0.00000100, OVI_RANGE_5UA, VI_RANGE_16V);
				WaitmSec (1);
				ovi->ClearClampAlarms (slot);
				WaitmSec (1);
				state = ovi->ClampAlarms (slot, i);

				sprintf (comment, " ");
                passFlag &= tester->DLog (abs(VI16BCHK_AUTONUM), "Neg I Alarm, Fault", state != OVI_ALARM_NEGATIVE ? FALSE : TRUE, 
                                          TRUE, TRUE, U_BOOL, NULL, slot, i);

				sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
				ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
				passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Alarm Error Bit, Neg I Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, comment, slot, i);

				if (tester->GetGParmBool("FactoryTestMode"))  // read register directly
				{
					if (i < 9)
					{
						lw_e_data = e_data;
						up_e_data = 0;
					}
					else
					{
						lw_e_data = 0;
						up_e_data = e_data;
					}

					sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
					ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
					passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Lw Alarm Error Reg, Neg I Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, comment, slot, i);

					sprintf (comment, "Addr 0x%x", ALARM_REGISTER2);
					ovi->ReadRegister (slot, ALARM_REGISTER2, &alarmRegister);
					passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Up Alarm Error Reg, Neg I Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, comment, slot, i);
				}
				ovi->SetVoltage (slot, i, 0.0, 0.00000100, -0.00000100, OVI_RANGE_5UA, VI_RANGE_16V);
				ovi->SetRelays (slot, i, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
				WaitmSec (10);
			}

		sba->BoardInit (sbaSlot);
		WaitmSec (10);
		}
    }

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBDifferentialMeasure (UINT slot)
{
    int i, j, hi_chan, lo_chan;
    double result, mv_ng = 10357.0 / 10000.0 * 48.0 / 44.0;
	BOOL passFlag = TRUE;
	char comment[512];
	int channels = 16;

	tester->DLogTestTitle("Vi16B Differential Measure");

    ovi->BoardInit (slot);
	ovi->SetVi16BExtended (slot, TRUE);	
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

    {
        for (i = 1 ; i <= 2 ; i++)  // hi chan[1], low chan[2-16] and hi chan[2-16], low chan[1]
		{
			if (i == 1)
				hi_chan = 1;
			else
				lo_chan = 1;

            for (j = 2 ; j <= channels ; j++)
            {
				if (i == 1)
					lo_chan = j;
				else
					hi_chan = j;

                sprintf (comment, "Hi Chan %d and Low Chan %d", hi_chan, lo_chan);

				ovi->SetMeasure (slot, hi_chan, VI_MODE_VOLTAGE, VI_RANGE_44V);
				ovi->SetMeasure (slot, lo_chan, VI_MODE_VOLTAGE, VI_RANGE_44V);
                ovi->SetVoltage (slot, hi_chan, 44.0, 0.003, -0.003, OVI_RANGE_5MA, VI_RANGE_44V);
                ovi->SetVoltage (slot, lo_chan, 38.0, 0.003, -0.003, OVI_RANGE_5MA, VI_RANGE_44V);
                WaitmSec (3);
                result = ovi->MeasureDifferential (slot, hi_chan, lo_chan);
				result *= mv_ng;
            	passFlag &=tester->DLog (abs(VI16BCHK_AUTONUM), "Frc +44V,+38V Mea Dif V", result, 6.0 - (1.2 * g_gB), 6.0 + (1.2 * g_gB), U_V, comment, slot, j); // No slashes

                ovi->SetVoltage (slot, hi_chan, -4.0, 0.003, -0.003, OVI_RANGE_5MA, VI_RANGE_44V);
                ovi->SetVoltage (slot, lo_chan,  2.0, 0.003, -0.003, OVI_RANGE_5MA, VI_RANGE_44V);
                WaitmSec (3);
                result = ovi->MeasureDifferential (slot, hi_chan, lo_chan);
				result *= mv_ng;
            	passFlag &=tester->DLog (VI16BCHK_AUTONUM, "Frc -4V,+2V Mea Dif V", result, -6.0 - (1.2 * g_gB), -6.0 + (1.2 * g_gB), U_V, comment, slot, j); // No slashes

                ovi->SetVoltage (slot, lo_chan, 20.0, 0.003, -0.003, OVI_RANGE_5MA, VI_RANGE_44V);
            }
		}		
    }

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestBAnalogRelays (UINT slot)
{	
	int m_time = 10, chan = 1;  // chan for last 3 iterations
	double measure, mv_ng = 10357.0 / 10000.0;
    double mi_ng = 10357.0 / 10000.0;  //This, and mv_ng could use commenting.  Added for spr 119197
	BOOL passFlag = TRUE;
    char comment[512];

	// SBA Relays 912H0255-01F01		ANA 1	ANA 2	ANA 3	ANA 4
	// K15, SBA_RELAY_LO_SENSE_GND				closed			closed		
	// K14, SBA_RELAY_LO_FORCE_GND		closed			closed			
	// K13, SBA_RELAY_HI_SENSE_ANA4								closed
	// K12, SBA_RELAY_HI_FORCE_ANA3						closed
	// K11, SBA_RELAY_HI_SENSE_ANA2								closed
	// K10, SBA_RELAY_HI_FORCE_ANA1						closed
	// K 9, SBA_RELAY_LO_SENSE_ANA2				closed			closed	
	// K 8, SBA_RELAY_LO_FORCE_ANA1		closed			closed
	// VI16/VI16B Relays ANALOG 1-4		OVI	1F	OVI 1S	OVI 2F	OVI 2S

    UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("Vi16B Analog Relays");

    ovi->BoardInit (slot);
	sba->BoardInit (sbaSlot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	{
		//Check Analog 1 Relay
	    sprintf (comment, " ");
		ovi->SetCurrent (slot, OVI_CHAN1, 5e-6, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 1 for 50ua at 1V	
		WaitmSec (5);  // SPR 78797
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);
		ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_CLOSE, OVI_RELAY_FORCE); //close Analog 1 relay
		WaitmSec (m_time);
		measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
		measure *= mv_ng;
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Close Analog 1 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN1);

        // Changed from force current/measure voltage to force voltage measure current for open relay, SPR 119197
        ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_OPEN, OVI_RELAY_FORCE); //open Analog 1 relay
		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
        measure *= mi_ng;
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 1 Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, OVI_CHAN1); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 1 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN1);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
	
		//Check Analog 2 Relay
		ovi->SetCurrent (slot, OVI_CHAN1, 5e-6, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 1 for 50ua at 1V
        WaitmSec (5);	
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);
		ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_CLOSE, OVI_RELAY_SENSE); //close KRFS1A relay for analog 2 bus
		WaitmSec (m_time);
		measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
		measure *= mv_ng;
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Close Analog 2 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN1);

        // Changed from force current/measure voltage to force voltage measure current for open relay, SPR 119197
        ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_OPEN, OVI_RELAY_SENSE); //open analog 2
		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
        measure *= mi_ng;
		//measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 2 Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, OVI_CHAN1); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 2 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN1);

		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
		ovi->SetCurrent (slot, OVI_CHAN1, 0.0, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 1 to zero
	
		//Check Analog 3 Relay
	    sprintf (comment, " ");
		ovi->SetCurrent (slot, OVI_CHAN2, 5e-6, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 2 for 50ua at 1V	
		WaitmSec (5);  // SPR 78797
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);
		ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_CLOSE, OVI_RELAY_FORCE); //close KRFF2A relay for analog 3 bus
		WaitmSec (m_time);
		measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
		measure *= mv_ng;
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Close Analog 3 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN2);

        // Changed from force current/measure voltage to force voltage measure current for open relay, SPR 119197
        ovi->SetVoltage (slot, OVI_CHAN2, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_OPEN, OVI_RELAY_FORCE); //open analog 3
		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, OVI_CHAN2, &measure, 1, 1);
        measure *= mi_ng;
		//measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 3 Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, OVI_CHAN2); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 3 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN2);


		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);

		//Check Analog 4 Relay
		ovi->SetCurrent (slot, OVI_CHAN2, 5e-6, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 2 for 50ua at 1V	
		WaitmSec (5);  // SPR 78797
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);
		ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_CLOSE, OVI_RELAY_SENSE); //close Analog 4 relay
		WaitmSec (m_time);
		measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
		measure *= mv_ng;
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Close Analog 4 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN2);

        // Changed from force current/measure voltage to force voltage measure current for open relay, SPR 119197
        ovi->SetVoltage (slot, OVI_CHAN2, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_OPEN, OVI_RELAY_SENSE);
		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, OVI_CHAN2, &measure, 1, 1);
        measure *= mi_ng;
		//measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 4 Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, OVI_CHAN2); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open Analog 4 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN2);

		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
		ovi->SetCurrent (slot, OVI_CHAN2, 0.0, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 2 to zero

		ovi->BoardInit (slot);
		sba->BoardInit (sbaSlot);
		ovi->GateOn (slot);
		ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
		WaitmSec (10);

		sprintf (comment, " ");	
		// short FORCEH_CAL to FORCEL_CAL on the sba
		sba->ConnectDVMVoltage (sbaSlot);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);

		ovi->SetCurrent (slot, chan, 5e-6, 1.00, -1.00, OVI_RANGE_50UA, VI_RANGE_16V); //set current on OVI Channel 1 for 5ua at 1V	
		WaitmSec (5);  // SPR 78797
		ovi->SetRelays (slot, chan, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
		WaitmSec (m_time);
		measure = ovi->MeasureVoltage (slot, chan);
		measure *= mv_ng;
		passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Close ForceHL Relays", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, chan); // No slashes

        // Changed from force current/measure voltage to force voltage measure current for open relay, SPR 119197
        ovi->SetVoltage (slot, chan, 0.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->WriteRegister (slot, ANALOG_BUS_RELAYS, 0x4f);  // close GS to GND and CalBus to GND
		WaitmSec (m_time);
        ovi->MeasureCurrent (slot, chan, &measure, 1, 1);
        ovi->SetVoltage (slot, chan, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
        measure *= mi_ng;
		//measure = ovi->MeasureVoltage (slot, chan);
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open ForceH Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, chan); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open ForceH Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, chan); // SPR 109448

        ovi->SetVoltage (slot, chan, 0.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
		ovi->WriteRegister (slot, ANALOG_BUS_RELAYS, 0x1f);  // close GS to GND and CalBus to COM
		WaitmSec (m_time);
        ovi->SetVoltage (slot, chan, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA, VI_RANGE_16V);
        WaitmSec (5);
        ovi->MeasureCurrent (slot, chan, &measure, 1, 1);
        measure *= mi_ng;
		//measure = ovi->MeasureVoltage (slot, chan);
		//measure *= mv_ng;
		//passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open ForceL Relay", measure, 1.0 - (0.4 * g_gB), 1.0 + (0.4 * g_gB), U_V, NULL, slot, chan); // SPR 109448
        passFlag &= tester->DLog (VI16BCHK_AUTONUM, "Open ForceL Relay", measure, -0.000002, 0.000002, U_A, NULL, slot, chan); // SPR 109448

		ovi->BoardInit (slot);
		sba->BoardInit (sbaSlot);
		WaitmSec (10);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

void InitializeChecker (UINT slot)
{
	g_passFlag = TRUE;

    tester->DLogTestMessage(1, "");
    tester->DLogTestTitle("Vi16B Initialize Checker");

    const char* bType = "Slot Number";
    g_passFlag &= tester->DLog(0, bType, (double)slot, 0.0, (double)OEM_TOTAL_SLOTS, U_INT, NULL, slot, 0);

	ovi->BoardInit( slot);
	sba->BoardInit (SbaSlotForCageSlot(slot));

	if (tester->GetGParmBool("FactoryTestMode"))
		g_gB = 0.9;  // guardband 
	else
		g_gB = 1.0;

    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard)
	{
		g_calibrationState = oviBoard->GetCalibrated();
		oviBoard->SetCalibrated(CCV_NOT_RUN);
	}
}

void CleanupCheckerB (UINT slot)
{
	ovi->GateOff    (slot);
	ovi->BoardInit  (slot);
	sba->BoardInit  (SbaSlotForCageSlot(slot));

    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard && g_calibrationState != CCV_NONE)
		oviBoard->SetCalibrated(g_calibrationState);
}
