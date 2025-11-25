
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: central_msg.cxx

	Created: Ivy Chow, Sept. 13, 1993

	Purpose: This file contains the central process communication routines 

	Example: 

	Performance: 

	Coding and Maintenance Information: 

	History:

 ***************************************************************************/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>
#include <central_msg.hxx>
#include <TestProg.hxx>
#include <errno.h>
/* MMC 2/28/94 - add include for sysinfo call */
/* MMC */

extern const char *EV_Name_ev_action(int);
extern int16 my_sender_id;
extern int16 my_command_id;


int
get_central_socket()
{
    int fd = 0;
    char host[NAME_MAX];
    gethostname(host,NAME_MAX);
    char buf_host[4096];
    int rc, err;
    struct hostent hbuf;
    struct hostent *hp;

    rc = gethostbyname_r(host, &hbuf, buf_host, 4096, &hp, &err);

    if (0 != rc || NULL == hp)
    {
//        perror("error in gethostbyname_r");
        return -1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;     // ip internet address
    memmove((char *)&server_addr.sin_addr, (char *)hp->h_addr,  hp->h_length );
    server_addr.sin_port = htons((unsigned short) tr_sp->central_port);
    if ((fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)  {
        tr_error_handler(CONTINUE,EV_CENTRAL,UNIX,
             "EV_CentralCommand:socket",errno,__FILE__, __LINE__);
        return -1;
    }
    else {
        if (connect(fd, (struct sockaddr *)&server_addr,
           sizeof(server_addr)) < 0)  {
           tr_error_handler(CONTINUE,EV_CENTRAL,UNIX,
                 "EV_CentralCommand:connect",errno,__FILE__, __LINE__);
           return -1;
        }
    }
    return fd;
}

boolean EV_CentralCommand (ev_action command,char *data,int size,
                           int progNum,int16 FOR_DEBUG( command_id ) )
{
    TR_DEBUG3(EV_CENTRAL,BIT_4,0,"CentralCommand: Sending command=%s,size=%d,command_id=%d\n",
               EV_Name_ev_action((int)command),size,command_id);
    if (command == EV_CENTRAL_LOAD)
        TR_DEBUG1(EV_CENTRAL,BIT_4,0,"                load file = %s", data);
    
    if (tr_sp->central_port == 0)  {
       tr_error_handler(CONTINUE,EV_CENTRAL,TR,"NOCENTRAL",0,__FILE__,__LINE__);
       return FALSE;
    }
    static int port = 0;
    static int fd = 0;
    if (fd == 0) {
        fd = get_central_socket();
        if (fd == -1) return FALSE;
        port = tr_sp->central_port;
    }
    else if (port != tr_sp->central_port)  {
       close(fd);
       fd = get_central_socket();
       if (fd == -1) return FALSE;
       port = tr_sp->central_port;
    } 
    EV_MsgHeader header; 
    header.command = command;
    header.tcid = tr_sp->tcid;
    if (progNum < 0) header.progno = EV_CURTP->GetProgNumber();
    else header.progno = progNum;
    header.size = size;
    header.sender_id = my_sender_id;
    header.command_id = my_command_id;
    if (write(fd,(const char *)&header,sizeof(header)) < 0) 
        return FALSE;
    if (size != 0)
        write(fd,data,size);
    return TRUE;
}
