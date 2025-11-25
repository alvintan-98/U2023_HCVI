// f_strm.cxx -- implementation of streams for unix files
//
//              Copyright 1990, 1991, LTX Corporation, Westwood, MA
//                      All rights reserved.
//
//  Revision History
//
//  96-12-11    bobg    SPR 9253: Added NULL buffer check to read_data() and
//                          write_data(); added NULL path check to open() and
//                          open_with_bak().
//  96-04-16    inna    SPR 8653: fixed compiler's warning message.
//  96-02-21    sherryl Changed open_with_back to copy the value returned by
//                          expand_tilde_name() to a private buffer.
//  95-11-02    jfs     Fixed compiler warning in printf for SPR 7725.
//  95-04-18    sherryl Added change_mode() method.
//  18-Sep-94   alb     changed open method to use filename expand_tilde_name
//  08-03-94    Ken     Fixed Sun compiler problems removed prototype for fileno
//  24-May-94   alb     fixed gnu warning:  added prototype for fileno
//  02-Mar-94   alski   Added include of <sys/types.h> for Apollo only.
//  02-Feb-94   judd    Built for BSD on APOLLO_TARGET.  If you don't
//                          have APOLLO_TARGET defined, it should build
//                          on APOLLO's under SYSV.
//  21-Jan-94   alski   Made POSIX compliant.
//  17-Jan-94   judd    Added APOLLO_TEMP definitions for now.
//  18-mar-93   alb     Added method to_end()
//  02-10-93    jfs     Ported to HPUX.
//  20-nov-92   sherryl SPR 3490 - added lock()/unlock() methods.
//  11-mar-92   sherryl Added open_with_bak() method.
//  09-06-91    eym     added  seek() method
//  06-19-91    sherryl added method offset()
//  06-16-91    jhp     changed read to read_data and write to write_data
//  04-02-91    jhp     cleared errno before reading from file so that we get
//                      correct error message
//  01-10-91    jfs     Added functions to read and write BOOL, COUNT, LCOUNT
//  earlier     alla    Created.

#include <stdio.h>
#include <unistd.h>
#include <stdarg.h>
#include <fcntl.h>
#include <sys/param.h>
#include <limits.h>
#include <errno.h>

#include "include/filename.hxx"

// stdout version of strm
F_STRM strm_stdout = stdout;

/*-h-   VOID ~F_STRM()
 *
 *      Desctructor for unix file streams -- closes file if it is open and
 *      we opened it.  Otherwise does nothing
 */

F_STRM::~F_STRM()
    {
    if (file && !already_opened)
        fclose (file);
    }


/*-h-   VOID F_STRM::open (path, type, sts)
 *
 *      TEXT    *path       - full path of file to open
 *      TEXT    *type       - access types - see fopen
 *      STS     &sts        - returned status
 *
 *      Open() opens the specified file.   If a file is currently opened it
 *      is closed.
 */

VOID F_STRM::open(const char *path, const char *type, STS &sts)
{
  //check for null path
    if (path == NULL)
        {
        sts.error (STS_ERROR, "NULL path passed to F_STRM::open");
        return;
        }

    if (file)
        {
        close(sts);
        if (!sts.ok())
            return;
        }

    file = fopen (expand_tilde_name(path), type);
    if (!file)
        {
        sts.error (UNIX_STS, "Opening file %s in F_STRM::open", path);
        return;
        }

}


/*-h-  VOID F_STRM::change_mode ( mode_t mode, STS &sts)
 *
 *      mode_t mode - any legal access mode
 *
 *  Change the access mode of the file.  mode is any legal mode as described
 *  in the ltx_chmod(2) man page.  (On Apollo see the file /usr/include/sys/stat.h
 *  for the defined terms for modes, these are in the Sun ltx_chmod(2) man page).
 */
VOID F_STRM::change_mode ( mode_t mode, STS &sts)
{
    if (file)
        {
        if (fchmod(fileno(file), mode))
            sts.error (UNIX_STS, "Cannot change mode of file in F_STRM::change_mode");
        }
    else
        {
        sts.error ( STS_ERROR, "Change mode requested but no file opened in F_STRM::lock");
        }

    return;
}

/*-h-   VOID F_STRM::close (sts)
 *
 *      STS     &sts        - returned status
 *
 *      Close() flushes any buffers and closes the file.  If the file is already
 *      closed, it is ignored
 */

VOID F_STRM::close (STS &sts)
{
    if (file)
        {
        if (fclose (file) == EOF)
            sts.error (UNIX_STS, "Closing file in F_STRM::close");
        file = NULL;
        }

}



/*-h-   VOID F_STRM::write_data (buffer, size, sts)
 *
 *      VOID    *buffer     - data to write
 *      LCOUNT  size        - size of data (in bytes)
 *      STS     &sts        - returned status
 *
 *      Write_data() writes the specified buffer to the file
 */

VOID F_STRM::write_data (const VOID *buffer, LCOUNT size, STS &sts)
{
  //check for unopened file
    if (!file)
        {
        sts.error (STS_ERROR, "File not open in F_STRM::write");
        return;
        }

  //check for null buffer
    if (buffer == NULL)
        {
        sts.error (STS_ERROR, "NULL buffer passed to F_STRM::write");
        return;
        }

  //write out data
    if((int)fwrite(buffer, 1, INT(size), file) != size)
      sts.error (UNIX_STS, "fwrite failed in F_STRM::write");

}

/*-h-   BOOL F_STRM::read_data (buffer, size, sts, eof_is_err)
 *
 *      VOID    *buffer     - buffer to read data into
 *      LCOUNT  size        - number of bytes to read
 *      STS     &sts        - returned status
 *      BOOL    eof_is_err  - If YES, an eof encountered while reading will
 *                            result in a bad status, If NO, read_data will
 *                            return NO, but a good status
 *
 *      Read_data() reads the specified number of bytes from the file into buffer.
 *      It returns YES if everything went ok, NO otherwise.  End-of-file
 *      returns NO, but an ok status.
 */

BOOL F_STRM::read_data (VOID *buffer, LCOUNT size, STS &sts, BOOL eof_is_err)
{
  //check for unopened file
    if (!file)
        {
        sts.error (STS_ERROR, "File not open in F_STRM::read");
        return (NO);
        }

  //check for null buffer
    if (buffer == NULL)
        {
        sts.error (STS_ERROR, "NULL buffer passed to F_STRM::read");
        return (NO);
        }

  //read in data
    errno = 0;
    INT sz = fread (buffer, 1, INT(size), file);
    if (sz != size)
        {
      //check for end of file
        if ((sz == 0) && (errno == 0))
            {
            if (eof_is_err)
                sts.error (STS_ERROR, "EOF encountered in %s, read %d bytes of %d",
                           "F_STRM::read()", sz, size);
            return (NO);
            }

      //must be an error
        sts.error (UNIX_STS, "fread failed in F_STRM::read");
        return (NO);
        }

    return (YES);

}

/*-h-   VOID F_STRM::printf (fmt, fmt_args)
 *
 *      const char  *fmt        - format string for printf
 *      <any_type>  fmt_args    - arguments to format string (see printf(3))
 *
 *      printf formats its arguments with sprintf and prints them to the
 *      stream.
 */

VOID F_STRM::printf(const char *fmt, ...)
{
    va_list args;
    va_start (args, fmt);
    vfprintf (file, fmt, args);
    va_end (args);
}


/*-h-   BOOL F_STRM::preview (WORD &, STS &sts)
 *
 *
 *      STS     &sts        - returned status
 *
 *      Preview() reads a word value . It doesn't update the read pointer.
 *       It returns YES if everything went  ok, NO otherwise.
 */

BOOL F_STRM::preview (WORD &val,STS &sts)
{

    if (read (val,sts))
      {
        if (!fseek (file,-2,1))
            return (YES);
        return (NO);
      }
    return (NO);
}



