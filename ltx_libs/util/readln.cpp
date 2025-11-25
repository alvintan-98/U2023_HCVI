/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation.
 *
 *  readln.c  --  
 *
 *  Revision History:
 *  
 *  09-11-91    FLB     Created file by moving routine readln to here from strlib.c
 *                          so that the strlib.h would not depend upon stdio.h.
 *                          This was the only use of FILE in strlib.h.
 */
#include <stdio.h>
#include <string.h>
#include "include/readln.h"

/*-h-   TEXT *readln (sbuff, maxl, fp); 
 * 
 *      TEXT    *sbuff  - buffer to put the text in 
 *      COUNT   maxl    - maximum length of a line 
 *      FILE    *fp     - file pointer to read from 
 * 
 *      Reads a line from a file and returns a pointer to that 
 *      line.  The line must be delimited by a newline character ('\n').
 *      The newline is not copied to the buffer. sbuff is used as the
 *      buffer for the line.  Returns NULL if EOF is reached. Stops
 *      reading after 'maxl' characters, and terminates with a null,
 *      so 'sbuff' must be at least 'maxl + 1' bytes long.
 */ 
 


TEXT *readln 
    (
    TEXT    *sbuff, 
    COUNT   maxl, 
    FILE    *fp
    )
    { 
    INT  c;
    TEXT *start; 

    start = sbuff;
    while (((c = getc(fp)) != '\n') && (c != EOF) && maxl--)
         *sbuff++ = (TEXT) c;
 
    *sbuff = '\0';
 
    if ( (c == EOF) && (!strlen(sbuff)) )
        {
        return (NULL);
        }
    else
        {
        return (start); 
        }
    }

