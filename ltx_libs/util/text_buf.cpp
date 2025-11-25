/* text_buf.c   - routines for formatting into a local buffer
 */
/* 
 *          Copyright 1988, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  29-mar-94   sherryl Fixed call to memcpy to pass parameters in correct order.
 *  01-23-94    judd    Using memcpy instead of move_bytes now.
 *  12-09-91    FLB     Moved tbuf_fmt_put to new file tbuf_fmt_put.c because it is
 *                          a cross between and fmt and a tbuf routine.  
 *                          This routine required changed to match and fmt IO routine
 *                          which require a lot of io headers in order to resolve its
 *                          new prototype.  This eliminates the need for users of other
 *                          routines in this file to depend upon the IO headers.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  07-20-88    Dick    - added tbuf_printf (), tbuf_sput ()
 *  02-18-88    Dick    - original
 */

#include <string.h>
#include <stdarg.h>

#include "include/text_buf.h"
#include "include/mm.h"

#define BUF_SIZE    (4 * 1024)
 
typedef struct struct_BUF_INFO
    {
    BYTE    *start;
    BYTE    *end;
    BYTE    *pos;
    } BUF_INFO;

static BYTE    format_buffer[BUF_SIZE + 1];
static COUNT   buf_blocks  = 1;
static BYTE    *cur_buf    = format_buffer;

static BUF_INFO    buf_info = {format_buffer, 
                                &format_buffer[BUF_SIZE],
                                format_buffer};

#ifdef _LTX_PROTOTYPES

static VOID bigger_buf ( void );

#else
        /* _LTX_PROTOTYPES not defined */

static VOID bigger_buf ();

#endif

#define FA_MAX_LWORD    8
typedef union  /* no endian issue */ 
    {
    DOUBLE d[FA_MAX_LWORD/2];
    LWORD  l[FA_MAX_LWORD];
    } FAKE_ARGS;


/*-h- VOID tbuf_init ()
 *
 *      Tbuf_init initialized the format buffer pointers.
 */

VOID tbuf_init ( void )

    {
    buf_info.pos = buf_info.start;
    }
        
/*-h- VOID tbuf_put (data, size)
 *
 *      BYTE    *data   - data to add to buffer
 *      LCOUNT  size    - bytes of data
 *
 *      Tbuf_put adds data to the end of the format buffer.  If the buffer
 *      is overrun, a bigger one is allocated and the old one copied to the
 *      new one.
 */



VOID tbuf_put 
    (
    BYTE    *data,
    LCOUNT  size
    )
    { 
    /* make sure there is room for data in current buffer */

    if (size > (buf_info.end - buf_info.pos))
        bigger_buf ();
                   
    /* copy data into buf, update buf pointers */

    memcpy (buf_info.pos, data, (size_t)size);

    buf_info.pos += size;
    } 

/*-h- TEXT *tbuf_text ()
 *
 *      Tbuf_text makes the formatted buffer into a string (adds an EOS) and 
 *      returns it.
 */



TEXT *tbuf_text ( void )

    {
    *buf_info.pos = EOS;
    
    return ((TEXT *) cur_buf);
    }


/*-h- VOID bigger_buf ()
 *
 *      Bigger_buf allocates a bigger format buffer.  It copies the data in 
 *      the current one to the new one and then frees the current one.
 */



static VOID bigger_buf ( void )

    { 
    ptrdiff_t  bytes;
    BYTE    *new_buf;
                
    bytes = buf_info.pos - buf_info.start;

    buf_blocks++; 

    new_buf = (BYTE *) mm_calloc (1, buf_blocks * BUF_SIZE + 1);

    memcpy (new_buf, cur_buf, (size_t)bytes);
    
    if (cur_buf != format_buffer)
        mm_free (cur_buf);

    cur_buf = new_buf;

    buf_info.start  = cur_buf;
    buf_info.end    = &cur_buf[buf_blocks * BUF_SIZE];
    buf_info.pos    = (BYTE *) ((uintptr_t) buf_info.start + bytes);
    }



