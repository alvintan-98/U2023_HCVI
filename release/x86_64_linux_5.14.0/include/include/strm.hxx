#ifdef CLASS_DOC

NAME
    STRM        - abstract base class for all stream oriented data

BASE CLASS
    None

SYNOPSIS
    STRM ()
     ~STRM ()

    virtual VOID write_data (const VOID *buffer, LCOUNT size, STS &)
    virtual BOOL read_data (VOID *buffer, LCOUNT size, STS &,
                                   BOOL eof_is_err = NO)
    virtual BOOL preview (WORD &, STS &)

    VOID write (VOID *buffer, LCOUNT size, STS &sts)
    VOID write (bool val, STS &sts)
    VOID write (COUNT val, STS &sts)
    VOID write (LCOUNT val, STS &sts)
    VOID write (WORD val, STS &sts)
    VOID write (LWORD val, STS &sts)
    VOID write (DOUBLE val, STS &sts)
    VOID write (FLOAT val, STS &sts)
    VOID write (TEXT val, STS &sts)
    VOID write_lstr (TEXT *buffer, STS &sts);
    virtual VOID printf (const char *fmt, ...);

    BOOL read (VOID *buffer, LCOUNT size, STS &sts,
               BOOL eof_is_err = NO)
    BOOL read (bool &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (COUNT &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (LCOUNT &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (WORD &val,   STS &sts, BOOL eof_is_err = NO)
    BOOL read (LWORD &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (DOUBLE &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (FLOAT &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (TEXT &val, STS &sts, BOOL eof_is_err = NO)
    BOOL readln (TEXT *buffer, LCOUNT bufsize = 256, STS &,
                 BOOL eof_is_err = NO);
    BOOL read_lstr (TEXT *&buffer, STS &, BOOL eof_is_err = NO);
    BOOL read_str_eos (TEXT *str, LCOUNT maxstr = 1024, STS &,
                       BOOL eof_is_err = NO);
    BOOL read_lstr_buff (TEXT *buffer, LCOUNT bufsize = 256, STS &,
                         BOOL eof_is_err = NO);

DATA TYPES
    None

DESCRIPTION
    STRM is an abstract base class that should be used to define the
    interface to all stream oriented classes (eg, input, output, files,
    pipes, etc).  Any class that implements the interface must provide the
    routines read_data(), write_data(), and preview().  All of the other
    i/o routines are implemented in this class and built on the above three.

    This makes it very easy to create new STRM types that have a rich
    interface without re-implementing the interface for each type.  STRM
    classes have been implemented for files (F_STRM), interprocess
    communication (IPC_MSG), memory buffers (MEM_STRM), and automatic
    indenting of output (INDENT_STRM).

    Since all of the STRM derivatives share the same base class,
    routines can be written to read or write data without knowing the
    source/destination of the data.  For example, the same routines
    can be used in the debugger to write to a pattern file as are used
    to load the pattern into the TC.

    STRM defines only a sequential stream.  Random access is available in
    F_STRM.

METHODS
    STRM ()

        Default constructor.  Should be overriden by the specific
        implementation.

    virtual  ~STRM ()

        Default destructor.  Should be overridden by the specific
        implemenation

    virtual VOID write_data (const VOID *buffer, LCOUNT size, STS &)

        Routine to write data, 'size' bytes from 'buffer' are written to
        the stream.  Must be overridden by the specific implementation.

    virtual BOOL read_data (VOID *buffer, LCOUNT size, STS &,
                                   BOOL eof_is_err = NO)

        Reads 'size' bytes from the stream and places them in 'buffer'.
        Must be overridden by the specific implementation.

    virtual BOOL preview (WORD &, STS &)

        Routine to preview a single word of data.  Must be overridden by
        the specific implementation.

    VOID write (VOID *buffer, LCOUNT size, STS &sts)

        Writes 'size' bytes from buffer to the stream.  Provided in
        addition to write_data so that users of the class need only use
        'write' methods.

    VOID write (bool val, STS &sts)
    VOID write (COUNT val, STS &sts)
    VOID write (LCOUNT val, STS &sts)
    VOID write (WORD val, STS &sts)
    VOID write (LWORD val, STS &sts)
    VOID write (DOUBLE val, STS &sts)
    VOID write (FLOAT val, STS &sts)
    VOID write (TEXT val, STS &sts)

        Writes 'val' to the stream.  Implemented in STRM itself.

    VOID write_lstr (TEXT *buffer, STS &sts);

        Writes out the C string in buffer to the stream as its length
        (in bytes) as a WORD followed by the string itself.  A 0 byte will
        be written if necessary to insure that an even number of bytes is
        written.  Only the text of the string is written there is no
        terminating NULL character (except as needed to align the string).
        Note that read_lstr() can read strings written by write_lstr().

    virtual VOID printf (const char *fmt, ...);

        Formats and writes the specified data to the stream.  The standard
        printf(3S) format is used.  This can be overridden by the specific
        implementation.  In the default implementation, the resulting
        string can be no more than 2047 characters long.

    BOOL read (VOID *buffer, LCOUNT size, STS &sts,
               BOOL eof_is_err = NO)

        Reads 'size' bytes into buffer from the stream.  Provided in
        addition to read_data so that users of the class need only use
        'read' methods.  Returns YES if all of the bytes were read
        successfully, NO if EOF was encountered.

    BOOL read (bool &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (COUNT &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (LCOUNT &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (WORD &val,   STS &sts, BOOL eof_is_err = NO)
    BOOL read (LWORD &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (DOUBLE &val, STS &sts, BOOL eof_is_err = NO)
    BOOL read (FLOAT &val,  STS &sts, BOOL eof_is_err = NO)
    BOOL read (TEXT &val, STS &sts, BOOL eof_is_err = NO)

        Reads 'val' from the stream. Implemented by STRM itself.  Returns
        YES if the value was read successfully, NO if EOF was encountered.

    BOOL readln (TEXT *buffer, LCOUNT bufsize = 256, STS &,
                 BOOL eof_is_err = NO);

        Reads a line of text (terminated by /n) into 'buffer'.  A bad
        status is returned if the line will not fit in the buffer.  YES
        is returned if there was a line to read, NO otherwise (eof
        encountered before the first character was read).

    BOOL read_lstr (TEXT *&buffer, STS &, BOOL eof_is_err = NO);

        Reads a line written in the format of write_lstr() into
        'buffer'.  A buffer of the correct length is allocated with
        ::new.  This consists of the length of the string in bytes as
        a WORD followed by the characters of the string.  The string
        is word aligned if necessary by a trailing NULL byte.  The
        string is not NULL terminated.

    BOOL read_lstr_buff (TEXT *buffer, LCOUNT bufsize = 256, STS &,
                         BOOL eof_is_err = NO);

        Just like read_lstr, except that the buffer to receive the
        string is passed in.

    BOOL read_str_eos (TEXT *str, LCOUNT maxstr = 1024, STS &,
                       BOOL eof_is_err = NO);

        Just like read_lstr_buff except that the string read is a normal
        C string terminated by the EOS character (\0).  No alignment
        is presumed.


EXAMPLES
    The following code fragment writes a debug message to a STRM.  The
    caller of the function has complete control over where this message
    is printed.

    VOID do_something (STRM &strm)
        {
        strm.printf ("Some data to print\n");
        }

    See send_dlog_frecs() in ltx2/dlog.cxx for a more complete example.

SEE ALSO
    lman F_STRM         - file stream
    lman IPC_MSG        - interprocess communication stream
    lman MEM_STRM       - memory buffer stream
    lman INDENT_STRM    - indented text stream for debug messages
    man printf

REVISION HISTORY

    01/15/92    JHP     - added read_str_eos() and read_lstr_buff()
    06/16/91    JHP     - Changed basic write method (buff, len) to be
                          named write_data().  All of the write()
                          methods are no longer virtual.  Due to an
                          odd C++ restriction this is necessary so
                          that derived classes can inherit all of the
                          write() methods.  It should also increase
                          the speed because they are all inlines now
                        - Added eof_is_err parameter (default NO) to all
                          read methods
    06/16/91    JHP     - added read_lstr() and write_lstr() methods; and
                          read() and write() methods
                          on characters
    05/31/91    JHP     - provided defaults for the read, write, and printf
                          routines
    05/20/91    sfr     - added virtual destructor ~STRM so ~F_STRM would
                          be used and an empty constructor so would
                          compile w/out warning
    03/01/91    alla    - added preview()
    01/21/91    jhp     - added readln function
    01/10/91    jfs     - added virtual functions for reading and writing
                          BOOL, LCOUNT and COUNT variables.
    12/13/90    JHP     - added default value for STS argument to each
                          call that did not have one
#endif

#ifndef STRMHXX
#define STRMHXX

#include "include/sts.hxx"

class STRM
{
public:
     STRM () {}
    virtual   ~STRM () {}
    virtual VOID write_data (const VOID *buffer, LCOUNT size, STS &) = 0;
    virtual BOOL read_data (VOID *buffer, LCOUNT size, STS &, BOOL eof_is_err = NO) = 0;
    virtual BOOL preview (WORD &,STS &) = 0;

        //writes of various types -- all implemented here
    VOID write (VOID *buffer, LCOUNT size, STS &sts)
        { write_data (buffer, size, sts); }
    VOID write (VOID *buffer, LCOUNT size)
        { STS sts(STS_DIE); write(buffer, size, sts); }
    VOID write (bool val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (bool val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (COUNT val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (COUNT val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (WORD val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (WORD val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (int val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (int val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (unsigned int val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (unsigned int val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (long val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (long val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (unsigned long val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (unsigned long val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (DOUBLE val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (DOUBLE val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (FLOAT val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (FLOAT val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write (TEXT val, STS &sts)
        { write_data (&val, sizeof (val), sts); }
    VOID write (TEXT val)
        { STS sts(STS_DIE); write(val, sts); }
    VOID write_lstr (TEXT *buffer, STS &sts);
    VOID write_lstr (TEXT *buffer)
        { STS sts(STS_DIE); write_lstr(buffer, sts); }
    virtual VOID printf (const char *fmt, ...); // virtual so that F_STRM can override

    //reads of various types -- all implemented here
    BOOL read (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err = NO)
        { return (read_data (buffer, size, sts, eof_is_err)); }
    BOOL read (VOID *buffer, LCOUNT size)
        { STS sts(STS_DIE); return read(buffer, size, sts); }
    BOOL read (bool &val, STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (bool &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (COUNT &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (COUNT &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (WORD &val,   STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (WORD &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (int &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (int &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (unsigned int &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (unsigned int &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (long &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (long &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (unsigned long &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (unsigned long &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (DOUBLE &val, STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (DOUBLE &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (FLOAT &val,  STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (FLOAT &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL read (TEXT &val, STS &sts, BOOL eof_is_err = NO)
        { return (read_data (&val, sizeof (val), sts, eof_is_err)); }
    BOOL read (TEXT &val)
        { STS sts(STS_DIE); return read(val, sts); }
    BOOL readln (TEXT *buffer, LCOUNT bufsize, STS &, BOOL eof_is_err = NO);
    BOOL readln (TEXT *buffer, LCOUNT bufsize = 256)
        { STS sts(STS_DIE); return readln(buffer, bufsize, sts); }
    BOOL read_lstr (TEXT *&buffer, STS &, BOOL eof_is_err = NO);
    BOOL read_lstr (TEXT *&buffer)
        { STS sts(STS_DIE); return read_lstr(buffer, sts); }
    BOOL read_lstr_buff (TEXT *buffer, LCOUNT bufsize, STS &, BOOL eof_is_err = NO);
    BOOL read_lstr_buff (TEXT *buffer, LCOUNT bufsize = 256)
        { STS sts(STS_DIE); return read_lstr_buff(buffer, bufsize, sts); }
};

#endif


