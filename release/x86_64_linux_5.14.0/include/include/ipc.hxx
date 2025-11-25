//ipc.hxx -  ipc abstract class definition

#ifdef CLASS_DOC
 NAME
    IPC -   base class which supports generic Interprocess Communication
            interface based on DSP_MSG transmissions

 SYNOPSIS
            DSP_MSG     *get_write_buff  ( LWORD &size, LWORD &, STS &sts)
            DSP_MSG     *read   (STS &sts)
            VOID        write (STS & sts);
            VOID        set_read_timeout (LCOUNT seconds);
            VOID        clr_read_timeout ();
            INT         read_ready ();
            VOID        set_sid ();
            INT         sid ();
 DATA TYPES
  DSP_MSG         - LTX structure for mailbox messages (see also dsp_msg.h)

 DESCRIPTION
    IPC has three real methods for controlling timeouts by derived class read
    methods: [set|clr]_read_timeout() and read_ready(). In concert, they
    provide for preventing blocked IO situations.

    IPC has three virtual functions which must be implemented by any
    derived class: read, get_write_buff and write.

    read returns a pointer to a filled out DSP_MSG which the derived class
    fills in using the methods appropriate to the communication mode used,
    e.g., sockets, mailboxes, shared memory, etc.

    write transmits its (assumed-to-be-filled-in) DSP_MSG buffer.  It checks and
    returns status to the caller.

    Get_write_buff (LWORD &size, LWORD &req_size,STS &sts)
    Takes requested size of the buffer as a parameter (the default is 0)
    Returns pointer to the  write buffer and its size.

 METHODS
    set_read_timeout (LCOUNT sec)
    Establishes that timeout checking is enabled for read methods, and that
    the timeout duration is sec seconds. If sec is less than 0, the read
    timeout is disabled. If sec is 0, read_ready is converted to a poll.

    clr_read_timeout ()
    A convenience function which calls set_read_timeout (-1).

    read_ready(STS &sts)
    If called with timeouts enabled, read_ready waits for input activity on
    the IPC''s stream. If the stream has input, read_ready returns 1
    (i.e., TRUE).  If the timeout occurs before the stream has data to be read,
    read_ready returns 0 (i.e., FALSE). If timeouts are disabled, read_ready
    immediately returns 1 as if the stream were ready (default condition).
    If system errors occur, ready_ready sets up the STS parameter with the
    appropriate error and returns (if the STS returns) -1.

    Read (STS &sts)
    Waits for the input on the mailbox, reads a message and returns the
    pointer to the read buffer.  It returns NULL, if end of file is found,
    or no data is in the buffer. Checks apollo status and returns STS to
    the caller.

    Get_write_buff (LWORD &size, LWORD &req_size,STS &sts)
    Takes requested size of the buffer as a parameter (the default is 0)
    Returns pointer to the  write buffer and its size.

    Write (STS &sts)
    Builds the message and sends it to the mailbox. Checks apollo status and
    returns STS to the caller.

    set_sid (INT stream_id)
    Establishes the new stream ID for the IPC.

    sid ()
    Returns the current stream ID for the IPC.

 SEE ALSO
    mbx_ipc.hxx, sock_ipc.hxx

 KEYWORDS


 REVISION HISTORY
      95-11-02  jfs     Changed destructor to virtual because of presence of 
                           virtual methods. SPR 7725.
      95-03-22  jfs     Added the members and methods needed to support
                        read timeouts; moved handling of stream id up from
                        derived classes.
      94-04-02  judd    Fixed unterminated strings.
      93-04-02  jfs     Removed apollo dependencies.
      91-08-01  jfs     Created from Alla-s earlier version.

#endif // CLASS_DOC

#ifndef IPC_HXX
#define IPC_HXX


#include <stdio.h>
#include <sys/types.h>
#include <sys/time.h>
#include "include/dsp_msg.h"
#include "include/sts.hxx"

class IPC
    {
private:
    struct timeval *tout;
    INT             fd;
    fd_set          fdset;
    BOOL            dbg;
public:
    virtual DSP_MSG  *read             (STS & ) = 0;
    virtual DSP_MSG  *get_write_buff   (LWORD &size, LWORD &req_size, STS & ) = 0;
    virtual VOID      write            (STS & ) = 0;
            VOID      set_read_timeout (INT secs);
            VOID      clr_read_timeout () 
                          { set_read_timeout (-1); }
            LWORD     read_ready       (STS &sts );
            INT       sid              () 
                          { return fd; }
            VOID      set_sid          (INT newfd, STS &sts );
                     IPC (INT fid = 0);
    virtual         ~IPC ();
    };

#endif // IPC_HXX
