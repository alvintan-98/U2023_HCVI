/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Diagnostic Registers
// ========================================================================= 

#include "TestExecApi.h"
#include "HcoviChecker.h"
#include "Hcovi/HcoviIDriver.h"  //Required for W/R to registers


STEPREG Convert (UINT slot)
{
    STEPREG int_data;

	hcovi->WaituSec (10);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x3002); // Reset FIFO.
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0002);
	hcovi->WriteRegister (slot, AVERAGE_NUMBER, 2);
	hcovi->ReadRegister (slot, AVERAGE_NUMBER, &int_data);

	hcovi->WriteRegister (slot, AVERAGE_DELAY, 0x2a);  // 42 * .12uS = 5.04uS
	hcovi->ReadRegister( slot, AVERAGE_DELAY, &int_data);

	hcovi->WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0000);    // Clear measure modes 2 or 3.
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0002);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0402); // Start mode 1 measure.
	WaitmSec (1);

	hcovi->ReadRegister (slot, HV_DATAFIFO, &int_data);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0002);

	return (int_data);
}


bool TestADCRef( UINT slot)
{
	BOOL passFlag = TRUE;
	STEPREG data;
	int channel = 0,i;
	short signed_offset, signed_voltage; // short is an integer value -32,768 to 32,767
	short signed_offset_diff_gain;
	double VoltsPerBit, MVolts;

    tester->DLogTestTitle("hcovi_ck: ADC Reference");

	VoltsPerBit = 10.0 / 32767.0 * ((10000.0 + 357.0) / 10000.0);  // use this line to set to nominal gain value, was negative

	/************************/
	/* Test GND to GND X1   */
	/************************/
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x0000); // select GND
	
	data = Convert(slot);
	signed_offset = (short)data ;
	MVolts = signed_offset * VoltsPerBit;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "GND to GND Gain X1", MVolts, -0.1, 0.1, U_V, NULL, slot, channel);  // was +/- 0.2V

	/************************/
	/* Test GND to GND  X2  */
	/************************/
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x4000); // select GND
	
	data = Convert(slot);
	signed_offset_diff_gain = (short)data ;
	MVolts = signed_offset_diff_gain * VoltsPerBit;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "GND to GND Gain X2", MVolts, -0.2, 0.2, U_V, NULL, slot, channel);  // was +/- 0.4V

	/************************/
	/* Test GND to GND  X4  */
	/************************/
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x8000); // select GND
	
	data = Convert(slot);
	signed_offset_diff_gain = (short)data ;
	MVolts = signed_offset_diff_gain * VoltsPerBit;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "GND to GND Gain X4", MVolts, -0.4, 0.4, U_V, NULL, slot, channel);  // was +/- 0.8V

	/************************/
	/* Test GND to GND  X8  */
	/************************/
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0xc000); // select GND
	
	data = Convert(slot);
	signed_offset_diff_gain = (short)data ;
	MVolts = signed_offset_diff_gain * VoltsPerBit;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "GND to GND Gain X8", MVolts, -0.8, 0.8, U_V, NULL, slot, channel);  // was +/- 1.6V

	/************************/
	/* Test +10V Reference  */
	/************************/
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x0200); // select +10V
	
	data = Convert(slot);
	signed_voltage = ((short)data - signed_offset); // non invert PMUX
	MVolts = signed_voltage * VoltsPerBit;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "+10V Reference", MVolts, 9.8, 10.2, U_V, NULL, slot, channel);

	/**************************************/
	/* Test DGS to GND on all 8 channels  */
	/**************************************/
	hcovi->WriteRegister ( slot, RELAY_SENSE, 0x8000); // Enable all channels GS to GND
	
    tester->DLogTestTitle("hcovi_ck: ADC Ref DGS to GND");

	for (i = 0, channel = 1 ; i <= 7 ; i++, channel++)
    {
		hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, (0x1000 | ( i << 0x6)));
	
		data = Convert(slot);
		signed_voltage = ((short)data - signed_offset); // non invert PMUX
		MVolts = signed_voltage * VoltsPerBit;
		passFlag &= tester->DLog (abs(HCOVICHK_AUTONUM), "DGS to GND", MVolts, -0.1, 0.1, U_V, NULL, slot, channel);  // was +/- 0.2V
	}
	hcovi->WriteRegister ( slot, RELAY_SENSE, 0x0000); // Disable all channels GS to GND
	hcovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x0000);

	g_passFlag &= passFlag;
	return passFlag;
}

