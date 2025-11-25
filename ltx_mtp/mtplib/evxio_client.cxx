//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio_client.cxx
// 
//      This class provides the client side of the evxio RPC for
//	routing table manipulation.
//
//      Client Applications (EVXA) must include mtplib/evxio_client.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/evxio_client.o
//		/vobs/ltx_mtp/mtplib/envision/evxio_client.o
//////////////////////////////////////////////////////////////////////

#include "mtplib/evxio_client.hxx"
#include "include/evxio_cmds.hxx"
#include "include/evxio_sts.h"
#include "LockFd.h"

EVXIO_CLIENT::EVXIO_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts)
{
    sipc = sock_ipc;
    hd = head;
    dest = DEV_EVXIO;
}

EVXIO_CLIENT::~EVXIO_CLIENT()
{
    sipc = 0;
}

void EVXIO_CLIENT::evxioAddClient(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_ADD_CLIENT, sts, ALL);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_ADD_CLIENT, status, sts);   
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}
    
    
void EVXIO_CLIENT::evxioDelClient(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_DEL_CLIENT, sts, NT);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_DEL_CLIENT, status, sts);
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}

void EVXIO_CLIENT::evxioAddStrm(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_ADD_STRM, sts, NTS);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_ADD_STRM, status, sts);    
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}

void EVXIO_CLIENT::evxioDelStrm(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_DEL_STRM, sts, NTS);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_DEL_STRM, status, sts);    
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}

void EVXIO_CLIENT::evxioSetStrm(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_SET_STRM, sts, NTS);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_SET_STRM, status, sts);    
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}

void EVXIO_CLIENT::evxioGetStrm(EVXIO_CLIENT_MSG *info, STS &sts)
{
    //LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_GET_STRM, sts, NT);
    if (!sts.ok())
        return;
    //*************** 
    //msg.read_reply_msg(status,sts);
    msg.read_reply(EVXIO_R_GET_STRM,sts);
    if (!sts.ok())
        return;
    msg.read_data(&info->strm_list, sizeof(unsigned int), sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);    
    if (!sts.ok())
        return;
    //if (status) sts.error(status,"%s",staToMsg(status));
    if (msg.rhdr()->status) sts.error(msg.rhdr()->status,"%s",staToMsg(msg.rhdr()->status));
}

int EVXIO_CLIENT::evxioGetNumClients(STS &sts)
{
    int num;
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,EVXIO_GET_NUM_CLIENTS,hd,STS_OK,sts);
    if (sts.ok())
        msg.close_write(sts);
    if (!sts.ok())
        return(0);
    //*************** 
    msg.read_reply(EVXIO_R_GET_NUM_CLIENTS, sts);
    if (!sts.ok())
        return(0);
    msg.read(num,sts);
    if (!sts.ok())
        return(0);   
    msg.close_read(sts);
    return(num);
}

int EVXIO_CLIENT::evxioGetNumDataviewerClients(STS &sts)
{
    int num;
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,EVXIO_GET_NUM_DATAVIEWER_CLIENTS,hd,STS_OK,sts);
    if (sts.ok())
        msg.close_write(sts);
    if (!sts.ok())
        return(0);
    //*************** 
    msg.read_reply(EVXIO_R_GET_NUM_DATAVIEWER_CLIENTS, sts);
    if (!sts.ok())
        return(0);
    msg.read(num,sts);
    if (!sts.ok())
        return(0);   
    msg.close_read(sts);
    return(num);
}

void EVXIO_CLIENT::evxioGetClient(int index, EVXIO_CLIENT_MSG *info, STS &sts)
{
    //LWORD status;
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,EVXIO_GET_CLIENT,hd,STS_OK,sts);
    if (!sts.ok())
        return;
    msg.write(index, sts);
    if (!sts.ok())
        return;
    msg.close_write(sts);
    if (!sts.ok())
        return;
    //*************** 
    //msg.read_reply_msg(status,sts);
    msg.read_reply(EVXIO_R_GET_CLIENT,sts);
    if (!sts.ok())
        return;
    msg.read_lstr_buff(info->name, MAX_CLIENT_NAME, sts);
    if (!sts.ok())
        return;
    msg.read_data (&info->io_type, sizeof(EV_IO_TYPE), sts);
    if (!sts.ok())
        return;
    msg.read_data (&info->strm_list, sizeof(unsigned int), sts);
    if (!sts.ok())
        return;
    msg.read_data (&info->flush_type, sizeof(EV_IO_FLUSH), sts);
    if (!sts.ok())
        return;
    msg.read_data( &info->pid, sizeof( signed int ), sts );
    if (!sts.ok())
        return;
    msg.read_lstr_buff(info->path, MAX_PNAME, sts);
    if (!sts.ok())
        return;

    info->display[0] = '\0';
    
    msg.close_read(sts);
    if (!sts.ok()) return;
    //if (status) sts.error(status,"%s",staToMsg(status));
    if (msg.rhdr()->status) sts.error(msg.rhdr()->status,"%s",staToMsg(msg.rhdr()->status));
}

void EVXIO_CLIENT::evxioWriteToStream(unsigned int streamList,
                                      const char *buffer, STS &sts)
{
    LockFd lock(sipc);

    if (!buffer)
    {
        sts.error(EXC_STS, "EVXIO_CLIENT::evxioWriteToStream: Null pointer in argument 'buffer'");
        return;
    }    
    int len = strlen(buffer);
    if (len == 0) { return; }

    // support multiple streams on far side by having nicif get the stream list and write the streams from there
    IO_WRITE_HDR hdr;
    hdr.seek = streamList;
    msg.write_msg(sipc, dest, EVXIO_WRITE_STRM, hd, STS_OK, sts);
    if (sts.ok()) { msg.write_data(&hdr, sizeof(IO_WRITE_HDR), sts); }
    if (sts.ok()) { msg.write_data(static_cast<void*>(const_cast<char*>(buffer)), len, sts); }
    if (sts.ok()) { msg.close_write(sts); }
}

int EVXIO_CLIENT::evxioCheckForClient(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_CHK_CLIENT, sts, NT);
    if (!sts.ok())
        return(-1);
    rpcRdReply(EVXIO_R_CHK_CLIENT, status, sts);   
    if (!sts.ok())
        return(-1);
    return((int)status);
}

void EVXIO_CLIENT::evxioGetClientPid( EVXIO_CLIENT_MSG* info, STS& sts )
{
    LockFd lock(sipc);

    rpcWrite( info, EVXIO_GET_CLIENT_PID, sts, NT );
    if( !sts.ok() ) return;


    msg.read_reply( EVXIO_R_GET_CLIENT_PID, sts );
    if( !sts.ok() ) return;

    msg.read_data( &info->pid, sizeof( signed int ), sts );
    if( !sts.ok() ) return;

    msg.close_read( sts );
    if( !sts.ok() ) return;

    if( msg.rhdr()->status )
        sts.error( msg.rhdr()->status, "%s", staToMsg( msg.rhdr()->status ));
}

void EVXIO_CLIENT::evxioSetLock(EVXIO_CLIENT_MSG *info, STS &sts)
{
    LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_SET_LOCK, sts, NTL);
    if (!sts.ok())
        return;
    rpcRdReply(EVXIO_R_SET_LOCK, status, sts);    
    if (!sts.ok())
        return;
    if (status) sts.error(status,"%s",staToMsg(status));
}

void EVXIO_CLIENT::evxioGetLock(EVXIO_CLIENT_MSG *info, STS &sts)
{
    //LWORD status;
    LockFd lock(sipc);

    rpcWrite(info, EVXIO_GET_LOCK, sts, NT);
    if (!sts.ok())
        return;
    //*************** 
    //msg.read_reply_msg(status,sts);
    msg.read_reply(EVXIO_R_GET_LOCK,sts);
    if (!sts.ok())
        return;
    msg.read_data(&info->c_lock, sizeof(boolean), sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);    
    if (!sts.ok())
        return;
    //if (status) sts.error(status,"%s",staToMsg(status));
    if (msg.rhdr()->status) sts.error(msg.rhdr()->status,"%s",staToMsg(msg.rhdr()->status));
}

void  EVXIO_CLIENT::rpcWrite(EVXIO_CLIENT_MSG *info, WORD cmd, STS &sts, READ_MODE mode)
{
    msg.write_msg(sipc,dest,cmd,hd,STS_OK,sts);
    if (!sts.ok())
        return;
    msg.write_lstr(info->name, sts);
    if (!sts.ok())
        return;
    msg.write_lstr(info->display, sts);
    if (!sts.ok())
        return;
    msg.write_data(&info->io_type,sizeof(EV_IO_TYPE), sts);
    if (!sts.ok())
        return;
    
    if(mode == NTL)
    {
        msg.write_data(&info->c_lock, sizeof(boolean), sts);
        if (!sts.ok())
            return;
    }
    else if(mode >= NTS)
    {
        msg.write_data(&info->strm_list, sizeof(unsigned int), sts);
        if (!sts.ok())
            return;

        if (mode == ALL)
        {
            msg.write_data(&info->flush_type,sizeof(EV_IO_FLUSH), sts);
            if (!sts.ok())
                return;

            if (info->io_type == EV_IO_TYPE_SOCKET)
            {
                msg.write_lstr(info->path, sts);
                if (!sts.ok())
                    return;
            }
        }
    }
    msg.close_write(sts);
}

void  EVXIO_CLIENT::rpcRdReply(WORD xrpl, LWORD &status, STS &sts)
{
    msg.read_reply_msg(xrpl,status,sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);
}

// void  EVXIO_CLIENT::rpcRdRplnData(EVXIO_CLIENT_MSG *info, LWORD &status, STS &sts)
// {
//     msg.read_reply_msg(status,sts);
//     if (!sts.ok())
//         return;
    
//     msg.read_data(info, sizeof(EVXIO_CLIENT_MSG), sts);
//     if (!sts.ok())
//         return;

//     msg.close_read(sts);    
// }

const char *EVXIO_CLIENT::staToMsg(LWORD status)
{
    switch(status)
    {
        case EVXIO_STS_CLIENT_EXIST:    return(EVXIO_STS_CLIENT_EXIST_M);
        case EVXIO_STS_NO_CLIENT:       return(EVXIO_STS_NO_CLIENT_M);
        case EVXIO_STS_BAD_CLIENT_TYPE: return(EVXIO_STS_BAD_CLIENT_TYPE_M);
        case EVXIO_STS_STRM_NOT_DEF:    return(EVXIO_STS_STRM_NOT_DEF_M);
        case EVXIO_STS_EMPTY:           return(EVXIO_STS_EMPTY_M);
        case EVXIO_STS_FILE_OPEN_FAILED: return(EVXIO_STS_FILE_OPEN_FAILED_M);
	case EVXIO_STS_LOCK_SET:	return(EVXIO_STS_LOCK_SET_M);
        case EVXIO_STS_UNKNOWN:
        default:                        return(EVXIO_STS_UNKNOWN_M);
    }
}

//
// Local Variables:
// c-file-style: "ltx"
// End:
//

