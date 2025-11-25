#ifdef CLASS_DOC

NAME
    CIRCLEBUF  - class which implements a circular buffer of text with methods
                 for appending to it, retrieving its current length and
                 retrieving its current contents.

BASE CLASS
    NONE

SYNOPSIS
      CIRCLEBUF (INT bsize);
      ~CIRCLEBUF ();
    VOID          append    (TEXT *str);
    VOID          clear     ();
    BOOL          empty     ();
    TEXT         *get       (TEXT *buf, INT size);
    TEXT         *getln     (TEXT *buf, INT size);
    INT           len       ();

DATA STRUCTURES
    NONE

METHODS
    CIRCLEBUF (INT bsize = 1024, BOOL debug = NO);
        The constructor allocates a new buffer of the specified size (default
        is 1024 bytes), and sets up the pointer members. The defaulted last
        parameter controls debug printing.

    VOID append (TEXT *str)
        Append adds the parameter''s text to the buffer starting at the current end
        of the text. If the input text exceeds the room left, it wraps and overwrites
        the text in the buffer, moving the current "get" pointer to the end of the
        new text. Null trailer bytes are not copied into the buffer.

    VOID clear ()
        Clear resets the put and get pointers to the beginning of the buffer.
        Subsequent calls to get receive an empty string in the supplied buffer
        until text has been appended. Subsequent calls to empty return true.

    BOOL empty ()
        Returns false (0) if the buffer has any text in it, true (1) if not.
        Not quite as useful as len, but convenient.

    TEXT *get (TEXT *buf, INT size)
        Get returns a pointer to a string containing at most size+1  bytes. If buf
        is NULL, a new text buffer[size+1] is allocated, filled and returned. If
        buf is not NULL, the contents of the CIRCLEBUF are copied into buf until
        size bytes have been transferred or the CIRCLEBUF is empty, whichever
        occurs first. A trailing null byte is appended. If size is 0 (default),
        the entire buffer is returned; the buffer is assumed to be large enough to
        hold the data in this case.

        Subsequent calls to get receive the text which follows the last requested
        text.

    TEXT *getln (TEXT *buf, INT size)
        getln functions similarly to get, but transfers or returns only the text
        up to the first newline. The newline is replaced in the returned string
        by a null byte.

    VOID len ()
        Len returns the number of bytes currently in the buffer.

EXAMPLES

SEE ALSO

REVISION HISTORY
        95-04-07 jfs Created from code originally in ltxio.c

#endif  // CLASS_DOC

#ifndef CIRCLEBUF_HXX_INCLUDED
#define CIRCLEBUF_HXX_INCLUDED
////////////////////////////////////////////////////////////////////////
// circlebuf.hxx - interface for class 'circlebuf'
////////////////////////////////////////////////////////////////////////
// Revision History
//
// 95-04-07  jfs  Created.
////////////////////////////////////////////////////////////////////////

#include "include/ltx_std.h"

class CIRCLEBUF
{
private:
    INT   bufsz;
    TEXT *buf;
    TEXT *p;
    TEXT *g;
    TEXT *e;
    BOOL  dbg;

public:
         CIRCLEBUF (INT bsize = 1024, BOOL dflag = NO):
                    bufsz (bsize), dbg(dflag)
             {
             buf = new char [bsize + 2]; // room for bsize BETWEEN p and g
             e = buf + bsize + 1;
             clear ();
             }
        ~CIRCLEBUF ()
             { if (buf) delete [] buf; }
   VOID  append    (TEXT *str);
   VOID  clear     ()
             { p = g = buf; }
   BOOL  empty     ()
             { return (p == g ); }
   TEXT *get       (TEXT *buf, INT sz = 0);
   INT   len    ()
             { return ((INT)(p - g >= 0? p - g: (p - g + (bufsz+1)))); }

};
#endif  // CIRCLEBUF_HXX_INCLUDED
