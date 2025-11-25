/*
 *  strm.cxx  --  default implementations for the STRM routines
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  15-Jan-91   JHP     Added read_lstr_buff() and read_str_eos()
 *  16-Jun-91   JHP     Added read_lstr() and write_lstr() methods
 *  31-May-91   JHP     Added printf() method
 */

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "include/strm.hxx"

/*-h-   BOOL STRM::readln (buffer, bufsize, sts, eof_is_err)
 *
 *      TEXT        *buffer     - buffer in which to place the line
 *      LCOUNT      bufsize     - size of buffer (in bytes)
 *      STS         &sts        - returned status
 *      BOOL        eof_is_err  - If YES, an eof encountered will return a
 *                                bad status, if NO, an eof simply returns
 *                                NO, with a good status (default is NO)
 *
 *      readln reads a line of textual input from the file into buffer.  It
 *      returns a bad status if it won't fit in the buffer.  It returns YES
 *      if there was a line to read, NO if there wasn't (eof before first
 *      character read)
 */

BOOL STRM::readln (TEXT *buffer, LCOUNT bufsize, STS &sts, BOOL eof_is_err)
{
    TEXT    *p;
    BOOL    ch_read;

    p = buffer;
    while (--bufsize >= 0)
        {
      //read next char
        ch_read = read_data (p, 1, sts);
        if (!sts.ok())
            {
            *p = '\0';
            return (NO);
            }

      //check for end of file
        if (!ch_read)
            {
            *p = '\0';
            if (p > buffer)
                return (YES);  // line terminated by eof
            else // nothing read yet
                {
                if (eof_is_err)
                    sts.error (STS_ERROR, "EOF encountered in STRM::readln()");
                return (NO);
                }
            }

      //check for end of line
        if (*p == '\n')
            {
            *p = '\0';
            return (YES);
            }

        p++;
        }

  //buffer overflow
    p--;
    *p = '\0';
    sts.error (STS_ERROR, "Overflow of line buffer in STRM::readln");
    return (NO);

}

/*-h-   VOID STRM::printf (TEXT *fmt, ...)
 *
 *      TEXT        *fmt        - printf style format string
 *
 *      printf formats its arguments with sprintf and passes them along
 *      to write.  The resulting string can be no more than 2048 characters
 *      long.
 */

VOID STRM::printf(const char *fmt, ...)
{
    TEXT    buff[2048];

    va_list args;
    va_start (args, fmt);
    vsprintf (buff, fmt, args);
    va_end (args);
    STS sts;
    write_data (buff, strlen(buff), sts);
}

/*-h-   BOOL STRM::read_lstr (buffer, sts, eof_is_err)
 *
 *      TEXT        *&buffer        - returned string (NULL terminated) allocated
 *                                    with ::new
 *      STS         &sts            - returned status
 *      BOOL        eof_is_err      - If YES, encountering eof while reading
 *                                    the length of the lstr returns a bad
 *                                    status, if NO, returns a good status and
 *                                    the result is NO.  In all cases, an eof
 *                                    encountered in the middle of the read returnsailure
 *                                    a bad status
 *
 *      read_lstr reads a string that is encoded in the strm as a word length
 *      (in bytes) followed by the characters of the string.  The string is
 *      word aligned (if necessary) with a NULL byte.  The string is NOT (except
 *      when word aligned) NULL terminated in the strm.
 *
 *      read_lstr returns YES if a string was successfully read, NO otherwise.
 *      eof returns NO but a good status unless eof_is_err is YES, in which case
 *      a bad status is returned.
 */

BOOL STRM::read_lstr (TEXT *&buffer, STS &sts, BOOL eof_is_err)
{
    WORD    len;
    TEXT    ch;

  //read the length of the string, checking for errors
    read (len, sts, eof_is_err);
    if (!sts.ok())
        return (NO);

  //allocate and read the string
    buffer = new TEXT[len + 1];
    if (len)
        {
        read_data (buffer, len, sts, YES);
        if (!sts.ok())
            return (NO);
        }
    buffer[len] = EOS;

  //if the length is odd, read an extra byte to word-align the stream
    if (len & 1)
        {
        read (ch, sts, YES);
        if (!sts.ok())
            return (NO);
        }

    return (YES);
}

/*-h-   BOOL STRM::read_lstr_buff (buffer, bufsize, sts, eof_is_err)
 *
 *      TEXT        *buffer         - buffer to receive string
 *      LCOUNT      bufsize         - size of buffer (bytes)
 *      STS         &sts            - returned status
 *      BOOL        eof_is_err      - If YES, encountering eof while reading
 *                                    the length of the lstr returns a bad
 *                                    status, if NO, returns a good status and
 *                                    the result is NO.  In all cases, an eof
 *                                    encountered in the middle of the read returnsailure
 *                                    a bad status
 *
 *      read_lstr_buff reads a string that is encoded in the strm as a word length
 *      (in bytes) followed by the characters of the string.  The string is
 *      word aligned (if necessary) with a NULL byte.  The string is NOT (except
 *      when word aligned) NULL terminated in the strm.
 *
 *      read_lstr returns YES if a string was successfully read, NO otherwise.
 *      eof returns NO but a good status unless eof_is_err is YES, in which case
 *      a bad status is returned.
 */

BOOL STRM::read_lstr_buff (TEXT *buffer, LCOUNT bufsize, STS &sts, BOOL eof_is_err)
{
    WORD    len = 0;
    TEXT    ch;

  //preview the length
    preview (len, sts);
    if (!sts.ok())
        return (NO);

  //if the string won't fit in the buffer, don't read any of it
    if (len >= bufsize)
        {
        sts.error (STS_ERROR, "String (%d chars) would overflow buffer (%d chars)",
                  len, bufsize);
        return (NO);
        }

  //read the length of the string, checking for errors
    read (len, sts, eof_is_err);
    if (!sts.ok())
        return (NO);

  //read the string
    if (len)
        {
        read_data (buffer, len, sts, YES);
        if (!sts.ok())
            return (NO);
        }
    buffer[len] = EOS;

  //if the length is odd, read an extra byte to word-align the stream
    if (len & 1)
        {
        read (ch, sts, YES);
        if (!sts.ok())
            return (NO);
        }

    return (YES);
}


/*-h-   VOID STRM::write_lstr (TEXT *buffer, STS &sts)
 *
 *      TEXT        *buffer     - string (NULL terminated) to write out
 *      STS         &sts        - returned status
 *
 *      write_lstr writes out a string as its length (in bytes) in a word,
 *      followed by the string itself.  A NULL byte is written after the string
 *      if necessary to word align the strm.
 */

VOID STRM::write_lstr (TEXT *buffer, STS &sts)
{
    WORD len;

    if (!buffer)
        return;  // Should we also set the sts to STS::ERROR?

  //write the length of the string
    len = static_cast<WORD>(strlen (buffer));
    write (len, sts);
    if (!sts.ok())
        return;

  //write the string itself
    if (len)
        {
        write_data (buffer, len, sts);
        if (!sts.ok())
            return;
        }

  //write a word-aligning byte (if len is odd)
    if (len & 1)
        write ((TEXT) 0, sts);

}
