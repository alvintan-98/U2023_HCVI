/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef HvdpIDriver_H
#define HvdpIDriver_H

#include "HvdpBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Hvdp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Hvdp board register map.
// Hvdp board Register Address Map

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM		0x0001
#define OUTPUT_ENABLE_REGISTER	0x0010
#define RELAY_CONTROL_REGISTER	0x0011
#define PIN_CONTROL_BASE		0x0100
#define PIN_CONTROL_INC			1

#define NUMBER_OF_PINS			16
#define NUMBER_PIN_RELAYS		6
#define NUMBER_BUS_RELAYS		8
#define NUMBER_PIN_MODES		4

// Hvdp Relay Register Output operation

#define RELAY_OUTPUT_ENABLE		0x0001
#define RELAY_OUTPUT_DISABLE	0x0000
#define RELAY_OUTPUT_MASK		0x0001

// Hvdp Pin Relay Operating modes 
// 0 is close relay, 1 is open relay
#define	HVDP_MODE_BYPASS		0x000EC	// close relay 12, 13 and 15
#define	HVDP_MODE_IO			0x00C2	// close relays 11,13,15
#define	HVDP_MODE_COMPARE		0x00E2	// close relays 11, 13, 15 and 16
#define	HVDP_MODE_DRIVER		0x00CA	// close relays 11, 13, 14 and 15

#define	PIN_RELAY_OPEN			0x00FF	// open all relay

#define	PIN_HV_DRIVE_OPEN		0x00000020	// open HV DRIVE relay 14
#define	PIN_HV_DUT_OPEN			0x00000010	// open DUT relay 13
#define	PIN_HV_COMP_OPEN		0x00000008	// open COMPARATOR relay 16
#define	PIN_HV_BUFF_OPEN		0x00000004	// open BUFFER relay 11
#define	PIN_HV_BYPASS_OPEN		0x00000002	// open LV MODE relay 12
#define	PIN_HV_BUS_OPEN			0x00000001	// open BUS relay 15

#define	PIN_RELAY_CLOSE			0x0000	// close all relay
#define	PIN_RELAY_MASK			0x00FF	// filters none relay bits from the register

#define PIN_MODE_MASK			0x002E	// Only bits 1, 2, 3 and 5 are affected

#define PIN_MODE_MASK_NONE		0xFFFFFFFF
#define PIN_MODE_MASK_R11		0xFFFFFFFB
#define PIN_MODE_MASK_R12		0xFFFFFFFD
#define PIN_MODE_MASK_R13		0xFFFFFFEF
#define PIN_MODE_MASK_R14		0xFFFFFFDF
#define PIN_MODE_MASK_R15		0xFFFFFFFE
#define PIN_MODE_MASK_R16		0xFFFFFFF7
#define PIN_MODE_MASK_R17		0xFFFFFF7F

#define PIN_MODE_MASK_OUT		0xFFFFFFD1

// Hvdp PIN Relays 0 is close, 1 is open
#define	CONNECT_PIN_CMP			0x00F7	// Relay 16 Closed
#define	CONNECT_PIN_BUS			0x00FE	// Relay 15 Closed
#define	CONNECT_PIN_HVDRV		0x00DF	// Relay 14 Closed
#define	CONNECT_PIN_DUT			0x00EF	// Relay 13 Closed
#define	CONNECT_PIN_LV			0x00FD	// Relay 12 Closed
#define	CONNECT_PIN_HVBUF		0x00FB	// Relay 11 Closed
#define CONNECT_PIN_OPEN		0x00FF	// Open all

// Hvdp BUS Relay Connect modes
#define	CONNECT_DUT_LOAD		0x00BF	// Close Relay 17
#define	CONNECT_CAL_FORCEL		0x00DF	// Close Relay 21
#define	CONNECT_CAL_FORCEH		0x00EF	// Close Relay 20
#define	CONNECT_ABUS4			0x00F7	// Close Relay 
#define	CONNECT_ABUS3			0x00FB	// Close Relay 19
#define	CONNECT_ABUS2			0x00FD	// Close Relay
#define	CONNECT_ABUS1			0x00FE	// Close Relay 18
#define	CONNECT_ATTENUATOR		0x007F	// Close Attenuator relay
#define CONNECT_RELAY_OPEN		0x00FF	// Open ALL Common Relays

#define	HVDP_BUS_RELAY_MASK		0x007F	// filters none relay bits from the register

#define	HVDP_UPPER_BIT_MASK		0x00FF

#define HVDP_ATTENUATOR_ON		0x007F	// Bt 7 = 0 -> divide by 8
#define HVDP_ATTENUATOR_OFF		0x0080	// Bt 7 = 1 -> divide by 1

C_DRIVER_API IDRIVERS_API STISTATUS HvdpBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvdpSetDelay (HVDP_DELAY delay, double value);

C_DRIVER_API IDRIVERS_API void ShadowHvdpPinRelay (UINT slot, UINT pin, STEPREG reg);
C_DRIVER_API IDRIVERS_API void ShadowHvdpBusRelay (UINT slot, STEPREG rlycmd);
C_DRIVER_API IDRIVERS_API void ShadowDPCSlot (UINT slotHV, UINT slotDPC);

#ifdef __cplusplus
extern StiHvdpBoard* HvdpGetTestHeadBoard (UINT slot);
#endif
#endif
