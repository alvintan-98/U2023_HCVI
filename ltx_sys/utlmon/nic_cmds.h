/*******************************************************************************
 *             Copyright 2004, LTX Corporation, Westwood, MA
 *
 * Author: Yufeng Xiong
 * nic_cmds.h  --  
 *
 # Define come nicmond related commands constants
 *******************************************************************************
 */

#ifndef NIC_CMDS_H
#define NIC_CMDS_H

#include <unistd.h>
#include "include/sock_ipc.hxx"

#define UNKNOWN_NICMOND_CMD 		       -1
#define TERMINATE_NICMOND_CMD  			0    //first used command for now
#define NICMOND_GET_UTLRT_ARGS                  1
#define NICMOND_GET_EVRT_ARGS                   2


#define NICMOND_CMD_OK           1    //successful
#define NICMOND_CMD_FAIL         0    //command failed
#define NICMOND_CMD_SOCKET_FAIL  -1   //cannot connect to socket
#define NICMOND_CMD_WRITE_FAIL   -2   //cannot write to socket
#define NICMOND_CMD_READ_FAIL    -3   //cannot write to socket

inline int nicmond_cmd (const char *testerName, int command, int timeout=-1)
{
    STS sts;
    SOCK_IPC nicClient(testerName, eNicmond, sts);

    if (!sts.ok())
        return NICMOND_CMD_SOCKET_FAIL;

    // Set the socket timeout
    if (timeout >= 0)
    {
        nicClient.set_read_timeout(timeout);
    }
    
    if (write(nicClient.sid(), &command, sizeof(command)) != sizeof(command))
        return NICMOND_CMD_WRITE_FAIL;

    int result;
    result = nicClient.read_ready(sts);
    if (!sts.ok() || result != 1)
        return NICMOND_CMD_READ_FAIL;
 
    if (read(nicClient.sid(), &result, sizeof(result)) != sizeof(result))
        return NICMOND_CMD_READ_FAIL;

    return result;
}

/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif

