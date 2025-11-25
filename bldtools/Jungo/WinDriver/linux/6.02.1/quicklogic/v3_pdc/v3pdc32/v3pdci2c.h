/*********************************************************************
 **
 * Module: V3MODULE
 **
 * File Name: v3pdci2c.h
 **
 * Authors: Vadim Moshinsky, Phil Sikora
 **
 * Copyright (c) 1997-1999 V3 Semiconductor. All rights reserved.
 *
 * V3 Semiconductor makes no warranties for the use of its products.  V3 does
 * not assume any liability for errors which may appear in these files or
 * documents, however, we will attempt to notify customers of such errors.
 *
 * V3 Semiconductor retains the right to make changes to components,
 * documentation or specifications without notice.
 *
 * Please verify with V3 Semiconductor to be sure you have the latest
 * specifications before finalizing a design.
 **
 * $NoKeywords: $
 **
 * Description:
 **
 ********************************************************************/

#ifndef _V3PDCI2C_H_
#define _V3PDCI2C_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PDCI2C_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PDCI2C_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/
#include <v3pdclib.h>
#include "v3timer.h"

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

/* I2C Bus states */
#define I2C_HIGH                        (1)
#define I2C_LOW                         (0)
#define I2C_OK                          (0)
#define I2C_READ                        (1)
#define I2C_WRITE                       (0)
#define I2C_BUSY                        (2)
#define I2C_NOACK                       (1)
/* number of times a master will try and write to a slave device */
#define I2C_RETRY                       (0x30)
#define I2C_1010                        0x50


/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PDCI2C_H_

BOOL fConfigCycle = FALSE;

#endif /* _GLOBAL_VARIABLES_V3PDCI2C_H_ */

/*********************************************************************
 **
 * Global Variables to be exported from this module 
 **
 ********************************************************************/



/*********************************************************************
 **
 * Prototypes
 **
 ********************************************************************/

BOOL I2C_EEPROMWrite(V3PDCHANDLE hV3, BYTE bSlaveAddr, BYTE bAddr, BYTE bData, BOOL fUseConfigCycle);
BOOL I2C_EEPROMRead(V3PDCHANDLE hV3, BYTE bSlaveAddr, BYTE bAddr, BYTE *bData, BOOL fUseConfigCycle);

#ifdef _GLOBAL_VARIABLES_V3PDCI2C_H_

int I2C_StartSlave(V3PDCHANDLE hV3, register BYTE bAddr, BYTE ReadBit);
int I2C_PollAckStart(V3PDCHANDLE hV3, register BYTE bAddr, BYTE ReadBit);
BYTE I2C_Write8(V3PDCHANDLE hV3,register BYTE bData);
BYTE I2C_Read8(V3PDCHANDLE hV3);


void I2C_Stop(V3PDCHANDLE hV3);
void I2C_NoAck(V3PDCHANDLE hV3);
void I2C_Ack(V3PDCHANDLE hV3);
BYTE I2C_SDAIn(V3PDCHANDLE hV3);
void I2C_SDA(V3PDCHANDLE hV3, int state);
void I2C_SCL(V3PDCHANDLE hV3, int state);
void I2C_Lock(V3PDCHANDLE hV3);
void I2C_UnLock(V3PDCHANDLE hV3);

/* For porting these three routines must be changed */
BYTE I2C_ReadRegSystem(V3PDCHANDLE hV3);
void I2C_WriteRegSystem(V3PDCHANDLE hV3, BYTE bSystem);
void I2C_Delay(V3PDCHANDLE hV3);

#endif /* _GLOBAL_VARIABLES_V3PDCI2C_H_ */

#ifdef __cplusplus
}
#endif

#endif /* _V3PDCI2C_H_ */
