#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_AUTOCAL_LOADBOARD_H
#define RF16LIB_AUTOCAL_LOADBOARD_H

#include "rf16ConnectMode.h"
#include "GIDrivers.h"          // STISTATUS
#include "Rf16Board.h"




#define RF_LOADBOARD_NOISE_SOURCE_POWER_OFF false
#define RF_LOADBOARD_NOISE_SOURCE_POWER_ON true

/*
char *AutoRfLoadBoardModeTxt[RF_LOADBOARD_MODE_LAST] = 
{
	"Terminated, Open",
	"Terminated, Short",
	"Terminated, 50 Ohms",
	"Terminated, 75 Ohms",
	"PowerMeter",
	"Noise Source",
	"Port-to-Port, 0dB",
	"Port-to-Port, -10dB"
}
 */

// Modes:
// RF_LOADBOARD_MODE_TERMINATE_OPEN,
// RF_LOADBOARD_MODE_TERMINATE_SHORT,
// RF_LOADBOARD_MODE_TERMINATE_50OHM,
// RF_LOADBOARD_MODE_TERMINATE_75OHM,
// RF_LOADBOARD_MODE_RF_METER,
// RF_LOADBOARD_MODE_NOISE_SOURCE
// are associated with a single Port ID.  
// When setting the RF Load-Board to any of these modes, the user will specify portA only.
// When getting the RF Load-Board, and it is in any of these modes, the *portA will be set to the currently connected Port ID and *portB will be set to RF_LOADBOARD_PORT_NONE.
// Modes:
// RF_LOADBOARD_MODE_PORT_TO_PORT_0DB,
// RF_LOADBOARD_MODE_PORT_TO_PORT_MINUS3DB

// The value RF_LOADBOARD_MODE_PORT_TO_PORT_MINUS10DB is a placeholder.  HW engineering must specify the actual nominal attenuation.  Although there is only one attenuated mode at present, the attenuation value is included in the enumerator so the enumeration can be shared with future Load-Boards with additional enumerators for different attenuation values.

STISTATUS   SetAutoCalLoadBoardConnection (RF_LOADBOARD_MODE  mode, RF16_PORT  portA, RF16_PORT  portB = RF16_PORT_NONE);
STISTATUS   SetNoiseSourcePower (bool  noiseSourcePower);
STISTATUS   OpenAutoCalLoadBoard          (void);
STISTATUS   CloseAutoCalLoadBoard         (void);

// Internal Functions
bool PortIsOdd(RF16_PORT  port);
bool FindUsbPath(char *USBFile, int strsize);
bool GetUsbPath(char *USBFile, int strsize);
void ReadLBInfoFile();
void SyncUsbMemStkDir();
void MakeBackupLbInfoFile();
void WriteLbInfoFile();
#endif // RF16LIB_AUTOCAL_LOADBOARD_H
