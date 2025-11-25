/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1988, LTX Corporation, Westwood, MA.
 */
/*
 *  tm_interrupts.c  ---  Routines called by exception handlers to handle
 *                        interrupts from/for TMs.
 *
 *  Revision History:
 * 
 *  12/10/03    dlr     SPR 80253 - Gobbled unknown interrupts that can occur due to a race condition, 
 *                      where an interrupt can be cleared before it is fully handled, SPR 80253 
 *  07/14/03	dlr		Modified tm_nmi() for SPR 74910, also changed printf to print to log file 
 *  04/09/94    pk      SPR #5075 - modify tm_nmi() to handle the fact that
 *                          interrupts from multiple TMs can cause invalid
 *                          cctm numbers to be generated during a vectored read
 *                          due to a hardware problem with the EBUS high/low
 *                          cable port priority logic - see comments in tm_nmi()
 *                          for more info
 *  05-05-92    FLB     Fixed debug messages to be conditional upon debug_tm_nmi
 *                          rather than debug_msg.
 *  01-22-92    FLB     Created file by moving routines tm_nmi and tm_maskable
 *                          from file tc_interrupts.c to here.
 */
#include <stdio.h>


#include "include/tc_pr.h"
#include <sys/types.h>

#define  MAX_UNK_NMI_INTERRUPTS            10
extern     BOOL            SA_POWER_HAS_BEEN_CYCLED ; /* Added to detect SA power toggled from pps controller */ 


