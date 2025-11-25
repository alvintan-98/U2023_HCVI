//f_strm.hxx - file streams class

#ifdef CLASS_DOC
NAME
   F_STRM -  streams implemented on unix files class

BASE CLASS
   STRM

SYNOPSIS
    F_STRM   F_STRM (FILE *file = NULL)
             VOID        change_mode ( mode_t mode, STS &sts)
             VOID        close  (STS &sts)
             BOOL        is_open()
             VOID        lock   (STS &sts)
             VOID        open(const char *path, const char *type, STS &sts)
             VOID        open_with_bak (TEXT *path, TEXT *type, STS &sts)
             LCOUNT      offset (STS &)
             VOID        printf(const char *fmt, ...)
             BOOL        preview (WORD &,STS &sts)
             BOOL        read_data (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err = NO)
             INT         seek (LCOUNT disp, STS &sts)
             INT         to_end (STS &sts)
             VOID        unlock (STS &sts)
             VOID        write_data (const VOID *buffer, LCOUNT size, STS &sts)
    extern  F_STRM strm_stdout      - stream that writes to standard out


DATA_TYPES
     FILE      *file         - specified file FILE to use with  the stream
     TEXT      *path         - full path of file to open
     TEXT      *type         - access types. The valid types are:
                                "r"- read access,file must already exist
                                "w"- read/write access,if file does not exist
                                 it will be created
                                "a" - append access,file must already exist
     STS        &sts         - returned status
     TEXT       *fmt         - format string for printf
     <any type> fmt_args     - arguments to format string (see printf(3))

DESCRIPTION

     F_STRM is the class derived from the base class STRM. It is used to provide
     an object that can be used by the input processing module to read from a file.
     F_STRM uses unix files and  is built now on the FILE type (declared in stdio.h).
     Since F_STRM is derived from STRM it should only be passed by reference.
     The copy and assignment operators are not guaranteed to be correctly implemented.
     This allows files to be closed in destructor without keeping track of reference counts.
     F_STRM uses the class STS for error handling (the default object STS &sts)

METHODS

     F_STRM (FILE *file)

       Creates the F_STRM object that uses specified file.

     VOID open   (const char *path, const char *type, STS &sts)

       Opens the specified file according to the type ("r","w","a").
       If a file is currently opened closes it.

     VOID open_with_bak   (TEXT *path, TEXT *type, STS &sts)

       Opens the specified file according to the type ("r","w","a").
       If a file is currently opened closes it.  If a file of the same name
       already exists that file is renamed with the ".bak" suffix.  If an
       old ".bak" object exists it is deleted.  If a file of the same name
       does not exist this method behaves identically to the open() method.

     VOID change_mode ( mode_t mode, STS &sts)

        Change the access mode of the file.  mode is any legal mode as described
        in the ltx_chmod(2) man page.  (On Apollo see the file /usr/include/sys/stat.h
        for the defined terms for modes, these are in the Sun ltx_chmod(2) man page).
        Note that the call to change_mode() should be made before calling close()
        since calling close() makes the file inaccessible to all other methods.

     VOID close  (STS &sts)

       Flushes any buffers and closes the file. If the file has been already closed it is ignored.

     VOID lock     (STS &sts)

        Locks the file so no other process may open it.  If the attempt to lock the
        file would cause the program to lock the file is not locked and the status
        will contain EWOULDBLOCK.  Status is set to any other errors if they occur.
        An error is returned if no file is open.

        Note that by default the file is unlocked when it is closed.
        5.0 NOTE:  this call uses flock on Apollo which does not work
        across NFS mount points.

     VOID unlock   (STS &sts)

        Unlocks the file.

     LCOUNT offset (STS &)

        Returns the offset into the file that the pointer is currently at.

     INT  seek (LCOUNT disp, STS &sts)

         Positions the file to the disp byte from the beginning.
         Returns 0 if no error occurs, -1 otherwise.

     INT to_end (STS &sts)

        Positions the file to the end.  Returns 0 if no error occurs, -1
        otherwise.

     BOOL is_open()

       Returns YES if the file refered to by the F_STRM is open.  Otherwise NO.

     VOID write_data (const VOID *buffer, LCOUNT size, STS &sts)

       Writes binary data to  a specified stream.
       Its basic argument list takes a pointer to the buffer and byte  length.

     BOOL read_data (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err)

       Reads binary data from  a specified stream.
       Its basic argument list takes a pointer to the buffer and byte  length.
       It returns TRUE if everything is ok, FALSE otherwise.
       EOF returns FALSE but OK status (unless eof_is_err is YES).

     VOID printf(const char *fmt, ...)

       Formats its arguments with sprintf and prints them to the stream.

     BOOL preview (STS &sts)

       Reads a word value. It does not update the read pointer.
       It returns TRUE if everything is ok,FALSE otherwise.

SEE ALSO
  man chmod
  man fread
  man fwrite
  man fopen
  man fclose
  man fseek
  man flock

KEYWORDS
  F_STRM           -   file stream derived class


REVISION HISTORY
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    95-04-18    sherryl Added change_mode() method.
    03-Feb-94   judd    Fixed unterminated strings.
    18-mar-93   alb     Added to_end()
    20-nov-92   sherryl SPR 3490 - added lock()/unlock() methods.
    11-mar-92   sherryl Added open_with_bak() method.
    09-06-91    EYM     Added seek() method.
    06-18-91    sherryl Added methods is_open(), offset()
    06-16-91    JHP     Updated to new STRM definition (basically changed
                         read and write to read_data and write_data and now
                         inherit the type specific read and write methods
    01-18-91    jhp     added strm_stdout
    01-10-91    jfs     Added functions to read and write BOOL, COUNT and LCOUNT
    earlier     alla    Created?

#endif


#ifndef F_STRM_HXX
#define F_STRM_HXX

#include <stdio.h>
#include <sys/types.h>
#include "include/strm.hxx"

class F_STRM : public STRM
    {
    FILE    *file;
    BOOL    already_opened;
public:
    F_STRM ()
                    { file = NULL; already_opened = NO; }
    F_STRM (FILE *fl)
                    { file = fl; already_opened = YES; }
     ~F_STRM ();
    VOID        change_mode ( mode_t mode, STS &sts);
    VOID        change_mode ( mode_t mode) { STS sts(STS_DIE); change_mode(mode, sts); }
    VOID        close (STS &);
    VOID        close () { STS sts(STS_DIE); close(sts); }
    BOOL        is_open() { return( file ? YES : NO ); }
    VOID        open(const char *path, const char *type, STS &);
    VOID        open(const char *path, const char *type) { STS sts(STS_DIE); open(path, type, sts); }
    VOID        printf(const char *fmt, ...);
    BOOL        preview (WORD &,STS &);
    BOOL        preview (WORD & wd) { STS sts(STS_DIE); return preview(wd, sts); }
    BOOL        read_data (VOID *buffer, LCOUNT size, STS &, BOOL eof_is_err = NO);
    BOOL        read_data (VOID *buffer, LCOUNT size) { STS sts(STS_DIE); return read_data(buffer, size, sts); }
    VOID        write_data (const VOID *buffer, LCOUNT size, STS &);
    VOID        write_data (const VOID *buffer, LCOUNT size) { STS sts(STS_DIE); write_data(buffer, size, sts); }
    };

extern F_STRM strm_stdout;

#endif


