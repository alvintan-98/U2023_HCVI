/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation.
 *
 *  bomb.c     --  Utility program termination routines.
 *
 *  Revision History:
 *
 *  94-Jan-15   judd    Melded Apollo and UNIX versions for 5.0.
 *  11-13-91    FLB     Removed TCOS version because it has its own versions of
 *                      bomb built in for both the simulator and TCOS.
 *  09-25-91    FLB     Changed a number of system calls to pass pointers, or not,
 *                      as required, when ANSI is defined.
 *  09-11-91    FLB     Moved routines bomb here from
 *                      tcos_util and util.c and bomb_tb from util.c
 *                      so that their code could be made common with the TC's.
 */
#include <stdlib.h>
#include <stdio.h>

#include "include/bomb.h"

/*-h- VOID bomb ()
 *
 *      Bomb terminates the program with the condition pgm_$error
 */

VOID bomb ( void )
    {
    exit (EXIT_FAILURE);
    }

/*-h- VOID bomb_tb ()
 *
 *      Bomb terminates the program with the condition pgm_$error and
 *      saves traceback info.  Not available in TCOS.
 */

VOID bomb_tb ( void )
    {
    printf ("No traceback feature is implemented for UNIX systems.\n");
    exit (EXIT_FAILURE);
    }
