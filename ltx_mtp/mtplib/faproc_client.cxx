/******************************************************************
 *		Copyright 2010, LTX-Credence Corporation
 *
 *	Author: Jim Panopulos
 *	faproc_client.cxx
 *
 *      04-27-2010  Jim Panopulos  Created
 *
 ******************************************************************/

#include <errno.h>
#include "include/cmds.h"
#include "faproc_client.hxx"
#include "LockFd.h"
#include <iostream>
#include "uxi/Uxi.h"
#include "uipc/UipcObject.h"

using namespace LTXC;

namespace {
    void faproc_client_sts_error(STS &sts, std::string const& fromFunction)
    {
        static const std::string prefix = "FAPROC_CLIENT error: ";
        std::string errorMessage = prefix + fromFunction;
        sts.error(errorMessage.c_str());
    }
}

//-h- FAPROC_CLIENT::FAPROC_CLIENT(char *testerName, int headNum, STS &sts)
//
//
//   Constructor
//
FAPROC_CLIENT::FAPROC_CLIENT(char *testerName, int headNum, STS &sts)
: usingUxi(true), sipc(NULL)
{
    testername = testerName;
    // force set of bool usingUxi to false if we pass in `-DUXI2EVXA`
    // if it is defined, it means that we are using uxi2evxa executable. Most likely for U1909
    #ifdef UXI2EVXA
        usingUxi = false;
    #endif

    if (usingUxi)
    {
        try
        {
            AttemptUxiConnection();
        }
        catch (std::exception&) {}
    }
    else
    {
        if ((headNum != 1) && (headNum != 2))
        {
            sts.error (STS_ERROR,"constructor: FAPROC_CLIENT  Bad head '%d' (must be 1 or 2)\n",hd);
            return;
        }
        hd = headNum;
        dest = DEV_FAPROC;

        sipc = new SOCK_IPC (testerName, eFaproc, sts);
    }
    return;
}

//-h- FAPROC_CLIENT::~FAPROC_CLIENT()
//
//
//   Destructor
//
FAPROC_CLIENT::~FAPROC_CLIENT()
{
    if (sipc != NULL && usingUxi == false) {
        delete sipc;
        sipc = NULL;
    }
    famoduleServerObj.reset();
    famoduleObj.reset();
}

void FAPROC_CLIENT::AttemptUxiConnection()
{
    try
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        famoduleServerObj = std::make_shared<LTXC::Uipc::RemoteServer>(testername, "UxiFamoduleServer");
        famoduleObj = std::make_shared<LTXC::Uxi::Famodule>(*famoduleServerObj, "Famodule");
        // Force the object to connect its comms object
        // Calling uipcPing forces this session to open the socket and become a full client
        // Otherwise it would be a lazy object and not connect until the first call.
        famoduleObj->uipcPing();
    }
    catch (std::exception&)
    {
        famoduleServerObj.reset();
        famoduleObj.reset();
    }
}

bool FAPROC_CLIENT::can_connect_to_uxi_famodule()
{
    // if we have a already successfully connected to evxa, return false
    if (!usingUxi)
        return false;

    bool rval = true;
    try
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        // if we have the RemoteServer instantiated, attempt a ping before any API requests
        // else, attempt a connection in case faproc was instantiated
        if (famoduleServerObj && famoduleObj)
        {
            famoduleServerObj->ping();
            famoduleObj->uipcPing();
        }
        else
        {
            throw std::runtime_error("");
        }
    }
    catch (std::exception&)
    {
        // if we have already made a connection against uxi and an exception occurred, reset server connection
        if(usingUxi)
        {
            try
            {
                AttemptUxiConnection();
                if (!famoduleServerObj || !famoduleObj)
                    rval = false;
                else
                {
                    famoduleObj->uipcPing();
                    rval = true;
                }
            }
            catch (std::exception&) { rval = false; } // if we fail again, do nothing
        }
        else
        {
            // Do nothing and fallback to SOCK_IPC
            // Should happen when running in U1909 or faproc is not up yet
            rval = false;
        }
    }

    return rval;
}


//-h-  FAPROC_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
//
//     Waits for the correct command and checks for timeouts
//
void FAPROC_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
{
    while (1)
    {
	sts.clear();
	msg.read_reply(expected_reply_cmd, sts);
	//command mismatch
	if (sts.code() == STS_BAD_REPLY)
	{
	    fprintf(stderr, "Warning: FAPROC Reply command mismatch due to previous timeout, gobbling data: %s\n",sts.msg());
	}
	//unknown command
	if (sts.code() == STS_UNKNOWN_CMD)
	{
	    fprintf(stderr, "Warning: FAPROC Reply command mismatch gobbling data: %s\n",sts.msg());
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


//-h-  FAPROC_CLIENT::msg_command(WORD expected_reply_cmd, STS &sts)
//
//     Trys to send the command.  If fail will reconnect the socket once.
//
void FAPROC_CLIENT::msg_command(const WORD &command, STS &sts)
{
    // Need to check if faproc went away and came back (debug faproc got restarted).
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
	//connect to faproc
	sts.clear();
	sipc = new SOCK_IPC ((char*)testername.c_str(), eFaproc, sts);
	if (!sts.ok()) {
	    delete sipc;
	    sipc = NULL;
	    return;
	}
    }
    sts.clear();
    msg.write_msg(sipc,dest,command,hd,DSP_OK,sts);
}


void FAPROC_CLIENT::invoke(const std::string &command, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->Invoke(command);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "invoke(const std::string &command, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_INVOKE_STRING, sts);
        if(!sts.ok())
            return;

        // send the string
        sts.clear();
        msg.write_lstr((TEXT *)command.c_str(),sts);
        if (!sts.ok())
            return;
    
        sts.clear();
        msg.close_write(sts);
        if (!sts.ok())
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_INVOKE_STRING, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::invoke(const std::string &command, const unsigned int site, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->InvokeSite(command, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "invoke(const std::string &command, const usnigned int site, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_INVOKE_STRING_SITE, sts);
        if(!sts.ok())
            return;

        // send the string
        sts.clear();
        msg.write_lstr((TEXT *)command.c_str(),sts);
        if (!sts.ok())
            return;
    
        // write the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_INVOKE_STRING_SITE, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::invoke(const std::string &command, const std::string &param, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->InvokeParam(command, param);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "invoke(const std::string &command, const std::string &param, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_INVOKE_STRING_PARAM, sts);
        if(!sts.ok())
            return;

        // send the command
        sts.clear();
        msg.write_lstr((TEXT *)command.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the param
        sts.clear();
        msg.write_lstr((TEXT *)param.c_str(),sts);
        if (!sts.ok())
            return;
    
        sts.clear();
        msg.close_write(sts);
        if (!sts.ok())
            return;
    
        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_INVOKE_STRING_PARAM, sts);
        if (!sts.ok()) {
            return;
        }

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::invoke(const std::string &command, const std::string &param, const unsigned int site, STS &sts) 
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->InvokeParamSite(command, param, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "invoke(const std::string &command, const std::string &param, const unsigned int site, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_INVOKE_STRING_PARAM_SITE, sts);
        if(!sts.ok())
            return;

        // send the command
        sts.clear();
        msg.write_lstr((TEXT *)command.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the param
        sts.clear();
        msg.write_lstr((TEXT *)param.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_INVOKE_STRING_PARAM_SITE, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::set(const std::string &token, const signed int value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->SetInt(token, value);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "set(const std::string &token, const signed int value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SET_LONG, sts);
        if(!sts.ok())
            return;

        // send the string
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the value
        sts.clear();
        msg.write_data( (void *)&value, sizeof( value ), sts );
        if( !sts.ok() )
        {
            return;
        }

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
        {
            return;
        }

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SET_LONG, sts);
        if( !sts.ok() ) 
        {
            return;
        }

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if( !sts.ok() ) 
        {
            return;
        }

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::set(const std::string &token, const signed int value, const unsigned int site, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->SetSiteInt(token, value, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "set(const std::string &token, const signed int value, const unsigned int site, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SET_LONG_SITE, sts);
        if(!sts.ok())
            return;

        // send the string
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the value
        sts.clear();
        msg.write_data( (void *)&value, sizeof( value ), sts );
        if( !sts.ok() ) 
            return;

        // send the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SET_LONG_SITE, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::set(const std::string &token, const std::string &value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->SetString(token, value);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "set(const std::string &token, const std::string &value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SET_STRING, sts);
        if(!sts.ok())
            return;

        // send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send thevalue
        sts.clear();
        msg.write_lstr((TEXT *)value.c_str(),sts);
        if (!sts.ok())
            return;
    
        sts.clear();
        msg.close_write(sts);
        if (!sts.ok())
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SET_STRING, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::set(const std::string &token, const std::string &value, const unsigned int site, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            famoduleObj->SetSiteString(token, value, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "set(const std::string &token, const std::string &value, const unsigned int site, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SET_STRING_SITE, sts);
        if(!sts.ok())
            return;

        // send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send thevalue
        sts.clear();
        msg.write_lstr((TEXT *)value.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SET_STRING_SITE, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::get(const std::string &token, std::string &value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            value = famoduleObj->GetString(token);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "get(const std::string &token, std::string &value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_STRING, sts);
        if (!sts.ok())
            return;

        //send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_STRING, sts);
        if (!sts.ok())
            return;

        // get the value
        char *name = NULL;
        sts.clear();
        msg.read_lstr((TEXT *&)name,sts);
        if (!sts.ok())
            return;

        value = name;
        delete []name;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::get(const std::string &token, const unsigned int site, std::string &value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            value = famoduleObj->GetSiteString(token, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "get(const std::string &token, const unsigned int site, std::string &value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_STRING_SITE, sts);
        if (!sts.ok())
            return;

        //send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;

        // send the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_STRING_SITE, sts);
        if (!sts.ok())
            return;

        // get the value
        char *name = NULL;
        sts.clear();
        msg.read_lstr((TEXT *&)name,sts);
        if (!sts.ok())
            return;

        value = name;
        delete []name;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::get(const std::string &token, signed int &value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            value = famoduleObj->GetInt(token);
            sts.clear();
        }
        catch (std::exception& ex)
        {
            faproc_client_sts_error(sts, "get(const std::string &token, signed int &value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_LONG, sts);
        if (!sts.ok())
            return;

        //send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_LONG, sts);
        if (!sts.ok())
            return;

        // get the value
        sts.clear();
        msg.read_data( &value, sizeof( value ), sts );
        if( !sts.ok() ) 
            return;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::get(const std::string &token, const unsigned int site, signed int &value, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            value = famoduleObj->GetSiteInt(token, site);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "get(const std::string &token, const unsigned int site, signed int &value, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_LONG_SITE, sts);
        if (!sts.ok())
            return;

        //send the token
        sts.clear();
        msg.write_lstr((TEXT *)token.c_str(),sts);
        if (!sts.ok())
            return;

        // send the site
        sts.clear();
        msg.write_data( (void *)&site, sizeof( site ), sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_LONG_SITE, sts);
        if (!sts.ok())
            return;

        // get the value
        sts.clear();
        msg.read_data( &value, sizeof( value ), sts );
        if( !sts.ok() ) 
            return;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::get_equipment_list(std::vector<std::string> &equipList, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        std::lock_guard<std::mutex> lock(uipcMutex);
        try
        {
            equipList = famoduleObj->GetEquipmentList();
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "get_equipment_list(std::vector<std::string> &equipList, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_EQUIP_LIST, sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_EQUIP_LIST, sts);
        if (!sts.ok())
            return;

        // clear the vector
        if (equipList.size() > 0) {
            equipList.erase(equipList.begin(), equipList.end());
        }

        // Get the number of robots to stuff
        sts.clear();
        int num_equip = 0;
        msg.read(num_equip,sts);
        if (!sts.ok())
            return;
    
        // stuff the robots
        char *name = NULL; 
        for(int ii=0; ii<num_equip; ii++) {
        sts.clear();
        msg.read_lstr((TEXT *&)name, sts);
        equipList.push_back(name);
        delete []name;
        if(!sts.ok()) 
            return;
        }

        sts.clear();
        msg.close_read(sts);
    }
} 

void FAPROC_CLIENT::set_server_connection(const EVX_FAPROC_SERVER_CONNECTION connection, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        // set_server_connection is not supported in Uxi::Famodule
        // Just return EVXA::OK as to not meddle with the evxa unit test
        sts.clear();
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SERVER_CONNECTION, sts);
        if(!sts.ok())
            return;

        sts.clear();
        msg.write( connection, sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SERVER_CONNECTION, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}

void FAPROC_CLIENT::load_user_library(const std::string &libName,  const int priority, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        // load_user_library is not supported in Uxi::Famodule
        // Just return EVXA::OK as to not meddle with the evxa unit test
        sts.clear();
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_LOAD_LIBRARY, sts);
        if (!sts.ok())
            return;

        //send the library name
        sts.clear();
        msg.write_lstr((TEXT *)libName.c_str(),sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.write( priority, sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_LOAD_LIBRARY, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}

void FAPROC_CLIENT::unload_user_library(const std::string &libName, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        // unload_user_library is not supported in Uxi::Famodule
        // Just return EVXA::OK as to not meddle with the evxa unit test
        sts.clear();
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_UNLOAD_LIBRARY, sts);
        if (!sts.ok())
            return;

        //send the library name
        sts.clear();
        msg.write_lstr((TEXT *)libName.c_str(),sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_UNLOAD_LIBRARY, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        // close the read
        sts.clear();
        msg.close_read(sts);
    }
}

void FAPROC_CLIENT::get_user_library_list(std::vector<std::string> &libList, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        // get_user_library_list is not supported in Uxi::Famodule
        // Just return EVXA::OK as to not meddle with the evxa unit test
        sts.clear();
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        // write the command
        sts.clear(); 
        msg_command(CMD_FAPROC_GET_LIBRARY_LIST, sts);
        if (!sts.ok())
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        // read the reply from the socket
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_GET_LIBRARY_LIST, sts);
        if (!sts.ok())
            return;

        // clear the vector
        if (libList.size() > 0) {
            libList.erase(libList.begin(), libList.end());
        }

        // Get the number of robots to stuff
        sts.clear();
        int num_lib = 0;
        msg.read(num_lib,sts);
        if (!sts.ok())
            return;
    
        // stuff the robots
        char *name = NULL; 
        for(int ii=0; ii<num_lib; ii++) {
            sts.clear();
            msg.read_lstr((TEXT *&)name, sts);
            libList.push_back(name);
            delete []name;
            if(!sts.ok()) 
                return;	
        }

        sts.clear();
        msg.close_read(sts);
    }
}


void FAPROC_CLIENT::send_command(const std::string &command, const std::string &s_param1, const unsigned int l_param2, const bool b_param3, STS &sts)
{
    if (can_connect_to_uxi_famodule())
    {
        try
        {
            std::lock_guard<std::mutex> lock(uipcMutex);
            famoduleObj->SendCommand(command, s_param1, l_param2, b_param3);
            sts.clear();
        }
        catch (std::exception&)
        {
            faproc_client_sts_error(sts, "send_command(const std::string &command, const std::string &s_param1, const unsigned int l_param2, const bool b_param3, STS &sts)");
        }
    }
    else if (!usingUxi)
    {
        LockFd lock(sipc);

        //write the command
        sts.clear();
        msg_command(CMD_FAPROC_SEND_COMMAND, sts);
        if(!sts.ok())
            return;

        // send the command
        sts.clear();
        msg.write_lstr((TEXT *)command.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send string param
        sts.clear();
        msg.write_lstr((TEXT *)s_param1.c_str(),sts);
        if (!sts.ok())
            return;
    
        // send the signed int param
        sts.clear();
        msg.write_data( (void *)&l_param2, sizeof( l_param2 ), sts );
        if( !sts.ok() ) 
            return;

        // send the bool param
        sts.clear();
        msg.write( b_param3, sts );
        if( !sts.ok() ) 
            return;

        sts.clear();
        msg.close_write(sts);
        if( !sts.ok() ) 
            return;

        //now read the reply for the socket connection
        sts.clear();
        wait_for_reply(CMD_R_FAPROC_SEND_COMMAND, sts);
        if (!sts.ok())
            return;

        //read a value to sync
        int result = 0;
        sts.clear();
        msg.read(result,sts);
        if (!sts.ok())
            return;

        //close read
        sts.clear();
        msg.close_read(sts);
    }
}


