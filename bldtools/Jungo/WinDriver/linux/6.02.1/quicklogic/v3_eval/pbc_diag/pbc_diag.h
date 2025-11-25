/*********************************************************************
 **
 * Module: PBC_DIAG
 **
 * File Name: pbc_diag.h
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
 * Added this file, when diagnostics were added to PBC_DIAG
 **
 ********************************************************************/

#ifndef _PBC_DIAG_H_
#define _PBC_DIAG_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_PBC_DIAG_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_PBC_DIAG_H_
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
#define PBC_DIAG_MAJOR  3
#define PBC_DIAG_MINOR  16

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

#ifdef _GLOBAL_VARIABLES_PBC_DIAG_H_

WD_DMA PCIBUFFER_CB;
WD_DMA *pPCIBuffer = &PCIBUFFER_CB;

#endif /* _GLOBAL_VARIABLES_PBC_DIAG_H_ */

/*********************************************************************
 **
 * Global Variables to be exported from this module 
 **
 ********************************************************************/

LOCAL_EXTERN V3PBC_STRUCT * hV3;
LOCAL_EXTERN BOOL NoChecksOption;

/*********************************************************************
 **
 * Prototypes
 **
 ********************************************************************/

V3PBCHANDLE V3_DiscoverBoards(DWORD dwOptions);

#ifdef __cplusplus
}
#endif

#endif /* _PBC_DIAG_H_ */
