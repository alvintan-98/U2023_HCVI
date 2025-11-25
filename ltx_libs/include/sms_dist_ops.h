/*
**  This source file is the property of LTX Corporation.
**    Copyright 1998, LTX Corporation, Westwood, MA.
**
**  sms_dist_ops.h
**
**     needs include/global_opcodes.h
**
*/

#ifndef SMS_DIST_OPS_H
#define SMS_DIST_OPS_H

/*
** **********************  NOTICE!!!!! **************************
** Structures declared in this header CAN and ARE used by various
** subsystems (such as editor, ltx2), besides in the sms_dist itself.
** Therefore, they MUST be declared with the ALIGN_WORD macro!!!!
*/

/*
** Opcodes
*/

#define SMS_DIST_INIT            (TM_MAX_GLOBAL_OP + 1)
#define SMS_DIST_HW_INFO         (TM_MAX_GLOBAL_OP + 2)
#define SMS_DIST_STORE_ST        (TM_MAX_GLOBAL_OP + 3)
#define SMS_DIST_LOAD_ST         (TM_MAX_GLOBAL_OP + 4)
#define SMS_DIST_ALLOT_SS        (TM_MAX_GLOBAL_OP + 5)
#define SMS_DIST_STATUS          (TM_MAX_GLOBAL_OP + 6)
#define SMS_DIST_SELECT          (TM_MAX_GLOBAL_OP + 7)
#define SMS_DIST_PREPARE         (TM_MAX_GLOBAL_OP + 8)
#define SMS_DIST_START           (TM_MAX_GLOBAL_OP + 9)
#define SMS_DIST_SET_LCL_CLK     (TM_MAX_GLOBAL_OP + 10)
#define SMS_DIST_SET_CLK_LINE    (TM_MAX_GLOBAL_OP + 11)
#define SMS_DIST_WAIT            (TM_MAX_GLOBAL_OP + 12)
#define SMS_DIST_CH_WORD         (TM_MAX_GLOBAL_OP + 13)
#define SMS_DIST_CH_SET          (TM_MAX_GLOBAL_OP + 14)
#define SMS_DIST_CH_LIST         (TM_MAX_GLOBAL_OP + 15)
#define SMS_DIST_VD_LIST         (TM_MAX_GLOBAL_OP + 16)
#define SMS_DIST_CLK_INFO        (TM_MAX_GLOBAL_OP + 17)
#define SMS_DIST_CH_PIN          (TM_MAX_GLOBAL_OP + 18)

#define SMS_DIST_CH_PLIST        (TM_MAX_GLOBAL_OP + 19)
#define SMS_DIST_VD_PLIST        (TM_MAX_GLOBAL_OP + 20)
                                
#define SMS_DIST_SYNC_PORT_CONN       (TM_MAX_GLOBAL_OP + 21)
#define SMS_DIST_SYNC_PORT_DISCONN    (TM_MAX_GLOBAL_OP + 22)

#define SMS_DIST_EXECUTE_ACTION       (TM_MAX_GLOBAL_OP + 23)


#define SMS_DIST_LAST_OPCODE     (TM_MAX_GLOBAL_OP + 23) /* must be same as    */
                                                         /* last opcode        */
                                
#define SMS_DIST_MAX_OPCODE      (SMS_DIST_LAST_OPCODE + 1)


#endif /* SMS_DIST_OPS_H */
