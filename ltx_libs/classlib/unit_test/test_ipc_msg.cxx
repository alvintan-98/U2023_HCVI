// Revision History
//
//  99-12-01    jhj     LTXun07690: Upgrade to handle Unix or internet sockets.
//  95-03-29    jfs     Made portable to SUN or Apollo.
//  95-03-23    jfs     Added testing for timeouts for new ipc base class.
//  08-27-93    Sherryl Added test for formating read and write buffers.
//  07-15-93    JHP     Added support for the debuggable heap.
//  11-15-91    JHP     Added support for sockets and cleaned up a number of the tests
//  10-08-91    Sherryl Added global variable verbose.  Added tests for gobble_data,
//                      available and print_dbg.
//  ??-??-??    ???     original coding
//
//    test_ipc_msg.cxx  --  test ipc_msg class
//
// This program tests the ipc_msg class.  A child is forked that becomes the mailbox
// client and the parent is the server.  The server sends messages to the child.  In most
// cases the child simply sends that message right back to the server.  At that point
// the server checks whichever aspect of ipc_msg that is being tested.
//
//    The following tests are performed:
//
//        o test every type of STRM read and write
//        o test every variant of read_msg() and write_msg()
//        o test with sockets - not implemented
//        o test zero length messages
//        o test contents of DSP_HDRs
//        o test sending messages from client to server, rather than just
//          server to client
//        o test single reads that cover multiple buffers
//        o test reads that get some data, but not all of the data they want
//          (ie that encounter eof before completing)
//        o test negative lengths, zero sizes
//        o test reads that cross buffer boundaries
//        o test a mixture of types in a single message
//        o test the gobble data method
//        o test the print_dbg facility
//        o test the available method
//        o test formating read and write buffers
//        o test setting timeouts on an IPC and both failing and succeeding
//          to receive within timeout spec
//          *** NOT IMPLEMENTED IN MBX_IPCs

#include <util/ltx_trans_path.h>
#include <sys/socket.h>
#include <sys/utsname.h>

#include "include/ltx_std.h"
#include "include/ipc.hxx"
#include "include/ipc_msg.hxx"
#include "include/f_strm.hxx"
#include "include/sock_ipc.hxx"
#include "include/test_strm.hxx"
#include "include/test.hxx"
#include "include/timer.hxx"
#include "include/waiter.hxx"

// forward declarations from test_strm.cxx
extern VOID        check_sts (STS &sts, STS_CODE code, TEXT *msg);
extern VOID        action (STS_CODE, TEXT *);
extern VOID        error (TEXT *fmt, ...);
extern VOID        tval_write (STRM &strm, TVAL_LL &tval_ll);
extern VOID        tval_cmp (STRM &strm, TVAL_LL &tval_ll);

VOID test_msg (TEXT *fname, IPC &ipc, BOOL is_mbox);
INT accept_open (VOID *mbox);
VOID mbx_client     (TEXT *mbx_name);
VOID sock_client (INT port);
VOID test_list      (TVAL_LL &tval_ll, IPC &ipc);
VOID test_pr_dbg    (TEXT *fname, TVAL_LL &tval_ll, IPC &ipc);
VOID test_gobble    (TVAL_LL &tval_ll, IPC &ipc);
VOID test_buf       (LCOUNT, IPC &ipc);
VOID test_preview   (IPC &ipc);
VOID test_errors    (IPC &ipc);
VOID test_available    (IPC &ipc);
VOID copy_msg (DSP_HDR *hdr, IPC_MSG &msgin, IPC &ipc_out);
VOID test_timeout   (IPC &ipc);
BOOL    verbose = NO;
BOOL    test_mbox = YES;

//#define DEBUG_HEAP 0

#ifdef DEBUG_HEAP
extern VOID check_heap();
extern LCOUNT check_heap_freq;
extern BOOL check_heap_verbose;
#endif

/*-h-   int main ()
 *
 *      main sets up various tests for ipc_msg.
 */

int main(INT argc, TEXT **argv)
{
    INT             fval;
    //TEXT          mbx_name[1025];
    //INT           chan;
    STS             sts (STS_DIE);
    INT             port;

#ifdef DEBUG_HEAP
    check_heap_freq = 100;
    check_heap_verbose = NO;
#endif

    if ((argc == 2) && !strcmp (argv[1], "-v"))
      verbose = YES;
    else
      verbose = NO;

  //create an Internet socket
     SOCK_IPC conn_sock;
     conn_sock.make_connect_sock (AF_INET, sts);
     port = conn_sock.connect_port();
     if (listen (conn_sock.sid(), 5))
         crash (UNIX_STS, "Can't listen on socket %d\n", conn_sock.sid());

  //fork to create a client process
    fval = fork();
    if (fval == -1)
        crash (UNIX_STS, "Can't Fork");

  //if child
    if (fval == 0)
        {
        sock_client (port);
        exit (0);
        }

  //parent -- wait for open request
    INT msgsock = accept (conn_sock.sid(), 0, 0);
    if (msgsock < 0)
        crash (UNIX_STS, "Can't accept on socket %d\n", conn_sock.sid());

  //create a socket ipc to test with
    SOCK_IPC sock_ipc (msgsock);

  //test out the connection
    test_msg ("/tmp/sock_pr_dbg", sock_ipc, NO);

#ifdef DEBUG_HEAP
    check_heap();
#endif
    printf ("%d errors encountered in test_ipc_msg\n", errcnt);

    return 0;
}

/*-h-   VOID test_msg (TEXT *fname, IPC &ipc, BOOL is_mbox)
 *
 *      Tests ipc_msg using the specified ipc as the communication link.
 *      Should work for any valid IPC. is_mbox avoids the timeout tests
 *      for MBX_IPC, since it is not implemented.
 */

VOID test_msg (TEXT *fname, IPC &ipc, BOOL is_mbox)
{
    DSP_HDR         hdr;
    IPC_MSG         msg;
    TVAL_LL         tval_ll;
    LCOUNT          i;
    COUNT           j;
    WORD            w;
    LWORD           lw;
    FLOAT           outer_f;
    DOUBLE          d;
    BOOL            bval = YES;
    //DSP_MSG       *dsp_msg = NULL;
    BYTE            val;

    STS             sts(STS_DIE);

    if (verbose)
        printf ("Starting server->client->server tests on %s\n",
                is_mbox? "mbx_ipc": "sock_ipc");

    for (w = 1; w <= 1000; w++)
        tval_ll.append (new WORD_TVAL(w));

  // test preview
    test_preview (ipc);

    test_pr_dbg (fname, tval_ll, ipc);

    for (i = -2000; i <= -1001; i++)
        tval_ll.append (new LCOUNT_TVAL(i));

    for (j = -999; j <= 0; j++)
        tval_ll.append (new COUNT_TVAL(j));

    test_list (tval_ll, ipc);

    for (lw = 2000; lw <= 2999; lw++)
        tval_ll.append (new LWORD_TVAL(lw));

    test_gobble (tval_ll, ipc);

    for (outer_f = 3000.0; outer_f <= 3999.0; outer_f++)
        tval_ll.append (new FLOAT_TVAL(outer_f));

    test_list (tval_ll, ipc);


   for (d = -5000.0; d <= -4001.0; d++)
        tval_ll.append (new DOUBLE_TVAL(d));

    for (i = 0; i <= 10; i++)
        tval_ll.append (new BOOL_TVAL(bval));

    tval_ll.append (new LSTR_TVAL (""));
    tval_ll.append (new LSTR_TVAL ("h"));
    tval_ll.append (new LSTR_TVAL ("hh"));
    tval_ll.append (new LSTR_TVAL ("a longer message for more fun"));

    test_list (tval_ll, ipc);

   //test empty list - delete everything from the list
    while (tval_ll.del_head())
    ;

    test_list (tval_ll, ipc);

    if ( verbose )
        printf ("Testing Errors\n");

    test_errors (ipc);

    test_available (ipc);

  //send the message to set client->server->client communication
    msg.write_msg (&ipc, 1, 3, 1, 0, sts);
    msg.close_write(sts);

  //loop until message from the client tells us to stop
    if (verbose)
        printf ("Starting client->server->client tests\n");
    IPC_MSG msgin;
    IPC_MSG msgout;
    while (1)
        {
      //read message and check for termination
        msgin.read_msg (&ipc, hdr, sts);
        if (hdr.cmd == 3)
            {
            msgin.close_read(sts);
            if (verbose) printf ("Got command 3\n");
            break;
            }
        else if (hdr.cmd == 4)
            {
            LWORD   size;
            msgin.read (size);
            BYTE *buff = new BYTE[size];
            msgin.read (buff, size);
            msgin.close_read(sts);
            msgout.write_msg (&ipc, hdr, sts);
            msgout.write (buff, size, sts);
            msgout.close_write(sts);
            }
        else if (hdr.cmd == 5)  // read and write the message, the client has
            {                   // specified that the buffers on its side be formatted
            TEXT   txt[1024];
            COUNT  c;
            LCOUNT l;
            FLOAT  f;
            msgin.read(c);
            msgin.read_data(txt, c, sts);
            msgin.read(l);
            msgin.read(f);
            msgin.close_read(sts);

            msgout.write_msg (&ipc, hdr, sts);
            msgout.write(c, sts);
            msgout.write_data(txt, c, sts);
            msgout.write(l, sts);
            msgout.write(f, sts);
            msgout.close_write(sts);
            }
        else /* normal message - just copy back to sender */
            {
          //set up reply
            msgout.write_msg (&ipc, hdr, sts);

          //copy incoming message to outgoing message
            while (msgin.read (&val, sizeof (val), sts))
                msgout.write (&val, sizeof (val), sts);

          //terminate the messages
            msgin.close_read(sts);
            msgout.close_write(sts);
            }
        }
  // test timeouts on the base class, but not for MBX_IPC
    if (!is_mbox)
        test_timeout (ipc);

  //kill the client
    msg.write_msg (&ipc, 1, 2, 1, 0, sts);
    msg.close_write(sts);

}

/*-h-  VOID test_timeout (IPC &ipc)
 *
 *      IPC     &ipc        - ipc to use for communication
 *
 *      tests timeouts on the base class, IPC, by doing simple send
 *      and receive with the client. The client gets a message with
 *      cmd = 99, and replies after a 5 second wait.
 *
 */

VOID test_timeout (IPC &ipc)
{
    IPC_MSG         msg;
    DSP_HDR         hdr;
    STS             sts(STS_MSG);

    if (verbose)
      printf ("Checking timeouts\n");
  //send the message
    msg.write_msg (&ipc, 1, 99, 1, 0, sts);
    msg.close_write (sts);

  // read back the message with 10 second timeout - this should succeed
    sts.clear();
    if (verbose)
        printf ("  Receiving message with 5 second timeout\n");
    ipc.set_read_timeout (5);
    msg.read_msg (&ipc, hdr, sts);
    if (!sts.ok ())
        printf ("  Error checking timeout: %s\n", sts.msg ());
    else
        {
        if (verbose) printf ("  OK\n");
        msg.close_read(sts);
        }

  // Send the message again, say no reply at all
    msg.write_msg (&ipc, 1, 100, 1, 0, sts);
    msg.close_write (sts);

  // read back the message with 1 second timeout - this should fail
    if (verbose)
        printf ("  Checking timeout failure\n");
    sts.clear();
    ipc.set_read_timeout (1);
    msg.read_msg (&ipc, hdr, sts);
    if (sts.ok ())
        printf ("  Error: did not time out!\n");
    else if (verbose)
        printf ("  OK.\n");
    sts.clear();
}

/*-h-   VOID test_list (TVAL_LL &tval_ll, IPC &ipc)
 *
 *      TVAL_LL     &tval_ll        - list of values to send as a test
 *      IPC         &ipc            - ipc to use to communicate
 *
 *      sends each value in tval_ll to the client and then reads it back.
 *      Performs the following tests :
 *
 *          test every variant of read_msg() and write_msg() ;
 *          test contents of DSP_HDRs;
 *          test messages with no data
 */

VOID test_list (TVAL_LL &tval_ll, IPC &ipc)
{
    IPC_MSG         msg;
    DSP_HDR         hdr;
    STS             sts (STS_DIE);
    DSP_MSG         *dsp_msg = NULL;

  //send the message
    msg.write_msg (&ipc, 1, 1, 1, 0, sts);
    tval_write (msg, tval_ll);
    msg.close_write (sts);

  //read and compare the message
    msg.read_msg (&ipc, hdr, sts);

  //compare the contents of the header
    if ((hdr.dest  != 1) ||
        (hdr.cmd   != 1) ||
        (hdr.head  != 1))
            error ("Error: reply header doesn't match\n");
    tval_cmp (msg, tval_ll);
    msg.close_read(sts);

   //send the message again
     msg.write_msg (&ipc, hdr, sts);
     tval_write (msg, tval_ll);
     msg.close_write(sts);

   //read the first buffer of the message and further
    dsp_msg = ipc.read (sts);
    if (!sts.ok())
        error ("Error:reading first buffer of the msg\n");
    msg.read_msg (&ipc,dsp_msg, sts);
    tval_cmp (msg, tval_ll);
    msg.close_read(sts);
}

/*-h-   VOID test_errors (IPC &ipc)
 *
 *      IPC     &ipc        - ipc to use to communicate with client
 *
 *      Performs the following tests :
 *
 *          test ipc->printf;
 *          test read that reads only part of the data;
 *          test zero and negative sizes
 */

VOID test_errors (IPC &ipc)
{
    IPC_MSG         msg;
    DSP_HDR         hdr;
    WORD            src;
    WORD            cmd;
    LWORD           stat;
    STS             sts (STS_MSG);
    //DSP_MSG       *dsp_msg = NULL;
    BYTE            val;
    TEXT            buf[17 + 1];
    LWORD           i;

  //check error
    if ( verbose )
        printf ("Testing text msg\n");

   //test printf
     msg.write_msg (&ipc,1,1,1,0, sts);
     msg.printf ("%s","This is a message");
     msg.close_write(sts);

     msg.read_msg (&ipc,hdr, sts);
     msg.read (&buf,17);
     buf[17] = EOS;
     if (strcmp (buf, "This is a message"))
        printf ("ERROR: expected This is a message, found  %s\n",buf);
     msg.close_read(sts);

    if ( verbose )
        printf ("Testing read that gets part of the data\n");

  //send the message of 10 integers
    msg.write_msg (&ipc, hdr, sts);
    for (i = 0; i < 10; i++)
        msg.write (i, sts);
    msg.close_write(sts);

  //read  39 bytes
    msg.read_msg (&ipc, hdr, sts);
    for (i = 0; i < 38; i++)
        msg.read (&val, sizeof (val), sts);
    msg.close_read (sts);
    check_sts (sts, STS_BAD_STS, "IPC_MSG::close_read, unused data ... gobbling");
    sts.clear();

    if ( verbose )
        printf ("Testing zero and neg sizes\n");

  //send the message with zero and negative sizes
    msg.write_msg (&ipc, 1,1,1,0, sts);
    msg.write (&hdr.cmd,LCOUNT (0),sts);
    msg.write (&hdr.cmd,LCOUNT (-2),sts);
    msg.close_write(sts);
    //check_sts (sts, STS_BAD_STS, "Size of buffer <= 0 in IPC_MSG::write");
    sts.clear();

 //read  it back
   msg.read_msg (&ipc, src,cmd,stat,sts);
   if (stat != STS_OK)
        crash (STS_ERROR, "Initializing reading a message");
   if ((src) || (cmd != 1))
        printf ("ERROR: reply SRC and CMD don't match\n");
   for (i = 0; i <= 4; i++)
        msg.read (&val,sizeof (val),sts);
   msg.close_read(sts);
}

/*-h-   VOID copy_msg (hdr, msgin, ipc_out)
 *
 *      DSP_HDR         *hdr        - dsp header of input message
 *      IPC_MSG         &msgin      - the input message
 *      IPC             &ipc_out    - ipc to use for the output message
 *
 *      copy_msg copies the input message to the output message.  It queues
 *      up the entire message internally to limit the risk of blocking on
 *      the copy (which can happen when the message is sent back to its source)
 *
 *      The message can be no longer than 100,000 bytes
 */

VOID copy_msg (DSP_HDR *hdr, IPC_MSG &msgin, IPC &ipc_out)
{
    BYTE    buff[100000];
    LCOUNT  i;
    LCOUNT  maxi;
    IPC_MSG msgout;

    STS     sts(STS_DIE);
    
  //read in the incoming message
    for (i = 0; msgin.read (buff + i, sizeof (BYTE)); i++)
        ;
    msgin.close_read(sts);

  //send the message back out
    msgout.write_msg (&ipc_out, *hdr, sts);
    for (maxi = i, i = 0; i < maxi; i++)
        msgout.write (buff + i, sizeof (BYTE), sts);
    msgout.close_write(sts);

}

/*-h-   VOID sock_client (port)
 *
 *      INT     port        - port number of connect socket
 *
 *      sock_client opens up the specified socket and simply returns any
 *      messages that it receives.
 */

VOID sock_client (INT port)
{
    IPC_MSG     msgin;
    IPC_MSG     msgout;
    DSP_HDR     hdr;
    INT         i ;
    TVAL_LL     tval_ll;
    STS         sts(STS_DIE);
    SOCK_IPC    sock;
    WAITER      w (2, 0);
    TEXT        name[256];

  // First, get then name of the current host
    struct utsname hname;
    uname (&hname);
    strncpy (name, hname.nodename, 256);

  //open the socket
    if (verbose)
        printf ("Trying to open socket on host %s, port %d\n", name, port);
    sock.setup (name, port, NO, sts);
    if (verbose)
        printf ("Opened socket\n");

  //loop until message tells us to stop
    while (1)
        {
      //read message and check for termination or performing test_list
        msgin.read_msg (&sock, hdr, sts);
        switch (hdr.cmd)
            {
            case 2:
              //all done
                msgin.close_read (sts);
                return;
            case 3:
                for (i = -2000; i <= -1001; i++)
                  tval_ll.append (new LCOUNT_TVAL(i));
                test_list (tval_ll, sock);
                test_buf  (40, sock);
                test_buf (2000, sock);
                test_buf (75000, sock);
                test_buf (312000, sock);

                //tell the server we're all finished on our side
                msgout.write_msg (&sock, 1, 3, 1, 0, sts);
                msgout.close_write(sts);
                break;
            case 99: // testing waits, so wait for 2 sec.
                w.wait ();
                copy_msg (&hdr, msgin, sock);
                break;
            case 100: // testing timeouts: don't reply
                break;
            default:
                //send message back
                copy_msg (&hdr, msgin, sock);
                break;
            }
        }
}

/*-h-  VOID test_buf (LCOUNT len, IPC &ipc)
 *
 *      LCOUNT      len             - length of buffer to test
 *      IPC         &ipc            - ipc to use to communicate
 *
 *      test_buf creates a buffer of size len, sends it in one write, reads
 *      it back in one read and compares the results.
 */

VOID test_buf (LCOUNT len, IPC &ipc)
{
    IPC_MSG         msg;
    LCOUNT          *src;
    LCOUNT          *result;
    DSP_HDR         hdr;
    STS           sts(STS_DIE);
    LCOUNT          i;

    if (verbose)
        printf ("test_buf (%ld)\n", len);

  //allocate two arrays
    src = (LCOUNT *) new BYTE[len];
    result = (LCOUNT *) new BYTE[len];

  //Fill the source
    for (i = 0; i < (len/4); i++)
        src[i] = i;

  //start the timer
    TIMER timer;

  //send the message
    msg.write_msg (&ipc, 1, 4, 1, 0, sts);
    msg.write (len, sts);   // send the length
    msg.write (src, len, sts);
    msg.close_write (sts);

  //read it back
    msg.read_msg (&ipc, hdr, sts);
    msg.read (result, len);
    msg.close_read(sts);

  //remember the stop time
    INTERVAL interval = timer.interval();

  //compare the results
    for (i = 0; i < (len/4); i++)
        if (src[i] != result[i])
            error ("in test_buf[%d], expected %d, found %d\n", i, src[i],
                    result[i]);

    if (verbose)
        {
        printf ("cpu time of xfer   : %f seconds\n", interval.cpu());
        printf ("wall time of xfer  : %f seconds\n", interval.wall());
        printf ("xfer rate (cpu)    : %f bytes/sec\n", (len * 2) / interval.cpu());
        printf ("xfer rate (wall)   : %f bytes/sec\n", (len * 2) / interval.wall());
        }
    delete [] src;
    delete [] result;
}

/*-h-  VOID test_preview (IPC &ipc)
 *
 *      IPC     &ipc        - ipc to use for communication
 *
 *      tests preview of words
 *
 */

VOID test_preview (IPC &ipc)
{
    IPC_MSG         msg;
    WORD            w;
    WORD            w1;
    DSP_HDR         hdr;
    STS           sts(STS_DIE);

  //send the message
    msg.write_msg (&ipc, 1, 1, 1, 0, sts);
    for (w = 0; w < 1000; w++)
        msg.write (w, sts);
    msg.close_write (sts);

  //read back each element
    msg.read_msg (&ipc, hdr, sts);
    for (w1 = 0; w1 < 1000; w1++)
        {
         if (!msg.preview (w, sts))
            error ("Error:test_preview-word not previewed\n");
         if (w != w1)
            error ("Error:test_preview-expected %d,found %d preview\n", w1, w);
        if (!msg.read (w))
            error ("Error: test_preview-ran out of input after reading %d items\n", w);
        if (w != w1)
            error ("Error:test_preview(read) - expected %d,found %d preview\n", w1, w);
        }
     msg.close_read(sts);
}

/*-h-  VOID test_available (IPC &ipc)
 *
 *      IPC     &ipc        - ipc to use for communication
 *
 *      Checks IPC_MSG.available() by sending a message of known length and
 *      making sure that that is the value in available().
 */

VOID test_available (IPC &ipc)
{
    IPC_MSG         msg;
    DSP_HDR         hdr;
    STS             sts(STS_DIE);
    TEXT            buff[1024];
    INT             len;

    strcpy (buff, "This is a test buffer!");

  //send the message
    msg.write_msg (&ipc, 1, 1, 1, 0, sts);

  //Write the buffer PLUS the NULL character.
    len = strlen (buff) + 1;
    msg.write_data (buff, len, sts);
    msg.close_write (sts);

  //read the buffer back and make sure the right number of bytes is available.
    msg.read_msg (&ipc, hdr, sts);
    if (len != msg.available(sts))
        error ("Error:test_available-length available is %d, expected %d",
                msg.available(sts), len);

  //read the data in and compare it
    TEXT inbuff[1024];
    msg.read (inbuff, msg.available(sts));
    if (strcmp (buff, inbuff))
        error ("Error:test_available-return string '%s' does not match sent string '%s'", inbuff, buff);

    msg.close_read(sts);
}

/*-h-  VOID test_gobble (TVAL_LL &tval_ll, IPC &ipc)
 *
 *     TVAL_LL &tval_ll     - data to write out to client
 *     IPC &ipc             - ipc to communicate with
 *
 *      Write data to the client.  The client sends that data right back.
 *      Don't read in the data sent back, just gobble it up!  When we close the
 *      read there should be no data left in the buffer.
 */
VOID test_gobble (TVAL_LL &tval_ll, IPC &ipc)
{
    IPC_MSG         msg;
    DSP_HDR         hdr;
    STS             sts(STS_DIE);

  //send the message
    msg.write_msg (&ipc, 1, 1, 1, 0, sts);
    tval_write (msg, tval_ll);
    msg.close_write (sts);

  //Start the read of the message.
    msg.read_msg (&ipc,hdr, sts );

  //Gobble any data that may be there.
    msg.gobble_data (sts);

  //Close the read.  There should not be anything left in the buffer.
    msg.close_read(sts);


}
/*-h-   VOID test_pr_dbg (TEXT *fname, TVAL_LL &tval_ll, IPC &ipc)
 *
 *      TEXT        *fname          - filename in which to place debug output
 *      TVAL_LL     &tval_ll        - list to use in test
 *      IPC         &ipc            - ipc to use
 *
 *      Sends the message several times with debug print turned on.  Sends the
 *      debug output to a file so that it be compared against a golden copy.
 *      The comparison is done later because there is trouble if you execute
 *      system with open mailboxes.
 */

VOID test_pr_dbg (TEXT *fname, TVAL_LL &tval_ll, IPC &ipc)
{
    F_STRM          out_strm;
    DSP_HDR         hdr;
    STS             sts (STS_DIE);
    DSP_MSG         *dsp_msg = NULL;

  //open the output file
    out_strm.open (fname, "w");

  //create the message with a debug stream
    IPC_MSG msg (&out_strm);

  //send the message
    msg.write_msg (&ipc, 1, 1, 1, 0, sts);
    tval_write (msg, tval_ll);
    msg.close_write (sts);

  //read and compare the message
    msg.read_msg (&ipc, hdr, sts);
    tval_cmp (msg, tval_ll);
    msg.close_read(sts);

   //send the message again
    msg.write_msg (&ipc, hdr, sts);
    msg.print_dbg (&out_strm, "after call to write_msg", 'w');
    tval_write (msg, tval_ll);
    msg.print_dbg (&out_strm, "after call to tval_write", 'w');
    msg.close_write(sts);

   //read the first buffer of the message and further
    dsp_msg = ipc.read (sts);
    if (!sts.ok())
        error ("Error:reading first buffer of the msg\n");
    msg.read_msg (&ipc, dsp_msg, sts);
    msg.print_dbg (&out_strm, "after call to read_msg", 'r');
    tval_cmp (msg, tval_ll);

  //The next call will generate an error printout
    msg.print_dbg (&out_strm, "after call to tval_cmp", 'a');

    msg.print_dbg (&out_strm, "after call to tval_cmp", 'r');
    msg.close_read(sts);
}


