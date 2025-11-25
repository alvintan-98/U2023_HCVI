/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     Delta_PSU_EthSupport.cpp
/// \brief    Delta_PSU_EthSupport Handles the basic interface with Delta Electronics 
///           supplys with Ethernet option.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "Delta_PSU_EthSupport.h"
#include <fstream>
#include <string>
#include <stdio.h>
#include "vis72_taskbase.h"
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h> 

using namespace UTL;
using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::DCVAPI::DLOG;
using namespace std;

/**
 * Constructor
 */
Delta_PSU_EthSupport::Delta_PSU_EthSupport()
{

}

/**
 * Destructor
 */
Delta_PSU_EthSupport::~Delta_PSU_EthSupport()
{

}

/**
 * Initialize the Keithley to be able to communicate with it
 *
 * This init function assumes that address 11 is used as
 * GPIB address.
 *
 * @return returns true if init was succesfull otherwise false
 */
void Delta_PSU_EthSupport::initDelta( string ipAdress)
{ 
    close(sockfd);  
    int  portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    
    std::cout << "please close socket afterwards with DeinitDelta" << std::endl;
    portno = 8462;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        Delta_PSU_EthSupport().error("ERROR opening socket"); 
    
    //Comment Hilco: because the non-reentrant Linux functions are only used in DV-tests 
    //which should never be runned by a customer, 
    //this functions are not replaced by reentrant equivalents  
    server =  gethostbyname( ipAdress.c_str() );
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        exit(0);
    }
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, 
         (char *)&serv_addr.sin_addr.s_addr,
         server->h_length);
    serv_addr.sin_port = htons(portno);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        Delta_PSU_EthSupport().error("ERROR connecting");
    
    //reset the PSU
    Delta_PSU_EthSupport::DeltaWrite( "*RST\n" );
}

void Delta_PSU_EthSupport::DeinitDelta()
{
        close(sockfd);
}

void Delta_PSU_EthSupport::setVoltage( double voltage )
{
    std::ostringstream command;
    command << "SOURce:VOLTage " << voltage << "\n"; 
    Delta_PSU_EthSupport().DeltaWrite( command );
}

void Delta_PSU_EthSupport::setCurrent( double current )
{
    std::ostringstream command;
    command << "SOURce:CURRent " << current << "\n"; 
    Delta_PSU_EthSupport().DeltaWrite( command );
}

double Delta_PSU_EthSupport::measureCurrent()
{
    double current;
    
    std::ostringstream command;
    command << "MEASure:CURRent?\n"; 
    Delta_PSU_EthSupport().DeltaWrite( command );
    
    string value = Delta_PSU_EthSupport().DeltaRead();
    current = atof( value.c_str() );
    return current;
}

void Delta_PSU_EthSupport::DeltaWrite( std::ostringstream&  msg )
{
    int n;
    char buffer[256];
    
    bzero(buffer,256);
    strcpy( buffer, msg.str().c_str());
    n = write(sockfd,buffer,strlen(buffer));
    if (n < 0) 
    error("ERROR writing to socket"); 
}

void Delta_PSU_EthSupport::DeltaWrite( const char *msg )
{
    int n;
    n = write(sockfd,msg,strlen(msg));
    if (n < 0) 
    error("ERROR writing to socket"); 
}

string Delta_PSU_EthSupport::DeltaRead()
{    
    int n;
    char buffer[256];    
    bzero(buffer,256);
    n = read(sockfd,buffer,255);
    if (n < 0) 
         error("ERROR reading from socket");    
    
    string returnString( buffer );
    return returnString;
}

void Delta_PSU_EthSupport::error(const char *msg)
{
    COSMOS_THROW(Cosmos::RuntimeError, "Delta_PSU_EthSupport helpdesk", msg);
}
