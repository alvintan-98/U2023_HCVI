/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: tool_comm.cxx

	Created: Shelley Jeng, Mar. 2, 1994

	Purpose: Define client class. Establish the TCP socket connection
	         between tool and ev_exec_out.

	Coding and Maintenance Information: 

	History:
		

 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <sys/param.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <errno.h>
#include <tool_comm.hxx>
#include <primitives.h>

// initialize all the static data for C++3.1
int tool_comm::socket_fd = 0;
FILE* tool_comm::fp = NULL;

tool_comm::tool_comm()
{
    TR_DEBUG0 (UI_SUPPORT, BIT_30, 0, "ENTER tool_comm::tool_comm()");
    if (socket_fd == 0 || fp == NULL)
    {
	if (socket_fd != 0)
	{
	    close (socket_fd);
	    socket_fd = 0;
	}
	char host[MAXHOSTNAMELEN];
	struct hostent *pHost = NULL;
	gethostname(host,MAXHOSTNAMELEN);
	char buf_host[1024];
	int rc, err;
	struct hostent hbuf;

	rc = gethostbyname_r(host, &hbuf, buf_host, 1024, &pHost, &err);

	if (0 != rc || NULL == pHost)
	{
		perror("tool_comm:tool_comm() : gethostbyname_r");
		return;
	}
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;     // ip internet address
	server_addr.sin_addr.s_addr = *(unsigned*) (pHost->h_addr_list[0]);
	server_addr.sin_port = htons(tr_sp->exec_out_state);  // ev_exec_out port number
	if ((socket_fd = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)  
	{
	    perror("tool_comm:tool_comm() : socket");
	    socket_fd = 0;
	    return;
	}
	int jj=0;
	while (connect(socket_fd, (struct sockaddr *)&server_addr,
		       sizeof(server_addr)) < 0)  
	{
	    if (jj++> 10)
	    {
		close (socket_fd);
		socket_fd=0;
		return;
	    }
	    perror("tool_comm:tool_comm():connect to io process failed");
	    sleep(1);
	}
	// tool tells ev_exec_out that it wants to print out the message to Ev_exec strerr
	char buf[10];
	sprintf(buf,"%d",IO_TMSTDERR);
	if (write(socket_fd,buf,strlen(buf)) < 0) 
	{
	    perror("tool_comm:tool_comm():write IO_TMSTDERR");
	    sleep(3);
	    close (socket_fd);
	    socket_fd = 0;
	}
	// create the file descriptor
	fp = fdopen(socket_fd, "w");
	if (fp != NULL) setbuf(fp, NULL);
    }
    TR_DEBUG2 (UI_SUPPORT, BIT_30, 0, "EXIT tool_comm::tool_comm(): socket_fd=%d, fp= 0x%x", socket_fd, fp);
}

tool_comm::~tool_comm()
{
}

FILE* tool_comm::get_fp()
{
    return fp;
}

void tool_comm::init_connection()
{
    socket_fd = 0;
    fp = NULL;
}

void tool_comm::close_connection()
{
    if(socket_fd) close (socket_fd);
    if(fp) fclose (fp);
    socket_fd = 0;
    fp = NULL;
}
