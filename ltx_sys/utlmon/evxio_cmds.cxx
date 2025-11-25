//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio_cmds.cxx  --  handles commands sent via EVXA
// 
//////////////////////////////////////////////////////////////////////
#include "include/io_cmds.h"
#include "include/tc_cmds.h"
#include "include/tcif_cmds.h"
#include "include/evxio_cmds.hxx"
#include "include/evxio_sts.h"
//#include "include/evxio_msg.hxx"
#include "include/evxio_support.h"
#include "include/nic_subs.h" // format_dsp_hdr()
#include "include/io_desc.hxx"
#include "include/evxio.ph"
#include "mtplib/generate_notification.hxx"
#include "ErrorPublisherImpl.h"


////////// Prototypes:
static LWORD evxioAddClient(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioDelClient(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioAddStrm(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioDelStrm(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioSetStrm(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioGetStrm(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioGetRecord(EVXIO_CLIENT_MSG *info, int index, WORD head);
static LWORD evxioCheckForClient(EVXIO_CLIENT_MSG *info, WORD head);
LWORD iotypeToDflt(EV_IO_TYPE io_type);
static WORD  streamToDevice(LWORD strm);
static const char *stsToString(LWORD status);
static BOOL  evxioReadClientInfo( EVXIO_CLIENT_MSG *cinfo,
                                  DSP_MSG          *cmsg,
                                  STS             & sts,
                                  READ_MODE         mode = NT);
static LWORD evxioGetClientPid( EVXIO_CLIENT_MSG* info, WORD head );
static LWORD evxioSetLock(EVXIO_CLIENT_MSG *info, WORD head);
static LWORD evxioGetLock(EVXIO_CLIENT_MSG *info, WORD head);
extern void cleanup_utlio(int exitStatus, int dumpCore, bool doExit);
////////// Global Vars:
extern IO_DESC_LIST clientList[MAX_HEAD_NUM+1];
extern EVX_pErrorClientList etoolList[MAX_HEAD_NUM+1]; //list of SOCK_IPC ptrs for error_tools
extern SOCK_IPC utlnicSock;

extern IPC_MSG msgin;
extern COUNT stdReplyExpected,   // Reply expected from stdio pad.
    stdReplyObjNum,     // Obj_num associated with reply.
    stdReplyHeadNum,    // Head_num associated with reply.
    stdReplySource;     // Source associated with reply.

extern LWORD strm_saved;

extern VOID sendStdCmd(DSP_MSG *msg, LWORD strm);

// extern FileIO related functions  -- defined in evxio.cxx
extern void FilePrint(const char *prtrName);
extern void FileFlush(EV_IO_FLUSH which);
extern void FileClosePrinter(const char *printer, EV_IO_FLUSH which);
extern FILE *FileOpenPrinter(const char *printer, EV_IO_FLUSH which);
extern FILE *FileOpen(const char *filename);

// Send a IO_WRITE to dataviewer to achieve this.
static void notifySenderStdinIsGone()
    {
    DSP_MSG echo;
    IO_WRITE_T *iow;
    
    char string[] = "\n";
    int len = strlen(string);
    
    //init
    //memset(&echo, 0, sizeof(DSP_MSG));
    
    echo.source = stdReplySource;
    echo.cmd = IO_WRITE;
    echo.head = stdReplyHeadNum;
    echo.status = DSP_OK;
    echo.eoc = YES;          // Forcing only one buffer here.

    iow = (IO_WRITE_T *)echo.data;
    iow->seek = 0;
    
    if (len >= (MAX_MBUF - sizeof(IO_WRITE_HDR)))
        echo.len = MAX_MBUF - sizeof(IO_WRITE_HDR) - 1;
    else
        echo.len = len;
    
    memcpy((char *)iow->data, (char *)string, echo.len);
    iow->data[echo.len] = '\0';   // Null terminate guarantee.
    echo.len += sizeof(IO_WRITE_HDR);
    
    echo.dest = stdReplyObjNum;
    
    sendStdCmd(&echo, strm_saved);
    }



/*-h- static VOID exvioCommands(DSP_MSG *msg) 
 * 
 *       *msg - message received from an EVX tester access library call
 * 
 */
VOID evxioCommands(DSP_MSG *msg)
    {
    EVXIO_CLIENT_MSG info;
    STS sts;
    LWORD status = STS_OK;
    DSP_HDR outMsg;
    int i,num;
    GenerateStateNotification *stnot;


    WORD head = msg->head;// set head of interest
    
    sts.clear();
    stnot = new GenerateStateNotification(&utlnicSock, head, sts);
    switch (msg->cmd)
        {
        case EVXIO_ADD_CLIENT:
            if (!evxioReadClientInfo( &info, msg, sts, ALL))
                {
                logStatus(fileAndDebug,
                          "EVXIO_ADD_CLIENT: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_CLIENT,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioAddClient(&info,head)))
                {
                logStatus(fileAndDebug, "Client rejected: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_CLIENT,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_ADD_CLIENT: %s\n",sts.msg()); 
                break;
                }
            stnot->streamChange(sts);
            logStatus(fileAndDebug, "Client added.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_CLIENT,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_ADD_CLIENT: %s\n",sts.msg());
            break;
            
        case EVXIO_DEL_CLIENT:
            if (!evxioReadClientInfo( &info, msg, sts, NT))
                {
                logStatus(fileAndDebug,
                          "EVXIO_DEL_CLIENT: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_CLIENT,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioDelClient(&info,head)))
                {
                logStatus(fileAndDebug, "Client deletion rejected: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_CLIENT,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_DEL_CLIENT: %s\n",sts.msg()); 
                break;
                }
            stnot->streamChange(sts);
            logStatus(fileAndDebug, "Client deleted.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_CLIENT,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_DEL_CLIENT: %s\n",sts.msg());
            break;
            
        case EVXIO_ADD_STRM:
            if (!evxioReadClientInfo( &info, msg, sts, NTS))
                {
                logStatus(fileAndDebug,
                          "EVXIO_ADD_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_STRM,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioAddStrm(&info,head)))
                {
                logStatus(fileAndDebug, "Stream not added: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_STRM,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_ADD_STRM: %s\n",sts.msg()); 
                break;
                }
            stnot->streamChange(sts);
            logStatus(fileAndDebug, "Added stream to client's list.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ADD_STRM,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_ADD_STRM: %s\n",sts.msg());
            break;
            
        case EVXIO_DEL_STRM:
            if (!evxioReadClientInfo( &info, msg, sts, NTS))
                {
                logStatus(fileAndDebug,
                          "EVXIO_ADD_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_STRM,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioDelStrm(&info,head)))
                {
                logStatus(fileAndDebug, "Stream not deleted: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_STRM,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_DEL_STRM: %s\n",sts.msg()); 
                break;
                }
            stnot->streamChange(sts);
            logStatus(fileAndDebug, "Deleted stream to client's list.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_DEL_STRM,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_DEL_STRM: %s\n",sts.msg());
            break;
            
        case EVXIO_SET_STRM:
            if (!evxioReadClientInfo( &info, msg, sts, NTS))
                {
                logStatus(fileAndDebug,
                          "EVXIO_SET_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_STRM,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioSetStrm(&info,head)))
                {
                logStatus(fileAndDebug, "Client's stream list unchanged: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_STRM,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_SET_STRM: %s\n",sts.msg()); 
                break;
                }
            stnot->streamChange(sts);
            logStatus(fileAndDebug, "Client's stream list set.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_STRM,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_SET_STRM: %s\n",sts.msg());
            break;
            
        case EVXIO_GET_STRM:
            if (!evxioReadClientInfo( &info, msg, sts, NT))
                {
                logStatus(fileAndDebug,
                          "EVXIO_GET_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_STRM,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioGetStrm(&info,head)))
                {
                logStatus(fileAndDebug, "Failed to get client's strm info: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_STRM,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_GET_STRM: %s\n",sts.msg()); 
                break;
                }
            logStatus(fileAndDebug, "Retrieved client's stream info.\n");
            msgin.write_msg(&utlnicSock,msg->source,EVXIO_R_GET_STRM,msg->head,status,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_STRM: %s\n",sts.msg());
                break;
                }
            msgin.write_data (&info.strm_list, sizeof(unsigned int), sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_STRM: %s\n",sts.msg());
                break;
                }
            msgin.close_write ( sts );            
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_GET_STRM: %s\n",sts.msg());
            break;

        case EVXIO_GET_NUM_CLIENTS:
            num = clientList[head].len();
            
            msgin.write_msg(&utlnicSock,msg->source,EVXIO_R_GET_NUM_CLIENTS,msg->head,STS_OK,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_NUM_CLIENTS: %s\n",sts.msg());
                break;
                }
            msgin.write(num,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_NUM_CLIENTS: %s\n",sts.msg());
                break;
                }
            msgin.close_write(sts);
            break;

        case EVXIO_GET_NUM_DATAVIEWER_CLIENTS:
            if (clientList[head].len())
                {
                num = 0;
                for (int j=0;j<clientList[head].len();j++)
                    if (clientList[head][j]->GetType() == EV_IO_TYPE_DATAVIEWER)
                        num++;
                }
            else
                num = 0;
            //            num = clientList[head].len();
            
            msgin.write_msg(&utlnicSock,msg->source,EVXIO_R_GET_NUM_DATAVIEWER_CLIENTS,msg->head,STS_OK,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_NUM_DATAVIEWER_CLIENTS: %s\n",sts.msg());
                break;
                }
            msgin.write(num,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_NUM_DATAVIEWER_CLIENTS: %s\n",sts.msg());
                break;
                }
            msgin.close_write(sts);
            break;

        case EVXIO_GET_CLIENT:
            // From utlnic; Safe to read.
            if ((msg->data != NULL) && (msg->len == sizeof (int)))
                {
                memcpy (&i, msg->data, sizeof(int));
                status = evxioGetRecord(&info,i,head);
                if (status)
                    {
                    logStatus(fileAndDebug, "Failed to get record for client %d-%d: %s.\n",head,i,stsToString(status));
                    msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_CLIENT,msg->head,status,sts);
                    if (!sts.ok())    
                        logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg()); 
                    break;
                    }
                logStatus(fileAndDebug, "Retrieved record for client %d-%d.\n",head,i);
                msgin.write_msg(&utlnicSock,msg->source,EVXIO_R_GET_CLIENT,msg->head,status,sts);
                if (!sts.ok())
                    {
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                    break;
                    }
                msgin.write_lstr (info.name, sts);
                if (!sts.ok())
                    {
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                    //                    msgin->close_write(sts);
                    msgin.close_write(sts);
                    break;
                    }
                msgin.write_data (&info.io_type, sizeof(EV_IO_TYPE), sts);//info.io_type
                if (!sts.ok())
                    {
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                    msgin.close_write(sts);
                    break;
                    }
                msgin.write_data (&info.strm_list, sizeof(unsigned int), sts);//info.strm_list
                if (!sts.ok())
                    {
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                    msgin.close_write(sts);
                    break;
                    }
                msgin.write_data (&info.flush_type, sizeof(EV_IO_FLUSH), sts);//info.flush_type
                if (!sts.ok())
                    {
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                    msgin.close_write(sts);
                    break;
                    }
                msgin.write_data( &info.pid, sizeof( signed int ), sts );
                if( !sts.ok() )
                {
                   logStatus( fileAndDebug, "EVXIO_GET_CLIENT: %s\n", sts.msg() );
                   msgin.close_write( sts );
                   break;
                }
                msgin.write_lstr (info.path, sts);
                if (!sts.ok())
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                msgin.close_write ( sts );
                if (!sts.ok())
                    logStatus(fileAndDebug, "EVXIO_GET_CLIENT: %s\n",sts.msg());
                }
            else
                {
                logStatus(fileAndDebug, "Could NOT retrieve record for client %d-%d.\n",head,i);
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_CLIENT,msg->head,EVXIO_STS_UNKNOWN,sts);
                if (!sts.ok())
                    logStatus(fileAndDebug, "EVXIO_GET_RECORD: %s\n",sts.msg());
                }
            break;

        case EVXIO_CHK_CLIENT:
            if (!evxioReadClientInfo( &info, msg, sts, NT))
                {
                logStatus(fileAndDebug,
                          "EVXIO_CHK_CLIENT: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_CHK_CLIENT,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            status = evxioCheckForClient(&info,head);
            logStatus(debugOnly, "Checking for client.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_CHK_CLIENT,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_CHK_CLIENT: %s\n",sts.msg());
            break;
            
        case EVXIO_TST_CMD:
            LWORD strm;
            IO_WRITE_T *iow;

            iow = (IO_WRITE_T *)msg->data;
            strm = iow->seek;
            iow->seek = 0;
            msg->eoc = YES;
            
            if ((msg->dest = streamToDevice(strm)) == DEV_STDIN)
                msg->cmd = IO_READ; // unlikely since this function is only called if msg->dest == DEV_EVXIO
            else
                msg->cmd = IO_WRITE;

            stdCmd(msg,strm);
            break;
            
        case EVXIO_WRITE_STRM:
        {
            IO_WRITE_HDR *hdr = reinterpret_cast<IO_WRITE_HDR*>(msg->data);
            LWORD strm_list = hdr->seek;
            hdr->seek = 0;
            msg->eoc = YES;
            msg->cmd = IO_WRITE;

            // the stream list is made up of a bitwise-or of stream IDs from EVX_Streams.hxx
            for (unsigned int mask = 0x1; strm_list != 0; mask <<= 1)
            {
                LWORD strm = strm_list & mask;
                if (strm)
		{   if ((msg->dest = streamToDevice(strm)) == DEV_STDIN)
			msg->cmd = IO_READ;
                    stdCmd(msg, strm);
                }
                strm_list &= ~mask; // clear the tested bit/ID
            }
            break;
        }
            
        case EVXIO_GET_CLIENT_PID:
        {
           if( !evxioReadClientInfo( &info, msg, sts, NT ))
           {
              logStatus( fileAndDebug, "EVXIO_GET_CLIENT_PID: Could NOT read "
                         "client info - %s\n", sts.msg() );
              msgin.write_cmd( &utlnicSock, msg->source, EVXIO_R_GET_CLIENT_PID,
                                msg->head, EVXIO_STS_UNKNOWN, sts );
              break;
           }
           if(( status = evxioGetClientPid( &info, head )))
           {
              logStatus( fileAndDebug, "Failed to get client's pid info: %s.\n",
                         stsToString( status ));
              msgin.write_cmd( &utlnicSock, msg->source, EVXIO_R_GET_CLIENT_PID,
                                msg->head, status, sts );
              if( !sts.ok() )
                 logStatus( fileAndDebug, "EVXIO_GET_CLIENT_PID: %s\n", sts.msg() );
              break;
           }

           logStatus( fileAndDebug, "Retrieved client's pid info.\n" );
           msgin.write_msg( &utlnicSock, msg->source, EVXIO_R_GET_CLIENT_PID,
                             msg->head, status, sts );
           if( !sts.ok() )
           {
              logStatus( fileAndDebug, "EVXIO_GET_CLIENT_PID: %s\n", sts.msg() );
              break;
           }
           msgin.write_data( &info.pid, sizeof( signed int ), sts );
           if( !sts.ok() )
           {
              logStatus( fileAndDebug, "EVXIO_GET_CLIENT_PID: %s\n", sts.msg() );
              break;
           }
           msgin.close_write( sts );
           if( !sts.ok() )
              logStatus( fileAndDebug, "EVXIO_GET_CLIENT_PID: %s\n", sts.msg() );
           break;
        }

        case EVXIO_SET_LOCK:
            if (!evxioReadClientInfo( &info, msg, sts, NTL))
                {
                logStatus(fileAndDebug,
                          "EVXIO_SET_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_LOCK,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioSetLock(&info,head)))
                {
                logStatus(fileAndDebug, "Client's c_lock unchanged: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_LOCK,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_SET_C_LOCK: %s\n",sts.msg()); 
                break;
                }
            logStatus(fileAndDebug, "Client's c_lock set.\n");
            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_SET_LOCK,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_SET_LOCK: %s\n",sts.msg());
            break;
            
        case EVXIO_GET_LOCK:
            if (!evxioReadClientInfo( &info, msg, sts, NT))
                {
                logStatus(fileAndDebug,
                          "EVXIO_GET_STRM: Could NOT read client info - %s\n",sts.msg());
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_LOCK,msg->head,EVXIO_STS_UNKNOWN,sts);
                break;
                }            
            if ((status = evxioGetLock(&info,head)))
                {
                logStatus(fileAndDebug, "Failed to get client's strm info: %s.\n",stsToString(status));
                msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_GET_LOCK,msg->head,status,sts);
                if (!sts.ok())    
                    logStatus(fileAndDebug, "EVXIO_GET_LOCK: %s\n",sts.msg()); 
                break;
                }
            logStatus(fileAndDebug, "Retrieved client's lock info.\n");
            msgin.write_msg(&utlnicSock,msg->source,EVXIO_R_GET_LOCK,msg->head,status,sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_lock: %s\n",sts.msg());
                break;
                }
            msgin.write_data (&info.c_lock, sizeof(boolean), sts);
            if (!sts.ok())
                {
                logStatus(fileAndDebug, "EVXIO_GET_LOCK: %s\n",sts.msg());
                break;
                }
            msgin.close_write ( sts );            
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_GET_LOCK: %s\n",sts.msg());
            break;

        case EVXIO_ETOOL_UP:
            if (!etoolList[msg->head].size() && ErrorPublisherImpl::instance()->hasSubscribers() == false)
                status = EVXIO_STS_UNKNOWN;

            msgin.write_cmd(&utlnicSock,msg->source,EVXIO_R_ETOOL_UP,msg->head,status,sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO_ETOOL_UP: %s\n",sts.msg());
            break;
            
        case TC_AUTO_MODE:
            // trigger stuff
            break;
        
        case TC_RUN_START:
            break;
        case MTP_RUN_START:
            {
            //code moved from evxio.cxx
            if (stdReplyExpected )
                {
                // notify the sender by sending a IO_WRITE to the dataviewer.
                notifySenderStdinIsGone();
                
                stdReplyExpected = 0;
                stdReplyObjNum = 0;
                } // end if
            }

            // trigger stuff
            break;
        
        case TC_RUN_DONE:
        case MTP_RUN_DONE:
            // trigger stuff
            break;
        case MTP_SOFT_RESET: //handle reset in case it's waiting for user input from dataviewer
            {
            LWORD status = stdReplyExpected; //save the expected reply
            if( stdReplyExpected )
                {
                logStatus(fileAndDebug, "EVXIO: got a reset while waiting for user input - reset input!\n");
                //reset the globals first, so inside notifyDataviewerRemoveStdin it will not
                //send a DSP_NO_STDIN reply back, because we are doing reset here, it should not have
                //to get a reply anyway.
                stdReplyExpected = 0;
                
                // notify dataviewer no need for input by sending a IO_WRITE to the dataviewer.
                //this will cause dataviewer to reset its input
                notifySenderStdinIsGone();
                
                stdReplyObjNum = 0; //reset this last because it is needed by notifyDataviewerRemoveStdin
                } // end if
            //write MTP_SOFT_RESET_ACK back with stdReplyExpected as status - evtc main thread will check it to
            //see if the execution is blocked
            msgin.write_cmd(&utlnicSock, DEV_TCIF, MTP_SOFT_RESET_ACK, msg->head, status, sts);
            if (!sts.ok())
                logStatus(fileAndDebug, "EVXIO: error replying MTP_SOFT_RESET_ACK to evtc! - %s\n", sts.msg());
            }
            break;
        
        case CMD_RESET:
            //            format_dsp_hdr((DSP_HDR *)&outMsg, msg->dest, msg->source, CMD_R_RESET, msg->head, STS_OK); 
            //            sendMsg(&utlnicSock, &outMsg);
            sendCmd(&utlnicSock, msg->dest, msg->source, CMD_R_RESET, msg->head, STS_OK); 
            logStatus(fileAndDebug,"Received CMD_RESET command.  Terminataing.");
            cleanup_utlio(1, FALSE, true);
            break;
        

        case CMD_SUICIDE:
            //            format_dsp_hdr((DSP_HDR *)&outMsg, msg->dest, msg->source, CMD_R_SUICIDE, msg->head, STS_OK); 
            //            sendMsg(&utlnicSock, &outMsg);
            sendCmd(&utlnicSock, msg->dest, msg->source, CMD_R_SUICIDE, msg->head, STS_OK); 
            logStatus(fileAndDebug,"Received CMD_SUICIDE command.  Terminataing.");
            cleanup_utlio(0, FALSE, true);
            break;

        default:
            badCmd(msg, "Unknown evxio command from utlnic.");             
            if (reply_needed (msg->cmd))
                {
                //                format_dsp_hdr((DSP_HDR *)&outMsg, msg->dest, msg->source, msg->cmd+1, msg->head, STS_UNKNOWN_CMD); 
                //                sendMsg(&utlnicSock, &outMsg);
                sendCmd(&utlnicSock, msg->dest, msg->source, msg->cmd+1, msg->head, STS_UNKNOWN_CMD); 
                }
            break;
        }
    delete stnot;
    }


/*-h- char *stsToString(LWORD status) 
 * 
 *       status -
 * 
 */
const char *stsToString(LWORD status)
    {
    switch (status)
        {
        case EVXIO_STS_CLIENT_EXIST:    return(EVXIO_STS_CLIENT_EXIST_M);
        case EVXIO_STS_NO_CLIENT:       return(EVXIO_STS_NO_CLIENT_M);
        case EVXIO_STS_BAD_CLIENT_TYPE: return(EVXIO_STS_BAD_CLIENT_TYPE_M);
        case EVXIO_STS_STRM_NOT_DEF:    return(EVXIO_STS_STRM_NOT_DEF_M);
        case EVXIO_STS_EMPTY:           return(EVXIO_STS_EMPTY_M);
	case EVXIO_STS_LOCK_SET:	return(EVXIO_STS_LOCK_SET_M);
        default:                        return(EVXIO_STS_UNKNOWN_M);
        }
    }

/*-h- LWORD iotypeToDflt(EVX_IO_TYPE io_type) 
 * 
 *       io_type - type of client
 * 
 */
LWORD iotypeToDflt(EV_IO_TYPE io_type)
    {
    switch(io_type)
        {
        case EV_IO_TYPE_PRINTER:    return(DFLT_PRINTER_STRM_LIST);
        case EV_IO_TYPE_FILE:       return(DFLT_FILE_STRM_LIST);
        case EV_IO_TYPE_DATAVIEWER: return(DFLT_DV_STRM_LIST); /* talk to dataView */
        case EV_IO_TYPE_SOCKET:     return(DFLT_SOCKET_STRM_LIST);/* tcp stream socket */
        case EV_IO_TYPE_STREAM:     return(DFLT_PENDANT_STRM_LIST);/* stream with device driver */

        case EV_IO_TYPE_XTERM:
        case EV_IO_TYPE_EMACS:
        case EV_IO_TYPE_TLI:        /* OSI transport level interface - virtual circuit */
        case EV_IO_TYPE_UTLI:       /* OSI TLI - datagram */
        case EV_IO_TYPE_USOCKET:    /* UNIX datagram socket */
        default:                     return(ALLSTRMS);
        }
    }

/*-h- static WORD streamToDevice(LWORD strm) 
 * 
 *       strm - 
 * 
 */
static WORD streamToDevice(LWORD strm)
    {
    switch(strm)
        {
        case BOOTUP_MSG: return(DEV_BOOTUP_MSG);
        case DLIST:      return(DEV_DLIST);
        case STDERR:     return(DEV_STDERR);
        case SUM:        return(DEV_SUM);
        case WMAP:       return(DEV_WMAP);
        case CHRTZ:      return(DEV_CHRTZ);
        case EXTVALIDATION: return(DEV_EXTVALIDATION);
        case HWT:        return(DEV_HWT);
        case STDHDR:     return(DEV_STDHDR);
        case OCSOUT:     return(DEV_OCSOUT);
        case STDIN:      return(DEV_STDIN);
        case EV_DLOG:    return(DEV_EV_DLOG);
        case DLUSER9:    
        case DLUSER8:    
        case DLUSER7:    
        case DLUSER6:    
        case DLUSER5:    
        case DLUSER4:    
        case DLUSER3:    
        case DLUSER2:    
        case DLUSER1:    
        case DLUSER0:    return(DEV_DLUSER);
        case STDOUT:
        default:         return(DEV_STDOUT);            
        }
    }

//------------------------------------------------------------------------------



//------------------------------------------------------------------------------

/*-h- static LWORD evxioAddClient(EVXIO_CLIENT_MSG *info, WORD head) 
 * 
 *       *info -
 *       head  -
 * 
 */
static LWORD evxioAddClient(EVXIO_CLIENT_MSG *info, WORD head)
    {
    IO_DESC *tempClient;
    int j;
    WORD hd = 0;
    FILE *the_fp;

    if (head) hd = head - 1;// fioList[hd]: hd = 0 for head 1,...etc

    if (clientList[head].len())// a list exists
        {
        for (j=0;j<clientList[head].len();j++)// go thru the list
            {
            if (clientList[head][j]->CmpName(info->name))// same name?
                if (info->io_type == clientList[head][j]->GetType())// same type?
                    return(EVXIO_STS_CLIENT_EXIST);// no good
            }
        }

    if (!(info->io_type < EV_IO_TYPE_BEGIN || info->io_type > EV_IO_TYPE_END))
        {
        bool strm_set = false;
        tempClient = new IO_DESC(info->name,info->path);
        tempClient->SetType(info->io_type);
        if (info->strm_list == DFLT_STRM)
            tempClient->SetStrmList(iotypeToDflt(tempClient->GetType()));
        else
        {
            tempClient->SetStrmList(info->strm_list);
            strm_set = true;
        }
        
        if (info->io_type == EV_IO_TYPE_PRINTER)
            {
            if (!info->flush_type)
                tempClient->SetfType(DFLT_FLUSH);
            else
                tempClient->SetfType(info->flush_type);
            
            // Open printer
            tempClient->SetFptr(FileOpenPrinter(tempClient->GetName(),tempClient->GetfType()));
            }
        else if (info->io_type == EV_IO_TYPE_FILE)
            {
            // Open the file 
            the_fp = FileOpen(tempClient->GetName());
            if ( the_fp )
            {
                tempClient->SetFptr(the_fp);
                if (strm_set && (info->strm_list & UDLOGS))
                    tempClient -> SetLock(TRUE);    // if valid DLOG client and file is being opened, lock down the stream setting so it cannot change
            }
            else
                {
                delete tempClient;
                return(EVXIO_STS_FILE_OPEN_FAILED);
                }
            }
//         else if(( info->io_type == EV_IO_TYPE_SOCKET ) ||
//                 ( info->io_type == EV_IO_TYPE_DATAVIEWER ))
//             {
//                spawning_iostream( info );
//             }
        
        clientList[head].append(tempClient);
        tempClient = NULL;
        return(STS_OK);
        }
    
    else
        return(EVXIO_STS_BAD_CLIENT_TYPE);
    }

/*-h- static LWORD evxioDelClient(EVXIO_CLIENT_MSG *info) 
 * 
 *       *info -
 * 
 */
static LWORD evxioDelClient(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
//                     if ((client_pid = clientList[head][j]->GetPid()))
//                         kill(( pid_t )client_pid, SIGTERM );
                    if (info->io_type == EV_IO_TYPE_PRINTER)
                        {
                        FileClosePrinter(clientList[head][j]->GetName(), clientList[head][j]->GetfType());
                        }
                    
                    clientList[head].del(j);// delete clients record
                    return(STS_OK);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }

/*-h- static LWORD evxioAddStrm(EVXIO_CLIENT_MSG *info) 
 * 
 *       *info -
 * 
 */
static LWORD evxioAddStrm(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;
    LWORD temp;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
                    temp  = clientList[head][j]->GetStrmList();
                    temp |= info->strm_list;
                    int result = clientList[head][j]->SetStrmList(temp);
		    if (result == 0)
			return(STS_OK);
		    else
			return (EVXIO_STS_LOCK_SET);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    

/*-h- static LWORD evxioDelStrm(EVXIO_CLIENT_MSG *info) 
 * 
 *       *info -
 * 
 */
static LWORD evxioDelStrm(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;
    LWORD temp;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
                    temp  = clientList[head][j]->GetStrmList();
                    temp &= ~(info->strm_list);
                    int result = clientList[head][j]->SetStrmList(temp);
		    if (result == 0)
			return(STS_OK);
		    else 
			return (EVXIO_STS_LOCK_SET);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    
 
/*-h- static LWORD evxioSetStrm(EVXIO_CLIENT_MSG *info) 
 * 
 *       *info -
 * 
 */
static LWORD evxioSetStrm(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;
    int result = 0;
    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
                    if (info->strm_list == DFLT_STRM)
                        result = clientList[head][j]->SetStrmList(iotypeToDflt(clientList[head][j]->GetType()));
                    else
                        result = clientList[head][j]->SetStrmList(info->strm_list);
                    if (result == 0)
			return(STS_OK);
		    else
			return (EVXIO_STS_LOCK_SET);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    
 
/*-h- static LWORD evxioGetStrm(EVXIO_CLIENT_MSG *info) 
                {
                Reply = TRUE;
                break;
                }
 * 
 *       *info -
 * 
 */
static LWORD evxioGetStrm(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
                    info->strm_list = clientList[head][j]->GetStrmList();
                    return(STS_OK);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    

/*-h- static LWORD evxioGetRecord(EVXIO_CLIENT_MSG *info, int index, WORD head) 
 * 
 *       *info -
 *       index -
 *       head  -
 * 
 */
static LWORD evxioGetRecord(EVXIO_CLIENT_MSG *info, int index, WORD head)
    {
    int x = clientList[head].len();
    if (x > 0 && index < x)
        {
        strcpy(info->name, clientList[head][index]->GetName());
        if ((info->io_type = clientList[head][index]->GetType()) == EV_IO_TYPE_SOCKET)
            strcpy(info->path, clientList[head][index]->GetPath());
        info->flush_type = clientList[head][index]->GetfType();
        info->strm_list = clientList[head][index]->GetStrmList();
        return(STS_OK);
        }
    return (EVXIO_STS_NO_CLIENT);
    }

static LWORD evxioCheckForClient(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    return(EVXIO_STS_CLIENT_EXIST);
            }
        }
    return(STS_OK);  
    }

static BOOL evxioReadClientInfo( EVXIO_CLIENT_MSG *cinfo,
                                 DSP_MSG          *cmsg,
                                 STS             & sts,
                                 READ_MODE         mode)
    {
    BOOL success = YES;

    // set up to get client info
    msgin.read_msg(&utlnicSock, cmsg, sts);
    if (!sts.ok())
        {
        logStatus(fileAndDebug,
                  "Error A in evxioReadClientInfo(evxio_cmds):%s\n",sts.msg());
        msgin.close_read();
        return (NO);
        }
    
    
    msgin.read_lstr_buff(cinfo->name, MAX_CLIENT_NAME, sts);
    if (!sts.ok())
        {
        success = NO;
        logStatus(fileAndDebug,
                  "Error B in evxioReadClientInfo(evxio_cmds):%s\n",sts.msg());
        }
    msgin.read_lstr_buff(cinfo->display, MAX_PNAME, sts);
    if (!sts.ok())
        {
        success = NO;
        logStatus(fileAndDebug,
                  "Error display in evxioReadClientInfo(evxio_cmds):%s\n",sts.msg());
        }
    msgin.read_data(&cinfo->io_type,sizeof(EV_IO_TYPE), sts);
    if (!sts.ok())
        {
        success = NO;
        logStatus(fileAndDebug,
                  "Error C in evxioReadClientInfo(evxio_cmds):%s\n",sts.msg());
        }
 //*************** read lock value? *************************    
    if (mode == NTL)
	{
	msgin.read_data(&cinfo->c_lock,sizeof(boolean), sts);
	if (!sts.ok())
	    {
            success = NO;
            logStatus(fileAndDebug,
		  "Error mode %d in evxioReadClientInfo(evxio_cmds):%s\n",mode, sts.msg());
	    }	    
	}
    //*************** streamList too? *************************
    else if (mode >= NTS)
        {
        msgin.read_data(&cinfo->strm_list, sizeof(unsigned int), sts);
        if (!sts.ok())
            {
            success = NO;
            logStatus(fileAndDebug,
                  "Error: mode %d in evxioReadClientInfo(evxio_cmds):%s\n",mode,sts.msg());
            }
        //*************** All of it? *************************
        if (mode == ALL)
            {
            msgin.read_data(&cinfo->flush_type,sizeof(EV_IO_FLUSH), sts);
            if (!sts.ok())
                {
                success = NO;
                logStatus(fileAndDebug,
                          "Error: mode %d in evxioReadClientInfo(evxio_cmds):%s\n",mode,sts.msg());
                }
            if (cinfo->io_type == EV_IO_TYPE_SOCKET)
                {
                msgin.read_lstr_buff(cinfo->path, MAX_PNAME, sts);
                if (!sts.ok())
                    {
                    success = NO;
                    logStatus(fileAndDebug,
                              "Error in evxioReadClientInfo(evxio_cmds):%s\n",sts.msg());
                    }
                }
	    
             }
        }
    msgin.close_read();
    return(success);
    }


/*-h- static LWORD evxioGetClientPid(EVXIO_CLIENT_MSG *info) 
                {
                Reply = TRUE;
                break;
                }
 * 
 *       *info -
 * 
 */
static LWORD evxioGetClientPid(EVXIO_CLIENT_MSG *info, WORD head)
{
   if( clientList[head].len() )  // a list exists
   {
        // find the client
      for( int j = 0; j < clientList[ head ].len(); j++ )
         if( clientList[ head ][ j ]->CmpName( info->name ) &&
              ( info->io_type == clientList[ head ][ j ]->GetType() ))
         {
            info->pid = clientList[head][j]->GetPid();
            return( STS_OK );
         }
      // if we make it out of the for loop then
      return( EVXIO_STS_NO_CLIENT );
   }

   return( EVXIO_STS_EMPTY );
} 

/*-h- static LWORD evxioSetLock(EVXIO_CLIENT_MSG *info) 
 * 
 *       *info -
 * 
 */
static LWORD evxioSetLock(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
			clientList[head][j]->SetLock(info->c_lock);
			return(STS_OK);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    
 
/*-h- static LWORD evxioGetLock(EVXIO_CLIENT_MSG *info) 
                {
                Reply = TRUE;
                break;
                }
 * 
 *       *info -
 * 
 */
static LWORD evxioGetLock(EVXIO_CLIENT_MSG *info, WORD head)
    {
    int j;

    if (clientList[head].len())// a list exists
        {
        // find the client
        for (j=0;j<clientList[head].len();j++)
            {
            if (clientList[head][j]->CmpName(info->name))
                if (info->io_type == clientList[head][j]->GetType()) 
                    {
                    info->c_lock = clientList[head][j]->GetLock();
                    return(STS_OK);
                    }
            }
        // if we make it out of the for loop then
        return(EVXIO_STS_NO_CLIENT);
        }
    return (EVXIO_STS_EMPTY);
    }    

   
//
// Local Variables:
// c-file-style: "ltx"
// End:
//










