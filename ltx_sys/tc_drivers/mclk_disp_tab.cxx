/*
** mclk_disp_tab.c    -- Master Clock driver dispatch table
**
**   This source file is the property of LTX Corporation.
**             Copyright 1998, LTX Corporation
**/
/*
**  Revision History:
**
**  98-05-04     cheil     Created.
**
*/

#include "include/mclk_structs.h"
#include "include/mclk_ops.ph"
#include "include/mclk_disp_tab.ph"

static MCLK_DISP_TAB  mclk_disp_table[] =
   {
        mclk_reset,                    /* MCLK_RESET         */
        mclk_set_source,               /* MCLK_SET_SRC       */
        mclk_state_size,               /* MCLK_STATE_SZ      */
        mclk_read_source,              /* MCLK_READ_SRC      */
        mclk_load_state,               /* MCLK_LD_STATE      */
        mclk_store_state,              /* MCLK_ST_STATE      */
        mclk_sqa_mode,                 /* MCLK_SQA_MODE      */
        mclk_set_register,             /* MCLK_SET_REGISTER  */
        mclk_read_register,            /* MCLK_READ_REGISTER */
        mclk_status                    /* MCLK_STATUS        */
   };
    
MCLK_DISP_TAB *mclk_disp_tab = &(mclk_disp_table[0]);
