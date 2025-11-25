/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "../DynamicDigital/Include/DpcBase.h"
#include "HvdpIDriver.h"

#include "TraceMessage.h"

double	Hvdp_THVD, Hvdp_THVBD, Hvdp_THVBA, Hvdp_THVA;

//-----------------------------------------------------------------------------
// Hvdp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_HVDP);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiHvdpBoard* HvdpGetTestHeadBoard (UINT slot)
{
    return (StiHvdpBoard*) GetTestHeadBoard (slot, TH_SLOT_HVDP);
}
	
static int ValidHvdpSlot (UINT slot)
{
    if (! HvdpGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Hvdp");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}


STISTATUS HvdpBoardInit (UINT slot)
{
  int i;
  STISTATUS status = STISTATUS_OK;

    slot = ValidHvdpSlot (slot);
    if (slot != INVALIDSLOT)
    {
        STEPREG reg;
        ReadRegister  (slot, BOARD_ID, &reg);    // Initialize shadow.
        ReadRegister  (slot, INVENTORY_EEPROM, &reg);

		WriteRegister( slot, OUTPUT_ENABLE_REGISTER, RELAY_OUTPUT_DISABLE); // Disable Output
        WriteRegister (slot, RELAY_CONTROL_REGISTER, CONNECT_RELAY_OPEN); 

        for (i = 0 ; i < NUMBER_OF_PINS ; i++) {
            WriteRegister (slot, PIN_CONTROL_BASE + i * PIN_CONTROL_INC, PIN_RELAY_OPEN);
			ShadowHvdpPinRelay (slot, i, PIN_RELAY_OPEN);
        }
		WriteRegister( slot, OUTPUT_ENABLE_REGISTER, RELAY_OUTPUT_ENABLE); // Enable Output
		HvdpSetDelay (HVDP_DEFAULT_DELAYS, 0.0);
		ShadowHvdpBusRelay (slot, (STEPREG) (CONNECT_RELAY_OPEN));
    }
    else
        status = STISTATUS_ERROR;

    return status;
}


//**************************************************************************
//
// FUNCTION:    HvdpSetDelay
//
// PARAMETERS:  
//              
// 
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
STISTATUS HvdpSetDelay (HVDP_DELAY delay, double value)
{
  STISTATUS	status = STISTATUS_OK;

	switch (delay) {
	case HVDP_THVD_DELAY:
		Hvdp_THVD = value;
		break;
	case HVDP_THVBD_DELAY:
		Hvdp_THVBD = value;
		break;
	case HVDP_THVBA_DELAY:
		Hvdp_THVBA = value;
		break;
	case HVDP_THVA_DELAY:
		Hvdp_THVA = value;
		break;
	case HVDP_DEFAULT_DELAYS:
		Hvdp_THVD = DDP_HVDP_THVD;
		Hvdp_THVBD = DDP_HVDP_THVBD;
		Hvdp_THVBA = DDP_HVDP_THVBA;
		Hvdp_THVA = DDP_HVDP_THVA;
		break;
	default:
		Hvdp_THVD = DDP_HVDP_THVD;
		Hvdp_THVBD = DDP_HVDP_THVBD;
		Hvdp_THVBA = DDP_HVDP_THVBA;
		Hvdp_THVA = DDP_HVDP_THVA;
		break;
	}

	return status;
}


// Shadow Slot Based Functions
/*
	HVDP_PIN_BUSCON_RELAY = 0,
	HVDP_PIN_LVMODE_RELAY,	
	HVDP_PIN_HVBUFF_RELAY,
	HVDP_PIN_HVCMP_RELAY,
	HVDP_PIN_DUTCON_RELAY,
	HVDP_PIN_HVDRV_RELAY
*/
void ShadowHvdpPinRelay (UINT slot, UINT pin,  STEPREG reg)
{
  USHORT	i;
  STEPREG	l_reg = 0x0000;

	StiHvdpBoard* board = HvdpGetTestHeadBoard(slot);
	if (board) {
		for (i = 0x0000; i <= 5; i++) {
			l_reg = 1 << i;
			if ((l_reg & reg) > 0)
				board->ShadowPinRelay(pin, (HVDP_PIN_RELAY)i, HVDP_RELAY_OPEN);
			else
				board->ShadowPinRelay(pin, (HVDP_PIN_RELAY)i, HVDP_RELAY_CLOSE);
		}
	}
}
/*
	HVDP_ABUS1_RELAY = 0
	HVDP_ABUS2_RELAY = 1
	HVDP_ABUS3_RELAY = 2
	HVDP_ABUS4_RELAY = 3
	HVDP_CAL_HI_RELAY = 4
	HVDP_CAL_LO_RELAY = 5
	HVDP_DUT_LD_RELAY = 6
*/
void ShadowHvdpBusRelay (UINT slot, STEPREG reg)
{
  USHORT	i;
  STEPREG	l_reg = 0x0000;

	StiHvdpBoard* board = HvdpGetTestHeadBoard(slot);
	i = 0;
	if (board) {
		for (i = 0x0000; i <= 6; i++) {
			l_reg = 1 << i;
				if ((l_reg & reg) > 0)
					board->ShadowBusRelay((HVDP_BUS_RELAY)i, HVDP_RELAY_OPEN);
				else
					board->ShadowBusRelay((HVDP_BUS_RELAY)i, HVDP_RELAY_CLOSE);
		}
	}
//		board->SetShadowHvdpBusRelay (busrly, rlycmd);
}


void ShadowDPCSlot (UINT slotHV, UINT slotDPC)
{
	 StiHvdpBoard* board = HvdpGetTestHeadBoard(slotHV);
	 if (board)
		 board->ShadowDpcSlot (slotDPC);
}

