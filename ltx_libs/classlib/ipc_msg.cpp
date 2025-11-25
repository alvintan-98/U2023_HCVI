// ipc_msg.cxx - ipc_msg object implementation
//
//          Copyright 1990, 1991, LTX Corporation, Westwood MA
//                      All rights reserved.
//
//  Revision History
//
//  02-04-05    phud    Added CAST_OK to several pointer conversions.
//  97-06-23    bobg    In close_read(): Added check for NULL rbuf.
//  97-04-29    ero     SPR 9763: Added some fields to put_msg, debug status message.
//  96-04-16    inna    SPR 8653: fixed compiler's warning message.
//  96-03-25    shm     Fixed 95q4 compiler on solaris 2.4 warning.
//                      search for "95q4 warning".
//  95-11-20    sherryl In write_data(), added checking of status on return from actual
//                          write, and changed order of statements to print debug
//                          info ONLY if actually wrote data.
//  95-11-02    jfs     Fixed sprintf compiler warnings for SPR 7725.
//  95-03-27    jfs     Added direct include of ipc.hxx while adding timeouts to
//                         the IPC class and derivatives.
//  28-Mar-94   dano    Added put_msg() and get_msg().
//  25-Aug-93   sherryl Added formatting of read buffers.
//  19-Jul-93   sherryl Added format_buffer(), fmt_w_strm to support minibug-like
//                         formatting of the write buffers in CEX send_cmd.
//  22-Jun-93   JHP     Added read_reply()
//  16-Oct-92   sherryl Added print_dbg to print to a text buffer.
//  02-Apr-92   sherryl Changed error message from read_data to return correct number of bytes read.
//  02-Apr-92   sherryl Added read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts = sts_die)
//  01-15-92    JHP     Added some debugging output
//  01-14-92    Sherryl Optimized read_data()
//  10-25-91    Sherryl Changed close_write to check that buffer not already written.
//                      Added debug variable to control output of warning when
//                          odd number of bytes is written.
//  10-08-91    Sherryl Added gobble_data,print_dbg and available methods and debug_strm member.
//                      Since the print_dbg methods use dsp_status_text() & dsp_cmd_text()
//                      to translate statuses and commands to text for printing purposes,
//                      it is now necessary to bind with util/util.a anytime you
//                      use this IPC_MSG class.  Other HI staff members were queried and
//                      this seems to be the case already.  It is possible that some
//                      test programs will need to have the makefile fixed to bind with
//                      util/util.a .
//  09-27-91    Sherryl Added constructor that takes the source as a parameter in order
//                      to fix a problem that the dspif DOES NOT set the source of
//                      messages originating from the NIC.
//  06-17-91    JHP     Removed all of the simple write and read methods (they
//                       are now inherited from strm
//                      Changed write() and read() on buffers to be named
//                       write_data() and read_data() (required by changes in
//                       STRM)
//                      Added eof_is_err argument to read_data()
//  02-06-91    Alla    Changed printf() to write formatted buffer to the ipc
//  01-31-91    Alla    Changed read() and write() to check zero and negative
//                      size buffers
//  01-23-91    jhp     Removed status error when eof is encountered in read
//                      Our definition is that eof returns false, but good
//                      status (see definition in f_strm.hxx)
//                      Also, in  write_msg (IPC, DSP_HDR), initialized
//                      hdr.len and hdr.eoc to 0 and NO respectively.  Otherwise
//                      that random values set by the user were breaking things.
//  01-10-91    jfs     Added read and write for BOOL, COUNT, LCOUNT.
//                          Removed move_bytes in favor of the AES-accepted
//                          system function memcpy.
//  11-02-90    alla    Created.
//

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>

#include "include/ipc_msg.hxx"
#include "include/cmd_text.h"
#include "include/status_text.h"
#include "include/status_msg.h"

//#ifdef ENVISION
//#include <Profiler/Region_Timer.hxx>
//#endif

// Set debug to YES for debugging, NO for not debugging
static BOOL debug = NO;

 IPC_MSG::IPC_MSG ( WORD src, STRM *debug_strm )
{
   rbuf = NULL; wbuf = NULL; rindex = NULL;
   read_ipc = NULL; write_ipc = NULL;
   source = src;
   dbg_strm = debug_strm;
   fmt_r_strm = NULL;
   fmt_w_strm = NULL;
}

 IPC_MSG::IPC_MSG ( STRM *debug_strm )
{
   rbuf = NULL; wbuf = NULL; rindex = NULL;
   read_ipc = NULL; write_ipc = NULL;
   source = 0;
   dbg_strm = debug_strm;
   fmt_r_strm = NULL;
   fmt_w_strm = NULL;
}


/*-h-   VOID IPC_MSG::read_msg (IPC *ipc, DSP_HDR &hdr, STS &sts)
 *
 *     IPC       *ipc      - ipc object(mailbox or socket)
 *     DSP_HDR   &hdr      - ipc header structure (see dsp_msg.h)
 *     STS       &sts      - STS object (see lman sts),returned status
 *
 *    Read_msg () initializes reading a message from the specified ipc object
 *    It returns the header of the msg. Waits until a message will arrive
 *    at the ipc buffer.
 */

VOID IPC_MSG::read_msg (IPC *ipc, DSP_HDR &hdr, STS &sts)
{
    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for read does not exist (IPC_MSG::read_msg)");
        return;
        }

    read_ipc = ipc;
    sts.clear ();
    rbuf  = read_ipc->read (sts);
    if (!sts.ok ())
      return;
    if (rbuf)
        {
        hdr = read_hdr = *rbuf;
        rindex     = (BYTE *)rbuf->data;
        if (debug)
            ::printf ("Read msg buffer, len = %d, eoc = %d\n", rbuf->len, rbuf->eoc);

      // If the fmt_r_strm is not NULL format the read buffer
        if ( fmt_r_strm )
            format_buffer ( fmt_r_strm, rbuf);

        }
    else      //EOF
        {
        sts.error(STS_ERROR, "Unexpected EOF encountered in IPC_MSG::read_msg");
        return;
        }

  // If there is a debug stream print the read buffer values to it.
    if ( dbg_strm )
        print_dbg ( (TEXT *) "Read ", rbuf);
 }

/*-h-   VOID IPC_MSG::read_msg (IPC *ipc,DSP_MSG *msg, STS &sts)
 *
 *     IPC       *ipc      - ipc object(mailbox or socket)
 *     DSP_MSG   &msg      - ipc msg structure (see dsp_msg.h)
 *     STS       &sts      - STS object (see lman sts),returned status
 *
 *    Read_msg () is passed the first buffer of the message as a parameter
 *    If there are further buffers,they will be read from the ipc object as necessary.
 *
 */

VOID IPC_MSG::read_msg (IPC *ipc, DSP_MSG *msg, STS &sts)
{
    if (!msg)
        {
        sts.error (STS_ERROR, "NULL message buffer passed to IPC_MSG::read_msg");
        return;
        }

    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for read does not exist (IPC_MSG::read_msg)");
        return;
        }

    read_ipc = ipc;
    rbuf     = msg;
    read_hdr = *msg;
    rindex   = (BYTE *)rbuf->data;

  // If there is a debug stream print the read buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Read ", rbuf);
}


/*-h-   BOOL IPC_MSG::read_data (VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err)
 *
 *      VOID    *buf            - pointer to the buffer to read into
 *      LCOUNT  size            - size of the buffer
 *      STS     &sts            - STS object (see lman sts),returned status
 *      BOOL    eof_is_err      - If YES, returns a bad sts if an eof is
 *                                encountered during the READ, If NO returns
 *                                a good status
 *
 *      Read_data() copies the specified number of bytes into the supplied
 *      buffer.  If the total amount of data to be read occupies multiple
 *      buffers, it will get another buffer of data from the IPC specified.It
 *      keeps track of the amount of data left to be read and the index
 *      into the read  buffer. Returns YES if everything is OK, or NO
 *      if there is an error.
 */

BOOL IPC_MSG::read_data (VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err)

{
    if (!rbuf)
    {
        sts.error(STS_ERROR, "First buffer wasn't read in IPC_MSG::read");
        return (NO);
    }

    BYTE    *end = &rbuf->data [rbuf->len];

    if (size <= 0)
    {
        sts.error(STS_ERROR, "Size of buffer <= 0 in IPC_MSG::read");
        return (NO);
    }

  // Optimize for the most prevelant case which is that there are enough bytes in
  // the buffer to satisfy the request.


  // If the number of bytes requested is less than or equal to the number of
  // bytes in the buffer, do the transfer without checking for each and every byte.
    if ( size <= ( end - rindex ) )
        {
        // Transfer the bytes.
        //use memcpy instead of for loop
        memcpy(buf, rindex, size);
        rindex += size;
        }

  // We need more bytes than are in the buffer.  This case is not optimized.
    else
    {
        BYTE    *pbuf = (BYTE *)buf;
        LCOUNT i = size;
        LCOUNT rd = 0; //read size each time

        //loop read until all done
        while ( i > 0 )
        {
            if (rindex == end) //if current buffer is all read (note it can not really >)
            {
                //need more, read more data
                if (rbuf->eoc)
                {
                    // If error, re-increment i before calculating because it was
                    // decremented above, making it look as though we read 1 more byte
                    // than was actually read
                    if (eof_is_err)
                        sts.error (STS_ERROR,
                                   "Eof encountered in %s: (%d bytes read of %d requested)",
                                   "IPC_MSG::read_data()", (size - i), size);
                    return (NO); // no -> eof
                }
                if (!read_ipc)
                {
                    sts.error(STS_ERROR, "Fatal error: read_ipc is NULL in IPC_MSG::read_data!\n");
                    return NO;
                }
                rbuf = read_ipc->read(sts);
                if (!sts.ok ())
                    return (NO);

                // If the fmt_r_strm is not NULL format the read buffer
                if ( fmt_r_strm )
                    format_buffer ( fmt_r_strm, rbuf);

                if (!rbuf)
                {
                    sts.error(STS_ERROR, "Unexpected EOF in IPC_MSG::read");
                    return (NO);
                }

                else
                {
                    rindex      = (BYTE *)rbuf->data;
                    end         = rindex + rbuf->len;
                }
            }

            rd = LTX_MIN(end - rindex, i); //caculate each loop how much data to read

            //use memcpy instead of for loop
            memcpy(pbuf, rindex, rd);
            pbuf += rd;
            rindex += rd;
            i -= rd;
        }
    }
    return (YES);
}


/*-h-   BOOL IPC_MSG::preview (WORD &, STS &sts)
 *
 *
 *      STS     &sts        - returned status
 *
 *      Preview() reads a word value into the supplied buffer.
 *      Doesn't update the read pointer.It returns TRUE if everything went
 *      ok, FALSE otherwise.
 */

BOOL IPC_MSG::preview (WORD &val, STS &sts)
{
    if (read ((void *)&val, sizeof(val),sts))
         {
          rindex -= sizeof(val);
          return (YES);
          }
     return (NO);
}

/*-h-   VOID IPC_MSG::close_read (STS &sts)
 *
 *    STS &sts - returned status
 *
 *    Close_read () terminates reading of the message. An error occurs if the message
 *    has not been completely read. Any remaining buffers are read from the mailbox.
 *
 */

VOID IPC_MSG::close_read (STS &sts)

{
    if (!rbuf)
        {
        sts.error(STS_ERROR, "IPC_MSG::close_read: NULL rbuf");
        return;
        }

    if ((rindex < &rbuf->data [rbuf->len]) || !rbuf->eoc)
        {
      // Any error codes from gobble_data will be ignore and we'll pass back our error.
        gobble_data ( sts );
        sts.error(STS_ERROR,"IPC_MSG::close_read, unused data ... gobbling");
        }
 }

/*-h-  VOID IPC_MSG::gobble_data ( STS &sts )
 *
 *    STS &sts  - returned status
 *
 *  Read and discard any data remaining in an incoming message.
 */

VOID IPC_MSG::gobble_data (STS &sts  )

{
    if (!rbuf)
    {
        sts.error(STS_ERROR, "null rbuf in IPC_MSG::gobble_data");
        return ;
    }

  // Read in the data until eoc is detected or an error occurs.
    while (!rbuf->eoc)
        {
            if (!read_ipc)
            {
                //this is most likely for direct read
                fprintf(stderr, "Fatal Error: close_read/gobble_data should not happen for direct read!\n");
                rbuf->eoc = YES; //force eoc
                return;
            }
            rbuf= read_ipc->read(sts) ;
            if (!sts.ok())
            {
                rbuf->eoc = YES ;
                return;
            }
        }

  // Set rindex to point to the end of information so it will not be used inadvertently.
    rindex = &rbuf->data [rbuf->len];
}

/*-h-   VOID IPC_MSG::get_msg (IPC *ipc, DSP_MSG &msg, STS &sts)
 *
 *     IPC       *ipc      - ipc object(mailbox or socket)
 *     DSP_MSG   &msg      - ipc header structure (see dsp_msg.h)
 *     STS       &sts      - STS object (see lman sts),returned status
 *
 *    Get_msg () reads a complete DSP_MSG.
 */

VOID IPC_MSG::get_msg (IPC *ipc, DSP_MSG &msg, STS &sts)
{
    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for read does not exist (IPC_MSG::get_msg)");
        return;
        }

    read_ipc = ipc;
    rbuf  = read_ipc->read (sts);
    if (!sts.ok ())
      return;
    if (rbuf)
        {
        msg=*rbuf;
        if (debug)
            ::printf ("Get msg buffer, len = %d, eoc = %d\n", rbuf->len, rbuf->eoc);

      // If the fmt_r_strm is not NULL format the read buffer
        if ( fmt_r_strm )
            format_buffer ( fmt_r_strm, rbuf);

        }
    else      //EOF
        {
        sts.error(STS_ERROR, "Unexpected EOF encountered in IPC_MSG::get_msg");
        return;
        }

  // If there is a debug stream print the read buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Get ", rbuf);

}

/*-h-   VOID IPC_MSG::put_msg (IPC *ipc,DSP_MSG  &msg, STS &sts)
 *
 *      IPC      *ipc      - ipc object(mailbox or socket)
 *      DSP_MSG  &msg      - ipc header structure (see dsp_msg.h)
 *      STS      sts       - STS object (see lman sts),returned status
 *
 *    Put_msg () takes a complete DSP_MSG and writes it.
 */

VOID IPC_MSG :: put_msg (IPC *ipc, DSP_MSG &msg, STS &sts)
{
    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for write does not exist (IPC_MSG::put_msg)");
        return;
        }

    LWORD req_size = 0;
    write_ipc = ipc;
    wbuf = write_ipc->get_write_buff (max_data_len,req_size,sts);
    if (!sts.ok())
       return;
    *wbuf = msg;

  // If there is a debug stream print the write buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Pass", wbuf);

  // If the fmt_w_strm is not NULL format the write buffer before sending it
    if ( fmt_w_strm )
        format_buffer ( fmt_w_strm, wbuf);

  // Send the write buffer
    write_ipc->write (sts);
    if (debug) {
        ::printf ("Wrote buffer, len = %d, eoc = %d\n", wbuf->len, wbuf->eoc);
        ::printf ("  src=%d dest=%d \n",wbuf->source, wbuf->dest);
    }
    if (!sts.ok())
      return;
}

/*-h-   VOID IPC_MSG::relay_msg (IPC *ipc,DSP_HDR  &hdr, STS &sts)
 *
 *      IPC      *ipc      - ipc object(mailbox or socket)
 *      DSP_HDR  &hdr      - ipc header structure (see dsp_msg.h)
 *      STS      sts       - STS object (see lman sts),returned status
 *
 *    relay_msg () sends out the read buf with new hdr.
 */

VOID IPC_MSG :: relay_msg (IPC *ipc, DSP_HDR &hdr, STS &sts)
{
    if (rbuf == NULL)
        return;

    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for send does not exist (IPC_MSG::relay_msg)");
        return;
        }

    LWORD req_size = 0;
    write_ipc = ipc;
    wbuf = write_ipc->get_write_buff (max_data_len,req_size,sts);
    if (!sts.ok())
        return;

    // relay the message.
    *wbuf = *rbuf;

    wbuf->source =   hdr.source;
    wbuf->dest   =   hdr.dest;
    wbuf->cmd    =   hdr.cmd;
    wbuf->head   =   hdr.head;
    wbuf->status =   hdr.status;
    wbuf->eoc    =   hdr.eoc;
    //    wbuf->len    =   0;

    // If there is a debug stream print the write buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Pass", wbuf);

    // If the fmt_w_strm is not NULL format the write buffer before sending it
    if ( fmt_w_strm )
        format_buffer ( fmt_w_strm, wbuf);

    // Send the write buffer
    write_ipc->write (sts);
    if (debug) {
        ::printf ("Wrote buffer, len = %d, eoc = %d\n", wbuf->len, wbuf->eoc);
        ::printf ("  src=%d dest=%d \n",wbuf->source, wbuf->dest);
    }
    if (!sts.ok())
      return;
}

/*-h-   VOID IPC_MSG::write_msg (IPC *ipc,WORD dest,WORD cmd, WORD head,
 *                                   LWORD status, STS &sts)
 *
 *     IPC    *ipc      - ipc object(mailbox or socket)
 *     WORD   dest      - destination of the command -- filled in by the sender on
 *                        each command.
 *     WORD   cmd       - command to execute
 *     WORD   head      - head of the command
 *     LWORD  status    - reply status returned with all replies
 *     STS    &sts       - STS object (see lman sts),returned status
 *
 *    Write_msg () initiates a write of the specified cmd to the specified dest with the
 *    specified head and status.
 *
 *
 */

VOID IPC_MSG::write_msg (IPC *ipc,WORD dest,WORD cmd, WORD head,
                                  LWORD status, STS &sts)
{
    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for write does not exist (IPC_MSG::write_msg)");
        return;
        }

    LWORD req_size = 0;
    write_ipc = ipc;
    wbuf = write_ipc->get_write_buff (max_data_len, req_size, sts);
    if (!sts.ok())
      return;
    wbuf->source =   source;
    wbuf->dest   =   dest;
    wbuf->cmd    =   cmd;
    wbuf->head   =   head;
    wbuf->status =   status;
    wbuf->eoc    =   NO;
    wbuf->len    =   0;

  // If there is a debug stream print the write buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Write", wbuf);

}

/*-h-   VOID IPC_MSG::write_msg (IPC *ipc,DSP_HDR  &hdr, STS &sts)
 *
 *      IPC      *ipc      - ipc object(mailbox or socket)
 *      DSP_HDR  &hdr      - ipc header structure (see dsp_msg.h)
 *      STS      sts       - STS object (see lman sts),returned status
 *
 *    Write_msg () initiates a write of the specified hdr
 */

VOID IPC_MSG :: write_msg (IPC *ipc, DSP_HDR &hdr, STS &sts)
{
    DSP_HDR *whdr;

    if (!ipc)
        {
        sts.error(STS_ERROR, "Socket connection for write does not exist (IPC_MSG::write_msg)");
        return;
        }

    LWORD req_size = 0;
    write_ipc = ipc;
    wbuf = write_ipc->get_write_buff (max_data_len,req_size,sts);
    if (!sts.ok())
       return;
    whdr = wbuf;
    *whdr = hdr ;
    whdr->len = 0;
    whdr->eoc = NO;

  // If there is a debug stream print the write buffer values to it.
    if ( dbg_strm )
        print_dbg ((TEXT *) "Write", wbuf);
}

/*-h- VOID IPC_MSG::write_data (const VOID *buf, LCOUNT size, STS &sts)
 *
 *      VOID   *buf  - pointer to the buffer to write to
 *      LCOUNT size  - size of the buffer
 *      STS    &sts  - returned status
 *
 *      Write_data() adds the data pointed to by buf  into the current wbuf.  If
 *      the current wbuf is filled up, it is sent and another one started.
 */

VOID IPC_MSG::write_data (const VOID *buf, LCOUNT size, STS &sts)

{
    FAST BYTE   *dst;
    LCOUNT      move;
    BYTE        *pbuf = (BYTE *)buf;
    LCOUNT      buf_cnt = 0;

    if (size == 0)
        return;

    if (size < 0)
        {
        sts.error(STS_ERROR, "Size of buffer <= 0 in IPC_MSG::write");
        return;
        }

  // If size is odd and DEBUG is requested, print a warning
    if ( debug && ( size & 1 ) )
        {
        ::printf ("*** Warning IPC_MSG::write_data called with odd size: %ld\n",
                  size);
        }

    dst = &wbuf->data [wbuf->len];
    while (size)
        {
        if (wbuf->len >= max_data_len)
            {
            write_ipc->write (sts);
            if ( !sts.ok())
                return;

          // If the fmt_w_strm is not NULL format the write buffer now that it has
          // been sent
            if ( fmt_w_strm )
                format_buffer ( fmt_w_strm, wbuf);

            if (debug)
                ::printf ("Wrote buffer[%ld], len = %d, eoc = %d\n",
                          buf_cnt, wbuf->len, wbuf->eoc);
            buf_cnt++;

            wbuf->len    = 0;
            wbuf->cmd    = DSP_DATA;
            dst          = wbuf->data;

            }

        move = ((wbuf->len + size) > (int)max_data_len) ?
               (max_data_len - wbuf->len) : size;
        memcpy (dst, pbuf, (INT)move);

        dst                 += move;
        pbuf                += move;

        wbuf->len = (WORD) (wbuf->len + move);

        // The construct below makes GCC 4.3 and higher bark on
        // conversion which could alter the value
        //wbuf->len           += WORD(move);
        size                -= move;
        }
}


/*-h- VOID IPC_MSG::close_write (STS &sts)
 *
 *      STS &sts  - returned status
 *
 *    Close_write () terminates writing of the message. It flushes the last buffer
 *
 *
 */

VOID IPC_MSG::close_write (STS &sts)
    {
    // if close_write has been called already for this buffer ( eoc is already YES )
    // just return

    //#ifdef ENVISION
    //    Region_Timer rt( "IPC_MSG::close_write",
    //               __FILE__, __LINE__, 0 );
    //#endif
    if ( wbuf->eoc == YES )
        return;

    wbuf->eoc = YES;

  // If the fmt_w_strm is not NULL format the write buffer before sending it
    if ( fmt_w_strm )
        format_buffer ( fmt_w_strm, wbuf);

    // Send the write buffer
    if (!write_ipc)
    {
        fprintf(stderr, "Fatal error: IPC_MSG::write_ipc should not be NULL for close_write, or the\n"
                "IPC_MSG::close_write function should not be called for same-process direct write (when\n"
                "the write_ipc is intentionally set to be NULL.\n");
        sts.error(STS_ERROR, "Fatal error: in function IPC_MSG::close_write (%s: %d), this should not happen\n",
                  __FILE__, __LINE__);
        return;
    }

    write_ipc->write (sts);
    if (debug)
        ::printf ("Wrote last buffer, len = %d, eoc = %d\n", wbuf->len, wbuf->eoc);
    if (!sts.ok())
      return;
  }

/*-h-  VOID IPC_MSG::print_dbg ( TEXT *txt, DSP_MSG *buf )
 *
 *      TEXT *txt       - any text to preceed the buffer variables
 *      DSP_MSG *buf    - buffer who's variables contain info to print
 *
 *  This routine will print the given txt followed by the contents of the given
 *  buffer.   It is internal to the IPC_MSG class an its use is determined by
 *  the constructor.  If dbg_strm was assigned this routine is called.
 *  Use the other print_dbg routine for calls external to the IPC_MSG class.
 *
 *  NOTE:  when called from write_msg the value of len printed will be 0 because the call to
 *  write_msg that calls this routine has not set it to the length.  That is done
 *  in the subsequent write commands.
 */

VOID IPC_MSG::print_dbg ( TEXT *txt, DSP_MSG *buf )

{
  // If the stream or buffer have not been defined, just return
    if ( !dbg_strm || !buf )
        return;

  // Output the buffer information.
    dbg_strm->printf ((TEXT *) "%s buffer:   [src %d, dst %d, cmd %s, head 0x%x, sts %s, len %d, eoc %s]\n",
            txt, buf->source, buf->dest, dsp_cmd_text (buf->cmd), buf->head,
            dsp_status_text (buf->status), buf->len, (buf->eoc) ? "EOC" : "CONT");

    return;
}


/*-h-  VOID IPC_MSG::format_buffer ( STRM *strm, DSP_MSG *buf )
 *
 *      STRM *strm  - stream to format buffer to
 *
 *  Formats the given buffer to the given stream.  This is equivalent to
 *  the format from util/dsp_msg_subs/dump_dsp_cmd().
 */
VOID IPC_MSG::format_buffer ( STRM *strm, DSP_MSG *buf )
{
    strm->printf ((TEXT *) "source      = %d\n", buf->source);
    strm->printf ((TEXT *) "destination = %d\n", buf->dest);
    strm->printf ((TEXT *) "command     = %s\n", dsp_cmd_text (buf->cmd));
    strm->printf ((TEXT *) "head(s)     = 0x%x\n", buf->head);
    strm->printf ((TEXT *) "status      = %s\n", dsp_status_text (buf->status));
    strm->printf ((TEXT *) "len         = %d\n", buf->len);
    strm->printf ((TEXT *) "eoc         = %d\n", buf->eoc);

    WORD *data_ptr = (WORD *)buf->data;
    WORD len = buf->len;

    if (len > 0)
        strm->printf ((TEXT *) "data:\n");

    //95q4 warning: declare i outside the for statement. i is not used only inside
    // for loop.
    LCOUNT i;
    for (i = 0; i < len/2; i++, data_ptr++)
        {
        if ((i % 8) == 0)
            strm->printf ((TEXT *) "\n %04x - ", i * sizeof (WORD));

        strm->printf ((TEXT *) "%04x ", *data_ptr);
        }

    if (len & 1)
        {
        if ((i % 8) == 0)
            strm->printf ((TEXT *) "\n %04x - ", i * sizeof (WORD));

        BYTE *byte_ptr = (BYTE *) data_ptr;
        strm->printf ((TEXT *) "%02x", *byte_ptr);
        }

    if (len > 0)
       strm->printf ((TEXT *) "\n");
  }


//read in a reply message.
//This function was defined inline, but it's prohibited by WS6.2 (too big to be inline)
VOID IPC_MSG::read_reply_msg (LWORD &status, STS &sts)
    {
    DSP_HDR     hdr;
    memset(&hdr, 0, sizeof(DSP_HDR));
    read_msg (write_ipc, hdr, sts);
    status = hdr.status;
    }

/*-h-  VOID IPC_MSG::read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts)
 *
 *      WORD expected_reply - The reply that is expected.
 *      LWORD &status       - Set to the reply status, if the reply was the expected.
 *      STS &sts            - Set to STS_BAD_REPLY if the reply is not as expected.
 *
 *      Reads a reply from the ipc used for the last write_msg.  Returns the
 *      status of the reply in status.  If the actual reply does not match the
 *      expected reply sts is set to STS_BAD_REPLY and any data is gobbled.
 *      If there is data with the reply sts is set to STS_EXCESS_DATA and the
 *      data is gobbled.
 */
VOID IPC_MSG::read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts)

{
  // Use a local status so we won't clobber the passed in status if the gobble
  // encounters an error as well.  It is more important to let the caller know
  // that the reply was not as expected.
    STS local_sts;

    DSP_HDR     hdr;

  // Read the message, if no luck return right here.
    read_msg (write_ipc, hdr, sts);
    if ( !sts.ok() )
        return;

  // Make sure everything is kosher.
    if ( hdr.cmd != expected_reply )
        {
        sts.error ( STS_BAD_REPLY,
                    "Unexpected reply in IPC_MSG::read_reply_msg. Expected: %s, Actual: %s",
                    dsp_cmd_text (expected_reply), dsp_cmd_text (hdr.cmd) );
        gobble_data ( local_sts );
        }
    else if ( hdr.len )
        {
        sts.error ( STS_EXCESS_DATA, "Excess data in reply in IPC_MSG::read_reply_msg.  Gobbling...");
        gobble_data ( local_sts );
        }
    else
        {
        status = hdr.status;
        }
}

/*-h-  VOID IPC_MSG::read_reply (WORD expected_reply, STS &sts)
 *
 *      WORD    expected_reply      - The reply that is expected.
 *      STS     &sts                - returned status
 *
 *      Reads a reply from the ipc used for the last write_msg.  Checks to
 *      insure that the reply is the one expected and that its status is
 *      ok.  Returns a bad status if either of these is not true.  If there
 *      is an error, any data is goblled, otherwise the data (if any) is
 *      left for the caller to handle
 */
VOID IPC_MSG::read_reply (WORD expected_reply, STS &sts)

{
  // Use a local status so we won't clobber the passed in status if the gobble
  // encounters an error as well.  It is more important to let the caller know
  // that the reply was not as expected.
    STS local_sts;

    DSP_HDR     hdr;

  //Read the message, if no luck return right here.
    read_msg (write_ipc, hdr, sts);
    if (!sts.ok())
        return;

  //Make sure everything is kosher.
    if (hdr.cmd != expected_reply)
        {
        sts.error ( STS_BAD_REPLY,
                    "Unexpected reply in IPC_MSG::read_reply. Expected: %s, Actual: %s",
                    dsp_cmd_text (expected_reply), dsp_cmd_text (hdr.cmd) );
        gobble_data (local_sts);
        }
    else if (hdr.status)
        {
        sts.error (hdr.status, "%s returned a bad status: %s",
                   dsp_cmd_text (hdr.cmd), dsp_status_msg (hdr.status));
        gobble_data (local_sts);
        }
}

/*-h-  WORD IPC_MSG::read_reply_cmd (WORD expected_reply, STS &sts)
 *
 *      WORD    expected_reply      - The reply that is expected.
 *      STS     &sts                - returned status
 *
 *      Reads a reply from the ipc used for the last write_msg.  Checks to
 *      insure that the reply is the one expected and that its status is
 *      ok.  Returns a bad status if either of these is not true.  If there
 *      is an error, any data is goblled, otherwise the data (if any) is
 *      left for the caller to handle.  This is identical to the procedure above
 *      except that the command is returned.  This is used to filter extra error
 *      messages that may clog the socket.
 */
WORD IPC_MSG::read_reply_cmd (WORD expected_reply, STS &sts)

    {
    // Use a local status so we won't clobber the passed in status if the gobble
    // encounters an error as well.  It is more important to let the caller know
    // that the reply was not as expected.
    STS local_sts;

    DSP_HDR     hdr;

    //Read the message, if no luck return right here.
    read_msg (write_ipc, hdr, sts);
    if (!sts.ok())
        return (0);

    //Make sure everything is kosher.
    if (hdr.cmd != expected_reply)
        {
        sts.error ( STS_BAD_REPLY,
                    "Unexpected reply in IPC_MSG::read_reply_cmd. Expected: %s, Actual: %s",
                    dsp_cmd_text (expected_reply), dsp_cmd_text (hdr.cmd) );
        gobble_data (local_sts);
        }
    else if (hdr.status)
        {
        sts.error (hdr.status, "%s returned a bad status: %s",
                   dsp_cmd_text (hdr.cmd), dsp_status_msg (hdr.status));
        gobble_data (local_sts);
        }
    return (hdr.cmd);
    }

