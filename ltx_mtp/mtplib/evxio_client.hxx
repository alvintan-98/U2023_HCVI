//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio_client.hxx
// 
//      This is the header file for the class EVXIO_CLIENT
//      provides the client side of the evxio RPC for
//	routing table manipulation.
//
//      Client Applications (EVXA) must include mtplib/evxio_client.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/evxio_client.o
//		/vobs/ltx_mtp/mtplib/envision/evxio_client.o
//////////////////////////////////////////////////////////////////////
#ifndef EVXIO_CLIENT_HXX
#define EVXIO_CLIENT_HXX

#include <stdio.h>
#include "include/evxio.hxx"
#include "include/io_cmds.h"

class EVXIO_CLIENT
{
private:
    
    SOCK_IPC *sipc;  //this is the connection to evxio and will be
	             //passed in via the constructor
    int hd;
    IPC_MSG msg;
    int dest;

    EVXIO_CLIENT();
    EVXIO_CLIENT(const EVXIO_CLIENT &);
    EVXIO_CLIENT & operator= (const EVXIO_CLIENT &);

    void rpcWrite(EVXIO_CLIENT_MSG *info,
                  WORD              cmd,
                  STS              &sts,
                  READ_MODE        mode = NT);
    
    void rpcRdReply(WORD xrpl, LWORD &status, STS &sts);
//     void rpcRdRplnData(EVXIO_CLIENT_MSG *info, LWORD &status, STS &sts);

    const char *staToMsg(LWORD status);
    
public:

    EVXIO_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts);
    ~EVXIO_CLIENT();

    void evxioAddClient(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioDelClient(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioGetClient(int index,
                        EVXIO_CLIENT_MSG *info,
                        STS &sts);
    void evxioAddStrm(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioDelStrm(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioSetStrm(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioGetStrm(EVXIO_CLIENT_MSG *info, STS &sts);
    int  evxioGetNumClients(STS &sts);
    int  evxioGetNumDataviewerClients(STS &sts);
    void evxioWriteToStream(unsigned int streamList,
                            const char *buffer, STS &sts);
    int  evxioCheckForClient(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioGetClientPid( EVXIO_CLIENT_MSG* info, STS& sts );
    void evxioSetLock(EVXIO_CLIENT_MSG *info, STS &sts);
    void evxioGetLock(EVXIO_CLIENT_MSG *info, STS &sts);
};

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif
