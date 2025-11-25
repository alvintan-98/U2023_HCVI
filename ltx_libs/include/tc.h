/*
 *             Copyright 1984, LTX Corporation, Westwood, MA
 */
/* 
 * tc.h -- Header file for Tester Controller
 * 
 *  Revision History:
 *  
 *  01-23-92    FLB     Changed from including tc_except.ph to tc_reset.ph since
 *                          the tc_reset routine has been moved.
 *  11-20-91    FLB     Deleted definitions for TRUE and FALSE since the ltx_std is
 *                          to use YES and NO and they are sometimes declared in
 *                          standard headers causing those here to become redefinitions.
 *                          Protecting them from being redefined here sometimes
 *                          causes them to be redefined by the stabdard headers.
 *  11-13-91    FLB     Changed bomb_tc from a macro to a normal define.  Previously
 *                          it called exit_sim when TCOS was not defined.  Routine
 *                          exit_sim has been redefined to be tc_reset.
 *                      Added multiple inclusion protection.
 *  05-20-91    FLB     Added macro bomb_tc so that both the simulator and the tcos
 *                          can use the same call to quit execution.
 *                      Reordered history to match new standards.
 *  11-09-84    jfs     Altered MAX_TEST_PLANS from 3 to sixteen
 *  02-21-84    jfs     Added testplan memory segmentation
 *  12-20-83    jfs     Removed tp instructions to tc_interp.h
 *  11-29-83    jfs     Original Coding
 */                
#ifndef TC_H
#define TC_H


/*#define TRUE   1*/
/*#define FALSE  0*/

/*  Allow up to 128 simultaneously loaded testplans (1/2K table)
 */
#define MAX_TEST_PLANS  128

/* bomb_tc is used to cause the TC to end its execution.
 */

#define bomb_tc     tc_reset
#define exit_sim    tc_reset

#endif /* TC_H */

