//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio_test.cxx  --  
// 
//////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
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
#include "evxa/TestheadConnection.hxx"
#include "evxa/StateNotification.hxx"

////////// Enums, consts, and #defs
#define MAX_LOG_LINE 128

#define WAIT_TIME    20

#define XTND_FNAME   "./evxio_sqa_xtnd_dspmsg.txt"

#define LOG_FNAME    "/tmp/evxio_sqa_test"

enum OPERATION {ADD, REM};

////////// Classes:
class StNtfyEvxioTst : public StateNotification
    {
        int changeCount;
public:
        //Constructor
        StNtfyEvxioTst (FILE *FP, const TestheadConnection &thc)
            :StateNotification(thc)
        {
        if (FP) fp = FP;
        else fp = stderr;
        changeCount = 1;
        }
        //Following is the redefined virtual method.
        void streamChange(void)
        {
	fprintf(fp, "Received EVX_STREAM_CHANGE notification: %d\n", changeCount);
        changeCount++;
	}
        //variables
        FILE *fp;// file to write the st. notification confirmations to
    };

////////// Global Vars:  
SOCK_IPC     nicifSock;
STS          sts;
char         testerName[BUFSIZ]="";
WORD         head = 1;
char         hd[2] = "1";
LTXService   service = eNicif;

EVXIO_CLIENT       *client;
ProgramControl     *program;
TestheadConnection *thcxn;
StNtfyEvxioTst     *stnot;
FILE               *logFP = NULL;

char testString[MAX_MBUF]; //memory for IO_WRITE_T * overlay 

///////// Prototypes:
static void print_usage(void);
static void getArgs(int argc, char *argv[]);
static void connectToNicif(void);
static void createStdClients(void);
static char *streamToName(unsigned long int strm);
static int  generateMsg(IO_WRITE_T *iowrite, unsigned long int strm, char *string=NULL);
static int  modifyEvxioClientStrms(int clientNum, OPERATION op, unsigned long int strm);
static void getStNotif(void);
static BOOL sendFile(SOCK_IPC *tstipc, DSP_HDR *omsg, TEXT *file_name,
                     HEAD_SET_TYPE head, STS *sts);
static void waitForDVs(void);
static void testCaseOne(void);
static void testCaseTwo(void);
static void testCaseThree(void);
static void testCaseFour(void);
static void testCaseFive(void);
static void deleteAllClients(void);

//-h- void print_usage()
//
//	Prints help on  usage
//
static void print_usage(void)
    {
    fprintf(stderr, "USAGE: evxio_test [-t <tester_name>] [-hd <head_num>] \n");
    fprintf(stderr, "\n");
    fprintf(stderr, "  If invoked without any options,  it will connect to\n");
    fprintf(stderr, "  <user>_sim, head 1 and eNicif service.\n");
    }

/////////////////////////////////////////////////////////////////////////////////////
//-h- static void getArgs(int argc, char *argv[])
//
//  Parse the command-line arguments for the tester name.
//
static void getArgs(int argc, char *argv[])
    {
    for (argv++; --argc; argv++)
        {
        if (!strncmp(*argv, "-t", 2)) 
            {  
            strcpy(testerName, *(++argv));
            if(argc > 0) argc--;
            }
        else if (!strncmp(*argv, "-hd", 3))
            {
            strcpy(hd, *(++argv));
            head = atoi(hd);
            if(argc > 0) argc--;
            }
        else  // Unknown argument.
            {
            print_usage();
            exit(1);
            }
        }
    }//END getArgs

/////////////////////////////////////////////////////////////////////////////////////
//-h- static void connectToNicif(void)
//
// This function blocks until a connection is established
// with the nicif.
//
static void connectToNicif(void)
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

static void createStdClients(void)
    {
    EVXIO_CLIENT_MSG info;
    EVXAStatus status;
    char string[MAX_LOG_LINE];

    info.strm_list = ((ALLSTRMS | UDLOGS) & ~STDIN);// all streams except stdin
//#######################################################################    
    // type - printer
    info.io_type   = EV_IO_TYPE_PRINTER;
    sprintf(info.name, "evxio_sqa_printer");
    
    if ((program->addClient(info.name,info.io_type,DFLT_FLUSH,info.strm_list)) != EVXA::OK)
        {
        sprintf(string, "Error-%s: %s\n", info.name, thcxn->getStatusBuffer());
        if (logFP) fprintf(logFP, string);
        else       printf("%s",string);
        thcxn->clearStatus();
        }
//#######################################################################    
    // type - file
    info.io_type   = EV_IO_TYPE_FILE;
    sprintf(info.name, "/tmp/evxio_sqa_file");
    
    if ((program->addClient(info.name,info.io_type,DFLT_FLUSH,info.strm_list)) != EVXA::OK)
        {
        sprintf(string, "Error-%s: %s\n", info.name, thcxn->getStatusBuffer());
        if (logFP) fprintf(logFP, string);
        else       printf("%s",string);
        thcxn->clearStatus();
        }
//#######################################################################    
    // type - dataviewer
    info.io_type   = EV_IO_TYPE_DATAVIEWER;
    sprintf(info.name, "evxio_sqa_dv_2");
    
    if ((program->addClient(info.name,info.io_type,DFLT_FLUSH,info.strm_list)) != EVXA::OK)
        {
        sprintf(string, "Error-%s: %s\n", info.name, thcxn->getStatusBuffer());
        if (logFP) fprintf(logFP, string);
        else       printf("%s",string);
        thcxn->clearStatus();
        }
#ifdef OLDEVXIO
    else//start the dataviewer here
        {
        char *tool_1[9] = {"dataviewer",
                           "-tester",
                           testerName,
                           "-name",
                           info.name,
                           "-head",
                           hd,
                           "-uniconic",
                           NULL};

        if((status = EVXA::startTool(tool_1)) != EVXA::OK)
            {
            //write error message to log file
            sprintf(string, "Error-%s: %s\n", info.name, EVXA::codeString(status));
            if (logFP) fprintf(logFP, string);
            else       printf("%s",string);
            }
        }
#endif

    sleep(1);
    
//#######################################################################    
    // type - socket
    // routing table entries are created for socket(connection-oriented) type
    // clients upon reception of a connection message and are configured to
    // receive all streams by default.
    info.io_type   = EV_IO_TYPE_SOCKET;
    sprintf(info.name, "evxio_sqa_dv_1");
    sprintf(info.path, "dataviewer -uniconic -name %s -head %s", info.name, hd);
    if ((program->addClient(info.name,
                          info.io_type,
                          DFLT_FLUSH,
                          DFLT_STRM,
                          info.path)) != EVXA::OK)
        {
        sprintf(string, "Error-%s: %s\n", info.name, thcxn->getStatusBuffer());
        if (logFP) fprintf(logFP, string);
        else       printf("%s",string);
        thcxn->clearStatus();
        }
#ifdef OLDEVXIO
    char *tool_2[9] = {"dataviewer",
                       "-tester",
                       testerName,
                       "-name",
                       "evxio_sqa_dv_1",
                       "-head",
                       hd,
                       "-uniconic",
                       NULL};

    if((status = EVXA::startTool(tool_2)) != EVXA::OK)
        {
        //write error message to log file
        sprintf(string, "Error-%s: %s\n", info.name, EVXA::codeString(status));
        if (logFP) fprintf(logFP, string);
        else       printf("%s",string);
        }
#endif
    sleep(1);
    }//end createStdClients()

static char *streamToName(unsigned long int strm)
    {
    switch(strm)
        {
        case BOOTUP_MSG: return("Tester Boot-up Message");
        case DLIST:      return("Cadence Dlist");  
        case STDERR:     return("Test Method Stderr");
        case SUM:        return("Summary");
        case WMAP:       return("WaferMap");
        case CHRTZ:      return("Characterization");
        case TRACE:      return("Trace");
        case HWT:        return("Hardware Tool");
        case STDHDR:     return("Stdhdr");
        case OCSOUT:     return("OCS Out");
        case STDIN:      return("Stdin");
        case EV_DLOG:    return("Default Datalog");
        case DLUSER9:    return("User Dlog9");
        case DLUSER8:    return("User Dlog8");
        case DLUSER7:    return("User Dlog7");
        case DLUSER6:    return("User Dlog6");
        case DLUSER5:    return("User Dlog5");
        case DLUSER4:    return("User Dlog4");
        case DLUSER3:    return("User Dlog3");
        case DLUSER2:    return("User Dlog2");
        case DLUSER1:    return("User Dlog1");
        case DLUSER0:    return("User Dlog0");
        case STDOUT:     return("Test Method Stdout");
        default:         return("NON-EXISTENT STREAM");
        }
    }
    
static int generateMsg(IO_WRITE_T *iowrite, unsigned long int strm, char *string)
    {
    int size;
    static int test_no = 1;

    iowrite->seek = strm;
    if (string && *string)
        size = sprintf((char *)iowrite->data,
                       "%s",
                       string);
    else
        size = sprintf((char *)iowrite->data,
                       "TEST NO. %3d: Writing to the %s stream.\n",
                       test_no++,
                       streamToName(strm));
    return (size + sizeof(IO_WRITE_HDR));
    }

static int modifyEvxioClientStrms(int clientNum, OPERATION op, unsigned long int strm)
    {
    int mdfy_scsfl = NO;
    EVXIO_CLIENT_MSG msg;
    char string[MAX_LOG_LINE];
    int num_clients = thcxn->getNumClients();
    
    if (clientNum >= num_clients)
        {
        return(mdfy_scsfl);
        }
    // get client's info
    if ((thcxn->getClient(clientNum,
                          msg.name,
                          &msg.io_type,
                          &msg.flush_type,
                          &msg.strm_list)) == EVXA::OK)//if (sts.ok())
        {
        msg.strm_list = strm;//set the strm_list
        switch (op)
            {
            case ADD:
                if ((thcxn->addStreams(msg.name,
                                       msg.io_type,
                                       msg.strm_list)) != EVXA::OK)//if (!sts.ok())
                    {
                    sprintf(string, "Error-%s: %s\n", msg.name, thcxn->getStatusBuffer());
                    if (logFP) fprintf(logFP, string);
                    thcxn->clearStatus();
                    }
                else mdfy_scsfl = YES;
                break;
            case REM:
                if ((thcxn->deleteStreams(msg.name,
                                          msg.io_type,
                                          msg.strm_list)) != EVXA::OK)//if (!sts.ok())
                    {
                    sprintf(string, "Error-%s: %s\n", msg.name, thcxn->getStatusBuffer());
                    if (logFP) fprintf(logFP, string);
                    thcxn->clearStatus();
                    }
                else mdfy_scsfl = YES;
                break;
            }
        }
    else// !sts.ok()
        {
        sprintf(string, "Error: %s\n", thcxn->getStatusBuffer());
        if (logFP) fprintf(logFP, string);
        thcxn->clearStatus();
        }
    return(mdfy_scsfl);
    }

static void getStNotif(void)
    {
    int                   maxfd, nfound;
    fd_set                readmask;             
    static struct timeval timeout;
    //Then add the socket id to the select() loop
    FD_ZERO(&readmask);

    maxfd = stnot->getSocketId();//nicifSock.sid();

    FD_SET (maxfd, &readmask);        

    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    
    //sit on the select call until have some activity in the socket or TO
    nfound = select(maxfd+1, &readmask, (fd_set *) 0, (fd_set *) 0, &timeout);
    //                                            (struct timeval *) 0);
    if (nfound < 0)
        {
        fprintf(stnot->fp,"select call error\n");
        return;
        }
    
    else if (nfound == 0)
        {
        fprintf (stnot->fp,"No St. Notification, timed out\n");
        return;
        }            

    //check if it's the right socket
    else if (FD_ISSET (maxfd, &readmask))
        {
        FD_CLR (maxfd, &readmask);
        //EVXAStatus status = stnot->respond(maxfd);
        //check if NICIF died or crashed, other status should be checked as well
        //if NICIF dies we just exit in this test program, but in an actual
        //program, you should attempt to reconnect
        if ((stnot->respond(maxfd)) == EVXA::CONNECTION_RESET)
            {
            fprintf(stnot->fp,"Connection reset by NICIF, exiting...\n");
            exit(0);
            }
        }
    }

static BOOL sendFile (SOCK_IPC      *tstipc,
                      DSP_HDR       *omsg,
                      TEXT          *file_name,
                      HEAD_SET_TYPE  head,
                      STS           *sts)
    {
    FILE        *fl;
    LCOUNT      len, dlen, clen; 
    BOOL        cmd_sent = FALSE;
    //    IO_WRITE_T  *iow;
    BYTE        data_ptr[MAX_MBUF];
    IPC_MSG     ipcmsg;
    
    memset(data_ptr, 0, MAX_MBUF);
    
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
    ipcmsg.write_msg (tstipc, *omsg);
    
    // setup pointers
    //    iow       = (IO_WRITE_T *)omsg->data;
    //    iow->seek = 0;
    
    LCOUNT flseek = 0;
    ipcmsg.write_data (&flseek, sizeof (LCOUNT));
    
    //    data_ptr  = (BYTE *)&iow->data;
    // 1st omsg will have an IO_WRITE_T so account for length
    len = sizeof(LCOUNT);
    dlen = (clen > MAX_MBUF - sizeof(LCOUNT))
        ? MAX_MBUF - sizeof(LCOUNT) : clen;
    len += dlen;

    // read dlen of data into omsg
    fread (data_ptr, (INT)dlen, 1, fl);

    // set length of omsg
    //    omsg->len = len;
    // set eoc
    //    omsg->eoc = (clen > dlen) ? NO : YES;
    // decr clen by the amount of data read from file

    clen -= dlen;

    // send omsg
    //    ipcmsg.put_msg(tstipc, *omsg, *sts);
    ipcmsg.write_data (data_ptr, dlen, *sts);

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
        //        data_ptr  = (BYTE *)omsg->data;        
        dlen = (clen > MAX_MBUF) ? MAX_MBUF : clen;
        //        omsg->eoc = (dlen < clen) ? NO : YES;
        // read len of data into omsg
        fread (data_ptr, (INT)dlen, 1, fl);
        // decr clen by the amount of data read from file
        clen -= dlen;
        // send omsg
        //        ipcmsg.put_msg(tstipc, *omsg, *sts);
        ipcmsg.write_data (data_ptr, dlen, *sts);

        // check if msg sent
        cmd_sent = (sts->ok()) ? TRUE : FALSE;
        if (!cmd_sent)// close up shop
            {
            fclose (fl);
            return(cmd_sent);
            }        
        }
    ipcmsg.close_write ();
    // close up shop
    fclose (fl);
    return(cmd_sent);
    }

static void waitForDVs(void)
    {
    sleep(WAIT_TIME);
    }

static void testCaseOne(void)
    {
    unsigned long int strm_flag = 0x1;    
    IO_WRITE_T *iow;
    int iow_len;
    int num_clients = thcxn->getNumClients();
    OPERATION op = REM;
    
    iow = (IO_WRITE_T *)testString;

    while (strm_flag <= EV_DLOG )
        {
        if ( strm_flag == STDIN )
            {
            strm_flag <<= 1;
            continue;// do nothing
            }
        for (int loops = 0;loops < num_clients +1 ;loops++)
            {
            iow_len = generateMsg(iow,strm_flag);
            //send it
            client->evxioTstCmd(iow, iow_len, sts);
            sleep(1);
            if (!sts.ok())
                if (logFP) fprintf(logFP, "Error: TEST CASE 1 - %s\n", sts.msg());
            //delete the strm from a client in the list
            if (modifyEvxioClientStrms(loops, op, strm_flag))
                {
                //wait for st notification
                getStNotif();
                }
            }
        strm_flag <<= 1;
        }
    }

static void testCaseTwo(void)
    {
    unsigned long int strm_flag = DLUSER9;    
    IO_WRITE_T *iow;
    int iow_len;
    int num_clients = thcxn->getNumClients();
    OPERATION op = REM;

    iow = (IO_WRITE_T *)testString;

    while (strm_flag > 0)
        {
        for (int loops = 0;loops < num_clients +1 ;loops++)
            {
            iow_len = generateMsg(iow,strm_flag);
            //send it
            client->evxioTstCmd(iow, iow_len, sts);
            sleep(1);
            if (!sts.ok())
                if (logFP) fprintf(logFP, "Error: TEST CASE 2 - %s\n", sts.msg());
            //delete the strm from a client in the list
            if (modifyEvxioClientStrms(loops, op, strm_flag))
                {
                //wait for st notification
                getStNotif();
                }
            }
        strm_flag <<= 1;
        }
    }
    

static void testCaseThree(void)
    {
    OPERATION op = ADD;
    IO_WRITE_T *iow;
    int iow_len;
    int num_clients = thcxn->getNumClients();
    fd_set fdvar;

    for (int x = 0; x < num_clients; x++)
        {
        if (modifyEvxioClientStrms(x, op, STDOUT))
            getStNotif();
        }
    iow = (IO_WRITE_T *)testString;
    iow_len = generateMsg(iow,
                          STDOUT,
                          "Enter the number of the last test: ");
    
    //send to stdout
    client->evxioTstCmd(iow, iow_len, sts);
    if (!sts.ok())
        if (logFP) fprintf(logFP, "Error: TEST CASE 3a - %s\n", sts.msg());
    //set seek to STDIN
    iow->seek = STDIN;
    iow->data[0] = '\0';
    iow_len = sizeof(IO_WRITE_HDR) + 1;
    //send it
    client->evxioTstCmd(iow, iow_len, sts);
    if (!sts.ok())
        if (logFP) fprintf(logFP, "Error: TEST CASE 3b - %s\n", sts.msg());

    //wait for the reply
    FD_ZERO(&fdvar);
    FD_SET(nicifSock.sid(),&fdvar);
    select(nicifSock.sid()+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL);
    if (FD_ISSET(nicifSock.sid(),&fdvar))
        {
        IPC_MSG msgin;
        DSP_HDR reply;
        STS     sts;
        
        //        msgin.get_msg(&nicifSock, reply, sts);
        msgin.read_msg(&nicifSock, reply, sts);
        if (!sts.ok())
            if (logFP) fprintf(logFP, "Error: TEST CASE 3c - %s\n", sts.msg());
        }
    }

static void testCaseFour(void)
    {
    DSP_HDR dmsg;
    TEXT   fname[MAX_LOG_LINE];
    STS     sts;

    sprintf(fname,"%s",XTND_FNAME);
    if (!sendFile(&nicifSock, &dmsg, fname, head, &sts))
        if (logFP)
            fprintf(logFP, "Error: TEST CASE 4 - %s\n", sts.msg());
    }

static void testCaseFive(void)
    {
    IO_WRITE_T *iow;
    int iow_len;

    iow = (IO_WRITE_T *)testString;

    iow_len = generateMsg(iow,STDOUT);
    //send it
    client->evxioTstCmd(iow, iow_len, sts);
    if (!sts.ok())
        if (logFP) fprintf(logFP, "Error: TEST CASE 5 - %s\n", sts.msg());
    }

static void saveDvMsg(void)
    {
    IO_WRITE_T *iow;
    int iow_len;
    fd_set fdvar;

    iow = (IO_WRITE_T *)testString;

    iow_len = generateMsg(iow,
                          STDOUT,
    "\n\n\nSave each Dataviewer output to /tmp/<its_name> now.  Enter 'Y' when done.\n");
    //send it
    client->evxioTstCmd(iow, iow_len, sts);
    if (!sts.ok())
        if (logFP) fprintf(logFP, "Error: saveDvMsg.a - %s\n", sts.msg());

    //set seek to STDIN
    iow->seek = STDIN;
    iow->data[0] = '\0';
    iow_len = sizeof(IO_WRITE_HDR) + 1;
    //send it
    client->evxioTstCmd(iow, iow_len, sts);
    if (!sts.ok())
        if (logFP) fprintf(logFP, "Error: saveDvMsg.b - %s\n", sts.msg());

    //wait for the reply
    FD_ZERO(&fdvar);
    FD_SET(nicifSock.sid(),&fdvar);
    select(nicifSock.sid()+1, &fdvar, (fd_set *)0, (fd_set *)0, NULL);
    if (FD_ISSET(nicifSock.sid(),&fdvar))
        {
        IPC_MSG msgin;
        DSP_HDR reply;
        STS     sts;
        
        //        msgin.get_msg(&nicifSock, reply, sts); 
        msgin.read_msg(&nicifSock, reply, sts);
        if (!sts.ok())
            if (logFP) fprintf(logFP, "Error: saveDvMsg.c - %s\n", sts.msg());
        }
    }

static void deleteAllClients(void)
    {
    int x = thcxn->getNumClients();
    EVXIO_CLIENT_MSG msg;
    char string[MAX_LOG_LINE];

    while (x)//client->evxioGetNumClients())
        {
        //client->evxioGetClient(--x, &msg, sts);
        //if (!sts.ok())
        if ((thcxn->getClient(--x,
                              msg.name,
                              &msg.io_type,
                              &msg.flush_type,
                              &msg.strm_list)) != EVXA::OK)
            {
            sprintf(string, "Error-%s\n", thcxn->getStatusBuffer());
            if (logFP) fprintf(logFP, string);
            else printf("%s\n", string);
            //continue;
            }
        else if ((program->delClient(msg.name,msg.io_type)) != EVXA::OK)
            {
            sprintf(string, "Error-%s\n", thcxn->getStatusBuffer());
            if (logFP) fprintf(logFP, string);
            else printf("%s\n", string);
            }
        getStNotif();
        x = thcxn->getNumClients();
        }        
    }

void cleanItUp(void)
    {
    // delete all objects
    delete client;
    delete stnot;
    delete program;
    delete thcxn;

    // disconnect from nicif
    nicifSock.close();

    // close up the log file
    if (logFP!=NULL)
        fclose(logFP);
    }

//-h- main()
//
//
int main (int argc, char *argv[])
    {
    //the default tester name is <user>_sim
    strcpy(testerName,default_sim_name());

    getArgs(argc, argv);

    logFP=openLog(LOG_FNAME);//"evxio_sqa_tst.log");
    
    connectToNicif();

    // instaniate TestheadConnection and ProgramControl
    thcxn  = new TestheadConnection(testerName, head);
    program = new ProgramControl(*thcxn);
    
    createStdClients();// add clients to the routing table

    //register for state notification
    stnot  = new StNtfyEvxioTst(logFP, *thcxn);
    client = new EVXIO_CLIENT(&nicifSock,head,sts);

    waitForDVs();
    
    testCaseOne();// send messages to system streams

    testCaseTwo();// send messages to user dlog streams
    
    testCaseThree();// send message to Stdin
    
    testCaseFour();// send xtended message

    saveDvMsg();// send msg to save dv's & wait for rsp
    
    deleteAllClients();// remove all clients from routing table

    testCaseFive();// send final message

    cleanItUp();
    }
    
//
// Local Variables:
// c-file-style: "ltx"
// End:
//

