/*******************************************************************************
 *             Copyright 2001, StepTech Inc. Hopkinton, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%Shared Wrapper Functionality - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%\n%Z% ";

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <ctype.h>

#include "extm_shared.h"
#include "extm_tm_types.h"
#include "SystemInit.h"

/*
 * Shared section to track driver loads
 *
 */

EXTM_TESTER_STATUS TC_SIM      = EXTM_TESTER_STATUS_NOT_READY;
EXTM_FAULT_STATUS  FaultStatus = EXTM_FAULT_STATUS_ACTIVE;
BOOL               LastFault   = EXTM_PASS;

bool TesterInitFlag = false;

EXTM_POWER_STATUS THPowerStatus = EXTM_POWER_ON;
EXTM_POWER_STATUS DutSitePowerStatus = EXTM_POWER_ON;


// AllowNotCalibratedSystem flag values:
//    1   -- Always allow
//    0   -- Never allow
//   -1   -- Ask

int AllowNotCalibratedSystem = 1;
bool DutSiteReset = false;

int DiagDlogFlag=0;

bool ExtmDdpMapped = false;
bool ExtmHvdpMapped = false;
bool ExtmDdpMapFail = false;

struct DriverListStruct
{
  EXTM_DRIVERS driver;
  unsigned short tm;
  bool loaded;
  bool configed;
  bool valid;
};

DriverListStruct driver_list[MAX_TMS] =
{
  { EXTM_DRIVER_OVI,  TM_EXTM_01, false, false, false },
  { EXTM_DRIVER_DSP,  TM_EXTM_02, false, false, false },
  { EXTM_DRIVER_RF,   TM_EXTM_03, false, false, false },
  { EXTM_DRIVER_DDP,  TM_EXTM_04, false, false, false },
  { EXTM_DRIVER_CX,   TM_EXTM_05, false, false, false },
  { EXTM_DRIVER_PPVI, TM_EXTM_06, false, false, false },
  { EXTM_DRIVER_WDS,  TM_EXTM_07, false, false, false },
  { EXTM_DRIVER_AWGHS,TM_EXTM_08, false, false, false },
  { EXTM_DRIVER_HVVI, TM_EXTM_09, false, false, false },
  { EXTM_DRIVER_FCS,  TM_EXTM_10, false, false, false }
};

static int driversInstalled = 0;
static int driversConfiged = 0;

void IncrementTMCount(void)
{
    driversInstalled++;
}

bool InstallDriver ( EXTM_DRIVERS driver, unsigned short tm )
{
  int i;
  
  //extern BOOL partial_powerup;
  

  for ( i=0; i<MAX_TMS; i++ )
  {
    if ( driver_list[i].driver == driver )
    {
      if ( driver_list[i].tm == tm )
      {
    //    if(partial_powerup)
    //        return true;
	if ( driver_list[i].loaded )
	{
	  printf ("EXTM FATAL ERROR: EXTM%2d is already loaded.\n", tm-TM_EXTM_01+1);
	  return false;
	}
	else
	{
	  driver_list[i].loaded = true;
	  // printf ("EXTM%2d is connected.\n", tm-TM_EXTM_01+1 );
	  return true;
	}
      }
      else
      {
	printf ("EXTM FATAL ERROR: Driver ID does not match EXTM ID (EXTM%2d).\n", tm-TM_EXTM_01+1);
	return false;
      }
    }
  }

  printf ("EXTM FATAL ERROR: Unable to recognize driver ID for EXTM%2d", tm-TM_EXTM_01+1);
  return false;
}

bool ConfigDriver ( unsigned short tm )
{
  int i,j;
  if (tm>TM_EXTM_10)
  {
    driversConfiged++;
    if ( driversConfiged == driversInstalled )
	  {
	    // printf ("All loaded drivers are configured.\n");

	    if ( TC_SIM == EXTM_TESTER_STATUS_EMULATOR )
	    {
	      EmulationStartup ();
	      TC_SIM = EXTM_TESTER_STATUS_EMULATOR_READY;
	      // printf ("Emulation started.\n");
		  for (j=0; j<MAX_TMS; j++)
			InvalidateDriver (driver_list[j].tm);
	    }
	  }
    return true;
  }

  for ( i=0; i<MAX_TMS; i++ )
  {
    if ( driver_list[i].tm == tm )
    {
      if ( driver_list[i].loaded )
      {
	if ( driver_list[i].configed )
	{
	  printf ("EXTM FATAL ERROR: EXTM%2d is already configed.\n", driver_list[i].tm-TM_EXTM_01+1);
	  return false;
	}
	else 
	{
	  driver_list[i].configed = true;
	  driversConfiged ++;

	  // printf ("EXTM%2d is configured.\n", driver_list[i].tm-TM_EXTM_01+1 );

	  if ( driversConfiged == driversInstalled )
	  {
	    // printf ("All loaded drivers are configured.\n");

	    if ( TC_SIM == EXTM_TESTER_STATUS_EMULATOR )
	    {
	      EmulationStartup ();
	      TC_SIM = EXTM_TESTER_STATUS_EMULATOR_READY;
	      // printf ("Emulation started.\n");
		  for (j=0; j<MAX_TMS; j++)
			InvalidateDriver (driver_list[j].tm);
	    }
	  }

	  return true;
	}
      }
      else
      {
	printf ("EXTM FATAL ERROR: Driver was not loaded prior to be configured (EXTM%2d).\n", driver_list[i].tm-TM_EXTM_01+1);
	return false;
      }
    }
  }

  printf ("EXTM FATAL ERROR: Unable to recognize driver ID to configure.\n");
  return false;
}  

void ValidateDriver ( unsigned short tm )
{
  int i;

  for ( i=0; i<MAX_TMS; i++ )
  {
    if ( driver_list[i].tm == tm )
    {
      if ( driver_list[i].loaded )
      {
	  driver_list[i].valid = true;

//ma	  printf ("EXTM%2d is validated.\n", driver_list[i].tm-TM_EXTM_01+1 );
	  return;
      }
      else
      {
//ma.	printf ("EXTM ERROR: Driver was not loaded prior to be validated (EXTM%2d).\n", driver_list[i].tm-TM_EXTM_01+1);
	return;
      }
    }
  }

  printf ("EXTM FATAL ERROR: Unable to recognize driver ID to validate.\n");
  return;
}  

void InvalidateDriver ( unsigned short tm )
{
  int i;

  for ( i=0; i<MAX_TMS; i++ )
  {
    if ( driver_list[i].tm == tm )
    {
      if ( driver_list[i].loaded )
      {
	  driver_list[i].valid = false;

//ma	  printf ("EXTM%2d is invalidated.\n", driver_list[i].tm-TM_EXTM_01+1 );
	  return;
      }
      else
      {
//ma	printf ("EXTM ERROR: Driver was not loaded prior to be validated (EXTM%2d).\n", driver_list[i].tm-TM_EXTM_01+1);
	return;
      }
    }
  }

  printf ("EXTM FATAL ERROR: Unable to recognize driver ID to validate.");
  return;
}  

bool IsDriverValid ( unsigned short tm )
{
  int i;

  for ( i=0; i<MAX_TMS; i++ )
  {
    if ( driver_list[i].tm == tm )
    {
      if ( driver_list[i].loaded )
	  return driver_list[i].valid;
      else
      {
//ma	printf ("EXTM ERROR: Driver was not loaded prior to be validated (EXTM%2d).\n", driver_list[i].tm-TM_EXTM_01+1);
	return false;
      }
    }
  }

  printf ("EXTM FATAL ERROR: Unable to recognize driver ID to validate.");
  return false;
}  

