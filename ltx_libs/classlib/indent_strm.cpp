/* 
 *  indent_strm.cxx  --  stream with indenting capability 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-May-91   JHP     Changed to use internal strm (i_strm) rather than  
 *                      derivation from f_strm.  Deleted printf method
 *  01-Mar-91   JHP     Created 
 */ 
 
#include <stdio.h> 
#include <string.h>

#include "include/f_strm.hxx"
#include "include/indent_strm.hxx" 
  
INDENT_STRM indent_stdout (&strm_stdout);

/*-h-   VOID INDENT_STRM::write_data (buffer, size, sts) 
 * 
 *      VOID        *buffer         - buffer to write 
 *      LCOUNT      size            - number of bytes in buffer 
 *      STS         &sts            - returned status 
 * 
 *      write-data adds the current indent (if any) to the buffer and sends 
 *      it on its way using the internal streams write 
 */ 
 
VOID INDENT_STRM::write_data (const VOID *buffer, LCOUNT size, STS &sts) 
{ 
    BYTE    *sb = (BYTE *) buffer; 
    BYTE    buff[1024];
    BYTE    *db;
    INT     id;
 
    if (indent_val) 
        { 
        id = 0;
        db = buff;
        if (line_start) 
            id = indent_val;
        while (size)
            { 
            if ((db - buff) >= 1024)                        
                {
                i_strm->write (buff, 1024, sts); 
                if (!sts.ok()) 
                    return; 
                db = buff; 
                } 
            if (id) 
                {
                *db++ = ' '; 
                id--; 
                } 
            else // no current indent
                {
                if (*sb == '\n') 
                    {
                    id = indent_val; 
                    line_start = YES; 
                    }
                else 
                    line_start = NO;
                *db++ = *sb++; 
                size--;
                } 
            }                 
        i_strm->write_data (buff, (db - buff), sts); 
        } 
    else 
        i_strm->write_data (buffer, size, sts); 
 
} 
