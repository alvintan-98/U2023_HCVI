///////////////////////////////////////////////////////////////////
//Name:          ScpiLan.cpp
//Purpose:       Simple Library For Communicating with External instrumentation 
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 29, 2012    Created
///////////////////////////////////////////////////////////////////

#include "ScpiLan.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
 
ScpiLanConnection::ScpiLanConnection()
{
    socketHandle = 0; 
    m_IpAddress = "";
    m_PortNumber = 0;
    m_Connected = false;


}

ScpiLanConnection::~ScpiLanConnection()
{

    Disconnect();


}
int ScpiLanConnection::Connect(std::string ipAddress, unsigned portNumber)
{
    m_Connected = false;
 
    if((socketHandle=socket(PF_INET,SOCK_STREAM,0))==-1)
    {
        fprintf(stderr, "ScpiLanConnection::Unable to create Socket!\n");
        return(ERR_NO_SOCK);
    };
    
    struct timeval tv;
    
    tv.tv_sec = 1;  //Timeout is 1 second
    tv.tv_usec = 0;

    setsockopt(socketHandle, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv, sizeof(struct timeval));
    
    
    memset(&InstrumentAddress,0,sizeof(struct sockaddr_in));
 
    InstrumentAddress.sin_family=PF_INET;  
    InstrumentAddress.sin_port=htons(portNumber);  
    InstrumentAddress.sin_addr.s_addr=inet_addr(ipAddress.c_str()); // IP Address
 
    if(connect(socketHandle,(struct sockaddr *)&InstrumentAddress,
    sizeof(struct sockaddr_in))==-1) return(ERR_NO_SOCK);
    
    
    m_IpAddress = ipAddress;
    m_PortNumber = portNumber;
    m_Connected = true;

    return(0);

}
void ScpiLanConnection::Disconnect()
{
    if(socketHandle)
    {
        close(socketHandle);
        socketHandle = 0;
    }
    
    socketHandle = 0; 
    m_IpAddress = "";
    m_PortNumber = 0;
    m_Connected = false;
    memset(&InstrumentAddress,0,sizeof(struct sockaddr_in));

}
int ScpiLanConnection::Talk(std::string commandString)
{
    unsigned numChar = commandString.length();
    if(numChar==0)  //Nothing to do
        return(ALL_IS_WELL);
    
    if(commandString[numChar-1] != '\n')
    {
    //printf("Appending endl\n");
         
        commandString+='\n';
    }
    
    numChar = commandString.length();

    if(m_Connected)
    {
   // printf( "Sending %s", commandString.c_str());
        if(send(socketHandle,commandString.c_str(),numChar,0)==-1) return(ERR_TALK_FAILED);
    }else
        fprintf(stderr, "ScpiLanConnection::Talk:: Not connected!\n");


    return(ALL_IS_WELL);

}
int ScpiLanConnection::Listen(std::string &returnString)
{
    char workBuffer[1023];
    int receivedCharacters = 0;
    returnString = "";
    
    if(m_Connected)
    {
        receivedCharacters = recv(socketHandle, &workBuffer[0], sizeof(workBuffer),  0);
        if(receivedCharacters<0)
        {
            fprintf(stderr, "ScpiLanConnection::Listen:: Error receiving\n");
            return(ERR_LISTEN);
        }
        
        workBuffer[receivedCharacters] = '\0';
        returnString+=workBuffer;
    
    }else
        fprintf(stderr, "ScpiLanConnection::Listen:: Not connected!\n");
    

    return(ALL_IS_WELL);

}
