///////////////////////////////////////////////////////////////////
//Name:          ScpiLan.h
//Purpose:       Simple Library For Communicating with External instrumentation 
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 29, 2012    Created
///////////////////////////////////////////////////////////////////


#pragma once

#include "Unison.h"
#include <string.h>
#include <netinet/in.h>

#define ALL_IS_WELL 0
#define ERR_NO_SOCK -1
#define ERR_TALK_FAILED -2
#define ERR_LISTEN -3

class ScpiLanConnection
{
public:
    ScpiLanConnection();
    ~ScpiLanConnection();
    
    int Connect(std::string ipAddress, unsigned portNumber);
    void Disconnect();
    
    int Talk(std::string commandString);  
    int Listen(std::string &returnString);
    
    
private:
    int socketHandle;  
    sockaddr_in InstrumentAddress;
    
    std::string m_IpAddress;
    unsigned m_PortNumber;
    bool m_Connected;

    


};
 




