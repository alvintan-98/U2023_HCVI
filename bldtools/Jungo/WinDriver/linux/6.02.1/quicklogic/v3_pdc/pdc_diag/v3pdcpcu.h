/*********************************************************************
 **
 * Module: V3PDCPCU
 **
 * File Name: v3pdcpcu.h
 **
 * Authors: Vadim Moshinsky, Phil Sikora, Dan Aizenstros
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
 * This file consisting in prototypes and definitions for
 * PCU services using PDC based board
 **
 ********************************************************************/

#ifndef _V3PDCPCU_H_
#define _V3PDCPCU_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PDCPCU_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PDCPCU_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/


/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/
#define FLASH_BASE              0x01000000
#define LED_BASE                0x01C00000
#define SWITCH_BASE             0x01C00000
#define SRAM_BASE               0x01800000
#define SRAM_SIZE               0x10000         /* CY7C1020 32K x 16 bits */

#define FLASH_ID                0x01
#define FLASH_AM29F016B 0xAD
#define FLASH_AM29F032B 0x41

#define LED_0                   0xfe
#define LED_1                   0xfd
#define LED_2                   0xfb
#define LED_3                   0xf7
#define LED_4                   0xef
#define LED_5                   0xdf
#define LED_6                   0xbf
#define LED_7                   0x7f
#define LEDS_ALL_OFF    0xff
#define LEDS_ALL_ON             0x00

#define SWITCH_1                0x20
#define SWITCH_2                0x10
#define SWITCH_3                0x08
#define SWITCH_4                0x04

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

#ifdef _GLOBAL_VARIABLES_V3PDCPCU_H_
#endif /* _GLOBAL_VARIABLES_V3PDCPCU_H_ */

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
#ifdef _GLOBAL_VARIABLES_V3PDCPCU_H_

#endif /* _GLOBAL_VARIABLES_V3PDCPCU_H_ */

BOOL V3PDC_PcuFlashId(void);
BOOL V3PDC_PcuLeds(void);
BOOL V3PDC_PcuSwitch(void);
BOOL V3PDC_PcuSram(void);

#ifdef __cplusplus
}
#endif

#endif /* _V3PDCPCU_H_ */
