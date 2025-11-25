/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       prthires.h                                                    */
/* Purpose:     implements hires printing                                     */
/*                                                                            */
/*============================================================================*/

#ifndef PRTHIRES_HEADER
#define PRTHIRES_HEADER

#include <cvidef.h>

#ifdef __cplusplus
    extern "C" {
#endif


/*= GLOBAL FUNCTION DECLARATIONS ==========================================*/

int CVIFUNC PrintGraphHiRes (int panel, int controlId, char *fileName,
        char **fontSubstitutionTable);

#ifdef __cplusplus
    }
#endif

#endif /* PRTHIRES_HEADER */
