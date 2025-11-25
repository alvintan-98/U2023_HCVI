/* dsp_sts.h - contains status codes and messages from dspif
**
**
** Copyright 1986-1996, LTX Corporation, Westwood, MA
**
** Assumes:
**
**  "include/status.h"
**
** Revision History:
**
**  05-02-96    bkd     Added DSP_PGM_INV_BUSY for SPR 6869
**  04-30-96    bkd     Added DSP_NO_STDIN for SPR 7863
*/

#define DSP_OBJECT_DOWN         (DSP_STS + 0x0001)
#define DSP_OBJECT_DOWN_M       "object is unavailable (ltx/dspif)"  
#define DSP_BAD_OBJECT          (DSP_STS + 0x0002)
#define DSP_BAD_OBJECT_M        "object did not match (ltx/dspif)"  
#define DSP_BAD_OBJECT_ID       (DSP_STS + 0x0003)
#define DSP_BAD_OBJECT_ID_M     "object id too big (ltx/dspif)" 
#define DSP_PGM_NOT_FOUND       (DSP_STS + 0x0004)
#define DSP_PGM_NOT_FOUND_M     "program was not found (ltx/dspif)" 
#define DSP_NO_STDIN            (DSP_STS + 0x0005)
#define DSP_NO_STDIN_M          "no stdin input device attached (ltx/devif)"
#define DSP_PGM_INV_BUSY        (DSP_STS + 0x0006)
#define DSP_PGM_INV_BUSY_M      "already waiting for a nic shell cmd to finish (ltx/dspif)"
