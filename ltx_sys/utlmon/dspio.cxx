////////////////////////////////////////////////////////////////////////////////
//           Copyright 1985 - 1988, LTX Corporation
//
//
// dspio.c  -  Contains dispatcher and routines for dsp file io.
//
//
//  Revision History:
//  95-03-23    sherryl fl_write() fixed writing of continuation blocks of data.
//  04-27-94    dano    Completed port to UNIX.
//  10-09-90    JHP     Changed file i/o to support mailboxes
//  12-21-89    FLB     Changed routine fl_close_tc_files to use FORCE_COMMAND_B
//                          rather than FORCE_COMMAND since it has been changed.


#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <errno.h>
#include <sys/errno.h>
#include <netinet/in.h>
#include <malloc.h>
#include <stdlib.h>

#include "include/nic_subs.h"
#include "include/cmds.h"
#include "include/io_cmds.h" 
#include "include/cmd_sts.h"
#include "include/dsp_sts.h"
#include "include/io_sts.h"
#include "include/dspio.ph"
#include "include/dsp_main.ph"
#include "util/ltx_trans_path.h"
#include "include/dsp_lib.ph"

//////////Global Vars:
BOOL debug_mbox = TRUE;

//////////Prototypes:
static void file_commands(DSP_HDR *cmd);
static LWORD errno_to_flsts(int error);
static const char *flmd_to_access(WORD fl_mode);
static void fl_close(DSP_HDR *cmd);
static void fl_close_tc_files(DSP_HDR *cmd);
static void fl_delete(DSP_HDR *cmd);
static void fl_exist(DSP_HDR *cmd);
static void fl_flush(DSP_HDR *cmd);
static void fl_open(DSP_HDR *cmd);
static void fl_read(DSP_HDR *cmd);
static void fl_truncate(DSP_HDR *cmd);
static void fl_write(DSP_HDR *cmd, TEXT *data_ptr=NULL, LCOUNT seek=0);
static void io_flush(DSP_HDR *cmd);
static void io_read(DSP_HDR *cmd);
//static void io_write(DSP_MSG *cmd);
static FILE *openSocket(char *portFilePath, LWORD *status);
    
//////////Functions:
/*-h- void io_commands (cmd) 
 * 
 *      DSP_MSG *cmd    - file command to execute 
 * 
 *      Io_commands dispatches to the routine appropriate to cmd->cmd.  If
 *      command is appropriate for files only, calls file_commands to dispatch
 *      or return an error.  Otherwise, calls a specific io_routine. 
 */ 
 
void io_commands(DSP_HDR *cmd)
    {
    DSP_HDR buf;

    SOCK_IPC * dest_sock;
    
    switch (cmd->cmd)
        {
    case IO_CLOSE:
    case IO_CLOSE_TC_FILES:
    case IO_DELETE:
    case IO_EXIST:
    case IO_OPEN:
    case IO_TRUNCATE:
        file_commands (cmd); 
        break;
        
    case IO_FFLUSH:
        io_flush (cmd);
        break;
        
    case IO_READ:
        io_read (cmd);
        break;
        
    case IO_WRITE:
        io_write (cmd);
        break;
        
    default:
        if (is_command(cmd->cmd) && reply_needed(cmd->cmd))
            {
            memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
            format_dsp_hdr(&buf, DEV_IO, cmd->source, (cmd->cmd + 1), cmd->head, STS_UNKNOWN_CMD);
            dest_sock = objAttached (&objects[id(cmd->source)], &buf);
            if (dest_sock)
                sendMsg(&objects[id(cmd->source)], &buf, msg_cmd);
            } 
        
        logDSP_MSG(fileAndDebug, "Unknown i/o command (io_commands)", cmd);
        gobble(cmd);
        break;
        }
    }


/*-h- void file_commands (cmd) 
 * 
 *      DSP_MSG *cmd    - file command to execute 
 * 
 *      File_commands dispatches to the routine appropriate to cmd->cmd if
 *      object is a file.  Otherwise, returns an error. 
 */ 
 
static void file_commands(DSP_HDR *cmd) 
    {
    DSP_HDR buf; 
    OBJECT  *obj;
    SOCK_IPC * dest_sock;

    obj=&objects[id(cmd->dest)];   

    if (obj->flags & (TYPE_FILE | TYPE_IO))
        {
        switch (cmd->cmd)
            {
            case IO_CLOSE:
                fl_close (cmd);
                break;
            case IO_CLOSE_TC_FILES:
                fl_close_tc_files (cmd); 
                break;
            case IO_DELETE:
                fl_delete (cmd);
                break;
            case IO_EXIST:
                fl_exist (cmd);
                break;    
            case IO_OPEN:
                fl_open (cmd);
                break;
            case IO_TRUNCATE:
                fl_truncate (cmd);
                break;
            default:
                if (is_command(cmd->cmd) && reply_needed(cmd->cmd)) 
                    {
                    memset(reinterpret_cast<void*>(&buf), 0, sizeof(DSP_HDR));
                    format_dsp_hdr(&buf, DEV_IO, cmd->source, (cmd->cmd + 1),
                                   cmd->head, STS_UNKNOWN_CMD);
                    dest_sock = objAttached (&objects[id(cmd->source)], &buf);
                    if (dest_sock)
                        sendMsg(&objects[id(cmd->source)], &buf, msg_cmd);
                    } 
                logDSP_MSG(fileAndDebug, "Unknown file command (file_commands)", cmd);
                gobble(cmd);
                break;
            }
        }

    else if (obj->flags & TYPE_PAD)
        {
        format_dsp_hdr(&buf, DEV_IO, cmd->source, IO_R_CLOSE, 
                       cmd->head, IO_UNIMPL_FOR_PADS);
        dest_sock = objAttached (&objects[id(buf.dest)], &buf);
        if (dest_sock)
            sendMsg(&objects[id(buf.dest)], &buf, msg_cmd);
        gobble(cmd);
        }

    else if (obj->flags & TYPE_OCS)
        {
        format_dsp_hdr(&buf, DEV_IO, cmd->source, IO_R_CLOSE, 
                        cmd->head, IO_UNIMPL_FOR_OCS); 
        dest_sock = objAttached (&objects[id(buf.dest)], &buf);
        if (dest_sock)
            sendMsg(&objects[id(buf.dest)], &buf, msg_cmd); 
        gobble (cmd);
        }  

    else
        {
        logStatus(fileAndDebug, "Unknown file flags: %d. Exiting, anticipating restart.\n", obj->flags);
        cleanup_utlnic(1, FALSE, true);  // Exit with hopes of nicmond restart.
        }
    }


/*-h- LWORD errno_to_flsts(int error)
 *
 *      int error - UNIX error status
 *
 *      errno_to_flsts returns the file status corresponding to the UNIX
 *      error status.
 */

static LWORD errno_to_flsts(int error)
    {
    switch(error)
        {
    case EPERM:      return(IO_UNIX_EPERM);
    case ENOENT:      return(IO_UNIX_ENOENT);
    case ESRCH:      return(IO_UNIX_ESRCH);
    case EINTR:      return(IO_UNIX_EINTR);
    case EIO:      return(IO_UNIX_EIO);
    case ENXIO:      return(IO_UNIX_ENXIO);
    case E2BIG:      return(IO_UNIX_E2BIG);
    case ENOEXEC:      return(IO_UNIX_ENOEXEC);
    case EBADF:      return(IO_UNIX_EBADF);
    case ECHILD:      return(IO_UNIX_ECHILD);
    case EAGAIN:      return(IO_UNIX_EAGAIN);
    case ENOMEM:      return(IO_UNIX_ENOMEM);
    case EACCES:      return(IO_UNIX_EACCES);
    case EFAULT:      return(IO_UNIX_EFAULT);
    case ENOTBLK:      return(IO_UNIX_ENOTBLK);
    case EBUSY:      return(IO_UNIX_EBUSY);
    case EEXIST:      return(IO_UNIX_EEXIST);
    case EXDEV:      return(IO_UNIX_EXDEV);
    case ENODEV:      return(IO_UNIX_ENODEV);
    case ENOTDIR:      return(IO_UNIX_ENOTDIR);
    case EISDIR:      return(IO_UNIX_EISDIR);
    case EINVAL:      return(IO_UNIX_EINVAL);
    case ENFILE:      return(IO_UNIX_ENFILE);
    case EMFILE:      return(IO_UNIX_EMFILE);
    case ENOTTY:      return(IO_UNIX_ENOTTY);
    case ETXTBSY:      return(IO_UNIX_ETXTBSY);
    case EFBIG:      return(IO_UNIX_EFBIG);
    case ENOSPC:      return(IO_UNIX_ENOSPC);
    case ESPIPE:      return(IO_UNIX_ESPIPE);
    case EROFS:      return(IO_UNIX_EROFS);
    case EMLINK:      return(IO_UNIX_EMLINK);
    case EPIPE:      return(IO_UNIX_EPIPE);
    default:         return(IO_UNIX_UNSPECIFIED);
        }
    }

/*-h- char *flmd_to_access(fl_mode)
 *
 *      WORD    fl_mode - ltx access type
 * 
 *      Flmd_to_access translates the ltx access type to a UNIX access
 *      type.
 */

static const char *flmd_to_access(WORD fl_mode)
    {
    switch (fl_mode)
        {
        case IOMD_READ:         return("r");
        case IOMD_WRITE:        return("w+");
        case IOMD_READ_WRITE:   return("r+");  // Must seek to beginning of file later.
        case IOMD_UPDATE:       return("r+");  // Does not seem to be generated in tc.  Leaving in anyways.
        case IOMD_APPEND:       return("r+");
        case IOMD_MBOX:         return("\0");  // This is really for a socket.
        default:                return("r");
        }
    }


/*-h- void fl_close (cmd)
 *
 *      DSP_MSG *cmd    - IO_CLOSE command
 *
 *      Fl_close closes a file.
 */

static void fl_close(DSP_HDR *cmd)
    {                                         
    OBJECT      *obj;   
    IO_CLOSE_T  p;
    LWORD       status=STS_OK;
    obj = &objects[id (cmd->dest)];

    SOCK_IPC * dest_sock;
    
    //    p   = (IO_CLOSE_T *) cmd->data;
    nic_msg.read_data (&p, sizeof (IO_CLOSE_T));
                                   
    if (fclose(obj->fp)==EOF)  // Error on close.
        status=errno_to_flsts(errno);

    if ((!(obj->flags & TYPE_USOCKET)) && p.dlt)
        {
        const char *temp = ltx_transform_path(obj->fileName); 
        if (remove( temp )!=0) // Don't log an error if file was not deleted.
            {
            logStatus(fileAndDebug, "Error deleting file [%s].\n", obj->fileName);
            logDSP_MSG(fileAndDebug, "Command (fl_close):", cmd);
            }
        delete [] temp;
        }
    
    if (status!=STS_OK) 
        logDSP_MSG(fileAndDebug, "Error with command (fl_close):", cmd);
    else     
        {         // This TYPE_DLOG stuff does not seem to be used.  Leaving it in, but commented out.
//        if (obj->flags & TYPE_DLOG)  /* If dlog, also free real object */
//            {
//            obj->list->obj->obj_num.obj.tag -= 1;
//            init_object (obj->list->obj->obj_num, DST_UNUSED, TYPE_UNDEF, NO);
//                 
//            init_object (obj->obj_num, obj->dst, obj->flags, NO); 
//            }
//        else 
//            { 
//            if (obj->list)  /* If object is dlog file, also re-init dlog */
//                {
//                if (obj->list->obj->flags & TYPE_DLOG)
//                    {
//                   dlog = obj->list->obj;
//                    init_object (dlog->obj_num, dlog->dst, dlog->flags, NO); 
//                    }
//                }

            obj->obj_num.obj.tag = 0;       // Nullify object tag.

            init_object (obj->obj_num, DST_UNUSED, TYPE_UNDEF, NO); 

            status = STS_OK;
//            }
        }

    format_dsp_hdr( &out_buf, cmd->dest, cmd->source, IO_R_CLOSE, cmd->head, status); 
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
    }


/*-h- void fl_close_tc_files (cmd)
 *
 *      DSP_MSG *cmd    - IO_CLOSE_TC_FILES command
 *
 *      Fl_close_tc_files walks through the object table and closes any
 *      open tc files.
 */

static void fl_close_tc_files(DSP_HDR *cmd)
    {
    LWORD   status; 

    SOCK_IPC * dest_sock;
    
    if ((cmd->source != DEV_TC) && !(cmd->status & FORCE_COMMAND_B))
        status = DSP_BAD_OBJECT_ID;
       
    else   
        {  
        close_tc_files();
        status = STS_OK;
        }

    format_dsp_hdr( &out_buf, cmd->dest, cmd->source, IO_R_CLOSE_TC_FILES, 
                    cmd->head, status); 
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
    }

/*-h- void fl_delete (cmd)
 *
 *      DSP_MSG *cmd    - IO_DELETE command
 *
 *      Fl_delete deletes a file.
 */

static void fl_delete(DSP_HDR *cmd)
    {                                         
    //    IO_DELETE_T *p; 
    TEXT        pname[MAX_PNAME];
    LWORD       status=STS_OK;
    STS sts;

    SOCK_IPC * dest_sock;
    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, sizeof(str_data));
     
    // CAUTION: string read!
    //    p = (IO_DELETE_T *) cmd->data;
    nic_msg.read_data (str_data, cmd->len, sts);
    
    //    strcpy(pname, p->pname);
    strcpy(pname, str_data);

    const char *temp = ltx_transform_path(pname);
    if ( remove( temp )!=0)
        {
        delete [] temp;
        status=errno_to_flsts(errno);
        logStatus(fileAndDebug, "Error deleting file [%s].\n", pname);
        logDSP_MSG(fileAndDebug, "Command (fl_delete):", cmd);
        }
    else
        {
        delete [] temp;
        status=STS_OK;
        }

    format_dsp_hdr( &out_buf, cmd->dest, cmd->source, IO_R_DELETE, cmd->head, status); 
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
    }


/*-h- void fl_exist (cmd)
 *
 *      DSP_MSG *cmd    - IO_EXIST command
 *
 *      Fl_exists check to see if a file exists.
 */

static void fl_exist(DSP_HDR *cmd)
    {                                         
    BOOL fexist;
    
    SOCK_IPC * dest_sock;
    STS sts;

    TEXT str_data[MAX_MBUF];
    memset(str_data, 0, sizeof(str_data));

    format_dsp_hdr ( &out_buf, cmd->dest, cmd->source, IO_R_EXIST, cmd->head, STS_OK); 
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);

    if (dest_sock)
        {
        nic_msg.read_data (str_data, cmd->len, sts);
        fexist = ((ltx_access((str_data), F_OK)==0) ? TRUE : FALSE);
        nic_msg.write_msg (dest_sock, out_buf);
        nic_msg.write_data (&fexist, sizeof (BOOL));
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_data);
        }
    }



/*-h- void fl_flush (cmd)
 *
 *      DSP_MSG *cmd    - IO_TRUNCATE command
 *
 *      Fl_flush writes data to a file.  It is the same as IO_WRITE except
 *      that a reply is returned.
 */

static void fl_flush(DSP_HDR *cmd)
    {                                         
    BYTE            *data;
    unsigned int    len;    
    OBJECT          *obj;
    int             offset;
    //    IO_FLUSH_T      *p;
    BYTE            src_id;
    LWORD           status=STS_OK;
    DSP_HDR msg;
    STS sts;

    SOCK_IPC * dest_sock;
    LCOUNT flseek;
    BYTE str_data[MAX_MBUF];
    memset(str_data, 0, sizeof(str_data));

    obj     = &objects[id(cmd->dest)];
    src_id  = id (cmd->source);

    // Caution: data ptr!
    //    p       = (IO_FLUSH_T *) cmd->data;
    nic_msg.read_data (&flseek, sizeof (LCOUNT));
    nic_msg.read_data (str_data, cmd->len - sizeof (LCOUNT), sts);
    
    //    offset = (int)p->seek; 
    //    data    = p->data;
    offset = (int)flseek; 
    data    = str_data;

    if (!(obj->flags & TYPE_USOCKET))  // Don't bother to seek on sockets.
        if (fseek(obj->fp, offset, SEEK_SET)==-1)
            status=errno_to_flsts(errno);

    len = ((unsigned int)cmd->len) - sizeof(IO_FLUSH_HDR);
    
    if (!obj->attached)
        logStatus(dnif, "Attempt to write to non-attached object, output discarded\n");
    else  // If it is attached.
        if (fwrite(data, sizeof(BYTE), len, obj->fp)!=len)
            status=errno_to_flsts(errno);
    
    if (status!=STS_OK) 
        logDSP_MSG(fileAndDebug, "Error in write (fl_flush):", cmd);
    
    while (!cmd->eoc)
        { 
        if (!readMsg(&objects[src_id], &msg))
            {
            close_request(objects[src_id].event, &objects[src_id]);
            return;
            }
                               
        cmd=&msg; 

        if (cmd->cmd != CMD_DATA)
            { 
            logStatus(fileAndDebug, "Non-data cmd in continuation (fl_flush).\n");
            gobble(cmd);
            status = STS_NON_DATA_CONT;
            break;
            }

        //        data = cmd->data;
        nic_msg.read_data (str_data, cmd->len, sts);
        data = str_data;
        
        if (!obj->attached)
            logStatus(dnif, "Attempt to write to non-attached object, output discarded\n");
        else  // If it is attached.
            if (fwrite(data, sizeof(BYTE), cmd->len, obj->fp)!=cmd->len)
                {
                if (status == STS_OK)   // Don't write over a bad status.
                    status=errno_to_flsts(errno);
                logDSP_MSG(fileAndDebug, "Error in write (fl_flush continuation):", cmd);
                }  
        } // WHILE
                
    if (fflush(obj->fp)==EOF)
        {
        if (status == STS_OK)   // Don't write over a bad status.
            status = errno_to_flsts(errno);
        logDSP_MSG(fileAndDebug, "Error in fflush (fl_flush):", cmd);
        }  

    format_dsp_hdr(&out_buf, cmd->dest, cmd->source, IO_R_FFLUSH, cmd->head, status);
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
    }

static FILE *openSocket(char *portFilePath, LWORD *status)
    {
    struct sockaddr server;
    int sock, port=0;
    FILE *portFile=NULL, *socketFP=NULL;
    char hostname[256], string[256];
    
    if ((portFile=ltxhome_fopen(portFilePath, "r")) == NULL)
        {
        *status=errno_to_flsts(errno);
        logStatus(fileAndDebug, "Error opening port file at [%s].\n", portFilePath);
        return(NULL);
        }

    fgets(hostname, 256, portFile);
    fgets(string, 256, portFile);
    port=atoi(string);
    fclose(portFile);
    hostname[strlen(hostname)-1]='\0';  // Eliminate newline read in by fgets.
    
    if ((sock=socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
        char szError[1024]; 
        *status=errno_to_flsts(errno);
        logStatus(fileAndDebug, "Error with socket() call. [%s]\n", strerror_r(errno, szError, 1024));
        return(NULL);
        }

//    hp=gethostbyname(hostname);

   char buf_host[1024];
   int rc, err;
   struct hostent hbuf;
   struct hostent *hp;

   rc = gethostbyname_r(hostname, &hbuf, buf_host, 1024, &hp, &err);

   if (0 != rc || NULL == hp)
   {
       perror("openSocket : gethostbyname_r");
       return(NULL);
   }

    server.sa_family=AF_INET;
    *(u_short *)(&server.sa_data[0])=htons(port);
    memcpy(&(server.sa_data[2]), hp->h_addr_list[0], hp->h_length);

    if (connect(sock, &server, sizeof(server)) < 0)
        {
        *status=errno_to_flsts(errno);
        logStatus(fileAndDebug, "Error with socket connect() call. Errno=%d.\n", errno);
        return(NULL);
        }

    socketFP=fdopen(sock, "w+");
    
    return(socketFP);
    }
    
/*-h- void fl_open(cmd)
 *
 *      DSP_MSG *cmd    - IO_OPEN command
 *
 *      Fl_open opens a file.
 */

static void fl_open(DSP_HDR *cmd)
    {                                         
    char fileAccess[5];
    FILE *fp=NULL;
    LCOUNT len;
    OBJECT *obj; 
    OBJ_NUM obj_num;
    IO_R_OPEN_T p2;  
    struct stat buf;
    LWORD status=STS_OK;
    STS sts;
    SOCK_IPC * dest_sock;
    WORD flaccess;
    TEXT str_data[MAX_MBUF];
    struct stat stat_buf;
    int    fd, err;

    memset(str_data, 0, sizeof(str_data));

    nic_msg.read_data (&flaccess, sizeof (WORD));
    nic_msg.read_data (str_data, cmd->len - sizeof (WORD), sts);

    strcpy(fileAccess, flmd_to_access(flaccess));
    
    if ((strcmp(fileAccess, "r+")==0) && (ltx_access(str_data, F_OK)!=0))
        strcpy(fileAccess, "w+");   // r+ will not create a file if it is not there, w+ will. 
    
    if (flaccess==IOMD_MBOX)  // If it is a socket. dano
        {
        const char *temp1 = ltx_transform_path(str_data);
        if ((fp=openSocket( (char *)temp1, &status)) == NULL)
            {
            status=errno_to_flsts(errno);
            logStatus(fileAndDebug, "Error opening socket at portfile [%s].\n", str_data);
            logDSP_MSG(fileAndDebug, "Command (fl_open):", cmd);
            }
        delete [] temp1;
        }
    else                             // It is a regular file.
        {
        if ((fp=ltxhome_fopen(str_data, fileAccess))==NULL)
            {
            status=errno_to_flsts(errno);
            logStatus(fileAndDebug, "Error opening file [%s].\n", str_data);
            logDSP_MSG(fileAndDebug, "Command (fl_open):", cmd);
            }
        else // No error opening file.
            {   
            if (flaccess == IOMD_READ_WRITE) // Must rewind position to beginning of file.
                rewind(fp);
            if (flaccess == IOMD_APPEND) // Must set position to end-of-file.
                if (fseek(fp, 0, SEEK_END)==-1)
                    status=errno_to_flsts(errno);
            }
        }

    if (status!=STS_OK)
        {
        format_dsp_hdr( &out_buf, cmd->dest, cmd->source, IO_R_OPEN, cmd->head, status);
        dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
        if (dest_sock)
            sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
        }
    else
        {
        obj_num=new_object_num(); 
        if (flaccess != IOMD_MBOX)
            init_object (obj_num, DST_IO, TYPE_FILE, YES); 
        else   // Socket open.
            init_object (obj_num, DST_IO, TYPE_FILE | TYPE_USOCKET, YES); 

        obj=&objects[obj_num.obj.id];
        obj->fp=fp;
        const char *temp2 = ltx_transform_path(str_data);
        obj->fileName=(char *)malloc(strlen(temp2)+1); // +1 for /0 termination.
        strcpy(obj->fileName, temp2);  // Copy filename to object structure (needed for
                                                               // delete upon close).
        delete [] temp2;

        if (!(obj->flags & TYPE_USOCKET))  // Don't determine the length of a socket.
            {
            ltx_stat(str_data, &buf);
            len=buf.st_size;
            }
        else 
            len = 0;

        format_dsp_hdr ( &out_buf, cmd->dest, cmd->source, IO_R_OPEN, 
                        cmd->head, STS_OK);

        dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
        if (dest_sock)
            {
            nic_msg.write_msg (dest_sock, out_buf);
            p2.obj_num = obj_num.num; 
            p2.type    = (obj->flags & TYPE_USOCKET) ? IO_TYPE_MBOX : IO_TYPE_FILE; 
            p2.len     = len;

            p2.st_mode = 0;
            fd = fileno(fp);
            if (fd > 0)
                {
                err = fstat(fd, &stat_buf);
                if (err == 0)
                    p2.st_mode = stat_buf.st_mode;
                }

            nic_msg.write_data (&p2, sizeof (IO_R_OPEN_T));
            sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_data);
            }
       }

    }

         
/*-h- void fl_read (cmd)
 *
 *      DSP_MSG *cmd    - IO_READ command
 *
 *      Fl_read reads data from the objects described by cmd->dest and returns
 *      the data in a reply.  Returns IO_END_OF_FILE as the status of the
 *      last reply buffer if entire data was not able to be read.
 */

static void fl_read(DSP_HDR *cmd)
    {
    OBJECT          *obj; 
    int             offset;
    IO_READ_T       p;   
    ssize_t          retlen;
    LCOUNT          size;
    //    BYTE            *ptr;
    TEXT ptr[MAX_MBUF];
    LWORD           status=STS_OK;

    WORD len_done;
    SOCK_IPC * dest_sock;
    memset(ptr, 0, sizeof(ptr));
    
    obj     = &objects[id (cmd->dest)];

    //    p       = (IO_READ_T *) cmd->data;
    nic_msg.read_data (&p, sizeof (IO_READ_T));
    
    offset = (int)p.seek;

    if (!(obj->flags & TYPE_USOCKET))   // Seek to the correct offset (unless object is a socket).
        if (fseek(obj->fp, offset, SEEK_SET)==-1)
            status=errno_to_flsts(errno);
            
    format_dsp_hdr(&out_buf, cmd->dest, cmd->source, IO_R_READ, cmd->head, status);
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        nic_msg.write_msg (dest_sock, out_buf);
                            
    size = p.bytes;

    while (size)
        {
        //        out_buf.len = (unsigned short)LTX_MIN(size, MAX_MBUF); // Minimum.
        len_done = (unsigned short)LTX_MIN(size, MAX_MBUF); // Minimum.

        if (obj->flags & TYPE_USOCKET) // Socket read.
            {
            //            ptr = out_buf.data;
            //            if ((retlen=read(fileno(obj->fp), ptr, out_buf.len)) <= 0)
            if ((retlen=read(fileno(obj->fp), ptr, len_done)) <= 0)
                {
                logStatus(dnif, "Attempt to read from non-attached socket partner.\n");
                status=IO_UNIX_ENOENT;
                obj->attached=FALSE;  // Assume partner is down.
                }
            }
        else // Normal file read.
            //            if ((retlen=fread(out_buf.data, sizeof(BYTE), out_buf.len, obj->fp))==0)
            if ((retlen=fread(ptr, sizeof(BYTE), len_done, obj->fp))==0)
                status=errno_to_flsts(errno);

        if (status!=STS_OK) // If an error in reading.
            {
            //            out_buf.len     = 0;
            out_buf.eoc     = YES;
            out_buf.status  = status;
            if (dest_sock)
                sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
            logDSP_MSG(fileAndDebug, "Error in read (fl_read):", cmd); 
            return;
            }   

        //        if (retlen < out_buf.len)
        if (retlen < len_done)
            {
            //            out_buf.len     = (unsigned short) retlen;
            out_buf.status  = IO_END_OF_FILE; 
            //            out_buf.eoc     = YES;
            if (dest_sock)
                {
                nic_msg.write_data (ptr, (unsigned short) retlen);
                sendMsg(&objects[id (out_buf.dest)], &out_buf, msg_data);
                }
            return;
            }

        //        size -= out_buf.len; 
        size -= len_done; 

        if (size == 0)
            {
            if (dest_sock)
                {
                nic_msg.write_data (ptr, (unsigned short) retlen);
                sendMsg(&objects[id (out_buf.dest)], &out_buf, msg_data);
                }
            }
        else
            {
            if (dest_sock)
                nic_msg.write_data (ptr, len_done);
            }
            //            out_buf.eoc = YES;

        //        sendMsg(&objects[id (out_buf.dest)], &out_buf);

        out_buf.cmd = CMD_DATA;
        }
    }


/*-h- void fl_truncate (cmd)
 *
 *      DSP_MSG *cmd    - IO_TRUNCATE command
 *
 *      Fl_truncate truncates the file at the current seek position.
 *      There does not seem to be any instance in the sybsystem where this
 *      command is actually sent to the nicif.  I ported it, but did not test
 *      because of this.  -dano
 */

static void fl_truncate(DSP_HDR *cmd)
    {                                         
    OBJECT          *obj; 
    int             offset;
    IO_TRUNCATE_T   p;
    LWORD           status=STS_OK;
    SOCK_IPC * dest_sock;

    obj     = &objects[id(cmd->dest)];

    //    p       = (IO_TRUNCATE_T *) cmd->data;
    nic_msg.read_data (&p, sizeof (IO_TRUNCATE_T));
    
    offset = (int)p.seek;

    if (ftruncate(fileno(obj->fp), offset) == -1)
        {
        status=errno_to_flsts(errno);
        logDSP_MSG(fileAndDebug, "Error in truncate. Command (fl_truncate):", cmd); 
        }

    format_dsp_hdr(&out_buf, cmd->dest, cmd->source, IO_R_TRUNCATE, cmd->head, status); 
    dest_sock = objAttached (&objects[id(out_buf.dest)], &out_buf);
    if (dest_sock)
        sendMsg(&objects[id(out_buf.dest)], &out_buf, msg_cmd);
    }


/*-h- void fl_write (cmd)
 *
 *      DSP_MSG *cmd    - IO_TRUNCATE command
 *
 *      Fl_write writes data to a file.  IO_WRITE does not require a reply.
 *      Therefore, any errors are just logged.  
 */

static void fl_write(DSP_HDR *cmd, TEXT *data_ptr, LCOUNT seek)
    {                                         
    BYTE            *data;
    unsigned int    len;    
    OBJECT          *obj;
    signed int offset;
    //    IO_WRITE_T      *p;
    BYTE            src_id;
    DSP_HDR msg;
    int error=-1;
    STS sts;

    LCOUNT flseek;
    BYTE str_data[MAX_MBUF];
    memset(str_data, 0, sizeof(str_data));

    obj     = &objects[id(cmd->dest)];
    src_id  = id(cmd->source);

    // read_data(ALL data, not IO_WRITE_T).
    //    p       = (IO_WRITE_T *) cmd->data;
    //    offset = p->seek;
    //    data    = p->data;
    if (data_ptr)
        {
        offset = seek;
        data    = (CAST_OK BYTE*)data_ptr;
        }
    else
        {
        nic_msg.read_data (&flseek, sizeof(LCOUNT));
        nic_msg.read_data (str_data, cmd->len - sizeof (LCOUNT), sts);
        offset = flseek;
        data = str_data;
        }

    len=((unsigned int)cmd->len) - sizeof(IO_WRITE_HDR);

    if (!(obj->flags & TYPE_USOCKET))  // Don't bother to seek on sockets.
        {
        if (fseek(obj->fp, offset, SEEK_SET)==-1)
            error=errno;

        if (fwrite(data, sizeof(BYTE), len, obj->fp)!=len)
            error=errno;
        }
    else // A socket write.
        {
        if (!obj->attached)
            logStatus(dnif, "Attempt to write to non-attached socket-based object, output discarded\n");
        else  // If it is attached.
            if (write(fileno(obj->fp), data, len) == -1)
                error=errno;
        }

    if (error>0)
        logStatus(fileAndDebug, "UNIX Error #%d. (fl_write)\n", error);
    
    while (!cmd->eoc)
        { 
        if (!readMsg(&objects[src_id], &msg))
            {
            close_request(objects[src_id].event, &objects[src_id]);
            return;
            }
        
        cmd=&msg; 
        
        if (cmd->cmd != CMD_DATA)
            {
            logStatus(fileAndDebug, "Non-data cmd in continuation (fl_flush).\n");
            gobble (cmd);
            break;
            }
        //        data = cmd->data; 
        nic_msg.read_data (str_data, cmd->len, sts);
        data = str_data;
        
        if (!obj->attached)
            logStatus(dnif, "Attempt to write to non-attached object, output discarded\n");
        else  // If it is attached.
            if (fwrite(data, sizeof(BYTE), cmd->len, obj->fp)!=cmd->len)
                logStatus(fileAndDebug, "UNIX Error #%d. (fl_write continuation)\n", error);
        }
    
    fflush(obj->fp);
    }


/*-h- void io_flush (cmd)
 *
 *      DSP_MSG *cmd    - IO_TRUNCATE command
 *
 *      Io_flush calls fl_flush if object is a file.  If object is a pad or
 *      the ocs, sends command to devif.
 */

static void io_flush(DSP_HDR *cmd)
    {                    
    OBJECT *obj;
    SOCK_IPC * dest_sock;

    obj=&objects[id(cmd->dest)];
                     
    if (obj->flags & TYPE_FILE)
        fl_flush (cmd);

    else if ((obj->flags & TYPE_PAD) || (obj->flags & TYPE_OCS))
        {
        dest_sock = objAttached (obj, cmd);
        if (dest_sock)
            sendMsg(obj, cmd, msg_relay);
        }
    else
        {
        logStatus(fileAndDebug, "io_flush: unknown file flags: %d\n", obj->flags);
        logDSP_MSG(fileAndDebug, "In DSP_MSG:", cmd);
        }
    }


/*-h- void io_read (cmd)
 *
 *      DSP_MSG *cmd    - IO_READ command
 *
 *      Io_read calls fl_read if object is a file.  If object is a pad or
 *      the ocs, sends command to devif.
 */

static void io_read(DSP_HDR *cmd) {                    
    OBJECT *obj;

    SOCK_IPC * dest_sock;
    
    obj=&objects[id(cmd->dest)];

    if (obj->flags & TYPE_FILE)
        fl_read(cmd);
    else if ((obj->flags & TYPE_PAD) || (obj->flags & TYPE_OCS))
        {
        dest_sock = objAttached (obj, cmd);
        if (dest_sock)
            sendMsg(obj, cmd, msg_relay);
        }
    else
        {
        logStatus(fileAndDebug, "io_read: unknown file flags: %d\n", obj->flags);
        logDSP_MSG(fileAndDebug, "In DSP_MSG:", cmd);
        }
}


/*-h- void io_write (cmd)
 *
 *      DSP_MSG *cmd    - IO_WRITE command
 *
 *      Io_write calls fl_write if object is a file.  If object is a pad or
 *      the ocs, sends command to devif.
 */

void io_write(DSP_HDR *cmd, TEXT *data_ptr, LCOUNT seek)
    {
    OBJECT *obj;
    BYTE    src_id;
    DSP_HDR msg;
    obj = &objects[id(cmd->dest)];

    SOCK_IPC * dest_sock;
    LCOUNT flseek;
                     
    if (obj->flags & TYPE_FILE)
        fl_write(cmd, data_ptr, seek);
    
    else if ((obj->flags & TYPE_PAD) || (obj->flags & TYPE_OCS))
        { // else if
        if (!obj->attached)    // Don't bother to send if devif not there.
            {
            logDSP_MSG(fileAndDebug, "Error: Destination object not attached.", cmd);
            gobble (cmd);
            return;
            }

        dest_sock = objAttached (obj, cmd);
        if (dest_sock)
            {
            if (data_ptr)
                {
                flseek = seek;
                nic_msg.write_msg (dest_sock, *cmd);
                nic_msg.write_data (&flseek, sizeof (LCOUNT));
                nic_msg.write_data (data_ptr, strlen(data_ptr));
                sendMsg(obj, cmd, msg_data);
                }
            else
                sendMsg(obj, cmd, msg_relay);
            }
        
        src_id=id(cmd->source);
        while (!cmd->eoc)
            {
            if (!readMsg(&objects[src_id], &msg))
                {
                close_request(objects[src_id].event, &objects[src_id]);
                return;
                }

            cmd=&msg;
            if (cmd->cmd!=CMD_DATA)
                {
                logDSP_MSG(fileAndDebug, "Non-data cmd in continuation (io_write):", cmd);
                gobble(cmd);
                break;
                }
            dest_sock = objAttached (obj, cmd);
            if (dest_sock)
                sendMsg(obj, cmd, msg_relay); 
            } 
        }
    else
        {
        logStatus(fileAndDebug, "io_write: unknown file flags: %d\n", obj->flags);
        logDSP_MSG(fileAndDebug, "In DSP_MSG:", cmd);
        }
    }








