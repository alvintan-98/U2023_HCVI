/*******************************************************
 **                                                   **
 ** OBSOLETE. MODEV/OCS/TC_MENU. -- ALIGNMENT project **
 **                                                   **
 *******************************************************/

/* tc_ocs_if.h -    header for information interchange between the
 *                  TC and the OCS in "direct" mode.
 */
/*
 * Revision History
 * ~~~~~~~~~~~~~~~~
 *
 *  07-23-92    tga     Added OCS_TH_PWR_OFF.
 *  07-13-92    alb     added MOVE_ML_UP (spr 164)
 *  06-23-92    ALB     Added OCS_UNLOAD_TP (spr 165)
 *  05-26-92    FLB     Added OCS_TH_PWR_ON
 *  04-02-91    AMM     Added error codes which are buffered behind
 *                          OCS_PHIF_FAULT
 *  04-01-91    AMM     Added OCS_PHIF_FAULT for when the phif clears
 *                          due to error between program runs
 *                      Updated OCS_MAX_TOK
 */

#define BAD_INPUT           0xFFFF
#define MOVE_ML_UP          0xFFFE
#define ABORT_MODE          0x8000  /* rsv'd by OCS to signal abort */
#define OCS_START           1       /* don't change these! */
#define OCS_RESTART         2       /* don't change these! */
#define OCS_STOP            3       /* don't change these! */
#define OCS_ABORT           4
#define OCS_MAN_MODE        0x7F00
#define OCS_CMD_ABORT       0x7F01
#define OCS_AUTO_MODE       0x7F02
#define OCS_MV_DISP         0x7F03
#define OCS_MV_CHANGE       0x7F04
#define OCS_PROG_DISP       0x7F05
#define OCS_PROG_SEL        0x7F06
#define OCS_PWR_UP_DONE     0x7F07
#define OCS_SUMMARY_MODE    0x7F08
#define OCS_DLIST_MODE      0x7F09
#define OCS_PHIF_FAULT      0x7F0a
#define OCS_TH_PWR_ON       0x7f0b
#define OCS_UNLOAD_TP       0x7f0c
#define OCS_TH_PWR_OFF      0x7f0d

#define OCS_MAX_TOK         0x7F0d  

/* spr 164:  the token MOVE_ML_UP is sent from the ph cntrl to the ocs
   when the key sequence is seen that indicates the user is moving up
   a menu level.  The token is a negative number because it cannot be
   equivalent to any possible test program index */


/*
 *  error codes returned behind OCS_PHIF_FAULT
 */

#define OCS_PHIF_COMM_ERR_RUN   0x0001
#define OCS_PHIF_COMM_ERR_STOP  0x0002

