/******************************************************************
 *		Copyright 1999, LTX Corporation, Westwood, MA
 *
 *	Author: Shah Alam
 *	eim_proc_client.cxx
 *
 *      99-04-28  Shah Alam  Created
 *
 ******************************************************************/
//Add the following includes for sockets
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/param.h>

#include "eim_proc_client.hxx"


//-h- EIM_PROC_CLIENT::EIM_PROC_CLIENT(char *testerName, int headNum, STS &sts)
//
//
//   Constructor
//
EIM_PROC_CLIENT::EIM_PROC_CLIENT(char *testerName, int headNum, STS &sts)

    {
    if ((headNum != 1) && (headNum != 2))
	{
	sts.error (STS_ERROR,"constructor: EIM_PROC_CLIENT  Bad head '%d' (must be 1 or 2)\n",head);
	return;
	}
    head = headNum;
    dest = DEV_EIM_PROC;

    //connect to EIM_Proc
    sipc = new SOCK_IPC (testerName, eForeman, sts);
    
    }

//-h- EIM_PROC_CLIENT::~EIM_PROC_CLIENT()
//
//
//   Destructor
//
EIM_PROC_CLIENT::~EIM_PROC_CLIENT()
    {
      if (sipc)
        {
        delete sipc;
        sipc = NULL;
        }
   
    }

//-h- EIM_PROC_CLIENT::sendConnectEimProc(int port_number, STS& sts)
//
//    Send the command to initiate a custom socket connection
//
void EIM_PROC_CLIENT::sendConnectEimProc(int port_number, char *eim_name, STS& sts)
    {
    char HostName[MAXHOSTNAMELEN]; 
    exec_msg message;

    message.mtype = EXEC_CONNECT_SOCKET;
    message.p1 = head;
  
    sts.clear();
    msg.write_msg(sipc, dest, EV_INTERTOOL, head, STS_OK, sts);
    if(!sts.ok())
	return;
 
    //write message struct
    sts.clear();
    msg.write_data((void*)&message, sizeof(message), sts);
    if(!sts.ok())
	return;

    //write the syncronous flag
    boolean syncronous = FALSE;
    sts.clear();
    msg.write_data((void*)&syncronous, sizeof(syncronous), sts);
    if(!sts.ok())
	return;

    //write port number to EIM_Proc
    sts.clear();
    msg.write_data(&port_number, sizeof(port_number), sts);
    if(!sts.ok())
	return;

    //write host name to EIM_Proc
    sts.clear();
    gethostname(HostName, sizeof(HostName));
    msg.write_lstr(HostName, sts);
    if(!sts.ok())
	return;

    //write eim name to EIM_Proc
    sts.clear();
    msg.write_lstr(eim_name, sts);
    if(!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;

    //read reply from socket
    LWORD status;
    sts.clear();
    msg.read_reply_msg(status, sts);
    if(!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);

    }

//-h- EIM_PROC_CLIENT::sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
//                                        int responseNeeded, int fid, STS& sts)
//
// 	Sends a command to the EIM_Proc
//	
void EIM_PROC_CLIENT::sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData,
					 int responseNeeded, int fid, STS& sts)
    {
    if((commandData == NULL) || (commandData[0] =='\0'))
	{
	sts.error(STS_ERROR,"No valid command to send\n");
	return;
	}

    exec_msg message;
 
    message.mtype = EXEC_EXTINTF_COMMAND;
    message.p1 = address;
    message.p2 = fid;
    message.p3 = responseNeeded;
    message.param1 = (int16)head;
    message.param2 = (int16)port_type;
    
    sts.clear();
    msg.write_msg(sipc, DEV_EIM_PROC, EV_INTERTOOL, head, STS_OK, sts);
    if(!sts.ok())
	return;
 
    //write message struct
    sts.clear();
    msg.write_data((void*)&message, sizeof(message), sts);
    if(!sts.ok())
	return;
    
    //write the syncronous flag
    boolean syncronous = FALSE;
    sts.clear();
    msg.write_data((void*)&syncronous, sizeof(syncronous), sts);
    if(!sts.ok())
	return;

    //write command data to EIM_Proc
    sts.clear();
    msg.write_lstr(commandData, sts);
    if(!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;

    //read reply from socket
    LWORD status;
    sts.clear();
    msg.read_reply_msg(status, sts);
    if(!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
    
    }

//-h- EIM_PROC_CLIENT::getExtIntfData(ExtIntfPort port_type, int address, char *responseData,
//                                    int fid, STS& sts)
//
//     Gets data from the EIM_proc
//
void EIM_PROC_CLIENT::getExtIntfData(ExtIntfPort port_type, int address, char *responseData,
				     int fid, STS& sts)
    {
    if(responseData == NULL)
	{
	sts.error(STS_ERROR,"Not valid buffer to hold data\n");
	return;
	}

    exec_msg message;
    
    message.mtype = EXEC_EXTINTF_DATA;
    message.p1 = address;
    message.p2 = fid;
    message.p3 = head;
    message.param1 = (int16)port_type;
  
    sts.clear();
    msg.write_msg(sipc, DEV_EIM_PROC, EV_INTERTOOL, head, STS_OK, sts);
    if(!sts.ok())
	return;
 
    //write message struct
    sts.clear();
    msg.write_data((void*)&message, sizeof(message), sts);
    if(!sts.ok())
	return;

    //write the syncronous flag
    boolean syncronous = FALSE;
    sts.clear();
    msg.write_data((void*)&syncronous, sizeof(syncronous), sts);
    if(!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;

    //read reply from socket
    LWORD status;
    sts.clear();
    msg.read_reply_msg(status, sts);
    if(!sts.ok())
       return;

    //get data from EIM_Proc
    sts.clear();
    msg.read_lstr_buff(responseData, BUFSIZ, sts);
    if(!sts.ok())
	return;
        
    //close read
    sts.clear();
    msg.close_read(sts);

    }
