/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// IMON Measure Current Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "Hcovi/HcoviIDriver.h"  //Required for W/R to registers

static double SingleChannelMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
    double result = 0.0;
    STISTATUS status = hcovi->MeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = hcovi->ReadMeasuredAverage (slot, samples);
    return result;
}

bool Test_Imon( UINT slot)
{
	// =========================================================================
	// 
	// ========================================================================= 
    char comment[512];
    char comment1[512];
    double measured1;
	double prog_voltage;
    int m_time = 3;
	int channel;
	UINT slave_channels[8];
	int master_channel;
	int slave_channel;
	int number_channels;
	double Iload, currNom, currHi, currLo;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);

	STEPREG wdata, rdata;
	int load_channel;

    tester->DLogTestTitle("hcovi_ck: Imon");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* connect the channel to a 200K ohm resistor on the SBA via the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3
		sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); //SSBA relay K21 (200K ohm resistor)
		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_CLOSE);

		master_channel = 1;
		prog_voltage = 8.0;	//Programmed Voltage
        int totalChannel = 8; // for HCOVI

		/* Check Imon relays by turning on 1 slave channel at a time with channel 1 as master */
		for ( number_channels = 1 ; number_channels <= 7 ; number_channels++)
        {

			switch (number_channels) 
			{
			case 1:
    			/* Channel 1 Master, Channels 2 slave */
				{
					slave_channels[0] = 2;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2");	
				}
				break;
			case 2:
    			/* Channel 1 Master, Channels 2-3 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3");	
				}
				break;
			case 3:
    			/* Channel 1 Master, Channels 2-4 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 4, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3, 4");	
				}
				break;
			case 4:
    			/* Channel 1 Master, Channels 2-5 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					slave_channels[3] = 5;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 4, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 5, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3, 4, 5");	
				}
				break;
			case 5:
    			/* Channel 1 Master, Channels 2-6 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					slave_channels[3] = 5;
					slave_channels[4] = 6;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 4, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 5, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 6, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3, 4, 5, 6");	
				}
				break;
			case 6:
				/* Channel 1 Master, Channels 2-7 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					slave_channels[3] = 5;
					slave_channels[4] = 6;
					slave_channels[5] = 7;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 4, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 5, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 6, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 7, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3, 4, 5, 6, 7");	
				}
				break;
			case 7:
    			/* Channel 1 Master, Channels 2-8 slave */
				{
					slave_channels[0] = 2;
					slave_channels[1] = 3;
					slave_channels[2] = 4;
					slave_channels[3] = 5;
					slave_channels[4] = 6;
					slave_channels[5] = 7;
					slave_channels[6] = 8;
					hcovi->SetRelays( slot, 1, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 2, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 3, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 4, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 5, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 6, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 7, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					hcovi->SetRelays( slot, 8, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
					sprintf(comment1,"Master Chan 1, Slave Chan 2, 3, 4, 5, 6, 7, 8");	
				}
				break;
			}
 
			/* Setup all channels to measure current. Need to do this in before going into Parallel mode */
			/* in order to measure current on each individual channel without causing trace errors. */
			for ( channel = 1; channel <= 8 ; channel++)
				hcovi->SetMeasure(slot, channel, HCOVI_MODE_CURRENT, HCOVI_RANGE_50UA, FALSE);

			hcovi->SetParallel( slot, master_channel, slave_channels, number_channels, TRUE);
			hcovi->SetCompensation( slot, master_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_50US);			
			hcovi->SetVoltage( slot, master_channel, prog_voltage, 0.00005, -0.00005, HCOVI_RANGE_50UA, HCOVI_RANGE_8V); 
			hcovi->GateOn( slot, master_channel);  
			WaitmSec (m_time);
			WaitmSec (400);

			/* Check that each channel is sharing by measuring I on the channel */
			measured1 = 0.0;

			for ( channel = 1 ; channel <= (number_channels + 1) ; channel++)
	        {
				Iload = (prog_voltage / 200000);  // prog_voltage/200K
				currNom = Iload / (number_channels + 1); // current / number of channels

				if (number_channels > 3)
				{
					currLo = currNom * 0.50;
					currHi = currNom * 1.50;
				}
				else
				{
					currLo = currNom * 0.75;
					currHi = currNom * 1.25;
				}

				measured1 =SingleChannelMeasureAverageCurrent(slot, channel, 1000, 5.04e-6);
				passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * number_channels, "Measure I via channel", measured1, currLo, currHi, U_uA, NULL, slot, channel);
			}

			Iload = (prog_voltage / 200000);  // prog_voltage/200K
			currNom = Iload; 
			currLo = currNom * 0.75;
			currHi = currNom * 1.25;

			hcovi->MeasureParallelCurrent(slot, master_channel, &measured1, 1, 5.04e-6);
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 1), "Measure I via IMON", measured1, currLo, currHi, U_uA, comment1, slot, master_channel);

			hcovi->GateOff( slot, master_channel);  
			WaitmSec (m_time);
			hcovi->SetParallel (slot, master_channel, slave_channels, number_channels, FALSE);
			WaitmSec (m_time);
			WaitmSec (400);

			/* disconnect the channels to 200K and GND via the CAL bus. */
			for ( channel = 1 ; channel <= 8 ; channel++)
			{
				hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			}


		}

		WaitmSec (m_time);

		/* disconnect the channel from GND and the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K3
		sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); //SSBA relay K21

		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_OPEN);


		// =======================================================
		// Test Imon to Analog_1 and Imon to Analog_3.
		// Place channel 7&8 in parallel mode and use ch 6 as
		// load pin (FI) to test KDAB2A Imon to Analog_1.
		// Place channel 7&8 in parallel mode and use ch 6 as
		// load pin (FI) to test KDAB3A Imon to Analog_3.
		// ======================================================= 

		sba->BoardInit(sbaSlot);
		hcovi->BoardInit( slot);
		WaitmSec (10);

		/* connect SBA Kelvin Relays. Kelin_LO to Analog_1 & Analog_2 and Kelin_HI to Analog_3 to Analog_4 */
		sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_LO, SBA_RELAY_CLOSE); //SSBA relay K0A
		sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_HI, SBA_RELAY_CLOSE); //SSBA relay K1A

		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE); //SSBA relay K9
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_CLOSE); //SSBA relay K12
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE); //SSBA relay K14

		prog_voltage = 4.0;
		master_channel = 7;
		slave_channels[0] = 8;
		slave_channel = slave_channels[0];
		number_channels = 1;
		load_channel = 6;
		hcovi->SetRelays( slot, load_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
		hcovi->SetRelays( slot, master_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
		hcovi->SetRelays( slot, slave_channels[0], HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_CLOSE);
		WaitmSec (m_time);

		hcovi->SetCompensation( slot, load_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_50US);			
		hcovi->SetCurrent( slot, load_channel, -0.00005, 8.0, -2.0, HCOVI_RANGE_50UA); //Set load pin to draw -50uA
		WaitmSec (m_time);

		/* Setup all channels to measure current. Need to do this in before going into Parallel mode */
		/* in order to measure current on each individual channel without causing trace errors. */
		for ( channel = master_channel; channel <= slave_channel ; channel++)
			hcovi->SetMeasure(slot, channel, HCOVI_MODE_CURRENT, HCOVI_RANGE_50UA, FALSE);

		hcovi->SetParallel( slot, master_channel, slave_channels, number_channels, TRUE);
		hcovi->SetCompensation( slot, master_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_50US);			
		hcovi->SetVoltage( slot, master_channel, prog_voltage, 0.00005, -0.00005, HCOVI_RANGE_50UA, HCOVI_RANGE_8V); 
		hcovi->GateOn( slot, load_channel);  
		WaitmSec (m_time);
		hcovi->GateOn( slot, master_channel);  
		WaitmSec (m_time);
		WaitmSec (400);

		/* Check that each channel is sharing by measuring I on the channel */
		measured1 = 0.0;

		for ( channel = master_channel ; channel <= slave_channel; channel++)
	    {
			Iload = 0.00005;
			currNom = Iload / (number_channels + 1); // current / number of channels
			currLo = currNom * 0.75;
			currHi = currNom * 1.25;
			measured1 =SingleChannelMeasureAverageCurrent(slot, channel, 1000, 5.04e-6);
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 2), "Measure I via channel", measured1, currLo, currHi, U_uA, NULL, slot, channel);
		}

		Iload = 0.00005;
		currNom = Iload; 
		currLo = currNom * 0.75;
		currHi = currNom * 1.25;
		sprintf(comment,"Master Chan %d, Slave Chan %d, Load Chan %d", master_channel, slave_channel, load_channel);
		hcovi->MeasureParallelCurrent(slot, master_channel, &measured1, 1, 5.04e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 3), "Measure I via IMON", measured1, currLo, currHi, U_uA, comment, slot, master_channel);

#if 0 // this test is flawed. It never worked before
		/* Connect Analog 2&4 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata | 0x000a; // Turn on relays KRFS1A and KRFS2A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		/* Connect Imon to Analog 1 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata | 0x0020; // Turn on relay KDAB2A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		sprintf(comment,"IMON Analog_1 Relay Closed");
		hcovi->MeasureVoltage (slot, 1, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 4), "IMON Relay MV Chan 1", measured1, -0.72, -0.48, U_V, comment, slot, master_channel);

		/* Disconnect Imon to Analog 1 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata & 0xffdf; // Turn off relay KDAB2A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		sprintf(comment,"IMON Analog_1 Relay Open");
		hcovi->MeasureVoltage (slot, 1, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 5), "IMON Relay MV Chan 1", measured1, -0.2, 0.2, U_V, comment, slot, master_channel);

		/* Connect Imon to Analog 3 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata | 0x0040; // Turn on relay KDAB3A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		sprintf(comment,"IMON Analog_3 Relay Closed");
		hcovi->MeasureVoltage (slot, 2, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 4), "IMON Relay MV Chan 2", measured1, -0.72, -0.48, U_V, comment, slot, master_channel);

		/* Disconnect Imon to Analog 3 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata & 0xffbf; // Turn off relay KDAB3A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		sprintf(comment,"IMON Analog_3 Relay Open");
		hcovi->MeasureVoltage (slot, 2, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (totalChannel + 5), "IMON Relay MV Chan 2", measured1, -0.2, 0.2, U_V, comment, slot, master_channel);

#endif
		/* Disconnect Analog 2&4 Bus relays */
		hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata); // 04A
		wdata = rdata & 0xfff5; // Turn off relays KRFS1A and KRFS2A
		hcovi->WriteRegister (slot, RELAY_ANALOG, wdata); // 04A
		WaitmSec (m_time);
 
		hcovi->GateOff( slot, load_channel);  
		WaitmSec (m_time);
		hcovi->GateOff( slot, master_channel);  
		WaitmSec (m_time);
		hcovi->SetParallel (slot, master_channel, slave_channels, number_channels, FALSE);
		WaitmSec (m_time);
		WaitmSec (400);


		/* disconnect the CAL bus. */
		for ( channel = 1 ; channel <= 8 ; channel++)
		{
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
		}

		hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_OPEN);

		/* Disconnect SBA Kelvin Relays. Kelin_LO to Analog_1 & Analog_2 and Kelin_HI to Analog_3 to Analog_4 */
		sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_LO, SBA_RELAY_OPEN); //SSBA relay K0A
		sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_HI, SBA_RELAY_OPEN); //SSBA relay K1A

		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN); //SSBA relay K9
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_OPEN); //SSBA relay K12
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN); //SSBA relay K14


	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}
