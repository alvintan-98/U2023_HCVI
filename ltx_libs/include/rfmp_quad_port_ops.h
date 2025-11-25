/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_quad_port_ops.h  --  
 * 
 *******************************************************************************
 */

#ifndef RFMP_QUAD_PORT_OPS_H
#define RFMP_QUAD_PORT_OPS_H


/*
** Opcodes
*/

#define RFMP_QUAD_PORT_INIT              (TM_MAX_GLOBAL_OP +  1)
#define RFMP_QUAD_PORT_RD_STATUS         (TM_MAX_GLOBAL_OP +  2)
#define RFMP_QUAD_PORT_RESET             (TM_MAX_GLOBAL_OP +  3)
#define RFMP_QUAD_PORT_CONNECT_SRC       (TM_MAX_GLOBAL_OP +  4)
#define RFMP_QUAD_PORT_CONNECT_MSR       (TM_MAX_GLOBAL_OP +  5)
#define RFMP_QUAD_PORT_DISCONNECT_ALL    (TM_MAX_GLOBAL_OP +  6)
#define RFMP_QUAD_PORT_DISCONNECT_CH     (TM_MAX_GLOBAL_OP +  7)
#define RFMP_QUAD_PORT_SET               (TM_MAX_GLOBAL_OP +  8)
#define RFMP_QUAD_PORT_STORE_ST          (TM_MAX_GLOBAL_OP +  9)
#define RFMP_QUAD_PORT_LOAD_ST           (TM_MAX_GLOBAL_OP + 10)
#define RFMP_QUAD_PORT_CH_WORD           (TM_MAX_GLOBAL_OP + 11)
#define RFMP_QUAD_PORT_CH_SET            (TM_MAX_GLOBAL_OP + 12)
#define RFMP_QUAD_PORT_CH_LIST           (TM_MAX_GLOBAL_OP + 13)
#define RFMP_QUAD_PORT_VD_LIST           (TM_MAX_GLOBAL_OP + 14)
#define RFMP_QUAD_PORT_CH_PIN            (TM_MAX_GLOBAL_OP + 15)
#define RFMP_QUAD_PORT_CH_PLIST          (TM_MAX_GLOBAL_OP + 16)
#define RFMP_QUAD_PORT_VD_PLIST          (TM_MAX_GLOBAL_OP + 17)
#define RFMP_QUAD_PORT_SER_MEAS          (TM_MAX_GLOBAL_OP + 18)
#define RFMP_QUAD_PORT_UPDATE_OFFSET     (TM_MAX_GLOBAL_OP + 19)

#define RFMP_QUAD_PORT_LAST_OPCODE       (TM_MAX_GLOBAL_OP + 19) /* must be same as    */
                                                                 /* last opcode        */
                                   
#define RFMP_QUAD_PORT_MAX_OPCODE        (RFMP_QUAD_PORT_LAST_OPCODE + 1)

#endif

