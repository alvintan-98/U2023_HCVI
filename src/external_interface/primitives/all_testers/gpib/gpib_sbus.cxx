////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Module:  gpib_sbus.cxx
//
//  Created: JMD 03/30/98
//
//  Purpose:
//
//  History:
//    2008-02-21 m.holman
//      - Make ibdev use board index (was using descriptor which crashes GNU GPIB).
//      - Fix infinite loop in serial_poll.
//      - Change strcpy to memcpy in get_data & send_data to allow for binary data (w/ embedded NULs). 
//      - Make UHIB init only happen if it actually finds it at the given address (5). We
//        should search for it but no time for that now.
//      - Add ibnotify callback methodology for processing SRQ in Linux.
//    2008-06-03 m.holman
//      - Add support for using alternate gpib card for EIMs via options file setting prober_handler_bus.
//    2009-01-29 m.holman
//      - Split notification mutex into separate read/write mutexes (SPR 124164).
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <gpib.hxx>

#include "gpib_wrapper.h"
#include <ltx_gpib.hxx>
#include <fcntl.h>  // fcntl
#include <stdlib.h> // atoi
#include <ctype.h>  // isalpha
#include <errnotxt.hxx>
#include <ctime> // for struct timeval & time functions
#include <errno.h>

#ifdef __sun
#define SRQ_USE_SIGNALS
#endif


int notify_gpib_event(int fd, int code);
#define NOTIFY_GPIB_EVENT_REPLY_TIMEOUT { 5, 0 }
extern void ev_control_error_exit(const char *error_msg, const char* filename, int lineno);

struct eVt_sbus_sys_static     // GPIB global support object.  Must be static for all gpib objects.
{
    int         magic;
    int16       semaphore[ EV_SBUS_NUMBER_OF_GPIBS ];
    boolean     analyzer_on[ EV_SBUS_NUMBER_OF_GPIBS ];
};


eVt_sbus_sys_static* sbus_sys_static;                     // Pointer to global support

// note: static initializers must follow the size of EV_SBUS_NUMBER_OF_GPIBS
int eVt_gpib_sbus::gpibBoard[EV_SBUS_NUMBER_OF_GPIBS]    = {-1, -1};
int eVt_gpib_sbus::numGpib[EV_SBUS_NUMBER_OF_GPIBS]      = {0, 0};
// flag for srq_reinterrupt (see comments there and in init_device())
sig_atomic_t eVt_gpib_sbus::srq_pending[EV_SBUS_NUMBER_OF_GPIBS] = {0, 0};


// Note: defining SRQ_DEVICE_LEVEL will cause ibnotify to use RQS instead of SRQI.
// This requires autopolling which is disabled during board-level calls. 

#ifndef SRQ_USE_SIGNALS

#include <sys/socket.h> // socketpair

 /***************************************************************************
  This routine is called when a fatal UNIX system call occurred.
 **************************************************************************/
void ev_control_error_exit (const char *error_msg, const char *filename, int lineno)
{
    ev_error_handler (EV_ErrorData::C_FATAL, "EV_Control",
		      EV_ErrorData::UNIX_INTERNAL, error_msg, errno, filename, lineno);
}



int gpib_callback(int ud, int sta, int err, long cntl, void* data)
{
    TR_DEBUG4(EV_CONTROL, BIT_12, FALSE,  "gpib_callback: ud=%d, sta=0x%x, err=%d, cnt=%ld\n", ud, sta, err, cntl);
    gpib_callback_data_t* callback_data = static_cast<gpib_callback_data_t*>(data);
    if (sta & GPIB_ERR && err == EARM || (err == EDVR && cntl == IBNOTIFY_REARM_FAILED))
    {   ev_control_error_exit("gpib_callback: ibnotify rearm failed", __FILE__, __LINE__);
    }
    if (!callback_data)
    {   ev_control_error_exit("gpib_callback: callback_data == NULL", __FILE__, __LINE__);
    }
    ++(callback_data->flag);
    callback_data->sta = sta;
    callback_data->err = err;
    callback_data->cnt = cntl;

    if (notify_gpib_event(callback_data->fd[1], sta) < 0)
    {   // notify_gpib_event will have already printed error message
        callback_data->callback_errno = errno;
        //!!! need to report an error to user
    }
    TR_DEBUG1(EV_CONTROL, BIT_12, FALSE,  "gpib_callback: flag=%d (should be 0)\n", callback_data->flag);

    // return the mask to rearm the callback (mask of 0 disables)
    // I tried rearmming after the serial poll using ibnotify but the NI driver crashed.
    // Leave the rearm here in the callback. - jp
    return callback_data->mask;
}

#include <pthread.h>

pthread_mutex_t notify_gpib_wr_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t notify_gpib_rd_mutex = PTHREAD_MUTEX_INITIALIZER;

int notify_gpib_event(int fd, int code)
{
    // write notification value (makes select return)
    // the other end of the pipe (socketpair) is in EIM_ProcGpibDispatch in /vobs/src/exec/ghost/Foreman.cxx
    // send the short int ibsta value as two bytes (high-byte first)
    const int max_tries = 5;
    const size_t msg_len = 2;
    unsigned char buf[msg_len];
    buf[0] = (code >> 8) & 0xff;
    buf[1] = code & 0xff;
    const unsigned char* pw = buf;
    size_t size = msg_len;
    bool is_error = false;

    pthread_mutex_lock(&notify_gpib_wr_mutex);
    for (int tries = 0; tries < max_tries; ++tries)
    {
        int nbytes = write(fd, pw, size);

        if (nbytes >= 0)
        {   if (nbytes > size) { ev_control_error_exit("notify_gpib_event: write returned invalid data", __FILE__, __LINE__); }
            size -= static_cast<size_t>(nbytes);
            if (size == 0) { break; } // ok
            pw += nbytes;
            continue;
        }
        // an error occured
        if (errno == EINTR || errno == EAGAIN) { continue; }
        TR_DEBUG2(EV_CONTROL, BIT_12, FALSE,  "notify_gpib_event: Error writing notification: fd=%d, errno=%s\n", fd, strerrno());
        if (errno == ENOSPC || errno == EIO)
        {   sleep(1); // we really want this to work so wait before retrying
            continue;
        }
        fprintf(stderr, "notify_gpib_event: Unrecoverable error writing notification: fd=%d, errno=%s\n", fd, strerrno());
        is_error = true;
        break;
    }
    pthread_mutex_unlock(&notify_gpib_wr_mutex);

    if (is_error) { return -1; }

    if (code == 0)
    {   // special case: do not wait for reply, the other end recognizes this case and does not
        // reply when the code is 0, but it does invoke the interrupt routine (EIM input function)
        return 0;
    }
    // wait for reply - It is important to wait for the reply because returning immediately without
    // doing a serial poll in the case of an SRQ notification will result in a tight loop where this
    // callback will be immediately called again. This will happen many times causing the other end
    // to call the EIM input function many times when it eventually gets some CPU time.
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);
    for (;;)
    {   // don't care about writefds and exceptfds
        struct timeval tv = NOTIFY_GPIB_EVENT_REPLY_TIMEOUT;
        int rc = select(fd+1, &readfds, NULL, NULL, &tv);
        if (rc >= 0) { break; }
        if (errno == EINTR) { continue; }
        fprintf(stderr, "notify_gpib_event: Error in select - waiting for reply: fd=%d, errno=%s\n", fd, strerrno());
        return -1;
    }

    // check for reply or timeout
    if (FD_ISSET(fd, &readfds))
    {    // something was written from the other end
        unsigned char reply; // for now, just one char we don't look at but the code is generalized
        unsigned char* pr = &reply;
        size_t size = sizeof(reply);

        pthread_mutex_lock(&notify_gpib_rd_mutex);
        for (;;)
        {   int nbytes = read(fd, pr, size);
            if (nbytes >= 0)
            {   if (nbytes > size) { ev_control_error_exit("notify_gpib_event: read returned invalid data", __FILE__, __LINE__); }
                size -= static_cast<size_t>(nbytes);
                if (size == 0) { break; } // ok
                pr += nbytes;
                continue;
            }
            // an error occured
            if (errno == EINTR || errno == EAGAIN) { continue; }
            fprintf(stderr, "notify_gpib_event: Error reading reply: fd=%d, errno=%s\n", fd, strerrno());
            is_error = true;
            break;
        }
        pthread_mutex_unlock(&notify_gpib_rd_mutex);

        if (is_error) { return -1; }
    }
    else // timeout
    {   fprintf(stderr, "notify_gpib_event: Timed out reading reply\n");
        return -1;
    }

    return 0;
}
#endif // !SRQ_USE_SIGNALS



//*** get_semaphore **********************************************************************************************************//

static boolean
get_semaphore (int& gpib_number,
               int& status,
               eVt_gpib_support* support,
               eVt_sbus_sys_static* sys_static )
{   // get_semaphore
    if (support->have_semaphore)
        return (TRUE);  // already have the semaphore

First_Check :
    if (sys_static->semaphore[gpib_number] > 0)
    {   // the semaphore is immediately available
        sys_static->semaphore[gpib_number] -= 1;
    }
    else
    {   // not available; start timer and periodically check
        const eVt_time poll_time = 1.0; // wait this amount of time between checking for semaphore

        eVt_time quitting_time = eV_timer::now () + support->semaphore_time; // this will be quitting time
        do
        {   // wait for semaphore to be available
            if (sys_static->semaphore[gpib_number] > 0)
            {   // the semaphore is now available
                sys_static->semaphore[gpib_number] -= 1;
                break; // get out of the do loop
            }
            else
            {   // need to wait some more
                eV_timer::delay (poll_time);
                if (eV_timer::now () >= quitting_time)
                {   // timeout occurred
                    status = gpib_sem_not_available_err;
                    return (FALSE);
                }
            }
        } // wait for semaphore to be available
        while (TRUE);
    } // not available; start timer and periodically check

    // Now check to make sure this was uninterrupted
    if (sys_static->semaphore[gpib_number] < 0)
    {   // this was interrupted
        sys_static->semaphore[gpib_number] += 1; // undo the decrement done
        goto First_Check;                        // go back and wait again
    }
    else
    {   // all is fine
        support->have_semaphore = TRUE;
        return (TRUE);
    }
} // get_semaphore


//*** release_semaphore ******************************************************************************************************//

static void
release_semaphore (int& gpib_number,
                   eVt_gpib_support* support,
                   eVt_sbus_sys_static* sys_static )
{
    if (support->have_semaphore)
    {
        support->have_semaphore = FALSE;
        sys_static->semaphore[gpib_number] += 1;
    }
}





//****************************************************************************************************************************//
//*** Private Member Functions ***********************************************************************************************//
//****************************************************************************************************************************//


//*** eVt_gpib_sbus::interface_clear **********************************************************************************************//

void
eVt_gpib_sbus::interface_clear (void)
{
    SendIFC(gpib_number);
    is_there_an_error();
}



//*** eVt_gpib_sbus::invalid_address **********************************************************************************************//

int
eVt_gpib_sbus::invalid_address (int address)
{
    if ( debug ) {
        fprintf( stdout, "   address = %d\n", address );
        fflush( stdout );
    }
    int bad_address = (int) ( (address < 0) ||
                                     (address > EV_SBUS_GPIB_ADDRESS_MAX));
    if (bad_address)
        status = gpib_address_out_of_range_err;
    return (bad_address);
}




//*** eVt_gpib_sbus::wait_for_gpib ************************************************************************************************//

int
eVt_gpib_sbus::wait_for_gpib (unsigned32, unsigned8, unsigned8&)
{
    return ev_False;
}


void
eVt_gpib_sbus::write_byte (unsigned32, int, unsigned8)
{
}


unsigned8
eVt_gpib_sbus::read_byte  (unsigned32, int)
{
    return 0;
}


int
eVt_gpib_sbus::init_controller()
{
    if (gpibBoard[gpib_number] < 0) {
        gpibBoard[gpib_number] = ibfind(gpibName);
        if (gpibBoard[gpib_number] < 0) {
            fprintf(stderr, "ERROR: ibfind failed for %s\n", EV_NS(gpibName));
            return -1;
        }
	// NI 2.5.4 needs ibonl to disable autopoll but it resets the gpib board os comment it out..
	// NI 2.5.1 doesn't need ibonl to disable autopoll.
	int sta;
	sta = ibconfig(gpibBoard[gpib_number], IbcSC, 1); // become active controller.
	//	sta = ibrsc(gpibBoard[gpib_number], 1); // become active controller.
        if (sta & GPIB_ERR) {
            fprintf(stderr, "ERROR: ibrsc failed for %s\n", EV_NS(gpibName));
            return -1;
        }
        sta = ibsic(gpibBoard[gpib_number]); // set IFC to become CIC.
        if (sta & GPIB_ERR) {
            fprintf(stderr, "ERROR: ibsic failed for %s\n", EV_NS(gpibName));    //SPR 161389
            return -1;
        }

	//setup configuration for the ib driver used for the gpib card
	//	ibtmo(gpibBoard[gpib_number], T10s);  
	ibconfig(gpibBoard[gpib_number], IbcTMO, T10s);  //disable auto serial polling
	ibconfig(gpibBoard[gpib_number], IbcAUTOPOLL, 0);  //disable auto serial polling
	ibconfig(gpibBoard[gpib_number], IbcTIMING, 1);    //set timing to normal
	is_there_an_error();
    }
    return  1;
}

int
eVt_gpib_sbus::init_device()
{
    // Save the SRQ line state for srq_reinterrupt because some part of
    // initialization clears the SRQ line. Placing the test SRQ here results in
    // more checks than we need but ensures that we do not miss the fact that the
    // line was active. Other locations may get false negatives since some commands
    // clear the bus and thus the SRQ line resulting in missed SRQs at startup.
    // The srq_pending flag must be static so that multiple instances of EIMs share
    // the flag information since EIMs may be instantiated and destroyed multiple times
    // during program load and EIM selection (default EIM, loading a different program
    // while one is loaded, EIM selection via optool, cex etc.). Not all EIMs will
    // continue to the end of the initialization if the connected device is not the one
    // expected, thus they will not perform the srq_reinterrupt typically located there.
    // For these reasons the srq_pending flag address is not passed to TestSRQ, but
    // instead a temporary is used so this routine never clears, but only sets the flag.
    // The srq_pending flag is only cleared by srq_reinterrupt. The setting of the atomic
    // type flag doesn't require a mutex, since setting the flag multiple times does no
    // harm and even though a race is possible when srq_reinterrupt clears the flag, at
    // that point it has already done its job.
    short is_srq = 0;
    TestSRQ(gpib_number, &is_srq);
    if (is_srq) { srq_pending[gpib_number] = 1; }

    if (sbusDeviceDescriptor < 0) {
	// For Devices, Timeout is set to 1s, EOI enabled, EOS on CR.
        sbusDeviceDescriptor =  ibdev(gpib_number,default_address,NO_SAD,T1s,1,0x040A);
        if (sbusDeviceDescriptor < 0) {
            fprintf(stderr, "%s failed ibdev for device\n", EV_NS(devName));
            return -1;
        }
    }
    ibconfig(sbusDeviceDescriptor, IbcUnAddr, 1);  // unaddress device after each operation.
    return 1;    
}

int
eVt_gpib_sbus::create_global_support( void )
{
    // ************ Fix this when EPIF memory works
    static eVt_sbus_sys_static temporary_static;

    sbus_sys_static = &temporary_static;
   
    if (sbus_sys_static->magic != eV_gpib_global::kSbusSysStaticMagicNumber)
    {   // the static area has not yet been setup, do it now
        for (int gpib_num = 0; gpib_num < EV_SBUS_NUMBER_OF_GPIBS; gpib_num++)
        {   // initialize each static element
            sbus_sys_static->semaphore  [gpib_num] = 1;     // semaphore is available
            sbus_sys_static->analyzer_on[gpib_num] = FALSE; // analyzer is off
        }

        sbus_sys_static->magic = eV_gpib_global::kSbusSysStaticMagicNumber; // let future processes/objects know that static initialization is done
   }

   return ev_True;
}


//****************************************************************************************************************************//
//*** Public Member Functions ************************************************************************************************//
//****************************************************************************************************************************//


eVt_gpib_sbus::eVt_gpib_sbus( int addressIn, int headIn, void *methodIn ):
   eVt_gpib_base( eV_gpib_ph_bus, addressIn, headIn, methodIn )
{
    debug = 0;

    sbusDeviceDescriptor = -1;
    sbusDeviceNumber = -1;
    gpibName[0] = '\0';
    devName[0] = '\0';
    notify_pipe_fd[0] = -1;
    notify_pipe_fd[1] = -1;
    eoi_enable = -1;


    //int base_hwid = 0; // Hwid base.
    int number    = headIn - 1;  // there is only one GPIB port on the SBUS board
  
    // Set the number to the proper special case values
    //base_hwid = EV_INTR_HW_TYPE_SBUS_GPIB | EV_INTR_DEV_TYPE_GPIB;

    if ((number < 0) || (number > EV_SBUS_NUMBER_OF_GPIBS-1))
    {   // invalid gpib number specified
        status = gpib_bad_number_err;
        return;
    }

    gpib_number = number; // set internal gpib number (can be 0 or 1 depending on head).

    if (invalid_address (addressIn))
        return;

    create_global_support( );

    default_address = addressIn;
    sbusDeviceNumber = gpib_number*EV_SBUS_GPIB_DEVICES+default_address;

    // set the names for this object
    //spr:161388 - Klocwork (ABV.MEMBER)
    snprintf(gpibName, sizeof(gpibName), "gpib%d", gpib_number);
    //sprintf(gpibName, "gpib%d", gpib_number);
    snprintf(devName, sizeof(devName), "dev%d", sbusDeviceNumber);
    //sprintf(devName, "dev%d", sbusDeviceNumber);

    end_of_string_char = '\n';  // **** this should be set to what the hardware actually has
    status = gpib_ok_err;
  
    // initialize gpib board
    if (initialize() == FALSE)
        return;
  
    numGpib[gpib_number]++;  //increment the number of gpib objects.  The destructor needs this

    object_ok = TRUE; // We made it, the object is ok now

    clearInternalInstruments();

    if (methodIn != NULL)
    {   // The method pointer has been passed so register with the Interrupt Daemon.
        // register signals to invoke the method input function
#ifndef SRQ_USE_SIGNALS
        // create/set-up notification sockets for ibnotify
        // socketpair returns a full-duplex "stream" pipe (a UNIX domain socket)
        // with the two file descriptors returned in fd[0] and fd[1].
        if (socketpair(AF_UNIX, SOCK_STREAM, 0, notify_pipe_fd) == 0)
        {
            int fd = notify_pipe_fd[0];
            int flags = fcntl(fd, F_GETFL);
            if (flags >= 0)
            {   if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0)
                {   // need a real error routine!!!
                    fprintf(stderr, "eVt_gpib_sbus: Error getting pipe flags; errno=%s\n", strerrno());
                }
            }
            else
            {   // need a real error routine!!!
                fprintf(stderr, "eVt_gpib_sbus: Error setting pipe flags; errno=%s\n", strerrno());
            }
        }
        else
        {   // need a real error routine!!!
            fprintf(stderr, "eVt_gpib_sbus: Error creating pipe; errno=%s\n", strerrno());
            // this is a fatal error
            ev_control_error_exit("eVt_gpib_sbus: Error creating pipe", __FILE__, __LINE__);
        }
#endif // SRQ_USE_SIGNALS
    }
} // eVt_gpib_sbus::eVt_gpib_sbus



eVt_gpib_sbus::~eVt_gpib_sbus( )
{
    // set the Device descriptor back to -1.
  
    // There seems to be a problem where an interrupt can cause the Ultra
    // to reboot.  I think disabling interrupts and turning signals off
    // for interrupts will solve this.  jcp
    srq_enable(0);  // disable interrupts

#if defined (NEVER)  // Don't get rid of gpibBoard until the process goes away.
    numGpib[gpib_number]--;
    if (numGpib[gpib_number] == 0)
        gpibBoard[gpib_number] = -1;
#endif

    // release the device to offline
    ibonl (sbusDeviceDescriptor, 0);
    sbusDeviceDescriptor = -1;

    sbusDeviceNumber = -1;
    gpibName[0] = '\0';
    devName[0] = '\0';
#ifndef SRQ_USE_SIGNALS
    // Note: srq_enable must be set to false above to disable ibnotify
    // unregister the file descriptor (remove stream from server loop)
    if (notify_pipe_fd[0] >= 0)
    {   close(notify_pipe_fd[0]);
        close(notify_pipe_fd[1]);
    }
#endif
} // eVt_gpib_sbus::~eVt_gpib_sbus




//*** eVt_gpib_sbus::command ******************************************************************************************************//
void
eVt_gpib_sbus::command ( const char* data, int data_len)
{
    if ( debug ) {
        fprintf( stdout, "   command( %s, %d )\n", data, data_len );
        fflush( stdout );
    }
    if (!valid ())
        return;

    if (SUPPORT->simulate_mode)
        return;

    // get the semaphore so no other process can interfere
    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    // send the command out
#if defined (NEVER)
    ibcmd( gpibBoard[gpib_number], data, data_len );
    is_there_an_error( );
#endif

    // return the semaphore to be used by anyone else
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::command



//*** eVt_gpib_sbus::configure_for_listen *****************************************************************************************//
// configure_for_listen( )
//
// Configure the device at the given address to talk and set the
// device at address zero ( the GPIB board ) for listen.
//
void
eVt_gpib_sbus::configure_for_listen (int address)
{
    if (!valid ())
        return;

    if (invalid_address (address))
        return;

    if ( debug ) {
        fprintf( stdout, "   configure_for_listen( %d )\n", address );
        fflush( stdout );
    }
  
    if (SUPPORT->simulate_mode)
        return;

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    char cmds[2];
    cmds[0] = MTA(address);     // MTA
    cmds[1] = MLA(gpib_number); // MLA

    if ( debug ) {
        fprintf( stdout, "   ibcmd( 0, \"%c%c\", 2 )\n", cmds[0], cmds[1] );
        fflush( stdout );
    }
#if defined (NEVER)
    ibcmd( gpibBoard[gpib_number], cmds, 2 );  
    is_there_an_error( );
#endif
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::configure_for_listen




//*** eVt_gpib_sbus::configure_for_talk *******************************************************************************************//
// configure_for_talk( )
//
// Configure the device at the given address as a listener.  This sounds
// backwards I know.
void
eVt_gpib_sbus::configure_for_talk (int address)
{
    if (!valid ())
        return;

    if (invalid_address (address))
        return;

    if ( debug ) {
        fprintf( stdout, "   configure_for_talk( %d )\n", address );
        fflush( stdout );
    }
    if (SUPPORT->simulate_mode)
        return;

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    char cmds[2];
    cmds[0] = MTA(gpib_number); // MTA
    cmds[1] = MLA(address);     // MLA
  
    if ( debug ) {
        fprintf( stdout, "   ibcmd( 0, \"%c%c\", 2 )\n", cmds[0], cmds[1] );
        fflush( stdout );
    }
#if defined (NEVER)
    ibcmd( gpibBoard[gpib_number], cmds, 2 );  
    is_there_an_error( );
#endif
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::configure_for_talk



//*** eVt_gpib_sbus::eos_character ************************************************************************************************//
void
eVt_gpib_sbus::eos_character ( char eos_char )
{
    if (!valid ())
        return;

    if (SUPPORT->simulate_mode)
        return;

    if ( debug ) {
        fprintf( stdout, "   eos_character( ( 0x%1X ) )\n", eos_char );
        fflush( stdout );
    }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    end_of_string_char = eos_char; // set the objects value
   
    // program the SBUS GPIB board to terminate a read on detection
    // of the eos_char
    //ibeos( sbusDeviceDescriptor, (unsigned8) end_of_string_char | REOS );
    ibconfig(sbusDeviceDescriptor, IbcEOSrd, 1);
    ibconfig(sbusDeviceDescriptor, IbcEOSchar,  (unsigned8) end_of_string_char);
    is_there_an_error( );

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::eos_character



//*** eVt_gpib_sbus::get_data *****************************************************************************************************//
void
eVt_gpib_sbus::get_data (char* data, int& data_len, int max_data_len, int eoi_end)
{
    // msh: Removed the eoi_end ibeot code since it did nothing except cause problems by
    // interfering with the send EOI. The GPIB standard states that EOI terminates
    // messages regardless of anything else. Thus, ibeot only affects writes and should
    // never have been in the recieve side. All eoi_end does now is: if it is non-zero
    // the EOS char is not removed from the data buffer.

    if (!valid()) { return; }

    if (debug) {
        fprintf( stdout, "   get_data( (readData), (data_len), %d, eoi_end )\n", max_data_len );
        fflush( stdout );
    }
    if (max_data_len < 0)
    {   // bad data_len
        status = gpib_bad_data_length_err;
        return;
    }

    if (SUPPORT->simulate_mode)
    {   // simulate mode
        strcpy(data, " "); // return a single space character
        data_len = 1;
        return;
    }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static))
        return;

    if (debug) {
        if (eoi_end) fprintf( stdout, "   using END ( EOI signal ) to terminate read data stream\n" );
        else fprintf( stdout, "   using ( 0x%2X ) to terminate read data stream\n", end_of_string_char );
    }

    //create buffer to hold data
    if (max_data_len == 0)
        max_data_len = 1024;

    char* get_data_buffer = new char[max_data_len + 1];

    // read up to max_data_len chars
    if ( debug ) fprintf( stdout, "   ibrd( %d, &get_data_buffer, %d )\n",
                       sbusDeviceDescriptor, max_data_len );
    ibrd( sbusDeviceDescriptor, get_data_buffer, max_data_len );
    is_there_an_error( );  // check operation errors
    int temp_ibcnt = ThreadIbcnt();
    if (temp_ibcnt != 0)
    { //verify data was read into controller
        data_len = temp_ibcnt; 
        get_data_buffer[data_len] = '\0'; // null terminate the data
        if(debug) fprintf(stdout, "get_data_buffer: %s\n", get_data_buffer);  // jp
        if( (get_data_buffer[ data_len - 1 ] == end_of_string_char) && (!eoi_end) )
        {   // remove the terminating character from the data
            data_len -= 1;
            get_data_buffer[data_len] = '\0'; // replace the terminating character with nul
        }
        // use memcpy to allow for binary data w/ NULs (still copies the terminating NUL)
        memcpy(data, get_data_buffer, data_len+1); // copy data & NUL to buffer passed into function.
    } //verify data was read into controller
    delete [] get_data_buffer;

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::get_data




//*** eVt_gpib_sbus::initialize ***************************************************************************************************//
int
eVt_gpib_sbus::initialize (int my_address, char, eVt_time)
{
    // find device address
    if ((my_address != 0) && (my_address != default_address)) {
        fprintf(stderr, "ERROR eVt_gpib_sbus::initialize my_address=%d default_address=%d\n", my_address, default_address);
        return FALSE;
    }

    if (init_controller() == -1) {
        fprintf(stderr, "ERROR eVt_gpib_sbus::initialize init_controller failed\n"); 
        return FALSE;
    }

    return TRUE;
}



//*** eVt_gpib_sbus::listen *******************************************************************************************************//
void eVt_gpib_sbus::listen (int address,
                            char* data,
                            int& data_len,
                            int max_data_len,
                            int eoi_end)
{
    if (!valid ())
        return;

    if ( debug ) {
        fprintf( stdout, "   listen( %d, (readData), (data_len), %d, eoi_end )\n", address, max_data_len );
        fflush( stdout );
    }
  
    if (SUPPORT->simulate_mode)
    {   // simulate mode
        strcpy (data, " "); // return a single space character
        data_len = 1;
        return;
    }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    status = gpib_ok_err;
    untalk_unlisten ();
    configure_for_listen (address);
    if (status == 0)
    {   get_data (data, data_len, max_data_len, eoi_end);
    }

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::listen




//*** eVt_gpib_sbus::remote_enable ************************************************************************************************//
void
eVt_gpib_sbus::remote_enable (int remote_enable_on)
{
    if( debug ) {
        fprintf( stdout, "   remote_enable( %5s )\n", EV_NS(BooleanName ((ev_boolean)remote_enable_on)) );
        fflush( stdout );
    }
    
    if (!valid ())
        return;

    if (SUPPORT->simulate_mode)
        return;

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    ibconfig(gpibBoard[gpib_number], IbcSRE, (remote_enable_on) ? 1 : 0);
    //    if (remote_enable_on)
    //       ibsre( gpibBoard[gpib_number], 1 );
    //    else
    //        ibsre( gpibBoard[gpib_number], 0 ); // Clear REN
    is_there_an_error( );

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::remote_enable



//*** eVt_gpib_sbus::send_data ****************************************************************************************************//
void
eVt_gpib_sbus::send_data (const char* data, int data_len, int eoi_end)
{
    if (!valid ())
        return;

    if ( debug ) {
        fprintf( stdout, "   send_data( ( %s ), %d, %d )\n", data, data_len, eoi_end); // msh: this will be ugly for binary data
        fflush( stdout );
    }

    if (data_len < 0)
    {   // bad data_len
        status = gpib_bad_data_length_err;
        return;
    }

    if (SUPPORT->simulate_mode)
        return;

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    if (eoi_end) {
        if (eoi_enable != eoi_end) {
            eoi_enable = eoi_end;
            ibconfig(sbusDeviceDescriptor, IbcEOT, 1 );
	    //            ibeot(sbusDeviceDescriptor, 1 );
        }
    }
    else {
        eos_character( end_of_string_char );  // terminate on EOS char
        if (eoi_enable != eoi_end) {
            eoi_enable = eoi_end;
            ibconfig(sbusDeviceDescriptor, IbcEOT, 0 );
	    //            ibeot(sbusDeviceDescriptor, 0 );
        }
    }
  
    if (data_len == 0)
        data_len = strlen(data);

    // append end_of_string character to data if needed.
    char* sbus_gpib_data = 0;
    if (!eoi_end) {
        sbus_gpib_data = new char[data_len + 2];
        memcpy(sbus_gpib_data, data, data_len);
        sbus_gpib_data[data_len++] = end_of_string_char;  // add EOS character
        sbus_gpib_data[data_len] = '\0';              // add string terminator
        data = sbus_gpib_data;
    }

    // write up to max_data_len chars
    if ( debug ) {
        fprintf( stdout, "   ibwrt( %d, ( %s ), %d )\n",sbusDeviceDescriptor , EV_NS(sbus_gpib_data), data_len );
    }
    status = gpib_ok_err;
    ibwrt( sbusDeviceDescriptor, (char *)data, (unsigned int)data_len );
    is_there_an_error( );  // check operation errors
    if (sbus_gpib_data) { delete [] sbus_gpib_data; }
  
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::send_data


//*** eVt_gpib_sbus::serial_poll************************************************************************************************//
int
eVt_gpib_sbus::serial_poll (int address, char& sp_status)
{
    sp_status = 0; // start out with zero in case there is an early return

    if (!valid ())
        return (FALSE);

    if ( debug ) {
        fprintf( stdout, "   serial_poll( %d, (sp_status) )\n", address );
        fflush( stdout );
    }

    if (invalid_address (address))
        return (FALSE);

    if (SUPPORT->simulate_mode)
    {   // simulate mode
        sp_status = '\0';
        return (FALSE);
    }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return (FALSE);

    // Here's a little thing to clear the serial poll register on the gpib card
    // It turns out that for every SRQ that comes in, a rsp needs to be done.
    // There's a case with the ICS box that multiple SRQs can come in with 1
    // test start.  This will clear all srqs and then continue.
    // open-source GPIB driver leaves value unchanged on error resulting in infinite loop
    // if temp_status is preset to 0x40 as it was
    char temp_status = 0;
    for (int ser_count = 0;; ++ser_count)
    {
        status = gpib_ok_err;
	ibrsp(sbusDeviceDescriptor, &temp_status);
        is_there_an_error();
        if (ser_count == 0 || temp_status & SRQ_BIT)
        {   sp_status |= temp_status;
        }
        if (!(temp_status & SRQ_BIT)) { break; }
    }
    --callback_data.flag;

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );

    if ( debug ) {
        fprintf( stdout, "serial_poll: sp_status = ( 0%x )\n", sp_status );
        fflush( stdout );
    }
    return (int) (sp_status & SRQ_BIT);
} // eVt_gpib_sbus::serial_poll



//*** eVt_gpib_sbus::single_serial_poll************************************************************************************************//
int
eVt_gpib_sbus::single_serial_poll (int address, char& sp_status)
{
    sp_status = 0; // start out with zero in case there is an early return

    if (!valid ())
        return (FALSE);

    if ( debug ) {
        fprintf( stdout, "   serial_poll( %d, (sp_status) )\n", address );
        fflush( stdout );
    }

    if (invalid_address (address))
        return (FALSE);

    if (SUPPORT->simulate_mode)
    {   // simulate mode
        sp_status = '\0';
        return (FALSE);
    }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return (FALSE);

    // Read the srqbyte of the gpib
    ibrsp( sbusDeviceDescriptor, &sp_status );
    --callback_data.flag;
   
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );

    if ( debug ) {
        fprintf( stdout, "serial_poll: sp_status = ( 0%x )\n", sp_status );
        fflush( stdout );
    }
    return ((int) (sp_status & SRQ_BIT));
} // eVt_gpib_sbus::single_serial_poll



//*** eVt_gpib_sbus::srq_enable ***************************************************************************************************//
void
eVt_gpib_sbus::srq_enable (int srq_interrupts_on)
{
    if ( debug )
    {   fprintf( stdout, "   srq_enable( %5s )\n", EV_NS(BooleanName ((ev_boolean)srq_interrupts_on)) );
        fflush( stdout );
    }
    if (!valid()) { return; }

    if (SUPPORT->simulate_mode) { return; }

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

#ifdef SRQ_USE_SIGNALS
    if (srq_interrupts_on)
    {
        int sigNum = ((gpib_number+1) == 1 ? SIGUSR1 : SIGUSR2);
        ibconfig(gpibBoard[gpib_number], IbcSignalNumber, sigNum); //set signal
        ibconfig(gpibBoard[gpib_number], IbcIRQ, 1);  // Enable SRQ interupts
        ibsgnl(gpibBoard[gpib_number], SRQI);
    }
    else
    {
        ibconfig(gpibBoard[gpib_number], IbcIRQ, 0);  // Disable SRQ interrupts
        ibsgnl(gpibBoard[gpib_number], 0);
    }
#else

#endif // SRQ_USE_SIGNALS

    is_there_an_error( );

    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
} // eVt_gpib_sbus::srq_enable



//*** eVt_gpib_sbus::srq_reinterrupt **********************************************************************************************//
void
eVt_gpib_sbus::srq_reinterrupt ()
{
    // check to see if the SRQ line is still high.  If it is then 
    // tell foreman it's high so foreman can deliver the interrupt.
    short is_srq = 0;
    TestSRQ(gpib_number, &is_srq);
    if (ThreadIbsta() & GPIB_ERR)
    {   fprintf(stderr, "ERROR srq_reinterrrupt iberr=%s\n", gpib_error_code_name(ThreadIberr()));
    }
    if (is_srq || srq_pending[gpib_number])
    {   // SRQ line is (or was) asserted
        // if SRQ was previously asserted but subsequently cleared before this routine was
        // called the srq_pending flag will be set
        if (srq_pending[gpib_number] > 0) { srq_pending[gpib_number] = 0; }
#ifdef SRQ_USE_SIGNALS
        kill(getpid(),(gpib_number+1==1)? SIGUSR1 : SIGUSR2); //pass 1 or 2 for head.
#else
        // Note: Calling notify_gpib_event() from within an EIM input function deadlocks 
	    // waiting for the reply until it times-out (since it is in the same thread), so
        // use a code of 0 which provokes no reply. 
	    notify_gpib_event(notify_pipe_fd[1], 0);
#endif
    }
}



//*** eVt_gpib_sbus::talk *********************************************************************************************************//
void eVt_gpib_sbus::talk (int address,
                          const char* data,
                          int data_len,
                          int eoi_end)
{
    if (!valid ())
        return;
    if ( debug ) {
        fprintf( stdout, "   talk( %d, (writeData), %d, eoi_end )\n", address, data_len );
        fflush( stdout );
    }

    if (SUPPORT->simulate_mode)
        return;

    if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
        return;

    status = gpib_ok_err;
    untalk_unlisten ();
    configure_for_talk (address);
    if (status == 0)
    {   send_data (data, data_len, eoi_end);
    }
    release_semaphore (gpib_number, SUPPORT, sbus_sys_static );
}



//*** eVt_gpib_sbus::untalk_unlisten **********************************************************************************************//
void
eVt_gpib_sbus::untalk_unlisten (void)
{
    if ( debug ) {
        fprintf( stdout, "   untalk_unlisten( )\n" );
        fflush( stdout );
    }
#if defined (NEVER)
    command( "?_", 2 );
    is_there_an_error( );
#endif
}


//
// Checks the status to see if any errors or a
// timeout occurred.
//
const int
eVt_gpib_sbus::is_there_an_error( void )
{
   //boolean  errorFlag = FALSE;
   if ( debug ) {
      fprintf( stdout, "   ibsta = ( 0x%8X )\n", ThreadIbsta() );
      fprintf( stdout, "   iberr = ( 0x%8X )\n", ThreadIberr() );
      fprintf( stdout, "   ibcnt = %10d( 0x%8X )\n", ThreadIbcnt(), ThreadIbcnt() );
      fflush( stdout );
   }
   // check for error(s)
   if ( ThreadIbsta() & GPIB_ERR )
   {
      //errorFlag = TRUE;
      switch (ThreadIberr())
      {
         case EDVR: status = gpib_UNIX_err; break;
         case ECIC: status = gpib_GPIB_not_CIC_err; break;
         case ENOL: status = gpib_write_handshake_err; break;
         case EADR: status = gpib_address_out_of_range_err; break;
         case EARG: status = gpib_invalid_arguement_err; break;
         case ESAC: status = gpib_GPIB_board_not_system_controller_err; break;
         case EABO: status = gpib_timeout_err; break;
         case ENEB: status = gpib_invalid_GPIB_board_err; break;
         case EDMA: status = gpib_DMA_hardware_err; break;
         case EOIP: status = gpib_invalid_operation_err; break;
         case ECAP: status = gpib_invalid_operation_err; break;
         case EFSO: status = gpib_filesystem_err; break;
         case EBUS: status = gpib_GPIB_bus_err; break;
         case ESTB: status = gpib_serial_poll_overflow_err; break;
         case ESRQ: status = gpib_SRQ_stuck_on__err; break;
         case ETAB: status = gpib_table_problem_err; break;
         default  : status = gpib_unknown_err; break;
      };
   }
   else status = gpib_ok_err;

   // check for timeout
   if ( ThreadIbsta() & TIMO ) {
      //errorFlag = TRUE;
      status = gpib_timeout_err;
   }

   if ( debug ) {
      int tmp;
      error( tmp, NULL );
   }

   return status;
}




// this is a bad function since it writes to an external buffer of unknown size
// the class should maintain its own error string buffer and provide access
int 
eVt_gpib_sbus::error(int& code, char* text, int clear)
{
  status = is_there_an_error();

  boolean bad_status = (boolean)(status != gpib_ok_err);
  code = status;

    if (text)
    {   static const size_t text_size = BUFSIZ;
        if (gpibBoard[gpib_number] >= 0)
        {   int n = snprintf(text, text_size, "GPIB %s%s",
                (ThreadIbsta() & TIMO ? "TIMEOUT - " : ""),
                (ThreadIbsta() & GPIB_ERR  ? gpib_error_string(ThreadIberr()) : "OK"));
            if (ThreadIbsta() & GPIB_ERR && ThreadIberr() == EDVR && n > 0 && n < text_size)
            {   snprintf(&text[n], text_size - n, " errno=%s", strerrno());
            }
        }
        else
        {   snprintf(text, text_size, "GPIB device gpib%d not initialized", gpib_number);
        }
    }

    if (clear) { status = gpib_ok_err; }
    
  return bad_status;
}



void eVt_gpib_sbus::Display()
{
    fprintf(stderr, "gpibBoardName: %s gpib board descriptor = %d\n", EV_NS(gpibName), gpibBoard[gpib_number]);
    fprintf(stderr, "gpibDeviceName: %s gpib device descriptor = %d\n", EV_NS(devName), sbusDeviceDescriptor);
}



int
eVt_gpib_sbus::GetConfig( int address, int option )
{
    if (!valid ())
      return 0;

   if (invalid_address (address))
      return 0;

   if( debug ) {
      fprintf( stdout, "   GetConfig( %d, %d, (configData) )\n",
               address,
               option );
      fflush( stdout );
   }
   if (SUPPORT->simulate_mode)
      return 0;

   if (!get_semaphore (gpib_number, status, SUPPORT, sbus_sys_static ))
      return 0;

   int configData;
   ibask( sbusDeviceDescriptor, option, &configData );
   is_there_an_error( );

   release_semaphore (gpib_number, SUPPORT, sbus_sys_static );

   return configData;
}



void 
eVt_gpib_sbus::timeout(eVt_time time)
{
    int timeout_code = gpib_sec_to_timeout_code(time, T1000s);
    // !!! this should really only affect the device but that requires changing
    // other functions to do device-level reads etc. (making configure_for_talk
    // etc. redundant).
    ibconfig(gpibBoard[gpib_number], IbcTMO, timeout_code);
    //    ibtmo(gpibBoard[gpib_number], timeout_code);
}



// This function is used to clear instruments used by EIMs that 
// are fixed inside the tester.  Since EIMs use SRQs if an instrument
// is left with an SRQ pending and no EIM to service it then the 
// other EIMs won't work correctly.  
// Prior to the UHIB all EIM equipment was disconnected from the
// tester when not in use.  Now the UHIB stays connected and can 
// be a problem.
// This function will clear the SRQ from the UHIB and other
// gpib instruments that are added to the tester for prober/handler
// support.
void 
eVt_gpib_sbus::clearInternalInstruments()
{
    static bool cleared_instruments = false;
    if (cleared_instruments == false) {

	// clear the UHIB of SRQ and the latches
	const int UHIB_ADDRESS = 5;

	// first get the address of the UHIB
	int uhib_addr = UHIB_ADDRESS + gpib_number;
	sbusDeviceDescriptor = ibdev(gpib_number, uhib_addr, NO_SAD, T300ms, 1, 0);
	ibconfig(sbusDeviceDescriptor, IbcUnAddr, 1);  // unaddress device after each operation.
    
	// check if the UHIB is at this address
	int data_len;
	char listen_data[BUFSIZ];
	listen_data[0] = '\0';
	talk(uhib_addr, "*IDN?");
	if (!(ThreadIbsta() & GPIB_ERR))
	{   // typical response: "LTX Corp., 4803A-F30818M, S/N 506116, Rev 03.09 Ver 99.11.09"
	    listen(uhib_addr, listen_data, data_len);
	    if (!(ThreadIbsta() & GPIB_ERR) && strstr(listen_data, "F30818"))
	    {   // clear the latches of the UHIB and then issue a serial_poll
		talk(uhib_addr, "RstEDR 1; RstEDR 2; RstEDR 3; RstEDR 4; *CLS");
		char temp_val = 0;
		serial_poll(uhib_addr, temp_val);
		// reset uhib device offline
		ibonl(sbusDeviceDescriptor, 0);
		cleared_instruments = true;  // Don't need to clear internal instruments again.
	    }
	}
	sbusDeviceDescriptor = -1;
    }

    // now reinitialize the correct device for this object
    init_device();
}


