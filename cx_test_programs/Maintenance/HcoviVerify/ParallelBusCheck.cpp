/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Parallel Ishare Check
// ========================================================================= 

#include "HcoviVerify.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

static double SingleChannelMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
    double result = 0.0;
    STISTATUS status = hcovi->MeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = hcovi->ReadMeasuredAverage (slot, samples);
    return result;
}

bool Test_ParallelBus( UINT slot)
{
	// =========================================================================
	// 
	// ========================================================================= 
    char comment[512];
    double measured1;
	double prog_voltage;
    double measured_master;
    double measured_array[10];
	UINT slave_channels[8];
	int master_channel;
	int number_channels;
	int channel, start_channel, end_channel;
    int m_time = 3;
	double Iload, currNom, currHi, currLo;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);
    int testID = abs(HCOVIVFY_AUTONUM);

    tester->DLogTestTitle("HCOVI Verify Parallel Bus");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

    if (sba->IsNotSsba(sbaSlot)) 
    {
        tester->DLogTestMessage(1, "HCOVI Verify, Imon: Cannot test with Step Bus 1");	
		return true;;
    }

		/* connect the channel to a 200K ohm resistor on the SBA via the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3
		sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); //SSBA relay K21 (200K ohm resistor)
		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_CLOSE);

		prog_voltage = 8.0; //Programmed Voltage

		for ( master_channel = 1 ; master_channel <= 7 ; master_channel = master_channel + 2)
        {
			switch (master_channel) 
			{
			case 1:
    			/* Channel 1 Master, Channels 2-8 slaves */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					slave_channels[3] = 5;
					slave_channels[4] = 6;
					slave_channels[5] = 7;
					slave_channels[6] = 8;
					start_channel = 1;
					end_channel = 8;
					number_channels = 7;
				}
				break;
			case 3:
    			/* Channel 3 Master, Channel 4 slave */
				{
					slave_channels[0] = 4;
					start_channel = 3;
					end_channel = 4;
					number_channels = 1;
				}
				break;
			case 5:
				/* Channel 5 Master, Channels 6-8 slaves */
				{
					slave_channels[0] = 6;
					slave_channels[1] = 7;
					slave_channels[2] = 8;
					start_channel = 5;
					end_channel = 8;
					number_channels = 3;
				}
				break;
			case 7:
    			/* Channel 7 Master, Channel 8 slave */
				{
					slave_channels[0] = 8;
					start_channel = 7;
					end_channel = 8;
					number_channels = 1;
				}
				break;
			}
 

			/* connect the channels to GND via the CAL bus. */
			for ( channel = start_channel ; channel <= end_channel ; channel++)
			{
				hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			}

			/* Setup all channels to measure current. Need to do this in before going into Parallel mode */
			/* inoder to measure current on each individual channel without causing trace errors. */
			for ( channel = 1; channel <= 8 ; channel++)
				hcovi->SetMeasure(slot, channel, HCOVI_MODE_CURRENT, HCOVI_RANGE_50UA, FALSE);

			hcovi->SetParallel( slot, master_channel, slave_channels, number_channels, TRUE);

			hcovi->SetCompensation( slot, master_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_50US);
			
			Iload = (prog_voltage / 200000);
			currNom = Iload / (number_channels + 1); // current / number of channels


			hcovi->SetVoltage( slot, master_channel, prog_voltage, 0.00005, -0.00005, HCOVI_RANGE_50UA, HCOVI_RANGE_8V); 
			hcovi->GateOn( slot, master_channel);  
			WaitmSec (m_time);
			WaitmSec (400);

			measured_master = 0.0;
			measured1 = 0.0;
			for ( channel = 0; channel <= 9 ; channel++)
				measured_array[channel] = 0.0;

			/* Measure current on all the channels. */
			for ( channel = start_channel ; channel <= end_channel ; channel++)
			{
				sprintf(comment,"Measured I");
				measured_array[channel] =SingleChannelMeasureAverageCurrent(slot, channel, 1000, 5.04e-6);
				measured1 =  measured1 + measured_array[channel];

				switch (master_channel) 
				{
				case 1:
    				/* Channel 1 Master, Channels 2-8 slaves */
					currLo = currNom * 0.50;
					currHi = currNom * 1.50;
					passFlag &= tester->DLog(testID, "Parallel Ishare Chan1 Master Chan 2-8 Slaves", measured_array[channel], currLo, currHi, U_uA, comment, slot, channel);
					break;
				case 3:
    				/* Channel 3 Master, Channel 4 slave */
					currLo = currNom * 0.75;
					currHi = currNom * 1.25;
					passFlag &= tester->DLog(testID, "Parallel Ishare Chan3 Master Chan 4 Slave", measured_array[channel], currLo, currHi, U_uA, comment, slot, channel);
					break;
				case 5:
					/* Channel 5 Master, Channels 6-8 slaves */
					currLo = currNom * 0.75;
					currHi = currNom * 1.25;
					passFlag &= tester->DLog(testID, "Parallel Ishare Chan5 Master Chan 6-8 Slaves", measured_array[channel], currLo, currHi, U_uA, comment, slot, channel);
					break;
				case 7:
    				/* Channel 7 Master, Channel 8 slave */
					currLo = currNom * 0.75;
					currHi = currNom * 1.25;
					passFlag &= tester->DLog(testID, "Parallel Ishare Chan7 Master Chan 8 Slave", measured_array[channel], currLo, currHi, U_uA, comment, slot, channel);
					break;
				}


			}

			/* Calculate total current from all the channels. */
			currNom = Iload;
			currLo = currNom * 0.75;
			currHi = currNom * 1.25;

			sprintf(comment,"Total Measured I Calculated");
 
			switch (master_channel) 
			{
			case 1:
    			/* Channel 1 Master, Channels 2-8 slaves */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan1 Master Chan 2-8 Slaves", measured1, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 3:
    			/* Channel 3 Master, Channel 4 slave */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan3 Master Chan 4 Slave", measured1, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 5:
				/* Channel 5 Master, Channels 6-8 slaves */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan5 Master Chan 6-8 Slaves", measured1, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 7:
    			/* Channel 7 Master, Channel 8 slave */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan7 Master Chan 8 Slave", measured1, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			}



			/* Measure total current from master channel. */
			currNom = Iload;
			currLo = currNom * 0.75;
			currHi = currNom * 1.25;

			measured_master = hcovi->MeasureAverageCurrent (slot, master_channel, 1000, 5.04e-6);
			sprintf(comment,"Total Measured I on Master Channel");
 
			switch (master_channel) 
			{
			case 1:
    			/* Channel 1 Master, Channels 2-8 slaves */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan1 Master Chan 2-8 Slaves", measured_master, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 3:
    			/* Channel 3 Master, Channel 4 slave */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan3 Master Chan 4 Slave", measured_master, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 5:
				/* Channel 5 Master, Channels 6-8 slaves */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan5 Master Chan 6-8 Slaves", measured_master, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			case 7:
    			/* Channel 7 Master, Channel 8 slave */
				passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "Parallel Ishare Chan7 Master Chan 8 Slave", measured_master, currLo, currHi, U_uA, comment, slot, master_channel);
				break;
			}

			testID = testID + 3*abs(HCOVIVFY_AUTONUM);

			hcovi->GateOff( slot, master_channel);  
			WaitmSec (m_time);
			hcovi->SetParallel (slot, master_channel, slave_channels, number_channels, FALSE);
			WaitmSec (400);

			/* disconnect the channels to GND via the CAL bus. */
			for ( channel = start_channel ; channel <= end_channel ; channel++)
			{
				hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			}
			WaitmSec (m_time);

		}

		/* disconnect the channel from GND and the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); //SSBA relay K21
		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_OPEN);

	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}
