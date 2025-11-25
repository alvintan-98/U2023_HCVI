#ifndef EXTM_SHARED_H
#define EXTM_SHARED_H

#include "extm_wrappers.h"
#include "IDriver.h"
#define MAX_TMS 10

extern bool TesterInitFlag;

typedef enum
{
  EXTM_TESTER_STATUS_NOT_READY = 0,
  EXTM_TESTER_STATUS_HARDWARE_READY,
  EXTM_TESTER_STATUS_HARDWARE,
  EXTM_TESTER_STATUS_EMULATOR_READY,
  EXTM_TESTER_STATUS_EMULATOR
} EXTM_TESTER_STATUS;

extern EXTM_TESTER_STATUS TC_SIM;

typedef enum
{
  EXTM_FAULT_STATUS_ACTIVE = 0,
  EXTM_FAULT_STATUS_DISABLED
} EXTM_FAULT_STATUS;

extern EXTM_FAULT_STATUS FaultStatus;
extern BOOL              LastFault;

typedef enum
{
  EXTM_POWER_CYCLED = -1,
  EXTM_POWER_OFF,
  EXTM_POWER_ON
} EXTM_POWER_STATUS;

extern EXTM_POWER_STATUS THPowerStatus;
extern EXTM_POWER_STATUS DutSitePowerStatus;
extern int AllowNotCalibratedSystem;
extern bool DutSiteReset;
extern int DiagDlogFlag;

extern bool ExtmDdpMapped;
extern bool ExtmHvdpMapped;
extern bool ExtmDdpMapFail;

typedef enum
{
  EXTM_DRIVER_OVI,
  EXTM_DRIVER_DSP,
  EXTM_DRIVER_RF,
  EXTM_DRIVER_DDP,
  EXTM_DRIVER_CX,
  EXTM_DRIVER_PPVI,
  EXTM_DRIVER_WDS,
  EXTM_DRIVER_AWGHS,
  EXTM_DRIVER_HVVI,
  EXTM_DRIVER_FCS
} EXTM_DRIVERS;

extern bool InstallDriver ( EXTM_DRIVERS driver, unsigned short tm );
extern bool ConfigDriver ( unsigned short tm );

extern void ValidateDriver ( unsigned short tm );
extern void InvalidateDriver ( unsigned short tm );
extern bool IsDriverValid ( unsigned short tm );
extern void IncrementTMCount(void);
#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif
#endif

