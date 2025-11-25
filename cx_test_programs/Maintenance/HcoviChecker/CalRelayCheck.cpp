/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Cal Relay Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_CalRelay ( UINT slot)
{
    // =========================================================================
    // This test will verify the operation of the cal relays. The test will force
    // a current of 100uA with the Vclamps set to 1V. The channel under test will
    // connect to GND via the cal high relay via CalBus and the SBA board. 
    // The voltage will be measured. If voltage =0V then the cal relay will be
    // closed, if the voltage = 1V then the cal relay is open. The test is repeat
    // using the CAL LO relay  on the channel to connect to GND. This will test 
    // the CAL LO relay.
    // ========================================================================= 
    double measured1;
    int m_time = 3;
    int channel;
    double vclampNom, vclampHi, vclampLo;
    BOOL passFlag = TRUE;
    UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("hcovi_ck: Cal Bus Relay");

    sba->BoardInit(sbaSlot);
    hcovi->BoardInit( slot);
    WaitmSec (10);

        /* connect the SBA HF to LF and to GND via the CAL bus. */
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14

        for ( channel = 1 ; channel <= 8 ; channel++)
        {
            hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

            /* Verify Cal Hi relay is open. */
            hcovi->GateOn( slot, channel);

            vclampNom = 1.0;
            vclampLo = (vclampNom + 0.16) * 0.8; // Added 0.16 for Vclamp offset for -01
            vclampHi = (vclampNom + 0.16) * 1.2; // Added 0.16 for Vclamp offset for -01

            hcovi->SetCurrent( slot, channel, 0.0001, 1.0, -1.0, HCOVI_RANGE_500UA);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
            passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Cal Relay, ForceH Cal Open", measured1, vclampLo, vclampHi, U_V, NULL, slot, channel);

            hcovi->GateOff( slot, channel);
            WaitmSec (m_time);

            /* Connect CAL HI relay to calbus and verify it's closed. */
            hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

            hcovi->GateOn( slot, channel);

            vclampNom = 0.0;
            vclampLo = -0.2;
            vclampHi = 0.2;

            hcovi->SetCurrent( slot, channel, 0.0001, 1.0, -1.0, HCOVI_RANGE_500UA);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
            passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Cal Relay, ForceH Cal Closed", measured1, vclampLo, vclampHi, U_V, NULL, slot, channel);

            hcovi->GateOff( slot, channel);
            WaitmSec (m_time);

            /* disconnect the channel from the CAL bus. */
            hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
            WaitmSec (m_time);

        }

        /* connect the SBA HF to LF. Use the cal Lo relay on the channel to GND*/
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3
        int numDlog = 2;

        for ( channel = 1 ; channel <= 8 ; channel++)
        {
            hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

            /* Verify Cal Hi relay is open. */
            hcovi->GateOn( slot, channel);

            vclampNom = 1.0;
            vclampLo = (vclampNom + 0.16) * 0.8; // Added 0.16 for Vclamp offset for -01
            vclampHi = (vclampNom + 0.16) * 1.2; // Added 0.16 for Vclamp offset for -01

            hcovi->SetCurrent( slot, channel, 0.0001, 1.0, -1.0, HCOVI_RANGE_500UA);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
            passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM)*(numDlog + 1), "Cal Relay, ForceH & ForceL Cal Open", measured1, vclampLo, vclampHi, U_V, NULL, slot, channel);

            hcovi->GateOff( slot, channel);
            WaitmSec (m_time);

            /* Connect CAL HI relay to calbus and verify it's closed. */
            hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
            hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_CLOSE);

            hcovi->GateOn( slot, channel);

            vclampNom = 0.0;
            vclampLo = -0.2;
            vclampHi = 0.2;

            hcovi->SetCurrent( slot, channel, 0.0001, 1.0, -1.0, HCOVI_RANGE_500UA);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
            passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Cal Relay, ForceH & ForceL Cal Closed", measured1, vclampLo, vclampHi, U_V, NULL, slot, channel);

            hcovi->GateOff( slot, channel);
            WaitmSec (m_time);

            /* disconnect the channel from the CAL bus. */
            hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
            hcovi->ConnectLocalGroundSense( slot, HCOVI_RELAY_OPEN);
            WaitmSec (m_time);

        }


        /* disconnect the SBA HF to LF and to GND via the CAL bus. */
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K3
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
        sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14


    hcovi->BoardInit( slot);
    sba->BoardInit(sbaSlot);

    g_passFlag &= passFlag;
	return passFlag;
}
