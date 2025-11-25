
#ifndef TransportStrings_H
#define TransportStrings_H

 /*===================================================================*
  |                                                                   |
  | Copyright (C) 2001, 2002, 2003, 2004, 2005 Credence Systems Corp. |
  | 7899 Lexington Drive, Suite 201                                   |
  | Colorado Springs, CO 80920                                        |
  |                                                                   |
  | All rights reserved.                                              |
  | The source code contained in this file is a                       |
  | proprietary trade secret of Credence Systems Corp.                |
  | No part of this program may be copied,                            |
  | transmitted, or duplicated by any means without                   |
  | prior written approval of Credence Systems Corp.                  |
  |                                                                   |
  *===================================================================*/


#include "RFAPILibrary.h"
INTERNAL_USE_FILE



// ---------------- string definitions for commands sent across the wire
extern RFAPI_LINKSPEC char REQUEST_MAX_POWER_STRING[];
extern RFAPI_LINKSPEC char REQUEST_RF_MEASUREMENT_HW_SETTINGS_STRING[];
extern RFAPI_LINKSPEC char FREQUENCY_STRING[];
extern RFAPI_LINKSPEC char LO_FREQUENCY_STRING[];
extern RFAPI_LINKSPEC char SINGLE_DOWNCONVERSION_STRING[];
extern RFAPI_LINKSPEC char SINGLE_DOWN_CONVERSION_STRING[];
extern RFAPI_LINKSPEC char DUAL_DOWNCONVERSION_STRING[];
extern RFAPI_LINKSPEC char NARROWBAND_STRING[];
extern RFAPI_LINKSPEC char   WIDEBAND_STRING[];
extern RFAPI_LINKSPEC char DDC_MODE_STRING[];
extern RFAPI_LINKSPEC char ATTENUATION_STRING[];
extern RFAPI_LINKSPEC char MAX_POWER_AT_ATTENUATION_STRING[];
extern RFAPI_LINKSPEC char CENTER_FREQUENCY_STRING[];
extern RFAPI_LINKSPEC char CENTER_FREQ_STRING[];
extern RFAPI_LINKSPEC char DITHER_STRING[];
extern RFAPI_LINKSPEC char MAX_EXPECTED_POWER_DBM_STRING[];
extern RFAPI_LINKSPEC char MAX_POWER_DBM_STRING[];
extern RFAPI_LINKSPEC char MAX_EXPECTED_NARROWBAND_POWER_DBM_STRING[];
extern RFAPI_LINKSPEC char PATH_STRING[];
extern RFAPI_LINKSPEC char PORT_STRING[];
extern RFAPI_LINKSPEC char SET_BTB_PINOUT_STRING[];
extern RFAPI_LINKSPEC char FOUR_CHANNEL_STRING[];
extern RFAPI_LINKSPEC char  TWO_CHANNEL_STRING[];


// ------------------------------ cal board control -------------------------------
extern RFAPI_LINKSPEC char CAL_BOARD_STRING[];
extern RFAPI_LINKSPEC char CONNECT_BBAWG_TO_POWERMETER_STRING[];
extern RFAPI_LINKSPEC char I_CHANNEL_STRING[];
extern RFAPI_LINKSPEC char Q_CHANNEL_STRING[];
extern RFAPI_LINKSPEC char CONNECT_BBAWG_TO_VOLTMETER_STRING[];
extern RFAPI_LINKSPEC char CONNECT_RFPORT_TO_POWERMETER_STRING[];
extern RFAPI_LINKSPEC char CONNECT_RFPORT_TO_NOISE_SOURCE_STRING[];
extern RFAPI_LINKSPEC char CONNECT_RFPORT_TO_OPEN_STRING[];
extern RFAPI_LINKSPEC char CONNECT_RFPORT_TO_RFPORT_STRING[];
extern RFAPI_LINKSPEC char CONNECT_RFPORT_TO_SHORT_STRING[];
extern RFAPI_LINKSPEC char GET_SWITCH_COUNTS_STRING[];
extern RFAPI_LINKSPEC char EVEN_SWITCH_COUNT_STRING[];
extern RFAPI_LINKSPEC char NOISE_POWER_METER_SWITCH_COUNT_STRING[];
extern RFAPI_LINKSPEC char ODD_SWITCH_COUNT_STRING[];
extern RFAPI_LINKSPEC char OPEN_SHORT_SWITCH_COUNT_STRING[];
extern RFAPI_LINKSPEC char GET_PART_NUMBER_STRING[];
extern RFAPI_LINKSPEC char PART_NUMBER_STRING[];
extern RFAPI_LINKSPEC char GET_SERIAL_NUMBER_STRING[];
extern RFAPI_LINKSPEC char SERIAL_NUMBER_STRING[];
extern RFAPI_LINKSPEC char GET_LOAD_BOARD_ID_STRING[];
extern RFAPI_LINKSPEC char LOAD_BOARD_ID_STRING[];
extern RFAPI_LINKSPEC char GET_MAX_SWITCH_COUNTS_STRING[];
extern RFAPI_LINKSPEC char GET_POWER_SENSOR_NOISE_DIODE_STRING[];
extern RFAPI_LINKSPEC char     POWER_SENSOR_NOISE_DIODE_STRING[];
extern RFAPI_LINKSPEC char MAX_SWITCH_COUNTS_STRING[];
extern RFAPI_LINKSPEC char NOISE_SOURCE_POWER_STRING[];
extern RFAPI_LINKSPEC char CONNECT_BBACP_TO_BBAWG_STRING[];
extern RFAPI_LINKSPEC char CONNECT_BBAWG_TO_BBACP_STRING[];
extern RFAPI_LINKSPEC char SHORT_BBACP_STRING[];
extern RFAPI_LINKSPEC char SHORT_ALL_BBACPS_STRING[];
extern RFAPI_LINKSPEC char LOCK_BBAWG_GAIN_RANGE_STRING[];
extern RFAPI_LINKSPEC char UNLOCK_BBAWG_GAIN_RANGE_STRING[];
extern RFAPI_LINKSPEC char CONTROL_TRIGGER_DELAY_STRING[];
extern RFAPI_LINKSPEC char GET_TRIGGER_DELAY_STRING[];
extern RFAPI_LINKSPEC char TRIGGER_DELAY_STRING[];
extern RFAPI_LINKSPEC char SAVE_TRIGGER_DELAYS_STRING[];
extern RFAPI_LINKSPEC char   LOCK_POWER_AMP_POWER_STRING[];
extern RFAPI_LINKSPEC char UNLOCK_POWER_AMP_POWER_STRING[];
extern RFAPI_LINKSPEC char GET_POWER_AMP_POWER_ON_POINT_STRING[];
extern RFAPI_LINKSPEC char   LOCK_PORT_ATTENUATION_STRING[];
extern RFAPI_LINKSPEC char UNLOCK_PORT_ATTENUATION_STRING[];



#endif // TransportStrings_H

