//################################################################################
//
//   Copyright (C) LTX 1990.  All rights reserved.
//
//   File:  ChildClient.cxx
//
//   Created:  Tommie Berry
//
//   Purpose:  This stand alone program is called by the user function
//             Prompt.  It has 2 input parameters as follows:
//             ChildClient port# UserProgram
//             This programs whole usage in life, is to take the user
//             programs stdout and send it to the user function Prompt
//             over a socket.  The port number for the socket is passed in.
//
//   History:
//      10-2-93  -TEB-  Created
//
//################################################################################

#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>

#define SERV_HOST_ADDR "127.0.0.1"  // localhost , always on same host
char  *pname;
int    sockfd,port;
struct sockaddr_in  serv_addr;
char   UserProgram[1024]; // Name of the users program will be put here

#include <stdarg.h>

// General error routine used to print the error and do a core dump 
void err_dump(const char * va_alist)
{
    fprintf(stderr, va_alist);
    perror(" ");    fflush(stdout);    fflush(stderr);
    abort();
}

// write "n" bytes from a descriptor 
int writen(int fd, char *ptr, int nbytes)
{   int nleft, nwritten;
    nleft = nbytes;
    while (nleft > 0) 
    {   nwritten = write(fd, ptr, nleft);
        if (nwritten<=0) return(nwritten);  // error, return <= 0 
        nleft -= nwritten;
        ptr += nwritten;
    }
    return(nbytes - nleft); // return >=0 
}


int main(int argc, char *argv[])
{  
    FILE *fp;
    char sendline[512];
    int ret = 0;
    pname = argv[0];

    if (argc>1) port=atoi(argv[1]); // port should be passed on the command line 
    if ( (argc>=3) && (strlen(argv[2])>0) ) strcpy(UserProgram,argv[2]);
    if (argc>3) for (int ct=3; ct<argc; ct++) 
        { strcat(UserProgram," "); strcat(UserProgram,argv[ct]); }
    // Fill in the structure "serv_addr" with the address of the server 
    memset((char *)&serv_addr, (char)0, sizeof(serv_addr));
    serv_addr.sin_family      =  AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERV_HOST_ADDR);
    serv_addr.sin_port        = htons(port);  // passed in on command line 
 
    // Open the TCP socket 
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) <0)
        err_dump("client: can't open socket to server");
    sleep(1);  // Give it a little time to establish socket

    //fprintf(stderr,"connecting to socket %d port %d for user program %s\n",sockfd,port,UserProgram);
    // Connect to server 
    int timeout=0;  // will timeout if it never connects up to prompt
    while ((ret = connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr))) <0)
    {   // wait for a connect 
        sleep(1); // delay 1 second and try again
        timeout++;
        if (timeout>20) 
        {    fprintf(stderr,"ChildClient: can't connect to server ");
             fprintf(stderr,"(Ev_exec:Prompt() on port# %d,  errno=%d  ret=%d)\n",port,errno,ret);
             perror(NULL);
             sleep(4);
             return(1);
        }
    }
    // Actually launch the UserProgram here as a piped child
    // all stdout comes back to me
    if ( (fp = popen(UserProgram,"r")) == NULL)
        err_dump("ChildClient: can't popen UserProgram");

    close(0); // Close off the stdin so this process does not fight with the user program

    // Read the contents of the FILE *fp, which is stdout of UserProgram
    // and write each line to the socket 
    // that is connected back to the Prompt user function
    while (fgets(sendline,512,fp) != NULL)
    {   int n=strlen(sendline);
        if (writen(sockfd,sendline,n) != n) err_dump("str_usr: writen error on client");
        if (!strcmp(sendline,".\n")) 
        {   //fprintf(stderr,"ChildClient Got a Dot from UserProgram\n");
            return(1);
        }
    }
    if (ferror(fp)) err_dump("str_usr: error reading file");
    pclose(fp);
    close(sockfd);    
    return(0);
}
