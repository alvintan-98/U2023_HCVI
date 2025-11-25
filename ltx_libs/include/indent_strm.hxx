//  indent_strm.hxx - stream with indenting 

#ifdef CLASS_DOC

NAME 
   INDENT_STRM  --  indented streams implemented with any other strm

BASE CLASS
    STRM

SYNOPSIS 
    INDENT_STRM INDENT_STRM (FILE *file = NULL) 
                VOID        push_indent (INT indent = 4) 
                VOID        pop_indent (INT indent = 4)
                VOID        write_data (const VOID *buffer, LCOUNT size, STS &sts)

DESCRIPTION 
    INDENT_STRM is a preprocessor for a STRM.  It provides exactly the same 
    interface as any other STRM, except that it provides the additional methods  
    push_indent() and pop_indent().  These calls control the indentation level of all following 
    writes.

METHODS 
    INDENT_STRM (STRM *strm)

        Creates the INDENT_STRM object that uses specified strm.  

    VOID push_indent (INT indent = 4) 
 
        Increases the indentation level by the specified number of characters 
 
    VOID pop_indent (INT indent = 4) 
 
        Decreases the indentation level by the specified number of characters

    VOID write_data  (const VOID *buffer, LCOUNT size, STS &sts) 
     
       Writes binary data to  a specified stream.  INDENT_STRM searches through 
       the buffer for any newlines and adds the current indent. 
    
    VOID read_data (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err = NO) 
 
        Reads binary data from the specified stream.  No modification is made 
        to the data, provided for consistency.

SEE ALSO
    lman    f_strm strm

KEYWORDS
  INDENT_STRM       -   file stream stdout stdin indent
  
REVISION HISTORY
 
    16-Jun-91   JHP     Changed read and write to read_data and write_data to 
                        work with new definition of STRM
    31-May-91   JHP     changed to work with any stream type, not just F_STRM
    01-Mar-91   JHP     Created

#endif 
                                  
#ifndef INDENT_STRM_HXX 
#define INDENT_STRM_HXX 
 
#include <stdio.h> 
#include "include/strm.hxx" 

class INDENT_STRM : public STRM 
    { 
    INT     indent_val;         // indent setting (characters)
    BOOL    line_start;         // YES if starting line, NO otherwise 
    STRM    *i_strm;            // actual stream to perform i/o    
public: 
    INDENT_STRM (STRM *strm) 
                    { i_strm = strm; indent_val = 0; line_start = YES; }
    virtual   ~INDENT_STRM () {}
    VOID    write_data (const VOID *buffer, LCOUNT size, STS &);
    VOID    write_data (const VOID *buffer, LCOUNT size) { STS sts(STS_DIE); write_data(buffer, size, sts); }
    VOID    push_indent (INT indent = 4) 
                { indent_val += indent; } 
    VOID    pop_indent (INT indent = 4) 
                { indent_val -= indent; }
    BOOL    read_data (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err = NO) 
        { return (i_strm->read_data (buffer, size, sts, eof_is_err)); }
    BOOL    read_data (VOID *buffer, LCOUNT size)
        { STS sts(STS_DIE); return read_data(buffer, size, sts); }
    BOOL    preview (WORD &, STS &) 
        { crash (STS_ERROR, (TEXT *) "No preview in indent_strm\n"); return (NO); }
    };        
 
extern INDENT_STRM indent_stdout;

#endif  // INDENT_STRM

