#ifdef CLASS_DOC

NAME
    MEM_STRM - memory stream class, can be used like the STRM class

BASE CLASS
    STRM

SYNOPSIS
    MEM_STRM ( STS &sts, BOOL debug )
    MEM_STRM ( LCOUNT size, STS &sts, BOOL debug )
    ~MEM_STRM ()

    LCOUNT      length     ( )
    LCOUNT      offset     ( )
    BOOL        preview    ( WORD &preview_data, STS &sts )
    VOID        set_increment ( LCOUNT incr ) { increment = incr; }
    VOID        set_debug  ( BOOL on ) { debug = on; }
    VOID        read_data  ( VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err = NO )
    VOID        write_data ( const VOID *buf, LCOUNT size, STS &sts )
    VOID        data_from_file ( FILE *file, LCOUNT size, STS &sts )
    VOID        data_to_strm ( STRM *strm, LCOUNT size, STS &sts )
    VOID       *data_to_buffer ( STS &sts )

DESCRIPTION

    The MEM_STRM class manages a memory stream.  It is derived from the generic STRM
    class.  It may be used as any other stream.  As data is written to the
    memory stream the buffer grows as necessary.  The buffer grows by a set increment
    each time.  This increment is 1024 bytes by default if "size" is not passed to
    the constructor.  If "size" is passed the increment is in blocks of "size" bytes.
    For example, if "size" is 512 and a subsequent write needs 800 bytes an additional
    512 * 2  = 1024 bytes will be allocated.  Use the set_increment() method to set
    the increment to a different amount.

    The memory stream behaves somewhat like a Unix file in that you may seek to
    different positions in the memory stream.  It is the responsibility of the user
    to ensure the integrity of the data when seeking backwards and subsequently
    writing to the stream.

METHODS

    MEM_STRM::MEM_STRM ( STS &sts, BOOL debug )
    MEM_STRM::MEM_STRM ( LCOUNT size, STS &sts, BOOL debug )

        Class constructor.  The first version uses the default increment of 1024
        bytes added to the memory stream when the class is created and when the
        stream is full.  The second version uses a user defined increment "size".
        In either case the "set_increment()" method may be called at any time to
        change the growth increment size.
        To turn on verbose debugging output pass YES for "debug".  Default is NO.

    MEM_STRM::~MEM_STRM ()

        Frees all memory allocated to the class.

    VOID        data_from_file ( FILE *file, LCOUNT size, STS &sts )

        Reads the contents of "file" as a stream of bytes and writes them directly
        to the memory stream.  This is to save the user from having to allocate
        memory to read a file into and then write to the stream which also allocates
        memory.  The file must be opened and closed by the caller.

    VOID        data_to_strm ( STRM *strm, LCOUNT size, STS &sts )

        Write the data in the memory stream directly to the strm passed in.  This
        saves the caller from having to allocate memory to read the MEM_STRM data
        into in order to write it to strm with write_data().

    VOID       *data_to_buffer ( STS &sts )

        Returns a COPY of the buffer being maintained by mem_strm. It is the
        callers responsibility to free it using the free() system call.

    LCOUNT      length     ( )

        Returns the length of the stream (the number of bytes used).  This may not
        be the same as the offset if the pointer has been moved with seek().

    LCOUNT      offset     ( )

        Returns the offset into the memory stream of the data pointer.  This is not
        necessarily the length of data in the stream if the pointer has been moved
        with seek().  Subsequent reads and writes will occur at this position.

    BOOL        preview    ( WORD &preview_data, STS &sts )

        Reads the next word of data.  The read pointer is not updated.
        Returns YES on success, NO otherwise.
    VOID        set_increment ( LCOUNT incr )

        Set the growth increment size to "incr"

    VOID        set_debug  ( BOOL on )

        To turn verbose debugging output on set "debug" to YES.  Otherwise "NO".

    VOID        read_data  ( VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err = NO )

        Reads binary data from the memory stream.  The first argument is a pointer to
        a buffer of data, the second is the number of bytes to read.
        Status is returned in sts.
        If read succeeds returns YES.  If there are not enough bytes to read and
        "eof_is_err" is NO returns NO with a good status, no bytes are read and
        the pointer is not advanced.  If "eof_is_err" is YES returns NO with an
        error status.
        To read specific types of data ( WORD, COUNT, TEXT, etc. ) see the the CLASSDOC
        of the base class STRM.
        To read the contents of the memory stream and write them directly into another
        without having to allocate intermediary memory use the data_to_strm() method.

    VOID        write_data ( const VOID *buf, LCOUNT size, STS &sts )

        Writes binary data to the memory stream.  The first argument is a pointer to a buffer
        of data, the second is the number of bytes to write.  Status is returned in sts.
        To write specific types of data ( WORD, COUNT, TEXT, etc. ) see the the CLASSDOC
        of the base class STRM. To write the contents of a file directly to memory see
        the data_from_file method below.

SEE ALSO
    STRM and its derivatives: F_STRM, IPC_MSG
    POSIX - fseek

NOTES

    The following comments have been made regarding this class but due to time
    limitations have not been acted upon.  All those working with this class are
    invited to implement these methods.  Please take the notes out of here as
    you finish the tasks.
        1. Should have created a new virtual class that inherits from strm and defines
        those interfaces that are common for strms that allow seeks (len, offset,
        seek, etc.)  In this way one could pass either an f_strm or a mem_strm
        without the user having to know which one you were using.

        2. seek() could behave like f_strm.seek(), not like the POSIX fseek as I did here.
        (It could be overloaded to make everyone happy.)

        3. There should be a corresponding data_to_file() for the data_from_file() method.

        4. data_from_file() could be overloaded to take different arguments, say a
        strm instead of the file pointer, or a file name and the file would be
        managed by this class.

        5. The printf() needs to be implemented.

        6. There could be a data_from_strm() method corresponding to data_to_strm().

        Happy implementing.

REVISION HISTORY

    26-apr-94   alski   added the data_to_buffer member.
    04-oct-93   alski   made the members buffer, current_pos, and end_buf
                        protected instead of private so that derived classes
                        will have access to them.
    08-jul-93   sherryl created

#endif // CLASS_DOC


#ifndef MEM_STRMXX
#define MEM_STRMXX

#include <stdio.h>
#include <stdlib.h>

#include "include/strm.hxx"

class MEM_STRM : public STRM
    {
    LCOUNT  increment;
    LCOUNT  len;
    BOOL    debug;

    VOID    check_size  ( LCOUNT size, STS &sts );
    VOID    init_buffer ( STS &sts, BOOL debug_in = NO );
protected:
    BYTE   *buffer;
    BYTE   *current_pos;
    BYTE   *end_buf;
public:
    MEM_STRM (LCOUNT size, STS &sts , BOOL debug = NO);
    MEM_STRM (LCOUNT size);
    MEM_STRM (STS &sts , BOOL debug = NO);
    MEM_STRM ();
    ~MEM_STRM ();
    LCOUNT      length     ( ) { return ( end_buf - buffer ) ; }
    LCOUNT      offset     ( ) { return ( current_pos - buffer ) ; }
    BOOL        preview    ( WORD &preview_data, STS &sts );
    BOOL        read_data  ( VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err = NO );
    VOID        set_increment ( LCOUNT incr ) { increment = incr; }
    VOID        set_debug  ( BOOL on ) { debug = on; }
    VOID        write_data ( const VOID *buf, LCOUNT size, STS &sts );
    VOID        data_from_file ( FILE *file, LCOUNT size, STS &sts );
    VOID       *data_to_buffer ( STS &sts );
    };
#endif
