/*
**  dpro4_emu_setup.cxx
**
**  Copyright 7/2002   LTX Corp
**
**  Created by Bryon Daly
**
*/
#if defined(VXWORKS)
#include <vxLib.h>
#include <vxWorks.h>
#include <taskLib.h>

#include <kernelLib.h>
#include <excLib.h>
#include "timers.h"
//#include "msgQLib.h"
//#include "mqueue.h"
#include <esf.h>
#include <regs.h>
#endif /* VXWORKS */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#if defined(TMS) && !defined(TMS_SIM)
#include "/VxWorks/ppc603/target/mcp750.dpro/evBoardStuff.hxx"
#include <types.h>
#include <sockLib.h>
#include <inetLib.h>
#include <socket.h>
#include <sys/types.h>
#include <sys/socket.h>
#else  /* TMS_SIM */
#include <netinet/in.h>
#include <arpa/inet.h>
#endif
#include <fcntl.h>
#include <netinet/tcp.h>
#include <include/ltx_std.h>
#include "DPRO_lite.hxx"
#include "dpro4_emu_setup.hxx"
#include "dpro4_emu_disp.hxx"
#include "dpro4_emu_hw.hxx"
#include "dpro4_emu_commands.hxx"
#include "dsp_rcv_capture.hxx"
#include "/vobs/ltx_drivers/dpro/dpro_defs.h"


#define DPRO_IP_ADDR  "192.168.1.2"
#define SUN_IP_ADDR  "192.168.1.1"

#define SERV_TCP_PORT ((unsigned short)6546)


union sockunion
    {
    struct sockaddr_in s_in;
    struct sockaddr s;
    };

struct word_reply
    {
    WORD cmd;
    WORD wval;
    };

LWORD dpro4_debug_flag = 0; //DPRO4_DBG_SEM;//DPRO4_DBG_PREP | DPRO4_DBG_DISP | DPRO4_DBG_CAPT | DPRO4_DBG_CPM; //0xffff;

fd_set dpro4_sock_set, orig_dpro4_set;
int dpro4_drv_fd, max_fd;

DPRO4_EMU_CHAN_HW_INFO dpro4_emu_hw_info[NUM_DPRO4_CHANS+1];


void get_dpro4_cmd(WORD *pCmd, boolean *pErr);
void send_reply(char *name);
void close_sock(void);
void set_tcp_nodelay(void);
void dpro4_set_hw_info(void);



/*-h- int dpro4_emu_task()
**
**
*/
int dpro4_emu_task()
    {
#ifdef VXWORKS
    boolean sock_err;
    unsigned short portnum;
    union sockunion serv_addr;
    int conn_sock, clilen, errval;
    struct sockaddr cli_addr;

    clilen = sizeof(struct sockaddr);

    DBG_DPRO4(printf("Setting up dpro4_emu_task()\n"));

    /* Disabling floating-point exception processing for this task */
    vxMsrSet (vxMsrGet() & ~( _PPC_MSR_FE1 | _PPC_MSR_FE0));
    vxFpscrSet (0);

    // zero out our whole state structure first
    memset(dpro4_emu_state, 0, sizeof(dpro4_emu_state));

    init_dpro4_state();   // reset our state information

    portnum = SERV_TCP_PORT;

    DBG_DPRO4_SOCK(printf("Doing socket call...\n"));
    if ((conn_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
        printf("ERROR: conn_sock = %d\n", conn_sock);
        return FALSE;
        }                

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.s_in.sin_family = AF_INET;
    serv_addr.s_in.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.s_in.sin_port = htons(portnum);

    DBG_DPRO4_SOCK(printf("conn_sock = %d; Doing bind call...\n", conn_sock));
    if ((errval=bind(conn_sock, &serv_addr.s, sizeof(serv_addr.s_in))) < 0)
        {
        printf("errval = %d: ERROR\n", errval);
        perror("perror? ");
        return FALSE;
        }            

    DBG_DPRO4_SOCK(printf("Doing listen call...\n"));
    listen(conn_sock, 5);

    // loop forever: accept a new connection and process commands from it
    for (;;)
        {
        DBG_DPRO4_SOCK(printf("accepting new connection (on conn sock %d)...\n", conn_sock));

        dpro4_drv_fd = accept(conn_sock, &cli_addr, &clilen); 

        DBG_DPRO4_SOCK(printf("connection accepted on socket %d\n", dpro4_drv_fd));

        // initialize fd sets for select() call to use
        FD_ZERO(&orig_dpro4_set);           
        FD_SET(dpro4_drv_fd, &orig_dpro4_set);

        max_fd = dpro4_drv_fd;

        sock_err = FALSE;

        set_tcp_nodelay();  // turn off nagle algorithm

        // Blocking is the default for reads, but this makes it explicit
        set_io_blocking(DPRO4_IO_BLOCKING);

        /* go into a loop and process incoming messages until our connection dies */
        while (!sock_err)
            {
            WORD cmd;

            DBG_DPRO4_DISP(printf("DPRO4 DPRO Emulation mode: %s\n", DPRO4MODESTR()));
            get_dpro4_cmd(&cmd, &sock_err);  // get dpro4 emu command

            if (!sock_err)
                {
                dpro4_emu_dispatch(cmd);    // process command
                }
            }
        DBG_DPRO4_SOCK(printf("dispatch loop exited\n"));
        }
    DBG_DPRO4_SOCK(printf("closing conn_sock...\n"));
    close(conn_sock);
#else /* VXWORKS */
    return FALSE;
#endif
    }




EXPORT INT init_dpro4_emu_task(void)
    {
    int taskID = -1;
#if defined(TMS) && !defined(TMS_SIM)
    char taskname[20] = "tDPRO4Emu";

    DBG_DPRO4(printf("entering init_dpro4_emu_task\n"));

    /*
    ** spwan a task to handle calc execution
    */
    //#ifdef DEBUG_TASK_MSG
    //printf("### spawning %s Task ... \n", taskname);
    //#endif /** DEBUG_TASK_MSG **/
    taskID = taskSpawn(taskname, 50, VX_FP_TASK, 100000, (FUNCPTR)dpro4_emu_task,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

#endif /* defined(TMS) && !defined(TMS_SIM) */

    return taskID;
    }



/*
** waits for activity on dpro4_drv_fd, then reads cmd
*/
void get_dpro4_cmd(WORD *pCmd, boolean *pErr)
    {
    int select_num, err_save;
    int nbytes;

    dpro4_sock_set = orig_dpro4_set;  // restore original fd set

    // wait for message to arrive
    DBG_DPRO4_DISP(printf("waiting for command\n"));
    if ((select_num = select(max_fd+1, &dpro4_sock_set, (fd_set *)NULL, 
                             (fd_set *)NULL, (struct timeval *)NULL)) <= 0)
        {
        err_save=errno;
        printf("get_dpro4_cmd: Error in select() call: %d, errno=%d\n", select_num, err_save);
        perror("\tSelect() error");
        *pErr = TRUE;
        close_sock();
        return;
        }

    /*
    ** command arrived, now read it
    */
    nbytes = read(dpro4_drv_fd, (char *)pCmd, sizeof(WORD));
    if (nbytes != sizeof(WORD))
        {
        printf("get_dpro4_cmd: Error - incorrect # of bytes read: %d\n", nbytes);
        *pErr = TRUE;

        // try writing error message before closing socket
        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_READ_SOCK_FAIL;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        
        close_sock();
        return;
        }

    DBG_DPRO4_DISP(printf("got command: 0x%0x\n", *pCmd));
    }


int read_dpro4_data(char *read_buf, LWORD size)
    {
    int nbytes, total = 0;
    //printf("read_dpro4_data: size = %ld\n", size);

    nbytes = read(dpro4_drv_fd, read_buf, size);
    //printf("nbytes = %d\n", nbytes);

    while ((nbytes < size) && (nbytes > 0))  // deal with odd case where it doesn't give us all data at once
        {
        total += nbytes;
        if (total < size)  // read more data only if we haven't gotten it all yet
            nbytes = read(dpro4_drv_fd, (read_buf + total), (size - total));
        }
    if (nbytes <= 0)
        {
        printf("read_dpro4_data: Error - expected %d bytes, read %d total  (%d retval)\n", size, total, nbytes);

        // flush rest of incoming data for this command
        flush_dpro4_data();

        // send error status to dpro driver
        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_READ_SOCK_FAIL;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));

        return DPRO4EMU_ERR_READ_SOCK_FAIL;
        }

    return DPRO4EMU_ERR_OK;
    }


#define FLUSH_BUF_SIZE  2048

int flush_dpro4_data(LWORD flush_size)
    {
    char flushbuf[FLUSH_BUF_SIZE];
    signed long int bytes_read;
    LWORD bytes_left = flush_size;
    LWORD read_size;
    
    // read data
    while (flush_size > 0)
        {
        // read FLUSH_BUF_SIZE bytes at a time into our dummy buffer to empty the data 
        read_size = (flush_size > FLUSH_BUF_SIZE) ? FLUSH_BUF_SIZE : flush_size;

        bytes_read = read(dpro4_drv_fd, flushbuf, read_size); // read size in bytes
        DBG_DPRO4_SOCK(printf("flush: bytes read: %ld\n", bytes_read));
        if (bytes_read < 0)
            {
            printf("Error: flush_dpro4_data(flush_size): incorrect # of data bytes read: %ld, "
                   "expected %ld  (errno = %d)\n",
                   bytes_read, bytes_left, errno);
            perror("    flush error: ");
            return DPRO4EMU_ERR_READ_SOCK_FAIL;
            }
        flush_size -= bytes_read;
        }

    return DPRO4EMU_ERR_OK;
    }


void flush_dpro4_data(void)
    {
    char flushbuf[FLUSH_BUF_SIZE];
    LWORD bytesAvailable = 0;
    int read_size;

    //printf("flush_dpro4_data():\n");

    // turn read blocking off so we don't get hung up waiting for data here
    set_io_blocking(DPRO4_IO_NONBLOCKING);

    /*
    // read in number of bytes pending read
    ioctl(dpro4_drv_fd, FIONREAD, (int)&bytesAvailable);
    printf("bytes pending: %ld\n", bytesAvailable);

    while (bytesAvailable > 0)
        {
        // read bytesAvailable bytes at a time into our dummy buffer to empty the data,
        // but make sure that we don't read more than our buffer size at one time
        read_size = (bytesAvailable > FLUSH_BUF_SIZE) ? FLUSH_BUF_SIZE : bytesAvailable;

        // read them in and toss 'em out
        read(dpro4_drv_fd, flushbuf, read_size);

        // check new amount of data left to be read
        ioctl(dpro4_drv_fd, FIONREAD, (int)&bytesAvailable);
        printf("bytes pending: %ld\n", bytesAvailable);
        }
    */
    
    read_size = read(dpro4_drv_fd, flushbuf, FLUSH_BUF_SIZE);
    //printf("read_size = %ld\n", read_size);

    while (read_size > 0)
        {
        // read them in and toss 'em out
        read_size = read(dpro4_drv_fd, flushbuf, FLUSH_BUF_SIZE);
        //printf("read_size = %ld\n", read_size);
        }

    // turn read blocking on
    set_io_blocking(DPRO4_IO_BLOCKING);
    }


int write_dpro4_data(char *write_buf, LWORD size)
    {
    int nbytes;

    if (dpro4_drv_fd < 0)  // make sure we don't keep trying to write to dead socket
        {
        printf("write_dpro4_data: invalid socket id: %d\n", dpro4_drv_fd);
        return DPRO4EMU_ERR_WRITE_SOCK_FAIL;
        }

    nbytes = write(dpro4_drv_fd, write_buf, size);
    if (nbytes != size)
        {
        printf("Error: incorrect # of bytes written: %d  (closing connection)\n", nbytes);
        close_sock();
        return DPRO4EMU_ERR_WRITE_SOCK_FAIL;
        }

    return DPRO4EMU_ERR_OK;
    }


void send_error(const WORD reply, const WORD errcode)
    {
    struct word_reply errmsg;

    errmsg.cmd = reply;
    errmsg.wval = errcode;

    write_dpro4_data((char *)&errmsg, sizeof(errmsg));
    }


/*
** closes all open sockets and exits program
*/
void close_sock()
    {
    DBG_DPRO4_SOCK(printf("Closing socket %d\n", dpro4_drv_fd));
    close(dpro4_drv_fd);

    dpro4_drv_fd = -1;  // mark it invalid
    }


void set_tcp_nodelay(void)
    {
    int optval = TRUE;
    int optlen = sizeof(optval);

    DBG_DPRO4_SOCK(printf("Setting tcp_nodelay on socket %d\n", dpro4_drv_fd));
    if (setsockopt(dpro4_drv_fd, IPPROTO_TCP, TCP_NODELAY, (char *)&optval, optlen) < 0)
        {
        printf("Error setting TCP_NODELAY.\n");
        }
    }


void set_io_blocking(int blocking)
    {
    //printf("set_io_blocking: %s\n", ((blocking == DPRO4_IO_BLOCKING) ? "ON" : "OFF"));
    ioctl(dpro4_drv_fd, FIONBIO, (int)&blocking);
    }


void delay(void)
    {
    /*
    struct timeval timeout;
    printf("delaying...\n");
    timeout.tv_sec = 1;
    timeout.tv_usec= 0;
    // delay here
    select(0, (fd_set *)NULL, (fd_set *)NULL, (fd_set *)NULL, &timeout);
    printf("done delaying...\n");
    */
    }

#ifdef TEST_FLUSH
void test_flush(void)
    {
    WORD i;
#define SIZE1 4
#define SIZE2 6
    LWORD value, read_data[SIZE1], read_data2[SIZE2];
    LWORD values[10];

    printf("Doing test_flush!!!\n");

    delay();

    printf("Reading %d lwords\n", SIZE1);
    // read in SIZE1 of 10 expected lwords
    read_dpro4_data((char *)read_data, sizeof(read_data));
    for (i = 0; i < SIZE1; i++)
        printf("read_data[%d] = 0x%lx\n", i, read_data[i]);

    delay();

    printf("flushing 6 lwords\n");
    // flush the other 6 lwords
    flush_dpro4_data();

    delay();

    printf("sending 10 lwords\n");
    // send 10 lwords to dpro extm
    for (value = 0xABCD4321, i = 0; i < 10; i++, value++)
        {
        values[i] = value;
        write_dpro4_data((char *)&values[i], sizeof(LWORD));
        }
    //write_dpro4_data((char *)&values, sizeof(values));

    delay();

    printf("Reading %d lwords\n", SIZE2);
    // read in SIZE2 of 10 expected lwords
    read_dpro4_data((char *)read_data2, sizeof(read_data2));
    for (i = 0; i < SIZE2; i++)
        printf("read_data2[%d] = 0x%lx\n", i, read_data2[i]);

    delay();

    printf("flushing 4 lwords\n");
    // flush the other 4 lwords
    flush_dpro4_data();

    delay();

    printf("sending 10 lwords\n");
    // send 10 lwords to dpro extm
    for (value = 0x55551111, i = 0; i < 10; i++, value++)
        {
        values[i] = value;
        write_dpro4_data((char *)&values[i], sizeof(LWORD));
        }
    //write_dpro4_data((char *)&values, sizeof(values));
    printf("done\n");


    /*
    //int sts;
    //WORD foo;
    //LWORD size;
    //int bar;
    set_io_blocking(DPRO4_IO_NONBLOCKING);

    printf("Now doing a read word\n");
    printf("doing reads of non-existent data,  first: word\n");
    size = read(dpro4_drv_fd, (char *)&foo, sizeof(WORD));
    printf("got it (%ld), reading int\n", size);
    size = read(dpro4_drv_fd, (char *)&bar, sizeof(int));
    printf("Got it! (%ld)\n", size);
        
    set_io_blocking(DPRO4_IO_BLOCKING);

    printf("doing reads of non-existent data,  first: word\n");
    size = read(dpro4_drv_fd, (char *)&foo, sizeof(WORD));
    printf("got it (%ld), reading int\n", size);
    size = read(dpro4_drv_fd, (char *)&bar, sizeof(int));
    printf("Got it! (%ld)\n", size);
    */
    }
#endif /* TEST_FLUSH */


void init_dpro4_state(void)
    {
    int i, sts;

    //    DPRO4EmuMode = FALSE;  // turn off DPRO4 emulation mode

    dpro4_set_hw_info();  // set up hardware info table

    // clear async error struct 
    async_error.error = FALSE;
    async_error.msg[0] = '\0';
    async_error.err_reply = DPRO4EMU_READY;
    async_error.err_code = DPRO4EMU_ERR_OK;

    // chans start at 1, but zero out index 0 anyway
    for (i = 0; i <= NUM_DPRO4_CHANS; i++)
        {
        dpro4_emu_state[i].numPins = 0;                  // empty pin list
        if (dpro4_emu_state[i].pinlist != (WORD *)NULL)  // if one is alloc'd
            {
            free(dpro4_emu_state[i].pinlist);  // free it
            }
        dpro4_emu_state[i].pinlist = (WORD *)NULL;       // clear out pinlist pointer
        dpro4_emu_state[i].numPins = 0;                  // no pins on list
        dpro4_emu_state[i].pingroup = (PtrDproPG)NULL;   // clear out pingroup pointer
        dpro4_emu_state[i].active_chan = FALSE;          // we are disconnected
        dpro4_emu_state[i].wordSize = 8;                 // 8 bit default serial capture size
        dpro4_emu_state[i].histogram = FALSE;            // histogram defaults to off
        dpro4_emu_state[i].captmode = DPRO_Parallel;     // default parallel capture
        dpro4_emu_state[i].orientation = DPRO_LSB_First; // default LSB first

        init_capture_queue(&dpro4_emu_state[i].data_queue);
        }

    resetCPM(FULL_RESET);             // clear the CPM out

    sts = dpro4_emu_setup_hw(DPRO4_SETUP_ALL);  // reset the rest of the hw
    if (sts)
        {
        printf("Error in init_dpro4_state(): status from dpro4_emu_setup_hw: %d\n", sts);

        flush_dpro4_data();

        // return error code to dpro driver
        send_error(DPRO4EMU_ERROR_STS, sts);
        return;
        }
    }   


/*-h- void dpro4_set_hw_info(void)
**
** Fills in the dpro4_emu_hw_info table of hardware settings per dpro channel.
*/
void dpro4_set_hw_info(void)
    {
    LWORD mem_offset;

    // note we don't actually use index = 0, chans start at 1

    /*
    ** DPRO_SET_A_LOW info (chan 1, pins 0-63)
    */
    dpro4_emu_hw_info[1].address_cont = DPRO_ADRC_A;
    dpro4_emu_hw_info[1].data_cont = DPRO_DATAC_LOW;

    /*
    ** DPRO_SET_A_HIGH info (chan 2, pins 64-127)
    */
    dpro4_emu_hw_info[2].address_cont = DPRO_ADRC_A;
    dpro4_emu_hw_info[2].data_cont = DPRO_DATAC_HIGH;

    /*
    ** DPRO_SET_B_LOW info (chan 3, pins 0-63)
    */
    dpro4_emu_hw_info[3].address_cont = DPRO_ADRC_B;
    dpro4_emu_hw_info[3].data_cont = DPRO_DATAC_LOW;

    /*
    ** DPRO_SET_B_HIGH info (chan 4, pins 64-127)
    */
    dpro4_emu_hw_info[4].address_cont = DPRO_ADRC_B;
    dpro4_emu_hw_info[4].data_cont = DPRO_DATAC_HIGH;

    /*
    ** loop through filling in the rest of the settings
    */
    for (WORD chan = 1; chan <= NUM_DPRO4_CHANS; chan++)
        {
        // for now, we only support 1 ser capture per bank, so we always use lower half,
        // but leave this mem pos stuff in place so it'll be easier to change later.
        dpro4_emu_hw_info[chan].mempos = DPRO_LOWER_HALF_CMEM; 
        // see SetCaptureInfo() for more details on the calculation of mem_offset
        mem_offset = dpro4_emu_hw_info[chan].mempos * MMEM.MemorySize();

#if defined(TMS) && !defined(TMS_SIM)
        // set up mem addr for main mem bank
        dpro4_emu_hw_info[chan].memory_address[0] = (LWORD)evMMEMADDR(dpro4_emu_hw_info[chan].address_cont,
                                                                 dpro4_emu_hw_info[chan].data_cont,
                                                                 mem_offset);
        // set up mem addr for alt mem bank
        dpro4_emu_hw_info[chan].memory_address[1] = (LWORD)evMMEMADDR((dpro4_emu_hw_info[chan].address_cont+1),
                                                                 dpro4_emu_hw_info[chan].data_cont,
                                                                 mem_offset);
        //printf("  memory_address[0] = 0x%lx    memory_address[1] = 0x%lx\n",
        //       dpro4_emu_hw_info[chan].memory_address[0], dpro4_emu_hw_info[chan].memory_address[1]);
#else 
        dpro4_emu_hw_info[chan].memory_address[0] = 0;
        dpro4_emu_hw_info[chan].memory_address[1] = 0;
#endif  /* #if defined(TMS) && !defined(TMS_SIM) */

        // calulate 'instance' number used by hw setup routine
        dpro4_emu_hw_info[chan].instance = ((dpro4_emu_hw_info[chan].address_cont * 4) & 8) +
            ((dpro4_emu_hw_info[chan].data_cont * 4) & 4) + (dpro4_emu_hw_info[chan].mempos & 3);
        }

    DBG_DPRO4_PREP(printf("DPRO_SET_A_LOW instance: %d\n", dpro4_emu_hw_info[1].instance));
    DBG_DPRO4_PREP(printf("DPRO_SET_A_HIGH instance: %d\n", dpro4_emu_hw_info[2].instance));
    DBG_DPRO4_PREP(printf("DPRO_SET_B_LOW instance: %d\n", dpro4_emu_hw_info[3].instance));
    DBG_DPRO4_PREP(printf("DPRO_SET_B_HIGH instance: %d\n", dpro4_emu_hw_info[4].instance));
    }




