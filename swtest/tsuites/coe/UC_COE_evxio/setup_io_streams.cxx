//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// 
//  setup_io_streams.cxx  --  This program will demonstrate the I/O
//                       capabilities from an external program, e.g., test methods.
//                       This program will ask a question to the user, that
//                       will be displayed in the Dataviewer etc. and the
//                       user's response will be read and printed in this program.
//
//
//
//  In order to compile 
//  1. ct setview myview.
//  2. cd /vobs/swtest/tsuites/coe/cd UC_COE_evxio
//  3. ct co -nc makefile
//  4. cp ~/operator_tool_test/setup_io_streams.cxx .
//  5. cp ~/operator_tool_test/setup_io_streams_makefile makefile
//  6. /user/tools/bin/ltx_make -pred -dir top,sun
//  7. if done, ct unco makefile.
//
//
//  Revision History:
//
//  96-06-17  rek  updated to include Jeff's send xtended message code
//  99-06-10  rek   Created
//////////////////////////////////////////////////////////////////////

// Note: setup_io_streams is now automatically compiled and installed for each build,
// so no need to build locally.

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

#include "include/ltx_std.h"
#include "include/util.h"
#include "include/sock_ipc.hxx"
#include "include/ltx_services.h"
#include "include/cmds.h"
#include "include/nic_subs.h" // Needed for reply_needed(), format_dsp_hdr()
#include "mtplib/mtbf_log.hxx"
#include "mtplib/evxio_client.hxx"
#include "include/evxio.hxx"
#include "evxa/EVXA.hxx"
#include "evxa/ProgramControl.hxx"
#include "evxa/TesterConnection.hxx"
#include "evxa/TestheadConnection.hxx"
#include "evxa/StateNotification.hxx"
#include "evxa/EVX_Types.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"

////////// Enums, consts, and #defs
#define MAX_LOG_LINE 128
#define LOG_FNAME    "/tmp/setup_io_streams_test"


SOCK_IPC     nicifSock;
STS          sts;
char         testerName[BUFSIZ]="";
WORD         head = 1;
char         hd[2] = "1";
LTXService   service = eNicif;

EVXIO_CLIENT       *client;
ProgramControl     *program;
TestheadConnection *thcxn;
//StNtfyEvxioTst     *stnot;
FILE               *logFP = NULL;

char testString[MAX_MBUF]; //memory for IO_WRITE_T * overlay 

///////// Prototypes:
void setDefaults();
void writeStreams(TestheadConnection&, long unsigned int, char*, char*);
static void sendExtendedMessage(char*);
static BOOL sendFile(SOCK_IPC *tstipc, DSP_MSG *omsg, TEXT *file_name,
                     HEAD_SET_TYPE head, STS *sts);
void connectToNicif(void);

const int SIZE = 1024;

int timeout;
char programName[SIZE];


int main(int argc, char **argv)
    {
    EVXAStatus status;
    
    setDefaults();

    logFP=openLog(LOG_FNAME);
    
    connectToNicif();
    
    // Create a connection to a tester.
    TestheadConnection th(testerName, head, 10);
    if (th.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TestheadConnection constructor:\n%s\n",
                th.getStatusBuffer());
        exit(1);
        }

    // add check of argc to avoid SIGSEGV
    if (argc < 2)
        {
        fprintf(stderr, "Error: at least one argument is needed.\n");
        exit(1);
        }
    
    if (strcmp(argv[1],"6") == 0)
       {
        //call the readln() method and pass in the prompt, size of the reply buffer and
        //the reply buffer.
    
        //first allocate the reply buffer
        char reply[SIZE];
        status = th.readln("Test 6 stdin - ",SIZE,reply);
    
        if (status != EVXA::OK)
	  fprintf(stderr, "Error in TestheadConnection::readln(): %s\n", th.getStatusBuffer());
        else
	  fprintf(stdout, "Reply: %s\n",reply);
        }
    else if (strcmp(argv[1],"5") == 0)
        {
        if(argc < 3)
            {
            fprintf(stderr, "Error: file name expected after argument 5\n");
            exit(1);
            }
        sendExtendedMessage(argv[2]);
        }
    else
    	{
        // Write system streams    
        writeStreams(th,STDOUT,argv[1],"Test Method Stdout");    
        writeStreams(th,BOOTUP_MSG,argv[1],"Tester Boot-up Messages");    
        writeStreams(th,DLIST,argv[1],"Cadence Dlist");    
        writeStreams(th,STDERR,argv[1],"Test Method Stderr");    
        writeStreams(th,SUM,argv[1],"Summary");    
        writeStreams(th,WMAP,argv[1],"WaferMap");    
        writeStreams(th,CHRTZ,argv[1],"Characterization");    
        writeStreams(th,TRACE,argv[1],"Trace");    
        writeStreams(th,HWT,argv[1],"Hardware Tool");    
        writeStreams(th,STDHDR,argv[1],"stdhdr");    
        writeStreams(th,OCSOUT,argv[1],"ocs Display");    
//         writeStreams(th,EV_DLOG,argv[1],"Default Datalog");       
//         // Write dlog streams     
//         writeStreams(th,DLUSER0,argv[1],"Dlog0");    
//         writeStreams(th,DLUSER1,argv[1],"Dlog1");    
//         writeStreams(th,DLUSER2,argv[1],"Dlog2");    
//         writeStreams(th,DLUSER3,argv[1],"Dlog3");    
//         writeStreams(th,DLUSER4,argv[1],"Dlog4");    
//         writeStreams(th,DLUSER5,argv[1],"Dlog5");    
//         writeStreams(th,DLUSER6,argv[1],"Dlog6");    
//         writeStreams(th,DLUSER7,argv[1],"Dlog7");    
//         writeStreams(th,DLUSER8,argv[1],"Dlog8");    
//         writeStreams(th,DLUSER9,argv[1],"Dlog9");
	}
   
 }


void setDefaults()
    {
    uid_t uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    // Use the passwd info to set the tester name based on the user name.
    if (!passwd_info)
        {
        if (rc != 0)
            errno = rc;
        strcpy(testerName, "sim");
        }
    else
        {
        strcpy(testerName, passwd_info->pw_name);
        strcat(testerName, "_sim");
        }

    head = 1;
    timeout = 5;
    strcpy(programName, "");

    return;
    }

void writeStreams(TestheadConnection& th, long unsigned int stream_type, char* test_num, char* stream_text)
    {
    EVXAStatus status;
    char stream_string[80];
    
    sprintf(stream_string,"TEST %s %s stream\n",test_num, stream_text);
    status = th.writeln(stream_type,stream_string);
    if (status != EVXA::OK)
	fprintf(stderr, "Error in TestheadConnection::writeln(): %s\n", th.getStatusBuffer());
    
    return;
    }

static void sendExtendedMessage(char* message_name)
    {
    DSP_MSG dmsg;
    TEXT   fname[MAX_LOG_LINE];
    STS     sts;

    sprintf(fname,"%s",message_name);
    if (!sendFile(&nicifSock, &dmsg, fname, head, &sts))
          printf("Extended message attempt failed");
    }

static BOOL sendFile (SOCK_IPC      *tstipc,
                      DSP_MSG       *omsg,
                      TEXT          *file_name,
                      HEAD_SET_TYPE  head,
                      STS           *sts)
    {
    FILE        *fl;
    LCOUNT      len, dlen, clen; 
    BOOL        cmd_sent = FALSE;
    IO_WRITE_T  *iow;
    BYTE        *data_ptr;
    IPC_MSG     ipcmsg;
    
    fl = fopen(file_name, "r");
    if (!fl)
        {
        sts->error("Can't open file: %s\n", file_name);
        return(cmd_sent);
        }

    fseek (fl, 0, 2);
    clen = (ftell(fl));
    fseek (fl, 0, 0);

    // 1st omsg is unique so handle before we loop
    format_dsp_hdr ((DSP_HDR *)omsg, DEV_MAX, DEV_STDOUT, IO_WRITE, head,
                    STS_OK);
    // setup pointers
    iow       = (IO_WRITE_T *)omsg->data;
    iow->seek = 0;
    data_ptr  = (BYTE *)&iow->data;
    // 1st omsg will have an IO_WRITE_T so account for length
    len = sizeof(IO_WRITE_HDR);
    dlen = (clen > MAX_MBUF - sizeof(IO_WRITE_HDR))
        ? MAX_MBUF - sizeof(IO_WRITE_HDR) : clen;
    len += dlen;
    // read dlen of data into omsg
    fread (data_ptr, (INT)dlen, 1, fl);
    // set length of omsg
    omsg->len = len;
    // set eoc
    omsg->eoc = (clen > dlen) ? NO : YES;
    // decr clen by the amount of data read from file
    clen -= dlen;
    // send omsg
    ipcmsg.put_msg(tstipc, *omsg, *sts);
    // check if msg sent
    cmd_sent = (sts->ok()) ? TRUE : FALSE;
    if (!cmd_sent)// close up shop
        {
        fclose (fl);
        return(cmd_sent);
        }
    else // change cmd to CMD_DATA
        omsg->cmd = CMD_DATA;
    
    while (clen > 0) 
        {
        // set data_ptr to omsg->data; no need for iow
        data_ptr  = (BYTE *)omsg->data;        
        omsg->len = dlen = (clen > MAX_MBUF) ? MAX_MBUF : clen;
        omsg->eoc = (dlen < clen) ? NO : YES;
        // read len of data into omsg
        fread (data_ptr, (INT)dlen, 1, fl);
        // decr clen by the amount of data read from file
        clen -= dlen;
        // send omsg
        ipcmsg.put_msg(tstipc, *omsg, *sts);
        // check if msg sent
        cmd_sent = (sts->ok()) ? TRUE : FALSE;
        if (!cmd_sent)// close up shop
            {
            fclose (fl);
            return(cmd_sent);
            }        
        }
    // close up shop
    fclose (fl);
    return(cmd_sent);
    }

/////////////////////////////////////////////////////////////////////////////////////
//-h- static void connectToNicif(void)
//
// This function blocks until a connection is established
// with the nicif.
//
void connectToNicif(void)
    {
    sts.clear();
    nicifSock.setup(testerName, service, sts);
    if (!sts.ok())
        {        
        fprintf(stderr,"Error setting up socket: %s\n",sts.msg());
        printf("Exiting...\n");
        exit(1);
        }
    }//END connectToNicif

