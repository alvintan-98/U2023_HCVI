#ifdef CLASS_DOC

NAME
    IPC_MSG - interprocess communication messages

BASE CLASS
    STRM

SYNOPSIS
            IPC_MSG ( WORD src = 0, STRM *debug_strm = NULL )
            IPC_MSG ( STRM *debug_strm = NULL )
            VOID        read_msg (IPC *ipc, WORD &src, WORD &cmd, LWORD &status, STS &sts )
            VOID        read_msg (IPC *ipc, DSP_HDR &hdr, STS &sts )
            VOID        read_msg (IPC *ipc, DSP_MSG *msg, STS &sts )
            BOOL        read_data (VOID *buf, LCOUNT size, STS &sts,
                                   BOOL eof_is_err = NO)
            VOID        close_read (STS &sts )
            VOID        get_msg (IPC *ipc, DSP_MSG &msg, STS &sts)
            VOID        put_msg (IPC *ipc, DSP_MSG &msg, STS &sts)
            VOID        write_msg (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts )
            VOID        write_msg (IPC *ipc, DSP_HDR &hdr, STS &sts )
            VOID        write_cmd (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts )
            VOID        write_data (const VOID *buf, LCOUNT size, STS &sts )
            VOID        close_write (STS &sts )
            BOOL        preview (WORD &val, STS &sts )
            BOOL        preview (LWORD &val, STS &sts )
            VOID        read_reply_msg (LWORD &status, STS &sts )
            VOID        read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts )
            VOID        read_reply (WORD expected_reply, STS &sts )
            WORD        read_reply_cmd (WORD expected_reply, STS &sts )
            VOID        reply (LWORD status, STS &sts )
            VOID        save_reply ( void )
            VOID        restore_reply (void )
            VOID        reply_nodata (LWORD status, STS &sts )
            VOID        write_cmd (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts )
            DSP_HDR    *rhdr ()
            DSP_HDR    *whdr ()
            VOID        gobble_data (STS &sts  )
            VOID        print_dbg (  STRM *out_strm, TEXT *user_msg, TEXT r_w_buff
            VOID        print_dbg (  TEXT *out_text, TEXT *user_msg, TEXT r_w_buff
            VOID        format_write ( STRM *out_strm )
            LCOUNT      available ( STS &sts  )
            IPC        *rd_ipc  ()
            IPC        *wrt_ipc ()
DATA_TYPES
    IPC     - Interprocess communication class based upon mailboxes and
              BSD4.3 sockets.It assumes that all the traffic on the sockets and
              mailboxes is in the form of DSP_MSG structures.

    DSP_MSG - LTX structure for messages (see also dsp_msg.h)

    DSP_HDR - LTX structure for message header (see also dsp_msg.h)

    IPC_MSG_P_LIST is a list of pointers to IPC_MSGs.

DESCRIPTION

    IPC_MSG class provides objects which can be used by data processing modules
    to get data from.
    It is derived from STRM class and each message is treated as a separate file.
    All the messages are sent as a header (route information) and actual data.
    If there is too much data to fit in one data block, then subsequent
    data commands are sent with the extra data.   Each message contains the
    complete header whether it is command or data.

    NOTE:   The print_dbg methods use  dsp_status_text() & dsp_cmd_text()
            to translate statuses and commands to text for printing purposes.
            That means that it is necessary to bind with util/util.a anytime you
            use this IPC_MSG class.  Other HI staff members were queried and
            this seems to be the case already.  It is possible that some
            test programs will need to have the makefile fixed to bind with
            util/util.a .

METHODS

   IPC_MSG ( STRM *debug_strm = NULL )
   IPC_MSG ( WORD src, STRM *debug_strm = NULL )

        Creates IPC_MSG object. It initializes all the data members to default
        values.  The first version optionally sets the debug stream.  If the
        debug stream is NOT NULL, a formatted message will be printed to that
        stream describing the first buffer of each read and write.
        If the source is specified it is set and used as described in the NOTE below.
        NOTE:
        The dspif sets the source for messages originating in the network only.
        In some cases we need to set the source for messages originating in the NIC.
        If src is specified this constructor will ensure that the source will be
        set for those messages written with the 'write_msg' that takes separate
        variables as parameters. The source is NOT set in the 'write_msg' that
        takes a DSP_HDR as a parameter since the source is take from that DSP_HDR.

   VOID read_msg (IPC *ipc,WORD &src,WORD &cmd,LWORD &status, STS & )
   VOID read_msg (IPC *ipc,DSP_HDR &hdr, STS & )

        The read_msg () routines initialize reading a message from the specified
        ipc. They will wait indefinitely for a message to arrive. They return
        the routing information for the message. One returns the information in
        individual variables,the other in the DSP_HDR structure.

   VOID read_msg (IPC *ipc,DSP_MSG *msg, STS & )

        It is passed the first buffer of the message as a parameter instead of
        reading it from the IPC object. If there are further buffers,they will be
        read when necessary.

   BOOL read_data (VOID *buf, LCOUNT size,STS & , BOOL eof_is_err = NO)

        The read () routines read the specified data from the message.
        Return YES if the routine worked correctly, NO if there is an error.
        If end of file is encountered,they return NO and a good sts.

   VOID close_read(STS &sts)

        Terminates reading of the message. An error occurs if the message
        has not been completely read. Any remaining buffers in the message are read from
        the IPC object.

   VOID read_all (VOID *buf, LCOUNT size, STS &sts )

        Reads size bytes into buf and closes the message.  If there are not
        exactly size bytes remaining in the message, returns an error

   VOID get_msg (IPC *ipc, DSP_MSG &msg, STS &sts)

        Get_msg () reads a complete DSP_MSG.

   VOID IPC_MSG::put_msg (IPC *ipc, DSP_MSG &msg, STS &sts)

        Put_msg() takes a complete DSP_MSG and writes it.

   VOID write_msg (IPC *ipc,WORD dest,WORD cmd,WORD head,LWORD status, STS &sts)
   VOID write_msg (IPC *ipc,DSP_HDR  &hdr, STS &sts)

        The write_msg () routines  initialize writing a message to the specified ipc.
        Data can be written to the message with write_data ().

   VOID write_cmd (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts )

        Sends the specified command with no data. [NOTE: If write data is used
        following a write_cmd (rather than write_msg) then the data will not be
        sent and no error message is given.]

   VOID write_data (const VOID *buf, LCOUNT size, STS &sts)

        Write_data() adds the specified data into the current write buffer of the ipc.
        If  the current write buffer is filled up,it is sent and another one started.

   VOID close_write (STS &sts)

        Terminates writing of the message. It flushes the last buffer.

   BOOL preview (WORD &, STS &sts)

        Reads  word value into the supplied buffer. It does not update the read
        pointer.

   BOOL preview (LWORD &, STS &sts)

        Reads  lword value into the supplied buffer. It does not update the read
        pointer.


    VOID read_reply_msg (LWORD &status, STS &sts )

        Reads a reply from the ipc used for the last write_msg.  Returns the
        status of the reply in status.  Do checking is done.  If you need to
        check that the reply is as expected use the other read_reply_msg method.

    VOID read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts )

        Reads a reply from the ipc used for the last write_msg.  Returns the
        status of the reply in status.  If the actual reply does not match the
        expected reply sts is set to STS_BAD_REPLY and any data is gobbled.
        If there is data with the reply sts is set to STS_EXCESS_DATA and the
        data is gobbled.

    VOID read_reply (WORD expected_reply, STS &sts )

        Reads a reply from the ipc used for the last write_msg.  If the reply does
        not match expected_reply or the status of the reply is bad returns a bad
        status.  The routine does not check for any particular amount of data in
        the message.  Use read_reply_msg() if you wish to insure that no data is
        sent with the reply

    WORD read_reply_cmd (WORD expected_reply, STS &sts )

        Reads a reply from the ipc used for the last write_msg.  If the reply does
        not match expected_reply or the status of the reply is bad returns a bad
        status.  The routine does not check for any particular amount of data in
        the message. The routine differs from the one above in that it returns the
        command reply read. Use read_reply_msg() if you wish to insure that no data is
        sent with the reply

    VOID reply (LWORD status, STS &sts )

        Sets up a message that sends a reply to the most recently read message
        (it uses the ipc and command from the last read).  Use writes to
        continue the message and close_write() to terminate the message

    VOID save_reply and restore_reply

        Saves and restores the write buffer to allow single level
        recursion.  This allows tc fucntions to be evaluated in
        expressions.

    VOID reply_nodata (LWORD status, STS &sts )

        Sends a reply with no data to the most recently read message.

    DSP_HDR *rhdr ()

        Returns a pointer to the current read header.  Use this to access the
        command, source, destination, etc.

    DSP_HDR *whdr ()

        Returns a pointer to the current write header.  Use this to access the
        command, source, destination, etc.

    VOID gobble_data ( STS &sts  )

        Reads and discards any data remaining in the message.

    VOID print_dbg (  STRM *out_strm, TEXT *user_msg, TEXT r_w_buff )
    VOID print_dbg (  TEXT *out_text, TEXT *user_msg, TEXT r_w_buff )

        This routine will print the given txt followed by the contents of the specified
        buffer to the given stream or text buffer.  The buffer is specified by 'r' for
        read and 'w' for write. If the type is not 'r' or 'w' an error message is
        printed to the given stream, no error code is returned.

        This routine would be useful for debugging purposes when control
        is desired OUTSIDE of the IPC_MSG class.  The other print_dbg is internal to the
        IPC_MSG class.  See above.

    VOID format_read  ( STRM *out_strm )
    VOID format_write ( STRM *out_strm )

        Set the stream to format the read/write buffer to before it is sent.  If out_strm
        is NULL the buffer is not formatted.  One use for this is in the CEX program
        to format the buffers being received/sent by send_cmd.  By default the constructor
        sets the value to NULL so buffers will not be formatted.

    LCOUNT available ( STS &sts  )

        Returns the number of bytes of data left in the read buffer.
        If the data spans multiple buffers ( that is we are not at EOC ) then the
        number of bytes returned is the number remaining in the current buffer.
        There is no way to really calculate how many bytes may be in subsequent
        buffers before the EOC.

    IPC *rd_ipc  ()

        Returns a pointer to the ipc for reading.

    IPC *wrt_ipc ()

        Returns a pointer to the ipc for writing.

SEE ALSO
    man mbx
    lman strm

KEYWORDS
    ipc_msg     - interprocess communication mailbox socket stream strm

REVISION HISTORY
    02-07-22    ming    Made read_hdr protected. -- ALIGNMENT project
    01-05-01    yux     Added preview for a LWORD
    00-04-04    wbm     Added save and restore reply
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    28-Mar-94   dano    Added put_msg() and get_msg().  Fixed typos in write_msg() and write_data()
                        descriptions.
    04-Feb-94   judd    Fixed unterminated strings.
    25-Aug-93   sherryl Added format_read() and fmt_r_strm to support minibug-like
                            formatting of the read buffers in CEX send_cmd.
    19-Jul-93   sherryl Added format_buffer(), format_write() and fmt_w_strm to support
                             minibug-like formatting of the write buffers in CEX send_cmd.
    22-Jun-93   JHP     Added read_reply()
    16-Oct-92   sherryl Added print_dbg to print to a text buffer.
    04-02-92    sherryl Added read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts )
    02-25-92    sherryl Documented rhdr(), whdr(), rd_ipc(), wrt_ipc and IPC_MSG_P_LIST.
    01-27-92    JHP     Added ipc_msg.read_all to read number of bytes & close message
    10-08-91    sherryl Added gobble_data, print_dbg and available methods and debug_strm member.
    09-27-91    sherryl Added constructor that takes the source as a parameter in order
                        to fix a problem that the dspif DOES NOT set the source of
                        messages originating from the NIC.
    09-17-91    JHP     Added reply, read_reply_msg, reply_nodata, write_cmd and hdr
    06-16-91    JHP     Reformatted comments
                        Removed all of the simple read() and write() methods
                         since they can be inherited from STRM
                        Added reply() method
                        Changed name of read() and write() to read_data() and
                         write_data().  read() and write() are inherited from
                         STRM
                        Added write_cmd() method
    01-25-91    Alla    Corrected according to Jeff-s comments
    01-10-91    jfs     Added new functions to read and write BOOL, COUNT,
                         and LCOUNT
    12-03-90    Alla    Added preview()
    11-15-90    Alla    Created

NOTES

    06-16-91    JHP     Preview has a bug that should be fixed.  it will fail
                        it you try to preview at the end of a buffer.

#endif // CLASS_DOC


#ifndef IPC_MSGXX
#define IPC_MSGXX

#include <stdio.h>
#include <malloc.h>

#include "include/list.hxx"
#include "include/ipc.hxx"

class IPC_MSG : public STRM
    {
    DSP_MSG *rbuf;              // current read buffer
    DSP_MSG *wbuf ;             // current write buffer
    DSP_MSG *savebuf;           // current save buffer
    BYTE    *rindex;            // index into the current buffer
    IPC     *read_ipc;          // ipc for reading
    IPC     *write_ipc;         // ipc for writing
    LWORD   max_data_len;       // size of the write buffer (bytes)
    WORD    source;             // Source of the message, set in constructor.
    STRM   *dbg_strm;           // If not NULL print debug messages to this strm.
    STRM   *fmt_r_strm;         // If not NULL read buffers will be formatted to this strm
    STRM   *fmt_w_strm;         // If not NULL write buffers will be formatted to this strm

  // Internal routines
    VOID        print_dbg ( TEXT *, DSP_MSG *);
    VOID        format_buffer ( STRM *strm, DSP_MSG *buf );

protected:
    DSP_MSG read_hdr;           // hdr from last message read

public:
    IPC_MSG ( WORD src, STRM *debug_strm = NULL );
    IPC_MSG ( STRM *debug_strm = NULL );
    VOID        read_msg (IPC *ipc, DSP_HDR &hdr, STS &sts );
    VOID        read_msg (IPC *ipc, DSP_MSG *msg, STS &sts );
    virtual BOOL        read_data (VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err = NO);
    virtual BOOL        read_data (VOID *buf, LCOUNT size)
        {
        STS sts(STS_DIE);
        return read_data(buf, size, sts);
        }
    VOID        close_read (STS &sts);
    VOID        close_read ( )
        {
        STS sts(STS_DIE);
        close_read(sts);
        }
    VOID        read_all (VOID *buff, LCOUNT size, STS &sts )
                    {
                    read_data (buff, size, sts, YES);
                    if (sts.ok())
                        close_read (sts);
                    }
    virtual VOID        get_msg (IPC *ipc, DSP_MSG &msg, STS &sts);
    virtual VOID        put_msg (IPC *ipc, DSP_MSG &msg, STS &sts);
    VOID        relay_msg (IPC *ipc, DSP_HDR &hdr, STS &sts);
    virtual VOID        write_msg (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status, STS &sts);
    virtual VOID        write_msg (IPC *ipc, WORD dest, WORD cmd, WORD head, LWORD status)
        {
        STS sts(STS_DIE);
        write_msg(ipc, dest, cmd, head, status, sts);
        }
    virtual VOID        write_msg (IPC *ipc, DSP_HDR &hdr, STS &sts);
    virtual VOID        write_msg (IPC *ipc, DSP_HDR &hdr)
        {
        STS sts(STS_DIE);
        write_msg(ipc, hdr, sts);
        }
    virtual VOID        write_cmd (IPC *ipc, WORD dest, WORD i_cmd, WORD i_head, LWORD status, STS &sts )
                    {
                    write_msg (ipc, dest, i_cmd, i_head, status, sts);
                    if (sts.ok())
                        close_write (sts);
                    }
    virtual VOID        write_data (const VOID *buf, LCOUNT size, STS &sts);
    virtual VOID        write_data (const VOID *buf, LCOUNT size)
        {
        STS sts(STS_DIE);
        write_data(buf, size, sts);
        }
    virtual VOID        close_write (STS &sts);
    virtual VOID        close_write()
        {
        STS sts(STS_DIE);
        close_write(sts);
        }
    BOOL        preview (WORD &val, STS &sts );
    BOOL preview (WORD &wd)
        {
        STS sts(STS_DIE);
        return preview(wd, sts);
        }
    VOID        read_reply_msg (LWORD &status, STS &sts);
    VOID        read_reply_msg (LWORD &status)
        {
        STS sts(STS_DIE);
        read_reply_msg(status, sts);
        }
    VOID        read_reply_msg ( WORD expected_reply, LWORD &status, STS &sts);
    VOID        read_reply_msg ( WORD expected_reply, LWORD &status)
        {
        STS sts(STS_DIE);
        read_reply_msg(expected_reply, status, sts);
        }
    VOID        read_reply (WORD expected_reply, STS &sts);
    VOID        read_reply (WORD expected_reply)
        {
        STS sts(STS_DIE);
        read_reply(expected_reply, sts);
        }

    WORD        read_reply_cmd (WORD expected_reply, STS &sts);
    WORD        read_reply_cmd (WORD expected_reply)
        {
        STS sts(STS_DIE);
        return read_reply_cmd(expected_reply, sts);
        }


    VOID        reply (LWORD status, STS &sts )
                    {
                    write_msg (read_ipc, read_hdr.source, (WORD) (read_hdr.cmd + 1),
                               read_hdr.head, status, sts);
                    }

    VOID        save_reply ( VOID )
                    {
                    INT  msg_len = sizeof(DSP_MSG) - sizeof(wbuf->data)
                        + wbuf->len +1;

                    savebuf = (DSP_MSG *) malloc ( msg_len );
                    memcpy ( (char *) savebuf, (char *) wbuf, msg_len );
                    }

    VOID        restore_reply ( VOID )
                    {
                    INT  msg_len = sizeof(DSP_MSG) - sizeof(savebuf->data)
                        + savebuf->len +1;

                    memcpy ((void *) wbuf, (void *) savebuf, msg_len );
                    free ((void *) savebuf);
                    }

    VOID        reply_nodata (LWORD status, STS &sts )
                    {
                    write_msg (read_ipc, read_hdr.source, (WORD) (read_hdr.cmd + 1), read_hdr.head,
                               status, sts);
                    if (sts.ok())
                        close_write (sts);
                    }
    DSP_HDR     *rhdr ()
                    { return (DSP_HDR *)rbuf; }
    DSP_HDR     *whdr ()
                    { return (DSP_HDR *)wbuf; }
    VOID        gobble_data (STS &sts  );
    VOID        format_read  ( STRM *out_strm ) { fmt_r_strm = out_strm; }
    VOID        format_write ( STRM *out_strm ) { fmt_w_strm = out_strm; }
    IPC        *rd_ipc () { return read_ipc; }
    IPC        *wrt_ipc () { return write_ipc; }
} ;

DEFINE_LIST ( IPC_MSG*, IPC_MSG_P_LIST, NULL );

#endif
