#ifndef _MONITOR_H
#define _MONITOR_H

/******************************************************************************
 *
 * File Name:
 *
 *      Monitor.h
 *
 * Description:
 *
 *      Definitions for the the monitor application
 *
 * Revision History:
 *
 *      05-31-02 : PCI SDK v3.50
 *
 ******************************************************************************/


#include "PciDevice.h"
#include "PlxTypes.h"




/*************************************
 *          Definitions
 ************************************/
#define MONITOR_VERSION_MAJOR       0       // Version information
#define MONITOR_VERSION_MINOR       0
#define MONITOR_VERSION_REVISION    1

#define MONITOR_PROMPT              "DIAMOND>"     // The monitor prompt string

#define MAX_BUFFER_SZ               255
#define MAX_CMD_SZ                  30
#define MAX_CMD_HISTORY             30

#if defined(PLX_LINUX)
    #define INVALID_HANDLE_VALUE    (HANDLE)-1
#endif




/**********************************************
 *                 Globals
 **********************************************/
extern HANDLE       Gbl_hDevice;
extern DEVICE_NODE *pDeviceSelected;
extern PCI_MEMORY PciBuffer;



/*************************************
 *            Functions
 ************************************/
void
Monitor(
    void
    );

BOOLEAN
ProcessCommand(
    char *buffer
    );



#endif
