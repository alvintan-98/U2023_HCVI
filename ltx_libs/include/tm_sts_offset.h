/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 * TM_STS_OFFSET.H -- contains offsets for status codes for generic TM's
 *                        to be added to the subsystem status code 
 *                        defined in status.h for driver or subsystem
 *
 *  Revision: 06/18/87 DAW  renamed file & changed names from TM_GEN_...
 *                              to TM_...
 *            06/19/87 DB   put in  -- ignore -- end_ignore --  so util
 *                              makefile can use this to make status
 *                              message tables
 *            09/16/87 DST  added more defines for MS faults
 *            10/29/87 JEZ  added TM_BAD_ADDRESS status code.
 */

/* ignore */

#define TM_BAD_EVENT            0x0002
#define TM_BAD_NM_DATA          0x0003
#define TM_BAD_CK_DATA          0x0004
#define TM_BAD_CM_DATA          0x0005
#define TM_BAD_GB_DATA          0x0006
#define TM_PANIC                0x0007
#define TM_BAD_BANK             0x0008
#define TM_PM_EVENT_FAIL        0x0009
#define TM_BAD_LIST2            0x000A
#define TM_BAD_LCL_VAR          0x000B
#define TM_BAD_LCL_LST          0x000C
#define TM_BAD_STATE_ID         0x000D
#define TM_BAD_OP               0x000E
#define TM_ALARMED_STATE        0x000F

#define TM_BAD_RBUS_NEED        0x0010
#define TM_BAD_PORT_TYPE        0x0011
#define TM_BAD_PORT_MAX_COMBO   0x0012
#define TM_BAD_MODE             0x0013
#define TM_BAD_MEM_TYPE         0x0014
#define TM_BAD_LOAD_TYPE        0x0015
#define TM_BAD_PRESCALE_TYPE    0x0016
#define TM_BAD_PGA2_RANGE       0x0017
#define TM_BAD_ADDRESS          0x0018

/* end_ignore */

