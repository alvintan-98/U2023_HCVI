/* 
 *  extm_states.h -- States for extm compiler
 *
 *  Revision History:
 *  2001-02-95  RJN     Created
 */
#ifndef EXTM_STATES_H 
#define EXTM_STATES_H 

/* STATE DEF*/
#define STATE_TOP                         0
#define STATE_NORMAL            STATE_TOP+1
#define STATE_WAIT_TABLE_START  STATE_NORMAL+1
#define STATE_WAIT_IF_STMT      STATE_WAIT_TABLE_START +1
#define STATE_PROCESS_IF_STMT   STATE_WAIT_IF_STMT+1
#define STATE_WAIT_ELSE         STATE_PROCESS_IF_STMT+1
#define STATE_WAIT_ELSE_STMT    STATE_WAIT_ELSE+1
#define STATE_PROCESS_ELSE_STMT STATE_WAIT_ELSE_STMT+1
#define STATE_CLEAN_UP_ELSES    STATE_PROCESS_ELSE_STMT+1
#define STATE_PRINT_TABLE       STATE_CLEAN_UP_ELSES+1

#endif
