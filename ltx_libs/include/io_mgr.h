/*
**      This source file is the property of LTX Corporation.
**              Copyright 1994, LTX Corporation, Westwood, MA.
**
**  include/io_mgr.h 
**  
** Revision History:
**
**  04-09-02    phud    Removed ALIGN_WORD and ALIGN_BYTE macros from all
**                      structures def.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.  Added 
**                          multiple inclusion protection.
*/
#ifndef IO_MGR_H
#define IO_MGR_H
#include "ltx_std.h"

typedef struct
        {
        BYTE   *data ;   
        LCOUNT  buf_siz ;
        LCOUNT  buf_pos ;
        LCOUNT  data_siz ;
        LCOUNT  obj_len ;
        LWORD   obj_pos ;
        BOOL    buf_mod ;
        } IO_BUF_HDR;                       

/* dispatch table offsets */

#define CLOSE     0
#define WRITE     1
#define READ      2
#define FLUSH     3
#define SEEK      4
#define TRUNCATE  5
#define CONTROL   6

#define MAX_LU          32
#define SUCCESS          0
#define MAX_DISP_ENTRY   8
#define STD_LINE_SIZ    256

/* I/O table entries for standard devices */

#define STDOUT         1
#define STDIN          2
#define ERROUT         3
#define ERRIN          4
#define MAX_STD_LU     4
                      
/* possible flags */

#define FD_FLUSH        0x0001  /* Do not buffer output. */
#define FLUSH_ON_INPUT  0x0002  /* Flush output buffer before
                                 * processing input. */


#endif /* IO_MGR_H */
