/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1998, LTX Corporation
 *
 * mclk_opcodes.h -- opcode definitions for the Master Clock driver
 *
 * Revision History:
 *  
 *  98-04-28    cheil   Created.
 *
 */

#ifndef MCLK_OPCODES_H
#define MCLK_OPCODES_H

#include "include/global_opcodes.h"

#define MCLK_RESET         (TM_MAX_GLOBAL_OP + 1)  /* reset mclk...                                */
#define MCLK_SET_SRC       (TM_MAX_GLOBAL_OP + 2)  /* set mclk source...                           */
#define MCLK_STATE_SZ      (TM_MAX_GLOBAL_OP + 3)  /* set mclk stored state...                     */
#define MCLK_READ_SRC      (TM_MAX_GLOBAL_OP + 4)  /* read mclk source...                          */
#define MCLK_LD_STATE      (TM_MAX_GLOBAL_OP + 5)  /* load mclk state...                           */
#define MCLK_ST_STATE      (TM_MAX_GLOBAL_OP + 6)  /* store mclk state...                          */
#define MCLK_SQA_MODE      (TM_MAX_GLOBAL_OP + 7)  /* set mclk ltx_internal_use_only sqa mode...   */
#define MCLK_SET_REGISTER  (TM_MAX_GLOBAL_OP + 8)  /* set mclk ltx_internal_use_only register ...  */
#define MCLK_READ_REGISTER (TM_MAX_GLOBAL_OP + 9)  /* read mclk ltx_internal_use_only register ... */
#define MCLK_STATUS        (TM_MAX_GLOBAL_OP + 10) /* status page info request                     */

#define MCLK_MAX_OPCODE  MCLK_STATUS


#endif /* MCLK_OPCODES_H */
