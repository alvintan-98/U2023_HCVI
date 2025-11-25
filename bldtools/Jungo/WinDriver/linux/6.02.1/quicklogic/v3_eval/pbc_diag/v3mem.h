/*********************************************************************
 **
 * Module: V3MEM
 **
 * File Name: v3mem.h
 **
 * Authors: Phil Sikora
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

#ifndef _V3MEM_H_
#define _V3MEM_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3MEM_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3MEM_H_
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

#define TRUE 1
#define FALSE 0

/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/

typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef unsigned short WORD;
#ifndef _Windows_
typedef int BOOL;
#endif



/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3MEM_H_
#endif /* _GLOBAL_VARIABLES_V3MEM_H_ */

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

void V3MEM_FillDWord(DWORD *addr, DWORD size, DWORD data);
void V3MEM_FillWord(WORD *addr, DWORD size, WORD data);
void V3MEM_FillByte(BYTE *addr, DWORD size, BYTE data);
BOOL V3MEM_CheckDWord(DWORD *addr, DWORD size, DWORD *data, DWORD *failedaddr);
BOOL V3MEM_CheckWord(WORD *addr, DWORD size, WORD *data, DWORD *failedaddr);
BOOL V3MEM_CheckByte(BYTE *addr, DWORD size, BYTE *data, DWORD *failedaddr);

void V3MEM_BarberPole(DWORD *addr, DWORD size, DWORD data);
BOOL V3MEM_CheckBarberPole(DWORD *addr, DWORD size, DWORD *data, DWORD *failedaddr);

DWORD V3MEM_AddressShort(DWORD *addr, DWORD size);

void V3MEM_FillSession(DWORD *addr, DWORD size, DWORD session);
BOOL V3MEM_CheckSession(DWORD *addr, DWORD size, DWORD session, DWORD *data, DWORD *failedaddr);

#ifdef __cplusplus
}
#endif

#endif /* _V3MEM_H_ */
