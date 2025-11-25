//////////////////////////////////////////////////////////////////////
//             Copyright 2014, Xcerra Corporation
//
// Author: Jim Panopulos
// generate_command_notification.cxx
//
//	This class is used by the processes that want to generate a state
//	notification. The class is the RPC for state notification in the
//	generating side. The low level communication is hidden from the
//	generating proccesses.
//
//	The state notification process is fully asynchronous.
//
//
//////////////////////////////////////////////////////////////////////

#include "generate_command_notification.hxx"
#include "include/sock_ipc.hxx"
#include "include/cmds.h"
#include "LockFd.h"


//-h- GenerateCommandNotification::GenerateCommandNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts) 
//
// Constructor
//
GenerateCommandNotification::GenerateCommandNotification(char *tester_name, int head_num, STS &sts)
    {
    sipc = new SOCK_IPC (tester_name,eNicif,sts);
    
    allocated_sipc = YES;    
    hd = head_num;
    dest = DEV_NICIF;
    }


//-h- GenerateCommandNotification::GenerateCommandNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts) 
//
// Constructor
//
GenerateCommandNotification::GenerateCommandNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts)
    {
    allocated_sipc = NO;
    sipc = sock_ipc;
    hd = head_num;
    dest = DEV_NICIF;

    }

//-h- GenerateCommandNotification::~GenerateCommandNotification() 
//
// Destructor
//
GenerateCommandNotification::~GenerateCommandNotification()
    {
    //printf("In ~GenerateCommandNotification()\n");
    if (allocated_sipc)
	{
	//printf("Deleting SOCK_IPC\n");
	if (sipc)
	    delete sipc;
	}
    }


//-h- GenerateCommandNotification::wait_for_reply(WORD expected_reply_cmd, STS &sts) 
//
// Called when waiting for a reply from the other side.
//
void GenerateCommandNotification::wait_for_reply(WORD expected_reply_cmd, STS &sts)
{
    while (1)
    {
	sts.clear();
	msg.read_reply(expected_reply_cmd, sts);
	//command mismatch
	if (sts.code() == STS_BAD_REPLY)
	{
	    fprintf(stderr, "Warning: GenerateCommandNotification: Reply command mismatch due to previous timeout, gobbling data: %s\n",sts.msg());
	}
	//timeouts and other errors
	else if ((sts.code() == UNIX_STS) && (strstr(sts.msg(),"timeout")))
	{
	    return;
	}
	else if (!sts.ok())
	    return;
	else
	{
	    break;
	}
    } 

}


void GenerateCommandNotification::RecipeDecodeAvailable(const std::string &recipe_text, bool &result, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    msg.write_msg(sipc, static_cast<WORD>(dest), CMD_RECIPE_AVAILABLE_NOTIFICATION, static_cast<WORD>(hd), DSP_OK, sts);
    if (!sts.ok())
	return;   

    int rsize = recipe_text.size();
    msg.write_data(&rsize, sizeof(rsize), sts);
    if (!sts.ok())
	return;

    //write the text message
    if (rsize > 0) {
	sts.clear();
	msg.write_lstr((char *)recipe_text.c_str(),sts);
	if (!sts.ok())
	    return;
    }
     
    //close write
    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_RECIPE_AVAILABLE_NOTIFICATION, sts);
    if (!sts.ok())
	return;
    
    //read the result
    sts.clear();
    msg.read_data(&result, sizeof(result), sts);
    if (!sts.ok())
        return;
    
    msg.close_read(sts); 

}

void GenerateCommandNotification::RecipeStatus(const EVX_RECIPE_PARSE_STATUS &status, STS &sts)
{
    //write the command
    msg.write_msg(sipc, static_cast<WORD>(dest), CMD_RECIPE_STATUS_NOTIFICATION, static_cast<WORD>(hd), DSP_OK, sts);
    if (!sts.ok())
	return;   

    EVX_RECIPE_PARSE_STATUS data = status; // cannot send const to write_data.
    msg.write_data(&data, sizeof(data), sts);
    if (!sts.ok())
	return;

    //close write
    msg.close_write(sts);

    //no need to read anything back, fully asynchronous

}

