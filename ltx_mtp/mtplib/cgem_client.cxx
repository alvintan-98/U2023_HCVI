/******************************************************************
 *		Copyright 2010, LTX-Credence Corporation
 *
 *	Author: Jim Panopulos
 *	gem_client.cxx
 *
 *      10-31-2012  Jim Panopulos  Created
 *
 ******************************************************************/
#include <errno.h>
#include "include/cmds.h"
#include "cgem_client.hxx"
#include "LockFd.h"

//-h- CGEM_CLIENT::CGEM_CLIENT(char *testerName, int headNum, STS &sts)
//
//
//   Constructor
//
CGEM_CLIENT::CGEM_CLIENT(char *testerName, int headNum, STS &sts) : hd(headNum), testername(testerName)
{
    if ((headNum != 1) && (headNum != 2)) {
	sts.error (STS_ERROR,"constructor: CGEM_CLIENT  Bad head '%d' (must be 1 or 2)\n",hd);
	return;
    }
    hd = headNum;
    dest = DEV_CGEM;

    //connect to EIM_Proc
    sipc = new SOCK_IPC (testerName, eCGem, sts);
    
}

//-h- CGEM_CLIENT::~CGEM_CLIENT()
//
//
//   Destructor
//
CGEM_CLIENT::~CGEM_CLIENT()
{
    if (sipc) {
        delete sipc;
        sipc = NULL;
    }
}

//-h-  CGEM_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
//
//     Waits for the correct command and checks for timeouts
//
void CGEM_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
{
    while (1)
    {
	sts.clear();
	msg.read_reply(expected_reply_cmd, sts);
	//command mismatch
	if (sts.code() == STS_BAD_REPLY)
	{
	    fprintf(stderr, "Warning: CGEM Reply command mismatch due to previous timeout, gobbling data: %s\n",sts.msg());
	}
	//unknown command
	if (sts.code() == STS_UNKNOWN_CMD)
	{
	    fprintf(stderr, "Warning: CGEM Reply command mismatch gobbling data: %s\n",sts.msg());
	    sts.clear();
	    msg.close_read(sts);
	    return;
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


//-h-  CGEM_CLIENT::msg_command(WORD expected_reply_cmd, STS &sts)
//
//     Trys to send the command.  If fail will reconnect the socket once.
//
void CGEM_CLIENT::msg_command(const WORD &command, STS &sts)
{
    // Need to check if cgem went away and came back (debug cgem got restarted).
    // The read will fail if the socket is no longer valid.
    // The problem is a read will block if there's nothing to read.
    // Use select and return immediatley and the return will be 0 if there's nothing to read.
    // If val is greater than 0 then the socket has something to tell us.
    // Do recv with PEEK to see if there's anything on the socket.
    // recv will return -1 if the socket is not valid.
    // Checking the select before doing teh recv makes it so we don't block on the recv.

    bool needNewSocket = (NULL == sipc ? true : false);
    if (!needNewSocket) {
	fd_set r_fd;
	struct timeval l_tmo;
	l_tmo.tv_sec = l_tmo.tv_usec = 0;
	FD_ZERO(&r_fd);
	FD_SET(sipc->sid(), &r_fd);
	bool done = false;
	while (!done) {
	    int val = select(sipc->sid()+1, &r_fd, NULL, NULL, &l_tmo);

	    if (val > 0) {  
		done = true;
		char l_oob;
		if (recv(sipc->sid(), &l_oob, 1, MSG_PEEK) < 1) needNewSocket = true;
	    }
	    else if (val < 0) {
		// If an error occured on the select then we need a new socket
		// unless EINTR.  In that case our system call was interrupted 
		// and we need to try again.
		if (errno != EINTR) {
		    needNewSocket = true;
		    done = true;
		}		
	    }
	    else {
		// no data on socket so just continue.
		done = true;
	    }
	}
    }

    if (needNewSocket) {  // reconnect 1 time and try again
	if (sipc) {
	    delete sipc;
	    sipc = NULL;
	}
	//connect to cgem
	sts.clear();
	sipc = new SOCK_IPC ((char*)testername.c_str(), eCGem, sts);
	if (!sts.ok()) {
	    delete sipc;
	    sipc = NULL;
	    return;
	}
    }
    sts.clear();
    msg.write_msg(sipc,dest,command,hd,DSP_OK,sts);
}

void CGEM_CLIENT::GetStatus(EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_STATUS, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_STATUS, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
}

void CGEM_CLIENT::GetRecipeList(std::vector<std::string> &recipeList, EVX_GemStatus &result, STS &sts)
{
#if defined (LINUX_TARGET)
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_RECIPE_LIST, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_RECIPE_LIST, sts);
    if (!sts.ok())
        return;

    // clear the recipeList
    if(recipeList.size() > 0)
	recipeList.erase(recipeList.begin(), recipeList.end());

    // Get the number of robots to stuff
    int num_recipe;
    sts.clear();
    msg.read(num_recipe,sts);
    if (!sts.ok())
	return;

    // stuff the recipe list
    char *name = NULL; 
    for(int ii=0; ii<num_recipe; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	recipeList.push_back(name);
	delete []name;
	if(!sts.ok()) 
	    return;
    }

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);

#endif
}

void CGEM_CLIENT::UploadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_UPLOAD_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_UPLOAD_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::DownloadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_DOWNLOAD_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_DOWNLOAD_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::CreateRecipe(const std::string &pcPPID, const std::string &pcPPBody, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_CREATE_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPBody.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_CREATE_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::DeleteRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_DELETE_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_DELETE_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::LoadRecipe(const std::string &pcPPID, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_LOAD_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_LOAD_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}


void CGEM_CLIENT::OpenRecipe(const std::string &pcPPID, std::string &strPath, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_OPEN_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_OPEN_RECIPE, sts);
    if (!sts.ok())
        return;

   // stuff the path
    char *name = NULL; 
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (name) {
	std::string temp((const char *)name);
	strPath = temp;
	delete []name;
	name = NULL;
    }
    if(!sts.ok()) 
	return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::CloseRecipe(const std::string &pcPPID, const std::string &strPath, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_CLOSE_RECIPE, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcPPID.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the path
    sts.clear();
    msg.write_lstr((TEXT *)strPath.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_CLOSE_RECIPE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::GetLinkState(EVX_GemLinkState &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_LINK_STATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_LINK_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::GetDefaultLinkState(EVX_GemLinkState &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_DEFAULT_LINK_STATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_DEFAULT_LINK_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::GetControlState(EVX_GemControlState &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_CONTROL_STATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_CONTROL_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::GetDefaultControlState(EVX_GemControlState &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_DEFAULT_CONTROL_STATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_DEFAULT_CONTROL_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::GetSpoolState(EVX_GemSpoolState &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_GET_SPOOL_STATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_GET_SPOOL_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::SetLinkState(const bool blEnabled, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_SET_LINK_STATE, sts);
    if (!sts.ok())
	return;

    // write the enable
    sts.clear();
    msg.write_data( (void *)&blEnabled, sizeof( blEnabled ), sts );
    if( !sts.ok() ) 
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_SET_LINK_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::SetDefaultLinkState(const bool blEnabled, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_SET_DEFAULT_LINK_STATE, sts);
    if (!sts.ok())
	return;

    // write the enable
    sts.clear();
    msg.write_data( (void *)&blEnabled, sizeof( blEnabled ), sts );
    if( !sts.ok() ) 
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_SET_DEFAULT_LINK_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::SetControlState(const EVX_GemControlState controlState, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_SET_CONTROL_STATE, sts);
    if (!sts.ok())
	return;

    // write the state
    sts.clear();
    msg.write_data( (void *)&controlState, sizeof( controlState ), sts );
    if( !sts.ok() ) 
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_SET_CONTROL_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::SetDefaultControlState(const EVX_GemControlState controlState, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_SET_DEFAULT_CONTROL_STATE, sts);
    if (!sts.ok())
	return;

    // write the state
    sts.clear();
    msg.write_data( (void *)&controlState, sizeof( controlState ), sts );
    if( !sts.ok() ) 
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_SET_DEFAULT_CONTROL_STATE, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::SendMsgToHost(const std::string &pcMessage, EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_MSG_TO_HOST, sts);
    if (!sts.ok())
	return;

    // send the string
    sts.clear();
    msg.write_lstr((TEXT *)pcMessage.c_str(),sts);
    if (!sts.ok())
	return;
 
    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_MSG_TO_HOST, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}

void CGEM_CLIENT::AckMsgReceived(EVX_GemStatus &result, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg_command(CMD_CGEM_ACK_MSG_RECEIVED, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_write(sts);
    if( !sts.ok() ) 
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_CGEM_ACK_MSG_RECEIVED, sts);
    if (!sts.ok())
        return;

    // get the result
    sts.clear();
    msg.read_data( &result, sizeof( result ), sts );
    if( !sts.ok() ) 
	return;

    // close the read
    sts.clear();
    msg.close_read(sts);
    
}


